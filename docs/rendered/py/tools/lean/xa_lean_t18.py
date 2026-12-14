# [Alien pure view (python) | 72 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Emits core unboxing helpers, typed AVal element predicates, and checked write wrappers.
# local
def xal_emit_prelude_t18_core() -> str:
    return bytes_concat(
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
    )

# Emits list quantifier lemmas proved by structural recursion over AVal pair chains.
# local
def xal_emit_prelude_t18_list() -> str:
    return bytes_concat(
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
    )

# Emits vector quantifier lemmas and monotonicity over AVal.vec element lists.
# local
def xal_emit_prelude_t18_vec() -> str:
    return bytes_concat(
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
    )

# Emits map/record association-list structural lemmas for remove, nodup, and length.
# local
def xal_emit_prelude_t18_map_list() -> str:
    return bytes_concat(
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
    )

# Emits map/record `AVal.sym`-keyed put and del preservation lemmas.
# local
def xal_emit_prelude_t18_map_sym() -> str:
    return bytes_concat(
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
    )

# Emits map-value pair list and get-or lemmas.
# local
def xal_emit_prelude_t18_mapvals_get() -> str:
    return bytes_concat(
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
    )

# Emits map-value quantifier operations, checked write wrappers, and monotonicity lemmas.
# local
def xal_emit_prelude_t18_mapvals_ops() -> str:
    return bytes_concat(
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
    )

# Concatenates all Wave-T18 prelude definitions and proved lemmas for the final prelude stage.
def xal_emit_prelude_t18() -> str:
    return bytes_concat(
        [
            xal_emit_prelude_t18_core(),
            xal_emit_prelude_t18_list(),
            xal_emit_prelude_t18_vec(),
            xal_emit_prelude_t18_map_list(),
            xal_emit_prelude_t18_map_sym(),
            xal_emit_prelude_t18_mapvals_get(),
            xal_emit_prelude_t18_mapvals_ops()
        ]
    )

# Export list of all Wave-T18 prelude declarations re-exported into each self-test namespace.
def xal_emit_prelude_t18_exports() -> str:
    return bytes_concat(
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
    )

# Comma-separated lemma list handed to `grind` for container and record obligation discharge.
def xal_t18_grind_base() -> str:
    return ("aAllList_car, aAllList_cdr, aAllList_cons, aAllList_headOr, aAllList_nth, aAllList_append, aAllList_reverse, " + "aAllVec_ref, aAllVec_getOr, aAllVec_set, aVecLen_set_vec, aVecSetChecked_eq, aMapPutChecked_eq, " + "aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, " + "aAllMapVals_put_str, aAllMapVals_put_sym, aAllMapVals_put_isSym, aAllMapVals_del_str, aAllMapVals_del_sym, aAllMapVals_del_isSym, " + "aIsMap_put_sym, aIsMap_del_sym, aMapNoDup_put_sym, aMapNoDup_del_sym, " + "aMapHasB_put_sym_same, aMapHasB_put_sym_ne, aMapGet_put_sym_same, aMapGet_put_sym_ne, " + "aMapHasB_del_sym_same, aMapHasB_del_sym_ne, aMapGet_del_sym_ne, aMapLenN_put_sym, aMapLenN_del_sym, " + "aMapGetOr_sym_of_has, aMapGetOr_sym_of_not_has, " + "aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, " + "aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, " + "aSymPred, aSymPred_val, aSymPred_noErr, aIn61, aIsInt, aIsStr, aIsSym, aIsMap, aIsErr, " + "aUnboxInt, aUnboxStr, aUnboxBool, aLenAcc")

# Collects `aIsRec_<h>` and `aIsRecRef_<h>` names for every shape in `rmap`, for `grind` hints.
def xal_t18_rec_pred_names(rmap) -> list[str]:
    if (rmap is None):
        return None
    else:
        return xal_t18_rec_pred_names_loop(map_keys(rmap), rmap, None)

# Loop of xal-t18-rec-pred-names over registered shape names.
# local
def xal_t18_rec_pred_names_loop(ks, rmap, acc) -> list[str]:
    if (ks is None):
        return reverse(acc)
    else:
        sn = head(ks)
        h = al_sub(sn, al_len(xal_t15_rec_pfx()), al_len(sn))
        ri = rmap.get(sn)
        acc1 = cons(("aIsRec_" + h), acc)
        acc2 = (cons(("aIsRecRef_" + h), acc1) if al_truthy(xal_t18_rinfo_refined_p(ri)) else acc1)
        return xal_t18_rec_pred_names_loop(tail(ks), rmap, acc2)

# Builds the full `grind [...]` argument list combining base T18 lemmas and active record predicates.
def xal_t18_grind_args(tenv) -> str:
    rns = xal_t18_rec_pred_names(xal_tenv_rmap(tenv))
    if (rns is None):
        return xal_t18_grind_base()
    else:
        return (xal_join(rns, ", ") + ", " + xal_t18_grind_base())

# Builds the auto-discharge tactic string for `_h_reqN` and `_h_recN` binders.
def xal_t18_req_tac(tenv) -> str:
    return ("by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | " + "(grind [" + xal_t18_grind_args(tenv) + "]) | " + "(simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega)")

# True when a record shape info `#(sname closed fields)` carries at least one field refinement predicate.
def xal_t18_rinfo_refined_p(ri) -> bool:
    if (ri is None):
        return None
    else:
        return xal_t18_fields_refined_p(al_at(ri, 2))

# Loop of xal-t18-rinfo-refined-p over canonical field vectors.
# local
def xal_t18_fields_refined_p(fs) -> bool:
    if (fs is None):
        return None
    elif (not (al_at(head(fs), 5) is None)):
        return True
    else:
        return xal_t18_fields_refined_p(tail(fs))

# Translates an integer arithmetic expression over `binder` (an `Int` variable) into Lean `Int` syntax, or nil.
# local
def xal_t18_int_term(e, binder, bvar: str, bkind: str) -> str | None:
    if (numberp(e) and (not f64p(e))):
        return xal_lean_int(e)
    elif (al_eq(e, binder) and al_eq(bkind, sym("int"))):
        return bvar
    elif (not (pairp(e) and al_truthy(xal_proper_list_p(e)) and symbolp(head(e)))):
        return None
    else:
        hd = head(e)
        args = tail(e)
        n = xal_proper_list_len(tail(e))
        if ((al_eq(hd, sym("string-length")) or al_eq(hd, sym("len"))) and
            al_num_eq(n, 1) and
            al_eq(head(args), binder) and
            al_eq(bkind, sym("str"))):
            return ("(Int.ofNat (" + bvar + ").length)")
        elif (al_eq(hd, sym("-")) and al_num_eq(n, 1)):
            a = xal_t18_int_term(head(args), binder, bvar, bkind)
            if (a is None):
                return None
            else:
                return ("(0 - " + a + ")")
        elif (al_truthy(member(hd, [sym("+"), sym("-"), sym("*")])) and al_num_eq(n, 2)):
            a = xal_t18_int_term(nth(0, args), binder, bvar, bkind)
            b = xal_t18_int_term(nth(1, args), binder, bvar, bkind)
            if ((a is None) or (b is None)):
                return None
            else:
                return ("(" + a + " " + str(hd) + " " + b + ")")
        elif (al_truthy(member(hd, [sym("/"), sym("mod")])) and
            al_num_eq(n, 2) and
            numberp(nth(1, args)) and
            (not f64p(nth(1, args))) and
            (not al_num_eq(nth(1, args), 0))):
            a = xal_t18_int_term(nth(0, args), binder, bvar, bkind)
            if (a is None):
                return None
            else:
                return ("(" + ("Int.fdiv" if al_eq(hd, sym("/")) else "Int.fmod") + " " + a + " " + xal_lean_int(nth(1, args)) + ")")
        else:
            return None

# Translates a boolean refinement predicate over `binder` of kind `'int`, `'str`, or `'sym` into a Lean `Bool` expr.
def xal_t18_pred_bool(p, binder, bvar: str, bkind: str) -> str | None:
    if al_eq(p, True):
        return "true"
    elif (p is None):
        return "false"
    elif (not (pairp(p) and al_truthy(xal_proper_list_p(p)) and symbolp(head(p)))):
        return None
    else:
        hd = head(p)
        args = tail(p)
        n = xal_proper_list_len(tail(p))
        if ((al_eq(hd, sym("and")) or al_eq(hd, sym("or"))) and (n >= 1)):
            return xal_t18_pred_bool_join(args, binder, bvar, bkind, (" && " if al_eq(hd, sym("and")) else " || "), None)
        elif (al_eq(hd, sym("not")) and al_num_eq(n, 1)):
            r = xal_t18_pred_bool(head(args), binder, bvar, bkind)
            if (r is None):
                return None
            else:
                return ("(!" + r + ")")
        elif (al_truthy(member(hd, [sym("<"), sym("<="), sym(">"), sym(">="), sym("=")])) and
            al_num_eq(n, 2)):
            a = xal_t18_int_term(nth(0, args), binder, bvar, bkind)
            b = xal_t18_int_term(nth(1, args), binder, bvar, bkind)
            op = (lambda __xar_k: ("<" if al_equal(__xar_k, sym("<")) else ("≤" if al_equal(__xar_k, sym("<=")) else (">" if al_equal(__xar_k, sym(">")) else ("≥" if al_equal(__xar_k, sym(">=")) else "=")))))(hd)
            if ((a is None) or (b is None)):
                return None
            else:
                return ("(decide (" + a + " " + op + " " + b + "))")
        elif ((al_eq(hd, sym("eq")) or al_eq(hd, sym("equal"))) and
            al_num_eq(n, 2) and
            al_eq(bkind, sym("sym"))):
            a = nth(0, args)
            b = nth(1, args)
            sn = (xal_t12_symlit_name(b) if (al_eq(a, binder) and (not (xal_t12_symlit_name(b) is None))) else (xal_t12_symlit_name(a) if (al_eq(b, binder) and (not (xal_t12_symlit_name(a) is None))) else None))
            if (sn is None):
                return None
            else:
                return ("(decide (" + bvar + " = AVal.sym " + xal_lean_str(sn) + "))")
        elif (al_eq(hd, sym("equal")) and al_num_eq(n, 2) and al_eq(bkind, sym("str"))):
            a = nth(0, args)
            b = nth(1, args)
            sv = (b if (al_eq(a, binder) and stringp(b)) else (a if (al_eq(b, binder) and stringp(a)) else None))
            if (sv is None):
                return None
            else:
                return ("(decide (" + bvar + " = " + xal_lean_bytes(sv) + "))")
        else:
            return None

# Joins a non-empty list of boolean predicate expressions with `&&` or `||`.
# local
def xal_t18_pred_bool_join(ps, binder, bvar: str, bkind: str, op: str, acc) -> str | None:
    if (ps is None):
        xs = reverse(acc)
        if (tail(xs) is None):
            return head(xs)
        else:
            return ("(" + xal_join(xs, op) + ")")
    else:
        r = xal_t18_pred_bool(head(ps), binder, bvar, bkind)
        if (r is None):
            return None
        else:
            return xal_t18_pred_bool_join(tail(ps), binder, bvar, bkind, op, cons(r, acc))

# Maps a refined alias base type symbol to its `(pred-wrapper . bkind)` pair, or nil if unmodelled.
def xal_t18_base_wrap(base):
    if (not (symbolp(base) and (not (base is None)))):
        return None
    else:
        s = string_downcase(str(base))
        if (al_equal(s, "i64") or al_equal(s, "fixnum")):
            return cons("aFix61Pred", sym("int"))
        elif (al_equal(s, "int") or al_equal(s, "integer")):
            return cons("aIntPred", sym("int"))
        elif (al_equal(s, "str") or al_equal(s, "string")):
            return cons("aStrPred", sym("str"))
        elif (al_equal(s, "sym") or al_equal(s, "symbol")):
            return cons("aSymPred", sym("sym"))
        else:
            return None

# Builds the Lean `AVal -> Bool` predicate term for `(base binder preds)` (nil if outside the modelled subset).
def xal_t18_elem_pred_lean(base, binder, preds) -> str | None:
    bw = xal_t18_base_wrap(base)
    if ((bw is None) or (preds is None)):
        return None
    else:
        bvar = xal_lean_var(binder)
        body = xal_t18_pred_bool_join(preds, binder, bvar, tail(bw), " && ", None)
        if (body is None):
            return None
        else:
            return ("(" + head(bw) + " (fun " + bvar + " => " + body + "))")

# Translates a T15 record field's refinement list over `__xal_fld` into a Lean `Bool` expression on `rd`, or `'bad`.
def xal_t18_rec_field_ref_lean(base, preds, rd: str):
    lp = xal_t18_elem_pred_lean(base, sym("__xal_fld"), preds)
    if (lp is None):
        return sym("bad")
    else:
        return ("(" + lp + " " + rd + ")")

# Recognizes the internal refined-container type marker `(__xal_t18_ctr ...)`.
def xal_t18_ctr_type_p(ty) -> bool:
    return (pairp(ty) and al_eq(head(ty), sym("__xal_t18_ctr")))

# Recognizes an internal Wave-T18 contract form `(__xal_t18_all ...)` or `(__xal_t18_rec ...)`.
def xal_t18_contract_head_p(hd) -> bool:
    return (al_eq(hd, sym("__xal_t18_all")) or al_eq(hd, sym("__xal_t18_rec")))

# True when `ty` mentions any refined alias or inline refinement anywhere inside it.
def xal_t18_has_ref_anywhere_p(ty, amap, tmap, depth: int) -> bool:
    if (depth <= 0):
        return True
    elif (symbolp(ty) and (not (ty is None))):
        return (al_bool((ty in amap)) and al_eq(head(amap.get(ty)), sym("refine")))
    elif (not (pairp(ty) and al_truthy(xal_proper_list_p(ty)))):
        return None
    elif al_eq(head(ty), sym("quote")):
        return None
    elif al_truthy(xal_t12_refine_form_p(ty, tmap)):
        return True
    else:
        return xal_t18_has_ref_list_p(tail(ty), amap, tmap, al_wrap((depth - 1)))

# Loop of xal-t18-has-ref-anywhere-p across a list of type arguments.
# local
def xal_t18_has_ref_list_p(xs, amap, tmap, depth: int) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t18_has_ref_anywhere_p(head(xs), amap, tmap, depth)):
        return True
    else:
        return xal_t18_has_ref_list_p(tail(xs), amap, tmap, depth)

# Maps an unrefined map key type symbol to its supported internal kind (`'str`, `'sym`, `'int`), or nil.
# local
def xal_t18_map_key_kind(kty):
    if (not (symbolp(kty) and (not (kty is None)))):
        return None
    else:
        s = string_downcase(str(kty))
        if (al_equal(s, "str") or al_equal(s, "string")):
            return sym("str")
        elif (al_equal(s, "sym") or al_equal(s, "symbol")):
            return sym("sym")
        elif (al_equal(s, "i64") or al_equal(s, "fixnum") or al_equal(s, "int") or al_equal(s, "integer")):
            return sym("int")
        else:
            return None

# True when `hs` is a built-in container or compound type head where an unmodelled nested refinement must fail closed.
def xal_t18_compound_ctr_head_p(hs: str) -> bool:
    return al_bool((not (member(hs, ["list", "vec", "vector", "pvec", "map", "pair", "tuple", "or", "pid", "future"]) is None)))

# Resolves a refined-element container type `(list R)` / `(vec R)` / `(pvec R)` / `(map K R)` into
# `(vec 'ok new-type fact)`, `(vec 'none)` when `ty` is not a refined container, or `(vec nil err-msg)`
# when `ty` uses an unmodelled nested/key/inline refined container shape (fail closed).
def xal_t18_rw_container(ty, subject, amap, tmap) -> list[Any]:
    if (not (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty)))):
        return [sym("none")]
    else:
        hs = xal_unbang_type_str(head(ty))
        args = tail(ty)
        n = xal_proper_list_len(args)
        if ((al_equal(hs, "list") or al_equal(hs, "vec") or al_equal(hs, "vector") or al_equal(hs, "pvec")) and
            al_num_eq(n, 1)):
            elem = head(args)
            ck = (sym("list") if al_equal(hs, "list") else (sym("pvec") if al_equal(hs, "pvec") else sym("vec")))
            return xal_t18_rw_ctr_elem(ty, ck, None, elem, subject, amap, tmap)
        elif (al_equal(hs, "map") and al_num_eq(n, 2)):
            kty = nth(0, args)
            vty = nth(1, args)
            if al_truthy(xal_t18_has_ref_anywhere_p(kty, amap, tmap, 16)):
                return [
                    None,
                    ("Lean verify error: refined map key type in " + format_sexp(ty) + " is not modelled; only map value refinements are supported")
                ]
            elif (not al_truthy(xal_t18_has_ref_anywhere_p(vty, amap, tmap, 16))):
                return [sym("none")]
            elif (xal_t18_map_key_kind(kty) is None):
                return [
                    None,
                    ("Lean verify error: map key type " + format_sexp(kty) + " in refined map " + format_sexp(ty) + " is not modelled")
                ]
            else:
                return xal_t18_rw_ctr_elem(ty, sym("map"), kty, vty, subject, amap, tmap)
        elif ((al_truthy(xal_t18_compound_ctr_head_p(hs)) or al_equal(hs, "?")) and
            al_truthy(xal_t18_has_ref_anywhere_p(ty, amap, tmap, 16))):
            return [
                None,
                ("Lean verify error: refined alias nested inside " + format_sexp(ty) + " is not modelled; only top-level (list R), (vec R), (pvec R), and (map K R) are supported")
            ]
        else:
            return [sym("none")]

# Validates and lowers the refined element type `elem` of container kind `ck` (`list`/`vec`/`pvec`/`map`).
# local
def xal_t18_rw_ctr_elem(ty, ck, kty, elem, subject, amap, tmap) -> list[Any]:
    if (not al_truthy(xal_t18_has_ref_anywhere_p(elem, amap, tmap, 16))):
        return [sym("none")]
    elif al_truthy(xal_t12_refine_form_p(elem, tmap)):
        return [
            None,
            ("Type error: inline refinement inside container " + format_sexp(ty) + " is not allowed; declare a (type ...) alias")
        ]
    elif (not (symbolp(elem) and
        (not (elem is None)) and
        (elem in amap) and
        al_eq(head(amap.get(elem)), sym("refine")))):
        return [
            None,
            ("Lean verify error: nested refined container " + format_sexp(ty) + " is not modelled; only single-level refined containers are supported")
        ]
    else:
        al = amap.get(elem)
        res = xal_t12_resolve_refine(tail(al), amap, tmap, map_put({}, elem, True), 32)
        if (head(res) is None):
            return [None, tail(res)]
        else:
            base = head(tail(res))
            binder = head(tail(tail(al)))
            preds = tail(tail(res))
            lp = xal_t18_elem_pred_lean(base, binder, preds)
            if (xal_t18_base_wrap(base) is None):
                return [
                    None,
                    ("Lean verify error: refined container element base type " + str(base) + " in " + format_sexp(ty) + " is not modelled")
                ]
            elif (lp is None):
                return [
                    None,
                    ("Lean verify error: refinement predicate on " + str(elem) + " inside container " + format_sexp(ty) + " is outside the modelled subset")
                ]
            else:
                nty = (
                    [sym("__xal_t18_ctr"), sym("map"), kty, base, binder, preds]
                    if al_eq(ck, sym("map"))
                    else [sym("__xal_t18_ctr"), ck, base, binder, preds]
                )
                fact = [sym("__xal_t18_all"), [sym("quote"), [ck, base, binder, preds]], subject]
                return [sym("ok"), nty, fact]

# Rejects any refined container appearing in a struct or ADT field type (only function boundaries are modelled).
def xal_t18_check_field_ctr(ty, amap, tmap) -> str | None:
    if (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_truthy(xal_t18_compound_ctr_head_p(xal_unbang_type_str(head(ty)))) and
        al_truthy(xal_t18_has_ref_anywhere_p(ty, amap, tmap, 16))):
        return ("Lean verify error: refined container " + format_sexp(ty) + " is only modelled at function parameter and return boundaries")
    else:
        return None

# Resolves an internal `(__xal_t18_ctr ...)` marker into its internal typed kind descriptor.
def xal_t18_ctr_kind(ty):
    ck = nth(1, ty)
    is_map = al_eq(ck, sym("map"))
    kty = (nth(2, ty) if al_truthy(is_map) else None)
    base = (nth(3, ty) if al_truthy(is_map) else nth(2, ty))
    binder = (nth(4, ty) if al_truthy(is_map) else nth(3, ty))
    preds = (nth(5, ty) if al_truthy(is_map) else nth(4, ty))
    bw = xal_t18_base_wrap(base)
    lp = xal_t18_elem_pred_lean(base, binder, preds)
    if ((bw is None) or (lp is None)):
        return None
    else:
        ek = tail(bw)
        if al_eq(ck, sym("list")):
            return [sym("rlist"), ek, base, binder, preds, lp]
        elif al_eq(ck, sym("vec")):
            return [sym("rvec"), ek, base, binder, preds, lp]
        elif al_eq(ck, sym("pvec")):
            return [sym("rpvec"), ek, base, binder, preds, lp]
        elif al_eq(ck, sym("map")):
            kk = xal_t18_map_key_kind(kty)
            if (kk is None):
                return None
            else:
                return [sym("rmap"), kk, ek, base, binder, preds, lp]
        else:
            return None

# True when `k` is one of the Wave-T18 AVal-backed container or record kinds.
def xal_t18_aval_kind_p(k) -> bool:
    return (
        member(head(k), [sym("rlist"), sym("rvec"), sym("rpvec"), sym("rmap"), sym("rec")])
        if pairp(k)
        else None
    )

# Boundary compatibility for Wave-T18 kinds: same container tag and scalar element/key kind (Lean proves pred entailment).
def xal_t18_kind_flow_ok_p(actual, expected) -> bool:
    return (
        (
            (
                (al_equal(head(tail(actual)), head(tail(expected))) if al_truthy(member(head(actual), [sym("rlist"), sym("rvec"), sym("rpvec")])) else ((al_equal(nth(1, actual), nth(1, expected)) and al_equal(nth(2, actual), nth(2, expected))) if al_eq(head(actual), sym("rmap")) else (al_equal(head(tail(actual)), head(tail(expected))) if al_eq(head(actual), sym("rec")) else None)))
                if al_eq(head(actual), head(expected))
                else None
            )
            if pairp(expected)
            else None
        )
        if pairp(actual)
        else None
    )

# Maps an internal `(__xal_t18_ctr ...)` type to its shallow AVal runtime guard predicate name.
def xal_t18_ctr_aval_pred(ty) -> str:
    ck = nth(1, ty)
    if al_eq(ck, sym("list")):
        return "aIsList"
    elif al_eq(ck, sym("pvec")):
        return "aIsPvec"
    elif al_eq(ck, sym("map")):
        return "aIsMap"
    else:
        return "aIsVec"

# Translates `(__xal_t18_all '(ck base binder preds) subj)` into a Lean `Prop` (`aAll* P subj = true`).
def xal_t18_all_prop(args, vt, tsigs, tenv) -> str | None:
    if (not (al_num_eq(xal_proper_list_len(args), 2) and
        pairp(nth(0, args)) and
        al_eq(head(nth(0, args)), sym("quote")) and
        pairp(tail(nth(0, args))) and
        al_num_eq(xal_proper_list_len(head(tail(nth(0, args)))), 4))):
        return None
    else:
        meta = head(tail(nth(0, args)))
        ck = nth(0, meta)
        base = nth(1, meta)
        binder = nth(2, meta)
        preds = nth(3, meta)
        subj = nth(1, args)
        lp = xal_t18_elem_pred_lean(base, binder, preds)
        rs = xal_contract_term(subj, vt, tsigs, tenv, None)
        qfn = ("aAllList" if al_eq(ck, sym("list")) else ("aAllVec" if al_eq(ck, sym("vec")) else ("aAllPvec" if al_eq(ck, sym("pvec")) else ("aAllMapVals" if al_eq(ck, sym("map")) else None))))
        if ((lp is None) or (rs is None) or (qfn is None)):
            return None
        else:
            return ("(" + qfn + " " + lp + " " + tail(rs) + " = true)")

# Translates `(__xal_t18_rec 'sname subj)` into a Lean `Prop` (`aIsRecRef_<h> subj = true` or `aIsRec_<h> subj = true`).
def xal_t18_rec_prop(args, vt, tsigs, tenv) -> str | None:
    if (not (al_num_eq(xal_proper_list_len(args), 2) and
        pairp(nth(0, args)) and
        al_eq(head(nth(0, args)), sym("quote")) and
        pairp(tail(nth(0, args))) and
        symbolp(head(tail(nth(0, args)))))):
        return None
    else:
        sn_sym = head(tail(nth(0, args)))
        subj = nth(1, args)
        sn = string_downcase(str(sn_sym))
        rmap = xal_tenv_rmap(tenv)
        ri = (None if (rmap is None) else al_map_get_or(rmap, sn, None))
        rs = xal_contract_term(subj, vt, tsigs, tenv, None)
        if ((ri is None) or (rs is None) or (not al_truthy(xal_t15_rec_sym_ok_p(sn)))):
            return None
        else:
            h = al_sub(sn, al_len(xal_t15_rec_pfx()), al_len(sn))
            pfx = ("aIsRecRef_" if al_truthy(xal_t18_rinfo_refined_p(ri)) else "aIsRec_")
            return ("(" + pfx + h + " " + tail(rs) + " = true)")

# Marks `sym` as a known non-null refined list in `vt` (key 17).
def xal_t18_vt_mark_nonnull(vt, sym_2):
    if symbolp(sym_2):
        return map_put(vt, 17, map_put(al_map_get_or(vt, 17, {}), sym_2, True))
    else:
        return vt

# True when `sym` is statically known non-null in `vt` (either key 17 or minimum length >= 1).
def xal_t18_vt_nonnull_p(vt, sym_2) -> bool:
    return (
        (
            True
            if (sym_2 in al_map_get_or(vt, 17, {}))
            else (
                lambda ml:
                    (al_bool((not (ml is None))) and al_bool((ml >= 1)))
            )(xal_vt_get_vlen_min(vt, sym_2))
        )
        if symbolp(sym_2)
        else None
    )

# Records that map/record `msym` is statically known to contain key `kexpr` in `vt` (key 18).
def xal_t18_vt_mark_has(vt, msym, kexpr):
    if symbolp(msym):
        return map_put(vt, 18, cons(cons(msym, kexpr), al_map_get_or(vt, 18, None)))
    else:
        return vt

# True when `(has msym kexpr)` is recorded in `vt` (key 18).
def xal_t18_vt_has_p(vt, msym, kexpr) -> bool:
    return (xal_t18_has_list_p(al_map_get_or(vt, 18, None), msym, kexpr) if symbolp(msym) else None)

# Scans recorded `(map-sym . key-expr)` presence pairs.
# local
def xal_t18_has_list_p(xs, msym, kexpr) -> bool:
    if (xs is None):
        return None
    elif (al_eq(head(head(xs)), msym) and al_equal(tail(head(xs)), kexpr)):
        return True
    else:
        return xal_t18_has_list_p(tail(xs), msym, kexpr)

# Clears Wave-T18 non-null and key-presence facts referencing `sym` when `sym` is rebound.
def xal_t18_vt_clear(vt, sym_2):
    m17 = al_map_get_or(vt, 17, {})
    l18 = al_map_get_or(vt, 18, None)
    vt1 = (map_put(vt, 17, map_del(m17, sym_2)) if (sym_2 in m17) else vt)
    if (l18 is None):
        return vt1
    else:
        return map_put(vt1, 18, xal_t18_drop_has(l18, sym_2, None))

# Drops any key-presence pair whose map or key mentions `sym`.
# local
def xal_t18_drop_has(xs, sym_2, acc):
    if (xs is None):
        return reverse(acc)
    else:
        p = head(xs)
        return xal_t18_drop_has(tail(xs), sym_2, (acc if (al_eq(head(p), sym_2) or al_eq(tail(p), sym_2)) else cons(p, acc)))

# True when any parameter type in `ptypes` is a refined `(map sym R)` container.
# local
def xal_t18_has_sym_rmap_p(ptypes) -> bool:
    if (not pairp(ptypes)):
        return None
    elif (al_truthy(xal_t18_ctr_type_p(head(ptypes))) and
        al_eq(nth(1, head(ptypes)), sym("map")) and
        al_eq(xal_t18_map_key_kind(nth(2, head(ptypes))), sym("sym"))):
        return True
    else:
        return xal_t18_has_sym_rmap_p(tail(ptypes))

# Collects `(param . pred-name)` pairs for unrefined record parameters and `sym` keys of refined sym-maps.
def xal_t18_rec_param_facts(params, ptypes, rmap, acc):
    return xal_t18_rec_param_facts_in(params, ptypes, rmap, xal_t18_has_sym_rmap_p(ptypes), acc)

# Loop of xal-t18-rec-param-facts over parallel parameter name and type lists.
# local
def xal_t18_rec_param_facts_in(params, ptypes, rmap, need_sym: bool, acc):
    if ((params is None) or (ptypes is None)):
        return reverse(acc)
    else:
        p = head(params)
        pt = head(ptypes)
        sn = (string_downcase(str(pt)) if (symbolp(pt) and (not (pt is None))) else "")
        ri = (
            al_map_get_or(rmap, sn, None)
            if ((not (rmap is None)) and al_truthy(xal_t15_rec_sym_ok_p(sn)))
            else None
        )
        is_sym = ((al_equal(sn, "sym") or al_equal(sn, "symbol")) if al_truthy(need_sym) else None)
        return xal_t18_rec_param_facts_in(tail(params), tail(ptypes), rmap, need_sym, (cons(cons(p, ("aIsRec_" + al_sub(sn, al_len(xal_t15_rec_pfx()), al_len(sn)))), acc) if ((not (ri is None)) and (not al_truthy(xal_t18_rinfo_refined_p(ri)))) else (cons(cons(p, "aIsSym"), acc) if al_truthy(is_sym) else acc)))

# Emits a `@[simp, grind =] private theorem __xal_inv_<lname>` recording the return invariant of a record/refined-container helper.
def xal_t18_emit_inv_theorem(lname: str, params, pkinds, ptypes, ret_ty, ret_k, vfacts, rfacts, reqs, vt0, tsigs, tenv, has_reqs, single_inv_spec) -> str:
    inv_prop_fn = xal_t18_ret_inv_prop(ret_k, "X", xal_tenv_rmap(tenv))
    if (inv_prop_fn is None):
        return ""
    else:
        rparams = xal_contract_req_params(reqs, 0, vt0, tsigs, tenv, None)
        if (head(rparams) is None):
            return ""
        else:
            tpstr = xal_fmt_typed_params_loop(params, pkinds, None)
            vlstrs = xal_vlen_spec_binders(vfacts, 0, None)
            rcstrs = xal_t18_rec_spec_binders(rfacts, 0, None)
            fixstrs = (
                xal_fix61_spec_binders(params, ptypes, 0, None)
                if al_truthy(xal_t18_needs_fix61_p(ptypes, ret_ty, xal_tenv_rmap(tenv)))
                else None
            )
            rstrs = xal_append_fast(vlstrs, xal_append_fast(rcstrs, xal_append_fast(tail(rparams), fixstrs)))
            all_binders = (tpstr if (rstrs is None) else (xal_join(rstrs, " ") if al_num_eq(al_len(tpstr), 0) else (tpstr + " " + xal_join(rstrs, " "))))
            pnames = xal_fmt_param_names(params, None)
            vlnames = xal_vlen_arg_names(vfacts, 0, None)
            rcnames = xal_t18_rec_arg_names(rfacts, 0, None)
            reqnames = (xal_rec_req_names(reqs, 0, None) if al_truthy(has_reqs) else None)
            rnames = xal_join(xal_append_fast(vlnames, xal_append_fast(rcnames, reqnames)), " ")
            call_args = ("" if (al_num_eq(al_len(pnames), 0) and al_num_eq(al_len(rnames), 0)) else (rnames if al_num_eq(al_len(pnames), 0) else (pnames if al_num_eq(al_len(rnames), 0) else (pnames + " " + rnames))))
            call_rhs = ((lname + "_typed") if al_num_eq(al_len(call_args), 0) else (lname + "_typed " + call_args))
            spec_rhs = ((lname + "_spec") if al_num_eq(al_len(call_args), 0) else (lname + "_spec " + call_args))
            prop = xal_t18_ret_inv_prop(ret_k, call_rhs, xal_tenv_rmap(tenv))
            sig_binders = ("" if al_num_eq(al_len(all_binders), 0) else (" " + all_binders))
            gargs = xal_t18_grind_args(tenv)
            if ((prop is None) or (not (fixstrs is None))):
                return ""
            elif al_truthy(single_inv_spec):
                return ("@[simp, grind =] private theorem __xal_inv_" + lname + sig_binders + " :\n" + "    " + prop + " :=\n" + "  " + spec_rhs + "\n\n")
            else:
                return ("set_option linter.unusedSimpArgs false in\n" + "@[simp, grind =] private theorem __xal_inv_" + lname + sig_binders + " :\n" + "    " + prop + " := by\n" + "  (try unfold " + lname + "_typed at *); first | rfl | decide | (simp_all; done) | (try grind [" + gargs + "])\n\n")

# Emits auto-discharged `(_h_recN : aIsRec_<h> p = true := by ...)` binders on `_typed` definitions.
def xal_t18_rec_typed_binders(rfacts, idx, tenv, acc):
    if (rfacts is None):
        return reverse(acc)
    else:
        rf = head(rfacts)
        lv = xal_lean_var(head(rf))
        pn = tail(rf)
        return xal_t18_rec_typed_binders(tail(rfacts), al_wrap((idx + 1)), tenv, cons(
            ("(_h_rec" + str(idx) + " : " + pn + " " + lv + " = true := " + xal_t18_req_tac(tenv) + ")"),
            acc
        ))

# Emits `(_h_recN : aIsRec_<h> p = true)` hypothesis binders on `_spec` and `__xal_inv_*` theorems.
def xal_t18_rec_spec_binders(rfacts, idx, acc):
    if (rfacts is None):
        return reverse(acc)
    else:
        rf = head(rfacts)
        lv = xal_lean_var(head(rf))
        pn = tail(rf)
        return xal_t18_rec_spec_binders(tail(rfacts), al_wrap((idx + 1)), cons(("(_h_rec" + str(idx) + " : " + pn + " " + lv + " = true)"), acc))

# Generates ordered `_h_rec0`, `_h_rec1`, ... hypothesis names forwarded to `_typed`.
def xal_t18_rec_arg_names(rfacts, idx, acc):
    if (rfacts is None):
        return reverse(acc)
    else:
        return xal_t18_rec_arg_names(tail(rfacts), al_wrap((idx + 1)), cons(("_h_rec" + str(idx)), acc))

# Returns the invariant `Prop` string for a record or refined-container return value `call-rhs`, or nil.
def xal_t18_ret_inv_prop(ret_k, call_rhs: str, rmap) -> str | None:
    if (not pairp(ret_k)):
        return None
    elif al_eq(head(ret_k), sym("rec")):
        sn = head(tail(ret_k))
        ri = (None if (rmap is None) else al_map_get_or(rmap, sn, None))
        if (ri is None):
            return None
        else:
            return (("aIsRecRef_" if al_truthy(xal_t18_rinfo_refined_p(ri)) else "aIsRec_") + al_sub(sn, al_len(xal_t15_rec_pfx()), al_len(sn)) + " (" + call_rhs + ") = true")
    elif al_eq(head(ret_k), sym("rlist")):
        return ("aAllList " + nth(5, ret_k) + " (" + call_rhs + ") = true")
    elif al_eq(head(ret_k), sym("rvec")):
        return ("aAllVec " + nth(5, ret_k) + " (" + call_rhs + ") = true")
    elif al_eq(head(ret_k), sym("rpvec")):
        return ("aAllPvec " + nth(5, ret_k) + " (" + call_rhs + ") = true")
    elif al_eq(head(ret_k), sym("rmap")):
        return ("aAllMapVals " + nth(6, ret_k) + " (" + call_rhs + ") = true")
    else:
        return None

# True when any parameter or return type is a record or refined container needing fix61 bounds on `i64` params.
def xal_t18_needs_fix61_p(ptypes, ret_ty, rmap) -> bool:
    return al_or(xal_t18_ty_rec_or_ctr_p(ret_ty, rmap), lambda: xal_t18_any_rec_or_ctr_p(ptypes, rmap))

# True when one type is a record shape or refined-container marker.
# local
def xal_t18_ty_rec_or_ctr_p(ty, rmap) -> bool:
    return al_or(
        xal_t18_ctr_type_p(ty),
        lambda: (
            (
                (
                    (al_bool((not (rmap is None))) and al_bool((string_downcase(str(ty)) in rmap)))
                    if al_truthy(xal_t15_rec_sym_ok_p(string_downcase(str(ty))))
                    else None
                )
                if (not (ty is None))
                else None
            )
            if symbolp(ty)
            else None
        )
    )

# Loop of xal-t18-ty-rec-or-ctr-p across a list of types.
# local
def xal_t18_any_rec_or_ctr_p(tys, rmap) -> bool:
    if (not pairp(tys)):
        return None
    elif al_truthy(xal_t18_ty_rec_or_ctr_p(head(tys), rmap)):
        return True
    else:
        return xal_t18_any_rec_or_ctr_p(tail(tys), rmap)

# Seeds purity lexical bindings with key-size 1 for runtime-guarded exact scalar parameters (`str`, `sym`, `i64`, `int`).
def xal_t18_pure_add_typed_params(params, ptypes, acc):
    if (params is None):
        return acc
    else:
        p = head(params)
        pt = (head(ptypes) if pairp(ptypes) else None)
        s = (string_downcase(str(pt)) if (symbolp(pt) and (not (pt is None))) else "")
        v = (
            1
            if al_truthy(member(s, ["str", "string", "sym", "symbol", "i64", "fixnum", "int", "integer"]))
            else True
        )
        return xal_t18_pure_add_typed_params(tail(params), (tail(ptypes) if pairp(ptypes) else None), map_put(acc, p, v))

# True when any defun in the program uses a refined record or refined-element container (for forgery audits).
def xal_t18_has_refined_types_p(defuns, rmap) -> bool:
    if (defuns is None):
        return None
    elif al_truthy((
        lambda d:
            al_or(xal_t18_ty_refined_p(al_at(d, 4), rmap), lambda: xal_t18_any_refined_p(al_at(d, 3), rmap))
    )(head(defuns))):
        return True
    else:
        return xal_t18_has_refined_types_p(tail(defuns), rmap)

# True when `ty` is a refined-element container or a refined-field record shape.
# local
def xal_t18_ty_refined_p(ty, rmap) -> bool:
    return al_or(
        xal_t18_ctr_type_p(ty),
        lambda: (
            (
                (
                    (
                        xal_t18_rinfo_refined_p(al_map_get_or(rmap, string_downcase(str(ty)), None))
                        if (not (rmap is None))
                        else None
                    )
                    if al_truthy(xal_t15_rec_sym_ok_p(string_downcase(str(ty))))
                    else None
                )
                if (not (ty is None))
                else None
            )
            if symbolp(ty)
            else None
        )
    )

# Loop of xal-t18-ty-refined-p over a list of types.
# local
def xal_t18_any_refined_p(tys, rmap) -> bool:
    if (not pairp(tys)):
        return None
    elif al_truthy(xal_t18_ty_refined_p(head(tys), rmap)):
        return True
    else:
        return xal_t18_any_refined_p(tail(tys), rmap)

# Boxes a typed Lean expression `s` of kind `k` into an `AVal` term, or nil if unboxable.
def xal_t18_box(k, s: str) -> str | None:
    bk = xal_strip_utd(k)
    if al_eq(bk, sym("int")):
        return ("(AVal.int " + s + ")")
    elif al_eq(bk, sym("str")):
        return ("(AVal.str " + s + ")")
    elif (al_eq(bk, sym("bool")) or al_eq(bk, sym("tbool"))):
        return ("(aBool " + s + ")")
    elif (al_truthy(xal_t12_symish_p(bk)) or
        al_truthy(xal_t18_aval_kind_p(bk)) or
        al_eq(bk, sym("aval"))):
        return s
    elif al_truthy(xal_opt_kind_p(bk)):
        inner = xal_t18_box(head(tail(bk)), "__xal_ov")
        if (inner is None):
            return None
        else:
            return ("(match " + s + " with | none => AVal.nil | some __xal_ov => " + inner + ")")
    else:
        return None

# Unboxes an `AVal` term `s` into kind `k`, returning `(cons k lean-str)` or nil.
def xal_t18_unbox(k, s: str):
    if al_eq(k, sym("int")):
        return cons(sym("int"), ("(aUnboxInt " + s + ")"))
    elif al_eq(k, sym("str")):
        return cons(sym("str"), ("(aUnboxStr " + s + ")"))
    elif al_eq(k, sym("bool")):
        return cons(sym("tbool"), ("(aUnboxBool " + s + ")"))
    elif (al_truthy(xal_t12_symish_p(k)) or al_truthy(xal_t18_aval_kind_p(k))):
        return cons(k, s)
    elif al_truthy(xal_opt_kind_p(k)):
        in_ = xal_t18_unbox(head(tail(k)), "__xal_ov")
        if (in_ is None):
            return None
        else:
            return cons(k, ("(match " + s + " with | AVal.nil => none | __xal_ov => some " + tail(in_) + ")"))
    else:
        return None

# Translates a subexpression via either `xal-typed-expr` (`in-c` nil) or `xal-contract-term` (`in-c` t).
# local
def xal_t18_sub(e, vt, tsigs, tenv, ek, in_c: bool):
    if al_truthy(in_c):
        return xal_contract_term(e, vt, tsigs, tenv, ek)
    else:
        return xal_typed_expr(e, vt, tsigs, tenv, None, ek)

# Accepts only runtime-validated kinds (never unvalidated `(utd . K)` or truthiness-only `'tbool`).
# local
def xal_t18_exact_kind_ok_p(actual, expected) -> bool:
    return (
        (
            (
                True
                if al_equal(actual, expected)
                else al_or(
                    xal_t12_symset_flow_ok_p(actual, expected),
                    lambda: xal_t18_kind_flow_ok_p(actual, expected)
                )
            )
            if (not al_eq(actual, sym("tbool")))
            else None
        )
        if (not al_truthy(xal_utd_p(actual)))
        else None
    )

# Translates and boxes a list of elements at kind `ek`.
# local
def xal_t18_box_list(xs, ek, vt, tsigs, tenv, in_c: bool, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        r = xal_t18_sub(head(xs), vt, tsigs, tenv, ek, in_c)
        if ((r is None) or (not al_truthy(xal_t18_exact_kind_ok_p(head(r), ek)))):
            return cons(None, None)
        else:
            bx = xal_t18_box(head(r), tail(r))
            if (bx is None):
                return cons(None, None)
            else:
                return xal_t18_box_list(tail(xs), ek, vt, tsigs, tenv, in_c, cons(bx, acc))

# Translates a `(map k1 v1 ...)` literal for a refined `(rmap kk ek ...)` type using `aMapPutChecked`.
# local
def xal_t18_rmap_lit(xs, kk, ek, lp: str, vt, tsigs, tenv, in_c: bool, acc: str) -> str | None:
    if (xs is None):
        return acc
    elif (tail(xs) is None):
        return None
    else:
        rk = xal_t18_sub(head(xs), vt, tsigs, tenv, kk, in_c)
        rv = xal_t18_sub(head(tail(xs)), vt, tsigs, tenv, ek, in_c)
        if ((rk is None) or
            (rv is None) or
            (not al_truthy(xal_t18_exact_kind_ok_p(head(rk), kk))) or
            (not al_truthy(xal_t18_exact_kind_ok_p(head(rv), ek)))):
            return None
        else:
            bk = xal_t18_box(head(rk), tail(rk))
            bv = xal_t18_box(head(rv), tail(rv))
            if ((bk is None) or (bv is None)):
                return None
            else:
                return xal_t18_rmap_lit(tail(tail(xs)), kk, ek, lp, vt, tsigs, tenv, in_c, ("(aMapPutChecked " + lp + " " + acc + " " + bk + " " + bv + ")"))

# Translates a `(map ':k1 v1 ...)` literal for a record `(rec sname)` type using `aMapPut`.
# local
def xal_t18_rec_lit(xs, ri, vt, tsigs, tenv, in_c: bool, acc: str) -> str | None:
    if (xs is None):
        return acc
    elif (tail(xs) is None):
        return None
    else:
        kstr = xal_t15_lit_key(head(xs))
        if (kstr is None):
            return None
        else:
            f = xal_t18_find_field(al_at(ri, 2), kstr)
            fk = (None if (f is None) else xal_type_kind(al_at(f, 2), xal_tenv_smap(tenv), xal_tenv_dmap(tenv)))
            rv = xal_t18_sub(head(tail(xs)), vt, tsigs, tenv, fk, in_c)
            if ((rv is None) or
                ((not (fk is None)) and (not al_truthy(xal_t18_exact_kind_ok_p(head(rv), fk))))):
                return None
            else:
                bv = xal_t18_box(head(rv), tail(rv))
                if (bv is None):
                    return None
                else:
                    return xal_t18_rec_lit(tail(tail(xs)), ri, vt, tsigs, tenv, in_c, ("(aMapPut " + acc + " (AVal.sym " + xal_lean_str(kstr) + ") " + bv + ")"))

# Looks up canonical record field info by lowercased keyword key string.
# local
def xal_t18_find_field(fs, k: str):
    if (fs is None):
        return None
    elif al_equal(al_at(head(fs), 0), k):
        return head(fs)
    else:
        return xal_t18_find_field(tail(fs), k)

# Translates record operations (`get`, `get-or`, `has`, `put`, `del`, `len`) on a record receiver `r0` of kind `(rec sname)`.
# local
def xal_t18_rec_op(hd, args, len_2, r0, vt, tsigs, tenv, prop_ctx, in_c: bool):
    sn = head(tail(head(r0)))
    rmap = xal_tenv_rmap(tenv)
    ri = (None if (rmap is None) else al_map_get_or(rmap, sn, None))
    if (ri is None):
        return None
    elif ((al_eq(hd, sym("len")) or al_eq(hd, sym("map-len"))) and al_num_eq(len_2, 1)):
        if al_truthy(al_at(ri, 1)):
            return cons(sym("int"), ("(Int.ofNat (aMapLenN " + tail(r0) + "))"))
        else:
            return None
    elif (len_2 < 2):
        return None
    else:
        kstr = xal_t15_lit_key(nth(1, args))
        f = (None if (kstr is None) else xal_t18_find_field(al_at(ri, 2), kstr))
        if (f is None):
            return None
        else:
            lk = ("(AVal.sym " + xal_lean_str(kstr) + ")")
            fk = xal_type_kind(al_at(f, 2), xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
            req = al_at(f, 1)
            if ((al_eq(hd, sym("has")) or al_eq(hd, sym("map-has"))) and al_num_eq(len_2, 2)):
                em = ("(aMapHasB " + tail(r0) + " " + lk + ")")
                return cons(sym("bool"), ((em + " = true") if al_truthy(prop_ctx) else em))
            elif ((al_eq(hd, sym("get")) or al_eq(hd, sym("map-get"))) and
                al_num_eq(len_2, 2) and
                (not (fk is None))):
                rd = ("(aMapGet " + tail(r0) + " " + lk + ")")
                if (al_truthy(req) or
                    (symbolp(nth(0, args)) and al_truthy(xal_t18_vt_has_p(vt, nth(0, args), nth(1, args))))):
                    return xal_t18_unbox(fk, rd)
                elif (al_eq(fk, sym("int")) or al_eq(fk, sym("str")) or al_truthy(xal_t12_symish_p(fk))):
                    ub = xal_t18_unbox(fk, rd)
                    if (ub is None):
                        return None
                    else:
                        return cons(
                            [sym("opt"), fk],
                            ("(if aMapHasB " + tail(r0) + " " + lk + " then some " + tail(ub) + " else none)")
                        )
                else:
                    return None
            elif ((al_eq(hd, sym("get-or")) or al_eq(hd, sym("map-get-or"))) and
                al_num_eq(len_2, 3) and
                (not (fk is None))):
                rd = xal_t18_sub(nth(2, args), vt, tsigs, tenv, fk, in_c)
                if ((rd is None) or (not al_truthy(xal_t18_exact_kind_ok_p(head(rd), fk)))):
                    return None
                else:
                    bd = xal_t18_box(head(rd), tail(rd))
                    if (bd is None):
                        return None
                    else:
                        return xal_t18_unbox(fk, ("(aMapGetOr " + tail(r0) + " " + lk + " " + bd + ")"))
            elif ((al_eq(hd, sym("put")) or al_eq(hd, sym("map-put"))) and
                al_num_eq(len_2, 3) and
                (not (fk is None))):
                rv = xal_t18_sub(nth(2, args), vt, tsigs, tenv, fk, in_c)
                if ((rv is None) or (not al_truthy(xal_t18_exact_kind_ok_p(head(rv), fk)))):
                    return None
                else:
                    bv = xal_t18_box(head(rv), tail(rv))
                    if (bv is None):
                        return None
                    else:
                        return cons(head(r0), ("(aMapPut " + tail(r0) + " " + lk + " " + bv + ")"))
            elif ((al_eq(hd, sym("del")) or al_eq(hd, sym("map-del"))) and
                al_num_eq(len_2, 2) and
                (not al_truthy(req))):
                return cons(head(r0), ("(aMapDel " + tail(r0) + " " + lk + ")"))
            else:
                return None

# Translates operations on a refined list `(rlist ek ...)` receiver.
# local
def xal_t18_rlist_op(hd, args, len_2, r0, vt, tsigs, tenv, prop_ctx, in_c: bool):
    ek = head(tail(head(r0)))
    if (al_eq(hd, sym("null")) and al_num_eq(len_2, 1)):
        em = ("(" + tail(r0) + " = AVal.nil)")
        return cons(sym("bool"), (em if al_truthy(prop_ctx) else ("(decide " + em + ")")))
    elif ((al_eq(hd, sym("len")) or al_eq(hd, sym("length"))) and al_num_eq(len_2, 1)):
        return cons(sym("int"), ("(aLenAcc " + tail(r0) + " 0)"))
    elif (al_eq(hd, sym("car")) and al_num_eq(len_2, 1)):
        if (symbolp(head(args)) and al_truthy(xal_t18_vt_nonnull_p(vt, head(args)))):
            return xal_t18_unbox(ek, ("(aCar " + tail(r0) + ")"))
        else:
            return None
    elif (al_eq(hd, sym("cdr")) and al_num_eq(len_2, 1)):
        return cons(head(r0), ("(aCdr " + tail(r0) + ")"))
    elif (al_eq(hd, sym("reverse")) and al_num_eq(len_2, 1)):
        return cons(head(r0), ("(aReverse " + tail(r0) + ")"))
    elif (al_eq(hd, sym("list-head-or")) and al_num_eq(len_2, 2)):
        rd = xal_t18_sub(nth(1, args), vt, tsigs, tenv, ek, in_c)
        if ((rd is None) or (not al_truthy(xal_t18_exact_kind_ok_p(head(rd), ek)))):
            return None
        else:
            bd = xal_t18_box(head(rd), tail(rd))
            if (bd is None):
                return None
            else:
                return xal_t18_unbox(ek, ("(aListHeadOr " + tail(r0) + " " + bd + ")"))
    elif (al_eq(hd, sym("append")) and al_num_eq(len_2, 2)):
        r1 = xal_t18_sub(nth(1, args), vt, tsigs, tenv, head(r0), in_c)
        if ((r1 is None) or (not al_truthy(xal_t18_kind_flow_ok_p(head(r1), head(r0))))):
            return None
        else:
            return cons(head(r0), ("(aAppend " + tail(r0) + " " + tail(r1) + ")"))
    else:
        return None

# Translates operations on a refined vector `(rvec ek ... lp)` receiver.
# local
def xal_t18_rvec_op(hd, args, len_2, r0, vt, tsigs, tenv, in_c: bool):
    ek = head(tail(head(r0)))
    lp = nth(5, head(r0))
    if ((al_eq(hd, sym("len")) or al_eq(hd, sym("vec-len"))) and al_num_eq(len_2, 1)):
        return cons(sym("int"), ("(aUnboxInt (aVecLen " + tail(r0) + "))"))
    elif ((al_eq(hd, sym("vec-ref")) or al_eq(hd, sym("at"))) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))):
            return None
        else:
            ri = xal_t18_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c)
            if ((ri is None) or (not al_truthy(xaln_tag_p(ri, sym("int"))))):
                return None
            else:
                return xal_t18_unbox(ek, ("(aVecRef " + tail(r0) + " (AVal.int " + tail(ri) + "))"))
    elif (al_eq(hd, sym("vec-get-or")) and al_num_eq(len_2, 3)):
        ri = xal_t18_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c)
        rd = xal_t18_sub(nth(2, args), vt, tsigs, tenv, ek, in_c)
        if ((ri is None) or
            (not al_truthy(xaln_tag_p(ri, sym("int")))) or
            (rd is None) or
            (not al_truthy(xal_t18_exact_kind_ok_p(head(rd), ek)))):
            return None
        else:
            bd = xal_t18_box(head(rd), tail(rd))
            if (bd is None):
                return None
            else:
                return xal_t18_unbox(ek, ("(aVecGetOr " + tail(r0) + " (AVal.int " + tail(ri) + ") " + bd + ")"))
    elif ((al_eq(hd, sym("vec-set")) or al_eq(hd, sym("put"))) and al_num_eq(len_2, 3)):
        if (not al_truthy(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))):
            return None
        else:
            ri = xal_t18_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c)
            rv = xal_t18_sub(nth(2, args), vt, tsigs, tenv, ek, in_c)
            if ((ri is None) or
                (not al_truthy(xaln_tag_p(ri, sym("int")))) or
                (rv is None) or
                (not al_truthy(xal_t18_exact_kind_ok_p(head(rv), ek)))):
                return None
            else:
                bv = xal_t18_box(head(rv), tail(rv))
                if (bv is None):
                    return None
                else:
                    return cons(
                        head(r0),
                        ("(aVecSetChecked " + lp + " " + tail(r0) + " (AVal.int " + tail(ri) + ") " + bv + ")")
                    )
    else:
        return None

# Translates operations on a refined map `(rmap kk ek ... lp)` receiver.
# local
def xal_t18_rmap_op(hd, args, len_2, r0, vt, tsigs, tenv, prop_ctx, in_c: bool):
    kk = nth(1, head(r0))
    ek = nth(2, head(r0))
    lp = nth(6, head(r0))
    if ((al_eq(hd, sym("len")) or al_eq(hd, sym("map-len"))) and al_num_eq(len_2, 1)):
        return cons(sym("int"), ("(Int.ofNat (aMapLenN " + tail(r0) + "))"))
    elif (len_2 < 2):
        return None
    else:
        rk = xal_t18_sub(nth(1, args), vt, tsigs, tenv, kk, in_c)
        if ((rk is None) or (not al_truthy(xal_t18_exact_kind_ok_p(head(rk), kk)))):
            return None
        else:
            bk = xal_t18_box(head(rk), tail(rk))
            if (bk is None):
                return None
            elif ((al_eq(hd, sym("has")) or al_eq(hd, sym("map-has"))) and
                al_num_eq(len_2, 2) and
                (al_eq(kk, sym("str")) or al_eq(kk, sym("sym")))):
                em = ("(aMapHasB " + tail(r0) + " " + bk + ")")
                return cons(sym("bool"), ((em + " = true") if al_truthy(prop_ctx) else em))
            elif ((al_eq(hd, sym("get")) or al_eq(hd, sym("map-get"))) and
                al_num_eq(len_2, 2) and
                (al_eq(kk, sym("str")) or al_eq(kk, sym("sym")))):
                if (symbolp(nth(0, args)) and al_truthy(xal_t18_vt_has_p(vt, nth(0, args), nth(1, args)))):
                    return xal_t18_unbox(ek, ("(aMapGet " + tail(r0) + " " + bk + ")"))
                else:
                    return None
            elif ((al_eq(hd, sym("get-or")) or al_eq(hd, sym("map-get-or"))) and
                al_num_eq(len_2, 3) and
                (al_eq(kk, sym("str")) or al_eq(kk, sym("sym")))):
                rd = xal_t18_sub(nth(2, args), vt, tsigs, tenv, ek, in_c)
                if ((rd is None) or (not al_truthy(xal_t18_exact_kind_ok_p(head(rd), ek)))):
                    return None
                else:
                    bd = xal_t18_box(head(rd), tail(rd))
                    if (bd is None):
                        return None
                    else:
                        return xal_t18_unbox(ek, ("(aMapGetOr " + tail(r0) + " " + bk + " " + bd + ")"))
            elif ((al_eq(hd, sym("put")) or al_eq(hd, sym("map-put"))) and al_num_eq(len_2, 3)):
                rv = xal_t18_sub(nth(2, args), vt, tsigs, tenv, ek, in_c)
                if ((rv is None) or (not al_truthy(xal_t18_exact_kind_ok_p(head(rv), ek)))):
                    return None
                else:
                    bv = xal_t18_box(head(rv), tail(rv))
                    if (bv is None):
                        return None
                    else:
                        return cons(head(r0), ("(aMapPutChecked " + lp + " " + tail(r0) + " " + bk + " " + bv + ")"))
            elif ((al_eq(hd, sym("del")) or al_eq(hd, sym("map-del"))) and al_num_eq(len_2, 2)):
                return cons(head(r0), ("(aMapDel " + tail(r0) + " " + bk + ")"))
            else:
                return None

# Dispatches Wave-T18 container and record operations in typed expressions (`in-c` nil) and contract terms (`in-c` t).
def xal_t18_expr_dispatch(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, in_c: bool):
    if (al_eq(hd, sym("list")) and pairp(expected_k) and al_eq(head(expected_k), sym("rlist"))):
        rs = xal_t18_box_list(args, head(tail(expected_k)), vt, tsigs, tenv, in_c, None)
        if (head(rs) is None):
            return None
        else:
            return cons(expected_k, ("(aList [" + xal_join(tail(rs), ", ") + "])"))
    elif (al_eq(hd, sym("cons")) and al_num_eq(len_2, 2)):
        r1 = xal_t18_sub(nth(1, args), vt, tsigs, tenv, expected_k, in_c)
        if ((r1 is None) or (not (pairp(head(r1)) and al_eq(head(head(r1)), sym("rlist"))))):
            return None
        else:
            ek = head(tail(head(r1)))
            r0 = xal_t18_sub(nth(0, args), vt, tsigs, tenv, ek, in_c)
            if ((r0 is None) or (not al_truthy(xal_t18_exact_kind_ok_p(head(r0), ek)))):
                return None
            else:
                b0 = xal_t18_box(head(r0), tail(r0))
                if (b0 is None):
                    return None
                else:
                    return cons(head(r1), ("(aCons " + b0 + " " + tail(r1) + ")"))
    elif (al_eq(hd, sym("nth")) and al_num_eq(len_2, 2)):
        r1 = xal_t18_sub(nth(1, args), vt, tsigs, tenv, None, in_c)
        if ((r1 is None) or
            (not (pairp(head(r1)) and al_eq(head(head(r1)), sym("rlist")))) or
            (not al_truthy(xal_vec_idx_safe_p(nth(1, args), nth(0, args), vt)))):
            return None
        else:
            ri = xal_t18_sub(nth(0, args), vt, tsigs, tenv, sym("int"), in_c)
            if ((ri is None) or (not al_truthy(xaln_tag_p(ri, sym("int"))))):
                return None
            else:
                return xal_t18_unbox(head(tail(head(r1))), ("(aNth (AVal.int " + tail(ri) + ") " + tail(r1) + ")"))
    elif (al_eq(hd, sym("vec")) and pairp(expected_k) and al_eq(head(expected_k), sym("rvec"))):
        rs = xal_t18_box_list(args, head(tail(expected_k)), vt, tsigs, tenv, in_c, None)
        if (head(rs) is None):
            return None
        else:
            return cons(expected_k, ("(AVal.vec [" + xal_join(tail(rs), ", ") + "])"))
    elif (al_eq(hd, sym("make-map")) and
        al_num_eq(len_2, 0) and
        pairp(expected_k) and
        al_eq(head(expected_k), sym("rmap"))):
        return cons(expected_k, "aMapEmpty")
    elif (al_eq(hd, sym("map")) and pairp(expected_k) and al_eq(head(expected_k), sym("rmap"))):
        s = xal_t18_rmap_lit(args, nth(1, expected_k), nth(2, expected_k), nth(6, expected_k), vt, tsigs, tenv, in_c, "aMapEmpty")
        if (s is None):
            return None
        else:
            return cons(expected_k, s)
    elif (al_eq(hd, sym("map")) and pairp(expected_k) and al_eq(head(expected_k), sym("rec"))):
        rmap = xal_tenv_rmap(tenv)
        ri = (None if (rmap is None) else al_map_get_or(rmap, head(tail(expected_k)), None))
        if (ri is None):
            return None
        else:
            s = xal_t18_rec_lit(args, ri, vt, tsigs, tenv, in_c, "aMapEmpty")
            if (s is None):
                return None
            else:
                return cons(expected_k, s)
    elif ((len_2 >= 1) and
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
        ))):
        r0 = xal_t18_sub(nth(0, args), vt, tsigs, tenv, None, in_c)
        if ((r0 is None) or (not pairp(head(r0)))):
            return None
        elif al_eq(head(head(r0)), sym("rec")):
            return xal_t18_rec_op(hd, args, len_2, r0, vt, tsigs, tenv, prop_ctx, in_c)
        elif al_eq(head(head(r0)), sym("rlist")):
            return xal_t18_rlist_op(hd, args, len_2, r0, vt, tsigs, tenv, prop_ctx, in_c)
        elif al_eq(head(head(r0)), sym("rvec")):
            return xal_t18_rvec_op(hd, args, len_2, r0, vt, tsigs, tenv, in_c)
        elif al_eq(head(head(r0)), sym("rmap")):
            return xal_t18_rmap_op(hd, args, len_2, r0, vt, tsigs, tenv, prop_ctx, in_c)
        else:
            return None
    else:
        return None

