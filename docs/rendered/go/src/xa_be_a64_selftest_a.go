// [Alien pure view (go) | 93 fns, 0 structs | 1 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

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

// Selftest helper: check whether an AArch64 IR list contains any instruction with mnemonic `op`.
func xaBeA64IrHasOpP(ir any, op any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && alEq(alHead(alHead(ir)), op)) {
		return true
	} else {
		return xaBeA64IrHasOpP(alTail(ir), op)
	}
}

// Selftest helper: check whether an AArch64 IR list contains an instruction matching an exact tuple.
func xaBeA64IrHasExactOpP(ir any, pat any) any {
	if (ir == nil) {
		return nil
	} else if alEqual(alHead(ir), pat) {
		return true
	} else {
		return xaBeA64IrHasExactOpP(alTail(ir), pat)
	}
}

// Selftest helper: return the 0-based index of the first AArch64 IR instruction matching `pat`, or -1 if absent.
func xaBeA64IrIndexExact(ir any, pat any, idx any) any {
	if (ir == nil) {
		return -1
	} else if alEqual(alHead(ir), pat) {
		return idx
	} else {
		return xaBeA64IrIndexExact(alTail(ir), pat, alWrap((idx + 1)))
	}
}

// Selftest helper: return the 0-based index of the first AArch64 IR instruction with mnemonic `op`, or -1 if absent.
func xaBeA64IrIndexOp(ir any, op any, idx any) any {
	if (ir == nil) {
		return -1
	} else if (pairp(alHead(ir)) && alEq(alHead(alHead(ir)), op)) {
		return idx
	} else {
		return xaBeA64IrIndexOp(alTail(ir), op, alWrap((idx + 1)))
	}
}

// Selftest helper: count occurrences of a given mnemonic in an AArch64 IR list.
func xaBeA64IrCountOpLoop(ir any, op any, acc any) any {
	if (ir == nil) {
		return acc
	} else if (pairp(alHead(ir)) && alEq(alHead(alHead(ir)), op)) {
		return xaBeA64IrCountOpLoop(alTail(ir), op, alWrap((acc + 1)))
	} else {
		return xaBeA64IrCountOpLoop(alTail(ir), op, acc)
	}
}

// Selftest helper: check whether an AArch64 IR list defines `(lbl <lbl>)`.
func xaBeA64IrHasLblDefP(ir any, lbl any) any {
	if (ir == nil) {
		return nil
	} else if alEqual(alHead(ir), []any{alSym("lbl"), lbl}) {
		return true
	} else {
		return xaBeA64IrHasLblDefP(alTail(ir), lbl)
	}
}

// Selftest helper: check whether an AArch64 IR list branches to or calls `lbl`.
func xaBeA64IrHasLblRefP(ir any, lbl any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) &&
		alTruthy(func() any {
			op := alHead(alHead(ir))
			return (((alEq(op, alSym("b")) || alEq(op, alSym("bl"))) && alEqual(nth(1, alHead(ir)), lbl)) ||
				((alEq(op, alSym("bcond")) || alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) &&
					alEqual(nth(2, alHead(ir)), lbl)) ||
				((alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) && alEqual(nth(3, alHead(ir)), lbl)))
		}())) {
		return true
	} else {
		return xaBeA64IrHasLblRefP(alTail(ir), lbl)
	}
}

// Return the multi-function AIR selftest module exercising arithmetic, FP/f32, SIMD, atomics, arenas, catches, and batch alloc.
func xaBeA64SelftestSrc() any {
	return "(air-module be_a64_test\n    (data d_str string \"hello\")\n    (data d_big bigint 123456789012345678901234567890)\n    (data d_f64 f64 3.5)\n    (data d_pair pair (1 . 2))\n    (func helper ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val val)\n      (attrs (effects read write alloc move hp) (caps))\n      (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))\n        (= (p ptr) (l.alloc (i 24) (i 6152)))\n        (l.store (type val) p (i 8) a)\n        (l.store (type val) p (i 16) g)\n        (= (pv val) (l.tag p (i 1)))\n        (l.store.wb (type val) pv (i 7) b)\n        (ret pv g)))\n    (func arith_ops ((x i64) (y i64) (fx f64) (fy f64)) -> (i64)\n      (attrs (effects div trap) (caps))\n      (block entry ((x i64) (y i64) (fx f64) (fy f64))\n        (= ((s i64) (ovf b1)) (l.add.ovf x y))\n        (= ((mp i64) (mov b1)) (l.mul.ovf x y))\n        (= (q i64) (l.sdiv s y))\n        (= (r i64) (l.srem mp y))\n        (= (sh i64) (l.shl q r))\n        (= (rt i32) (l.trunc q))\n        (= (r32 i32) (l.trunc r))\n        (= (rr i32) (l.rotr32 rt r32))\n        (= (pc i64) (l.popcnt sh))\n        (= (lz i64) (l.clz pc))\n        (= (tz i64) (l.ctz lz))\n        (= (has_neon b1) (l.cpu.has (sym neon)))\n        (= (fz f64) (l.fadd fx fy))\n        (= (fm f64) (l.fma fx fy fz))\n        (= (fs f64) (l.fsqrt fm))\n        (= (fc b1) (l.fcmp (sym ult) fx fs))\n        (= (f32a f32) (l.cvt.f32.f64 fx))\n        (= (f32b f32) (l.cvt.f32.f64 fy))\n        (= (f32m f32) (l.fma f32a f32b f32a))\n        (= (f32s f32) (l.fsqrt f32m))\n        (= (f32c b1) (l.fcmp (sym oeq) f32a f32s))\n        (= (fc64 i64) (l.zext fc))\n        (= (f32c64 i64) (l.zext f32c))\n        (= (cboth i64) (l.or fc64 f32c64))\n        (= (tzc i64) (l.add tz cboth))\n        (= (rri i64) (l.zext rr))\n        (= (tzi i64) (l.add tzc rri))\n        (= (fi i64) (l.cvt.i64.f64 fm))\n        (= (mov64 i64) (l.zext mov))\n        (= (sel0 i64) (l.select ovf fi tzi))\n        (= (sel i64) (l.add sel0 mov64))\n        (switch sel ((i 0) (b0 sel)) ((i 1) (b1 sel)) (default (bdef sel))))\n      (block b0 ((v0 i64))\n        (= (b0v i64) (l.add v0 (i 10)))\n        (ret b0v))\n      (block b1 ((v1 i64))\n        (= (b1v i64) (l.sub v1 (i 1)))\n        (ret b1v))\n      (block bdef ((vd i64))\n        (ret vd)))\n    (func fp10_mix ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val)) -> (val f64)\n      (attrs (effects) (caps))\n      (block entry ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val))\n        (= (s89 f64) (l.fadd a8 a9))\n        (= (s f64) (l.fadd a0 s89))\n        (= (cinf val) (h.const (f inf)))\n        (ret cinf s)))\n    (func simd_mem ((p ptr) (n i64)) -> (i64)\n      (attrs (effects read write alloc move hp sync) (caps))\n      (block entry ((p ptr) (n i64))\n        (l.storex (type i64) p n (i 8) (i 0) (i 42))\n        (= (lv i64) (l.loadx (type i64) p n (i 8) (i 0)))\n        (= (c1 i32) (l.trunc (i 1)))\n        (= (c2 i32) (l.trunc (i 2)))\n        (= ((old32 i32) (ok b1)) (l.cas (type i32) p (i 0) c1 c2) (ord sc))\n        (= (cnil val) (h.const nil))\n        (= (dynp ptr) (l.alloc.fill (i 24) (i 6152) cnil))\n        (= (dynt val) (l.tag dynp (i 1)))\n        (= (va (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n        (= (vb (vec f64 2)) (v.load (type (vec f64 2)) dynp (i 0)))\n        (= (vc (vec f64 2)) (v.fma va vb va))\n        (v.store (type (vec f64 2)) dynp (i 0) vc)\n        (= (rsum f64) (v.reduce vc))\n        (= (c7 i32) (l.trunc (i 7)))\n        (= (vi (vec i32 4)) (v.broadcast (type (vec i32 4)) c7))\n        (= (vj (vec i32 4)) (v.add vi vi))\n        (= (vceq (vec i32 4)) (v.cmpeq vj vi))\n        (= (msk i64) (v.movemask vceq))\n        (= (ri i64) (l.cvt.i64.f64 rsum))\n        (= (s1 i64) (l.add msk ri))\n        (= (s2 i64) (l.add lv s1))\n        (ret s2)))\n    (func arena_catch_mv ((x val) (n i64)) -> (val)\n      (attrs (effects read write alloc move hp trap div) (caps dyn))\n      (block entry ((x val) (n i64))\n        (= cnil (h.const nil))\n        (= ct (h.const t))\n        (= csym (h.const (sym foo)))\n        (= cstr (h.const \"hi\"))\n        (= cs (h.const (data d_str)))\n        (= cb (h.const (data d_big)))\n        (= cf (h.const (data d_f64)))\n        (= cp (h.const (data d_pair)))\n        (= clo0 (h.clo.new (sym helper)))\n        (= ((r0 val) (r1 val)) (call helper cnil ct csym cstr cs cb cf))\n        (h.arena.enter)\n        (= (p ptr) (l.alloc (i 24) (i 6152)))\n        (l.store (type val) p (i 8) r0)\n        (l.store (type val) p (i 16) r1)\n        (= (av val) (l.tag p (i 1)))\n        (= ((e0 val) (e1 val)) (h.arena.exit av cp))\n        (= (vv val) (call.rt (sym rt_b_vec) e0 e1))\n        (h.catch.enter (blk hblk))\n        (= (cv val) (call.clo clo0 e0 vv cnil ct csym cstr cs))\n        (h.catch.exit)\n        (ret cv))\n      (block hblk ((hv0 val) (unused1 val) (unused2 val)) (attrs handler)\n        (ret hv0)))\n    (func tail_fp_target ((a f64) (b f64)) -> (f64)\n      (attrs (effects) (caps))\n      (block entry ((a f64) (b f64))\n        (= (s f64) (l.fadd a b))\n        (ret s)))\n    (func tail_fp_swap ((a f64) (b f64)) -> (f64)\n      (attrs (effects) (caps))\n      (block entry ((a f64) (b f64))\n        (tailcall tail_fp_target b a)))\n    (func m3_features ((x val) (y i64)) -> (val)\n      (attrs (effects read write alloc move hp) (caps) (prof-fid 42))\n      (block entry ((x val) (y i64))\n        (= (p1 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-total 48))\n        (l.store (type val) p1 (i 8) x)\n        (l.store (type val) p1 (i 16) x)\n        (= (t1 val) (l.tag p1 (i 1)))\n        (= (p2 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-member t))\n        (l.store (type val) p2 (i 8) t1)\n        (l.store (type val) p2 (i 16) t1)\n        (= (t2 val) (l.tag p2 (i 1)))\n        (ret t2)))\n    (func reg_fixes ((p ptr) (idx i64) (a f32)) -> (f32)\n      (attrs (effects read write) (caps))\n      (block entry ((p ptr) (idx i64) (a f32))\n        (l.store (type f64) p idx (f #x3ff0000000000001))\n        (= (fa f32) (l.fadd a a))\n        (ret fa))))"
}

// Return the privileged AIR selftest module testing `l.sys`, `l.hp.get/set`, `noguard`, and `(entry ...)` aliases.
func xaBeA64SelftestPrivSrc() any {
	return "(air-module be_a64_priv (attrs privileged)\n    (func sys_demo ((fd i64) (buf ptr) (n i64)) -> (i64)\n      (attrs (effects read write move hp trap div sync) (caps io) noguard (entry \"my_sys_alias\"))\n      (block entry ((fd i64) (buf ptr) (n i64))\n        (= (r i64) (l.sys (sym write) fd buf n))\n        (= (hp i64) (l.hp.get))\n        (l.hp.set hp)\n        (ret r))))"
}

// Verify that far-branch widening encodes unconditional `AL`/`NV` (cond 14/15) as `B target; NOP` in ELF and XAO1.
func xaBeA64FarUnconditionalSelftest() any {
	tbl := alPut(map[any]any{}, "far", alCons(1048584, true))
	expected := alCons(335806466, 3573751839)
	local := xaBeA64EncTextXaoBcondFar("nv", "far", 0, tbl, nil, nil)
	external := xaBeA64EncTextXaoBcondFar(15, "external", 0, tbl, nil, nil)
	if (alEqual(expected, xaBeA64BcondFarWords("al", "far", 0, tbl)) &&
		alEqual(expected, xaBeA64BcondFarWords(15, "far", 0, tbl)) &&
		alEqual(local, []any{[]any{xaPkU32(3573751839), xaPkU32(335806466)}, nil}) &&
		alEqual(external, []any{
			[]any{xaPkU32(3573751839), xaPkU32(335544320)},
			[]any{[]any{"TEXT_REL_A64_JUMP26", 0, "external"}},
		})) {
		return true
	} else {
		panic("AArch64 far AL/NV branch encoding failed")
	}
}

// Verify that streaming packed assembly encodes local and external `bcond-far` with `AL`/`NV` correctly.
func xaBeA64PackedFarUnconditionalSelftest() any {
	ltbl := alPut(map[any]any{}, 1, alCons(1048584, true))
	local := xaBeA64FnEncodeLoop(
		[]any{[]any{alSym("bcond-far"), "nv", 1}},
		0,
		0,
		ltbl,
		map[any]any{},
		nil,
		nil,
		0,
	)
	external := xaBeA64FnEncodeLoop(
		[]any{[]any{alSym("bcond-far"), 15, "external"}},
		0,
		0,
		ltbl,
		map[any]any{},
		nil,
		nil,
		0,
	)
	if (alEqual(local, []any{[]any{xaPkU32(3573751839), xaPkU32(335806466)}, nil, 2}) &&
		alEqual(external, []any{
			[]any{xaPkU32(3573751839), xaPkU32(0)},
			[]any{[]any{alSym("b26"), 0, "external", 335544320}},
			2,
		})) {
		return true
	} else {
		panic("AArch64 packed far NV branch encoding failed")
	}
}

// LLVM-sourced (clang --target=aarch64-linux-gnu, objdump) words for the NEON forms of xa-be-a64-inst-word, covering
// every mnemonic, arrangement class, shift/lane limit and register extreme the lowering emits (the FDIV / FSQRT
// vector words come from the Arm ARM field layout, each checked against GNU objdump -m aarch64).
func xaBeA64NeonEncTable() any {
	return []any{
		[]any{[]any{alSym("v-add"), alSym("b8"), 0, 1, 2}, 237143072},
		[]any{[]any{alSym("v-add"), alSym("b16"), 3, 4, 5}, 1311081603},
		[]any{[]any{alSym("v-add"), alSym("h4"), 6, 7, 8}, 241730790},
		[]any{[]any{alSym("v-add"), alSym("h8"), 9, 10, 11}, 1315669321},
		[]any{[]any{alSym("v-add"), alSym("s2"), 12, 13, 14}, 246318508},
		[]any{[]any{alSym("v-add"), alSym("s4"), 15, 16, 17}, 1320257039},
		[]any{[]any{alSym("v-add"), alSym("d2"), 29, 30, 31}, 1325369309},
		[]any{[]any{alSym("v-mul"), alSym("b16"), 0, 1, 2}, 1310891040},
		[]any{[]any{alSym("v-mul"), alSym("h8"), 3, 4, 5}, 1315282051},
		[]any{[]any{alSym("v-mul"), alSym("s2"), 6, 7, 8}, 245931238},
		[]any{[]any{alSym("v-mul"), alSym("s4"), 30, 31, 0}, 1319149566},
		[]any{[]any{alSym("v-mla"), alSym("h4"), 1, 2, 3}, 241407041},
		[]any{[]any{alSym("v-mla"), alSym("s4"), 31, 30, 29}, 1321048031},
		[]any{[]any{alSym("v-smin"), alSym("b8"), 0, 1, 2}, 237136928},
		[]any{[]any{alSym("v-smin"), alSym("b16"), 3, 4, 5}, 1311075459},
		[]any{[]any{alSym("v-smin"), alSym("h8"), 9, 10, 11}, 1315663177},
		[]any{[]any{alSym("v-smin"), alSym("s4"), 15, 16, 17}, 1320250895},
		[]any{[]any{alSym("v-smax"), alSym("b8"), 0, 1, 2}, 237134880},
		[]any{[]any{alSym("v-smax"), alSym("b16"), 31, 30, 29}, 1312647135},
		[]any{[]any{alSym("v-smax"), alSym("h8"), 4, 5, 6}, 1315333284},
		[]any{[]any{alSym("v-smax"), alSym("s4"), 10, 11, 12}, 1319921002},
		[]any{[]any{alSym("v-bsl"), alSym("b8"), 0, 1, 2}, 778181664},
		[]any{[]any{alSym("v-bsl"), alSym("b16"), 31, 30, 29}, 1853693919},
		[]any{[]any{alSym("v-cmeq"), alSym("b16"), 0, 1, 2}, 1847757856},
		[]any{[]any{alSym("v-cmeq"), alSym("s2"), 3, 4, 5}, 782601347},
		[]any{[]any{alSym("v-cmeq"), alSym("d2"), 6, 7, 8}, 1860734182},
		[]any{[]any{alSym("v-cmgt"), alSym("b16"), 0, 1, 2}, 1310864416},
		[]any{[]any{alSym("v-cmgt"), alSym("d2"), 6, 7, 8}, 1323840742},
		[]any{[]any{alSym("v-fadd"), alSym("s2"), 0, 1, 2}, 237163552},
		[]any{[]any{alSym("v-fadd"), alSym("s4"), 3, 4, 5}, 1311102083},
		[]any{[]any{alSym("v-fadd"), alSym("d2"), 30, 31, 29}, 1316870142},
		[]any{[]any{alSym("v-fmul"), alSym("s4"), 6, 7, 8}, 1848171750},
		[]any{[]any{alSym("v-fmul"), alSym("d2"), 9, 10, 11}, 1852562761},
		[]any{[]any{alSym("v-fdiv"), alSym("d2"), 9, 10, 11}, 1852570953},
		[]any{[]any{alSym("v-fdiv"), alSym("d2"), 31, 30, 29}, 1853751263},
		[]any{[]any{alSym("v-fdiv"), alSym("d2"), 0, 0, 0}, 1851849728},
		[]any{[]any{alSym("v-fdiv"), alSym("s4"), 3, 4, 5}, 1847983235},
		[]any{[]any{alSym("v-fdiv"), alSym("s2"), 12, 13, 14}, 774831532},
		[]any{[]any{alSym("v-fsqrt"), alSym("d2"), 9, 10}, 1860303177},
		[]any{[]any{alSym("v-fsqrt"), alSym("d2"), 31, 30}, 1860303839},
		[]any{[]any{alSym("v-fsqrt"), alSym("d2"), 0, 31}, 1860303840},
		[]any{[]any{alSym("v-fsqrt"), alSym("s4"), 15, 16}, 1856109071},
		[]any{[]any{alSym("v-fsqrt"), alSym("s2"), 1, 2}, 782366785},
		[]any{[]any{alSym("v-fmla"), alSym("s2"), 12, 13, 14}, 237948332},
		[]any{[]any{alSym("v-fmla"), alSym("s4"), 15, 16, 17}, 1311886863},
		[]any{[]any{alSym("v-fmla"), alSym("d2"), 31, 30, 0}, 1314967519},
		[]any{[]any{alSym("v-fmls"), alSym("s4"), 15, 16, 17}, 1320275471},
		[]any{[]any{alSym("v-fmls"), alSym("d2"), 31, 30, 0}, 1323356127},
		[]any{[]any{alSym("v-fcmeq"), alSym("s4"), 1, 2, 3}, 1310975041},
		[]any{[]any{alSym("v-fcmeq"), alSym("d2"), 4, 5, 6}, 1315366052},
		[]any{[]any{alSym("v-fcmgt"), alSym("s4"), 1, 2, 3}, 1856234561},
		[]any{[]any{alSym("v-fcmgt"), alSym("d2"), 4, 5, 6}, 1860625572},
		[]any{[]any{alSym("crc32cb"), 0, 1, 3}, 449007648},
		[]any{[]any{alSym("crc32ch"), 0, 1, 3}, 449008672},
		[]any{[]any{alSym("crc32cw"), 0, 1, 3}, 449009696},
		[]any{[]any{alSym("crc32cx"), 0, 1, 3}, 2596494368},
		[]any{[]any{alSym("v-rev32"), 4, 5}, 1847593124},
		[]any{[]any{alSym("v-sha1c"), 0, 1, 2}, 1577189408},
		[]any{[]any{alSym("v-sha1p"), 0, 1, 2}, 1577193504},
		[]any{[]any{alSym("v-sha1m"), 0, 1, 2}, 1577197600},
		[]any{[]any{alSym("v-sha1su0"), 4, 5, 6}, 1577463972},
		[]any{[]any{alSym("v-sha1h"), 2, 0}, 1579681794},
		[]any{[]any{alSym("v-sha1su1"), 4, 7}, 1579686116},
		[]any{[]any{alSym("v-sha256h"), 0, 1, 16}, 1578123296},
		[]any{[]any{alSym("v-sha256h2"), 1, 17, 16}, 1578127905},
		[]any{[]any{alSym("v-sha256su0"), 4, 5}, 1579690148},
		[]any{[]any{alSym("v-sha256su1"), 4, 6, 7}, 1577541828},
		[]any{[]any{alSym("v-orr"), alSym("b8"), 7, 8, 9}, 245964039},
		[]any{[]any{alSym("v-orr"), alSym("b16"), 10, 11, 12}, 1319902570},
		[]any{[]any{alSym("v-mov"), 30, 7}, 1319574782},
		[]any{[]any{alSym("v-mov"), 0, 31}, 1321148384},
		[]any{[]any{alSym("v-fcvtl"), 1, 2}, 241268801},
		[]any{[]any{alSym("v-fcvtl2"), 30, 31}, 1315011582},
		[]any{[]any{alSym("v-sxtl"), 3, 4}, 253797507},
		[]any{[]any{alSym("v-smull-s4"), 0, 1, 2}, 241352736},
		[]any{[]any{alSym("v-smull2-s4"), 0, 1, 2}, 1315094560},
		[]any{[]any{alSym("v-smull-h8"), 0, 1, 2}, 237158432},
		[]any{[]any{alSym("v-smull2-h8"), 0, 1, 2}, 1310900256},
		[]any{[]any{alSym("v-saddlp-s4"), 0, 1}, 1314924576},
		[]any{[]any{alSym("v-addp-s4"), 0, 1, 2}, 1319287840},
		[]any{[]any{alSym("v-sdot-s4"), 0, 1, 2}, 1317180448},
		[]any{[]any{alSym("v-ushr"), alSym("b8"), 0, 1, 1}, 789513248},
		[]any{[]any{alSym("v-ushr"), alSym("b16"), 31, 30, 7}, 1862862815},
		[]any{[]any{alSym("v-ushr"), alSym("h4"), 2, 3, 15}, 789644386},
		[]any{[]any{alSym("v-ushr"), alSym("h8"), 4, 5, 16}, 1863320740},
		[]any{[]any{alSym("v-ushr"), alSym("s2"), 6, 7, 31}, 790693094},
		[]any{[]any{alSym("v-ushr"), alSym("s4"), 8, 9, 32}, 1864369448},
		[]any{[]any{alSym("v-ushr"), alSym("d2"), 10, 11, 63}, 1866532202},
		[]any{[]any{alSym("v-ushr"), alSym("d2"), 12, 13, 64}, 1866466732},
		[]any{[]any{alSym("v-usra"), alSym("h4"), 31, 31, 7}, 790173695},
		[]any{[]any{alSym("v-usra"), alSym("h8"), 31, 31, 7}, 1863915519},
		[]any{[]any{alSym("v-usra"), alSym("s2"), 31, 31, 14}, 791812095},
		[]any{[]any{alSym("v-usra"), alSym("s4"), 31, 31, 14}, 1865553919},
		[]any{[]any{alSym("v-usra"), alSym("s4"), 31, 31, 15}, 1865488383},
		[]any{[]any{alSym("v-usra"), alSym("d2"), 31, 31, 28}, 1868830719},
		[]any{[]any{alSym("v-usra"), alSym("d2"), 31, 31, 31}, 1868634111},
		[]any{[]any{alSym("v-addv"), alSym("b8"), 0, 1}, 238139424},
		[]any{[]any{alSym("v-addv"), alSym("b16"), 2, 3}, 1311881314},
		[]any{[]any{alSym("v-addv"), alSym("h4"), 4, 5}, 242333860},
		[]any{[]any{alSym("v-addv"), alSym("h8"), 6, 7}, 1316075750},
		[]any{[]any{alSym("v-addv"), alSym("s4"), 31, 30}, 1320270815},
		[]any{[]any{alSym("v-sminv"), alSym("b16"), 0, 1}, 1311877152},
		[]any{[]any{alSym("v-sminv"), alSym("h8"), 2, 3}, 1316071522},
		[]any{[]any{alSym("v-sminv"), alSym("s4"), 4, 5}, 1320265892},
		[]any{[]any{alSym("v-sminv"), alSym("b8"), 6, 7}, 238135526},
		[]any{[]any{alSym("v-smaxv"), alSym("b16"), 31, 30}, 1311812575},
		[]any{[]any{alSym("v-smaxv"), alSym("h4"), 8, 9}, 242264360},
		[]any{[]any{alSym("v-smaxv"), alSym("s4"), 10, 11}, 1320200554},
		[]any{[]any{alSym("v-addp-d"), 31, 30}, 1592900575},
		[]any{[]any{alSym("v-faddp-d"), 1, 2}, 2121324609},
		[]any{[]any{alSym("v-dup-gpr"), alSym("b8"), 0, 16}, 234950144},
		[]any{[]any{alSym("v-dup-gpr"), alSym("b16"), 1, 17}, 1308692001},
		[]any{[]any{alSym("v-dup-gpr"), alSym("h4"), 2, 3}, 235015266},
		[]any{[]any{alSym("v-dup-gpr"), alSym("h8"), 4, 5}, 1308757156},
		[]any{[]any{alSym("v-dup-gpr"), alSym("s2"), 6, 7}, 235146470},
		[]any{[]any{alSym("v-dup-gpr"), alSym("s4"), 30, 0}, 1308888094},
		[]any{[]any{alSym("v-dup-gpr"), alSym("d2"), 31, 16}, 1309150751},
		[]any{[]any{alSym("v-dup-elt"), alSym("d2"), 0, 31, 0}, 1309149152},
		[]any{[]any{alSym("v-dup-elt"), alSym("d2"), 1, 2, 1}, 1310196801},
		[]any{[]any{alSym("v-dup-elt"), alSym("s4"), 3, 4, 3}, 1310459011},
		[]any{[]any{alSym("v-dup-elt"), alSym("s2"), 5, 6, 0}, 235144389},
		[]any{[]any{alSym("v-dup-s"), 0, 1, 3}, 1578894368},
		[]any{[]any{alSym("v-dup-s"), 30, 31, 0}, 1577322494},
		[]any{[]any{alSym("v-dup-d"), 2, 3, 1}, 1578632290},
		[]any{[]any{alSym("v-dup-d"), 31, 30, 0}, 1577584607},
		[]any{[]any{alSym("v-umov-b"), 0, 1, 15}, 236928032},
		[]any{[]any{alSym("v-umov-b"), 16, 31, 0}, 234962928},
		[]any{[]any{alSym("v-umov-b"), 17, 31, 8}, 236011505},
		[]any{[]any{alSym("v-umov-h"), 2, 3, 7}, 236862562},
		[]any{[]any{alSym("v-umov-s"), 4, 5, 3}, 236731556},
		[]any{[]any{alSym("v-umov-d"), 6, 7, 1}, 1310211302},
		[]any{[]any{alSym("v-umov-d"), 16, 31, 0}, 1309163504},
		[]any{[]any{alSym("v-smov-b"), 0, 1, 15}, 1310665760},
		[]any{[]any{alSym("v-smov-b"), 16, 31, 0}, 1308700656},
		[]any{[]any{alSym("v-smov-h"), 2, 3, 7}, 1310600290},
		[]any{[]any{alSym("v-smov-s"), 4, 5, 3}, 1310469284},
		[]any{[]any{alSym("v-movi0"), 31}, 1862329375},
		[]any{[]any{alSym("v-movi0"), 0}, 1862329344},
		[]any{[]any{alSym("ldr-rq"), 0, 1, 2, 0}, 1021470752},
		[]any{[]any{alSym("ldr-rq"), 3, 4, 5, 1}, 1021671555},
		[]any{[]any{alSym("str-rq"), 6, 7, 8, 0}, 1017669862},
		[]any{[]any{alSym("str-rq"), 30, 16, 17, 1}, 1018264094},
	}
}

// NEON forms the A64 IR checker must reject: reserved or unknown arrangements, registers past 31, shifts outside
// 1..esize, lane indices past the 128-bit register (including ones whose product with the lane width would wrap a
// fixnum) and register-offset scales other than 0/1.
func xaBeA64NeonBadForms() any {
	return []any{
		[]any{alSym("v-mul"), alSym("d2"), 0, 1, 2},
		[]any{alSym("v-mla"), alSym("d2"), 0, 1, 2},
		[]any{alSym("v-smin"), alSym("d2"), 0, 1, 2},
		[]any{alSym("v-smax"), alSym("d2"), 0, 1, 2},
		[]any{alSym("v-bsl"), alSym("s4"), 0, 1, 2},
		[]any{alSym("v-addv"), alSym("s2"), 0, 1},
		[]any{alSym("v-addv"), alSym("d2"), 0, 1},
		[]any{alSym("v-sminv"), alSym("d2"), 0, 1},
		[]any{alSym("v-orr"), alSym("s4"), 0, 1, 2},
		[]any{alSym("v-fadd"), alSym("b16"), 0, 1, 2},
		[]any{alSym("v-fmla"), alSym("h8"), 0, 1, 2},
		[]any{alSym("v-add"), alSym("q4"), 0, 1, 2},
		[]any{alSym("v-add"), alSym("s4"), 32, 0, 0},
		[]any{alSym("v-ushr"), alSym("b16"), 0, 1, 0},
		[]any{alSym("v-ushr"), alSym("b16"), 0, 1, 9},
		[]any{alSym("v-usra"), alSym("d2"), 0, 1, 65},
		[]any{alSym("v-dup-elt"), alSym("d2"), 0, 1, 2},
		[]any{alSym("v-dup-elt"), alSym("b16"), 0, 1, 16},
		[]any{alSym("v-umov-b"), 0, 1, 16},
		[]any{alSym("v-smov-s"), 0, 1, 4},
		[]any{alSym("v-dup-d"), 0, 1, 2},
		[]any{alSym("v-movi0"), 32},
		[]any{alSym("ldr-rq"), 0, 1, 2, 2},
		[]any{alSym("v-dup-gpr"), alSym("x2"), 0, 1},
		[]any{alSym("v-mov"), 0, 32},
		[]any{alSym("v-umov-d"), 0, 1, 18014398509481984},
		[]any{alSym("v-umov-b"), 0, 1, 144115188075855872},
		[]any{alSym("v-dup-elt"), alSym("d2"), 0, 1, 1152921504606846975},
	}
}

// Collect the table entries whose encoding differs from LLVM or which the checker rejects.
func xaBeA64NeonEncLoop(tbl any, acc any) any {
	if (tbl == nil) {
		return reverse(acc)
	} else {
		ins := alHead(alHead(tbl))
		want := nth(1, alHead(tbl))
		got := xaBeA64InstWord(ins, 0, map[any]any{})
		errs := xaBeA64ChkOneInst(ins, 0, nil)
		return xaBeA64NeonEncLoop(
			alTail(tbl),
			func() any { if (alEqual(got, want) && (errs == nil)) { return acc }; return alCons([]any{ins, want, got, errs}, acc) }(),
		)
	}
}

// Collect the forms of `forms` that the checker wrongly accepts.
func xaBeA64NeonBadLoop(forms any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		return xaBeA64NeonBadLoop(
			alTail(forms),
			func() any { if (xaBeA64ChkOneInst(alHead(forms), 0, nil) == nil) { return alCons(alHead(forms), acc) }; return acc }(),
		)
	}
}

// Whether instruction `ins` matches `pat` element-wise, the symbol `_` matching any element.
func xaBeA64InsMatchP(ins any, pat any) any {
	if (pat == nil) {
		return (ins == nil)
	} else if (!pairp(ins)) {
		return nil
	} else if (alEq(alHead(pat), alSym("_")) || alEqual(alHead(pat), alHead(ins))) {
		return xaBeA64InsMatchP(alTail(ins), alTail(pat))
	} else {
		return nil
	}
}

// Whether some instruction of `ir` matches `pat` (see xa-be-a64-ins-match-p).
func xaBeA64IrMatchP(ir any, pat any) any {
	if (ir == nil) {
		return nil
	} else if alTruthy(xaBeA64InsMatchP(alHead(ir), pat)) {
		return true
	} else {
		return xaBeA64IrMatchP(alTail(ir), pat)
	}
}

// Concatenate a module's per-function IR lists.
func xaBeA64NeonCatIrs(irs any, acc any) any {
	if (irs == nil) {
		return acc
	} else {
		return xaBeA64NeonCatIrs(alTail(irs), xaAppendFast(acc, alHead(irs)))
	}
}

// Collect the patterns no instruction of `ir` matches.
func xaBeA64NeonMissingLoop(ir any, pats any, acc any) any {
	if (pats == nil) {
		return reverse(acc)
	} else {
		return xaBeA64NeonMissingLoop(
			ir,
			alTail(pats),
			func() any { if alTruthy(xaBeA64IrMatchP(ir, alHead(pats))) { return acc }; return alCons(alHead(pats), acc) }(),
		)
	}
}

// AIR module whose f64x2/f32x4/i32x4/u8x16 `v.*` ops must take their NEON forms (i64x2 multiply and multiply-add keep
// the lane emulation); its execution counterpart is the NEON step of tests/run_air_m5a_selftest.aln.
func xaBeA64NeonSelftestSrc() any {
	return "(air-module a64_neon (attrs privileged)\n     (func n_f64 ((p ptr)) -> (f64)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr))\n         (= (a (vec f64 2)) (v.load (type (vec f64 2)) p (i 0)))\n         (= (b (vec f64 2)) (v.load (type (vec f64 2)) p (i 16)))\n         (= (c (vec f64 2)) (v.fma a b a))\n         (= (d (vec f64 2)) (v.mul c b))\n         (= (e (vec f64 2)) (v.add d a))\n         (= (z (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 0.0)))\n         (= (q (vec f64 2)) (v.cmpeq e z))\n         (v.store (type (vec f64 2)) p (i 32) q)\n         (= (k (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n         (v.store (type (vec f64 2)) p (i 48) k)\n         (= (h f64) (v.extract (type f64) e (i 1)))\n         (= (s f64) (v.reduce (sym add) (type (vec f64 2)) e))\n         (= (dv (vec f64 2)) (v.div e b))\n         (= (sq (vec f64 2)) (v.sqrt dv))\n         (v.store (type (vec f64 2)) p (i 64) sq)\n         (= (r f64) (l.fadd s h))\n         (ret r)))\n     (func n_f32 ((p ptr)) -> (f32)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr))\n         (= (a (vec f32 4)) (v.load (type (vec f32 4)) p (i 0)))\n         (= (b (vec f32 4)) (v.fma a a a))\n         (= (w (vec f64 2)) (v.widen (type (vec f64 2)) b))\n         (v.store (type (vec f64 2)) p (i 16) w)\n         (= (s f32) (v.reduce (sym add) (type (vec f32 4)) b))\n         (ret s)))\n     (func n_i32 ((p ptr) (k i64)) -> (i64)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr) (k i64))\n         (= (a (vec i32 4)) (v.load (type (vec i32 4)) p k))\n         (= (b (vec i32 4)) (v.mul a a))\n         (= (c (vec i32 4)) (v.fma a b a))\n         (= (d (vec i32 4)) (v.add c b))\n         (= (w (vec i64 2)) (v.widen (type (vec i64 2)) d))\n         (v.store (type (vec i64 2)) p k w)\n         (= (e i32) (v.extract (type i32) d (i 2)))\n         (= (s i32) (v.reduce (sym add) (type (vec i32 4)) d))\n         (= (s64 i64) (l.sext (type i64) s))\n         (= (e64 i64) (l.sext (type i64) e))\n         (= (r i64) (l.add s64 e64))\n         (ret r)))\n     (func n_u8 ((p ptr) (tg i64)) -> (i64)\n       (attrs (effects read) noguard)\n       (block b0 ((p ptr) (tg i64))\n         (= (tv (vec i8 16)) (v.broadcast (type (vec i8 16)) tg))\n         (= (a (vec i8 16)) (v.load (type (vec i8 16)) p (i 0)))\n         (= (e (vec i8 16)) (v.cmpeq a tv))\n         (= (g (vec i8 16)) (v.cmpgt tv a))\n         (= (o (vec i8 16)) (v.or e g))\n         (= (m i64) (v.movemask (type (vec i8 16)) o))\n         (= (lo i8) (v.reduce (sym min) (type (vec i8 16)) e))\n         (= (hi i8) (v.reduce (sym max) (type (vec i8 16)) e))\n         (= (lo64 i64) (l.sext (type i64) lo))\n         (= (hi64 i64) (l.sext (type i64) hi))\n         (= (r1 i64) (l.add m lo64))\n         (= (r i64) (l.add r1 hi64))\n         (ret r)))\n     (func n_i64 ((p ptr)) -> (i64)\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr))\n         (= (a (vec i64 2)) (v.load (type (vec i64 2)) p (i 0)))\n         (= (b (vec i64 2)) (v.mul a a))\n         (v.store (type (vec i64 2)) p (i 16) b)\n         (= (c (vec i64 2)) (v.fma a b a))\n         (v.store (type (vec i64 2)) p (i 32) c)\n         (= (x i64) (v.extract (type i64) b (i 1)))\n         (= (s i64) (v.reduce (sym add) (type (vec i64 2)) a))\n         (= (r i64) (l.add s x))\n         (ret r))))"
}

// NEON instruction shapes the lowering of xa-be-a64-neon-selftest-src must produce (`_` = any operand).
func xaBeA64NeonLowerPats() any {
	return []any{
		[]any{alSym("v-fmla"), alSym("d2"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-fmul"), alSym("d2"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-fadd"), alSym("d2"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-fcmeq"), alSym("d2"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-movi0"), alSym("_")},
		[]any{alSym("v-dup-d"), alSym("_"), alSym("_"), 1},
		[]any{alSym("v-dup-elt"), alSym("d2"), alSym("_"), 31, 0},
		[]any{alSym("v-faddp-d"), alSym("_"), alSym("_")},
		[]any{alSym("v-fmla"), alSym("s4"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-fcvtl"), alSym("_"), alSym("_")},
		[]any{alSym("v-fcvtl2"), 30, alSym("_")},
		[]any{alSym("fcvt-sd"), alSym("_"), 31},
		[]any{alSym("v-mul"), alSym("s4"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-mla"), alSym("s4"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-add"), alSym("s4"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-sxtl"), alSym("_"), alSym("_")},
		[]any{alSym("v-smov-s"), alSym("_"), alSym("_"), 2},
		[]any{alSym("v-addv"), alSym("s4"), 31, alSym("_")},
		[]any{alSym("v-smov-s"), alSym("_"), 31, 0},
		[]any{alSym("v-dup-gpr"), alSym("b16"), alSym("_"), alSym("_")},
		[]any{alSym("v-cmeq"), alSym("b16"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-cmgt"), alSym("b16"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-orr"), alSym("b16"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-ushr"), alSym("b16"), 31, alSym("_"), 7},
		[]any{alSym("v-usra"), alSym("h8"), 31, 31, 7},
		[]any{alSym("v-usra"), alSym("s4"), 31, 31, 14},
		[]any{alSym("v-usra"), alSym("d2"), 31, 31, 28},
		[]any{alSym("v-umov-b"), alSym("_"), 31, 0},
		[]any{alSym("v-umov-b"), 17, 31, 8},
		[]any{alSym("add-r-lsl"), alSym("_"), alSym("_"), 17, 8},
		[]any{alSym("v-sminv"), alSym("b16"), 31, alSym("_")},
		[]any{alSym("v-smaxv"), alSym("b16"), 31, alSym("_")},
		[]any{alSym("v-smov-b"), alSym("_"), 31, 0},
		[]any{alSym("v-addp-d"), 31, alSym("_")},
		[]any{alSym("v-umov-d"), alSym("_"), 31, 0},
		[]any{alSym("v-umov-d"), alSym("_"), alSym("_"), 1},
		[]any{alSym("v-fdiv"), alSym("d2"), alSym("_"), alSym("_"), alSym("_")},
		[]any{alSym("v-fsqrt"), alSym("d2"), alSym("_"), alSym("_")},
	}
}

// Compile the NEON self-test module (full or fast RA) and return the problems: a compile error, the lowering shapes
// it lacks, or an i64x2 multiply / multiply-add that left the lane emulation.
func xaBeA64NeonLowerCheck(fastP any) any {
	pr := xaAirParseStr(xaBeA64NeonSelftestSrc())
	cr := func() any { if alTruthy(alHead(pr)) { return xaBeA64CompileModOpts(alTail(pr), map[any]any{}, xaCmodNew(), fastP, true) }; return xaAirErr(alCat("parse: ", alStr(alTail(pr)))) }()
	ir := func() any { if alTruthy(xaAirErrP(cr)) { return nil }; return xaBeA64NeonCatIrs(nth(0, alTail(cr)), nil) }()
	if alTruthy(xaAirErrP(cr)) {
		return []any{alSym("compile"), alTail(cr)}
	} else if (alTruthy(xaBeA64IrMatchP(ir, []any{alSym("v-mul"), alSym("d2"), alSym("_"), alSym("_"), alSym("_")})) ||
		alTruthy(xaBeA64IrMatchP(ir, []any{alSym("v-mla"), alSym("d2"), alSym("_"), alSym("_"), alSym("_")}))) {
		return []any{alSym("i64-mul-not-emulated")}
	} else {
		return xaBeA64NeonMissingLoop(
			ir,
			func() any { if alTruthy(fastP) { return xaBeA64NeonLowerPats() }; return alCons([]any{alSym("ldr-rq"), alSym("_"), alSym("_"), alSym("_"), 0}, alCons([]any{alSym("str-rq"), alSym("_"), alSym("_"), alSym("_"), 0}, xaBeA64NeonLowerPats())) }(),
			nil,
		)
	}
}

// AArch64 NEON self-test: LLVM-checked encodings, checker rejections, and the NEON shapes of the v.* lowering under
// both register allocators (i64x2 multiply stays emulated). Returns t or raises with the failures.
func xaBeA64NeonSelftest() any {
	encBad := xaBeA64NeonEncLoop(xaBeA64NeonEncTable(), nil)
	chkBad := xaBeA64NeonBadLoop(xaBeA64NeonBadForms(), nil)
	fullBad := xaBeA64NeonLowerCheck(nil)
	fastBad := xaBeA64NeonLowerCheck(true)
	if ((encBad == nil) && (chkBad == nil) && (fullBad == nil) && (fastBad == nil)) {
		return true
	} else {
		panic(alCat("a64 NEON selftest failed: ", formatSexp(
	[]any{
		alSym("enc"),
		encBad,
		alSym("chk"),
		chkBad,
		alSym("full"),
		fullBad,
		alSym("fast"),
		fastBad,
	},
)))
	}
}

// Selftest helper: generate dense AIR switch arm text `(k (blk))` for keys lo..hi-1.
func xaBeA64JtblArmsText(k any, hi any, blk any, acc any) any {
	if (k >= hi) {
		return stringJoin(reverse(acc), " ")
	} else {
		return xaBeA64JtblArmsText(
			alWrap((k + 1)),
			hi,
			blk,
			alCons(alCat("(", alCat(alStr(k), alCat(" (", alCat(blk, "))")))), acc),
		)
	}
}

// Selftest helper: true when an AArch64 IR list contains `(cmp-i _ imm)`.
func xaBeA64IrHasCmpIP(ir any, imm any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) &&
		alEq(alHead(alHead(ir)), alSym("cmp-i")) &&
		alEqual(nth(2, alHead(ir)), imm)) {
		return true
	} else {
		return xaBeA64IrHasCmpIP(alTail(ir), imm)
	}
}

// Self-test for AArch64 cold-safepoint l.alloc, direct jump-tables (incl. i8 mask safety),
// shifted-reg/madd/cmp-select isel fusions, new D/Q pair + shifted-ALU encodings, and peephole wins.
func xaBeA64P4CodegenSelftest() any {
	_exactArmv8WordEncodingsVals := xaBeA64P4CodegenSelftestExactArmv8WordEncodings()
	encOk := alHead(_exactArmv8WordEncodingsVals)
	cspOk := nth(1, _exactArmv8WordEncodingsVals)
	jtOk := nth(2, _exactArmv8WordEncodingsVals)
	fusOk := nth(3, _exactArmv8WordEncodingsVals)
	_peepholeUnitChecksJumpVals := xaBeA64P4CodegenSelftestPeepholeUnitChecksJump()
	pOut := alHead(_peepholeUnitChecksJumpVals)
	peepOk := nth(1, _peepholeUnitChecksJumpVals)
	peepSndOk := nth(2, _peepholeUnitChecksJumpVals)
	badLdp := nth(3, _peepholeUnitChecksJumpVals)
	if (alTruthy(encOk) &&
		alTruthy(cspOk) &&
		alTruthy(jtOk) &&
		alTruthy(fusOk) &&
		alTruthy(peepOk) &&
		alTruthy(peepSndOk) &&
		(alHead(badLdp) == nil)) {
		return true
	} else {
		panic(alCat("a64 p4 codegen selftest failed: ", formatSexp(
	[]any{
		alSym("enc"),
		encOk,
		alSym("csp"),
		cspOk,
		alSym("jt"),
		jtOk,
		alSym("fus"),
		fusOk,
		alSym("peep"),
		peepOk,
		alSym("peep-snd"),
		peepSndOk,
		alSym("bad-ldp"),
		alHead(badLdp),
		alSym("p-out"),
		pOut,
	},
)))
	}
}

// Check segment of `xa-be-a64-p4-codegen-selftest`: Exact ARMv8 word encodings verified against objdump
// Evaluates bindings `enc-ok` through `fus-ok` in order and returns the list (enc-ok csp-ok jt-ok fus-ok) consumed by later checks.
// local
func xaBeA64P4CodegenSelftestExactArmv8WordEncodings() any {
	encOk := ((xaBeA64InstWord([]any{alSym("stp-d-off"), 8, 9, 29, -2}, 0, nil) == 1832855464) &&
		(xaBeA64InstWord([]any{alSym("ldp-d-off"), 8, 9, 29, -2}, 0, nil) == 1837049768) &&
		(xaBeA64InstWord([]any{alSym("stp-q-off"), 0, 1, 0, 2}, 0, nil) == 2902524928) &&
		(xaBeA64InstWord([]any{alSym("ldp-q-off"), 0, 1, 1, -2}, 0, nil) == 2910782496) &&
		(xaBeA64InstWord([]any{alSym("add-r-lsr"), 0, 1, 2, 5}, 0, nil) == 2336363552) &&
		(xaBeA64InstWord([]any{alSym("add-r-asr"), 0, 1, 2, 5}, 0, nil) == 2340557856) &&
		(xaBeA64InstWord([]any{alSym("sub-r-lsr"), 0, 1, 2, 5}, 0, nil) == 3410105376) &&
		(xaBeA64InstWord([]any{alSym("sub-r-asr"), 0, 1, 2, 5}, 0, nil) == 3414299680) &&
		(xaBeA64InstWord([]any{alSym("and-r-lsl"), 0, 1, 2, 5}, 0, nil) == 2315392032) &&
		(xaBeA64InstWord([]any{alSym("and-r-lsr"), 0, 1, 2, 5}, 0, nil) == 2319586336) &&
		(xaBeA64InstWord([]any{alSym("and-r-asr"), 0, 1, 2, 5}, 0, nil) == 2323780640) &&
		(xaBeA64InstWord([]any{alSym("orr-r-lsl"), 0, 1, 2, 5}, 0, nil) == 2852262944) &&
		(xaBeA64InstWord([]any{alSym("orr-r-lsr"), 0, 1, 2, 5}, 0, nil) == 2856457248) &&
		(xaBeA64InstWord([]any{alSym("orr-r-asr"), 0, 1, 2, 5}, 0, nil) == 2860651552) &&
		(xaBeA64InstWord([]any{alSym("eor-r-lsl"), 0, 1, 2, 5}, 0, nil) == 3389133856) &&
		(xaBeA64InstWord([]any{alSym("eor-r-lsr"), 0, 1, 2, 5}, 0, nil) == 3393328160) &&
		(xaBeA64InstWord([]any{alSym("eor-r-asr"), 0, 1, 2, 5}, 0, nil) == 3397522464))
	cspSrc := "(air-module a64_csp_test\n              (func cons5 ((a val) (b val) (c val) (d val) (e val) (f f64)) -> (val f64)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((a val) (b val) (c val) (d val) (e val) (f f64))\n                  (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p1 (i 8) a)\n                  (l.store (type val) p1 (i 16) b)\n                  (= (v1 val) (l.tag p1 (i 1)))\n                  (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p2 (i 8) c)\n                  (l.store (type val) p2 (i 16) d)\n                  (= (v2 val) (l.tag p2 (i 1)))\n                  (= (p3 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p3 (i 8) v1)\n                  (l.store (type val) p3 (i 16) e)\n                  (= (v3 val) (l.tag p3 (i 1)))\n                  (= (p4 ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p4 (i 8) v2)\n                  (l.store (type val) p4 (i 16) v3)\n                  (= (v4 val) (l.tag p4 (i 1)))\n                  (ret v4 f))))"
	cspPr := xaAirParseStr(cspSrc)
	cspMod := func() any { if alTruthy(alHead(cspPr)) { return alTail(cspPr) }; return func() any { panic(alCat("a64 csp parse: ", alTail(cspPr))) }() }()
	cspTgt := xaAirRaTargetA64()
	cspMir := xaBeA64BuildMir(alHead(xaAirModFuncs(cspMod)), cspTgt)
	cspRa := xaAirRaAllocateOpts(nth(0, cspMir), cspTgt, true)
	cspCr := xaBeA64CompileModOpts(cspMod, map[any]any{}, xaCmodNew(), nil, true)
	cspIr := func() any { if alTruthy(xaAirErrP(cspCr)) { return nil }; return nth(0, nth(0, alTail(cspCr))) }()
	cspOk := alAnd(
		(!alTruthy(xaAirErrP(cspCr))),
		func() any {
			return alAnd(
				pairp(xaAirRaResSavePlan(cspRa)),
				func() any {
					return alAnd(
						xaBeA64IrHasOpP(cspIr, alSym("bl")),
						func() any {
							return xaBeA64IrHasOpP(cspIr, alSym("stp-off"))
						},
					)
				},
			)
		},
	)
	jtblSrc := stringJoin(
		[]any{
			"(air-module a64_jtbl_mask",
			"(func sw_i8 ((a i8)) -> (i64) (block entry ((a i8))",
			"(= (x i8) (l.and a (i 128))) (switch x",
			xaBeA64JtblArmsText(0, 64, "b0", nil),
			"(128 (b1)) (default (bd)))) (block b0 () (ret (i 10))) (block b1 () (ret (i 128)))",
			"(block bd () (ret (i 42))))",
			"(func sw_i64 ((a i64)) -> (i64) (block entry ((a i64))",
			"(= (x i64) (l.and a (i 7))) (switch x",
			xaBeA64JtblArmsText(0, 8, "b0", nil),
			"(default (bd)))) (block b0 () (ret (i 1))) (block bd () (ret (i 2)))))",
		},
		" ",
	)
	jtPr := xaAirParseStr(jtblSrc)
	jtCr := func() any { if alTruthy(alHead(jtPr)) { return xaBeA64CompileModOpts(alTail(jtPr), map[any]any{}, xaCmodNew(), nil, true) }; return xaAirErr("jt parse") }()
	jtIrs := func() any { if alTruthy(xaAirErrP(jtCr)) { return nil }; return nth(0, alTail(jtCr)) }()
	jtOk := alAnd(
		pairp(jtIrs),
		func() any {
			return alAnd(
				pairp(alTail(jtIrs)),
				func() any {
					return alAnd(
						xaBeA64IrHasOpP(nth(0, jtIrs), alSym("ldr-rx")),
						func() any {
							return alAnd(
								xaBeA64IrHasCmpIP(nth(0, jtIrs), 129),
								func() any {
									return alAnd(
										xaBeA64IrHasOpP(nth(1, jtIrs), alSym("ldr-rx")),
										func() any {
											return (!(alTruthy(xaBeA64IrHasCmpIP(nth(1, jtIrs), 8))))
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
	fusSrc := "(air-module a64_fus_test\n              (func fus_all ((a i64) (b i64) (c i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((a i64) (b i64) (c i64))\n                  (= (lt b1) (l.ult a (i 4)))\n                  (= (cl i64) (l.select lt a (i 4)))\n                  (= (sh i64) (l.shl b (i 5)))\n                  (= (xr i64) (l.xor cl sh))\n                  (= (sh2 i64) (l.shr xr (i 16)))\n                  (= (bf i64) (l.and sh2 (i 127)))\n                  (= (p1 i64) (l.mul a b))\n                  (= (m1 i64) (l.add p1 bf))\n                  (= (p2 i64) (l.mul b c))\n                  (= (m2 i64) (l.sub m1 p2))\n                  (= (ng i64) (l.sub (i 0) m2))\n                  (ret ng))))"
	fusPr := xaAirParseStr(fusSrc)
	fusCr := func() any { if alTruthy(alHead(fusPr)) { return xaBeA64CompileModOpts(alTail(fusPr), map[any]any{}, xaCmodNew(), nil, true) }; return xaAirErr("fus parse") }()
	fusIr := func() any { if alTruthy(xaAirErrP(fusCr)) { return nil }; return nth(0, nth(0, alTail(fusCr))) }()
	fusOk := alAnd(
		(!alTruthy(xaAirErrP(fusCr))),
		func() any {
			return alAnd(
				(!(alTruthy(xaBeA64IrHasOpP(fusIr, alSym("cset"))))),
				func() any {
					return alAnd(
						xaBeA64IrHasOpP(fusIr, alSym("csel")),
						func() any {
							return alAnd(
								xaBeA64IrHasOpP(fusIr, alSym("eor-r-lsl")),
								func() any {
									return alAnd(
										xaBeA64IrHasOpP(fusIr, alSym("ubfm")),
										func() any {
											return alAnd(
												xaBeA64IrHasOpP(fusIr, alSym("madd")),
												func() any {
													return alAnd(
														xaBeA64IrHasOpP(fusIr, alSym("msub")),
														func() any {
															return xaBeA64IrHasOpP(fusIr, alSym("neg-r"))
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
	return []any{encOk, cspOk, jtOk, fusOk}
}

// Check segment of `xa-be-a64-p4-codegen-selftest`: Peephole unit checks (jump-thread, mov-op/mem fwd, retarget, ubfx, ext-m, tst->tbz, mov...
// Evaluates bindings `p-out` through `bad-ldp` in order and returns the list (p-out peep-ok peep-snd-ok bad-ldp) consumed by later checks.
// local
func xaBeA64P4CodegenSelftestPeepholeUnitChecksJump() any {
	pOut := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "p4_fn"},
			[]any{alSym("mov-rr"), 1, 0},
			[]any{alSym("and-bm"), 1, 1, 0, 2},
			[]any{alSym("add-i"), 2, 0, 14},
			[]any{alSym("add-i"), 2, 0, 14},
			[]any{alSym("movz"), 16, 6152, 0},
			[]any{alSym("movz"), 16, 6152, 0},
			[]any{alSym("ubfm"), 3, 0, 16, 63},
			[]any{alSym("and-bm"), 3, 3, 0, 6},
			[]any{alSym("v-smov-b"), 4, 0, 0},
			[]any{alSym("sbfm"), 4, 4, 0, 7},
			[]any{alSym("add-i"), 5, 0, 1},
			[]any{alSym("mov-rr"), 6, 5},
			[]any{alSym("mov-rr"), 5, 1},
			[]any{alSym("str-x"), 16, 2, 24},
			[]any{alSym("str-x"), 4, 2, 40},
			[]any{alSym("str-x"), 6, 2, 56},
			[]any{alSym("str-x"), 5, 2, 72},
			[]any{alSym("tst-bm"), 0, 61, 0},
			[]any{alSym("bcond"), "eq", 101},
			[]any{alSym("lbl"), 100},
			[]any{alSym("b"), 102},
			[]any{alSym("lbl"), 101},
			[]any{alSym("stur-q"), 30, 29, -32},
			[]any{alSym("ldur-q"), 30, 29, -32},
			[]any{alSym("ldur-q"), 1, 0, 0},
			[]any{alSym("ldur-q"), 2, 0, 16},
			[]any{alSym("ldur-x"), 0, 0, 0},
			[]any{alSym("ldur-x"), 1, 0, 8},
			[]any{alSym("stur-x"), 1, 2, 8},
			[]any{alSym("stur-x"), 3, 2, 16},
			[]any{alSym("add-r"), 7, 0, 1},
			[]any{alSym("ldur-x"), 7, 7, 0},
			[]any{alSym("add-r-lsl"), 8, 0, 1, 3},
			[]any{alSym("ldur-x"), 8, 8, 0},
			[]any{alSym("mov-rr"), 2, 1},
			[]any{alSym("cmp-i"), 2, 7},
			[]any{alSym("bcond"), "eq", 102},
			[]any{alSym("and-bm"), 2, 2, 0, 2},
			[]any{alSym("mov-rr"), 16, 2},
			[]any{alSym("stur-x"), 16, 29, -48},
			[]any{alSym("lbl"), 102},
			[]any{alSym("movz"), 0, 7, 0},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	ld65k := reverse(xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 65496, 17, nil))
	peepOk := alAnd(
		xaBeA64IrHasExactOpP(pOut, []any{alSym("and-bm"), 1, 0, 0, 2}),
		func() any {
			return alAnd(
				(xaBeA64IrCountOpLoop(pOut, alSym("add-i"), 0) == 2),
				func() any {
					return alAnd(
						(xaBeA64IrCountOpLoop(pOut, alSym("movz"), 0) == 2),
						func() any {
							return alAnd(
								xaBeA64IrHasExactOpP(pOut, []any{alSym("ubfm"), 3, 0, 16, 22}),
								func() any {
									return alAnd(
										(!(alTruthy(xaBeA64IrHasOpP(pOut, alSym("sbfm"))))),
										func() any {
											return alAnd(
												xaBeA64IrHasExactOpP(pOut, []any{alSym("add-i"), 6, 0, 1}),
												func() any {
													return alAnd(
														xaBeA64IrHasExactOpP(pOut, []any{alSym("tbnz"), 0, 3, 102}),
														func() any {
															return alAnd(
																(!(alTruthy(xaBeA64IrHasOpP(pOut, alSym("tst-bm"))))),
																func() any {
																	return alAnd(
																		(!(alTruthy(xaBeA64IrHasExactOpP(pOut, []any{alSym("ldur-q"), 30, 29, -32})))),
																		func() any {
																			return alAnd(
																				xaBeA64IrHasExactOpP(pOut, []any{alSym("ldp-q-off"), 1, 2, 0, 0}),
																				func() any {
																					return alAnd(
																						xaBeA64IrHasExactOpP(pOut, []any{alSym("ldur-x"), 0, 0, 0}),
																						func() any {
																							return alAnd(
																								xaBeA64IrHasExactOpP(pOut, []any{alSym("ldur-x"), 1, 0, 8}),
																								func() any {
																									return alAnd(
																										xaBeA64IrHasExactOpP(pOut, []any{alSym("stp-off"), 1, 3, 2, 1}),
																										func() any {
																											return alAnd(
																												xaBeA64IrHasExactOpP(pOut, []any{alSym("stur-x"), 2, 29, -48}),
																												func() any {
																													return alAnd(
																														xaBeA64IrHasExactOpP(pOut, []any{alSym("ldr-rx"), 7, 0, 1, 0}),
																														func() any {
																															return alAnd(
																																xaBeA64IrHasExactOpP(pOut, []any{alSym("ldr-rx"), 8, 0, 1, 1}),
																																func() any {
																																	return alAnd(
																																		xaBeA64IrHasExactOpP(pOut, []any{alSym("cmp-i"), 1, 7}),
																																		func() any {
																																			return alAnd(
																																				xaBeA64IrHasExactOpP(pOut, []any{alSym("and-bm"), 2, 1, 0, 2}),
																																				func() any {
																																					return alAnd(
																																						(xaListLen(ld65k) == 2),
																																						func() any {
																																							return alAnd(
																																								xaBeA64IrHasExactOpP(ld65k, []any{alSym("add-i12"), 16, 28, 15}),
																																								func() any {
																																									return xaBeA64IrHasExactOpP(ld65k, []any{alSym("ldr-x"), 16, 16, 4056})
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
	pBX16 := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "f_bx16"},
			[]any{alSym("mov-rr"), 16, 1},
			[]any{alSym("stur-x"), 2, 16, 0},
			[]any{alSym("b"), 10},
			[]any{alSym("lbl"), 20},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 10},
			[]any{alSym("mov-rr"), 0, 16},
			[]any{alSym("ret")},
		},
	)
	pBRx17 := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "f_brx17"},
			[]any{alSym("add-r-lsl"), 17, 20, 3, 3},
			[]any{alSym("stur-x"), 16, 17, 0},
			[]any{alSym("b"), 12},
			[]any{alSym("lbl"), 22},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 12},
			[]any{alSym("add-i"), 0, 17, 16},
			[]any{alSym("ret")},
		},
	)
	pOvlQ := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "f_ovlq"},
			[]any{alSym("stur-q"), 0, 29, -64},
			[]any{alSym("stur-q"), 1, 29, -72},
			[]any{alSym("ldur-q"), 0, 29, -64},
			[]any{alSym("ret")},
		},
	)
	pOvlX := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "f_ovlx"},
			[]any{alSym("stur-x"), 0, 29, -16},
			[]any{alSym("stur-x"), 1, 29, -20},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("ret")},
		},
	)
	peepSndOk := alAnd(
		xaBeA64IrHasExactOpP(pBX16, []any{alSym("mov-rr"), 16, 1}),
		func() any {
			return alAnd(
				xaBeA64IrHasExactOpP(pBRx17, []any{alSym("add-r-lsl"), 17, 20, 3, 3}),
				func() any {
					return alAnd(
						xaBeA64IrHasExactOpP(pOvlQ, []any{alSym("ldur-q"), 0, 29, -64}),
						func() any {
							return alAnd(
								xaBeA64IrHasExactOpP(pOvlX, []any{alSym("ldur-x"), 0, 29, -16}),
								func() any {
									return alAnd(
										xaBeA64InsFpBelowP([]any{alSym("add-r"), 1, 2, 29}, -8),
										func() any {
											return xaBeA64InsFpBelowP([]any{alSym("ldr-rx"), 1, 2, 29, 0}, -8)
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
	badLdp := xaBeA64CheckIrOpts(
		[]any{[]any{alSym("lbl"), "f"}, []any{alSym("ldp-off"), 1, 1, 29, -2}, []any{alSym("ret")}},
		nil,
		0,
		true,
	)
	return []any{pOut, peepOk, peepSndOk, badLdp}
}

// Self-test for Round 2 AArch64 encodings, fast bitmask encoder, peephole/liveness DCE/retarget/fusions,
// 1-apart LDP/STP + xzr STP pairing, isel (`csinc`/`csinv`/`cmp-i12`/`adds-i12`), shared epilogue, and MV clamp fix.
func xaBeA64R2CodegenSelftest() any {
	_exactArmv8WordEncodingsVals := xaBeA64R2CodegenSelftestExactArmv8WordEncodings()
	encOk := alHead(_exactArmv8WordEncodingsVals)
	adrOk := nth(1, _exactArmv8WordEncodingsVals)
	bmOk := nth(2, _exactArmv8WordEncodingsVals)
	r2P := nth(3, _exactArmv8WordEncodingsVals)
	peep2Ok := nth(4, _exactArmv8WordEncodingsVals)
	_fullAirLCompilationVals := xaBeA64R2CodegenSelftestFullAirLCompilation()
	irIsel := alHead(_fullAirLCompilationVals)
	irEpi := nth(1, _fullAirLCompilationVals)
	iselOk := nth(2, _fullAirLCompilationVals)
	badAadd := nth(3, _fullAirLCompilationVals)
	badAstr := nth(4, _fullAirLCompilationVals)
	badCmps := nth(5, _fullAirLCompilationVals)
	revHp := nth(6, _fullAirLCompilationVals)
	revFl := nth(7, _fullAirLCompilationVals)
	revAl := nth(8, _fullAirLCompilationVals)
	revTr := nth(9, _fullAirLCompilationVals)
	revGcBl := nth(10, _fullAirLCompilationVals)
	revGcTr := nth(11, _fullAirLCompilationVals)
	revFpMv := nth(12, _fullAirLCompilationVals)
	_gX29DerivedRegistersVals := xaBeA64R2CodegenSelftestX29Derived()
	revFpSub := alHead(_gX29DerivedRegistersVals)
	revXzr := nth(1, _gX29DerivedRegistersVals)
	revFpAlias := nth(2, _gX29DerivedRegistersVals)
	revFpOff := nth(3, _gX29DerivedRegistersVals)
	revFpLoop := nth(4, _gX29DerivedRegistersVals)
	revOk := xaBeA64R2CodegenSelftestRevOk(
		revHp,
		revFl,
		revAl,
		revTr,
		revGcBl,
		revGcTr,
		revFpMv,
		revFpSub,
		revXzr,
		revFpAlias,
		revFpOff,
		revFpLoop,
	)
	if (alTruthy(encOk) &&
		alTruthy(adrOk) &&
		alTruthy(bmOk) &&
		alTruthy(peep2Ok) &&
		alTruthy(iselOk) &&
		alTruthy(revOk) &&
		(alHead(badAadd) == nil) &&
		(alHead(badAstr) == nil) &&
		(alHead(badCmps) == nil)) {
		return true
	} else {
		panic(alCat("a64 r2 codegen selftest failed: ", formatSexp(
	[]any{
		alSym("enc"),
		encOk,
		alSym("adr"),
		adrOk,
		alSym("bm"),
		bmOk,
		alSym("peep2"),
		peep2Ok,
		alSym("isel"),
		iselOk,
		alSym("rev"),
		revOk,
		alSym("baadd"),
		alHead(badAadd),
		alSym("bastr"),
		alHead(badAstr),
		alSym("bcmps"),
		alHead(badCmps),
		alSym("r2-p"),
		r2P,
		alSym("rev-hp"),
		revHp,
		alSym("rev-fl"),
		revFl,
		alSym("rev-al"),
		revAl,
		alSym("rev-tr"),
		revTr,
		alSym("ir-isel"),
		irIsel,
		alSym("ir-epi"),
		irEpi,
	},
)))
	}
}

// Check segment of `xa-be-a64-r2-codegen-selftest`: Exact ARMv8 word encodings verified against GNU objdump -D -b binary -m aarch64
// Evaluates bindings `enc-ok` through `peep2-ok` in order and returns the list (enc-ok adr-ok bm-ok r2-p peep2-ok) consumed by later checks.
// local
func xaBeA64R2CodegenSelftestExactArmv8WordEncodings() any {
	encOk := ((xaBeA64InstWord([]any{alSym("csinc"), 0, 1, 2, "eq"}, 0, nil) == 2592212000) &&
		(xaBeA64InstWord([]any{alSym("csinv"), 0, 1, 2, "ne"}, 0, nil) == 3665956896) &&
		(xaBeA64InstWord([]any{alSym("csneg"), 0, 1, 1, "ge"}, 0, nil) == 3665929248) &&
		(xaBeA64InstWord([]any{alSym("cmp-i12"), 0, 1}, 0, nil) == 4047504415) &&
		(xaBeA64InstWord([]any{alSym("cmn-i12"), 0, 1}, 0, nil) == 2973762591) &&
		(xaBeA64InstWord([]any{alSym("adds-i12"), 0, 1, 1}, 0, nil) == 2973762592) &&
		(xaBeA64InstWord([]any{alSym("subs-i12"), 0, 1, 1}, 0, nil) == 4047504416) &&
		(xaBeA64InstWord([]any{alSym("cmp-r-lsl"), 0, 1, 3}, 0, nil) == 3942714399) &&
		(xaBeA64InstWord([]any{alSym("cmp-r-lsr"), 0, 1, 3}, 0, nil) == 3946908703) &&
		(xaBeA64InstWord([]any{alSym("cmp-r-asr"), 0, 1, 3}, 0, nil) == 3951103007) &&
		(xaBeA64InstWord([]any{alSym("tst-r-lsl"), 0, 1, 3}, 0, nil) == 3925937183) &&
		(xaBeA64InstWord([]any{alSym("tst-r-lsr"), 0, 1, 3}, 0, nil) == 3930131487) &&
		(xaBeA64InstWord([]any{alSym("tst-r-asr"), 0, 1, 3}, 0, nil) == 3934325791) &&
		(xaBeA64InstWord([]any{alSym("bic-r"), 0, 1, 2}, 0, nil) == 2317484064))
	lblsA := alPut(map[any]any{}, "rt_val_t", alCons(4259856, nil))
	wAldr := xaBeA64AdrpLdrWords(0, "rt_val_t", 4194480, lblsA)
	wAadd := xaBeA64AdrpAddWords(0, "rt_val_t", 5, 4194480, lblsA)
	wAstr := xaBeA64AdrpStrWords(1, 2, "rt_val_t", 4194480, lblsA)
	xaoExp := xaBeA64XaoWidenExtBcond(
		[]any{
			[]any{alSym("adr-ldr-x"), 0, "rt_val_t"},
			[]any{alSym("adr-lbl-add"), 1, "xstr_0", 2},
			[]any{alSym("adr-str-x"), 3, 4, "rt_val_t"},
		},
		map[any]any{},
		nil,
	)
	adrOk := alAnd(
		(alHead(wAldr) == 2415919232),
		func() any {
			return alAnd(
				(alTail(wAldr) == 4181723136),
				func() any {
					return alAnd(
						(alHead(wAadd) == 2415919232),
						func() any {
							return alAnd(
								(alTail(wAadd) == 2432717824),
								func() any {
									return alAnd(
										(alHead(wAstr) == 2415919234),
										func() any {
											return alAnd(
												(alTail(wAstr) == 4177528897),
												func() any {
													return alAnd(
														xaBeA64IrHasExactOpP(xaoExp, []any{alSym("adr-lbl"), 0, "rt_val_t"}),
														func() any {
															return alAnd(
																xaBeA64IrHasExactOpP(xaoExp, []any{alSym("ldr-x"), 0, 0, 0}),
																func() any {
																	return alAnd(
																		xaBeA64IrHasExactOpP(xaoExp, []any{alSym("add-i"), 1, 1, 2}),
																		func() any {
																			return xaBeA64IrHasExactOpP(xaoExp, []any{alSym("str-x"), 3, 4, 0})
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
	bmOk := (alEqual(xaBeA64EncodeBitmask(7), []any{1, 0, 2}) &&
		alEqual(xaBeA64EncodeBitmask(-8), []any{1, 61, 60}) &&
		alEqual(xaBeA64EncodeBitmask(15), []any{1, 0, 3}) &&
		alEqual(xaBeA64EncodeBitmask(-16), []any{1, 60, 59}) &&
		alEqual(xaBeA64EncodeBitmask(255), []any{1, 0, 7}) &&
		alEqual(xaBeA64EncodeBitmask(65535), []any{1, 0, 15}) &&
		alEqual(xaBeA64EncodeBitmask(4294967295), []any{1, 0, 31}) &&
		alEqual(xaBeA64EncodeBitmask(248), []any{1, 61, 4}) &&
		alEqual(xaBeA64EncodeBitmask(-2), []any{1, 63, 62}) &&
		alEqual(xaBeA64EncodeBitmask(-65536), []any{1, 48, 47}) &&
		(xaBeA64EncodeBitmask(0) == nil) &&
		(xaBeA64EncodeBitmask(-1) == nil) &&
		(xaBeA64EncodeBitmask(5) == nil))
	r2P := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "r2_fn"},
			[]any{alSym("add-i"), 9, 0, 99},
			[]any{alSym("cmp-i"), 1, 0},
			[]any{alSym("cset"), 10, "lt"},
			[]any{alSym("neg-r"), 11, 1},
			[]any{alSym("cmp-i"), 10, 0},
			[]any{alSym("csel"), 1, 11, 1, "ne"},
			[]any{alSym("cmp-i"), 2, 0},
			[]any{alSym("cset"), 12, "gt"},
			[]any{alSym("add-r"), 2, 2, 12},
			[]any{alSym("mvn-r"), 13, 3},
			[]any{alSym("and-r"), 3, 2, 13},
			[]any{alSym("ubfm"), 4, 1, 61, 60},
			[]any{alSym("and-bm"), 4, 4, 61, 60},
			[]any{alSym("ubfm"), 6, 3, 8, 7},
			[]any{alSym("sbfm"), 6, 6, 56, 63},
			[]any{alSym("ubfm"), 7, 4, 61, 60},
			[]any{alSym("cmp-r"), 6, 7},
			[]any{alSym("bcond"), "eq", 20},
			[]any{alSym("movz"), 16, 0, 0},
			[]any{alSym("stur-x"), 16, 29, -16},
			[]any{alSym("stur-x"), 6, 29, -8},
			[]any{alSym("ldur-x"), 14, 29, -32},
			[]any{alSym("add-i"), 0, 4, 1},
			[]any{alSym("ldur-x"), 15, 29, -24},
			[]any{alSym("adr-lbl"), 16, "rt_val_t"},
			[]any{alSym("ldr-x"), 16, 16, 0},
			[]any{alSym("add-r"), 0, 0, 14},
			[]any{alSym("add-r"), 0, 0, 15},
			[]any{alSym("add-r"), 0, 0, 16},
			[]any{alSym("add-r"), 0, 0, 1},
			[]any{alSym("add-r"), 0, 0, 2},
			[]any{alSym("add-r"), 0, 0, 3},
			[]any{alSym("add-i"), 5, 0, 8},
			[]any{alSym("stur-x"), 2, 29, -48},
			[]any{alSym("mov-rr"), 0, 5},
			[]any{alSym("lbl"), 20},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	r2Haz := xaBeA64PeepPairLdst(
		[]any{
			[]any{alSym("stur-x"), 16, 29, -8},
			[]any{alSym("movz"), 16, 7, 0},
			[]any{alSym("stur-x"), 16, 29, -16},
		},
		nil,
	)
	peep2Ok := alAnd(
		(!(alTruthy(xaBeA64IrHasExactOpP(r2P, []any{alSym("add-i"), 9, 0, 99})))),
		func() any {
			return alAnd(
				xaBeA64IrHasExactOpP(r2P, []any{alSym("add-i"), 0, 0, 8}),
				func() any {
					return alAnd(
						(!(alTruthy(xaBeA64IrHasExactOpP(r2P, []any{alSym("mov-rr"), 0, 5})))),
						func() any {
							return alAnd(
								xaBeA64IrHasExactOpP(r2P, []any{alSym("csneg"), 1, 1, 1, "ge"}),
								func() any {
									return alAnd(
										xaBeA64IrHasExactOpP(r2P, []any{alSym("csinc"), 2, 2, 2, "le"}),
										func() any {
											return alAnd(
												xaBeA64IrHasExactOpP(r2P, []any{alSym("bic-r"), 3, 2, 3}),
												func() any {
													return alAnd(
														(!(alTruthy(xaBeA64IrHasOpP(r2P, alSym("and-bm"))))),
														func() any {
															return alAnd(
																xaBeA64IrHasExactOpP(r2P, []any{alSym("sbfm"), 6, 3, 0, 7}),
																func() any {
																	return alAnd(
																		xaBeA64IrHasExactOpP(r2P, []any{alSym("cmp-r-lsl"), 6, 4, 3}),
																		func() any {
																			return alAnd(
																				xaBeA64IrHasExactOpP(r2P, []any{alSym("stp-off"), 31, 6, 29, -2}),
																				func() any {
																					return alAnd(
																						xaBeA64IrHasExactOpP(r2P, []any{alSym("ldp-off"), 14, 15, 29, -4}),
																						func() any {
																							return alAnd(
																								xaBeA64IrHasExactOpP(r2P, []any{alSym("adr-ldr-x"), 16, "rt_val_t"}),
																								func() any {
																									return (!(alTruthy(xaBeA64IrHasOpP(r2Haz, alSym("stp-off")))))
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
	return []any{encOk, adrOk, bmOk, r2P, peep2Ok}
}

// Check segment of `xa-be-a64-r2-codegen-selftest`: Full AIR-L compilation checks: cmp-i12/cmn-i12/adds-i12, select->csinc/csinv, shared ep...
// Evaluates bindings `r2-src` through `rev-fp-mv` in order and returns the list (ir-isel ir-epi isel-ok bad-aadd bad-astr bad-cmps rev-hp rev-fl rev-al rev-tr rev-gc-bl rev-gc-tr rev-fp-mv) consumed by later checks.
// local
func xaBeA64R2CodegenSelftestFullAirLCompilation() any {
	r2Src := "(air-module a64_r2_isel\n              (func callee ((x val)) -> (val val)\n                (attrs (effects) (caps))\n                (block entry ((x val)) (ret x x)))\n              (func r2_isel ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c1 b1) (l.eq x (i 4096)))\n                  (= (s1 i64) (l.select c1 y (i 1)))\n                  (= (c2 b1) (l.eq s1 (i -4096)))\n                  (= (s2 i64) (l.select c2 (i -1) s1))\n                  (= ((s3 i64) (ov b1)) (l.add.ovf s2 (i 4096)))\n                  (ret s3)))\n              (func r2_epi ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap) (caps))\n                (block entry ((x val) (n i64))\n                  (= ((r0 val) (r1 val)) (call (sym callee) x))\n                  (= (c1 b1) (l.eq n (i 1)))\n                  (br c1 (b1) (b2)))\n                (block b1 () (ret r0))\n                (block b2 ()\n                  (= (c2 b1) (l.eq n (i 2)))\n                  (br c2 (b3) (b4)))\n                (block b3 () (attrs cold) (ret r1))\n                (block b4 () (attrs cold) (ret x))))"
	r2Pr := xaAirParseStr(r2Src)
	r2Mod := func() any { if alTruthy(alHead(r2Pr)) { return alTail(r2Pr) }; return func() any { panic(alCat("r2 parse: ", alTail(r2Pr))) }() }()
	r2Fmap := alPut(alPut(alPut(map[any]any{}, "callee", []any{"xfn_callee", "xclo_callee", 1}), "r2_isel", []any{"xfn_r2_isel", "xclo_r2_isel", 2}), "r2_epi", []any{"xfn_r2_epi", "xclo_r2_epi", 2})
	r2Cr := xaBeA64CompileModOpts(r2Mod, r2Fmap, xaCmodNew(), nil, true)
	r2Irs := func() any { if alTruthy(xaAirErrP(r2Cr)) { return nil }; return nth(0, alTail(r2Cr)) }()
	irIsel := func() any { if pairp(r2Irs) { return nth(1, r2Irs) }; return nil }()
	irEpi := func() any { if pairp(r2Irs) { return nth(2, r2Irs) }; return nil }()
	iselOk := alAnd(
		(!alTruthy(xaAirErrP(r2Cr))),
		func() any {
			return alAnd(
				xaBeA64IrHasOpP(irIsel, alSym("cmp-i12")),
				func() any {
					return alAnd(
						xaBeA64IrHasOpP(irIsel, alSym("cmn-i12")),
						func() any {
							return alAnd(
								xaBeA64IrHasOpP(irIsel, alSym("adds-i12")),
								func() any {
									return alAnd(
										xaBeA64IrHasOpP(irIsel, alSym("csinc")),
										func() any {
											return alAnd(
												xaBeA64IrHasOpP(irIsel, alSym("csinv")),
												func() any {
													return ((xaBeA64IrCountOpLoop(irEpi, alSym("ret"), 0) == 1) &&
														(xaBeA64IrCountOpLoop(irEpi, alSym("csel"), 0) == 1))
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
	badAadd := xaBeA64CheckIrOpts(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("adr-lbl-add"), 0, "xstr_0", 8},
			[]any{alSym("ret")},
		},
		nil,
		0,
		true,
	)
	badAstr := xaBeA64CheckIrOpts(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("adr-str-x"), 1, 1, "rt_val_t"},
			[]any{alSym("ret")},
		},
		nil,
		0,
		true,
	)
	badCmps := xaBeA64CheckIrOpts(
		[]any{[]any{alSym("lbl"), "f"}, []any{alSym("cmp-r-lsl"), 0, 1, 64}, []any{alSym("ret")}},
		nil,
		0,
		true,
	)
	revHp := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_hp"},
			[]any{alSym("add-i"), 27, 27, 24},
			[]any{alSym("mov-rr"), 0, 27},
			[]any{alSym("add-i"), 26, 26, 16},
			[]any{alSym("ldr-x"), 1, 26, 0},
			[]any{alSym("bl"), "rt_gc_run"},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revFl := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fl"},
			[]any{alSym("cmp-i"), 0, 1},
			[]any{alSym("cset"), 2, "eq"},
			[]any{alSym("cmp-i"), 2, 0},
			[]any{alSym("csel"), 1, 3, 4, "ne"},
			[]any{alSym("lbl"), 10},
			[]any{alSym("bcond"), "eq", 10},
			[]any{alSym("mov-rr"), 0, 1},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revAl := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_al"},
			[]any{alSym("adr-lbl"), 0, "rt_gc_run"},
			[]any{alSym("ldr-x"), 0, 0, 0},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revTr := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_tr"},
			[]any{alSym("adr-lbl"), 16, 10},
			[]any{alSym("str-x"), 16, 28, 208},
			[]any{alSym("add-i"), 19, 0, 5},
			[]any{alSym("b"), "rt_err_type"},
			[]any{alSym("lbl"), 10},
			[]any{alSym("mov-rr"), 0, 19},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revGcBl := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_gc_bl"},
			[]any{alSym("movz"), 19, 7, 0},
			[]any{alSym("movz"), 20, 7, 0},
			[]any{alSym("bl"), "rt_arena_exit"},
			[]any{alSym("ldp-off"), 19, 20, 29, -4},
			[]any{alSym("mov-rr"), 31, 29},
			[]any{alSym("ldp-post"), 29, 30, 31, 2},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revGcTr := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_gc_tr"},
			[]any{alSym("movz"), 21, 7, 0},
			[]any{alSym("b"), "rt_err_type"},
		},
	)
	revFpMv := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_mv"},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("mov-rr"), 2, 29},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("stur-x"), 3, 2, -16},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	return []any{
		irIsel,
		irEpi,
		iselOk,
		badAadd,
		badAstr,
		badCmps,
		revHp,
		revFl,
		revAl,
		revTr,
		revGcBl,
		revGcTr,
		revFpMv,
	}
}

// Check segment of `xa-be-a64-r2-codegen-selftest`: (g) x29-derived registers (rev-4 R10 LOW-1): a store through a copy/offset of x29 made...
// Evaluates bindings `rev-fp-sub` through `rev-fp-loop` in order and returns the list (rev-fp-sub rev-xzr rev-fp-alias rev-fp-off rev-fp-loop) consumed by later checks.
// local
func xaBeA64R2CodegenSelftestX29Derived() any {
	revFpSub := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_sub"},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("subs-i"), 2, 29, 16},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("stur-x"), 3, 2, 0},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revXzr := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_xzr"},
			[]any{alSym("ubfm"), 1, 0, 61, 60},
			[]any{alSym("and-bm"), 31, 1, 61, 60},
			[]any{alSym("mov-rr"), 0, 1},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revFpAlias := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_alias"},
			[]any{alSym("mov-rr"), 2, 29},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("stur-x"), 3, 2, -16},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revFpOff := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_off"},
			[]any{alSym("sub-i"), 2, 29, 16},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("stur-x"), 3, 2, 0},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revFpLoop := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_loop"},
			[]any{alSym("movz"), 19, 0, 0},
			[]any{alSym("lbl"), 13},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("stur-x"), 3, 19, -16},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("mov-rr"), 19, 29},
			[]any{alSym("cbnz"), 0, 13},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	return []any{revFpSub, revXzr, revFpAlias, revFpOff, revFpLoop}
}

// Check segment of `xa-be-a64-r2-codegen-selftest`: indirect entries: a `br` target (non-local label) and an address-taken catch handler en...
// Evaluates bindings `rev-fp-esc` through `rev-ok` in order and returns `rev-ok`.
// local
func xaBeA64R2CodegenSelftestRevOk(revHp any, revFl any, revAl any, revTr any, revGcBl any, revGcTr any, revFpMv any, revFpSub any, revXzr any, revFpAlias any, revFpOff any, revFpLoop any) any {
	revFpEsc := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_esc"},
			[]any{alSym("sub-i"), 2, 29, 16},
			[]any{alSym("str-x"), 2, 5, 0},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("ldr-x"), 4, 5, 0},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("stur-x"), 3, 4, 0},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revFpCs := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_cs"},
			[]any{alSym("mov-rr"), 19, 29},
			[]any{alSym("bl"), "rt_fp_any"},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("stur-x"), 3, 19, -16},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revFpBr := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_br"},
			[]any{alSym("mov-rr"), 19, 29},
			[]any{alSym("ldr-x"), 16, 28, 8},
			[]any{alSym("br"), 16},
			[]any{alSym("lbl"), "rev_fp_br_t"},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("stur-x"), 3, 19, -16},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revFpCatch := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_catch"},
			[]any{alSym("mov-rr"), 19, 29},
			[]any{alSym("adr-lbl"), 0, ".Lrev_fp_h"},
			[]any{alSym("bl"), "rt_fp_try"},
			[]any{alSym("b"), ".Lrev_fp_out"},
			[]any{alSym("lbl"), ".Lrev_fp_h"},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("stur-x"), 3, 19, -16},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("lbl"), ".Lrev_fp_out"},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revFpAlloca := xaBeA64PeepholeEx(
		[]any{
			[]any{alSym("lbl"), "rev_fp_alloca"},
			[]any{alSym("sub-i"), 2, 29, 128},
			[]any{alSym("sub-i"), 4, 29, 16},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("str-x"), 3, 2, 0},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("stur-x"), 3, 4, -8},
			[]any{alSym("ldur-x"), 5, 29, -16},
			[]any{alSym("add-r"), 0, 0, 5},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
		-64,
		true,
	)
	revFpHeap := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "rev_fp_heap"},
			[]any{alSym("sub-i12"), 17, 29, 1},
			[]any{alSym("stur-x"), 6, 17, -16},
			[]any{alSym("add-i"), 17, 5, 8},
			[]any{alSym("movz"), 1, 11, 0},
			[]any{alSym("stur-x"), 1, 29, -16},
			[]any{alSym("movz"), 3, 22, 0},
			[]any{alSym("str-x"), 3, 17, 0},
			[]any{alSym("str-x"), 3, 7, 8},
			[]any{alSym("ldur-x"), 0, 29, -16},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	revOk := alAnd(
		xaBeA64IrHasExactOpP(revHp, []any{alSym("add-i"), 27, 27, 24}),
		func() any {
			return alAnd(
				xaBeA64IrHasExactOpP(revHp, []any{alSym("mov-rr"), 0, 27}),
				func() any {
					return alAnd(
						xaBeA64IrHasExactOpP(revHp, []any{alSym("add-i"), 26, 26, 16}),
						func() any {
							return alAnd(
								xaBeA64IrHasExactOpP(revFl, []any{alSym("cmp-i"), 2, 0}),
								func() any {
									return alAnd(
										xaBeA64IrHasExactOpP(revFl, []any{alSym("cset"), 2, "eq"}),
										func() any {
											return alAnd(
												(!alTruthy(xaBeA64PeepAligned8LblP("rt_gc_run"))),
												func() any {
													return alAnd(
														(!alTruthy(xaBeA64PeepAligned8LblP("rt_gc_entry"))),
														func() any {
															return alAnd(
																(!alTruthy(xaBeA64PeepAligned8LblP("rt_cli_file_arg"))),
																func() any {
																	return alAnd(
																		(!alTruthy(xaBeA64PeepAligned8LblP("rt_val_to_i64"))),
																		func() any {
																			return alAnd(
																				xaBeA64PeepAligned8LblP("rt_val_t"),
																				func() any {
																					return alAnd(
																						xaBeA64PeepAligned8LblP("rt_val_empty_str"),
																						func() any {
																							return alAnd(
																								xaBeA64PeepAligned8LblP("rt_cli_argc"),
																								func() any {
																									return alAnd(
																										(!(alTruthy(xaBeA64IrHasOpP(revAl, alSym("adr-ldr-x"))))),
																										func() any {
																											return alAnd(
																												xaBeA64IrHasExactOpP(revAl, []any{alSym("adr-lbl"), 0, "rt_gc_run"}),
																												func() any {
																													return alAnd(
																														xaBeA64IrHasExactOpP(revTr, []any{alSym("add-i"), 19, 0, 5}),
																														func() any {
																															return alAnd(
																																xaBeA64IrHasExactOpP(revGcBl, []any{alSym("movz"), 19, 7, 0}),
																																func() any {
																																	return alAnd(
																																		xaBeA64IrHasExactOpP(revGcBl, []any{alSym("movz"), 20, 7, 0}),
																																		func() any {
																																			return alAnd(
																																				xaBeA64IrHasExactOpP(revGcTr, []any{alSym("movz"), 21, 7, 0}),
																																				func() any {
																																					return alAnd(
																																						xaBeA64IrHasExactOpP(revFpMv, []any{alSym("ldur-x"), 0, 29, -16}),
																																						func() any {
																																							return alAnd(
																																								xaBeA64IrHasExactOpP(revFpSub, []any{alSym("ldur-x"), 0, 29, -16}),
																																								func() any {
																																									return alAnd(
																																										(!(alTruthy(xaBeA64IrHasExactOpP(revXzr, []any{alSym("mov-rr"), 31, 1})))),
																																										func() any {
																																											return alAnd(
																																												xaBeA64IrHasExactOpP(revFpAlias, []any{alSym("ldur-x"), 0, 29, -16}),
																																												func() any {
																																													return alAnd(
																																														xaBeA64IrHasExactOpP(revFpOff, []any{alSym("ldur-x"), 0, 29, -16}),
																																														func() any {
																																															return alAnd(
																																																xaBeA64IrHasExactOpP(revFpLoop, []any{alSym("ldur-x"), 0, 29, -16}),
																																																func() any {
																																																	return alAnd(
																																																		xaBeA64IrHasExactOpP(revFpEsc, []any{alSym("ldur-x"), 0, 29, -16}),
																																																		func() any {
																																																			return alAnd(
																																																				xaBeA64IrHasExactOpP(revFpCs, []any{alSym("ldur-x"), 0, 29, -16}),
																																																				func() any {
																																																					return alAnd(
																																																						xaBeA64IrHasExactOpP(revFpBr, []any{alSym("ldur-x"), 0, 29, -16}),
																																																						func() any {
																																																							return alAnd(
																																																								xaBeA64IrHasExactOpP(revFpCatch, []any{alSym("ldur-x"), 0, 29, -16}),
																																																								func() any {
																																																									return alAnd(
																																																										(!(alTruthy(xaBeA64IrHasExactOpP(revFpAlloca, []any{alSym("ldur-x"), 0, 29, -16})))),
																																																										func() any {
																																																											return alAnd(
																																																												xaBeA64IrHasExactOpP(revFpAlloca, []any{alSym("ldur-x"), 5, 29, -16}),
																																																												func() any {
																																																													return (!(alTruthy(xaBeA64IrHasExactOpP(revFpHeap, []any{alSym("ldur-x"), 0, 29, -16}))))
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
	return revOk
}

// Unit & adversarial regression tests for Round 3 AArch64 codegen: callee-saved remapping + frameless leaf recovery,
// early-exit shrink-wrapping (with BTBL trap framing & swap hazard rejection), tbz/tbnz #63, ubfx/sbfx, LHS shift-cmp,
// narrow-load boxed char cmp, spilled-base ldr-rx/str-rx, trap DCE, rt_tail_guard_chk x11 liveness, and dup mvclr removal.
func xaBeA64R3CodegenSelftest() any {
	_peepholeRound3CmpVals := xaBeA64R3CodegenSelftestPeepholeRound3Cmp()
	r3P := alHead(_peepholeRound3CmpVals)
	peep3Ok := nth(1, _peepholeRound3CmpVals)
	frUnc := nth(2, _peepholeRound3CmpVals)
	rcsLeaf := nth(3, _peepholeRound3CmpVals)
	rcsOk := nth(4, _peepholeRound3CmpVals)
	frCnt := nth(5, _peepholeRound3CmpVals)
	swOut := nth(6, _peepholeRound3CmpVals)
	swHaz := nth(7, _peepholeRound3CmpVals)
	swOk := xaBeA64R3CodegenSelftestSwOk(frUnc, frCnt, swOut, swHaz)
	_fullAirLCompilationVals := xaBeA64R3CodegenSelftestFullAirLCompilation(frCnt)
	irR3 := alHead(_fullAirLCompilationVals)
	isel3Ok := nth(1, _fullAirLCompilationVals)
	mv3Ok := nth(2, _fullAirLCompilationVals)
	if (alTruthy(peep3Ok) && alTruthy(rcsOk) && alTruthy(swOk) && alTruthy(isel3Ok) && alTruthy(mv3Ok)) {
		return true
	} else {
		panic(alCat("a64 r3 codegen selftest failed: ", formatSexp(
	[]any{
		alSym("peep3"),
		peep3Ok,
		alSym("rcs"),
		rcsOk,
		alSym("sw"),
		swOk,
		alSym("isel3"),
		isel3Ok,
		alSym("mv3"),
		mv3Ok,
		alSym("r3-p"),
		r3P,
		alSym("rcs-leaf"),
		rcsLeaf,
		alSym("sw-out"),
		swOut,
		alSym("sw-haz"),
		swHaz,
		alSym("ir-r3"),
		irR3,
	},
)))
	}
}

// Check segment of `xa-be-a64-r3-codegen-selftest`: Peephole Round 3: cmp-i 0 + b.lt/b.ge -> tbnz/tbz #63, 1-bit and-bm+cbz -> tbz,
// Evaluates bindings `r3-p` through `sw-haz` in order and returns the list (r3-p peep3-ok fr-unc rcs-leaf rcs-ok fr-cnt sw-out sw-haz) consumed by later checks.
// local
func xaBeA64R3CodegenSelftestPeepholeRound3Cmp() any {
	r3P := xaBeA64Peephole(
		[]any{
			[]any{alSym("lbl"), "r3_fn"},
			[]any{alSym("cmp-i"), 0, 0},
			[]any{alSym("bcond"), "lt", 10},
			[]any{alSym("and-bm"), 4, 1, 62, 0},
			[]any{alSym("cbz"), 4, 10},
			[]any{alSym("and-bm"), 5, 2, 0, 10},
			[]any{alSym("ubfm"), 2, 5, 10, 63},
			[]any{alSym("ubfm"), 6, 3, 48, 47},
			[]any{alSym("sbfm"), 3, 6, 24, 63},
			[]any{alSym("ubfm"), 7, 1, 61, 60},
			[]any{alSym("cmp-r"), 7, 2},
			[]any{alSym("bcond"), "lt", 10},
			[]any{alSym("ldr-rb"), 8, 1, 2, 0},
			[]any{alSym("ubfm"), 8, 8, 61, 60},
			[]any{alSym("cmp-i"), 8, 736},
			[]any{alSym("bcond"), "eq", 20},
			[]any{alSym("mov-rr"), 9, 0},
			[]any{alSym("bl"), "rt_err_pair"},
			[]any{alSym("brk"), 0},
			[]any{alSym("lbl"), 10},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("add-r"), 0, 2, 3},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 20},
			[]any{alSym("movz"), 11, 5, 0},
			[]any{alSym("bl"), "rt_tail_guard_chk"},
			[]any{alSym("str-x"), 31, 28, 224},
			[]any{alSym("ret")},
		},
	)
	peep3Ok := alAnd(
		xaBeA64IrHasExactOpP(r3P, []any{alSym("tbnz"), 0, 63, 10}),
		func() any {
			return alAnd(
				xaBeA64IrHasExactOpP(r3P, []any{alSym("tbz"), 1, 2, 10}),
				func() any {
					return alAnd(
						xaBeA64IrHasExactOpP(r3P, []any{alSym("ubfm"), 2, 2, 10, 10}),
						func() any {
							return alAnd(
								xaBeA64IrHasExactOpP(r3P, []any{alSym("sbfm"), 3, 3, 8, 47}),
								func() any {
									return alAnd(
										xaBeA64IrHasExactOpP(r3P, []any{alSym("cmp-r-lsl"), 2, 1, 3}),
										func() any {
											return alAnd(
												xaBeA64IrHasExactOpP(r3P, []any{alSym("bcond"), "gt", 10}),
												func() any {
													return alAnd(
														xaBeA64IrHasExactOpP(r3P, []any{alSym("cmp-i"), 8, 92}),
														func() any {
															return alAnd(
																(!(alTruthy(xaBeA64IrHasExactOpP(r3P, []any{alSym("mov-rr"), 9, 0})))),
																func() any {
																	return alAnd(
																		xaBeA64IrHasExactOpP(r3P, []any{alSym("movz"), 11, 5, 0}),
																		func() any {
																			return (xaBeA64IrCountOpLoop(r3P, alSym("str-x"), 0) == 2)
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
	frUnc := []any{
		alSym("a64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		0,
		[]any{"x19"},
		[]any{alCons("x19", -16)},
		[]any{alCons("x23", -24)},
		nil,
		map[any]any{},
		-48,
		-64,
		-80,
		-96,
		96,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		32,
		map[any]any{},
	}
	irLeafCs := []any{
		[]any{alSym("lbl"), "r3_leaf"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 32},
		[]any{alSym("stur-x"), 31, 29, -8},
		[]any{alSym("stp-off"), 23, 19, 29, -3},
		[]any{alSym("mov-rr"), 19, 0},
		[]any{alSym("add-i"), 23, 1, 5},
		[]any{alSym("cbz"), 19, 10},
		[]any{alSym("add-r"), 0, 19, 23},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 23, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 10},
		[]any{alSym("bl"), "rt_err_type"},
		[]any{alSym("brk"), 0},
	}
	rcsLeaf := xaBeA64RemapCalleeSaved(irLeafCs, frUnc, nil, nil, map[any]any{})
	irCatchCs := []any{
		[]any{alSym("lbl"), "r3_catch"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 32},
		[]any{alSym("stur-x"), 31, 29, -8},
		[]any{alSym("stp-off"), 23, 19, 29, -3},
		[]any{alSym("adr-lbl"), 16, 10},
		[]any{alSym("str-x"), 16, 28, 208},
		[]any{alSym("mov-rr"), 19, 0},
		[]any{alSym("add-i"), 23, 1, 5},
		[]any{alSym("add-r"), 0, 19, 23},
		[]any{alSym("lbl"), 10},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 23, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
	}
	rcsCatch := xaBeA64RemapCalleeSaved(irCatchCs, frUnc, nil, nil, map[any]any{})
	rcsOk := alAnd(
		(!(alTruthy(xaBeA64IrHasOpP(rcsLeaf, alSym("stp-off"))))),
		func() any {
			return alAnd(
				(!(alTruthy(xaBeA64IrHasOpP(rcsLeaf, alSym("ldp-off"))))),
				func() any {
					return alAnd(
						(!(alTruthy(xaBeA64IrHasOpP(rcsLeaf, alSym("ldp-post"))))),
						func() any {
							return alAnd(
								(!alTruthy(xaBeA64IrUsesNegFpP(rcsLeaf))),
								func() any {
									return alAnd(
										xaBeA64IrHasExactOpP(rcsLeaf, []any{alSym("stp-pre"), 29, 30, 31, -2}),
										func() any {
											return alAnd(
												alHead(xaBeA64CheckIrOpts(rcsLeaf, nil, 0, nil)),
												func() any {
													return alAnd(
														xaBeA64IrHasOpP(rcsCatch, alSym("stp-off")),
														func() any {
															return xaBeA64IrHasOpP(rcsCatch, alSym("ldp-off"))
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
	frCnt := []any{
		alSym("a64-frame"),
		true,
		nil,
		2,
		0,
		3,
		2,
		[]any{"x19", "x20"},
		nil,
		nil,
		nil,
		map[any]any{},
		-48,
		-64,
		-80,
		-96,
		96,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		32,
		map[any]any{},
	}
	irSwIn := []any{
		[]any{alSym("lbl"), "r3_sw"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 48},
		[]any{alSym("movz"), 16, 3, 0},
		[]any{alSym("stur-x"), 16, 29, -8},
		[]any{alSym("stp-off"), 20, 19, 29, -3},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stur-x"), 16, 29, -32},
		[]any{alSym("tst-bm"), 0, 0, 2},
		[]any{alSym("bcond"), "ne", 10},
		[]any{alSym("mov-rr"), 19, 0},
		[]any{alSym("mov-rr"), 20, 1},
		[]any{alSym("cbz"), 19, 20},
		[]any{alSym("bl"), "rt_alloc"},
		[]any{alSym("add-r"), 0, 0, 20},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 20},
		[]any{alSym("mov-rr"), 0, 20},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 10},
		[]any{alSym("bl"), "rt_err_type"},
		[]any{alSym("brk"), 0},
	}
	swOut := alHead(xaBeA64ShrinkWrap(irSwIn, frCnt, nil, nil, xaCmodNew()))
	irSwHaz := []any{
		[]any{alSym("lbl"), "r3_swhaz"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 32},
		[]any{alSym("stur-x"), 31, 29, -8},
		[]any{alSym("stp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 19, 0},
		[]any{alSym("mov-rr"), 20, 1},
		[]any{alSym("cbz"), 2, 20},
		[]any{alSym("bl"), "rt_alloc"},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 20},
		[]any{alSym("mov-rr"), 0, 20},
		[]any{alSym("add-r"), 0, 0, 19},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
	}
	swHaz := alHead(xaBeA64ShrinkWrap(irSwHaz, frUnc, true, nil, xaCmodNew()))
	return []any{r3P, peep3Ok, frUnc, rcsLeaf, rcsOk, frCnt, swOut, swHaz}
}

// Check segment of `xa-be-a64-r3-codegen-selftest`: Regression #1: multi-insn movz/movk x16 entry constant MUST NOT split across prologue
// Evaluates bindings `ir-sw-x16a` through `sw-ok` in order and returns `sw-ok`.
// local
func xaBeA64R3CodegenSelftestSwOk(frUnc any, frCnt any, swOut any, swHaz any) any {
	irSwX16a := []any{
		[]any{alSym("lbl"), "r3_sw_x16a"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 32},
		[]any{alSym("stur-x"), 31, 29, -8},
		[]any{alSym("stp-off"), 20, 19, 29, -3},
		[]any{alSym("movz"), 16, 46080, 0},
		[]any{alSym("movk"), 16, 37282, 1},
		[]any{alSym("cmp-r"), 0, 16},
		[]any{alSym("bcond"), "eq", 20},
		[]any{alSym("movz"), 16, 1, 0},
		[]any{alSym("bl"), "rt_alloc"},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 20},
		[]any{alSym("movz"), 0, 6216, 0},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
	}
	swX16a := alHead(xaBeA64ShrinkWrap(irSwX16a, frUnc, nil, nil, xaCmodNew()))
	irSwX16b := []any{
		[]any{alSym("lbl"), "r3_sw_x16b"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 48},
		[]any{alSym("movz"), 16, 3, 0},
		[]any{alSym("stur-x"), 16, 29, -8},
		[]any{alSym("stp-off"), 20, 19, 29, -3},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stur-x"), 16, 29, -32},
		[]any{alSym("mul"), 3, 0, 16},
		[]any{alSym("cmp-i"), 3, 168},
		[]any{alSym("bcond"), "eq", 20},
		[]any{alSym("bl"), "rt_alloc"},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 20},
		[]any{alSym("movz"), 0, 7992, 0},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
	}
	swX16b := alHead(xaBeA64ShrinkWrap(irSwX16b, frCnt, nil, nil, xaCmodNew()))
	irSwX16c := []any{
		[]any{alSym("lbl"), "r3_sw_x16c"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 48},
		[]any{alSym("movz"), 16, 3, 0},
		[]any{alSym("stur-x"), 16, 29, -8},
		[]any{alSym("stp-off"), 20, 19, 29, -3},
		[]any{alSym("movz"), 16, 7, 0},
		[]any{alSym("stur-x"), 16, 29, -32},
		[]any{alSym("cbz"), 0, 20},
		[]any{alSym("bl"), "rt_alloc"},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 20},
		[]any{alSym("mov-rr"), 0, 16},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ldp-off"), 20, 19, 29, -3},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
	}
	swX16c := alHead(xaBeA64ShrinkWrap(irSwX16c, frCnt, nil, nil, xaCmodNew()))
	irSwX17a := []any{
		[]any{alSym("lbl"), "r15_sw_x17a"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 32},
		[]any{alSym("movz"), 16, 3, 0},
		[]any{alSym("movz"), 17, 7, 0},
		[]any{alSym("stp-off"), 17, 16, 29, -2},
		[]any{alSym("stp-off"), 17, 17, 29, -4},
		[]any{alSym("cmp-i"), 0, 0},
		[]any{alSym("csel"), 0, 2, 17, "gt"},
		[]any{alSym("cbz"), 1, 20},
		[]any{alSym("bl"), "rt_alloc"},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 20},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
	}
	swX17a := alHead(xaBeA64ShrinkWrap(irSwX17a, frCnt, nil, nil, xaCmodNew()))
	irSwX17b := []any{
		[]any{alSym("lbl"), "r15_sw_x17b"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 32},
		[]any{alSym("movz"), 16, 3, 0},
		[]any{alSym("movz"), 17, 7, 0},
		[]any{alSym("stp-off"), 17, 16, 29, -2},
		[]any{alSym("stp-off"), 17, 17, 29, -4},
		[]any{alSym("cbz"), 0, 20},
		[]any{alSym("bl"), "rt_alloc"},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 20},
		[]any{alSym("mov-rr"), 0, 17},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("mov-rr"), 31, 29},
		[]any{alSym("ldp-post"), 29, 30, 31, 2},
		[]any{alSym("ret")},
	}
	swX17b := alHead(xaBeA64ShrinkWrap(irSwX17b, frCnt, nil, nil, xaCmodNew()))
	scmAdjIr := []any{
		[]any{alSym("lbl"), "f"},
		[]any{alSym("cbz"), 0, 100},
		[]any{alSym("mov-rr"), 5, 3},
		[]any{alSym("cbnz"), 1, 200},
		[]any{alSym("movz"), 5, 0, 0},
		[]any{alSym("add-r"), 0, 5, 5},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 100},
		[]any{alSym("lbl"), 200},
		[]any{alSym("add-r"), 0, 5, 0},
		[]any{alSym("ret")},
	}
	scmAdjOut := xaBeA64PeepSinkColdMov(scmAdjIr)
	scmOkIr := []any{
		[]any{alSym("lbl"), "f"},
		[]any{alSym("mov-rr"), 5, 3},
		[]any{alSym("cbnz"), 1, 200},
		[]any{alSym("movz"), 5, 0, 0},
		[]any{alSym("add-r"), 0, 5, 5},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 200},
		[]any{alSym("add-r"), 0, 5, 0},
		[]any{alSym("ret")},
	}
	scmOkOut := xaBeA64PeepSinkColdMov(scmOkIr)
	swOk := alAnd(
		(xaBeA64IrIndexExact(swOut, []any{alSym("tst-bm"), 0, 0, 2}, 0) < xaBeA64IrIndexExact(swOut, []any{alSym("stp-pre"), 29, 30, 31, -2}, 0)),
		func() any {
			return alAnd(
				(xaBeA64IrIndexExact(swOut, []any{alSym("cbz"), 0, nth(2, nth(5, swOut))}, 0) < xaBeA64IrIndexExact(swOut, []any{alSym("stp-pre"), 29, 30, 31, -2}, 0)),
				func() any {
					return alAnd(
						alHead(xaBeA64CheckIrOpts(swOut, true, 3, nil)),
						func() any {
							return alAnd(
								(xaBeA64IrIndexExact(swHaz, []any{alSym("cbz"), 2, 20}, 0) > xaBeA64IrIndexExact(swHaz, []any{alSym("stp-pre"), 29, 30, 31, -2}, 0)),
								func() any {
									return alAnd(
										(xaBeA64IrIndexExact(swX16a, []any{alSym("movz"), 16, 46080, 0}, 0) < xaBeA64IrIndexExact(swX16a, []any{alSym("movk"), 16, 37282, 1}, 0)),
										func() any {
											return alAnd(
												alHead(xaBeA64CheckIrOpts(swX16a, nil, 0, nil)),
												func() any {
													return ((xaBeA64IrIndexExact(swX16b, []any{alSym("mul"), 3, 0, 16}, 0) > xaBeA64IrIndexExact(swX16b, []any{alSym("stp-pre"), 29, 30, 31, -2}, 0)) &&
														(xaBeA64IrIndexExact(swX16c, []any{alSym("cbz"), 0, 20}, 0) > xaBeA64IrIndexExact(swX16c, []any{alSym("stp-pre"), 29, 30, 31, -2}, 0)) &&
														(xaBeA64IrIndexExact(swX17a, []any{alSym("csel"), 0, 2, 17, "gt"}, 0) > xaBeA64IrIndexExact(swX17a, []any{alSym("stp-pre"), 29, 30, 31, -2}, 0)) &&
														(xaBeA64IrIndexExact(swX17b, []any{alSym("cbz"), 0, 20}, 0) > xaBeA64IrIndexExact(swX17b, []any{alSym("stp-pre"), 29, 30, 31, -2}, 0)) &&
														alEqual(scmAdjOut, scmAdjIr) &&
														alEqual(scmOkOut, []any{
															[]any{alSym("lbl"), "f"},
															[]any{alSym("cbnz"), 1, 200},
															[]any{alSym("movz"), 5, 0, 0},
															[]any{alSym("add-r"), 0, 5, 5},
															[]any{alSym("ret")},
															[]any{alSym("lbl"), 200},
															[]any{alSym("mov-rr"), 5, 3},
															[]any{alSym("add-r"), 0, 5, 0},
															[]any{alSym("ret")},
														}))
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
	return swOk
}

// Check segment of `xa-be-a64-r3-codegen-selftest`: Full AIR-L compilation checks: sign-bit tbnz #63, and+shr -> ubfx, shl+sar -> sbfx, shi...
// Evaluates bindings `r3-src` through `mv3-ok` in order and returns the list (ir-r3 isel3-ok mv3-ok) consumed by later checks.
// local
func xaBeA64R3CodegenSelftestFullAirLCompilation(frCnt any) any {
	r3Src := "(air-module a64_r3_isel\n              (func r3_sign ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c b1) (l.lt x (i 0)))\n                  (br c (neg) (pos)))\n                (block neg () (ret y))\n                (block pos ()\n                  (= (a i64) (l.and x (i 2047)))\n                  (= (u i64) (l.shr a (i 10)))\n                  (= (s1 i64) (l.shl y (i 16)))\n                  (= (s2 i64) (l.sar s1 (i 24)))\n                  (= (r i64) (l.add u s2))\n                  (= (sh i64) (l.shl r (i 3)))\n                  (= (c2 b1) (l.lt sh x))\n                  (br c2 (lo) (hi)))\n                (block lo () (ret r))\n                (block hi () (ret x))))"
	r3Pr := xaAirParseStr(r3Src)
	r3Mod := func() any { if alTruthy(alHead(r3Pr)) { return alTail(r3Pr) }; return func() any { panic(alCat("r3 parse: ", alTail(r3Pr))) }() }()
	r3Fmap := alPut(map[any]any{}, "r3_sign", []any{"xfn_r3_sign", "xclo_r3_sign", 2})
	r3Cr := xaBeA64CompileModOpts(r3Mod, r3Fmap, xaCmodNew(), nil, true)
	irR3 := func() any { if alTruthy(xaAirErrP(r3Cr)) { return nil }; return nth(0, nth(0, alTail(r3Cr))) }()
	isel3Ok := alAnd(
		(!alTruthy(xaAirErrP(r3Cr))),
		func() any {
			return alAnd(
				alOr(
					xaBeA64IrHasOpP(irR3, alSym("tbnz")),
					func() any {
						return xaBeA64IrHasOpP(irR3, alSym("tbz"))
					},
				),
				func() any {
					return alAnd(
						xaBeA64IrHasExactOpP(irR3, []any{alSym("ubfm"), 2, 0, 10, 10}),
						func() any {
							return alAnd(
								xaBeA64IrHasOpP(irR3, alSym("sbfm")),
								func() any {
									return alAnd(
										xaBeA64IrHasOpP(irR3, alSym("cmp-r-lsl")),
										func() any {
											return ((xaBeA64RtFixedArity1("rt_b_cons") == 2) &&
												(xaBeA64RtFixedArity1("rt_b_self") == 0) &&
												(xaBeA64RtFixedArity1("rt_jit_invoke_tramp") == 7) &&
												(xaBeA64RtFixedArity1("rt_b_bytes_find_non_ascii") == 2) &&
												(xaBeA64RtFixedArity1("rt_unknown_xyz") == -1))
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
	mvDeadIr := reverse(
		nth(
			0,
			xaBeA64EmitMvGprRecvCore(
				[]any{"x0", "x1", "x2"},
				[]any{alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 2)},
				[]any{true, nil, nil},
				frCnt,
				nil,
				[]any{nil, nil, xaCmodNew()},
			),
		),
	)
	mvLiveIr := reverse(
		nth(
			0,
			xaBeA64EmitMvGprRecvCore(
				[]any{"x0", "x1", "x2"},
				[]any{alCons(alSym("gpr"), 0), alCons(alSym("gpr"), 1), alCons(alSym("gpr"), 2)},
				[]any{true, true, nil},
				frCnt,
				nil,
				[]any{nil, nil, xaCmodNew()},
			),
		),
	)
	mv3Ok := alAnd(
		(!(alTruthy(xaBeA64IrHasOpP(mvDeadIr, alSym("ldp-off"))))),
		func() any {
			return alAnd(
				(!(alTruthy(xaBeA64IrHasExactOpP(mvDeadIr, []any{alSym("ldr-x"), 16, 28, 224})))),
				func() any {
					return alAnd(
						xaBeA64IrHasExactOpP(mvDeadIr, []any{alSym("str-x"), 31, 28, 224}),
						func() any {
							return alAnd(
								xaBeA64IrHasExactOpP(mvLiveIr, []any{alSym("ldp-off"), 17, 16, 28, 27}),
								func() any {
									return alAnd(
										xaBeA64IrHasExactOpP(mvLiveIr, []any{alSym("ccmp-i"), 17, 1, 4, "eq"}),
										func() any {
											return (!(alTruthy(xaBeA64IrHasOpP(mvLiveIr, alSym("bcond")))))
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
	return []any{irR3, isel3Ok, mv3Ok}
}

// Exercise late branch, addressing, and frame peepholes and their rejection cases.
func xaBeA64R5LocalPeepSelftest() any {
	loopIr := []any{
		[]any{alSym("lbl"), "fn"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("lbl"), 10},
		[]any{alSym("cmp-i"), 0, 3},
		[]any{alSym("bcond"), "ge", 12},
		[]any{alSym("lbl"), 11},
		[]any{alSym("add-i"), 0, 0, 1},
		[]any{alSym("b"), 10},
		[]any{alSym("lbl"), 12},
		[]any{alSym("ret")},
	}
	loopOut := []any{
		[]any{alSym("lbl"), "fn"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("b"), 10},
		[]any{alSym("lbl"), 11},
		[]any{alSym("add-i"), 0, 0, 1},
		[]any{alSym("lbl"), 10},
		[]any{alSym("cmp-i"), 0, 3},
		[]any{alSym("bcond"), "lt", 11},
		[]any{alSym("lbl"), 12},
		[]any{alSym("ret")},
	}
	noRotate := []any{
		[]any{alSym("lbl"), "fn"},
		[]any{alSym("lbl"), 10},
		[]any{alSym("cbz"), 3, 12},
		[]any{alSym("lbl"), 11},
		[]any{alSym("align8")},
		[]any{alSym("b"), 10},
		[]any{alSym("lbl"), 12},
		[]any{alSym("ret")},
	}
	adr := []any{alSym("add-r-lsl"), 13, 8, 12, 3}
	mid := []any{alSym("ldr-rx"), 14, 9, 12, 0}
	mem := []any{alSym("stur-x"), 14, 13, 0}
	storeIr := []any{
		[]any{alSym("stur-x"), 0, 29, -16},
		[]any{alSym("ldur-x"), 0, 29, -16},
		[]any{alSym("stp-off"), 1, 2, 29, -4},
		[]any{alSym("ldur-x"), 2, 29, -24},
		[]any{alSym("lbl"), 1},
		[]any{alSym("ldur-x"), 1, 29, -32},
		[]any{alSym("ret")},
	}
	storeOut := []any{
		[]any{alSym("stur-x"), 0, 29, -16},
		[]any{alSym("stp-off"), 1, 2, 29, -4},
		[]any{alSym("lbl"), 1},
		[]any{alSym("ldur-x"), 1, 29, -32},
		[]any{alSym("ret")},
	}
	wide := reverse(nth(0, xaBeA64InitNilSlots(0, 10, []any{nil, nil, nil})))
	wideEdge := reverse(nth(0, xaBeA64InitNilSlots(119, 127, []any{nil, nil, nil})))
	return alAnd(
		alEqual(xaBeA64PeepRotateLoops(loopIr, nil), loopOut),
		func() any {
			return alAnd(
				alEqual(xaBeA64PeepRotateLoops(noRotate, nil), noRotate),
				func() any {
					return alAnd(
						alEqual(xaBeA64PeepBranchSelect(
							[]any{alSym("bcond"), "eq", 12},
							[]any{[]any{alSym("add-i"), 0, 1, 1}, []any{alSym("lbl"), 12}},
							12,
						), []any{alSym("csinc"), 0, 0, 1, "eq"}),
						func() any {
							return alAnd(
								alEqual(xaBeA64PeepBranchSelect(
									[]any{alSym("bcond"), "ne", 12},
									[]any{[]any{alSym("movn"), 2, 0, 0}, []any{alSym("lbl"), 12}},
									12,
								), []any{alSym("csinv"), 2, 2, 31, "ne"}),
								func() any {
									return alAnd(
										(xaBeA64PeepBranchSelect(
											[]any{alSym("bcond"), "eq", 12},
											[]any{[]any{alSym("mov-rr"), 0, 31}, []any{alSym("lbl"), 12}},
											12,
										) == nil),
										func() any {
											return alAnd(
												(xaBeA64PeepBranchSelect(
													[]any{alSym("bcond"), "eq", 12},
													[]any{[]any{alSym("lbl"), 11}, []any{alSym("mov-rr"), 0, 1}, []any{alSym("lbl"), 12}},
													12,
												) == nil),
												func() any {
													return alAnd(
														alEqual(xaBeA64PeepBwdFoldAddrMiddle(adr, mid, mem, 0), []any{alSym("str-rx"), 14, 8, 12, 1}),
														func() any {
															return alAnd(
																(xaBeA64PeepBwdFoldAddrMiddle(adr, []any{alSym("ldr-rx"), 8, 9, 12, 0}, mem, 0) == nil),
																func() any {
																	return alAnd(
																		(xaBeA64PeepBwdFoldAddrMiddle(adr, []any{alSym("ldr-rx"), 14, 9, 13, 0}, mem, 0) == nil),
																		func() any {
																			return alAnd(
																				(xaBeA64PeepBwdFoldAddrMiddle(adr, mid, mem, xaBeA64PeepGbit(13)) == nil),
																				func() any {
																					return alAnd(
																						alEqual(xaBeA64PeepFinalReloads(storeIr, -64, nil), storeOut),
																						func() any {
																							return alAnd(
																								alEqual(xaBeA64PeepFinalReloads(storeIr, -8, nil), storeIr),
																								func() any {
																									return alAnd(
																										alEqual(wide, []any{
																											[]any{alSym("stur-x"), 16, 29, -16},
																											[]any{alSym("v-dup-gpr"), alSym("d2"), 31, 16},
																											[]any{alSym("stp-q-off"), 31, 31, 29, -3},
																											[]any{alSym("stp-q-off"), 31, 31, 29, -5},
																											[]any{alSym("stur-x"), 16, 29, -88},
																										}),
																										func() any {
																											return alAnd(
																												alEqual(wideEdge, []any{
																													[]any{alSym("v-dup-gpr"), alSym("d2"), 31, 16},
																													[]any{alSym("stp-q-off"), 31, 31, 29, -62},
																													[]any{alSym("stp-q-off"), 31, 31, 29, -64},
																												}),
																												func() any {
																													return xaBeA64CspOwnPeepSelftest()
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
				},
			)
		},
	)
}

// Verify csp-v1 owner tracking across diamond csel/csneg and fused tbnz, plus fpd/x17 cold-safepoint save preservation.
func xaBeA64CspOwnPeepSelftest() any {
	o7 := []any{7, 1, nil}
	o8 := []any{8, 0, nil}
	o9 := []any{9, 0, nil}
	o12a := []any{12, 0, nil}
	o12b := []any{12, 3, nil}
	o12c := []any{12, 4, nil}
	o16 := []any{16, 0, nil}
	iMovz := []any{alSym("movz"), 21, 8192, 1}
	iLdur := []any{alSym("ldur-x"), 0, 19, 6}
	cselIn := []any{
		[]any{alSym("bcond"), "gt", 10},
		[]any{alSym("mov-rr"), 21, 1},
		[]any{alSym("b"), 11},
		[]any{alSym("lbl"), 10},
		iMovz,
		[]any{alSym("lbl"), 11},
		iLdur,
	}
	cselOin := []any{o7, o7, o7, o8, o8, o9, o9}
	cselOut := []any{iMovz, []any{alSym("csel"), 21, 21, 1, "gt"}, iLdur}
	cselOout := xaBeA64OwnStep(cselIn, cselOin, cselOut)
	csnegOout := xaBeA64OwnStep(cselIn, cselOin, []any{iMovz, []any{alSym("csneg"), 21, 21, 21, "le"}, iLdur})
	iBl := []any{alSym("bl"), "xfn_1"}
	iLbl16 := []any{alSym("lbl"), 20}
	brIn := []any{iBl, []any{alSym("tst-bm"), 0, 54, 0}, []any{alSym("bcond"), "ne", 21}, iLbl16}
	brOin := []any{o12a, o12b, o12c, o16}
	brOout := xaBeA64OwnStep(brIn, brOin, []any{iBl, []any{alSym("tbnz"), 0, 10, 21}, iLbl16})
	swOout := xaBeA64OwnStep(
		brIn,
		brOin,
		[]any{iBl, []any{alSym("cmp-i"), 0, 7}, []any{alSym("cbnz"), 0, 21}, iLbl16},
	)
	cm := []any{alCons(10, 3), alCons(12, 3)}
	fpd8 := xaBeA64PeepGbit(8)
	return alAnd(
		alEqual(nth(1, cselOout), o8),
		func() any {
			return alAnd(
				alEqual(nth(1, csnegOout), o8),
				func() any {
					return alAnd(
						alEqual(nth(1, brOout), o12c),
						func() any {
							return alAnd(
								(nth(2, swOout) == nil),
								func() any {
									return alAnd(
										alEqual(xaBeA64PeepCopyPropFpd([]any{alSym("str-x"), 10, 17, 0}, cm, 0), []any{alSym("str-x"), 10, 17, 0}),
										func() any {
											return alAnd(
												alEqual(xaBeA64PeepCopyPropFpd([]any{alSym("str-x"), 10, 8, 0}, cm, fpd8), []any{alSym("str-x"), 10, 8, 0}),
												func() any {
													return alAnd(
														alEqual(xaBeA64PeepCopyPropFpd([]any{alSym("stp-off"), 10, 12, 8, -2}, cm, fpd8), []any{alSym("stp-off"), 10, 12, 8, -2}),
														func() any {
															return alAnd(
																alEqual(xaBeA64PeepCopyPropFpd([]any{alSym("str-x"), 10, 5, 0}, cm, fpd8), []any{alSym("str-x"), 3, 5, 0}),
																func() any {
																	return xaBeA64TdX1617Selftest()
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
}

// Verify `xa-be-a64-peep-fold-tail-diamond` rejects upward-exposed `x16`/`x17`/`movk` reads in `seq-s` while allowing
// internal `x16` definitions and non-scratch `seq-s`, plus `xa-be-a64-own-step` dst-retarget same-tail ownership.
func xaBeA64TdX1617Selftest() any {
	ref := alPut(map[any]any{}, 10, 1)
	bm := map[any]any{}
	br := []any{alSym("bcond"), "gt", 10}
	tdX16 := []any{
		[]any{alSym("mov-rr"), 0, 16},
		[]any{alSym("b"), 11},
		[]any{alSym("lbl"), 10},
		[]any{alSym("ldur-x"), 16, 29, -64},
		[]any{alSym("mov-rr"), 0, 16},
		[]any{alSym("lbl"), 11},
	}
	tdX17 := []any{
		[]any{alSym("mov-rr"), 0, 17},
		[]any{alSym("b"), 11},
		[]any{alSym("lbl"), 10},
		[]any{alSym("ldur-x"), 17, 29, -64},
		[]any{alSym("mov-rr"), 0, 17},
		[]any{alSym("lbl"), 11},
	}
	tdMovk := []any{
		[]any{alSym("movk"), 16, 1, 1},
		[]any{alSym("b"), 11},
		[]any{alSym("lbl"), 10},
		[]any{alSym("ldur-x"), 16, 29, -64},
		[]any{alSym("movk"), 16, 1, 1},
		[]any{alSym("lbl"), 11},
	}
	tdDef16 := []any{
		[]any{alSym("movz"), 16, 42, 0},
		[]any{alSym("mov-rr"), 0, 16},
		[]any{alSym("b"), 11},
		[]any{alSym("lbl"), 10},
		[]any{alSym("neg-r"), 2, 2},
		[]any{alSym("movz"), 16, 42, 0},
		[]any{alSym("mov-rr"), 0, 16},
		[]any{alSym("lbl"), 11},
	}
	tdDef16k := []any{
		[]any{alSym("movz"), 16, 42, 0},
		[]any{alSym("movk"), 16, 1, 1},
		[]any{alSym("mov-rr"), 0, 16},
		[]any{alSym("b"), 11},
		[]any{alSym("lbl"), 10},
		[]any{alSym("neg-r"), 2, 2},
		[]any{alSym("movz"), 16, 42, 0},
		[]any{alSym("movk"), 16, 1, 1},
		[]any{alSym("mov-rr"), 0, 16},
		[]any{alSym("lbl"), 11},
	}
	tdOk := []any{
		[]any{alSym("mov-rr"), 0, 1},
		[]any{alSym("b"), 11},
		[]any{alSym("lbl"), 10},
		[]any{alSym("neg-r"), 1, 1},
		[]any{alSym("mov-rr"), 0, 1},
		[]any{alSym("lbl"), 11},
	}
	iSt := []any{alSym("stur-x"), 1, 0, 24}
	iB := []any{alSym("b"), 3}
	o4 := []any{6, 4, nil}
	o5 := []any{6, 5, nil}
	o6 := []any{6, 6, nil}
	o8 := []any{6, 8, nil}
	o10 := []any{6, 10, nil}
	ownIn := []any{
		iSt,
		[]any{alSym("add-i"), 1, 0, 5},
		[]any{alSym("ldur-x"), 19, 1, 19},
		[]any{alSym("mov-rr"), 2, 20},
		[]any{alSym("add-i"), 2, 2, 8},
		[]any{alSym("mov-rr"), 20, 2},
		iB,
	}
	ownOin := []any{o4, o5, o6, []any{6, 7, nil}, o8, o10, o10}
	ownOut := []any{iSt, []any{alSym("ldr-x"), 19, 0, 24}, []any{alSym("add-i"), 20, 20, 8}, iB}
	ownRes := xaBeA64OwnStep(ownIn, ownOin, ownOut)
	o56 := []any{56, 0, nil}
	o57 := []any{57, 0, nil}
	o59 := []any{59, 0, nil}
	ldIn := []any{
		iSt,
		[]any{alSym("ldur-x"), 0, 21, 35},
		[]any{alSym("ldur-x"), 1, 21, 43},
		[]any{alSym("mov-rr"), 2, 1},
		[]any{alSym("mov-rr"), 1, 0},
		iB,
	}
	ldRes := xaBeA64OwnStep(
		ldIn,
		[]any{o4, o56, o57, o59, o59, o10},
		[]any{iSt, []any{alSym("ldur-x"), 1, 21, 35}, []any{alSym("ldur-x"), 2, 21, 43}, iB},
	)
	return alAnd(
		(xaBeA64PeepFoldTailDiamond(br, tdX16, 10, ref, bm) == nil),
		func() any {
			return alAnd(
				(xaBeA64PeepFoldTailDiamond(br, tdX17, 10, ref, bm) == nil),
				func() any {
					return alAnd(
						(xaBeA64PeepFoldTailDiamond(br, tdMovk, 10, ref, bm) == nil),
						func() any {
							return alAnd(
								pairp(xaBeA64PeepFoldTailDiamond(br, tdDef16, 10, ref, bm)),
								func() any {
									return alAnd(
										pairp(xaBeA64PeepFoldTailDiamond(br, tdDef16k, 10, ref, bm)),
										func() any {
											return alAnd(
												pairp(xaBeA64PeepFoldTailDiamond(br, tdOk, 10, ref, bm)),
												func() any {
													return alAnd(
														alEqual(nth(1, ownRes), o6),
														func() any {
															return alAnd(
																alEqual(nth(2, ownRes), o8),
																func() any {
																	return alAnd(
																		alEqual(nth(1, ldRes), o56),
																		func() any {
																			return alAnd(alEqual(nth(2, ldRes), o57), func() any { return xaBeA64ColdStubCselSelftest() })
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
}

// Verify A-CSP cold-range isolation across shrink-wrap early-ret + cold rt_div_zero stubs and 3/4-insn csneg/csinv folding.
func xaBeA64ColdStubCselSelftest() any {
	irCs := []any{
		[]any{alSym("lbl"), "f"},
		[]any{alSym("cmp-i"), 3, 0},
		[]any{alSym("bcond"), "le", 13},
		[]any{alSym("sbfm"), 2, 3, 3, 63},
		[]any{alSym("cbz"), 2, 14},
		[]any{alSym("sdiv"), 5, 4, 2},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 11},
		[]any{alSym("bl"), "rt_err_not_num"},
		[]any{alSym("brk"), 0},
		[]any{alSym("lbl"), 13},
		[]any{alSym("mov-rr"), 0, 2},
		[]any{alSym("str-x"), 31, 28, 224},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 14},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("bl"), "rt_div_zero"},
		[]any{alSym("brk"), 0},
	}
	vCs := xaAirListToVec(irCs)
	o02 := []any{0, 2, nil}
	o41 := []any{4, 1, nil}
	o42 := []any{4, 2, nil}
	o80 := []any{8, 0, nil}
	o42c := []any{4, 2, true}
	osCs := []any{
		alSym("pro"),
		o02,
		o02,
		o41,
		nil,
		o42,
		o42,
		o80,
		o80,
		o80,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		o42c,
		o42c,
	}
	posCs := alPut(alPut(alPut(map[any]any{}, 0, 0), 4, 1), 8, 2)
	fin := xaBeA64EvFinalOwners(vCs, irCs, osCs, posCs)
	irRt := []any{
		[]any{alSym("lbl"), "f"},
		[]any{alSym("cbz"), 0, 10},
		[]any{alSym("cbz"), 1, 13},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), 10},
		[]any{alSym("bl"), "rt_div_zero"},
		[]any{alSym("brk"), 0},
		[]any{alSym("lbl"), 13},
		[]any{alSym("mov-rr"), 0, 2},
		[]any{alSym("ret")},
	}
	osRt := []any{alSym("pro"), o02, o41, o42, o42c, o42c, o42c, nil, nil, nil}
	stRt := xaBeA64EvStubs(irRt, osRt, nil, nil, nil, xaBeA64EvBrOwners(irRt, osRt, map[any]any{}))
	fNeg := xaBeA64PeepFoldCselFuse3(
		[]any{alSym("neg-r"), 6, 1},
		[]any{[]any{alSym("cmp-i"), 5, 0}, []any{alSym("csel"), 5, 1, 6, "eq"}, []any{alSym("ret")}},
		[]any{64, 0, 0},
	)
	fImm4 := xaBeA64PeepFoldCselFuse3(
		[]any{alSym("movz"), 4, 56, 0},
		[]any{
			[]any{alSym("movn"), 5, 55, 0},
			[]any{alSym("cmp-r"), 0, 1},
			[]any{alSym("csel"), 4, 4, 5, "eq"},
			[]any{alSym("ret")},
		},
		[]any{48, 48, 16, 0},
	)
	fInv3 := xaBeA64PeepFoldCselFuse3(
		[]any{alSym("movz"), 4, 42, 0},
		[]any{[]any{alSym("movn"), 5, 42, 0}, []any{alSym("csel"), 4, 4, 5, "gt"}, []any{alSym("ret")}},
		[]any{48, 16, 0},
	)
	mDup := xaBeA64EvMono(
		[]any{o41, []any{8, 0, nil, 1}, o41, []any{4, 0, nil}, o42},
		posCs,
		alSym("pro"),
		nil,
		map[any]any{},
		nil,
	)
	return (alEqual(alAt(fin, 10), o80) &&
		alEqual(alAt(fin, 13), o80) &&
		alEqual(alAt(fin, 14), []any{4, 1, true}) &&
		alEqual(alAt(fin, 18), []any{4, 1, true}) &&
		alEqual(nth(7, stRt), []any{-1, -1, true}) &&
		alEqual(nth(9, stRt), []any{-1, -1, true}) &&
		pairp(fNeg) &&
		alEqual(nth(1, fNeg), []any{alSym("cmp-i"), 5, 0}) &&
		alEqual(nth(2, fNeg), []any{alSym("csneg"), 5, 1, 1, "eq"}) &&
		pairp(fImm4) &&
		alEqual(nth(1, fImm4), []any{alSym("movz"), 4, 56, 0}) &&
		alEqual(nth(2, fImm4), []any{alSym("cmp-r"), 0, 1}) &&
		alEqual(alHead(nth(3, fImm4)), []any{alSym("csneg"), 4, 4, 4, "eq"}) &&
		pairp(fInv3) &&
		alEqual(nth(1, fInv3), []any{alSym("movz"), 4, 42, 0}) &&
		alEqual(nth(2, fInv3), []any{alSym("csinv"), 4, 4, 4, "gt"}) &&
		alEqual(nth(0, mDup), o41) &&
		alEqual(nth(1, mDup), []any{8, 0, nil, 1}) &&
		alEqual(nth(2, mDup), []any{-1, -1, nil, 0}) &&
		alEqual(nth(3, mDup), []any{-1, -1, nil, 0}) &&
		alEqual(nth(4, mDup), o42))
}

// Seed parcopy simulator state `(cons regs mem)`: register location `"xN"`/`"dN"` or `(raw-slot k)` (via frame `fr`)
// initially holds the location itself as a unique token.
func xaBeA64PcmixSeed(loc any, regs any, mem any, fr any) any {
	if stringp(loc) {
		return alCons(alPut(regs, loc, loc), mem)
	} else {
		return alCons(regs, alPut(mem, alGet(xaBeA64FrRawMap(fr), nth(1, loc)), loc))
	}
}

// Seed every destination and source location of a parallel copy `copies` (`(dst . src)` pairs) with its own token.
func xaBeA64PcmixInit(copies any, regs any, mem any, fr any) any {
	if (copies == nil) {
		return alCons(regs, mem)
	} else {
		s1 := xaBeA64PcmixSeed(alHead(alHead(copies)), regs, mem, fr)
		s2 := xaBeA64PcmixSeed(alTail(alHead(copies)), alHead(s1), alTail(s1), fr)
		return xaBeA64PcmixInit(alTail(copies), alHead(s2), alTail(s2), fr)
	}
}

// Execute the `x29`-relative move subset a lowered parallel copy may contain over register map `regs` and 8-byte slot
// map `mem` (a 16-byte `q` store also writes `hi` into the upper lane); returns `(cons regs mem)`, or nil on other ops.
func xaBeA64PcmixSim(xs any, regs any, mem any) any {
	if (xs == nil) {
		return alCons(regs, mem)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		a := nth(1, ins)
		b := nth(2, ins)
		off := func() any { if pairp(alTail(alTail(alTail(ins)))) { return nth(3, ins) }; return 0 }()
		memP := alEqual(b, 29)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("mov-rr"):
			return xaBeA64PcmixSim(
				alTail(xs),
				alPut(regs, alCat("x", alStr(a)), alGet(regs, alCat("x", alStr(b)))),
				mem,
			)
		case alSym("fmov-dd"), alSym("v-mov"):
			return xaBeA64PcmixSim(
				alTail(xs),
				alPut(regs, alCat("d", alStr(a)), alGet(regs, alCat("d", alStr(b)))),
				mem,
			)
		case alSym("fmov-xd"):
			return xaBeA64PcmixSim(
				alTail(xs),
				alPut(regs, alCat("x", alStr(a)), alGet(regs, alCat("d", alStr(b)))),
				mem,
			)
		case alSym("fmov-dx"):
			return xaBeA64PcmixSim(
				alTail(xs),
				alPut(regs, alCat("d", alStr(a)), alGet(regs, alCat("x", alStr(b)))),
				mem,
			)
		case alSym("ldur-x"), alSym("ldr-x"):
			if alTruthy(memP) {
				return xaBeA64PcmixSim(alTail(xs), alPut(regs, alCat("x", alStr(a)), alGet(mem, off)), mem)
			} else {
				return nil
			}
		case alSym("stur-x"), alSym("str-x"):
			if alTruthy(memP) {
				return xaBeA64PcmixSim(alTail(xs), regs, alPut(mem, off, alGet(regs, alCat("x", alStr(a)))))
			} else {
				return nil
			}
		case alSym("ldur-d"), alSym("ldr-d"), alSym("ldur-q"), alSym("ldr-q"):
			if alTruthy(memP) {
				return xaBeA64PcmixSim(alTail(xs), alPut(regs, alCat("d", alStr(a)), alGet(mem, off)), mem)
			} else {
				return nil
			}
		case alSym("stur-d"), alSym("str-d"):
			if alTruthy(memP) {
				return xaBeA64PcmixSim(alTail(xs), regs, alPut(mem, off, alGet(regs, alCat("d", alStr(a)))))
			} else {
				return nil
			}
		case alSym("stur-q"), alSym("str-q"):
			if alTruthy(memP) {
				return xaBeA64PcmixSim(
					alTail(xs),
					regs,
					alPut(alPut(mem, off, alGet(regs, alCat("d", alStr(a)))), alWrap((off + 8)), alSym("hi")),
				)
			} else {
				return nil
			}
		default:
			return nil
		}
	}
}

// True when every `(dst . src)` copy in `rem` finds `src`'s initial token at `dst` in the final simulator state.
func xaBeA64PcmixCheck(rem any, regs any, mem any, fr any) any {
	if (rem == nil) {
		return true
	} else if alTruthy(func() any {
		d := alHead(alHead(rem))
		return alEqual(func() any { if stringp(d) { return alGet(regs, d) }; return alGet(mem, alGet(xaBeA64FrRawMap(fr), nth(1, d))) }(), alTail(alHead(rem)))
	}()) {
		return xaBeA64PcmixCheck(alTail(rem), regs, mem, fr)
	} else {
		return nil
	}
}

// Resolve, lower and simulate one AArch64 parallel copy, returning true when it delivers every source to its destination.
func xaBeA64PcmixRun(copies any, fr any) any {
	movs := xaAirRaResolveParcopy(copies, "x16")
	ins := reverse(alHead(xaBeA64EmitParcopyMovs(movs, fr, []any{nil, nil, nil})))
	init := xaBeA64PcmixInit(copies, map[any]any{}, map[any]any{}, fr)
	fin := xaBeA64PcmixSim(ins, alHead(init), alTail(init))
	return alAnd(
		(!(fin == nil)),
		func() any {
			return xaBeA64PcmixCheck(copies, alHead(fin), alTail(fin), fr)
		},
	)
}

// Compile a standalone privileged AIR-L module with `main () -> (i64)` to a Linux AArch64 ELF64 executable
// whose `_start` calls `xfn_main` and exits with its return code (for multi-target qemu-aarch64 regression tests).
// !caps: (!io !fs-rw)
func xaBeA64AirElfCli() any {
	args := xaObjCliAfterDd(sysArgv())
	inPath := nth(0, args)
	outPath := nth(1, args)
	pr := xaAirParseStr(readFile(inPath))
	m := func() any { if alTruthy(alHead(pr)) { return alTail(pr) }; return func() any { panic(alCat("A64 AIR-L parse failed: ", alStr(alTail(pr)))) }() }()
	cmod := func() any { if ((xaListLen(args) >= 3) && alEqual(nth(2, args), "--a64-dotprod")) { return xaBeA64CmodWithDotprod(xaCmodNew(), alSym("on")) }; return xaCmodNew() }()
	res := xaBeA64CompileModOpts(m, map[any]any{}, cmod, nil, true)
	irs := func() any { if alTruthy(xaAirErrP(res)) { return func() any { panic(alStr(alTail(res))) }() }; return nth(1, res) }()
	fnIr := xaObjFlattenIrsRev(irs, nil)
	startIr := []any{
		[]any{alSym("lbl"), "_start"},
		[]any{alSym("adr-lbl"), 28, "tc_stub"},
		[]any{alSym("bl"), "xfn_main"},
		[]any{alSym("movz"), 8, 94, 0},
		[]any{alSym("svc"), 0},
	}
	elf := xaBeA64EmitElf(
		xaAppendFast(startIr, fnIr),
		[]any{[]any{alSym("align16")}, []any{alSym("lbl"), "tc_stub"}, []any{alSym("zeros"), 4096}},
		0,
	)
	xaObjWriteFile(outPath, xaChunksToBytes(alTail(elf)))
	return 0
}

// Emit an AArch64 C-ABI entry trampoline using target-default LSE (Darwin/iOS-sim on, else LL/SC).
func xaBeA64EmitCTrampCore(cSym any, alienFn any, params any, retTy any, libP any, tgtDesc any) any {
	lseP := ((!(tgtDesc == nil)) &&
		(alEqual(xaTgtOs(tgtDesc), "darwin") || alEqual(xaTgtOs(tgtDesc), "ios-sim")))
	return xaBeA64EmitCTrampCoreLse(cSym, alienFn, params, retTy, libP, tgtDesc, lseP)
}

// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR label, LSE toggle, and outlining toggle.
func xaBeA64EmitExportCTrampLblOptsLseOut(exportDecl any, libPfx any, tgtDesc any, alienFnLbl any, libP any, lseP any, outP any) any {
	cSym := xaFfiExpCSym(exportDecl)
	alienFn := func() any { if stringp(alienFnLbl) { return alienFnLbl }; return alStr(xaFfiExpAlienFn(exportDecl)) }()
	params := xaFfiExpParams(exportDecl)
	retTy := xaFfiExpRet(exportDecl)
	onErr := xaFfiExpOnError(exportDecl)
	return xaBeA64EmitCTrampCoreLseErrOpt(cSym, alienFn, params, retTy, libP, tgtDesc, lseP, onErr, outP)
}

// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR function label, and LSE toggle.
func xaBeA64EmitExportCTrampLblOptsLse(exportDecl any, libPfx any, tgtDesc any, alienFnLbl any, libP any, lseP any) any {
	return xaBeA64EmitExportCTrampLblOptsLseOut(exportDecl, libPfx, tgtDesc, alienFnLbl, libP, lseP, nil)
}

// Emit an AArch64 C-ABI export trampoline with explicit lib-p mode and resolved AIR function label.
func xaBeA64EmitExportCTrampLblOpts(exportDecl any, libPfx any, tgtDesc any, alienFnLbl any, libP any) any {
	lseP := ((!(tgtDesc == nil)) &&
		(alEqual(xaTgtOs(tgtDesc), "darwin") || alEqual(xaTgtOs(tgtDesc), "ios-sim")))
	return xaBeA64EmitExportCTrampLblOptsLse(exportDecl, libPfx, tgtDesc, alienFnLbl, libP, lseP)
}

// Emit an AArch64 C-ABI export trampoline targeting resolved AIR label alien-fn-lbl (defaults to --lib mode).
func xaBeA64EmitExportCTrampLbl(exportDecl any, libPfx any, tgtDesc any, alienFnLbl any) any {
	return xaBeA64EmitExportCTrampLblOpts(exportDecl, libPfx, tgtDesc, alienFnLbl, true)
}

// Tail-recursively emit AArch64 internal-linkage C-ABI trampolines for static ffi-callback descriptors.
func xaBeA64EmitCallbackTrampsLoop(cbs any, libP any, tgtDesc any, fnLblMap any, lseP any, acc any) any {
	if (cbs == nil) {
		return reverse(acc)
	} else {
		cb := alHead(cbs)
		cbLbl := nth(0, cb)
		afn := nth(1, cb)
		params := nth(2, cb)
		retTy := nth(3, cb)
		k := stringDowncase(alStr(afn))
		hit := func() any { if (fnLblMap == nil) { return nil }; return xaSbGet(k, fnLblMap) }()
		flbl := func() any { if (hit == nil) { return xaBeA64FnLbl(k, fnLblMap) }; return alHead(alTail(hit)) }()
		tir := xaBeA64EmitCTrampCoreLse(cbLbl, flbl, params, retTy, libP, tgtDesc, lseP)
		return xaBeA64EmitCallbackTrampsLoop(
			alTail(cbs),
			libP,
			tgtDesc,
			fnLblMap,
			lseP,
			xaRevPrepend(tir, acc),
		)
	}
}

// Emit AArch64 static internal-linkage C-ABI callback trampolines with explicit LSE toggle.
func xaBeA64EmitCallbackTrampsLse(cbs any, libP any, tgtDesc any, fnLblMap any, lseP any) any {
	return xaBeA64EmitCallbackTrampsLoop(cbs, libP, tgtDesc, fnLblMap, lseP, nil)
}

// Emit AArch64 static internal-linkage C-ABI callback trampolines for all ffi-callback descriptors.
func xaBeA64EmitCallbackTramps(cbs any, libP any, tgtDesc any, fnLblMap any) any {
	lseP := ((!(tgtDesc == nil)) &&
		(alEqual(xaTgtOs(tgtDesc), "darwin") || alEqual(xaTgtOs(tgtDesc), "ios-sim")))
	return xaBeA64EmitCallbackTrampsLoop(cbs, libP, tgtDesc, fnLblMap, lseP, nil)
}

// Emit an AArch64 C-ABI export trampoline using the export-decl's alien-fn name directly.
func xaBeA64EmitExportCTramp(exportDecl any, libPfx any, tgtDesc any) any {
	return xaBeA64EmitExportCTrampLbl(exportDecl, libPfx, tgtDesc, alStr(xaFfiExpAlienFn(exportDecl)))
}

// Emit the 5 core C-ABI library lifecycle wrapper symbols (plus 13 R2 ext-bytes wrappers when `eb-p`) plus rt_lib_run_init_on_tc.
func xaBeA64EmitLibLifecycleWrappersOpt(libPfx any, ebP any) any {
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	savedRegs := xaAppendFast([]any{alCons(29, 32), alCons(30, 40)}, xaBeA64TrampRegPairs(19, 28, 48, nil))
	frameSz := 128
	a0 := []any{[]any{alSym("lbl"), "rt_lib_run_init_on_tc"}}
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaBeA64EmitAddOffOnto(31, 31, alWrap((0 - frameSz)), 17, __th_1)
		__th_3 := xaBeA64TrampSaveRegs(alSym("x"), savedRegs, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 28, 0}, __th_3)
		__th_5 := xaBeA64EmitLoadOffOnto(alSym("x"), 27, 28, 70016, 17, __th_4)
		__th_6 := xaBeA64EmitLoadOffOnto(alSym("x"), 26, 28, 70024, 17, __th_5)
		__th_7 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_7)
		__th_9 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_8)
		__th_10 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_9)
		__th_11 := xaBeA64EmitAddOffOnto(29, 31, 16, 17, __th_10)
		__th_12 := alCons([]any{alSym("str-x"), 31, 29, 0}, __th_11)
		__th_13 := alCons([]any{alSym("stur-x"), 31, 29, -8}, __th_12)
		__th_14 := xaBeA64EmitStoreOffOnto(alSym("x"), 29, 28, 344, 17, __th_13)
		__th_15 := alCons([]any{alSym("add-i"), 16, 31, 0}, __th_14)
		__th_16 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 352, 17, __th_15)
		__th_17 := alCons([]any{alSym("adr-lbl"), 16, ".Lrt_a64_init_catch"}, __th_16)
		__th_18 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 360, 17, __th_17)
		__th_19 := alCons([]any{alSym("movz"), 16, 3, 0}, __th_18)
		__th_20 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 320, 17, __th_19)
		__th_21 := alCons([]any{alSym("bl"), "rt_lib_init_globals_on_tc"}, __th_20)
		__th_22 := xaBeA64EmitStoreOffOnto(alSym("x"), 27, 28, 70016, 17, __th_21)
		__th_23 := xaBeA64EmitStoreOffOnto(alSym("x"), 26, 28, 70024, 17, __th_22)
		__th_24 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_23)
		__th_25 := alCons([]any{alSym("b"), ".Lrt_a64_init_done"}, __th_24)
		__th_26 := alCons([]any{alSym("lbl"), ".Lrt_a64_init_catch"}, __th_25)
		__th_27 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_26)
		__th_28 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_27)
		__th_29 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_28)
		__th_30 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_29)
		__th_31 := xaBeA64EmitLoadOffOnto(alSym("x"), 29, 28, 344, 17, __th_30)
		__th_32 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 352, 17, __th_31)
		__th_33 := alCons([]any{alSym("add-i"), 31, 16, 0}, __th_32)
		__th_34 := alCons([]any{alSym("bl"), "rt_ffi_set_last_err_val"}, __th_33)
		__th_35 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_34)
		__th_36 := alCons([]any{alSym("bl"), "rt_ffi_cleanup_unwind"}, __th_35)
		__th_37 := xaBeA64EmitStoreOffOnto(alSym("x"), 27, 28, 70016, 17, __th_36)
		__th_38 := xaBeA64EmitStoreOffOnto(alSym("x"), 26, 28, 70024, 17, __th_37)
		__th_39 := alCons([]any{alSym("movn"), 0, 0, 0}, __th_38)
		__th_40 := alCons([]any{alSym("lbl"), ".Lrt_a64_init_done"}, __th_39)
		__th_41 := xaBeA64TrampLoadRegs(alSym("x"), savedRegs, __th_40)
		__th_42 := xaBeA64EmitAddOffOnto(31, 31, frameSz, 17, __th_41)
		return alCons([]any{alSym("ret")}, __th_42)
	}()
	return xaAppendFast(
		[]any{
			[]any{alSym("lbl"), alCat(pfx, "alien_abi_version")},
			[]any{alSym("movz"), 0, 1, 0},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), alCat(pfx, "alien_lib_init")},
			[]any{alSym("b"), "rt_lib_init"},
			[]any{alSym("lbl"), alCat(pfx, "alien_lib_thread_detach")},
			[]any{alSym("b"), "rt_lib_thread_detach"},
			[]any{alSym("lbl"), alCat(pfx, "alien_lib_shutdown")},
			[]any{alSym("b"), "rt_lib_shutdown"},
			[]any{alSym("lbl"), alCat(pfx, "alien_last_error")},
			[]any{alSym("b"), "rt_lib_last_error"},
		},
		xaAppendFast(
			func() any {
				if alTruthy(ebP) {
					return []any{
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_registry_init")},
						[]any{alSym("b"), "rt_lib_ext_bytes_registry_init"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_bind_registry")},
						[]any{alSym("b"), "rt_lib_ext_bytes_bind_registry"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_disable_host_reg")},
						[]any{alSym("b"), "rt_lib_ext_bytes_disable_host_reg"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_set_va_cap")},
						[]any{alSym("b"), "rt_lib_ext_bytes_set_va_cap"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_va_reserve")},
						[]any{alSym("b"), "rt_lib_ext_bytes_va_reserve"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_va_release")},
						[]any{alSym("b"), "rt_lib_ext_bytes_va_release"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_va_quarantine_raw")},
						[]any{alSym("b"), "rt_lib_ext_bytes_va_quarantine_raw"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_register")},
						[]any{alSym("b"), "rt_lib_ext_bytes_register"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_pin")},
						[]any{alSym("b"), "rt_lib_ext_bytes_pin"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_unpin")},
						[]any{alSym("b"), "rt_lib_ext_bytes_unpin"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_revoke")},
						[]any{alSym("b"), "rt_lib_ext_bytes_revoke"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_force_revoke_tag")},
						[]any{alSym("b"), "rt_lib_ext_bytes_force_revoke_tag"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_force_revoke_thread")},
						[]any{alSym("b"), "rt_lib_ext_bytes_force_revoke_thread"},
					}
				} else {
					return nil
				}
			}(),
			reverse(a1),
		),
	)
}

// Compatibility wrapper emitting all 18 AArch64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
func xaBeA64EmitLibLifecycleWrappers(libPfx any) any {
	return xaBeA64EmitLibLifecycleWrappersOpt(libPfx, true)
}

// Emit the C-ABI `rt_thr_pthread_start(desc)` start routine for Linux --lib/.o runtime threads created with
// pthread_create: desc is the {entry, arg, tc, 0} block from rt_pal_spawn_thread. Saves x19..x30 and d8..d15, installs
// x28 = tc (TPIDR_EL0 stays glibc's thread pointer), loads hp/hl, defaults the stack guard, scrubs the root registers,
// runs entry(arg) with x29 = 0, restores, and returns NULL so the thread exits through glibc and stays joinable.
func xaBeA64EmitPthreadStartTramp() any {
	gprs := xaAppendFast([]any{alCons(29, 0), alCons(30, 8)}, xaBeA64TrampRegPairs(19, 28, 16, nil))
	fprs := xaBeA64TrampRegPairs(8, 15, 96, nil)
	a0 := []any{[]any{alSym("lbl"), "rt_thr_pthread_start"}}
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaBeA64EmitAddOffOnto(31, 31, -176, 17, __th_1)
		__th_3 := xaBeA64TrampSaveRegs(alSym("x"), gprs, __th_2)
		__th_4 := xaBeA64TrampSaveRegs(alSym("d"), fprs, __th_3)
		__th_5 := alCons([]any{alSym("str-x"), 0, 31, 160}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-x"), 28, 0, 16}, __th_5)
		__th_7 := alCons([]any{alSym("str-x"), 28, 28, 0}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-x"), 27, 28, 16}, __th_7)
		__th_9 := alCons([]any{alSym("ldr-x"), 26, 28, 24}, __th_8)
		__th_10 := alCons([]any{alSym("ldr-x"), 16, 28, 504}, __th_9)
		__th_11 := alCons([]any{alSym("cmp-i"), 16, 0}, __th_10)
		__th_12 := alCons([]any{alSym("bcond"), "ne", ".La_thr_start_sg_ok"}, __th_11)
		__th_13 := alCons([]any{alSym("sub-i12"), 16, 31, 64}, __th_12)
		__th_14 := alCons([]any{alSym("str-x"), 16, 28, 504}, __th_13)
		__th_15 := alCons([]any{alSym("lbl"), ".La_thr_start_sg_ok"}, __th_14)
		__th_16 := alCons([]any{alSym("ldr-x"), 9, 0, 0}, __th_15)
		__th_17 := alCons([]any{alSym("ldr-x"), 0, 0, 8}, __th_16)
		__th_18 := alCons([]any{alSym("movz"), 29, 0, 0}, __th_17)
		__th_19 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_18)
		__th_20 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_19)
		__th_21 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_20)
		__th_22 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_21)
		__th_23 := alCons([]any{alSym("blr"), 9}, __th_22)
		__th_24 := xaBeA64TrampLoadRegs(alSym("d"), fprs, __th_23)
		__th_25 := xaBeA64TrampLoadRegs(alSym("x"), gprs, __th_24)
		__th_26 := xaBeA64EmitAddOffOnto(31, 31, 176, 17, __th_25)
		__th_27 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_26)
		return alCons([]any{alSym("ret")}, __th_27)
	}()
	return reverse(a1)
}

// Emit the Darwin standalone C-ABI `_main(argc, argv)` entrypoint using public libSystem APIs (zero `svc`, x18 preserved).
func xaBeA64EmitDarwinMainSized(entryFnLbl any, tgtDesc any, nurseryBytes any) any {
	_chk := func() any { if ((!(tgtDesc == nil)) && alTruthy(xaTgtDarwinP(tgtDesc))) { return true }; return func() any { panic("xa-be-a64-emit-darwin-main requires aarch64-apple-darwin target") }() }()
	savedRegs := xaAppendFast([]any{alCons(29, 32), alCons(30, 40)}, xaBeA64TrampRegPairs(19, 28, 48, nil))
	frameSz := 128
	failLbl := ".Ldarwin_main_fail"
	doneLbl := ".Ldarwin_main_done"
	a0 := []any{[]any{alSym("lbl"), "main"}}
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaBeA64EmitAddOffOnto(31, 31, alWrap((0 - frameSz)), 17, __th_1)
		__th_3 := xaBeA64TrampSaveRegs(alSym("x"), savedRegs, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 19, 0}, __th_3)
		return alCons([]any{alSym("mov-rr"), 20, 1}, __th_4)
	}()
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("bl"), "rt_pal_futex_table_init"}, __th_1)
		__th_3 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_2)
		return alCons([]any{alSym("bcond"), "lt", failLbl}, __th_3)
	}()
	a3 := func() any {
		__th_1 := a2
		__th_2 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_1)
		__th_3 := xaBeA64EmitImm64Onto(1, 131072, __th_2)
		__th_4 := alCons([]any{alSym("movz"), 2, 3, 0}, __th_3)
		__th_5 := alCons([]any{alSym("movz"), 3, 4098, 0}, __th_4)
		__th_6 := alCons([]any{alSym("movn"), 4, 0, 0}, __th_5)
		__th_7 := alCons([]any{alSym("movz"), 5, 0, 0}, __th_6)
		__th_8 := alCons([]any{alSym("bl"), "mmap"}, __th_7)
		__th_9 := alCons([]any{alSym("cmn-i"), 0, 1}, __th_8)
		__th_10 := alCons([]any{alSym("bcond"), "eq", failLbl}, __th_9)
		__th_11 := alCons([]any{alSym("mov-rr"), 28, 0}, __th_10)
		return alCons([]any{alSym("str-x"), 28, 28, 0}, __th_11)
	}()
	a4 := func() any {
		__th_1 := a3
		__th_2 := alCons([]any{alSym("bl"), "pthread_self"}, __th_1)
		__th_3 := alCons([]any{alSym("mov-rr"), 21, 0}, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 0, 21}, __th_3)
		__th_5 := alCons([]any{alSym("bl"), "pthread_get_stackaddr_np"}, __th_4)
		__th_6 := alCons([]any{alSym("mov-rr"), 22, 0}, __th_5)
		__th_7 := alCons([]any{alSym("mov-rr"), 0, 21}, __th_6)
		__th_8 := alCons([]any{alSym("bl"), "pthread_get_stacksize_np"}, __th_7)
		__th_9 := alCons([]any{alSym("sub-r"), 22, 22, 0}, __th_8)
		__th_10 := xaBeA64EmitAddOffOnto(22, 22, 65536, 17, __th_9)
		return xaBeA64EmitStoreOffOnto(alSym("x"), 22, 28, 504, 17, __th_10)
	}()
	a5 := func() any {
		__th_1 := a4
		__th_2 := alCons([]any{alSym("mov-rr"), 0, 19}, __th_1)
		__th_3 := alCons([]any{alSym("mov-rr"), 1, 20}, __th_2)
		__th_4 := xaBeA64EmitImm64Onto(2, nurseryBytes, __th_3)
		__th_5 := alCons([]any{alSym("bl"), "rt_init_main_tc"}, __th_4)
		__th_6 := xaBeA64EmitLoadOffOnto(alSym("x"), 27, 28, 70016, 17, __th_5)
		__th_7 := xaBeA64EmitLoadOffOnto(alSym("x"), 26, 28, 70024, 17, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_7)
		__th_9 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_8)
		__th_10 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_9)
		__th_11 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_10)
		__th_12 := xaBeA64EmitAddOffOnto(29, 31, 16, 17, __th_11)
		__th_13 := alCons([]any{alSym("str-x"), 31, 29, 0}, __th_12)
		__th_14 := alCons([]any{alSym("stur-x"), 31, 29, -8}, __th_13)
		__th_15 := alCons([]any{alSym("bl"), "rt_sigaction_ign_pipe"}, __th_14)
		__th_16 := alCons([]any{alSym("bl"), "xa_init_program"}, __th_15)
		return alCons([]any{alSym("bl"), "rt_freeze_const_globals"}, __th_16)
	}()
	a5b := func() any { if (stringp(entryFnLbl) && (alLen(entryFnLbl) > 0)) { return alCons([]any{alSym("bl"), entryFnLbl}, a5) }; return alCons([]any{alSym("movz"), 0, 0, 0}, a5) }()
	a5c := func() any {
		__th_1 := a5b
		__th_2 := alCons([]any{alSym("tst-bm"), 0, 0, 2}, __th_1)
		__th_3 := alCons([]any{alSym("sbfm"), 16, 0, 3, 63}, __th_2)
		__th_4 := alCons([]any{alSym("movz"), 17, 0, 0}, __th_3)
		__th_5 := alCons([]any{alSym("csel"), 0, 16, 17, "eq"}, __th_4)
		return alCons([]any{alSym("b"), doneLbl}, __th_5)
	}()
	a6 := func() any {
		__th_1 := a5c
		__th_2 := alCons([]any{alSym("lbl"), failLbl}, __th_1)
		__th_3 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_2)
		__th_4 := alCons([]any{alSym("lbl"), doneLbl}, __th_3)
		__th_5 := xaBeA64TrampLoadRegs(alSym("x"), savedRegs, __th_4)
		__th_6 := xaBeA64EmitAddOffOnto(31, 31, frameSz, 17, __th_5)
		return alCons([]any{alSym("ret")}, __th_6)
	}()
	return reverse(a6)
}

// Preserve the default nursery size for callers that emit a Darwin entrypoint directly.
func xaBeA64EmitDarwinMain(entryFnLbl any, tgtDesc any) any {
	return xaBeA64EmitDarwinMainSized(entryFnLbl, tgtDesc, 4194304)
}

// Emit C-ABI main(argc, argv) wrapper for aarch64-linux --out-obj standalone (non---lib) executables.
func xaBeA64EmitLinuxCMain(entryFnLbl any, nurseryBytes any) any {
	savedRegs := xaAppendFast([]any{alCons(29, 32), alCons(30, 40)}, xaBeA64TrampRegPairs(19, 28, 48, nil))
	frameSz := 128
	failLbl := ".La64_cmain_fail"
	doneLbl := ".La64_cmain_done"
	a0 := []any{[]any{alSym("lbl"), "main"}}
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaBeA64EmitAddOffOnto(31, 31, alWrap((0 - frameSz)), 17, __th_1)
		__th_3 := xaBeA64TrampSaveRegs(alSym("x"), savedRegs, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 19, 0}, __th_3)
		__th_5 := alCons([]any{alSym("mov-rr"), 20, 1}, __th_4)
		__th_6 := alCons([]any{alSym("mov-rr"), 0, 2}, __th_5)
		__th_7 := alCons([]any{alSym("bl"), "a64_detect_cpu_features"}, __th_6)
		__th_8 := xaBeA64EmitImm64Onto(0, 131072, __th_7)
		__th_9 := alCons([]any{alSym("bl"), "rt_pal_mmap_anon_raw"}, __th_8)
		__th_10 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_9)
		__th_11 := alCons([]any{alSym("bcond"), "le", failLbl}, __th_10)
		__th_12 := alCons([]any{alSym("mov-rr"), 28, 0}, __th_11)
		__th_13 := alCons([]any{alSym("str-x"), 28, 28, 0}, __th_12)
		__th_14 := alCons([]any{alSym("bl"), "rt_pal_stack_limit_raw"}, __th_13)
		__th_15 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 28, 504, 17, __th_14)
		__th_16 := alCons([]any{alSym("mov-rr"), 0, 19}, __th_15)
		__th_17 := alCons([]any{alSym("mov-rr"), 1, 20}, __th_16)
		__th_18 := xaBeA64EmitImm64Onto(2, nurseryBytes, __th_17)
		__th_19 := alCons([]any{alSym("bl"), "rt_init_main_tc"}, __th_18)
		__th_20 := xaBeA64EmitLoadOffOnto(alSym("x"), 27, 28, 70016, 17, __th_19)
		__th_21 := xaBeA64EmitLoadOffOnto(alSym("x"), 26, 28, 70024, 17, __th_20)
		__th_22 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_21)
		__th_23 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_22)
		__th_24 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_23)
		__th_25 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_24)
		__th_26 := xaBeA64EmitAddOffOnto(29, 31, 16, 17, __th_25)
		__th_27 := alCons([]any{alSym("str-x"), 31, 29, 0}, __th_26)
		__th_28 := alCons([]any{alSym("stur-x"), 31, 29, -8}, __th_27)
		__th_29 := alCons([]any{alSym("bl"), "xa_init_program"}, __th_28)
		return alCons([]any{alSym("bl"), "rt_freeze_const_globals"}, __th_29)
	}()
	a2 := func() any { if (stringp(entryFnLbl) && (alLen(entryFnLbl) > 0)) { return alCons([]any{alSym("bl"), entryFnLbl}, a1) }; return alCons([]any{alSym("movz"), 0, 0, 0}, a1) }()
	a3 := func() any {
		__th_1 := a2
		__th_2 := alCons([]any{alSym("tst-bm"), 0, 0, 2}, __th_1)
		__th_3 := alCons([]any{alSym("sbfm"), 16, 0, 3, 63}, __th_2)
		__th_4 := alCons([]any{alSym("movz"), 17, 0, 0}, __th_3)
		__th_5 := alCons([]any{alSym("csel"), 0, 16, 17, "eq"}, __th_4)
		__th_6 := alCons([]any{alSym("b"), doneLbl}, __th_5)
		__th_7 := alCons([]any{alSym("lbl"), failLbl}, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_7)
		__th_9 := alCons([]any{alSym("lbl"), doneLbl}, __th_8)
		__th_10 := xaBeA64TrampLoadRegs(alSym("x"), savedRegs, __th_9)
		__th_11 := xaBeA64EmitAddOffOnto(31, 31, frameSz, 17, __th_10)
		return alCons([]any{alSym("ret")}, __th_11)
	}()
	return reverse(a3)
}

// Compile AIR-L functions on 8 `pmap-vec` workers when `nfuncs >= 32` (quote labels pre-registered), else sequentially.
func xaBeA64CompileModPar(funcs any, fnLblMap any, dataMap any, cmod0 any, fastRaP any, checkP any) any {
	nfuncs := xaListLen(funcs)
	cmod := func() any { if (nfuncs < 32) { return cmod0 }; return xaCmodPreregQuoteDm(dataMap, cmod0) }()
	if (nfuncs < 32) {
		return xaBeA64CompileModLoopOpts(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, nil)
	} else {
		nworkers := 8
		q := alDiv(nfuncs, nworkers)
		r := alMod(nfuncs, nworkers)
		id0 := xaCmodXcmid(cmod)
		idStep := 10000000
		tasks := xaBeA64ParSplitTasks(
			funcs,
			0,
			nworkers,
			q,
			r,
			id0,
			idStep,
			cmod,
			fnLblMap,
			dataMap,
			fastRaP,
			checkP,
			nil,
		)
		resVec := pmapVec(xaBeA64ParCompileChunk, tasks)
		newId := (id0 + ((nworkers + 1) * idStep))
		return xaBeA64ParMergeRes(
			resVec,
			0,
			nworkers,
			cmod,
			newId,
			nil,
			xaCmodXcmsyms(cmod),
			xaCmodXcmsymord(cmod),
			xaCmodXcmstrs(cmod),
			xaCmodXcmstrord(cmod),
			xaCmodXcmbigs(cmod),
			xaCmodXcmbigord(cmod),
			xaCmodXcmquos(cmod),
			xaCmodXcmdata(cmod),
		)
	}
}

// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk using optional module `sv-m`.
func xaBeA64CompileFnsPackedLoopSv(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, sst any, svM any) any {
	return xaBeA64CompileFnsPackedLoopNhr(
		funcs,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		sst,
		svM,
		nil,
	)
}

// `xa-be-a64-compile-fns-packed-loop-sv` threading no-heap-regs facts `nhr` (see `xa-be-a64-nhr-resolve`).
func xaBeA64CompileFnsPackedLoopNhr(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, sst any, svM any, nhr any) any {
	if (funcs == nil) {
		return xaAirOk([]any{xaBeA64StreamFinishChunk(sst), cmod})
	} else {
		res := xaBeA64CompileFnWithTgtSvNhr(
			alHead(funcs),
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			target,
			svM,
			nhr,
		)
		if alTruthy(xaAirErrP(res)) {
			return res
		} else {
			payload := alTail(res)
			cmod1 := nth(1, payload)
			fnIr := xaBeA64QsGuardFnIr(nth(0, payload), cmod1, cmod)
			sst1 := xaBeA64StreamAddFnIr(fnIr, 0, sst)
			return xaBeA64CompileFnsPackedLoopNhr(
				alTail(funcs),
				fnLblMap,
				dataMap,
				cmod1,
				fastRaP,
				checkP,
				target,
				sst1,
				svM,
				nhr,
			)
		}
	}
}

// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk to bound peak memory.
func xaBeA64CompileFnsPackedLoop(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, sst any) any {
	return xaBeA64CompileFnsPackedLoopSv(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, target, sst, nil)
}

// Worker entry point compiling and stream-assembling a chunk of functions into a packed code chunk.
func xaBeA64ParCompilePackedChunk(task any) any {
	baseId := nth(0, task)
	chunkFuncs := nth(1, task)
	cmod := nth(2, task)
	fnLblMap := nth(3, task)
	dataMap := nth(4, task)
	fastRaP := nth(5, task)
	checkP := nth(6, task)
	svM := func() any { if (xaListLen(task) > 7) { return nth(7, task) }; return nil }()
	nhr := func() any { if (xaListLen(task) > 8) { return nth(8, task) }; return nil }()
	m0 := xaBeA64CmodChunkInit(cmod, baseId)
	return xaBeA64CompileFnsPackedLoopNhr(
		chunkFuncs,
		fnLblMap,
		dataMap,
		m0,
		fastRaP,
		checkP,
		xaAirRaTargetA64(),
		xaBeA64StreamNew(0, nil),
		svM,
		nhr,
	)
}

// Merge parallel-assembled packed code chunks and intern tables in deterministic worker order.
func xaBeA64ParMergePackedRes(resVec any, idx any, nchunks any, cmod any, newId any, chunksRev any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any) any {
	if (idx >= nchunks) {
		return xaAirOk(
			[]any{
				reverse(chunksRev),
				xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data),
			},
		)
	} else {
		cr := alAt(resVec, idx)
		if alTruthy(xaAirErrP(cr)) {
			return cr
		} else {
			pl := alTail(cr)
			ch := nth(0, pl)
			cm := nth(1, pl)
			csymord := xaCmodXcmsymord(cm)
			cstrord := xaCmodXcmstrord(cm)
			cbigord := xaCmodXcmbigord(cm)
			cquos := xaCmodXcmquos(cm)
			cdata := xaCmodXcmdata(cm)
			return xaBeA64ParMergePackedRes(
				resVec,
				alWrap((idx + 1)),
				nchunks,
				xaDwsMergeDbgCm(cmod, cm),
				newId,
				alCons(ch, chunksRev),
				xaBeA64ParMergeIntern(csymord, syms),
				xaAppendFast(csymord, symord),
				xaBeA64ParMergeIntern(cstrord, strs),
				xaAppendFast(cstrord, strord),
				xaBeA64ParMergeIntern(cbigord, bigs),
				xaAppendFast(cbigord, bigord),
				xaAppendFast(cquos, quos),
				xaAppendFast(cdata, data),
			)
		}
	}
}

// Compile and stream-assemble a module into packed code chunks using 8 parallel workers for `nfuncs >= 32`.
func xaBeA64CompileModPackedPar(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any) any {
	return xaBeA64CompileModPackedParNhr(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, nil)
}

// `xa-be-a64-compile-mod-packed-par` with no-heap-regs facts `nhr` (nil for runtime modules, a module map for user code).
func xaBeA64CompileModPackedParNhr(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, nhr any) any {
	nfuncs := xaListLen(funcs)
	svM := xaBeA64ComputeSvLbls(funcs, fnLblMap)
	if ((nfuncs < 32) || (!(xaCmodSandboxP(cmod) == nil))) {
		r := xaBeA64CompileFnsPackedLoopNhr(
			funcs,
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			xaAirRaTargetA64(),
			xaBeA64StreamNew(0, nil),
			svM,
			nhr,
		)
		if alTruthy(xaAirErrP(r)) {
			return r
		} else {
			return xaAirOk([]any{[]any{nth(0, alTail(r))}, nth(1, alTail(r))})
		}
	} else {
		nworkers := 8
		q := alDiv(nfuncs, nworkers)
		r := alMod(nfuncs, nworkers)
		id0 := xaCmodXcmid(cmod)
		idStep := 10000000
		tasks := xaBeA64ParTasksAddNhr(
			xaBeA64ParSplitTasksSv(
				funcs,
				0,
				nworkers,
				q,
				r,
				id0,
				idStep,
				cmod,
				fnLblMap,
				dataMap,
				fastRaP,
				checkP,
				svM,
				nil,
			),
			0,
			nworkers,
			nhr,
		)
		resVec := pmapVec(xaBeA64ParCompilePackedChunk, tasks)
		newId := (id0 + ((nworkers + 1) * idStep))
		return xaBeA64ParMergePackedRes(
			resVec,
			0,
			nworkers,
			cmod,
			newId,
			nil,
			xaCmodXcmsyms(cmod),
			xaCmodXcmsymord(cmod),
			xaCmodXcmstrs(cmod),
			xaCmodXcmstrord(cmod),
			xaCmodXcmbigs(cmod),
			xaCmodXcmbigord(cmod),
			xaCmodXcmquos(cmod),
			xaCmodXcmdata(cmod),
		)
	}
}

// Analyze only the raw forms that can affect the single-value return summary. The lowered worker audit
// below makes this prediction safe even if a future Alien-S construct is not recognized here.
// local
func xaBeA64RtSvBody(xs any, next any, deps any, fnLblMap any) any {
	if (xs == nil) {
		if (next == nil) {
			return alCons(true, deps)
		} else {
			return xaBeA64RtSvBody(alHead(next), alTail(next), deps, fnLblMap)
		}
	} else if (!pairp(alHead(xs))) {
		return xaBeA64RtSvBody(alTail(xs), next, deps, fnLblMap)
	} else {
		f := alHead(xs)
		op := alHead(f)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("ret"):
			if pairp(alTail(alTail(f))) {
				return nil
			} else {
				return xaBeA64RtSvBody(alTail(xs), next, deps, fnLblMap)
			}
		case alSym("tailcall-clo"):
			return nil
		case alSym("tailcall"):
			nm := xaAirRtLblStr(alHead(alTail(f)))
			if alTruthy(xaAirRtNogcExtP(nm)) {
				if alTruthy(xaBeA64PeepRtSvP(nm)) {
					return xaBeA64RtSvBody(alTail(xs), next, deps, fnLblMap)
				} else {
					return nil
				}
			} else {
				return xaBeA64RtSvBody(alTail(xs), next, alCons(xaBeA64FnLbl(nm, fnLblMap), deps), fnLblMap)
			}
		case alSym("impl"):
			return xaBeA64RtSvBody(xaAirRtPickImpl(alTail(f), "aarch64"), alCons(alTail(xs), next), deps, fnLblMap)
		default:
			return xaBeA64RtSvBody(f, alCons(alTail(xs), next), deps, fnLblMap)
		}
	}
}

// Seed the shared return map and tail dependencies with the original (not lowered) runtime form order.
// local
func xaBeA64RtSvInit(rforms any, fnLblMap any, svM any, deps any) any {
	if (rforms == nil) {
		return xaBeA64SvFixpoint(deps, svM)
	} else {
		hdr := xaAirRtParseRoutineHdr(alHead(rforms))
		nm := xaBeA64FnLbl(alHead(hdr), fnLblMap)
		r := xaBeA64RtSvBody(nth(4, hdr), nil, nil, fnLblMap)
		if (r == nil) {
			return xaBeA64RtSvInit(alTail(rforms), fnLblMap, svM, deps)
		} else {
			return xaBeA64RtSvInit(
				alTail(rforms),
				fnLblMap,
				alPut(svM, nm, true),
				func() any { if (alTail(r) == nil) { return deps }; return alCons(alCons(nm, alTail(r)), deps) }(),
			)
		}
	}
}

// Confirm global predictions against each lowered AIR-L function and the same tail dependency relation.
// local
func xaBeA64RtSvMatchesP(fns any, fnLblMap any, svM any) any {
	if (fns == nil) {
		return true
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nm := xaBeA64FnLbl(xaAirFnName(fn), fnLblMap)
		r := xaBeA64SvScanBlks(blks, 0, xaAirVNblks(blks), fnLblMap, nil)
		ok := alAnd(alHead(r), func() any { return xaBeA64SvDepsOkP(alTail(r), svM) })
		return alAnd(
			alEqual((!(ok == nil)), alHas(svM, nm)),
			func() any {
				return xaBeA64RtSvMatchesP(alTail(fns), fnLblMap, svM)
			},
		)
	}
}

// Build round-robin balanced AArch64 runtime worker tasks from bucket map `bmap`.
// local
func xaBeA64RrRtTasks(bmap any, k any, nworkers any, id0 any, idStep any, cmod any, fnLblMap any, dataMap any, fastP any, shared any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaBeA64RrRtTasks(
			bmap,
			alWrap((k + 1)),
			nworkers,
			id0,
			idStep,
			cmod,
			fnLblMap,
			dataMap,
			fastP,
			shared,
			alCons([]any{
				(id0 + ((k + 1) * idStep)),
				reverse(xaSbGetVal(k, bmap)),
				cmod,
				fnLblMap,
				dataMap,
				fastP,
				nil,
				shared,
			}, acc),
		)
	}
}

// Lower and assemble one trusted runtime slice on the same worker, keeping AIR-L off the handoff path.
// local
func xaBeA64FullRtChunk(task any) any {
	rtLbls := nth(3, task)
	shared := nth(7, task)
	fns := xaAirRtLowerRoutines(nth(1, task), "aarch64", alHead(shared))
	svM := alTail(shared)
	cm := xaBeA64CmodChunkInit(nth(2, task), alHead(task))
	if alTruthy(xaBeA64RtSvMatchesP(fns, rtLbls, svM)) {
		return xaBeA64CompileFnsPackedLoopSv(
			fns,
			rtLbls,
			nth(4, task),
			cm,
			nth(5, task),
			nil,
			xaAirRaTargetA64(),
			xaBeA64StreamNew(0, nil),
			svM,
		)
	} else {
		return nil
	}
}

// A prediction mismatch discards every packed worker result before linking.
// local
func xaBeA64FullRtLoweredP(chunks any, i any, n any) any {
	return alOr(
		(i >= n),
		func() any {
			return alAnd(
				(!(alAt(chunks, i) == nil)),
				func() any {
					return xaBeA64FullRtLoweredP(chunks, alWrap((i + 1)), n)
				},
			)
		},
	)
}

// Partition runtime forms round-robin across workers, exchanging packed code instead of lowered AIR-L.
func xaBeA64CompileFullRtPacked(rforms any, sigs any, fnLblMap any, dataMap any, cmod any) any {
	n := xaListLen(rforms)
	nworkers := func() any { if (n >= 120) { return 8 }; return 4 }()
	id0 := xaCmodXcmid(cmod)
	idStep := 10000000
	svM := xaBeA64RtSvInit(rforms, fnLblMap, map[any]any{}, nil)
	if ((n < 48) || (!(xaCmodSandboxP(cmod) == nil))) {
		return xaBeA64CompileModPackedPar(
			xaAirRtLowerRoutines(rforms, "aarch64", sigs),
			fnLblMap,
			dataMap,
			cmod,
			nil,
			nil,
		)
	} else {
		bmap := xaAirRrDealLoop(rforms, 0, nworkers, map[any]any{})
		tasks := xaBeA64RrRtTasks(
			bmap,
			0,
			nworkers,
			id0,
			idStep,
			cmod,
			fnLblMap,
			dataMap,
			nil,
			alCons(sigs, svM),
			nil,
		)
		resVec := pmapVec(xaBeA64FullRtChunk, tasks)
		newId := alWrap((id0 + alWrap((alWrap((nworkers + 1)) * idStep))))
		if alTruthy(xaBeA64FullRtLoweredP(resVec, 0, nworkers)) {
			return xaBeA64ParMergePackedRes(
				resVec,
				0,
				nworkers,
				cmod,
				newId,
				nil,
				xaCmodXcmsyms(cmod),
				xaCmodXcmsymord(cmod),
				xaCmodXcmstrs(cmod),
				xaCmodXcmstrord(cmod),
				xaCmodXcmbigs(cmod),
				xaCmodXcmbigord(cmod),
				xaCmodXcmquos(cmod),
				xaCmodXcmdata(cmod),
			)
		} else {
			return xaBeA64CompileModPackedPar(
				xaAirRtLowerRoutines(rforms, "aarch64", sigs),
				fnLblMap,
				dataMap,
				cmod,
				nil,
				nil,
			)
		}
	}
}

// Return true for known single-value Alien builtins guaranteed to return 1 value with `[x28+224] == 0`.
func xaBeA64AstSvBuiltinP(bn any) any {
	return (stringp(bn) &&
		(alLen(bn) >= 1) &&
		(alEqual(bn, "+") ||
			alEqual(bn, "-") ||
			alEqual(bn, "*") ||
			alEqual(bn, "/") ||
			alEqual(bn, "mod") ||
			alEqual(bn, "fx+") ||
			alEqual(bn, "fx-") ||
			alEqual(bn, "fx*") ||
			alEqual(bn, "fx/") ||
			alEqual(bn, "fxmod") ||
			alEqual(bn, "fxand") ||
			alEqual(bn, "fxor") ||
			alEqual(bn, "fxxor") ||
			alEqual(bn, "fxshl") ||
			alEqual(bn, "fxshr") ||
			alEqual(bn, "fx=") ||
			alEqual(bn, "fx<") ||
			alEqual(bn, "fx<=") ||
			alEqual(bn, "fx>") ||
			alEqual(bn, "fx>=") ||
			alEqual(bn, "=") ||
			alEqual(bn, "<") ||
			alEqual(bn, "<=") ||
			alEqual(bn, ">") ||
			alEqual(bn, ">=") ||
			alEqual(bn, "eq") ||
			alEqual(bn, "equal") ||
			alEqual(bn, "null") ||
			alEqual(bn, "not") ||
			alEqual(bn, "pairp") ||
			alEqual(bn, "symbolp") ||
			alEqual(bn, "stringp") ||
			alEqual(bn, "numberp") ||
			alEqual(bn, "f64p") ||
			alEqual(bn, "vecp") ||
			alEqual(bn, "mapp") ||
			alEqual(bn, "car") ||
			alEqual(bn, "cdr") ||
			alEqual(bn, "cadr") ||
			alEqual(bn, "cddr") ||
			alEqual(bn, "caar") ||
			alEqual(bn, "cdar") ||
			alEqual(bn, "cons") ||
			alEqual(bn, "list") ||
			alEqual(bn, "vec") ||
			alEqual(bn, "len") ||
			alEqual(bn, "length") ||
			alEqual(bn, "at") ||
			alEqual(bn, "put") ||
			alEqual(bn, "get") ||
			alEqual(bn, "get-or") ||
			alEqual(bn, "has") ||
			alEqual(bn, "del") ||
			alEqual(bn, "cat") ||
			alEqual(bn, "sub") ||
			alEqual(bn, "byte") ||
			alEqual(bn, "char-code") ||
			alEqual(bn, "char-code-at") ||
			alEqual(bn, "substring") ||
			alEqual(bn, "reverse") ||
			alEqual(bn, "string-append") ||
			alEqual(bn, "string-downcase") ||
			alEqual(bn, "bytes-concat") ||
			alEqual(bn, "bytes-skip-ws") ||
			alEqual(bn, "bytes-scan-atom") ||
			alEqual(bn, "bytes-find-byte") ||
			alEqual(bn, "bytes-find-html-special") ||
			alEqual(bn, "str-range-to-sym") ||
			alEqual(bn, "str-range-to-str") ||
			alEqual(bn, "slice") ||
			alEqual(bn, "vec-ref") ||
			alEqual(bn, "vec-len") ||
			alEqual(bn, "map") ||
			alEqual(bn, "make-map") ||
			alEqual(bn, "map-get") ||
			alEqual(bn, "map-put") ||
			alEqual(bn, "map-get-or") ||
			alEqual(bn, "map-has") ||
			alEqual(bn, "map-del") ||
			alEqual(bn, "map-keys") ||
			alEqual(bn, "map-len") ||
			alEqual(bn, "int") ||
			alEqual(bn, "str") ||
			alEqual(bn, "sym") ||
			alEqual(bn, "format-sexp") ||
			alEqual(bn, "string-to-symbol") ||
			alEqual(bn, "symbol-to-string") ||
			alEqual(bn, "string-to-number") ||
			alEqual(bn, "number-to-string") ||
			alEqual(bn, "error") ||
			alEqual(bn, "string-ref") ||
			alEqual(bn, "append") ||
			alEqual(bn, "assoc") ||
			alEqual(bn, "nth") ||
			alEqual(bn, "elt") ||
			alEqual(bn, "member")))
}

// Push tail expression of every `cond` clause onto the AST single-value scan stack.
func xaBeA64AstSvPushCond(cls any, env any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaAirProperListP(cl))) {
			tl := func() any { if pairp(alTail(cl)) { return alHead(reverse(alTail(cl))) }; return alHead(cl) }()
			return xaBeA64AstSvPushCond(alTail(cls), env, alCons(alCons(tl, env), stk))
		} else {
			return xaBeA64AstSvPushCond(alTail(cls), env, stk)
		}
	}
}

// Push tail expression of every `case` clause onto the AST single-value scan stack.
func xaBeA64AstSvPushCase(cls any, env any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaAirProperListP(cl)) && pairp(alTail(cl))) {
			return xaBeA64AstSvPushCase(alTail(cls), env, alCons(alCons(alHead(reverse(alTail(cl))), env), stk))
		} else {
			return xaBeA64AstSvPushCase(alTail(cls), env, stk)
		}
	}
}

// Push every expression in `es` onto the AST single-value scan stack (used for `or`, where any arm may return).
func xaBeA64AstSvPushAll(es any, env any, stk any) any {
	if (es == nil) {
		return stk
	} else {
		return xaBeA64AstSvPushAll(alTail(es), env, alCons(alCons(alHead(es), env), stk))
	}
}

// Iteratively scan tail AST expressions of one function to verify single-value return; returns `(cons ok-p dep-lbls)`.
func xaBeA64AstSvExprLoop(stk any, fnSigs any, fnLblMap any, deps any) any {
	if (stk == nil) {
		return alCons(true, deps)
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		env := alTail(it)
		if ((!pairp(e)) || (!alTruthy(xaAirProperListP(e)))) {
			return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
		} else if (!symbolp(alHead(e))) {
			return alCons(nil, nil)
		} else {
			hn0 := alStr(alHead(e))
			isAli := xaBiAliasP(hn0)
			hn := func() any { if alTruthy(isAli) { return xaBiName(hn0) }; return hn0 }()
			args := alTail(e)
			if (alEqual(hn, "quote") ||
				alEqual(hn, "lambda") ||
				alEqual(hn, "__xa_vec_lit") ||
				alEqual(hn, "__xa_while") ||
				alEqual(hn, "__xa_setq") ||
				alEqual(hn, "__xa_raw_f64_struct") ||
				alEqual(hn, "__xa_raw_f64_ref") ||
				alEqual(hn, "__xa_raw_i64_struct") ||
				alEqual(hn, "__xa_raw_i64_ref") ||
				alEqual(hn, "__xa_plain_vec_p") ||
				alEqual(hn, "__xa_raw_f64_struct_p") ||
				alEqual(hn, "__xa_raw_i64_struct_p")) {
				return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
			} else if alEqual(hn, "values") {
				if (xaListLen(args) == 1) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					return alCons(nil, nil)
				}
			} else if alEqual(hn, "__xa_uniq") {
				return xaBeA64AstSvExprLoop(
					func() any { if pairp(alTail(args)) { return alCons(alCons(nth(1, args), env), rem) }; return rem }(),
					fnSigs,
					fnLblMap,
					deps,
				)
			} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena") || alEqual(hn, "and")) {
				return xaBeA64AstSvExprLoop(
					func() any { if (args == nil) { return rem }; return alCons(alCons(alHead(reverse(args)), env), rem) }(),
					fnSigs,
					fnLblMap,
					deps,
				)
			} else if alEqual(hn, "or") {
				return xaBeA64AstSvExprLoop(xaBeA64AstSvPushAll(args, env, rem), fnSigs, fnLblMap, deps)
			} else if alEqual(hn, "if") {
				if (alTail(args) == nil) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					s1 := alCons(alCons(nth(1, args), env), rem)
					s2 := func() any { if pairp(alTail(alTail(args))) { return alCons(alCons(nth(2, args), env), s1) }; return s1 }()
					return xaBeA64AstSvExprLoop(s2, fnSigs, fnLblMap, deps)
				}
			} else if alEqual(hn, "cond") {
				return xaBeA64AstSvExprLoop(xaBeA64AstSvPushCond(args, env, rem), fnSigs, fnLblMap, deps)
			} else if alEqual(hn, "case") {
				if (args == nil) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					return xaBeA64AstSvExprLoop(xaBeA64AstSvPushCase(alTail(args), env, rem), fnSigs, fnLblMap, deps)
				}
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				if ((args == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return alCons(nil, nil)
				} else {
					nenv := xaAirLBindLetNames(alHead(args), env)
					bdy := alTail(args)
					return xaBeA64AstSvExprLoop(
						func() any { if (bdy == nil) { return rem }; return alCons(alCons(alHead(reverse(bdy)), nenv), rem) }(),
						fnSigs,
						fnLblMap,
						deps,
					)
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((args == nil) || (alTail(args) == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return alCons(nil, nil)
				} else {
					nenv := xaAirLBindSymNames(alHead(args), env)
					bdy := alTail(alTail(args))
					return xaBeA64AstSvExprLoop(
						func() any { if (bdy == nil) { return rem }; return alCons(alCons(alHead(reverse(bdy)), nenv), rem) }(),
						fnSigs,
						fnLblMap,
						deps,
					)
				}
			} else if alEqual(hn, "apply") {
				if (pairp(args) &&
					symbolp(alHead(args)) &&
					alTruthy(func() any {
						an0 := alStr(alHead(args))
						aAli := xaBiAliasP(an0)
						an := func() any { if alTruthy(aAli) { return xaBiName(an0) }; return an0 }()
						return alAnd(
							alOr(aAli, func() any { return (!(alTruthy(xaSbHasP(an0, env)))) }),
							func() any {
								return (alEqual(an, "+") ||
									alEqual(an, "*") ||
									alEqual(an, "list") ||
									alEqual(an, "vec") ||
									alEqual(an, "append") ||
									alEqual(an, "string-append"))
							},
						)
					}())) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					return alCons(nil, nil)
				}
			} else if (alEqual(hn, "catch-return") || alEqual(hn, "return-val") || alEqual(hn, "->>")) {
				return alCons(nil, nil)
			} else if alTruthy(isAli) {
				if alTruthy(xaBeA64AstSvBuiltinP(hn)) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					return alCons(nil, nil)
				}
			} else if alTruthy(xaSbHasP(hn, env)) {
				return alCons(nil, nil)
			} else if alTruthy(xaSbHasP(hn, fnSigs)) {
				return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, alCons(xaBeA64FnLbl(hn, fnLblMap), deps))
			} else if alTruthy(xaBeA64AstSvBuiltinP(hn)) {
				return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
			} else {
				return alCons(nil, nil)
			}
		}
	}
}

// Initial scan of parsed top-level AST defs for single-value return eligibility in the fused parallel pipeline.
func xaBeA64AstSvInit(defs any, fnSigs any, fnLblMap any, svM any, deps any) any {
	if (defs == nil) {
		return alCons(svM, deps)
	} else {
		d := alHead(defs)
		fname := nth(0, d)
		sig := xaSbGetVal(fname, fnSigs)
		body := nth(4, d)
		isMain := nth(5, d)
		if ((!alTruthy(isMain)) && (!(sig == nil)) && (!(nth(1, sig) > 1)) && pairp(body)) {
			flbl := xaBeA64FnLbl(fname, fnLblMap)
			env0 := xaAirLSeedParamNamesSet(nth(9, d), map[any]any{})
			sr := xaBeA64AstSvExprLoop([]any{alCons(alHead(reverse(body)), env0)}, fnSigs, fnLblMap, nil)
			if alTruthy(alHead(sr)) {
				return xaBeA64AstSvInit(
					alTail(defs),
					fnSigs,
					fnLblMap,
					alPut(svM, flbl, true),
					func() any { if (alTail(sr) == nil) { return deps }; return alCons(alCons(flbl, alTail(sr)), deps) }(),
				)
			} else {
				return xaBeA64AstSvInit(alTail(defs), fnSigs, fnLblMap, svM, deps)
			}
		} else {
			return xaBeA64AstSvInit(alTail(defs), fnSigs, fnLblMap, svM, deps)
		}
	}
}

// Compute the conservative set of top-level user function labels guaranteed to return with `[x28+224] == 0`
// for the fused parallel AArch64 pipeline (`>=64` defs).
func xaBeA64ComputeAstSvLbls(defs any, fnSigs any, fnLblMap any) any {
	ir := xaBeA64AstSvInit(defs, fnSigs, fnLblMap, map[any]any{}, nil)
	if (alTail(ir) == nil) {
		return alHead(ir)
	} else {
		return xaBeA64SvFixpoint(alTail(ir), alHead(ir))
	}
}

// Partition top-level AST definitions into parallel tasks with disjoint label-id and data-id ranges
// for the fused AST -> AIR-H -> AIR-L -> AArch64 packed pipeline (`prof` and `sv-m` ride along).
func xaBeA64SplitFusedChunksLoop(items any, k any, nworkers any, q any, r any, id0 any, cmodp any, fnSigs any, fnLblMap0 any, topFn any, prof any, svM any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		ck := (q + func() any { if (k < r) { return 1 }; return 0 }())
		pr := xaBeA64ParTakeDrop(items, ck, nil)
		task := []any{
			k,
			(id0 + ((k + 1) * 10000000)),
			((k + 1) * 1000000),
			alHead(pr),
			cmodp,
			fnSigs,
			fnLblMap0,
			topFn,
			prof,
			svM,
		}
		return xaBeA64SplitFusedChunksLoop(
			alTail(pr),
			(k + 1),
			nworkers,
			q,
			r,
			id0,
			cmodp,
			fnSigs,
			fnLblMap0,
			topFn,
			prof,
			svM,
			alCons(task, acc),
		)
	}
}

// Deduplicate string runtime references incrementally into `(seen . acc)` while streaming fused chunks.
func xaBeA64DedupRefsLoop(xs any, seen any, acc any) any {
	if (xs == nil) {
		return alCons(seen, acc)
	} else {
		x := alHead(xs)
		if (stringp(x) && (!(alHas(seen, x)))) {
			return xaBeA64DedupRefsLoop(alTail(xs), alPut(seen, x, true), alCons(x, acc))
		} else {
			return xaBeA64DedupRefsLoop(alTail(xs), seen, acc)
		}
	}
}

// Run per-function AIR-H opt, H2L lowering, AIR-L opt, optional `--profile` fid tagging, incremental ref/bclo/JIT
// scanning, AArch64 codegen (with module `sv-m`), and streaming assembly in one fused pass.
func xaBeA64ParFusedChunkLoop(hfuncs any, dataKinds any, funs any, topFn any, prof any, svM any, fnLblMap any, dataMap any, bcloTbl any, mod any, sst any, target any, jitP any, bcloSeen any, bcloAcc any, rtSeen any, rtAcc any) any {
	if (hfuncs == nil) {
		return []any{mod, sst, jitP, bcloSeen, bcloAcc, rtAcc}
	} else {
		afn1 := xaAirOptHFnDk(alHead(hfuncs), dataKinds)
		afn2 := xaAirH2lFnWithData(afn1, dataKinds)
		afn3 := xaAirOptLFn(afn2)
		afn4 := func() any { if (prof == nil) { return afn3 }; return xaAirAttachProfFidOne(afn3, funs, topFn) }()
		blks := xaAirFnBlocks(afn4)
		nb := xaAirVNblks(blks)
		fnRefs := func() any { if alTruthy(jitP) { return nil }; return xaAirRtShakeScanBlks(blks, 0, nb, nil) }()
		br := func() any { if alTruthy(jitP) { return alCons(bcloSeen, bcloAcc) }; return xaAirRtCollectBlksBclos(blks, 0, nb, bcloTbl, bcloSeen, bcloAcc) }()
		nbSeen := alHead(br)
		nbAcc := alTail(br)
		jit1 := alOr(
			jitP,
			func() any {
				return alOr(
					xaAirRtJitFnNameP(xaAirFnName(afn4)),
					func() any {
						return alOr(
							xaAirM4bAnyFullRuntimeRefP(fnRefs),
							func() any {
								return alAnd((!(alEq(nbAcc, bcloAcc))), func() any { return xaAirM4bAnyFullRuntimeRefP(nbAcc) })
							},
						)
					},
				)
			},
		)
		rr := func() any { if alTruthy(jit1) { return alCons(rtSeen, rtAcc) }; return xaBeA64DedupRefsLoop(fnRefs, rtSeen, rtAcc) }()
		res := xaBeA64CompileFnWithTgtSvNhr(
			afn4,
			fnLblMap,
			dataMap,
			mod,
			nil,
			nil,
			target,
			svM,
			alSym("local"),
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			newMod := nth(1, payload)
			fnIr := xaBeA64QsGuardFnIr(nth(0, payload), newMod, mod)
			nsst := xaBeA64StreamAddFnIr(fnIr, 0, sst)
			return xaBeA64ParFusedChunkLoop(
				alTail(hfuncs),
				dataKinds,
				funs,
				topFn,
				prof,
				svM,
				fnLblMap,
				dataMap,
				bcloTbl,
				xaBeA64CmodResetCode(newMod),
				nsst,
				target,
				jit1,
				nbSeen,
				nbAcc,
				alHead(rr),
				alTail(rr),
			)
		}
	}
}

// Worker entry point for large programs (>=64 defs): lowers AST defs through AIR to a packed AArch64 chunk
// and streams runtime shaker references, builtin closure refs, and JIT usage flags incrementally.
func xaBeA64ParFusedChunk(task any) any {
	k := nth(0, task)
	baseId := nth(1, task)
	baseDid := nth(2, task)
	chunkDefs := nth(3, task)
	cmodp := nth(4, task)
	fnSigs := nth(5, task)
	fnLblMap0 := nth(6, task)
	topFn := nth(7, task)
	prof := nth(8, task)
	svM := func() any { if (xaListLen(task) > 9) { return nth(9, task) }; return nil }()
	st0 := xaAirLMkSt(fnSigs, map[any]any{}, nil, baseDid)
	st0a := xaAirLStSetOpts(st0, true, nil, nil, topFn)
	lr := xaAirLLowerDefsLoop(chunkDefs, st0a, nil)
	if alTruthy(xaAirErrP(lr)) {
		panic(alTail(lr))
	} else {
		hfuncs := alHead(alTail(lr))
		chunkData := alTail(alTail(lr))
		dataMap := xaAirBuildDataMapLoop(chunkData, map[any]any{})
		dataKinds := xaAirH2lBuildDataKinds(chunkData, map[any]any{})
		objpfx := alCat("_c", alCat(alStr(k), "_"))
		fnLblMap := xaAirRegLiftedLamsPfxLoop(hfuncs, fnLblMap0, objpfx, 0)
		m0a := xaBeA64CmodChunkInit(cmodp, baseId)
		m0 := xaBeA64CmodSetData(
			m0a,
			xaAirEmitLamClosLoop(hfuncs, fnLblMap, topFn, fnLblMap0, xaCmodXcmdata(m0a)),
		)
		bcloTbl := xaAirRtBcloTable()
		target := xaAirRaTargetA64()
		res := xaBeA64ParFusedChunkLoop(
			hfuncs,
			dataKinds,
			xaCmodXcmfuns(m0),
			topFn,
			prof,
			svM,
			fnLblMap,
			dataMap,
			bcloTbl,
			m0,
			xaBeA64StreamNew(0, nil),
			target,
			nil,
			map[any]any{},
			nil,
			map[any]any{},
			nil,
		)
		mf := nth(0, res)
		csst := nth(1, res)
		jit0 := nth(2, res)
		bseen0 := nth(3, res)
		bacc0 := nth(4, res)
		rtRefs := nth(5, res)
		chunk := xaBeA64StreamFinishChunk(csst)
		b1 := func() any { if alTruthy(jit0) { return alCons(bseen0, bacc0) }; return xaAirRtScanSexpBclos(chunkData, bcloTbl, bseen0, bacc0) }()
		b2 := func() any { if alTruthy(jit0) { return b1 }; return xaAirRtScanSexpBclos(xaCmodXcmdata(mf), bcloTbl, alHead(b1), alTail(b1)) }()
		b3 := func() any { if alTruthy(jit0) { return b2 }; return xaAirRtScanSexpBclos(xaCmodXcmquos(mf), bcloTbl, alHead(b2), alTail(b2)) }()
		bcloRefs := func() any { if alTruthy(jit0) { return nil }; return reverse(alTail(b3)) }()
		usesJitP := alOr(jit0, func() any { return xaAirM4bAnyFullRuntimeRefP(bcloRefs) })
		uRefs := func() any { if alTruthy(usesJitP) { return nil }; return rtRefs }()
		return xaAirOk([]any{chunk, mf, uRefs, bcloRefs, usesJitP})
	}
}

// Merge results of fused parallel workers (packed chunks, cmod interns, runtime refs, bclo refs, JIT flag).
func xaBeA64ParMergeFusedRes(resVec any, idx any, nchunks any, cmod any, newId any, chunksRev any, urefsRev any, bcloRefs any, usesJitP any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any) any {
	if (idx >= nchunks) {
		return xaAirOk(
			[]any{
				reverse(chunksRev),
				xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data),
				reverse(urefsRev),
				bcloRefs,
				usesJitP,
			},
		)
	} else {
		cr := alAt(resVec, idx)
		if alTruthy(xaAirErrP(cr)) {
			return cr
		} else {
			pl := alTail(cr)
			ch := nth(0, pl)
			cm := nth(1, pl)
			curefs := nth(2, pl)
			cbclos := nth(3, pl)
			cjit := nth(4, pl)
			csymord := xaCmodXcmsymord(cm)
			cstrord := xaCmodXcmstrord(cm)
			cbigord := xaCmodXcmbigord(cm)
			cquos := xaCmodXcmquos(cm)
			cdata := xaCmodXcmdata(cm)
			return xaBeA64ParMergeFusedRes(
				resVec,
				alWrap((idx + 1)),
				nchunks,
				xaDwsMergeDbgCm(cmod, cm),
				newId,
				alCons(ch, chunksRev),
				xaRevPrepend(curefs, urefsRev),
				xaBeA64MergeBclos(bcloRefs, cbclos),
				alOr(usesJitP, func() any { return cjit }),
				xaBeA64ParMergeIntern(csymord, syms),
				xaAppendFast(csymord, symord),
				xaBeA64ParMergeIntern(cstrord, strs),
				xaAppendFast(cstrord, strord),
				xaBeA64ParMergeIntern(cbigord, bigs),
				xaAppendFast(cbigord, bigord),
				xaAppendFast(cquos, quos),
				xaAppendFast(cdata, data),
			)
		}
	}
}

// Verify and parallel-compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
func xaBeA64CompileModParOpts(airLMod any, fnLblMap any, cmod any, fastRaP any, allowPrivP any, verifyP any, checkP any) any {
	vres := func() any { if alTruthy(verifyP) { return xaAirVerifyModOpts(airLMod, allowPrivP) }; return []any{true, nil} }()
	if (nth(0, vres) == nil) {
		return xaAirErr(alCat("AIR module verification failed: ", xaBeA64JoinErrs(nth(1, vres))))
	} else {
		dm := xaBeA64BuildDataMapLoop(xaAirModData(airLMod), map[any]any{})
		return xaBeA64CompileModPar(xaAirModFuncs(airLMod), fnLblMap, dm, cmod, fastRaP, checkP)
	}
}

// Verify and sequentially compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
func xaBeA64CompileModFullOpts(airLMod any, fnLblMap any, cmod any, fastRaP any, allowPrivP any, verifyP any, checkP any) any {
	vres := func() any { if alTruthy(verifyP) { return xaAirVerifyModOpts(airLMod, allowPrivP) }; return []any{true, nil} }()
	if (nth(0, vres) == nil) {
		return xaAirErr(alCat("AIR module verification failed: ", xaBeA64JoinErrs(nth(1, vres))))
	} else {
		dm := xaBeA64BuildDataMapLoop(xaAirModData(airLMod), map[any]any{})
		return xaBeA64CompileModLoopOpts(xaAirModFuncs(airLMod), fnLblMap, dm, cmod, fastRaP, checkP, nil)
	}
}

// Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
func xaBeA64CompileModOpts(airLMod any, fnLblMap any, cmod any, fastRaP any, allowPrivP any) any {
	return xaBeA64CompileModFullOpts(airLMod, fnLblMap, cmod, fastRaP, allowPrivP, true, true)
}

// Public entry point to verify and compile a standard AIR-L module to AArch64 IR lists.
func xaBeA64CompileMod(airLMod any, fnLblMap any, cmod any, fastRaP any) any {
	return xaBeA64CompileModOpts(airLMod, fnLblMap, cmod, fastRaP, nil)
}

