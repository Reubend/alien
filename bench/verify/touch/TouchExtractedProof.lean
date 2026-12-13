import TouchExtracted

/-
  Formal safety and correctness proofs directly over shipped AlienTouch code
  mechanically extracted by `alien-lean` from three production `lib/touch/*.aln`
  modules (zero hand-transcribed models, Init-only Lean 4.36.0):
    1. `lib/touch/proto_ids.aln`      -- Profile admission, scalar/string prop
       partition, default-value validity, permanent event hole 10, singleton
       app-level `AM_EV_LIFECYCLE`, native-view binding isolation, capability
       monotonicity, and LazyList physical surface / row / coverage bounds.
    2. `lib/touch/aot_arm64_enc.aln`  -- ARMv8-A A64 direct-AOT machine-code
       encoders (`cc-invert`, `ADD`/`SUB`/`ADDS`/`SUBS`/`CMP`/`CMN` imm,
       `MOVZ`/`MOVN`/`MOVK`, `B`/`BL`/`B.cond`, `LDR`/`STR` X, `RET`/`NOP`/`CSET`/`CSEL`):
       32-bit word bounds, field recovery, `XZR` destination invariant, and
       pairwise opcode disjointness.
    3. `lib/touch/layout_v2.aln`      -- Variable-height LazyList height clamp,
       TOUCH 4.1 29-bit `lv2-len` envelope clamp, and exact RTL horizontal
       mirror involution.
-/

set_option maxRecDepth 4096
set_option linter.unusedSimpArgs false
set_option linter.unusedSectionVars false

namespace TouchExtractedProof

open AlienPrelude
open TouchExtracted

-- ===========================================================================
-- Private 61-bit fixnum and unsigned 32-bit bitwise helpers
-- ===========================================================================

/-- Signed 61-bit Alien fixnum domain: `[-2^60, 2^60 - 1]`. -/
def inFix61 (n : Int) : Prop := -aFxHalf ≤ n ∧ n < aFxHalf

private theorem aFxWrap_of_nat_lt {n : Nat} (hn : n < 1152921504606846976) :
    aFxWrap (n : Int) = (n : Int) := by
  unfold aFxWrap aFxModVal aFxHalf
  have hm : Int.emod (n : Int) 2305843009213693952 = (n : Int) :=
    Int.emod_eq_of_lt (by omega) (by omega)
  simp only [hm]
  split <;> omega

private theorem aIn61_int_of_inFix61 {n : Int} (hn : inFix61 n) :
    aIn61 (AVal.int n) = true := by
  unfold aIn61
  unfold inFix61 aFxHalf at hn
  simp only [decide_eq_true_eq]
  omega

private theorem aGuard_true (v : AVal) : aGuard true v = v := rfl

private theorem aRet61_int_of_inFix61 {n : Int} (hn : inFix61 n) :
    aRet61 (AVal.int n) = AVal.int n := by
  unfold aRet61
  rw [aIn61_int_of_inFix61 hn]
  rfl

private theorem aFxAndInt_nat {a b : Nat} (ha : a < 1152921504606846976) (hb : b < 1152921504606846976) :
    aFxAndInt (a : Int) (b : Int) = ((a &&& b : Nat) : Int) := by
  unfold aFxAndInt
  have hma : Int.emod (a : Int) aFxModVal = (a : Int) :=
    Int.emod_eq_of_lt (by omega) (by unfold aFxModVal; omega)
  have hmb : Int.emod (b : Int) aFxModVal = (b : Int) :=
    Int.emod_eq_of_lt (by omega) (by unfold aFxModVal; omega)
  simp only [hma, hmb, Int.toNat_natCast, Int.ofNat_eq_natCast]
  have hle : (a &&& b) ≤ a := Nat.and_le_left
  exact aFxWrap_of_nat_lt (by omega)

private theorem aFxOrInt_nat {a b : Nat} (ha : a < 4294967296) (hb : b < 4294967296) :
    aFxOrInt (a : Int) (b : Int) = ((a ||| b : Nat) : Int) := by
  unfold aFxOrInt
  have hma : Int.emod (a : Int) aFxModVal = (a : Int) :=
    Int.emod_eq_of_lt (by omega) (by unfold aFxModVal; omega)
  have hmb : Int.emod (b : Int) aFxModVal = (b : Int) :=
    Int.emod_eq_of_lt (by omega) (by unfold aFxModVal; omega)
  simp only [hma, hmb, Int.toNat_natCast, Int.ofNat_eq_natCast]
  have hlt : (a ||| b) < 4294967296 := Nat.or_lt_two_pow (n := 32) ha hb
  exact aFxWrap_of_nat_lt (by omega)

private theorem aFxXorInt_nat {a b : Nat} (ha : a < 4294967296) (hb : b < 4294967296) :
    aFxXorInt (a : Int) (b : Int) = ((a ^^^ b : Nat) : Int) := by
  unfold aFxXorInt
  have hma : Int.emod (a : Int) aFxModVal = (a : Int) :=
    Int.emod_eq_of_lt (by omega) (by unfold aFxModVal; omega)
  have hmb : Int.emod (b : Int) aFxModVal = (b : Int) :=
    Int.emod_eq_of_lt (by omega) (by unfold aFxModVal; omega)
  simp only [hma, hmb, Int.toNat_natCast, Int.ofNat_eq_natCast]
  have hlt : (a ^^^ b) < 4294967296 := Nat.xor_lt_two_pow (n := 32) ha hb
  exact aFxWrap_of_nat_lt (by omega)

private theorem aFxShlInt_nat {a s : Nat} (hs : s < 32) (hlt : a * 2 ^ s < 4294967296) :
    aFxShlInt (a : Int) (s : Int) = ((a * 2 ^ s : Nat) : Int) := by
  unfold aFxShlInt
  have ha : a < 4294967296 := by
    have hpow : 1 ≤ 2 ^ s := Nat.one_le_two_pow
    have hmul : a * 1 ≤ a * 2 ^ s := Nat.mul_le_mul_left a hpow
    omega
  have hws : aFxWrap (s : Int) = (s : Int) := aFxWrap_of_nat_lt (by omega)
  have hms : Int.emod (s : Int) 64 = (s : Int) := Int.emod_eq_of_lt (by omega) (by omega)
  have hma : Int.emod (a : Int) aFxModVal = (a : Int) :=
    Int.emod_eq_of_lt (by omega) (by unfold aFxModVal; omega)
  simp only [hws, hms, hma, Int.toNat_natCast, Int.ofNat_eq_natCast, Nat.shiftLeft_eq]
  exact aFxWrap_of_nat_lt (by omega)

private theorem nat_or_add_of_and_zero (a b : Nat) (h : a &&& b = 0) : a ||| b = a + b := by
  by_cases ha0 : a = 0
  · subst ha0; simp
  · by_cases hb0 : b = 0
    · subst hb0; simp
    · have hmod : (a &&& b) % 2 = 0 := by rw [h]
      have hdiv : (a &&& b) / 2 = 0 := by rw [h]
      rw [show (2 : Nat) = 2 ^ 1 from rfl, Nat.and_mod_two_pow] at hmod
      rw [show (2 : Nat) = 2 ^ 1 from rfl, Nat.and_div_two_pow] at hdiv
      have hih := nat_or_add_of_and_zero (a / 2) (b / 2) hdiv
      have hor_div : (a ||| b) / 2 = a / 2 ||| b / 2 := Nat.or_div_two_pow (n := 1)
      have hor_mod : (a ||| b) % 2 = a % 2 ||| b % 2 := Nat.or_mod_two_pow (n := 1)
      have ha2 : a % 2 < 2 := Nat.mod_lt a (by omega)
      have hb2 : b % 2 < 2 := Nat.mod_lt b (by omega)
      have hbit : (a % 2 ||| b % 2) = a % 2 + b % 2 := by
        match ha_m : a % 2, hb_m : b % 2 with
        | 0, 0 => rfl
        | 0, 1 => rfl
        | 1, 0 => rfl
        | 1, 1 => simp [ha_m, hb_m] at hmod
        | _ + 2, _ => omega
        | _, _ + 2 => omega
      omega
termination_by a + b

private theorem nat_and_pow2_mul_zero {a b k : Nat} (hb : b < 2 ^ k) :
    (a * 2 ^ k) &&& b = 0 := by
  apply Nat.eq_of_testBit_eq
  intro i
  rw [Nat.testBit_and, Nat.zero_testBit]
  by_cases hi : i < k
  · have h1 : (a * 2 ^ k).testBit i = false := by
      rw [← Nat.shiftLeft_eq, Nat.testBit_shiftLeft]
      simp [Nat.not_le.mpr hi]
    simp [h1]
  · have h2 : b.testBit i = false :=
      Nat.testBit_lt_two_pow (Nat.lt_of_lt_of_le hb (Nat.pow_le_pow_right (by omega) (Nat.le_of_not_lt hi)))
    simp [h2]

private theorem nat_or_pow2_mul {a b k : Nat} (hb : b < 2 ^ k) :
    (a * 2 ^ k) ||| b = a * 2 ^ k + b :=
  nat_or_add_of_and_zero _ _ (nat_and_pow2_mul_zero hb)

private theorem nat_or_base_add {a b base k : Nat} (hbase : base = a * 2 ^ k) (hb : b < 2 ^ k) :
    base ||| b = base + b := by
  rw [hbase]
  exact nat_or_pow2_mul hb

private theorem pow2_12 : (2 ^ 12 : Nat) = 4096 := by
  rw [show (12 : Nat) = 6 + 6 from rfl, Nat.pow_add]

private theorem pow2_16 : (2 ^ 16 : Nat) = 65536 := by
  rw [show (16 : Nat) = 8 + 8 from rfl, Nat.pow_add]

private theorem pow2_21 : (2 ^ 21 : Nat) = 2097152 := by
  rw [show (21 : Nat) = 16 + 5 from rfl, Nat.pow_add, pow2_16]

private theorem pow2_23 : (2 ^ 23 : Nat) = 8388608 := by
  rw [show (23 : Nat) = 21 + 2 from rfl, Nat.pow_add, pow2_21]

private theorem aFxWrap_inFix61 (n : Int) : inFix61 (aFxWrap n) := by
  unfold inFix61 aFxWrap aFxHalf aFxModVal
  dsimp only
  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)
  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)
  split <;> omega

private theorem inFix61_aIsFix {n : Int} (h : inFix61 n) : aIsFix n = true := by
  unfold inFix61 aFxHalf at h
  simp [aIsFix]; omega

private theorem aFxAnd_int {a b : Int} (ha : inFix61 a) (hb : inFix61 b) :
    aFxAnd (AVal.int a) (AVal.int b) = AVal.int (aFxAndInt a b) := by
  rw [aFxAnd, inFix61_aIsFix ha, inFix61_aIsFix hb]; rfl

private theorem aFxOr_int {a b : Int} (ha : inFix61 a) (hb : inFix61 b) :
    aFxOr (AVal.int a) (AVal.int b) = AVal.int (aFxOrInt a b) := by
  rw [aFxOr, inFix61_aIsFix ha, inFix61_aIsFix hb]; rfl

private theorem aFxXor_int {a b : Int} (ha : inFix61 a) (hb : inFix61 b) :
    aFxXor (AVal.int a) (AVal.int b) = AVal.int (aFxXorInt a b) := by
  rw [aFxXor, inFix61_aIsFix ha, inFix61_aIsFix hb]; rfl

private theorem aFxShl_int {a b : Int} (ha : inFix61 a) (hb : inFix61 b) :
    aFxShl (AVal.int a) (AVal.int b) = AVal.int (aFxShlInt a b) := by
  rw [aFxShl, inFix61_aIsFix ha, inFix61_aIsFix hb]; rfl

private theorem aBool_or_if (a b : Bool) :
    (if aTruth (aBool a) = true then aBool a else aBool b) = aBool (a || b) := by
  cases a <;> cases b <;> rfl

private theorem aBool_and_if (a b : Bool) :
    (if aTruth (aBool a) = true then aBool b else AVal.nil) = aBool (a && b) := by
  cases a <;> cases b <;> rfl

private theorem aBool_ite_eq (c t e : Bool) :
    (if c = true then aBool t else aBool e) = aBool (if c = true then t else e) := by
  cases c <;> rfl

private theorem aBool_ite_nil (c t : Bool) :
    (if c = true then aBool t else AVal.nil) = aBool (if c = true then t else false) := by
  cases c <;> rfl

private theorem aBool_or_cond (a b : Bool) :
    (if a = true then aBool true else aBool b) = aBool (a || b) := by
  cases a <;> cases b <;> rfl

private theorem aBool_or_self (a b : Bool) :
    (if a = true then aBool a else aBool b) = aBool (a || b) := by
  cases a <;> cases b <;> rfl

private theorem aBool_and_self (a b : Bool) :
    (if a = true then aBool b else AVal.nil) = aBool (a && b) := by
  cases a <;> cases b <;> rfl

private theorem aTruth_aBool_eq (b : Bool) :
    (aTruth (aBool b) = true) ↔ (b = true) := by
  cases b <;> simp

private theorem aBool_ite_dite {P : Prop} [Decidable P] (t e : Bool) :
    (if decide P = true then aBool t else aBool e) = aBool (if _h : P then t else e) := by
  by_cases h : P <;> simp [h]

private theorem aBool_ite_dite_nil {P : Prop} [Decidable P] (t : Bool) :
    (if decide P = true then aBool t else AVal.nil) = aBool (if _h : P then t else false) := by
  by_cases h : P <;> simp [h]

private theorem aBool_ite_dite_val {P : Prop} [Decidable P] (t e : Int) :
    (if decide P = true then AVal.int t else AVal.int e) = AVal.int (if _h : P then t else e) := by
  by_cases h : P <;> simp [h]

private theorem aBool_ite_bool_val (c : Bool) (t e : Int) :
    (if c = true then AVal.int t else AVal.int e) = AVal.int (if _h : c = true then t else e) := by
  cases c <;> rfl

private theorem aBool_ite_bool_bool (c t e : Bool) :
    (if c = true then aBool t else aBool e) = aBool (if _h : c = true then t else e) := by
  cases c <;> rfl

private theorem bool_and_eq_dite (c t : Bool) :
    (c && t) = (if _h : c = true then t else false) := by
  cases c <;> rfl

private theorem bool_and_decide_eq_dite {P : Prop} [Decidable P] (t : Bool) :
    (decide P && t) = (if _h : P then t else false) := by
  by_cases h : P <;> simp [h]

private theorem aBool_not (b : Bool) :
    aNot (aBool b) = aBool (!b) := by
  cases b <;> rfl

private theorem aFxAndInt_inFix61 (a b : Int) : inFix61 (aFxAndInt a b) := aFxWrap_inFix61 _
private theorem aFxOrInt_inFix61 (a b : Int) : inFix61 (aFxOrInt a b) := aFxWrap_inFix61 _
private theorem aFxXorInt_inFix61 (a b : Int) : inFix61 (aFxXorInt a b) := aFxWrap_inFix61 _
private theorem aFxShlInt_inFix61 (a b : Int) : inFix61 (aFxShlInt a b) := aFxWrap_inFix61 _

private theorem aFxShlInt_nat_mul {a s p : Nat} (hs : s < 32) (hp : 2 ^ s = p) (hlt : a * p < 4294967296) :
    aFxShlInt (a : Int) (s : Int) = ((a * p : Nat) : Int) := by
  subst hp
  exact aFxShlInt_nat hs hlt

private theorem aFxOrInt_base_add {a b base k : Nat}
    (hbase : base = a * 2 ^ k) (hblt : base < 4294967296) (hb : b < 2 ^ k)
    (hb32 : b < 4294967296) :
    aFxOrInt (base : Int) (b : Int) = ((base + b : Nat) : Int) := by
  rw [aFxOrInt_nat hblt hb32]
  exact congrArg (fun n : Nat => (n : Int)) (nat_or_base_add hbase hb)

private theorem aFxAndInt_mask_lt {x m : Int} (hm0 : 0 ≤ m) (hm1 : m < 4294967296) :
    0 ≤ aFxAndInt x m ∧ aFxAndInt x m ≤ m := by
  unfold aFxAndInt
  have hmb : Int.emod m aFxModVal = m := Int.emod_eq_of_lt hm0 (by unfold aFxModVal; omega)
  rw [hmb, Int.ofNat_eq_natCast]
  have hle : ((Int.emod x aFxModVal).toNat &&& m.toNat) ≤ m.toNat := Nat.and_le_right
  have hmt : m.toNat < 4294967296 := by omega
  have hwr := aFxWrap_of_nat_lt (n := (Int.emod x aFxModVal).toNat &&& m.toNat) (by omega)
  rw [hwr]
  omega

private theorem fdiv_nonneg_bounds {a b : Int} (ha : 0 ≤ a) (hb : 0 < b) :
    0 ≤ Int.fdiv a b ∧ Int.fdiv a b * b ≤ a ∧ Int.fdiv a b ≤ a := by
  have h0 : 0 ≤ Int.fdiv a b := Int.fdiv_nonneg ha (by omega)
  have h1 : Int.fdiv a b * b ≤ a := by
    have hmul : b * Int.fdiv a b ≤ a := by
      have hm := Int.mul_fdiv_add_fmod a b
      have hr : 0 ≤ Int.fmod a b := Int.fmod_nonneg_of_pos a hb
      omega
    rw [Int.mul_comm]
    exact hmul
  have h2 : Int.fdiv a b ≤ a := by
    have hge : Int.fdiv a b * 1 ≤ Int.fdiv a b * b := Int.mul_le_mul_of_nonneg_left (by omega) h0
    omega
  exact ⟨h0, h1, h2⟩

private theorem aval_clamp_int {x lo hi : Int} (hx : inFix61 x) (hlo : inFix61 lo) (hhi : inFix61 hi) :
    touch_proto_ids_am_clamp_i64 (AVal.int x) (AVal.int lo) (AVal.int hi) =
      AVal.int (touch_proto_ids_am_clamp_i64_typed x lo hi) := by
  unfold touch_proto_ids_am_clamp_i64 touch_proto_ids_am_clamp_i64_typed
  rw [aIn61_int_of_inFix61 hx, aIn61_int_of_inFix61 hlo, aIn61_int_of_inFix61 hhi]
  simp only [aGuard_true, aLt, aGt, aBool, aTrue, aTruth]
  by_cases h1 : x < lo
  · simp only [h1, decide_true, ↓reduceIte, ↓reduceDIte, aRet61_int_of_inFix61 hlo]
  · simp only [h1, decide_false, Bool.false_eq_true, ↓reduceIte, ↓reduceDIte]
    by_cases h2 : x > hi
    · simp only [h2, decide_true, ↓reduceIte, ↓reduceDIte, aRet61_int_of_inFix61 hhi]
    · simp only [h2, decide_false, Bool.false_eq_true, ↓reduceIte, ↓reduceDIte, aRet61_int_of_inFix61 hx]

private theorem nat_lt_pow2_of_and_high_zero {m : Nat} (hm : m < 2 ^ 61)
    (h : m &&& (2 ^ 61 - 2 ^ 29) = 0) : m < 2 ^ 29 := by
  have hmod : m % 2 ^ 29 = m := by
    apply Nat.eq_of_testBit_eq
    intro i
    rw [Nat.testBit_mod_two_pow]
    by_cases hi : i < 29
    · simp [hi]
    · simp only [decide_eq_false hi, Bool.false_and]
      by_cases hi61 : i < 61
      · have hbit : (m &&& (2 ^ 61 - 2 ^ 29)).testBit i = false := by rw [h]; simp
        rw [Nat.testBit_and] at hbit
        have hmask1 : (2 ^ 61 - 2 ^ 29).testBit i = true := by
          have hsh : (2 ^ 61 - 2 ^ 29) = (2 ^ 32 - 1) <<< 29 := by decide
          rw [hsh, Nat.testBit_shiftLeft]
          have hge : 29 ≤ i := Nat.le_of_not_lt hi
          have hsub : i - 29 < 32 := by omega
          simp only [decide_eq_true hge, Bool.true_and]
          rw [Nat.testBit_two_pow_sub_one]
          exact decide_eq_true hsub
        rw [hmask1, Bool.and_true] at hbit
        exact hbit.symm
      · exact (Nat.testBit_lt_two_pow (Nat.lt_of_lt_of_le hm (Nat.pow_le_pow_right (by omega) (Nat.le_of_not_lt hi61)))).symm
  have hlt : m % 2 ^ 29 < 2 ^ 29 := Nat.mod_lt m (by decide)
  omega

-- ===========================================================================
-- Part 1: Protocol Profiles, Prop Partition, Events & LazyList (proto_ids.aln)
-- ===========================================================================

/-- T1: `am-profile-valid-p` accepts exclusively LEGACY_V1 (0), WAVE3_V1 (1), and UI_V1 (2). -/
theorem t1_profile_valid_exact (p : Int) :
    touch_proto_ids_am_profile_valid_p_typed p = true ↔ p = 0 ∨ p = 1 ∨ p = 2 := by
  simp only [touch_proto_ids_am_profile_valid_p_typed, Bool.or_eq_true, decide_eq_true_eq]
  omega

/-- T2: `am-profile-view-count` and `am-profile-view-admitted-p` match exact per-profile bounds. -/
theorem t2_profile_view_count_and_admitted (p k : Int) :
    (touch_proto_ids_am_profile_view_count_typed 0 = 12 ∧
     touch_proto_ids_am_profile_view_count_typed 1 = 12 ∧
     touch_proto_ids_am_profile_view_count_typed 2 = 13) ∧
    (touch_proto_ids_am_profile_view_admitted_p_typed p k = true ↔
      ((p = 0 ∨ p = 1) ∧ 0 ≤ k ∧ k < 12) ∨ (p = 2 ∧ 0 ≤ k ∧ k < 13)) := by
  constructor
  · decide
  · by_cases hk : k ≥ 0 <;> by_cases hp0 : p = 0 <;> by_cases hp1 : p = 1 <;> by_cases hp2 : p = 2 <;>
      simp [touch_proto_ids_am_profile_view_admitted_p_typed, touch_proto_ids_am_profile_view_count_typed,
        hk, hp0, hp1, hp2] <;> omega

/-- T3: Profile view admission is strictly monotone across Legacy (0) ⊆ Wave3 (1) ⊆ UI_V1 (2). -/
theorem t3_profile_view_monotone (k : Int) :
    (touch_proto_ids_am_profile_view_admitted_p_typed 0 k = true →
      touch_proto_ids_am_profile_view_admitted_p_typed 1 k = true) ∧
    (touch_proto_ids_am_profile_view_admitted_p_typed 1 k = true →
      touch_proto_ids_am_profile_view_admitted_p_typed 2 k = true) := by
  constructor
  · intro h
    rw [(t2_profile_view_count_and_admitted 0 k).2] at h
    rw [(t2_profile_view_count_and_admitted 1 k).2]
    omega
  · intro h
    rw [(t2_profile_view_count_and_admitted 1 k).2] at h
    rw [(t2_profile_view_count_and_admitted 2 k).2]
    omega

/-- T4: Scalar i32 props and UTF-8 string props are strictly disjoint for every profile and prop ID. -/
theorem t4_profile_prop_i32_str_disjoint (p pid : Int) :
    ¬ (touch_proto_ids_am_profile_prop_i32_p_typed p pid = true ∧
       touch_proto_ids_am_profile_prop_str_p_typed p pid = true) := by
  simp only [touch_proto_ids_am_profile_prop_i32_p_typed, touch_proto_ids_am_profile_prop_str_p_typed]
  intro ⟨h1, h2⟩
  repeat' split at h1
  all_goals
    repeat' split at h2
    all_goals
      first
      | contradiction
      | (simp only [Bool.and_eq_true, decide_eq_true_eq] at h1 h2; omega)

/-- T5: Scalar i32 prop admission is monotone across Legacy (0) ⊆ Wave3 (1) ⊆ UI_V1 (2). -/
theorem t5_profile_prop_i32_monotone (pid : Int) :
    (touch_proto_ids_am_profile_prop_i32_p_typed 0 pid = true →
      touch_proto_ids_am_profile_prop_i32_p_typed 1 pid = true) ∧
    (touch_proto_ids_am_profile_prop_i32_p_typed 1 pid = true →
      touch_proto_ids_am_profile_prop_i32_p_typed 2 pid = true) := by
  simp only [touch_proto_ids_am_profile_prop_i32_p_typed, Int.reduceEq, ↓reduceDIte,
    Bool.and_eq_true, decide_eq_true_eq]
  omega

/-- T6: UTF-8 string prop admission is monotone across Legacy (0) ⊆ Wave3 (1) ⊆ UI_V1 (2). -/
theorem t6_profile_prop_str_monotone (pid : Int) :
    (touch_proto_ids_am_profile_prop_str_p_typed 0 pid = true →
      touch_proto_ids_am_profile_prop_str_p_typed 1 pid = true) ∧
    (touch_proto_ids_am_profile_prop_str_p_typed 1 pid = true →
      touch_proto_ids_am_profile_prop_str_p_typed 2 pid = true) := by
  simp only [touch_proto_ids_am_profile_prop_str_p_typed, Int.reduceEq, ↓reduceDIte,
    Bool.and_eq_true, decide_eq_true_eq]
  omega

/-- T7: Every admitted UI_V1 scalar i32 prop (1..32) has a default value accepted by `am-prop-i32-valid-p`. -/
theorem t7_prop_i32_default_always_valid (pid : Int)
    (h : touch_proto_ids_am_profile_prop_i32_p_typed 2 pid = true) :
    touch_proto_ids_am_prop_i32_valid_p_typed pid (touch_proto_ids_am_prop_i32_default_typed pid) = true := by
  simp only [touch_proto_ids_am_profile_prop_i32_p_typed, Int.reduceEq, ↓reduceDIte,
    Bool.and_eq_true, decide_eq_true_eq] at h
  have hnat : (pid - 1).toNat < 32 := by omega
  have hpid : pid = ((pid - 1).toNat : Int) + 1 := by omega
  rw [hpid]
  generalize (pid - 1).toNat = k at hnat
  have hfin : ∀ i : Fin 32,
      touch_proto_ids_am_prop_i32_valid_p_typed ((i.val : Int) + 1)
        (touch_proto_ids_am_prop_i32_default_typed ((i.val : Int) + 1)) = true := by
    decide
  exact hfin ⟨k, hnat⟩

/-- T8: `am-prop-i32-valid-p` rejects every prop ID outside `[1, 32]`. -/
theorem t8_prop_i32_out_of_range_rejected (pid val : Int) (h : pid ≤ 0 ∨ pid ≥ 33) :
    touch_proto_ids_am_prop_i32_valid_p_typed pid val = false := by
  have hne : ∀ k : Int, 1 ≤ k → k ≤ 32 → pid ≠ k := by intro k hk1 hk2; omega
  have hf : ∀ k : Int, 1 ≤ k → k ≤ 32 → decide (pid = k) = false := by
    intro k hk1 hk2; exact decide_eq_false (hne k hk1 hk2)
  unfold touch_proto_ids_am_prop_i32_valid_p_typed
  simp only [
    hf 1 (by omega) (by omega), hf 2 (by omega) (by omega), hf 5 (by omega) (by omega),
    hf 6 (by omega) (by omega), hf 7 (by omega) (by omega), hf 9 (by omega) (by omega),
    hf 10 (by omega) (by omega), hf 11 (by omega) (by omega), hf 12 (by omega) (by omega),
    hf 13 (by omega) (by omega), hf 15 (by omega) (by omega), hf 16 (by omega) (by omega),
    hf 17 (by omega) (by omega), hf 18 (by omega) (by omega), hf 20 (by omega) (by omega),
    hf 21 (by omega) (by omega), hf 24 (by omega) (by omega), hf 25 (by omega) (by omega),
    hf 29 (by omega) (by omega), hf 30 (by omega) (by omega), hf 31 (by omega) (by omega),
    hf 32 (by omega) (by omega),
    hne 3 (by omega) (by omega), hne 4 (by omega) (by omega), hne 8 (by omega) (by omega),
    hne 14 (by omega) (by omega), hne 19 (by omega) (by omega), hne 22 (by omega) (by omega),
    hne 23 (by omega) (by omega), hne 26 (by omega) (by omega), hne 27 (by omega) (by omega),
    hne 28 (by omega) (by omega),
    Bool.false_or, Bool.false_eq_true, ↓reduceDIte]

/-- T9: Event kind 10 is permanently rejected across all profiles for both wire admission and view binding. -/
theorem t9_event_hole10_permanently_rejected (p vk : Int) :
    touch_proto_ids_am_profile_event_admitted_p_typed p 10 = false ∧
    touch_proto_ids_am_profile_event_bindable_p_typed p vk 10 = false := by
  constructor
  · by_cases hp0 : p = 0 <;> by_cases hp1 : p = 1 <;> by_cases hp2 : p = 2 <;>
      simp [touch_proto_ids_am_profile_event_admitted_p_typed, hp0, hp1, hp2]
  · unfold touch_proto_ids_am_profile_event_bindable_p_typed
    dsimp only
    repeat' split <;> (try rfl) <;> simp

/-- T10: `AM_EV_LIFECYCLE` (19) is wire-admitted iff `profile = UI_V1 (2)` and is never view-bindable. -/
theorem t10_lifecycle_ui_v1_only_never_bindable (p vk : Int) :
    (touch_proto_ids_am_profile_event_admitted_p_typed p 19 = true ↔ p = 2) ∧
    touch_proto_ids_am_profile_event_bindable_p_typed p vk 19 = false := by
  constructor
  · by_cases hp0 : p = 0 <;> by_cases hp1 : p = 1 <;> by_cases hp2 : p = 2 <;>
      simp [touch_proto_ids_am_profile_event_admitted_p_typed, hp0, hp1, hp2]
  · unfold touch_proto_ids_am_profile_event_bindable_p_typed
    dsimp only
    repeat' split <;> (try rfl) <;> simp

/-- T11: Any bindable `(profile, view_kind, ev_kind)` implies both `view_kind` and `ev_kind` are admitted. -/
theorem t11_event_bindable_implies_view_and_event_admitted (p vk ek : Int)
    (h : touch_proto_ids_am_profile_event_bindable_p_typed p vk ek = true) :
    touch_proto_ids_am_profile_view_admitted_p_typed p vk = true ∧
    touch_proto_ids_am_profile_event_admitted_p_typed p ek = true := by
  have hvt : touch_proto_ids_am_profile_view_admitted_p_typed p vk = true := by
    cases hc : touch_proto_ids_am_profile_view_admitted_p_typed p vk
    · unfold touch_proto_ids_am_profile_event_bindable_p_typed at h
      simp only [hc, Bool.not_false, ↓reduceDIte] at h
      contradiction
    · rfl
  refine ⟨hvt, ?_⟩
  unfold touch_proto_ids_am_profile_event_bindable_p_typed at h
  simp only [hvt, Bool.not_true, Bool.false_eq_true, ↓reduceDIte] at h
  simp only [touch_proto_ids_am_profile_event_admitted_p_typed]
  split at h
  · rename_i hp0
    subst hp0
    simp only [Int.reduceEq, ↓reduceDIte, Bool.and_eq_true, decide_eq_true_eq] at h ⊢
    omega
  · split at h
    · rename_i hp1
      subst hp1
      simp only [Int.reduceEq, ↓reduceDIte, Bool.or_eq_true, Bool.and_eq_true, decide_eq_true_eq] at h ⊢
      omega
    · split at h
      · rename_i hp2
        subst hp2
        simp only [Int.reduceEq, ↓reduceDIte, Bool.or_eq_true, Bool.and_eq_true, decide_eq_true_eq] at h ⊢
        omega
      · contradiction

/-- T12: `AM_EV_NATIVE_EVENT` (18) is bindable exclusively on `AM_VIEW_NATIVE` (12) under `UI_V1` (2). -/
theorem t12_native_event_only_on_native_view (p vk : Int) :
    touch_proto_ids_am_profile_event_bindable_p_typed p vk 18 = true ↔ p = 2 ∧ vk = 12 := by
  unfold touch_proto_ids_am_profile_event_bindable_p_typed
  constructor
  · intro h
    split at h
    · contradiction
    · split at h
      · simp at h
      · split at h
        · simp at h
        · split at h
          · simp only [Bool.or_eq_true, Bool.and_eq_true, decide_eq_true_eq] at h
            omega
          · contradiction
  · rintro ⟨rfl, rfl⟩
    decide

/-- T13: Wire event admission is monotone across Legacy (0) ⊆ Wave3 (1) ⊆ UI_V1 (2). -/
theorem t13_event_admitted_monotone (ek : Int) :
    (touch_proto_ids_am_profile_event_admitted_p_typed 0 ek = true →
      touch_proto_ids_am_profile_event_admitted_p_typed 1 ek = true) ∧
    (touch_proto_ids_am_profile_event_admitted_p_typed 1 ek = true →
      touch_proto_ids_am_profile_event_admitted_p_typed 2 ek = true) := by
  simp only [touch_proto_ids_am_profile_event_admitted_p_typed, Int.reduceEq, ↓reduceDIte,
    Bool.or_eq_true, Bool.and_eq_true, decide_eq_true_eq]
  omega

/-- T14: Event bindability is monotone across Legacy (0) ⊆ Wave3 (1) ⊆ UI_V1 (2). -/
theorem t14_event_bindable_monotone (vk ek : Int) :
    (touch_proto_ids_am_profile_event_bindable_p_typed 0 vk ek = true →
      touch_proto_ids_am_profile_event_bindable_p_typed 1 vk ek = true) ∧
    (touch_proto_ids_am_profile_event_bindable_p_typed 1 vk ek = true →
      touch_proto_ids_am_profile_event_bindable_p_typed 2 vk ek = true) := by
  constructor
  · intro h
    have hv := (t11_event_bindable_implies_view_and_event_admitted 0 vk ek h).1
    have hv1 := (t3_profile_view_monotone vk).1 hv
    unfold touch_proto_ids_am_profile_event_bindable_p_typed at h ⊢
    simp only [hv, hv1, Int.reduceEq, Bool.not_true, Bool.false_eq_true, ↓reduceDIte] at h ⊢
    simp only [Bool.or_eq_true, Bool.and_eq_true, decide_eq_true_eq] at h ⊢
    omega
  · intro h
    have hv := (t11_event_bindable_implies_view_and_event_admitted 1 vk ek h).1
    have hv2 := (t3_profile_view_monotone vk).2 hv
    unfold touch_proto_ids_am_profile_event_bindable_p_typed at h ⊢
    simp only [hv, hv2, Int.reduceEq, Bool.not_true, Bool.false_eq_true, ↓reduceDIte] at h ⊢
    simp only [Bool.or_eq_true, Bool.and_eq_true, decide_eq_true_eq] at h ⊢
    omega

/-- T15: Effect admission and capability bitmasks are exact across all profiles:
    Legacy/Wave3 admit effects 1..5 (`cap_mask = 31`), UI_V1 admits effects 1..6 (`cap_mask = 63`),
    and every invalid profile rejects all effects with `cap_mask = 0`. -/
theorem t15_effect_and_cap_mask_monotone (p ef : Int) :
    (touch_proto_ids_am_profile_effect_admitted_p_typed 0 ef = true ↔ 1 ≤ ef ∧ ef ≤ 5) ∧
    (touch_proto_ids_am_profile_effect_admitted_p_typed 1 ef = true ↔ 1 ≤ ef ∧ ef ≤ 5) ∧
    (touch_proto_ids_am_profile_effect_admitted_p_typed 2 ef = true ↔ 1 ≤ ef ∧ ef ≤ 6) ∧
    (touch_proto_ids_am_profile_effect_admitted_p_typed 0 ef = true →
      touch_proto_ids_am_profile_effect_admitted_p_typed 1 ef = true) ∧
    (touch_proto_ids_am_profile_effect_admitted_p_typed 1 ef = true →
      touch_proto_ids_am_profile_effect_admitted_p_typed 2 ef = true) ∧
    touch_proto_ids_am_profile_cap_mask_typed 0 = 31 ∧
    touch_proto_ids_am_profile_cap_mask_typed 1 = 31 ∧
    touch_proto_ids_am_profile_cap_mask_typed 2 = 63 ∧
    (p < 0 ∨ p ≥ 3 →
      touch_proto_ids_am_profile_cap_mask_typed p = 0 ∧
      touch_proto_ids_am_profile_effect_admitted_p_typed p ef = false) := by
  simp only [touch_proto_ids_am_profile_effect_admitted_p_typed,
             touch_proto_ids_am_profile_cap_mask_typed]
  refine ⟨by simp, by simp, by simp, by simp, by simp; omega,
          by decide, by decide, by decide, ?_⟩
  intro hp
  have h0 : p ≠ 0 := by omega
  have h1 : p ≠ 1 := by omega
  have h2 : p ≠ 2 := by omega
  simp [h0, h1, h2]

/-- T16: `am-clamp-i64` bounds every result into `[lo, hi]` and is idempotent when `lo ≤ hi`. -/
theorem t16_clamp_i64_bounds_and_idempotent (x lo hi : Int) (h : lo ≤ hi) :
    lo ≤ touch_proto_ids_am_clamp_i64_typed x lo hi ∧
    touch_proto_ids_am_clamp_i64_typed x lo hi ≤ hi ∧
    touch_proto_ids_am_clamp_i64_typed (touch_proto_ids_am_clamp_i64_typed x lo hi) lo hi =
      touch_proto_ids_am_clamp_i64_typed x lo hi := by
  simp only [touch_proto_ids_am_clamp_i64_typed]
  split <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- T17: `am-lazy-phys-surface-q4` equals `2 * am-lazy-max-window-span-q4` and stays positive and bounded for `scale ∈ [16, 128]`. -/
theorem t17_lazy_phys_surface_double_window_span (scale : Int)
    (hlo : 16 ≤ scale) (hhi : scale ≤ 128) :
    let span := Int.fdiv (2097152 * 256) scale
    touch_proto_ids_am_lazy_max_window_span_q4 (AVal.int scale) = AVal.int span ∧
    touch_proto_ids_am_lazy_phys_surface_q4 (AVal.int scale) = AVal.int (2 * span) ∧
    4194304 ≤ span ∧ span ≤ 33554432 := by
  have hs61 : inFix61 scale := by unfold inFix61 aFxHalf; omega
  have hne : (scale == 0) = false := by simp; omega
  have hbd := fdiv_nonneg_bounds (a := 536870912) (b := scale) (by omega) (by omega)
  have hge : 4194304 ≤ Int.fdiv 536870912 scale := by
    have hm := Int.mul_fdiv_add_fmod 536870912 scale
    have hr : Int.fmod 536870912 scale < scale := Int.fmod_lt_of_pos 536870912 (by omega)
    by_cases hlt : Int.fdiv 536870912 scale ≤ 4194303
    · have hmul3 : scale * Int.fdiv 536870912 scale ≤ scale * 4194303 :=
        Int.mul_le_mul_of_nonneg_left hlt (by omega)
      omega
    · omega
  have hle : Int.fdiv 536870912 scale ≤ 33554432 := by
    by_cases hgt : 33554433 ≤ Int.fdiv 536870912 scale
    · have hmul2 : Int.fdiv 536870912 scale * 16 ≤ Int.fdiv 536870912 scale * scale :=
        Int.mul_le_mul_of_nonneg_left hlo hbd.1
      omega
    · omega
  have hsp61 : inFix61 (Int.fdiv 536870912 scale) := by unfold inFix61 aFxHalf; omega
  have h2sp61 : inFix61 (2 * Int.fdiv 536870912 scale) := by unfold inFix61 aFxHalf; omega
  have hspan_eq : touch_proto_ids_am_lazy_max_window_span_q4 (AVal.int scale) =
      AVal.int (Int.fdiv 536870912 scale) := by
    have hns : ¬ (scale ≤ 0) := by omega
    unfold touch_proto_ids_am_lazy_max_window_span_q4
    rw [aIn61_int_of_inFix61 hs61]
    simp only [aGuard_true, aLe, aBool, aTrue, aTruth, hns, decide_false, aMul, aDiv, hne,
               Bool.false_eq_true, ↓reduceIte]
    exact aRet61_int_of_inFix61 hsp61
  have hphys_eq : touch_proto_ids_am_lazy_phys_surface_q4 (AVal.int scale) =
      AVal.int (2 * Int.fdiv 536870912 scale) := by
    unfold touch_proto_ids_am_lazy_phys_surface_q4
    rw [aIn61_int_of_inFix61 hs61, hspan_eq]
    simp only [aGuard_true, aMul]
    exact aRet61_int_of_inFix61 h2sp61
  exact ⟨hspan_eq, hphys_eq, hge, hle⟩

/-- T18: `am-lazy-max-rows` returns an integer in `[64, 256]` for all valid `scale ∈ [16, 128]` and `item_h ∈ [16, 65536]`. -/
theorem t18_lazy_max_rows_bounded (scale item_h : Int)
    (hs0 : 16 ≤ scale) (hs1 : scale ≤ 128) (hh0 : 16 ≤ item_h) (hh1 : item_h ≤ 65536) :
    ∃ r : Int, touch_proto_ids_am_lazy_max_rows (AVal.int scale) (AVal.int item_h) = AVal.int r ∧
      64 ≤ r ∧ r ≤ 256 := by
  have hs61 : inFix61 scale := by unfold inFix61 aFxHalf; omega
  have hh61 : inFix61 item_h := by unfold inFix61 aFxHalf; omega
  have h17 := t17_lazy_phys_surface_double_window_span scale hs0 hs1
  have hne : (item_h == 0) = false := by simp; omega
  have hbd := fdiv_nonneg_bounds (a := Int.fdiv (2097152 * 256) scale) (b := item_h) (by omega) (by omega)
  have hge64 : 64 ≤ Int.fdiv (Int.fdiv (2097152 * 256) scale) item_h := by
    by_cases hlt : Int.fdiv (Int.fdiv (2097152 * 256) scale) item_h < 64
    · have hle63 : Int.fdiv (Int.fdiv (2097152 * 256) scale) item_h ≤ 63 := by omega
      have hmul : item_h * Int.fdiv (Int.fdiv (2097152 * 256) scale) item_h ≤ item_h * 63 :=
        Int.mul_le_mul_of_nonneg_left hle63 (by omega)
      have hrem := Int.mul_fdiv_add_fmod (Int.fdiv (2097152 * 256) scale) item_h
      have hpos : 0 < item_h := by omega
      have hlt_r : Int.fmod (Int.fdiv (2097152 * 256) scale) item_h < item_h :=
        Int.fmod_lt_of_pos (Int.fdiv (2097152 * 256) scale) hpos
      omega
    · omega
  have hq61 : inFix61 (Int.fdiv (Int.fdiv (2097152 * 256) scale) item_h) := by unfold inFix61 aFxHalf; omega
  have h256 : inFix61 256 := by unfold inFix61 aFxHalf; omega
  have hnh : ¬ (item_h ≤ 0) := by omega
  unfold touch_proto_ids_am_lazy_max_rows
  rw [aIn61_int_of_inFix61 hs61, aIn61_int_of_inFix61 hh61, h17.1]
  simp only [aGuard_true, aLe, aDiv, hne, hnh, decide_false, Bool.false_eq_true, ↓reduceIte, aGt, aLt, aBool, aTrue, aTruth]
  by_cases hgt : Int.fdiv (Int.fdiv (2097152 * 256) scale) item_h > 256
  · refine ⟨256, ?_, by omega, by omega⟩
    simp only [hgt, decide_true, ↓reduceIte, aRet61_int_of_inFix61 h256]
  · refine ⟨Int.fdiv (Int.fdiv (2097152 * 256) scale) item_h, ?_, hge64, by omega⟩
    have hlt0 : ¬ (Int.fdiv (Int.fdiv (2097152 * 256) scale) item_h < 0) := by omega
    simp only [hgt, hlt0, decide_false, Bool.false_eq_true, ↓reduceIte, aRet61_int_of_inFix61 hq61]

/-- T19: `am-lazy-worst-vis-rows` returns an integer in `[0, total]` whenever `0 ≤ total`, `item_h ≥ 16`, and `vp` is bounded. -/
theorem t19_lazy_worst_vis_rows_bounded (total vp item_h : Int)
    (ht0 : 0 ≤ total) (ht1 : total ≤ 1000000) (hv0 : -1000000 ≤ vp) (hv1 : vp ≤ 536870911)
    (hh0 : 16 ≤ item_h) (hh1 : item_h ≤ 65536) :
    ∃ w : Int, touch_proto_ids_am_lazy_worst_vis_rows (AVal.int total) (AVal.int vp) (AVal.int item_h) = AVal.int w ∧
      0 ≤ w ∧ w ≤ total := by
  have ht61 : inFix61 total := by unfold inFix61 aFxHalf; omega
  have hv61 : inFix61 vp := by unfold inFix61 aFxHalf; omega
  have hh61 : inFix61 item_h := by unfold inFix61 aFxHalf; omega
  have h061 : inFix61 0 := by unfold inFix61 aFxHalf; omega
  have hne : (item_h == 0) = false := by simp; omega
  unfold touch_proto_ids_am_lazy_worst_vis_rows
  rw [aIn61_int_of_inFix61 ht61, aIn61_int_of_inFix61 hv61, aIn61_int_of_inFix61 hh61]
  simp only [aGuard_true, aLe, aSub, aDiv, aAdd, aGt, aBool, aTrue, hne, Bool.false_eq_true, ↓reduceIte]
  by_cases htz : total ≤ 0
  · refine ⟨0, ?_, by omega, by omega⟩
    simp only [htz, decide_true, ↓reduceIte, aTruth, aRet61_int_of_inFix61 h061]
  · by_cases hvz : vp ≤ 0
    · refine ⟨0, ?_, by omega, by omega⟩
      simp only [htz, hvz, decide_false, decide_true, Bool.false_eq_true, ↓reduceIte, aTruth, aRet61_int_of_inFix61 h061]
    · have hbd := fdiv_nonneg_bounds (a := vp - 1) (b := item_h) (by omega) (by omega)
      have hw61 : inFix61 (Int.fdiv (vp - 1) item_h + 2) := by unfold inFix61 aFxHalf; omega
      have hnh : ¬ (item_h ≤ 0) := by omega
      simp only [htz, hvz, hnh, decide_false, Bool.false_eq_true, ↓reduceIte, aTruth]
      by_cases hgt : Int.fdiv (vp - 1) item_h + 2 > total
      · refine ⟨total, ?_, ht0, by omega⟩
        simp only [hgt, decide_true, ↓reduceIte, aRet61_int_of_inFix61 ht61]
      · refine ⟨Int.fdiv (vp - 1) item_h + 2, ?_, by omega, by omega⟩
        simp only [hgt, decide_false, Bool.false_eq_true, ↓reduceIte, aRet61_int_of_inFix61 hw61]

/-- T20: `am-lazy-logical-base-q4` returns `0` whenever content fits in `s_phys`, and otherwise
    guarantees `0 ≤ b ∧ b + s_phys ≤ content_h` (no physical-surface overshoot). -/
theorem t20_lazy_logical_base_bounded (orig span content_h scale : Int)
    (ho0 : 0 ≤ orig) (ho1 : orig ≤ 100000000000)
    (hsp0 : 0 ≤ span) (hsp1 : span ≤ 536870911)
    (hc0 : 0 ≤ content_h) (hc1 : content_h ≤ 100000000000)
    (hs0 : 16 ≤ scale) (hs1 : scale ≤ 128) :
    let s_phys := 2 * Int.fdiv (2097152 * 256) scale
    ∃ b : Int,
      touch_proto_ids_am_lazy_logical_base_q4 (AVal.int orig) (AVal.int span) (AVal.int content_h) (AVal.int scale) = AVal.int b ∧
      0 ≤ b ∧ b ≤ content_h ∧
      (content_h ≤ s_phys → b = 0) ∧
      (content_h > s_phys → b + s_phys ≤ content_h) := by
  have ho61 : inFix61 orig := by unfold inFix61 aFxHalf; omega
  have hsp61 : inFix61 span := by unfold inFix61 aFxHalf; omega
  have hc61 : inFix61 content_h := by unfold inFix61 aFxHalf; omega
  have hs61 : inFix61 scale := by unfold inFix61 aFxHalf; omega
  have h061 : inFix61 0 := by unfold inFix61 aFxHalf; omega
  have h17 := t17_lazy_phys_surface_double_window_span scale hs0 hs1
  let sp := 2 * Int.fdiv (2097152 * 256) scale
  unfold touch_proto_ids_am_lazy_logical_base_q4
  rw [aIn61_int_of_inFix61 ho61, aIn61_int_of_inFix61 hsp61, aIn61_int_of_inFix61 hc61,
      aIn61_int_of_inFix61 hs61, h17.2.1]
  simp only [aGuard_true, aLe, aSub, aDiv, aBool, aTrue, aTruth, show ((2 : Int) == 0) = false from rfl,
    Bool.false_eq_true, ↓reduceIte]
  by_cases hfit : content_h ≤ 2 * Int.fdiv (2097152 * 256) scale
  · refine ⟨0, ?_, by omega, hc0, fun _ => rfl, fun hgt => by omega⟩
    simp only [hfit, decide_true, ↓reduceIte, aRet61_int_of_inFix61 h061]
  · simp only [hfit, decide_false, Bool.false_eq_true, ↓reduceIte]
    have hmb61 : inFix61 (content_h - sp) := by unfold inFix61 aFxHalf; omega
    have hhalf_lo : -536870912 ≤ Int.fdiv (sp - span) 2 := by
      have hm := Int.mul_fdiv_add_fmod (sp - span) 2
      have hr : Int.fmod (sp - span) 2 < 2 := Int.fmod_lt_of_pos (sp - span) (by omega)
      omega
    have hhalf_hi : Int.fdiv (sp - span) 2 ≤ sp := by
      have hm := Int.mul_fdiv_add_fmod (sp - span) 2
      have hr : 0 ≤ Int.fmod (sp - span) 2 := Int.fmod_nonneg_of_pos (sp - span) (by omega)
      omega
    have hid61 : inFix61 (orig - Int.fdiv (sp - span) 2) := by unfold inFix61 aFxHalf; omega
    rw [aval_clamp_int hid61 h061 hmb61]
    have hcl := t16_clamp_i64_bounds_and_idempotent (orig - Int.fdiv (sp - span) 2) 0 (content_h - sp) (by omega)
    have hcl_lo := hcl.1
    have hcl_hi := hcl.2.1
    have hb61 : inFix61 (touch_proto_ids_am_clamp_i64_typed (orig - Int.fdiv (sp - span) 2) 0 (content_h - sp)) := by
      unfold inFix61 aFxHalf; omega
    refine ⟨touch_proto_ids_am_clamp_i64_typed (orig - Int.fdiv (sp - span) 2) 0 (content_h - sp),
      aRet61_int_of_inFix61 hb61, hcl_lo, by omega, fun hle => hle.elim, fun _ => by omega⟩

/-- T21: `am-lazy-is-viewport-covered` is exact and two-sided: it rejects any out-of-bounds scroll
    offset, and for every in-bounds non-empty viewport `[y, y + fh] ⊆ [0, ch]` returns `true` iff
    BOTH the physical surface and materialized window fully cover `[y, y + fh]`. -/
theorem t21_lazy_viewport_covered_rejects_oob (y ch fh lb sp wo ws : Int) :
    ((y < 0 ∨ (ch ≥ fh ∧ y > ch - fh) ∨ (ch < fh ∧ y > 0)) →
      touch_proto_ids_am_lazy_is_viewport_covered_typed y ch fh lb sp wo ws = false) ∧
    (0 ≤ y ∧ 0 < fh ∧ y + fh ≤ ch →
      (touch_proto_ids_am_lazy_is_viewport_covered_typed y ch fh lb sp wo ws = true ↔
        (ch ≤ sp ∨ (lb ≤ y ∧ y + fh ≤ lb + sp)) ∧
        (wo ≤ y ∧ y + fh ≤ wo + ws))) := by
  constructor
  · intro hoob
    unfold touch_proto_ids_am_lazy_is_viewport_covered_typed
    dsimp only
    split <;> split <;>
      simp only [Bool.or_eq_true, decide_eq_true_eq] at * <;>
      (try rfl) <;> omega
  · rintro ⟨hy0, hfh, hyfh⟩
    unfold touch_proto_ids_am_lazy_is_viewport_covered_typed
    have hms : ¬ (ch - fh < 0) := by omega
    have hnot_oob : ((decide (y < 0)) || (decide (y > ch - fh))) = false := by simp; omega
    have hns : touch_proto_ids_am_clamp_i64_typed y 0 ch = y := by
      simp only [touch_proto_ids_am_clamp_i64_typed]; split <;> (try split) <;> omega
    have hne : touch_proto_ids_am_clamp_i64_typed (y + fh) 0 ch = y + fh := by
      simp only [touch_proto_ids_am_clamp_i64_typed]; split <;> (try split) <;> omega
    have hnonempty : ¬ (y ≥ y + fh) := by omega
    dsimp only
    simp only [hms, hnot_oob, hns, hne, hnonempty, Bool.false_eq_true, ↓reduceDIte,
               Bool.and_eq_true, Bool.or_eq_true, decide_eq_true_eq]

-- ===========================================================================
-- Part 2: ARMv8-A A64 Machine-Code Encoders (aot_arm64_enc.aln)
-- ===========================================================================

/-- T22: `cc-invert` is a fixed-point-free involution on all 16 ARM64 condition codes `0..15`,
    and maps the 14 architectural conditional-branch/CSET codes `[0, 14)` into `[0, 14)`. -/
theorem t22_cc_invert_involutive (cc : Int) (h0 : 0 ≤ cc) (h1 : cc < 16) :
    touch_aot_arm64_enc_cc_invert_typed (touch_aot_arm64_enc_cc_invert_typed cc) = cc ∧
    touch_aot_arm64_enc_cc_invert_typed cc ≠ cc ∧
    0 ≤ touch_aot_arm64_enc_cc_invert_typed cc ∧
    touch_aot_arm64_enc_cc_invert_typed cc < 16 ∧
    (cc < 14 → touch_aot_arm64_enc_cc_invert_typed cc < 14) := by
  have hnat : cc.toNat < 16 := by omega
  have hcc : cc = (cc.toNat : Int) := by omega
  rw [hcc]
  generalize cc.toNat = k at hnat
  have hfin : ∀ i : Fin 16,
      touch_aot_arm64_enc_cc_invert_typed (touch_aot_arm64_enc_cc_invert_typed (i.val : Int)) = (i.val : Int) ∧
      touch_aot_arm64_enc_cc_invert_typed (i.val : Int) ≠ (i.val : Int) ∧
      0 ≤ touch_aot_arm64_enc_cc_invert_typed (i.val : Int) ∧
      touch_aot_arm64_enc_cc_invert_typed (i.val : Int) < 16 ∧
      ((i.val : Int) < 14 → touch_aot_arm64_enc_cc_invert_typed (i.val : Int) < 14) := by
    decide
  exact hfin ⟨k, hnat⟩

/-- T23: `ins-add-imm`, `ins-sub-imm`, `ins-adds-imm`, `ins-subs-imm` produce exact 32-bit words with pairwise-distinct opcodes and explicit field injectivity on `(rd, rn, imm12)`. -/
theorem t23_ins_add_sub_imm_u32_and_distinct (rd rn imm12 rd' rn' imm12' : Nat)
    (hrd : rd < 32) (hrn : rn < 32) (himm : imm12 < 4096)
    (hrd' : rd' < 32) (hrn' : rn' < 32) (himm' : imm12' < 4096) :
    let w_add  := touch_aot_arm64_enc_ins_add_imm_typed (rd : Int) (rn : Int) (imm12 : Int)
    let w_sub  := touch_aot_arm64_enc_ins_sub_imm_typed (rd : Int) (rn : Int) (imm12 : Int)
    let w_adds := touch_aot_arm64_enc_ins_adds_imm_typed (rd : Int) (rn : Int) (imm12 : Int)
    let w_subs := touch_aot_arm64_enc_ins_subs_imm_typed (rd : Int) (rn : Int) (imm12 : Int)
    w_add  = ((2432696320 + imm12 * 1024 + rn * 32 + rd : Nat) : Int) ∧
    w_sub  = ((3506438144 + imm12 * 1024 + rn * 32 + rd : Nat) : Int) ∧
    w_adds = ((2969567232 + imm12 * 1024 + rn * 32 + rd : Nat) : Int) ∧
    w_subs = ((4043309056 + imm12 * 1024 + rn * 32 + rd : Nat) : Int) ∧
    0 ≤ w_add ∧ w_add < 4294967296 ∧
    0 ≤ w_sub ∧ w_sub < 4294967296 ∧
    0 ≤ w_adds ∧ w_adds < 4294967296 ∧
    0 ≤ w_subs ∧ w_subs < 4294967296 ∧
    w_add ≠ w_sub ∧ w_add ≠ w_adds ∧ w_add ≠ w_subs ∧
    w_sub ≠ w_adds ∧ w_sub ≠ w_subs ∧ w_adds ≠ w_subs ∧
    (w_add = touch_aot_arm64_enc_ins_add_imm_typed (rd' : Int) (rn' : Int) (imm12' : Int) →
      rd = rd' ∧ rn = rn' ∧ imm12 = imm12') ∧
    (w_sub = touch_aot_arm64_enc_ins_sub_imm_typed (rd' : Int) (rn' : Int) (imm12' : Int) →
      rd = rd' ∧ rn = rn' ∧ imm12 = imm12') ∧
    (w_adds = touch_aot_arm64_enc_ins_adds_imm_typed (rd' : Int) (rn' : Int) (imm12' : Int) →
      rd = rd' ∧ rn = rn' ∧ imm12 = imm12') ∧
    (w_subs = touch_aot_arm64_enc_ins_subs_imm_typed (rd' : Int) (rn' : Int) (imm12' : Int) →
      rd = rd' ∧ rn = rn' ∧ imm12 = imm12') := by
  have hexact : ∀ a b c : Nat, a < 32 → b < 32 → c < 4096 →
      touch_aot_arm64_enc_ins_add_imm_typed (a : Int) (b : Int) (c : Int) = ((2432696320 + c * 1024 + b * 32 + a : Nat) : Int) ∧
      touch_aot_arm64_enc_ins_sub_imm_typed (a : Int) (b : Int) (c : Int) = ((3506438144 + c * 1024 + b * 32 + a : Nat) : Int) ∧
      touch_aot_arm64_enc_ins_adds_imm_typed (a : Int) (b : Int) (c : Int) = ((2969567232 + c * 1024 + b * 32 + a : Nat) : Int) ∧
      touch_aot_arm64_enc_ins_subs_imm_typed (a : Int) (b : Int) (c : Int) = ((4043309056 + c * 1024 + b * 32 + a : Nat) : Int) := by
    intro a b c ha hb hc
    have hm : (c &&& 4095) = c := by
      rw [show (4095 : Nat) = 2 ^ 12 - 1 from rfl, Nat.and_two_pow_sub_one_eq_mod]
      exact Nat.mod_eq_of_lt hc
    have h1 : aFxAndInt (c : Int) 4095 = (c : Int) := by
      rw [show (4095 : Int) = ((4095 : Nat) : Int) from rfl, aFxAndInt_nat (by omega) (by omega), hm]
    have h2 : aFxShlInt (c : Int) 10 = ((c * 1024 : Nat) : Int) :=
      aFxShlInt_nat (s := 10) (by omega) (by omega)
    have h3 : aFxShlInt (b : Int) 5 = ((b * 32 : Nat) : Int) :=
      aFxShlInt_nat (s := 5) (by omega) (by omega)
    have h4 : aFxOrInt ((b * 32 : Nat) : Int) (a : Int) = ((b * 32 + a : Nat) : Int) := by
      rw [aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 5) ha)
    have h5 : aFxOrInt ((c * 1024 : Nat) : Int) ((b * 32 + a : Nat) : Int) =
        ((c * 1024 + (b * 32 + a) : Nat) : Int) := by
      rw [aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 10) (by omega))
    have hadd : aFxOrInt 2432696320 ((c * 1024 + (b * 32 + a) : Nat) : Int) =
        ((2432696320 + (c * 1024 + (b * 32 + a)) : Nat) : Int) := by
      rw [show (2432696320 : Int) = ((580 * 2 ^ 22 : Nat) : Int) from by omega, aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 22) (by omega))
    have hsub : aFxOrInt 3506438144 ((c * 1024 + (b * 32 + a) : Nat) : Int) =
        ((3506438144 + (c * 1024 + (b * 32 + a)) : Nat) : Int) := by
      rw [show (3506438144 : Int) = ((836 * 2 ^ 22 : Nat) : Int) from by omega, aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 22) (by omega))
    have hadds : aFxOrInt 2969567232 ((c * 1024 + (b * 32 + a) : Nat) : Int) =
        ((2969567232 + (c * 1024 + (b * 32 + a)) : Nat) : Int) := by
      rw [show (2969567232 : Int) = ((708 * 2 ^ 22 : Nat) : Int) from by omega, aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 22) (by omega))
    have hsubs : aFxOrInt 4043309056 ((c * 1024 + (b * 32 + a) : Nat) : Int) =
        ((4043309056 + (c * 1024 + (b * 32 + a)) : Nat) : Int) := by
      rw [show (4043309056 : Int) = ((964 * 2 ^ 22 : Nat) : Int) from by omega, aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 22) (by omega))
    simp only [touch_aot_arm64_enc_ins_add_imm_typed, touch_aot_arm64_enc_ins_sub_imm_typed,
      touch_aot_arm64_enc_ins_adds_imm_typed, touch_aot_arm64_enc_ins_subs_imm_typed,
      h1, h2, h3, h4, h5, hadd, hsub, hadds, hsubs]
    omega
  have h1 := hexact rd rn imm12 hrd hrn himm
  have h2 := hexact rd' rn' imm12' hrd' hrn' himm'
  rcases h1 with ⟨ha1, hs1, had1, hsu1⟩
  rcases h2 with ⟨ha2, hs2, had2, hsu2⟩
  refine ⟨ha1, hs1, had1, hsu1, by omega, by omega, by omega, by omega, by omega, by omega,
          by omega, by omega, by omega, by omega, by omega, by omega, by omega, by omega, ?_, ?_, ?_, ?_⟩
  · intro heq; rw [ha1, ha2] at heq; omega
  · intro heq; rw [hs1, hs2] at heq; omega
  · intro heq; rw [had1, had2] at heq; omega
  · intro heq; rw [hsu1, hsu2] at heq; omega

/-- T24: `ins-cmp-imm` and `ins-cmn-imm` match `ins-subs-imm`/`ins-adds-imm` with `Rd = XZR (31)` and never collide. -/
theorem t24_ins_cmp_cmn_imm_rd_xzr_and_distinct (rn imm12 : Nat)
    (hrn : rn < 32) (himm : imm12 < 4096) :
    touch_aot_arm64_enc_ins_cmp_imm_typed (rn : Int) (imm12 : Int) =
      touch_aot_arm64_enc_ins_subs_imm_typed 31 (rn : Int) (imm12 : Int) ∧
    touch_aot_arm64_enc_ins_cmn_imm_typed (rn : Int) (imm12 : Int) =
      touch_aot_arm64_enc_ins_adds_imm_typed 31 (rn : Int) (imm12 : Int) ∧
    touch_aot_arm64_enc_ins_cmp_imm_typed (rn : Int) (imm12 : Int) ≠
      touch_aot_arm64_enc_ins_cmn_imm_typed (rn : Int) (imm12 : Int) := by
  have hm : (imm12 &&& 4095) = imm12 := by
    rw [show (4095 : Nat) = 2 ^ 12 - 1 from rfl, Nat.and_two_pow_sub_one_eq_mod]
    exact Nat.mod_eq_of_lt himm
  have h1 : aFxAndInt (imm12 : Int) 4095 = (imm12 : Int) := by
    rw [show (4095 : Int) = ((4095 : Nat) : Int) from rfl, aFxAndInt_nat (by omega) (by omega), hm]
  have h2 : aFxShlInt (imm12 : Int) 10 = ((imm12 * 1024 : Nat) : Int) :=
    aFxShlInt_nat (s := 10) (by omega) (by omega)
  have h3 : aFxShlInt (rn : Int) 5 = ((rn * 32 : Nat) : Int) :=
    aFxShlInt_nat (s := 5) (by omega) (by omega)
  have h4 : aFxOrInt ((imm12 * 1024 : Nat) : Int) ((rn * 32 : Nat) : Int) =
      ((imm12 * 1024 + rn * 32 : Nat) : Int) := by
    rw [aFxOrInt_nat (by omega) (by omega)]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 10) (by omega))
  have hcmp : aFxOrInt 4043309087 ((imm12 * 1024 + rn * 32 : Nat) : Int) =
      ((4043309056 + imm12 * 1024 + rn * 32 + 31 : Nat) : Int) := by
    rw [show (4043309087 : Int) = ((4043309056 + 31 : Nat) : Int) from rfl, aFxOrInt_nat (by omega) (by omega)]
    apply congrArg (fun n : Nat => (n : Int))
    have hlo : ((imm12 * 32 + rn) * 32) &&& 31 = 0 := nat_and_pow2_mul_zero (k := 5) (by omega)
    have hlo2 : (imm12 * 1024 + rn * 32) &&& 31 = 0 := by
      have hmul : (imm12 * 32 + rn) * 32 = imm12 * 1024 + rn * 32 := by omega
      rwa [hmul] at hlo
    have hhi : (964 * 2 ^ 22) &&& (imm12 * 1024 + rn * 32) = 0 := nat_and_pow2_mul_zero (k := 22) (by omega)
    have hhi31 : (964 * 2 ^ 22) &&& 31 = 0 := nat_and_pow2_mul_zero (k := 22) (by omega)
    have hdisj : (4043309056 + 31) &&& (imm12 * 1024 + rn * 32) = 0 := by
      have hsplit : 4043309056 + 31 = (964 * 2 ^ 22) ||| 31 := (nat_or_add_of_and_zero _ _ hhi31).symm
      rw [hsplit, Nat.and_or_distrib_right, hhi, Nat.zero_or, Nat.and_comm, hlo2]
    rw [nat_or_add_of_and_zero _ _ hdisj]; omega
  have hcmn : aFxOrInt 2969567263 ((imm12 * 1024 + rn * 32 : Nat) : Int) =
      ((2969567232 + imm12 * 1024 + rn * 32 + 31 : Nat) : Int) := by
    rw [show (2969567263 : Int) = ((2969567232 + 31 : Nat) : Int) from rfl, aFxOrInt_nat (by omega) (by omega)]
    apply congrArg (fun n : Nat => (n : Int))
    have hlo : ((imm12 * 32 + rn) * 32) &&& 31 = 0 := nat_and_pow2_mul_zero (k := 5) (by omega)
    have hlo2 : (imm12 * 1024 + rn * 32) &&& 31 = 0 := by
      have hmul : (imm12 * 32 + rn) * 32 = imm12 * 1024 + rn * 32 := by omega
      rwa [hmul] at hlo
    have hhi : (708 * 2 ^ 22) &&& (imm12 * 1024 + rn * 32) = 0 := nat_and_pow2_mul_zero (k := 22) (by omega)
    have hhi31 : (708 * 2 ^ 22) &&& 31 = 0 := nat_and_pow2_mul_zero (k := 22) (by omega)
    have hdisj : (2969567232 + 31) &&& (imm12 * 1024 + rn * 32) = 0 := by
      have hsplit : 2969567232 + 31 = (708 * 2 ^ 22) ||| 31 := (nat_or_add_of_and_zero _ _ hhi31).symm
      rw [hsplit, Nat.and_or_distrib_right, hhi, Nat.zero_or, Nat.and_comm, hlo2]
    rw [nat_or_add_of_and_zero _ _ hdisj]; omega
  have h23 := t23_ins_add_sub_imm_u32_and_distinct 31 rn imm12 31 rn imm12 (by omega) hrn himm (by omega) hrn himm
  simp only [touch_aot_arm64_enc_ins_cmp_imm_typed, touch_aot_arm64_enc_ins_cmn_imm_typed,
    h1, h2, h3, h4, hcmp, hcmn]
  rw [show (31 : Int) = ((31 : Nat) : Int) from rfl, h23.2.2.1, h23.2.2.2.1]
  omega

/-- T25: `ins-movz`, `ins-movn`, `ins-movk` produce exact 32-bit words with pairwise-disjoint opcodes and explicit field injectivity on `(rd, imm16, hw)`. -/
theorem t25_ins_movz_movn_movk_u32_and_disjoint (rd imm16 hw rd' imm16' hw' : Nat)
    (hrd : rd < 32) (himm : imm16 < 65536) (hhw : hw < 4)
    (hrd' : rd' < 32) (himm' : imm16' < 65536) (hhw' : hw' < 4) :
    let wz := touch_aot_arm64_enc_ins_movz_typed (rd : Int) (imm16 : Int) (hw : Int)
    let wn := touch_aot_arm64_enc_ins_movn_typed (rd : Int) (imm16 : Int) (hw : Int)
    let wk := touch_aot_arm64_enc_ins_movk_typed (rd : Int) (imm16 : Int) (hw : Int)
    wz = ((3531603968 + hw * 2097152 + imm16 * 32 + rd : Nat) : Int) ∧
    wn = ((2457862144 + hw * 2097152 + imm16 * 32 + rd : Nat) : Int) ∧
    wk = ((4068474880 + hw * 2097152 + imm16 * 32 + rd : Nat) : Int) ∧
    0 ≤ wz ∧ wz < 4294967296 ∧
    0 ≤ wn ∧ wn < 4294967296 ∧
    0 ≤ wk ∧ wk < 4294967296 ∧
    wz ≠ wn ∧ wz ≠ wk ∧ wn ≠ wk ∧
    (wz = touch_aot_arm64_enc_ins_movz_typed (rd' : Int) (imm16' : Int) (hw' : Int) →
      rd = rd' ∧ imm16 = imm16' ∧ hw = hw') ∧
    (wn = touch_aot_arm64_enc_ins_movn_typed (rd' : Int) (imm16' : Int) (hw' : Int) →
      rd = rd' ∧ imm16 = imm16' ∧ hw = hw') ∧
    (wk = touch_aot_arm64_enc_ins_movk_typed (rd' : Int) (imm16' : Int) (hw' : Int) →
      rd = rd' ∧ imm16 = imm16' ∧ hw = hw') := by
  have hexact : ∀ a b c : Nat, a < 32 → b < 65536 → c < 4 →
      touch_aot_arm64_enc_ins_movz_typed (a : Int) (b : Int) (c : Int) = ((3531603968 + c * 2097152 + b * 32 + a : Nat) : Int) ∧
      touch_aot_arm64_enc_ins_movn_typed (a : Int) (b : Int) (c : Int) = ((2457862144 + c * 2097152 + b * 32 + a : Nat) : Int) ∧
      touch_aot_arm64_enc_ins_movk_typed (a : Int) (b : Int) (c : Int) = ((4068474880 + c * 2097152 + b * 32 + a : Nat) : Int) := by
    intro a b c ha hb hc
    have hm : (b &&& 65535) = b := by
      rw [show (65535 : Nat) = 2 ^ 16 - 1 from rfl, Nat.and_two_pow_sub_one_eq_mod]
      exact Nat.mod_eq_of_lt hb
    have h1 : aFxAndInt (b : Int) 65535 = (b : Int) := by
      rw [show (65535 : Int) = ((65535 : Nat) : Int) from rfl, aFxAndInt_nat (by omega) (by omega), hm]
    have h2 : aFxShlInt (b : Int) 5 = ((b * 32 : Nat) : Int) :=
      aFxShlInt_nat_mul (s := 5) (p := 32) (by omega) rfl (by omega)
    have h3 : aFxShlInt (c : Int) 21 = ((c * 2097152 : Nat) : Int) :=
      aFxShlInt_nat_mul (s := 21) (p := 2097152) (by decide) pow2_21
        (Nat.lt_of_le_of_lt (Nat.mul_le_mul_right 2097152 (Nat.le_of_lt_succ hc)) (by decide))
    have h4 : aFxOrInt ((b * 32 : Nat) : Int) (a : Int) = ((b * 32 + a : Nat) : Int) := by
      rw [aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 5) ha)
    have hlt21v : b * 32 + a < 2097152 := by omega
    have hlt21 : b * 32 + a < 2 ^ 21 := by rw [pow2_21]; exact hlt21v
    have h5 : aFxOrInt ((c * 2097152 : Nat) : Int) ((b * 32 + a : Nat) : Int) =
        ((c * 2097152 + (b * 32 + a) : Nat) : Int) := by
      have hc21 : c * 2097152 < 4294967296 :=
        Nat.lt_of_le_of_lt (Nat.mul_le_mul_right 2097152 (Nat.le_of_lt_succ hc)) (by decide)
      rw [aFxOrInt_nat hc21 (Nat.lt_trans hlt21v (by decide))]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_base_add (a := c) (k := 21) (by rw [pow2_21]) hlt21)
    have hlt23v : c * 2097152 + (b * 32 + a) < 8388608 := by
      have hcle : c * 2097152 ≤ 3 * 2097152 := Nat.mul_le_mul_right 2097152 (Nat.le_of_lt_succ hc)
      have hsum := Nat.add_le_add hcle (Nat.le_of_lt_succ hlt21v)
      exact Nat.lt_of_le_of_lt hsum (by decide)
    have hlt23 : c * 2097152 + (b * 32 + a) < 2 ^ 23 := by rw [pow2_23]; exact hlt23v
    have hlt32 : c * 2097152 + (b * 32 + a) < 4294967296 := Nat.lt_trans hlt23v (by decide)
    have hz : aFxOrInt 3531603968 ((c * 2097152 + (b * 32 + a) : Nat) : Int) =
        ((3531603968 + (c * 2097152 + (b * 32 + a)) : Nat) : Int) :=
      aFxOrInt_base_add (a := 421) (base := 3531603968) (k := 23) (by rw [pow2_23]) (by decide) hlt23 hlt32
    have hn : aFxOrInt 2457862144 ((c * 2097152 + (b * 32 + a) : Nat) : Int) =
        ((2457862144 + (c * 2097152 + (b * 32 + a)) : Nat) : Int) :=
      aFxOrInt_base_add (a := 293) (base := 2457862144) (k := 23) (by rw [pow2_23]) (by decide) hlt23 hlt32
    have hk : aFxOrInt 4068474880 ((c * 2097152 + (b * 32 + a) : Nat) : Int) =
        ((4068474880 + (c * 2097152 + (b * 32 + a)) : Nat) : Int) :=
      aFxOrInt_base_add (a := 485) (base := 4068474880) (k := 23) (by rw [pow2_23]) (by decide) hlt23 hlt32
    simp only [touch_aot_arm64_enc_ins_movz_typed, touch_aot_arm64_enc_ins_movn_typed,
      touch_aot_arm64_enc_ins_movk_typed, h1, h2, h3, h4, h5, hz, hn, hk]
    clear hm h1 h2 h3 h4 h5 hlt23 hlt32 hz hn hk
    omega
  rcases hexact rd imm16 hw hrd himm hhw with ⟨hz1, hn1, hk1⟩
  rcases hexact rd' imm16' hw' hrd' himm' hhw' with ⟨hz2, hn2, hk2⟩
  refine ⟨hz1, hn1, hk1, by omega, by omega, by omega, by omega, by omega, by omega,
          by omega, by omega, by omega, ?_, ?_, ?_⟩
  · intro heq; rw [hz1, hz2] at heq; omega
  · intro heq; rw [hn1, hn2] at heq; omega
  · intro heq; rw [hk1, hk2] at heq; omega

/-- T26: `ins-b`, `ins-bl`, and `ins-bcond` produce exact masked 32-bit branch encodings with pairwise-disjoint opcodes and ARMv8-A bit 4 = 0 on `B.cond`. -/
theorem t26_ins_b_bl_bcond_u32_and_disjoint (simm26 simm19 cc : Int) :
    let wb := touch_aot_arm64_enc_ins_b_typed simm26
    let wbl := touch_aot_arm64_enc_ins_bl_typed simm26
    let wbc := touch_aot_arm64_enc_ins_bcond_typed cc simm19
    let m26 := aFxAndInt simm26 67108863
    let m19 := aFxAndInt simm19 524287
    let m4  := aFxAndInt cc 15
    wb  = 335544320 + m26 ∧
    wbl = 2483027968 + m26 ∧
    wbc = 1409286144 + m19 * 32 + m4 ∧
    (wbc / 16) % 2 = 0 ∧
    335544320 ≤ wb ∧ wb < 402653184 ∧
    2483027968 ≤ wbl ∧ wbl < 2550136832 ∧
    1409286144 ≤ wbc ∧ wbc < 1426063360 ∧
    wb ≠ wbl ∧ wb ≠ wbc ∧ wbl ≠ wbc := by
  have hm26 := aFxAndInt_mask_lt (x := simm26) (m := 67108863) (by omega) (by omega)
  have hm19 := aFxAndInt_mask_lt (x := simm19) (m := 524287) (by omega) (by omega)
  have hm4  := aFxAndInt_mask_lt (x := cc) (m := 15) (by omega) (by omega)
  generalize ha26 : aFxAndInt simm26 67108863 = a26 at hm26
  generalize ha19 : aFxAndInt simm19 524287 = a19 at hm19
  generalize ha4  : aFxAndInt cc 15 = a4 at hm4
  have h26n : a26 = (a26.toNat : Int) := by omega
  have h19n : a19 = (a19.toNat : Int) := by omega
  have h4n  : a4 = (a4.toNat : Int) := by omega
  have hb : aFxOrInt 335544320 a26 = ((335544320 + a26.toNat : Nat) : Int) := by
    rw [h26n, show (335544320 : Int) = ((5 * 2 ^ 26 : Nat) : Int) from by omega, aFxOrInt_nat (by omega) (by omega)]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 26) (by omega))
  have hbl : aFxOrInt 2483027968 a26 = ((2483027968 + a26.toNat : Nat) : Int) := by
    rw [h26n, show (2483027968 : Int) = ((37 * 2 ^ 26 : Nat) : Int) from by omega, aFxOrInt_nat (by omega) (by omega)]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 26) (by omega))
  have hs19 : aFxShlInt a19 5 = ((a19.toNat * 32 : Nat) : Int) := by
    rw [h19n]; exact aFxShlInt_nat (s := 5) (by omega) (by omega)
  have hor19 : aFxOrInt ((a19.toNat * 32 : Nat) : Int) a4 = ((a19.toNat * 32 + a4.toNat : Nat) : Int) := by
    rw [h4n, aFxOrInt_nat (by omega) (by omega)]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 5) (by omega))
  have hbc : aFxOrInt 1409286144 ((a19.toNat * 32 + a4.toNat : Nat) : Int) =
      ((1409286144 + (a19.toNat * 32 + a4.toNat) : Nat) : Int) := by
    rw [show (1409286144 : Int) = ((84 * 2 ^ 24 : Nat) : Int) from by omega, aFxOrInt_nat (by omega) (by omega)]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 24) (by omega))
  simp only [touch_aot_arm64_enc_ins_b_typed, touch_aot_arm64_enc_ins_bl_typed,
    touch_aot_arm64_enc_ins_bcond_typed, ha26, ha19, ha4, hb, hbl, hs19, hor19, hbc]
  omega

/-- T27: `ins-ldr-x` and `ins-str-x` produce exact 32-bit load/store words with disjoint opcodes and explicit field injectivity on `(rt, rn, uimm12)`. -/
theorem t27_ins_ldr_str_x_u32_and_disjoint (rt rn uimm12 rt' rn' uimm12' : Nat)
    (hrt : rt < 32) (hrn : rn < 32) (himm : uimm12 < 4096)
    (hrt' : rt' < 32) (hrn' : rn' < 32) (himm' : uimm12' < 4096) :
    let w_ldr := touch_aot_arm64_enc_ins_ldr_x_typed (rt : Int) (rn : Int) (uimm12 : Int)
    let w_str := touch_aot_arm64_enc_ins_str_x_typed (rt : Int) (rn : Int) (uimm12 : Int)
    w_ldr = ((4181721088 + uimm12 * 1024 + rn * 32 + rt : Nat) : Int) ∧
    w_str = ((4177526784 + uimm12 * 1024 + rn * 32 + rt : Nat) : Int) ∧
    0 ≤ w_ldr ∧ w_ldr < 4294967296 ∧
    0 ≤ w_str ∧ w_str < 4294967296 ∧
    w_ldr ≠ w_str ∧
    (w_ldr = touch_aot_arm64_enc_ins_ldr_x_typed (rt' : Int) (rn' : Int) (uimm12' : Int) →
      rt = rt' ∧ rn = rn' ∧ uimm12 = uimm12') ∧
    (w_str = touch_aot_arm64_enc_ins_str_x_typed (rt' : Int) (rn' : Int) (uimm12' : Int) →
      rt = rt' ∧ rn = rn' ∧ uimm12 = uimm12') := by
  have hexact : ∀ a b c : Nat, a < 32 → b < 32 → c < 4096 →
      touch_aot_arm64_enc_ins_ldr_x_typed (a : Int) (b : Int) (c : Int) = ((4181721088 + c * 1024 + b * 32 + a : Nat) : Int) ∧
      touch_aot_arm64_enc_ins_str_x_typed (a : Int) (b : Int) (c : Int) = ((4177526784 + c * 1024 + b * 32 + a : Nat) : Int) := by
    intro a b c ha hb hc
    have hm : (c &&& 4095) = c := by
      rw [show (4095 : Nat) = 2 ^ 12 - 1 from rfl, Nat.and_two_pow_sub_one_eq_mod]
      exact Nat.mod_eq_of_lt hc
    have h1 : aFxAndInt (c : Int) 4095 = (c : Int) := by
      rw [show (4095 : Int) = ((4095 : Nat) : Int) from rfl, aFxAndInt_nat (by omega) (by omega), hm]
    have h2 : aFxShlInt (c : Int) 10 = ((c * 1024 : Nat) : Int) :=
      aFxShlInt_nat (s := 10) (by omega) (by omega)
    have h3 : aFxShlInt (b : Int) 5 = ((b * 32 : Nat) : Int) :=
      aFxShlInt_nat (s := 5) (by omega) (by omega)
    have h4 : aFxOrInt ((b * 32 : Nat) : Int) (a : Int) = ((b * 32 + a : Nat) : Int) := by
      rw [aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 5) ha)
    have h5 : aFxOrInt ((c * 1024 : Nat) : Int) ((b * 32 + a : Nat) : Int) =
        ((c * 1024 + (b * 32 + a) : Nat) : Int) := by
      rw [aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 10) (by omega))
    have hldr : aFxOrInt 4181721088 ((c * 1024 + (b * 32 + a) : Nat) : Int) =
        ((4181721088 + (c * 1024 + (b * 32 + a)) : Nat) : Int) := by
      rw [show (4181721088 : Int) = ((997 * 2 ^ 22 : Nat) : Int) from by omega, aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 22) (by omega))
    have hstr : aFxOrInt 4177526784 ((c * 1024 + (b * 32 + a) : Nat) : Int) =
        ((4177526784 + (c * 1024 + (b * 32 + a)) : Nat) : Int) := by
      rw [show (4177526784 : Int) = ((996 * 2 ^ 22 : Nat) : Int) from by omega, aFxOrInt_nat (by omega) (by omega)]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 22) (by omega))
    simp only [touch_aot_arm64_enc_ins_ldr_x_typed, touch_aot_arm64_enc_ins_str_x_typed,
      h1, h2, h3, h4, h5, hldr, hstr]
    omega
  rcases hexact rt rn uimm12 hrt hrn himm with ⟨hl1, hs1⟩
  rcases hexact rt' rn' uimm12' hrt' hrn' himm' with ⟨hl2, hs2⟩
  refine ⟨hl1, hs1, by omega, by omega, by omega, by omega, by omega, ?_, ?_⟩
  · intro heq; rw [hl1, hl2] at heq; omega
  · intro heq; rw [hs1, hs2] at heq; omega

private theorem ins_csel_exact (rd rn rm cc : Nat)
    (hrd : rd < 32) (hrn : rn < 32) (hrm : rm < 32) (hcc : cc < 16) :
    touch_aot_arm64_enc_ins_csel_typed (rd : Int) (rn : Int) (rm : Int) (cc : Int) =
      ((2592079872 + rm * 65536 + cc * 4096 + rn * 32 + rd : Nat) : Int) := by
  have hrm_le : rm * 65536 ≤ 31 * 65536 := Nat.mul_le_mul_right 65536 (Nat.le_of_lt_succ hrm)
  have hcc_le : cc * 4096 ≤ 15 * 4096 := Nat.mul_le_mul_right 4096 (Nat.le_of_lt_succ hcc)
  have hrn_le : rn * 32 ≤ 31 * 32 := Nat.mul_le_mul_right 32 (Nat.le_of_lt_succ hrn)
  have hb0 : rn * 32 < 4294967296 := Nat.lt_of_le_of_lt hrn_le (by decide)
  have hb1 : cc < 1152921504606846976 := Nat.lt_trans hcc (by decide)
  have hb2 : rm * 65536 < 4294967296 := Nat.lt_of_le_of_lt hrm_le (by decide)
  have hb3 : cc * 4096 < 4294967296 := Nat.lt_of_le_of_lt hcc_le (by decide)
  have hlt12v : rn * 32 + rd < 4096 := by
    have : rn * 32 + rd ≤ 31 * 32 + 31 := Nat.add_le_add hrn_le (Nat.le_of_lt_succ hrd)
    exact Nat.lt_of_le_of_lt this (by decide)
  have hb4 : rn * 32 + rd < 4294967296 := Nat.lt_trans hlt12v (by decide)
  have hlt16v : cc * 4096 + (rn * 32 + rd) < 65536 := by
    have : cc * 4096 + (rn * 32 + rd) ≤ 15 * 4096 + 4095 := Nat.add_le_add hcc_le (Nat.le_of_lt_succ hlt12v)
    exact Nat.lt_of_le_of_lt this (by decide)
  have hb5 : cc * 4096 + (rn * 32 + rd) < 4294967296 := Nat.lt_trans hlt16v (by decide)
  have hlt21v : rm * 65536 + (cc * 4096 + (rn * 32 + rd)) < 2097152 := by
    have : rm * 65536 + (cc * 4096 + (rn * 32 + rd)) ≤ 31 * 65536 + 65535 :=
      Nat.add_le_add hrm_le (Nat.le_of_lt_succ hlt16v)
    exact Nat.lt_of_le_of_lt this (by decide)
  have hb6 : rm * 65536 + (cc * 4096 + (rn * 32 + rd)) < 4294967296 := Nat.lt_trans hlt21v (by decide)
  have hsum : 2592079872 + (rm * 65536 + (cc * 4096 + (rn * 32 + rd))) =
      2592079872 + rm * 65536 + cc * 4096 + rn * 32 + rd := by
    simp only [Nat.add_assoc]
  have hcc_m : (cc &&& 15) = cc := by
    rw [show (15 : Nat) = 2 ^ 4 - 1 from rfl, Nat.and_two_pow_sub_one_eq_mod]
    exact Nat.mod_eq_of_lt hcc
  have hc1 : aFxAndInt (cc : Int) 15 = (cc : Int) := by
    rw [show (15 : Int) = ((15 : Nat) : Int) from rfl, aFxAndInt_nat hb1 (by decide), hcc_m]
  have hc0 : aFxShlInt (rn : Int) 5 = ((rn * 32 : Nat) : Int) :=
    aFxShlInt_nat_mul (s := 5) (p := 32) (by decide) rfl hb0
  have hc2 : aFxShlInt (rm : Int) 16 = ((rm * 65536 : Nat) : Int) :=
    aFxShlInt_nat_mul (s := 16) (p := 65536) (by decide) pow2_16 hb2
  have hc3 : aFxShlInt (cc : Int) 12 = ((cc * 4096 : Nat) : Int) :=
    aFxShlInt_nat_mul (s := 12) (p := 4096) (by decide) pow2_12 hb3
  have hc4 : aFxOrInt ((rn * 32 : Nat) : Int) (rd : Int) = ((rn * 32 + rd : Nat) : Int) := by
    rw [aFxOrInt_nat hb0 (Nat.lt_trans hrd (by decide))]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_pow2_mul (k := 5) hrd)
  have hc5 : aFxOrInt ((cc * 4096 : Nat) : Int) ((rn * 32 + rd : Nat) : Int) =
      ((cc * 4096 + (rn * 32 + rd) : Nat) : Int) := by
    have hlt12 : rn * 32 + rd < 2 ^ 12 := by rw [pow2_12]; exact hlt12v
    rw [aFxOrInt_nat hb3 hb4]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_base_add (a := cc) (k := 12) (by rw [pow2_12]) hlt12)
  have hc6 : aFxOrInt ((rm * 65536 : Nat) : Int) ((cc * 4096 + (rn * 32 + rd) : Nat) : Int) =
      ((rm * 65536 + (cc * 4096 + (rn * 32 + rd)) : Nat) : Int) := by
    have hlt16 : cc * 4096 + (rn * 32 + rd) < 2 ^ 16 := by rw [pow2_16]; exact hlt16v
    rw [aFxOrInt_nat hb2 hb5]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_base_add (a := rm) (k := 16) (by rw [pow2_16]) hlt16)
  have hc7 : aFxOrInt 2592079872 ((rm * 65536 + (cc * 4096 + (rn * 32 + rd)) : Nat) : Int) =
      ((2592079872 + (rm * 65536 + (cc * 4096 + (rn * 32 + rd))) : Nat) : Int) := by
    have hlt21 : rm * 65536 + (cc * 4096 + (rn * 32 + rd)) < 2 ^ 21 := by rw [pow2_21]; exact hlt21v
    exact aFxOrInt_base_add (a := 1236) (base := 2592079872) (k := 21) (by rw [pow2_21]) (by decide) hlt21 hb6
  simp only [touch_aot_arm64_enc_ins_csel_typed, hc0, hc1, hc2, hc3, hc4, hc5, hc6, hc7]
  exact congrArg (fun n : Nat => (n : Int)) hsum

/-- T28: `ins-nop`, `ins-ret`, `ins-cset` (for architectural `cc < 14`, excluding AL/NV per ARMv8-A),
    and `ins-csel` emit exact 32-bit pairwise-disjoint ARM64 encodings. -/
theorem t28_ins_ret_nop_cset_csel_u32_and_fields (rd rn rm cc : Nat)
    (hrd : rd < 32) (hrn : rn < 32) (hrm : rm < 32) (hcc : cc < 14) :
    let w_nop  := touch_aot_arm64_enc_ins_nop_typed
    let w_ret  := touch_aot_arm64_enc_ins_ret_typed (rn : Int)
    let w_cset := touch_aot_arm64_enc_ins_cset_typed (rd : Int) (cc : Int)
    let w_csel := touch_aot_arm64_enc_ins_csel_typed (rd : Int) (rn : Int) (rm : Int) (cc : Int)
    w_nop  = 3573751839 ∧
    w_ret  = ((3596550144 + rn * 32 : Nat) : Int) ∧
    w_cset = ((2594113504 + (cc ^^^ 1) * 4096 + rd : Nat) : Int) ∧
    w_csel = ((2592079872 + rm * 65536 + cc * 4096 + rn * 32 + rd : Nat) : Int) ∧
    0 ≤ w_ret ∧ w_ret < 4294967296 ∧
    0 ≤ w_cset ∧ w_cset < 4294967296 ∧
    0 ≤ w_csel ∧ w_csel < 4294967296 ∧
    w_nop ≠ w_ret ∧ w_nop ≠ w_cset ∧ w_nop ≠ w_csel ∧
    w_ret ≠ w_cset ∧ w_ret ≠ w_csel ∧ w_cset ≠ w_csel := by
  have hcc16 : cc < 16 := by omega
  have hret_s : aFxShlInt (rn : Int) 5 = ((rn * 32 : Nat) : Int) :=
    aFxShlInt_nat (s := 5) (by omega) (by omega)
  have hret_o : aFxOrInt 3596550144 ((rn * 32 : Nat) : Int) = ((3596550144 + rn * 32 : Nat) : Int) := by
    rw [show (3596550144 : Int) = ((3596550144 : Nat) : Int) from rfl, aFxOrInt_nat (by omega) (by omega)]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_base_add (a := 3512256) (k := 10) (by omega) (by omega))
  have hinv_lt : (cc ^^^ 1) < 16 := Nat.xor_lt_two_pow (n := 4) hcc16 (by omega)
  have hxor : aFxXorInt (cc : Int) 1 = ((cc ^^^ 1 : Nat) : Int) := by
    rw [show (1 : Int) = ((1 : Nat) : Int) from rfl]
    exact aFxXorInt_nat (by omega) (by omega)
  have hcs_s : aFxShlInt ((cc ^^^ 1 : Nat) : Int) 12 = (((cc ^^^ 1) * 4096 : Nat) : Int) :=
    aFxShlInt_nat_mul (s := 12) (p := 4096) (by omega) pow2_12 (by omega)
  have hcs_o1 : aFxOrInt (((cc ^^^ 1) * 4096 : Nat) : Int) (rd : Int) =
      (((cc ^^^ 1) * 4096 + rd : Nat) : Int) := by
    have hlt12 : rd < 2 ^ 12 := by rw [pow2_12]; omega
    rw [aFxOrInt_nat (by omega) (by omega)]
    exact congrArg (fun n : Nat => (n : Int)) (nat_or_base_add (a := cc ^^^ 1) (k := 12) (by rw [pow2_12]) hlt12)
  have hcs_o2 : aFxOrInt 2594113504 (((cc ^^^ 1) * 4096 + rd : Nat) : Int) =
      ((2594113504 + ((cc ^^^ 1) * 4096 + rd) : Nat) : Int) := by
    have hbase_eq : (2594113504 : Nat) = 39583 * 2 ^ 16 + 63 * 32 := by rw [pow2_16]
    have hconst : (2594113504 : Int) = ((2594113504 : Nat) : Int) := by omega
    rw [hconst, aFxOrInt_nat (by omega) (by omega)]
    apply congrArg (fun n : Nat => (n : Int))
    rw [hbase_eq]
    have hlo : (63 * 32) &&& rd = 0 := nat_and_pow2_mul_zero (k := 5) hrd
    have hhi1 : (39583 * 2 ^ 16) &&& ((cc ^^^ 1) * 4096 + rd) = 0 :=
      nat_and_pow2_mul_zero (k := 16) (by rw [pow2_16]; omega)
    have hhi2 : (39583 * 2 ^ 16) &&& (63 * 32) = 0 :=
      nat_and_pow2_mul_zero (k := 16) (by rw [pow2_16]; omega)
    have hmid : ((cc ^^^ 1) * 4096) &&& (63 * 32) = 0 := by
      rw [← pow2_12]
      exact nat_and_pow2_mul_zero (k := 12) (by rw [pow2_12]; omega)
    have h63 : (63 * 32) &&& ((cc ^^^ 1) * 4096 + rd) = 0 := by
      have hlt12 : rd < 2 ^ 12 := by rw [pow2_12]; omega
      rw [show (cc ^^^ 1) * 4096 + rd = ((cc ^^^ 1) * 4096) ||| rd from
            (nat_or_base_add (a := cc ^^^ 1) (k := 12) (by rw [pow2_12]) hlt12).symm,
          Nat.and_or_distrib_left, Nat.and_comm (63 * 32), hmid, hlo, Nat.zero_or]
    have hdisj : (39583 * 2 ^ 16 + 63 * 32) &&& ((cc ^^^ 1) * 4096 + rd) = 0 := by
      rw [show 39583 * 2 ^ 16 + 63 * 32 = (39583 * 2 ^ 16) ||| (63 * 32) from
            (nat_or_add_of_and_zero _ _ hhi2).symm,
          Nat.and_or_distrib_right, hhi1, h63, Nat.zero_or]
    rw [nat_or_add_of_and_zero _ _ hdisj, ← hbase_eq]
  have hret_eq : touch_aot_arm64_enc_ins_ret_typed (rn : Int) = ((3596550144 + rn * 32 : Nat) : Int) := by
    simp only [touch_aot_arm64_enc_ins_ret_typed, hret_s, hret_o]
  have hcset_eq : touch_aot_arm64_enc_ins_cset_typed (rd : Int) (cc : Int) =
      ((2594113504 + (cc ^^^ 1) * 4096 + rd : Nat) : Int) := by
    simp only [touch_aot_arm64_enc_ins_cset_typed, hxor, hcs_s, hcs_o1, hcs_o2]
    exact congrArg (fun n : Nat => (n : Int)) (by omega)
  have hcsel_eq := ins_csel_exact rd rn rm cc hrd hrn hrm hcc16
  have hcs_ne : touch_aot_arm64_enc_ins_cset_typed (rd : Int) (cc : Int) ≠
      touch_aot_arm64_enc_ins_csel_typed (rd : Int) (rn : Int) (rm : Int) (cc : Int) := by
    rw [hcset_eq, hcsel_eq]
    intro heq
    have hnat : 2594113504 + (cc ^^^ 1) * 4096 + rd = 2592079872 + rm * 65536 + cc * 4096 + rn * 32 + rd :=
      Int.ofNat.inj heq
    have hbit10 : ((2594113504 + (cc ^^^ 1) * 4096 + rd) / 1024) % 2 = 1 := by omega
    have hbit10' : ((2592079872 + rm * 65536 + cc * 4096 + rn * 32 + rd) / 1024) % 2 = 0 := by omega
    omega
  refine ⟨rfl, hret_eq, hcset_eq, hcsel_eq, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, hcs_ne⟩
  all_goals (
    have hnop : touch_aot_arm64_enc_ins_nop_typed = 3573751839 := rfl
    rw [hnop] at *; try rw [hret_eq]
    try rw [hcset_eq]
    try rw [hcsel_eq]
    clear hret_s hret_o hxor hcs_s hcs_o1 hcs_o2 hret_eq hcset_eq hcsel_eq hcs_ne hnop
    omega)

-- ===========================================================================
-- Part 3: Layout v2 VarList Height Clamp, 29-Bit Envelope & RTL Mirror (layout_v2.aln)
-- ===========================================================================

/-- T29: `varlist-clamp-height` bounds every height into `[16, 65536]` and is idempotent; `lv2-len`
    acts as the exact identity on `[0, 536870911]` and clamps out-of-range `inFix61` inputs to `0` / `536870911`. -/
theorem t29_varlist_clamp_height_and_lv2_len_bounds (h v : Int) (hv : inFix61 v) :
    (16 ≤ touch_layout_v2_varlist_clamp_height_typed h ∧
     touch_layout_v2_varlist_clamp_height_typed h ≤ 65536 ∧
     touch_layout_v2_varlist_clamp_height_typed (touch_layout_v2_varlist_clamp_height_typed h) =
       touch_layout_v2_varlist_clamp_height_typed h) ∧
    (0 ≤ touch_layout_v2_lv2_len_typed v ∧
     touch_layout_v2_lv2_len_typed v ≤ 536870911 ∧
     (0 ≤ v ∧ v ≤ 536870911 → touch_layout_v2_lv2_len_typed v = v) ∧
     (v < 0 → touch_layout_v2_lv2_len_typed v = 0) ∧
     (v > 536870911 → touch_layout_v2_lv2_len_typed v = 536870911)) := by
  constructor
  · simp only [touch_layout_v2_varlist_clamp_height_typed, touch_proto_ids_am_lazy_item_h_min_typed,
      touch_proto_ids_am_lazy_item_h_max_typed]
    exact t16_clamp_i64_bounds_and_idempotent h 16 65536 (by omega)
  · have hmask_iff : aFxAndInt v (-536870912) = 0 ↔ 0 ≤ v ∧ v ≤ 536870911 := by
      unfold aFxAndInt aFxWrap aFxModVal aFxHalf
      have hmn : (Int.emod (-536870912) 2305843009213693952).toNat = 2 ^ 61 - 2 ^ 29 := by decide
      rw [hmn, Int.ofNat_eq_natCast]
      have h1 : 0 ≤ Int.emod v 2305843009213693952 := Int.emod_nonneg v (by omega)
      have h2 : Int.emod v 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos v (by omega)
      generalize hm_eq : (Int.emod v 2305843009213693952).toNat = m
      have hm_lt : m < 2 ^ 61 := by omega
      have hand_le : (m &&& (2 ^ 61 - 2 ^ 29)) ≤ 2 ^ 61 - 2 ^ 29 := Nat.and_le_right
      have hm2 : Int.emod ((m &&& (2 ^ 61 - 2 ^ 29) : Nat) : Int) 2305843009213693952 =
          ((m &&& (2 ^ 61 - 2 ^ 29) : Nat) : Int) :=
        Int.emod_eq_of_lt (by omega) (by omega)
      dsimp only
      rw [hm2]
      unfold inFix61 aFxHalf at hv
      constructor
      · intro hmask
        have hand0 : m &&& (2 ^ 61 - 2 ^ 29) = 0 := by split at hmask <;> omega
        have hlt29 : m < 2 ^ 29 := nat_lt_pow2_of_and_high_zero hm_lt hand0
        by_cases hneg : v < 0
        · have hem : Int.emod v 2305843009213693952 = v + 2305843009213693952 := by
            have ha : (v + 2305843009213693952) % 2305843009213693952 = v + 2305843009213693952 :=
              Int.emod_eq_of_lt (by omega) (by omega)
            have hb : (v + 2305843009213693952) % 2305843009213693952 = v % 2305843009213693952 := by
              rw [Int.add_emod, Int.emod_self, Int.add_zero, Int.emod_emod]
            exact hb.symm.trans ha
          omega
        · have hem : Int.emod v 2305843009213693952 = v := Int.emod_eq_of_lt (by omega) (by omega)
          omega
      · rintro ⟨hv0, hvhi⟩
        have hem : Int.emod v 2305843009213693952 = v := Int.emod_eq_of_lt (by omega) (by omega)
        have hmlt : m < 2 ^ 29 := by omega
        have hsub : 2 ^ 61 - 2 ^ 29 = (2 ^ 32 - 1) * 2 ^ 29 := by decide
        have hand0 : m &&& (2 ^ 61 - 2 ^ 29) = 0 := by
          rw [hsub, Nat.and_comm]
          exact nat_and_pow2_mul_zero (k := 29) hmlt
        rw [hand0]
        decide
    simp only [touch_layout_v2_lv2_len_typed, touch_proto_ids_am_q4_coord_max_typed]
    split
    · rename_i hmask
      have hbd := hmask_iff.mp hmask
      exact ⟨hbd.1, hbd.2, fun _ => rfl, fun hlt => by omega, fun hgt => by omega⟩
    · rename_i hmask
      have hout : ¬ (0 ≤ v ∧ v ≤ 536870911) := fun h => hmask (hmask_iff.mpr h)
      have hc := t16_clamp_i64_bounds_and_idempotent v 0 536870911 (by omega)
      refine ⟨hc.1, hc.2.1, fun hin => absurd hin hout, ?_, ?_⟩
      · intro hlt; simp only [touch_proto_ids_am_clamp_i64_typed]; split <;> (try split) <;> omega
      · intro hgt; simp only [touch_proto_ids_am_clamp_i64_typed]; split <;> (try split) <;> omega

/-- T30: `layout-mirror-rtl-x` is an exact involution preserving `[0, cw - w]` containment on both
    `_typed` and shipped `AVal` entrypoints under `inFix61`. -/
theorem t30_layout_mirror_rtl_x_involutive (cw x w : Int)
    (hcw : inFix61 cw) (hx : inFix61 x) (hw : inFix61 w)
    (hm : inFix61 ((cw - x) - w)) :
    touch_layout_v2_layout_mirror_rtl_x_typed cw
      (touch_layout_v2_layout_mirror_rtl_x_typed cw x w) w = x ∧
    (0 ≤ x ∧ x + w ≤ cw →
      0 ≤ touch_layout_v2_layout_mirror_rtl_x_typed cw x w ∧
      touch_layout_v2_layout_mirror_rtl_x_typed cw x w + w ≤ cw) ∧
    touch_layout_v2_layout_mirror_rtl_x (AVal.int cw)
      (touch_layout_v2_layout_mirror_rtl_x (AVal.int cw) (AVal.int x) (AVal.int w)) (AVal.int w) =
      AVal.int x := by
  have heq_mod : ∀ a b : Int, Int.emod a b = a % b := fun _ _ => rfl
  have hwrap_id : ∀ {n : Int}, inFix61 n → aFxWrap n = n := by
    intro n hn; unfold aFxWrap aFxModVal aFxHalf; unfold inFix61 aFxHalf at hn
    simp only [heq_mod]; split <;> omega
  have hwrap_in : ∀ n : Int, inFix61 (aFxWrap n) := by
    intro n; unfold inFix61 aFxWrap aFxModVal aFxHalf; simp only [heq_mod]
    by_cases hge : n % 2305843009213693952 ≥ 1152921504606846976
    · simp only [hge, ↓reduceIte]; omega
    · simp only [hge, ↓reduceIte]; omega
  have hfxsub_in : ∀ a b : Int, inFix61 (aFxSubInt a b) := fun a b => hwrap_in _
  have hfxsub_int : ∀ {a b : Int}, inFix61 a → inFix61 b →
      aFxSub (AVal.int a) (AVal.int b) = AVal.int (aFxSubInt a b) := by
    intro a b ha hb
    have ha' : aIsFix a = true := by unfold aIsFix; unfold inFix61 aFxHalf at ha; simp only [Bool.and_eq_true, decide_eq_true_eq]; omega
    have hb' : aIsFix b = true := by unfold aIsFix; unfold inFix61 aFxHalf at hb; simp only [Bool.and_eq_true, decide_eq_true_eq]; omega
    simp only [aFxSub, ha', hb', Bool.and_self, ↓reduceIte]
  have hsub_sub : ∀ {a b c : Int}, inFix61 a → inFix61 b → inFix61 c → inFix61 (a - b - c) →
      aFxSubInt (aFxSubInt a b) c = a - b - c := by
    intro a b c ha hb hc habc
    unfold aFxSubInt
    rw [hwrap_id ha, hwrap_id hb, hwrap_id hc, hwrap_id (hwrap_in (a - b))]
    unfold aFxWrap aFxModVal aFxHalf; unfold inFix61 aFxHalf at ha hb hc habc; simp only [heq_mod]
    by_cases hge : (a - b) % 2305843009213693952 ≥ 1152921504606846976
    · simp only [hge, ↓reduceIte]; split <;> omega
    · simp only [hge, ↓reduceIte]; split <;> omega
  have hsub1 : aFxSubInt (aFxSubInt cw x) w = (cw - x) - w := hsub_sub hcw hx hw hm
  have hback : cw - ((cw - x) - w) - w = x := by omega
  have hsub2 : aFxSubInt (aFxSubInt cw ((cw - x) - w)) w = x := by
    have := hsub_sub hcw hm hw (by rw [hback]; exact hx)
    rw [hback] at this
    exact this
  have hstep1 : touch_layout_v2_layout_mirror_rtl_x (AVal.int cw) (AVal.int x) (AVal.int w) =
      AVal.int ((cw - x) - w) := by
    unfold touch_layout_v2_layout_mirror_rtl_x
    rw [aIn61_int_of_inFix61 hcw, aIn61_int_of_inFix61 hx, aIn61_int_of_inFix61 hw]
    simp only [aGuard_true]
    rw [hfxsub_int hcw hx, hfxsub_int (hfxsub_in _ _) hw, hsub1]
    exact aRet61_int_of_inFix61 hm
  have hstep2 : touch_layout_v2_layout_mirror_rtl_x (AVal.int cw) (AVal.int ((cw - x) - w)) (AVal.int w) =
      AVal.int x := by
    unfold touch_layout_v2_layout_mirror_rtl_x
    rw [aIn61_int_of_inFix61 hcw, aIn61_int_of_inFix61 hm, aIn61_int_of_inFix61 hw]
    simp only [aGuard_true]
    rw [hfxsub_int hcw hm, hfxsub_int (hfxsub_in _ _) hw, hsub2]
    exact aRet61_int_of_inFix61 hx
  refine ⟨by simp only [touch_layout_v2_layout_mirror_rtl_x_typed, hsub1, hsub2],
          by simp only [touch_layout_v2_layout_mirror_rtl_x_typed, hsub1]; omega, ?_⟩
  rw [hstep1, hstep2]

-- ===========================================================================
-- Part 4: Remaining Extracted Roots & Full AVal <-> _typed Semantic Bridges
-- (100% coverage of all 44/44 roots in rv-touch-roots)
-- ===========================================================================

/-- T31: `am-prop-is-i32`, `am-prop-is-str`, and `am-i-mob-in-range` have exact characterizations,
    are pairwise disjoint, match Legacy profile prop admission, and `am-i-mob-in-range` implies `inFix61`. -/
theorem t31_legacy_prop_helpers_and_i_mob_range (pid x : Int) :
    (touch_proto_ids_am_prop_is_i32_typed pid = true ↔ 1 ≤ pid ∧ pid ≤ 17) ∧
    (touch_proto_ids_am_prop_is_str_typed pid = true ↔ 100 ≤ pid ∧ pid ≤ 105) ∧
    ¬ (touch_proto_ids_am_prop_is_i32_typed pid = true ∧ touch_proto_ids_am_prop_is_str_typed pid = true) ∧
    touch_proto_ids_am_prop_is_i32_typed pid = touch_proto_ids_am_profile_prop_i32_p_typed 0 pid ∧
    touch_proto_ids_am_prop_is_str_typed pid = touch_proto_ids_am_profile_prop_str_p_typed 0 pid ∧
    (touch_proto_ids_am_i_mob_in_range_typed x = true ↔ -288230376151711744 ≤ x ∧ x ≤ 288230376151711743) ∧
    (touch_proto_ids_am_i_mob_in_range_typed x = true → inFix61 x) := by
  simp only [touch_proto_ids_am_prop_is_i32_typed, touch_proto_ids_am_prop_is_str_typed,
             touch_proto_ids_am_profile_prop_i32_p_typed, touch_proto_ids_am_profile_prop_str_p_typed,
             touch_proto_ids_am_i_mob_in_range_typed, inFix61, aFxHalf]
  refine ⟨by simp, by simp, by simp; omega, by simp, by simp, by simp, ?_⟩
  simp only [Bool.and_eq_true, decide_eq_true_eq]
  omega

/-- T32: `ins-mov` emits the exact ARMv8-A `ORR Xd, XZR, Xm` (`0xAA0003E0`) 32-bit word,
    is injective on `(rd, rm)`, and never collides with `ins-nop`/`ins-ret`/`ins-cset`/`ins-csel`. -/
theorem t32_ins_mov_u32_injective_and_distinct (rd rm rd' rm' rn cc : Nat)
    (hrd : rd < 32) (hrm : rm < 32) (hrd' : rd' < 32) (hrm' : rm' < 32)
    (hrn : rn < 32) (hcc : cc < 14) :
    let w_mov := touch_aot_arm64_enc_ins_mov_typed (rd : Int) (rm : Int)
    w_mov = ((2852127712 + rm * 65536 + rd : Nat) : Int) ∧
    0 ≤ w_mov ∧ w_mov < 4294967296 ∧
    (w_mov = touch_aot_arm64_enc_ins_mov_typed (rd' : Int) (rm' : Int) → rd = rd' ∧ rm = rm') ∧
    w_mov ≠ touch_aot_arm64_enc_ins_nop_typed ∧
    w_mov ≠ touch_aot_arm64_enc_ins_ret_typed (rn : Int) ∧
    w_mov ≠ touch_aot_arm64_enc_ins_cset_typed (rd : Int) (cc : Int) ∧
    w_mov ≠ touch_aot_arm64_enc_ins_csel_typed (rd : Int) (rn : Int) (rm : Int) (cc : Int) := by
  have hexact : ∀ a b : Nat, a < 32 → b < 32 →
      touch_aot_arm64_enc_ins_mov_typed (a : Int) (b : Int) = ((2852127712 + b * 65536 + a : Nat) : Int) := by
    intro a b ha hb
    have hb_le : b * 65536 ≤ 31 * 65536 := Nat.mul_le_mul_right 65536 (Nat.le_of_lt_succ hb)
    have hsh : aFxShlInt (b : Int) 16 = ((b * 65536 : Nat) : Int) :=
      aFxShlInt_nat_mul (s := 16) (p := 65536) (by decide) pow2_16 (Nat.lt_of_le_of_lt hb_le (by decide))
    have hlt16 : a < 2 ^ 16 := by rw [pow2_16]; omega
    have ho1 : aFxOrInt ((b * 65536 : Nat) : Int) (a : Int) = ((b * 65536 + a : Nat) : Int) := by
      rw [aFxOrInt_nat (Nat.lt_of_le_of_lt hb_le (by decide)) (Nat.lt_trans ha (by decide))]
      exact congrArg (fun n : Nat => (n : Int)) (nat_or_base_add (a := b) (k := 16) (by rw [pow2_16]) hlt16)
    have hbase : (2852127712 : Nat) = 1360 * 2 ^ 21 + 31 * 32 := by rw [pow2_21]
    have ho2 : aFxOrInt 2852127712 ((b * 65536 + a : Nat) : Int) =
        ((2852127712 + (b * 65536 + a) : Nat) : Int) := by
      rw [show (2852127712 : Int) = ((2852127712 : Nat) : Int) from rfl,
          aFxOrInt_nat (by decide) (by omega)]
      apply congrArg (fun n : Nat => (n : Int))
      rw [hbase]
      have hhi1 : (1360 * 2 ^ 21) &&& (b * 65536 + a) = 0 :=
        nat_and_pow2_mul_zero (k := 21) (by rw [pow2_21]; omega)
      have hhi2 : (1360 * 2 ^ 21) &&& (31 * 32) = 0 :=
        nat_and_pow2_mul_zero (k := 21) (by rw [pow2_21]; decide)
      have hlo_a : (31 * 32) &&& a = 0 := nat_and_pow2_mul_zero (k := 5) ha
      have hlo_b : (b * 65536) &&& (31 * 32) = 0 := by
        rw [← pow2_16]
        exact nat_and_pow2_mul_zero (k := 16) (by rw [pow2_16]; decide)
      have h31 : (31 * 32) &&& (b * 65536 + a) = 0 := by
        rw [show b * 65536 + a = (b * 65536) ||| a from
              (nat_or_base_add (a := b) (k := 16) (by rw [pow2_16]) hlt16).symm,
            Nat.and_or_distrib_left, Nat.and_comm (31 * 32), hlo_b, hlo_a, Nat.zero_or]
      have hdisj : (1360 * 2 ^ 21 + 31 * 32) &&& (b * 65536 + a) = 0 := by
        rw [show 1360 * 2 ^ 21 + 31 * 32 = (1360 * 2 ^ 21) ||| (31 * 32) from
              (nat_or_add_of_and_zero _ _ hhi2).symm,
            Nat.and_or_distrib_right, hhi1, h31, Nat.zero_or]
      rw [nat_or_add_of_and_zero _ _ hdisj, ← hbase]
    simp only [touch_aot_arm64_enc_ins_mov_typed, hsh, ho1, ho2]
    exact congrArg (fun n : Nat => (n : Int)) (by omega)
  have hm1 := hexact rd rm hrd hrm
  have hm2 := hexact rd' rm' hrd' hrm'
  have h28 := t28_ins_ret_nop_cset_csel_u32_and_fields rd rn rm cc hrd hrn hrm hcc
  have hinv_lt : (cc ^^^ 1) < 16 := Nat.xor_lt_two_pow (n := 4) (by omega) (by omega)
  refine ⟨hm1, by omega, by omega, ?_, ?_, ?_, ?_, ?_⟩
  · intro heq; rw [hm1, hm2] at heq; omega
  · rw [hm1, h28.1]; omega
  · rw [hm1, h28.2.1]; omega
  · rw [hm1, h28.2.2.1]; omega
  · rw [hm1, h28.2.2.2.1]; omega

/-- T33: Public `AVal` <-> `_typed` semantic bridges for all 15 protocol/predicate/clamp roots in
    `lib/touch/proto_ids.aln` under `inFix61` (the 16th `_typed` root, `am-lazy-is-viewport-covered`,
    is bridged in `t35`, while the 5 lazy arithmetic roots are proved directly on `AVal` in `t17..t20`):
    no guard failure and exact agreement with `_typed` semantics. -/
theorem t33_aval_proto_ids_bridge (p k pid val vk ek ef x lo hi : Int)
    (hp : inFix61 p) (hk : inFix61 k) (hpid : inFix61 pid) (hval : inFix61 val)
    (hvk : inFix61 vk) (hek : inFix61 ek) (hef : inFix61 ef)
    (hx : inFix61 x) (hlo : inFix61 lo) (hhi : inFix61 hi) :
    touch_proto_ids_am_profile_valid_p (AVal.int p) = aBool (touch_proto_ids_am_profile_valid_p_typed p) ∧
    touch_proto_ids_am_profile_view_count (AVal.int p) = AVal.int (touch_proto_ids_am_profile_view_count_typed p) ∧
    touch_proto_ids_am_profile_view_admitted_p (AVal.int p) (AVal.int k) =
      aBool (touch_proto_ids_am_profile_view_admitted_p_typed p k) ∧
    touch_proto_ids_am_profile_prop_i32_p (AVal.int p) (AVal.int pid) =
      aBool (touch_proto_ids_am_profile_prop_i32_p_typed p pid) ∧
    touch_proto_ids_am_profile_prop_str_p (AVal.int p) (AVal.int pid) =
      aBool (touch_proto_ids_am_profile_prop_str_p_typed p pid) ∧
    touch_proto_ids_am_profile_event_admitted_p (AVal.int p) (AVal.int ek) =
      aBool (touch_proto_ids_am_profile_event_admitted_p_typed p ek) ∧
    touch_proto_ids_am_profile_event_bindable_p (AVal.int p) (AVal.int vk) (AVal.int ek) =
      aBool (touch_proto_ids_am_profile_event_bindable_p_typed p vk ek) ∧
    touch_proto_ids_am_profile_effect_admitted_p (AVal.int p) (AVal.int ef) =
      aBool (touch_proto_ids_am_profile_effect_admitted_p_typed p ef) ∧
    touch_proto_ids_am_profile_cap_mask (AVal.int p) = AVal.int (touch_proto_ids_am_profile_cap_mask_typed p) ∧
    touch_proto_ids_am_prop_is_i32 (AVal.int pid) = aBool (touch_proto_ids_am_prop_is_i32_typed pid) ∧
    touch_proto_ids_am_prop_is_str (AVal.int pid) = aBool (touch_proto_ids_am_prop_is_str_typed pid) ∧
    touch_proto_ids_am_prop_i32_default (AVal.int pid) = AVal.int (touch_proto_ids_am_prop_i32_default_typed pid) ∧
    touch_proto_ids_am_prop_i32_valid_p (AVal.int pid) (AVal.int val) =
      aBool (touch_proto_ids_am_prop_i32_valid_p_typed pid val) ∧
    touch_proto_ids_am_i_mob_in_range (AVal.int x) = aBool (touch_proto_ids_am_i_mob_in_range_typed x) ∧
    touch_proto_ids_am_clamp_i64 (AVal.int x) (AVal.int lo) (AVal.int hi) =
      AVal.int (touch_proto_ids_am_clamp_i64_typed x lo hi) := by
  have hp61 := aIn61_int_of_inFix61 hp
  have hk61 := aIn61_int_of_inFix61 hk
  have hpid61 := aIn61_int_of_inFix61 hpid
  have hval61 := aIn61_int_of_inFix61 hval
  have hvk61 := aIn61_int_of_inFix61 hvk
  have hek61 := aIn61_int_of_inFix61 hek
  have hef61 := aIn61_int_of_inFix61 hef
  have hx61 := aIn61_int_of_inFix61 hx
  have hvc : touch_proto_ids_am_profile_view_count (AVal.int p) =
      AVal.int (touch_proto_ids_am_profile_view_count_typed p) := by
    unfold touch_proto_ids_am_profile_view_count touch_proto_ids_am_profile_view_count_typed
    rw [hp61]
    simp only [aGuard_true, aNumEq, aTruth_aBool_eq, aBool_or_self, aBool_ite_dite_val, aBool_ite_bool_val]
    simp only [decide_eq_true_eq]
    have h61 : inFix61 (if _h : (decide (p = 0) || decide (p = 1)) = true then 12 else if _h : p = 2 then 13 else 0) := by
      unfold inFix61 aFxHalf; repeat (split <;> try omega)
    exact aRet61_int_of_inFix61 h61
  have hva_fn : ∀ q : Int, inFix61 q →
      touch_proto_ids_am_profile_view_admitted_p (AVal.int p) (AVal.int q) =
        aBool (touch_proto_ids_am_profile_view_admitted_p_typed p q) := by
    intro q hq
    unfold touch_proto_ids_am_profile_view_admitted_p touch_proto_ids_am_profile_view_admitted_p_typed
    rw [hp61, aIn61_int_of_inFix61 hq, hvc]
    simp only [aGuard_true, aGe, aLt, aTruth_aBool_eq, aBool_ite_dite_nil]
  refine ⟨?_, hvc, hva_fn k hk, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, aval_clamp_int hx hlo hhi⟩
  · unfold touch_proto_ids_am_profile_valid_p touch_proto_ids_am_profile_valid_p_typed
    rw [hp61]
    simp only [aGuard_true, aNumEq, aTruth_aBool_eq, aBool_or_self, Bool.or_assoc]
  · unfold touch_proto_ids_am_profile_prop_i32_p touch_proto_ids_am_profile_prop_i32_p_typed
    rw [hp61, hpid61]
    simp only [aGuard_true, aNumEq, aGe, aLe, aTruth_aBool_eq, aBool_and_self, aBool_ite_dite,
               aBool_ite_dite_nil, bool_and_decide_eq_dite]
  · unfold touch_proto_ids_am_profile_prop_str_p touch_proto_ids_am_profile_prop_str_p_typed
    rw [hp61, hpid61]
    simp only [aGuard_true, aNumEq, aGe, aLe, aTruth_aBool_eq, aBool_and_self, aBool_ite_dite,
               aBool_ite_dite_nil, bool_and_decide_eq_dite]
  · unfold touch_proto_ids_am_profile_event_admitted_p touch_proto_ids_am_profile_event_admitted_p_typed
    rw [hp61, hek61]
    simp only [aGuard_true, aNumEq, aGe, aLe, aTruth_aBool_eq, aBool_and_self, aBool_or_self,
               aBool_ite_dite, aBool_ite_dite_nil, bool_and_decide_eq_dite]
  · unfold touch_proto_ids_am_profile_event_bindable_p touch_proto_ids_am_profile_event_bindable_p_typed
    rw [hp61, hvk61, hek61, hva_fn vk hvk]
    simp only [aGuard_true, aBool_not, aNumEq, aGe, aLe, aTruth_aBool_eq, aBool_and_self, aBool_or_self,
               aBool_ite_bool_bool, aBool_ite_dite, aBool_ite_dite_nil, Bool.or_assoc]
    cases touch_proto_ids_am_profile_view_admitted_p_typed p vk
    · rfl
    · simp only [Bool.not_true, Bool.false_eq_true, ↓reduceIte, ↓reduceDIte, decide_eq_true_eq,
                 bool_and_decide_eq_dite, Bool.or_assoc]
  · unfold touch_proto_ids_am_profile_effect_admitted_p touch_proto_ids_am_profile_effect_admitted_p_typed
    rw [hp61, hef61]
    simp only [aGuard_true, aNumEq, aGe, aLe, aTruth_aBool_eq, aBool_and_self, aBool_or_self,
               aBool_ite_bool_bool, aBool_ite_dite_nil, bool_and_decide_eq_dite]
  · unfold touch_proto_ids_am_profile_cap_mask touch_proto_ids_am_profile_cap_mask_typed
    rw [hp61]
    simp only [aGuard_true, aNumEq, aTruth_aBool_eq, aBool_or_self, aBool_ite_dite_val, aBool_ite_bool_val]
    simp only [decide_eq_true_eq]
    have h61 : inFix61 (if _h : (decide (p = 0) || decide (p = 1)) = true then 31 else if _h : p = 2 then 63 else 0) := by
      unfold inFix61 aFxHalf; repeat (split <;> try omega)
    exact aRet61_int_of_inFix61 h61
  · unfold touch_proto_ids_am_prop_is_i32 touch_proto_ids_am_prop_is_i32_typed
    rw [hpid61]; simp only [aGuard_true, aGe, aLe, aTruth_aBool_eq, aBool_and_self]
  · unfold touch_proto_ids_am_prop_is_str touch_proto_ids_am_prop_is_str_typed
    rw [hpid61]; simp only [aGuard_true, aGe, aLe, aTruth_aBool_eq, aBool_and_self]
  · unfold touch_proto_ids_am_prop_i32_default touch_proto_ids_am_prop_i32_default_typed
    rw [hpid61]; simp only [aGuard_true, aNumEq, aTruth_aBool_eq, aBool_ite_dite_val]
    have h61 : inFix61 (if _h : pid = 2 then 255 else if _h : pid = 3 then 224 else if _h : pid = 4 then 400
                        else if _h : pid = 8 then 255 else if _h : pid = 11 then 1 else if _h : pid = 23 then 256 else 0) := by
      unfold inFix61 aFxHalf; repeat (split <;> try omega)
    exact aRet61_int_of_inFix61 h61
  · unfold touch_proto_ids_am_prop_i32_valid_p touch_proto_ids_am_prop_i32_valid_p_typed
    rw [hpid61, hval61]
    simp only [aGuard_true, aNumEq, aGe, aLe, aTruth_aBool_eq, aBool_and_self, aBool_or_self,
               aBool_ite_bool_bool, aBool_ite_dite, aBool_ite_dite_nil, Bool.or_assoc]
    simp only [decide_eq_true_eq, bool_and_eq_dite]
  · unfold touch_proto_ids_am_i_mob_in_range touch_proto_ids_am_i_mob_in_range_typed
    rw [hx61]; simp only [aGuard_true, aGe, aLe, aTruth_aBool_eq, aBool_and_self]

/-- T34: Public `AVal` <-> `_typed` semantic bridges for all 20 ARMv8-A encoders in
    `lib/touch/aot_arm64_enc.aln` under `inFix61`: no guard failure and exact agreement with `_typed` semantics. -/
theorem t34_aval_arm64_enc_bridge (rd rn rm rt imm12 imm16 hw simm26 simm19 cc : Int)
    (hrd : inFix61 rd) (hrn : inFix61 rn) (hrm : inFix61 rm) (hrt : inFix61 rt)
    (hi12 : inFix61 imm12) (hi16 : inFix61 imm16) (hhw : inFix61 hw)
    (hs26 : inFix61 simm26) (hs19 : inFix61 simm19) (hcc : inFix61 cc) :
    touch_aot_arm64_enc_cc_invert (AVal.int cc) = AVal.int (touch_aot_arm64_enc_cc_invert_typed cc) ∧
    touch_aot_arm64_enc_ins_mov (AVal.int rd) (AVal.int rm) = AVal.int (touch_aot_arm64_enc_ins_mov_typed rd rm) ∧
    touch_aot_arm64_enc_ins_add_imm (AVal.int rd) (AVal.int rn) (AVal.int imm12) =
      AVal.int (touch_aot_arm64_enc_ins_add_imm_typed rd rn imm12) ∧
    touch_aot_arm64_enc_ins_sub_imm (AVal.int rd) (AVal.int rn) (AVal.int imm12) =
      AVal.int (touch_aot_arm64_enc_ins_sub_imm_typed rd rn imm12) ∧
    touch_aot_arm64_enc_ins_adds_imm (AVal.int rd) (AVal.int rn) (AVal.int imm12) =
      AVal.int (touch_aot_arm64_enc_ins_adds_imm_typed rd rn imm12) ∧
    touch_aot_arm64_enc_ins_subs_imm (AVal.int rd) (AVal.int rn) (AVal.int imm12) =
      AVal.int (touch_aot_arm64_enc_ins_subs_imm_typed rd rn imm12) ∧
    touch_aot_arm64_enc_ins_cmp_imm (AVal.int rn) (AVal.int imm12) =
      AVal.int (touch_aot_arm64_enc_ins_cmp_imm_typed rn imm12) ∧
    touch_aot_arm64_enc_ins_cmn_imm (AVal.int rn) (AVal.int imm12) =
      AVal.int (touch_aot_arm64_enc_ins_cmn_imm_typed rn imm12) ∧
    touch_aot_arm64_enc_ins_movz (AVal.int rd) (AVal.int imm16) (AVal.int hw) =
      AVal.int (touch_aot_arm64_enc_ins_movz_typed rd imm16 hw) ∧
    touch_aot_arm64_enc_ins_movn (AVal.int rd) (AVal.int imm16) (AVal.int hw) =
      AVal.int (touch_aot_arm64_enc_ins_movn_typed rd imm16 hw) ∧
    touch_aot_arm64_enc_ins_movk (AVal.int rd) (AVal.int imm16) (AVal.int hw) =
      AVal.int (touch_aot_arm64_enc_ins_movk_typed rd imm16 hw) ∧
    touch_aot_arm64_enc_ins_b (AVal.int simm26) = AVal.int (touch_aot_arm64_enc_ins_b_typed simm26) ∧
    touch_aot_arm64_enc_ins_bl (AVal.int simm26) = AVal.int (touch_aot_arm64_enc_ins_bl_typed simm26) ∧
    touch_aot_arm64_enc_ins_bcond (AVal.int cc) (AVal.int simm19) =
      AVal.int (touch_aot_arm64_enc_ins_bcond_typed cc simm19) ∧
    touch_aot_arm64_enc_ins_ldr_x (AVal.int rt) (AVal.int rn) (AVal.int imm12) =
      AVal.int (touch_aot_arm64_enc_ins_ldr_x_typed rt rn imm12) ∧
    touch_aot_arm64_enc_ins_str_x (AVal.int rt) (AVal.int rn) (AVal.int imm12) =
      AVal.int (touch_aot_arm64_enc_ins_str_x_typed rt rn imm12) ∧
    touch_aot_arm64_enc_ins_ret (AVal.int rn) = AVal.int (touch_aot_arm64_enc_ins_ret_typed rn) ∧
    touch_aot_arm64_enc_ins_nop = AVal.int touch_aot_arm64_enc_ins_nop_typed ∧
    touch_aot_arm64_enc_ins_cset (AVal.int rd) (AVal.int cc) =
      AVal.int (touch_aot_arm64_enc_ins_cset_typed rd cc) ∧
    touch_aot_arm64_enc_ins_csel (AVal.int rd) (AVal.int rn) (AVal.int rm) (AVal.int cc) =
      AVal.int (touch_aot_arm64_enc_ins_csel_typed rd rn rm cc) := by
  have hk : ∀ c : Int, -1152921504606846976 ≤ c → c < 1152921504606846976 → inFix61 c := fun _ h1 h2 => ⟨h1, h2⟩
  have c1 : inFix61 1 := hk 1 (by decide) (by decide)
  have c5 : inFix61 5 := hk 5 (by decide) (by decide)
  have c10 : inFix61 10 := hk 10 (by decide) (by decide)
  have c12 : inFix61 12 := hk 12 (by decide) (by decide)
  have c15 : inFix61 15 := hk 15 (by decide) (by decide)
  have c16 : inFix61 16 := hk 16 (by decide) (by decide)
  have c21 : inFix61 21 := hk 21 (by decide) (by decide)
  have c4095 : inFix61 4095 := hk 4095 (by decide) (by decide)
  have c65535 : inFix61 65535 := hk 65535 (by decide) (by decide)
  have c524287 : inFix61 524287 := hk 524287 (by decide) (by decide)
  have c67108863 : inFix61 67108863 := hk 67108863 (by decide) (by decide)
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, ?_, rfl, ?_, ?_⟩
  · unfold touch_aot_arm64_enc_cc_invert touch_aot_arm64_enc_cc_invert_typed
    rw [aIn61_int_of_inFix61 hcc, aGuard_true, aFxXor_int hcc c1, aRet61_int_of_inFix61 (aFxXorInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_mov touch_aot_arm64_enc_ins_mov_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hrm, aGuard_true, aGuard_true,
        aFxShl_int hrm c16, aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (hk 2852127712 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_add_imm touch_aot_arm64_enc_ins_add_imm_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hrn, aIn61_int_of_inFix61 hi12,
        aGuard_true, aGuard_true, aGuard_true, aFxAnd_int hi12 c4095, aFxShl_int (aFxAndInt_inFix61 _ _) c10,
        aFxShl_int hrn c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 2432696320 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_sub_imm touch_aot_arm64_enc_ins_sub_imm_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hrn, aIn61_int_of_inFix61 hi12,
        aGuard_true, aGuard_true, aGuard_true, aFxAnd_int hi12 c4095, aFxShl_int (aFxAndInt_inFix61 _ _) c10,
        aFxShl_int hrn c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 3506438144 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_adds_imm touch_aot_arm64_enc_ins_adds_imm_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hrn, aIn61_int_of_inFix61 hi12,
        aGuard_true, aGuard_true, aGuard_true, aFxAnd_int hi12 c4095, aFxShl_int (aFxAndInt_inFix61 _ _) c10,
        aFxShl_int hrn c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 2969567232 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_subs_imm touch_aot_arm64_enc_ins_subs_imm_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hrn, aIn61_int_of_inFix61 hi12,
        aGuard_true, aGuard_true, aGuard_true, aFxAnd_int hi12 c4095, aFxShl_int (aFxAndInt_inFix61 _ _) c10,
        aFxShl_int hrn c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 4043309056 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_cmp_imm touch_aot_arm64_enc_ins_cmp_imm_typed
    rw [aIn61_int_of_inFix61 hrn, aIn61_int_of_inFix61 hi12, aGuard_true, aGuard_true,
        aFxAnd_int hi12 c4095, aFxShl_int (aFxAndInt_inFix61 _ _) c10, aFxShl_int hrn c5,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxShlInt_inFix61 _ _),
        aFxOr_int (hk 4043309087 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_cmn_imm touch_aot_arm64_enc_ins_cmn_imm_typed
    rw [aIn61_int_of_inFix61 hrn, aIn61_int_of_inFix61 hi12, aGuard_true, aGuard_true,
        aFxAnd_int hi12 c4095, aFxShl_int (aFxAndInt_inFix61 _ _) c10, aFxShl_int hrn c5,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxShlInt_inFix61 _ _),
        aFxOr_int (hk 2969567263 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_movz touch_aot_arm64_enc_ins_movz_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hi16, aIn61_int_of_inFix61 hhw,
        aGuard_true, aGuard_true, aGuard_true, aFxShl_int hhw c21, aFxAnd_int hi16 c65535,
        aFxShl_int (aFxAndInt_inFix61 _ _) c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 3531603968 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_movn touch_aot_arm64_enc_ins_movn_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hi16, aIn61_int_of_inFix61 hhw,
        aGuard_true, aGuard_true, aGuard_true, aFxShl_int hhw c21, aFxAnd_int hi16 c65535,
        aFxShl_int (aFxAndInt_inFix61 _ _) c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 2457862144 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_movk touch_aot_arm64_enc_ins_movk_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hi16, aIn61_int_of_inFix61 hhw,
        aGuard_true, aGuard_true, aGuard_true, aFxShl_int hhw c21, aFxAnd_int hi16 c65535,
        aFxShl_int (aFxAndInt_inFix61 _ _) c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 4068474880 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_b touch_aot_arm64_enc_ins_b_typed
    rw [aIn61_int_of_inFix61 hs26, aGuard_true, aFxAnd_int hs26 c67108863,
        aFxOr_int (hk 335544320 (by decide) (by decide)) (aFxAndInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_bl touch_aot_arm64_enc_ins_bl_typed
    rw [aIn61_int_of_inFix61 hs26, aGuard_true, aFxAnd_int hs26 c67108863,
        aFxOr_int (hk 2483027968 (by decide) (by decide)) (aFxAndInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_bcond touch_aot_arm64_enc_ins_bcond_typed
    rw [aIn61_int_of_inFix61 hcc, aIn61_int_of_inFix61 hs19, aGuard_true, aGuard_true,
        aFxAnd_int hs19 c524287, aFxShl_int (aFxAndInt_inFix61 _ _) c5, aFxAnd_int hcc c15,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxAndInt_inFix61 _ _),
        aFxOr_int (hk 1409286144 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_ldr_x touch_aot_arm64_enc_ins_ldr_x_typed
    rw [aIn61_int_of_inFix61 hrt, aIn61_int_of_inFix61 hrn, aIn61_int_of_inFix61 hi12,
        aGuard_true, aGuard_true, aGuard_true, aFxAnd_int hi12 c4095, aFxShl_int (aFxAndInt_inFix61 _ _) c10,
        aFxShl_int hrn c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrt,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 4181721088 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_str_x touch_aot_arm64_enc_ins_str_x_typed
    rw [aIn61_int_of_inFix61 hrt, aIn61_int_of_inFix61 hrn, aIn61_int_of_inFix61 hi12,
        aGuard_true, aGuard_true, aGuard_true, aFxAnd_int hi12 c4095, aFxShl_int (aFxAndInt_inFix61 _ _) c10,
        aFxShl_int hrn c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrt,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 4177526784 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_ret touch_aot_arm64_enc_ins_ret_typed
    rw [aIn61_int_of_inFix61 hrn, aGuard_true, aFxShl_int hrn c5,
        aFxOr_int (hk 3596550144 (by decide) (by decide)) (aFxShlInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_cset touch_aot_arm64_enc_ins_cset_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hcc, aGuard_true, aGuard_true,
        aFxXor_int hcc c1, aFxShl_int (aFxXorInt_inFix61 _ _) c12,
        aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (hk 2594113504 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]
  · unfold touch_aot_arm64_enc_ins_csel touch_aot_arm64_enc_ins_csel_typed
    rw [aIn61_int_of_inFix61 hrd, aIn61_int_of_inFix61 hrn, aIn61_int_of_inFix61 hrm, aIn61_int_of_inFix61 hcc,
        aGuard_true, aGuard_true, aGuard_true, aGuard_true,
        aFxShl_int hrm c16, aFxAnd_int hcc c15, aFxShl_int (aFxAndInt_inFix61 _ _) c12,
        aFxShl_int hrn c5, aFxOr_int (aFxShlInt_inFix61 _ _) hrd,
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (aFxShlInt_inFix61 _ _) (aFxOrInt_inFix61 _ _),
        aFxOr_int (hk 2592079872 (by decide) (by decide)) (aFxOrInt_inFix61 _ _),
        aRet61_int_of_inFix61 (aFxOrInt_inFix61 _ _)]

/-- T35: Public `AVal` <-> `_typed` semantic bridges for all 3 `layout_v2.aln` roots plus
    `am-lazy-is-viewport-covered` under `inFix61`. -/
theorem t35_aval_layout_v2_bridge (h v cw x w y ch fh lb sp wo ws : Int)
    (hh : inFix61 h) (hv : inFix61 v) (hcw : inFix61 cw) (hx : inFix61 x) (hw : inFix61 w)
    (hm : inFix61 ((cw - x) - w))
    (hy : inFix61 y) (hch : inFix61 ch) (hfh : inFix61 fh) (hlb : inFix61 lb) (hsp : inFix61 sp)
    (hwo : inFix61 wo) (hws : inFix61 ws) (hyfh : inFix61 (y + fh)) :
    touch_layout_v2_varlist_clamp_height (AVal.int h) =
      AVal.int (touch_layout_v2_varlist_clamp_height_typed h) ∧
    touch_layout_v2_lv2_len (AVal.int v) =
      AVal.int (touch_layout_v2_lv2_len_typed v) ∧
    touch_layout_v2_layout_mirror_rtl_x (AVal.int cw) (AVal.int x) (AVal.int w) =
      AVal.int (touch_layout_v2_layout_mirror_rtl_x_typed cw x w) ∧
    touch_proto_ids_am_lazy_is_viewport_covered
      (AVal.int y) (AVal.int ch) (AVal.int fh) (AVal.int lb) (AVal.int sp) (AVal.int wo) (AVal.int ws) =
      aBool (touch_proto_ids_am_lazy_is_viewport_covered_typed y ch fh lb sp wo ws) := by
  have h061 : inFix61 0 := by unfold inFix61 aFxHalf; omega
  have h1661 : inFix61 16 := by unfold inFix61 aFxHalf; omega
  have h6561 : inFix61 65536 := by unfold inFix61 aFxHalf; omega
  have hqmax61 : inFix61 536870911 := by unfold inFix61 aFxHalf; omega
  have hmask61 : inFix61 (-536870912) := by unfold inFix61 aFxHalf; omega
  refine ⟨?_, ?_, ?_, ?_⟩
  · unfold touch_layout_v2_varlist_clamp_height touch_layout_v2_varlist_clamp_height_typed
    rw [aIn61_int_of_inFix61 hh]
    simp only [aGuard_true, touch_proto_ids_am_lazy_item_h_min, touch_proto_ids_am_lazy_item_h_max,
               touch_proto_ids_am_lazy_item_h_min_typed, touch_proto_ids_am_lazy_item_h_max_typed,
               aRet61_int_of_inFix61 h1661, aRet61_int_of_inFix61 h6561, aval_clamp_int hh h1661 h6561]
    have hbd := t16_clamp_i64_bounds_and_idempotent h 16 65536 (by omega)
    have hlo := hbd.1; have hhi := hbd.2.1
    exact aRet61_int_of_inFix61 (by unfold inFix61 aFxHalf; omega)
  · unfold touch_layout_v2_lv2_len touch_layout_v2_lv2_len_typed
    rw [aIn61_int_of_inFix61 hv, aFxAnd_int hv hmask61]
    simp only [aGuard_true, aNumEq, aTruth_aBool_eq, touch_proto_ids_am_q4_coord_max,
               touch_proto_ids_am_q4_coord_max_typed, aRet61_int_of_inFix61 hqmax61,
               aval_clamp_int hv h061 hqmax61, aBool_ite_dite_val]
    by_cases h0 : aFxAndInt v (-536870912) = 0
    · simp only [h0, ↓reduceDIte, aRet61_int_of_inFix61 hv]
    · have hbd := t16_clamp_i64_bounds_and_idempotent v 0 536870911 (by omega)
      have hlo := hbd.1; have hhi := hbd.2.1
      simp only [h0, ↓reduceDIte]
      exact aRet61_int_of_inFix61 (by unfold inFix61 aFxHalf; omega)
  · have _ := hm
    have heq_mod : ∀ a b : Int, Int.emod a b = a % b := fun _ _ => rfl
    have hwrap_in : ∀ n : Int, inFix61 (aFxWrap n) := by
      intro n; unfold inFix61 aFxWrap aFxModVal aFxHalf; simp only [heq_mod]
      by_cases hge : n % 2305843009213693952 ≥ 1152921504606846976
      · simp only [hge, ↓reduceIte]; omega
      · simp only [hge, ↓reduceIte]; omega
    have hfxsub_in : ∀ a b : Int, inFix61 (aFxSubInt a b) := fun a b => hwrap_in _
    have hfxsub_int : ∀ {a b : Int}, inFix61 a → inFix61 b →
        aFxSub (AVal.int a) (AVal.int b) = AVal.int (aFxSubInt a b) := by
      intro a b ha hb
      have ha' : aIsFix a = true := by unfold aIsFix; unfold inFix61 aFxHalf at ha; simp only [Bool.and_eq_true, decide_eq_true_eq]; omega
      have hb' : aIsFix b = true := by unfold aIsFix; unfold inFix61 aFxHalf at hb; simp only [Bool.and_eq_true, decide_eq_true_eq]; omega
      simp only [aFxSub, ha', hb', Bool.and_self, ↓reduceIte]
    unfold touch_layout_v2_layout_mirror_rtl_x touch_layout_v2_layout_mirror_rtl_x_typed
    rw [aIn61_int_of_inFix61 hcw, aIn61_int_of_inFix61 hx, aIn61_int_of_inFix61 hw]
    simp only [aGuard_true]
    rw [hfxsub_int hcw hx, hfxsub_int (hfxsub_in _ _) hw]
    exact aRet61_int_of_inFix61 (hfxsub_in _ _)
  · unfold touch_proto_ids_am_lazy_is_viewport_covered touch_proto_ids_am_lazy_is_viewport_covered_typed
    rw [aIn61_int_of_inFix61 hy, aIn61_int_of_inFix61 hch, aIn61_int_of_inFix61 hfh,
        aIn61_int_of_inFix61 hlb, aIn61_int_of_inFix61 hsp, aIn61_int_of_inFix61 hwo,
        aIn61_int_of_inFix61 hws]
    simp only [aGuard_true, aSub, aAdd, aval_clamp_int hy h061 hch, aval_clamp_int hyfh h061 hch,
               aLt, aTruth_aBool_eq, aBool_ite_dite_val, aGt, aGe, aLe, aBool_or_self, aBool_and_self]
    by_cases hoob : (decide (y < 0) || decide (y > if _h : ch - fh < 0 then 0 else ch - fh)) = true
    · simp only [hoob, ↓reduceIte, ↓reduceDIte]; rfl
    · simp only [hoob, ↓reduceIte, ↓reduceDIte]
      by_cases hemp : touch_proto_ids_am_clamp_i64_typed y 0 ch ≥ touch_proto_ids_am_clamp_i64_typed (y + fh) 0 ch
      · simp only [hemp, decide_true, ↓reduceIte, ↓reduceDIte]; rfl
      · simp only [hemp, decide_false, Bool.false_eq_true, ↓reduceIte, ↓reduceDIte]

-- ===========================================================================
-- Mandatory `#print axioms` audit for every single public theorem (35/35)
-- ===========================================================================

#print axioms t1_profile_valid_exact
#print axioms t2_profile_view_count_and_admitted
#print axioms t3_profile_view_monotone
#print axioms t4_profile_prop_i32_str_disjoint
#print axioms t5_profile_prop_i32_monotone
#print axioms t6_profile_prop_str_monotone
#print axioms t7_prop_i32_default_always_valid
#print axioms t8_prop_i32_out_of_range_rejected
#print axioms t9_event_hole10_permanently_rejected
#print axioms t10_lifecycle_ui_v1_only_never_bindable
#print axioms t11_event_bindable_implies_view_and_event_admitted
#print axioms t12_native_event_only_on_native_view
#print axioms t13_event_admitted_monotone
#print axioms t14_event_bindable_monotone
#print axioms t15_effect_and_cap_mask_monotone
#print axioms t16_clamp_i64_bounds_and_idempotent
#print axioms t17_lazy_phys_surface_double_window_span
#print axioms t18_lazy_max_rows_bounded
#print axioms t19_lazy_worst_vis_rows_bounded
#print axioms t20_lazy_logical_base_bounded
#print axioms t21_lazy_viewport_covered_rejects_oob
#print axioms t22_cc_invert_involutive
#print axioms t23_ins_add_sub_imm_u32_and_distinct
#print axioms t24_ins_cmp_cmn_imm_rd_xzr_and_distinct
#print axioms t25_ins_movz_movn_movk_u32_and_disjoint
#print axioms t26_ins_b_bl_bcond_u32_and_disjoint
#print axioms t27_ins_ldr_str_x_u32_and_disjoint
#print axioms t28_ins_ret_nop_cset_csel_u32_and_fields
#print axioms t29_varlist_clamp_height_and_lv2_len_bounds
#print axioms t30_layout_mirror_rtl_x_involutive
#print axioms t31_legacy_prop_helpers_and_i_mob_range
#print axioms t32_ins_mov_u32_injective_and_distinct
#print axioms t33_aval_proto_ids_bridge
#print axioms t34_aval_arm64_enc_bridge
#print axioms t35_aval_layout_v2_bridge

-- Concrete positive/negative witnesses over the real extracted code.
private theorem touch_extracted_witness_ok :
    touch_proto_ids_am_profile_valid_p_typed 2 = true ∧
    touch_proto_ids_am_profile_event_admitted_p_typed 2 19 = true ∧
    touch_proto_ids_am_profile_event_bindable_p_typed 2 12 18 = true ∧
    touch_proto_ids_am_prop_is_i32_typed 17 = true ∧
    touch_proto_ids_am_prop_is_str_typed 105 = true ∧
    touch_proto_ids_am_i_mob_in_range_typed 0 = true ∧
    touch_proto_ids_am_lazy_is_viewport_covered_typed 100 10000 500 0 2000 0 2000 = true ∧
    touch_aot_arm64_enc_ins_nop_typed = 3573751839 ∧
    touch_aot_arm64_enc_ins_ret_typed 30 = 3596551104 ∧
    touch_aot_arm64_enc_ins_mov_typed 0 1 = 2852193248 ∧
    touch_layout_v2_layout_mirror_rtl_x_typed 390 16 100 = 274 := by
  decide

private theorem touch_extracted_witness_rej :
    touch_proto_ids_am_profile_valid_p_typed 3 = false ∧
    touch_proto_ids_am_profile_event_admitted_p_typed 2 10 = false ∧
    touch_proto_ids_am_profile_event_bindable_p_typed 2 0 18 = false ∧
    touch_proto_ids_am_profile_event_bindable_p_typed 2 12 19 = false ∧
    touch_proto_ids_am_prop_i32_valid_p_typed 33 0 = false ∧
    touch_proto_ids_am_lazy_is_viewport_covered_typed (-1) 10000 500 0 2000 0 2000 = false := by
  decide

end TouchExtractedProof
