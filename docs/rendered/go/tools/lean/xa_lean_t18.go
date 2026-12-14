// [Alien pure view (go) | 72 fns, 0 structs | 0 effectful]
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

// Emits core unboxing helpers, typed AVal element predicates, and checked write wrappers.
// local
func xalEmitPreludeT18Core() string {
	return bytesConcat(
		[]any{
			"@[simp] def aUnboxInt : AVal -> Int | AVal.int n => n | _ => 0\n",
			"@[simp] def aUnboxStr : AVal -> List UInt8 | AVal.str s => s | _ => []\n",
			"@[simp] def aUnboxBool : AVal -> Bool | AVal.nil => false | _ => true\n",
			"@[simp] def aIntPred (p : Int -> Bool) : AVal -> Bool\n",
			"  | AVal.int n => p n\n",
			"  | _ => false\n",
			"@[simp] def aFix61Pred (p : Int -> Bool) : AVal -> Bool\n",
			"  | AVal.int n => decide (-1152921504606846976 ≤ n ∧ n ≤ 1152921504606846975) && p n\n",
			"  | _ => false\n",
			"@[simp] def aStrPred (p : List UInt8 -> Bool) : AVal -> Bool\n",
			"  | AVal.str s => p s\n",
			"  | _ => false\n",
			"@[simp] def aSymPred (p : AVal -> Bool) : AVal -> Bool\n",
			"  | AVal.sym s => p (AVal.sym s)\n",
			"  | _ => false\n",
			"theorem aIntPred_unbox (p : Int -> Bool) (v : AVal) (h : aIntPred p v = true) :\n",
			"    p (aUnboxInt v) = true := by\n",
			"  cases v <;> simp [aIntPred, aUnboxInt] at h ⊢; exact h\n",
			"theorem aFix61Pred_unbox (p : Int -> Bool) (v : AVal) (h : aFix61Pred p v = true) :\n",
			"    p (aUnboxInt v) = true := by\n",
			"  cases v <;> simp [aFix61Pred, aUnboxInt] at h ⊢; exact h.2\n",
			"theorem aFix61Pred_in61 (p : Int -> Bool) (v : AVal) (h : aFix61Pred p v = true) :\n",
			"    aIn61 v = true := by\n",
			"  cases v <;> simp [aFix61Pred, aIn61] at h ⊢; exact h.1\n",
			"theorem aStrPred_unbox (p : List UInt8 -> Bool) (v : AVal) (h : aStrPred p v = true) :\n",
			"    p (aUnboxStr v) = true := by\n",
			"  cases v <;> simp [aStrPred, aUnboxStr] at h ⊢; exact h\n",
			"theorem aSymPred_val (p : AVal -> Bool) (v : AVal) (h : aSymPred p v = true) :\n",
			"    p v = true := by\n",
			"  cases v <;> simp [aSymPred] at h ⊢; exact h\n",
			"@[simp] theorem aIntPred_noErr (p : Int -> Bool) (e : String) : aIntPred p (AVal.err e) = false := rfl\n",
			"@[simp] theorem aFix61Pred_noErr (p : Int -> Bool) (e : String) : aFix61Pred p (AVal.err e) = false := rfl\n",
			"@[simp] theorem aStrPred_noErr (p : List UInt8 -> Bool) (e : String) : aStrPred p (AVal.err e) = false := rfl\n",
			"@[simp] theorem aSymPred_noErr (p : AVal -> Bool) (e : String) : aSymPred p (AVal.err e) = false := rfl\n",
			"@[simp] def aAllList (P : AVal -> Bool) : AVal -> Bool\n",
			"  | AVal.nil => true\n",
			"  | AVal.pair h t => P h && aAllList P t\n",
			"  | _ => false\n",
			"@[simp] def aAllElems (P : AVal -> Bool) : List AVal -> Bool\n",
			"  | [] => true\n",
			"  | x :: xs => P x && aAllElems P xs\n",
			"@[simp] def aAllVec (P : AVal -> Bool) : AVal -> Bool\n",
			"  | AVal.vec xs => aAllElems P xs\n",
			"  | _ => false\n",
			"@[simp] def aAllMapPairs (P : AVal -> Bool) : List (AVal × AVal) -> Bool\n",
			"  | [] => true\n",
			"  | (_, v) :: rest => P v && aAllMapPairs P rest\n",
			"@[simp] def aAllMapVals (P : AVal -> Bool) : AVal -> Bool\n",
			"  | AVal.map kvs => aAllMapPairs P kvs\n",
			"  | _ => false\n",
			"mutual\n",
			"@[simp] def aAllPvecTrie (P : AVal -> Bool) : Nat -> AVal -> Bool\n",
			"  | 0, AVal.vec xs => aAllElems P xs\n",
			"  | _ + 1, AVal.nil => true\n",
			"  | k + 1, AVal.vec xs => aAllPvecNode P k xs\n",
			"  | _, _ => false\n",
			"@[simp] def aAllPvecNode (P : AVal -> Bool) (k : Nat) : List AVal -> Bool\n",
			"  | [] => true\n",
			"  | AVal.nil :: rest => aAllPvecNode P k rest\n",
			"  | node :: rest => aAllPvecTrie P k node && aAllPvecNode P k rest\n",
			"end\n",
			"@[simp] def aAllPvec (P : AVal -> Bool) : AVal -> Bool\n",
			"  | AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail] =>\n",
			"    let toff : Int := if cnt < 32 then 0 else ((cnt - 1) / 32) * 32\n",
			"    let tlen : Nat := (cnt - toff).toNat\n",
			"    aIsPvec (AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail]) &&\n",
			"    aAllElems P (tail.take tlen) &&\n",
			"    (match root with | AVal.nil => decide (toff = 0) | _ => aAllPvecTrie P (sh.toNat / 5) root)\n",
			"  | _ => false\n",
		},
	)
}

// Emits list quantifier lemmas proved by structural recursion over AVal pair chains.
// local
func xalEmitPreludeT18List() string {
	return bytesConcat(
		[]any{
			"theorem aLenAcc_shift : ∀ (xs : AVal) (n : Int), aLenAcc xs n = aLenAcc xs 0 + n\n",
			"  | AVal.pair _ t, n => by simp only [aLenAcc]; rw [aLenAcc_shift t (n + 1), aLenAcc_shift t (0 + 1)]; omega\n",
			"  | AVal.nil, n => by simp [aLenAcc]\n",
			"  | AVal.int _, n => by simp [aLenAcc]\n",
			"  | AVal.float _, n => by simp [aLenAcc]\n",
			"  | AVal.str _, n => by simp [aLenAcc]\n",
			"  | AVal.sym _, n => by simp [aLenAcc]\n",
			"  | AVal.vec _, n => by simp [aLenAcc]\n",
			"  | AVal.rawStruct _ _ _, n => by simp [aLenAcc]\n",
			"  | AVal.i64vec _, n => by simp [aLenAcc]\n",
			"  | AVal.f64vec _, n => by simp [aLenAcc]\n",
			"  | AVal.f32vec _, n => by simp [aLenAcc]\n",
			"  | AVal.i32vec _, n => by simp [aLenAcc]\n",
			"  | AVal.u8vec _, n => by simp [aLenAcc]\n",
			"  | AVal.map _, n => by simp [aLenAcc]\n",
			"  | AVal.err _, n => by simp [aLenAcc]\n",
			"  | AVal.strbuf _, n => by simp [aLenAcc]\n",
			"theorem aAllList_car (P : AVal -> Bool) (xs : AVal)\n",
			"    (h : aAllList P xs = true) (hne : xs ≠ AVal.nil) : P (aCar xs) = true := by\n",
			"  cases xs with\n",
			"  | nil => exact absurd rfl hne\n",
			"  | pair hd tl => simp [aAllList, aCar] at h ⊢; exact h.1\n",
			"  | _ => simp [aAllList] at h\n",
			"@[simp] theorem aAllList_cdr (P : AVal -> Bool) (xs : AVal)\n",
			"    (h : aAllList P xs = true) : aAllList P (aCdr xs) = true := by\n",
			"  cases xs with\n",
			"  | nil => simp [aCdr, aAllList]\n",
			"  | pair hd tl => simp [aAllList, aCdr] at h ⊢; exact h.2\n",
			"  | _ => simp [aAllList] at h\n",
			"@[simp] theorem aAllList_cons (P : AVal -> Bool) (h t : AVal)\n",
			"    (hh : P h = true) (ht : aAllList P t = true) : aAllList P (aCons h t) = true := by\n",
			"  simp [aCons, aAllList, hh, ht]\n",
			"theorem aAllList_headOr (P : AVal -> Bool) (xs d : AVal)\n",
			"    (h : aAllList P xs = true) (hd : P d = true) : P (aListHeadOr xs d) = true := by\n",
			"  cases xs with\n",
			"  | nil => simp [aListHeadOr, hd]\n",
			"  | pair h0 t0 => simp [aAllList, aListHeadOr] at h ⊢; exact h.1\n",
			"  | _ => simp [aAllList] at h\n",
			"theorem aAllList_nthNat (P : AVal -> Bool) (n : Nat) (xs : AVal)\n",
			"    (h : aAllList P xs = true) (hbd : Int.ofNat n < aLenAcc xs 0) :\n",
			"    P (aNthNat n xs) = true := by\n",
			"  induction n generalizing xs with\n",
			"  | zero =>\n",
			"    cases xs with\n",
			"    | pair hd tl => simp [aAllList, aNthNat] at h ⊢; exact h.1\n",
			"    | nil => simp [aLenAcc] at hbd\n",
			"    | _ => simp [aAllList] at h\n",
			"  | succ k ih =>\n",
			"    cases xs with\n",
			"    | pair hd tl =>\n",
			"      simp only [aAllList, Bool.and_eq_true] at h\n",
			"      simp only [aNthNat]\n",
			"      apply ih tl h.2\n",
			"      simp only [aLenAcc] at hbd\n",
			"      rw [aLenAcc_shift tl (0 + 1)] at hbd\n",
			"      have hk : Int.ofNat (k + 1) = Int.ofNat k + 1 := rfl\n",
			"      omega\n",
			"    | nil => simp [aLenAcc] at hbd; omega\n",
			"    | _ => simp [aAllList] at h\n",
			"theorem aAllList_nth (P : AVal -> Bool) (i : Int) (xs : AVal)\n",
			"    (h : aAllList P xs = true) (hlo : 0 ≤ i) (hhi : i < aLenAcc xs 0) :\n",
			"    P (aNth (AVal.int i) xs) = true := by\n",
			"  simp only [aNth, Int.not_lt.mpr hlo, ↓reduceIte]\n",
			"  have heq : Int.ofNat i.toNat = i := Int.toNat_of_nonneg hlo\n",
			"  exact aAllList_nthNat P i.toNat xs h (by rw [heq]; exact hhi)\n",
			"theorem aAllList_append (P : AVal -> Bool) : ∀ (xs ys : AVal),\n",
			"    aAllList P xs = true → aAllList P ys = true → aAllList P (aAppend xs ys) = true\n",
			"  | AVal.nil, ys, _, hy => by simp [aAppend, hy]\n",
			"  | AVal.pair h t, ys, hx, hy => by\n",
			"    simp only [aAllList, Bool.and_eq_true] at hx\n",
			"    simp only [aAppend, aAllList, Bool.and_eq_true]\n",
			"    exact ⟨hx.1, aAllList_append P t ys hx.2 hy⟩\n",
			"  | AVal.int _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.float _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.str _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.sym _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.rawStruct _ _ _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.i64vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.f64vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.f32vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.i32vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.u8vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.map _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.err _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.strbuf _, _, hx, _ => by simp [aAllList] at hx\n",
			"theorem aAllList_revAcc (P : AVal -> Bool) : ∀ (xs acc : AVal),\n",
			"    aAllList P xs = true → aAllList P acc = true → aAllList P (aRevAcc xs acc) = true\n",
			"  | AVal.nil, acc, _, ha => by simp [aRevAcc, ha]\n",
			"  | AVal.pair h t, acc, hx, ha => by\n",
			"    simp only [aAllList, Bool.and_eq_true] at hx\n",
			"    simp only [aRevAcc]\n",
			"    exact aAllList_revAcc P t (AVal.pair h acc) hx.2 (by simp [aAllList, hx.1, ha])\n",
			"  | AVal.int _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.float _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.str _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.sym _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.rawStruct _ _ _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.i64vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.f64vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.f32vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.i32vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.u8vec _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.map _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.err _, _, hx, _ => by simp [aAllList] at hx\n",
			"  | AVal.strbuf _, _, hx, _ => by simp [aAllList] at hx\n",
			"@[simp] theorem aAllList_reverse (P : AVal -> Bool) (xs : AVal)\n",
			"    (hx : aAllList P xs = true) : aAllList P (aReverse xs) = true :=\n",
			"  aAllList_revAcc P xs AVal.nil hx rfl\n",
		},
	)
}

// Emits vector quantifier lemmas and monotonicity over AVal.vec element lists.
// local
func xalEmitPreludeT18Vec() string {
	return bytesConcat(
		[]any{
			"theorem aAllElems_getElemOpt (P : AVal -> Bool) (xs : List AVal) (n : Nat) (x : AVal)\n",
			"    (h : aAllElems P xs = true) (hg : xs[n]? = some x) : P x = true := by\n",
			"  induction xs generalizing n with\n",
			"  | nil => simp at hg\n",
			"  | cons hd tl ih =>\n",
			"    simp only [aAllElems, Bool.and_eq_true] at h\n",
			"    cases n with\n",
			"    | zero => simp at hg; subst hg; exact h.1\n",
			"    | succ k => simp at hg; exact ih k h.2 hg\n",
			"theorem aAllElems_set (P : AVal -> Bool) (xs : List AVal) (n : Nat) (x : AVal)\n",
			"    (h : aAllElems P xs = true) (hx : P x = true) : aAllElems P (xs.set n x) = true := by\n",
			"  induction xs generalizing n with\n",
			"  | nil => simp\n",
			"  | cons hd tl ih =>\n",
			"    simp only [aAllElems, Bool.and_eq_true] at h\n",
			"    cases n with\n",
			"    | zero => simp [aAllElems, hx, h.2]\n",
			"    | succ k => simp [aAllElems, h.1, ih k h.2]\n",
			"theorem aAllVec_ref (P : AVal -> Bool) (v : AVal) (i : Int)\n",
			"    (hv : aAllVec P v = true) (hnoerr : ∀ e, P (AVal.err e) = false)\n",
			"    (hlo : 0 ≤ i) (hhi : i < aUnboxInt (aVecLen v)) :\n",
			"    P (aVecRef v (AVal.int i)) = true := by\n",
			"  cases v with\n",
			"  | vec xs =>\n",
			"    simp only [aAllVec] at hv\n",
			"    simp only [aVecLen, aUnboxInt] at hhi\n",
			"    have hlt : i.toNat < xs.length := by omega\n",
			"    have hget : xs[i.toNat]? = some xs[i.toNat] := List.getElem?_eq_getElem hlt\n",
			"    have hp : P xs[i.toNat] = true := aAllElems_getElemOpt P xs i.toNat xs[i.toNat] hv hget\n",
			"    simp only [aVecRef, aVecRaw, Int.not_lt.mpr hlo, ↓reduceIte, hget, Option.getD_some]\n",
			"    generalize hxv : xs[i.toNat] = x at hp ⊢\n",
			"    cases x with\n",
			"    | err e => rw [hnoerr e] at hp; contradiction\n",
			"    | _ => exact hp\n",
			"  | _ => simp [aAllVec] at hv\n",
			"theorem aAllVec_getOr (P : AVal -> Bool) (v d : AVal) (i : Int)\n",
			"    (hv : aAllVec P v = true) (hd : P d = true) (hnoerr : ∀ e, P (AVal.err e) = false) :\n",
			"    P (aVecGetOr v (AVal.int i) d) = true := by\n",
			"  cases v with\n",
			"  | vec xs =>\n",
			"    simp only [aAllVec] at hv\n",
			"    simp only [aVecGetOr]\n",
			"    generalize hr : (if i < 0 then i + Int.ofNat xs.length else i) = ridx\n",
			"    by_cases hneg : ridx < 0\n",
			"    case pos => simp [hneg, hd]\n",
			"    case neg =>\n",
			"      simp only [hneg, ↓reduceIte]\n",
			"      cases hget : xs[ridx.toNat]? with\n",
			"      | none => exact hd\n",
			"      | some x =>\n",
			"        have hp : P x = true := aAllElems_getElemOpt P xs _ x hv hget\n",
			"        cases x with\n",
			"        | err e => rw [hnoerr e] at hp; contradiction\n",
			"        | _ => exact hp\n",
			"  | _ => simp [aAllVec] at hv\n",
			"theorem aAllVec_set (P : AVal -> Bool) (v x : AVal) (i : Int)\n",
			"    (hv : aAllVec P v = true) (hx : P x = true) :\n",
			"    aAllVec P (aVecSet v (AVal.int i) x) = true := by\n",
			"  cases v with\n",
			"  | vec xs =>\n",
			"    simp only [aAllVec] at hv\n",
			"    simp only [aVecSet]\n",
			"    generalize hr : (if i < 0 then i + Int.ofNat xs.length else i) = ridx\n",
			"    by_cases hneg : ridx < 0\n",
			"    case pos => simp [hneg, hv]\n",
			"    case neg => simp only [hneg, ↓reduceIte, aAllVec]; exact aAllElems_set P xs _ x hv hx\n",
			"  | _ => simp [aAllVec] at hv\n",
			"theorem aVecLen_set_vec (P : AVal -> Bool) (v x : AVal) (i : Int)\n",
			"    (hv : aAllVec P v = true) : aVecLen (aVecSet v (AVal.int i) x) = aVecLen v := by\n",
			"  cases v with\n",
			"  | vec xs =>\n",
			"    simp only [aVecSet]\n",
			"    generalize hr : (if i < 0 then i + Int.ofNat xs.length else i) = ridx\n",
			"    by_cases hneg : ridx < 0\n",
			"    case pos => simp [hneg]\n",
			"    case neg => simp [hneg, aVecLen]\n",
			"  | _ => simp [aAllVec] at hv\n",
		},
	)
}

// Emits map/record association-list structural lemmas for remove, nodup, and length.
// local
func xalEmitPreludeT18MapList() string {
	return bytesConcat(
		[]any{
			"theorem aMapHasList_remove_imp (k x : AVal) (kvs : List (AVal × AVal))\n",
			"    (h : aMapHasList x (aMapRemoveList k kvs) = true) : aMapHasList x kvs = true := by\n",
			"  induction kvs with\n",
			"  | nil => simp [aMapRemoveList, aMapHasList] at h\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := hd\n",
			"    simp only [aMapRemoveList] at h\n",
			"    split at h\n",
			"    case isTrue => simp only [aMapHasList]; split; rfl; exact ih h\n",
			"    case isFalse =>\n",
			"      simp only [aMapHasList] at h ⊢\n",
			"      split at h\n",
			"      case isTrue heq => simp [-aKeyEq, heq]\n",
			"      case isFalse hne => simp [-aKeyEq, hne]; exact ih h\n",
			"theorem aMapNoDupList_remove (k : AVal) (kvs : List (AVal × AVal))\n",
			"    (hnd : aMapNoDupList kvs = true) : aMapNoDupList (aMapRemoveList k kvs) = true := by\n",
			"  induction kvs with\n",
			"  | nil => rfl\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := hd\n",
			"    simp only [aMapNoDupList, Bool.and_eq_true, Bool.not_eq_true'] at hnd\n",
			"    simp only [aMapRemoveList]\n",
			"    split\n",
			"    case isTrue => exact ih hnd.2\n",
			"    case isFalse =>\n",
			"      simp only [aMapNoDupList, Bool.and_eq_true, Bool.not_eq_true']\n",
			"      refine ⟨?_, ih hnd.2⟩\n",
			"      cases hh : aMapHasList k1 (aMapRemoveList k tl) with\n",
			"      | false => rfl\n",
			"      | true => have := aMapHasList_remove_imp k k1 tl hh; rw [hnd.1] at this; contradiction\n",
			"theorem aKeyEq_sym_iff (s : String) (k : AVal) : aKeyEq (AVal.sym s) k = true ↔ k = AVal.sym s := by\n",
			"  cases k <;> simp [aKeyEq, aValEq]; exact eq_comm\n",
			"theorem aKeyEq_sym_disjoint (s1 s2 : String) (hne : s1 ≠ s2) :\n",
			"    aKeysDisjoint (AVal.sym s1) (AVal.sym s2) := by\n",
			"  refine ⟨by simp [aKeyEq]; exact Ne.symm hne, fun k hk => ?_⟩\n",
			"  rw [aKeyEq_sym_iff] at hk; subst hk; simp [aKeyEq]; exact Ne.symm hne\n",
			"theorem aMapHasList_remove_sym_self (s : String) (kvs : List (AVal × AVal)) :\n",
			"    aMapHasList (AVal.sym s) (aMapRemoveList (AVal.sym s) kvs) = false := by\n",
			"  induction kvs with\n",
			"  | nil => rfl\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := hd\n",
			"    simp only [aMapRemoveList]\n",
			"    cases hk : aKeyEq (AVal.sym s) k1 with\n",
			"    | true => exact ih\n",
			"    | false => simp [-aKeyEq, aMapHasList, hk, ih]\n",
			"theorem aMapRemoveList_len_not_has (k : AVal) (kvs : List (AVal × AVal))\n",
			"    (h : aMapHasList k kvs = false) : (aMapRemoveList k kvs).length = kvs.length := by\n",
			"  induction kvs with\n",
			"  | nil => rfl\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := hd\n",
			"    simp only [aMapHasList] at h\n",
			"    cases hk : aKeyEq k k1 with\n",
			"    | true => simp [-aKeyEq, hk] at h\n",
			"    | false => simp [-aKeyEq, hk] at h; simp [-aKeyEq, aMapRemoveList, hk, ih h]\n",
			"theorem aMapRemoveList_len_sym_has (s : String) (kvs : List (AVal × AVal))\n",
			"    (hnd : aMapNoDupList kvs = true) (hhas : aMapHasList (AVal.sym s) kvs = true) :\n",
			"    (aMapRemoveList (AVal.sym s) kvs).length + 1 = kvs.length := by\n",
			"  induction kvs with\n",
			"  | nil => simp [aMapHasList] at hhas\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := hd\n",
			"    simp only [aMapNoDupList, Bool.and_eq_true, Bool.not_eq_true'] at hnd\n",
			"    simp only [aMapHasList] at hhas\n",
			"    cases hk : aKeyEq (AVal.sym s) k1 with\n",
			"    | true =>\n",
			"      have hk1 : k1 = AVal.sym s := (aKeyEq_sym_iff s k1).mp hk\n",
			"      subst hk1\n",
			"      simp only [aMapRemoveList, hk, ↓reduceIte, List.length_cons]\n",
			"      rw [aMapRemoveList_len_not_has (AVal.sym s) tl hnd.1]\n",
			"    | false =>\n",
			"      simp [-aKeyEq, hk] at hhas\n",
			"      simp only [aMapRemoveList, hk, Bool.false_eq_true, ↓reduceIte, List.length_cons]\n",
			"      have := ih hnd.2 hhas; omega\n",
		},
	)
}

// Emits map/record `AVal.sym`-keyed put and del preservation lemmas.
// local
func xalEmitPreludeT18MapSym() string {
	return bytesConcat(
		[]any{
			"theorem aIsMap_put_sym (m : AVal) (s : String) (v : AVal) (hm : aIsMap m = true) :\n",
			"    aIsMap (aMapPut m (AVal.sym s) v) = true := by\n",
			"  cases m <;> simp [aIsMap, aMapPut, aHasNaN] at hm ⊢\n",
			"theorem aIsMap_del_sym (m : AVal) (s : String) (hm : aIsMap m = true) :\n",
			"    aIsMap (aMapDel m (AVal.sym s)) = true := by\n",
			"  cases m <;> simp [aIsMap, aMapDel, aHasNaN] at hm ⊢\n",
			"theorem aMapNoDup_put_sym (m : AVal) (s : String) (v : AVal)\n",
			"    (hm : aIsMap m = true) (hnd : aMapNoDup m = true) :\n",
			"    aMapNoDup (aMapPut m (AVal.sym s) v) = true := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    simp only [aMapNoDup] at hnd\n",
			"    simp only [aMapPut, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte, aMapNoDup, aMapNoDupList]\n",
			"    simp [aMapHasList_remove_sym_self, aMapNoDupList_remove _ _ hnd]\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapNoDup_del_sym (m : AVal) (s : String)\n",
			"    (hm : aIsMap m = true) (hnd : aMapNoDup m = true) :\n",
			"    aMapNoDup (aMapDel m (AVal.sym s)) = true := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    simp only [aMapNoDup] at hnd\n",
			"    simp only [aMapDel, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte, aMapNoDup]\n",
			"    exact aMapNoDupList_remove _ _ hnd\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapHasB_put_sym_same (m : AVal) (s : String) (v : AVal) (hm : aIsMap m = true) :\n",
			"    aMapHasB (aMapPut m (AVal.sym s) v) (AVal.sym s) = true := by\n",
			"  cases m with\n",
			"  | map kvs => simp [aMapPut, aHasNaN, aMapHasB, aMapHasList, aKeyEq]\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapHasB_put_sym_ne (m : AVal) (s1 s2 : String) (v : AVal)\n",
			"    (hm : aIsMap m = true) (hne : s1 ≠ s2) :\n",
			"    aMapHasB (aMapPut m (AVal.sym s1) v) (AVal.sym s2) = aMapHasB m (AVal.sym s2) := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    have hd := aKeyEq_sym_disjoint s1 s2 hne\n",
			"    simp [-aKeyEq, aMapPut, aHasNaN, aMapHasB, aMapHasList, hd.1, aMapHasList_remove_ne _ _ _ hd]\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapGet_put_sym_same (m : AVal) (s : String) (v : AVal) (hm : aIsMap m = true) :\n",
			"    aMapGet (aMapPut m (AVal.sym s) v) (AVal.sym s) = v := by\n",
			"  cases m with\n",
			"  | map kvs => simp [aMapPut, aMapGet, aHasNaN, aMapGetList, aKeyEq]\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapGet_put_sym_ne (m : AVal) (s1 s2 : String) (v : AVal)\n",
			"    (hm : aIsMap m = true) (hne : s1 ≠ s2) :\n",
			"    aMapGet (aMapPut m (AVal.sym s1) v) (AVal.sym s2) = aMapGet m (AVal.sym s2) := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    have hd := aKeyEq_sym_disjoint s1 s2 hne\n",
			"    simp [-aKeyEq, aMapPut, aMapGet, aHasNaN, aMapGetList, hd.1, aMapGetList_remove_ne _ _ _ hd]\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapHasB_del_sym_same (m : AVal) (s : String) (hm : aIsMap m = true) :\n",
			"    aMapHasB (aMapDel m (AVal.sym s)) (AVal.sym s) = false := by\n",
			"  cases m with\n",
			"  | map kvs => simp [aMapDel, aHasNaN, aMapHasB, aMapHasList_remove_sym_self]\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapHasB_del_sym_ne (m : AVal) (s1 s2 : String)\n",
			"    (hm : aIsMap m = true) (hne : s1 ≠ s2) :\n",
			"    aMapHasB (aMapDel m (AVal.sym s1)) (AVal.sym s2) = aMapHasB m (AVal.sym s2) := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    have hd := aKeyEq_sym_disjoint s1 s2 hne\n",
			"    simp [aMapDel, aHasNaN, aMapHasB, aMapHasList_remove_ne _ _ _ hd]\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapGet_del_sym_ne (m : AVal) (s1 s2 : String)\n",
			"    (hm : aIsMap m = true) (hne : s1 ≠ s2) :\n",
			"    aMapGet (aMapDel m (AVal.sym s1)) (AVal.sym s2) = aMapGet m (AVal.sym s2) := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    have hd := aKeyEq_sym_disjoint s1 s2 hne\n",
			"    simp [aMapDel, aMapGet, aHasNaN, aMapGetList_remove_ne _ _ _ hd]\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapLenN_put_sym (m : AVal) (s : String) (v : AVal)\n",
			"    (hm : aIsMap m = true) (hnd : aMapNoDup m = true) :\n",
			"    aMapLenN (aMapPut m (AVal.sym s) v) = if aMapHasB m (AVal.sym s) then aMapLenN m else aMapLenN m + 1 := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    simp only [aMapNoDup] at hnd\n",
			"    simp only [aMapPut, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte, aMapLenN, aMapHasB, List.length_cons]\n",
			"    by_cases hh : aMapHasList (AVal.sym s) kvs = true\n",
			"    case pos => have := aMapRemoveList_len_sym_has s kvs hnd hh; simp [hh, this]\n",
			"    case neg => have hf : aMapHasList (AVal.sym s) kvs = false := Bool.eq_false_iff.mpr hh; have := aMapRemoveList_len_not_has (AVal.sym s) kvs hf; simp [hf, this]\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapLenN_del_sym (m : AVal) (s : String)\n",
			"    (hm : aIsMap m = true) (hnd : aMapNoDup m = true) :\n",
			"    aMapLenN (aMapDel m (AVal.sym s)) = if aMapHasB m (AVal.sym s) then aMapLenN m - 1 else aMapLenN m := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    simp only [aMapNoDup] at hnd\n",
			"    simp only [aMapDel, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte, aMapLenN, aMapHasB]\n",
			"    by_cases hh : aMapHasList (AVal.sym s) kvs = true\n",
			"    case pos => have := aMapRemoveList_len_sym_has s kvs hnd hh; simp [hh]; omega\n",
			"    case neg => have hf : aMapHasList (AVal.sym s) kvs = false := Bool.eq_false_iff.mpr hh; have := aMapRemoveList_len_not_has (AVal.sym s) kvs hf; simp [hf, this]\n",
			"  | _ => simp [aIsMap] at hm\n",
		},
	)
}

// Emits map-value pair list and get-or lemmas.
// local
func xalEmitPreludeT18MapvalsGet() string {
	return bytesConcat(
		[]any{
			"theorem aAllMapPairs_remove (P : AVal -> Bool) (k : AVal) (kvs : List (AVal × AVal))\n",
			"    (h : aAllMapPairs P kvs = true) : aAllMapPairs P (aMapRemoveList k kvs) = true := by\n",
			"  induction kvs with\n",
			"  | nil => rfl\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := hd\n",
			"    simp only [aAllMapPairs, Bool.and_eq_true] at h\n",
			"    simp only [aMapRemoveList]\n",
			"    split\n",
			"    case isTrue => exact ih h.2\n",
			"    case isFalse => simp [aAllMapPairs, h.1, ih h.2]\n",
			"theorem aAllMapPairs_getList (P : AVal -> Bool) (k : AVal) (kvs : List (AVal × AVal))\n",
			"    (h : aAllMapPairs P kvs = true) (hh : aMapHasList k kvs = true) : P (aMapGetList k kvs) = true := by\n",
			"  induction kvs with\n",
			"  | nil => simp [aMapHasList] at hh\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := hd\n",
			"    simp only [aAllMapPairs, Bool.and_eq_true] at h\n",
			"    simp only [aMapHasList] at hh\n",
			"    simp only [aMapGetList]\n",
			"    cases hk : aKeyEq k k1 with\n",
			"    | true => simp [-aKeyEq, h.1]\n",
			"    | false => simp [-aKeyEq, hk] at hh ⊢; exact ih h.2 hh\n",
			"theorem aAllMapPairs_getOrList (P : AVal -> Bool) (k d : AVal) (kvs : List (AVal × AVal))\n",
			"    (h : aAllMapPairs P kvs = true) (hd : P d = true) : P (aMapGetOrList k d kvs) = true := by\n",
			"  induction kvs with\n",
			"  | nil => exact hd\n",
			"  | cons p tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := p\n",
			"    simp only [aAllMapPairs, Bool.and_eq_true] at h\n",
			"    simp only [aMapGetOrList]\n",
			"    split\n",
			"    case isTrue => exact h.1\n",
			"    case isFalse => exact ih h.2\n",
			"theorem aMapGetOrList_of_has (k d : AVal) (kvs : List (AVal × AVal))\n",
			"    (hh : aMapHasList k kvs = true) : aMapGetOrList k d kvs = aMapGetList k kvs := by\n",
			"  induction kvs with\n",
			"  | nil => simp [aMapHasList] at hh\n",
			"  | cons p tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := p\n",
			"    simp only [aMapHasList] at hh\n",
			"    simp only [aMapGetOrList, aMapGetList]\n",
			"    cases hk : aKeyEq k k1 with\n",
			"    | true => simp [-aKeyEq]\n",
			"    | false => simp [-aKeyEq, hk] at hh ⊢; exact ih hh\n",
			"theorem aMapGetOrList_of_not_has (k d : AVal) (kvs : List (AVal × AVal))\n",
			"    (hh : aMapHasList k kvs = false) : aMapGetOrList k d kvs = d := by\n",
			"  induction kvs with\n",
			"  | nil => rfl\n",
			"  | cons p tl ih =>\n",
			"    obtain ⟨k1, v1⟩ := p\n",
			"    simp only [aMapHasList] at hh\n",
			"    cases hk : aKeyEq k k1 with\n",
			"    | true => simp [-aKeyEq, hk] at hh\n",
			"    | false => simp [-aKeyEq, hk] at hh; simp [-aKeyEq, aMapGetOrList, hk, ih hh]\n",
			"theorem aMapGetOr_sym_of_has (m : AVal) (s : String) (d : AVal)\n",
			"    (hm : aIsMap m = true) (hh : aMapHasB m (AVal.sym s) = true) (hnd : aIsErr d = false) :\n",
			"    aMapGetOr m (AVal.sym s) d = aMapGet m (AVal.sym s) := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    cases d <;> simp [aIsErr] at hnd\n",
			"    all_goals simp [aMapGetOr, aMapGet, aHasNaN, aMapHasB] at hh ⊢; exact aMapGetOrList_of_has _ _ _ hh\n",
			"  | _ => simp [aIsMap] at hm\n",
			"theorem aMapGetOr_sym_of_not_has (m : AVal) (s : String) (d : AVal)\n",
			"    (hm : aIsMap m = true) (hh : aMapHasB m (AVal.sym s) = false) (hnd : aIsErr d = false) :\n",
			"    aMapGetOr m (AVal.sym s) d = d := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    cases d <;> simp [aIsErr] at hnd\n",
			"    all_goals simp [aMapGetOr, aHasNaN, aMapHasB] at hh ⊢; exact aMapGetOrList_of_not_has _ _ _ hh\n",
			"  | _ => simp [aIsMap] at hm\n",
		},
	)
}

// Emits map-value quantifier operations, checked write wrappers, and monotonicity lemmas.
// local
func xalEmitPreludeT18MapvalsOps() string {
	return bytesConcat(
		[]any{
			"theorem aAllMapVals_get_str (P : AVal -> Bool) (m : AVal) (k : List UInt8)\n",
			"    (hm : aAllMapVals P m = true) (hh : aMapHasB m (AVal.str k) = true) :\n",
			"    P (aMapGet m (AVal.str k)) = true := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    simp only [aAllMapVals] at hm; simp only [aMapHasB] at hh\n",
			"    simp only [aMapGet, aHasNaN, aMapAnyDataTagCmp_str, Bool.false_eq_true, ↓reduceIte]\n",
			"    exact aAllMapPairs_getList P (AVal.str k) kvs hm hh\n",
			"  | _ => simp [aAllMapVals] at hm\n",
			"theorem aAllMapVals_get_sym (P : AVal -> Bool) (m : AVal) (k : String)\n",
			"    (hm : aAllMapVals P m = true) (hh : aMapHasB m (AVal.sym k) = true) :\n",
			"    P (aMapGet m (AVal.sym k)) = true := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    simp only [aAllMapVals] at hm; simp only [aMapHasB] at hh\n",
			"    simp only [aMapGet, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte]\n",
			"    exact aAllMapPairs_getList P (AVal.sym k) kvs hm hh\n",
			"  | _ => simp [aAllMapVals] at hm\n",
			"theorem aAllMapVals_getOr_str (P : AVal -> Bool) (m d : AVal) (k : List UInt8)\n",
			"    (hm : aAllMapVals P m = true) (hd : P d = true) (hnd : aIsErr d = false) :\n",
			"    P (aMapGetOr m (AVal.str k) d) = true := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    cases d <;> simp [aIsErr] at hnd\n",
			"    all_goals simp only [aAllMapVals] at hm; simp only [aMapGetOr, aHasNaN, aMapAnyDataTagCmp_str, Bool.false_eq_true, ↓reduceIte]; exact aAllMapPairs_getOrList P _ _ kvs hm hd\n",
			"  | _ => simp [aAllMapVals] at hm\n",
			"theorem aAllMapVals_getOr_sym (P : AVal -> Bool) (m d : AVal) (k : String)\n",
			"    (hm : aAllMapVals P m = true) (hd : P d = true) (hnd : aIsErr d = false) :\n",
			"    P (aMapGetOr m (AVal.sym k) d) = true := by\n",
			"  cases m with\n",
			"  | map kvs =>\n",
			"    cases d <;> simp [aIsErr] at hnd\n",
			"    all_goals simp only [aAllMapVals] at hm; simp only [aMapGetOr, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte]; exact aAllMapPairs_getOrList P _ _ kvs hm hd\n",
			"  | _ => simp [aAllMapVals] at hm\n",
			"theorem aAllMapVals_put_str (P : AVal -> Bool) (m v : AVal) (k : List UInt8)\n",
			"    (hm : aAllMapVals P m = true) (hv : P v = true) :\n",
			"    aAllMapVals P (aMapPut m (AVal.str k) v) = true := by\n",
			"  cases m with\n",
			"  | map kvs => simp only [aAllMapVals] at hm; simp [aMapPut, aHasNaN, aAllMapVals, aAllMapPairs, hv, aAllMapPairs_remove P _ kvs hm]\n",
			"  | _ => simp [aAllMapVals] at hm\n",
			"theorem aAllMapVals_put_sym (P : AVal -> Bool) (m v : AVal) (k : String)\n",
			"    (hm : aAllMapVals P m = true) (hv : P v = true) :\n",
			"    aAllMapVals P (aMapPut m (AVal.sym k) v) = true := by\n",
			"  cases m with\n",
			"  | map kvs => simp only [aAllMapVals] at hm; simp [aMapPut, aHasNaN, aAllMapVals, aAllMapPairs, hv, aAllMapPairs_remove P _ kvs hm]\n",
			"  | _ => simp [aAllMapVals] at hm\n",
			"theorem aAllMapVals_del_str (P : AVal -> Bool) (m : AVal) (k : List UInt8)\n",
			"    (hm : aAllMapVals P m = true) : aAllMapVals P (aMapDel m (AVal.str k)) = true := by\n",
			"  cases m with\n",
			"  | map kvs => simp only [aAllMapVals] at hm; simp [aMapDel, aHasNaN, aAllMapVals, aAllMapPairs_remove P _ kvs hm]\n",
			"  | _ => simp [aAllMapVals] at hm\n",
			"theorem aAllMapVals_del_sym (P : AVal -> Bool) (m : AVal) (k : String)\n",
			"    (hm : aAllMapVals P m = true) : aAllMapVals P (aMapDel m (AVal.sym k)) = true := by\n",
			"  cases m with\n",
			"  | map kvs => simp only [aAllMapVals] at hm; simp [aMapDel, aHasNaN, aAllMapVals, aAllMapPairs_remove P _ kvs hm]\n",
			"  | _ => simp [aAllMapVals] at hm\n",
			"theorem aAllMapVals_get_isSym (P : AVal -> Bool) (m k : AVal)\n",
			"    (hm : aAllMapVals P m = true) (hk : aIsSym k = true) (hh : aMapHasB m k = true) :\n",
			"    P (aMapGet m k) = true := by\n",
			"  cases k with | sym s => exact aAllMapVals_get_sym P m s hm hh | _ => simp [aIsSym] at hk\n",
			"theorem aAllMapVals_getOr_isSym (P : AVal -> Bool) (m d k : AVal)\n",
			"    (hm : aAllMapVals P m = true) (hk : aIsSym k = true) (hd : P d = true) (hnd : aIsErr d = false) :\n",
			"    P (aMapGetOr m k d) = true := by\n",
			"  cases k with | sym s => exact aAllMapVals_getOr_sym P m d s hm hd hnd | _ => simp [aIsSym] at hk\n",
			"theorem aAllMapVals_put_isSym (P : AVal -> Bool) (m v k : AVal)\n",
			"    (hm : aAllMapVals P m = true) (hk : aIsSym k = true) (hv : P v = true) :\n",
			"    aAllMapVals P (aMapPut m k v) = true := by\n",
			"  cases k with | sym s => exact aAllMapVals_put_sym P m v s hm hv | _ => simp [aIsSym] at hk\n",
			"theorem aAllMapVals_del_isSym (P : AVal -> Bool) (m k : AVal)\n",
			"    (hm : aAllMapVals P m = true) (hk : aIsSym k = true) :\n",
			"    aAllMapVals P (aMapDel m k) = true := by\n",
			"  cases k with | sym s => exact aAllMapVals_del_sym P m s hm | _ => simp [aIsSym] at hk\n",
			"def aVecSetChecked (P : AVal -> Bool) (v i x : AVal)\n",
			"    (_hx : P x = true := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (grind [aAllList_car, aAllList_nth, aAllList_headOr, aAllVec_ref, aAllVec_getOr, aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, aSymPred, aSymPred_val, aSymPred_noErr]) | (simp_all; omega)) : AVal :=\n",
			"  aVecSet v i x\n",
			"@[simp] theorem aVecSetChecked_eq (P : AVal -> Bool) (v i x : AVal) (hx : P x = true) :\n",
			"    aVecSetChecked P v i x hx = aVecSet v i x := rfl\n",
			"def aMapPutChecked (P : AVal -> Bool) (m k x : AVal)\n",
			"    (_hx : P x = true := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (grind [aAllList_car, aAllList_nth, aAllList_headOr, aAllVec_ref, aAllVec_getOr, aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, aSymPred, aSymPred_val, aSymPred_noErr]) | (simp_all; omega)) : AVal :=\n",
			"  aMapPut m k x\n",
			"@[simp] theorem aMapPutChecked_eq (P : AVal -> Bool) (m k x : AVal) (hx : P x = true) :\n",
			"    aMapPutChecked P m k x hx = aMapPut m k x := rfl\n",
			"theorem aAllList_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) : ∀ (xs : AVal),\n",
			"    aAllList P xs = true → aAllList Q xs = true\n",
			"  | AVal.nil, _ => rfl\n",
			"  | AVal.pair hd tl, hx => by simp only [aAllList, Bool.and_eq_true] at hx ⊢; exact ⟨h hd hx.1, aAllList_mono P Q h tl hx.2⟩\n",
			"  | AVal.int _, hx => by simp [aAllList] at hx\n",
			"  | AVal.float _, hx => by simp [aAllList] at hx\n",
			"  | AVal.str _, hx => by simp [aAllList] at hx\n",
			"  | AVal.sym _, hx => by simp [aAllList] at hx\n",
			"  | AVal.vec _, hx => by simp [aAllList] at hx\n",
			"  | AVal.rawStruct _ _ _, hx => by simp [aAllList] at hx\n",
			"  | AVal.i64vec _, hx => by simp [aAllList] at hx\n",
			"  | AVal.f64vec _, hx => by simp [aAllList] at hx\n",
			"  | AVal.f32vec _, hx => by simp [aAllList] at hx\n",
			"  | AVal.i32vec _, hx => by simp [aAllList] at hx\n",
			"  | AVal.u8vec _, hx => by simp [aAllList] at hx\n",
			"  | AVal.map _, hx => by simp [aAllList] at hx\n",
			"  | AVal.err _, hx => by simp [aAllList] at hx\n",
			"  | AVal.strbuf _, hx => by simp [aAllList] at hx\n",
			"theorem aAllElems_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) (xs : List AVal)\n",
			"    (hx : aAllElems P xs = true) : aAllElems Q xs = true := by\n",
			"  induction xs with\n",
			"  | nil => rfl\n",
			"  | cons hd tl ih => simp only [aAllElems, Bool.and_eq_true] at hx ⊢; exact ⟨h hd hx.1, ih hx.2⟩\n",
			"theorem aAllVec_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) (v : AVal)\n",
			"    (hv : aAllVec P v = true) : aAllVec Q v = true := by\n",
			"  cases v with | vec xs => exact aAllElems_mono P Q h xs hv | _ => simp [aAllVec] at hv\n",
			"theorem aAllMapPairs_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) (kvs : List (AVal × AVal))\n",
			"    (hm : aAllMapPairs P kvs = true) : aAllMapPairs Q kvs = true := by\n",
			"  induction kvs with\n",
			"  | nil => rfl\n",
			"  | cons p tl ih => obtain ⟨k, v⟩ := p; simp only [aAllMapPairs, Bool.and_eq_true] at hm ⊢; exact ⟨h v hm.1, ih hm.2⟩\n",
			"theorem aAllMapVals_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) (m : AVal)\n",
			"    (hm : aAllMapVals P m = true) : aAllMapVals Q m = true := by\n",
			"  cases m with | map kvs => exact aAllMapPairs_mono P Q h kvs hm | _ => simp [aAllMapVals] at hm\n",
		},
	)
}

// Concatenates all Wave-T18 prelude definitions and proved lemmas for the final prelude stage.
func xalEmitPreludeT18() string {
	return bytesConcat(
		[]any{
			xalEmitPreludeT18Core(),
			xalEmitPreludeT18List(),
			xalEmitPreludeT18Vec(),
			xalEmitPreludeT18MapList(),
			xalEmitPreludeT18MapSym(),
			xalEmitPreludeT18MapvalsGet(),
			xalEmitPreludeT18MapvalsOps(),
		},
	)
}

// Export list of all Wave-T18 prelude declarations re-exported into each self-test namespace.
func xalEmitPreludeT18Exports() string {
	return bytesConcat(
		[]any{
			" aUnboxInt aUnboxStr aUnboxBool aIntPred aFix61Pred aStrPred aSymPred ",
			"aIntPred_unbox aFix61Pred_unbox aFix61Pred_in61 aStrPred_unbox aSymPred_val ",
			"aIntPred_noErr aFix61Pred_noErr aStrPred_noErr aSymPred_noErr ",
			"aAllList aAllElems aAllVec aAllMapPairs aAllMapVals aAllPvecTrie aAllPvecNode aAllPvec ",
			"aLenAcc_shift aAllList_car aAllList_cdr aAllList_cons aAllList_headOr aAllList_nthNat aAllList_nth ",
			"aAllList_append aAllList_revAcc aAllList_reverse ",
			"aAllElems_getElemOpt aAllElems_set aAllVec_ref aAllVec_getOr aAllVec_set aVecLen_set_vec ",
			"aMapHasList_remove_imp aMapNoDupList_remove aKeyEq_sym_iff aKeyEq_sym_disjoint ",
			"aMapHasList_remove_sym_self aMapRemoveList_len_not_has aMapRemoveList_len_sym_has ",
			"aIsMap_put_sym aIsMap_del_sym aMapNoDup_put_sym aMapNoDup_del_sym ",
			"aMapHasB_put_sym_same aMapHasB_put_sym_ne aMapGet_put_sym_same aMapGet_put_sym_ne ",
			"aMapHasB_del_sym_same aMapHasB_del_sym_ne aMapGet_del_sym_ne aMapLenN_put_sym aMapLenN_del_sym ",
			"aAllMapPairs_remove aAllMapPairs_getList aAllMapPairs_getOrList ",
			"aMapGetOrList_of_has aMapGetOrList_of_not_has aMapGetOr_sym_of_has aMapGetOr_sym_of_not_has ",
			"aAllMapVals_get_str aAllMapVals_get_sym aAllMapVals_getOr_str aAllMapVals_getOr_sym ",
			"aAllMapVals_put_str aAllMapVals_put_sym aAllMapVals_del_str aAllMapVals_del_sym ",
			"aAllMapVals_get_isSym aAllMapVals_getOr_isSym aAllMapVals_put_isSym aAllMapVals_del_isSym ",
			"aVecSetChecked aVecSetChecked_eq aMapPutChecked aMapPutChecked_eq aAllList_mono aAllElems_mono aAllVec_mono aAllMapPairs_mono aAllMapVals_mono",
		},
	)
}

// Comma-separated lemma list handed to `grind` for container and record obligation discharge.
func xalT18GrindBase() string {
	return alCat("aAllList_car, aAllList_cdr, aAllList_cons, aAllList_headOr, aAllList_nth, aAllList_append, aAllList_reverse, ", "aAllVec_ref, aAllVec_getOr, aAllVec_set, aVecLen_set_vec, aVecSetChecked_eq, aMapPutChecked_eq, ", "aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, ", "aAllMapVals_put_str, aAllMapVals_put_sym, aAllMapVals_put_isSym, aAllMapVals_del_str, aAllMapVals_del_sym, aAllMapVals_del_isSym, ", "aIsMap_put_sym, aIsMap_del_sym, aMapNoDup_put_sym, aMapNoDup_del_sym, ", "aMapHasB_put_sym_same, aMapHasB_put_sym_ne, aMapGet_put_sym_same, aMapGet_put_sym_ne, ", "aMapHasB_del_sym_same, aMapHasB_del_sym_ne, aMapGet_del_sym_ne, aMapLenN_put_sym, aMapLenN_del_sym, ", "aMapGetOr_sym_of_has, aMapGetOr_sym_of_not_has, ", "aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, ", "aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, ", "aSymPred, aSymPred_val, aSymPred_noErr, aIn61, aIsInt, aIsStr, aIsSym, aIsMap, aIsErr, ", "aUnboxInt, aUnboxStr, aUnboxBool, aLenAcc")
}

// Collects `aIsRec_<h>` and `aIsRecRef_<h>` names for every shape in `rmap`, for `grind` hints.
func xalT18RecPredNames(rmap any) []string {
	if (rmap == nil) {
		return nil
	} else {
		return xalT18RecPredNamesLoop(mapKeys(rmap), rmap, nil)
	}
}

// Loop of xal-t18-rec-pred-names over registered shape names.
// local
func xalT18RecPredNamesLoop(ks any, rmap any, acc any) []string {
	if (ks == nil) {
		return reverse(acc)
	} else {
		sn := alHead(ks)
		h := alSub(sn, alLen(xalT15RecPfx()), alLen(sn))
		ri := alGet(rmap, sn)
		acc1 := alCons(alCat("aIsRec_", h), acc)
		acc2 := func() any { if alTruthy(xalT18RinfoRefinedP(ri)) { return alCons(alCat("aIsRecRef_", h), acc1) }; return acc1 }()
		return xalT18RecPredNamesLoop(alTail(ks), rmap, acc2)
	}
}

// Builds the full `grind [...]` argument list combining base T18 lemmas and active record predicates.
func xalT18GrindArgs(tenv any) string {
	rns := xalT18RecPredNames(xalTenvRmap(tenv))
	if (rns == nil) {
		return xalT18GrindBase()
	} else {
		return alCat(xalJoin(rns, ", "), ", ", xalT18GrindBase())
	}
}

// Builds the auto-discharge tactic string for `_h_reqN` and `_h_recN` binders.
func xalT18ReqTac(tenv any) string {
	return alCat("by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | ", "(grind [", xalT18GrindArgs(tenv), "]) | ", "(simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega)")
}

// True when a record shape info `#(sname closed fields)` carries at least one field refinement predicate.
func xalT18RinfoRefinedP(ri any) bool {
	if (ri == nil) {
		return nil
	} else {
		return xalT18FieldsRefinedP(alAt(ri, 2))
	}
}

// Loop of xal-t18-rinfo-refined-p over canonical field vectors.
// local
func xalT18FieldsRefinedP(fs any) bool {
	if (fs == nil) {
		return nil
	} else if (!(alAt(alHead(fs), 5) == nil)) {
		return true
	} else {
		return xalT18FieldsRefinedP(alTail(fs))
	}
}

// Translates an integer arithmetic expression over `binder` (an `Int` variable) into Lean `Int` syntax, or nil.
// local
func xalT18IntTerm(e any, binder any, bvar string, bkind AlSym) *string {
	if (numberp(e) && (!f64p(e))) {
		return xalLeanInt(e)
	} else if (alEq(e, binder) && alEq(bkind, alSym("int"))) {
		return bvar
	} else if (!(pairp(e) && alTruthy(xalProperListP(e)) && symbolp(alHead(e)))) {
		return nil
	} else {
		hd := alHead(e)
		args := alTail(e)
		n := xalProperListLen(alTail(e))
		if ((alEq(hd, alSym("string-length")) || alEq(hd, alSym("len"))) &&
			(n == 1) &&
			alEq(alHead(args), binder) &&
			alEq(bkind, alSym("str"))) {
			return alCat("(Int.ofNat (", bvar, ").length)")
		} else if (alEq(hd, alSym("-")) && (n == 1)) {
			a := xalT18IntTerm(alHead(args), binder, bvar, bkind)
			if (a == nil) {
				return nil
			} else {
				return alCat("(0 - ", a, ")")
			}
		} else if (alTruthy(member(hd, []any{alSym("+"), alSym("-"), alSym("*")})) && (n == 2)) {
			a := xalT18IntTerm(nth(0, args), binder, bvar, bkind)
			b := xalT18IntTerm(nth(1, args), binder, bvar, bkind)
			if ((a == nil) || (b == nil)) {
				return nil
			} else {
				return alCat("(", a, " ", alStr(hd), " ", b, ")")
			}
		} else if (alTruthy(member(hd, []any{alSym("/"), alSym("mod")})) &&
			(n == 2) &&
			numberp(nth(1, args)) &&
			(!(f64p(nth(1, args)))) &&
			(!(nth(1, args) == 0))) {
			a := xalT18IntTerm(nth(0, args), binder, bvar, bkind)
			if (a == nil) {
				return nil
			} else {
				return alCat("(", func() any { if alEq(hd, alSym("/")) { return "Int.fdiv" }; return "Int.fmod" }(), " ", a, " ", xalLeanInt(nth(1, args)), ")")
			}
		} else {
			return nil
		}
	}
}

// Translates a boolean refinement predicate over `binder` of kind `'int`, `'str`, or `'sym` into a Lean `Bool` expr.
func xalT18PredBool(p any, binder any, bvar string, bkind AlSym) *string {
	if alEq(p, true) {
		return "true"
	} else if (p == nil) {
		return "false"
	} else if (!(pairp(p) && alTruthy(xalProperListP(p)) && symbolp(alHead(p)))) {
		return nil
	} else {
		hd := alHead(p)
		args := alTail(p)
		n := xalProperListLen(alTail(p))
		if ((alEq(hd, alSym("and")) || alEq(hd, alSym("or"))) && (n >= 1)) {
			return xalT18PredBoolJoin(
				args,
				binder,
				bvar,
				bkind,
				func() any { if alEq(hd, alSym("and")) { return " && " }; return " || " }(),
				nil,
			)
		} else if (alEq(hd, alSym("not")) && (n == 1)) {
			r := xalT18PredBool(alHead(args), binder, bvar, bkind)
			if (r == nil) {
				return nil
			} else {
				return alCat("(!", r, ")")
			}
		} else if (alTruthy(member(hd, []any{alSym("<"), alSym("<="), alSym(">"), alSym(">="), alSym("=")})) &&
			(n == 2)) {
			a := xalT18IntTerm(nth(0, args), binder, bvar, bkind)
			b := xalT18IntTerm(nth(1, args), binder, bvar, bkind)
			op := func() any {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("<"):
					return "<"
				case alSym("<="):
					return "≤"
				case alSym(">"):
					return ">"
				case alSym(">="):
					return "≥"
				default:
					return "="
				}
			}()
			if ((a == nil) || (b == nil)) {
				return nil
			} else {
				return alCat("(decide (", a, " ", op, " ", b, "))")
			}
		} else if ((alEq(hd, alSym("eq")) || alEq(hd, alSym("equal"))) && (n == 2) && alEq(bkind, alSym("sym"))) {
			a := nth(0, args)
			b := nth(1, args)
			sn := func() any {
				if (alEq(a, binder) && (!(xalT12SymlitName(b) == nil))) {
					return xalT12SymlitName(b)
				} else if (alEq(b, binder) && (!(xalT12SymlitName(a) == nil))) {
					return xalT12SymlitName(a)
				} else {
					return nil
				}
			}()
			if (sn == nil) {
				return nil
			} else {
				return alCat("(decide (", bvar, " = AVal.sym ", xalLeanStr(sn), "))")
			}
		} else if (alEq(hd, alSym("equal")) && (n == 2) && alEq(bkind, alSym("str"))) {
			a := nth(0, args)
			b := nth(1, args)
			sv := func() any {
				if (alEq(a, binder) && stringp(b)) {
					return b
				} else if (alEq(b, binder) && stringp(a)) {
					return a
				} else {
					return nil
				}
			}()
			if (sv == nil) {
				return nil
			} else {
				return alCat("(decide (", bvar, " = ", xalLeanBytes(sv), "))")
			}
		} else {
			return nil
		}
	}
}

// Joins a non-empty list of boolean predicate expressions with `&&` or `||`.
// local
func xalT18PredBoolJoin(ps any, binder any, bvar string, bkind AlSym, op string, acc any) *string {
	if (ps == nil) {
		xs := reverse(acc)
		if (alTail(xs) == nil) {
			return alHead(xs)
		} else {
			return alCat("(", xalJoin(xs, op), ")")
		}
	} else {
		r := xalT18PredBool(alHead(ps), binder, bvar, bkind)
		if (r == nil) {
			return nil
		} else {
			return xalT18PredBoolJoin(alTail(ps), binder, bvar, bkind, op, alCons(r, acc))
		}
	}
}

// Maps a refined alias base type symbol to its `(pred-wrapper . bkind)` pair, or nil if unmodelled.
func xalT18BaseWrap(base any) any {
	if (!(symbolp(base) && (!(base == nil)))) {
		return nil
	} else {
		s := stringDowncase(alStr(base))
		if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
			return alCons("aFix61Pred", alSym("int"))
		} else if (alEqual(s, "int") || alEqual(s, "integer")) {
			return alCons("aIntPred", alSym("int"))
		} else if (alEqual(s, "str") || alEqual(s, "string")) {
			return alCons("aStrPred", alSym("str"))
		} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
			return alCons("aSymPred", alSym("sym"))
		} else {
			return nil
		}
	}
}

// Builds the Lean `AVal -> Bool` predicate term for `(base binder preds)` (nil if outside the modelled subset).
func xalT18ElemPredLean(base any, binder any, preds any) *string {
	bw := xalT18BaseWrap(base)
	if ((bw == nil) || (preds == nil)) {
		return nil
	} else {
		bvar := xalLeanVar(binder)
		body := xalT18PredBoolJoin(preds, binder, bvar, alTail(bw), " && ", nil)
		if (body == nil) {
			return nil
		} else {
			return alCat("(", alHead(bw), " (fun ", bvar, " => ", body, "))")
		}
	}
}

// Translates a T15 record field's refinement list over `__xal_fld` into a Lean `Bool` expression on `rd`, or `'bad`.
func xalT18RecFieldRefLean(base any, preds any, rd string) any {
	lp := xalT18ElemPredLean(base, alSym("__xal_fld"), preds)
	if (lp == nil) {
		return alSym("bad")
	} else {
		return alCat("(", lp, " ", rd, ")")
	}
}

// Recognizes the internal refined-container type marker `(__xal_t18_ctr ...)`.
func xalT18CtrTypeP(ty any) bool {
	return (pairp(ty) && alEq(alHead(ty), alSym("__xal_t18_ctr")))
}

// Recognizes an internal Wave-T18 contract form `(__xal_t18_all ...)` or `(__xal_t18_rec ...)`.
func xalT18ContractHeadP(hd any) bool {
	return (alEq(hd, alSym("__xal_t18_all")) || alEq(hd, alSym("__xal_t18_rec")))
}

// True when `ty` mentions any refined alias or inline refinement anywhere inside it.
func xalT18HasRefAnywhereP(ty any, amap any, tmap any, depth int64) bool {
	if (depth <= 0) {
		return true
	} else if (symbolp(ty) && (!(ty == nil))) {
		return (alHas(amap, ty) && alEq(alHead(alGet(amap, ty)), alSym("refine")))
	} else if (!(pairp(ty) && alTruthy(xalProperListP(ty)))) {
		return nil
	} else if alEq(alHead(ty), alSym("quote")) {
		return nil
	} else if alTruthy(xalT12RefineFormP(ty, tmap)) {
		return true
	} else {
		return xalT18HasRefListP(alTail(ty), amap, tmap, alWrap((depth - 1)))
	}
}

// Loop of xal-t18-has-ref-anywhere-p across a list of type arguments.
// local
func xalT18HasRefListP(xs any, amap any, tmap any, depth int64) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT18HasRefAnywhereP(alHead(xs), amap, tmap, depth)) {
		return true
	} else {
		return xalT18HasRefListP(alTail(xs), amap, tmap, depth)
	}
}

// Maps an unrefined map key type symbol to its supported internal kind (`'str`, `'sym`, `'int`), or nil.
// local
func xalT18MapKeyKind(kty any) any {
	if (!(symbolp(kty) && (!(kty == nil)))) {
		return nil
	} else {
		s := stringDowncase(alStr(kty))
		if (alEqual(s, "str") || alEqual(s, "string")) {
			return alSym("str")
		} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
			return alSym("sym")
		} else if (alEqual(s, "i64") || alEqual(s, "fixnum") || alEqual(s, "int") || alEqual(s, "integer")) {
			return alSym("int")
		} else {
			return nil
		}
	}
}

// True when `hs` is a built-in container or compound type head where an unmodelled nested refinement must fail closed.
func xalT18CompoundCtrHeadP(hs string) bool {
	return (!(member(
		hs,
		[]any{"list", "vec", "vector", "pvec", "map", "pair", "tuple", "or", "pid", "future"},
	) == nil))
}

// Resolves a refined-element container type `(list R)` / `(vec R)` / `(pvec R)` / `(map K R)` into
// `(vec 'ok new-type fact)`, `(vec 'none)` when `ty` is not a refined container, or `(vec nil err-msg)`
// when `ty` uses an unmodelled nested/key/inline refined container shape (fail closed).
func xalT18RwContainer(ty any, subject any, amap any, tmap any) []any {
	if (!(pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty)))) {
		return []any{alSym("none")}
	} else {
		hs := xalUnbangTypeStr(alHead(ty))
		args := alTail(ty)
		n := xalProperListLen(args)
		if ((alEqual(hs, "list") || alEqual(hs, "vec") || alEqual(hs, "vector") || alEqual(hs, "pvec")) &&
			(n == 1)) {
			elem := alHead(args)
			ck := func() any {
				if alEqual(hs, "list") {
					return alSym("list")
				} else if alEqual(hs, "pvec") {
					return alSym("pvec")
				} else {
					return alSym("vec")
				}
			}()
			return xalT18RwCtrElem(ty, ck, nil, elem, subject, amap, tmap)
		} else if (alEqual(hs, "map") && (n == 2)) {
			kty := nth(0, args)
			vty := nth(1, args)
			if alTruthy(xalT18HasRefAnywhereP(kty, amap, tmap, 16)) {
				return []any{
					nil,
					alCat("Lean verify error: refined map key type in ", formatSexp(ty), " is not modelled; only map value refinements are supported"),
				}
			} else if (!(alTruthy(xalT18HasRefAnywhereP(vty, amap, tmap, 16)))) {
				return []any{alSym("none")}
			} else if (xalT18MapKeyKind(kty) == nil) {
				return []any{
					nil,
					alCat("Lean verify error: map key type ", formatSexp(kty), " in refined map ", formatSexp(ty), " is not modelled"),
				}
			} else {
				return xalT18RwCtrElem(ty, alSym("map"), kty, vty, subject, amap, tmap)
			}
		} else if ((alTruthy(xalT18CompoundCtrHeadP(hs)) || alEqual(hs, "?")) &&
			alTruthy(xalT18HasRefAnywhereP(ty, amap, tmap, 16))) {
			return []any{
				nil,
				alCat("Lean verify error: refined alias nested inside ", formatSexp(ty), " is not modelled; only top-level (list R), (vec R), (pvec R), and (map K R) are supported"),
			}
		} else {
			return []any{alSym("none")}
		}
	}
}

// Validates and lowers the refined element type `elem` of container kind `ck` (`list`/`vec`/`pvec`/`map`).
// local
func xalT18RwCtrElem(ty any, ck any, kty any, elem any, subject any, amap any, tmap any) []any {
	if (!(alTruthy(xalT18HasRefAnywhereP(elem, amap, tmap, 16)))) {
		return []any{alSym("none")}
	} else if alTruthy(xalT12RefineFormP(elem, tmap)) {
		return []any{
			nil,
			alCat("Type error: inline refinement inside container ", formatSexp(ty), " is not allowed; declare a (type ...) alias"),
		}
	} else if (!(symbolp(elem) &&
		(!(elem == nil)) &&
		alHas(amap, elem) &&
		alEq(alHead(alGet(amap, elem)), alSym("refine")))) {
		return []any{
			nil,
			alCat("Lean verify error: nested refined container ", formatSexp(ty), " is not modelled; only single-level refined containers are supported"),
		}
	} else {
		al := alGet(amap, elem)
		res := xalT12ResolveRefine(alTail(al), amap, tmap, alPut(map[any]any{}, elem, true), 32)
		if (alHead(res) == nil) {
			return []any{nil, alTail(res)}
		} else {
			base := alHead(alTail(res))
			binder := alHead(alTail(alTail(al)))
			preds := alTail(alTail(res))
			lp := xalT18ElemPredLean(base, binder, preds)
			if (xalT18BaseWrap(base) == nil) {
				return []any{
					nil,
					alCat("Lean verify error: refined container element base type ", alStr(base), " in ", formatSexp(ty), " is not modelled"),
				}
			} else if (lp == nil) {
				return []any{
					nil,
					alCat("Lean verify error: refinement predicate on ", alStr(elem), " inside container ", formatSexp(ty), " is outside the modelled subset"),
				}
			} else {
				nty := func() any { if alEq(ck, alSym("map")) { return []any{alSym("__xal_t18_ctr"), alSym("map"), kty, base, binder, preds} }; return []any{alSym("__xal_t18_ctr"), ck, base, binder, preds} }()
				fact := []any{alSym("__xal_t18_all"), []any{alSym("quote"), []any{ck, base, binder, preds}}, subject}
				return []any{alSym("ok"), nty, fact}
			}
		}
	}
}

// Rejects any refined container appearing in a struct or ADT field type (only function boundaries are modelled).
func xalT18CheckFieldCtr(ty any, amap any, tmap any) *string {
	if (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		alTruthy(xalT18CompoundCtrHeadP(xalUnbangTypeStr(alHead(ty)))) &&
		alTruthy(xalT18HasRefAnywhereP(ty, amap, tmap, 16))) {
		return alCat("Lean verify error: refined container ", formatSexp(ty), " is only modelled at function parameter and return boundaries")
	} else {
		panic("non-exhaustive")
	}
}

// Resolves an internal `(__xal_t18_ctr ...)` marker into its internal typed kind descriptor.
func xalT18CtrKind(ty any) any {
	ck := nth(1, ty)
	isMap := alEq(ck, alSym("map"))
	kty := func() any { if alTruthy(isMap) { return nth(2, ty) }; return nil }()
	base := func() any { if alTruthy(isMap) { return nth(3, ty) }; return nth(2, ty) }()
	binder := func() any { if alTruthy(isMap) { return nth(4, ty) }; return nth(3, ty) }()
	preds := func() any { if alTruthy(isMap) { return nth(5, ty) }; return nth(4, ty) }()
	bw := xalT18BaseWrap(base)
	lp := xalT18ElemPredLean(base, binder, preds)
	if ((bw == nil) || (lp == nil)) {
		return nil
	} else {
		ek := alTail(bw)
		if alEq(ck, alSym("list")) {
			return []any{alSym("rlist"), ek, base, binder, preds, lp}
		} else if alEq(ck, alSym("vec")) {
			return []any{alSym("rvec"), ek, base, binder, preds, lp}
		} else if alEq(ck, alSym("pvec")) {
			return []any{alSym("rpvec"), ek, base, binder, preds, lp}
		} else if alEq(ck, alSym("map")) {
			kk := xalT18MapKeyKind(kty)
			if (kk == nil) {
				return nil
			} else {
				return []any{alSym("rmap"), kk, ek, base, binder, preds, lp}
			}
		} else {
			return nil
		}
	}
}

// True when `k` is one of the Wave-T18 AVal-backed container or record kinds.
func xalT18AvalKindP(k any) bool {
	return (pairp(k) &&
		alTruthy(member(
			alHead(k),
			[]any{alSym("rlist"), alSym("rvec"), alSym("rpvec"), alSym("rmap"), alSym("rec")},
		)))
}

// Boundary compatibility for Wave-T18 kinds: same container tag and scalar element/key kind (Lean proves pred entailment).
func xalT18KindFlowOkP(actual any, expected any) bool {
	return (pairp(actual) &&
		pairp(expected) &&
		alEq(alHead(actual), alHead(expected)) &&
		alTruthy(func() any {
			if alTruthy(member(alHead(actual), []any{alSym("rlist"), alSym("rvec"), alSym("rpvec")})) {
				return alEqual(alHead(alTail(actual)), alHead(alTail(expected)))
			} else if alEq(alHead(actual), alSym("rmap")) {
				return (alEqual(nth(1, actual), nth(1, expected)) && alEqual(nth(2, actual), nth(2, expected)))
			} else if alEq(alHead(actual), alSym("rec")) {
				return alEqual(alHead(alTail(actual)), alHead(alTail(expected)))
			} else {
				return nil
			}
		}()))
}

// Maps an internal `(__xal_t18_ctr ...)` type to its shallow AVal runtime guard predicate name.
func xalT18CtrAvalPred(ty any) string {
	ck := nth(1, ty)
	if alEq(ck, alSym("list")) {
		return "aIsList"
	} else if alEq(ck, alSym("pvec")) {
		return "aIsPvec"
	} else if alEq(ck, alSym("map")) {
		return "aIsMap"
	} else {
		return "aIsVec"
	}
}

// Translates `(__xal_t18_all '(ck base binder preds) subj)` into a Lean `Prop` (`aAll* P subj = true`).
func xalT18AllProp(args any, vt any, tsigs any, tenv any) *string {
	if (!((xalProperListLen(args) == 2) &&
		pairp(nth(0, args)) &&
		alEq(alHead(nth(0, args)), alSym("quote")) &&
		pairp(alTail(nth(0, args))) &&
		(xalProperListLen(alHead(alTail(nth(0, args)))) == 4))) {
		return nil
	} else {
		meta := alHead(alTail(nth(0, args)))
		ck := nth(0, meta)
		base := nth(1, meta)
		binder := nth(2, meta)
		preds := nth(3, meta)
		subj := nth(1, args)
		lp := xalT18ElemPredLean(base, binder, preds)
		rs := xalContractTerm(subj, vt, tsigs, tenv, nil)
		qfn := func() any {
			if alEq(ck, alSym("list")) {
				return "aAllList"
			} else if alEq(ck, alSym("vec")) {
				return "aAllVec"
			} else if alEq(ck, alSym("pvec")) {
				return "aAllPvec"
			} else if alEq(ck, alSym("map")) {
				return "aAllMapVals"
			} else {
				return nil
			}
		}()
		if ((lp == nil) || (rs == nil) || (qfn == nil)) {
			return nil
		} else {
			return alCat("(", qfn, " ", lp, " ", alTail(rs), " = true)")
		}
	}
}

// Translates `(__xal_t18_rec 'sname subj)` into a Lean `Prop` (`aIsRecRef_<h> subj = true` or `aIsRec_<h> subj = true`).
func xalT18RecProp(args any, vt any, tsigs any, tenv any) *string {
	if (!((xalProperListLen(args) == 2) &&
		pairp(nth(0, args)) &&
		alEq(alHead(nth(0, args)), alSym("quote")) &&
		pairp(alTail(nth(0, args))) &&
		symbolp(alHead(alTail(nth(0, args)))))) {
		return nil
	} else {
		snSym := alHead(alTail(nth(0, args)))
		subj := nth(1, args)
		sn := stringDowncase(alStr(snSym))
		rmap := xalTenvRmap(tenv)
		ri := func() any { if (rmap == nil) { return nil }; return alMapGetOr(rmap, sn, nil) }()
		rs := xalContractTerm(subj, vt, tsigs, tenv, nil)
		if ((ri == nil) || (rs == nil) || (!alTruthy(xalT15RecSymOkP(sn)))) {
			return nil
		} else {
			h := alSub(sn, alLen(xalT15RecPfx()), alLen(sn))
			pfx := func() any { if alTruthy(xalT18RinfoRefinedP(ri)) { return "aIsRecRef_" }; return "aIsRec_" }()
			return alCat("(", pfx, h, " ", alTail(rs), " = true)")
		}
	}
}

// Marks `sym` as a known non-null refined list in `vt` (key 17).
func xalT18VtMarkNonnull(vt any, sym any) any {
	if symbolp(sym) {
		return alPut(vt, 17, alPut(alMapGetOr(vt, 17, map[any]any{}), sym, true))
	} else {
		return vt
	}
}

// True when `sym` is statically known non-null in `vt` (either key 17 or minimum length >= 1).
func xalT18VtNonnullP(vt any, sym any) bool {
	return (symbolp(sym) &&
		(alHas(alMapGetOr(vt, 17, map[any]any{}), sym) ||
			alTruthy(func() any {
				ml := xalVtGetVlenMin(vt, sym)
				return ((!(ml == nil)) && (ml >= 1))
			}())))
}

// Records that map/record `msym` is statically known to contain key `kexpr` in `vt` (key 18).
func xalT18VtMarkHas(vt any, msym any, kexpr any) any {
	if symbolp(msym) {
		return alPut(vt, 18, alCons(alCons(msym, kexpr), alMapGetOr(vt, 18, nil)))
	} else {
		return vt
	}
}

// True when `(has msym kexpr)` is recorded in `vt` (key 18).
func xalT18VtHasP(vt any, msym any, kexpr any) bool {
	return (symbolp(msym) && alTruthy(xalT18HasListP(alMapGetOr(vt, 18, nil), msym, kexpr)))
}

// Scans recorded `(map-sym . key-expr)` presence pairs.
// local
func xalT18HasListP(xs any, msym any, kexpr any) bool {
	if (xs == nil) {
		return nil
	} else if (alEq(alHead(alHead(xs)), msym) && alEqual(alTail(alHead(xs)), kexpr)) {
		return true
	} else {
		return xalT18HasListP(alTail(xs), msym, kexpr)
	}
}

// Clears Wave-T18 non-null and key-presence facts referencing `sym` when `sym` is rebound.
func xalT18VtClear(vt any, sym any) any {
	m17 := alMapGetOr(vt, 17, map[any]any{})
	l18 := alMapGetOr(vt, 18, nil)
	vt1 := func() any { if alHas(m17, sym) { return alPut(vt, 17, alDel(m17, sym)) }; return vt }()
	if (l18 == nil) {
		return vt1
	} else {
		return alPut(vt1, 18, xalT18DropHas(l18, sym, nil))
	}
}

// Drops any key-presence pair whose map or key mentions `sym`.
// local
func xalT18DropHas(xs any, sym any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		p := alHead(xs)
		return xalT18DropHas(
			alTail(xs),
			sym,
			func() any { if (alEq(alHead(p), sym) || alEq(alTail(p), sym)) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// True when any parameter type in `ptypes` is a refined `(map sym R)` container.
// local
func xalT18HasSymRmapP(ptypes any) bool {
	if (!pairp(ptypes)) {
		return nil
	} else if (alTruthy(xalT18CtrTypeP(alHead(ptypes))) &&
		alEq(nth(1, alHead(ptypes)), alSym("map")) &&
		alEq(xalT18MapKeyKind(nth(2, alHead(ptypes))), alSym("sym"))) {
		return true
	} else {
		return xalT18HasSymRmapP(alTail(ptypes))
	}
}

// Collects `(param . pred-name)` pairs for unrefined record parameters and `sym` keys of refined sym-maps.
func xalT18RecParamFacts(params any, ptypes any, rmap any, acc any) any {
	return xalT18RecParamFactsIn(params, ptypes, rmap, xalT18HasSymRmapP(ptypes), acc)
}

// Loop of xal-t18-rec-param-facts over parallel parameter name and type lists.
// local
func xalT18RecParamFactsIn(params any, ptypes any, rmap any, needSym bool, acc any) any {
	if ((params == nil) || (ptypes == nil)) {
		return reverse(acc)
	} else {
		p := alHead(params)
		pt := alHead(ptypes)
		sn := func() any { if (symbolp(pt) && (!(pt == nil))) { return stringDowncase(alStr(pt)) }; return "" }()
		ri := func() any { if ((!(rmap == nil)) && alTruthy(xalT15RecSymOkP(sn))) { return alMapGetOr(rmap, sn, nil) }; return nil }()
		isSym := alAnd(needSym, func() any { return (alEqual(sn, "sym") || alEqual(sn, "symbol")) })
		return xalT18RecParamFactsIn(
			alTail(params),
			alTail(ptypes),
			rmap,
			needSym,
			func() any {
				if ((!(ri == nil)) && (!alTruthy(xalT18RinfoRefinedP(ri)))) {
					return alCons(alCons(p, alCat("aIsRec_", alSub(sn, alLen(xalT15RecPfx()), alLen(sn)))), acc)
				} else if alTruthy(isSym) {
					return alCons(alCons(p, "aIsSym"), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Emits a `@[simp, grind =] private theorem __xal_inv_<lname>` recording the return invariant of a record/refined-container helper.
func xalT18EmitInvTheorem(lname string, params any, pkinds any, ptypes any, retTy any, retK any, vfacts any, rfacts any, reqs any, vt0 any, tsigs any, tenv any, hasReqs any, singleInvSpec any) string {
	invPropFn := xalT18RetInvProp(retK, "X", xalTenvRmap(tenv))
	if (invPropFn == nil) {
		return ""
	} else {
		rparams := xalContractReqParams(reqs, 0, vt0, tsigs, tenv, nil)
		if (alHead(rparams) == nil) {
			return ""
		} else {
			tpstr := xalFmtTypedParamsLoop(params, pkinds, nil)
			vlstrs := xalVlenSpecBinders(vfacts, 0, nil)
			rcstrs := xalT18RecSpecBinders(rfacts, 0, nil)
			fixstrs := func() any { if alTruthy(xalT18NeedsFix61P(ptypes, retTy, xalTenvRmap(tenv))) { return xalFix61SpecBinders(params, ptypes, 0, nil) }; return nil }()
			rstrs := xalAppendFast(vlstrs, xalAppendFast(rcstrs, xalAppendFast(alTail(rparams), fixstrs)))
			allBinders := func() any {
				if (rstrs == nil) {
					return tpstr
				} else if (alLen(tpstr) == 0) {
					return xalJoin(rstrs, " ")
				} else {
					return alCat(tpstr, " ", xalJoin(rstrs, " "))
				}
			}()
			pnames := xalFmtParamNames(params, nil)
			vlnames := xalVlenArgNames(vfacts, 0, nil)
			rcnames := xalT18RecArgNames(rfacts, 0, nil)
			reqnames := func() any { if alTruthy(hasReqs) { return xalRecReqNames(reqs, 0, nil) }; return nil }()
			rnames := xalJoin(xalAppendFast(vlnames, xalAppendFast(rcnames, reqnames)), " ")
			callArgs := func() any {
				if ((alLen(pnames) == 0) && (alLen(rnames) == 0)) {
					return ""
				} else if (alLen(pnames) == 0) {
					return rnames
				} else if (alLen(rnames) == 0) {
					return pnames
				} else {
					return alCat(pnames, " ", rnames)
				}
			}()
			callRhs := func() any { if (alLen(callArgs) == 0) { return alCat(lname, "_typed") }; return alCat(lname, "_typed ", callArgs) }()
			specRhs := func() any { if (alLen(callArgs) == 0) { return alCat(lname, "_spec") }; return alCat(lname, "_spec ", callArgs) }()
			prop := xalT18RetInvProp(retK, callRhs, xalTenvRmap(tenv))
			sigBinders := func() any { if (alLen(allBinders) == 0) { return "" }; return alCat(" ", allBinders) }()
			gargs := xalT18GrindArgs(tenv)
			if ((prop == nil) || (!(fixstrs == nil))) {
				return ""
			} else if alTruthy(singleInvSpec) {
				return alCat("@[simp, grind =] private theorem __xal_inv_", lname, sigBinders, " :\n", "    ", prop, " :=\n", "  ", specRhs, "\n\n")
			} else {
				return alCat("set_option linter.unusedSimpArgs false in\n", "@[simp, grind =] private theorem __xal_inv_", lname, sigBinders, " :\n", "    ", prop, " := by\n", "  (try unfold ", lname, "_typed at *); first | rfl | decide | (simp_all; done) | (try grind [", gargs, "])\n\n")
			}
		}
	}
}

// Emits auto-discharged `(_h_recN : aIsRec_<h> p = true := by ...)` binders on `_typed` definitions.
func xalT18RecTypedBinders(rfacts any, idx any, tenv any, acc any) any {
	if (rfacts == nil) {
		return reverse(acc)
	} else {
		rf := alHead(rfacts)
		lv := xalLeanVar(alHead(rf))
		pn := alTail(rf)
		return xalT18RecTypedBinders(
			alTail(rfacts),
			alWrap((idx + 1)),
			tenv,
			alCons(alCat("(_h_rec", alStr(idx), " : ", pn, " ", lv, " = true := ", xalT18ReqTac(tenv), ")"), acc),
		)
	}
}

// Emits `(_h_recN : aIsRec_<h> p = true)` hypothesis binders on `_spec` and `__xal_inv_*` theorems.
func xalT18RecSpecBinders(rfacts any, idx any, acc any) any {
	if (rfacts == nil) {
		return reverse(acc)
	} else {
		rf := alHead(rfacts)
		lv := xalLeanVar(alHead(rf))
		pn := alTail(rf)
		return xalT18RecSpecBinders(
			alTail(rfacts),
			alWrap((idx + 1)),
			alCons(alCat("(_h_rec", alStr(idx), " : ", pn, " ", lv, " = true)"), acc),
		)
	}
}

// Generates ordered `_h_rec0`, `_h_rec1`, ... hypothesis names forwarded to `_typed`.
func xalT18RecArgNames(rfacts any, idx any, acc any) any {
	if (rfacts == nil) {
		return reverse(acc)
	} else {
		return xalT18RecArgNames(alTail(rfacts), alWrap((idx + 1)), alCons(alCat("_h_rec", alStr(idx)), acc))
	}
}

// Returns the invariant `Prop` string for a record or refined-container return value `call-rhs`, or nil.
func xalT18RetInvProp(retK any, callRhs string, rmap any) *string {
	if (!pairp(retK)) {
		return nil
	} else if alEq(alHead(retK), alSym("rec")) {
		sn := alHead(alTail(retK))
		ri := func() any { if (rmap == nil) { return nil }; return alMapGetOr(rmap, sn, nil) }()
		if (ri == nil) {
			return nil
		} else {
			return alCat(func() any { if alTruthy(xalT18RinfoRefinedP(ri)) { return "aIsRecRef_" }; return "aIsRec_" }(), alSub(sn, alLen(xalT15RecPfx()), alLen(sn)), " (", callRhs, ") = true")
		}
	} else if alEq(alHead(retK), alSym("rlist")) {
		return alCat("aAllList ", nth(5, retK), " (", callRhs, ") = true")
	} else if alEq(alHead(retK), alSym("rvec")) {
		return alCat("aAllVec ", nth(5, retK), " (", callRhs, ") = true")
	} else if alEq(alHead(retK), alSym("rpvec")) {
		return alCat("aAllPvec ", nth(5, retK), " (", callRhs, ") = true")
	} else if alEq(alHead(retK), alSym("rmap")) {
		return alCat("aAllMapVals ", nth(6, retK), " (", callRhs, ") = true")
	} else {
		return nil
	}
}

// True when any parameter or return type is a record or refined container needing fix61 bounds on `i64` params.
func xalT18NeedsFix61P(ptypes any, retTy any, rmap any) bool {
	return (alTruthy(xalT18TyRecOrCtrP(retTy, rmap)) || alTruthy(xalT18AnyRecOrCtrP(ptypes, rmap)))
}

// True when one type is a record shape or refined-container marker.
// local
func xalT18TyRecOrCtrP(ty any, rmap any) bool {
	return (alTruthy(xalT18CtrTypeP(ty)) ||
		(symbolp(ty) &&
			(!(ty == nil)) &&
			alTruthy(xalT15RecSymOkP(stringDowncase(alStr(ty)))) &&
			(!(rmap == nil)) &&
			alHas(rmap, stringDowncase(alStr(ty)))))
}

// Loop of xal-t18-ty-rec-or-ctr-p across a list of types.
// local
func xalT18AnyRecOrCtrP(tys any, rmap any) bool {
	if (!pairp(tys)) {
		return nil
	} else if alTruthy(xalT18TyRecOrCtrP(alHead(tys), rmap)) {
		return true
	} else {
		return xalT18AnyRecOrCtrP(alTail(tys), rmap)
	}
}

// Seeds purity lexical bindings with key-size 1 for runtime-guarded exact scalar parameters (`str`, `sym`, `i64`, `int`).
func xalT18PureAddTypedParams(params any, ptypes any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		p := alHead(params)
		pt := func() any { if pairp(ptypes) { return alHead(ptypes) }; return nil }()
		s := func() any { if (symbolp(pt) && (!(pt == nil))) { return stringDowncase(alStr(pt)) }; return "" }()
		v := func() any { if alTruthy(member(s, []any{"str", "string", "sym", "symbol", "i64", "fixnum", "int", "integer"})) { return 1 }; return true }()
		return xalT18PureAddTypedParams(
			alTail(params),
			func() any { if pairp(ptypes) { return alTail(ptypes) }; return nil }(),
			alPut(acc, p, v),
		)
	}
}

// True when any defun in the program uses a refined record or refined-element container (for forgery audits).
func xalT18HasRefinedTypesP(defuns any, rmap any) bool {
	if (defuns == nil) {
		return nil
	} else if alTruthy(func() any {
		d := alHead(defuns)
		return alOr(
			xalT18TyRefinedP(alAt(d, 4), rmap),
			func() any {
				return xalT18AnyRefinedP(alAt(d, 3), rmap)
			},
		)
	}()) {
		return true
	} else {
		return xalT18HasRefinedTypesP(alTail(defuns), rmap)
	}
}

// True when `ty` is a refined-element container or a refined-field record shape.
// local
func xalT18TyRefinedP(ty any, rmap any) bool {
	return (alTruthy(xalT18CtrTypeP(ty)) ||
		(symbolp(ty) &&
			(!(ty == nil)) &&
			alTruthy(xalT15RecSymOkP(stringDowncase(alStr(ty)))) &&
			(!(rmap == nil)) &&
			alTruthy(xalT18RinfoRefinedP(alMapGetOr(rmap, stringDowncase(alStr(ty)), nil)))))
}

// Loop of xal-t18-ty-refined-p over a list of types.
// local
func xalT18AnyRefinedP(tys any, rmap any) bool {
	if (!pairp(tys)) {
		return nil
	} else if alTruthy(xalT18TyRefinedP(alHead(tys), rmap)) {
		return true
	} else {
		return xalT18AnyRefinedP(alTail(tys), rmap)
	}
}

// Boxes a typed Lean expression `s` of kind `k` into an `AVal` term, or nil if unboxable.
func xalT18Box(k any, s string) *string {
	bk := xalStripUtd(k)
	if alEq(bk, alSym("int")) {
		return alCat("(AVal.int ", s, ")")
	} else if alEq(bk, alSym("str")) {
		return alCat("(AVal.str ", s, ")")
	} else if (alEq(bk, alSym("bool")) || alEq(bk, alSym("tbool"))) {
		return alCat("(aBool ", s, ")")
	} else if (alTruthy(xalT12SymishP(bk)) || alTruthy(xalT18AvalKindP(bk)) || alEq(bk, alSym("aval"))) {
		return s
	} else if alTruthy(xalOptKindP(bk)) {
		inner := xalT18Box(alHead(alTail(bk)), "__xal_ov")
		if (inner == nil) {
			return nil
		} else {
			return alCat("(match ", s, " with | none => AVal.nil | some __xal_ov => ", inner, ")")
		}
	} else {
		return nil
	}
}

// Unboxes an `AVal` term `s` into kind `k`, returning `(cons k lean-str)` or nil.
func xalT18Unbox(k any, s string) any {
	if alEq(k, alSym("int")) {
		return alCons(alSym("int"), alCat("(aUnboxInt ", s, ")"))
	} else if alEq(k, alSym("str")) {
		return alCons(alSym("str"), alCat("(aUnboxStr ", s, ")"))
	} else if alEq(k, alSym("bool")) {
		return alCons(alSym("tbool"), alCat("(aUnboxBool ", s, ")"))
	} else if (alTruthy(xalT12SymishP(k)) || alTruthy(xalT18AvalKindP(k))) {
		return alCons(k, s)
	} else if alTruthy(xalOptKindP(k)) {
		in := xalT18Unbox(alHead(alTail(k)), "__xal_ov")
		if (in == nil) {
			return nil
		} else {
			return alCons(k, alCat("(match ", s, " with | AVal.nil => none | __xal_ov => some ", alTail(in), ")"))
		}
	} else {
		return nil
	}
}

// Translates a subexpression via either `xal-typed-expr` (`in-c` nil) or `xal-contract-term` (`in-c` t).
// local
func xalT18Sub(e any, vt any, tsigs any, tenv any, ek any, inC bool) any {
	if alTruthy(inC) {
		return xalContractTerm(e, vt, tsigs, tenv, ek)
	} else {
		return xalTypedExpr(e, vt, tsigs, tenv, nil, ek)
	}
}

// Accepts only runtime-validated kinds (never unvalidated `(utd . K)` or truthiness-only `'tbool`).
// local
func xalT18ExactKindOkP(actual any, expected any) bool {
	return ((!alTruthy(xalUtdP(actual))) &&
		(!(alEq(actual, alSym("tbool")))) &&
		(alEqual(actual, expected) ||
			alTruthy(xalT12SymsetFlowOkP(actual, expected)) ||
			alTruthy(xalT18KindFlowOkP(actual, expected))))
}

// Translates and boxes a list of elements at kind `ek`.
// local
func xalT18BoxList(xs any, ek any, vt any, tsigs any, tenv any, inC bool, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		r := xalT18Sub(alHead(xs), vt, tsigs, tenv, ek, inC)
		if ((r == nil) || (!(alTruthy(xalT18ExactKindOkP(alHead(r), ek))))) {
			return alCons(nil, nil)
		} else {
			bx := xalT18Box(alHead(r), alTail(r))
			if (bx == nil) {
				return alCons(nil, nil)
			} else {
				return xalT18BoxList(alTail(xs), ek, vt, tsigs, tenv, inC, alCons(bx, acc))
			}
		}
	}
}

// Translates a `(map k1 v1 ...)` literal for a refined `(rmap kk ek ...)` type using `aMapPutChecked`.
// local
func xalT18RmapLit(xs any, kk any, ek any, lp string, vt any, tsigs any, tenv any, inC bool, acc string) *string {
	if (xs == nil) {
		return acc
	} else if (alTail(xs) == nil) {
		return nil
	} else {
		rk := xalT18Sub(alHead(xs), vt, tsigs, tenv, kk, inC)
		rv := xalT18Sub(alHead(alTail(xs)), vt, tsigs, tenv, ek, inC)
		if ((rk == nil) ||
			(rv == nil) ||
			(!(alTruthy(xalT18ExactKindOkP(alHead(rk), kk)))) ||
			(!(alTruthy(xalT18ExactKindOkP(alHead(rv), ek))))) {
			return nil
		} else {
			bk := xalT18Box(alHead(rk), alTail(rk))
			bv := xalT18Box(alHead(rv), alTail(rv))
			if ((bk == nil) || (bv == nil)) {
				return nil
			} else {
				return xalT18RmapLit(
					alTail(alTail(xs)),
					kk,
					ek,
					lp,
					vt,
					tsigs,
					tenv,
					inC,
					alCat("(aMapPutChecked ", lp, " ", acc, " ", bk, " ", bv, ")"),
				)
			}
		}
	}
}

// Translates a `(map ':k1 v1 ...)` literal for a record `(rec sname)` type using `aMapPut`.
// local
func xalT18RecLit(xs any, ri any, vt any, tsigs any, tenv any, inC bool, acc string) *string {
	if (xs == nil) {
		return acc
	} else if (alTail(xs) == nil) {
		return nil
	} else {
		kstr := xalT15LitKey(alHead(xs))
		if (kstr == nil) {
			return nil
		} else {
			f := xalT18FindField(alAt(ri, 2), kstr)
			fk := func() any { if (f == nil) { return nil }; return xalTypeKind(alAt(f, 2), xalTenvSmap(tenv), xalTenvDmap(tenv)) }()
			rv := xalT18Sub(alHead(alTail(xs)), vt, tsigs, tenv, fk, inC)
			if ((rv == nil) || ((!(fk == nil)) && (!(alTruthy(xalT18ExactKindOkP(alHead(rv), fk)))))) {
				return nil
			} else {
				bv := xalT18Box(alHead(rv), alTail(rv))
				if (bv == nil) {
					return nil
				} else {
					return xalT18RecLit(
						alTail(alTail(xs)),
						ri,
						vt,
						tsigs,
						tenv,
						inC,
						alCat("(aMapPut ", acc, " (AVal.sym ", xalLeanStr(kstr), ") ", bv, ")"),
					)
				}
			}
		}
	}
}

// Looks up canonical record field info by lowercased keyword key string.
// local
func xalT18FindField(fs any, k string) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alAt(alHead(fs), 0), k) {
		return alHead(fs)
	} else {
		return xalT18FindField(alTail(fs), k)
	}
}

// Translates record operations (`get`, `get-or`, `has`, `put`, `del`, `len`) on a record receiver `r0` of kind `(rec sname)`.
// local
func xalT18RecOp(hd any, args any, len_2 any, r0 any, vt any, tsigs any, tenv any, propCtx any, inC bool) any {
	sn := alHead(alTail(alHead(r0)))
	rmap := xalTenvRmap(tenv)
	ri := func() any { if (rmap == nil) { return nil }; return alMapGetOr(rmap, sn, nil) }()
	if (ri == nil) {
		return nil
	} else if ((alEq(hd, alSym("len")) || alEq(hd, alSym("map-len"))) && (len_2 == 1)) {
		if alTruthy(alAt(ri, 1)) {
			return alCons(alSym("int"), alCat("(Int.ofNat (aMapLenN ", alTail(r0), "))"))
		} else {
			return nil
		}
	} else if (len_2 < 2) {
		return nil
	} else {
		kstr := xalT15LitKey(nth(1, args))
		f := func() any { if (kstr == nil) { return nil }; return xalT18FindField(alAt(ri, 2), kstr) }()
		if (f == nil) {
			return nil
		} else {
			lk := alCat("(AVal.sym ", xalLeanStr(kstr), ")")
			fk := xalTypeKind(alAt(f, 2), xalTenvSmap(tenv), xalTenvDmap(tenv))
			req := alAt(f, 1)
			if ((alEq(hd, alSym("has")) || alEq(hd, alSym("map-has"))) && (len_2 == 2)) {
				em := alCat("(aMapHasB ", alTail(r0), " ", lk, ")")
				return alCons(alSym("bool"), func() any { if alTruthy(propCtx) { return alCat(em, " = true") }; return em }())
			} else if ((alEq(hd, alSym("get")) || alEq(hd, alSym("map-get"))) && (len_2 == 2) && (!(fk == nil))) {
				rd := alCat("(aMapGet ", alTail(r0), " ", lk, ")")
				if (alTruthy(req) ||
					(symbolp(nth(0, args)) && alTruthy(xalT18VtHasP(vt, nth(0, args), nth(1, args))))) {
					return xalT18Unbox(fk, rd)
				} else if (alEq(fk, alSym("int")) || alEq(fk, alSym("str")) || alTruthy(xalT12SymishP(fk))) {
					ub := xalT18Unbox(fk, rd)
					if (ub == nil) {
						return nil
					} else {
						return alCons([]any{alSym("opt"), fk}, alCat("(if aMapHasB ", alTail(r0), " ", lk, " then some ", alTail(ub), " else none)"))
					}
				} else {
					return nil
				}
			} else if ((alEq(hd, alSym("get-or")) || alEq(hd, alSym("map-get-or"))) && (len_2 == 3) && (!(fk == nil))) {
				rd := xalT18Sub(nth(2, args), vt, tsigs, tenv, fk, inC)
				if ((rd == nil) || (!(alTruthy(xalT18ExactKindOkP(alHead(rd), fk))))) {
					return nil
				} else {
					bd := xalT18Box(alHead(rd), alTail(rd))
					if (bd == nil) {
						return nil
					} else {
						return xalT18Unbox(fk, alCat("(aMapGetOr ", alTail(r0), " ", lk, " ", bd, ")"))
					}
				}
			} else if ((alEq(hd, alSym("put")) || alEq(hd, alSym("map-put"))) && (len_2 == 3) && (!(fk == nil))) {
				rv := xalT18Sub(nth(2, args), vt, tsigs, tenv, fk, inC)
				if ((rv == nil) || (!(alTruthy(xalT18ExactKindOkP(alHead(rv), fk))))) {
					return nil
				} else {
					bv := xalT18Box(alHead(rv), alTail(rv))
					if (bv == nil) {
						return nil
					} else {
						return alCons(alHead(r0), alCat("(aMapPut ", alTail(r0), " ", lk, " ", bv, ")"))
					}
				}
			} else if ((alEq(hd, alSym("del")) || alEq(hd, alSym("map-del"))) && (len_2 == 2) && (!alTruthy(req))) {
				return alCons(alHead(r0), alCat("(aMapDel ", alTail(r0), " ", lk, ")"))
			} else {
				return nil
			}
		}
	}
}

// Translates operations on a refined list `(rlist ek ...)` receiver.
// local
func xalT18RlistOp(hd any, args any, len_2 any, r0 any, vt any, tsigs any, tenv any, propCtx any, inC bool) any {
	ek := alHead(alTail(alHead(r0)))
	if (alEq(hd, alSym("null")) && (len_2 == 1)) {
		em := alCat("(", alTail(r0), " = AVal.nil)")
		return alCons(alSym("bool"), func() any { if alTruthy(propCtx) { return em }; return alCat("(decide ", em, ")") }())
	} else if ((alEq(hd, alSym("len")) || alEq(hd, alSym("length"))) && (len_2 == 1)) {
		return alCons(alSym("int"), alCat("(aLenAcc ", alTail(r0), " 0)"))
	} else if (alEq(hd, alSym("car")) && (len_2 == 1)) {
		if (symbolp(alHead(args)) && alTruthy(xalT18VtNonnullP(vt, alHead(args)))) {
			return xalT18Unbox(ek, alCat("(aCar ", alTail(r0), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("cdr")) && (len_2 == 1)) {
		return alCons(alHead(r0), alCat("(aCdr ", alTail(r0), ")"))
	} else if (alEq(hd, alSym("reverse")) && (len_2 == 1)) {
		return alCons(alHead(r0), alCat("(aReverse ", alTail(r0), ")"))
	} else if (alEq(hd, alSym("list-head-or")) && (len_2 == 2)) {
		rd := xalT18Sub(nth(1, args), vt, tsigs, tenv, ek, inC)
		if ((rd == nil) || (!(alTruthy(xalT18ExactKindOkP(alHead(rd), ek))))) {
			return nil
		} else {
			bd := xalT18Box(alHead(rd), alTail(rd))
			if (bd == nil) {
				return nil
			} else {
				return xalT18Unbox(ek, alCat("(aListHeadOr ", alTail(r0), " ", bd, ")"))
			}
		}
	} else if (alEq(hd, alSym("append")) && (len_2 == 2)) {
		r1 := xalT18Sub(nth(1, args), vt, tsigs, tenv, alHead(r0), inC)
		if ((r1 == nil) || (!(alTruthy(xalT18KindFlowOkP(alHead(r1), alHead(r0)))))) {
			return nil
		} else {
			return alCons(alHead(r0), alCat("(aAppend ", alTail(r0), " ", alTail(r1), ")"))
		}
	} else {
		return nil
	}
}

// Translates operations on a refined vector `(rvec ek ... lp)` receiver.
// local
func xalT18RvecOp(hd any, args any, len_2 any, r0 any, vt any, tsigs any, tenv any, inC bool) any {
	ek := alHead(alTail(alHead(r0)))
	lp := nth(5, alHead(r0))
	if ((alEq(hd, alSym("len")) || alEq(hd, alSym("vec-len"))) && (len_2 == 1)) {
		return alCons(alSym("int"), alCat("(aUnboxInt (aVecLen ", alTail(r0), "))"))
	} else if ((alEq(hd, alSym("vec-ref")) || alEq(hd, alSym("at"))) && (len_2 == 2)) {
		if (!(alTruthy(xalVecIdxSafeP(nth(0, args), nth(1, args), vt)))) {
			return nil
		} else {
			ri := xalT18Sub(nth(1, args), vt, tsigs, tenv, alSym("int"), inC)
			if ((ri == nil) || (!(alTruthy(xalnTagP(ri, alSym("int")))))) {
				return nil
			} else {
				return xalT18Unbox(ek, alCat("(aVecRef ", alTail(r0), " (AVal.int ", alTail(ri), "))"))
			}
		}
	} else if (alEq(hd, alSym("vec-get-or")) && (len_2 == 3)) {
		ri := xalT18Sub(nth(1, args), vt, tsigs, tenv, alSym("int"), inC)
		rd := xalT18Sub(nth(2, args), vt, tsigs, tenv, ek, inC)
		if ((ri == nil) ||
			(!(alTruthy(xalnTagP(ri, alSym("int"))))) ||
			(rd == nil) ||
			(!(alTruthy(xalT18ExactKindOkP(alHead(rd), ek))))) {
			return nil
		} else {
			bd := xalT18Box(alHead(rd), alTail(rd))
			if (bd == nil) {
				return nil
			} else {
				return xalT18Unbox(ek, alCat("(aVecGetOr ", alTail(r0), " (AVal.int ", alTail(ri), ") ", bd, ")"))
			}
		}
	} else if ((alEq(hd, alSym("vec-set")) || alEq(hd, alSym("put"))) && (len_2 == 3)) {
		if (!(alTruthy(xalVecIdxSafeP(nth(0, args), nth(1, args), vt)))) {
			return nil
		} else {
			ri := xalT18Sub(nth(1, args), vt, tsigs, tenv, alSym("int"), inC)
			rv := xalT18Sub(nth(2, args), vt, tsigs, tenv, ek, inC)
			if ((ri == nil) ||
				(!(alTruthy(xalnTagP(ri, alSym("int"))))) ||
				(rv == nil) ||
				(!(alTruthy(xalT18ExactKindOkP(alHead(rv), ek))))) {
				return nil
			} else {
				bv := xalT18Box(alHead(rv), alTail(rv))
				if (bv == nil) {
					return nil
				} else {
					return alCons(alHead(r0), alCat("(aVecSetChecked ", lp, " ", alTail(r0), " (AVal.int ", alTail(ri), ") ", bv, ")"))
				}
			}
		}
	} else {
		return nil
	}
}

// Translates operations on a refined map `(rmap kk ek ... lp)` receiver.
// local
func xalT18RmapOp(hd any, args any, len_2 any, r0 any, vt any, tsigs any, tenv any, propCtx any, inC bool) any {
	kk := nth(1, alHead(r0))
	ek := nth(2, alHead(r0))
	lp := nth(6, alHead(r0))
	if ((alEq(hd, alSym("len")) || alEq(hd, alSym("map-len"))) && (len_2 == 1)) {
		return alCons(alSym("int"), alCat("(Int.ofNat (aMapLenN ", alTail(r0), "))"))
	} else if (len_2 < 2) {
		return nil
	} else {
		rk := xalT18Sub(nth(1, args), vt, tsigs, tenv, kk, inC)
		if ((rk == nil) || (!(alTruthy(xalT18ExactKindOkP(alHead(rk), kk))))) {
			return nil
		} else {
			bk := xalT18Box(alHead(rk), alTail(rk))
			if (bk == nil) {
				return nil
			} else if ((alEq(hd, alSym("has")) || alEq(hd, alSym("map-has"))) &&
				(len_2 == 2) &&
				(alEq(kk, alSym("str")) || alEq(kk, alSym("sym")))) {
				em := alCat("(aMapHasB ", alTail(r0), " ", bk, ")")
				return alCons(alSym("bool"), func() any { if alTruthy(propCtx) { return alCat(em, " = true") }; return em }())
			} else if ((alEq(hd, alSym("get")) || alEq(hd, alSym("map-get"))) &&
				(len_2 == 2) &&
				(alEq(kk, alSym("str")) || alEq(kk, alSym("sym")))) {
				if (symbolp(nth(0, args)) && alTruthy(xalT18VtHasP(vt, nth(0, args), nth(1, args)))) {
					return xalT18Unbox(ek, alCat("(aMapGet ", alTail(r0), " ", bk, ")"))
				} else {
					return nil
				}
			} else if ((alEq(hd, alSym("get-or")) || alEq(hd, alSym("map-get-or"))) &&
				(len_2 == 3) &&
				(alEq(kk, alSym("str")) || alEq(kk, alSym("sym")))) {
				rd := xalT18Sub(nth(2, args), vt, tsigs, tenv, ek, inC)
				if ((rd == nil) || (!(alTruthy(xalT18ExactKindOkP(alHead(rd), ek))))) {
					return nil
				} else {
					bd := xalT18Box(alHead(rd), alTail(rd))
					if (bd == nil) {
						return nil
					} else {
						return xalT18Unbox(ek, alCat("(aMapGetOr ", alTail(r0), " ", bk, " ", bd, ")"))
					}
				}
			} else if ((alEq(hd, alSym("put")) || alEq(hd, alSym("map-put"))) && (len_2 == 3)) {
				rv := xalT18Sub(nth(2, args), vt, tsigs, tenv, ek, inC)
				if ((rv == nil) || (!(alTruthy(xalT18ExactKindOkP(alHead(rv), ek))))) {
					return nil
				} else {
					bv := xalT18Box(alHead(rv), alTail(rv))
					if (bv == nil) {
						return nil
					} else {
						return alCons(alHead(r0), alCat("(aMapPutChecked ", lp, " ", alTail(r0), " ", bk, " ", bv, ")"))
					}
				}
			} else if ((alEq(hd, alSym("del")) || alEq(hd, alSym("map-del"))) && (len_2 == 2)) {
				return alCons(alHead(r0), alCat("(aMapDel ", alTail(r0), " ", bk, ")"))
			} else {
				return nil
			}
		}
	}
}

// Dispatches Wave-T18 container and record operations in typed expressions (`in-c` nil) and contract terms (`in-c` t).
func xalT18ExprDispatch(hd any, args any, len_2 any, vt any, tsigs any, tenv any, propCtx any, expectedK any, inC bool) any {
	if (alEq(hd, alSym("list")) && pairp(expectedK) && alEq(alHead(expectedK), alSym("rlist"))) {
		rs := xalT18BoxList(args, alHead(alTail(expectedK)), vt, tsigs, tenv, inC, nil)
		if (alHead(rs) == nil) {
			return nil
		} else {
			return alCons(expectedK, alCat("(aList [", xalJoin(alTail(rs), ", "), "])"))
		}
	} else if (alEq(hd, alSym("cons")) && (len_2 == 2)) {
		r1 := xalT18Sub(nth(1, args), vt, tsigs, tenv, expectedK, inC)
		if ((r1 == nil) || (!(pairp(alHead(r1)) && alEq(alHead(alHead(r1)), alSym("rlist"))))) {
			return nil
		} else {
			ek := alHead(alTail(alHead(r1)))
			r0 := xalT18Sub(nth(0, args), vt, tsigs, tenv, ek, inC)
			if ((r0 == nil) || (!(alTruthy(xalT18ExactKindOkP(alHead(r0), ek))))) {
				return nil
			} else {
				b0 := xalT18Box(alHead(r0), alTail(r0))
				if (b0 == nil) {
					return nil
				} else {
					return alCons(alHead(r1), alCat("(aCons ", b0, " ", alTail(r1), ")"))
				}
			}
		}
	} else if (alEq(hd, alSym("nth")) && (len_2 == 2)) {
		r1 := xalT18Sub(nth(1, args), vt, tsigs, tenv, nil, inC)
		if ((r1 == nil) ||
			(!(pairp(alHead(r1)) && alEq(alHead(alHead(r1)), alSym("rlist")))) ||
			(!(alTruthy(xalVecIdxSafeP(nth(1, args), nth(0, args), vt))))) {
			return nil
		} else {
			ri := xalT18Sub(nth(0, args), vt, tsigs, tenv, alSym("int"), inC)
			if ((ri == nil) || (!(alTruthy(xalnTagP(ri, alSym("int")))))) {
				return nil
			} else {
				return xalT18Unbox(
					alHead(alTail(alHead(r1))),
					alCat("(aNth (AVal.int ", alTail(ri), ") ", alTail(r1), ")"),
				)
			}
		}
	} else if (alEq(hd, alSym("vec")) && pairp(expectedK) && alEq(alHead(expectedK), alSym("rvec"))) {
		rs := xalT18BoxList(args, alHead(alTail(expectedK)), vt, tsigs, tenv, inC, nil)
		if (alHead(rs) == nil) {
			return nil
		} else {
			return alCons(expectedK, alCat("(AVal.vec [", xalJoin(alTail(rs), ", "), "])"))
		}
	} else if (alEq(hd, alSym("make-map")) &&
		(len_2 == 0) &&
		pairp(expectedK) &&
		alEq(alHead(expectedK), alSym("rmap"))) {
		return alCons(expectedK, "aMapEmpty")
	} else if (alEq(hd, alSym("map")) && pairp(expectedK) && alEq(alHead(expectedK), alSym("rmap"))) {
		s := xalT18RmapLit(
			args,
			nth(1, expectedK),
			nth(2, expectedK),
			nth(6, expectedK),
			vt,
			tsigs,
			tenv,
			inC,
			"aMapEmpty",
		)
		if (s == nil) {
			return nil
		} else {
			return alCons(expectedK, s)
		}
	} else if (alEq(hd, alSym("map")) && pairp(expectedK) && alEq(alHead(expectedK), alSym("rec"))) {
		rmap := xalTenvRmap(tenv)
		ri := func() any { if (rmap == nil) { return nil }; return alMapGetOr(rmap, alHead(alTail(expectedK)), nil) }()
		if (ri == nil) {
			return nil
		} else {
			s := xalT18RecLit(args, ri, vt, tsigs, tenv, inC, "aMapEmpty")
			if (s == nil) {
				return nil
			} else {
				return alCons(expectedK, s)
			}
		}
	} else if ((len_2 >= 1) &&
		alTruthy(member(
			hd,
			[]any{
				alSym("null"),
				alSym("len"),
				alSym("length"),
				alSym("car"),
				alSym("cdr"),
				alSym("reverse"),
				alSym("list-head-or"),
				alSym("append"),
				alSym("vec-len"),
				alSym("vec-ref"),
				alSym("at"),
				alSym("vec-get-or"),
				alSym("vec-set"),
				alSym("get"),
				alSym("map-get"),
				alSym("get-or"),
				alSym("map-get-or"),
				alSym("has"),
				alSym("map-has"),
				alSym("put"),
				alSym("map-put"),
				alSym("del"),
				alSym("map-del"),
				alSym("map-len"),
			},
		))) {
		r0 := xalT18Sub(nth(0, args), vt, tsigs, tenv, nil, inC)
		if ((r0 == nil) || (!pairp(alHead(r0)))) {
			return nil
		} else if alEq(alHead(alHead(r0)), alSym("rec")) {
			return xalT18RecOp(hd, args, len_2, r0, vt, tsigs, tenv, propCtx, inC)
		} else if alEq(alHead(alHead(r0)), alSym("rlist")) {
			return xalT18RlistOp(hd, args, len_2, r0, vt, tsigs, tenv, propCtx, inC)
		} else if alEq(alHead(alHead(r0)), alSym("rvec")) {
			return xalT18RvecOp(hd, args, len_2, r0, vt, tsigs, tenv, inC)
		} else if alEq(alHead(alHead(r0)), alSym("rmap")) {
			return xalT18RmapOp(hd, args, len_2, r0, vt, tsigs, tenv, propCtx, inC)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

