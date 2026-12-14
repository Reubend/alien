// [Alien pure view (go) | 11 fns, 0 structs | 9 effectful]
// effects: sys-exec=8
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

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
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alVecMaxLen[T any](v []T) int {
	switch any(v).(type) {
	case []uint8:
		return 268435456
	case []int32, []float32:
		return 134217724
	default:
		return 33554432
	}
}
func alVecAppend[T any](a, b []T) []T {
	if len(a)+len(b) > alVecMaxLen(a) {
		panic("vector size limit exceeded")
	}
	out := make([]T, len(a)+len(b))
	copy(out, a)
	copy(out[len(a):], b)
	return out
}
func alVecPush[T any](v []T, x T) []T {
	if len(v) >= 33554432 {
		panic("vector size limit exceeded")
	}
	out := make([]T, len(v)+1)
	copy(out, v)
	out[len(v)] = x
	return out
}
func alVecPushI32(v []int32, x int64) []int32 {
	if x < -2147483648 || x > 2147483647 {
		panic("i32 out of range")
	}
	if len(v) >= 134217724 {
		panic("vector size limit exceeded")
	}
	out := make([]int32, len(v)+1)
	copy(out, v)
	out[len(v)] = int32(x)
	return out
}
func alVecPushU8(v []uint8, x int64) []uint8 {
	if x < 0 || x > 255 {
		panic("u8 out of range")
	}
	if len(v) >= 268435456 {
		panic("vector size limit exceeded")
	}
	out := make([]uint8, len(v)+1)
	copy(out, v)
	out[len(v)] = uint8(x)
	return out
}
func alVecPushF32(v []float32, x float64) []float32 {
	if len(v) >= 134217724 {
		panic("vector size limit exceeded")
	}
	out := make([]float32, len(v)+1)
	copy(out, v)
	out[len(v)] = float32(x)
	return out
}
func alVecSub[T any](v []T, lo, hi int64) []T {
	if lo < 0 || hi < lo || hi > int64(len(v)) {
		panic("Index out of bounds")
	}
	out := make([]T, hi-lo)
	copy(out, v[lo:hi])
	return out
}
func alVecTake[T any](v []T, k int64) []T { return alVecSub(v, 0, k) }
func alVecDrop[T any](v []T, k int64) []T { return alVecSub(v, k, int64(len(v))) }
func alVecTail[T any](v []T) []T { return alVecSub(v, 1, int64(len(v))) }

// Check that no internal `__xar_t21_vecop` marker leaked into rendered output.
// local
func xarT21StCleanP(out string) bool {
	return ((alLen(out) > 0) && (!(alTruthy(xarStrContainsP(out, "__xar_t21_vecop")))))
}

// Build the six-family compound-length and six-builtin Alien fixture rendered across all 10 targets.
// local
func xarT21StFixtureSrc() string {
	return alCat("(def (join-vec M N) ((a (vec i64 M)) (b (vec i64 N))) -> (vec i64 (+ M N))\n", "  (vec-append a b))\n", "(def (push-i64 N) ((v (i64-vec N)) (x i64)) -> (i64-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-f64 N) ((v (f64-vec N)) (x f64)) -> (f64-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-f32 N) ((v (f32-vec N)) (x f64)) -> (f32-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-i32 N) ((v (i32-vec N)) (x i64)) -> (i32-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-u8 N) ((v (u8-vec N)) (x i64)) -> (u8-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (join-u8 M N) ((a (u8-vec M)) (b (u8-vec N))) -> (u8-vec (+ M N))\n", "  (vec-append a b))\n", "(def (slice-i64 N) ((v (i64-vec N)) (lo i64) (hi i64)) -> i64-vec\n", "  (vec-sub v lo hi))\n", "(def (take-f64 N) ((v (f64-vec N)) (k i64)) -> f64-vec\n", "  (vec-take v k))\n", "(def (drop-i32 N) ((v (i32-vec N)) (k i64)) -> i32-vec\n", "  (vec-drop v k))\n", "(def (tail-u8 N) ((v (u8-vec (+ N 1)))) -> (u8-vec N)\n", "  (vec-tail v))\n", "(def (double-len N) ((v (f64-vec (* 2 N)))) -> (f64-vec (- (* 2 N) 1))\n", "  (vec-tail v))\n", "(def (bor-join M N) ((a (&f64-vec M)) (b (&f64-vec N))) -> (f64-vec (+ M N))\n", "  (vec-append a b))\n")
}

// Verify all 10 targets render compound linear lengths and six-family checked helpers with zero marker leaks.
// local
// !caps: !try
func xarT21StAllTargets() bool {
	src := xarT21StFixtureSrc()
	okPy, py := xarT15TestTryRender(src, "py")
	okJs, js := xarT15TestTryRender(src, "js")
	okTs, ts := xarT15TestTryRender(src, "ts")
	okRs, rs := xarT15TestTryRender(src, "rust")
	okGo, go_ := xarT15TestTryRender(src, "go")
	okCpp, cpp := xarT15TestTryRender(src, "cpp")
	okErl, erl := xarT15TestTryRender(src, "erl")
	okSw, sw := xarT15TestTryRender(src, "swift")
	okKt, kt := xarT15TestTryRender(src, "kotlin")
	okCmp, cmp := xarT15TestTryRender(src, "compact")
	return (alTruthy(okPy) &&
		alTruthy(xarT21StCleanP(py)) &&
		alTruthy(xarT15TestHasList(
			py,
			[]any{
				"from typing import",
				"Annotated",
				"Sequence[float]",
				"Annotated[Sequence[float], \"M\"]",
				"\"(+ M N)\"",
				"\"(- (* 2 N) 1)\"",
				"al_vec_append(",
				"al_i64_vec_push(",
				"al_f64_vec_push(",
				"al_f32_vec_push(",
				"al_i32_vec_push(",
				"al_u8_vec_push(",
				"al_vec_sub(",
				"al_vec_take(",
				"al_vec_drop(",
				"al_vec_tail(",
			},
		)) &&
		alTruthy(okJs) &&
		alTruthy(xarT21StCleanP(js)) &&
		alTruthy(xarT15TestHasList(
			js,
			[]any{
				"alVecAppend(",
				"alVecPushI64(",
				"alVecPush(",
				"alVecSub(",
				"alVecTake(",
				"alVecDrop(",
				"alVecTail(",
			},
		)) &&
		alTruthy(okTs) &&
		alTruthy(xarT21StCleanP(ts)) &&
		alTruthy(xarT15TestHasList(
			ts,
			[]any{
				"/* len=(+ M N) */",
				"/* len=(* 2 N) */",
				"/* len=(- (* 2 N) 1) */",
				"Readonly<Float64Array> /* len=M */",
				"alVecAppend(",
				"alVecPushI64(",
				"alVecPush(",
				"alVecSub(",
			},
		)) &&
		(!(alTruthy(xarStrContainsP(ts, "function joinVec<")))) &&
		alTruthy(okRs) &&
		alTruthy(xarT21StCleanP(rs)) &&
		alTruthy(xarT15TestHasList(
			rs,
			[]any{
				"/* len=(+ M N) */",
				"/* len=(* 2 N) */",
				"al_vec_append(a, b)",
				"al_vec_append(",
				"al_vec_append_u8(",
				"al_vec_push(",
				"al_vec_push_i32(",
				"al_vec_push_u8(",
				"al_vec_push_f32(",
				"al_vec_sub(",
				"al_vec_take(",
				"al_vec_drop(",
				"al_vec_tail(",
			},
		)) &&
		(!(alTruthy(xarStrContainsP(rs, "fn join_vec<")))) &&
		alTruthy(okGo) &&
		alTruthy(xarT21StCleanP(go_)) &&
		alTruthy(xarT15TestHasList(
			go_,
			[]any{
				"/* len=(+ M N) */",
				"/* len=(* 2 N) */",
				"alVecAppend(",
				"alVecPush(",
				"alVecPushI32(",
				"alVecPushU8(",
				"alVecPushF32(",
				"alVecSub(",
				"alVecTake(",
				"alVecDrop(",
				"alVecTail(",
			},
		)) &&
		(!(alTruthy(xarStrContainsP(go_, "func joinVec[")))) &&
		alTruthy(okCpp) &&
		alTruthy(xarT21StCleanP(cpp)) &&
		alTruthy(xarT15TestHasList(
			cpp,
			[]any{
				"/* len=(+ M N) */",
				"/* len=(* 2 N) */",
				"al_vec_append(",
				"al_vec_push(",
				"al_vec_sub(",
				"al_vec_take(",
				"al_vec_drop(",
				"al_vec_tail(",
			},
		)) &&
		alTruthy(okErl) &&
		alTruthy(xarT21StCleanP(erl)) &&
		alTruthy(xarT15TestHasList(
			erl,
			[]any{
				"al_vec_append(",
				"al_vec_append_u8(",
				"al_i64_vec_push(",
				"al_f64_vec_push(",
				"al_f32_vec_push(",
				"al_i32_vec_push(",
				"al_u8_vec_push(",
				"al_vec_sub(",
				"al_vec_take(",
				"al_vec_drop(",
				"al_vec_tail(",
			},
		)) &&
		alTruthy(okSw) &&
		alTruthy(xarT21StCleanP(sw)) &&
		alTruthy(xarT15TestHasList(
			sw,
			[]any{
				"/* len=(+ M N) */",
				"alVecAppend(",
				"alVecPush(",
				"alVecPushI32(",
				"alVecPushU8(",
				"alVecPushF32(",
				"alVecSub(",
				"alVecTake(",
				"alVecDrop(",
				"alVecTail(",
			},
		)) &&
		(!(alTruthy(xarStrContainsP(sw, "func joinVec<")))) &&
		alTruthy(okKt) &&
		alTruthy(xarT21StCleanP(kt)) &&
		alTruthy(xarT15TestHasList(
			kt,
			[]any{
				"/* len=(+ M N) */",
				"alVecAppend(",
				"alVecPush(",
				"alVecSub(",
				"alVecTake(",
				"alVecDrop(",
				"alVecTail(",
			},
		)) &&
		(!(alTruthy(xarStrContainsP(kt, "fun <M")))) &&
		alTruthy(okCmp) &&
		alTruthy(xarT15TestHasList(
			cmp,
			[]any{
				"(vec i64 (+ M N))",
				"(f64-vec (- (* 2 N) 1))",
				"(vec-append a b)",
				"(vec-push v x)",
				"(vec-sub v lo hi)",
				"(vec-take v k)",
				"(vec-drop v k)",
				"(vec-tail v)",
			},
		)))
}

// Execute rendered Python fixture and verify all six families, fresh results, and checked range/bounds/type traps.
// local
// !caps: (!io !fs !exec !try)
func xarT21StRunPy(td any) bool {
	ok, py := xarT15TestTryRender(xarT21StFixtureSrc(), "py")
	if (!alTruthy(ok)) {
		return nil
	} else {
		tail := alCat("def _tr(f):\n", "    try: f(); return 'NOERR'\n", "    except Exception as e: return type(e).__name__\n", "r1 = join_vec([1, 2], [3])\n", "r2 = push_i64([10, 20], 30)\n", "r3 = push_f64([1.5], 2)\n", "r4 = push_f32([1.0], 0.1)\n", "r5 = push_i32([1], -2147483648)\n", "r6 = push_u8([0], 255)\n", "r7 = slice_i64([10, 20, 30, 40], 1, 3)\n", "r8 = take_f64([1.0, 2.0, 3.0], 2)\n", "r9 = drop_i32([1, 2, 3], 1)\n", "r10 = tail_u8([9, 8, 7])\n", "e_u8 = _tr(lambda: push_u8([1], 256))\n", "e_i32 = _tr(lambda: push_i32([1], 2147483648))\n", "e_i64 = _tr(lambda: push_i64([1], 1 << 63))\n", "e_neg = _tr(lambda: slice_i64([1, 2], -1, 1))\n", "e_bool = _tr(lambda: slice_i64([1, 2], True, 2))\n", "e_empty = _tr(lambda: tail_u8([]))\n", "e_kind = _tr(lambda: join_vec(42, [1]))\n", "print(f'{r1}|{r2}|{r3}|{len(r4)}|{r4[1] != 0.1}|{r5}|{r6}|{r7}|{r8}|{r9}|{r10}|{e_u8}|{e_i32}|{e_i64}|{e_neg}|{e_bool}|{e_empty}|{e_kind}')\n")
		return xarStRunPy(
			td,
			"t21c-py",
			py,
			tail,
			"[1, 2, 3]|[10, 20, 30]|[1.5, 2.0]|2|True|[1, -2147483648]|[0, 255]|[20, 30]|[1.0, 2.0]|[2, 3]|[8, 7]|ValueError|ValueError|ValueError|IndexError|TypeError|IndexError|TypeError",
		)
	}
}

// Execute rendered JS fixture in Node and verify TypedArray family preservation, fresh copies, and checked traps.
// local
// !caps: (!io !fs !exec !try)
func xarT21StRunJs(td any) bool {
	nb := xarWhichCached("node", alCat(td, "/x"))
	if alEqual(nb, "") {
		xarSkip("node", "t21c js run", alCat(td, "/x"))
		return true
	} else {
		ok, js := xarT15TestTryRender(xarT21StFixtureSrc(), "js")
		if (!alTruthy(ok)) {
			return nil
		} else {
			tail := alCat("function _tr(f) { try { f(); return 'NOERR'; } catch (e) { return e.name; } }\n", "const a = new Uint8Array([1, 2]), b = new Uint8Array([3, 4]);\n", "const u = joinU8(a, b);\n", "const f64 = pushF64(new Float64Array([1.5]), 2n);\n", "const f32 = pushF32(new Float32Array([1.0]), 0.1);\n", "const i32 = pushI32(new Int32Array([5]), 2147483647n);\n", "const i64 = pushI64([10n], 20n);\n", "const sl = takeF64(f64, 1n);\n", "sl[0] = 99.0;\n", "const fresh = f64[0] === 1.5;\n", "const tl = tailU8(u);\n", "const eFam = _tr(() => alVecAppend(new Float64Array([1]), new Int32Array([1])));\n", "const eU8 = _tr(() => pushU8(a, 256n));\n", "const eI32 = _tr(() => pushI32(i32, -2147483649n));\n", "const eI64 = _tr(() => pushI64(i64, 1n << 63n));\n", "const eNeg = _tr(() => sliceI64([1n, 2n], -1n, 1n));\n", "const eEmpty = _tr(() => tailU8(new Uint8Array([])));\n", "console.log([u instanceof Uint8Array, f64 instanceof Float64Array, f32 instanceof Float32Array, i32 instanceof Int32Array, fresh, Array.from(tl).join(','), eFam, eU8, eI32, eI64, eNeg, eEmpty].join('|'));\n")
			fp := xarPathJoin(td, "t21c_js.mjs")
			_w := writeFile(fp, alCat(js, "\n", tail))
			r := sysExec([]any{nb, fp}, "")
			_u := xarSafeUnlink(fp)
			want := "true|true|true|true|true|2,3,4|TypeError|RangeError|RangeError|RangeError|RangeError|RangeError"
			if ((alHead(r) == 0) && alEqual(xarTrim(alHead(alTail(r))), want)) {
				return true
			} else {
				print(alCat("  t21c js run: rc=", alStr(alHead(r)), " out=", xarTrim(alHead(alTail(r))), " err=", xarTrim(nth(2, r))))
				return nil
			}
		}
	}
}

// Build and execute rendered Go fixture (`go vet` + `go build`), verifying all six families and checked panics.
// local
// !caps: (!io !fs !exec !try)
func xarT21StRunGo(td any) bool {
	gob := xarWhichCached("go", alCat(td, "/x"))
	if alEqual(gob, "") {
		xarSkip("go", "t21c go build+run", alCat(td, "/x"))
		return true
	} else {
		ok, go_ := xarT15TestTryRender(xarT21StFixtureSrc(), "go")
		if (!alTruthy(ok)) {
			return nil
		} else {
			dir := xarPathJoin(td, "t21c_go")
			_mk := sysMkdir(dir)
			pos := stringFind(go_, "package alien\n", 0)
			view := func() any { if (pos >= 0) { return alCat(alSub(go_, 0, pos), "package main\n", alSub(go_, alWrap((pos + 14)), alLen(go_))) }; return go_ }()
			drv := alCat("package main\nimport \"fmt\"\n", "func traps(f func()) (ok bool) { defer func() { if recover() != nil { ok = true } }(); f(); return false }\n", "func main() {\n", "\tu := joinU8([]uint8{1, 2}, []uint8{3})\n", "\tp := pushU8(u, 255)\n", "\ts := sliceI64([]int64{10, 20, 30}, 1, 3)\n", "\ttl := tailU8(u)\n", "\tpi32 := pushI32([]int32{1}, 2147483647)\n", "\tpf32 := pushF32([]float32{1.0}, 2.5)\n", "\teU8 := traps(func() { pushU8(u, 256) })\n", "\teI32 := traps(func() { pushI32(pi32, 2147483648) })\n", "\teOob := traps(func() { sliceI64([]int64{1, 2}, -1, 1) })\n", "\teEmp := traps(func() { tailU8([]uint8{}) })\n", "\tfmt.Printf(\"%d|%d|%v|%v|%d|%.1f|%v|%v|%v|%v\\n\", len(p), p[3], s, tl, pi32[1], pf32[1], eU8, eI32, eOob, eEmp)\n", "}\n")
			_m := writeFile(xarPathJoin(dir, "go.mod"), "module t21c\n\ngo 1.21\n")
			_v := writeFile(xarPathJoin(dir, "view.go"), view)
			_d := writeFile(xarPathJoin(dir, "driver_main.go"), drv)
			sh := "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin"
			r := sysExec([]any{"/bin/sh", "-c", sh, "_", gob, dir}, "")
			_rm := sysExec([]any{"/bin/rm", "-rf", "--", dir}, "")
			want := "4|255|[20 30]|[2 3]|2147483647|2.5|true|true|true|true"
			if ((alHead(r) == 0) && alEqual(xarTrim(alHead(alTail(r))), want)) {
				return true
			} else {
				print(alCat("  t21c go run: rc=", alStr(alHead(r)), " out=", xarTrim(alHead(alTail(r))), " err=", xarTrim(nth(2, r))))
				return nil
			}
		}
	}
}

// Compile and execute rendered C++20 fixture via `g++ -std=c++20`, verifying all six families and checked exceptions.
// local
// !caps: (!io !fs !exec !try)
func xarT21StRunCpp(td any) bool {
	gpp := xarWhichCached("g++", alCat(td, "/x"))
	if alEqual(gpp, "") {
		xarSkip("g++", "t21c cpp build+run", alCat(td, "/x"))
		return true
	} else {
		ok, cpp := xarT15TestTryRender(xarT21StFixtureSrc(), "cpp")
		if (!alTruthy(ok)) {
			return nil
		} else {
			srcP := xarPathJoin(td, "t21c_cpp.cpp")
			binP := xarPathJoin(td, "t21c_cpp_bin")
			drv := alCat("\n#include <iostream>\n", "template <typename F> static bool traps(F f) { try { f(); return false; } catch (const std::exception&) { return true; } }\n", "int main() {\n", "  auto u = join_u8(std::vector<uint8_t>{1, 2}, std::vector<uint8_t>{3});\n", "  auto p = push_u8(u, int64_t{255});\n", "  auto s = slice_i64(std::vector<int64_t>{10, 20, 30}, 1, 3);\n", "  auto tl = tail_u8(u);\n", "  auto pi32 = push_i32(std::vector<int32_t>{1}, int64_t{2147483647});\n", "  auto pf32 = push_f32(std::vector<float>{1.0f}, 2.5);\n", "  bool eU8 = traps([&]{ (void)push_u8(u, int64_t{256}); });\n", "  bool eI32 = traps([&]{ (void)push_i32(pi32, int64_t{2147483648LL}); });\n", "  bool eOob = traps([&]{ (void)slice_i64(std::vector<int64_t>{1, 2}, -1, 1); });\n", "  bool eEmp = traps([&]{ (void)tail_u8(std::vector<uint8_t>{}); });\n", "  std::cout << p.size() << '|' << int(p[3]) << '|' << s[0] << ',' << s[1] << '|' << int(tl[0]) << ',' << int(tl[1]) << '|' << pi32[1] << '|' << pf32[1] << '|' << eU8 << '|' << eI32 << '|' << eOob << '|' << eEmp << '\\n';\n", "  return 0;\n}\n")
			_w := writeFile(srcP, alCat(cpp, drv))
			cr := sysExec([]any{gpp, "-std=c++20", "-O0", "-o", binP, srcP}, "")
			_u1 := xarSafeUnlink(srcP)
			if (!(alHead(cr) == 0)) {
				print(alCat("  t21c cpp compile: ", xarTrim(nth(2, cr))))
				return nil
			} else {
				rr := sysExec([]any{binP}, "")
				_u2 := xarSafeUnlink(binP)
				want := "4|255|20,30|2,3|2147483647|2.5|1|1|1|1"
				if ((alHead(rr) == 0) && alEqual(xarTrim(alHead(alTail(rr))), want)) {
					return true
				} else {
					print(alCat("  t21c cpp run: got=", xarTrim(alHead(alTail(rr))), " want=", want))
					return nil
				}
			}
		}
	}
}

// Verify every non-compact target fails closed with exact `render: <op> on <fam> is not supported in <target>`.
// local
// !caps: (!io !try)
func xarT21StFailClosedOne(src string, expectPfx string, langs any) bool {
	if (langs == nil) {
		return true
	} else {
		lang := alHead(langs)
		ok, msg := xarT15TestTryRender(src, lang)
		want := alCat(expectPfx, " is not supported in ", lang)
		if ((!alTruthy(ok)) && alTruthy(xarStrContainsP(msg, want))) {
			return xarT21StFailClosedOne(src, expectPfx, alTail(langs))
		} else {
			print(alCat("  t21c fail-closed [", lang, "]: ok=", alStr(ok), " got=", msg, " want=", want))
			return nil
		}
	}
}

// Test fail-closed diagnostics for unknown family, mismatched families, and non-vector operand, plus shadowing.
// local
// !caps: (!io !try)
func xarT21StFailClosedAndShadow() bool {
	langs := []any{"py", "js", "ts", "rust", "go", "cpp", "erl", "swift", "kotlin"}
	okUnkP := xarT21StFailClosedOne("(def f (v) (vec-push v 1))\n", "render: vec-push on unknown", langs)
	okUnkA := xarT21StFailClosedOne(
		"(def f (a b) (vec-append a b))\n",
		"render: vec-append on unknown",
		langs,
	)
	okUnkS := xarT21StFailClosedOne("(def f (v) (vec-sub v 0 1))\n", "render: vec-sub on unknown", langs)
	okMis := xarT21StFailClosedOne(
		"(def f ((a (vec i64)) (b i64-vec)) (vec-append a b))\n",
		"render: vec-append on vec and i64-vec",
		langs,
	)
	okNonv := xarT21StFailClosedOne("(def f ((n i64)) (vec-tail n))\n", "render: vec-tail on i64", langs)
	shadowSrc := alCat("(def vec-push ((v i64) (x i64)) -> i64 (+ v x))\n", "(def use-top ((a i64)) -> i64 (vec-push a 1))\n", "(def use-loc ((x i64)) -> i64 (let ((vec-tail (lambda ((n i64)) -> i64 n))) (funcall vec-tail x)))\n")
	okShPy, shPy := xarT15TestTryRender(shadowSrc, "py")
	okShGo, shGo := xarT15TestTryRender(shadowSrc, "go")
	okCmpUnk, cmpUnk := xarT15TestTryRender("(def f (v) (vec-push v 1))\n", "compact")
	return (alTruthy(okUnkP) &&
		alTruthy(okUnkA) &&
		alTruthy(okUnkS) &&
		alTruthy(okMis) &&
		alTruthy(okNonv) &&
		alTruthy(okShPy) &&
		alTruthy(xarT21StCleanP(shPy)) &&
		(!(alTruthy(xarStrContainsP(shPy, "al_vec_push(")))) &&
		alTruthy(okShGo) &&
		alTruthy(xarT21StCleanP(shGo)) &&
		(!(alTruthy(xarStrContainsP(shGo, "alVecPush(")))) &&
		alTruthy(okCmpUnk) &&
		alTruthy(xarStrContainsP(cmpUnk, "(vec-push v 1)")))
}

// Run optional `tsc --noEmit --strict` and `rustc` checks on rendered TS/Rust views (`[SKIP]` when absent).
// local
// !caps: (!io !fs !exec !try)
func xarT21StRunOptTools(td any) bool {
	src := xarT21StFixtureSrc()
	okTs, ts := xarT15TestTryRender(src, "ts")
	okRs, rs := xarT15TestTryRender(src, "rust")
	tsc := xarWhichCached("tsc", td)
	okTsc := func() any {
		if alEqual(tsc, "") {
			xarSkip("tsc", "t21c ts tsc --noEmit --strict", alCat(td, "/x"))
			return true
		} else if (!alTruthy(okTs)) {
			return nil
		} else {
			tp := xarPathJoin(td, "t21c_strict.ts")
			_w := writeFile(tp, ts)
			r := sysExec([]any{tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", tp}, "")
			_u := xarSafeUnlink(tp)
			if (alHead(r) == 0) {
				return true
			} else {
				print(alCat("  t21c tsc: ", xarTrim(alHead(alTail(r))), " ", xarTrim(nth(2, r))))
				return nil
			}
		}
	}()
	rc := xarWhichCached("rustc", td)
	okRc := func() any {
		if alEqual(rc, "") {
			xarSkip("rustc", "t21c rust check", alCat(td, "/x"))
			return true
		} else if (!alTruthy(okRs)) {
			return nil
		} else {
			rp := xarPathJoin(td, "t21c_rs.rs")
			bp := xarPathJoin(td, "t21c_rs_bin")
			tail := "\nfn main() { let u = join_u8(vec![1, 2], vec![3]); let p = push_u8(u, 255); println!(\"{}|{:?}\", p.len(), p); }\n"
			_w := writeFile(rp, alCat(rs, tail))
			cr := sysExec([]any{rc, "--edition=2021", "-o", bp, rp}, "")
			_u1 := xarSafeUnlink(rp)
			if (!(alHead(cr) == 0)) {
				print(alCat("  t21c rustc: ", xarTrim(nth(2, cr))))
				return nil
			} else {
				rr := sysExec([]any{bp}, "")
				_u2 := xarSafeUnlink(bp)
				if ((alHead(rr) == 0) && alEqual(xarTrim(alHead(alTail(rr))), "4|[1, 2, 3, 255]")) {
					return true
				} else {
					print(alCat("  t21c rust run: ", xarTrim(alHead(alTail(rr)))))
					return nil
				}
			}
		}
	}()
	return (alTruthy(okTsc) && alTruthy(okRc))
}

// Run all Wave-T21 Pillar C renderer self-tests (10 targets, live execution, fail-closed diagnostics, shadowing).
// !caps: (!io !fs !exec !try)
func xarStT21c(td any) bool {
	okAll := xarT21StAllTargets()
	okPy := xarT21StRunPy(td)
	okJs := xarT21StRunJs(td)
	okGo := xarT21StRunGo(td)
	okCpp := xarT21StRunCpp(td)
	okOpt := xarT21StRunOptTools(td)
	okFc := xarT21StFailClosedAndShadow()
	allOk := alAnd(
		okAll,
		func() any {
			return alAnd(
				okPy,
				func() any {
					return alAnd(
						okJs,
						func() any {
							return alAnd(
								okGo,
								func() any {
									return alAnd(okCpp, func() any { return alAnd(okOpt, func() any { return okFc }) })
								},
							)
						},
					)
				},
			)
		},
	)
	return xarStReport(
		"t21c-linear-vecn-and-six-family-builtins",
		allOk,
		"10 targets compound lengths, 6-family checked helpers (py/js/go/cpp live + opt tsc/rustc), fail-closed diagnostics, shadowing",
	)
}

