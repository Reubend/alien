// [Alien pure view (go) | 139 fns, 0 structs | 34 effectful]
// effects: sys-exec=10, spawn=1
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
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
func alRecv() any { return nil }
func alValues(xs ...any) []any { return xs }

// Parse an ASCII unsigned octal mode string (e.g. "700", "2700", "1777") into an integer, or -1 on invalid input.
// local
func xalParseOctalLoop(s string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 55)) {
			return xalParseOctalLoop(s, alWrap((i + 1)), n, alWrap((alWrap(alShl(acc, 3)) + alWrap((c - 48)))))
		} else {
			return -1
		}
	}
}

// Parse a non-empty octal permission string to an integer, returning -1 if malformed.
// local
func xalParseOctal(s string) int64 {
	if ((alLen(s) == 0) || (alLen(s) > 6)) {
		return -1
	} else {
		return xalParseOctalLoop(s, 0, alLen(s), 0)
	}
}

// Read the current process's effective UID decimal string from `/proc/self/status`, or nil on non-Linux hosts.
// local
// !caps: (!fs-ro !try)
func xalReadProcEuid() any {
	r := xaTry(
		func() any {
			return readFile("/proc/self/status")
		},
	)
	if (!(alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1)))) {
		return nil
	} else {
		txt := alAt(r, 1)
		n := alLen(txt)
		pos := stringFind(txt, "\nUid:\t", 0)
		if (pos < 0) {
			return nil
		} else {
			p0 := alWrap((pos + 6))
			t1 := bytesFindByte(txt, p0, 9)
			if ((t1 < 0) || (alWrap((t1 + 1)) >= n)) {
				return nil
			} else {
				p1 := alWrap((t1 + 1))
				t2 := bytesFindByte(txt, p1, 9)
				euid := func() any { if (t2 > p1) { return alSub(txt, p1, t2) }; return "" }()
				if ((alLen(euid) > 0) && alTruthy(xalAllDigitsSlice(euid, 0, alLen(euid)))) {
					return euid
				} else {
					return nil
				}
			}
		}
	}
}

// Collect all ancestor directories of canonical absolute path `p` up to and including `"/"`.
// local
func xalAncestorsList(p string, acc XalStrlist) XalStrlist {
	if alEqual(p, "/") {
		return reverse(alCons("/", acc))
	} else {
		sl := xalRfindByte(p, 47, alWrap((alLen(p) - 1)))
		par := func() any { if (sl <= 0) { return "/" }; return alSub(p, 0, sl) }()
		return xalAncestorsList(par, alCons(p, acc))
	}
}

// Join directory `dir` with each child entry name in `names`, returning reversed full paths.
// local
func xalJoinDirEntries(dir string, names XalStrlist, acc XalStrlist) XalStrlist {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xalJoinDirEntries(dir, alTail(names), alCons(xalPathJoin(dir, alHead(names)), acc))
	}
}

// Split non-empty `\n`-terminated lines from `/usr/bin/stat` stdout into a list of strings.
// local
func xalSplitStatLines(s string, i int64, n int64, acc XalStrlist) XalStrlist {
	if (i >= n) {
		return reverse(acc)
	} else {
		nl := bytesFindByte(s, i, 10)
		end := func() any { if (nl < 0) { return n }; return nl }()
		return xalSplitStatLines(
			s,
			func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }(),
			n,
			alCons(alSub(s, i, end), acc),
		)
	}
}

// Take up to `k` elements from `xs`, returning `(cons taken-rev rest)`.
// local
func xalTakeBatch(xs XalStrlist, k int64, acc XalStrlist) struct{ Head XalStrlist; Tail XalStrlist } {
	if ((xs == nil) || (k <= 0)) {
		return struct{ Head XalStrlist; Tail XalStrlist }{Head: reverse(acc), Tail: xs}
	} else {
		return xalTakeBatch(alTail(xs), alWrap((k - 1)), alCons(alHead(xs), acc))
	}
}

// Run `/usr/bin/stat -c '%u|%a|%h|%d:%i:%s:%y:%z:%f|%F' -- ...` directly (no shell) in 1000-path chunks.
// local
// !caps: (!fs-ro !exec !try)
func xalStatLinuxBatched(paths XalStrlist, accRev XalStrlist) any {
	if (paths == nil) {
		return reverse(accRev)
	} else {
		sp := xalTakeBatch(paths, 1000, nil)
		batch := alHead(sp)
		ex := sysExec(
			alCons("/usr/bin/stat", alCons("-c", alCons("%u|%a|%h|%d:%i:%s:%y:%z:%f|%F", alCons("--", batch)))),
			"",
		)
		if (!(alHead(ex) == 0)) {
			return nil
		} else {
			out := alHead(alTail(ex))
			lines := xalSplitStatLines(out, 0, alLen(out), nil)
			if (!(xalListLen(lines) == xalListLen(batch))) {
				return nil
			} else {
				return xalStatLinuxBatched(alTail(sp), xalRevAppend(lines, accRev))
			}
		}
	}
}

// Parse one `%u|%a|%h|%d:%i:%s:%y:%z:%f|%F` stat line into `#(uid mode-str mode-oct nlink sfp ftype)` or nil.
// local
func xalParsePfStat(ln string) any {
	n := alLen(ln)
	p1 := bytesFindByte(ln, 0, 124)
	p2 := func() any { if (p1 > 0) { return bytesFindByte(ln, alWrap((p1 + 1)), 124) }; return -1 }()
	p3 := func() any { if (p2 > p1) { return bytesFindByte(ln, alWrap((p2 + 1)), 124) }; return -1 }()
	p4 := func() any { if (p3 > p2) { return bytesFindByte(ln, alWrap((p3 + 1)), 124) }; return -1 }()
	if ((p4 < 0) || (alWrap((p4 + 1)) >= n)) {
		return nil
	} else {
		ms := alSub(ln, alWrap((p1 + 1)), p2)
		mo := xalParseOctal(ms)
		if (mo < 0) {
			return nil
		} else {
			return []any{
				alSub(ln, 0, p1),
				ms,
				mo,
				alSub(ln, alWrap((p2 + 1)), p3),
				alSub(ln, alWrap((p3 + 1)), p4),
				alSub(ln, alWrap((p4 + 1)), n),
			}
		}
	}
}

// True when stat `%F` describes a regular file (empty or non-empty).
// local
func xalPfRegFtypeP(ft string) bool {
	return (alEqual(ft, "regular file") || alEqual(ft, "regular empty file"))
}

// Validate `cnt` ancestor stat lines for ownership (`me` or root) and safe permissions; returns `'ok`, `bad-sym`, or `'fallback` (for UPG pgsafe).
// local
func xalPfCheckAncs(lines XalStrlist, cnt int64, me string, badSym AlSym) struct{ Head AlSym; Tail XalStrlist } {
	if (cnt <= 0) {
		return struct{ Head AlSym; Tail XalStrlist }{Head: alSym("ok"), Tail: lines}
	} else if (lines == nil) {
		return struct{ Head AlSym; Tail XalStrlist }{Head: alSym("fallback"), Tail: nil}
	} else {
		rec := xalParsePfStat(alHead(lines))
		if (rec == nil) {
			return struct{ Head AlSym; Tail XalStrlist }{Head: alSym("fallback"), Tail: nil}
		} else if ((!(alEqual(alAt(rec, 5), "directory"))) ||
			((!(alEqual(alAt(rec, 0), me))) && (!(alEqual(alAt(rec, 0), "0"))))) {
			return struct{ Head AlSym; Tail XalStrlist }{Head: badSym, Tail: nil}
		} else if (((alAt(rec, 2) & 18) == 0) || (!((alAt(rec, 2) & 512) == 0))) {
			return xalPfCheckAncs(alTail(lines), alWrap((cnt - 1)), me, badSym)
		} else {
			return struct{ Head AlSym; Tail XalStrlist }{Head: alSym("fallback"), Tail: nil}
		}
	}
}

// Validate all remaining cache-entry stat lines (regular file, owned by `me`, non-group/world-writable, nlink == 1).
// local
func xalPfCheckEntries(lines XalStrlist, me string) AlSym {
	if (lines == nil) {
		return alSym("ok")
	} else {
		rec := xalParsePfStat(alHead(lines))
		if (rec == nil) {
			return alSym("fallback")
		} else if (alEqual(alAt(rec, 0), me) &&
			((alAt(rec, 2) & 18) == 0) &&
			alEqual(alAt(rec, 3), "1") &&
			alTruthy(xalPfRegFtypeP(alAt(rec, 5)))) {
			return xalPfCheckEntries(alTail(lines), me)
		} else {
			return alSym("bad-cache")
		}
	}
}

// Validate parsed stat lines for the zero-shell Linux preflight and return `(values status cdir kf sec sinfo comp-sfp)`.
// local
// !caps: (!fs-ro !exec !try)
func xalPreflightLinuxVerify(cdirR string, kfR string, odR string, me string, hasC bool, nc int64, nk int64, no int64, lines XalStrlist) any {
	rCd := xalParsePfStat(nth(0, lines))
	rKd := xalParsePfStat(nth(1, lines))
	rKf := xalParsePfStat(nth(2, lines))
	rOd := xalParsePfStat(nth(3, lines))
	rem0 := alTail(alTail(alTail(alTail(lines))))
	rCp := func() any { if alTruthy(hasC) { return xalParsePfStat(alHead(rem0)) }; return nil }()
	rem1 := func() any { if alTruthy(hasC) { return alTail(rem0) }; return rem0 }()
	if ((rCd == nil) || (rKd == nil) || (rKf == nil) || (rOd == nil)) {
		return alValues(alSym("fallback"), nil, nil, nil, nil, nil)
	} else if (!(alEqual(alAt(rCd, 5), "directory") &&
		alEqual(alAt(rCd, 0), me) &&
		(alEqual(alAt(rCd, 1), "700") || alEqual(alAt(rCd, 1), "2700")))) {
		return alValues(alSym("bad-cache"), nil, nil, nil, nil, nil)
	} else if (!(alEqual(alAt(rKd, 5), "directory") && alEqual(alAt(rKd, 0), me) && ((alAt(rKd, 2) & 18) == 0))) {
		return alValues(alSym("bad-key"), nil, nil, nil, nil, nil)
	} else if (!(alEqual(alAt(rKf, 0), me) &&
		((alAt(rKf, 2) & 63) == 0) &&
		alEqual(alAt(rKf, 3), "1") &&
		alTruthy(xalPfRegFtypeP(alAt(rKf, 5))))) {
		return alValues(alSym("bad-key"), nil, nil, nil, nil, nil)
	} else if (!(alEqual(alAt(rOd, 5), "directory"))) {
		return alValues(alSym("bad-out"), nil, nil, nil, nil, nil)
	} else {
		ac := xalPfCheckAncs(rem1, nc, me, alSym("bad-cache"))
		ak := func() any { if alEq(alHead(ac), alSym("ok")) { return xalPfCheckAncs(alTail(ac), nk, me, alSym("bad-key")) }; return ac }()
		ao := func() any { if alEq(alHead(ak), alSym("ok")) { return xalPfCheckAncs(alTail(ak), no, me, alSym("bad-out")) }; return ak }()
		ae := func() any { if alEq(alHead(ao), alSym("ok")) { return xalPfCheckEntries(alTail(ao), me) }; return alHead(ao) }()
		if (!(alEq(ae, alSym("ok")))) {
			return alValues(ae, nil, nil, nil, nil, nil)
		} else {
			rawSec := xalReadInput(kfR)
			sec := func() any { if alTruthy(rawSec) { return xalTrimTrailLf(rawSec, alLen(rawSec)) }; return nil }()
			compSfp := func() any { if (alTruthy(rCp) && alTruthy(xalPfRegFtypeP(alAt(rCp, 5)))) { return alAt(rCp, 4) }; return nil }()
			if ((sec == nil) || (alLen(sec) < 32)) {
				return alValues(alSym("bad-key"), nil, nil, nil, nil, nil)
			} else if (alEqual(alAt(rOd, 0), me) && ((alAt(rOd, 2) & 18) == 0)) {
				return alValues(alSym("ok"), cdirR, kfR, sec, []any{alSym("priv"), odR, ""}, compSfp)
			} else {
				mk := sysExec([]any{"/usr/bin/mktemp", "-d", "--", alCat(odR, "/.alien-xao.XXXXXXXX")}, "")
				if ((alHead(mk) == 0) && (alLen(alHead(alTail(mk))) > 1)) {
					return alValues(alSym("ok"), cdirR, kfR, sec, []any{alSym("stage"), xalTrimTrailLf(alHead(alTail(mk)), alLen(alHead(alTail(mk))))}, compSfp)
				} else {
					return alValues(alSym("bad-out"), nil, nil, nil, nil, nil)
				}
			}
		}
	}
}

// Popcount one lowercase/uppercase ASCII hex nibble for `/proc/self/status` `Cpus_allowed:` masks, or -1 if invalid.
// local
func xalHexPopcnt(c int64) int64 {
	v := func() any {
		if ((c >= 48) && (c <= 57)) {
			return alWrap((c - 48))
		} else if ((c >= 97) && (c <= 102)) {
			return alWrap((c - 87))
		} else if ((c >= 65) && (c <= 70)) {
			return alWrap((c - 55))
		} else {
			return -1
		}
	}()
	if (v < 0) {
		return -1
	} else {
		return alWrap((alWrap(((v & 1) + (alShr(v, 1) & 1))) + alWrap(((alShr(v, 2) & 1) + (alShr(v, 3) & 1)))))
	}
}

// Count set bits in the `Cpus_allowed:` hex bitmask slice `txt[i..n)`, returning 0 on unexpected characters.
// local
func xalCountCpusMask(txt string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		c := alAt(txt, i)
		if ((c == 10) || (c == 13)) {
			return acc
		} else if ((c == 44) || (c == 9) || (c == 32)) {
			return xalCountCpusMask(txt, alWrap((i + 1)), n, acc)
		} else {
			pc := xalHexPopcnt(c)
			if (pc < 0) {
				return 0
			} else {
				return xalCountCpusMask(txt, alWrap((i + 1)), n, alWrap((acc + pc)))
			}
		}
	}
}

// True when ASCII byte `c` is space, tab, LF, or CR.
// local
func xalCgWsP(c int64) bool {
	return ((c == 32) || (c == 9) || (c == 10) || (c == 13))
}

// Advance `i` past ASCII spaces and tabs in `txt[i..n)`.
// local
func xalCgSkipHws(txt string, i int64, n int64) int64 {
	if ((i < n) && ((alAt(txt, i) == 32) || (alAt(txt, i) == 9))) {
		return xalCgSkipHws(txt, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Advance `i` past ASCII whitespace (space, tab, LF, CR) in `txt[i..n)`.
// local
func xalCgSkipWs(txt string, i int64, n int64) int64 {
	if ((i < n) && alTruthy(xalCgWsP(alAt(txt, i)))) {
		return xalCgSkipWs(txt, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// True when `txt[i..n)` holds only ASCII whitespace (rejecting malformed trailing tokens).
// local
func xalCgTrailingWsP(txt string, i int64, n int64) bool {
	return (xalCgSkipWs(txt, i, n) >= n)
}

// Overflow-safe non-negative ASCII integer token parser returning `(cons val end-idx)`.
// Returns `val >= 0` for exact values <= 10^16, `-2` for valid integers > 10^16 (no 61-bit wrap or BigInt), and `-1` if malformed.
func xalParseU60Tok(txt string, i int64, n int64, acc int64, seen bool, ov bool) struct{ Head int64; Tail int64 } {
	if (i >= n) {
		return struct{ Head int64; Tail int64 }{Head: func() any { if alTruthy(seen) { return func() any { if alTruthy(ov) { return -2 }; return acc }() }; return -1 }(), Tail: i}
	} else {
		c := alAt(txt, i)
		if ((c >= 48) && (c <= 57)) {
			if (alTruthy(ov) || (acc > 10000000000000000)) {
				return xalParseU60Tok(txt, alWrap((i + 1)), n, acc, true, true)
			} else {
				return xalParseU60Tok(
					txt,
					alWrap((i + 1)),
					n,
					alWrap((alWrap((acc * 10)) + alWrap((c - 48)))),
					true,
					nil,
				)
			}
		} else if alTruthy(xalCgWsP(c)) {
			return struct{ Head int64; Tail int64 }{Head: func() any { if alTruthy(seen) { return func() any { if alTruthy(ov) { return -2 }; return acc }() }; return -1 }(), Tail: i}
		} else {
			return struct{ Head int64; Tail int64 }{Head: -1, Tail: i}
		}
	}
}

// Parse one cgroup memory limit file (`memory.max` or `memory.limit_in_bytes`) as exact bytes (`>= 0`),
// `-2` for valid overflow/unlimited values (> 10^16 bytes), or `-1` for `max`, empty, or malformed text.
func xalParseCgMemBytes(txt string) int64 {
	n := alLen(txt)
	i0 := xalCgSkipWs(txt, 0, n)
	if (i0 >= n) {
		return -1
	} else {
		pr := xalParseU60Tok(txt, i0, n, 0, nil, nil)
		v := alHead(pr)
		if ((!(v == -1)) && alTruthy(xalCgTrailingWsP(txt, alTail(pr), n))) {
			return v
		} else {
			return -1
		}
	}
}

// Parse cgroup v2 `cpu.max` (`"<quota|max> <period>"`) into effective integer CPU count `>= 1`, or `-1` if unlimited/invalid.
// Clamps zero or fractional (< 1 CPU) quotas to `1` and rejects period `<= 0` without dividing by zero.
func xalParseCg2CpuMax(txt string) int64 {
	n := alLen(txt)
	i0 := xalCgSkipWs(txt, 0, n)
	if (i0 >= n) {
		return -1
	} else if ((alWrap((i0 + 3)) <= n) &&
		alTruthy(stringEqAt(txt, i0, "max")) &&
		((alWrap((i0 + 3)) == n) || alTruthy(xalCgWsP(alAt(txt, alWrap((i0 + 3))))))) {
		return -1
	} else {
		qr := xalParseU60Tok(txt, i0, n, 0, nil, nil)
		qv := alHead(qr)
		i1 := alTail(qr)
		i2 := xalCgSkipHws(txt, i1, n)
		if ((qv == -1) || (i2 == i1) || (i2 >= n)) {
			return -1
		} else {
			pr := xalParseU60Tok(txt, i2, n, 0, nil, nil)
			pv := alHead(pr)
			if ((pv <= 0) || (!(alTruthy(xalCgTrailingWsP(txt, alTail(pr), n))))) {
				return -1
			} else if (qv == -2) {
				return -1
			} else {
				cpus := alWrap(alDiv(qv, pv))
				if (cpus < 1) {
					return 1
				} else {
					return cpus
				}
			}
		}
	}
}

// Parse cgroup v1 `cpu.cfs_quota_us` and `cpu.cfs_period_us` texts into effective CPU count `>= 1`, or `-1` if unlimited/invalid.
// Treats negative quotas (e.g. `-1`) and huge overflows as unlimited, clamps `0`/fractional quotas to `1`, and guards `period <= 0`.
func xalParseCg1CpuQuota(qtxt string, ptxt string) int64 {
	qn := alLen(qtxt)
	qi := xalCgSkipWs(qtxt, 0, qn)
	pn := alLen(ptxt)
	pi := xalCgSkipWs(ptxt, 0, pn)
	if ((qi >= qn) || (pi >= pn)) {
		return -1
	} else if (alAt(qtxt, qi) == 45) {
		return -1
	} else {
		qr := xalParseU60Tok(qtxt, qi, qn, 0, nil, nil)
		qv := alHead(qr)
		pr := xalParseU60Tok(ptxt, pi, pn, 0, nil, nil)
		pv := alHead(pr)
		if ((qv == -1) || (qv == -2) || (!(alTruthy(xalCgTrailingWsP(qtxt, alTail(qr), qn))))) {
			return -1
		} else if ((pv <= 0) || (!(alTruthy(xalCgTrailingWsP(ptxt, alTail(pr), pn))))) {
			return -1
		} else {
			cpus := alWrap(alDiv(qv, pv))
			if (cpus < 1) {
				return 1
			} else {
				return cpus
			}
		}
	}
}

// Trim trailing CR and `/` bytes from a cgroup relative path slice.
// local
func xalCgTrimEnd(s string, e int64) int64 {
	if ((e > 0) && ((alAt(s, alWrap((e - 1))) == 13) || (alAt(s, alWrap((e - 1))) == 47))) {
		return xalCgTrimEnd(s, alWrap((e - 1)))
	} else {
		return e
	}
}

// Sanitize a relative cgroup path from `/proc/self/cgroup` into `""` (root) or `"/..."`, returning nil on traversal/NUL.
func xalCgSanitizePath(raw string) *string {
	e := xalCgTrimEnd(raw, alLen(raw))
	p := alSub(raw, 0, e)
	if (e == 0) {
		return ""
	} else if (!(alAt(p, 0) == 47)) {
		return nil
	} else if (bytesFindByte(p, 0, 0) >= 0) {
		return nil
	} else if (alEqual(p, "/..") ||
		(stringFind(p, "/../", 0) >= 0) ||
		((e >= 3) && alTruthy(stringEqAt(p, alWrap((e - 3)), "/..")))) {
		return nil
	} else {
		return p
	}
}

// True when comma-separated cgroup v1 controller list `ctrls[i..n)` contains an exact match for `want`.
// local
func xalCgCtrlHasP(ctrls string, i int64, n int64, want string) bool {
	if (i >= n) {
		return nil
	} else {
		cm := bytesFindByte(ctrls, i, 44)
		end := func() any { if (cm < 0) { return n }; return cm }()
		if ((alWrap((end - i)) == alLen(want)) && alTruthy(stringEqAt(ctrls, i, want))) {
			return true
		} else if (cm < 0) {
			return nil
		} else {
			return xalCgCtrlHasP(ctrls, alWrap((cm + 1)), n, want)
		}
	}
}

// Extract the sanitized cgroup v2 (`0::`) relative path from `/proc/self/cgroup` text, or nil if absent/invalid.
func xalCgFindV2Path(txt string) *string {
	pos := func() any {
		if alTruthy(stringEqAt(txt, 0, "0::")) {
			return 0
		} else {
			p := stringFind(txt, "\n0::", 0)
			if (p < 0) {
				return -1
			} else {
				return alWrap((p + 1))
			}
		}
	}()
	if (pos < 0) {
		return nil
	} else {
		st := alWrap((pos + 3))
		nl := bytesFindByte(txt, st, 10)
		return xalCgSanitizePath(alSub(txt, st, func() any { if (nl < 0) { return alLen(txt) }; return nl }()))
	}
}

// Scan `/proc/self/cgroup` lines `i..n` for a cgroup v1 hierarchy line naming controller `ctrl`, returning its sanitized path or nil.
func xalCgFindV1PathLoop(txt string, i int64, n int64, ctrl string) *string {
	if (i >= n) {
		return nil
	} else {
		nl := bytesFindByte(txt, i, 10)
		le := func() any { if (nl < 0) { return n }; return nl }()
		nxt := func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }()
		c1 := bytesFindByte(txt, i, 58)
		c2 := func() any { if ((c1 > i) && (c1 < le)) { return bytesFindByte(txt, alWrap((c1 + 1)), 58) }; return -1 }()
		if ((c2 > c1) &&
			(c2 < le) &&
			(!((alWrap((c1 - i)) == 1) && (alAt(txt, i) == 48))) &&
			alTruthy(xalCgCtrlHasP(txt, alWrap((c1 + 1)), c2, ctrl))) {
			return xalCgSanitizePath(alSub(txt, alWrap((c2 + 1)), le))
		} else {
			return xalCgFindV1PathLoop(txt, nxt, n, ctrl)
		}
	}
}

// Extract the sanitized cgroup v1 relative path for controller `ctrl` from `/proc/self/cgroup` text, or nil if absent.
func xalCgFindV1Path(txt string, ctrl string) *string {
	return xalCgFindV1PathLoop(txt, 0, alLen(txt), ctrl)
}

// Read one cgroup memory limit file as exact bytes (`>= 0`), or `-1` for `max`, overflow (> 10^16 B), missing, or bad text.
// local
// !caps: (!fs-ro !try)
func xalCgReadMemLimit(path string) int64 {
	r := xaTry(
		func() any {
			return readFile(path)
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1))) {
		v := xalParseCgMemBytes(alAt(r, 1))
		if (v >= 0) {
			return v
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Drop the last `/` component of cgroup path `cg`, reaching "" at the root.
// local
func xalCgParent(cg string) string {
	sl := xalXifLastSlash(cg, 0, alLen(cg), -1)
	if (sl <= 0) {
		return ""
	} else {
		return alSub(cg, 0, sl)
	}
}

// Smallest finite cgroup memory limit (`base + cg + "/" + fname`) from `cg` up to root, or `-1`.
// local
// !caps: (!fs-ro !try)
func xalCgMemWalk(base string, cg string, fname string, best int64) int64 {
	v := xalCgReadMemLimit(alCat(base, cg, "/", fname))
	nb := func() any { if ((v >= 0) && ((best < 0) || (v < best))) { return v }; return best }()
	if alEqual(cg, "") {
		return nb
	} else {
		return xalCgMemWalk(base, xalCgParent(cg), fname, nb)
	}
}

// Smallest finite cgroup v2 `cpu.max` CPU count (`>= 1`) from `cg` up to root, or `-1`.
// local
// !caps: (!fs-ro !try)
func xalCg2CpuWalk(cg string, best int64) int64 {
	r := xaTry(
		func() any {
			return readFile(alCat("/sys/fs/cgroup", cg, "/cpu.max"))
		},
	)
	v := func() any { if (alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1))) { return xalParseCg2CpuMax(alAt(r, 1)) }; return -1 }()
	nb := func() any { if ((v >= 1) && ((best < 1) || (v < best))) { return v }; return best }()
	if alEqual(cg, "") {
		return nb
	} else {
		return xalCg2CpuWalk(xalCgParent(cg), nb)
	}
}

// Smallest finite cgroup v1 `cpu.cfs_quota_us` / `cpu.cfs_period_us` CPU count (`>= 1`) from `cg` up to root, or `-1`.
// local
// !caps: (!fs-ro !try)
func xalCg1CpuWalk(base string, cg string, best int64) int64 {
	rq := xaTry(
		func() any {
			return readFile(alCat(base, cg, "/cpu.cfs_quota_us"))
		},
	)
	rp := func() any {
		if (alEq(alAt(rq, 0), alSym("ok")) && stringp(alAt(rq, 1))) {
			return xaTry(
				func() any {
					return readFile(alCat(base, cg, "/cpu.cfs_period_us"))
				},
			)
		} else {
			return []any{alSym("err"), ""}
		}
	}()
	v := func() any {
		if (alEq(alAt(rq, 0), alSym("ok")) &&
			stringp(alAt(rq, 1)) &&
			alEq(alAt(rp, 0), alSym("ok")) &&
			stringp(alAt(rp, 1))) {
			return xalParseCg1CpuQuota(alAt(rq, 1), alAt(rp, 1))
		} else {
			return -1
		}
	}()
	nb := func() any { if ((v >= 1) && ((best < 1) || (v < best))) { return v }; return best }()
	if alEqual(cg, "") {
		return nb
	} else {
		return xalCg1CpuWalk(base, xalCgParent(cg), nb)
	}
}

// Effective `(cons mem-kb cpu-quota)` from cgroup v2 (`memory.max`, `cpu.max`) with cgroup v1 fallback, or `(-1 . -1)`.
// local
// !caps: (!fs-ro !try)
func xalCgLimits() struct{ Head int64; Tail int64 } {
	r := xaTry(
		func() any {
			return readFile("/proc/self/cgroup")
		},
	)
	if (!(alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1)))) {
		return struct{ Head int64; Tail int64 }{Head: -1, Tail: -1}
	} else {
		txt := alAt(r, 1)
		v2 := xalCgFindV2Path(txt)
		m2 := func() any { if (v2 == nil) { return -1 }; return xalCgMemWalk("/sys/fs/cgroup", v2, "memory.max", -1) }()
		c2 := func() any { if (v2 == nil) { return -1 }; return xalCg2CpuWalk(v2, -1) }()
		m1 := func() any {
			if (m2 >= 0) {
				return m2
			} else {
				mp := xalCgFindV1Path(txt, "memory")
				if (mp == nil) {
					return -1
				} else {
					return xalCgMemWalk("/sys/fs/cgroup/memory", mp, "memory.limit_in_bytes", -1)
				}
			}
		}()
		c1 := func() any {
			if (c2 >= 1) {
				return c2
			} else {
				cp := xalCgFindV1Path(txt, "cpu")
				if (cp == nil) {
					return -1
				} else {
					q0 := xalCg1CpuWalk("/sys/fs/cgroup/cpu", cp, -1)
					if (q0 >= 1) {
						return q0
					} else {
						return xalCg1CpuWalk("/sys/fs/cgroup/cpu,cpuacct", cp, -1)
					}
				}
			}
		}()
		return struct{ Head int64; Tail int64 }{Head: func() any { if (m1 < 0) { return -1 }; return alWrap(alDiv(m1, 1024)) }(), Tail: c1}
	}
}

// Return the byte offset right after line-anchored `key` in `txt` (at offset 0 or after `\n`), or `-1`.
// local
func xalFindLineValPos(txt string, key string) int64 {
	if alTruthy(stringEqAt(txt, 0, key)) {
		return alLen(key)
	} else {
		p := stringFind(txt, alCat("\n", key), 0)
		if (p < 0) {
			return -1
		} else {
			return alWrap((alWrap((p + 1)) + alLen(key)))
		}
	}
}

// Pure worker-count computation combining CPU affinity (`ncpu`), host `MemAvailable:` KiB (`avail-kb`, `-2` = >10^16, `-1` = unknown),
// cgroup memory KiB (`cg-mem-kb`, `-1` = none), and cgroup CPU quota (`cg-cpu`, `-1` = none); always returns `1..12`.
func xalComputeDefaultWorkers(ncpu int64, availKb int64, cgMemKb int64, cgCpu int64) int64 {
	effMem := func() any {
		if (cgMemKb >= 0) {
			if ((availKb == -1) || (availKb == -2) || (cgMemKb < availKb)) {
				return cgMemKb
			} else {
				return availKb
			}
		} else {
			return availKb
		}
	}()
	cap_2 := func() any { if ((effMem == -2) || (effMem >= 16777216)) { return 12 }; return 4 }()
	baseCpu := func() any { if (ncpu <= 0) { return 4 }; return ncpu }()
	effCpu := func() any { if ((cgCpu >= 1) && (cgCpu < baseCpu)) { return cgCpu }; return baseCpu }()
	res := func() any { if (effCpu > cap_2) { return cap_2 }; return effCpu }()
	if (res < 1) {
		return 1
	} else {
		return res
	}
}

// Auto-scale default `--workers 0` from `/proc/self/status` `Cpus_allowed:`, `/proc/meminfo` `MemAvailable:`,
// and cgroup v2/v1 CPU & memory limits; always clamped to `1..12` (or `1..4` under < 16 GiB).
// !caps: (!fs-ro !try)
func xalDefaultWorkers() int64 {
	rs := xaTry(
		func() any {
			return readFile("/proc/self/status")
		},
	)
	ncpu := func() any {
		if (alEq(alAt(rs, 0), alSym("ok")) && stringp(alAt(rs, 1))) {
			txt := alAt(rs, 1)
			pos := xalFindLineValPos(txt, "Cpus_allowed:")
			if (pos < 0) {
				return 0
			} else {
				return xalCountCpusMask(txt, pos, alLen(txt), 0)
			}
		} else {
			return 0
		}
	}()
	rm := xaTry(
		func() any {
			return readFile("/proc/meminfo")
		},
	)
	avail := func() any {
		if (alEq(alAt(rm, 0), alSym("ok")) && stringp(alAt(rm, 1))) {
			txt := alAt(rm, 1)
			pos := xalFindLineValPos(txt, "MemAvailable:")
			if (pos < 0) {
				return -1
			} else {
				st := xalCgSkipHws(txt, pos, alLen(txt))
				return alHead(xalParseU60Tok(txt, st, alLen(txt), 0, nil, nil))
			}
		} else {
			return -1
		}
	}()
	cg := xalCgLimits()
	return xalComputeDefaultWorkers(ncpu, avail, alHead(cg), alTail(cg))
}

// Deduplicate path list `xs` preserving first-seen order so `/usr/bin/stat` never stats shared ancestors repeatedly.
// local
func xalDedupPaths(xs XalStrlist, seen XalStrset, acc XalStrlist) XalStrlist {
	if (xs == nil) {
		return reverse(acc)
	} else {
		p := alHead(xs)
		if alHas(seen, p) {
			return xalDedupPaths(alTail(xs), seen, acc)
		} else {
			return xalDedupPaths(alTail(xs), alPut(seen, p, true), alCons(p, acc))
		}
	}
}

// Zip unique paths `ps` with their `/usr/bin/stat` output lines `ls` into a path -> line map.
// local
func xalZipStatMap(ps XalStrlist, ls XalStrlist, acc map[string]string) map[string]string {
	if ((ps == nil) || (ls == nil)) {
		return acc
	} else {
		return xalZipStatMap(alTail(ps), alTail(ls), alPut(acc, alHead(ps), alHead(ls)))
	}
}

// Reconstruct stat lines in exact `all-p` order from deduplicated map `smap` (nil if any lookup fails).
// local
func xalExpandStatLines(ps XalStrlist, smap map[string]string, acc XalStrlist) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		ln := smap[alHead(ps)]
		if (ln == nil) {
			return nil
		} else {
			return xalExpandStatLines(alTail(ps), smap, alCons(ln, acc))
		}
	}
}

// Zero-shell Linux fast-path preflight using one direct deduplicated `/usr/bin/stat` call (plus optional direct `mktemp -d` if `odir` is shared).
// Returns `(values status private-dir key-path secret stage-info comp-sfp)`.
// local
// !caps: (!fs-ro !exec !try)
func xalPreflightLinuxFast(cdirClean string, cdirR string, rawKd string, kdirR string, kfR string, odR string, compR any, me string) (any, any, any, any, any, any) {
	rd := xaTry(
		func() any {
			return sysReaddir(cdirR)
		},
	)
	badPfx := (((!(alEqual(cdirR, cdirClean))) && (!(xalPathSymlinkHit(cdirR) == nil))) ||
		(!(xalPathSymlinkHit(rawKd) == nil)) ||
		((!(alEqual(kdirR, rawKd))) && (!(xalPathSymlinkHit(kdirR) == nil))))
	if (alTruthy(badPfx) || (!(alEq(alAt(rd, 0), alSym("ok"))))) {
		return alSym("fallback"), nil, nil, nil, nil, nil
	} else {
		ents := alAt(rd, 1)
		needTmp, needOld := xalScanReapNeedsLoop(ents, nil, nil)
		if (alTruthy(needTmp) || alTruthy(needOld)) {
			return alSym("fallback"), nil, nil, nil, nil, nil
		} else {
			ancC := xalAncestorsList(cdirR, nil)
			ancK := xalAncestorsList(kdirR, nil)
			ancO := xalAncestorsList(odR, nil)
			epaths := xalJoinDirEntries(cdirR, ents, nil)
			hasC := (stringp(compR) && (alLen(compR) > 0))
			core := func() any { if alTruthy(hasC) { return []any{cdirR, kdirR, kfR, odR, compR} }; return []any{cdirR, kdirR, kfR, odR} }()
			allP := append(core, append(ancC, append(ancK, append(ancO, epaths))))
			uniqP := xalDedupPaths(allP, map[any]any{}, nil)
			ulines := xalStatLinuxBatched(uniqP, nil)
			lines := func() any { if (ulines == nil) { return nil }; return xalExpandStatLines(allP, xalZipStatMap(uniqP, ulines, map[any]any{}), nil) }()
			if (lines == nil) {
				return alSym("fallback"), nil, nil, nil, nil, nil
			} else {
				return xalPreflightLinuxVerify(
					cdirR,
					kfR,
					odR,
					me,
					hasC,
					xalListLen(ancC),
					xalListLen(ancK),
					xalListLen(ancO),
					lines,
				)
			}
		}
	}
}

// Combined fast-path preflight verifying cache-dir, key-file, cache entries, out-dir ancestors, and optional compiler stat fp.
// Uses direct zero-shell `/usr/bin/stat` on Linux and falls back to the portable POSIX shell script on macOS/reap/UPG cases.
// local
// !caps: (!fs-ro !exec !try)
func xalPreflightBuildEx(cacheDir any, outElf any, compR any) (any, any, any, any, any, any) {
	if ((cacheDir == nil) ||
		(alLen(cacheDir) == 0) ||
		alTruthy(xalHasBadCtrlP(cacheDir)) ||
		(!(xalPathSymlinkHit(cacheDir) == nil))) {
		return alSym("bad-cache"), nil, nil, nil, nil, nil
	} else {
		envBuf := xalReadProcEnv()
		cdirClean := xalStripTrailSlashes(cacheDir)
		cdirLst := xalLstatOrErr(cdirClean)
		if (envBuf == nil) {
			return alSym("fallback"), nil, nil, nil, nil, nil
		} else if (alEq(cdirLst, alSym("err")) || (alTruthy(cdirLst) && ((nth(2, cdirLst) & 61440) == 40960))) {
			return alSym("bad-cache"), nil, nil, nil, nil, nil
		} else {
			rawKf, _ := xalDefaultKeyFromEnv(envBuf)
			rawKd := func() any { if (alTruthy(rawKf) && (alLen(rawKf) > 1) && (alAt(rawKf, 0) == 47)) { return xalStripTrailSlashes(xalPathDirname(rawKf)) }; return nil }()
			rawOd := xalPathDirname(outElf)
			cdirR := func() any { if (alTruthy(cdirLst) && alTruthy(nth(3, cdirLst))) { return xalRealpathMissing(cdirClean) }; return nil }()
			kdLst := func() any { if alTruthy(rawKd) { return xalLstatQuiet(rawKd) }; return nil }()
			kdSym := alAnd(kdLst, func() any { return ((nth(2, kdLst) & 61440) == 40960) })
			kdirR := func() any { if (alTruthy(kdLst) && alTruthy(nth(3, kdLst)) && (!alTruthy(kdSym))) { return xalRealpathMissing(rawKd) }; return nil }()
			kfR := func() any { if alTruthy(kdirR) { return xalPathJoin(kdirR, xalPathBasename(rawKf)) }; return nil }()
			kfLst := func() any { if alTruthy(kfR) { return xalLstatQuiet(kfR) }; return nil }()
			odR := xalRealpathMissing(rawOd)
			odSt := func() any { if alTruthy(odR) { return xalStatQuiet(odR) }; return nil }()
			if alTruthy(kdSym) {
				return alSym("bad-key"), nil, nil, nil, nil, nil
			} else if ((cdirR == nil) ||
				(kdirR == nil) ||
				(kfR == nil) ||
				(kfLst == nil) ||
				(!((nth(2, kfLst) & 61440) == 32768)) ||
				(odR == nil) ||
				(odSt == nil) ||
				(!(alTruthy(nth(3, odSt))))) {
				return alSym("fallback"), nil, nil, nil, nil, nil
			} else {
				me := xalReadProcEuid()
				if stringp(me) {
					lst, ldir, lkp, lsec, lsinfo, lcfp := xalPreflightLinuxFast(cdirClean, cdirR, rawKd, kdirR, kfR, odR, compR, me)
					if (!(alEq(lst, alSym("fallback")))) {
						return lst, ldir, lkp, lsec, lsinfo, lcfp
					} else {
						return xalPreflightBuildSh(cdirClean, cdirR, rawKd, kdirR, kfR, odR)
					}
				} else {
					return xalPreflightBuildSh(cdirClean, cdirR, rawKd, kdirR, kfR, odR)
				}
			}
		}
	}
}

// Single-shell portable preflight fallback (used on macOS/BSD, UPG ancestors, reaping, or concurrent stat races).
// local
// !caps: (!fs-ro !exec !try)
func xalPreflightBuildSh(cdirClean string, cdirR string, rawKd string, kdirR string, kfR string, odR string) any {
	needTmp, needOld := xalCacheReapNeeds(cdirR)
	script := alCat("set -eu; umask 077; LC_ALL=C; export LC_ALL; ", "rc=$1; cdir=$2; rkd=$3; kdir=$4; kf=$5; odir=$6; ", xalBsdHostScript(), xalChkPfxScript(), xalShMeScript(), xalPgsafeDefsScript(), "chk_pfx \"$rc\" && { [ \"$rc\" = \"$cdir\" ] || chk_pfx \"$cdir\"; } || exit 11; ", "[ ! -L \"$rc\" ] && [ -d \"$cdir\" ] && [ ! -L \"$cdir\" ] || exit 11; ", "[ ! -L \"$rkd\" ] && [ -d \"$kdir\" ] && [ ! -L \"$kdir\" ] && [ -f \"$kf\" ] && [ ! -L \"$kf\" ] || exit 12; ", "[ -d \"$odir\" ] && [ ! -L \"$odir\" ] || exit 10; ", "set -- \"$cdir\" \"$kdir\" \"$kf\" \"$odir\"; ", "_n_c=0; _p=$cdir; while :; do set -- \"$@\" \"$_p\"; _n_c=$((_n_c+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; ", "_n_k=0; _p=$kdir; while :; do set -- \"$@\" \"$_p\"; _n_k=$((_n_k+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; ", "_n_o=0; _p=$odir; while :; do set -- \"$@\" \"$_p\"; _n_o=$((_n_o+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; ", "_n_e=0; _over=0; ", "for _e in \"$cdir\"/* \"$cdir\"/.[!.]* \"$cdir\"/..?*; do ", "case \"${_e##*/}\" in '*'|'.[!.]*'|'..?*') [ -e \"$_e\" ] || [ -L \"$_e\" ] || continue;; esac; ", "_n_e=$((_n_e+1)); if [ \"$_n_e\" -gt 200 ]; then _over=1; break; fi; ", "set -- \"$@\" \"$_e\"; done; ", "if [ \"$_over\" -eq 1 ]; then exit 10; fi; ", "_st=$(/usr/bin/stat -c '%u %a %h %F' -- \"$@\" 2>/dev/null) || exit 10; ", "_nl=$(printf '\\n_'); _nl=${_nl%_}; ", "_k=0; _e1=$((4+_n_c)); _e2=$((_e1+_n_k)); _e3=$((_e2+_n_o)); _ou=; _oa=; ", "chk_anc() { [ \"$_f\" = directory ] || exit $2; ", "[ \"$_u\" = \"$me\" ] || [ \"$_u\" = 0 ] || exit $2; ", "[ $((0$_a & 022)) -eq 0 ] || [ $((0$_a & 01000)) -ne 0 ] || pgsafe \"$1\" \"$_a\" || exit $2; }; ", "set -f; IFS=$_nl; for _ln in $_st; do _k=$((_k+1)); [ $# -gt 0 ] || exit 10; ", "_u=${_ln%% *}; _r=${_ln#* }; _a=${_r%% *}; _r=${_r#* }; _h=${_r%% *}; _f=${_r#* }; ", "if [ \"$_k\" -eq 1 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && { [ \"$_a\" = 700 ] || [ \"$_a\" = 2700 ]; } || exit 11; ", "elif [ \"$_k\" -eq 2 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] || exit 12; ", "elif [ \"$_k\" -eq 3 ]; then [ \"$_u\" = \"$me\" ] && [ $((0$_a & 077)) -eq 0 ] && [ \"$_h\" = 1 ] && ", "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 12; ", "elif [ \"$_k\" -eq 4 ]; then [ \"$_f\" = directory ] || exit 13; _ou=$_u; _oa=$_a; ", "elif [ \"$_k\" -le \"$_e1\" ]; then chk_anc \"$1\" 11; ", "elif [ \"$_k\" -le \"$_e2\" ]; then chk_anc \"$1\" 12; ", "elif [ \"$_k\" -le \"$_e3\" ]; then chk_anc \"$1\" 13; ", "else [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] && [ \"$_h\" = 1 ] && ", "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 11; fi; ", "shift; done; unset IFS; set +f; ", "[ \"$_k\" -eq $((_e3+_n_e)) ] && [ $# -eq 0 ] || exit 10; ", "directory=$cdir; ", func() any { if alTruthy(needTmp) { return xalReapStaleTmpsScript() }; return "" }(), func() any { if alTruthy(needOld) { return xalReapOldFormatScript() }; return "" }(), "if [ \"$_ou\" = \"$me\" ] && [ $((0$_oa & 022)) -eq 0 ]; then ", "printf 'P%s' \"$odir\"; ", "else _sd=$(/usr/bin/mktemp -d -- \"$odir/.alien-xao.XXXXXXXX\") || exit 13; printf 'S%s' \"$_sd\"; fi")
	res := sysExec([]any{"/bin/sh", "-c", script, "_", cdirClean, cdirR, rawKd, kdirR, kfR, odR}, "")
	rc := alHead(res)
	out := alHead(alTail(res))
	if (rc == 11) {
		return alValues(alSym("bad-cache"), nil, nil, nil, nil, nil)
	} else if (rc == 12) {
		return alValues(alSym("bad-key"), nil, nil, nil, nil, nil)
	} else if (rc == 13) {
		return alValues(alSym("bad-out"), nil, nil, nil, nil, nil)
	} else if ((!(rc == 0)) || (alLen(out) < 2)) {
		return alValues(alSym("fallback"), nil, nil, nil, nil, nil)
	} else {
		rawSec := xalReadInput(kfR)
		sec := func() any { if alTruthy(rawSec) { return xalTrimTrailLf(rawSec, alLen(rawSec)) }; return nil }()
		tag := alAt(out, 0)
		spath := alSub(out, 1, alLen(out))
		sinfo := func() any { if (tag == 80) { return []any{alSym("priv"), spath, ""} }; return []any{alSym("stage"), spath} }()
		if ((sec == nil) || (alLen(sec) < 32)) {
			xalCleanupStageInfo(sinfo)
			return alValues(alSym("bad-key"), nil, nil, nil, nil, nil)
		} else {
			return alValues(alSym("ok"), cdirR, kfR, sec, sinfo, nil)
		}
	}
}

// Single-shell/native combined fast-path preflight verifying cache-dir, key-file, cache entries, and out-dir ancestors.
// Returns (values status private-dir key-path secret stage-info) where status is 'ok, 'fallback, 'bad-cache, 'bad-key, or 'bad-out.
// !caps: (!fs-ro !exec !try)
func xalPreflightBuild(cacheDir any, outElf any) (any, any, any, any, any) {
	st, dir, kp, sec, sinfo, _ := xalPreflightBuildEx(cacheDir, outElf, nil)
	return st, dir, kp, sec, sinfo
}

// Diagnose a --cache-dir that exists but cannot be searched, or that sits below a directory that cannot be searched,
// returning a clear error string (nil when the directory is accessible or does not exist yet).
// !caps: (!fs-ro !try)
func xalCacheDirAccessErr(cacheDir string) any {
	c := xalStripTrailSlashes(cacheDir)
	st := xalLstatOrErr(c)
	if alEq(st, alSym("err")) {
		return alCat("Cannot access XAO cache directory (permission denied or not a directory): ", cacheDir)
	} else if (alTruthy(st) && alTruthy(nth(3, st)) && alEq(xalLstatOrErr(xalPathJoin(c, ".")), alSym("err"))) {
		return alCat("Cannot access XAO cache directory (permission denied): ", cacheDir)
	} else {
		return nil
	}
}

// Encode typechecking, verification, float contraction, `-O2`, `--acr`/`--acr-coop`, and AArch64 LSE into the cache key.
func xalCompilerBuildModeEx(tcMode string, verifyIr bool, fpc string, o2 bool, acrMode string, a64Lse string) string {
	m0 := xalCompilerBuildMode(tcMode, verifyIr, fpc)
	m1 := func() any { if alTruthy(o2) { return alCat(m0, "+O2") }; return m0 }()
	m2 := func() any {
		if alEqual(acrMode, "acr") {
			return alCat(m1, "+acr")
		} else if alEqual(acrMode, "acr-coop") {
			return alCat(m1, "+acr-coop")
		} else {
			return m1
		}
	}()
	return xalCompilerBuildModeLse(m2, a64Lse)
}

// Detect the `+O2` optimization suffix in a compiler build mode.
func xalO2ModeP(mode string) bool {
	return (stringFind(mode, "+O2", 0) >= 0)
}

// Recover the ACR runtime mode (`"acr-coop"`, `"acr"`, or `""`) from a compiler build mode.
func xalAcrModeOf(mode string) string {
	if (stringFind(mode, "+acr-coop", 0) >= 0) {
		return "acr-coop"
	} else if (stringFind(mode, "+acr", 0) >= 0) {
		return "acr"
	} else {
		return ""
	}
}

// Recover the AArch64 LSE override flag (`"--no-a64-lse"`, `"--a64-lse"`, or `nil`) from a compiler build mode.
// local
func xalA64LseDdFlag(mode string) any {
	if (stringFind(mode, "+no-a64-lse", 0) >= 0) {
		return "--no-a64-lse"
	} else if (stringFind(mode, "+a64-lse", 0) >= 0) {
		return "--a64-lse"
	} else {
		return nil
	}
}

// Recover the AArch64 dotprod override flag (`"--no-a64-dotprod"`, `"--a64-dotprod"`, or `nil`) from a build mode.
// local
func xalA64DpDdFlag(mode string) any {
	if (stringFind(mode, "+no-a64-dotprod", 0) >= 0) {
		return "--no-a64-dotprod"
	} else if (stringFind(mode, "+a64-dotprod", 0) >= 0) {
		return "--a64-dotprod"
	} else {
		return nil
	}
}

// Compiler flags after `--` forwarded to user and stdlib compilation jobs (`--verify-ir` first for `xa-cli-verify-ir-p`).
func xalBuildDdFlagsExt(mode string) XalStrlist {
	acr := xalAcrModeOf(mode)
	lse := xalA64LseDdFlag(mode)
	dp := xalA64DpDdFlag(mode)
	return append(
		func() any { if alTruthy(xalVerifyIrModeP(mode)) { return []any{"--verify-ir"} }; return nil }(),
		append(
			func() any { if (stringFind(mode, "+fp-contract=fast", 0) >= 0) { return []any{"--fp-contract=fast"} }; return nil }(),
			append(
				func() any { if alTruthy(xalO2ModeP(mode)) { return []any{"-O2"} }; return nil }(),
				append(
					func() any {
						if alEqual(acr, "acr") {
							return []any{"--acr"}
						} else if alEqual(acr, "acr-coop") {
							return []any{"--acr-coop"}
						} else {
							return nil
						}
					}(),
					append(
						func() any { if alTruthy(lse) { return []any{lse} }; return nil }(),
						func() any { if alTruthy(dp) { return []any{dp} }; return nil }(),
					),
				),
			),
		),
	)
}

// Derive the exact compiler cache key directly from a 32-byte raw SHA-256 digest (identical to `xal-compiler-cache-key-tc`).
// local
func xalCompilerCacheKeySha(target string, tcMode string, rawSha string) string {
	if ((tcMode == nil) || alEqual(tcMode, "")) {
		return xalHash16Multi([]any{xalCacheFormatVer(), target, rawSha})
	} else {
		return xalHash16Multi([]any{xalCacheFormatVer(), target, alCat("tc:", tcMode), rawSha})
	}
}

// Query one Linux path's `dev:ino:size:mtime_ns:ctime_ns:mode_hex` stat fingerprint via direct `/usr/bin/stat`, or nil.
// local
// !caps: (!fs-ro !exec !try)
func xalStatFpOne(path string) any {
	ex := sysExec([]any{"/usr/bin/stat", "-c", "%d:%i:%s:%y:%z:%f", "--", path}, "")
	if (alHead(ex) == 0) {
		out := alHead(alTail(ex))
		s := xalTrimTrailLf(out, alLen(out))
		if (alLen(s) > 0) {
			return s
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Resolve the compiler's 32-byte raw SHA-256 digest via an HMAC-authenticated sidecar keyed by `(canon-path, stat-fp)`
// to avoid re-reading and hashing the 32 MiB compiler binary on warm links; returns `(values raw-sha bytes-or-nil err)`.
// local
// !caps: (!io !fs !try)
func xalResolveCompSha(cacheDir string, secret string, compilerBin string, compR any, compSfp any) (any, any, any) {
	compSt0 := func() any { if stringp(compR) { return xalStatQuiet(compR) }; return nil }()
	canFp := (stringp(compR) && stringp(compSfp) && (!(compSt0 == nil)))
	fpPath := func() any {
		if alTruthy(canFp) {
			return xalPathJoin(
				cacheDir,
				alCat("_compfp_", xalHash16Multi([]any{"comp-fp-v1", compR, compSfp}), ".fp"),
			)
		} else {
			return nil
		}
	}()
	hit := func() any { if alTruthy(fpPath) { return xalReadAuthentic(secret, fpPath) }; return nil }()
	if (stringp(hit) && (alLen(hit) == 32) && alEqual(compSt0, xalStatQuiet(compR))) {
		return hit, nil, nil
	} else {
		bytes := xalReadInput(compilerBin)
		if (bytes == nil) {
			return nil, nil, alCat("Cannot read native compiler: ", compilerBin)
		} else {
			rawSha := sha256(bytes)
			if (alTruthy(fpPath) && alEqual(compSt0, xalStatQuiet(compR))) {
				_w := xaTry(
					func() any {
						return xalAtomicWriteAuth(secret, rawSha, fpPath, 384, "cfp")
					},
				)
				_ = nil
			}
			return rawSha, bytes, nil
		}
	}
}

// Cache key for `_runtime_acr_<sha>.xao2`: keyed per compiler binary and target so one ACR runtime serves all modes.
func xalRtAcrKey(target string, compKey string, compBytesOrSha any) string {
	if (stringp(compBytesOrSha) && (alLen(compBytesOrSha) == 32)) {
		return xalHash16Multi([]any{xalCacheFormatVer(), target, "acr-rt1", compBytesOrSha})
	} else if stringp(compBytesOrSha) {
		return xalHash16Multi([]any{xalCacheFormatVer(), target, "acr-rt1", sha256(compBytesOrSha)})
	} else {
		return compKey
	}
}

// Probe before using the post-delimiter flag that older compilers would silently ignore.
// local
// !caps: !exec
func xalCompilerVerifyIrP(compiler string) bool {
	r := sysExec([]any{compiler, "--call", "xa-cli-verify-ir-p", "--", "--verify-ir"}, "")
	return ((alHead(r) == 0) && alEqual(nth(1, r), "t\n"))
}

// Build with a compiler mode that encodes typechecking and optional IR verification for the cache.
// !caps: (!io !fs !exec !actors !try)
func xalBuildManifestTargetTc(manifestPath any, outElf any, compilerBin any, cacheDir any, wbPair any, target any, tcMode any) any {
	ntgt := xalNormTarget(func() any { if ((target == nil) || alEqual(target, "")) { return "x86_64-linux" }; return target }())
	tcm := func() any { if ((tcMode == nil) || alEqual(tcMode, "")) { return "" }; return tcMode }()
	cacc := func() any { if ((cacheDir == nil) || alEqual(cacheDir, "")) { return nil }; return xalCacheDirAccessErr(cacheDir) }()
	if (ntgt == nil) {
		return alValues(nil, alCat("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): ", target))
	} else if alTruthy(cacc) {
		return alValues(nil, cacc)
	} else {
		compSt := xalStatQuiet(compilerBin)
		compReg := alAnd(
			compSt,
			func() any {
				return ((!(alTruthy(nth(3, compSt)))) && ((nth(2, compSt) & 61440) == 32768))
			},
		)
		compR := func() any { if alTruthy(compReg) { return xalRealpathMissing(compilerBin) }; return nil }()
		if (!alTruthy(compReg)) {
			return alValues(nil, alCat("Cannot read native compiler: ", compilerBin))
		} else {
			prePlan := xalPathJoin(cacheDir, xalPlanFileNameFor(ntgt))
			calias, cerr := xalOutputCacheAlias(outElf, cacheDir, nil, prePlan, nil)
			if alTruthy(cerr) {
				return alValues(nil, cerr)
			} else if alTruthy(calias) {
				return alValues(nil, calias)
			} else {
				upaths, merr := xalReadManifest(manifestPath)
				ialias, ierr := func() any { if (!alTruthy(merr)) { return xalOutputInputAlias(outElf, alCons(compilerBin, alCons(manifestPath, upaths))) }; return alValues(nil, nil) }()
				if alTruthy(merr) {
					return alValues(nil, merr)
				} else if alTruthy(ierr) {
					return alValues(nil, ierr)
				} else if alTruthy(ialias) {
					return alValues(nil, alCat("XAO output aliases a build input: ", ialias))
				} else {
					pstat, pdir, kp, sec, sinfo, compSfp := xalPreflightBuildEx(cacheDir, outElf, compR)
					if alEq(pstat, alSym("bad-cache")) {
						return alValues(nil, "XAO cache must be a private, user-owned directory containing regular cache files")
					} else if alEq(pstat, alSym("bad-key")) {
						return alValues(nil, "Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory)")
					} else if alEq(pstat, alSym("bad-out")) {
						return alValues(nil, "Cannot stage XAO output under an untrusted or inaccessible directory")
					} else if alEq(pstat, alSym("ok")) {
						rawSha, bytes, rerr := xalResolveCompSha(pdir, sec, compilerBin, compR, compSfp)
						if alTruthy(rerr) {
							return xalFailStaged(sinfo, rerr)
						} else {
							key := xalCompilerCacheKeySha(ntgt, tcm, rawSha)
							sdir := func() any { if (alTruthy(sinfo) && alEq(alAt(sinfo, 0), alSym("stage"))) { return alAt(sinfo, 1) }; return nil }()
							needBytes := alOr(
								(!(alEqual(ntgt, "x86_64-linux") || alEqual(ntgt, "aarch64-linux"))),
								func() any {
									return xalDbgModeP(tcm)
								},
							)
							effBytes := func() any { if (alTruthy(needBytes) && (bytes == nil)) { return xalReadInput(compilerBin) }; return bytes }()
							if (alTruthy(needBytes) && (effBytes == nil)) {
								return xalFailStaged(sinfo, alCat("Cannot read native compiler: ", compilerBin))
							} else {
								return xalBuildManifestPrivate(
									manifestPath,
									outElf,
									[]any{nil, key, compilerBin, sec, ntgt, kp, sdir, effBytes, sinfo, upaths, tcm, rawSha},
									pdir,
									wbPair,
								)
							}
						}
					} else {
						bytes := xalReadInput(compilerBin)
						if (bytes == nil) {
							return alValues(nil, alCat("Cannot read native compiler: ", compilerBin))
						} else {
							privateDir := xalPrepareCacheDir(cacheDir)
							if (privateDir == nil) {
								return alValues(nil, "XAO cache must be a private, user-owned directory containing regular cache files")
							} else {
								secret, keyPath, serr := xalResolveCacheSecretWithPath()
								if alTruthy(serr) {
									return alValues(nil, serr)
								} else {
									rawSha := sha256(bytes)
									key := xalCompilerCacheKeySha(ntgt, tcm, rawSha)
									return xalBuildManifestPrivate(
										manifestPath,
										outElf,
										[]any{nil, key, compilerBin, secret, ntgt, keyPath, nil, bytes, nil, upaths, tcm, rawSha},
										privateDir,
										wbPair,
									)
								}
							}
						}
					}
				}
			}
		}
	}
}

// Top-level incremental manifest builder defaulting to normal typechecking.
// !caps: (!io !fs !exec !actors !try)
func xalBuildManifestTarget(manifestPath any, outElf any, compilerBin any, cacheDir any, wbPair any, target any) any {
	return xalBuildManifestTargetTc(manifestPath, outElf, compilerBin, cacheDir, wbPair, target, "")
}

// Dedicated background actor compiling _runtime.xao2 concurrently with macro expansion, signature scanning, and _stdlib.
// !caps: (!io !fs !exec !actors !try)
func xalRtCompileWorker(parent AlPid[any], job []any) any {
	err := xalExecCompileJob(job)
	return send(parent, []any{alSym("rt-done"), self(), err})
}

// Wait for the background _runtime compilation actor (if spawned) and return its error status.
// !caps: !actors
func xalJoinRtActor(rtPid any) any {
	if (rtPid == nil) {
		return nil
	} else {
		__xar_msg := alRecv() // recv-match
		if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 3) && (alAt(__xar_msg, 0) == alSym("rt-done")) && true && true) {
			pid := alAt(__xar_msg, 1)
			_ = pid
			err := alAt(__xar_msg, 2)
			_ = err
			if alEqual(pid, rtPid) {
				return err
			}
		}
		return nil
	}
}

// Execute the full incremental cache-miss pipeline: macro expansion, XSG8 sig scan, overlapped _stdlib + XIF1 interfaces, and parallel user .xao2 builds.
// !caps: (!io !fs !exec !actors !try)
func xalIncrPipeline(userPaths any, fstats any, srcMap any, rtX2 any, rtHit any, rtRaw any, rtSeqJob any, manifestPath any, outElf any, compilerBin any, compKey any, compilerLabel any, secret any, target any, isA64 any, cacheDir any, nw any, bssSize any, tScan0 any, tcMode any) any {
	return xalLetChain(
		xalPipeFail(),
		nUser(xalListLen(userPaths))(
			bindOk(
				effPaths(effFstats, effSrcMap, preTxt, xmeMowners, xmeIowners, macErr),
				xalPrepareMacroFstatsWith(userPaths, fstats, srcMap, compKey, cacheDir, compilerBin, secret, nw),
			),
			sigCachePath(xalPathJoin(cacheDir, xalSigFileNameFor(target))),
			sigCache0(xalLoadSigCache(secret, sigCachePath)),
			func() any {
				_, _, _, _ = xalPrepAllSources(userPaths, effFstats, sigCache0)
				return nil
			}(),
			missMap(xalRunScanMissesWith(misses, nw, effSrcMap)),
			changed(xalFirstMissingScan(misses, missMap)),
			failWhen(changed, alCat("Source changed during XAO build: ", changed)),
			func() any {
				_, _, _ = xalMergeAllSummaries(userPaths, hitMap, missMap, sigCache0)
				return nil
			}(),
			_sv(func() any { if (!(misses == nil)) { return xalSaveSigCache(secret, sigCachePath, sigCache1) }; return nil }()),
			includeStdlib((!alTruthy(hasStdParse))),
			scanNs(alWrap((sysTimeNs() - tScan0))),
			tComp0(sysTimeNs()),
			stdX2(xalPathJoin(cacheDir, alCat("_stdlib_", compKey, ".xao2"))),
			stdRaw0(func() any { if alTruthy(includeStdlib) { return xalReadAuthentic(secret, stdX2) }; return nil }()),
			stdHit(func() any { if alTruthy(includeStdlib) { return (!(stdRaw0 == nil)) }; return true }()),
			stdEntry(
				func() any {
					if alEqual(target, "aarch64-linux") {
						return "xa-compile-stdlib-xao-a64"
					} else {
						return "xa-compile-stdlib-xao-air-x64"
					}
				}(),
			),
			bj0(func() any { if (alTruthy(includeStdlib) && (!alTruthy(stdHit))) { return []any{[]any{alSym("base"), compilerBin, stdEntry, "_stdlib", cacheDir, stdX2, 500000, secret, tcMode}} }; return nil }()),
			baseJobs(func() any { if alTruthy(rtSeqJob) { return alCons(rtSeqJob, bj0) }; return bj0 }()),
			func() any {
				_, _ = xalXifCollectLoopWith(
				userPaths,
				effPaths,
				hashes,
				sizes,
				0,
				compKey,
				cacheDir,
				compilerBin,
				secret,
				effSrcMap,
				nil,
				nil,
			)
				return nil
			}(),
			failIf(xalRunCompileJobs(append(baseJobs, xifJobs), nw)),
			stdRaw(func() any { if (alTruthy(includeStdlib) && (stdRaw0 == nil)) { return xalReadAuthentic(secret, stdX2) }; return stdRaw0 }()),
			bindOk(
				stdObj(serr),
				func() any { if alTruthy(includeStdlib) { return func() any { if (stdRaw == nil) { return alValues(nil, alCat("Missing or unauthenticated XAO2 cache file: ", stdX2)) }; return xalDecodeXao2Safe(stdRaw) }() }; return alValues(nil, nil) }(),
			),
			gmap0(
				func() any {
					if alTruthy(includeStdlib) {
						eb := alAt(stdObj, 14)
						return xalSeedStdlibSigs(eb, 0, alLen(eb), map[any]any{})
					} else {
						return map[any]any{}
					}
				}(),
			),
			umap0(func() any { if alTruthy(includeStdlib) { return xalUnpackU64Map(alAt(stdObj, 16)) }; return map[any]any{} }()),
			cmap0(func() any { if alTruthy(includeStdlib) { return xalUnpackU64Map(alAt(stdObj, 18)) }; return map[any]any{} }()),
			func() any {
				_, _, _ = xalMergeAllSigs(sums, gmap0, umap0, cmap0)
				return nil
			}(),
			bindOk(imap0(lerr), xalXifLoadAll(xifXps, secret, 0, map[any]any{})),
			failIf(
				alOr(
					xalXifDupCheck(0, alLen(xifXps), imap0, userPaths, map[any]any{}),
					func() any {
						return func() any {
							if alTruthy(xalXifAnyTraitP(0, alLen(xifXps), imap0)) {
								nU := alLen(xifXps)
								modExps := xalPreludeModExports(preTxt, xalImapModExports(0, nU, imap0, map[any]any{}))
								mowners := xalMergeOwnerMap(
									xmeMowners,
									xalPreludeMacroOwners(preTxt, nUser, xalMacroOwnerMap(userPaths, 0, map[any]any{})),
								)
								iowners := xalMergeOwnerMap(xmeIowners, xalImportOwnerMap(userPaths, modExps, 0, map[any]any{}))
								sowners := xalScopeOwnerMap(userPaths, modExps, 0, map[any]any{})
								return xalXifTraitCollideCheckWith(imap0, sums, nU, userPaths, mowners, iowners, sowners)
							} else {
								return nil
							}
						}()
					},
				),
			),
			bindOk(
				imap(rerr),
				xalXifRefine(
					imap0,
					xalXifContext(imap0, nUser, map[any]any{}),
					sums,
					userPaths,
					effPaths,
					hashes,
					sizes,
					compKey,
					cacheDir,
					compilerBin,
					secret,
					effSrcMap,
					nw,
				),
			),
			sovr(xalStdlibOverrides(sums, gmap0, map[any]any{})),
			ictx(
				xalXifWithPins(
					xalXifContext(imap, nUser, xalSigStdlibOverrides(0, nUser, imap, gmap0, sovr)),
					xalDbasePins(imap0, nUser),
				),
			),
			func() any {
				_, _, _ = xalSigOverrideSigs(
				mapKeys(alAt(ictx, 2)),
				alAt(ictx, 2),
				alAt(ictx, 4),
				sovr,
				xalXifSeedGmap(mapKeys(alAt(ictx, 2)), alAt(ictx, 2), gmap1),
				umap,
				cmap,
			)
				return nil
			}(),
			cmap2(xalXifSeedImplCaps(mapKeys(alAt(ictx, 2)), alAt(ictx, 2), cmap1)),
			raws0(
				func() any {
					m0 := func() any { if alTruthy(rtRaw) { return alPut(map[any]any{}, rtX2, rtRaw) }; return map[any]any{} }()
					if alTruthy(stdRaw) {
						return alPut(m0, stdX2, stdRaw)
					} else {
						return m0
					}
				}(),
			),
			func() any {
				_, _, _, _, _ = xalPlanAllObjs(
				userPaths,
				effPaths,
				hashes,
				sizes,
				sums,
				[]any{compilerBin, compKey, cacheDir, gmap, umap2, cmap2, secret, ictx, alCons(target, tcMode)},
				raws0,
			)
				return nil
			}(),
			failIf(xalRunCompileJobs(compJobs, nw)),
			allX2s(alCons(rtX2, func() any { if alTruthy(includeStdlib) { return alCons(stdX2, userX2s) }; return userX2s }())),
			btot(alWrap((1 + func() any { if alTruthy(includeStdlib) { return 1 }; return 0 }()))),
			bhits(alWrap((func() any { if alTruthy(rtHit) { return 1 }; return 0 }() + func() any { if (alTruthy(includeStdlib) && alTruthy(stdHit)) { return 1 }; return 0 }()))),
			hits(alWrap((bhits + uhits))),
			missesTot(alWrap((alWrap((btot - bhits)) + umisses))),
			meta(
				[]any{
					outElf,
					manifestPath,
					compilerLabel,
					cacheDir,
					nUser,
					includeStdlib,
					hits,
					missesTot,
					uhits,
					umisses,
					rtHit,
					stdHit,
					nw,
					bssSize,
					secret,
				},
			),
		),
		[]any{allX2s, meta, scanNs, tComp0, nil, rawsMap},
	)
}

// Wrap an incremental-pipeline error in its 6-slot result vector `#(nil nil 0 0 err nil)`.
// local
func xalPipeFail(err any) []any {
	return []any{nil, nil, 0, 0, err, nil}
}

// Validate target/mode flags (`-O2` works on x86_64-linux and aarch64-linux; `--acr` is x86_64-linux only)
// and probe the exact compiler snapshot before enabling verified jobs.
// !caps: (!io !fs !exec !actors !try)
func xalRunMissBuild(userPaths any, fstats any, srcMap any, mkey any, planPath any, manifestPath any, outElf any, compilerBin any, compBytes any, compKey any, compilerLabel any, secret any, target any, isA64 any, cacheDir any, nw any, bssSize any, tTot0 any, tScan0 any, stageInfo any, tcMode any) any {
	if (alTruthy(isA64) && (!(alEqual(xalAcrModeOf(tcMode), "")))) {
		return xalFailStaged(
			stageInfo,
			"--acr / --acr-coop in alien-link is currently supported for x86_64-linux only",
		)
	} else if (alTruthy(xalVerifyIrModeP(tcMode)) && (!alTruthy(xalCompilerVerifyIrP(compilerBin)))) {
		return xalFailStaged(stageInfo, "Compiler does not support --verify-ir")
	} else {
		return xalRunMissBuildChecked(
			userPaths,
			fstats,
			srcMap,
			mkey,
			planPath,
			manifestPath,
			outElf,
			compilerBin,
			compBytes,
			compKey,
			compilerLabel,
			secret,
			target,
			isA64,
			cacheDir,
			nw,
			bssSize,
			tTot0,
			tScan0,
			stageInfo,
			tcMode,
		)
	}
}

// Execute the object pipeline with the accepted compiler and save the authenticated plan.
// local
// !caps: (!io !fs !exec !actors !try)
func xalRunMissBuildChecked(userPaths any, fstats any, srcMap any, mkey any, planPath any, manifestPath any, outElf any, compilerBin any, compBytes any, compKey any, compilerLabel any, secret any, target any, isA64 any, cacheDir any, nw any, bssSize any, tTot0 any, tScan0 any, stageInfo any, tcMode any) any {
	acrP := (!(alEqual(xalAcrModeOf(tcMode), "")))
	rtX2 := func() any { if alTruthy(acrP) { return xalPathJoin(cacheDir, alCat("_runtime_acr_", xalRtAcrKey(target, compKey, compBytes), ".xao2")) }; return xalPathJoin(cacheDir, alCat("_runtime_", compKey, ".xao2")) }()
	rtRaw := xalReadAuthentic(secret, rtX2)
	rtHit := (!(rtRaw == nil))
	rtEntry := func() any {
		if alEqual(target, "aarch64-linux") {
			return "xa-compile-rt-xao-a64"
		} else if alTruthy(acrP) {
			return "xa-compile-rt-acr-xao-air-x64"
		} else {
			return "xa-compile-rt-xao-air-x64"
		}
	}()
	rtBmode := func() any {
		if alTruthy(isA64) {
			m0 := func() any {
				if (stringFind(tcMode, "+no-a64-lse", 0) >= 0) {
					return "+no-a64-lse"
				} else if (stringFind(tcMode, "+a64-lse", 0) >= 0) {
					return "+a64-lse"
				} else {
					return ""
				}
			}()
			m1 := func() any {
				if (stringFind(tcMode, "+no-a64-dotprod", 0) >= 0) {
					return alCat(m0, "+no-a64-dotprod")
				} else if (stringFind(tcMode, "+a64-dotprod", 0) >= 0) {
					return alCat(m0, "+a64-dotprod")
				} else {
					return m0
				}
			}()
			if alEqual(m1, "") {
				return nil
			} else {
				return m1
			}
		} else {
			return nil
		}
	}()
	rtJob := func() any {
		if (!alTruthy(rtHit)) {
			if alTruthy(rtBmode) {
				return []any{
					alSym("base"),
					compilerBin,
					rtEntry,
					func() any { if alTruthy(acrP) { return "_runtime_acr" }; return "_runtime" }(),
					cacheDir,
					rtX2,
					200000,
					secret,
					rtBmode,
				}
			} else {
				return []any{
					alSym("base"),
					compilerBin,
					rtEntry,
					func() any { if alTruthy(acrP) { return "_runtime_acr" }; return "_runtime" }(),
					cacheDir,
					rtX2,
					200000,
					secret,
				}
			}
		} else {
			return nil
		}
	}()
	rtPid := func() any { if (alTruthy(rtJob) && (nw > 1)) { return spawn(xalRtCompileWorker, []any{self(), rtJob}) }; return nil }()
	rtSeqJob := func() any { if (alTruthy(rtJob) && (nw <= 1)) { return rtJob }; return nil }()
	pres := xalT21aRunPipe(
		func() any {
			return xalIncrPipeline(
				userPaths,
				fstats,
				srcMap,
				rtX2,
				rtHit,
				rtRaw,
				rtSeqJob,
				manifestPath,
				outElf,
				compilerBin,
				compKey,
				compilerLabel,
				secret,
				target,
				isA64,
				cacheDir,
				nw,
				bssSize,
				tScan0,
				tcMode,
			)
		},
	)
	rtErr := xalJoinRtActor(rtPid)
	pipeErr := alAt(pres, 4)
	if alTruthy(pipeErr) {
		return xalFailStaged(stageInfo, pipeErr)
	} else if alTruthy(rtErr) {
		return xalFailStaged(stageInfo, rtErr)
	} else {
		allX2s := alAt(pres, 0)
		meta := alAt(pres, 1)
		scanNs := alAt(pres, 2)
		compNs := alWrap((sysTimeNs() - alAt(pres, 3)))
		rawsMap := alAt(pres, 5)
		_sp := xalSavePlan(secret, planPath, mkey, alAt(meta, 5), allX2s)
		return xalFinishBuildStaged(allX2s, nil, rawsMap, meta, tTot0, scanNs, compNs, stageInfo)
	}
}

// Ensure a bit-for-bit verified content-addressed compiler snapshot exists in the private 0700 cache-dir (mode 0700).
// !caps: (!io !fs !try)
func xalEnsureCachedCompilerSnap(cacheDir any, compKey any, compBytes any) any {
	snap := xalPathJoin(cacheDir, alCat("_compiler_", compKey, ".bin"))
	st := xalLstatQuiet(snap)
	if (alTruthy(st) &&
		((nth(2, st) & 61440) == 32768) &&
		(alHead(st) == alLen(compBytes)) &&
		(!((nth(2, st) & 64) == 0)) &&
		alTruthy(func() any {
			existing := xalReadInput(snap)
			return alAnd(existing, func() any { return alEqual(existing, compBytes) })
		}())) {
		return snap
	} else {
		wr := xaTry(
			func() any {
				return xalAtomicWrite(compBytes, snap, 448, "comp")
			},
		)
		if (alEq(alAt(wr, 0), alSym("ok")) && alTruthy(alAt(wr, 1))) {
			return snap
		} else {
			return nil
		}
	}
}

// Verify or materialize `_compiler_<comp-key>.bin` using an HMAC-authenticated stat sidecar so incremental builds
// skip re-reading and byte-comparing 65 MiB of compiler+snapshot bytes on every miss.
// local
// !caps: (!io !fs !exec !try)
func xalEnsureCachedCompilerSnapFast(cacheDir any, secret any, compKey any, compilerLabel any, compBytes any, compRawSha any) (any, any) {
	snap := xalPathJoin(cacheDir, alCat("_compiler_", compKey, ".bin"))
	sfpPath := xalPathJoin(cacheDir, alCat("_compfp_snap_", compKey, ".fp"))
	st := xalLstatQuiet(snap)
	snapOk := alAnd(
		st,
		func() any {
			return (((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 64) == 0)))
		},
	)
	auth := func() any { if (alTruthy(snapOk) && stringp(compRawSha) && (alLen(compRawSha) == 32)) { return xalReadAuthentic(secret, sfpPath) }; return nil }()
	liveSfp := func() any { if stringp(auth) { return xalStatFpOne(snap) }; return nil }()
	if (stringp(liveSfp) &&
		alEqual(auth, alCat(liveSfp, "\n", compRawSha)) &&
		alEqual(st, xalLstatQuiet(snap))) {
		return snap, compBytes
	} else {
		bytes := alOr(compBytes, func() any { return xalReadInput(compilerLabel) })
		if ((bytes == nil) ||
			(stringp(compRawSha) && (alLen(compRawSha) == 32) && (!(alEqual(sha256(bytes), compRawSha))))) {
			return nil, nil
		} else {
			s := xalEnsureCachedCompilerSnap(cacheDir, compKey, bytes)
			if (stringp(s) && stringp(compRawSha) && (alLen(compRawSha) == 32)) {
				st2 := xalLstatQuiet(s)
				sfp2 := xalStatFpOne(s)
				if (stringp(sfp2) && alTruthy(st2) && alEqual(st2, xalLstatQuiet(s))) {
					_w := xaTry(
						func() any {
							return xalAtomicWriteAuth(secret, alCat(sfp2, "\n", compRawSha), sfpPath, 384, "sfp")
						},
					)
					_ = nil
				}
			}
			return s, bytes
		}
	}
}

// Materialize the in-memory compiler bytes into a persistent content-addressed cache snapshot (or staging fallback) on plan miss, then run the build.
// !caps: (!io !fs !exec !actors !try)
func xalRunMissWithCompiler(userPaths any, fstats any, srcMap any, mkey any, planPath any, manifestPath any, outElf any, compilerBin any, compBytes any, compKey any, compilerLabel any, secret any, target any, isA64 any, cacheDir any, nw any, bssSize any, tTot0 any, tScan0 any, stageInfo any, tcMode any, compRawSha any) any {
	if (!(compilerBin == nil)) {
		return xalRunMissBuild(
			userPaths,
			fstats,
			srcMap,
			mkey,
			planPath,
			manifestPath,
			outElf,
			compilerBin,
			alOr(compRawSha, func() any { return compBytes }),
			compKey,
			compilerLabel,
			secret,
			target,
			isA64,
			cacheDir,
			nw,
			bssSize,
			tTot0,
			tScan0,
			stageInfo,
			tcMode,
		)
	} else if ((compBytes == nil) && (compRawSha == nil)) {
		return xalFailStaged(stageInfo, "Cannot write the native compiler snapshot")
	} else {
		cachedSnap, effBytes := xalEnsureCachedCompilerSnapFast(cacheDir, secret, compKey, compilerLabel, compBytes, compRawSha)
		if alTruthy(cachedSnap) {
			return xalRunMissBuild(
				userPaths,
				fstats,
				srcMap,
				mkey,
				planPath,
				manifestPath,
				outElf,
				cachedSnap,
				alOr(compRawSha, func() any { return effBytes }),
				compKey,
				compilerLabel,
				secret,
				target,
				isA64,
				cacheDir,
				nw,
				bssSize,
				tTot0,
				tScan0,
				stageInfo,
				tcMode,
			)
		} else {
			bytes0 := alOr(effBytes, func() any { return xalReadInput(compilerLabel) })
			bytes := func() any {
				if (stringp(bytes0) &&
					stringp(compRawSha) &&
					(alLen(compRawSha) == 32) &&
					(!(alEqual(sha256(bytes0), compRawSha)))) {
					return nil
				} else {
					return bytes0
				}
			}()
			if (bytes == nil) {
				return xalFailStaged(stageInfo, "Native compiler changed during the XAO build; rerun alien-link")
			} else {
				dir, err := xalOutputStaging(outElf)
				if alTruthy(err) {
					return xalFailStaged(stageInfo, err)
				} else {
					snapshot := xalPathJoin(dir, "compiler")
					written := xaTry(
						func() any {
							return bytesWriteFile(bytes, snapshot, 448)
						},
					)
					if alEq(alAt(written, 0), alSym("ok")) {
						stats, buildErr := xalRunMissBuild(
	userPaths,
	fstats,
	srcMap,
	mkey,
	planPath,
	manifestPath,
	outElf,
	snapshot,
	alOr(compRawSha, func() any { return bytes }),
	compKey,
	compilerLabel,
	secret,
	target,
	isA64,
	cacheDir,
	nw,
	bssSize,
	tTot0,
	tScan0,
	stageInfo,
	tcMode,
)
						xalRmTempDir(dir)
						return alValues(stats, buildErr)
					} else {
						xalRmTempDir(dir)
						xalCleanupStageInfo(stageInfo)
						return alValues(nil, "Cannot write the native compiler snapshot")
					}
				}
			}
		}
	}
}

// Run an incremental manifest build using a private compiler snapshot (lazy on plan hit), checking aliases, trying the XPL2 plan fast path, and linking.
// !caps: (!io !fs !exec !actors !try)
func xalBuildManifestPrivate(manifestPath string, outElf string, compiler []any, cacheDir string, wbPair XalIntpair) any {
	workers := alHead(wbPair)
	bssSize := alTail(wbPair)
	tTot0 := sysTimeNs()
	compilerBin := alAt(compiler, 0)
	compKey := alAt(compiler, 1)
	compilerLabel := alAt(compiler, 2)
	secret := alAt(compiler, 3)
	rawTarget := alVecGetOr(compiler, 4, "x86_64-linux")
	keyPath := alVecGetOr(compiler, 5, nil)
	stagingDir := alVecGetOr(compiler, 6, nil)
	compBytes := alVecGetOr(compiler, 7, nil)
	stageInfo := alVecGetOr(compiler, 8, nil)
	preUpaths := alVecGetOr(compiler, 9, nil)
	tcMode := alVecGetOr(compiler, 10, "")
	compRawSha := alVecGetOr(compiler, 11, nil)
	target := xalNormTarget(func() any { if ((rawTarget == nil) || alEqual(rawTarget, "")) { return "x86_64-linux" }; return rawTarget }())
	isA64 := alEqual(target, "aarch64-linux")
	if (target == nil) {
		return xalFailStaged(
			stageInfo,
			alCat("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): ", rawTarget),
		)
	} else if ((workers < 0) || (workers > 64)) {
		return xalFailStaged(stageInfo, "Invalid workers (must be 0..64)")
	} else if ((bssSize < 0) || (bssSize > 268435456)) {
		return xalFailStaged(stageInfo, "Invalid bss-size (must be 0..268435456)")
	} else if alEqual(target, "aarch64-apple-darwin") {
		return xalBuildMachoManifest(manifestPath, outElf, compiler, cacheDir, wbPair, tTot0)
	} else if (alEqual(target, "aarch64-apple-ios") ||
		alEqual(target, "aarch64-apple-ios-sim") ||
		alEqual(target, "x86_64-pc-windows-msvc")) {
		return xalBuildExtTargetManifest(target, manifestPath, outElf, compiler, cacheDir, wbPair, tTot0)
	} else if alTruthy(xalDbgModeP(tcMode)) {
		return xalBuildLinuxDbgManifest(target, manifestPath, outElf, compiler, cacheDir, wbPair, tTot0)
	} else {
		return xalLetChain(
			xalFailStaged(stageInfo),
			(nw(func() any { if (workers <= 0) { return xalDefaultWorkers() }; return workers }()))(
				tScan0(sysTimeNs()),
				planPath(xalPathJoin(cacheDir, xalPlanFileNameFor(target))),
				bindOk(calias(cerr), xalOutputCacheAlias(outElf, cacheDir, keyPath, planPath, stagingDir)),
				failIf(calias),
				func() any {
					_, _ = func() any { if alTruthy(preUpaths) { return alValues(preUpaths, nil) }; return xalReadManifest(manifestPath) }()
					return nil
				}(),
				func() any {
					_, _ = func() any { if ((!alTruthy(merr)) && (preUpaths == nil)) { return xalOutputInputAlias(outElf, alCons(compilerLabel, alCons(manifestPath, userPaths))) }; return alValues(nil, nil) }()
					return nil
				}(),
				failIf(merr),
				failIf(aliasErr),
				failWhen(alias, alCat("XAO output aliases a build input: ", alias)),
				bindOk(fstats(srcMap, ferr), xalHashAllSourcesWithSrcs(userPaths, nw)),
				nUser(xalListLen(userPaths)),
				mkey(xalManifestKey(compKey, fstats)),
				func() any {
					_, _, _, _ = xalTryLoadPlanPar(secret, planPath, mkey, cacheDir, nw)
					return nil
				}(),
			),
			func() any {
				if alTruthy(planOk) {
					scanNs := alWrap((sysTimeNs() - tScan0))
					nAll := xalListLen(pX2s)
					meta := []any{
						outElf,
						manifestPath,
						compilerLabel,
						cacheDir,
						nUser,
						pIncStd,
						nAll,
						0,
						nUser,
						0,
						true,
						true,
						nw,
						bssSize,
						secret,
					}
					return xalFinishBuildStaged(pX2s, pRaws, nil, meta, tTot0, scanNs, 0, stageInfo)
				} else {
					dupErr := xalManifestDupErrWithSrcs(userPaths, nw, srcMap)
					if stringp(dupErr) {
						return xalFailStaged(stageInfo, dupErr)
					} else {
						return xalRunMissWithCompiler(
							userPaths,
							fstats,
							srcMap,
							mkey,
							planPath,
							manifestPath,
							outElf,
							compilerBin,
							compBytes,
							compKey,
							compilerLabel,
							secret,
							target,
							isA64,
							cacheDir,
							nw,
							bssSize,
							tTot0,
							tScan0,
							stageInfo,
							tcMode,
							compRawSha,
						)
					}
				}
			}(),
		)
	}
}

// Module prefix of a qualified name (`m` of `m/f`), or "" for an unqualified name, as `xa-tr-name-mod` reads it.
func xalTgenModOf(nm string) string {
	sl := xalXifLastSlash(nm, 0, alLen(nm), -1)
	if (sl <= 0) {
		return ""
	} else {
		return alSub(nm, 0, sl)
	}
}

// A published name: non-empty, lowercase, outside the reserved `__xat_` namespace.
func xalTgenNameP(nm any) bool {
	return (stringp(nm) &&
		(alLen(nm) > 0) &&
		alEqual(nm, stringDowncase(nm)) &&
		(stringFind(nm, "__xat_", 0) < 0))
}

// An integer in `[lo, hi)`.
func xalTgenIntInP(x any, lo int64, hi int64) bool {
	return (numberp(x) && (!f64p(x)) && (x >= lo) && (x < hi))
}

// One generic header entry: a bare type or effect parameter, or a constrained `(a Trait ...)` list of symbols.
func xalTgenTpP(x any) bool {
	return ((symbolp(x) && (!(x == nil))) ||
		(pairp(x) && alTruthy(xalXifProperListP(x)) && pairp(alTail(x)) && alTruthy(xalXifSymListP(x))))
}

// Every entry of a header tail is a valid generic parameter, and at least one (`seen`) carries a trait constraint.
func xalTgenTpsP(xs any, seen bool) bool {
	if (xs == nil) {
		return seen
	} else if (pairp(xs) && symbolp(alHead(xs)) && alEqual(stringDowncase(alStr(alHead(xs))), ":where")) {
		return xalT15WhereP(alTail(xs))
	} else if (pairp(xs) && alTruthy(xalTgenTpP(alHead(xs)))) {
		return xalTgenTpsP(alTail(xs), alOr(seen, func() any { return pairp(alHead(xs)) }))
	} else {
		return nil
	}
}

// The template definition: a proper `def`/`def-`/`defun`/`defun-local` form defining exactly `nm` under a
// constrained generic header, with a proper parameter list and a body.
func xalTgenDefP(f any, nm string) bool {
	return (pairp(f) &&
		alTruthy(xalXifProperListP(f)) &&
		(xalListLen(f) >= 4) &&
		symbolp(alHead(f)) &&
		(!(alHead(f) == nil)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(f)))
			return (alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local"))
		}()) &&
		alTruthy(func() any {
			hdr := nth(1, f)
			return alAnd(
				pairp(hdr),
				func() any {
					return alAnd(
						xalXifProperListP(hdr),
						func() any {
							return alAnd(
								symbolp(alHead(hdr)),
								func() any {
									return alAnd(
										(!(alHead(hdr) == nil)),
										func() any {
											return alAnd(
												alEqual(stringDowncase(alStr(alHead(hdr))), nm),
												func() any {
													return xalTgenTpsP(alTail(hdr), nil)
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
		}()) &&
		alTruthy(xalXifProperListP(nth(2, f))) &&
		alTruthy(xalTgenHasBodyP(alTail(alTail(alTail(f))))))
}

// The link list: `("<fn>" <ar> <umask> <cmask> <pub> <stub>)` entries naming functions of the template's own module
// (a top-level template links only public top-level functions), an arity below 4096, a non-negative fixnum unique
// mask, a capability mask of defined bits (0..9) and a body-less `defun` stub of exactly that name and arity.
func xalTgenLinksP(ls any, mod string) bool {
	if (ls == nil) {
		return true
	} else if (!pairp(ls)) {
		return nil
	} else {
		e := alHead(ls)
		return (pairp(e) &&
			alTruthy(xalXifProperListP(e)) &&
			(xalListLen(e) == 6) &&
			alTruthy(xalTgenNameP(nth(0, e))) &&
			alEqual(xalTgenModOf(nth(0, e)), mod) &&
			alTruthy(xalTgenIntInP(nth(1, e), 0, 4096)) &&
			numberp(nth(2, e)) &&
			(!(f64p(nth(2, e)))) &&
			(nth(2, e) >= 0) &&
			(nth(2, e) <= 1152921504606846975) &&
			alTruthy(xalTgenIntInP(nth(3, e), 0, 1024)) &&
			((nth(4, e) == nil) || alEq(nth(4, e), true)) &&
			((!(alEqual(mod, ""))) || alEq(nth(4, e), true)) &&
			alTruthy(xalTgenStubP(nth(5, e), nth(0, e), nth(1, e))) &&
			alTruthy(xalTgenLinksP(alTail(ls), mod)))
	}
}

// The tail of a stub after its parameters: an optional `-> <ret>`, an optional capability spec, then the `nil` body.
func xalTgenStubTailP(xs any) bool {
	r1 := func() any { if (pairp(xs) && alEq(alHead(xs), alSym("->")) && pairp(alTail(xs))) { return alTail(alTail(xs)) }; return xs }()
	r2 := func() any { if (pairp(r1) && pairp(alTail(r1)) && alTruthy(xalTgenCapSpecP(alHead(r1)))) { return alTail(r1) }; return r1 }()
	return (pairp(r2) && (alHead(r2) == nil) && (alTail(r2) == nil))
}

// A capability spec: a `!cap` symbol or a non-empty proper list of them.
func xalTgenCapSpecP(x any) bool {
	return (alTruthy(xalTgenBangP(x)) ||
		(pairp(x) && alTruthy(xalXifProperListP(x)) && alTruthy(xalTgenAllBangP(x))))
}

// A non-nil symbol spelled with a leading `!`.
func xalTgenBangP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && (alLen(alStr(x)) > 1) && (alAt(alStr(x), 0) == 33))
}

// Every element of a proper list is a `!` symbol.
func xalTgenAllBangP(xs any) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(xalTgenBangP(alHead(xs))) {
		return xalTgenAllBangP(alTail(xs))
	} else {
		return nil
	}
}

// A template body follows the parameters, an optional `-> <ret>` and an optional capability spec.
func xalTgenHasBodyP(xs any) bool {
	r1 := func() any { if (pairp(xs) && alEq(alHead(xs), alSym("->")) && pairp(alTail(xs))) { return alTail(alTail(xs)) }; return xs }()
	r2 := func() any { if (pairp(r1) && pairp(alTail(r1)) && alTruthy(xalTgenCapSpecP(alHead(r1)))) { return alTail(r1) }; return r1 }()
	return pairp(r2)
}

// A link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` under a plain
// or unconstrained generic header, with `ar` parameters and no `&rest` tail.
func xalTgenStubP(st any, nm string, ar int64) bool {
	return (pairp(st) &&
		alTruthy(xalXifProperListP(st)) &&
		alEq(alHead(st), alSym("defun")) &&
		(xalListLen(st) >= 4) &&
		alTruthy(xalTgenStubTailP(alTail(alTail(alTail(st))))) &&
		alTruthy(func() any {
			hdr := nth(1, st)
			return alOr(
				(symbolp(hdr) && (!(hdr == nil)) && alEqual(stringDowncase(alStr(hdr)), nm)),
				func() any {
					return alAnd(
						pairp(hdr),
						func() any {
							return alAnd(
								xalXifProperListP(hdr),
								func() any {
									return alAnd(
										symbolp(alHead(hdr)),
										func() any {
											return alAnd(
												(!(alHead(hdr) == nil)),
												func() any {
													return alAnd(
														alEqual(stringDowncase(alStr(alHead(hdr))), nm),
														func() any {
															return xalXifSymListP(alTail(hdr))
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
		}()) &&
		alTruthy(xalXifProperListP(nth(2, st))) &&
		(!(alTruthy(xalTgenHasRestP(nth(2, st))))) &&
		(xalXifParamCount(nth(2, st), 0) == ar))
}

// Whether a parameter list carries an `&rest` marker.
func xalTgenHasRestP(ps any) bool {
	if (!pairp(ps)) {
		return nil
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
		return true
	} else {
		return xalTgenHasRestP(alTail(ps))
	}
}

// Validate one parsed `__xa_tgen_meta` record, mirroring `xa-tgx-valid-meta-p` in src/xa_comp_traits.aln.
func xalTgenValidP(f any) bool {
	return (pairp(f) &&
		alTruthy(xalXifProperListP(f)) &&
		(xalListLen(f) == 6) &&
		alTruthy(xalTgenNameP(nth(1, f))) &&
		((nth(2, f) == nil) || alEq(nth(2, f), true)) &&
		alTruthy(xalTgenDefP(nth(3, f), nth(1, f))) &&
		alTruthy(xalTgenLinksP(nth(4, f), xalTgenModOf(nth(1, f)))) &&
		alTruthy(xalTgenFreesP(nth(5, f))))
}

// The free-reference list: a proper list of published names.
func xalTgenFreesP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xalTgenNameP(alHead(xs)))) {
		return xalTgenFreesP(alTail(xs))
	} else {
		return nil
	}
}

// Parsed `__xa_tgen_meta` records among a list of pulled metadata texts, plus the import shape of the Wave-T18E
// parameterized-impl and default-method records (`xal-xu-tgen-forms`), whose link and free lists work the same way.
func xalTgenForms(metas XalStrlist, acc []any) []any {
	if (metas == nil) {
		return acc
	} else {
		return xalTgenForms(
			alTail(metas),
			func() any {
				if alTruthy(stringEqAt(alHead(metas), 0, "(__xa_tgen_meta")) {
					r := tryParseLisp(alHead(metas))
					if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1))) {
						return alCons(alHead(alAt(r, 1)), acc)
					} else {
						return acc
					}
				} else {
					return xalXuTgenForms(alHead(metas), acc)
				}
			}(),
		)
	}
}

// Adds every string of a list to a set unless `self` (the caller's own definitions) holds it.
func xalTgenAddNames(xs any, self XalStrset, acc XalStrset) XalStrset {
	if (!pairp(xs)) {
		return acc
	} else if alHas(self, alHead(xs)) {
		return xalTgenAddNames(alTail(xs), self, acc)
	} else {
		return xalTgenAddNames(alTail(xs), self, alPut(acc, alHead(xs), true))
	}
}

// Adds the link-list names of one record to a set unless `self` holds them.
func xalTgenAddLinks(ls any, self XalStrset, acc XalStrset) XalStrset {
	if (!pairp(ls)) {
		return acc
	} else if alHas(self, nth(0, alHead(ls))) {
		return xalTgenAddLinks(alTail(ls), self, acc)
	} else {
		return xalTgenAddLinks(alTail(ls), self, alPut(acc, nth(0, alHead(ls)), true))
	}
}

// The candidate references the imported templates of a record list add to a caller: each record's free
// references and linked functions, never a name the caller defines itself (a caller definition must not be
// overridden by an extern, and one that collides with a template reference is refused by the caller's compile).
func xalTgenTokens(fs []any, self XalStrset, acc XalStrset) XalStrset {
	if (fs == nil) {
		return acc
	} else {
		return xalTgenTokens(
			alTail(fs),
			self,
			xalTgenAddLinks(nth(4, alHead(fs)), self, xalTgenAddNames(nth(5, alHead(fs)), self, acc)),
		)
	}
}

// Extern entry value of one link-list entry, in the `xal-ext-sig-val` shape.
func xalTgenExtVal(e any) any {
	ar := nth(1, e)
	um := nth(2, e)
	cm := nth(3, e)
	if (cm > 0) {
		return alCons(ar, alCons(um, cm))
	} else if (um > 0) {
		return alCons(ar, um)
	} else {
		return ar
	}
}

// Map of the externs the link lists of a record list declare, `name -> extern value`.
func xalTgenLinkMap(fs []any, acc map[string]any) map[string]any {
	if (fs == nil) {
		return acc
	} else {
		return xalTgenLinkMap(alTail(fs), xalTgenLinkMapOne(nth(4, alHead(fs)), acc))
	}
}

// Adds one record's link-list entries to an extern map.
func xalTgenLinkMapOne(ls any, acc map[string]any) map[string]any {
	if (!pairp(ls)) {
		return acc
	} else {
		return xalTgenLinkMapOne(alTail(ls), alPut(acc, nth(0, alHead(ls)), xalTgenExtVal(alHead(ls))))
	}
}

// Pull closure of a unit's imported templates: their symbols are scanned like the unit's own candidate references,
// pulling the sibling units and signatures they name, until no new symbol appears (bounded, since each round only
// grows `toks`). Returns (vec mods sigs toks forms).
func xalTgenExtend(self int64, ictx []any, mods any, sigs any, toks XalStrset, rounds int64, own XalStrset) []any {
	fs := xalTgenForms(xalXifModsMetas(xalXifSortFx(mapKeys(mods)), alAt(ictx, 0), nil), nil)
	ntoks := xalTgenTokens(fs, own, toks)
	if ((fs == nil) || (alLen(ntoks) == alLen(toks)) || (rounds > 64)) {
		return []any{mods, sigs, ntoks, fs}
	} else {
		bin := xalXifNamesBin(xalSortStrList(mapKeys(ntoks)), nil)
		r := xalXifScanCands(bin, 0, alLen(bin), self, ictx, mods, sigs)
		seed := xalXifClosureSeed(mapKeys(alAt(r, 1)), alAt(ictx, 2), mapKeys(alAt(r, 0)), alAt(ictx, 0), nil)
		m2 := xalXifMetaClosure(seed, self, ictx, alAt(r, 0))
		return xalTgenExtend(self, ictx, m2, alAt(r, 1), ntoks, alWrap((rounds + 1)), own)
	}
}

// Adds the names of a packed `[u32 len, name]*` table to a set: applied to a unit's XSG8 pruned references, the
// names it both references and defines itself (public, `def-` and module members alike).
func xalTgenBinNames(bin string, pos int64, n int64, acc any) XalStrset {
	if (pos >= n) {
		return acc
	} else {
		nm, np := xalReadStrAt(bin, pos)
		return xalTgenBinNames(bin, np, n, alPut(acc, nm, true))
	}
}

// Adds the extern entries of a template link map that a unit's externs alist does not already carry.
func xalTgenAddExterns(exts []XalStranypair, lm map[string]any) []XalStranypair {
	if (alLen(lm) == 0) {
		return exts
	} else {
		have := xalTgenExtNames(exts, map[any]any{})
		return xalTgenAddExternsLoop(mapKeys(lm), lm, have, exts)
	}
}

// The names of an externs alist.
func xalTgenExtNames(exts []XalStranypair, acc XalStrset) XalStrset {
	if (exts == nil) {
		return acc
	} else {
		return xalTgenExtNames(alTail(exts), alPut(acc, alHead(alHead(exts)), true))
	}
}

// Appends every link-map entry whose name `have` lacks.
func xalTgenAddExternsLoop(ks XalStrlist, lm map[string]any, have XalStrset, acc []XalStranypair) []XalStranypair {
	if (ks == nil) {
		return acc
	} else {
		return xalTgenAddExternsLoop(
			alTail(ks),
			lm,
			have,
			func() any { if alHas(have, alHead(ks)) { return acc }; return alCons(alCons(alHead(ks), lm[alHead(ks)]), acc) }(),
		)
	}
}

// A COMDAT symbol: the function or closure symbol of a compiler-generated `__xat_` definition (a template instance
// or impl helper). No source definition can spell such a name (compiler and linker reject it), and every unit derives
// it identically from one published template and the manifest's single impl per `(trait, type)`.
func xalComdatSymP(sym string) bool {
	return ((alTruthy(stringEqAt(sym, 0, "xfn:")) || alTruthy(stringEqAt(sym, 0, "xclo:"))) &&
		(stringFind(sym, "__xat_", 0) >= 0))
}

// Lowercase function name a `xfn:` / `xclo:` symbol carries (the CAP_EXPORT / UNIQ_EXPORT key).
func xalDupSymFn(sym string) string {
	return stringDowncase(alSub(sym, func() any { if alTruthy(stringEqAt(sym, 0, "xfn:")) { return 4 }; return 5 }(), alLen(sym)))
}

// Two definers of one COMDAT symbol must export the same capability, uniqueness and (Wave-T18) borrow masks for it.
func xalComdatAgreeP(sym string, a []any, b []any) bool {
	fn := xalDupSymFn(sym)
	return (alTruthy(xalT18cComdatBorAgreeP(fn, a, b)) &&
		alEqual(alGet(xalUnpackU64Map(alAt(a, 18)), fn), alGet(xalUnpackU64Map(alAt(b, 18)), fn)) &&
		alEqual(alGet(xalUnpackU64Map(alAt(a, 16)), fn), alGet(xalUnpackU64Map(alAt(b, 16)), fn)))
}

// Wave-T15 (Section 3.6): two definers of one COMDAT symbol fold only when both record a generated-body identity
// for it and the identities are equal; a missing or differing identity is a link error, never a fold. The compiler
// records the identity as the `__xat_gid:<fn>` entry of the object's CAP_EXPORT table (`xa-trmp-fmt-gen-idents`),
// a name no function can take, so every object format and cache path carries it unchanged.
func xalComdatIdentP(sym string, a []any, b []any) bool {
	k := alCat("__xat_gid:", xalDupSymFn(sym))
	ia := alGet(xalUnpackU64Map(alAt(a, 18)), k)
	ib := alGet(xalUnpackU64Map(alAt(b, 18)), k)
	return ((!(ia == nil)) && (!(ib == nil)) && alEqual(ia, ib))
}

// Checks one packed `[u32 off, u32 slen, sym]*` definition table of user object `idx` against the owners seen so far.
func xalDupSymsBin(bin string, pos int64, n int64, idx int64, obj []any, owners XalIntmap, objs XalIdxvecmap) []any {
	if (pos >= n) {
		return []any{owners, nil}
	} else {
		slen := xalReadU32At(bin, alWrap((pos + 4)))
		s0 := alWrap((pos + 8))
		sym := xalReadSliceAt(bin, s0, slen, "def sym")
		prev := func() any { if (alTruthy(stringEqAt(sym, 0, "xfn:")) || alTruthy(stringEqAt(sym, 0, "xclo:"))) { return alGet(owners, sym) }; return nil }()
		if ((prev == nil) || (prev == idx)) {
			return xalDupSymsBin(
				bin,
				alWrap((s0 + slen)),
				n,
				idx,
				obj,
				func() any { if (alTruthy(stringEqAt(sym, 0, "xfn:")) || alTruthy(stringEqAt(sym, 0, "xclo:"))) { return alPut(owners, sym, idx) }; return owners }(),
				objs,
			)
		} else if (!alTruthy(xalComdatSymP(sym))) {
			return []any{
				owners,
				alCat("Link error: symbol ", sym, " is defined by both units ", alAt(alGet(objs, prev), 0), " and ", alAt(obj, 0)),
			}
		} else if (!(alTruthy(xalComdatAgreeP(sym, alGet(objs, prev), obj)))) {
			return []any{
				owners,
				alCat("Link error: template instance ", sym, " has different capability or uniqueness exports in units ", alAt(alGet(objs, prev), 0), " and ", alAt(obj, 0)),
			}
		} else if (!(alTruthy(xalComdatIdentP(sym, alGet(objs, prev), obj)))) {
			return []any{
				owners,
				alCat("Link error: generated symbol ", sym, " differs between ", alAt(alGet(objs, prev), 0), " and ", alAt(obj, 0)),
			}
		} else {
			return xalDupSymsBin(bin, alWrap((s0 + slen)), n, idx, obj, owners, objs)
		}
	}
}

// Walks every user object's global text and deferred closure definitions in manifest order (`xal-check-dup-syms`).
func xalDupSymsLoop(iobjs []XalIdxobjpair, owners XalIntmap, objs XalIdxvecmap) any {
	if (iobjs == nil) {
		return nil
	} else {
		idx := alHead(alHead(iobjs))
		obj := alTail(alHead(iobjs))
		if (alTruthy(alAt(obj, 2)) || (!(alTruthy(xalObjHasLocalPfx(alAt(obj, 0)))))) {
			return xalDupSymsLoop(alTail(iobjs), owners, objs)
		} else {
			objs1 := alPut(objs, idx, obj)
			r1 := xalDupSymsBin(alAt(obj, 7), 0, alLen(alAt(obj, 7)), idx, obj, owners, objs1)
			r2 := func() any { if alTruthy(alAt(r1, 1)) { return r1 }; return xalDupSymsBin(alAt(obj, 15), 0, alLen(alAt(obj, 15)), idx, obj, alAt(r1, 0), objs1) }()
			if alTruthy(alAt(r2, 1)) {
				return alAt(r2, 1)
			} else {
				return xalDupSymsLoop(alTail(iobjs), alAt(r2, 0), objs1)
			}
		}
	}
}

// Rejects a function or closure symbol two user units both define, except a COMDAT `__xat_` duplicate whose
// exports agree; the layout passes then keep its first definition (`xal-reg-defs-loop`, `xal-scan-xclo-defs-loop`).
// Returns an error string or nil.
func xalCheckDupSyms(iobjs []XalIdxobjpair) any {
	return xalDupSymsLoop(iobjs, map[any]any{}, map[any]any{})
}

// Capability mask of an `S` stub's trailing capability spec (the form before its `nil` body), or 0.
func xalStubCapMask(stub any) int64 {
	n := func() any { if alTruthy(xalXifProperListP(stub)) { return xalListLen(stub) }; return 0 }()
	c := func() any { if (n >= 5) { return nth(alWrap((n - 2)), stub) }; return nil }()
	if alTruthy(xalTgenBangP(c)) {
		return xalCapTokMask(stringDowncase(alStr(c)))
	} else if (pairp(c) && alTruthy(xalTgenCapSpecP(c))) {
		return xalStubCapListMask(c, 0)
	} else {
		return 0
	}
}

// Sum of the masks of a list of `!cap` symbols.
func xalStubCapListMask(cs any, acc int64) int64 {
	if (cs == nil) {
		return acc
	} else {
		return xalStubCapListMask(alTail(cs), (acc | xalCapTokMask(stringDowncase(alStr(alHead(cs))))))
	}
}

// Seeds the capability masks of the Wave-T9C impl helpers (`__xat_impl_*`) from their `S` stubs. No source scan sees a
// lowered impl name, so without this a caller's extern for an effectful impl method carries mask 0 and either fails
// the link-time CAP_EXPORT equality or misses the caller's compile-time capability check.
func xalXifSeedImplCaps(names XalStrlist, smap XalVecmap, cmap XalIntmap) XalIntmap {
	if (names == nil) {
		return cmap
	} else {
		nm := alHead(names)
		return xalXifSeedImplCaps(
			alTail(names),
			smap,
			func() any {
				if (alTruthy(stringEqAt(nm, 0, "__xat_impl_")) && (!(alHas(cmap, nm)))) {
					r := tryParseLisp(alAt(alGet(smap, nm), 2))
					st := func() any { if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1))) { return alHead(alAt(r, 1)) }; return nil }()
					cm := func() any { if (st == nil) { return 0 }; return xalStubCapMask(st) }()
					if (cm > 0) {
						return alPut(cmap, nm, cm)
					} else {
						return cmap
					}
				} else {
					return cmap
				}
			}(),
		)
	}
}

// Stdlib-override set `acc` plus every XIF1 signature name that user units `i..n-1` publish over a stdlib export. A
// generated struct, ADT or newtype helper (`get-or` of `(newtype Get i64 or)`) overrides the stdlib function at link
// time like a top-level `def`, but only the `def` reaches the source scan's override set.
func xalSigStdlibOverrides(i int64, n int64, imap XalIdxvecmap, std XalIntmap, acc XalStrset) XalStrset {
	if (i >= n) {
		return acc
	} else {
		return xalSigStdlibOverrides(
			alWrap((i + 1)),
			n,
			imap,
			std,
			xalSigOverridesOf(alAt(alGet(imap, i), 2), std, acc),
		)
	}
}

// One unit's signature loop of `xal-sig-stdlib-overrides`.
func xalSigOverridesOf(sigs XalVeclist, std XalIntmap, acc XalStrset) XalStrset {
	if (sigs == nil) {
		return acc
	} else {
		low := stringDowncase(alAt(alHead(sigs), 0))
		return xalSigOverridesOf(
			alTail(sigs),
			std,
			func() any { if alHas(std, low) { return alPut(acc, low, true) }; return acc }(),
		)
	}
}

// Gives each signature of `smap` that overrides a stdlib function without a scanned `def` (in `ovr`, not in `sovr`) its
// own arity and drops the stdlib's unique, capability and borrow masks, as `xal-merge-top-ord-bin` does for a `def`,
// so a caller's extern for such a helper is checked against the helper it links to, not the stdlib function.
func xalSigOverrideSigs(names XalStrlist, smap XalVecmap, ovr XalStrset, sovr XalStrset, gmap XalIntmap, umap XalIntmap, cmap XalIntmap) (any, any, any) {
	if (names == nil) {
		return gmap, umap, cmap
	} else {
		nm := alHead(names)
		low := stringDowncase(nm)
		if (alHas(ovr, low) && (!(alHas(sovr, low)))) {
			return xalSigOverrideSigs(
				alTail(names),
				smap,
				ovr,
				sovr,
				alPut(gmap, nm, alAt(alGet(smap, nm), 1)),
				func() any { if alHas(umap, nm) { return alDel(umap, nm) }; return umap }(),
				xalT18cDelBor(func() any { if alHas(cmap, nm) { return alDel(cmap, nm) }; return cmap }(), nm),
			)
		} else {
			return xalSigOverrideSigs(alTail(names), smap, ovr, sovr, gmap, umap, cmap)
		}
	}
}

// Encode an unsigned 32-bit big-endian integer as a 4-byte binary string for COFF `.lib` linker member `/`.
// local
func xalCoffU32be(v int64) string {
	return xalBytesOf([]any{(alShr(v, 24) & 255), (alShr(v, 16) & 255), (alShr(v, 8) & 255), (v & 255)})
}

// Validate a Win64 x86-64 COFF `.obj` header (`IMAGE_FILE_MACHINE_AMD64 == 0x8664` and in-bounds symbol table).
// local
func xalCoffX64ValidP(bs string) bool {
	n := alLen(bs)
	if (n < 20) {
		return nil
	} else {
		mach := xalElfU16le(bs, 0)
		symOff := xalU32Le(bs, 8)
		nsyms := xalU32Le(bs, 12)
		return ((mach == 34404) &&
			((symOff == 0) || ((symOff >= 20) && (alWrap((symOff + alWrap((nsyms * 18)))) <= n))))
	}
}

// Decode a COFF symbol name at `pos` (8-byte inline short name or `strtab-off + offset` long name within `strtab-end`).
// local
func xalCoffSymName(bs string, pos int64, strtabOff int64, strtabEnd int64) string {
	if (xalU32Le(bs, pos) == 0) {
		rel := xalU32Le(bs, alWrap((pos + 4)))
		soff := alWrap((strtabOff + rel))
		if ((rel < 4) || (soff >= strtabEnd)) {
			return ""
		} else {
			nul := bytesFindByteIn(bs, soff, strtabEnd, 0)
			return alSub(bs, soff, func() any { if (nul >= soff) { return nul }; return strtabEnd }())
		}
	} else {
		lim := alWrap((pos + 8))
		nul := bytesFindByteIn(bs, pos, lim, 0)
		return alSub(bs, pos, func() any { if (nul >= pos) { return nul }; return lim }())
	}
}

// Collect defined external COFF symbol names (`SectionNumber > 0`, `StorageClass == 2`), deduplicating strtab offsets
// and symbol names and bounding total extracted bytes to O(N) against overlapping strtab OOM bombs.
// local
func xalCoffExtSymsGo(bs string, symOff int64, nsyms int64, strtabOff int64, strtabEnd int64, idx int64, seenRel map[int64]bool, seenNm XalStrset, rem int64, acc XalStrlist) XalStrlist {
	if ((idx >= nsyms) || (rem <= 0)) {
		return reverse(acc)
	} else {
		pos := alWrap((symOff + alWrap((idx * 18))))
		sec := xalElfU16le(bs, alWrap((pos + 12)))
		sclass := alAt(bs, alWrap((pos + 16)))
		naux := alAt(bs, alWrap((pos + 17)))
		nextIdx := alWrap((idx + alWrap((1 + naux))))
		if ((sec > 0) && (sec < 32768) && (sclass == 2)) {
			if (xalU32Le(bs, pos) == 0) {
				rel := xalU32Le(bs, alWrap((pos + 4)))
				soff := alWrap((strtabOff + rel))
				if ((rel < 4) || (soff >= strtabEnd) || alHas(seenRel, rel)) {
					return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel, seenNm, rem, acc)
				} else {
					nul := bytesFindByteIn(bs, soff, strtabEnd, 0)
					s1 := func() any { if (nul >= soff) { return nul }; return strtabEnd }()
					slen := alWrap((s1 - soff))
					seenRel1 := alPut(seenRel, rel, true)
					if ((slen <= 0) || (slen > rem)) {
						return xalCoffExtSymsGo(
							bs,
							symOff,
							nsyms,
							strtabOff,
							strtabEnd,
							nextIdx,
							seenRel1,
							seenNm,
							func() any { if (slen > rem) { return 0 }; return rem }(),
							acc,
						)
					} else {
						nm := alSub(bs, soff, s1)
						if alHas(seenNm, nm) {
							return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel1, seenNm, rem, acc)
						} else {
							return xalCoffExtSymsGo(
								bs,
								symOff,
								nsyms,
								strtabOff,
								strtabEnd,
								nextIdx,
								seenRel1,
								alPut(seenNm, nm, true),
								alWrap((rem - slen)),
								alCons(nm, acc),
							)
						}
					}
				}
			} else {
				nm := xalCoffSymName(bs, pos, strtabOff, strtabEnd)
				if ((alLen(nm) <= 0) || alHas(seenNm, nm) || (alLen(nm) > rem)) {
					return xalCoffExtSymsGo(
						bs,
						symOff,
						nsyms,
						strtabOff,
						strtabEnd,
						nextIdx,
						seenRel,
						seenNm,
						func() any { if (alLen(nm) > rem) { return 0 }; return rem }(),
						acc,
					)
				} else {
					return xalCoffExtSymsGo(
						bs,
						symOff,
						nsyms,
						strtabOff,
						strtabEnd,
						nextIdx,
						seenRel,
						alPut(seenNm, nm, true),
						alWrap((rem - alLen(nm))),
						alCons(nm, acc),
					)
				}
			}
		} else {
			return xalCoffExtSymsGo(bs, symOff, nsyms, strtabOff, strtabEnd, nextIdx, seenRel, seenNm, rem, acc)
		}
	}
}

// Collect all defined external symbol names (`SectionNumber > 0`, `StorageClass == 2`) from a COFF `.obj`.
// local
func xalCoffExtSymsLoop(bs string, symOff int64, nsyms int64, strtabOff int64, strtabEnd int64, idx int64, acc XalStrlist) XalStrlist {
	return xalCoffExtSymsGo(
		bs,
		symOff,
		nsyms,
		strtabOff,
		strtabEnd,
		idx,
		map[any]any{},
		map[any]any{},
		alWrap((alWrap((alLen(bs) * 2)) + 65536)),
		acc,
	)
}

// Right-pad `s` with ASCII spaces to exact width `w` (truncating if longer) for `ar` headers.
// local
func xalCoffSpPad(s string, w int64, acc XalStrlist) string {
	n := alLen(s)
	if (n >= w) {
		return alSub(s, 0, w)
	} else if (alWrap((n + xalListLen(acc))) == w) {
		return alCat(s, bytesConcat(acc))
	} else {
		return xalCoffSpPad(s, w, alCons(" ", acc))
	}
}

// Format a 60-byte standard `ar` member header for COFF `.lib` archives.
// local
func xalCoffArHdr(name string, sz int64, mode string) string {
	return alCat(xalCoffSpPad(name, 16, nil), "0           ", "0     ", "0     ", xalCoffSpPad(mode, 8, nil), xalCoffSpPad(alStr(sz), 10, nil), "`\n")
}

// Repeat `u32be(off)` `cnt` times for the COFF `.lib` first-linker member offset table.
// local
func xalCoffRepOff(offB string, cnt int64, acc XalStrlist) string {
	if (cnt <= 0) {
		return bytesConcat(acc)
	} else {
		return xalCoffRepOff(offB, alWrap((cnt - 1)), alCons(offB, acc))
	}
}

// Concatenate `syms` as NUL-terminated strings for the COFF `.lib` first-linker member string table.
// local
func xalCoffNulJoin(syms XalStrlist, acc XalStrlist) string {
	if (syms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalCoffNulJoin(alTail(syms), alCons(bytesByte(0), alCons(alHead(syms), acc)))
	}
}

// Pack a single Win64 COFF `.obj` into a standard COFF `.lib` archive (`!<arch>\n` + `/` linker member + `<name>/`).
// local
func xalCoffLibPack(memberName string, objBytes string) string {
	n := alLen(objBytes)
	symOff := xalU32Le(objBytes, 8)
	nsyms := xalU32Le(objBytes, 12)
	strtabOff := alWrap((symOff + alWrap((nsyms * 18))))
	strtabSz := func() any { if (alWrap((strtabOff + 4)) <= n) { return xalU32Le(objBytes, strtabOff) }; return 0 }()
	strtabEnd := func() any {
		if (strtabSz < 4) {
			return strtabOff
		} else {
			e := alWrap((strtabOff + strtabSz))
			if (e < n) {
				return e
			} else {
				return n
			}
		}
	}()
	syms := func() any { if ((symOff > 0) && (nsyms > 0)) { return xalCoffExtSymsLoop(objBytes, symOff, nsyms, strtabOff, strtabEnd, 0, nil) }; return nil }()
	cnt := xalListLen(syms)
	strTbl := xalCoffNulJoin(syms, nil)
	tocLen := alWrap((4 + alWrap((alWrap((cnt * 4)) + alLen(strTbl)))))
	tocPad := func() any { if ((tocLen & 1) == 1) { return "\n" }; return "" }()
	memOff := alWrap((68 + alWrap((tocLen + alLen(tocPad)))))
	tocBody := alCat(xalCoffU32be(cnt), xalCoffRepOff(xalCoffU32be(memOff), cnt, nil), strTbl)
	objPad := func() any { if ((n & 1) == 1) { return "\n" }; return "" }()
	return bytesConcat(
		[]any{
			"!<arch>\n",
			xalCoffArHdr("/", tocLen, "0"),
			tocBody,
			tocPad,
			xalCoffArHdr(alCat(memberName, "/"), n, "100644"),
			objBytes,
			objPad,
		},
	)
}

// Build `xa-compile-air-obj-cli` argv for iOS (`--lib` enforced), iOS-Sim (`--lib`), or Win64 COFF targets.
// local
func xalExtObjArgv(compBin string, target string, tcMode string, inFlag string, inVal string, outObj string, cwd string, dbgSrcs XalStrlist) XalStrlist {
	isIos := (alEqual(target, "aarch64-apple-ios") || alEqual(target, "aarch64-apple-ios-sim"))
	b0 := append(
		[]any{compBin, "--call", "xa-compile-air-obj-cli", "--", "--target", target},
		func() any { if alTruthy(isIos) { return []any{"--lib", "--out-obj", outObj} }; return []any{"--out-obj", outObj} }(),
	)
	b1 := func() any { if alTruthy(xalO2ModeP(tcMode)) { return append(b0, []any{"-O2"}) }; return append(b0, []any{"-O1"}) }()
	b2 := func() any {
		if (stringFind(tcMode, "strict", 0) >= 0) {
			return append(b1, []any{"--strict-types"})
		} else if (stringFind(tcMode, "notc", 0) >= 0) {
			return append(b1, []any{"--no-typecheck"})
		} else {
			return b1
		}
	}()
	b3 := func() any { if (stringFind(tcMode, "verify-ir", 0) >= 0) { return append(b2, []any{"--verify-ir"}) }; return b2 }()
	b4 := func() any { if (stringFind(tcMode, "+fp-contract=fast", 0) >= 0) { return append(b3, []any{"--fp-contract=fast"}) }; return b3 }()
	lse := func() any { if alTruthy(isIos) { return xalA64LseDdFlag(tcMode) }; return nil }()
	dp := func() any { if alTruthy(isIos) { return xalA64DpDdFlag(tcMode) }; return nil }()
	b5 := func() any { if alTruthy(lse) { return append(b4, []any{lse}) }; return b4 }()
	b6 := func() any { if alTruthy(dp) { return append(b5, []any{dp}) }; return b5 }()
	dflags := xalDbgObjCliFlags(tcMode, cwd, dbgSrcs)
	b7 := func() any { if alTruthy(dflags) { return append(b6, dflags) }; return b6 }()
	return append(b7, []any{inFlag, inVal})
}

// Compile or reuse the cached iOS Mach-O `.o` or Win64 COFF `.obj` using the verified compiler snapshot and
// TOCTOU-free staged source copies, with key-bound SHA-256 verification and mode-0600 atomic cache publication.
// local
// !caps: (!io !fs !exec !try)
func xalExtEnsureObj(target string, topoIdxs []int64, fvec []any, ordHashes XalStrlist, srcMap any, compiler []any, tcMode string, cacheDir string) (any, any, any, any) {
	isWin := alEqual(target, "x86_64-pc-windows-msvc")
	compKey := alAt(compiler, 1)
	dbgP := xalDbgModeP(tcMode)
	cwd := func() any { if alTruthy(dbgP) { return xalDbgCwd() }; return "" }()
	absPaths := func() any { if alTruthy(dbgP) { return xalDbgAbsPaths(cwd, xalMachoIdxField(topoIdxs, fvec, 1, nil), nil) }; return nil }()
	dbgSrcs := func() any { if alTruthy(dbgP) { return reverse(absPaths) }; return nil }()
	okey := func() any { if alTruthy(dbgP) { return xalHash16Multi(alCons("ext-obj-dbg-v1", alCons(compKey, alCons(target, alCons(tcMode, alCons(cwd, append(absPaths, ordHashes))))))) }; return xalHash16Multi(alCons("ext-obj-v1", alCons(compKey, alCons(target, alCons(tcMode, ordHashes))))) }()
	pfx := func() any { if alTruthy(isWin) { return "coff_" }; return "ios_" }()
	ext := func() any { if alTruthy(isWin) { return ".obj" }; return ".o" }()
	dom := func() any { if alTruthy(isWin) { return "COFF-OBJ-V1\n" }; return "IOS-OBJ-V1\n" }()
	objPath := xalPathJoin(cacheDir, alCat(pfx, okey, ext))
	shaPath := xalPathJoin(cacheDir, alCat(pfx, okey, ".sha256"))
	cObj := xalReadInput(objPath)
	cSha := xalReadInput(shaPath)
	validC := alAnd(
		stringp(cObj),
		func() any {
			return func() any { if alTruthy(isWin) { return xalCoffX64ValidP(cObj) }; return xalMachoArm64ValidP(cObj) }()
		},
	)
	hitP := alAnd(
		validC,
		func() any {
			return (stringp(cSha) && alEqual(xalSha256Hex(alCat(dom, okey, "\n", cObj)), cSha))
		},
	)
	if alTruthy(hitP) {
		return objPath, cObj, true, nil
	} else {
		snap0 := alAt(compiler, 0)
		compBytes := alVecGetOr(compiler, 7, nil)
		compBin := func() any {
			if (stringp(snap0) && (alLen(snap0) > 0)) {
				return snap0
			} else if stringp(compBytes) {
				return xalEnsureCachedCompilerSnap(cacheDir, compKey, compBytes)
			} else {
				return nil
			}
		}()
		if (compBin == nil) {
			return nil, nil, nil, alCat("Cannot materialize private compiler snapshot for ", target, " build")
		} else {
			tmpTag := alStr(sysTimeNs())
			stageDir := alCat(objPath, ".src.", tmpTag)
			if (!alTruthy(sysMkdir(stageDir))) {
				return nil, nil, nil, alCat("Cannot create private source staging directory: ", stageDir)
			} else {
				stagedPaths, serr := xalMachoStageSrcs(topoIdxs, fvec, srcMap, stageDir, 0, nil)
				if alTruthy(serr) {
					xalMachoUnlinkList(stagedPaths)
					xalRmEmptyStage(stageDir)
					return nil, nil, nil, serr
				} else {
					tmpObj := alCat(objPath, ".tmp.", tmpTag)
					singleP := (pairp(stagedPaths) && (alTail(stagedPaths) == nil))
					tmpMan := func() any { if alTruthy(singleP) { return nil }; return alCat(objPath, ".man.", tmpTag) }()
					_wm := func() any { if alTruthy(tmpMan) { return bytesWriteFile(bytesConcat(xalMachoManLines(stagedPaths, nil)), tmpMan, 384) }; return nil }()
					argv := xalExtObjArgv(
						compBin,
						target,
						tcMode,
						func() any { if alTruthy(tmpMan) { return "--aln-manifest" }; return "--file" }(),
						alOr(tmpMan, func() any { return alHead(stagedPaths) }),
						tmpObj,
						cwd,
						dbgSrcs,
					)
					ex := sysExec(argv, "")
					if alTruthy(tmpMan) {
						sysUnlink(tmpMan)
					}
					xalMachoUnlinkList(stagedPaths)
					xalRmEmptyStage(stageDir)
					if (!(alHead(ex) == 0)) {
						sysUnlink(tmpObj)
						return nil, nil, nil, alCat(target, " object compile failed: ", nth(2, ex), alHead(alTail(ex)))
					} else {
						bs := xalReadInput(tmpObj)
						if (!(stringp(bs) &&
							alTruthy(func() any { if alTruthy(isWin) { return xalCoffX64ValidP(bs) }; return xalMachoArm64ValidP(bs) }()))) {
							sysUnlink(tmpObj)
							return nil, nil, nil, alCat("Invalid object emitted for ", target)
						} else {
							dig := xalSha256Hex(alCat(dom, okey, "\n", bs))
							tmpSha := alCat(shaPath, ".tmp.", tmpTag)
							chOk := (alHead(sysExec([]any{"/bin/chmod", "0600", tmpObj}, "")) == 0)
							pubOk := alAnd(
								chOk,
								func() any {
									return alAnd(
										bytesWriteFile(dig, tmpSha, 384),
										func() any {
											return alAnd(sysRename(tmpObj, objPath), func() any { return sysRename(tmpSha, shaPath) })
										},
									)
								},
							)
							if alTruthy(pubOk) {
								return objPath, bs, nil, nil
							} else {
								xaTry(
									func() any {
										return sysUnlink(tmpObj)
									},
								)
								xaTry(
									func() any {
										return sysUnlink(tmpSha)
									},
								)
								return nil, nil, nil, alCat("Cannot publish cached object: ", objPath)
							}
						}
					}
				}
			}
		}
	}
}

// Build deterministic JSON link plan sidecar for iOS, iOS-Sim, or Win64 cached static libraries.
// local
func xalExtLinkPlanJson(target string, outPath string, objPath string, parseHits int64, parseMisses int64, objHit bool, dbgP bool) string {
	cmd := func() any {
		if alEqual(target, "aarch64-apple-ios") {
			return []any{"clang", "-arch", "arm64", "-mios-version-min=17.0", "-Wl,-dead_strip", outPath}
		} else if alEqual(target, "aarch64-apple-ios-sim") {
			return []any{"clang", "-arch", "arm64", "-mios-simulator-version-min=17.0", "-Wl,-dead_strip", outPath}
		} else if alTruthy(dbgP) {
			return []any{
				"lld-link",
				"/nologo",
				"/debug:dwarf",
				"/subsystem:console",
				outPath,
				"kernel32.lib",
				"ws2_32.lib",
				"bcrypt.lib",
				"libcmt.lib",
			}
		} else {
			return []any{
				"lld-link",
				"/nologo",
				"/subsystem:console",
				outPath,
				"kernel32.lib",
				"ws2_32.lib",
				"bcrypt.lib",
				"libcmt.lib",
			}
		}
	}()
	return bytesConcat(
		[]any{
			"{\n",
			"  \"target\": ",
			xalJsonStr(target),
			",\n",
			"  \"archive\": ",
			xalJsonStr(outPath),
			",\n",
			"  \"object\": ",
			xalJsonStr(objPath),
			",\n",
			"  \"link_cmd\": ",
			xalMachoJsonArr(cmd, nil),
			",\n",
			"  \"mod_parse_hits\": ",
			alStr(parseHits),
			",\n",
			"  \"mod_parse_misses\": ",
			alStr(parseMisses),
			",\n",
			"  \"obj_hit\": ",
			func() any { if alTruthy(objHit) { return "true" }; return "false" }(),
			",\n",
			"  \"debug\": ",
			func() any { if alTruthy(dbgP) { return "true" }; return "false" }(),
			"\n",
			"}\n",
		},
	)
}

// Incremental cached static-library builder for `aarch64-apple-ios`, `aarch64-apple-ios-sim`, and `x86_64-pc-windows-msvc`.
// Emits an 8-byte aligned Apple/BSD `__.SYMDEF SORTED` `.a` (iOS/iOS-sim, `--lib`) or standard COFF `.lib` (Win64).
// !caps: (!io !fs !exec !actors !try)
func xalBuildExtTargetManifest(target string, manifestPath string, outPath string, compiler []any, cacheDir string, wbPair XalIntpair, tTot0 int64) (any, any) {
	nw := func() any { if (alHead(wbPair) <= 0) { return xalDefaultWorkers() }; return alHead(wbPair) }()
	compKey := alAt(compiler, 1)
	compilerLabel := alAt(compiler, 2)
	keyPath := alVecGetOr(compiler, 5, nil)
	stagingDir := alVecGetOr(compiler, 6, nil)
	stageInfo := alVecGetOr(compiler, 8, nil)
	preUpaths := alVecGetOr(compiler, 9, nil)
	tcMode := alVecGetOr(compiler, 10, "")
	acrM := xalAcrModeOf(tcMode)
	isWin := alEqual(target, "x86_64-pc-windows-msvc")
	tScan0 := sysTimeNs()
	if (!(alEqual(acrM, ""))) {
		return xalFailStaged(
			stageInfo,
			alCat("--acr / --acr-coop is not supported on --target ", target, " in alien-link"),
		)
	} else {
		userPaths, merr := func() any { if alTruthy(preUpaths) { return alValues(preUpaths, nil) }; return xalReadManifest(manifestPath) }()
		if alTruthy(merr) {
			return xalFailStaged(stageInfo, merr)
		} else {
			planP := alCat(outPath, func() any { if alTruthy(isWin) { return ".win64-link.json" }; return ".ios-link.json" }())
			planErr := xalMachoPlanSafeErr(
				planP,
				cacheDir,
				keyPath,
				stagingDir,
				compilerLabel,
				manifestPath,
				userPaths,
			)
			if alTruthy(planErr) {
				return xalFailStaged(stageInfo, planErr)
			} else {
				fstats, srcMap, ferr := xalHashAllSourcesWithSrcs(userPaths, nw)
				if alTruthy(ferr) {
					return xalFailStaged(stageInfo, ferr)
				} else {
					fvec := alApply(vec, fstats)
					nUser := alLen(fvec)
					metas, modOwner, parseHits, parseMisses := xalMachoLoadMetasLoop(0, nUser, fvec, srcMap, compKey, cacheDir, nil, map[any]any{}, 0, 0)
					scanNs := alWrap((sysTimeNs() - tScan0))
					tComp0 := sysTimeNs()
					topoIdxs := xalMachoTopoAll(0, nUser, metas, modOwner, map[any]any{}, nil)
					ordHashes := xalMachoIdxField(topoIdxs, fvec, 4, nil)
					objPath, objBytes, objHit, oerr := xalExtEnsureObj(target, topoIdxs, fvec, ordHashes, srcMap, compiler, tcMode, cacheDir)
					if alTruthy(oerr) {
						return xalFailStaged(stageInfo, oerr)
					} else {
						compNs := alWrap((sysTimeNs() - tComp0))
						tLnk0 := sysTimeNs()
						arBytes := func() any { if alTruthy(isWin) { return xalCoffLibPack("app.obj", objBytes) }; return xalBsdArPack("app.o", objBytes) }()
						planJson := xalExtLinkPlanJson(
							target,
							outPath,
							objPath,
							parseHits,
							parseMisses,
							objHit,
							xalDbgModeP(tcMode),
						)
						linkErr := xalMachoPublishPair(outPath, arBytes, planP, planJson, stageInfo)
						if alTruthy(linkErr) {
							return xalFailStaged(stageInfo, linkErr)
						} else {
							lnkNs := alWrap((sysTimeNs() - tLnk0))
							totNs := alWrap((sysTimeNs() - tTot0))
							outBs := alOr(xalReadInput(outPath), func() any { return "" })
							outSz := alLen(outBs)
							xalCleanupStageInfo(stageInfo)
							return []any{
								outPath,
								manifestPath,
								compilerLabel,
								cacheDir,
								nUser,
								nUser,
								nil,
								parseHits,
								parseMisses,
								parseHits,
								parseMisses,
								objHit,
								nil,
								alWrap(alDiv(alWrap((scanNs + 50000)), 100000)),
								alWrap(alDiv(alWrap((compNs + 50000)), 100000)),
								0,
								alWrap(alDiv(alWrap((lnkNs + 50000)), 100000)),
								alWrap(alDiv(alWrap((totNs + 50000)), 100000)),
								outSz,
								alLen(objBytes),
								0,
								0,
								0,
								0,
								0,
								target,
								planP,
							}, nil
						}
					}
				}
			}
		}
	}
}

// True when `tc-mode` carries the `-g` / `--debug-info` (`+dbg`) flag.
func xalDbgModeP(tcMode string) bool {
	return (stringFind(tcMode, "+dbg", 0) >= 0)
}

// Decode a hex-encoded byte string `s` from `i` to `n`.
// local
func xalDbgHexDecode(s string, i int64, n int64, acc XalStrlist) string {
	if (alWrap((i + 1)) >= n) {
		return bytesConcat(reverse(acc))
	} else {
		hi := xalHexNib(alAt(s, i))
		lo := xalHexNib(alAt(s, alWrap((i + 1))))
		if ((hi < 0) || (lo < 0)) {
			return bytesConcat(reverse(acc))
		} else {
			return xalDbgHexDecode(s, alWrap((i + 2)), n, alCons(bytesByte((alWrap(alShl(hi, 4)) | lo)), acc))
		}
	}
}

// Extract all `+dmap:<hex>` `--debug-prefix-map` `(old . new)` pairs from `tc-mode` in CLI order.
// local
func xalDbgExtractMaps(tcMode string, pos int64, acc []XalStrpair) []XalStrpair {
	hit := stringFind(tcMode, "+dmap:", pos)
	if (hit < 0) {
		return reverse(acc)
	} else {
		hs := alWrap((hit + 6))
		nxt := stringFind(tcMode, "+", hs)
		he := func() any { if (nxt < 0) { return alLen(tcMode) }; return nxt }()
		raw := xalDbgHexDecode(alSub(tcMode, hs, he), 0, alWrap((he - hs)), nil)
		eqp := stringFind(raw, "=", 0)
		acc2 := func() any { if (eqp > 0) { return alCons(alCons(alSub(raw, 0, eqp), alSub(raw, alWrap((eqp + 1)), alLen(raw))), acc) }; return acc }()
		return xalDbgExtractMaps(tcMode, he, acc2)
	}
}

// Format `s` as an Alien double-quoted string literal escaping `\`, `"`, `\n`, `\r`, `\t` and dropping raw controls.
// local
func xalDbgLispStrLoop(s string, i int64, n int64, acc XalStrlist) string {
	if (i >= n) {
		return alCat("\"", bytesConcat(reverse(acc)), "\"")
	} else {
		c := alAt(s, i)
		return xalDbgLispStrLoop(
			s,
			alWrap((i + 1)),
			n,
			func() any {
				if (c == 92) {
					return alCons("\\\\", acc)
				} else if (c == 34) {
					return alCons("\\\"", acc)
				} else if (c == 10) {
					return alCons("\\n", acc)
				} else if (c == 13) {
					return alCons("\\r", acc)
				} else if (c == 9) {
					return alCons("\\t", acc)
				} else if ((c < 32) || (c == 127)) {
					return acc
				} else {
					return alCons(bytesByte(c), acc)
				}
			}(),
		)
	}
}

// Format a list of strings as an Alien string list literal `("a" "b" ...)`.
// local
func xalDbgLispSlist(xs XalStrlist, acc XalStrlist) string {
	if (xs == nil) {
		return alCat("(", bytesConcat(reverse(acc)), ")")
	} else {
		return xalDbgLispSlist(
			alTail(xs),
			alCons(alCat(func() any { if (acc == nil) { return "" }; return " " }(), xalDbgLispStrLoop(alHead(xs), 0, alLen(alHead(xs)), nil)), acc),
		)
	}
}

// Format a list of `(old . new)` pairs as an Alien alist literal `(("old" . "new") ...)`.
// local
func xalDbgLispPlist(ps []XalStrpair, acc XalStrlist) string {
	if (ps == nil) {
		return alCat("(", bytesConcat(reverse(acc)), ")")
	} else {
		p := alHead(ps)
		return xalDbgLispPlist(
			alTail(ps),
			alCons(alCat(func() any { if (acc == nil) { return "" }; return " " }(), "(", xalDbgLispStrLoop(alHead(p), 0, alLen(alHead(p)), nil), " . ", xalDbgLispStrLoop(alTail(p), 0, alLen(alTail(p)), nil), ")"), acc),
		)
	}
}

// Resolve the current working directory via `pwd`, falling back to `"/"`.
// local
// !caps: (!exec !try)
func xalDbgCwd() string {
	r := sysExec([]any{"pwd"}, "")
	o := alHead(alTail(r))
	if ((alHead(r) == 0) && (alLen(o) > 1)) {
		return alSub(o, 0, alWrap((alLen(o) - 1)))
	} else {
		return "/"
	}
}

// Make relative paths absolute against `cwd` while preserving manifest order.
// local
func xalDbgAbsPaths(cwd string, ps XalStrlist, acc XalStrlist) XalStrlist {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		ap := func() any { if ((alLen(p) > 0) && (alAt(p, 0) == 47)) { return p }; return xalPathJoin(cwd, p) }()
		return xalDbgAbsPaths(cwd, alTail(ps), alCons(ap, acc))
	}
}

// Collect source hashes from `fvec` in manifest order `0..n-1`.
// local
func xalDbgOrderedHashes(fvec []any, i int64, n int64, acc XalStrlist) XalStrlist {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xalDbgOrderedHashes(fvec, alWrap((i + 1)), n, alCons(alAt(alAt(fvec, i), 4), acc))
	}
}

// True when `bs` begins with a valid 64-byte ELF header (`\x7fELF`).
// local
func xalDbgElfValidP(bs any) bool {
	return (stringp(bs) &&
		(alLen(bs) >= 64) &&
		(alAt(bs, 0) == 127) &&
		(alAt(bs, 1) == 69) &&
		(alAt(bs, 2) == 76) &&
		(alAt(bs, 3) == 70))
}

// Build compiler argv for Linux ELF64 `-g` build using the verified compiler snapshot, placing compiler-side flags after `--`.
// local
func xalDbgCompileArgv(compBin string, target string, tcMode string, manPath string, outElf string, dbgSpec string) XalStrlist {
	isA64 := alEqual(target, "aarch64-linux")
	o2 := xalO2ModeP(tcMode)
	acr := xalAcrModeOf(tcMode)
	vir := xalVerifyIrModeP(tcMode)
	plus := stringFind(tcMode, "+", 0)
	tcm := func() any { if (plus < 0) { return tcMode }; return alSub(tcMode, 0, plus) }()
	entry := func() any {
		if (!(alEqual(acr, ""))) {
			if alTruthy(isA64) {
				return "xa-acr-compile-a64-elf-opts"
			} else {
				return "xa-acr-compile-elf-opts"
			}
		} else if alTruthy(vir) {
			return "xa-compile-air-elf-verified"
		} else if alTruthy(isA64) {
			return "xa-compile-air-a64-elf-dbg"
		} else {
			return "xa-compile-air-m4b-elf-dbg"
		}
	}()
	argsS := func() any {
		if (!(alEqual(acr, ""))) {
			return alCat("(", func() any { if alTruthy(o2) { return "t " }; return "nil " }(), func() any { if alEqual(acr, "acr-coop") { return "nil " }; return "t " }(), "nil \"all\" nil ", dbgSpec, ")")
		} else if alTruthy(vir) {
			return alCat("(\"all\" t nil t ", func() any { if alTruthy(o2) { return "t " }; return "nil " }(), "nil nil ", func() any { if alTruthy(isA64) { return "t " }; return "nil " }(), dbgSpec, ")")
		} else {
			return alCat("(\"all\" t nil t ", func() any { if alTruthy(o2) { return "t " }; return "nil " }(), "nil nil ", dbgSpec, ")")
		}
	}()
	b0 := []any{compBin, "--call", entry, "--aln-manifest", manPath, "--args", argsS, "--out-elf", outElf}
	b1 := func() any {
		if alEqual(tcm, "strict") {
			return append(b0, []any{"--strict-types"})
		} else if alEqual(tcm, "notc") {
			return append(b0, []any{"--no-typecheck"})
		} else {
			return b0
		}
	}()
	lse := func() any { if alTruthy(isA64) { return xalA64LseDdFlag(tcMode) }; return nil }()
	dp := func() any { if alTruthy(isA64) { return xalA64DpDdFlag(tcMode) }; return nil }()
	fpc := (stringFind(tcMode, "+fp-contract=fast", 0) >= 0)
	extra := append(
		func() any { if alTruthy(vir) { return []any{"--verify-ir"} }; return nil }(),
		append(
			func() any { if alTruthy(fpc) { return []any{"--fp-contract=fast"} }; return nil }(),
			append(
				func() any { if alTruthy(lse) { return []any{lse} }; return nil }(),
				func() any { if alTruthy(dp) { return []any{dp} }; return nil }(),
			),
		),
	)
	if alTruthy(extra) {
		return append(b1, alCons("--", extra))
	} else {
		return b1
	}
}

// Re-verify every manifest source file still matches its pre-compile digest before publishing to the cache.
// local
// !caps: (!fs-ro !try)
func xalDbgHashesMatchP(ps XalStrlist, hs XalStrlist) bool {
	if (ps == nil) {
		return (hs == nil)
	} else if (hs == nil) {
		return nil
	} else if (xalReadMatchingSource(alHead(ps), alHead(hs)) == nil) {
		return nil
	} else {
		return xalDbgHashesMatchP(alTail(ps), alTail(hs))
	}
}

// Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` when `--bss-size > 180224`.
// local
func xalDbgPatchBssSize(bs string, bssSize int64) *string {
	return xalDbgPatchElfBssSize(bs, bssSize)
}

// Compile or reuse a content-addressed whole-program Linux ELF64 `-g` executable in `cache-dir` with key-bound SHA-256 verification.
// local
// !caps: (!io !fs !exec !try)
func xalDbgEnsureElf(target string, absPaths XalStrlist, ordHashes XalStrlist, compiler []any, tcMode string, bssSize int64, cacheDir string, cwd string) (any, any, any) {
	compKey := alAt(compiler, 1)
	dkey := xalHash16Multi(alCons("elf-dbg-v2", alCons(compKey, alCons(target, alCons(tcMode, alCons(alStr(bssSize), alCons(cwd, append(absPaths, ordHashes))))))))
	elfPath := xalPathJoin(cacheDir, alCat("elfdbg_", dkey, ".elf"))
	shaPath := xalPathJoin(cacheDir, alCat("elfdbg_", dkey, ".sha256"))
	cElf := xalReadInput(elfPath)
	cSha := xalReadInput(shaPath)
	hitP := alAnd(
		xalDbgElfValidP(cElf),
		func() any {
			return (stringp(cSha) && alEqual(xalSha256Hex(alCat("ELF-DBG-V2\n", dkey, "\n", cElf)), cSha))
		},
	)
	if alTruthy(hitP) {
		return cElf, true, nil
	} else {
		snap0 := alAt(compiler, 0)
		compBytes := alVecGetOr(compiler, 7, nil)
		compBin := func() any {
			if (stringp(snap0) && (alLen(snap0) > 0)) {
				return snap0
			} else if stringp(compBytes) {
				return xalEnsureCachedCompilerSnap(cacheDir, compKey, compBytes)
			} else {
				return nil
			}
		}()
		if (compBin == nil) {
			return nil, nil, "Cannot materialize private compiler snapshot for -g ELF64 build"
		} else {
			tag := alStr(sysTimeNs())
			tmpMan := alCat(elfPath, ".man.", tag)
			tmpElf := alCat(elfPath, ".tmp.", tag)
			tmpSha := alCat(shaPath, ".tmp.", tag)
			pmaps := xalDbgExtractMaps(tcMode, 0, nil)
			dspec := alCat("(", xalDbgLispStrLoop(cwd, 0, alLen(cwd), nil), " ", xalDbgLispSlist(reverse(absPaths), nil), " () ", xalDbgLispPlist(pmaps, nil), " nil)")
			wmOk := bytesWriteFile(bytesConcat(xalMachoManLines(absPaths, nil)), tmpMan, 384)
			if (!alTruthy(wmOk)) {
				xaTry(
					func() any {
						return sysUnlink(tmpMan)
					},
				)
				return nil, nil, "Cannot write temporary manifest for -g ELF64 build"
			} else {
				ex := sysExec(xalDbgCompileArgv(compBin, target, tcMode, tmpMan, tmpElf, dspec), "")
				xaTry(
					func() any {
						return sysUnlink(tmpMan)
					},
				)
				if (!(alHead(ex) == 0)) {
					xaTry(
						func() any {
							return sysUnlink(tmpElf)
						},
					)
					return nil, nil, alCat("-g ELF64 compile failed: ", nth(2, ex), alHead(alTail(ex)))
				} else if (!(alTruthy(xalDbgHashesMatchP(absPaths, ordHashes)))) {
					xaTry(
						func() any {
							return sysUnlink(tmpElf)
						},
					)
					return nil, nil, "Source changed during -g ELF64 build"
				} else {
					bs0 := xalReadInput(tmpElf)
					if (!alTruthy(xalDbgElfValidP(bs0))) {
						xaTry(
							func() any {
								return sysUnlink(tmpElf)
							},
						)
						return nil, nil, "Invalid ELF64 binary emitted for -g build"
					} else {
						bs := xalDbgPatchBssSize(bs0, bssSize)
						if (bs == nil) {
							xaTry(
								func() any {
									return sysUnlink(tmpElf)
								},
							)
							return nil, nil, "Cannot patch RW PT_LOAD p_memsz and .bss sh_size for --bss-size in -g ELF64"
						} else {
							wroteP := alOr((bssSize == 180224), func() any { return bytesWriteFile(bs, tmpElf, 384) })
							dig := xalSha256Hex(alCat("ELF-DBG-V2\n", dkey, "\n", bs))
							chOk := alAnd(
								wroteP,
								func() any {
									return (alHead(sysExec([]any{"/bin/chmod", "0600", tmpElf}, "")) == 0)
								},
							)
							pubOk := alAnd(
								chOk,
								func() any {
									return alAnd(
										bytesWriteFile(dig, tmpSha, 384),
										func() any {
											return alAnd(sysRename(tmpElf, elfPath), func() any { return sysRename(tmpSha, shaPath) })
										},
									)
								},
							)
							if alTruthy(pubOk) {
								return bs, nil, nil
							} else {
								xaTry(
									func() any {
										return sysUnlink(tmpElf)
									},
								)
								xaTry(
									func() any {
										return sysUnlink(tmpSha)
									},
								)
								return nil, nil, alCat("Cannot publish cached -g ELF64 binary: ", elfPath)
							}
						}
					}
				}
			}
		}
	}
}

// Whole-program cached Linux ELF64 `-g` builder preserving full DWARF sections across all manifest modules.
// !caps: (!io !fs !exec !actors !try)
func xalBuildLinuxDbgManifest(target string, manifestPath string, outElf string, compiler []any, cacheDir string, wbPair XalIntpair, tTot0 int64) any {
	nw := func() any { if (alHead(wbPair) <= 0) { return xalDefaultWorkers() }; return alHead(wbPair) }()
	bssSize := alTail(wbPair)
	compilerLabel := alAt(compiler, 2)
	keyPath := alVecGetOr(compiler, 5, nil)
	stagingDir := alVecGetOr(compiler, 6, nil)
	stageInfo := alVecGetOr(compiler, 8, nil)
	preUpaths := alVecGetOr(compiler, 9, nil)
	tcMode := alVecGetOr(compiler, 10, "")
	tScan0 := sysTimeNs()
	planPath := xalPathJoin(cacheDir, xalPlanFileNameFor(target))
	if (bssSize < 180224) {
		return xalFailStaged(
			stageInfo,
			"--bss-size < 180224 is not supported with -g (minimum runtime BSS is 180224)",
		)
	} else {
		return xalLetChain(
			xalFailStaged(stageInfo),
			(bindOk(calias(cerr), xalOutputCacheAlias(outElf, cacheDir, keyPath, planPath, stagingDir)))(
				failIf(calias),
				func() any {
					_, _ = func() any { if alTruthy(preUpaths) { return alValues(preUpaths, nil) }; return xalReadManifest(manifestPath) }()
					return nil
				}(),
				func() any {
					_, _ = func() any { if ((!alTruthy(merr)) && (preUpaths == nil)) { return xalOutputInputAlias(outElf, alCons(compilerLabel, alCons(manifestPath, userPaths))) }; return alValues(nil, nil) }()
					return nil
				}(),
				failIf(merr),
				failIf(aliasErr),
				failWhen(alias, alCat("XAO output aliases a build input: ", alias)),
				bindOk(fstats(srcMap, ferr), xalHashAllSourcesWithSrcs(userPaths, nw)),
			),
			func() any {
				dupErr := xalManifestDupErrWithSrcs(userPaths, nw, srcMap)
				if stringp(dupErr) {
					return xalFailStaged(stageInfo, dupErr)
				} else {
					fvec := alApply(vec, fstats)
					nUser := alLen(fvec)
					cwd := xalDbgCwd()
					absPaths := xalDbgAbsPaths(cwd, userPaths, nil)
					ordHashes := xalDbgOrderedHashes(fvec, 0, nUser, nil)
					scanNs := alWrap((sysTimeNs() - tScan0))
					tComp0 := sysTimeNs()
					elfBytes, hitP, cerr2 := xalDbgEnsureElf(target, absPaths, ordHashes, compiler, tcMode, bssSize, cacheDir, cwd)
					if alTruthy(cerr2) {
						return xalFailStaged(stageInfo, cerr2)
					} else {
						compNs := alWrap((sysTimeNs() - tComp0))
						tLnk0 := sysTimeNs()
						if (!(alTruthy(xalPublishElfWithStage(elfBytes, outElf, stageInfo)))) {
							return xalFailStaged(stageInfo, alCat("Failed to publish -g ELF64 atomically to ", outElf))
						} else {
							lnkNs := alWrap((sysTimeNs() - tLnk0))
							totNs := alWrap((sysTimeNs() - tTot0))
							hits := func() any { if alTruthy(hitP) { return 1 }; return 0 }()
							misses := func() any { if alTruthy(hitP) { return 0 }; return 1 }()
							xalCleanupStageInfo(stageInfo)
							return alValues([]any{
								outElf,
								manifestPath,
								compilerLabel,
								cacheDir,
								nUser,
								nUser,
								true,
								hits,
								misses,
								hits,
								misses,
								hitP,
								true,
								alWrap(alDiv(alWrap((scanNs + 50000)), 100000)),
								alWrap(alDiv(alWrap((compNs + 50000)), 100000)),
								0,
								alWrap(alDiv(alWrap((lnkNs + 50000)), 100000)),
								alWrap(alDiv(alWrap((totNs + 50000)), 100000)),
								alLen(elfBytes),
								0,
								0,
								0,
								0,
								0,
								0,
								"linux-dbg-elf",
								target,
							}, nil)
						}
					}
				}
			}(),
		)
	}
}

