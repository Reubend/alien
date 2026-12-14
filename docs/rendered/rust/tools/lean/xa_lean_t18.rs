// [Alien pure view (rust) | 72 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Emits core unboxing helpers, typed AVal element predicates, and checked write wrappers.
// local
fn xal_emit_prelude_t18_core() -> String {
    bytes_concat(
        vec![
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
    )
}

/// Emits list quantifier lemmas proved by structural recursion over AVal pair chains.
// local
fn xal_emit_prelude_t18_list() -> String {
    bytes_concat(
        vec![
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
    )
}

/// Emits vector quantifier lemmas and monotonicity over AVal.vec element lists.
// local
fn xal_emit_prelude_t18_vec() -> String {
    bytes_concat(
        vec![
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
    )
}

/// Emits map/record association-list structural lemmas for remove, nodup, and length.
// local
fn xal_emit_prelude_t18_map_list() -> String {
    bytes_concat(
        vec![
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
    )
}

/// Emits map/record `AVal.sym`-keyed put and del preservation lemmas.
// local
fn xal_emit_prelude_t18_map_sym() -> String {
    bytes_concat(
        vec![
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
    )
}

/// Emits map-value pair list and get-or lemmas.
// local
fn xal_emit_prelude_t18_mapvals_get() -> String {
    bytes_concat(
        vec![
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
    )
}

/// Emits map-value quantifier operations, checked write wrappers, and monotonicity lemmas.
// local
fn xal_emit_prelude_t18_mapvals_ops() -> String {
    bytes_concat(
        vec![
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
    )
}

/// Concatenates all Wave-T18 prelude definitions and proved lemmas for the final prelude stage.
pub fn xal_emit_prelude_t18() -> String {
    bytes_concat(
        vec![
            xal_emit_prelude_t18_core(),
            xal_emit_prelude_t18_list(),
            xal_emit_prelude_t18_vec(),
            xal_emit_prelude_t18_map_list(),
            xal_emit_prelude_t18_map_sym(),
            xal_emit_prelude_t18_mapvals_get(),
            xal_emit_prelude_t18_mapvals_ops()
        ]
    )
}

/// Export list of all Wave-T18 prelude declarations re-exported into each self-test namespace.
pub fn xal_emit_prelude_t18_exports() -> String {
    bytes_concat(
        vec![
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
    )
}

/// Comma-separated lemma list handed to `grind` for container and record obligation discharge.
pub fn xal_t18_grind_base() -> String {
    concat("aAllList_car, aAllList_cdr, aAllList_cons, aAllList_headOr, aAllList_nth, aAllList_append, aAllList_reverse, ", "aAllVec_ref, aAllVec_getOr, aAllVec_set, aVecLen_set_vec, aVecSetChecked_eq, aMapPutChecked_eq, ", "aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, ", "aAllMapVals_put_str, aAllMapVals_put_sym, aAllMapVals_put_isSym, aAllMapVals_del_str, aAllMapVals_del_sym, aAllMapVals_del_isSym, ", "aIsMap_put_sym, aIsMap_del_sym, aMapNoDup_put_sym, aMapNoDup_del_sym, ", "aMapHasB_put_sym_same, aMapHasB_put_sym_ne, aMapGet_put_sym_same, aMapGet_put_sym_ne, ", "aMapHasB_del_sym_same, aMapHasB_del_sym_ne, aMapGet_del_sym_ne, aMapLenN_put_sym, aMapLenN_del_sym, ", "aMapGetOr_sym_of_has, aMapGetOr_sym_of_not_has, ", "aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, ", "aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, ", "aSymPred, aSymPred_val, aSymPred_noErr, aIn61, aIsInt, aIsStr, aIsSym, aIsMap, aIsErr, ", "aUnboxInt, aUnboxStr, aUnboxBool, aLenAcc")
}

/// Collects `aIsRec_<h>` and `aIsRecRef_<h>` names for every shape in `rmap`, for `grind` hints.
pub fn xal_t18_rec_pred_names(rmap: Val) -> Vec<String> {
    if rmap.is_none() {
        None
    } else {
        xal_t18_rec_pred_names_loop(map_keys(rmap), rmap, None)
    }
}

/// Loop of xal-t18-rec-pred-names over registered shape names.
// local
fn xal_t18_rec_pred_names_loop(ks: Val, rmap: Val, acc: Val) -> Vec<String> {
    if ks.is_none() {
        reverse(acc)
    } else {
        let sn = head(ks);
        let h = (&sn[xal_t15_rec_pfx().len()..sn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let ri = rmap.get(sn);
        let acc1 = cons(concat("aIsRec_", h), acc);
        let acc2 = if al_truthy(&(xal_t18_rinfo_refined_p(ri))) {
            cons(concat("aIsRecRef_", h), acc1)
        } else {
            acc1
        };
        xal_t18_rec_pred_names_loop(tail(ks), rmap, acc2)
    }
}

/// Builds the full `grind [...]` argument list combining base T18 lemmas and active record predicates.
pub fn xal_t18_grind_args(tenv: Val) -> String {
    let rns = xal_t18_rec_pred_names(xal_tenv_rmap(tenv));
    if rns.is_none() {
        xal_t18_grind_base()
    } else {
        concat(xal_join(rns, ", "), ", ", xal_t18_grind_base())
    }
}

/// Builds the auto-discharge tactic string for `_h_reqN` and `_h_recN` binders.
pub fn xal_t18_req_tac(tenv: Val) -> String {
    concat("by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | ", "(grind [", xal_t18_grind_args(tenv), "]) | ", "(simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega)")
}

/// True when a record shape info `#(sname closed fields)` carries at least one field refinement predicate.
pub fn xal_t18_rinfo_refined_p(ri: Val) -> bool {
    if ri.is_none() {
        None
    } else {
        xal_t18_fields_refined_p(al_at(ri, 2))
    }
}

/// Loop of xal-t18-rinfo-refined-p over canonical field vectors.
// local
fn xal_t18_fields_refined_p(fs: Val) -> bool {
    if fs.is_none() {
        None
    } else if (!((al_at(head(fs), 5)).is_none())) {
        true
    } else {
        xal_t18_fields_refined_p(tail(fs))
    }
}

/// Translates an integer arithmetic expression over `binder` (an `Int` variable) into Lean `Int` syntax, or nil.
// local
fn xal_t18_int_term(e: Val, binder: Val, bvar: String, bkind: Symbol) -> Option<String> {
    if (numberp(e) && (!f64p(e))) {
        xal_lean_int(e)
    } else if (al_eq(e, binder) && al_eq(bkind, sym("int"))) {
        bvar
    } else if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))) && symbolp(head(e)))) {
        None
    } else {
        let hd = head(e);
        let args = tail(e);
        let n = xal_proper_list_len(tail(e));
        if ((al_eq(hd, sym("string-length")) || al_eq(hd, sym("len"))) &&
            (n == 1) &&
            al_eq(head(args), binder) &&
            al_eq(bkind, sym("str"))) {
            concat("(Int.ofNat (", bvar, ").length)")
        } else if (al_eq(hd, sym("-")) && (n == 1)) {
            let a = xal_t18_int_term(head(args), binder, bvar, bkind);
            if a.is_none() {
                None
            } else {
                concat("(0 - ", a, ")")
            }
        } else if (al_truthy(&(member(hd, vec![sym("+"), sym("-"), sym("*")]))) && (n == 2)) {
            let a = xal_t18_int_term(nth(0, args), binder, bvar, bkind);
            let b = xal_t18_int_term(nth(1, args), binder, bvar, bkind);
            if (a.is_none() || b.is_none()) {
                None
            } else {
                concat("(", a, " ", hd.to_string(), " ", b, ")")
            }
        } else if (al_truthy(&(member(hd, vec![sym("/"), sym("mod")]))) &&
            (n == 2) &&
            numberp(nth(1, args)) &&
            (!(f64p(nth(1, args)))) &&
            (!(nth(1, args) == 0))) {
            let a = xal_t18_int_term(nth(0, args), binder, bvar, bkind);
            if a.is_none() {
                None
            } else {
                concat("(", (if al_eq(hd, sym("/")) { "Int.fdiv" } else { "Int.fmod" }), " ", a, " ", xal_lean_int(nth(1, args)), ")")
            }
        } else {
            None
        }
    }
}

/// Translates a boolean refinement predicate over `binder` of kind `'int`, `'str`, or `'sym` into a Lean `Bool` expr.
pub fn xal_t18_pred_bool(p: Val, binder: Val, bvar: String, bkind: Symbol) -> Option<String> {
    if al_eq(p, true) {
        "true"
    } else if p.is_none() {
        "false"
    } else if (!(pairp(p) && al_truthy(&(xal_proper_list_p(p))) && symbolp(head(p)))) {
        None
    } else {
        let hd = head(p);
        let args = tail(p);
        let n = xal_proper_list_len(tail(p));
        if ((al_eq(hd, sym("and")) || al_eq(hd, sym("or"))) && (n >= 1)) {
            xal_t18_pred_bool_join(args, binder, bvar, bkind, (if al_eq(hd, sym("and")) { " && " } else { " || " }), None)
        } else if (al_eq(hd, sym("not")) && (n == 1)) {
            let r = xal_t18_pred_bool(head(args), binder, bvar, bkind);
            if r.is_none() {
                None
            } else {
                concat("(!", r, ")")
            }
        } else if (al_truthy(&(member(hd, vec![sym("<"), sym("<="), sym(">"), sym(">="), sym("=")]))) && (n == 2)) {
            let a = xal_t18_int_term(nth(0, args), binder, bvar, bkind);
            let b = xal_t18_int_term(nth(1, args), binder, bvar, bkind);
            let op = {
                let __xar_case_k = hd;
                if __xar_case_k == sym("<") {
                    "<"
                } else if __xar_case_k == sym("<=") {
                    "≤"
                } else if __xar_case_k == sym(">") {
                    ">"
                } else if __xar_case_k == sym(">=") {
                    "≥"
                } else {
                    "="
                }
            };
            if (a.is_none() || b.is_none()) {
                None
            } else {
                concat("(decide (", a, " ", op, " ", b, "))")
            }
        } else if ((al_eq(hd, sym("eq")) || al_eq(hd, sym("equal"))) && (n == 2) && al_eq(bkind, sym("sym"))) {
            let a = nth(0, args);
            let b = nth(1, args);
            let sn = (if (al_eq(a, binder) && (!xal_t12_symlit_name(b).is_none())) { xal_t12_symlit_name(b) } else { (if (al_eq(b, binder) && (!xal_t12_symlit_name(a).is_none())) { xal_t12_symlit_name(a) } else { None }) });
            if sn.is_none() {
                None
            } else {
                concat("(decide (", bvar, " = AVal.sym ", xal_lean_str(sn), "))")
            }
        } else if (al_eq(hd, sym("equal")) && (n == 2) && al_eq(bkind, sym("str"))) {
            let a = nth(0, args);
            let b = nth(1, args);
            let sv = (if (al_eq(a, binder) && stringp(b)) { b } else { (if (al_eq(b, binder) && stringp(a)) { a } else { None }) });
            if sv.is_none() {
                None
            } else {
                concat("(decide (", bvar, " = ", xal_lean_bytes(sv), "))")
            }
        } else {
            None
        }
    }
}

/// Joins a non-empty list of boolean predicate expressions with `&&` or `||`.
// local
fn xal_t18_pred_bool_join(ps: Val, binder: Val, bvar: String, bkind: Symbol, op: String, acc: Val) -> Option<String> {
    if ps.is_none() {
        let xs = reverse(acc);
        if tail(xs).is_none() {
            head(xs)
        } else {
            concat("(", xal_join(xs, op), ")")
        }
    } else {
        let r = xal_t18_pred_bool(head(ps), binder, bvar, bkind);
        if r.is_none() {
            None
        } else {
            xal_t18_pred_bool_join(tail(ps), binder, bvar, bkind, op, cons(r, acc))
        }
    }
}

/// Maps a refined alias base type symbol to its `(pred-wrapper . bkind)` pair, or nil if unmodelled.
pub fn xal_t18_base_wrap(base: Val) -> Val {
    if (!(symbolp(base) && (!base.is_none()))) {
        None
    } else {
        let s = string_downcase(base.to_string());
        if ((s == "i64") || (s == "fixnum")) {
            cons("aFix61Pred", sym("int"))
        } else if ((s == "int") || (s == "integer")) {
            cons("aIntPred", sym("int"))
        } else if ((s == "str") || (s == "string")) {
            cons("aStrPred", sym("str"))
        } else if ((s == "sym") || (s == "symbol")) {
            cons("aSymPred", sym("sym"))
        } else {
            None
        }
    }
}

/// Builds the Lean `AVal -> Bool` predicate term for `(base binder preds)` (nil if outside the modelled subset).
pub fn xal_t18_elem_pred_lean(base: Val, binder: Val, preds: Val) -> Option<String> {
    let bw = xal_t18_base_wrap(base);
    if (bw.is_none() || preds.is_none()) {
        None
    } else {
        let bvar = xal_lean_var(binder);
        let body = xal_t18_pred_bool_join(preds, binder, bvar, tail(bw), " && ", None);
        if body.is_none() {
            None
        } else {
            concat("(", head(bw), " (fun ", bvar, " => ", body, "))")
        }
    }
}

/// Translates a T15 record field's refinement list over `__xal_fld` into a Lean `Bool` expression on `rd`, or `'bad`.
pub fn xal_t18_rec_field_ref_lean(base: Val, preds: Val, rd: String) -> Val {
    let lp = xal_t18_elem_pred_lean(base, sym("__xal_fld"), preds);
    if lp.is_none() {
        sym("bad")
    } else {
        concat("(", lp, " ", rd, ")")
    }
}

/// Recognizes the internal refined-container type marker `(__xal_t18_ctr ...)`.
pub fn xal_t18_ctr_type_p(ty: Val) -> bool {
    (pairp(ty) && al_eq(head(ty), sym("__xal_t18_ctr")))
}

/// Recognizes an internal Wave-T18 contract form `(__xal_t18_all ...)` or `(__xal_t18_rec ...)`.
pub fn xal_t18_contract_head_p(hd: Val) -> bool {
    (al_eq(hd, sym("__xal_t18_all")) || al_eq(hd, sym("__xal_t18_rec")))
}

/// True when `ty` mentions any refined alias or inline refinement anywhere inside it.
pub fn xal_t18_has_ref_anywhere_p(ty: Val, amap: Val, tmap: Val, depth: i64) -> bool {
    if (depth <= 0) {
        true
    } else if (symbolp(ty) && (!ty.is_none())) {
        (amap.contains_key(ty) && al_eq(head(amap.get(ty)), sym("refine")))
    } else if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))))) {
        None
    } else if al_eq(head(ty), sym("quote")) {
        None
    } else if al_truthy(&(xal_t12_refine_form_p(ty, tmap))) {
        true
    } else {
        xal_t18_has_ref_list_p(tail(ty), amap, tmap, al_wrap((depth - 1)))
    }
}

/// Loop of xal-t18-has-ref-anywhere-p across a list of type arguments.
// local
fn xal_t18_has_ref_list_p(xs: Val, amap: Val, tmap: Val, depth: i64) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t18_has_ref_anywhere_p(head(xs), amap, tmap, depth))) {
        true
    } else {
        xal_t18_has_ref_list_p(tail(xs), amap, tmap, depth)
    }
}

/// Maps an unrefined map key type symbol to its supported internal kind (`'str`, `'sym`, `'int`), or nil.
// local
fn xal_t18_map_key_kind(kty: Val) -> Val {
    if (!(symbolp(kty) && (!kty.is_none()))) {
        None
    } else {
        let s = string_downcase(kty.to_string());
        if ((s == "str") || (s == "string")) {
            sym("str")
        } else if ((s == "sym") || (s == "symbol")) {
            sym("sym")
        } else if ((s == "i64") || (s == "fixnum") || (s == "int") || (s == "integer")) {
            sym("int")
        } else {
            None
        }
    }
}

/// True when `hs` is a built-in container or compound type head where an unmodelled nested refinement must fail closed.
pub fn xal_t18_compound_ctr_head_p(hs: String) -> bool {
    (!((member(hs, vec!["list", "vec", "vector", "pvec", "map", "pair", "tuple", "or", "pid", "future"])).is_none()))
}

/// Resolves a refined-element container type `(list R)` / `(vec R)` / `(pvec R)` / `(map K R)` into
/// `(vec 'ok new-type fact)`, `(vec 'none)` when `ty` is not a refined container, or `(vec nil err-msg)`
/// when `ty` uses an unmodelled nested/key/inline refined container shape (fail closed).
pub fn xal_t18_rw_container(ty: Val, subject: Val, amap: Val, tmap: Val) -> Vec<Val> {
    if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty)))) {
        vec![sym("none")]
    } else {
        let hs = xal_unbang_type_str(head(ty));
        let args = tail(ty);
        let n = xal_proper_list_len(args);
        if (((hs == "list") || (hs == "vec") || (hs == "vector") || (hs == "pvec")) && (n == 1)) {
            let elem = head(args);
            let ck = (if (hs == "list") { sym("list") } else { (if (hs == "pvec") { sym("pvec") } else { sym("vec") }) });
            xal_t18_rw_ctr_elem(ty, ck, None, elem, subject, amap, tmap)
        } else if ((hs == "map") && (n == 2)) {
            let kty = nth(0, args);
            let vty = nth(1, args);
            if al_truthy(&(xal_t18_has_ref_anywhere_p(kty, amap, tmap, 16))) {
                vec![
                    None,
                    concat("Lean verify error: refined map key type in ", format_sexp(ty), " is not modelled; only map value refinements are supported")
                ]
            } else if (!(al_truthy(&(xal_t18_has_ref_anywhere_p(vty, amap, tmap, 16))))) {
                vec![sym("none")]
            } else if xal_t18_map_key_kind(kty).is_none() {
                vec![
                    None,
                    concat("Lean verify error: map key type ", format_sexp(kty), " in refined map ", format_sexp(ty), " is not modelled")
                ]
            } else {
                xal_t18_rw_ctr_elem(ty, sym("map"), kty, vty, subject, amap, tmap)
            }
        } else if ((al_truthy(&(xal_t18_compound_ctr_head_p(hs))) || (hs == "?")) &&
            al_truthy(&(xal_t18_has_ref_anywhere_p(ty, amap, tmap, 16)))) {
            vec![
                None,
                concat("Lean verify error: refined alias nested inside ", format_sexp(ty), " is not modelled; only top-level (list R), (vec R), (pvec R), and (map K R) are supported")
            ]
        } else {
            vec![sym("none")]
        }
    }
}

/// Validates and lowers the refined element type `elem` of container kind `ck` (`list`/`vec`/`pvec`/`map`).
// local
fn xal_t18_rw_ctr_elem(ty: Val, ck: Val, kty: Val, elem: Val, subject: Val, amap: Val, tmap: Val) -> Vec<Val> {
    if (!(al_truthy(&(xal_t18_has_ref_anywhere_p(elem, amap, tmap, 16))))) {
        vec![sym("none")]
    } else if al_truthy(&(xal_t12_refine_form_p(elem, tmap))) {
        vec![
            None,
            concat("Type error: inline refinement inside container ", format_sexp(ty), " is not allowed; declare a (type ...) alias")
        ]
    } else if (!(symbolp(elem) &&
        (!elem.is_none()) &&
        amap.contains_key(elem) &&
        al_eq(head(amap.get(elem)), sym("refine")))) {
        vec![
            None,
            concat("Lean verify error: nested refined container ", format_sexp(ty), " is not modelled; only single-level refined containers are supported")
        ]
    } else {
        let al = amap.get(elem);
        let res = xal_t12_resolve_refine(tail(al), amap, tmap, map_put(HashMap::new(), elem, true), 32);
        if head(res).is_none() {
            vec![None, tail(res)]
        } else {
            let base = head(tail(res));
            let binder = head(tail(tail(al)));
            let preds = tail(tail(res));
            let lp = xal_t18_elem_pred_lean(base, binder, preds);
            if xal_t18_base_wrap(base).is_none() {
                vec![
                    None,
                    concat("Lean verify error: refined container element base type ", base.to_string(), " in ", format_sexp(ty), " is not modelled")
                ]
            } else if lp.is_none() {
                vec![
                    None,
                    concat("Lean verify error: refinement predicate on ", elem.to_string(), " inside container ", format_sexp(ty), " is outside the modelled subset")
                ]
            } else {
                let nty = if al_eq(ck, sym("map")) {
                    vec![sym("__xal_t18_ctr"), sym("map"), kty, base, binder, preds]
                } else {
                    vec![sym("__xal_t18_ctr"), ck, base, binder, preds]
                };
                let fact = vec![sym("__xal_t18_all"), vec![sym("quote"), vec![ck, base, binder, preds]], subject];
                vec![sym("ok"), nty, fact]
            }
        }
    }
}

/// Rejects any refined container appearing in a struct or ADT field type (only function boundaries are modelled).
pub fn xal_t18_check_field_ctr(ty: Val, amap: Val, tmap: Val) -> Option<String> {
    if (pairp(ty) &&
        al_truthy(&(xal_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        al_truthy(&(xal_t18_compound_ctr_head_p(xal_unbang_type_str(head(ty))))) &&
        al_truthy(&(xal_t18_has_ref_anywhere_p(ty, amap, tmap, 16)))) {
        concat("Lean verify error: refined container ", format_sexp(ty), " is only modelled at function parameter and return boundaries")
    } else {
        None
    }
}

/// Resolves an internal `(__xal_t18_ctr ...)` marker into its internal typed kind descriptor.
pub fn xal_t18_ctr_kind(ty: Val) -> Val {
    let ck = nth(1, ty);
    let is_map = al_eq(ck, sym("map"));
    let kty = (if al_truthy(&(is_map)) { nth(2, ty) } else { None });
    let base = (if al_truthy(&(is_map)) { nth(3, ty) } else { nth(2, ty) });
    let binder = (if al_truthy(&(is_map)) { nth(4, ty) } else { nth(3, ty) });
    let preds = (if al_truthy(&(is_map)) { nth(5, ty) } else { nth(4, ty) });
    let bw = xal_t18_base_wrap(base);
    let lp = xal_t18_elem_pred_lean(base, binder, preds);
    if (bw.is_none() || lp.is_none()) {
        None
    } else {
        let ek = tail(bw);
        if al_eq(ck, sym("list")) {
            vec![sym("rlist"), ek, base, binder, preds, lp]
        } else if al_eq(ck, sym("vec")) {
            vec![sym("rvec"), ek, base, binder, preds, lp]
        } else if al_eq(ck, sym("pvec")) {
            vec![sym("rpvec"), ek, base, binder, preds, lp]
        } else if al_eq(ck, sym("map")) {
            let kk = xal_t18_map_key_kind(kty);
            if kk.is_none() {
                None
            } else {
                vec![sym("rmap"), kk, ek, base, binder, preds, lp]
            }
        } else {
            None
        }
    }
}

/// True when `k` is one of the Wave-T18 AVal-backed container or record kinds.
pub fn xal_t18_aval_kind_p(k: Val) -> bool {
    if pairp(k) {
        member(head(k), vec![sym("rlist"), sym("rvec"), sym("rpvec"), sym("rmap"), sym("rec")])
    } else {
        None
    }
}

/// Boundary compatibility for Wave-T18 kinds: same container tag and scalar element/key kind (Lean proves pred entailment).
pub fn xal_t18_kind_flow_ok_p(actual: Val, expected: Val) -> bool {
    if pairp(actual) {
        if pairp(expected) {
            if al_eq(head(actual), head(expected)) {
                (if al_truthy(&(member(head(actual), vec![sym("rlist"), sym("rvec"), sym("rpvec")]))) { (head(tail(actual)) == head(tail(expected))) } else { (if al_eq(head(actual), sym("rmap")) { ((nth(1, actual) == nth(1, expected)) && (nth(2, actual) == nth(2, expected))) } else { (if al_eq(head(actual), sym("rec")) { (head(tail(actual)) == head(tail(expected))) } else { None }) }) })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Maps an internal `(__xal_t18_ctr ...)` type to its shallow AVal runtime guard predicate name.
pub fn xal_t18_ctr_aval_pred(ty: Val) -> String {
    let ck = nth(1, ty);
    if al_eq(ck, sym("list")) {
        "aIsList"
    } else if al_eq(ck, sym("pvec")) {
        "aIsPvec"
    } else if al_eq(ck, sym("map")) {
        "aIsMap"
    } else {
        "aIsVec"
    }
}

/// Translates `(__xal_t18_all '(ck base binder preds) subj)` into a Lean `Prop` (`aAll* P subj = true`).
pub fn xal_t18_all_prop(args: Val, vt: Val, tsigs: Val, tenv: Val) -> Option<String> {
    if (!((xal_proper_list_len(args) == 2) &&
        pairp(nth(0, args)) &&
        al_eq(head(nth(0, args)), sym("quote")) &&
        pairp(tail(nth(0, args))) &&
        (xal_proper_list_len(head(tail(nth(0, args)))) == 4))) {
        None
    } else {
        let meta = head(tail(nth(0, args)));
        let ck = nth(0, meta);
        let base = nth(1, meta);
        let binder = nth(2, meta);
        let preds = nth(3, meta);
        let subj = nth(1, args);
        let lp = xal_t18_elem_pred_lean(base, binder, preds);
        let rs = xal_contract_term(subj, vt, tsigs, tenv, None);
        let qfn = (if al_eq(ck, sym("list")) { "aAllList" } else { (if al_eq(ck, sym("vec")) { "aAllVec" } else { (if al_eq(ck, sym("pvec")) { "aAllPvec" } else { (if al_eq(ck, sym("map")) { "aAllMapVals" } else { None }) }) }) });
        if (lp.is_none() || rs.is_none() || qfn.is_none()) {
            None
        } else {
            concat("(", qfn, " ", lp, " ", tail(rs), " = true)")
        }
    }
}

/// Translates `(__xal_t18_rec 'sname subj)` into a Lean `Prop` (`aIsRecRef_<h> subj = true` or `aIsRec_<h> subj = true`).
pub fn xal_t18_rec_prop(args: Val, vt: Val, tsigs: Val, tenv: Val) -> Option<String> {
    if (!((xal_proper_list_len(args) == 2) &&
        pairp(nth(0, args)) &&
        al_eq(head(nth(0, args)), sym("quote")) &&
        pairp(tail(nth(0, args))) &&
        symbolp(head(tail(nth(0, args)))))) {
        None
    } else {
        let sn_sym = head(tail(nth(0, args)));
        let subj = nth(1, args);
        let sn = string_downcase(sn_sym.to_string());
        let rmap = xal_tenv_rmap(tenv);
        let ri = (if rmap.is_none() { None } else { al_map_get_or(rmap, sn, None) });
        let rs = xal_contract_term(subj, vt, tsigs, tenv, None);
        if (ri.is_none() || rs.is_none() || (!al_truthy(&(xal_t15_rec_sym_ok_p(sn))))) {
            None
        } else {
            let h = (&sn[xal_t15_rec_pfx().len()..sn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let pfx = (if al_truthy(&(xal_t18_rinfo_refined_p(ri))) { "aIsRecRef_" } else { "aIsRec_" });
            concat("(", pfx, h, " ", tail(rs), " = true)")
        }
    }
}

/// Marks `sym` as a known non-null refined list in `vt` (key 17).
pub fn xal_t18_vt_mark_nonnull(vt: Val, sym_2: Val) -> Val {
    if symbolp(sym_2) {
        map_put(vt, 17, map_put(al_map_get_or(vt, 17, HashMap::new()), sym_2, true))
    } else {
        vt
    }
}

/// True when `sym` is statically known non-null in `vt` (either key 17 or minimum length >= 1).
pub fn xal_t18_vt_nonnull_p(vt: Val, sym_2: Val) -> bool {
    if symbolp(sym_2) {
        if (al_map_get_or(vt, 17, HashMap::new())).contains_key(sym_2) {
            true
        } else {
            {
                let ml = xal_vt_get_vlen_min(vt, sym_2);
                ((!ml.is_none()) && (ml >= 1))
            }
        }
    } else {
        None
    }
}

/// Records that map/record `msym` is statically known to contain key `kexpr` in `vt` (key 18).
pub fn xal_t18_vt_mark_has(vt: Val, msym: Val, kexpr: Val) -> Val {
    if symbolp(msym) {
        map_put(vt, 18, cons(cons(msym, kexpr), al_map_get_or(vt, 18, None)))
    } else {
        vt
    }
}

/// True when `(has msym kexpr)` is recorded in `vt` (key 18).
pub fn xal_t18_vt_has_p(vt: Val, msym: Val, kexpr: Val) -> bool {
    if symbolp(msym) {
        xal_t18_has_list_p(al_map_get_or(vt, 18, None), msym, kexpr)
    } else {
        None
    }
}

/// Scans recorded `(map-sym . key-expr)` presence pairs.
// local
fn xal_t18_has_list_p(xs: Val, msym: Val, kexpr: Val) -> bool {
    if xs.is_none() {
        None
    } else if (al_eq(head(head(xs)), msym) && (tail(head(xs)) == kexpr)) {
        true
    } else {
        xal_t18_has_list_p(tail(xs), msym, kexpr)
    }
}

/// Clears Wave-T18 non-null and key-presence facts referencing `sym` when `sym` is rebound.
pub fn xal_t18_vt_clear(vt: Val, sym_2: Val) -> Val {
    let m17 = al_map_get_or(vt, 17, HashMap::new());
    let l18 = al_map_get_or(vt, 18, None);
    let vt1 = (if m17.contains_key(sym_2) { map_put(vt, 17, map_del(m17, sym_2)) } else { vt });
    if l18.is_none() {
        vt1
    } else {
        map_put(vt1, 18, xal_t18_drop_has(l18, sym_2, None))
    }
}

/// Drops any key-presence pair whose map or key mentions `sym`.
// local
fn xal_t18_drop_has(xs: Val, sym_2: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let p = head(xs);
        xal_t18_drop_has(tail(xs), sym_2, (if (al_eq(head(p), sym_2) || al_eq(tail(p), sym_2)) { acc } else { cons(p, acc) }))
    }
}

/// True when any parameter type in `ptypes` is a refined `(map sym R)` container.
// local
fn xal_t18_has_sym_rmap_p(ptypes: Val) -> bool {
    if (!pairp(ptypes)) {
        None
    } else if (al_truthy(&(xal_t18_ctr_type_p(head(ptypes)))) &&
        al_eq(nth(1, head(ptypes)), sym("map")) &&
        al_eq(xal_t18_map_key_kind(nth(2, head(ptypes))), sym("sym"))) {
        true
    } else {
        xal_t18_has_sym_rmap_p(tail(ptypes))
    }
}

/// Collects `(param . pred-name)` pairs for unrefined record parameters and `sym` keys of refined sym-maps.
pub fn xal_t18_rec_param_facts(params: Val, ptypes: Val, rmap: Val, acc: Val) -> Val {
    xal_t18_rec_param_facts_in(params, ptypes, rmap, xal_t18_has_sym_rmap_p(ptypes), acc)
}

/// Loop of xal-t18-rec-param-facts over parallel parameter name and type lists.
// local
fn xal_t18_rec_param_facts_in(params: Val, ptypes: Val, rmap: Val, need_sym: bool, acc: Val) -> Val {
    if (params.is_none() || ptypes.is_none()) {
        reverse(acc)
    } else {
        let p = head(params);
        let pt = head(ptypes);
        let sn = (if (symbolp(pt) && (!pt.is_none())) { string_downcase(pt.to_string()) } else { "" });
        let ri = if ((!rmap.is_none()) && al_truthy(&(xal_t15_rec_sym_ok_p(sn)))) {
            al_map_get_or(rmap, sn, None)
        } else {
            None
        };
        let is_sym = (if al_truthy(&(need_sym)) { ((sn == "sym") || (sn == "symbol")) } else { None });
        xal_t18_rec_param_facts_in(tail(params), tail(ptypes), rmap, need_sym, (if ((!ri.is_none()) && (!al_truthy(&(xal_t18_rinfo_refined_p(ri))))) { cons(
            cons(
                p,
                concat("aIsRec_", (&sn[xal_t15_rec_pfx().len()..sn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            ),
            acc
        ) } else { (if al_truthy(&(is_sym)) { cons(cons(p, "aIsSym"), acc) } else { acc }) }))
    }
}

/// Emits a `@[simp, grind =] private theorem __xal_inv_<lname>` recording the return invariant of a record/refined-container helper.
pub fn xal_t18_emit_inv_theorem(lname: String, params: Val, pkinds: Val, ptypes: Val, ret_ty: Val, ret_k: Val, vfacts: Val, rfacts: Val, reqs: Val, vt0: Val, tsigs: Val, tenv: Val, has_reqs: Val, single_inv_spec: Val) -> String {
    let inv_prop_fn = xal_t18_ret_inv_prop(ret_k, "X", xal_tenv_rmap(tenv));
    if inv_prop_fn.is_none() {
        ""
    } else {
        let rparams = xal_contract_req_params(reqs, 0, vt0, tsigs, tenv, None);
        if head(rparams).is_none() {
            ""
        } else {
            let tpstr = xal_fmt_typed_params_loop(params, pkinds, None);
            let vlstrs = xal_vlen_spec_binders(vfacts, 0, None);
            let rcstrs = xal_t18_rec_spec_binders(rfacts, 0, None);
            let fixstrs = if al_truthy(&(xal_t18_needs_fix61_p(ptypes, ret_ty, xal_tenv_rmap(tenv)))) {
                xal_fix61_spec_binders(params, ptypes, 0, None)
            } else {
                None
            };
            let rstrs = xal_append_fast(vlstrs, xal_append_fast(rcstrs, xal_append_fast(tail(rparams), fixstrs)));
            let all_binders = (if rstrs.is_none() { tpstr } else { (if (tpstr.len() == 0) { xal_join(rstrs, " ") } else { concat(tpstr, " ", xal_join(rstrs, " ")) }) });
            let pnames = xal_fmt_param_names(params, None);
            let vlnames = xal_vlen_arg_names(vfacts, 0, None);
            let rcnames = xal_t18_rec_arg_names(rfacts, 0, None);
            let reqnames = (if al_truthy(&(has_reqs)) { xal_rec_req_names(reqs, 0, None) } else { None });
            let rnames = xal_join(xal_append_fast(vlnames, xal_append_fast(rcnames, reqnames)), " ");
            let call_args = (if ((pnames.len() == 0) && (rnames.len() == 0)) { "" } else { (if (pnames.len() == 0) { rnames } else { (if (rnames.len() == 0) { pnames } else { concat(pnames, " ", rnames) }) }) });
            let call_rhs = if (call_args.len() == 0) {
                concat(lname, "_typed")
            } else {
                concat(lname, "_typed ", call_args)
            };
            let spec_rhs = if (call_args.len() == 0) {
                concat(lname, "_spec")
            } else {
                concat(lname, "_spec ", call_args)
            };
            let prop = xal_t18_ret_inv_prop(ret_k, call_rhs, xal_tenv_rmap(tenv));
            let sig_binders = (if (all_binders.len() == 0) { "" } else { concat(" ", all_binders) });
            let gargs = xal_t18_grind_args(tenv);
            if (prop.is_none() || (!fixstrs.is_none())) {
                ""
            } else if al_truthy(&(single_inv_spec)) {
                concat("@[simp, grind =] private theorem __xal_inv_", lname, sig_binders, " :\n", "    ", prop, " :=\n", "  ", spec_rhs, "\n\n")
            } else {
                concat("set_option linter.unusedSimpArgs false in\n", "@[simp, grind =] private theorem __xal_inv_", lname, sig_binders, " :\n", "    ", prop, " := by\n", "  (try unfold ", lname, "_typed at *); first | rfl | decide | (simp_all; done) | (try grind [", gargs, "])\n\n")
            }
        }
    }
}

/// Emits auto-discharged `(_h_recN : aIsRec_<h> p = true := by ...)` binders on `_typed` definitions.
pub fn xal_t18_rec_typed_binders(rfacts: Val, idx: Val, tenv: Val, acc: Val) -> Val {
    if rfacts.is_none() {
        reverse(acc)
    } else {
        let rf = head(rfacts);
        let lv = xal_lean_var(head(rf));
        let pn = tail(rf);
        xal_t18_rec_typed_binders(tail(rfacts), al_wrap((idx + 1)), tenv, cons(
            concat("(_h_rec", idx.to_string(), " : ", pn, " ", lv, " = true := ", xal_t18_req_tac(tenv), ")"),
            acc
        ))
    }
}

/// Emits `(_h_recN : aIsRec_<h> p = true)` hypothesis binders on `_spec` and `__xal_inv_*` theorems.
pub fn xal_t18_rec_spec_binders(rfacts: Val, idx: Val, acc: Val) -> Val {
    if rfacts.is_none() {
        reverse(acc)
    } else {
        let rf = head(rfacts);
        let lv = xal_lean_var(head(rf));
        let pn = tail(rf);
        xal_t18_rec_spec_binders(tail(rfacts), al_wrap((idx + 1)), cons(concat("(_h_rec", idx.to_string(), " : ", pn, " ", lv, " = true)"), acc))
    }
}

/// Generates ordered `_h_rec0`, `_h_rec1`, ... hypothesis names forwarded to `_typed`.
pub fn xal_t18_rec_arg_names(rfacts: Val, idx: Val, acc: Val) -> Val {
    if rfacts.is_none() {
        reverse(acc)
    } else {
        xal_t18_rec_arg_names(tail(rfacts), al_wrap((idx + 1)), cons(concat("_h_rec", idx.to_string()), acc))
    }
}

/// Returns the invariant `Prop` string for a record or refined-container return value `call-rhs`, or nil.
pub fn xal_t18_ret_inv_prop(ret_k: Val, call_rhs: String, rmap: Val) -> Option<String> {
    if (!pairp(ret_k)) {
        None
    } else if al_eq(head(ret_k), sym("rec")) {
        let sn = head(tail(ret_k));
        let ri = (if rmap.is_none() { None } else { al_map_get_or(rmap, sn, None) });
        if ri.is_none() {
            None
        } else {
            concat((if al_truthy(&(xal_t18_rinfo_refined_p(ri))) { "aIsRecRef_" } else { "aIsRec_" }), (&sn[xal_t15_rec_pfx().len()..sn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), " (", call_rhs, ") = true")
        }
    } else if al_eq(head(ret_k), sym("rlist")) {
        concat("aAllList ", nth(5, ret_k), " (", call_rhs, ") = true")
    } else if al_eq(head(ret_k), sym("rvec")) {
        concat("aAllVec ", nth(5, ret_k), " (", call_rhs, ") = true")
    } else if al_eq(head(ret_k), sym("rpvec")) {
        concat("aAllPvec ", nth(5, ret_k), " (", call_rhs, ") = true")
    } else if al_eq(head(ret_k), sym("rmap")) {
        concat("aAllMapVals ", nth(6, ret_k), " (", call_rhs, ") = true")
    } else {
        None
    }
}

/// True when any parameter or return type is a record or refined container needing fix61 bounds on `i64` params.
pub fn xal_t18_needs_fix61_p(ptypes: Val, ret_ty: Val, rmap: Val) -> bool {
    al_or(xal_t18_ty_rec_or_ctr_p(ret_ty, rmap), || xal_t18_any_rec_or_ctr_p(ptypes, rmap))
}

/// True when one type is a record shape or refined-container marker.
// local
fn xal_t18_ty_rec_or_ctr_p(ty: Val, rmap: Val) -> bool {
    al_or(
        xal_t18_ctr_type_p(ty),
        || if symbolp(ty) {
            if (!ty.is_none()) {
                if al_truthy(&(xal_t15_rec_sym_ok_p(string_downcase(ty.to_string())))) {
                    ((!rmap.is_none()) && rmap.contains_key(string_downcase(ty.to_string())))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Loop of xal-t18-ty-rec-or-ctr-p across a list of types.
// local
fn xal_t18_any_rec_or_ctr_p(tys: Val, rmap: Val) -> bool {
    if (!pairp(tys)) {
        None
    } else if al_truthy(&(xal_t18_ty_rec_or_ctr_p(head(tys), rmap))) {
        true
    } else {
        xal_t18_any_rec_or_ctr_p(tail(tys), rmap)
    }
}

/// Seeds purity lexical bindings with key-size 1 for runtime-guarded exact scalar parameters (`str`, `sym`, `i64`, `int`).
pub fn xal_t18_pure_add_typed_params(params: Val, ptypes: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let p = head(params);
        let pt = (if pairp(ptypes) { head(ptypes) } else { None });
        let s = (if (symbolp(pt) && (!pt.is_none())) { string_downcase(pt.to_string()) } else { "" });
        let v = if al_truthy(&(member(s, vec!["str", "string", "sym", "symbol", "i64", "fixnum", "int", "integer"]))) {
            1
        } else {
            true
        };
        xal_t18_pure_add_typed_params(tail(params), (if pairp(ptypes) { tail(ptypes) } else { None }), map_put(acc, p, v))
    }
}

/// True when any defun in the program uses a refined record or refined-element container (for forgery audits).
pub fn xal_t18_has_refined_types_p(defuns: Val, rmap: Val) -> bool {
    if defuns.is_none() {
        None
    } else if al_truthy(&({
        let d = head(defuns);
        al_or(xal_t18_ty_refined_p(al_at(d, 4), rmap), || xal_t18_any_refined_p(al_at(d, 3), rmap))
    })) {
        true
    } else {
        xal_t18_has_refined_types_p(tail(defuns), rmap)
    }
}

/// True when `ty` is a refined-element container or a refined-field record shape.
// local
fn xal_t18_ty_refined_p(ty: Val, rmap: Val) -> bool {
    al_or(
        xal_t18_ctr_type_p(ty),
        || if symbolp(ty) {
            if (!ty.is_none()) {
                if al_truthy(&(xal_t15_rec_sym_ok_p(string_downcase(ty.to_string())))) {
                    if (!rmap.is_none()) {
                        xal_t18_rinfo_refined_p(al_map_get_or(rmap, string_downcase(ty.to_string()), None))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Loop of xal-t18-ty-refined-p over a list of types.
// local
fn xal_t18_any_refined_p(tys: Val, rmap: Val) -> bool {
    if (!pairp(tys)) {
        None
    } else if al_truthy(&(xal_t18_ty_refined_p(head(tys), rmap))) {
        true
    } else {
        xal_t18_any_refined_p(tail(tys), rmap)
    }
}

/// Boxes a typed Lean expression `s` of kind `k` into an `AVal` term, or nil if unboxable.
pub fn xal_t18_box(k: Val, s: String) -> Option<String> {
    let bk = xal_strip_utd(k);
    if al_eq(bk, sym("int")) {
        concat("(AVal.int ", s, ")")
    } else if al_eq(bk, sym("str")) {
        concat("(AVal.str ", s, ")")
    } else if (al_eq(bk, sym("bool")) || al_eq(bk, sym("tbool"))) {
        concat("(aBool ", s, ")")
    } else if (al_truthy(&(xal_t12_symish_p(bk))) ||
        al_truthy(&(xal_t18_aval_kind_p(bk))) ||
        al_eq(bk, sym("aval"))) {
        s
    } else if al_truthy(&(xal_opt_kind_p(bk))) {
        let inner = xal_t18_box(head(tail(bk)), "__xal_ov");
        if inner.is_none() {
            None
        } else {
            concat("(match ", s, " with | none => AVal.nil | some __xal_ov => ", inner, ")")
        }
    } else {
        None
    }
}

/// Unboxes an `AVal` term `s` into kind `k`, returning `(cons k lean-str)` or nil.
pub fn xal_t18_unbox(k: Val, s: String) -> Val {
    if al_eq(k, sym("int")) {
        cons(sym("int"), concat("(aUnboxInt ", s, ")"))
    } else if al_eq(k, sym("str")) {
        cons(sym("str"), concat("(aUnboxStr ", s, ")"))
    } else if al_eq(k, sym("bool")) {
        cons(sym("tbool"), concat("(aUnboxBool ", s, ")"))
    } else if (al_truthy(&(xal_t12_symish_p(k))) || al_truthy(&(xal_t18_aval_kind_p(k)))) {
        cons(k, s)
    } else if al_truthy(&(xal_opt_kind_p(k))) {
        let in_ = xal_t18_unbox(head(tail(k)), "__xal_ov");
        if in_.is_none() {
            None
        } else {
            cons(k, concat("(match ", s, " with | AVal.nil => none | __xal_ov => some ", tail(in_), ")"))
        }
    } else {
        None
    }
}

/// Translates a subexpression via either `xal-typed-expr` (`in-c` nil) or `xal-contract-term` (`in-c` t).
// local
fn xal_t18_sub(e: Val, vt: Val, tsigs: Val, tenv: Val, ek: Val, in_c: bool) -> Val {
    if al_truthy(&(in_c)) {
        xal_contract_term(e, vt, tsigs, tenv, ek)
    } else {
        xal_typed_expr(e, vt, tsigs, tenv, None, ek)
    }
}

/// Accepts only runtime-validated kinds (never unvalidated `(utd . K)` or truthiness-only `'tbool`).
// local
fn xal_t18_exact_kind_ok_p(actual: Val, expected: Val) -> bool {
    if (!al_truthy(&(xal_utd_p(actual)))) {
        if (!(al_eq(actual, sym("tbool")))) {
            if (actual == expected) {
                true
            } else {
                al_or(xal_t12_symset_flow_ok_p(actual, expected), || xal_t18_kind_flow_ok_p(actual, expected))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Translates and boxes a list of elements at kind `ek`.
// local
fn xal_t18_box_list(xs: Val, ek: Val, vt: Val, tsigs: Val, tenv: Val, in_c: bool, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        let r = xal_t18_sub(head(xs), vt, tsigs, tenv, ek, in_c);
        if (r.is_none() || (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(r), ek)))))) {
            cons(None, None)
        } else {
            let bx = xal_t18_box(head(r), tail(r));
            if bx.is_none() {
                cons(None, None)
            } else {
                xal_t18_box_list(tail(xs), ek, vt, tsigs, tenv, in_c, cons(bx, acc))
            }
        }
    }
}

/// Translates a `(map k1 v1 ...)` literal for a refined `(rmap kk ek ...)` type using `aMapPutChecked`.
// local
fn xal_t18_rmap_lit(xs: Val, kk: Val, ek: Val, lp: String, vt: Val, tsigs: Val, tenv: Val, in_c: bool, acc: String) -> Option<String> {
    if xs.is_none() {
        acc
    } else if tail(xs).is_none() {
        None
    } else {
        let rk = xal_t18_sub(head(xs), vt, tsigs, tenv, kk, in_c);
        let rv = xal_t18_sub(head(tail(xs)), vt, tsigs, tenv, ek, in_c);
        if (rk.is_none() ||
            rv.is_none() ||
            (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rk), kk))))) ||
            (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rv), ek)))))) {
            None
        } else {
            let bk = xal_t18_box(head(rk), tail(rk));
            let bv = xal_t18_box(head(rv), tail(rv));
            if (bk.is_none() || bv.is_none()) {
                None
            } else {
                xal_t18_rmap_lit(tail(tail(xs)), kk, ek, lp, vt, tsigs, tenv, in_c, concat("(aMapPutChecked ", lp, " ", acc, " ", bk, " ", bv, ")"))
            }
        }
    }
}

/// Translates a `(map ':k1 v1 ...)` literal for a record `(rec sname)` type using `aMapPut`.
// local
fn xal_t18_rec_lit(xs: Val, ri: Val, vt: Val, tsigs: Val, tenv: Val, in_c: bool, acc: String) -> Option<String> {
    if xs.is_none() {
        acc
    } else if tail(xs).is_none() {
        None
    } else {
        let kstr = xal_t15_lit_key(head(xs));
        if kstr.is_none() {
            None
        } else {
            let f = xal_t18_find_field(al_at(ri, 2), kstr);
            let fk = if f.is_none() {
                None
            } else {
                xal_type_kind(al_at(f, 2), xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
            };
            let rv = xal_t18_sub(head(tail(xs)), vt, tsigs, tenv, fk, in_c);
            if (rv.is_none() || ((!fk.is_none()) && (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rv), fk))))))) {
                None
            } else {
                let bv = xal_t18_box(head(rv), tail(rv));
                if bv.is_none() {
                    None
                } else {
                    xal_t18_rec_lit(tail(tail(xs)), ri, vt, tsigs, tenv, in_c, concat("(aMapPut ", acc, " (AVal.sym ", xal_lean_str(kstr), ") ", bv, ")"))
                }
            }
        }
    }
}

/// Looks up canonical record field info by lowercased keyword key string.
// local
fn xal_t18_find_field(fs: Val, k: String) -> Val {
    if fs.is_none() {
        None
    } else if (al_at(head(fs), 0) == k) {
        head(fs)
    } else {
        xal_t18_find_field(tail(fs), k)
    }
}

/// Translates record operations (`get`, `get-or`, `has`, `put`, `del`, `len`) on a record receiver `r0` of kind `(rec sname)`.
// local
fn xal_t18_rec_op(hd: Val, args: Val, len_2: Val, r0: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, in_c: bool) -> Val {
    let sn = head(tail(head(r0)));
    let rmap = xal_tenv_rmap(tenv);
    let ri = (if rmap.is_none() { None } else { al_map_get_or(rmap, sn, None) });
    if ri.is_none() {
        None
    } else if ((al_eq(hd, sym("len")) || al_eq(hd, sym("map-len"))) && (len_2 == 1)) {
        if al_truthy(&(al_at(ri, 1))) {
            cons(sym("int"), concat("(Int.ofNat (aMapLenN ", tail(r0), "))"))
        } else {
            None
        }
    } else if (len_2 < 2) {
        None
    } else {
        let kstr = xal_t15_lit_key(nth(1, args));
        let f = (if kstr.is_none() { None } else { xal_t18_find_field(al_at(ri, 2), kstr) });
        if f.is_none() {
            None
        } else {
            let lk = concat("(AVal.sym ", xal_lean_str(kstr), ")");
            let fk = xal_type_kind(al_at(f, 2), xal_tenv_smap(tenv), xal_tenv_dmap(tenv));
            let req = al_at(f, 1);
            if ((al_eq(hd, sym("has")) || al_eq(hd, sym("map-has"))) && (len_2 == 2)) {
                let em = concat("(aMapHasB ", tail(r0), " ", lk, ")");
                cons(sym("bool"), (if al_truthy(&(prop_ctx)) { concat(em, " = true") } else { em }))
            } else if ((al_eq(hd, sym("get")) || al_eq(hd, sym("map-get"))) && (len_2 == 2) && (!fk.is_none())) {
                let rd = concat("(aMapGet ", tail(r0), " ", lk, ")");
                if (al_truthy(&(req)) ||
                    (symbolp(nth(0, args)) && al_truthy(&(xal_t18_vt_has_p(vt, nth(0, args), nth(1, args)))))) {
                    xal_t18_unbox(fk, rd)
                } else if (al_eq(fk, sym("int")) || al_eq(fk, sym("str")) || al_truthy(&(xal_t12_symish_p(fk)))) {
                    let ub = xal_t18_unbox(fk, rd);
                    if ub.is_none() {
                        None
                    } else {
                        cons(
                            vec![sym("opt"), fk],
                            concat("(if aMapHasB ", tail(r0), " ", lk, " then some ", tail(ub), " else none)")
                        )
                    }
                } else {
                    None
                }
            } else if ((al_eq(hd, sym("get-or")) || al_eq(hd, sym("map-get-or"))) && (len_2 == 3) && (!fk.is_none())) {
                let rd = xal_t18_sub(nth(2, args), vt, tsigs, tenv, fk, in_c);
                if (rd.is_none() || (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rd), fk)))))) {
                    None
                } else {
                    let bd = xal_t18_box(head(rd), tail(rd));
                    if bd.is_none() {
                        None
                    } else {
                        xal_t18_unbox(fk, concat("(aMapGetOr ", tail(r0), " ", lk, " ", bd, ")"))
                    }
                }
            } else if ((al_eq(hd, sym("put")) || al_eq(hd, sym("map-put"))) && (len_2 == 3) && (!fk.is_none())) {
                let rv = xal_t18_sub(nth(2, args), vt, tsigs, tenv, fk, in_c);
                if (rv.is_none() || (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rv), fk)))))) {
                    None
                } else {
                    let bv = xal_t18_box(head(rv), tail(rv));
                    if bv.is_none() {
                        None
                    } else {
                        cons(head(r0), concat("(aMapPut ", tail(r0), " ", lk, " ", bv, ")"))
                    }
                }
            } else if ((al_eq(hd, sym("del")) || al_eq(hd, sym("map-del"))) && (len_2 == 2) && (!al_truthy(&(req)))) {
                cons(head(r0), concat("(aMapDel ", tail(r0), " ", lk, ")"))
            } else {
                None
            }
        }
    }
}

/// Translates operations on a refined list `(rlist ek ...)` receiver.
// local
fn xal_t18_rlist_op(hd: Val, args: Val, len_2: Val, r0: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, in_c: bool) -> Val {
    let ek = head(tail(head(r0)));
    if (al_eq(hd, sym("null")) && (len_2 == 1)) {
        let em = concat("(", tail(r0), " = AVal.nil)");
        cons(sym("bool"), (if al_truthy(&(prop_ctx)) { em } else { concat("(decide ", em, ")") }))
    } else if ((al_eq(hd, sym("len")) || al_eq(hd, sym("length"))) && (len_2 == 1)) {
        cons(sym("int"), concat("(aLenAcc ", tail(r0), " 0)"))
    } else if (al_eq(hd, sym("car")) && (len_2 == 1)) {
        if (symbolp(head(args)) && al_truthy(&(xal_t18_vt_nonnull_p(vt, head(args))))) {
            xal_t18_unbox(ek, concat("(aCar ", tail(r0), ")"))
        } else {
            None
        }
    } else if (al_eq(hd, sym("cdr")) && (len_2 == 1)) {
        cons(head(r0), concat("(aCdr ", tail(r0), ")"))
    } else if (al_eq(hd, sym("reverse")) && (len_2 == 1)) {
        cons(head(r0), concat("(aReverse ", tail(r0), ")"))
    } else if (al_eq(hd, sym("list-head-or")) && (len_2 == 2)) {
        let rd = xal_t18_sub(nth(1, args), vt, tsigs, tenv, ek, in_c);
        if (rd.is_none() || (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rd), ek)))))) {
            None
        } else {
            let bd = xal_t18_box(head(rd), tail(rd));
            if bd.is_none() {
                None
            } else {
                xal_t18_unbox(ek, concat("(aListHeadOr ", tail(r0), " ", bd, ")"))
            }
        }
    } else if (al_eq(hd, sym("append")) && (len_2 == 2)) {
        let r1 = xal_t18_sub(nth(1, args), vt, tsigs, tenv, head(r0), in_c);
        if (r1.is_none() || (!(al_truthy(&(xal_t18_kind_flow_ok_p(head(r1), head(r0))))))) {
            None
        } else {
            cons(head(r0), concat("(aAppend ", tail(r0), " ", tail(r1), ")"))
        }
    } else {
        None
    }
}

/// Translates operations on a refined vector `(rvec ek ... lp)` receiver.
// local
fn xal_t18_rvec_op(hd: Val, args: Val, len_2: Val, r0: Val, vt: Val, tsigs: Val, tenv: Val, in_c: bool) -> Val {
    let ek = head(tail(head(r0)));
    let lp = nth(5, head(r0));
    if ((al_eq(hd, sym("len")) || al_eq(hd, sym("vec-len"))) && (len_2 == 1)) {
        cons(sym("int"), concat("(aUnboxInt (aVecLen ", tail(r0), "))"))
    } else if ((al_eq(hd, sym("vec-ref")) || al_eq(hd, sym("at"))) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))))) {
            None
        } else {
            let ri = xal_t18_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c);
            if (ri.is_none() || (!(al_truthy(&(xaln_tag_p(ri, sym("int"))))))) {
                None
            } else {
                xal_t18_unbox(ek, concat("(aVecRef ", tail(r0), " (AVal.int ", tail(ri), "))"))
            }
        }
    } else if (al_eq(hd, sym("vec-get-or")) && (len_2 == 3)) {
        let ri = xal_t18_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c);
        let rd = xal_t18_sub(nth(2, args), vt, tsigs, tenv, ek, in_c);
        if (ri.is_none() ||
            (!(al_truthy(&(xaln_tag_p(ri, sym("int")))))) ||
            rd.is_none() ||
            (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rd), ek)))))) {
            None
        } else {
            let bd = xal_t18_box(head(rd), tail(rd));
            if bd.is_none() {
                None
            } else {
                xal_t18_unbox(ek, concat("(aVecGetOr ", tail(r0), " (AVal.int ", tail(ri), ") ", bd, ")"))
            }
        }
    } else if ((al_eq(hd, sym("vec-set")) || al_eq(hd, sym("put"))) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))))) {
            None
        } else {
            let ri = xal_t18_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c);
            let rv = xal_t18_sub(nth(2, args), vt, tsigs, tenv, ek, in_c);
            if (ri.is_none() ||
                (!(al_truthy(&(xaln_tag_p(ri, sym("int")))))) ||
                rv.is_none() ||
                (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rv), ek)))))) {
                None
            } else {
                let bv = xal_t18_box(head(rv), tail(rv));
                if bv.is_none() {
                    None
                } else {
                    cons(
                        head(r0),
                        concat("(aVecSetChecked ", lp, " ", tail(r0), " (AVal.int ", tail(ri), ") ", bv, ")")
                    )
                }
            }
        }
    } else {
        None
    }
}

/// Translates operations on a refined map `(rmap kk ek ... lp)` receiver.
// local
fn xal_t18_rmap_op(hd: Val, args: Val, len_2: Val, r0: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, in_c: bool) -> Val {
    let kk = nth(1, head(r0));
    let ek = nth(2, head(r0));
    let lp = nth(6, head(r0));
    if ((al_eq(hd, sym("len")) || al_eq(hd, sym("map-len"))) && (len_2 == 1)) {
        cons(sym("int"), concat("(Int.ofNat (aMapLenN ", tail(r0), "))"))
    } else if (len_2 < 2) {
        None
    } else {
        let rk = xal_t18_sub(nth(1, args), vt, tsigs, tenv, kk, in_c);
        if (rk.is_none() || (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rk), kk)))))) {
            None
        } else {
            let bk = xal_t18_box(head(rk), tail(rk));
            if bk.is_none() {
                None
            } else if ((al_eq(hd, sym("has")) || al_eq(hd, sym("map-has"))) &&
                (len_2 == 2) &&
                (al_eq(kk, sym("str")) || al_eq(kk, sym("sym")))) {
                let em = concat("(aMapHasB ", tail(r0), " ", bk, ")");
                cons(sym("bool"), (if al_truthy(&(prop_ctx)) { concat(em, " = true") } else { em }))
            } else if ((al_eq(hd, sym("get")) || al_eq(hd, sym("map-get"))) &&
                (len_2 == 2) &&
                (al_eq(kk, sym("str")) || al_eq(kk, sym("sym")))) {
                if (symbolp(nth(0, args)) && al_truthy(&(xal_t18_vt_has_p(vt, nth(0, args), nth(1, args))))) {
                    xal_t18_unbox(ek, concat("(aMapGet ", tail(r0), " ", bk, ")"))
                } else {
                    None
                }
            } else if ((al_eq(hd, sym("get-or")) || al_eq(hd, sym("map-get-or"))) &&
                (len_2 == 3) &&
                (al_eq(kk, sym("str")) || al_eq(kk, sym("sym")))) {
                let rd = xal_t18_sub(nth(2, args), vt, tsigs, tenv, ek, in_c);
                if (rd.is_none() || (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rd), ek)))))) {
                    None
                } else {
                    let bd = xal_t18_box(head(rd), tail(rd));
                    if bd.is_none() {
                        None
                    } else {
                        xal_t18_unbox(ek, concat("(aMapGetOr ", tail(r0), " ", bk, " ", bd, ")"))
                    }
                }
            } else if ((al_eq(hd, sym("put")) || al_eq(hd, sym("map-put"))) && (len_2 == 3)) {
                let rv = xal_t18_sub(nth(2, args), vt, tsigs, tenv, ek, in_c);
                if (rv.is_none() || (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(rv), ek)))))) {
                    None
                } else {
                    let bv = xal_t18_box(head(rv), tail(rv));
                    if bv.is_none() {
                        None
                    } else {
                        cons(head(r0), concat("(aMapPutChecked ", lp, " ", tail(r0), " ", bk, " ", bv, ")"))
                    }
                }
            } else if ((al_eq(hd, sym("del")) || al_eq(hd, sym("map-del"))) && (len_2 == 2)) {
                cons(head(r0), concat("(aMapDel ", tail(r0), " ", bk, ")"))
            } else {
                None
            }
        }
    }
}

/// Dispatches Wave-T18 container and record operations in typed expressions (`in-c` nil) and contract terms (`in-c` t).
pub fn xal_t18_expr_dispatch(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, prop_ctx: Val, expected_k: Val, in_c: bool) -> Val {
    if (al_eq(hd, sym("list")) && pairp(expected_k) && al_eq(head(expected_k), sym("rlist"))) {
        let rs = xal_t18_box_list(args, head(tail(expected_k)), vt, tsigs, tenv, in_c, None);
        if head(rs).is_none() {
            None
        } else {
            cons(expected_k, concat("(aList [", xal_join(tail(rs), ", "), "])"))
        }
    } else if (al_eq(hd, sym("cons")) && (len_2 == 2)) {
        let r1 = xal_t18_sub(nth(1, args), vt, tsigs, tenv, expected_k, in_c);
        if (r1.is_none() || (!(pairp(head(r1)) && al_eq(head(head(r1)), sym("rlist"))))) {
            None
        } else {
            let ek = head(tail(head(r1)));
            let r0 = xal_t18_sub(nth(0, args), vt, tsigs, tenv, ek, in_c);
            if (r0.is_none() || (!(al_truthy(&(xal_t18_exact_kind_ok_p(head(r0), ek)))))) {
                None
            } else {
                let b0 = xal_t18_box(head(r0), tail(r0));
                if b0.is_none() {
                    None
                } else {
                    cons(head(r1), concat("(aCons ", b0, " ", tail(r1), ")"))
                }
            }
        }
    } else if (al_eq(hd, sym("nth")) && (len_2 == 2)) {
        let r1 = xal_t18_sub(nth(1, args), vt, tsigs, tenv, None, in_c);
        if (r1.is_none() ||
            (!(pairp(head(r1)) && al_eq(head(head(r1)), sym("rlist")))) ||
            (!(al_truthy(&(xal_vec_idx_safe_p(nth(1, args), nth(0, args), vt)))))) {
            None
        } else {
            let ri = xal_t18_sub(nth(0, args), vt, tsigs, tenv, sym("int"), in_c);
            if (ri.is_none() || (!(al_truthy(&(xaln_tag_p(ri, sym("int"))))))) {
                None
            } else {
                xal_t18_unbox(head(tail(head(r1))), concat("(aNth (AVal.int ", tail(ri), ") ", tail(r1), ")"))
            }
        }
    } else if (al_eq(hd, sym("vec")) && pairp(expected_k) && al_eq(head(expected_k), sym("rvec"))) {
        let rs = xal_t18_box_list(args, head(tail(expected_k)), vt, tsigs, tenv, in_c, None);
        if head(rs).is_none() {
            None
        } else {
            cons(expected_k, concat("(AVal.vec [", xal_join(tail(rs), ", "), "])"))
        }
    } else if (al_eq(hd, sym("make-map")) &&
        (len_2 == 0) &&
        pairp(expected_k) &&
        al_eq(head(expected_k), sym("rmap"))) {
        cons(expected_k, "aMapEmpty")
    } else if (al_eq(hd, sym("map")) && pairp(expected_k) && al_eq(head(expected_k), sym("rmap"))) {
        let s = xal_t18_rmap_lit(args, nth(1, expected_k), nth(2, expected_k), nth(6, expected_k), vt, tsigs, tenv, in_c, "aMapEmpty");
        if s.is_none() {
            None
        } else {
            cons(expected_k, s)
        }
    } else if (al_eq(hd, sym("map")) && pairp(expected_k) && al_eq(head(expected_k), sym("rec"))) {
        let rmap = xal_tenv_rmap(tenv);
        let ri = (if rmap.is_none() { None } else { al_map_get_or(rmap, head(tail(expected_k)), None) });
        if ri.is_none() {
            None
        } else {
            let s = xal_t18_rec_lit(args, ri, vt, tsigs, tenv, in_c, "aMapEmpty");
            if s.is_none() {
                None
            } else {
                cons(expected_k, s)
            }
        }
    } else if ((len_2 >= 1) &&
        al_truthy(&(member(
            hd,
            vec![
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
        let r0 = xal_t18_sub(nth(0, args), vt, tsigs, tenv, None, in_c);
        if (r0.is_none() || (!pairp(head(r0)))) {
            None
        } else if al_eq(head(head(r0)), sym("rec")) {
            xal_t18_rec_op(hd, args, len_2, r0, vt, tsigs, tenv, prop_ctx, in_c)
        } else if al_eq(head(head(r0)), sym("rlist")) {
            xal_t18_rlist_op(hd, args, len_2, r0, vt, tsigs, tenv, prop_ctx, in_c)
        } else if al_eq(head(head(r0)), sym("rvec")) {
            xal_t18_rvec_op(hd, args, len_2, r0, vt, tsigs, tenv, in_c)
        } else if al_eq(head(head(r0)), sym("rmap")) {
            xal_t18_rmap_op(hd, args, len_2, r0, vt, tsigs, tenv, prop_ctx, in_c)
        } else {
            None
        }
    } else {
        None
    }
}

