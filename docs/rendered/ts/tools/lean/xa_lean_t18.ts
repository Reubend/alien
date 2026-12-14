// [Alien pure view (ts) | 72 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v: any, i: any): any { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Emits core unboxing helpers, typed AVal element predicates, and checked write wrappers. */
// local
function xalEmitPreludeT18Core(): string {
  return bytesConcat(
    [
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
      "  | _ => false\n"
    ]
  );
}

/** Emits list quantifier lemmas proved by structural recursion over AVal pair chains. */
// local
function xalEmitPreludeT18List(): string {
  return bytesConcat(
    [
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
      "  aAllList_revAcc P xs AVal.nil hx rfl\n"
    ]
  );
}

/** Emits vector quantifier lemmas and monotonicity over AVal.vec element lists. */
// local
function xalEmitPreludeT18Vec(): string {
  return bytesConcat(
    [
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
      "  | _ => simp [aAllVec] at hv\n"
    ]
  );
}

/** Emits map/record association-list structural lemmas for remove, nodup, and length. */
// local
function xalEmitPreludeT18MapList(): string {
  return bytesConcat(
    [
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
      "      have := ih hnd.2 hhas; omega\n"
    ]
  );
}

/** Emits map/record `AVal.sym`-keyed put and del preservation lemmas. */
// local
function xalEmitPreludeT18MapSym(): string {
  return bytesConcat(
    [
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
      "  | _ => simp [aIsMap] at hm\n"
    ]
  );
}

/** Emits map-value pair list and get-or lemmas. */
// local
function xalEmitPreludeT18MapvalsGet(): string {
  return bytesConcat(
    [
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
      "  | _ => simp [aIsMap] at hm\n"
    ]
  );
}

/** Emits map-value quantifier operations, checked write wrappers, and monotonicity lemmas. */
// local
function xalEmitPreludeT18MapvalsOps(): string {
  return bytesConcat(
    [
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
      "  cases m with | map kvs => exact aAllMapPairs_mono P Q h kvs hm | _ => simp [aAllMapVals] at hm\n"
    ]
  );
}

/** Concatenates all Wave-T18 prelude definitions and proved lemmas for the final prelude stage. */
export function xalEmitPreludeT18(): string {
  return bytesConcat(
    [
      xalEmitPreludeT18Core(),
      xalEmitPreludeT18List(),
      xalEmitPreludeT18Vec(),
      xalEmitPreludeT18MapList(),
      xalEmitPreludeT18MapSym(),
      xalEmitPreludeT18MapvalsGet(),
      xalEmitPreludeT18MapvalsOps()
    ]
  );
}

/** Export list of all Wave-T18 prelude declarations re-exported into each self-test namespace. */
export function xalEmitPreludeT18Exports(): string {
  return bytesConcat(
    [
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
      "aVecSetChecked aVecSetChecked_eq aMapPutChecked aMapPutChecked_eq aAllList_mono aAllElems_mono aAllVec_mono aAllMapPairs_mono aAllMapVals_mono"
    ]
  );
}

/** Comma-separated lemma list handed to `grind` for container and record obligation discharge. */
export function xalT18GrindBase(): string {
  return ("aAllList_car, aAllList_cdr, aAllList_cons, aAllList_headOr, aAllList_nth, aAllList_append, aAllList_reverse, " + "aAllVec_ref, aAllVec_getOr, aAllVec_set, aVecLen_set_vec, aVecSetChecked_eq, aMapPutChecked_eq, " + "aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, " + "aAllMapVals_put_str, aAllMapVals_put_sym, aAllMapVals_put_isSym, aAllMapVals_del_str, aAllMapVals_del_sym, aAllMapVals_del_isSym, " + "aIsMap_put_sym, aIsMap_del_sym, aMapNoDup_put_sym, aMapNoDup_del_sym, " + "aMapHasB_put_sym_same, aMapHasB_put_sym_ne, aMapGet_put_sym_same, aMapGet_put_sym_ne, " + "aMapHasB_del_sym_same, aMapHasB_del_sym_ne, aMapGet_del_sym_ne, aMapLenN_put_sym, aMapLenN_del_sym, " + "aMapGetOr_sym_of_has, aMapGetOr_sym_of_not_has, " + "aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, " + "aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, " + "aSymPred, aSymPred_val, aSymPred_noErr, aIn61, aIsInt, aIsStr, aIsSym, aIsMap, aIsErr, " + "aUnboxInt, aUnboxStr, aUnboxBool, aLenAcc");
}

/** Collects `aIsRec_<h>` and `aIsRecRef_<h>` names for every shape in `rmap`, for `grind` hints. */
export function xalT18RecPredNames(rmap: unknown): readonly string[] {
  if ((rmap === null)) {
    return null;
  } else {
    return xalT18RecPredNamesLoop(mapKeys(rmap), rmap, null);
  }
}

/** Loop of xal-t18-rec-pred-names over registered shape names. */
// local
function xalT18RecPredNamesLoop(ks: unknown, rmap: unknown, acc: unknown): readonly string[] {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const sn = head(ks);
    const h = al_sub(sn, al_len(xalT15RecPfx()), al_len(sn));
    const ri = (rmap.get(sn) ?? null);
    const acc1 = cons(("aIsRec_" + h), acc);
    const acc2 = (al_truthy(xalT18RinfoRefinedP(ri)) ? cons(("aIsRecRef_" + h), acc1) : acc1);
    return xalT18RecPredNamesLoop(tail(ks), rmap, acc2);
  }
}

/** Builds the full `grind [...]` argument list combining base T18 lemmas and active record predicates. */
export function xalT18GrindArgs(tenv: unknown): string {
  const rns = xalT18RecPredNames(xalTenvRmap(tenv));
  if ((rns === null)) {
    return xalT18GrindBase();
  } else {
    return (xalJoin(rns, ", ") + ", " + xalT18GrindBase());
  }
}

/** Builds the auto-discharge tactic string for `_h_reqN` and `_h_recN` binders. */
export function xalT18ReqTac(tenv: unknown): string {
  return ("by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | " + "(grind [" + xalT18GrindArgs(tenv) + "]) | " + "(simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega)");
}

/** True when a record shape info `#(sname closed fields)` carries at least one field refinement predicate. */
export function xalT18RinfoRefinedP(ri: unknown): boolean {
  if ((ri === null)) {
    return null;
  } else {
    return xalT18FieldsRefinedP(al_at(ri, 2n));
  }
}

/** Loop of xal-t18-rinfo-refined-p over canonical field vectors. */
// local
function xalT18FieldsRefinedP(fs: unknown): boolean {
  if ((fs === null)) {
    return null;
  } else if ((!(al_at(head(fs), 5n) === null))) {
    return true;
  } else {
    return xalT18FieldsRefinedP(tail(fs));
  }
}

/** Translates an integer arithmetic expression over `binder` (an `Int` variable) into Lean `Int` syntax, or nil. */
// local
function xalT18IntTerm(e: unknown, binder: unknown, bvar: string, bkind: string): string | null {
  if ((numberp(e) && (!f64p(e)))) {
    return xalLeanInt(e);
  } else if ((al_eq(e, binder) && al_eq(bkind, sym("int")))) {
    return bvar;
  } else if ((!(pairp(e) && al_truthy(xalProperListP(e)) && symbolp(head(e))))) {
    return null;
  } else {
    const hd = head(e);
    const args = tail(e);
    const n = xalProperListLen(tail(e));
    if (((al_eq(hd, sym("string-length")) || al_eq(hd, sym("len"))) &&
      (n === 1n) &&
      al_eq(head(args), binder) &&
      al_eq(bkind, sym("str")))) {
      return ("(Int.ofNat (" + bvar + ").length)");
    } else if ((al_eq(hd, sym("-")) && (n === 1n))) {
      const a = xalT18IntTerm(head(args), binder, bvar, bkind);
      if ((a === null)) {
        return null;
      } else {
        return ("(0 - " + a + ")");
      }
    } else if ((al_truthy(member(hd, [sym("+"), sym("-"), sym("*")])) && (n === 2n))) {
      const a = xalT18IntTerm(nth(0n, args), binder, bvar, bkind);
      const b = xalT18IntTerm(nth(1n, args), binder, bvar, bkind);
      if (((a === null) || (b === null))) {
        return null;
      } else {
        return ("(" + a + " " + al_str(hd) + " " + b + ")");
      }
    } else if ((al_truthy(member(hd, [sym("/"), sym("mod")])) &&
      (n === 2n) &&
      numberp(nth(1n, args)) &&
      (!(f64p(nth(1n, args)))) &&
      (!(nth(1n, args) === 0n)))) {
      const a = xalT18IntTerm(nth(0n, args), binder, bvar, bkind);
      if ((a === null)) {
        return null;
      } else {
        return ("(" + (al_eq(hd, sym("/")) ? "Int.fdiv" : "Int.fmod") + " " + a + " " + xalLeanInt(nth(1n, args)) + ")");
      }
    } else {
      return null;
    }
  }
}

/** Translates a boolean refinement predicate over `binder` of kind `'int`, `'str`, or `'sym` into a Lean `Bool` expr. */
export function xalT18PredBool(p: unknown, binder: unknown, bvar: string, bkind: string): string | null {
  if (al_eq(p, true)) {
    return "true";
  } else if ((p === null)) {
    return "false";
  } else if ((!(pairp(p) && al_truthy(xalProperListP(p)) && symbolp(head(p))))) {
    return null;
  } else {
    const hd = head(p);
    const args = tail(p);
    const n = xalProperListLen(tail(p));
    if (((al_eq(hd, sym("and")) || al_eq(hd, sym("or"))) && (n >= 1n))) {
      return xalT18PredBoolJoin(args, binder, bvar, bkind, (al_eq(hd, sym("and")) ? " && " : " || "), null);
    } else if ((al_eq(hd, sym("not")) && (n === 1n))) {
      const r = xalT18PredBool(head(args), binder, bvar, bkind);
      if ((r === null)) {
        return null;
      } else {
        return ("(!" + r + ")");
      }
    } else if ((al_truthy(member(hd, [sym("<"), sym("<="), sym(">"), sym(">="), sym("=")])) && (n === 2n))) {
      const a = xalT18IntTerm(nth(0n, args), binder, bvar, bkind);
      const b = xalT18IntTerm(nth(1n, args), binder, bvar, bkind);
      const op = (() => {
        switch (hd) {
          case sym("<"):
          {
            return "<";
          }
          case sym("<="):
          {
            return "≤";
          }
          case sym(">"):
          {
            return ">";
          }
          case sym(">="):
          {
            return "≥";
          }
          default:
          {
            return "=";
          }
        }
      })();
      if (((a === null) || (b === null))) {
        return null;
      } else {
        return ("(decide (" + a + " " + op + " " + b + "))");
      }
    } else if (((al_eq(hd, sym("eq")) || al_eq(hd, sym("equal"))) && (n === 2n) && al_eq(bkind, sym("sym")))) {
      const a = nth(0n, args);
      const b = nth(1n, args);
      const sn = ((al_eq(a, binder) && (!(xalT12SymlitName(b) === null))) ? xalT12SymlitName(b) : ((al_eq(b, binder) && (!(xalT12SymlitName(a) === null))) ? xalT12SymlitName(a) : null));
      if ((sn === null)) {
        return null;
      } else {
        return ("(decide (" + bvar + " = AVal.sym " + xalLeanStr(sn) + "))");
      }
    } else if ((al_eq(hd, sym("equal")) && (n === 2n) && al_eq(bkind, sym("str")))) {
      const a = nth(0n, args);
      const b = nth(1n, args);
      const sv = ((al_eq(a, binder) && stringp(b)) ? b : ((al_eq(b, binder) && stringp(a)) ? a : null));
      if ((sv === null)) {
        return null;
      } else {
        return ("(decide (" + bvar + " = " + xalLeanBytes(sv) + "))");
      }
    } else {
      return null;
    }
  }
}

/** Joins a non-empty list of boolean predicate expressions with `&&` or `||`. */
// local
function xalT18PredBoolJoin(ps: unknown, binder: unknown, bvar: string, bkind: string, op: string, acc: unknown): string | null {
  if ((ps === null)) {
    const xs = reverse(acc);
    if ((tail(xs) === null)) {
      return head(xs);
    } else {
      return ("(" + xalJoin(xs, op) + ")");
    }
  } else {
    const r = xalT18PredBool(head(ps), binder, bvar, bkind);
    if ((r === null)) {
      return null;
    } else {
      return xalT18PredBoolJoin(tail(ps), binder, bvar, bkind, op, cons(r, acc));
    }
  }
}

/** Maps a refined alias base type symbol to its `(pred-wrapper . bkind)` pair, or nil if unmodelled. */
export function xalT18BaseWrap(base: unknown): unknown {
  if ((!(symbolp(base) && (!(base === null))))) {
    return null;
  } else {
    const s = stringDowncase(al_str(base));
    if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
      return cons("aFix61Pred", sym("int"));
    } else if ((al_equal(s, "int") || al_equal(s, "integer"))) {
      return cons("aIntPred", sym("int"));
    } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
      return cons("aStrPred", sym("str"));
    } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
      return cons("aSymPred", sym("sym"));
    } else {
      return null;
    }
  }
}

/** Builds the Lean `AVal -> Bool` predicate term for `(base binder preds)` (nil if outside the modelled subset). */
export function xalT18ElemPredLean(base: unknown, binder: unknown, preds: unknown): string | null {
  const bw = xalT18BaseWrap(base);
  if (((bw === null) || (preds === null))) {
    return null;
  } else {
    const bvar = xalLeanVar(binder);
    const body = xalT18PredBoolJoin(preds, binder, bvar, tail(bw), " && ", null);
    if ((body === null)) {
      return null;
    } else {
      return ("(" + head(bw) + " (fun " + bvar + " => " + body + "))");
    }
  }
}

/** Translates a T15 record field's refinement list over `__xal_fld` into a Lean `Bool` expression on `rd`, or `'bad`. */
export function xalT18RecFieldRefLean(base: unknown, preds: unknown, rd: string): unknown {
  const lp = xalT18ElemPredLean(base, sym("__xal_fld"), preds);
  if ((lp === null)) {
    return sym("bad");
  } else {
    return ("(" + lp + " " + rd + ")");
  }
}

/** Recognizes the internal refined-container type marker `(__xal_t18_ctr ...)`. */
export function xalT18CtrTypeP(ty: unknown): boolean {
  return (pairp(ty) && al_eq(head(ty), sym("__xal_t18_ctr")));
}

/** Recognizes an internal Wave-T18 contract form `(__xal_t18_all ...)` or `(__xal_t18_rec ...)`. */
export function xalT18ContractHeadP(hd: unknown): boolean {
  return (al_eq(hd, sym("__xal_t18_all")) || al_eq(hd, sym("__xal_t18_rec")));
}

/** True when `ty` mentions any refined alias or inline refinement anywhere inside it. */
export function xalT18HasRefAnywhereP(ty: unknown, amap: unknown, tmap: unknown, depth: bigint): boolean {
  if ((depth <= 0n)) {
    return true;
  } else if ((symbolp(ty) && (!(ty === null)))) {
    return (al_bool(amap.has(ty)) && al_eq(head((amap.get(ty) ?? null)), sym("refine")));
  } else if ((!(pairp(ty) && al_truthy(xalProperListP(ty))))) {
    return null;
  } else if (al_eq(head(ty), sym("quote"))) {
    return null;
  } else if (al_truthy(xalT12RefineFormP(ty, tmap))) {
    return true;
  } else {
    return xalT18HasRefListP(tail(ty), amap, tmap, al_wrap((depth - 1n)));
  }
}

/** Loop of xal-t18-has-ref-anywhere-p across a list of type arguments. */
// local
function xalT18HasRefListP(xs: unknown, amap: unknown, tmap: unknown, depth: bigint): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xalT18HasRefAnywhereP(head(xs), amap, tmap, depth))) {
    return true;
  } else {
    return xalT18HasRefListP(tail(xs), amap, tmap, depth);
  }
}

/** Maps an unrefined map key type symbol to its supported internal kind (`'str`, `'sym`, `'int`), or nil. */
// local
function xalT18MapKeyKind(kty: unknown): unknown {
  if ((!(symbolp(kty) && (!(kty === null))))) {
    return null;
  } else {
    const s = stringDowncase(al_str(kty));
    if ((al_equal(s, "str") || al_equal(s, "string"))) {
      return sym("str");
    } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
      return sym("sym");
    } else if ((al_equal(s, "i64") || al_equal(s, "fixnum") || al_equal(s, "int") || al_equal(s, "integer"))) {
      return sym("int");
    } else {
      return null;
    }
  }
}

/** True when `hs` is a built-in container or compound type head where an unmodelled nested refinement must fail closed. */
export function xalT18CompoundCtrHeadP(hs: string): boolean {
  return al_bool((!(member(hs, ["list", "vec", "vector", "pvec", "map", "pair", "tuple", "or", "pid", "future"]) === null)));
}

/**
 * Resolves a refined-element container type `(list R)` / `(vec R)` / `(pvec R)` / `(map K R)` into
 * `(vec 'ok new-type fact)`, `(vec 'none)` when `ty` is not a refined container, or `(vec nil err-msg)`
 * when `ty` uses an unmodelled nested/key/inline refined container shape (fail closed).
 */
export function xalT18RwContainer(ty: unknown, subject: unknown, amap: unknown, tmap: unknown): readonly unknown[] {
  if ((!(pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty))))) {
    return [sym("none")];
  } else {
    const hs = xalUnbangTypeStr(head(ty));
    const args = tail(ty);
    const n = xalProperListLen(args);
    if (((al_equal(hs, "list") || al_equal(hs, "vec") || al_equal(hs, "vector") || al_equal(hs, "pvec")) &&
      (n === 1n))) {
      const elem = head(args);
      const ck = (al_equal(hs, "list") ? sym("list") : (al_equal(hs, "pvec") ? sym("pvec") : sym("vec")));
      return xalT18RwCtrElem(ty, ck, null, elem, subject, amap, tmap);
    } else if ((al_equal(hs, "map") && (n === 2n))) {
      const kty = nth(0n, args);
      const vty = nth(1n, args);
      if (al_truthy(xalT18HasRefAnywhereP(kty, amap, tmap, 16n))) {
        return [
          null,
          ("Lean verify error: refined map key type in " + formatSexp(ty) + " is not modelled; only map value refinements are supported")
        ];
      } else if ((!(al_truthy(xalT18HasRefAnywhereP(vty, amap, tmap, 16n))))) {
        return [sym("none")];
      } else if ((xalT18MapKeyKind(kty) === null)) {
        return [
          null,
          ("Lean verify error: map key type " + formatSexp(kty) + " in refined map " + formatSexp(ty) + " is not modelled")
        ];
      } else {
        return xalT18RwCtrElem(ty, sym("map"), kty, vty, subject, amap, tmap);
      }
    } else if (((al_truthy(xalT18CompoundCtrHeadP(hs)) || al_equal(hs, "?")) &&
      al_truthy(xalT18HasRefAnywhereP(ty, amap, tmap, 16n)))) {
      return [
        null,
        ("Lean verify error: refined alias nested inside " + formatSexp(ty) + " is not modelled; only top-level (list R), (vec R), (pvec R), and (map K R) are supported")
      ];
    } else {
      return [sym("none")];
    }
  }
}

/** Validates and lowers the refined element type `elem` of container kind `ck` (`list`/`vec`/`pvec`/`map`). */
// local
function xalT18RwCtrElem(ty: unknown, ck: unknown, kty: unknown, elem: unknown, subject: unknown, amap: unknown, tmap: unknown): readonly unknown[] {
  if ((!(al_truthy(xalT18HasRefAnywhereP(elem, amap, tmap, 16n))))) {
    return [sym("none")];
  } else if (al_truthy(xalT12RefineFormP(elem, tmap))) {
    return [
      null,
      ("Type error: inline refinement inside container " + formatSexp(ty) + " is not allowed; declare a (type ...) alias")
    ];
  } else if ((!(symbolp(elem) &&
    (!(elem === null)) &&
    amap.has(elem) &&
    al_eq(head((amap.get(elem) ?? null)), sym("refine"))))) {
    return [
      null,
      ("Lean verify error: nested refined container " + formatSexp(ty) + " is not modelled; only single-level refined containers are supported")
    ];
  } else {
    const al = (amap.get(elem) ?? null);
    const res = xalT12ResolveRefine(tail(al), amap, tmap, mapPut(new Map(), elem, true), 32n);
    if ((head(res) === null)) {
      return [null, tail(res)];
    } else {
      const base = head(tail(res));
      const binder = head(tail(tail(al)));
      const preds = tail(tail(res));
      const lp = xalT18ElemPredLean(base, binder, preds);
      if ((xalT18BaseWrap(base) === null)) {
        return [
          null,
          ("Lean verify error: refined container element base type " + al_str(base) + " in " + formatSexp(ty) + " is not modelled")
        ];
      } else if ((lp === null)) {
        return [
          null,
          ("Lean verify error: refinement predicate on " + al_str(elem) + " inside container " + formatSexp(ty) + " is outside the modelled subset")
        ];
      } else {
        const nty = (
          al_eq(ck, sym("map"))
            ? [sym("__xal_t18_ctr"), sym("map"), kty, base, binder, preds]
            : [sym("__xal_t18_ctr"), ck, base, binder, preds]
        );
        const fact = [sym("__xal_t18_all"), [sym("quote"), [ck, base, binder, preds]], subject];
        return [sym("ok"), nty, fact];
      }
    }
  }
}

/** Rejects any refined container appearing in a struct or ADT field type (only function boundaries are modelled). */
export function xalT18CheckFieldCtr(ty: unknown, amap: unknown, tmap: unknown): string | null {
  if ((pairp(ty) &&
    al_truthy(xalProperListP(ty)) &&
    symbolp(head(ty)) &&
    al_truthy(xalT18CompoundCtrHeadP(xalUnbangTypeStr(head(ty)))) &&
    al_truthy(xalT18HasRefAnywhereP(ty, amap, tmap, 16n)))) {
    return ("Lean verify error: refined container " + formatSexp(ty) + " is only modelled at function parameter and return boundaries");
  } else {
    return null;
  }
}

/** Resolves an internal `(__xal_t18_ctr ...)` marker into its internal typed kind descriptor. */
export function xalT18CtrKind(ty: unknown): unknown {
  const ck = nth(1n, ty);
  const isMap = al_eq(ck, sym("map"));
  const kty = (al_truthy(isMap) ? nth(2n, ty) : null);
  const base = (al_truthy(isMap) ? nth(3n, ty) : nth(2n, ty));
  const binder = (al_truthy(isMap) ? nth(4n, ty) : nth(3n, ty));
  const preds = (al_truthy(isMap) ? nth(5n, ty) : nth(4n, ty));
  const bw = xalT18BaseWrap(base);
  const lp = xalT18ElemPredLean(base, binder, preds);
  if (((bw === null) || (lp === null))) {
    return null;
  } else {
    const ek = tail(bw);
    if (al_eq(ck, sym("list"))) {
      return [sym("rlist"), ek, base, binder, preds, lp];
    } else if (al_eq(ck, sym("vec"))) {
      return [sym("rvec"), ek, base, binder, preds, lp];
    } else if (al_eq(ck, sym("pvec"))) {
      return [sym("rpvec"), ek, base, binder, preds, lp];
    } else if (al_eq(ck, sym("map"))) {
      const kk = xalT18MapKeyKind(kty);
      if ((kk === null)) {
        return null;
      } else {
        return [sym("rmap"), kk, ek, base, binder, preds, lp];
      }
    } else {
      return null;
    }
  }
}

/** True when `k` is one of the Wave-T18 AVal-backed container or record kinds. */
export function xalT18AvalKindP(k: unknown): boolean {
  return (
    pairp(k)
      ? member(head(k), [sym("rlist"), sym("rvec"), sym("rpvec"), sym("rmap"), sym("rec")])
      : null
  );
}

/** Boundary compatibility for Wave-T18 kinds: same container tag and scalar element/key kind (Lean proves pred entailment). */
export function xalT18KindFlowOkP(actual: unknown, expected: unknown): boolean {
  return (
    pairp(actual)
      ? (
        pairp(expected)
          ? (
            al_eq(head(actual), head(expected))
              ? (al_truthy(member(head(actual), [sym("rlist"), sym("rvec"), sym("rpvec")])) ? al_equal(head(tail(actual)), head(tail(expected))) : (al_eq(head(actual), sym("rmap")) ? (al_equal(nth(1n, actual), nth(1n, expected)) && al_equal(nth(2n, actual), nth(2n, expected))) : (al_eq(head(actual), sym("rec")) ? al_equal(head(tail(actual)), head(tail(expected))) : null)))
              : null
          )
          : null
      )
      : null
  );
}

/** Maps an internal `(__xal_t18_ctr ...)` type to its shallow AVal runtime guard predicate name. */
export function xalT18CtrAvalPred(ty: unknown): string {
  const ck = nth(1n, ty);
  if (al_eq(ck, sym("list"))) {
    return "aIsList";
  } else if (al_eq(ck, sym("pvec"))) {
    return "aIsPvec";
  } else if (al_eq(ck, sym("map"))) {
    return "aIsMap";
  } else {
    return "aIsVec";
  }
}

/** Translates `(__xal_t18_all '(ck base binder preds) subj)` into a Lean `Prop` (`aAll* P subj = true`). */
export function xalT18AllProp(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown): string | null {
  if ((!((xalProperListLen(args) === 2n) &&
    pairp(nth(0n, args)) &&
    al_eq(head(nth(0n, args)), sym("quote")) &&
    pairp(tail(nth(0n, args))) &&
    (xalProperListLen(head(tail(nth(0n, args)))) === 4n)))) {
    return null;
  } else {
    const meta = head(tail(nth(0n, args)));
    const ck = nth(0n, meta);
    const base = nth(1n, meta);
    const binder = nth(2n, meta);
    const preds = nth(3n, meta);
    const subj = nth(1n, args);
    const lp = xalT18ElemPredLean(base, binder, preds);
    const rs = xalContractTerm(subj, vt, tsigs, tenv, null);
    const qfn = (al_eq(ck, sym("list")) ? "aAllList" : (al_eq(ck, sym("vec")) ? "aAllVec" : (al_eq(ck, sym("pvec")) ? "aAllPvec" : (al_eq(ck, sym("map")) ? "aAllMapVals" : null))));
    if (((lp === null) || (rs === null) || (qfn === null))) {
      return null;
    } else {
      return ("(" + qfn + " " + lp + " " + tail(rs) + " = true)");
    }
  }
}

/** Translates `(__xal_t18_rec 'sname subj)` into a Lean `Prop` (`aIsRecRef_<h> subj = true` or `aIsRec_<h> subj = true`). */
export function xalT18RecProp(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown): string | null {
  if ((!((xalProperListLen(args) === 2n) &&
    pairp(nth(0n, args)) &&
    al_eq(head(nth(0n, args)), sym("quote")) &&
    pairp(tail(nth(0n, args))) &&
    symbolp(head(tail(nth(0n, args))))))) {
    return null;
  } else {
    const snSym = head(tail(nth(0n, args)));
    const subj = nth(1n, args);
    const sn = stringDowncase(al_str(snSym));
    const rmap = xalTenvRmap(tenv);
    const ri = ((rmap === null) ? null : al_map_get_or(rmap, sn, null));
    const rs = xalContractTerm(subj, vt, tsigs, tenv, null);
    if (((ri === null) || (rs === null) || (!al_truthy(xalT15RecSymOkP(sn))))) {
      return null;
    } else {
      const h = al_sub(sn, al_len(xalT15RecPfx()), al_len(sn));
      const pfx = (al_truthy(xalT18RinfoRefinedP(ri)) ? "aIsRecRef_" : "aIsRec_");
      return ("(" + pfx + h + " " + tail(rs) + " = true)");
    }
  }
}

/** Marks `sym` as a known non-null refined list in `vt` (key 17). */
export function xalT18VtMarkNonnull(vt: unknown, sym_2: unknown): unknown {
  if (symbolp(sym_2)) {
    return mapPut(vt, 17n, mapPut(al_map_get_or(vt, 17n, new Map()), sym_2, true));
  } else {
    return vt;
  }
}

/** True when `sym` is statically known non-null in `vt` (either key 17 or minimum length >= 1). */
export function xalT18VtNonnullP(vt: unknown, sym_2: unknown): boolean {
  return (
    symbolp(sym_2)
      ? (
        (al_map_get_or(vt, 17n, new Map())).has(sym_2)
          ? true
          : (() => {
            const ml = xalVtGetVlenMin(vt, sym_2);
            return (al_bool((!(ml === null))) && al_bool((ml >= 1n)));
          })()
      )
      : null
  );
}

/** Records that map/record `msym` is statically known to contain key `kexpr` in `vt` (key 18). */
export function xalT18VtMarkHas(vt: unknown, msym: unknown, kexpr: unknown): unknown {
  if (symbolp(msym)) {
    return mapPut(vt, 18n, cons(cons(msym, kexpr), al_map_get_or(vt, 18n, null)));
  } else {
    return vt;
  }
}

/** True when `(has msym kexpr)` is recorded in `vt` (key 18). */
export function xalT18VtHasP(vt: unknown, msym: unknown, kexpr: unknown): boolean {
  return (symbolp(msym) ? xalT18HasListP(al_map_get_or(vt, 18n, null), msym, kexpr) : null);
}

/** Scans recorded `(map-sym . key-expr)` presence pairs. */
// local
function xalT18HasListP(xs: unknown, msym: unknown, kexpr: unknown): boolean {
  if ((xs === null)) {
    return null;
  } else if ((al_eq(head(head(xs)), msym) && al_equal(tail(head(xs)), kexpr))) {
    return true;
  } else {
    return xalT18HasListP(tail(xs), msym, kexpr);
  }
}

/** Clears Wave-T18 non-null and key-presence facts referencing `sym` when `sym` is rebound. */
export function xalT18VtClear(vt: unknown, sym_2: unknown): unknown {
  const m17 = al_map_get_or(vt, 17n, new Map());
  const l18 = al_map_get_or(vt, 18n, null);
  const vt1 = (m17.has(sym_2) ? mapPut(vt, 17n, mapDel(m17, sym_2)) : vt);
  if ((l18 === null)) {
    return vt1;
  } else {
    return mapPut(vt1, 18n, xalT18DropHas(l18, sym_2, null));
  }
}

/** Drops any key-presence pair whose map or key mentions `sym`. */
// local
function xalT18DropHas(xs: unknown, sym_2: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const p = head(xs);
    return xalT18DropHas(tail(xs), sym_2, ((al_eq(head(p), sym_2) || al_eq(tail(p), sym_2)) ? acc : cons(p, acc)));
  }
}

/** True when any parameter type in `ptypes` is a refined `(map sym R)` container. */
// local
function xalT18HasSymRmapP(ptypes: unknown): boolean {
  if ((!pairp(ptypes))) {
    return null;
  } else if ((al_truthy(xalT18CtrTypeP(head(ptypes))) &&
    al_eq(nth(1n, head(ptypes)), sym("map")) &&
    al_eq(xalT18MapKeyKind(nth(2n, head(ptypes))), sym("sym")))) {
    return true;
  } else {
    return xalT18HasSymRmapP(tail(ptypes));
  }
}

/** Collects `(param . pred-name)` pairs for unrefined record parameters and `sym` keys of refined sym-maps. */
export function xalT18RecParamFacts(params: unknown, ptypes: unknown, rmap: unknown, acc: unknown): unknown {
  return xalT18RecParamFactsIn(params, ptypes, rmap, xalT18HasSymRmapP(ptypes), acc);
}

/** Loop of xal-t18-rec-param-facts over parallel parameter name and type lists. */
// local
function xalT18RecParamFactsIn(params: unknown, ptypes: unknown, rmap: unknown, needSym: boolean, acc: unknown): unknown {
  if (((params === null) || (ptypes === null))) {
    return reverse(acc);
  } else {
    const p = head(params);
    const pt = head(ptypes);
    const sn = ((symbolp(pt) && (!(pt === null))) ? stringDowncase(al_str(pt)) : "");
    const ri = (((!(rmap === null)) && al_truthy(xalT15RecSymOkP(sn))) ? al_map_get_or(rmap, sn, null) : null);
    const isSym = (al_truthy(needSym) ? (al_equal(sn, "sym") || al_equal(sn, "symbol")) : null);
    return xalT18RecParamFactsIn(tail(params), tail(ptypes), rmap, needSym, (((!(ri === null)) && (!al_truthy(xalT18RinfoRefinedP(ri)))) ? cons(cons(p, ("aIsRec_" + al_sub(sn, al_len(xalT15RecPfx()), al_len(sn)))), acc) : (al_truthy(isSym) ? cons(cons(p, "aIsSym"), acc) : acc)));
  }
}

/** Emits a `@[simp, grind =] private theorem __xal_inv_<lname>` recording the return invariant of a record/refined-container helper. */
export function xalT18EmitInvTheorem(lname: string, params: unknown, pkinds: unknown, ptypes: unknown, retTy: unknown, retK: unknown, vfacts: unknown, rfacts: unknown, reqs: unknown, vt0: unknown, tsigs: unknown, tenv: unknown, hasReqs: unknown, singleInvSpec: unknown): string {
  const invPropFn = xalT18RetInvProp(retK, "X", xalTenvRmap(tenv));
  if ((invPropFn === null)) {
    return "";
  } else {
    const rparams = xalContractReqParams(reqs, 0n, vt0, tsigs, tenv, null);
    if ((head(rparams) === null)) {
      return "";
    } else {
      const tpstr = xalFmtTypedParamsLoop(params, pkinds, null);
      const vlstrs = xalVlenSpecBinders(vfacts, 0n, null);
      const rcstrs = xalT18RecSpecBinders(rfacts, 0n, null);
      const fixstrs = (
        al_truthy(xalT18NeedsFix61P(ptypes, retTy, xalTenvRmap(tenv)))
          ? xalFix61SpecBinders(params, ptypes, 0n, null)
          : null
      );
      const rstrs = xalAppendFast(vlstrs, xalAppendFast(rcstrs, xalAppendFast(tail(rparams), fixstrs)));
      const allBinders = ((rstrs === null) ? tpstr : ((al_len(tpstr) === 0n) ? xalJoin(rstrs, " ") : (tpstr + " " + xalJoin(rstrs, " "))));
      const pnames = xalFmtParamNames(params, null);
      const vlnames = xalVlenArgNames(vfacts, 0n, null);
      const rcnames = xalT18RecArgNames(rfacts, 0n, null);
      const reqnames = (al_truthy(hasReqs) ? xalRecReqNames(reqs, 0n, null) : null);
      const rnames = xalJoin(xalAppendFast(vlnames, xalAppendFast(rcnames, reqnames)), " ");
      const callArgs = (((al_len(pnames) === 0n) && (al_len(rnames) === 0n)) ? "" : ((al_len(pnames) === 0n) ? rnames : ((al_len(rnames) === 0n) ? pnames : (pnames + " " + rnames))));
      const callRhs = ((al_len(callArgs) === 0n) ? (lname + "_typed") : (lname + "_typed " + callArgs));
      const specRhs = ((al_len(callArgs) === 0n) ? (lname + "_spec") : (lname + "_spec " + callArgs));
      const prop = xalT18RetInvProp(retK, callRhs, xalTenvRmap(tenv));
      const sigBinders = ((al_len(allBinders) === 0n) ? "" : (" " + allBinders));
      const gargs = xalT18GrindArgs(tenv);
      if (((prop === null) || (!(fixstrs === null)))) {
        return "";
      } else if (al_truthy(singleInvSpec)) {
        return ("@[simp, grind =] private theorem __xal_inv_" + lname + sigBinders + " :\n" + "    " + prop + " :=\n" + "  " + specRhs + "\n\n");
      } else {
        return ("set_option linter.unusedSimpArgs false in\n" + "@[simp, grind =] private theorem __xal_inv_" + lname + sigBinders + " :\n" + "    " + prop + " := by\n" + "  (try unfold " + lname + "_typed at *); first | rfl | decide | (simp_all; done) | (try grind [" + gargs + "])\n\n");
      }
    }
  }
}

/** Emits auto-discharged `(_h_recN : aIsRec_<h> p = true := by ...)` binders on `_typed` definitions. */
export function xalT18RecTypedBinders(rfacts: unknown, idx: unknown, tenv: unknown, acc: unknown): unknown {
  if ((rfacts === null)) {
    return reverse(acc);
  } else {
    const rf = head(rfacts);
    const lv = xalLeanVar(head(rf));
    const pn = tail(rf);
    return xalT18RecTypedBinders(tail(rfacts), al_wrap((idx + 1n)), tenv, cons(
      ("(_h_rec" + al_str(idx) + " : " + pn + " " + lv + " = true := " + xalT18ReqTac(tenv) + ")"),
      acc
    ));
  }
}

/** Emits `(_h_recN : aIsRec_<h> p = true)` hypothesis binders on `_spec` and `__xal_inv_*` theorems. */
export function xalT18RecSpecBinders(rfacts: unknown, idx: unknown, acc: unknown): unknown {
  if ((rfacts === null)) {
    return reverse(acc);
  } else {
    const rf = head(rfacts);
    const lv = xalLeanVar(head(rf));
    const pn = tail(rf);
    return xalT18RecSpecBinders(tail(rfacts), al_wrap((idx + 1n)), cons(("(_h_rec" + al_str(idx) + " : " + pn + " " + lv + " = true)"), acc));
  }
}

/** Generates ordered `_h_rec0`, `_h_rec1`, ... hypothesis names forwarded to `_typed`. */
export function xalT18RecArgNames(rfacts: unknown, idx: unknown, acc: unknown): unknown {
  if ((rfacts === null)) {
    return reverse(acc);
  } else {
    return xalT18RecArgNames(tail(rfacts), al_wrap((idx + 1n)), cons(("_h_rec" + al_str(idx)), acc));
  }
}

/** Returns the invariant `Prop` string for a record or refined-container return value `call-rhs`, or nil. */
export function xalT18RetInvProp(retK: unknown, callRhs: string, rmap: unknown): string | null {
  if ((!pairp(retK))) {
    return null;
  } else if (al_eq(head(retK), sym("rec"))) {
    const sn = head(tail(retK));
    const ri = ((rmap === null) ? null : al_map_get_or(rmap, sn, null));
    if ((ri === null)) {
      return null;
    } else {
      return ((al_truthy(xalT18RinfoRefinedP(ri)) ? "aIsRecRef_" : "aIsRec_") + al_sub(sn, al_len(xalT15RecPfx()), al_len(sn)) + " (" + callRhs + ") = true");
    }
  } else if (al_eq(head(retK), sym("rlist"))) {
    return ("aAllList " + nth(5n, retK) + " (" + callRhs + ") = true");
  } else if (al_eq(head(retK), sym("rvec"))) {
    return ("aAllVec " + nth(5n, retK) + " (" + callRhs + ") = true");
  } else if (al_eq(head(retK), sym("rpvec"))) {
    return ("aAllPvec " + nth(5n, retK) + " (" + callRhs + ") = true");
  } else if (al_eq(head(retK), sym("rmap"))) {
    return ("aAllMapVals " + nth(6n, retK) + " (" + callRhs + ") = true");
  } else {
    return null;
  }
}

/** True when any parameter or return type is a record or refined container needing fix61 bounds on `i64` params. */
export function xalT18NeedsFix61P(ptypes: unknown, retTy: unknown, rmap: unknown): boolean {
  return al_or(xalT18TyRecOrCtrP(retTy, rmap), () => xalT18AnyRecOrCtrP(ptypes, rmap));
}

/** True when one type is a record shape or refined-container marker. */
// local
function xalT18TyRecOrCtrP(ty: unknown, rmap: unknown): boolean {
  return al_or(
    xalT18CtrTypeP(ty),
    () => (
      symbolp(ty)
        ? (
          (!(ty === null))
            ? (
              al_truthy(xalT15RecSymOkP(stringDowncase(al_str(ty))))
                ? (al_bool((!(rmap === null))) && al_bool(rmap.has(stringDowncase(al_str(ty)))))
                : null
            )
            : null
        )
        : null
    )
  );
}

/** Loop of xal-t18-ty-rec-or-ctr-p across a list of types. */
// local
function xalT18AnyRecOrCtrP(tys: unknown, rmap: unknown): boolean {
  if ((!pairp(tys))) {
    return null;
  } else if (al_truthy(xalT18TyRecOrCtrP(head(tys), rmap))) {
    return true;
  } else {
    return xalT18AnyRecOrCtrP(tail(tys), rmap);
  }
}

/** Seeds purity lexical bindings with key-size 1 for runtime-guarded exact scalar parameters (`str`, `sym`, `i64`, `int`). */
export function xalT18PureAddTypedParams(params: unknown, ptypes: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const p = head(params);
    const pt = (pairp(ptypes) ? head(ptypes) : null);
    const s = ((symbolp(pt) && (!(pt === null))) ? stringDowncase(al_str(pt)) : "");
    const v = (
      al_truthy(member(s, ["str", "string", "sym", "symbol", "i64", "fixnum", "int", "integer"]))
        ? 1n
        : true
    );
    return xalT18PureAddTypedParams(tail(params), (pairp(ptypes) ? tail(ptypes) : null), mapPut(acc, p, v));
  }
}

/** True when any defun in the program uses a refined record or refined-element container (for forgery audits). */
export function xalT18HasRefinedTypesP(defuns: unknown, rmap: unknown): boolean {
  if ((defuns === null)) {
    return null;
  } else if (al_truthy((() => {
    const d = head(defuns);
    return al_or(xalT18TyRefinedP(al_at(d, 4n), rmap), () => xalT18AnyRefinedP(al_at(d, 3n), rmap));
  })())) {
    return true;
  } else {
    return xalT18HasRefinedTypesP(tail(defuns), rmap);
  }
}

/** True when `ty` is a refined-element container or a refined-field record shape. */
// local
function xalT18TyRefinedP(ty: unknown, rmap: unknown): boolean {
  return al_or(
    xalT18CtrTypeP(ty),
    () => (
      symbolp(ty)
        ? (
          (!(ty === null))
            ? (
              al_truthy(xalT15RecSymOkP(stringDowncase(al_str(ty))))
                ? (
                  (!(rmap === null))
                    ? xalT18RinfoRefinedP(al_map_get_or(rmap, stringDowncase(al_str(ty)), null))
                    : null
                )
                : null
            )
            : null
        )
        : null
    )
  );
}

/** Loop of xal-t18-ty-refined-p over a list of types. */
// local
function xalT18AnyRefinedP(tys: unknown, rmap: unknown): boolean {
  if ((!pairp(tys))) {
    return null;
  } else if (al_truthy(xalT18TyRefinedP(head(tys), rmap))) {
    return true;
  } else {
    return xalT18AnyRefinedP(tail(tys), rmap);
  }
}

/** Boxes a typed Lean expression `s` of kind `k` into an `AVal` term, or nil if unboxable. */
export function xalT18Box(k: unknown, s: string): string | null {
  const bk = xalStripUtd(k);
  if (al_eq(bk, sym("int"))) {
    return ("(AVal.int " + s + ")");
  } else if (al_eq(bk, sym("str"))) {
    return ("(AVal.str " + s + ")");
  } else if ((al_eq(bk, sym("bool")) || al_eq(bk, sym("tbool")))) {
    return ("(aBool " + s + ")");
  } else if ((al_truthy(xalT12SymishP(bk)) || al_truthy(xalT18AvalKindP(bk)) || al_eq(bk, sym("aval")))) {
    return s;
  } else if (al_truthy(xalOptKindP(bk))) {
    const inner = xalT18Box(head(tail(bk)), "__xal_ov");
    if ((inner === null)) {
      return null;
    } else {
      return ("(match " + s + " with | none => AVal.nil | some __xal_ov => " + inner + ")");
    }
  } else {
    return null;
  }
}

/** Unboxes an `AVal` term `s` into kind `k`, returning `(cons k lean-str)` or nil. */
export function xalT18Unbox(k: unknown, s: string): unknown {
  if (al_eq(k, sym("int"))) {
    return cons(sym("int"), ("(aUnboxInt " + s + ")"));
  } else if (al_eq(k, sym("str"))) {
    return cons(sym("str"), ("(aUnboxStr " + s + ")"));
  } else if (al_eq(k, sym("bool"))) {
    return cons(sym("tbool"), ("(aUnboxBool " + s + ")"));
  } else if ((al_truthy(xalT12SymishP(k)) || al_truthy(xalT18AvalKindP(k)))) {
    return cons(k, s);
  } else if (al_truthy(xalOptKindP(k))) {
    const in_ = xalT18Unbox(head(tail(k)), "__xal_ov");
    if ((in_ === null)) {
      return null;
    } else {
      return cons(k, ("(match " + s + " with | AVal.nil => none | __xal_ov => some " + tail(in_) + ")"));
    }
  } else {
    return null;
  }
}

/** Translates a subexpression via either `xal-typed-expr` (`in-c` nil) or `xal-contract-term` (`in-c` t). */
// local
function xalT18Sub(e: unknown, vt: unknown, tsigs: unknown, tenv: unknown, ek: unknown, inC: boolean): unknown {
  if (al_truthy(inC)) {
    return xalContractTerm(e, vt, tsigs, tenv, ek);
  } else {
    return xalTypedExpr(e, vt, tsigs, tenv, null, ek);
  }
}

/** Accepts only runtime-validated kinds (never unvalidated `(utd . K)` or truthiness-only `'tbool`). */
// local
function xalT18ExactKindOkP(actual: unknown, expected: unknown): boolean {
  return (
    (!al_truthy(xalUtdP(actual)))
      ? (
        (!(al_eq(actual, sym("tbool"))))
          ? (
            al_equal(actual, expected)
              ? true
              : al_or(xalT12SymsetFlowOkP(actual, expected), () => xalT18KindFlowOkP(actual, expected))
          )
          : null
      )
      : null
  );
}

/** Translates and boxes a list of elements at kind `ek`. */
// local
function xalT18BoxList(xs: unknown, ek: unknown, vt: unknown, tsigs: unknown, tenv: unknown, inC: boolean, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    const r = xalT18Sub(head(xs), vt, tsigs, tenv, ek, inC);
    if (((r === null) || (!(al_truthy(xalT18ExactKindOkP(head(r), ek)))))) {
      return cons(null, null);
    } else {
      const bx = xalT18Box(head(r), tail(r));
      if ((bx === null)) {
        return cons(null, null);
      } else {
        return xalT18BoxList(tail(xs), ek, vt, tsigs, tenv, inC, cons(bx, acc));
      }
    }
  }
}

/** Translates a `(map k1 v1 ...)` literal for a refined `(rmap kk ek ...)` type using `aMapPutChecked`. */
// local
function xalT18RmapLit(xs: unknown, kk: unknown, ek: unknown, lp: string, vt: unknown, tsigs: unknown, tenv: unknown, inC: boolean, acc: string): string | null {
  if ((xs === null)) {
    return acc;
  } else if ((tail(xs) === null)) {
    return null;
  } else {
    const rk = xalT18Sub(head(xs), vt, tsigs, tenv, kk, inC);
    const rv = xalT18Sub(head(tail(xs)), vt, tsigs, tenv, ek, inC);
    if (((rk === null) ||
      (rv === null) ||
      (!(al_truthy(xalT18ExactKindOkP(head(rk), kk)))) ||
      (!(al_truthy(xalT18ExactKindOkP(head(rv), ek)))))) {
      return null;
    } else {
      const bk = xalT18Box(head(rk), tail(rk));
      const bv = xalT18Box(head(rv), tail(rv));
      if (((bk === null) || (bv === null))) {
        return null;
      } else {
        return xalT18RmapLit(tail(tail(xs)), kk, ek, lp, vt, tsigs, tenv, inC, ("(aMapPutChecked " + lp + " " + acc + " " + bk + " " + bv + ")"));
      }
    }
  }
}

/** Translates a `(map ':k1 v1 ...)` literal for a record `(rec sname)` type using `aMapPut`. */
// local
function xalT18RecLit(xs: unknown, ri: unknown, vt: unknown, tsigs: unknown, tenv: unknown, inC: boolean, acc: string): string | null {
  if ((xs === null)) {
    return acc;
  } else if ((tail(xs) === null)) {
    return null;
  } else {
    const kstr = xalT15LitKey(head(xs));
    if ((kstr === null)) {
      return null;
    } else {
      const f = xalT18FindField(al_at(ri, 2n), kstr);
      const fk = ((f === null) ? null : xalTypeKind(al_at(f, 2n), xalTenvSmap(tenv), xalTenvDmap(tenv)));
      const rv = xalT18Sub(head(tail(xs)), vt, tsigs, tenv, fk, inC);
      if (((rv === null) || ((!(fk === null)) && (!(al_truthy(xalT18ExactKindOkP(head(rv), fk))))))) {
        return null;
      } else {
        const bv = xalT18Box(head(rv), tail(rv));
        if ((bv === null)) {
          return null;
        } else {
          return xalT18RecLit(tail(tail(xs)), ri, vt, tsigs, tenv, inC, ("(aMapPut " + acc + " (AVal.sym " + xalLeanStr(kstr) + ") " + bv + ")"));
        }
      }
    }
  }
}

/** Looks up canonical record field info by lowercased keyword key string. */
// local
function xalT18FindField(fs: unknown, k: string): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(al_at(head(fs), 0n), k)) {
    return head(fs);
  } else {
    return xalT18FindField(tail(fs), k);
  }
}

/** Translates record operations (`get`, `get-or`, `has`, `put`, `del`, `len`) on a record receiver `r0` of kind `(rec sname)`. */
// local
function xalT18RecOp(hd: unknown, args: unknown, len_2: unknown, r0: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, inC: boolean): unknown {
  const sn = head(tail(head(r0)));
  const rmap = xalTenvRmap(tenv);
  const ri = ((rmap === null) ? null : al_map_get_or(rmap, sn, null));
  if ((ri === null)) {
    return null;
  } else if (((al_eq(hd, sym("len")) || al_eq(hd, sym("map-len"))) && (len_2 === 1n))) {
    if (al_truthy(al_at(ri, 1n))) {
      return cons(sym("int"), ("(Int.ofNat (aMapLenN " + tail(r0) + "))"));
    } else {
      return null;
    }
  } else if ((len_2 < 2n)) {
    return null;
  } else {
    const kstr = xalT15LitKey(nth(1n, args));
    const f = ((kstr === null) ? null : xalT18FindField(al_at(ri, 2n), kstr));
    if ((f === null)) {
      return null;
    } else {
      const lk = ("(AVal.sym " + xalLeanStr(kstr) + ")");
      const fk = xalTypeKind(al_at(f, 2n), xalTenvSmap(tenv), xalTenvDmap(tenv));
      const req = al_at(f, 1n);
      if (((al_eq(hd, sym("has")) || al_eq(hd, sym("map-has"))) && (len_2 === 2n))) {
        const em = ("(aMapHasB " + tail(r0) + " " + lk + ")");
        return cons(sym("bool"), (al_truthy(propCtx) ? (em + " = true") : em));
      } else if (((al_eq(hd, sym("get")) || al_eq(hd, sym("map-get"))) && (len_2 === 2n) && (!(fk === null)))) {
        const rd = ("(aMapGet " + tail(r0) + " " + lk + ")");
        if ((al_truthy(req) ||
          (symbolp(nth(0n, args)) && al_truthy(xalT18VtHasP(vt, nth(0n, args), nth(1n, args)))))) {
          return xalT18Unbox(fk, rd);
        } else if ((al_eq(fk, sym("int")) || al_eq(fk, sym("str")) || al_truthy(xalT12SymishP(fk)))) {
          const ub = xalT18Unbox(fk, rd);
          if ((ub === null)) {
            return null;
          } else {
            return cons(
              [sym("opt"), fk],
              ("(if aMapHasB " + tail(r0) + " " + lk + " then some " + tail(ub) + " else none)")
            );
          }
        } else {
          return null;
        }
      } else if (((al_eq(hd, sym("get-or")) || al_eq(hd, sym("map-get-or"))) &&
        (len_2 === 3n) &&
        (!(fk === null)))) {
        const rd = xalT18Sub(nth(2n, args), vt, tsigs, tenv, fk, inC);
        if (((rd === null) || (!(al_truthy(xalT18ExactKindOkP(head(rd), fk)))))) {
          return null;
        } else {
          const bd = xalT18Box(head(rd), tail(rd));
          if ((bd === null)) {
            return null;
          } else {
            return xalT18Unbox(fk, ("(aMapGetOr " + tail(r0) + " " + lk + " " + bd + ")"));
          }
        }
      } else if (((al_eq(hd, sym("put")) || al_eq(hd, sym("map-put"))) && (len_2 === 3n) && (!(fk === null)))) {
        const rv = xalT18Sub(nth(2n, args), vt, tsigs, tenv, fk, inC);
        if (((rv === null) || (!(al_truthy(xalT18ExactKindOkP(head(rv), fk)))))) {
          return null;
        } else {
          const bv = xalT18Box(head(rv), tail(rv));
          if ((bv === null)) {
            return null;
          } else {
            return cons(head(r0), ("(aMapPut " + tail(r0) + " " + lk + " " + bv + ")"));
          }
        }
      } else if (((al_eq(hd, sym("del")) || al_eq(hd, sym("map-del"))) && (len_2 === 2n) && (!al_truthy(req)))) {
        return cons(head(r0), ("(aMapDel " + tail(r0) + " " + lk + ")"));
      } else {
        return null;
      }
    }
  }
}

/** Translates operations on a refined list `(rlist ek ...)` receiver. */
// local
function xalT18RlistOp(hd: unknown, args: unknown, len_2: unknown, r0: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, inC: boolean): unknown {
  const ek = head(tail(head(r0)));
  if ((al_eq(hd, sym("null")) && (len_2 === 1n))) {
    const em = ("(" + tail(r0) + " = AVal.nil)");
    return cons(sym("bool"), (al_truthy(propCtx) ? em : ("(decide " + em + ")")));
  } else if (((al_eq(hd, sym("len")) || al_eq(hd, sym("length"))) && (len_2 === 1n))) {
    return cons(sym("int"), ("(aLenAcc " + tail(r0) + " 0)"));
  } else if ((al_eq(hd, sym("car")) && (len_2 === 1n))) {
    if ((symbolp(head(args)) && al_truthy(xalT18VtNonnullP(vt, head(args))))) {
      return xalT18Unbox(ek, ("(aCar " + tail(r0) + ")"));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("cdr")) && (len_2 === 1n))) {
    return cons(head(r0), ("(aCdr " + tail(r0) + ")"));
  } else if ((al_eq(hd, sym("reverse")) && (len_2 === 1n))) {
    return cons(head(r0), ("(aReverse " + tail(r0) + ")"));
  } else if ((al_eq(hd, sym("list-head-or")) && (len_2 === 2n))) {
    const rd = xalT18Sub(nth(1n, args), vt, tsigs, tenv, ek, inC);
    if (((rd === null) || (!(al_truthy(xalT18ExactKindOkP(head(rd), ek)))))) {
      return null;
    } else {
      const bd = xalT18Box(head(rd), tail(rd));
      if ((bd === null)) {
        return null;
      } else {
        return xalT18Unbox(ek, ("(aListHeadOr " + tail(r0) + " " + bd + ")"));
      }
    }
  } else if ((al_eq(hd, sym("append")) && (len_2 === 2n))) {
    const r1 = xalT18Sub(nth(1n, args), vt, tsigs, tenv, head(r0), inC);
    if (((r1 === null) || (!(al_truthy(xalT18KindFlowOkP(head(r1), head(r0))))))) {
      return null;
    } else {
      return cons(head(r0), ("(aAppend " + tail(r0) + " " + tail(r1) + ")"));
    }
  } else {
    return null;
  }
}

/** Translates operations on a refined vector `(rvec ek ... lp)` receiver. */
// local
function xalT18RvecOp(hd: unknown, args: unknown, len_2: unknown, r0: unknown, vt: unknown, tsigs: unknown, tenv: unknown, inC: boolean): unknown {
  const ek = head(tail(head(r0)));
  const lp = nth(5n, head(r0));
  if (((al_eq(hd, sym("len")) || al_eq(hd, sym("vec-len"))) && (len_2 === 1n))) {
    return cons(sym("int"), ("(aUnboxInt (aVecLen " + tail(r0) + "))"));
  } else if (((al_eq(hd, sym("vec-ref")) || al_eq(hd, sym("at"))) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt))))) {
      return null;
    } else {
      const ri = xalT18Sub(nth(1n, args), vt, tsigs, tenv, sym("int"), inC);
      if (((ri === null) || (!(al_truthy(xalnTagP(ri, sym("int"))))))) {
        return null;
      } else {
        return xalT18Unbox(ek, ("(aVecRef " + tail(r0) + " (AVal.int " + tail(ri) + "))"));
      }
    }
  } else if ((al_eq(hd, sym("vec-get-or")) && (len_2 === 3n))) {
    const ri = xalT18Sub(nth(1n, args), vt, tsigs, tenv, sym("int"), inC);
    const rd = xalT18Sub(nth(2n, args), vt, tsigs, tenv, ek, inC);
    if (((ri === null) ||
      (!(al_truthy(xalnTagP(ri, sym("int"))))) ||
      (rd === null) ||
      (!(al_truthy(xalT18ExactKindOkP(head(rd), ek)))))) {
      return null;
    } else {
      const bd = xalT18Box(head(rd), tail(rd));
      if ((bd === null)) {
        return null;
      } else {
        return xalT18Unbox(ek, ("(aVecGetOr " + tail(r0) + " (AVal.int " + tail(ri) + ") " + bd + ")"));
      }
    }
  } else if (((al_eq(hd, sym("vec-set")) || al_eq(hd, sym("put"))) && (len_2 === 3n))) {
    if ((!(al_truthy(xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt))))) {
      return null;
    } else {
      const ri = xalT18Sub(nth(1n, args), vt, tsigs, tenv, sym("int"), inC);
      const rv = xalT18Sub(nth(2n, args), vt, tsigs, tenv, ek, inC);
      if (((ri === null) ||
        (!(al_truthy(xalnTagP(ri, sym("int"))))) ||
        (rv === null) ||
        (!(al_truthy(xalT18ExactKindOkP(head(rv), ek)))))) {
        return null;
      } else {
        const bv = xalT18Box(head(rv), tail(rv));
        if ((bv === null)) {
          return null;
        } else {
          return cons(
            head(r0),
            ("(aVecSetChecked " + lp + " " + tail(r0) + " (AVal.int " + tail(ri) + ") " + bv + ")")
          );
        }
      }
    }
  } else {
    return null;
  }
}

/** Translates operations on a refined map `(rmap kk ek ... lp)` receiver. */
// local
function xalT18RmapOp(hd: unknown, args: unknown, len_2: unknown, r0: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, inC: boolean): unknown {
  const kk = nth(1n, head(r0));
  const ek = nth(2n, head(r0));
  const lp = nth(6n, head(r0));
  if (((al_eq(hd, sym("len")) || al_eq(hd, sym("map-len"))) && (len_2 === 1n))) {
    return cons(sym("int"), ("(Int.ofNat (aMapLenN " + tail(r0) + "))"));
  } else if ((len_2 < 2n)) {
    return null;
  } else {
    const rk = xalT18Sub(nth(1n, args), vt, tsigs, tenv, kk, inC);
    if (((rk === null) || (!(al_truthy(xalT18ExactKindOkP(head(rk), kk)))))) {
      return null;
    } else {
      const bk = xalT18Box(head(rk), tail(rk));
      if ((bk === null)) {
        return null;
      } else if (((al_eq(hd, sym("has")) || al_eq(hd, sym("map-has"))) &&
        (len_2 === 2n) &&
        (al_eq(kk, sym("str")) || al_eq(kk, sym("sym"))))) {
        const em = ("(aMapHasB " + tail(r0) + " " + bk + ")");
        return cons(sym("bool"), (al_truthy(propCtx) ? (em + " = true") : em));
      } else if (((al_eq(hd, sym("get")) || al_eq(hd, sym("map-get"))) &&
        (len_2 === 2n) &&
        (al_eq(kk, sym("str")) || al_eq(kk, sym("sym"))))) {
        if ((symbolp(nth(0n, args)) && al_truthy(xalT18VtHasP(vt, nth(0n, args), nth(1n, args))))) {
          return xalT18Unbox(ek, ("(aMapGet " + tail(r0) + " " + bk + ")"));
        } else {
          return null;
        }
      } else if (((al_eq(hd, sym("get-or")) || al_eq(hd, sym("map-get-or"))) &&
        (len_2 === 3n) &&
        (al_eq(kk, sym("str")) || al_eq(kk, sym("sym"))))) {
        const rd = xalT18Sub(nth(2n, args), vt, tsigs, tenv, ek, inC);
        if (((rd === null) || (!(al_truthy(xalT18ExactKindOkP(head(rd), ek)))))) {
          return null;
        } else {
          const bd = xalT18Box(head(rd), tail(rd));
          if ((bd === null)) {
            return null;
          } else {
            return xalT18Unbox(ek, ("(aMapGetOr " + tail(r0) + " " + bk + " " + bd + ")"));
          }
        }
      } else if (((al_eq(hd, sym("put")) || al_eq(hd, sym("map-put"))) && (len_2 === 3n))) {
        const rv = xalT18Sub(nth(2n, args), vt, tsigs, tenv, ek, inC);
        if (((rv === null) || (!(al_truthy(xalT18ExactKindOkP(head(rv), ek)))))) {
          return null;
        } else {
          const bv = xalT18Box(head(rv), tail(rv));
          if ((bv === null)) {
            return null;
          } else {
            return cons(head(r0), ("(aMapPutChecked " + lp + " " + tail(r0) + " " + bk + " " + bv + ")"));
          }
        }
      } else if (((al_eq(hd, sym("del")) || al_eq(hd, sym("map-del"))) && (len_2 === 2n))) {
        return cons(head(r0), ("(aMapDel " + tail(r0) + " " + bk + ")"));
      } else {
        return null;
      }
    }
  }
}

/** Dispatches Wave-T18 container and record operations in typed expressions (`in-c` nil) and contract terms (`in-c` t). */
export function xalT18ExprDispatch(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, expectedK: unknown, inC: boolean): unknown {
  if ((al_eq(hd, sym("list")) && pairp(expectedK) && al_eq(head(expectedK), sym("rlist")))) {
    const rs = xalT18BoxList(args, head(tail(expectedK)), vt, tsigs, tenv, inC, null);
    if ((head(rs) === null)) {
      return null;
    } else {
      return cons(expectedK, ("(aList [" + xalJoin(tail(rs), ", ") + "])"));
    }
  } else if ((al_eq(hd, sym("cons")) && (len_2 === 2n))) {
    const r1 = xalT18Sub(nth(1n, args), vt, tsigs, tenv, expectedK, inC);
    if (((r1 === null) || (!(pairp(head(r1)) && al_eq(head(head(r1)), sym("rlist")))))) {
      return null;
    } else {
      const ek = head(tail(head(r1)));
      const r0 = xalT18Sub(nth(0n, args), vt, tsigs, tenv, ek, inC);
      if (((r0 === null) || (!(al_truthy(xalT18ExactKindOkP(head(r0), ek)))))) {
        return null;
      } else {
        const b0 = xalT18Box(head(r0), tail(r0));
        if ((b0 === null)) {
          return null;
        } else {
          return cons(head(r1), ("(aCons " + b0 + " " + tail(r1) + ")"));
        }
      }
    }
  } else if ((al_eq(hd, sym("nth")) && (len_2 === 2n))) {
    const r1 = xalT18Sub(nth(1n, args), vt, tsigs, tenv, null, inC);
    if (((r1 === null) ||
      (!(pairp(head(r1)) && al_eq(head(head(r1)), sym("rlist")))) ||
      (!(al_truthy(xalVecIdxSafeP(nth(1n, args), nth(0n, args), vt)))))) {
      return null;
    } else {
      const ri = xalT18Sub(nth(0n, args), vt, tsigs, tenv, sym("int"), inC);
      if (((ri === null) || (!(al_truthy(xalnTagP(ri, sym("int"))))))) {
        return null;
      } else {
        return xalT18Unbox(head(tail(head(r1))), ("(aNth (AVal.int " + tail(ri) + ") " + tail(r1) + ")"));
      }
    }
  } else if ((al_eq(hd, sym("vec")) && pairp(expectedK) && al_eq(head(expectedK), sym("rvec")))) {
    const rs = xalT18BoxList(args, head(tail(expectedK)), vt, tsigs, tenv, inC, null);
    if ((head(rs) === null)) {
      return null;
    } else {
      return cons(expectedK, ("(AVal.vec [" + xalJoin(tail(rs), ", ") + "])"));
    }
  } else if ((al_eq(hd, sym("make-map")) &&
    (len_2 === 0n) &&
    pairp(expectedK) &&
    al_eq(head(expectedK), sym("rmap")))) {
    return cons(expectedK, "aMapEmpty");
  } else if ((al_eq(hd, sym("map")) && pairp(expectedK) && al_eq(head(expectedK), sym("rmap")))) {
    const s = xalT18RmapLit(args, nth(1n, expectedK), nth(2n, expectedK), nth(6n, expectedK), vt, tsigs, tenv, inC, "aMapEmpty");
    if ((s === null)) {
      return null;
    } else {
      return cons(expectedK, s);
    }
  } else if ((al_eq(hd, sym("map")) && pairp(expectedK) && al_eq(head(expectedK), sym("rec")))) {
    const rmap = xalTenvRmap(tenv);
    const ri = ((rmap === null) ? null : al_map_get_or(rmap, head(tail(expectedK)), null));
    if ((ri === null)) {
      return null;
    } else {
      const s = xalT18RecLit(args, ri, vt, tsigs, tenv, inC, "aMapEmpty");
      if ((s === null)) {
        return null;
      } else {
        return cons(expectedK, s);
      }
    }
  } else if (((len_2 >= 1n) &&
    al_truthy(member(
      hd,
      [
        sym("null"),
        sym("len"),
        sym("length"),
        sym("car"),
        sym("cdr"),
        sym("reverse"),
        sym("list-head-or"),
        sym("append"),
        sym("vec-len"),
        sym("vec-ref"),
        sym("at"),
        sym("vec-get-or"),
        sym("vec-set"),
        sym("get"),
        sym("map-get"),
        sym("get-or"),
        sym("map-get-or"),
        sym("has"),
        sym("map-has"),
        sym("put"),
        sym("map-put"),
        sym("del"),
        sym("map-del"),
        sym("map-len")
      ]
    )))) {
    const r0 = xalT18Sub(nth(0n, args), vt, tsigs, tenv, null, inC);
    if (((r0 === null) || (!pairp(head(r0))))) {
      return null;
    } else if (al_eq(head(head(r0)), sym("rec"))) {
      return xalT18RecOp(hd, args, len_2, r0, vt, tsigs, tenv, propCtx, inC);
    } else if (al_eq(head(head(r0)), sym("rlist"))) {
      return xalT18RlistOp(hd, args, len_2, r0, vt, tsigs, tenv, propCtx, inC);
    } else if (al_eq(head(head(r0)), sym("rvec"))) {
      return xalT18RvecOp(hd, args, len_2, r0, vt, tsigs, tenv, inC);
    } else if (al_eq(head(head(r0)), sym("rmap"))) {
      return xalT18RmapOp(hd, args, len_2, r0, vt, tsigs, tenv, propCtx, inC);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

