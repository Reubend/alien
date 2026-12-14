% [Alien pure view (erlang) | 72 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_emit_prelude_t18/0, xal_emit_prelude_t18_exports/0, xal_t18_grind_base/0, xal_t18_rec_pred_names/1, xal_t18_grind_args/1, xal_t18_req_tac/1, xal_t18_rinfo_refined_p/1, xal_t18_pred_bool/4, xal_t18_base_wrap/1, xal_t18_elem_pred_lean/3, xal_t18_rec_field_ref_lean/3, xal_t18_ctr_type_p/1, xal_t18_contract_head_p/1, xal_t18_has_ref_anywhere_p/4, xal_t18_compound_ctr_head_p/1, xal_t18_rw_container/4, xal_t18_check_field_ctr/3, xal_t18_ctr_kind/1, xal_t18_aval_kind_p/1, xal_t18_kind_flow_ok_p/2, xal_t18_ctr_aval_pred/1, xal_t18_all_prop/4, xal_t18_rec_prop/4, xal_t18_vt_mark_nonnull/2, xal_t18_vt_nonnull_p/2, xal_t18_vt_mark_has/3, xal_t18_vt_has_p/3, xal_t18_vt_clear/2, xal_t18_rec_param_facts/4, xal_t18_emit_inv_theorem/14, xal_t18_rec_typed_binders/4, xal_t18_rec_spec_binders/3, xal_t18_rec_arg_names/3, xal_t18_ret_inv_prop/3, xal_t18_needs_fix61_p/3, xal_t18_pure_add_typed_params/3, xal_t18_has_refined_types_p/2, xal_t18_box/2, xal_t18_unbox/2, xal_t18_expr_dispatch/9]).

%% Emits core unboxing helpers, typed AVal element predicates, and checked write wrappers.
% local
% -spec xal_emit_prelude_t18_core() -> string().
xal_emit_prelude_t18_core() ->
    bytes_concat(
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
    ).

%% Emits list quantifier lemmas proved by structural recursion over AVal pair chains.
% local
% -spec xal_emit_prelude_t18_list() -> string().
xal_emit_prelude_t18_list() ->
    bytes_concat(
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
    ).

%% Emits vector quantifier lemmas and monotonicity over AVal.vec element lists.
% local
% -spec xal_emit_prelude_t18_vec() -> string().
xal_emit_prelude_t18_vec() ->
    bytes_concat(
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
    ).

%% Emits map/record association-list structural lemmas for remove, nodup, and length.
% local
% -spec xal_emit_prelude_t18_map_list() -> string().
xal_emit_prelude_t18_map_list() ->
    bytes_concat(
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
    ).

%% Emits map/record `AVal.sym`-keyed put and del preservation lemmas.
% local
% -spec xal_emit_prelude_t18_map_sym() -> string().
xal_emit_prelude_t18_map_sym() ->
    bytes_concat(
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
    ).

%% Emits map-value pair list and get-or lemmas.
% local
% -spec xal_emit_prelude_t18_mapvals_get() -> string().
xal_emit_prelude_t18_mapvals_get() ->
    bytes_concat(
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
    ).

%% Emits map-value quantifier operations, checked write wrappers, and monotonicity lemmas.
% local
% -spec xal_emit_prelude_t18_mapvals_ops() -> string().
xal_emit_prelude_t18_mapvals_ops() ->
    bytes_concat(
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
    ).

%% Concatenates all Wave-T18 prelude definitions and proved lemmas for the final prelude stage.
% -spec xal_emit_prelude_t18() -> string().
xal_emit_prelude_t18() ->
    bytes_concat(
        [
            xal_emit_prelude_t18_core(),
            xal_emit_prelude_t18_list(),
            xal_emit_prelude_t18_vec(),
            xal_emit_prelude_t18_map_list(),
            xal_emit_prelude_t18_map_sym(),
            xal_emit_prelude_t18_mapvals_get(),
            xal_emit_prelude_t18_mapvals_ops()
        ]
    ).

%% Export list of all Wave-T18 prelude declarations re-exported into each self-test namespace.
% -spec xal_emit_prelude_t18_exports() -> string().
xal_emit_prelude_t18_exports() ->
    bytes_concat(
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
    ).

%% Comma-separated lemma list handed to `grind` for container and record obligation discharge.
% -spec xal_t18_grind_base() -> string().
xal_t18_grind_base() ->
    ("aAllList_car, aAllList_cdr, aAllList_cons, aAllList_headOr, aAllList_nth, aAllList_append, aAllList_reverse, " ++ "aAllVec_ref, aAllVec_getOr, aAllVec_set, aVecLen_set_vec, aVecSetChecked_eq, aMapPutChecked_eq, " ++ "aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, " ++ "aAllMapVals_put_str, aAllMapVals_put_sym, aAllMapVals_put_isSym, aAllMapVals_del_str, aAllMapVals_del_sym, aAllMapVals_del_isSym, " ++ "aIsMap_put_sym, aIsMap_del_sym, aMapNoDup_put_sym, aMapNoDup_del_sym, " ++ "aMapHasB_put_sym_same, aMapHasB_put_sym_ne, aMapGet_put_sym_same, aMapGet_put_sym_ne, " ++ "aMapHasB_del_sym_same, aMapHasB_del_sym_ne, aMapGet_del_sym_ne, aMapLenN_put_sym, aMapLenN_del_sym, " ++ "aMapGetOr_sym_of_has, aMapGetOr_sym_of_not_has, " ++ "aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, " ++ "aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, " ++ "aSymPred, aSymPred_val, aSymPred_noErr, aIn61, aIsInt, aIsStr, aIsSym, aIsMap, aIsErr, " ++ "aUnboxInt, aUnboxStr, aUnboxBool, aLenAcc").

%% Collects `aIsRec_<h>` and `aIsRecRef_<h>` names for every shape in `rmap`, for `grind` hints.
% -spec xal_t18_rec_pred_names(any()) -> list(string()).
xal_t18_rec_pred_names(Rmap) ->
    case (Rmap =:= nil orelse Rmap =:= []) of
        true -> nil;
        false -> xal_t18_rec_pred_names_loop(maps:keys(Rmap), Rmap, nil)
    end.

%% Loop of xal-t18-rec-pred-names over registered shape names.
% local
% -spec xal_t18_rec_pred_names_loop(any(), any(), any()) -> list(string()).
xal_t18_rec_pred_names_loop(Ks, Rmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sn = al_car(Ks),
            H = al_sub(Sn, al_len(xal_t15_rec_pfx()), al_len(Sn)),
            Ri = maps:get(Sn, Rmap, nil),
            Acc1 = al_cons(("aIsRec_" ++ H), Acc),
            Acc2 = case al_truthy(xal_t18_rinfo_refined_p(Ri)) of
                true -> al_cons(("aIsRecRef_" ++ H), Acc1);
                false -> Acc1
            end,
            xal_t18_rec_pred_names_loop(al_cdr(Ks), Rmap, Acc2)
    end.

%% Builds the full `grind [...]` argument list combining base T18 lemmas and active record predicates.
% -spec xal_t18_grind_args(any()) -> string().
xal_t18_grind_args(Tenv) ->
    Rns = xal_t18_rec_pred_names(xal_tenv_rmap(Tenv)),
    case (Rns =:= nil orelse Rns =:= []) of
        true -> xal_t18_grind_base();
        false -> (xal_join(Rns, ", ") ++ ", " ++ xal_t18_grind_base())
    end.

%% Builds the auto-discharge tactic string for `_h_reqN` and `_h_recN` binders.
% -spec xal_t18_req_tac(any()) -> string().
xal_t18_req_tac(Tenv) ->
    ("by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | " ++ "(grind [" ++ xal_t18_grind_args(Tenv) ++ "]) | " ++ "(simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega)").

%% True when a record shape info `#(sname closed fields)` carries at least one field refinement predicate.
% -spec xal_t18_rinfo_refined_p(any()) -> boolean().
xal_t18_rinfo_refined_p(Ri) ->
    case (Ri =:= nil orelse Ri =:= []) of
        true -> nil;
        false -> xal_t18_fields_refined_p(al_at(Ri, 2))
    end.

%% Loop of xal-t18-rinfo-refined-p over canonical field vectors.
% local
% -spec xal_t18_fields_refined_p(any()) -> boolean().
xal_t18_fields_refined_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (not al_null(al_at(al_car(Fs), 5))) of
            true -> true;
            false -> xal_t18_fields_refined_p(al_cdr(Fs))
        end
    end.

%% Translates an integer arithmetic expression over `binder` (an `Int` variable) into Lean `Int` syntax, or nil.
% local
% -spec xal_t18_int_term(any(), any(), string(), atom()) -> string() | nil.
xal_t18_int_term(E, Binder, Bvar, Bkind) ->
    case (is_number(E) andalso (not is_float(E))) of
        true -> xal_lean_int(E);
        false -> case ((E =:= Binder) andalso (Bkind =:= int)) of
            true -> Bvar;
            false -> case (not ((is_list(E) andalso E =/= []) andalso
                al_truthy(xal_proper_list_p(E)) andalso
                is_atom(al_car(E)))) of
                true -> nil;
                false -> Hd = al_car(E),
                Args = al_cdr(E),
                N = xal_proper_list_len(al_cdr(E)),
                case (((Hd =:= 'string-length') orelse (Hd =:= len)) andalso
                    (N =:= 1) andalso
                    (al_car(Args) =:= Binder) andalso
                    (Bkind =:= str)) of
                    true -> ("(Int.ofNat (" ++ Bvar ++ ").length)");
                    false -> case ((Hd =:= '-') andalso (N =:= 1)) of
                        true -> A = xal_t18_int_term(al_car(Args), Binder, Bvar, Bkind),
                        case (A =:= nil orelse A =:= []) of
                            true -> nil;
                            false -> ("(0 - " ++ A ++ ")")
                        end;
                        false -> case (al_truthy(member(Hd, ['+', '-', '*'])) andalso (N =:= 2)) of
                            true -> A_1 = xal_t18_int_term(al_nth(0, Args), Binder, Bvar, Bkind),
                            B = xal_t18_int_term(al_nth(1, Args), Binder, Bvar, Bkind),
                            case ((A_1 =:= nil orelse A_1 =:= []) orelse (B =:= nil orelse B =:= [])) of
                                true -> nil;
                                false -> ("(" ++ A_1 ++ " " ++ al_str(Hd) ++ " " ++ B ++ ")")
                            end;
                            false -> case (al_truthy(member(Hd, ['/', mod])) andalso
                                (N =:= 2) andalso
                                is_number(al_nth(1, Args)) andalso
                                (not is_float(al_nth(1, Args))) andalso
                                (not (al_nth(1, Args) == 0))) of
                                true -> A_2 = xal_t18_int_term(al_nth(0, Args), Binder, Bvar, Bkind),
                                case (A_2 =:= nil orelse A_2 =:= []) of
                                    true -> nil;
                                    false ->
                                        ("(" ++ case (Hd =:= '/') of
    true -> "Int.fdiv";
    false -> "Int.fmod"
end ++ " " ++ A_2 ++ " " ++ xal_lean_int(al_nth(1, Args)) ++ ")")
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Translates a boolean refinement predicate over `binder` of kind `'int`, `'str`, or `'sym` into a Lean `Bool` expr.
% -spec xal_t18_pred_bool(any(), any(), string(), atom()) -> string() | nil.
xal_t18_pred_bool(P, Binder, Bvar, Bkind) ->
    case (P =:= true) of
        true -> "true";
        false -> case (P =:= nil orelse P =:= []) of
            true -> "false";
            false -> case (not ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                is_atom(al_car(P)))) of
                true -> nil;
                false -> Hd = al_car(P),
                Args = al_cdr(P),
                N = xal_proper_list_len(al_cdr(P)),
                case (((Hd =:= 'and') orelse (Hd =:= 'or')) andalso (N >= 1)) of
                    true -> xal_t18_pred_bool_join(
                        Args,
                        Binder,
                        Bvar,
                        Bkind,
                        case (Hd =:= 'and') of
                            true -> " && ";
                            false -> " || "
                        end,
                        nil
                    );
                    false -> case ((Hd =:= 'not') andalso (N =:= 1)) of
                        true -> R = xal_t18_pred_bool(al_car(Args), Binder, Bvar, Bkind),
                        case (R =:= nil orelse R =:= []) of
                            true -> nil;
                            false -> ("(!" ++ R ++ ")")
                        end;
                        false -> case (al_truthy(member(Hd, ['<', '<=', '>', '>=', '='])) andalso (N =:= 2)) of
                            true -> A = xal_t18_int_term(al_nth(0, Args), Binder, Bvar, Bkind),
                            B = xal_t18_int_term(al_nth(1, Args), Binder, Bvar, Bkind),
                            Op = case Hd of
                                '<' -> "<";
                                '<=' -> "≤";
                                '>' -> ">";
                                '>=' -> "≥";
                                _ -> "="
                            end,
                            case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
                                true -> nil;
                                false -> ("(decide (" ++ A ++ " " ++ Op ++ " " ++ B ++ "))")
                            end;
                            false -> case (((Hd =:= eq) orelse (Hd =:= equal)) andalso (N =:= 2) andalso (Bkind =:= sym)) of
                                true -> A_1 = al_nth(0, Args),
                                B_1 = al_nth(1, Args),
                                Sn = case ((A_1 =:= Binder) andalso (not al_null(xal_t12_symlit_name(B_1)))) of
                                    true -> xal_t12_symlit_name(B_1);
                                    false -> case ((B_1 =:= Binder) andalso (not al_null(xal_t12_symlit_name(A_1)))) of
                                        true -> xal_t12_symlit_name(A_1);
                                        false -> nil
                                    end
                                end,
                                case (Sn =:= nil orelse Sn =:= []) of
                                    true -> nil;
                                    false -> ("(decide (" ++ Bvar ++ " = AVal.sym " ++ xal_lean_str(Sn) ++ "))")
                                end;
                                false -> case ((Hd =:= equal) andalso (N =:= 2) andalso (Bkind =:= str)) of
                                    true -> A_2 = al_nth(0, Args),
                                    B_2 = al_nth(1, Args),
                                    Sv = case ((A_2 =:= Binder) andalso is_list(B_2)) of
                                        true -> B_2;
                                        false -> case ((B_2 =:= Binder) andalso is_list(A_2)) of
                                            true -> A_2;
                                            false -> nil
                                        end
                                    end,
                                    case (Sv =:= nil orelse Sv =:= []) of
                                        true -> nil;
                                        false -> ("(decide (" ++ Bvar ++ " = " ++ xal_lean_bytes(Sv) ++ "))")
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Joins a non-empty list of boolean predicate expressions with `&&` or `||`.
% local
% -spec xal_t18_pred_bool_join(any(), any(), string(), atom(), string(), any()) -> string() | nil.
xal_t18_pred_bool_join(Ps, Binder, Bvar, Bkind, Op, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            Xs = lists:reverse(Acc),
            case al_null(al_cdr(Xs)) of
                true -> al_car(Xs);
                false -> ("(" ++ xal_join(Xs, Op) ++ ")")
            end;
        false ->
            R = xal_t18_pred_bool(al_car(Ps), Binder, Bvar, Bkind),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xal_t18_pred_bool_join(al_cdr(Ps), Binder, Bvar, Bkind, Op, al_cons(R, Acc))
            end
    end.

%% Maps a refined alias base type symbol to its `(pred-wrapper . bkind)` pair, or nil if unmodelled.
xal_t18_base_wrap(Base) ->
    case (not (is_atom(Base) andalso (not (Base =:= nil orelse Base =:= [])))) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(Base)),
            case ((S =:= "i64") orelse (S =:= "fixnum")) of
                true -> al_cons("aFix61Pred", int);
                false -> case ((S =:= "int") orelse (S =:= "integer")) of
                    true -> al_cons("aIntPred", int);
                    false -> case ((S =:= "str") orelse (S =:= "string")) of
                        true -> al_cons("aStrPred", str);
                        false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                            true -> al_cons("aSymPred", sym);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Builds the Lean `AVal -> Bool` predicate term for `(base binder preds)` (nil if outside the modelled subset).
% -spec xal_t18_elem_pred_lean(any(), any(), any()) -> string() | nil.
xal_t18_elem_pred_lean(Base, Binder, Preds) ->
    Bw = xal_t18_base_wrap(Base),
    case ((Bw =:= nil orelse Bw =:= []) orelse (Preds =:= nil orelse Preds =:= [])) of
        true -> nil;
        false ->
            Bvar = xal_lean_var(Binder),
            Body = xal_t18_pred_bool_join(Preds, Binder, Bvar, al_cdr(Bw), " && ", nil),
            case (Body =:= nil orelse Body =:= []) of
                true -> nil;
                false -> ("(" ++ al_car(Bw) ++ " (fun " ++ Bvar ++ " => " ++ Body ++ "))")
            end
    end.

%% Translates a T15 record field's refinement list over `__xal_fld` into a Lean `Bool` expression on `rd`, or `'bad`.
% -spec xal_t18_rec_field_ref_lean(any(), any(), string()) -> any().
xal_t18_rec_field_ref_lean(Base, Preds, Rd) ->
    Lp = xal_t18_elem_pred_lean(Base, '__xal_fld', Preds),
    case (Lp =:= nil orelse Lp =:= []) of
        true -> bad;
        false -> ("(" ++ Lp ++ " " ++ Rd ++ ")")
    end.

%% Recognizes the internal refined-container type marker `(__xal_t18_ctr ...)`.
% -spec xal_t18_ctr_type_p(any()) -> boolean().
xal_t18_ctr_type_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= '__xal_t18_ctr')).

%% Recognizes an internal Wave-T18 contract form `(__xal_t18_all ...)` or `(__xal_t18_rec ...)`.
% -spec xal_t18_contract_head_p(any()) -> boolean().
xal_t18_contract_head_p(Hd) ->
    ((Hd =:= '__xal_t18_all') orelse (Hd =:= '__xal_t18_rec')).

%% True when `ty` mentions any refined alias or inline refinement anywhere inside it.
% -spec xal_t18_has_ref_anywhere_p(any(), any(), any(), integer()) -> boolean().
xal_t18_has_ref_anywhere_p(Ty, Amap, Tmap, Depth) ->
    case (Depth =< 0) of
        true -> true;
        false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
            true -> (maps:is_key(Ty, Amap) andalso (al_car(maps:get(Ty, Amap, nil)) =:= refine));
            false -> case (not ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xal_proper_list_p(Ty)))) of
                true -> nil;
                false -> case (al_car(Ty) =:= quote) of
                    true -> nil;
                    false -> case al_truthy(xal_t12_refine_form_p(Ty, Tmap)) of
                        true -> true;
                        false -> xal_t18_has_ref_list_p(al_cdr(Ty), Amap, Tmap, al_wrap((Depth - 1)))
                    end
                end
            end
        end
    end.

%% Loop of xal-t18-has-ref-anywhere-p across a list of type arguments.
% local
% -spec xal_t18_has_ref_list_p(any(), any(), any(), integer()) -> boolean().
xal_t18_has_ref_list_p(Xs, Amap, Tmap, Depth) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_t18_has_ref_anywhere_p(al_car(Xs), Amap, Tmap, Depth)) of
            true -> true;
            false -> xal_t18_has_ref_list_p(al_cdr(Xs), Amap, Tmap, Depth)
        end
    end.

%% Maps an unrefined map key type symbol to its supported internal kind (`'str`, `'sym`, `'int`), or nil.
% local
xal_t18_map_key_kind(Kty) ->
    case (not (is_atom(Kty) andalso (not (Kty =:= nil orelse Kty =:= [])))) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(Kty)),
            case ((S =:= "str") orelse (S =:= "string")) of
                true -> str;
                false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                    true -> sym;
                    false -> case ((S =:= "i64") orelse (S =:= "fixnum") orelse (S =:= "int") orelse (S =:= "integer")) of
                        true -> int;
                        false -> nil
                    end
                end
            end
    end.

%% True when `hs` is a built-in container or compound type head where an unmodelled nested refinement must fail closed.
% -spec xal_t18_compound_ctr_head_p(string()) -> boolean().
xal_t18_compound_ctr_head_p(Hs) ->
    (not al_null(member(Hs, ["list", "vec", "vector", "pvec", "map", "pair", "tuple", "or", "pid", "future"]))).

%% Resolves a refined-element container type `(list R)` / `(vec R)` / `(pvec R)` / `(map K R)` into
%% `(vec 'ok new-type fact)`, `(vec 'none)` when `ty` is not a refined container, or `(vec nil err-msg)`
%% when `ty` uses an unmodelled nested/key/inline refined container shape (fail closed).
% -spec xal_t18_rw_container(any(), any(), any(), any()) -> list(any()).
xal_t18_rw_container(Ty, Subject, Amap, Tmap) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xal_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)))) of
        true -> al_vec([none]);
        false ->
            Hs = xal_unbang_type_str(al_car(Ty)),
            Args = al_cdr(Ty),
            N = xal_proper_list_len(Args),
            case (((Hs =:= "list") orelse (Hs =:= "vec") orelse (Hs =:= "vector") orelse (Hs =:= "pvec")) andalso
                (N =:= 1)) of
                true -> Elem = al_car(Args),
                Ck = case (Hs =:= "list") of
                    true -> list;
                    false -> case (Hs =:= "pvec") of
                        true -> pvec;
                        false -> vec
                    end
                end,
                xal_t18_rw_ctr_elem(Ty, Ck, nil, Elem, Subject, Amap, Tmap);
                false -> case ((Hs =:= "map") andalso (N =:= 2)) of
                    true -> Kty = al_nth(0, Args),
                    Vty = al_nth(1, Args),
                    case al_truthy(xal_t18_has_ref_anywhere_p(Kty, Amap, Tmap, 16)) of
                        true -> al_vec([
                            nil,
                            ("Lean verify error: refined map key type in " ++ format_sexp(Ty) ++ " is not modelled; only map value refinements are supported")
                        ]);
                        false -> case (not al_truthy(xal_t18_has_ref_anywhere_p(Vty, Amap, Tmap, 16))) of
                            true -> al_vec([none]);
                            false -> case al_null(xal_t18_map_key_kind(Kty)) of
                                true -> al_vec([
                                    nil,
                                    ("Lean verify error: map key type " ++ format_sexp(Kty) ++ " in refined map " ++ format_sexp(Ty) ++ " is not modelled")
                                ]);
                                false -> xal_t18_rw_ctr_elem(Ty, map, Kty, Vty, Subject, Amap, Tmap)
                            end
                        end
                    end;
                    false -> case ((al_truthy(xal_t18_compound_ctr_head_p(Hs)) orelse (Hs =:= "?")) andalso
                        al_truthy(xal_t18_has_ref_anywhere_p(Ty, Amap, Tmap, 16))) of
                        true -> al_vec([
                            nil,
                            ("Lean verify error: refined alias nested inside " ++ format_sexp(Ty) ++ " is not modelled; only top-level (list R), (vec R), (pvec R), and (map K R) are supported")
                        ]);
                        false -> al_vec([none])
                    end
                end
            end
    end.

%% Validates and lowers the refined element type `elem` of container kind `ck` (`list`/`vec`/`pvec`/`map`).
% local
% -spec xal_t18_rw_ctr_elem(any(), any(), any(), any(), any(), any(), any()) -> list(any()).
xal_t18_rw_ctr_elem(Ty, Ck, Kty, Elem, Subject, Amap, Tmap) ->
    case (not al_truthy(xal_t18_has_ref_anywhere_p(Elem, Amap, Tmap, 16))) of
        true -> al_vec([none]);
        false -> case al_truthy(xal_t12_refine_form_p(Elem, Tmap)) of
            true -> al_vec([
                nil,
                ("Type error: inline refinement inside container " ++ format_sexp(Ty) ++ " is not allowed; declare a (type ...) alias")
            ]);
            false -> case (not (is_atom(Elem) andalso
                (not (Elem =:= nil orelse Elem =:= [])) andalso
                maps:is_key(Elem, Amap) andalso
                (al_car(maps:get(Elem, Amap, nil)) =:= refine))) of
                true -> al_vec([
                    nil,
                    ("Lean verify error: nested refined container " ++ format_sexp(Ty) ++ " is not modelled; only single-level refined containers are supported")
                ]);
                false -> Al = maps:get(Elem, Amap, nil),
                Res = xal_t12_resolve_refine(al_cdr(Al), Amap, Tmap, al_put(#{}, Elem, true), 32),
                case al_null(al_car(Res)) of
                    true -> al_vec([nil, al_cdr(Res)]);
                    false ->
                        Base = al_car(al_cdr(Res)),
                        Binder = al_car(al_cdr(al_cdr(Al))),
                        Preds = al_cdr(al_cdr(Res)),
                        Lp = xal_t18_elem_pred_lean(Base, Binder, Preds),
                        case al_null(xal_t18_base_wrap(Base)) of
                            true -> al_vec([
                                nil,
                                ("Lean verify error: refined container element base type " ++ al_str(Base) ++ " in " ++ format_sexp(Ty) ++ " is not modelled")
                            ]);
                            false -> case (Lp =:= nil orelse Lp =:= []) of
                                true -> al_vec([
                                    nil,
                                    ("Lean verify error: refinement predicate on " ++ al_str(Elem) ++ " inside container " ++ format_sexp(Ty) ++ " is outside the modelled subset")
                                ]);
                                false -> Nty = case (Ck =:= map) of
                                    true -> ['__xal_t18_ctr', map, Kty, Base, Binder, Preds];
                                    false -> ['__xal_t18_ctr', Ck, Base, Binder, Preds]
                                end,
                                Fact = ['__xal_t18_all', [quote, [Ck, Base, Binder, Preds]], Subject],
                                al_vec([ok, Nty, Fact])
                            end
                        end
                end
            end
        end
    end.

%% Rejects any refined container appearing in a struct or ADT field type (only function boundaries are modelled).
% -spec xal_t18_check_field_ctr(any(), any(), any()) -> string() | nil.
xal_t18_check_field_ctr(Ty, Amap, Tmap) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xal_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        al_truthy(xal_t18_compound_ctr_head_p(xal_unbang_type_str(al_car(Ty)))) andalso
        al_truthy(xal_t18_has_ref_anywhere_p(Ty, Amap, Tmap, 16))) of
        true -> ("Lean verify error: refined container " ++ format_sexp(Ty) ++ " is only modelled at function parameter and return boundaries");
        false -> nil
    end.

%% Resolves an internal `(__xal_t18_ctr ...)` marker into its internal typed kind descriptor.
xal_t18_ctr_kind(Ty) ->
    Ck = al_nth(1, Ty),
    IsMap = (Ck =:= map),
    Kty = case al_truthy(IsMap) of
        true -> al_nth(2, Ty);
        false -> nil
    end,
    Base = case al_truthy(IsMap) of
        true -> al_nth(3, Ty);
        false -> al_nth(2, Ty)
    end,
    Binder = case al_truthy(IsMap) of
        true -> al_nth(4, Ty);
        false -> al_nth(3, Ty)
    end,
    Preds = case al_truthy(IsMap) of
        true -> al_nth(5, Ty);
        false -> al_nth(4, Ty)
    end,
    Bw = xal_t18_base_wrap(Base),
    Lp = xal_t18_elem_pred_lean(Base, Binder, Preds),
    case ((Bw =:= nil orelse Bw =:= []) orelse (Lp =:= nil orelse Lp =:= [])) of
        true -> nil;
        false ->
            Ek = al_cdr(Bw),
            case (Ck =:= list) of
                true -> [rlist, Ek, Base, Binder, Preds, Lp];
                false -> case (Ck =:= vec) of
                    true -> [rvec, Ek, Base, Binder, Preds, Lp];
                    false -> case (Ck =:= pvec) of
                        true -> [rpvec, Ek, Base, Binder, Preds, Lp];
                        false -> case (Ck =:= map) of
                            true -> Kk = xal_t18_map_key_kind(Kty),
                            case (Kk =:= nil orelse Kk =:= []) of
                                true -> nil;
                                false -> [rmap, Kk, Ek, Base, Binder, Preds, Lp]
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% True when `k` is one of the Wave-T18 AVal-backed container or record kinds.
% -spec xal_t18_aval_kind_p(any()) -> boolean().
xal_t18_aval_kind_p(K) ->
    case (is_list(K) andalso K =/= []) of
        true ->
            member(al_car(K), [rlist, rvec, rpvec, rmap, rec]);
        false -> nil
    end.

%% Boundary compatibility for Wave-T18 kinds: same container tag and scalar element/key kind (Lean proves pred entailment).
% -spec xal_t18_kind_flow_ok_p(any(), any()) -> boolean().
xal_t18_kind_flow_ok_p(Actual, Expected) ->
    case (is_list(Actual) andalso Actual =/= []) of
        true ->
            case (is_list(Expected) andalso Expected =/= []) of
                true ->
                    case (al_car(Actual) =:= al_car(Expected)) of
                        true ->
                            case al_truthy(member(al_car(Actual), [rlist, rvec, rpvec])) of
                                true -> (al_car(al_cdr(Actual)) =:= al_car(al_cdr(Expected)));
                                false -> case (al_car(Actual) =:= rmap) of
                                    true -> ((al_nth(1, Actual) =:= al_nth(1, Expected)) andalso
                                        (al_nth(2, Actual) =:= al_nth(2, Expected)));
                                    false -> case (al_car(Actual) =:= rec) of
                                        true -> (al_car(al_cdr(Actual)) =:= al_car(al_cdr(Expected)));
                                        false -> nil
                                    end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Maps an internal `(__xal_t18_ctr ...)` type to its shallow AVal runtime guard predicate name.
% -spec xal_t18_ctr_aval_pred(any()) -> string().
xal_t18_ctr_aval_pred(Ty) ->
    Ck = al_nth(1, Ty),
    case (Ck =:= list) of
        true -> "aIsList";
        false -> case (Ck =:= pvec) of
            true -> "aIsPvec";
            false -> case (Ck =:= map) of
                true -> "aIsMap";
                false -> "aIsVec"
            end
        end
    end.

%% Translates `(__xal_t18_all '(ck base binder preds) subj)` into a Lean `Prop` (`aAll* P subj = true`).
% -spec xal_t18_all_prop(any(), any(), any(), any()) -> string() | nil.
xal_t18_all_prop(Args, Vt, Tsigs, Tenv) ->
    case (not ((xal_proper_list_len(Args) =:= 2) andalso
        al_pairp(al_nth(0, Args)) andalso
        (al_car(al_nth(0, Args)) =:= quote) andalso
        al_pairp(al_cdr(al_nth(0, Args))) andalso
        (xal_proper_list_len(al_car(al_cdr(al_nth(0, Args)))) =:= 4))) of
        true -> nil;
        false ->
            Meta = al_car(al_cdr(al_nth(0, Args))),
            Ck = al_nth(0, Meta),
            Base = al_nth(1, Meta),
            Binder = al_nth(2, Meta),
            Preds = al_nth(3, Meta),
            Subj = al_nth(1, Args),
            Lp = xal_t18_elem_pred_lean(Base, Binder, Preds),
            Rs = xal_contract_term(Subj, Vt, Tsigs, Tenv, nil),
            Qfn = case (Ck =:= list) of
                true -> "aAllList";
                false -> case (Ck =:= vec) of
                    true -> "aAllVec";
                    false -> case (Ck =:= pvec) of
                        true -> "aAllPvec";
                        false -> case (Ck =:= map) of
                            true -> "aAllMapVals";
                            false -> nil
                        end
                    end
                end
            end,
            case ((Lp =:= nil orelse Lp =:= []) orelse
                (Rs =:= nil orelse Rs =:= []) orelse
                (Qfn =:= nil orelse Qfn =:= [])) of
                true -> nil;
                false -> ("(" ++ Qfn ++ " " ++ Lp ++ " " ++ al_cdr(Rs) ++ " = true)")
            end
    end.

%% Translates `(__xal_t18_rec 'sname subj)` into a Lean `Prop` (`aIsRecRef_<h> subj = true` or `aIsRec_<h> subj = true`).
% -spec xal_t18_rec_prop(any(), any(), any(), any()) -> string() | nil.
xal_t18_rec_prop(Args, Vt, Tsigs, Tenv) ->
    case (not ((xal_proper_list_len(Args) =:= 2) andalso
        al_pairp(al_nth(0, Args)) andalso
        (al_car(al_nth(0, Args)) =:= quote) andalso
        al_pairp(al_cdr(al_nth(0, Args))) andalso
        is_atom(al_car(al_cdr(al_nth(0, Args)))))) of
        true -> nil;
        false ->
            SnSym = al_car(al_cdr(al_nth(0, Args))),
            Subj = al_nth(1, Args),
            Sn = string:lowercase(al_str(SnSym)),
            Rmap = xal_tenv_rmap(Tenv),
            Ri = case (Rmap =:= nil orelse Rmap =:= []) of
                true -> nil;
                false -> al_map_get_or(Rmap, Sn, nil)
            end,
            Rs = xal_contract_term(Subj, Vt, Tsigs, Tenv, nil),
            case ((Ri =:= nil orelse Ri =:= []) orelse
                (Rs =:= nil orelse Rs =:= []) orelse
                (not al_truthy(xal_t15_rec_sym_ok_p(Sn)))) of
                true -> nil;
                false ->
                    H = al_sub(Sn, al_len(xal_t15_rec_pfx()), al_len(Sn)),
                    Pfx = case al_truthy(xal_t18_rinfo_refined_p(Ri)) of
                        true -> "aIsRecRef_";
                        false -> "aIsRec_"
                    end,
                    ("(" ++ Pfx ++ H ++ " " ++ al_cdr(Rs) ++ " = true)")
            end
    end.

%% Marks `sym` as a known non-null refined list in `vt` (key 17).
xal_t18_vt_mark_nonnull(Vt, Sym) ->
    case is_atom(Sym) of
        true -> al_put(Vt, 17, al_put(al_map_get_or(Vt, 17, #{}), Sym, true));
        false -> Vt
    end.

%% True when `sym` is statically known non-null in `vt` (either key 17 or minimum length >= 1).
% -spec xal_t18_vt_nonnull_p(any(), any()) -> boolean().
xal_t18_vt_nonnull_p(Vt, Sym) ->
    case is_atom(Sym) of
        true ->
            case maps:is_key(Sym, al_map_get_or(Vt, 17, #{})) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        Ml = xal_vt_get_vlen_min(Vt, Sym),
                        ((not (Ml =:= nil orelse Ml =:= [])) andalso (Ml >= 1))
                    end
            end;
        false -> nil
    end.

%% Records that map/record `msym` is statically known to contain key `kexpr` in `vt` (key 18).
xal_t18_vt_mark_has(Vt, Msym, Kexpr) ->
    case is_atom(Msym) of
        true -> al_put(Vt, 18, al_cons(al_cons(Msym, Kexpr), al_map_get_or(Vt, 18, nil)));
        false -> Vt
    end.

%% True when `(has msym kexpr)` is recorded in `vt` (key 18).
% -spec xal_t18_vt_has_p(any(), any(), any()) -> boolean().
xal_t18_vt_has_p(Vt, Msym, Kexpr) ->
    case is_atom(Msym) of
        true ->
            xal_t18_has_list_p(al_map_get_or(Vt, 18, nil), Msym, Kexpr);
        false -> nil
    end.

%% Scans recorded `(map-sym . key-expr)` presence pairs.
% local
% -spec xal_t18_has_list_p(any(), any(), any()) -> boolean().
xal_t18_has_list_p(Xs, Msym, Kexpr) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= Msym) andalso (al_cdr(al_car(Xs)) =:= Kexpr)) of
            true -> true;
            false -> xal_t18_has_list_p(al_cdr(Xs), Msym, Kexpr)
        end
    end.

%% Clears Wave-T18 non-null and key-presence facts referencing `sym` when `sym` is rebound.
xal_t18_vt_clear(Vt, Sym) ->
    M17 = al_map_get_or(Vt, 17, #{}),
    L18 = al_map_get_or(Vt, 18, nil),
    Vt1 = case maps:is_key(Sym, M17) of
        true -> al_put(Vt, 17, maps:remove(Sym, M17));
        false -> Vt
    end,
    case (L18 =:= nil orelse L18 =:= []) of
        true -> Vt1;
        false -> al_put(Vt1, 18, xal_t18_drop_has(L18, Sym, nil))
    end.

%% Drops any key-presence pair whose map or key mentions `sym`.
% local
xal_t18_drop_has(Xs, Sym, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Xs),
            xal_t18_drop_has(
                al_cdr(Xs),
                Sym,
                case ((al_car(P) =:= Sym) orelse (al_cdr(P) =:= Sym)) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% True when any parameter type in `ptypes` is a refined `(map sym R)` container.
% local
% -spec xal_t18_has_sym_rmap_p(any()) -> boolean().
xal_t18_has_sym_rmap_p(Ptypes) ->
    case (not (is_list(Ptypes) andalso Ptypes =/= [])) of
        true -> nil;
        false -> case (al_truthy(xal_t18_ctr_type_p(al_car(Ptypes))) andalso
            (al_nth(1, al_car(Ptypes)) =:= map) andalso
            (xal_t18_map_key_kind(al_nth(2, al_car(Ptypes))) =:= sym)) of
            true -> true;
            false -> xal_t18_has_sym_rmap_p(al_cdr(Ptypes))
        end
    end.

%% Collects `(param . pred-name)` pairs for unrefined record parameters and `sym` keys of refined sym-maps.
xal_t18_rec_param_facts(Params, Ptypes, Rmap, Acc) ->
    xal_t18_rec_param_facts_in(Params, Ptypes, Rmap, xal_t18_has_sym_rmap_p(Ptypes), Acc).

%% Loop of xal-t18-rec-param-facts over parallel parameter name and type lists.
% local
% -spec xal_t18_rec_param_facts_in(any(), any(), any(), boolean(), any()) -> any().
xal_t18_rec_param_facts_in(Params, Ptypes, Rmap, NeedSym, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Ptypes =:= nil orelse Ptypes =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            Pt = al_car(Ptypes),
            Sn = case (is_atom(Pt) andalso (not (Pt =:= nil orelse Pt =:= []))) of
                true -> string:lowercase(al_str(Pt));
                false -> ""
            end,
            Ri = case ((not (Rmap =:= nil orelse Rmap =:= [])) andalso al_truthy(xal_t15_rec_sym_ok_p(Sn))) of
                true -> al_map_get_or(Rmap, Sn, nil);
                false -> nil
            end,
            IsSym = case al_truthy(NeedSym) of true -> ((Sn =:= "sym") orelse (Sn =:= "symbol")); false -> nil end,
            xal_t18_rec_param_facts_in(
                al_cdr(Params),
                al_cdr(Ptypes),
                Rmap,
                NeedSym,
                case ((not (Ri =:= nil orelse Ri =:= [])) andalso (not al_truthy(xal_t18_rinfo_refined_p(Ri)))) of
                    true -> al_cons(al_cons(P, ("aIsRec_" ++ al_sub(Sn, al_len(xal_t15_rec_pfx()), al_len(Sn)))), Acc);
                    false -> case al_truthy(IsSym) of
                        true -> al_cons(al_cons(P, "aIsSym"), Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Emits a `@[simp, grind =] private theorem __xal_inv_<lname>` recording the return invariant of a record/refined-container helper.
% -spec xal_t18_emit_inv_theorem(string(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> string().
xal_t18_emit_inv_theorem(Lname, Params, Pkinds, Ptypes, RetTy, RetK, Vfacts, Rfacts, Reqs, Vt0, Tsigs, Tenv, HasReqs, SingleInvSpec) ->
    InvPropFn = xal_t18_ret_inv_prop(RetK, "X", xal_tenv_rmap(Tenv)),
    case (InvPropFn =:= nil orelse InvPropFn =:= []) of
        true -> "";
        false ->
            Rparams = xal_contract_req_params(Reqs, 0, Vt0, Tsigs, Tenv, nil),
            case al_null(al_car(Rparams)) of
                true -> "";
                false ->
                    Tpstr = xal_fmt_typed_params_loop(Params, Pkinds, nil),
                    Vlstrs = xal_vlen_spec_binders(Vfacts, 0, nil),
                    Rcstrs = xal_t18_rec_spec_binders(Rfacts, 0, nil),
                    Fixstrs = case al_truthy(xal_t18_needs_fix61_p(Ptypes, RetTy, xal_tenv_rmap(Tenv))) of
                        true -> xal_fix61_spec_binders(Params, Ptypes, 0, nil);
                        false -> nil
                    end,
                    Rstrs = xal_append_fast(Vlstrs, xal_append_fast(Rcstrs, xal_append_fast(al_cdr(Rparams), Fixstrs))),
                    AllBinders = case (Rstrs =:= nil orelse Rstrs =:= []) of
                        true -> Tpstr;
                        false -> case (al_len(Tpstr) =:= 0) of
                            true -> xal_join(Rstrs, " ");
                            false -> (Tpstr ++ " " ++ xal_join(Rstrs, " "))
                        end
                    end,
                    Pnames = xal_fmt_param_names(Params, nil),
                    Vlnames = xal_vlen_arg_names(Vfacts, 0, nil),
                    Rcnames = xal_t18_rec_arg_names(Rfacts, 0, nil),
                    Reqnames = case al_truthy(HasReqs) of
                        true -> xal_rec_req_names(Reqs, 0, nil);
                        false -> nil
                    end,
                    Rnames = xal_join(xal_append_fast(Vlnames, xal_append_fast(Rcnames, Reqnames)), " "),
                    CallArgs = case ((al_len(Pnames) =:= 0) andalso (al_len(Rnames) =:= 0)) of
                        true -> "";
                        false -> case (al_len(Pnames) =:= 0) of
                            true -> Rnames;
                            false -> case (al_len(Rnames) =:= 0) of
                                true -> Pnames;
                                false -> (Pnames ++ " " ++ Rnames)
                            end
                        end
                    end,
                    CallRhs = case (al_len(CallArgs) =:= 0) of
                        true -> (Lname ++ "_typed");
                        false -> (Lname ++ "_typed " ++ CallArgs)
                    end,
                    SpecRhs = case (al_len(CallArgs) =:= 0) of
                        true -> (Lname ++ "_spec");
                        false -> (Lname ++ "_spec " ++ CallArgs)
                    end,
                    Prop = xal_t18_ret_inv_prop(RetK, CallRhs, xal_tenv_rmap(Tenv)),
                    SigBinders = case (al_len(AllBinders) =:= 0) of
                        true -> "";
                        false -> (" " ++ AllBinders)
                    end,
                    Gargs = xal_t18_grind_args(Tenv),
                    case ((Prop =:= nil orelse Prop =:= []) orelse (not (Fixstrs =:= nil orelse Fixstrs =:= []))) of
                        true -> "";
                        false -> case al_truthy(SingleInvSpec) of
                            true -> ("@[simp, grind =] private theorem __xal_inv_" ++ Lname ++ SigBinders ++ " :\n" ++ "    " ++ Prop ++ " :=\n" ++ "  " ++ SpecRhs ++ "\n\n");
                            false -> ("set_option linter.unusedSimpArgs false in\n" ++ "@[simp, grind =] private theorem __xal_inv_" ++ Lname ++ SigBinders ++ " :\n" ++ "    " ++ Prop ++ " := by\n" ++ "  (try unfold " ++ Lname ++ "_typed at *); first | rfl | decide | (simp_all; done) | (try grind [" ++ Gargs ++ "])\n\n")
                        end
                    end
            end
    end.

%% Emits auto-discharged `(_h_recN : aIsRec_<h> p = true := by ...)` binders on `_typed` definitions.
xal_t18_rec_typed_binders(Rfacts, Idx, Tenv, Acc) ->
    case (Rfacts =:= nil orelse Rfacts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Rf = al_car(Rfacts),
            Lv = xal_lean_var(al_car(Rf)),
            Pn = al_cdr(Rf),
            xal_t18_rec_typed_binders(
                al_cdr(Rfacts),
                al_wrap((Idx + 1)),
                Tenv,
                al_cons(("(_h_rec" ++ al_str(Idx) ++ " : " ++ Pn ++ " " ++ Lv ++ " = true := " ++ xal_t18_req_tac(Tenv) ++ ")"), Acc)
            )
    end.

%% Emits `(_h_recN : aIsRec_<h> p = true)` hypothesis binders on `_spec` and `__xal_inv_*` theorems.
xal_t18_rec_spec_binders(Rfacts, Idx, Acc) ->
    case (Rfacts =:= nil orelse Rfacts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Rf = al_car(Rfacts),
            Lv = xal_lean_var(al_car(Rf)),
            Pn = al_cdr(Rf),
            xal_t18_rec_spec_binders(
                al_cdr(Rfacts),
                al_wrap((Idx + 1)),
                al_cons(("(_h_rec" ++ al_str(Idx) ++ " : " ++ Pn ++ " " ++ Lv ++ " = true)"), Acc)
            )
    end.

%% Generates ordered `_h_rec0`, `_h_rec1`, ... hypothesis names forwarded to `_typed`.
xal_t18_rec_arg_names(Rfacts, Idx, Acc) ->
    case (Rfacts =:= nil orelse Rfacts =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_t18_rec_arg_names(al_cdr(Rfacts), al_wrap((Idx + 1)), al_cons(("_h_rec" ++ al_str(Idx)), Acc))
    end.

%% Returns the invariant `Prop` string for a record or refined-container return value `call-rhs`, or nil.
% -spec xal_t18_ret_inv_prop(any(), string(), any()) -> string() | nil.
xal_t18_ret_inv_prop(RetK, CallRhs, Rmap) ->
    case (not (is_list(RetK) andalso RetK =/= [])) of
        true -> nil;
        false -> case (al_car(RetK) =:= rec) of
            true -> Sn = al_car(al_cdr(RetK)),
            Ri = case (Rmap =:= nil orelse Rmap =:= []) of
                true -> nil;
                false -> al_map_get_or(Rmap, Sn, nil)
            end,
            case (Ri =:= nil orelse Ri =:= []) of
                true -> nil;
                false ->
                    (case al_truthy(xal_t18_rinfo_refined_p(Ri)) of
    true -> "aIsRecRef_";
    false -> "aIsRec_"
end ++ al_sub(Sn, al_len(xal_t15_rec_pfx()), al_len(Sn)) ++ " (" ++ CallRhs ++ ") = true")
            end;
            false -> case (al_car(RetK) =:= rlist) of
                true -> ("aAllList " ++ al_nth(5, RetK) ++ " (" ++ CallRhs ++ ") = true");
                false -> case (al_car(RetK) =:= rvec) of
                    true -> ("aAllVec " ++ al_nth(5, RetK) ++ " (" ++ CallRhs ++ ") = true");
                    false -> case (al_car(RetK) =:= rpvec) of
                        true -> ("aAllPvec " ++ al_nth(5, RetK) ++ " (" ++ CallRhs ++ ") = true");
                        false -> case (al_car(RetK) =:= rmap) of
                            true -> ("aAllMapVals " ++ al_nth(6, RetK) ++ " (" ++ CallRhs ++ ") = true");
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% True when any parameter or return type is a record or refined container needing fix61 bounds on `i64` params.
% -spec xal_t18_needs_fix61_p(any(), any(), any()) -> boolean().
xal_t18_needs_fix61_p(Ptypes, RetTy, Rmap) ->
    case xal_t18_ty_rec_or_ctr_p(RetTy, Rmap) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xal_t18_any_rec_or_ctr_p(Ptypes, Rmap)
    end.

%% True when one type is a record shape or refined-container marker.
% local
% -spec xal_t18_ty_rec_or_ctr_p(any(), any()) -> boolean().
xal_t18_ty_rec_or_ctr_p(Ty, Rmap) ->
    case xal_t18_ctr_type_p(Ty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case is_atom(Ty) of
                true ->
                    case (not (Ty =:= nil orelse Ty =:= [])) of
                        true ->
                            case al_truthy(xal_t15_rec_sym_ok_p(string:lowercase(al_str(Ty)))) of
                                true ->
                                    ((not (Rmap =:= nil orelse Rmap =:= [])) andalso
                                        maps:is_key(string:lowercase(al_str(Ty)), Rmap));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Loop of xal-t18-ty-rec-or-ctr-p across a list of types.
% local
% -spec xal_t18_any_rec_or_ctr_p(any(), any()) -> boolean().
xal_t18_any_rec_or_ctr_p(Tys, Rmap) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_t18_ty_rec_or_ctr_p(al_car(Tys), Rmap)) of
            true -> true;
            false -> xal_t18_any_rec_or_ctr_p(al_cdr(Tys), Rmap)
        end
    end.

%% Seeds purity lexical bindings with key-size 1 for runtime-guarded exact scalar parameters (`str`, `sym`, `i64`, `int`).
xal_t18_pure_add_typed_params(Params, Ptypes, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            P = al_car(Params),
            Pt = case (is_list(Ptypes) andalso Ptypes =/= []) of
                true -> al_car(Ptypes);
                false -> nil
            end,
            S = case (is_atom(Pt) andalso (not (Pt =:= nil orelse Pt =:= []))) of
                true -> string:lowercase(al_str(Pt));
                false -> ""
            end,
            V = case al_truthy(member(S, ["str", "string", "sym", "symbol", "i64", "fixnum", "int", "integer"])) of
                true -> 1;
                false -> true
            end,
            xal_t18_pure_add_typed_params(
                al_cdr(Params),
                case (is_list(Ptypes) andalso Ptypes =/= []) of
                    true -> al_cdr(Ptypes);
                    false -> nil
                end,
                al_put(Acc, P, V)
            )
    end.

%% True when any defun in the program uses a refined record or refined-element container (for forgery audits).
% -spec xal_t18_has_refined_types_p(any(), any()) -> boolean().
xal_t18_has_refined_types_p(Defuns, Rmap) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            D = al_car(Defuns),
            case xal_t18_ty_refined_p(al_at(D, 4), Rmap) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_t18_any_refined_p(al_at(D, 3), Rmap)
            end
        end) of
            true -> true;
            false -> xal_t18_has_refined_types_p(al_cdr(Defuns), Rmap)
        end
    end.

%% True when `ty` is a refined-element container or a refined-field record shape.
% local
% -spec xal_t18_ty_refined_p(any(), any()) -> boolean().
xal_t18_ty_refined_p(Ty, Rmap) ->
    case xal_t18_ctr_type_p(Ty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case is_atom(Ty) of
                true ->
                    case (not (Ty =:= nil orelse Ty =:= [])) of
                        true ->
                            case al_truthy(xal_t15_rec_sym_ok_p(string:lowercase(al_str(Ty)))) of
                                true ->
                                    case (not (Rmap =:= nil orelse Rmap =:= [])) of
                                        true ->
                                            xal_t18_rinfo_refined_p(al_map_get_or(Rmap, string:lowercase(al_str(Ty)), nil));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Loop of xal-t18-ty-refined-p over a list of types.
% local
% -spec xal_t18_any_refined_p(any(), any()) -> boolean().
xal_t18_any_refined_p(Tys, Rmap) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_t18_ty_refined_p(al_car(Tys), Rmap)) of
            true -> true;
            false -> xal_t18_any_refined_p(al_cdr(Tys), Rmap)
        end
    end.

%% Boxes a typed Lean expression `s` of kind `k` into an `AVal` term, or nil if unboxable.
% -spec xal_t18_box(any(), string()) -> string() | nil.
xal_t18_box(K, S) ->
    Bk = xal_strip_utd(K),
    case (Bk =:= int) of
        true -> ("(AVal.int " ++ S ++ ")");
        false -> case (Bk =:= str) of
            true -> ("(AVal.str " ++ S ++ ")");
            false -> case ((Bk =:= bool) orelse (Bk =:= tbool)) of
                true -> ("(aBool " ++ S ++ ")");
                false -> case (al_truthy(xal_t12_symish_p(Bk)) orelse al_truthy(xal_t18_aval_kind_p(Bk)) orelse (Bk =:= aval)) of
                    true -> S;
                    false -> case al_truthy(xal_opt_kind_p(Bk)) of
                        true -> Inner = xal_t18_box(al_car(al_cdr(Bk)), "__xal_ov"),
                        case (Inner =:= nil orelse Inner =:= []) of
                            true -> nil;
                            false -> ("(match " ++ S ++ " with | none => AVal.nil | some __xal_ov => " ++ Inner ++ ")")
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Unboxes an `AVal` term `s` into kind `k`, returning `(cons k lean-str)` or nil.
% -spec xal_t18_unbox(any(), string()) -> any().
xal_t18_unbox(K, S) ->
    case (K =:= int) of
        true -> al_cons(int, ("(aUnboxInt " ++ S ++ ")"));
        false -> case (K =:= str) of
            true -> al_cons(str, ("(aUnboxStr " ++ S ++ ")"));
            false -> case (K =:= bool) of
                true -> al_cons(tbool, ("(aUnboxBool " ++ S ++ ")"));
                false -> case (al_truthy(xal_t12_symish_p(K)) orelse al_truthy(xal_t18_aval_kind_p(K))) of
                    true -> al_cons(K, S);
                    false -> case al_truthy(xal_opt_kind_p(K)) of
                        true -> In = xal_t18_unbox(al_car(al_cdr(K)), "__xal_ov"),
                        case (In =:= nil orelse In =:= []) of
                            true -> nil;
                            false -> al_cons(K, ("(match " ++ S ++ " with | AVal.nil => none | __xal_ov => some " ++ al_cdr(In) ++ ")"))
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Translates a subexpression via either `xal-typed-expr` (`in-c` nil) or `xal-contract-term` (`in-c` t).
% local
% -spec xal_t18_sub(any(), any(), any(), any(), any(), boolean()) -> any().
xal_t18_sub(E, Vt, Tsigs, Tenv, Ek, InC) ->
    case al_truthy(InC) of
        true -> xal_contract_term(E, Vt, Tsigs, Tenv, Ek);
        false -> xal_typed_expr(E, Vt, Tsigs, Tenv, nil, Ek)
    end.

%% Accepts only runtime-validated kinds (never unvalidated `(utd . K)` or truthiness-only `'tbool`).
% local
% -spec xal_t18_exact_kind_ok_p(any(), any()) -> boolean().
xal_t18_exact_kind_ok_p(Actual, Expected) ->
    case (not al_truthy(xal_utd_p(Actual))) of
        true ->
            case (not (Actual =:= tbool)) of
                true ->
                    case (Actual =:= Expected) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xal_t12_symset_flow_ok_p(Actual, Expected) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xal_t18_kind_flow_ok_p(Actual, Expected)
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Translates and boxes a list of elements at kind `ek`.
% local
% -spec xal_t18_box_list(any(), any(), any(), any(), any(), boolean(), any()) -> any().
xal_t18_box_list(Xs, Ek, Vt, Tsigs, Tenv, InC, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            R = xal_t18_sub(al_car(Xs), Vt, Tsigs, Tenv, Ek, InC),
            case ((R =:= nil orelse R =:= []) orelse (not al_truthy(xal_t18_exact_kind_ok_p(al_car(R), Ek)))) of
                true -> [nil];
                false ->
                    Bx = xal_t18_box(al_car(R), al_cdr(R)),
                    case (Bx =:= nil orelse Bx =:= []) of
                        true -> [nil];
                        false -> xal_t18_box_list(al_cdr(Xs), Ek, Vt, Tsigs, Tenv, InC, al_cons(Bx, Acc))
                    end
            end
    end.

%% Translates a `(map k1 v1 ...)` literal for a refined `(rmap kk ek ...)` type using `aMapPutChecked`.
% local
% -spec xal_t18_rmap_lit(any(), any(), any(), string(), any(), any(), any(), boolean(), string()) -> string() | nil.
xal_t18_rmap_lit(Xs, Kk, Ek, Lp, Vt, Tsigs, Tenv, InC, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case al_null(al_cdr(Xs)) of
            true -> nil;
            false -> Rk = xal_t18_sub(al_car(Xs), Vt, Tsigs, Tenv, Kk, InC),
            Rv = xal_t18_sub(al_car(al_cdr(Xs)), Vt, Tsigs, Tenv, Ek, InC),
            case ((Rk =:= nil orelse Rk =:= []) orelse
                (Rv =:= nil orelse Rv =:= []) orelse
                (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rk), Kk))) orelse
                (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rv), Ek)))) of
                true -> nil;
                false ->
                    Bk = xal_t18_box(al_car(Rk), al_cdr(Rk)),
                    Bv = xal_t18_box(al_car(Rv), al_cdr(Rv)),
                    case ((Bk =:= nil orelse Bk =:= []) orelse (Bv =:= nil orelse Bv =:= [])) of
                        true -> nil;
                        false ->
                            xal_t18_rmap_lit(
                                al_cdr(al_cdr(Xs)),
                                Kk,
                                Ek,
                                Lp,
                                Vt,
                                Tsigs,
                                Tenv,
                                InC,
                                ("(aMapPutChecked " ++ Lp ++ " " ++ Acc ++ " " ++ Bk ++ " " ++ Bv ++ ")")
                            )
                    end
            end
        end
    end.

%% Translates a `(map ':k1 v1 ...)` literal for a record `(rec sname)` type using `aMapPut`.
% local
% -spec xal_t18_rec_lit(any(), any(), any(), any(), any(), boolean(), string()) -> string() | nil.
xal_t18_rec_lit(Xs, Ri, Vt, Tsigs, Tenv, InC, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case al_null(al_cdr(Xs)) of
            true -> nil;
            false -> Kstr = xal_t15_lit_key(al_car(Xs)),
            case (Kstr =:= nil orelse Kstr =:= []) of
                true -> nil;
                false ->
                    F = xal_t18_find_field(al_at(Ri, 2), Kstr),
                    Fk = case (F =:= nil orelse F =:= []) of
                        true -> nil;
                        false -> xal_type_kind(al_at(F, 2), xal_tenv_smap(Tenv), xal_tenv_dmap(Tenv))
                    end,
                    Rv = xal_t18_sub(al_car(al_cdr(Xs)), Vt, Tsigs, Tenv, Fk, InC),
                    case ((Rv =:= nil orelse Rv =:= []) orelse
                        ((not (Fk =:= nil orelse Fk =:= [])) andalso
                            (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rv), Fk))))) of
                        true -> nil;
                        false ->
                            Bv = xal_t18_box(al_car(Rv), al_cdr(Rv)),
                            case (Bv =:= nil orelse Bv =:= []) of
                                true -> nil;
                                false ->
                                    xal_t18_rec_lit(
                                        al_cdr(al_cdr(Xs)),
                                        Ri,
                                        Vt,
                                        Tsigs,
                                        Tenv,
                                        InC,
                                        ("(aMapPut " ++ Acc ++ " (AVal.sym " ++ xal_lean_str(Kstr) ++ ") " ++ Bv ++ ")")
                                    )
                            end
                    end
            end
        end
    end.

%% Looks up canonical record field info by lowercased keyword key string.
% local
% -spec xal_t18_find_field(any(), string()) -> any().
xal_t18_find_field(Fs, K) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Fs), 0) =:= K) of
            true -> al_car(Fs);
            false -> xal_t18_find_field(al_cdr(Fs), K)
        end
    end.

%% Translates record operations (`get`, `get-or`, `has`, `put`, `del`, `len`) on a record receiver `r0` of kind `(rec sname)`.
% local
% -spec xal_t18_rec_op(any(), any(), any(), any(), any(), any(), any(), any(), boolean()) -> any().
xal_t18_rec_op(Hd, Args, Len, R0, Vt, Tsigs, Tenv, PropCtx, InC) ->
    Sn = al_car(al_cdr(al_car(R0))),
    Rmap = xal_tenv_rmap(Tenv),
    Ri = case (Rmap =:= nil orelse Rmap =:= []) of
        true -> nil;
        false -> al_map_get_or(Rmap, Sn, nil)
    end,
    case (Ri =:= nil orelse Ri =:= []) of
        true -> nil;
        false -> case (((Hd =:= len) orelse (Hd =:= 'map-len')) andalso (Len =:= 1)) of
            true -> case al_truthy(al_at(Ri, 1)) of
                true -> al_cons(int, ("(Int.ofNat (aMapLenN " ++ al_cdr(R0) ++ "))"));
                false -> nil
            end;
            false -> case (Len < 2) of
                true -> nil;
                false -> Kstr = xal_t15_lit_key(al_nth(1, Args)),
                F = case (Kstr =:= nil orelse Kstr =:= []) of
                    true -> nil;
                    false -> xal_t18_find_field(al_at(Ri, 2), Kstr)
                end,
                case (F =:= nil orelse F =:= []) of
                    true -> nil;
                    false ->
                        Lk = ("(AVal.sym " ++ xal_lean_str(Kstr) ++ ")"),
                        Fk = xal_type_kind(al_at(F, 2), xal_tenv_smap(Tenv), xal_tenv_dmap(Tenv)),
                        Req = al_at(F, 1),
                        case (((Hd =:= has) orelse (Hd =:= 'map-has')) andalso (Len =:= 2)) of
                            true -> Em = ("(aMapHasB " ++ al_cdr(R0) ++ " " ++ Lk ++ ")"),
                            al_cons(bool, case al_truthy(PropCtx) of
    true -> (Em ++ " = true");
    false -> Em
end);
                            false -> case (((Hd =:= get) orelse (Hd =:= 'map-get')) andalso
                                (Len =:= 2) andalso
                                (not (Fk =:= nil orelse Fk =:= []))) of
                                true -> Rd = ("(aMapGet " ++ al_cdr(R0) ++ " " ++ Lk ++ ")"),
                                case (al_truthy(Req) orelse
                                    (is_atom(al_nth(0, Args)) andalso
                                        al_truthy(xal_t18_vt_has_p(Vt, al_nth(0, Args), al_nth(1, Args))))) of
                                    true -> xal_t18_unbox(Fk, Rd);
                                    false -> case ((Fk =:= int) orelse (Fk =:= str) orelse al_truthy(xal_t12_symish_p(Fk))) of
                                        true -> Ub = xal_t18_unbox(Fk, Rd),
                                        case (Ub =:= nil orelse Ub =:= []) of
                                            true -> nil;
                                            false -> al_cons([opt, Fk], ("(if aMapHasB " ++ al_cdr(R0) ++ " " ++ Lk ++ " then some " ++ al_cdr(Ub) ++ " else none)"))
                                        end;
                                        false -> nil
                                    end
                                end;
                                false -> case (((Hd =:= 'get-or') orelse (Hd =:= 'map-get-or')) andalso
                                    (Len =:= 3) andalso
                                    (not (Fk =:= nil orelse Fk =:= []))) of
                                    true -> Rd_1 = xal_t18_sub(al_nth(2, Args), Vt, Tsigs, Tenv, Fk, InC),
                                    case ((Rd_1 =:= nil orelse Rd_1 =:= []) orelse
                                        (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rd_1), Fk)))) of
                                        true -> nil;
                                        false ->
                                            Bd = xal_t18_box(al_car(Rd_1), al_cdr(Rd_1)),
                                            case (Bd =:= nil orelse Bd =:= []) of
                                                true -> nil;
                                                false -> xal_t18_unbox(Fk, ("(aMapGetOr " ++ al_cdr(R0) ++ " " ++ Lk ++ " " ++ Bd ++ ")"))
                                            end
                                    end;
                                    false -> case (((Hd =:= put) orelse (Hd =:= 'map-put')) andalso
                                        (Len =:= 3) andalso
                                        (not (Fk =:= nil orelse Fk =:= []))) of
                                        true -> Rv = xal_t18_sub(al_nth(2, Args), Vt, Tsigs, Tenv, Fk, InC),
                                        case ((Rv =:= nil orelse Rv =:= []) orelse (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rv), Fk)))) of
                                            true -> nil;
                                            false ->
                                                Bv = xal_t18_box(al_car(Rv), al_cdr(Rv)),
                                                case (Bv =:= nil orelse Bv =:= []) of
                                                    true -> nil;
                                                    false -> al_cons(al_car(R0), ("(aMapPut " ++ al_cdr(R0) ++ " " ++ Lk ++ " " ++ Bv ++ ")"))
                                                end
                                        end;
                                        false -> case (((Hd =:= del) orelse (Hd =:= 'map-del')) andalso (Len =:= 2) andalso (not al_truthy(Req))) of
                                            true -> al_cons(al_car(R0), ("(aMapDel " ++ al_cdr(R0) ++ " " ++ Lk ++ ")"));
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                end
            end
        end
    end.

%% Translates operations on a refined list `(rlist ek ...)` receiver.
% local
% -spec xal_t18_rlist_op(any(), any(), any(), any(), any(), any(), any(), any(), boolean()) -> any().
xal_t18_rlist_op(Hd, Args, Len, R0, Vt, Tsigs, Tenv, PropCtx, InC) ->
    Ek = al_car(al_cdr(al_car(R0))),
    case ((Hd =:= null) andalso (Len =:= 1)) of
        true -> Em = ("(" ++ al_cdr(R0) ++ " = AVal.nil)"),
        al_cons(bool, case al_truthy(PropCtx) of
    true -> Em;
    false -> ("(decide " ++ Em ++ ")")
end);
        false -> case (((Hd =:= len) orelse (Hd =:= length)) andalso (Len =:= 1)) of
            true -> al_cons(int, ("(aLenAcc " ++ al_cdr(R0) ++ " 0)"));
            false -> case ((Hd =:= car) andalso (Len =:= 1)) of
                true -> case (is_atom(al_car(Args)) andalso al_truthy(xal_t18_vt_nonnull_p(Vt, al_car(Args)))) of
                    true -> xal_t18_unbox(Ek, ("(aCar " ++ al_cdr(R0) ++ ")"));
                    false -> nil
                end;
                false -> case ((Hd =:= cdr) andalso (Len =:= 1)) of
                    true -> al_cons(al_car(R0), ("(aCdr " ++ al_cdr(R0) ++ ")"));
                    false -> case ((Hd =:= reverse) andalso (Len =:= 1)) of
                        true -> al_cons(al_car(R0), ("(aReverse " ++ al_cdr(R0) ++ ")"));
                        false -> case ((Hd =:= 'list-head-or') andalso (Len =:= 2)) of
                            true -> Rd = xal_t18_sub(al_nth(1, Args), Vt, Tsigs, Tenv, Ek, InC),
                            case ((Rd =:= nil orelse Rd =:= []) orelse (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rd), Ek)))) of
                                true -> nil;
                                false ->
                                    Bd = xal_t18_box(al_car(Rd), al_cdr(Rd)),
                                    case (Bd =:= nil orelse Bd =:= []) of
                                        true -> nil;
                                        false -> xal_t18_unbox(Ek, ("(aListHeadOr " ++ al_cdr(R0) ++ " " ++ Bd ++ ")"))
                                    end
                            end;
                            false -> case ((Hd =:= append) andalso (Len =:= 2)) of
                                true -> R1 = xal_t18_sub(al_nth(1, Args), Vt, Tsigs, Tenv, al_car(R0), InC),
                                case ((R1 =:= nil orelse R1 =:= []) orelse
                                    (not al_truthy(xal_t18_kind_flow_ok_p(al_car(R1), al_car(R0))))) of
                                    true -> nil;
                                    false -> al_cons(al_car(R0), ("(aAppend " ++ al_cdr(R0) ++ " " ++ al_cdr(R1) ++ ")"))
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Translates operations on a refined vector `(rvec ek ... lp)` receiver.
% local
% -spec xal_t18_rvec_op(any(), any(), any(), any(), any(), any(), any(), boolean()) -> any().
xal_t18_rvec_op(Hd, Args, Len, R0, Vt, Tsigs, Tenv, InC) ->
    Ek = al_car(al_cdr(al_car(R0))),
    Lp = al_nth(5, al_car(R0)),
    case (((Hd =:= len) orelse (Hd =:= 'vec-len')) andalso (Len =:= 1)) of
        true -> al_cons(int, ("(aUnboxInt (aVecLen " ++ al_cdr(R0) ++ "))"));
        false -> case (((Hd =:= 'vec-ref') orelse (Hd =:= at)) andalso (Len =:= 2)) of
            true -> case (not al_truthy(xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt))) of
                true -> nil;
                false ->
                    Ri = xal_t18_sub(al_nth(1, Args), Vt, Tsigs, Tenv, int, InC),
                    case ((Ri =:= nil orelse Ri =:= []) orelse (not al_truthy(xaln_tag_p(Ri, int)))) of
                        true -> nil;
                        false -> xal_t18_unbox(Ek, ("(aVecRef " ++ al_cdr(R0) ++ " (AVal.int " ++ al_cdr(Ri) ++ "))"))
                    end
            end;
            false -> case ((Hd =:= 'vec-get-or') andalso (Len =:= 3)) of
                true -> Ri_1 = xal_t18_sub(al_nth(1, Args), Vt, Tsigs, Tenv, int, InC),
                Rd = xal_t18_sub(al_nth(2, Args), Vt, Tsigs, Tenv, Ek, InC),
                case ((Ri_1 =:= nil orelse Ri_1 =:= []) orelse
                    (not al_truthy(xaln_tag_p(Ri_1, int))) orelse
                    (Rd =:= nil orelse Rd =:= []) orelse
                    (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rd), Ek)))) of
                    true -> nil;
                    false ->
                        Bd = xal_t18_box(al_car(Rd), al_cdr(Rd)),
                        case (Bd =:= nil orelse Bd =:= []) of
                            true -> nil;
                            false ->
                                xal_t18_unbox(
                                    Ek,
                                    ("(aVecGetOr " ++ al_cdr(R0) ++ " (AVal.int " ++ al_cdr(Ri_1) ++ ") " ++ Bd ++ ")")
                                )
                        end
                end;
                false -> case (((Hd =:= 'vec-set') orelse (Hd =:= put)) andalso (Len =:= 3)) of
                    true -> case (not al_truthy(xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt))) of
                        true -> nil;
                        false ->
                            Ri_2 = xal_t18_sub(al_nth(1, Args), Vt, Tsigs, Tenv, int, InC),
                            Rv = xal_t18_sub(al_nth(2, Args), Vt, Tsigs, Tenv, Ek, InC),
                            case ((Ri_2 =:= nil orelse Ri_2 =:= []) orelse
                                (not al_truthy(xaln_tag_p(Ri_2, int))) orelse
                                (Rv =:= nil orelse Rv =:= []) orelse
                                (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rv), Ek)))) of
                                true -> nil;
                                false ->
                                    Bv = xal_t18_box(al_car(Rv), al_cdr(Rv)),
                                    case (Bv =:= nil orelse Bv =:= []) of
                                        true -> nil;
                                        false -> al_cons(al_car(R0), ("(aVecSetChecked " ++ Lp ++ " " ++ al_cdr(R0) ++ " (AVal.int " ++ al_cdr(Ri_2) ++ ") " ++ Bv ++ ")"))
                                    end
                            end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Translates operations on a refined map `(rmap kk ek ... lp)` receiver.
% local
% -spec xal_t18_rmap_op(any(), any(), any(), any(), any(), any(), any(), any(), boolean()) -> any().
xal_t18_rmap_op(Hd, Args, Len, R0, Vt, Tsigs, Tenv, PropCtx, InC) ->
    Kk = al_nth(1, al_car(R0)),
    Ek = al_nth(2, al_car(R0)),
    Lp = al_nth(6, al_car(R0)),
    case (((Hd =:= len) orelse (Hd =:= 'map-len')) andalso (Len =:= 1)) of
        true -> al_cons(int, ("(Int.ofNat (aMapLenN " ++ al_cdr(R0) ++ "))"));
        false -> case (Len < 2) of
            true -> nil;
            false -> Rk = xal_t18_sub(al_nth(1, Args), Vt, Tsigs, Tenv, Kk, InC),
            case ((Rk =:= nil orelse Rk =:= []) orelse (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rk), Kk)))) of
                true -> nil;
                false ->
                    Bk = xal_t18_box(al_car(Rk), al_cdr(Rk)),
                    case (Bk =:= nil orelse Bk =:= []) of
                        true -> nil;
                        false -> case (((Hd =:= has) orelse (Hd =:= 'map-has')) andalso
                            (Len =:= 2) andalso
                            ((Kk =:= str) orelse (Kk =:= sym))) of
                            true -> Em = ("(aMapHasB " ++ al_cdr(R0) ++ " " ++ Bk ++ ")"),
                            al_cons(bool, case al_truthy(PropCtx) of
    true -> (Em ++ " = true");
    false -> Em
end);
                            false -> case (((Hd =:= get) orelse (Hd =:= 'map-get')) andalso
                                (Len =:= 2) andalso
                                ((Kk =:= str) orelse (Kk =:= sym))) of
                                true -> case (is_atom(al_nth(0, Args)) andalso
                                    al_truthy(xal_t18_vt_has_p(Vt, al_nth(0, Args), al_nth(1, Args)))) of
                                    true -> xal_t18_unbox(Ek, ("(aMapGet " ++ al_cdr(R0) ++ " " ++ Bk ++ ")"));
                                    false -> nil
                                end;
                                false -> case (((Hd =:= 'get-or') orelse (Hd =:= 'map-get-or')) andalso
                                    (Len =:= 3) andalso
                                    ((Kk =:= str) orelse (Kk =:= sym))) of
                                    true -> Rd = xal_t18_sub(al_nth(2, Args), Vt, Tsigs, Tenv, Ek, InC),
                                    case ((Rd =:= nil orelse Rd =:= []) orelse (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rd), Ek)))) of
                                        true -> nil;
                                        false ->
                                            Bd = xal_t18_box(al_car(Rd), al_cdr(Rd)),
                                            case (Bd =:= nil orelse Bd =:= []) of
                                                true -> nil;
                                                false -> xal_t18_unbox(Ek, ("(aMapGetOr " ++ al_cdr(R0) ++ " " ++ Bk ++ " " ++ Bd ++ ")"))
                                            end
                                    end;
                                    false -> case (((Hd =:= put) orelse (Hd =:= 'map-put')) andalso (Len =:= 3)) of
                                        true -> Rv = xal_t18_sub(al_nth(2, Args), Vt, Tsigs, Tenv, Ek, InC),
                                        case ((Rv =:= nil orelse Rv =:= []) orelse (not al_truthy(xal_t18_exact_kind_ok_p(al_car(Rv), Ek)))) of
                                            true -> nil;
                                            false ->
                                                Bv = xal_t18_box(al_car(Rv), al_cdr(Rv)),
                                                case (Bv =:= nil orelse Bv =:= []) of
                                                    true -> nil;
                                                    false -> al_cons(al_car(R0), ("(aMapPutChecked " ++ Lp ++ " " ++ al_cdr(R0) ++ " " ++ Bk ++ " " ++ Bv ++ ")"))
                                                end
                                        end;
                                        false -> case (((Hd =:= del) orelse (Hd =:= 'map-del')) andalso (Len =:= 2)) of
                                            true -> al_cons(al_car(R0), ("(aMapDel " ++ al_cdr(R0) ++ " " ++ Bk ++ ")"));
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Dispatches Wave-T18 container and record operations in typed expressions (`in-c` nil) and contract terms (`in-c` t).
% -spec xal_t18_expr_dispatch(any(), any(), any(), any(), any(), any(), any(), any(), boolean()) -> any().
xal_t18_expr_dispatch(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, InC) ->
    case ((Hd =:= list) andalso
        (is_list(ExpectedK) andalso ExpectedK =/= []) andalso
        (al_car(ExpectedK) =:= rlist)) of
        true -> Rs = xal_t18_box_list(Args, al_car(al_cdr(ExpectedK)), Vt, Tsigs, Tenv, InC, nil),
        case al_null(al_car(Rs)) of
            true -> nil;
            false -> al_cons(ExpectedK, ("(aList [" ++ xal_join(al_cdr(Rs), ", ") ++ "])"))
        end;
        false -> case ((Hd =:= cons) andalso (Len =:= 2)) of
            true -> R1 = xal_t18_sub(al_nth(1, Args), Vt, Tsigs, Tenv, ExpectedK, InC),
            case ((R1 =:= nil orelse R1 =:= []) orelse
                (not (al_pairp(al_car(R1)) andalso (al_car(al_car(R1)) =:= rlist)))) of
                true -> nil;
                false ->
                    Ek = al_car(al_cdr(al_car(R1))),
                    R0 = xal_t18_sub(al_nth(0, Args), Vt, Tsigs, Tenv, Ek, InC),
                    case ((R0 =:= nil orelse R0 =:= []) orelse (not al_truthy(xal_t18_exact_kind_ok_p(al_car(R0), Ek)))) of
                        true -> nil;
                        false ->
                            B0 = xal_t18_box(al_car(R0), al_cdr(R0)),
                            case (B0 =:= nil orelse B0 =:= []) of
                                true -> nil;
                                false -> al_cons(al_car(R1), ("(aCons " ++ B0 ++ " " ++ al_cdr(R1) ++ ")"))
                            end
                    end
            end;
            false -> case ((Hd =:= nth) andalso (Len =:= 2)) of
                true -> R1_1 = xal_t18_sub(al_nth(1, Args), Vt, Tsigs, Tenv, nil, InC),
                case ((R1_1 =:= nil orelse R1_1 =:= []) orelse
                    (not (al_pairp(al_car(R1_1)) andalso (al_car(al_car(R1_1)) =:= rlist))) orelse
                    (not al_truthy(xal_vec_idx_safe_p(al_nth(1, Args), al_nth(0, Args), Vt)))) of
                    true -> nil;
                    false ->
                        Ri = xal_t18_sub(al_nth(0, Args), Vt, Tsigs, Tenv, int, InC),
                        case ((Ri =:= nil orelse Ri =:= []) orelse (not al_truthy(xaln_tag_p(Ri, int)))) of
                            true -> nil;
                            false ->
                                xal_t18_unbox(
                                    al_car(al_cdr(al_car(R1_1))),
                                    ("(aNth (AVal.int " ++ al_cdr(Ri) ++ ") " ++ al_cdr(R1_1) ++ ")")
                                )
                        end
                end;
                false -> case ((Hd =:= vec) andalso
                    (is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                    (al_car(ExpectedK) =:= rvec)) of
                    true -> Rs_1 = xal_t18_box_list(Args, al_car(al_cdr(ExpectedK)), Vt, Tsigs, Tenv, InC, nil),
                    case al_null(al_car(Rs_1)) of
                        true -> nil;
                        false -> al_cons(ExpectedK, ("(AVal.vec [" ++ xal_join(al_cdr(Rs_1), ", ") ++ "])"))
                    end;
                    false -> case ((Hd =:= 'make-map') andalso
                        (Len =:= 0) andalso
                        (is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                        (al_car(ExpectedK) =:= rmap)) of
                        true -> al_cons(ExpectedK, "aMapEmpty");
                        false -> case ((Hd =:= map) andalso
                            (is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                            (al_car(ExpectedK) =:= rmap)) of
                            true -> S = xal_t18_rmap_lit(
                                Args,
                                al_nth(1, ExpectedK),
                                al_nth(2, ExpectedK),
                                al_nth(6, ExpectedK),
                                Vt,
                                Tsigs,
                                Tenv,
                                InC,
                                "aMapEmpty"
                            ),
                            case (S =:= nil orelse S =:= []) of
                                true -> nil;
                                false -> al_cons(ExpectedK, S)
                            end;
                            false -> case ((Hd =:= map) andalso
                                (is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                                (al_car(ExpectedK) =:= rec)) of
                                true -> Rmap = xal_tenv_rmap(Tenv),
                                Ri_1 = case (Rmap =:= nil orelse Rmap =:= []) of
                                    true -> nil;
                                    false -> al_map_get_or(Rmap, al_car(al_cdr(ExpectedK)), nil)
                                end,
                                case (Ri_1 =:= nil orelse Ri_1 =:= []) of
                                    true -> nil;
                                    false ->
                                        S_1 = xal_t18_rec_lit(Args, Ri_1, Vt, Tsigs, Tenv, InC, "aMapEmpty"),
                                        case (S_1 =:= nil orelse S_1 =:= []) of
                                            true -> nil;
                                            false -> al_cons(ExpectedK, S_1)
                                        end
                                end;
                                false -> case ((Len >= 1) andalso
                                    al_truthy(member(
                                        Hd,
                                        [
                                            null,
                                            len,
                                            length,
                                            car,
                                            cdr,
                                            reverse,
                                            'list-head-or',
                                            append,
                                            'vec-len',
                                            'vec-ref',
                                            at,
                                            'vec-get-or',
                                            'vec-set',
                                            get,
                                            'map-get',
                                            'get-or',
                                            'map-get-or',
                                            has,
                                            'map-has',
                                            put,
                                            'map-put',
                                            del,
                                            'map-del',
                                            'map-len'
                                        ]
                                    ))) of
                                    true -> R0_1 = xal_t18_sub(al_nth(0, Args), Vt, Tsigs, Tenv, nil, InC),
                                    case ((R0_1 =:= nil orelse R0_1 =:= []) orelse (not al_pairp(al_car(R0_1)))) of
                                        true -> nil;
                                        false -> case (al_car(al_car(R0_1)) =:= rec) of
                                            true -> xal_t18_rec_op(Hd, Args, Len, R0_1, Vt, Tsigs, Tenv, PropCtx, InC);
                                            false -> case (al_car(al_car(R0_1)) =:= rlist) of
                                                true -> xal_t18_rlist_op(Hd, Args, Len, R0_1, Vt, Tsigs, Tenv, PropCtx, InC);
                                                false -> case (al_car(al_car(R0_1)) =:= rvec) of
                                                    true -> xal_t18_rvec_op(Hd, Args, Len, R0_1, Vt, Tsigs, Tenv, InC);
                                                    false -> case (al_car(al_car(R0_1)) =:= rmap) of
                                                        true -> xal_t18_rmap_op(Hd, Args, Len, R0_1, Vt, Tsigs, Tenv, PropCtx, InC);
                                                        false -> nil
                                                    end
                                                end
                                            end
                                        end
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

