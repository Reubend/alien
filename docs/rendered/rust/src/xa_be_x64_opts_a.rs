// [Alien pure view (rust) | 171 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// src/xa_be_x64_opts_a.aln -- x86-64 AIR-L Backend Kit: Backend Optimizations Part A (section 8b: liveness rewriter, br-clean, stub/ddb, dead-slot-stores, lcse, loop rotation)
/// Shard of the x86-64 AIR-L backend kit (src/xa_be_x64.aln holds the module overview and shard list);
/// pure Stage-0, xa-be-x64- namespace.
/// Map a known fixed call arity `k` (0..5) to the SysV GPR argument mask plus `r10`, `rsp`, `rbp`, `r12`, `r13`.
pub fn xa_be_x64_lv_arity_use_mask(k: Val) -> Val {
    match k {
        0 => {
            13360
        }
        1 => {
            13488
        }
        2 => {
            13552
        }
        3 => {
            13556
        }
        4 => {
            13558
        }
        5 => {
            13814
        }
        _ => {
            14326
        }
    }
}

/// Return the exact conservative GPR use mask read by a direct call to `tgt` (using `call-arity-m` and known RT ABIs).
pub fn xa_be_x64_lv_call_use_mask(tgt: Val, call_arity_m: Val) -> Val {
    let arity = (if call_arity_m.is_none() { None } else { call_arity_m.get(tgt) });
    if ((tgt == "rt_tail_guard_chk") || (tgt == "rt_tail_guard")) {
        65535
    } else if ((tgt == "rt_call_clo") || (tgt == "rt_call_clo_vec")) {
        13556
    } else if (!arity.is_none()) {
        xa_be_x64_lv_arity_use_mask(arity)
    } else if (stringp(tgt) && (tgt.len() >= 4) && al_truthy(&(string_eq_at(tgt, 0, "rt_")))) {
        if ((tgt == "rt_prim_oob") ||
            (tgt == "rt_prim_oob_val") ||
            (tgt == "rt_div_zero") ||
            (tgt == "rt_gc_oom") ||
            (tgt == "rt_sandbox_fuel_err") ||
            (tgt == "rt_sb_stack_err") ||
            (tgt == "rt_err_catch_depth")) {
            13360
        } else if (tgt == "rt_fatal_str") {
            13488
        } else if al_truthy(&(xa_be_x64_rt_variadic_p(tgt))) {
            13552
        } else if ((tgt == "rt_err_type") ||
            (tgt == "rt_err_pair") ||
            (tgt == "rt_err_not_num") ||
            (tgt == "rt_err_i64_val") ||
            (tgt == "rt_err_arity") ||
            (tgt == "rt_err_i64raw_ovf") ||
            (tgt == "rt_err_not_str") ||
            (tgt == "rt_err_not_vec") ||
            (tgt == "rt_err_not_map") ||
            (tgt == "rt_err_not_slice") ||
            (tgt == "rt_err_notfn") ||
            (tgt == "rt_err_expects")) {
            13552
        } else {
            let rk = xa_be_x64_rt_fixed_arity_1(tgt);
            if (rk >= 0) {
                (xa_be_x64_lv_arity_use_mask(rk) & 64511)
            } else {
                14326
            }
        }
    } else if (stringp(tgt) && (tgt.len() >= 4) && al_truthy(&(string_eq_at(tgt, 0, "xfn_")))) {
        14326
    } else {
        14327
    }
}

/// A lane of -1 was never written. Some cold-call root checks distinguish an absent lane from an explicit zero.
pub fn xa_be_x64_lv_get(live_in: Val, bid: Val) -> Val {
    let v = al_vec_ref(live_in, bid);
    if (v < 0) {
        None
    } else {
        v
    }
}

/// Compute the 17-bit liveness mask (bits 0..15 = GPRs, bit 16 = RFLAGS) immediately BEFORE `ins` given `live` after.
/// Conservatively over-approximates reads and under-approximates defs for every x86-64 IR opcode 0..176. A call also
/// reads the GC root registers rbx/r14/r15 (49160): a callee saves them into GC-scanned slots, so the nil scrub of a
/// dead arena pointer before `rt_arena_exit` (xa-be-x64-emit-arena-exit) must never be deleted as a dead def.
pub fn xa_be_x64_lv_step(ins: Val, live: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 51 | 191 | 75 | 186 => {
            live
        }
        5 | 6 => {
            let tgt = nth(2, ins);
            let tbid = lbl_to_bid.get(tgt);
            let t_raw = (if tbid.is_none() { None } else { xa_be_x64_lv_get(live_in_m, tbid) });
            let t_in = (if (!tbid.is_none()) { (if t_raw.is_none() { 0 } else { t_raw }) } else { (if (tgt == "rt_sb_stack_err") { 13360 } else { 65535 }) });
            (live | (65536 | t_in))
        }
        7 | 8 => {
            let tgt = head(tail(ins));
            let tbid = lbl_to_bid.get(tgt);
            if (!tbid.is_none()) {
                let tr = xa_be_x64_lv_get(live_in_m, tbid);
                if tr.is_none() {
                    0
                } else {
                    tr
                }
            } else {
                ((ret_mask & 49160) | xa_be_x64_lv_call_use_mask(tgt, call_arity_m))
            }
        }
        21 => {
            ret_mask
        }
        60 => {
            65535
        }
        9 => {
            let tgt = head(tail(ins));
            if (tgt == "rt_tail_guard_chk") {
                65535
            } else {
                ((live & 61496) | (49160 | xa_be_x64_lv_call_use_mask(tgt, call_arity_m)))
            }
        }
        59 => {
            ((live & 61496) | (63486 | al_wrap((1 << (head(tail(ins)) & 63)))))
        }
        1 => {
            ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        2 | 14 | 38 | 135 | 143 | 245 | 261 => {
            ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        3 | 39 | 136 | 144 => {
            (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
        }
        4 | 15 | 16 | 70 | 80 | 84 | 93 | 132 => {
            (live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63)))))
        }
        10 | 13 => {
            ((live & 65535) | al_wrap((1 << (head(tail(ins)) & 63))))
        }
        11 | 12 | 31 | 32 | 33 => {
            let db = al_wrap((1 << (head(tail(ins)) & 63)));
            if al_truthy(&(xa_peep_nop_p(ins))) {
                (live | db)
            } else {
                ((live & 65535) | db)
            }
        }
        17 | 71 | 79 | 92 => {
            (live | al_wrap((1 << (nth(2, ins) & 63))))
        }
        18 => {
            (live | (16 | al_wrap((1 << (head(tail(ins)) & 63)))))
        }
        19 => {
            ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | 16)
        }
        20 => {
            (live | 16)
        }
        22 | 28 => {
            ((live & 65535) | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
        }
        263 => {
            (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
        }
        23 | 24 | 25 | 26 => {
            ((live & 65535) | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
        }
        27 | 163 => {
            let d = head(tail(ins));
            let s = nth(2, ins);
            if (d == s) {
                (live & (131071 ^ (65536 | al_wrap((1 << (d & 63))))))
            } else {
                ((live & 65535) | (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63)))))
            }
        }
        29 | 30 => {
            (live | (65536 | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))))
        }
        34 | 35 | 36 | 61 | 62 | 137 | 183 | 138 | 207 | 141 => {
            (live | al_wrap((1 << (head(tail(ins)) & 63))))
        }
        37 => {
            (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
        }
        40 | 42 | 44 | 187 | 120 | 148 | 246 | 247 => {
            ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
        }
        41 | 43 | 45 | 188 | 190 | 248 => {
            (live | (al_wrap((1 << (head(tail(ins)) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))))
        }
        196 | 197 | 210 => {
            (live | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
        }
        211 => {
            (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
        }
        52 => {
            ((live & (131071 ^ 4)) | 1)
        }
        54 | 55 => {
            (live | 194)
        }
        243 | 244 => {
            (live | 131)
        }
        56 | 77 | 78 | 189 | 139 => {
            ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        57 | 58 | 67 => {
            (live | (2 | al_wrap((1 << (head(tail(ins)) & 63)))))
        }
        63 | 64 => {
            ((live & (131071 ^ 5)) | (1 | al_wrap((1 << (head(tail(ins)) & 63)))))
        }
        65 | 66 | 238 => {
            (live | (5 | al_wrap((1 << (head(tail(ins)) & 63)))))
        }
        68 => {
            (live & (131071 ^ 5))
        }
        69 => {
            ((live & (131071 ^ (65536 | al_wrap((1 << (head(tail(ins)) & 63)))))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        72 | 73 => {
            (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
        }
        74 => {
            ((live & 65535) | (1 | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))))
        }
        76 => {
            (live | (65536 | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))))
        }
        140 => {
            (live | (65536 | al_wrap((1 << (nth(2, ins) & 63)))))
        }
        142 => {
            (live | al_wrap((1 << (head(tail(ins)) & 63))))
        }
        145 => {
            ((live & (131071 ^ al_wrap((1 << (nth(2, ins) & 63))))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        150 => {
            live
        }
        91 => {
            (live & 65535)
        }
        81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 171 => {
            (live | al_wrap((1 << (nth(2, ins) & 63))))
        }
        96 | 98 | 107 | 115 | 122 | 128 | 151 => {
            (live | al_wrap((1 << (head(tail(ins)) & 63))))
        }
        82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 94 | 99 | 100 | 101 | 102 | 105 | 108 | 109 | 110 | 112 | 113 | 116 | 117 | 118 | 119 | 123 | 124 | 125 | 129 | 130 | 131 | 133 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 172 | 173 | 174 | 175 | 176 | 179 | 180 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 262 | 264 | 265 => {
            live
        }
        _ => {
            131071
        }
    }
}

/// Summarize reversed straight-line IR (calls read the GC roots just as in `lv-step`).
/// Return packed `(use | kill << 17)`, or pair it with the unconsumed tail at the first conditional branch.
pub fn xa_be_x64_lv_body_ud(rev_body: Val, u: Val, k: Val, call_arity_m: Val) -> Val {
    if rev_body.is_none() {
        (u | al_wrap((k << 17)))
    } else {
        let ins = head(rev_body);
        let op = head(ins);
        let rem = tail(rev_body);
        match op {
            5 | 6 => {
                cons((u | al_wrap((k << 17))), rev_body)
            }
            0 | 51 | 191 | 75 | 186 | 150 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 94 | 99 | 100 | 101 | 102 | 105 | 108 | 109 | 110 | 112 | 113 | 116 | 117 | 118 | 119 | 123 | 124 | 125 | 129 | 130 | 131 | 133 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 172 | 173 | 174 | 175 | 176 | 179 | 180 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 262 | 264 | 265 => {
                xa_be_x64_lv_body_ud(rem, u, k, call_arity_m)
            }
            9 => {
                let tgt = head(tail(ins));
                if (tgt == "rt_tail_guard_chk") {
                    xa_be_x64_lv_body_ud(rem, 65535, (k | 65536), call_arity_m)
                } else {
                    xa_be_x64_lv_body_ud(rem, ((u & 61496) | (49160 | xa_be_x64_lv_call_use_mask(tgt, call_arity_m))), (k | 69575), call_arity_m)
                }
            }
            59 => {
                xa_be_x64_lv_body_ud(rem, ((u & 61496) | (63486 | al_wrap((1 << (head(tail(ins)) & 63))))), (k | 69575), call_arity_m)
            }
            1 | 2 | 14 | 38 | 56 | 77 | 78 | 189 | 135 | 139 | 143 | 245 | 261 => {
                let db = al_wrap((1 << (head(tail(ins)) & 63)));
                xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | al_wrap((1 << (nth(2, ins) & 63)))), (k | db), call_arity_m)
            }
            3 | 39 | 136 | 144 | 72 | 73 => {
                xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))), k, call_arity_m)
            }
            4 | 15 | 16 | 70 | 80 | 84 | 93 | 132 => {
                let db = al_wrap((1 << (head(tail(ins)) & 63)));
                xa_be_x64_lv_body_ud(rem, (u & (131071 ^ db)), (k | db), call_arity_m)
            }
            10 | 13 => {
                xa_be_x64_lv_body_ud(rem, ((u & 65535) | al_wrap((1 << (head(tail(ins)) & 63)))), (k | 65536), call_arity_m)
            }
            11 | 12 | 31 | 32 | 33 => {
                let db = al_wrap((1 << (head(tail(ins)) & 63)));
                if al_truthy(&(xa_peep_nop_p(ins))) {
                    xa_be_x64_lv_body_ud(rem, (u | db), k, call_arity_m)
                } else {
                    xa_be_x64_lv_body_ud(rem, ((u & 65535) | db), (k | 65536), call_arity_m)
                }
            }
            17 | 71 | 79 | 92 => {
                xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (nth(2, ins) & 63)))), k, call_arity_m)
            }
            18 => {
                xa_be_x64_lv_body_ud(rem, (u | (16 | al_wrap((1 << (head(tail(ins)) & 63))))), k, call_arity_m)
            }
            19 => {
                let db = al_wrap((1 << (head(tail(ins)) & 63)));
                xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | 16), (k | db), call_arity_m)
            }
            20 => {
                xa_be_x64_lv_body_ud(rem, (u | 16), k, call_arity_m)
            }
            22 | 23 | 24 | 25 | 26 | 28 => {
                xa_be_x64_lv_body_ud(rem, ((u & 65535) | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))), (k | 65536), call_arity_m)
            }
            263 => {
                xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))), k, call_arity_m)
            }
            27 | 163 => {
                let d = head(tail(ins));
                let s = nth(2, ins);
                if (d == s) {
                    let db = (65536 | al_wrap((1 << (d & 63))));
                    xa_be_x64_lv_body_ud(rem, (u & (131071 ^ db)), (k | db), call_arity_m)
                } else {
                    xa_be_x64_lv_body_ud(rem, ((u & 65535) | (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63))))), (k | 65536), call_arity_m)
                }
            }
            29 | 30 => {
                xa_be_x64_lv_body_ud(rem, (u | (65536 | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))), k, call_arity_m)
            }
            34 | 35 | 36 | 61 | 62 | 137 | 183 | 138 | 207 => {
                xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (head(tail(ins)) & 63)))), k, call_arity_m)
            }
            141 => {
                let d = head(tail(ins));
                if (pairp(rem) && (head(head(rem)) == 140) && (nth(2, head(rem)) == d)) {
                    let db = al_wrap((1 << (d & 63)));
                    xa_be_x64_lv_body_ud(tail(rem), ((u & (131071 ^ db)) | 65536), (k | db), call_arity_m)
                } else {
                    xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (d & 63)))), k, call_arity_m)
                }
            }
            142 | 96 | 98 | 107 | 115 | 122 | 128 | 151 => {
                xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (head(tail(ins)) & 63)))), k, call_arity_m)
            }
            37 => {
                xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))), k, call_arity_m)
            }
            40 | 42 | 44 | 187 | 120 | 148 | 246 | 247 => {
                let db = al_wrap((1 << (head(tail(ins)) & 63)));
                xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))), (k | db), call_arity_m)
            }
            41 | 43 | 45 | 188 | 190 | 248 => {
                xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))), k, call_arity_m)
            }
            52 => {
                xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ 4)) | 1), (k | 4), call_arity_m)
            }
            54 | 55 => {
                xa_be_x64_lv_body_ud(rem, (u | 194), k, call_arity_m)
            }
            243 | 244 => {
                xa_be_x64_lv_body_ud(rem, (u | 131), k, call_arity_m)
            }
            57 | 58 | 67 => {
                xa_be_x64_lv_body_ud(rem, (u | (2 | al_wrap((1 << (head(tail(ins)) & 63))))), k, call_arity_m)
            }
            63 | 64 => {
                xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ 5)) | (1 | al_wrap((1 << (head(tail(ins)) & 63))))), (k | 5), call_arity_m)
            }
            65 | 66 | 238 => {
                xa_be_x64_lv_body_ud(rem, (u | (5 | al_wrap((1 << (head(tail(ins)) & 63))))), k, call_arity_m)
            }
            68 => {
                xa_be_x64_lv_body_ud(rem, (u & (131071 ^ 5)), (k | 5), call_arity_m)
            }
            69 => {
                let db = (65536 | al_wrap((1 << (head(tail(ins)) & 63))));
                xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | al_wrap((1 << (nth(2, ins) & 63)))), (k | db), call_arity_m)
            }
            74 => {
                xa_be_x64_lv_body_ud(rem, ((u & 65535) | (1 | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))), (k | 65536), call_arity_m)
            }
            76 => {
                xa_be_x64_lv_body_ud(rem, (u | (65536 | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))), k, call_arity_m)
            }
            140 => {
                xa_be_x64_lv_body_ud(rem, (u | (65536 | al_wrap((1 << (nth(2, ins) & 63))))), k, call_arity_m)
            }
            145 => {
                let db = al_wrap((1 << (nth(2, ins) & 63)));
                xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | al_wrap((1 << (nth(3, ins) & 63)))), (k | db), call_arity_m)
            }
            91 => {
                xa_be_x64_lv_body_ud(rem, (u & 65535), (k | 65536), call_arity_m)
            }
            81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 171 => {
                xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (nth(2, ins) & 63)))), k, call_arity_m)
            }
            196 | 197 | 210 => {
                xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))), k, call_arity_m)
            }
            211 => {
                xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))), k, call_arity_m)
            }
            _ => {
                xa_be_x64_lv_body_ud(rem, 131071, k, call_arity_m)
            }
        }
    }
}

/// Split a flat x86-64 IR list into basic blocks at labels and unconditional terminators (keeping mid-block jccs
/// inside their block to keep block counts small), dropping unreferenced local labels inline (preserving `cold-first`),
/// tracking per-block `has-jcc-p` and whole-function `mv-ret-p` in a single pass.
// !unique: lbl_map: !map
pub fn xa_be_x64_lv_split(xs: Val, ref_m: Val, cold_first: Val, bid: Val, cur_lbls: Val, cur_rev: Val, cur_jcc: Val, mv_p: Val, blks_acc: Val, lbl_map: HashMap<Val, Val>) -> Val {
    if xs.is_none() {
        let b_final = if (cur_lbls.is_none() && cur_rev.is_none()) {
            blks_acc
        } else {
            cons(vec![bid, reverse(cur_lbls), cur_rev, None, cur_jcc], blks_acc)
        };
        vec![reverse(b_final), lbl_map, mv_p]
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 0) {
            let lbl = nth(1, ins);
            if ((!ref_m.is_none()) &&
                al_truthy(&(xa_be_x64_peep_local_lbl_p(lbl))) &&
                (!ref_m.contains_key(lbl)) &&
                (!(ins == cold_first))) {
                xa_be_x64_lv_split(tail(xs), ref_m, cold_first, bid, cur_lbls, cur_rev, cur_jcc, mv_p, blks_acc, lbl_map)
            } else if cur_rev.is_none() {
                xa_be_x64_lv_split(tail(xs), ref_m, cold_first, bid, cons(ins, cur_lbls), None, None, mv_p, blks_acc, map_put(lbl_map, lbl, bid))
            } else {
                let nbid = al_wrap((bid + 1));
                xa_be_x64_lv_split(tail(xs), ref_m, cold_first, nbid, vec![ins], None, None, mv_p, cons(vec![bid, reverse(cur_lbls), cur_rev, true, cur_jcc], blks_acc), map_put(lbl_map, lbl, nbid))
            }
        } else if ((op == 7) || (op == 8) || (op == 21) || (op == 60)) {
            let nbid = al_wrap((bid + 1));
            xa_be_x64_lv_split(tail(xs), ref_m, cold_first, nbid, None, None, None, mv_p, cons(vec![bid, reverse(cur_lbls), cons(ins, cur_rev), None, cur_jcc], blks_acc), lbl_map)
        } else if ((op == 5) || (op == 6)) {
            xa_be_x64_lv_split(tail(xs), ref_m, cold_first, bid, cur_lbls, cons(ins, cur_rev), true, mv_p, blks_acc, lbl_map)
        } else {
            let mv1 = if al_truthy(&(mv_p)) {
                mv_p
            } else {
                (
                    ((op == 71) && ((nth(1, ins) == 216) || (nth(1, ins) == 224))) ||
                    ((op == 70) && (nth(2, ins) == 224))
                )
            };
            xa_be_x64_lv_split(tail(xs), ref_m, cold_first, bid, cur_lbls, cons(ins, cur_rev), cur_jcc, mv1, blks_acc, lbl_map)
        }
    }
}

/// Pre-resolve each mid-block conditional branch and summarize the straight-line segment after it.
/// The segments are consumed backwards, in the same order as the original instruction transfers.
// local
fn xa_be_x64_lv_jcc_segments(rev_body: Val, lbl_to_bid: Val, call_arity_m: Val, acc: Val) -> Val {
    let uk = xa_be_x64_lv_body_ud(rev_body, 0, 0, call_arity_m);
    if (!pairp(uk)) {
        cons(uk, reverse(acc))
    } else {
        let rest = tail(uk);
        let tgt = nth(2, head(rest));
        let bid = lbl_to_bid.get(tgt);
        let edge = (if bid.is_none() { (if (tgt == "rt_sb_stack_err") { -13361 } else { -65536 }) } else { bid });
        xa_be_x64_lv_jcc_segments(tail(rest), lbl_to_bid, call_arity_m, cons(cons(head(uk), edge), acc))
    }
}

/// Prepare the terminal transfer and the ordered straight-line summaries of a block with internal branches.
// local
fn xa_be_x64_lv_prep_jcc(rev_insts: Val, lbl_to_bid: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let ins = head(rev_insts);
    let op = head(ins);
    match op {
        7 | 8 => {
            let tgt = head(tail(ins));
            let bid = lbl_to_bid.get(tgt);
            let segs = xa_be_x64_lv_jcc_segments(tail(rev_insts), lbl_to_bid, call_arity_m, None);
            if bid.is_none() {
                vec![
                    head(segs),
                    3,
                    ((ret_mask & 49160) | xa_be_x64_lv_call_use_mask(tgt, call_arity_m)),
                    tail(segs)
                ]
            } else {
                vec![head(segs), 2, bid, tail(segs)]
            }
        }
        21 | 60 => {
            let segs = xa_be_x64_lv_jcc_segments(tail(rev_insts), lbl_to_bid, call_arity_m, None);
            vec![head(segs), 3, (if (op == 21) { ret_mask } else { 65535 }), tail(segs)]
        }
        _ => {
            let segs = xa_be_x64_lv_jcc_segments(rev_insts, lbl_to_bid, call_arity_m, None);
            vec![head(segs), 0, 0, tail(segs)]
        }
    }
}

/// Precompute body and terminal transfers once so the sweeps visit only blocks and conditional edges.
pub fn xa_be_x64_lv_prep_blks(blks_list: Val, lbl_to_bid: Val, call_arity_m: Val, ret_mask: Val, acc: Val) -> Val {
    if blks_list.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b = head(blks_list);
        let rev_insts = b[2];
        let ft_p = b[3];
        let has_jcc = b[4];
        if al_truthy(&(has_jcc)) {
            let summary = xa_be_x64_lv_prep_jcc(rev_insts, lbl_to_bid, call_arity_m, ret_mask);
            let uk = head(summary);
            xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons(vec![b[0], b[1], rev_insts, ft_p, (uk & 131071), (uk >> 17), 4, tail(summary)], acc))
        } else {
            let last_ins = (if pairp(rev_insts) { head(rev_insts) } else { None });
            let lop = (if last_ins.is_none() { -1 } else { head(last_ins) });
            if ((lop == 7) || (lop == 8)) {
                let tgt = nth(1, last_ins);
                let tbid = lbl_to_bid.get(tgt);
                let uk = xa_be_x64_lv_body_ud(tail(rev_insts), 0, 0, call_arity_m);
                if (!tbid.is_none()) {
                    xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons(vec![b[0], b[1], rev_insts, None, (uk & 131071), (uk >> 17), 2, tbid], acc))
                } else {
                    xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons(
                        vec![
                            b[0],
                            b[1],
                            rev_insts,
                            None,
                            (uk & 131071),
                            (uk >> 17),
                            3,
                            ((ret_mask & 49160) | xa_be_x64_lv_call_use_mask(tgt, call_arity_m))
                        ],
                        acc
                    ))
                }
            } else if (lop == 21) {
                let uk = xa_be_x64_lv_body_ud(tail(rev_insts), 0, 0, call_arity_m);
                xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons(vec![b[0], b[1], rev_insts, None, (uk & 131071), (uk >> 17), 3, ret_mask], acc))
            } else if (lop == 60) {
                let uk = xa_be_x64_lv_body_ud(tail(rev_insts), 0, 0, call_arity_m);
                xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons(vec![b[0], b[1], rev_insts, None, (uk & 131071), (uk >> 17), 3, 65535], acc))
            } else {
                let uk = xa_be_x64_lv_body_ud(rev_insts, 0, 0, call_arity_m);
                xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons(vec![b[0], b[1], rev_insts, ft_p, (uk & 131071), (uk >> 17), 0, 0], acc))
            }
        }
    }
}

/// Apply the precomputed straight-line transfer after the terminator or the last internal edge.
// local
fn xa_be_x64_lv_block_in(blk: Val, tail_in: Val) -> Val {
    (blk[4] | (tail_in & (131071 ^ blk[5])))
}

/// Apply each cached conditional edge, threading ownership back to the descending block sweep.
// local
// !unique: live_in: !i64-vec
fn xa_be_x64_lv_sweep_jcc(blks: Val, i: Val, nb: Val, live_in: Vec<i64>, iter: Val, chg: Val, segs: Val, live: Val) -> Val {
    if segs.is_none() {
        let old = al_vec_ref(live_in, i);
        let new_in = xa_be_x64_lv_block_in(al_vec_ref(blks, i), live);
        if (new_in == (if (old < 0) { 0 } else { old })) {
            xa_be_x64_lv_sweep(blks, al_wrap((i - 1)), nb, live_in, iter, chg)
        } else {
            xa_be_x64_lv_sweep(blks, al_wrap((i - 1)), nb, i64_vec_set(live_in, i, new_in), iter, true)
        }
    } else {
        let seg = head(segs);
        let uk = head(seg);
        let edge = tail(seg);
        let edge_in = (if (edge < 0) { al_wrap((-1 - edge)) } else { al_vec_ref(live_in, edge) });
        let v = ((uk & 131071) | (live & (131071 ^ (uk >> 17))));
        xa_be_x64_lv_sweep_jcc(blks, i, nb, live_in, iter, chg, tail(segs), (65536 | (v | (if (edge_in < 0) { 0 } else { edge_in }))))
    }
}

/// Sweep backwards using dense live-in masks. Keep the original update order and 24-sweep fail-closed bound.
// local
// !unique: live_in: !i64-vec
fn xa_be_x64_lv_sweep(blks: Val, i: Val, nb: Val, live_in: Vec<i64>, iter: Val, chg: Val) -> Val {
    if (i < 0) {
        if (!al_truthy(&(chg))) {
            live_in
        } else if (iter >= 23) {
            None
        } else {
            xa_be_x64_lv_sweep(blks, al_wrap((nb - 1)), nb, live_in, al_wrap((iter + 1)), None)
        }
    } else {
        let blk = al_vec_ref(blks, i);
        let tk0 = blk[6];
        let ta0 = blk[7];
        let mixed_p = (tk0 == 4);
        let tk = (if al_truthy(&(mixed_p)) { head(ta0) } else { tk0 });
        let ta = (if al_truthy(&(mixed_p)) { nth(1, ta0) } else { ta0 });
        let next = al_wrap((i + 1));
        let raw = {
            match tk {
                0 => {
                    if (al_truthy(&(blk[3])) && (next < nb)) {
                        al_vec_ref(live_in, next)
                    } else {
                        0
                    }
                }
                2 => {
                    al_vec_ref(live_in, ta)
                }
                _ => {
                    ta
                }
            }
        };
        let tail_in = (if (raw < 0) { 0 } else { raw });
        if al_truthy(&(mixed_p)) {
            xa_be_x64_lv_sweep_jcc(blks, i, nb, live_in, iter, chg, nth(2, ta0), tail_in)
        } else {
            let old = al_vec_ref(live_in, i);
            let new_in = xa_be_x64_lv_block_in(blk, tail_in);
            if (new_in == (if (old < 0) { 0 } else { old })) {
                xa_be_x64_lv_sweep(blks, al_wrap((i - 1)), nb, live_in, iter, chg)
            } else {
                xa_be_x64_lv_sweep(blks, al_wrap((i - 1)), nb, i64_vec_set(live_in, i, new_in), iter, true)
            }
        }
    }
}

/// Solve from an untouched live-in table; retain unwritten lanes for the cold-call root analysis.
pub fn xa_be_x64_lv_solve(blks: Val, nb: Val) -> Val {
    xa_be_x64_lv_sweep(blks, al_wrap((nb - 1)), nb, vec![-1; (nb) as usize], 0, None)
}

/// Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination is dead
/// (respecting stack-only loads for non-faulting safety and requiring flags dead for flag-setting ops).
pub fn xa_be_x64_lv_dead_def_p(ins: Val, live: Val) -> Val {
    let op = head(ins);
    match op {
        1 | 4 | 14 | 15 | 16 | 56 | 70 | 141 | 148 => {
            let d = nth(1, ins);
            ((!(d == 4)) && ((!(d == 5)) && ((live & al_wrap((1 << (d & 63)))) == 0)))
        }
        76 | 140 | 145 => {
            let d = nth(2, ins);
            ((!(d == 4)) && ((!(d == 5)) && ((live & al_wrap((1 << (d & 63)))) == 0)))
        }
        2 | 38 | 135 | 143 | 245 | 261 => {
            let d = nth(1, ins);
            (
                (nth(2, ins) == 5) &&
                (
                    numberp(nth(3, ins)) &&
                    (
                        (nth(3, ins) < 0) &&
                        ((!(d == 4)) && ((!(d == 5)) && ((live & al_wrap((1 << (d & 63)))) == 0)))
                    )
                )
            )
        }
        11 | 12 | 23 | 24 | 25 | 26 | 27 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 61 | 62 | 69 | 77 | 137 | 183 | 138 | 207 | 163 => {
            let d = nth(1, ins);
            (
                (!(d == 4)) &&
                ((!(d == 5)) && (((live & al_wrap((1 << (d & 63)))) == 0) && ((live & 65536) == 0)))
            )
        }
        _ => {
            None
        }
    }
}

/// Retarget a single-def producer instruction's destination GPR from `r` to `dst`, returning the rewritten
/// instruction (or `'drop` if `(1 dst dst)`), or nil when `ins` is not a retargetable producer of `r`.
pub fn xa_be_x64_lv_retarget_prod(ins: Val, r: Val, dst: Val, flag_free_only_p: Val) -> Val {
    let op = head(ins);
    match op {
        1 => {
            if (nth(1, ins) == r) {
                if (dst == nth(2, ins)) {
                    sym("drop")
                } else {
                    vec![1, dst, nth(2, ins)]
                }
            } else {
                None
            }
        }
        4 | 15 | 16 | 56 | 70 | 80 | 84 | 93 | 132 => {
            if (nth(1, ins) == r) {
                vec![op, dst, nth(2, ins)]
            } else {
                None
            }
        }
        2 | 14 | 38 | 135 | 143 | 245 | 261 => {
            if ((nth(1, ins) == r) && (!((nth(2, ins) == 5) && numberp(nth(3, ins)) && (nth(3, ins) >= 16)))) {
                vec![op, dst, nth(2, ins), nth(3, ins)]
            } else {
                None
            }
        }
        145 => {
            if (nth(2, ins) == r) {
                vec![145, nth(1, ins), dst, nth(3, ins)]
            } else {
                None
            }
        }
        148 => {
            if (nth(1, ins) == r) {
                vec![148, dst, nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins)]
            } else {
                None
            }
        }
        40 | 42 | 44 | 187 | 120 | 246 | 247 => {
            if (nth(1, ins) == r) {
                let t4 = tail(tail(tail(tail(ins))));
                if pairp(t4) {
                    vec![op, dst, nth(2, ins), nth(3, ins), head(t4)]
                } else {
                    vec![op, dst, nth(2, ins), nth(3, ins)]
                }
            } else {
                None
            }
        }
        163 => {
            if ((!al_truthy(&(flag_free_only_p))) && (nth(1, ins) == r) && (nth(2, ins) == r)) {
                vec![163, dst, dst]
            } else {
                None
            }
        }
        69 | 78 | 189 | 139 => {
            if ((!al_truthy(&(flag_free_only_p))) && (nth(1, ins) == r)) {
                vec![op, dst, nth(2, ins)]
            } else {
                None
            }
        }
        77 => {
            if ((!al_truthy(&(flag_free_only_p))) && (nth(1, ins) == r)) {
                vec![77, dst, nth(2, ins), nth(3, ins)]
            } else {
                None
            }
        }
        _ => {
            None
        }
    }
}

/// Retarget a 2-op read-modify-write ALU instruction on `r` to operate on `dst` (when `dst` is not its rhs).
pub fn xa_be_x64_lv_retarget_rmw(ins: Val, r: Val, dst: Val) -> Val {
    let op = head(ins);
    match op {
        11 | 12 | 31 | 32 | 33 | 34 | 35 | 36 => {
            if (nth(1, ins) == r) {
                vec![op, dst, nth(2, ins)]
            } else {
                None
            }
        }
        61 | 62 => {
            if (nth(1, ins) == r) {
                vec![op, dst]
            } else {
                None
            }
        }
        23 | 24 | 25 | 26 | 27 | 37 => {
            if ((nth(1, ins) == r) && (!(nth(2, ins) == dst))) {
                vec![op, dst, (if (nth(2, ins) == r) { dst } else { nth(2, ins) })]
            } else {
                None
            }
        }
        _ => {
            None
        }
    }
}

/// Extract the read GPR bitmask of a flag-free producer instruction (for 1-instruction commute hazard check).
pub fn xa_be_x64_lv_prod_use_mask(ins: Val) -> Val {
    match head(ins) {
        1 | 2 | 14 | 38 | 56 | 135 | 143 | 245 | 261 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        145 => {
            al_wrap((1 << (nth(3, ins) & 63)))
        }
        40 | 42 | 44 | 187 | 120 | 148 | 246 | 247 => {
            (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        _ => {
            0
        }
    }
}

/// Fold `(14 r base disp)` into a directly following memory op `ins1` whose base is `r` (when `r` is dead after `ins1`,
/// even when `dst != r`), returning the folded memory op or nil.
pub fn xa_be_x64_lv_fold_lea_mem(r: Val, base: Val, disp: Val, ins1: Val) -> Val {
    let op1 = head(ins1);
    if (((op1 == 2) || (op1 == 38) || (op1 == 135) || (op1 == 143) || (op1 == 245) || (op1 == 261)) &&
        (nth(2, ins1) == r)) {
        let sum_2 = (disp + nth(3, ins1));
        if (al_truthy(&(xa_be_x64_i32_fits(sum_2))) && (!((base == 5) && (sum_2 < 0)))) {
            vec![op1, nth(1, ins1), base, sum_2]
        } else {
            None
        }
    } else if (((op1 == 3) || (op1 == 39) || (op1 == 136) || (op1 == 144)) &&
        (nth(1, ins1) == r) &&
        (!(nth(3, ins1) == r))) {
        let sum_2 = (disp + nth(2, ins1));
        if (al_truthy(&(xa_be_x64_i32_fits(sum_2))) && (!((base == 5) && (sum_2 < 0)))) {
            vec![op1, base, sum_2, nth(3, ins1)]
        } else {
            None
        }
    } else if (((op1 == 40) ||
            (op1 == 42) ||
            (op1 == 44) ||
            (op1 == 187) ||
            (op1 == 120) ||
            (op1 == 246) ||
            (op1 == 247)) &&
        (nth(2, ins1) == r) &&
        (!(nth(3, ins1) == r)) &&
        al_truthy(&(xa_be_x64_sib_regs_ok_p(base, nth(3, ins1))))) {
        let t4 = tail(tail(tail(tail(ins1))));
        let disp2 = (if pairp(t4) { head(t4) } else { 0 });
        let sum_2 = (disp + disp2);
        if (al_truthy(&(xa_be_x64_i32_fits(sum_2))) && (!((base == 5) && (sum_2 < 0)))) {
            if (sum_2 == 0) {
                vec![op1, nth(1, ins1), base, nth(3, ins1)]
            } else {
                vec![op1, nth(1, ins1), base, nth(3, ins1), sum_2]
            }
        } else {
            None
        }
    } else if (((op1 == 41) || (op1 == 43) || (op1 == 45) || (op1 == 188) || (op1 == 248)) &&
        (nth(1, ins1) == r) &&
        (!(nth(2, ins1) == r)) &&
        (!(nth(3, ins1) == r)) &&
        al_truthy(&(xa_be_x64_sib_regs_ok_p(base, nth(2, ins1))))) {
        let t4 = tail(tail(tail(tail(ins1))));
        let disp2 = (if pairp(t4) { head(t4) } else { 0 });
        let sum_2 = (disp + disp2);
        if (al_truthy(&(xa_be_x64_i32_fits(sum_2))) && (!((base == 5) && (sum_2 < 0)))) {
            if (sum_2 == 0) {
                vec![op1, base, nth(2, ins1), nth(3, ins1)]
            } else {
                vec![op1, base, nth(2, ins1), nth(3, ins1), sum_2]
            }
        } else {
            None
        }
    } else if ((op1 == 148) &&
        (nth(2, ins1) == r) &&
        (!(nth(3, ins1) == r)) &&
        al_truthy(&(xa_be_x64_sib_regs_ok_p(base, nth(3, ins1))))) {
        let sum_2 = (disp + nth(5, ins1));
        if (al_truthy(&(xa_be_x64_i32_fits(sum_2))) && (!((base == 5) && (sum_2 < 0)))) {
            vec![148, nth(1, ins1), base, nth(3, ins1), nth(4, ins1), sum_2]
        } else {
            None
        }
    } else {
        xa_be_x64_lv_fold_lea_idx(r, base, disp, ins1)
    }
}

/// True when the value a `lea r, ...` leaves in `r` is dead after memory op `o0` (`l0` = live after `o0`): `r` is not
/// live there, or `o0` is a load or `lea-sib` overwriting `r` after forming its address from it.
pub fn xa_be_x64_lv_lea_dies_p(r: Val, o0: Val, l0: Val) -> Val {
    if ((l0 & al_wrap((1 << (r & 63)))) == 0) {
        true
    } else {
        if pairp(o0) {
            {
                match head(o0) {
                    2 | 38 | 135 | 143 | 245 | 261 | 40 | 42 | 44 | 187 | 120 | 148 | 246 | 247 => {
                        (nth(1, o0) == r)
                    }
                    _ => {
                        None
                    }
                }
            }
        } else {
            None
        }
    }
}

/// Index scale (1, 4 or 8) of indexed load or store opcode `op`, or 0 for any other opcode.
// local
fn xa_be_x64_lv_idx_scale(op: Val) -> Val {
    match op {
        40 | 41 | 187 | 188 | 246 | 247 | 248 => {
            1
        }
        42 | 43 | 120 => {
            4
        }
        44 | 45 => {
            8
        }
        _ => {
            0
        }
    }
}

/// Fold `(14 r base disp)` into a directly following indexed load, store or `lea-sib` `ins1` that uses `r` only as its
/// index (the caller proves `r` dead after `ins1`): `[b + (base + disp) * sc + d2]` is `[b + base * sc + (d2 + disp * sc)]`
/// in wrapping 64-bit address arithmetic. The new index is never rsp, rbp or r11 and the memory base is never rbp, so no
/// frame-slot access shape changes. Returns the folded instruction or nil.
// local
fn xa_be_x64_lv_fold_lea_idx(r: Val, base: Val, disp: Val, ins1: Val) -> Val {
    let op1 = head(ins1);
    let sc = (if (op1 == 148) { al_wrap((1 << (nth(4, ins1) & 63))) } else { xa_be_x64_lv_idx_scale(op1) });
    if ((sc == 0) || (base == 4) || (base == 5) || (base == 11) || (!numberp(disp))) {
        None
    } else if (((op1 == 40) ||
            (op1 == 42) ||
            (op1 == 44) ||
            (op1 == 187) ||
            (op1 == 120) ||
            (op1 == 246) ||
            (op1 == 247)) &&
        (nth(3, ins1) == r) &&
        (!(nth(2, ins1) == r)) &&
        (!(nth(2, ins1) == 5)) &&
        al_truthy(&(xa_be_x64_sib_regs_ok_p(nth(2, ins1), base)))) {
        let sum_2 = (xa_idx_disp(ins1) + (disp * sc));
        if (!al_truthy(&(xa_be_x64_i32_fits(sum_2)))) {
            None
        } else if (sum_2 == 0) {
            vec![op1, nth(1, ins1), nth(2, ins1), base]
        } else {
            vec![op1, nth(1, ins1), nth(2, ins1), base, sum_2]
        }
    } else if (((op1 == 41) || (op1 == 43) || (op1 == 45) || (op1 == 188) || (op1 == 248)) &&
        (nth(2, ins1) == r) &&
        (!(nth(1, ins1) == r)) &&
        (!(nth(3, ins1) == r)) &&
        (!(nth(1, ins1) == 5)) &&
        al_truthy(&(xa_be_x64_sib_regs_ok_p(nth(1, ins1), base)))) {
        let sum_2 = (xa_idx_disp(ins1) + (disp * sc));
        if (!al_truthy(&(xa_be_x64_i32_fits(sum_2)))) {
            None
        } else if (sum_2 == 0) {
            vec![op1, nth(1, ins1), base, nth(3, ins1)]
        } else {
            vec![op1, nth(1, ins1), base, nth(3, ins1), sum_2]
        }
    } else if ((op1 == 148) &&
        (nth(3, ins1) == r) &&
        (!(nth(2, ins1) == r)) &&
        (!(nth(2, ins1) == 5)) &&
        al_truthy(&(xa_be_x64_sib_regs_ok_p(nth(2, ins1), base)))) {
        let sum_2 = (nth(5, ins1) + (disp * sc));
        if al_truthy(&(xa_be_x64_i32_fits(sum_2))) {
            vec![148, nth(1, ins1), nth(2, ins1), base, nth(4, ins1), sum_2]
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether a flag-free instruction `ins` touches (reads or writes) register `r` (for `setcc+cmovcc` collapse).
pub fn xa_be_x64_lv_transp_touches_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    match op {
        4 | 15 | 16 => {
            (nth(1, ins) == r)
        }
        1 | 2 | 14 | 38 | 135 | 143 | 245 | 261 => {
            ((nth(1, ins) == r) || (nth(2, ins) == r))
        }
        148 => {
            ((nth(1, ins) == r) || ((nth(2, ins) == r) || (nth(3, ins) == r)))
        }
        _ => {
            true
        }
    }
}

/// Check whether `ins` is a pure flag-free GPR/load op safe to keep across `setcc+movzx+test+cmovcc` collapse.
pub fn xa_be_x64_lv_cmov_transp_p(ins: Val) -> Val {
    match head(ins) {
        1 | 2 | 4 | 14 | 15 | 16 | 38 | 135 | 143 | 245 | 261 | 148 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Scan up to `rem` flag-transparent instructions after `test r, r` to find a `(76 "e"|"ne" dst src)` with flags dead.
pub fn xa_be_x64_lv_find_cmov_post(xs: Val, ls: Val, rem: Val, post_acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let x = head(xs);
        let lx = head(ls);
        let op = head(x);
        if ((op == 76) && ((nth(1, x) == "e") || (nth(1, x) == "ne")) && ((lx & 65536) == 0)) {
            vec![reverse(post_acc), x, lx, tail(xs), tail(ls)]
        } else if ((rem > 0) && al_truthy(&(xa_be_x64_lv_cmov_transp_p(x)))) {
            xa_be_x64_lv_find_cmov_post(tail(xs), tail(ls), al_wrap((rem - 1)), cons(x, post_acc))
        } else {
            None
        }
    }
}

/// Scan up to `rem` flag-transparent instructions (not touching `r`) after `movzx-rb r` to find `(28 r r)` + `cmovcc`.
pub fn xa_be_x64_lv_find_cmov_pre(r: Val, xs: Val, ls: Val, rem: Val, pre_acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let x = head(xs);
        let lx = head(ls);
        let op = head(x);
        if ((op == 28) && (nth(1, x) == r) && (nth(2, x) == r) && ((lx & al_wrap((1 << (r & 63)))) == 0)) {
            let post = xa_be_x64_lv_find_cmov_post(tail(xs), tail(ls), 2, None);
            if post.is_none() {
                None
            } else {
                cons(reverse(pre_acc), post)
            }
        } else if ((rem > 0) &&
            al_truthy(&(xa_be_x64_lv_cmov_transp_p(x))) &&
            (!(al_truthy(&(xa_be_x64_lv_transp_touches_p(x, r)))))) {
            xa_be_x64_lv_find_cmov_pre(r, tail(xs), tail(ls), al_wrap((rem - 1)), cons(x, pre_acc))
        } else {
            None
        }
    }
}

/// Prepend a reversed list of rewritten instructions onto `(out . out-lives)` recomputing exact live-after masks.
pub fn xa_be_x64_lv_prepend_rewritten(rev_xs: Val, live: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    if rev_xs.is_none() {
        vec![live, out, out_lives]
    } else {
        let x = head(rev_xs);
        let nl = xa_be_x64_lv_step(x, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        xa_be_x64_lv_prepend_rewritten(tail(rev_xs), nl, cons(x, out), cons(live, out_lives), lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    }
}

/// Return the bitmask of GPRs read or written by a straight-line instruction allowed inside spill-cache promotion, or -1 if disallowed.
pub fn xa_be_x64_lv_sc_rw_mask(ins: Val, off: Val) -> Val {
    let op = head(ins);
    match op {
        1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 37 | 56 | 77 | 163 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        4 | 10 | 11 | 12 | 13 | 15 | 16 | 31 | 32 | 33 | 34 | 35 | 36 | 61 | 62 | 70 | 141 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        71 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        150 => {
            0
        }
        2 | 38 | 135 | 143 | 245 | 261 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        14 => {
            if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
            }
        }
        3 | 39 | 136 | 144 => {
            if ((nth(1, ins) == 5) &&
                (nth(2, ins) <= al_wrap((off + 7))) &&
                (nth(2, ins) >= al_wrap((off - 7)))) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
            }
        }
        142 => {
            if ((nth(1, ins) == 5) &&
                (nth(2, ins) <= al_wrap((off + 7))) &&
                (nth(2, ins) >= al_wrap((off - 7)))) {
                -1
            } else {
                al_wrap((1 << (nth(1, ins) & 63)))
            }
        }
        40 | 42 | 44 | 187 | 120 | 246 | 247 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
        }
        196 | 197 | 210 => {
            (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        211 => {
            if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
            }
        }
        148 => {
            if ((nth(2, ins) == 5) && (nth(5, ins) < 0)) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
            }
        }
        41 | 43 | 45 | 188 | 190 | 248 => {
            if (nth(1, ins) == 5) {
                -1
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
            }
        }
        76 => {
            (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        140 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        145 => {
            (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        _ => {
            -1
        }
    }
}

/// Pick a free caller-saved GPR from `(10 0 1 2 6 7 8 9)` not set in `busy-m`, preferring `pref` when eligible.
pub fn xa_be_x64_lv_pick_free_sc(pref: Val, busy_m: Val, cands: Val) -> Val {
    if ((pref >= 0) &&
        ((pref == 0) ||
            (pref == 1) ||
            (pref == 2) ||
            (pref == 6) ||
            (pref == 7) ||
            (pref == 8) ||
            (pref == 9) ||
            (pref == 10)) &&
        ((busy_m & al_wrap((1 << (pref & 63)))) == 0)) {
        pref
    } else if cands.is_none() {
        -1
    } else if ((busy_m & al_wrap((1 << (head(cands) & 63)))) == 0) {
        head(cands)
    } else {
        xa_be_x64_lv_pick_free_sc(-1, busy_m, tail(cands))
    }
}

/// Scan up to `steps` straight-line instructions after `(3 5 off 11)` for a reload `(2 r_use 5 off)` where a free
/// caller-saved GPR can cache `[rbp+off]` in place of `r11`, avoiding the store-to-load reload stall.
pub fn xa_be_x64_lv_sc_find(xs: Val, ls: Val, off: Val, steps: Val, busy_m: Val, mid_rev: Val) -> Val {
    if (xs.is_none() || (steps <= 0)) {
        None
    } else {
        let x = head(xs);
        let lx = head(ls);
        let xop = head(x);
        if ((xop == 2) &&
            (nth(2, x) == 5) &&
            (nth(3, x) == off) &&
            (!(nth(1, x) == 4)) &&
            (!(nth(1, x) == 5))) {
            let r_use = nth(1, x);
            let rf = xa_be_x64_lv_pick_free_sc(r_use, busy_m, vec![10, 0, 1, 2, 6, 7, 8, 9]);
            if (rf < 0) {
                None
            } else {
                vec![rf, r_use, mid_rev, lx, tail(xs), tail(ls)]
            }
        } else {
            let rw = xa_be_x64_lv_sc_rw_mask(x, off);
            if (rw < 0) {
                None
            } else {
                xa_be_x64_lv_sc_find(tail(xs), tail(ls), off, al_wrap((steps - 1)), (busy_m | (lx | rw)), cons(x, mid_rev))
            }
        }
    }
}

/// Try Rule 5/5b/5c/6 when the next emitted instruction `o0` is a register move `(1 dst r)` with `r` dead in `l0`,
/// True when `ins` is the `movsxd dst, r11d` second half of a Wave 4A-3 caller-stack `raw-i32` load pair.
// local
fn xa_be_x64_lv_stk_i32_p(ins: Val, rem: Val) -> Val {
    (
        pairp(ins) &&
        (
            (head(ins) == 145) &&
            (
                (nth(1, ins) == 32) &&
                (
                    (nth(3, ins) == 11) &&
                    (
                        pairp(rem) &&
                        (
                            pairp(head(rem)) &&
                            (
                                (head(head(rem)) == 135) &&
                                (
                                    (nth(1, head(rem)) == 11) &&
                                    ((nth(2, head(rem)) == 5) && (numberp(nth(3, head(rem))) && (nth(3, head(rem)) >= 16)))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when any leaf-clone tagged `div`/`idiv` (`(65|66 rd (xa-div nm aloc bloc))`) within `steps` instructions of `xs`
/// names `(gpr . r)` as its AIR operand location, so copy-retargeting must not eliminate the write to `r`.
// local
fn xa_be_x64_lv_div_tag_uses_p(xs: Val, r: Val, steps: Val) -> Val {
    if (xs.is_none() || (steps <= 0)) {
        None
    } else {
        let x = head(xs);
        let op = head(x);
        if (op == 50) {
            xa_be_x64_lv_div_tag_uses_p(tail(xs), r, steps)
        } else if ((op == 0) || (op == 7) || (op == 8)) {
            None
        } else if (((op == 65) || (op == 66)) && pairp(tail(tail(x)))) {
            let tag = nth(2, x);
            if (pairp(tag) &&
                al_eq(head(tag), sym("xa-div")) &&
                ((nth(2, tag) == cons(sym("gpr"), r)) || (nth(3, tag) == cons(sym("gpr"), r)))) {
                true
            } else {
                xa_be_x64_lv_div_tag_uses_p(tail(xs), r, al_wrap((steps - 1)))
            }
        } else {
            xa_be_x64_lv_div_tag_uses_p(tail(xs), r, al_wrap((steps - 1)))
        }
    }
}

/// returning `(list next-rem nlive new-out new-lives)` or nil.
pub fn xa_be_x64_lv_try_mov_next(ins: Val, op: Val, rem: Val, o0: Val, l0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let dst = nth(1, o0);
    let r = nth(2, o0);
    if ((dst == r) ||
        (dst == 4) ||
        (dst == 5) ||
        (r == 4) ||
        (r == 5) ||
        (!((l0 & al_wrap((1 << (r & 63)))) == 0)) ||
        al_truthy(&(xa_be_x64_lv_div_tag_uses_p(tail(out), r, 12)))) {
        None
    } else {
        let rw1 = if al_truthy(&(xa_be_x64_lv_stk_i32_p(ins, rem))) {
            None
        } else {
            xa_be_x64_lv_retarget_prod(ins, r, dst, None)
        };
        if (!rw1.is_none()) {
            if al_eq(rw1, sym("drop")) {
                vec![rem, l0, tail(out), tail(out_lives)]
            } else {
                let nlive = xa_be_x64_lv_step(rw1, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                vec![rem, nlive, cons(rw1, tail(out)), cons(l0, tail(out_lives))]
            }
        } else if (((op == 23) || (op == 25) || (op == 26) || (op == 27) || (op == 37)) &&
            (nth(1, ins) == r) &&
            (nth(2, ins) == dst)) {
            let nins = vec![op, dst, r];
            let nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
        } else if (((op == 11) || (op == 12)) &&
            (nth(1, ins) == r) &&
            ((l0 & 65536) == 0) &&
            (!(pairp(rem) && (head(head(rem)) == 15) && (nth(1, head(rem)) == r))) &&
            al_truthy(&({
                let disp = (if (op == 11) { nth(2, ins) } else { al_wrap((0 - nth(2, ins))) });
                xa_be_x64_i32_fits(disp)
            }))) {
            let disp = (if (op == 11) { nth(2, ins) } else { al_wrap((0 - nth(2, ins))) });
            let nins = (if (disp == 0) { vec![1, dst, r] } else { vec![14, dst, r, disp] });
            let nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
        } else if ((op == 23) &&
            (nth(1, ins) == r) &&
            ((l0 & 65536) == 0) &&
            al_truthy(&({
                let s = nth(2, ins);
                ((!(s == 4)) && ((!(s == 5)) && ((!((r & 7) == 4)) || (!((s & 7) == 4)))))
            }))) {
            let s = nth(2, ins);
            let swp = ((s & 7) == 4);
            let nins = vec![
                148,
                dst,
                (if al_truthy(&(swp)) { s } else { r }),
                (if al_truthy(&(swp)) { r } else { s }),
                0,
                0
            ];
            let nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
        } else if ((op == 4) || (op == 15) || (op == 16)) {
            xa_be_x64_lv_fold_const_swap(ins, op, rem, o0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        } else if pairp(rem) {
            let alu_rw = xa_be_x64_lv_retarget_rmw(ins, r, dst);
            if (alu_rw.is_none() || al_truthy(&(xa_be_x64_lv_stk_i32_p(head(rem), tail(rem))))) {
                None
            } else {
                let prod_rw = xa_be_x64_lv_retarget_prod(head(rem), r, dst, None);
                if prod_rw.is_none() {
                    None
                } else {
                    let l_mid = xa_be_x64_lv_step(alu_rw, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                    if al_eq(prod_rw, sym("drop")) {
                        vec![tail(rem), l_mid, cons(alu_rw, tail(out)), cons(l0, tail(out_lives))]
                    } else {
                        let l_pre = xa_be_x64_lv_step(prod_rw, l_mid, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                        vec![
                            tail(rem),
                            l_pre,
                            cons(prod_rw, cons(alu_rw, tail(out))),
                            cons(l_mid, cons(l0, tail(out_lives)))
                        ]
                    }
                }
            }
        } else {
            None
        }
    }
}

/// Destination GPR written by a retargetable single-def producer instruction, or -1 otherwise.
// local
fn xa_be_x64_lv_prod_dst(ins: Val) -> Val {
    let op = head(ins);
    match op {
        1 | 2 | 4 | 14 | 15 | 16 | 38 | 40 | 42 | 44 | 56 | 69 | 70 | 77 | 78 | 80 | 84 | 93 | 120 | 132 | 135 | 139 | 143 | 148 | 187 | 189 | 245 | 246 | 247 | 261 => {
            nth(1, ins)
        }
        163 => {
            if (nth(1, ins) == nth(2, ins)) {
                nth(1, ins)
            } else {
                -1
            }
        }
        145 => {
            nth(2, ins)
        }
        _ => {
            -1
        }
    }
}

/// Scan up to 3 independent straight-line ops past `ins` (producing `r`) for a terminal `(1 dst r)` with `r` dead,
/// retargeting `ins` in place without reordering loads/stores. Returns `(list nlive new-out new-lives)` or nil.
// local
fn xa_be_x64_lv_retarget_scan(ins: Val, r: Val, xs: Val, ls: Val, touched: Val, steps: Val, mid_rev: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let x = head(xs);
        let lx = head(ls);
        if (pairp(mid_rev) &&
            (head(x) == 1) &&
            (nth(2, x) == r) &&
            al_truthy(&({
                let dst = nth(1, x);
                (
                    (!(dst == r)) &&
                    (
                        (!(dst == 4)) &&
                        (
                            (!(dst == 5)) &&
                            (
                                ((lx & al_wrap((1 << (r & 63)))) == 0) &&
                                ((touched & (al_wrap((1 << (r & 63))) | al_wrap((1 << (dst & 63))))) == 0)
                            )
                        )
                    )
                )
            }))) {
            let rw = xa_be_x64_lv_retarget_prod(ins, r, nth(1, x), None);
            if rw.is_none() {
                None
            } else {
                let all_rev = (if al_eq(rw, sym("drop")) { mid_rev } else { xa_append_fast(mid_rev, vec![rw]) });
                xa_be_x64_lv_prepend_rewritten(all_rev, lx, tail(xs), tail(ls), lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            }
        } else if (steps <= 0) {
            None
        } else {
            let mw = xa_be_x64_lv_straight_rw_mask(x);
            if ((mw < 0) || (!((mw & al_wrap((1 << (r & 63)))) == 0))) {
                None
            } else {
                xa_be_x64_lv_retarget_scan(ins, r, tail(xs), tail(ls), (touched | mw), al_wrap((steps - 1)), cons(x, mid_rev), lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            }
        }
    }
}

/// Try Rule 5d/7 (1-op add/sub->lea commute past `o0`, or in-place producer retarget across 1..3 independent ops),
/// returning `(list nlive new-out new-lives)` or nil.
pub fn xa_be_x64_lv_try_mov_next2(ins: Val, op: Val, rem: Val, o0: Val, o1: Val, l1: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let op0 = head(o0);
    let dst = (if pairp(o1) { nth(1, o1) } else { -1 });
    let r = (if pairp(o1) { nth(2, o1) } else { -1 });
    if (pairp(o1) &&
        (head(o1) == 1) &&
        (!(dst == r)) &&
        (!(dst == 4)) &&
        (!(dst == 5)) &&
        (!(r == 4)) &&
        (!(r == 5)) &&
        ((l1 & al_wrap((1 << (r & 63)))) == 0) &&
        ((op == 11) || (op == 12)) &&
        (nth(1, ins) == r) &&
        (!(pairp(rem) && (head(head(rem)) == 15) && (nth(1, head(rem)) == r))) &&
        ((l1 & 65536) == 0) &&
        ((op0 == 1) || (op0 == 2) || (op0 == 4) || (op0 == 14)) &&
        (!(nth(1, o0) == r)) &&
        (!(nth(1, o0) == dst)) &&
        ((op0 == 4) || (!(nth(2, o0) == r))) &&
        al_truthy(&(xa_be_x64_i32_fits((if (op == 11) { nth(2, ins) } else { al_wrap((0 - nth(2, ins))) }))))) {
        let disp = (if (op == 11) { nth(2, ins) } else { al_wrap((0 - nth(2, ins))) });
        let nins = (if (disp == 0) { vec![1, dst, r] } else { vec![14, dst, r, disp] });
        let l_mid = xa_be_x64_lv_step(nins, l1, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        let nlive = xa_be_x64_lv_step(o0, l_mid, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        vec![nlive, cons(o0, cons(nins, tail(tail(out)))), cons(l_mid, cons(l1, tail(tail(out_lives))))]
    } else {
        let pr = xa_be_x64_lv_prod_dst(ins);
        if ((pr < 0) || (pr == 4) || (pr == 5) || al_truthy(&(xa_be_x64_lv_stk_i32_p(ins, rem)))) {
            None
        } else {
            xa_be_x64_lv_retarget_scan(ins, pr, out, out_lives, 0, 3, None, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        }
    }
}

/// Return the 16-bit GPR read/write mask for a straight-line instruction with no implicit GPRs, or -1 otherwise.
pub fn xa_be_x64_lv_straight_rw_mask(ins: Val) -> Val {
    match head(ins) {
        1 | 2 | 14 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 37 | 38 | 56 | 69 | 77 | 78 | 189 | 135 | 139 | 143 | 245 | 261 | 163 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        4 | 10 | 11 | 12 | 13 | 15 | 16 | 31 | 32 | 33 | 34 | 35 | 36 | 61 | 62 | 70 | 80 | 84 | 93 | 96 | 98 | 107 | 115 | 122 | 128 | 132 | 137 | 183 | 138 | 207 | 141 | 142 | 151 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        71 | 79 | 81 | 92 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 140 | 171 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        3 | 39 | 136 | 144 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        40 | 41 | 42 | 43 | 44 | 187 | 45 | 188 | 190 | 120 | 148 | 246 | 247 | 248 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
        }
        196 | 197 | 210 => {
            (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        211 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        76 | 145 => {
            (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        150 => {
            0
        }
        _ => {
            -1
        }
    }
}

/// True when `(145 w r r)` is followed within `steps` straight-line instructions not touching `r` by an equal-or-narrower
/// store of `r` (not using `r` as base or index) after which `r` is dead in `ls`.
// local
fn xa_be_x64_lv_dead_sext_p(w: Val, r: Val, xs: Val, ls: Val, steps: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let x = head(xs);
        let lx = head(ls);
        let xop = head(x);
        let rbit = al_wrap((1 << (r & 63)));
        if (((xop == 39) || ((xop == 144) && (w >= 16)) || ((xop == 136) && (w >= 32))) &&
            (nth(3, x) == r) &&
            (!(nth(1, x) == r))) {
            ((lx & rbit) == 0)
        } else if (((xop == 41) || (((xop == 43) || (xop == 248)) && (w >= 32))) &&
            (nth(3, x) == r) &&
            (!(nth(1, x) == r)) &&
            (!(nth(2, x) == r))) {
            ((lx & rbit) == 0)
        } else if (steps <= 0) {
            None
        } else {
            let rw = xa_be_x64_lv_straight_rw_mask(x);
            if ((rw >= 0) && ((rw & rbit) == 0)) {
                xa_be_x64_lv_dead_sext_p(w, r, tail(xs), tail(ls), al_wrap((steps - 1)))
            } else {
                None
            }
        }
    }
}

/// Return the GPR tested against zero by `(28 r r)` or `(10 r 0)`, or -1 otherwise.
// local
fn xa_be_x64_lv_nz_test_reg(ins: Val) -> Val {
    let op = head(ins);
    if ((op == 28) && (nth(1, ins) == nth(2, ins))) {
        nth(1, ins)
    } else if ((op == 10) && numberp(nth(2, ins)) && (nth(2, ins) == 0)) {
        nth(1, ins)
    } else {
        -1
    }
}

/// True when `(xs, ls)` begins with `mov $imm, r11; bsf/bsr dst, src; cmove dst, r11` with `src/dst != r11` and `r11` dead after `cmove`.
// local
fn xa_be_x64_lv_ctz_guard_match_p(src: Val, xs: Val, ls: Val) -> Val {
    if ((src >= 0) && (!(src == 11)) && pairp(xs) && pairp(tail(xs)) && pairp(tail(tail(xs)))) {
        let x0 = nth(0, xs);
        let x1 = nth(1, xs);
        let x2 = nth(2, xs);
        let l2 = nth(2, ls);
        if (head(x0) == 4) {
            if (nth(1, x0) == 11) {
                if ((head(x1) == 78) || (head(x1) == 139)) {
                    if (nth(2, x1) == src) {
                        {
                            let dst = nth(1, x1);
                            (
                                (!(dst == 11)) &&
                                (
                                    (head(x2) == 76) &&
                                    ((nth(1, x2) == "e") && ((nth(2, x2) == dst) && ((nth(3, x2) == 11) && ((l2 & 2048) == 0))))
                                )
                            )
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Drop redundant `mov $imm, r11; ...; cmove dst, r11` around `bsf`/`bsr` immediately after `test/cmp src, 0; je lbl`.
// local
fn xa_be_x64_lv_rw_nz_ctz(ins: Val, rem: Val, o0: Val, o0_op: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let src = xa_be_x64_lv_nz_test_reg(ins);
    if ((src >= 0) &&
        ((o0_op == 5) || (o0_op == 6)) &&
        (nth(1, o0) == "e") &&
        al_truthy(&(xa_be_x64_lv_ctz_guard_match_p(src, tail(out), tail(out_lives))))) {
        let o2 = nth(2, out);
        let l3 = nth(3, out_lives);
        let tail_o = tail(tail(tail(tail(out))));
        let tail_l = tail(tail(tail(tail(out_lives))));
        let l0_new = xa_be_x64_lv_step(o2, l3, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        let l_ins = xa_be_x64_lv_step(o0, l0_new, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        let nlive = xa_be_x64_lv_step(ins, l_ins, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        vec![rem, nlive, cons(ins, cons(o0, cons(o2, tail_o))), cons(l_ins, cons(l0_new, cons(l3, tail_l)))]
    } else {
        None
    }
}

/// Finalize a rewritten block, stripping a leading `mov $imm, r11; ...; cmove dst, r11` when `nz-r` is proven non-zero on entry.
// local
fn xa_be_x64_lv_finish_blk(nz_r: Val, out: Val, out_lives: Val) -> Val {
    if al_truthy(&(xa_be_x64_lv_ctz_guard_match_p(nz_r, out, out_lives))) {
        cons(nth(1, out), tail(tail(tail(out))))
    } else {
        out
    }
}

/// Live-in mask of local jump target `lbl`, or -1 when it is not a block of this function or liveness is unsolved.
pub fn xa_be_x64_lv_tgt_in(lbl: Val, lbl_to_bid: Val, live_in_m: Val) -> Val {
    let tbid = (if (live_in_m.is_none() || lbl_to_bid.is_none()) { None } else { lbl_to_bid.get(lbl) });
    if tbid.is_none() {
        -1
    } else {
        let v = xa_be_x64_lv_get(live_in_m, tbid);
        if v.is_none() {
            0
        } else {
            v
        }
    }
}

/// True when RFLAGS (bit 65536) is dead at jump target `lbl` (local block or external non-local ABI/trap label).
pub fn xa_be_x64_lv_tgt_fl_dead_p(lbl: Val, lbl_to_bid: Val, live_in_m: Val) -> Val {
    let tin = xa_be_x64_lv_tgt_in(lbl, lbl_to_bid, live_in_m);
    if (tin >= 0) {
        ((tin & 65536) == 0)
    } else {
        (!al_truthy(&(xa_be_x64_peep_local_lbl_p(lbl))))
    }
}

/// True when flags consumer `o0` (jcc, setcc or cmovcc) reads only ZF or SF (`e`, `ne`, `s`, `ns`) and RFLAGS is dead
/// after it on every path (`l0` = live after `o0`; a jcc needs a local or external target whose live-in lacks RFLAGS).
// local
fn xa_be_x64_lv_zs_use_p(o0: Val, l0: Val, lbl_to_bid: Val, live_in_m: Val) -> Val {
    if ((l0 & 65536) == 0) {
        if al_truthy(&({
                let cc = nth(1, o0);
                ((cc == "e") || ((cc == "ne") || ((cc == "s") || (cc == "ns"))))
            })) {
            {
                match head(o0) {
                    5 | 6 => {
                        xa_be_x64_lv_tgt_fl_dead_p(nth(2, o0), lbl_to_bid, live_in_m)
                    }
                    76 | 140 => {
                        true
                    }
                    _ => {
                        None
                    }
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `p` leaves ZF and SF exactly as `test r, r` on its 64-bit result in `r` would: add, sub, and, or, xor, neg,
/// or a shift by a count that is nonzero mod 64 (a zero count leaves RFLAGS untouched). Immediate forms with a zero
/// operand are excluded because the assembler peepholes may delete them; `imul` leaves ZF and SF undefined.
// local
fn xa_be_x64_lv_zs_src_p(p: Val, r: Val) -> Val {
    if pairp(p) {
        {
            match head(p) {
                23 | 24 | 25 | 26 | 27 | 61 => {
                    (nth(1, p) == r)
                }
                11 | 12 | 31 | 32 | 33 => {
                    ((nth(1, p) == r) && (numberp(nth(2, p)) && (!(nth(2, p) == 0))))
                }
                34 | 35 | 36 => {
                    ((nth(1, p) == r) && (numberp(nth(2, p)) && (!((nth(2, p) & 63) == 0))))
                }
                _ => {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// `shr t, 63` (after an optional `mov t, r`) right before `test t, t` whose jcc `o0` reads ZF only: when `t` is dead
/// after the jcc on both paths, returns `(cons src rest)` (the register whose sign bit the jcc can test directly and the
/// instructions before the idiom), else nil.
// local
fn xa_be_x64_lv_sign_src(tr: Val, rem: Val, o0: Val, l0: Val, lbl_to_bid: Val, live_in_m: Val) -> Val {
    let p = head(rem);
    if (((head(o0) == 5) || (head(o0) == 6)) &&
        ((nth(1, o0) == "e") || (nth(1, o0) == "ne")) &&
        (head(p) == 35) &&
        (nth(1, p) == tr) &&
        (nth(2, p) == 63) &&
        ((l0 & al_wrap((1 << (tr & 63)))) == 0) &&
        ((xa_be_x64_lv_tgt_in(nth(2, o0), lbl_to_bid, live_in_m) & al_wrap((1 << (tr & 63)))) == 0)) {
        let q = (if pairp(tail(rem)) { nth(1, rem) } else { None });
        if (pairp(q) &&
            (head(q) == 1) &&
            (nth(1, q) == tr) &&
            (!(nth(2, q) == tr)) &&
            (!(nth(2, q) == 4)) &&
            (!(nth(2, q) == 5))) {
            cons(nth(2, q), tail(tail(rem)))
        } else {
            cons(tr, tail(rem))
        }
    } else {
        None
    }
}

/// Zero-test elision at `ins` = `test r, r` / `cmp r, 0` feeding only the ZF/SF consumer `o0`: the test vanishes when
/// the instruction before it already set ZF and SF from `r`, and `mov t, r; shr t, 63; test t, t; jne/je L` with `t`
/// dead becomes `test r, r; js/jns L`. Returns the rewrite continuation `(rem live out out-lives)` or nil.
// local
fn xa_be_x64_lv_rw_test_elide(ins: Val, rem: Val, live: Val, o0: Val, l0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let r = xa_be_x64_lv_nz_test_reg(ins);
    if ((r < 0) ||
        (r == 4) ||
        (r == 5) ||
        (!pairp(rem)) ||
        (!(al_truthy(&(xa_be_x64_lv_zs_use_p(o0, l0, lbl_to_bid, live_in_m)))))) {
        None
    } else {
        let sg = xa_be_x64_lv_sign_src(r, rem, o0, l0, lbl_to_bid, live_in_m);
        if (!sg.is_none()) {
            let nt = vec![28, head(sg), head(sg)];
            let nj = vec![head(o0), (if (nth(1, o0) == "ne") { "s" } else { "ns" }), nth(2, o0)];
            let lj = xa_be_x64_lv_step(nj, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![
                tail(sg),
                xa_be_x64_lv_step(nt, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                cons(nt, cons(nj, tail(out))),
                cons(lj, cons(l0, tail(out_lives)))
            ]
        } else if al_truthy(&(xa_be_x64_lv_zs_src_p(head(rem), r))) {
            vec![rem, live, out, out_lives]
        } else {
            None
        }
    }
}

/// Zero-test rewrites at `ins` = `test r, r` / `cmp r, 0`: the guarded `bsf`/`bsr` cleanup, else zero-test elision.
// local
fn xa_be_x64_lv_rw_test(ins: Val, rem: Val, live: Val, o0: Val, l0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let h = xa_be_x64_lv_rw_nz_ctz(ins, rem, o0, head(o0), out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    if h.is_none() {
        xa_be_x64_lv_rw_test_elide(ins, rem, live, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    } else {
        h
    }
}

/// Merge label `lbl`'s incoming non-zero register provenance (`r >= 0` or `-1` for mixed/poisoned) into `m`.
// local
fn xa_be_x64_lv_nz_lbl_merge(m: Val, lbl: Val, r: Val) -> Val {
    let cur = m.get(lbl);
    if cur.is_none() {
        map_put(m, lbl, r)
    } else if (cur == r) {
        m
    } else {
        map_put(m, lbl, -1)
    }
}

/// Scan one block's reversed instructions for `test/cmp r, 0; jne lbl` provenance, poisoning all other label uses;
/// returns `nil` if an indirect `jmp-r` (op 60) is present.
// local
fn xa_be_x64_lv_nz_scan_rev(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rest = tail(xs);
        match op {
            60 => {
                None
            }
            5 | 6 => {
                let r = (if ((nth(1, ins) == "ne") && pairp(rest)) { xa_be_x64_lv_nz_test_reg(head(rest)) } else { -1 });
                xa_be_x64_lv_nz_scan_rev(rest, xa_be_x64_lv_nz_lbl_merge(m, nth(2, ins), r))
            }
            7 | 8 | 9 | 17 | 47 => {
                xa_be_x64_lv_nz_scan_rev(rest, map_put(m, nth(1, ins), -1))
            }
            15 | 16 | 180 => {
                xa_be_x64_lv_nz_scan_rev(rest, map_put(m, nth(2, ins), -1))
            }
            _ => {
                xa_be_x64_lv_nz_scan_rev(rest, m)
            }
        }
    }
}

/// Build a map from local labels to a GPR guaranteed non-zero on every incoming edge, or `nil` if indirect jumps exist.
// local
fn xa_be_x64_lv_nz_lbls(blks: Val, i: Val, nb: Val, m: Val) -> Val {
    if (i >= nb) {
        m
    } else {
        let m1 = xa_be_x64_lv_nz_scan_rev((al_vec_ref(blks, i))[2], m);
        if m1.is_none() {
            None
        } else {
            xa_be_x64_lv_nz_lbls(blks, al_wrap((i + 1)), nb, m1)
        }
    }
}

/// Per-opcode backward liveness folds for `xa-be-x64-lv-rewrite-blk`, falling through to `xa-be-x64-lv-rw-extra`.
// local
fn xa_be_x64_lv_rw_op(ins: Val, op: Val, rem: Val, live: Val, o0: Val, o0_op: Val, l0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val, local_slot_m: Val) -> Val {
    let hit = {
        match op {
            10 | 28 => {
                xa_be_x64_lv_rw_test(ins, rem, live, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            }
            140 => {
                xa_be_x64_lv_rw_setcc(ins, rem, o0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            }
            38 | 40 | 135 | 42 => {
                let r = nth(1, ins);
                if ((op == 42) &&
                    (o0_op == 145) &&
                    (nth(1, o0) == 32) &&
                    (nth(3, o0) == r) &&
                    ((nth(2, o0) == r) || ((l0 & al_wrap((1 << (r & 63)))) == 0))) {
                    let nd = nth(2, o0);
                    let nins = if pairp(tail(tail(tail(tail(ins))))) {
                        vec![120, nd, nth(2, ins), nth(3, ins), nth(4, ins)]
                    } else {
                        vec![120, nd, nth(2, ins), nth(3, ins)]
                    };
                    vec![
                        rem,
                        xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                        cons(nins, tail(out)),
                        cons(l0, tail(out_lives))
                    ]
                } else if ((o0_op == 34) &&
                    (nth(1, o0) == r) &&
                    (!(r == 4)) &&
                    (!(r == 5)) &&
                    numberp(nth(2, o0)) &&
                    (nth(2, o0) >= 1) &&
                    (nth(2, o0) <= 3)) {
                    let k = nth(2, o0);
                    let ch = xa_be_x64_lv_shl_cmp_chain(
                        r,
                        k,
                        al_wrap((al_wrap((1 << (k & 63))) - 1)),
                        tail(out),
                        tail(out_lives),
                        lbl_to_bid,
                        live_in_m,
                        8,
                        None
                    );
                    if ch.is_none() {
                        None
                    } else {
                        let res = xa_be_x64_lv_prepend_rewritten(xa_append_fast(nth(0, ch), vec![ins]), nth(1, ch), nth(2, ch), nth(3, ch), lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                        vec![rem, nth(0, res), nth(1, res), nth(2, res)]
                    }
                } else {
                    None
                }
            }
            15 => {
                let r = nth(1, ins);
                if (((l0 & al_wrap((1 << (r & 63)))) == 0) &&
                    (((o0_op == 2) && (nth(2, o0) == r) && (nth(3, o0) == 0)) ||
                        ((o0_op == 3) &&
                            (nth(1, o0) == r) &&
                            (nth(2, o0) == 0) &&
                            (!(nth(3, o0) == r)) &&
                            (!(nth(3, o0) == 11)) &&
                            ((l0 & 2048) == 0)))) {
                    let lbl = nth(2, ins);
                    let nins = (if (o0_op == 2) { vec![16, nth(1, o0), lbl] } else { vec![17, lbl, nth(3, o0)] });
                    let nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                    vec![rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
                } else {
                    None
                }
            }
            11 | 12 => {
                let d = nth(1, ins);
                let dp = (if (op == 11) { nth(2, ins) } else { al_wrap((0 - nth(2, ins))) });
                if ((o0_op == 23) &&
                    (nth(1, o0) == d) &&
                    (!(d == 4)) &&
                    (!(d == 5)) &&
                    al_truthy(&({
                        let s = nth(2, o0);
                        ((!(s == d)) && ((!(s == 4)) && (!(s == 5))))
                    })) &&
                    ((l0 & 65536) == 0) &&
                    al_truthy(&(xa_be_x64_i32_fits(dp)))) {
                    let f = vec![148, d, d, nth(2, o0), 0, dp];
                    vec![
                        rem,
                        xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                        cons(f, tail(out)),
                        cons(l0, tail(out_lives))
                    ]
                } else {
                    None
                }
            }
            14 => {
                xa_be_x64_lv_rw_lea(ins, rem, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            }
            23 => {
                let f = xa_be_x64_lv_fold_add_sib(nth(1, ins), nth(2, ins), o0, l0);
                if f.is_none() {
                    None
                } else {
                    vec![
                        rem,
                        xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                        cons(f, tail(out)),
                        cons(l0, tail(out_lives))
                    ]
                }
            }
            34 => {
                let f = xa_be_x64_lv_fold_shl_add(nth(1, ins), nth(2, ins), o0, l0);
                if f.is_none() {
                    None
                } else {
                    vec![
                        rem,
                        xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                        cons(f, tail(out)),
                        cons(l0, tail(out_lives))
                    ]
                }
            }
            148 => {
                let f = xa_be_x64_lv_fold_leasib(ins, o0, l0);
                if f.is_none() {
                    None
                } else {
                    vec![
                        rem,
                        xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                        cons(f, tail(out)),
                        cons(l0, tail(out_lives))
                    ]
                }
            }
            1 => {
                xa_be_x64_lv_rw_mov(ins, rem, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            }
            _ => {
                None
            }
        }
    };
    if (!hit.is_none()) {
        hit
    } else {
        xa_be_x64_lv_rw_extra(
            ins,
            op,
            rem,
            o0,
            o0_op,
            l0,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask,
            local_slot_m
        )
    }
}

/// Rewrite one basic block backwards using exact 17-bit liveness (`out-lives` parallels `out`, holding the exact
/// live-after mask of each instruction in `out`): dead-def deletion, zero-idiom `xor32`, dead-dst `and->test`,
/// `setcc+movzx+test+jcc/cmovcc` collapse, zero-test elision, `lea`/`add`/`shl`/`lea-sib` SIB folding, multi-cmp
/// `movzx/movl+shl+cmp` elision, spill-cache promotion, emergency-scratch elimination, and producer-to-copy retargeting.
pub fn xa_be_x64_lv_rewrite_blk(rev_insts: Val, live: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val, safe_slot_min: Val, nz_r: Val, local_slot_m: Val) -> Val {
    if rev_insts.is_none() {
        xa_be_x64_lv_finish_blk(nz_r, out, out_lives)
    } else {
        let ins0 = head(rev_insts);
        let rem = tail(rev_insts);
        let op0_in = head(ins0);
        let ins = (if ((op0_in == 4) && (nth(2, ins0) == 0) && ((live & 65536) == 0)) { vec![163, nth(1, ins0), nth(1, ins0)] } else { (if ((op0_in == 31) &&
            al_truthy(&({
                let r = nth(1, ins0);
                let imm = nth(2, ins0);
                if (!(r == 4)) {
                    if (!(r == 5)) {
                        if al_truthy(&(if ((imm >= 0) && (imm <= 127)) {
                                true
                            } else {
                                (if (!(r == 0)) { xa_be_x64_i32_fits(imm) } else { None })
                            })) {
                            (((live & al_wrap((1 << (r & 63)))) == 0) && (!((live & 65536) == 0)))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) { vec![13, nth(1, ins0), nth(2, ins0)] } else { (if ((op0_in == 26) &&
            (!(nth(1, ins0) == 4)) &&
            (!(nth(1, ins0) == 5)) &&
            ((live & al_wrap((1 << (nth(1, ins0) & 63)))) == 0) &&
            (!((live & 65536) == 0))) { vec![28, nth(1, ins0), nth(2, ins0)] } else { (if ((op0_in == 77) &&
            ((live & 65536) == 0) &&
            al_truthy(&({
                let d = nth(1, ins0);
                let s = nth(2, ins0);
                (
                    (!(d == 4)) &&
                    (
                        (!(d == 5)) &&
                        (
                            (!(s == 4)) &&
                            ((!(s == 5)) && ((!((s & 7) == 4)) && (xa_be_x64_mul_lea_sc(nth(3, ins0)) > 0)))
                        )
                    )
                )
            }))) { vec![148, nth(1, ins0), nth(2, ins0), nth(2, ins0), xa_be_x64_mul_lea_sc(nth(3, ins0)), 0] } else { ins0 }) }) }) });
        let op = head(ins);
        if ((al_truthy(&(xa_be_x64_lv_dead_def_p(ins, live))) &&
                (!(al_truthy(&(xa_be_x64_lv_stk_i32_p(ins, rem)))))) ||
            ((op == 3) &&
                (!local_slot_m.is_none()) &&
                (nth(1, ins) == 5) &&
                local_slot_m.contains_key(nth(2, ins)) &&
                al_truthy(&(xa_be_x64_lv_local_slot_dead_p(out, nth(2, ins))))) ||
            ((op == 145) &&
                (nth(2, ins) == nth(3, ins)) &&
                al_truthy(&({
                    let w = nth(1, ins);
                    if ((w == 8) || (w == 16) || (w == 32)) {
                        xa_be_x64_lv_dead_sext_p(w, nth(2, ins), out, out_lives, 8)
                    } else {
                        None
                    }
                })))) {
            xa_be_x64_lv_rewrite_blk(rem, live, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
        } else if out.is_none() {
            let nlive = xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            xa_be_x64_lv_rewrite_blk(rem, nlive, cons(ins, out), cons(live, out_lives), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
        } else {
            let o0 = head(out);
            let o0_op = head(o0);
            let l0 = head(out_lives);
            let res_sp = if ((o0_op == 3) &&
                    (!safe_slot_min.is_none()) &&
                    (nth(1, o0) == 5) &&
                    (nth(3, o0) == 11) &&
                    (nth(2, o0) < 0) &&
                    (nth(2, o0) >= safe_slot_min) &&
                    ((l0 & 2048) == 0) &&
                    (!((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) >= 16))) &&
                    (!((xa_be_x64_lv_retarget_prod(ins, 11, 10, true)).is_none()))) {
                xa_be_x64_lv_sc_find(tail(out), tail(out_lives), nth(2, o0), 6, l0, None)
            } else {
                None
            };
            if (!res_sp.is_none()) {
                let off = nth(2, o0);
                let rf = nth(0, res_sp);
                let r_use = nth(1, res_sp);
                let mid_rev = nth(2, res_sp);
                let l_ld = nth(3, res_sp);
                let tail_o = nth(4, res_sp);
                let tail_l = nth(5, res_sp);
                let ins_rw = xa_be_x64_lv_retarget_prod(ins, 11, rf, true);
                let o0_rw = vec![3, 5, off, rf];
                let pre_rev = (if (rf == r_use) { mid_rev } else { cons(vec![1, r_use, rf], mid_rev) });
                let all_rev = {
                    let w0 = xa_append_fast(pre_rev, vec![o0_rw]);
                    if al_eq(ins_rw, sym("drop")) {
                        w0
                    } else {
                        xa_append_fast(w0, vec![ins_rw])
                    }
                };
                let res = xa_be_x64_lv_prepend_rewritten(all_rev, l_ld, tail_o, tail_l, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                xa_be_x64_lv_rewrite_blk(rem, nth(0, res), nth(1, res), nth(2, res), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
            } else {
                let op_hit = xa_be_x64_lv_rw_op(ins, op, rem, live, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask, local_slot_m);
                if (!op_hit.is_none()) {
                    xa_be_x64_lv_rewrite_blk(nth(0, op_hit), nth(1, op_hit), nth(2, op_hit), nth(3, op_hit), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
                } else {
                    let mv1 = if (o0_op == 1) {
                        xa_be_x64_lv_try_mov_next(ins, op, rem, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                    } else {
                        None
                    };
                    if (!mv1.is_none()) {
                        xa_be_x64_lv_rewrite_blk(nth(0, mv1), nth(1, mv1), nth(2, mv1), nth(3, mv1), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
                    } else {
                        let mv2 = if pairp(tail(out)) {
                            xa_be_x64_lv_try_mov_next2(ins, op, rem, o0, nth(1, out), nth(1, out_lives), out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                        } else {
                            None
                        };
                        if (!mv2.is_none()) {
                            xa_be_x64_lv_rewrite_blk(rem, nth(0, mv2), nth(1, mv2), nth(2, mv2), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
                        } else {
                            let nlive = if ((op == 140) && (o0_op == 141) && (nth(1, o0) == nth(2, ins))) {
                                ((l0 & (131071 ^ al_wrap((1 << (nth(2, ins) & 63))))) | 65536)
                            } else {
                                xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                            };
                            xa_be_x64_lv_rewrite_blk(rem, nlive, cons(ins, out), cons(live, out_lives), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
                        }
                    }
                }
            }
        }
    }
}

/// Setcc-after-movzx-rb peephole: when the current `setcc r` is followed by a `movzx r, r` and a test/jcc on r,
/// collapse into a direct `jcc` (materializing fallthrough constant 0/1 after `jcc` when `r` is dead at target for
/// macro-fusion, or propagating through a subsequent `cmov`).
pub fn xa_be_x64_lv_rw_setcc(ins: Val, rem: Val, o0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    if ((head(o0) == 141) && (nth(1, o0) == nth(2, ins))) {
        let r = nth(2, ins);
        if (pairp(tail(out)) &&
            pairp(tail(tail(out))) &&
            al_truthy(&({
                let o1 = nth(1, out);
                let o2 = nth(2, out);
                let l2 = nth(2, out_lives);
                if (((head(o1) == 28) && (nth(1, o1) == r) && (nth(2, o1) == r)) ||
                        ((head(o1) == 10) && (nth(1, o1) == r) && (nth(2, o1) == 0))) {
                    if ((head(o2) == 5) || (head(o2) == 6)) {
                        if ((nth(1, o2) == "e") || (nth(1, o2) == "ne")) {
                            if al_truthy(&((if (nth(1, o2) == "ne") { true } else { xa_be_x64_invertible_cc_p(nth(1, ins)) }))) {
                                if ((l2 & 65536) == 0) {
                                    xa_be_x64_lv_tgt_fl_dead_p(nth(2, o2), lbl_to_bid, live_in_m)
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
                } else {
                    None
                }
            }))) {
            let o2 = nth(2, out);
            let l1 = nth(1, out_lives);
            let l2 = nth(2, out_lives);
            let cc = nth(1, ins);
            let eff_cc = (if (nth(1, o2) == "e") { xa_be_x64_invert_cc(cc) } else { cc });
            let njcc = vec![head(o2), eff_cc, nth(2, o2)];
            let tail_o = tail(tail(tail(out)));
            let tail_l = tail(tail(tail(out_lives)));
            let tin = xa_be_x64_lv_tgt_in(nth(2, o2), lbl_to_bid, live_in_m);
            if ((l1 & al_wrap((1 << (r & 63)))) == 0) {
                let nlive = xa_be_x64_lv_step(njcc, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                vec![rem, nlive, cons(njcc, tail_o), cons(l2, tail_l)]
            } else if ((tin >= 0) && ((tin & al_wrap((1 << (r & 63)))) == 0) && (!(r == 4)) && (!(r == 5))) {
                let fv = (if (nth(1, o2) == "e") { 1 } else { 0 });
                let mi = (if ((fv == 0) && ((l2 & 65536) == 0)) { vec![163, r, r] } else { vec![4, r, fv] });
                let lm = xa_be_x64_lv_step(mi, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                let nlive = xa_be_x64_lv_step(njcc, lm, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                vec![rem, nlive, cons(njcc, cons(mi, tail_o)), cons(lm, cons(l2, tail_l))]
            } else {
                let lj = xa_be_x64_lv_step(njcc, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                let lzx = xa_be_x64_lv_step(o0, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                let nlive = ((lj & (131071 ^ al_wrap((1 << (r & 63))))) | 65536);
                vec![rem, nlive, cons(ins, cons(o0, cons(njcc, tail_o))), cons(lzx, cons(lj, cons(l2, tail_l)))]
            }
        } else {
            let ex = xa_be_x64_lv_rw_setcc_extra(
                ins,
                rem,
                o0,
                out,
                out_lives,
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            );
            if (!ex.is_none()) {
                ex
            } else {
                let m = xa_be_x64_lv_find_cmov_pre(r, tail(out), tail(out_lives), 2, None);
                if (m.is_none() ||
                    ((nth(1, nth(2, m)) == "e") && (!(al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, ins)))))))) {
                    None
                } else {
                    let pre_ts = nth(0, m);
                    let post_ts = nth(1, m);
                    let cmov = nth(2, m);
                    let l_cmov = nth(3, m);
                    let tail_o = nth(4, m);
                    let tail_l = nth(5, m);
                    let eff_cc = (if (nth(1, cmov) == "e") { xa_be_x64_invert_cc(nth(1, ins)) } else { nth(1, ins) });
                    let cmov_rw = vec![76, eff_cc, nth(2, cmov), nth(3, cmov)];
                    let rev_seq = cons(cmov_rw, xa_append_fast(reverse(post_ts), reverse(pre_ts)));
                    let res = xa_be_x64_lv_prepend_rewritten(rev_seq, l_cmov, tail_o, tail_l, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
                    vec![rem, nth(0, res), nth(1, res), nth(2, res)]
                }
            }
        }
    } else {
        None
    }
}

/// True when `o0` unconditionally overwrites `r` after reading it (so `mov r, s` can substitute `s` even if `r` is live).
// local
fn xa_be_x64_lv_mov_ovw_p(o0: Val, o0_op: Val, r: Val) -> Val {
    match o0_op {
        2 | 14 | 38 | 135 | 143 | 245 | 261 | 40 | 42 | 44 | 120 | 148 | 187 | 246 | 247 | 56 | 69 | 77 | 189 => {
            (nth(1, o0) == r)
        }
        145 => {
            (nth(2, o0) == r)
        }
        _ => {
            None
        }
    }
}

/// `mov r, s` peephole: fold `and r,m; cmp r,k; jcc` into `test s,m; jcc` (for k=0 or single-bit k=m) or
/// `lea r,[s-k]; test r,m; jcc`, and substitute source `s` into `o0` when `r` dies or `o0` overwrites `r`.
pub fn xa_be_x64_lv_rw_mov(ins: Val, rem: Val, o0: Val, o0_op: Val, l0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let r = nth(1, ins);
    let s = nth(2, ins);
    if ((!(r == s)) &&
        (!(r == 4)) &&
        (!(r == 5)) &&
        (!(s == 4)) &&
        (!(s == 5)) &&
        (o0_op == 31) &&
        (nth(1, o0) == r) &&
        numberp(nth(2, o0)) &&
        pairp(tail(out)) &&
        pairp(tail(tail(out))) &&
        al_truthy(&({
            let o1 = nth(1, out);
            let o2 = nth(2, out);
            let l1 = nth(1, out_lives);
            let l2 = nth(2, out_lives);
            if (head(o1) == 10) {
                if (nth(1, o1) == r) {
                    if numberp(nth(2, o1)) {
                        if ((l1 & al_wrap((1 << (r & 63)))) == 0) {
                            if ((head(o2) == 5) || (head(o2) == 6)) {
                                if ((nth(1, o2) == "e") || (nth(1, o2) == "ne")) {
                                    if ((l2 & 65536) == 0) {
                                        xa_be_x64_lv_tgt_fl_dead_p(nth(2, o2), lbl_to_bid, live_in_m)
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
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let m = nth(2, o0);
        let k = nth(2, nth(1, out));
        let o2 = nth(2, out);
        let l2 = nth(2, out_lives);
        let tail_o = tail(tail(tail(out)));
        let tail_l = tail(tail(tail(out_lives)));
        let tok = if ((m >= 0) && (m <= 127)) {
            true
        } else {
            (if (!(s == 0)) { xa_be_x64_i32_fits(m) } else { None })
        };
        if (al_truthy(&(tok)) && (k == 0)) {
            let nt = vec![13, s, m];
            let lo2 = xa_be_x64_lv_step(o2, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            let nlive = xa_be_x64_lv_step(nt, lo2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nlive, cons(nt, cons(o2, tail_o)), cons(lo2, cons(l2, tail_l))]
        } else if (al_truthy(&(tok)) && (m > 0) && (k == m) && ((m & al_wrap((m - 1))) == 0)) {
            let nt = vec![13, s, m];
            let nj = vec![head(o2), xa_be_x64_invert_cc(nth(1, o2)), nth(2, o2)];
            let lo2 = xa_be_x64_lv_step(nj, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            let nlive = xa_be_x64_lv_step(nt, lo2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nlive, cons(nt, cons(nj, tail_o)), cons(lo2, cons(l2, tail_l))]
        } else if ((m > 0) && (m <= 127) && ((m & al_wrap((m + 1))) == 0) && (k > 0) && (k <= m)) {
            let nlea = vec![14, r, s, al_wrap((0 - k))];
            let ntst = vec![13, r, m];
            let lo2 = xa_be_x64_lv_step(o2, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            let ltst = xa_be_x64_lv_step(ntst, lo2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            let nlive = xa_be_x64_lv_step(nlea, ltst, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nlive, cons(nlea, cons(ntst, cons(o2, tail_o))), cons(ltst, cons(lo2, cons(l2, tail_l)))]
        } else {
            None
        }
    } else if ((!(r == s)) &&
        (!(r == 4)) &&
        (!(r == 5)) &&
        (!(s == 4)) &&
        (!(s == 5)) &&
        (((l0 & al_wrap((1 << (r & 63)))) == 0) || al_truthy(&(xa_be_x64_lv_mov_ovw_p(o0, o0_op, r))))) {
        let nins = xa_be_x64_lv_rw_mov_subst(o0, o0_op, r, s, ((l0 & al_wrap((1 << (r & 63)))) == 0));
        if nins.is_none() {
            xa_be_x64_lv_fold_mov_rmw_st(
                r,
                s,
                rem,
                o0,
                out,
                out_lives,
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            )
        } else {
            let nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
        }
    } else {
        xa_be_x64_lv_fold_mov_rmw_st(
            r,
            s,
            rem,
            o0,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
        )
    }
}

/// Attempt to rewrite `o0` by substituting source `s` for `r` (when `r` is dead in `l0`, or `o0` overwrites `r`).
pub fn xa_be_x64_lv_rw_mov_subst(o0: Val, o0_op: Val, r: Val, s: Val, r_dead_p: Val) -> Val {
    match o0_op {
        10 | 13 => {
            if (al_truthy(&(r_dead_p)) && (nth(1, o0) == r)) {
                vec![o0_op, s, nth(2, o0)]
            } else {
                None
            }
        }
        31 => {
            if (al_truthy(&(r_dead_p)) &&
                (nth(1, o0) == r) &&
                (((nth(2, o0) >= 0) && (nth(2, o0) <= 127)) ||
                    ((!(s == 0)) && al_truthy(&(xa_be_x64_i32_fits(nth(2, o0))))))) {
                vec![13, s, nth(2, o0)]
            } else {
                None
            }
        }
        22 | 28 | 263 => {
            if (al_truthy(&(r_dead_p)) && ((nth(1, o0) == r) || (nth(2, o0) == r))) {
                vec![
                    o0_op,
                    (if (nth(1, o0) == r) { s } else { nth(1, o0) }),
                    (if (nth(2, o0) == r) { s } else { nth(2, o0) })
                ]
            } else {
                None
            }
        }
        2 | 14 | 38 | 135 | 143 | 245 | 261 => {
            if ((nth(2, o0) == r) && (al_truthy(&(r_dead_p)) || (nth(1, o0) == r))) {
                vec![o0_op, nth(1, o0), s, nth(3, o0)]
            } else {
                None
            }
        }
        40 | 42 | 44 | 120 | 187 | 246 | 247 => {
            let b = nth(2, o0);
            let ix = nth(3, o0);
            if (((b == r) || (ix == r)) && (al_truthy(&(r_dead_p)) || (nth(1, o0) == r))) {
                let nb = (if (b == r) { s } else { b });
                let nix = (if (ix == r) { s } else { ix });
                let t4 = tail(tail(tail(tail(o0))));
                if pairp(t4) {
                    vec![o0_op, nth(1, o0), nb, nix, head(t4)]
                } else {
                    vec![o0_op, nth(1, o0), nb, nix]
                }
            } else {
                None
            }
        }
        148 => {
            let b = nth(2, o0);
            let ix = nth(3, o0);
            if (((b == r) || (ix == r)) && (al_truthy(&(r_dead_p)) || (nth(1, o0) == r))) {
                vec![
                    148,
                    nth(1, o0),
                    (if (b == r) { s } else { b }),
                    (if (ix == r) { s } else { ix }),
                    nth(4, o0),
                    nth(5, o0)
                ]
            } else {
                None
            }
        }
        41 | 43 | 45 | 188 | 248 => {
            let b = nth(1, o0);
            let ix = nth(2, o0);
            let v = nth(3, o0);
            if (al_truthy(&(r_dead_p)) && ((b == r) || (ix == r) || (v == r))) {
                let nb = (if (b == r) { s } else { b });
                let nix = (if (ix == r) { s } else { ix });
                let nv = (if (v == r) { s } else { v });
                let t4 = tail(tail(tail(tail(o0))));
                if pairp(t4) {
                    vec![o0_op, nb, nix, nv, head(t4)]
                } else {
                    vec![o0_op, nb, nix, nv]
                }
            } else {
                None
            }
        }
        3 | 39 | 136 | 144 => {
            if (al_truthy(&(r_dead_p)) && ((nth(1, o0) == r) || (nth(3, o0) == r))) {
                vec![
                    o0_op,
                    (if (nth(1, o0) == r) { s } else { nth(1, o0) }),
                    nth(2, o0),
                    (if (nth(3, o0) == r) { s } else { nth(3, o0) })
                ]
            } else {
                None
            }
        }
        142 => {
            if (al_truthy(&(r_dead_p)) && (nth(1, o0) == r)) {
                vec![142, s, nth(2, o0), nth(3, o0)]
            } else {
                None
            }
        }
        23 | 24 | 25 | 26 | 27 | 37 => {
            if (al_truthy(&(r_dead_p)) && (nth(2, o0) == r) && (!(nth(1, o0) == r))) {
                vec![o0_op, nth(1, o0), s]
            } else {
                None
            }
        }
        56 | 69 | 189 => {
            if ((nth(2, o0) == r) && (al_truthy(&(r_dead_p)) || (nth(1, o0) == r))) {
                vec![o0_op, nth(1, o0), s]
            } else {
                None
            }
        }
        78 | 139 => {
            if (al_truthy(&(r_dead_p)) && (nth(2, o0) == r) && (!(nth(1, o0) == r))) {
                vec![o0_op, nth(1, o0), s]
            } else {
                None
            }
        }
        77 => {
            if ((nth(2, o0) == r) && (al_truthy(&(r_dead_p)) || (nth(1, o0) == r))) {
                vec![77, nth(1, o0), s, nth(3, o0)]
            } else {
                None
            }
        }
        76 => {
            if (al_truthy(&(r_dead_p)) && (nth(3, o0) == r) && (!(nth(2, o0) == r))) {
                vec![76, nth(1, o0), nth(2, o0), s]
            } else {
                None
            }
        }
        145 => {
            if ((nth(3, o0) == r) && (al_truthy(&(r_dead_p)) || (nth(2, o0) == r))) {
                vec![145, nth(1, o0), nth(2, o0), s]
            } else {
                None
            }
        }
        17 => {
            if (al_truthy(&(r_dead_p)) && (nth(2, o0) == r) && (!(s == 11))) {
                vec![17, nth(1, o0), s]
            } else {
                None
            }
        }
        71 | 79 | 92 => {
            if (al_truthy(&(r_dead_p)) && (nth(2, o0) == r)) {
                vec![o0_op, nth(1, o0), s]
            } else {
                None
            }
        }
        81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 171 => {
            if (al_truthy(&(r_dead_p)) && (nth(2, o0) == r)) {
                vec![o0_op, nth(1, o0), s, nth(3, o0)]
            } else {
                None
            }
        }
        96 | 98 | 107 | 115 | 122 | 128 | 151 => {
            if (al_truthy(&(r_dead_p)) && (nth(1, o0) == r)) {
                vec![o0_op, s, nth(2, o0), nth(3, o0)]
            } else {
                None
            }
        }
        _ => {
            None
        }
    }
}

/// Rewrite from the last block to the first, prepending each rewritten body once.
/// Keep the accumulated suffix out of the block rewriter so its local folds cannot cross labels.
// local
fn xa_be_x64_lv_emit_blks(blks: Val, i: Val, nb: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val, safe_slot_min: Val, nz_m: Val, local_slot_m: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        let blk = al_vec_ref(blks, i);
        let next = al_wrap((i + 1));
        let ft_raw = (if (al_truthy(&(blk[3])) && (next < nb)) { xa_be_x64_lv_get(live_in_m, next) } else { None });
        let live_out = (if ft_raw.is_none() { 0 } else { ft_raw });
        let lbls = blk[1];
        let nz_r = if ((!nz_m.is_none()) &&
                (i > 0) &&
                (!(al_truthy(&((al_vec_ref(blks, al_wrap((i - 1))))[3])))) &&
                pairp(lbls) &&
                tail(lbls).is_none() &&
                al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(lbls)))))) {
            {
                let v = nz_m.get(nth(1, head(lbls)));
                if v.is_none() {
                    -1
                } else {
                    v
                }
            }
        } else {
            -1
        };
        let rw_insts = xa_be_x64_lv_rewrite_blk(blk[2], live_out, None, None, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m);
        xa_be_x64_lv_emit_blks(blks, al_wrap((i - 1)), nb, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_m, local_slot_m, xa_append_fast(lbls, xa_append_fast(rw_insts, acc)))
    }
}

/// Exact 17-bit (16 GPR + RFLAGS) backward liveness and dead-def/copy-retarget optimization over one function's IR,
/// stripping unreferenced local labels inline (preserving `cold-first`), fast-pathing single-block leaf functions,
/// seeding `mv-ret-p` so `raw-mv` and multi-return `no-tc` functions keep `rdx`/`rcx`/`r8` live at `ret`,
/// and using pre-summarized O(1) block fixpoint sweeps for multi-block functions.
pub fn xa_be_x64_liveness_opt_r3(ir_list: Val, ref_m: Val, cold_first: Val, call_arity_m: Val, safe_slot_min: Val, mv_ret_p: Val) -> Val {
    if ir_list.is_none() {
        ir_list
    } else {
        let dcl = xa_be_x64_lv_dup_cold_load(ir_list, ref_m, cold_first);
        let ir0 = head(dcl);
        let ref0 = tail(dcl);
        let lslots = xa_be_x64_lv_local_slots(ir0, safe_slot_min);
        let sp = xa_be_x64_lv_split(ir0, ref0, cold_first, 0, None, None, None, mv_ret_p, None, HashMap::new());
        let blks_raw = nth(0, sp);
        let lbl_to_bid = nth(1, sp);
        let ret_mask = (if al_truthy(&(nth(2, sp))) { 61759 } else { 61497 });
        if blks_raw.is_none() {
            ir0
        } else if (tail(blks_raw).is_none() && (!(al_truthy(&(al_at(head(blks_raw), 4)))))) {
            let b0 = head(blks_raw);
            let rev0 = b0[2];
            let lop = (if pairp(rev0) { head(head(rev0)) } else { -1 });
            let self_jmp = (((lop == 7) || (lop == 8)) && lbl_to_bid.contains_key(nth(1, head(rev0))));
            if (!al_truthy(&(self_jmp))) {
                let rw0 = xa_be_x64_lv_rewrite_blk(rev0, 0, None, None, lbl_to_bid, None, call_arity_m, ret_mask, safe_slot_min, -1, lslots);
                xa_append_fast(b0[1], rw0)
            } else {
                let blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, call_arity_m, ret_mask, None);
                let live_in_m = xa_be_x64_lv_solve(blks, 1);
                if live_in_m.is_none() {
                    ir0
                } else {
                    xa_be_x64_lv_emit_blks(blks, 0, 1, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, None, lslots, None)
                }
            }
        } else {
            let blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, call_arity_m, ret_mask, None);
            let nb = blks.len();
            let live_in_m = xa_be_x64_lv_solve(blks, nb);
            if live_in_m.is_none() {
                ir0
            } else {
                let nz_m = (if (nb > 1) { xa_be_x64_lv_nz_lbls(blks, 0, nb, HashMap::new()) } else { None });
                let out_ir = xa_be_x64_lv_emit_blks(blks, al_wrap((nb - 1)), nb, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_m, lslots, None);
                let s1 = xa_be_x64_lv_sink_setcc_cold(out_ir, cold_first, lbl_to_bid, live_in_m);
                xa_be_x64_lv_sink_rot_loops(
                    s1,
                    cold_first,
                    safe_slot_min,
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )
            }
        }
    }
}

/// Backwards-compatible 5-argument liveness pass entry point (`mv-ret-p` inferred from TC ops only).
pub fn xa_be_x64_liveness_opt_r2(ir_list: Val, ref_m: Val, cold_first: Val, call_arity_m: Val, safe_slot_min: Val) -> Val {
    xa_be_x64_liveness_opt_r3(ir_list, ref_m, cold_first, call_arity_m, safe_slot_min, None)
}

/// Backwards-compatible 4-argument liveness pass entry point (spill-cache promotion disabled).
pub fn xa_be_x64_liveness_opt_ex(ir_list: Val, ref_m: Val, cold_first: Val, call_arity_m: Val) -> Val {
    xa_be_x64_liveness_opt_r2(ir_list, ref_m, cold_first, call_arity_m, None)
}

/// Backwards-compatible 1-argument liveness pass entry point.
pub fn xa_be_x64_liveness_opt(ir_list: Val) -> Val {
    xa_be_x64_liveness_opt_ex(ir_list, None, None, None)
}

/// Copy the unchanged run up to `stop` onto the reversed edited prefix, only when an edit needs it.
// local
fn xa_be_x64_br_flush(xs: Val, stop: Val, acc: Val) -> Val {
    if al_eq(xs, stop) {
        acc
    } else {
        xa_be_x64_br_flush(tail(xs), stop, cons(head(xs), acc))
    }
}

/// Trim exposed fallthrough branches, sharing the untouched suffix. `prev` is the last emitted instruction,
/// whether it lives in the pending original run or the already edited prefix.
// local
fn xa_be_x64_br_clean_loop(xs: Val, pending: Val, prev: Val, has_lj: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(xa_rev_prepend(acc, pending), has_lj)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        match head(ins) {
            5 => {
                let dst = nth(2, ins);
                if al_truthy(&(xa_be_x64_peep_leading_lbl_p(r1, dst))) {
                    xa_be_x64_br_clean_loop(r1, r1, prev, has_lj, xa_be_x64_br_flush(pending, xs, acc))
                } else if (pairp(r1) &&
                    (caar(r1) == 7) &&
                    al_truthy(&(xa_be_x64_peep_local_lbl_p(head(tail(head(r1)))))) &&
                    al_truthy(&(xa_be_x64_peep_leading_lbl_p(tail(r1), dst)))) {
                    let dst2 = head(tail(head(r1)));
                    let rest = tail(r1);
                    let pre = xa_be_x64_br_flush(pending, xs, acc);
                    if al_truthy(&(xa_be_x64_peep_leading_lbl_p(rest, dst2))) {
                        xa_be_x64_br_clean_loop(rest, rest, prev, has_lj, pre)
                    } else {
                        let j = vec![5, xa_be_x64_invert_cc(head(tail(ins))), dst2];
                        xa_be_x64_br_clean_loop(rest, rest, j, has_lj, cons(j, pre))
                    }
                } else {
                    xa_be_x64_br_clean_loop(r1, pending, ins, has_lj, acc)
                }
            }
            7 => {
                let dst = head(tail(ins));
                if al_truthy(&(xa_be_x64_peep_leading_lbl_p(r1, dst))) {
                    xa_be_x64_br_clean_loop(r1, r1, prev, has_lj, xa_be_x64_br_flush(pending, xs, acc))
                } else if (pairp(prev) &&
                    (head(prev) == 5) &&
                    al_truthy(&(xa_be_x64_peep_local_lbl_p(dst))) &&
                    al_truthy(&(xa_be_x64_peep_leading_lbl_p(r1, nth(2, prev))))) {
                    let j = vec![5, xa_be_x64_invert_cc(head(tail(prev))), dst];
                    let pre = xa_be_x64_br_flush(pending, xs, acc);
                    xa_be_x64_br_clean_loop(r1, r1, j, has_lj, cons(j, tail(pre)))
                } else {
                    xa_be_x64_br_clean_loop(r1, pending, ins, (if al_truthy(&(has_lj)) { has_lj } else { xa_be_x64_peep_local_lbl_p(dst) }), acc)
                }
            }
            _ => {
                xa_be_x64_br_clean_loop(r1, pending, ins, has_lj, acc)
            }
        }
    }
}

/// Return `(cleaned-ir . has-local-jmp)` to let the caller skip stub analysis on straight-line code.
// local
fn xa_be_x64_br_clean(ir: Val) -> Val {
    xa_be_x64_br_clean_loop(ir, ir, None, None, None)
}

/// Scan IR to count direct branch refs to local labels, detect fallthrough/aliased labels, and mark indirect targets.
pub fn xa_be_x64_stub_scan(xs: Val, prev_term_p: Val, ref_cnt: Val, fall_m: Val, bad_m: Val) -> Val {
    if xs.is_none() {
        vec![ref_cnt, fall_m, bad_m]
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        match op {
            0 => {
                let l = nth(1, ins);
                let next_lbl = (pairp(r1) && (head(head(r1)) == 0));
                let fm1 = if ((!al_truthy(&(prev_term_p))) || al_truthy(&(next_lbl))) {
                    map_put(fall_m, l, true)
                } else {
                    fall_m
                };
                xa_be_x64_stub_scan(r1, None, ref_cnt, fm1, bad_m)
            }
            5 | 6 => {
                let l = nth(2, ins);
                let c = ref_cnt.get(l);
                xa_be_x64_stub_scan(r1, None, map_put(ref_cnt, l, (if c.is_none() { 1 } else { al_wrap((c + 1)) })), fall_m, bad_m)
            }
            7 | 8 => {
                let l = nth(1, ins);
                let c = ref_cnt.get(l);
                xa_be_x64_stub_scan(r1, true, map_put(ref_cnt, l, (if c.is_none() { 1 } else { al_wrap((c + 1)) })), fall_m, bad_m)
            }
            21 | 60 => {
                xa_be_x64_stub_scan(r1, true, ref_cnt, fall_m, bad_m)
            }
            15 | 16 => {
                xa_be_x64_stub_scan(r1, None, ref_cnt, fall_m, map_put(bad_m, nth(2, ins), true))
            }
            17 | 47 => {
                xa_be_x64_stub_scan(r1, None, ref_cnt, fall_m, map_put(bad_m, nth(1, ins), true))
            }
            _ => {
                xa_be_x64_stub_scan(r1, None, ref_cnt, fall_m, bad_m)
            }
        }
    }
}

/// Run post-liveness micro-peepholes with optional `align32-p` and explicit `single-ret-p` ABI guarantee.
pub fn xa_be_x64_post_peep_raw_opts(ir: Val, align32_p: Val, single_ret_p: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        let ir1 = xa_be_x64_pp_raw_loop(ir, xa_be_x64_pp_lbl_tails(ir, HashMap::new()), align32_p, single_ret_p, None);
        if al_truthy(&(single_ret_p)) {
            xa_be_x64_pp_ext_pass(ir1)
        } else {
            ir1
        }
    }
}

/// Run post-liveness micro-peepholes conservatively without assuming single-register return ABI.
pub fn xa_be_x64_post_peep_raw(ir: Val) -> Val {
    xa_be_x64_post_peep_raw_opts(ir, None, None)
}

/// True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`.
// local
fn xa_be_x64_no_mv_fwd_blks_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if ((top == "tailcall") ||
            (top == "tailcall.u") ||
            (top == "tailcall.rt") ||
            (top == "tailcall.clo") ||
            (top == "h.catch-ret")) {
            None
        } else {
            xa_be_x64_no_mv_fwd_blks_p(blks, al_wrap((i + 1)), n)
        }
    }
}

/// True when `air-fn` can only return at most 1 GPR value (in `rax`), never multi-value `rax:rdx:rcx:r8`.
// local
fn xa_be_x64_single_ret_fn_p(air_fn: Val) -> Val {
    if (xa_list_len(xa_air_fn_rets(air_fn)) <= 1) {
        {
            let blks = xa_air_fn_blocks(air_fn);
            xa_be_x64_no_mv_fwd_blks_p(blks, 0, xa_air_v_nblks(blks))
        }
    } else {
        None
    }
}

/// Replace rbp-framed prologue/epilogue in spill-free uncounted functions (`no-tc`+`noguard`, or call/trap-free leaves)
/// with compact push/pop, and strip redundant `gs:[224]` clears on verified `"sv-nomv"` functions.
pub fn xa_be_x64_compact_raw_frame(ir: Val, air_fn: Val, fr: Val, noguard_p: Val, has_fp_get_p: Val) -> Val {
    xa_be_x64_compact_raw_frame_ex(ir, air_fn, fr, noguard_p, has_fp_get_p, None)
}

pub fn xa_be_x64_compact_raw_frame_ex(ir: Val, air_fn: Val, fr: Val, noguard_p: Val, has_fp_get_p: Val, sysv_self_ok_p: Val) -> Val {
    let ir0 = xa_be_x64_dedup_lea_r11(xa_be_x64_strip_sv_nomv(ir, air_fn));
    let no_tc_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "no-tc");
    let raw_ok = (if al_truthy(&(noguard_p)) { no_tc_p } else { None });
    let fname = xa_air_fn_name(air_fn);
    let is_rt_fn = if stringp(fname) {
        (if (fname.len() >= 3) { string_eq_at(fname, 0, "rt_") } else { None })
    } else {
        None
    };
    let single_ret_p = (if al_truthy(&(noguard_p)) { xa_be_x64_single_ret_fn_p(air_fn) } else { None });
    let ir1 = if al_truthy(&(single_ret_p)) {
        xa_be_x64_post_peep_raw_opts(ir0, if al_truthy(&(no_tc_p)) {
            (
                (!al_truthy(&(is_rt_fn))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "opt-size")))))
            )
        } else {
            None
        }, true)
    } else {
        ir0
    };
    let res = if (ir1.is_none() ||
            al_truthy(&(has_fp_get_p)) ||
            (xa_be_x64_fr_tier2_out_bytes(fr) > 0) ||
            al_truthy(&(xa_be_x64_tier2_in_p(air_fn))) ||
            al_truthy(&(xa_be_x64_fr_counted_p(fr))) ||
            al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
            (al_truthy(&(is_rt_fn)) && (!al_truthy(&(raw_ok))))) {
        ir1
    } else {
        {
            let sc = xa_be_x64_crf_scan(ir1, xa_be_x64_crf_lbls(ir1, HashMap::new()), None, None, None, None, 0);
            if (sc.is_none() ||
                ((!al_truthy(&(raw_ok))) &&
                    (al_truthy(&(nth(1, sc))) || al_truthy(&(nth(2, sc))) || al_truthy(&(nth(3, sc)))) &&
                    (!(al_truthy(&(sysv_self_ok_p)) &&
                        (!al_truthy(&(is_rt_fn))) &&
                        al_truthy(&(xa_be_x64_crf_self_nogc_ok_p(ir1, nth(0, sc), nth(4, sc), nth(3, sc)))))))) {
                if al_truthy(&(raw_ok)) {
                    xa_be_x64_framed_raw_opt(xa_be_x64_trim_framed_cs(ir1), (!al_truthy(&(is_rt_fn))))
                } else {
                    ir1
                }
            } else {
                let saves = nth(0, sc);
                let has_ret_call = nth(1, sc);
                let has_trap_call = nth(2, sc);
                let has_trap_jmp = nth(3, sc);
                let used_cs = nth(4, sc);
                let kept0 = xa_be_x64_crf_filter_saves(saves, used_cs, None);
                let dem = xa_be_x64_crf_demote_loop(ir1, kept0, xa_be_x64_pp_lbl_tails(ir1, HashMap::new()), None);
                let ir2 = head(dem);
                let kept = tail(dem);
                let k = xa_list_len(kept);
                let even_k = ((k & 1) == 0);
                let tail_opt = if (k == 0) {
                    (if al_truthy(&(has_ret_call)) { xa_be_x64_crf_all_tail_p(ir2, saves) } else { None })
                } else {
                    None
                };
                let eff_ret_call = (if al_truthy(&(has_ret_call)) { (!al_truthy(&(tail_opt))) } else { None });
                let pad8 = (if al_truthy(&(eff_ret_call)) { even_k } else { None });
                let pad_traps = if (!al_truthy(&(eff_ret_call))) {
                    (if al_truthy(&(has_trap_call)) { even_k } else { None })
                } else {
                    None
                };
                if (al_truthy(&(xa_be_x64_crf_has_heap_p(kept))) ||
                    (al_truthy(&(has_trap_jmp)) && ((!al_truthy(&(even_k))) || al_truthy(&(pad8))))) {
                    if al_truthy(&(raw_ok)) {
                        xa_be_x64_framed_raw_opt(xa_be_x64_trim_framed_cs(ir1), (!al_truthy(&(is_rt_fn))))
                    } else {
                        ir1
                    }
                } else {
                    xa_be_x64_crf_rewrite(
                        ir2,
                        saves,
                        xa_be_x64_crf_push_rev(kept, pad8, None),
                        xa_be_x64_crf_pop_rev(kept, pad8),
                        pad_traps,
                        tail_opt,
                        None,
                        None
                    )
                }
            }
        }
    };
    xa_be_x64_uarch_post(xa_be_x64_pp_add_jcc_pass(res), fr, has_fp_get_p)
}

/// Classify an IR opcode for the scalar XMM passes: 0 touches no XMM register, 1 is an allowed scalar (low-lane) XMM
/// op, 2 is a branch, call or return ending straight-line facts, 3 is a vector op that can observe or move bits 127:64
/// of an XMM register (it disqualifies the whole function; unknown future opcodes count as vector ops).
pub fn xa_be_x64_xs_class(op: Val) -> Val {
    match op {
        79 | 80 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 93 | 94 | 95 | 96 | 105 | 114 | 115 | 116 | 117 | 118 | 119 | 152 | 161 | 162 | 168 | 180 | 184 | 185 | 196 | 197 | 262 => {
            1
        }
        5 | 6 | 7 | 8 | 9 | 21 | 46 | 47 | 48 | 49 | 50 | 53 | 59 | 60 => {
            2
        }
        81 | 82 | 83 | 84 | 85 | 97 | 98 | 99 | 100 | 101 | 102 | 106 | 107 | 108 | 109 | 110 | 111 | 112 | 113 | 121 | 122 | 123 | 124 | 125 | 126 | 127 | 128 | 129 | 130 | 131 | 132 | 133 | 134 | 151 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 164 | 165 | 166 | 167 | 169 | 170 | 171 | 172 | 173 | 174 | 175 | 176 | 179 | 181 => {
            3
        }
        _ => {
            if (op >= 192) {
                3
            } else {
                0
            }
        }
    }
}

/// True when `xs` touches XMM registers only through scalar ops, so no instruction reads, stores or moves bits 127:64
/// into a low lane, a GPR, memory or RFLAGS, and touches at least one: every XMM register is then a 64-bit scalar.
pub fn xa_be_x64_xs_scalar_ir_p(xs: Val, seen: Val) -> Val {
    if xs.is_none() {
        seen
    } else {
        match xa_be_x64_xs_class(head(head(xs))) {
            3 => {
                None
            }
            1 => {
                xa_be_x64_xs_scalar_ir_p(tail(xs), true)
            }
            _ => {
                xa_be_x64_xs_scalar_ir_p(tail(xs), seen)
            }
        }
    }
}

/// Packed scalar-view XMM effect of an allowed op: bits 0..15 = registers read, bits 16..31 = registers whose low lane
/// is overwritten without being read. Read-modify-write ops (`addsd`, `cvtsd2ss`, `addss`, `vfmadd`) only read.
pub fn xa_be_x64_xs_ud(ins: Val) -> Val {
    match head(ins) {
        79 | 92 | 95 | 114 | 180 | 196 | 197 => {
            al_wrap((1 << (al_wrap((16 + nth(1, ins))) & 63)))
        }
        80 | 93 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        96 | 115 => {
            al_wrap((1 << (nth(3, ins) & 63)))
        }
        90 | 94 | 116 | 152 | 262 => {
            (al_wrap((1 << (al_wrap((16 + nth(1, ins))) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        86 | 87 | 88 | 89 | 91 | 117 | 118 | 119 | 184 | 185 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        161 | 162 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
        }
        168 => {
            if (nth(1, ins) == nth(2, ins)) {
                al_wrap((1 << (al_wrap((16 + nth(1, ins))) & 63)))
            } else {
                (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
            }
        }
        _ => {
            0
        }
    }
}

/// Scalar-view XMM liveness before `ins` from the 16-bit mask `live` after it. Branches, calls and returns make every
/// XMM register live (their targets and callees are not analysed); labels pass liveness through to the fallthrough.
pub fn xa_be_x64_xs_live_before(ins: Val, live: Val) -> Val {
    let cls = xa_be_x64_xs_class(head(ins));
    if (cls == 2) {
        65535
    } else if (cls == 1) {
        let ud = xa_be_x64_xs_ud(ins);
        ((live & (65535 ^ (ud >> 16))) | (ud & 65535))
    } else {
        live
    }
}

/// The XMM register an allowed scalar op writes, fully or partially, or -1 when it writes none.
pub fn xa_be_x64_xs_dst(ins: Val) -> Val {
    match head(ins) {
        79 | 86 | 87 | 88 | 89 | 90 | 92 | 94 | 95 | 114 | 116 | 117 | 118 | 119 | 152 | 161 | 162 | 168 | 180 | 184 | 185 | 196 | 197 | 262 => {
            nth(1, ins)
        }
        _ => {
            -1
        }
    }
}

/// True for a scalar op whose only effect is writing the low lane of its first operand without reading it (a register
/// copy, a GPR move, a frame/pool load or a zero idiom), so it can be deleted once that register is dead.
pub fn xa_be_x64_xs_pure_def_p(ins: Val) -> Val {
    match head(ins) {
        79 | 94 | 152 | 180 => {
            true
        }
        95 | 114 => {
            ((nth(2, ins) == 5) && (numberp(nth(3, ins)) && (nth(3, ins) < 0)))
        }
        168 => {
            (nth(1, ins) == nth(2, ins))
        }
        _ => {
            None
        }
    }
}

/// Retarget a pure low-lane producer of XMM `(nth 1 ins)` (load, SIB load, pool load, GPR move, int conversion, copy,
/// `sqrtsd`, `cvtss2sd`) to write `b` instead, reading the same sources at the same point; nil for any other op.
pub fn xa_be_x64_xs_retarget(ins: Val, b: Val) -> Val {
    match head(ins) {
        79 | 92 | 90 | 94 | 116 | 152 | 180 => {
            vec![head(ins), b, nth(2, ins)]
        }
        262 => {
            vec![262, b, nth(2, ins), nth(3, ins)]
        }
        95 | 114 => {
            if ((nth(2, ins) == 5) && numberp(nth(3, ins)) && (nth(3, ins) >= 16)) {
                None
            } else {
                vec![head(ins), b, nth(2, ins), nth(3, ins)]
            }
        }
        196 | 197 => {
            vec![head(ins), b, nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins)]
        }
        _ => {
            None
        }
    }
}

/// Fold `ins` with the instruction `o0` emitted right after it (`l0` = XMM live after `o0`): `movsd d, s; sqrtsd d, d`
/// becomes `sqrtsd d, s`, and a pure producer of `a` whose value `o0` = `movsd b, a` copies on while `a` dies is
/// retargeted to write `b`. Returns the replacement for both instructions, `'drop` when both vanish, or nil.
pub fn xa_be_x64_xs_pair_rw(ins: Val, o0: Val, l0: Val) -> Val {
    let op = head(ins);
    let op0 = head(o0);
    if ((op == 94) &&
        ((op0 == 90) || (op0 == 116)) &&
        (nth(1, o0) == nth(1, ins)) &&
        (nth(2, o0) == nth(1, ins))) {
        vec![op0, nth(1, ins), nth(2, ins)]
    } else if ((op == 94) && (op0 == 262) && (nth(1, o0) == nth(1, ins)) && (nth(2, o0) == nth(1, ins))) {
        vec![262, nth(1, ins), nth(2, ins), nth(3, o0)]
    } else if (((op0 == 94) || (op0 == 152)) &&
        (nth(2, o0) == nth(1, ins)) &&
        (!(nth(1, o0) == nth(1, ins))) &&
        ((l0 & al_wrap((1 << (nth(1, ins) & 63)))) == 0)) {
        let n = xa_be_x64_xs_retarget(ins, nth(1, o0));
        if n.is_none() {
            None
        } else if (((head(n) == 94) || (head(n) == 152)) && (nth(1, n) == nth(2, n))) {
            sym("drop")
        } else if (head(n) == 94) {
            vec![152, nth(1, n), nth(2, n)]
        } else {
            n
        }
    } else {
        None
    }
}

/// Emit `ins` (a scalar `movsd d, s` register copy becomes the full-width `movdqa d, s`, which register renaming
/// eliminates and which carries no false dependency on `d`) or fold it into the next emitted instruction.
pub fn xa_be_x64_xs_bwd_pair(ins: Val, rem: Val, live: Val, out: Val, outl: Val) -> Val {
    let o0 = (if pairp(out) { head(out) } else { None });
    let l0 = (if pairp(outl) { head(outl) } else { 65535 });
    let n = (if o0.is_none() { None } else { xa_be_x64_xs_pair_rw(ins, o0, l0) });
    if n.is_none() {
        let e = (if (head(ins) == 94) { vec![152, nth(1, ins), nth(2, ins)] } else { ins });
        xa_be_x64_xs_bwd(rem, xa_be_x64_xs_live_before(ins, live), cons(e, out), cons(live, outl))
    } else if al_eq(n, sym("drop")) {
        xa_be_x64_xs_bwd(rem, l0, tail(out), tail(outl))
    } else {
        xa_be_x64_xs_bwd(rem, xa_be_x64_xs_live_before(n, l0), cons(n, tail(out)), cons(l0, tail(outl)))
    }
}

/// Backward block-local scalar XMM liveness rewrite of reversed IR `rev` (`live` = XMM live after `(car rev)`, `outl`
/// parallels `out` with each instruction's live-after mask): drops self copies and dead pure defs, then folds pairs.
pub fn xa_be_x64_xs_bwd(rev: Val, live: Val, out: Val, outl: Val) -> Val {
    if rev.is_none() {
        out
    } else {
        let ins = head(rev);
        let op = head(ins);
        let cls = xa_be_x64_xs_class(op);
        if (cls == 2) {
            xa_be_x64_xs_bwd(tail(rev), 65535, cons(ins, out), cons(live, outl))
        } else if (!(cls == 1)) {
            xa_be_x64_xs_bwd(tail(rev), live, cons(ins, out), cons(live, outl))
        } else if (((op == 94) || (op == 152)) && (nth(1, ins) == nth(2, ins))) {
            xa_be_x64_xs_bwd(tail(rev), live, out, outl)
        } else if (al_truthy(&(xa_be_x64_xs_pure_def_p(ins))) &&
            ((live & al_wrap((1 << (nth(1, ins) & 63)))) == 0)) {
            xa_be_x64_xs_bwd(tail(rev), live, out, outl)
        } else {
            xa_be_x64_xs_bwd_pair(ins, tail(rev), live, out, outl)
        }
    }
}

/// Drop every `(key . x)` fact of alist `m` whose XMM register is `x`.
pub fn xa_be_x64_xs_kill_reg(m: Val, x: Val, acc: Val) -> Val {
    if m.is_none() {
        acc
    } else if (tail(head(m)) == x) {
        xa_be_x64_xs_kill_reg(tail(m), x, acc)
    } else {
        xa_be_x64_xs_kill_reg(tail(m), x, cons(head(m), acc))
    }
}

/// Drop every register-equality fact `(a . b)` of alist `m` naming XMM register `x` on either side.
pub fn xa_be_x64_xs_kill_eq(m: Val, x: Val, acc: Val) -> Val {
    if m.is_none() {
        acc
    } else if ((head(head(m)) == x) || (tail(head(m)) == x)) {
        xa_be_x64_xs_kill_eq(tail(m), x, acc)
    } else {
        xa_be_x64_xs_kill_eq(tail(m), x, cons(head(m), acc))
    }
}

/// Drop every slot fact `(off . x)` whose 8-byte slot `[rbp + off]` overlaps the written bytes `[k, k + w)`.
pub fn xa_be_x64_xs_kill_slot(m: Val, k: Val, w: Val, acc: Val) -> Val {
    if m.is_none() {
        acc
    } else if al_truthy(&({
        let off = head(head(m));
        ((off < al_wrap((k + w))) && (k < al_wrap((off + 8))))
    })) {
        xa_be_x64_xs_kill_slot(tail(m), k, w, acc)
    } else {
        xa_be_x64_xs_kill_slot(tail(m), k, w, cons(head(m), acc))
    }
}

/// The XMM register a slot fact records for `[rbp + off]`, or -1.
pub fn xa_be_x64_xs_slot_get(m: Val, off: Val) -> Val {
    if m.is_none() {
        -1
    } else if (head(head(m)) == off) {
        tail(head(m))
    } else {
        xa_be_x64_xs_slot_get(tail(m), off)
    }
}

/// True when equality alist `m` records that XMM registers `a` and `b` hold the same low lane.
pub fn xa_be_x64_xs_eq_p(m: Val, a: Val, b: Val) -> Val {
    if m.is_none() {
        None
    } else if al_truthy(&({
        let p = head(m);
        (((head(p) == a) && (tail(p) == b)) || ((head(p) == b) && (tail(p) == a)))
    })) {
        true
    } else {
        xa_be_x64_xs_eq_p(tail(m), a, b)
    }
}

/// Collapse `(4/15/16 cr val); (1 t s); (1 s cr); (1 cr t)` (or symmetric `(1 t cr); (1 cr s); (1 s t)`) with dead `t`
/// into `(1 cr s); (4/15/16 s val)`, eliminating 2-cycle parallel-copy swaps after rematerialized return constants.
pub fn xa_be_x64_lv_fold_const_swap(ins: Val, op: Val, rem: Val, o0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    if (((op == 4) || (op == 15) || (op == 16)) && pairp(tail(out)) && pairp(tail(tail(out)))) {
        let cr = nth(1, ins);
        let t0 = nth(1, o0);
        let s0 = nth(2, o0);
        let o1 = nth(1, out);
        let o2 = nth(2, out);
        let l2 = nth(2, out_lives);
        let s = (if ((head(o1) == 1) &&
            (head(o2) == 1) &&
            (nth(1, o1) == s0) &&
            (nth(2, o1) == cr) &&
            (nth(1, o2) == cr) &&
            (nth(2, o2) == t0)) { s0 } else { (if ((head(o1) == 1) &&
            (head(o2) == 1) &&
            (s0 == cr) &&
            (nth(1, o1) == cr) &&
            (nth(1, o2) == nth(2, o1)) &&
            (nth(2, o2) == t0)) { nth(2, o1) } else { -1 }) });
        if ((s >= 0) &&
            (!(s == cr)) &&
            (!(t0 == cr)) &&
            (!(t0 == s)) &&
            (!(cr == 4)) &&
            (!(cr == 5)) &&
            (!(s == 4)) &&
            (!(s == 5)) &&
            (!(t0 == 4)) &&
            (!(t0 == 5)) &&
            ((l2 & al_wrap((1 << (t0 & 63)))) == 0)) {
            let n2 = vec![op, s, nth(2, ins)];
            let n1 = vec![1, cr, s];
            let lm = xa_be_x64_lv_step(n2, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            let nl = xa_be_x64_lv_step(n1, lm, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![
                rem,
                nl,
                cons(n1, cons(n2, tail(tail(tail(out))))),
                cons(lm, cons(l2, tail(tail(tail(out_lives)))))
            ]
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `(3 5 off r)` precedes `ins` within `fuel` non-clobbering ops (proving `r` still caches `[rbp+off]`).
// local
fn xa_be_x64_lv_has_prior_spill_p(r: Val, off: Val, rem: Val, fuel: i64) -> Val {
    if (rem.is_none() || (fuel <= 0)) {
        None
    } else {
        let x = head(rem);
        let op = head(x);
        if ((op == 3) && (nth(1, x) == 5) && (nth(2, x) == off) && (nth(3, x) == r)) {
            true
        } else if ((op == 5) ||
            (op == 6) ||
            (op == 10) ||
            (op == 13) ||
            (op == 22) ||
            (op == 28) ||
            (op == 263) ||
            (((op == 1) ||
                    (op == 2) ||
                    (op == 4) ||
                    (op == 14) ||
                    (op == 38) ||
                    (op == 135) ||
                    (op == 245) ||
                    (op == 261)) &&
                (!(nth(1, x) == r)))) {
            xa_be_x64_lv_has_prior_spill_p(r, off, tail(rem), al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Handle `(14 r base disp)` folds in `lv-rewrite-blk`: preserve cached spill reg across `lea; test; jcc; reload`,
/// or fold `lea` directly into a following memory/SIB op (at distance 0 or across 1..2 independent pure/load ops).
pub fn xa_be_x64_lv_rw_lea(ins: Val, rem: Val, o0: Val, o0_op: Val, l0: Val, out: Val, out_lives: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val) -> Val {
    let r = nth(1, ins);
    let base = nth(2, ins);
    let disp = nth(3, ins);
    let f0 = if al_truthy(&(xa_be_x64_lv_lea_dies_p(r, o0, l0))) {
        xa_be_x64_lv_fold_lea_mem(r, base, disp, o0)
    } else {
        None
    };
    if (!f0.is_none()) {
        vec![
            rem,
            xa_be_x64_lv_step(f0, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
            cons(f0, tail(out)),
            cons(l0, tail(out_lives))
        ]
    } else if ((r == base) &&
        (!(r == 4)) &&
        (!(r == 5)) &&
        (o0_op == 13) &&
        (nth(1, o0) == r) &&
        ((l0 & al_wrap((1 << (r & 63)))) == 0) &&
        pairp(tail(out)) &&
        pairp(tail(tail(out))) &&
        al_truthy(&({
            let o1 = nth(1, out);
            let o2 = nth(2, out);
            if ((head(o1) == 5) || (head(o1) == 6)) {
                if (head(o2) == 2) {
                    if (nth(2, o2) == 5) {
                        if (nth(3, o2) < -8) {
                            if (!(nth(1, o2) == 4)) {
                                if (!(nth(1, o2) == 5)) {
                                    xa_be_x64_lv_has_prior_spill_p(r, nth(3, o2), rem, 6)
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
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let o1 = nth(1, out);
        let o2 = nth(2, out);
        let l2 = nth(2, out_lives);
        let dst = nth(1, o2);
        let tin = xa_be_x64_lv_tgt_in(nth(2, o1), lbl_to_bid, live_in_m);
        let tf = if (tin < 0) {
            -1
        } else {
            xa_be_x64_lv_pick_free_sc(-1, (l2 | (tin | (al_wrap((1 << (r & 63))) | al_wrap((1 << (dst & 63)))))), if (numberp(nth(2, o0)) && (nth(2, o0) >= 0) && (nth(2, o0) <= 127)) {
                vec![10, 0, 1, 2, 6, 7, 8, 9]
            } else {
                vec![10, 1, 2, 6, 7, 8, 9]
            })
        };
        if (tf < 0) {
            None
        } else {
            let bseq = vec![o1, vec![13, tf, nth(2, o0)], vec![14, tf, r, disp]];
            let rev = (if (dst == r) { bseq } else { cons(vec![1, dst, r], bseq) });
            let res = xa_be_x64_lv_prepend_rewritten(rev, l2, tail(tail(tail(out))), tail(tail(tail(out_lives))), lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nth(0, res), nth(1, res), nth(2, res)]
        }
    } else if (pairp(tail(out)) &&
        al_truthy(&(xa_be_x64_lv_lea_dies_p(r, nth(1, out), nth(1, out_lives)))) &&
        al_truthy(&({
            let mw = xa_be_x64_lv_straight_rw_mask(o0);
            (
                (mw >= 0) &&
                (
                    ((mw & (al_wrap((1 << (r & 63))) | al_wrap((1 << (base & 63))))) == 0) &&
                    (
                        (!(o0_op == 3)) &&
                        ((!(o0_op == 39)) && ((!(o0_op == 136)) && ((!(o0_op == 144)) && (!(o0_op == 142)))))
                    )
                )
            )
        }))) {
        let f1 = xa_be_x64_lv_fold_lea_mem(r, base, disp, nth(1, out));
        if f1.is_none() {
            None
        } else {
            let l1 = nth(1, out_lives);
            let l_mid = xa_be_x64_lv_step(f1, l1, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![
                rem,
                xa_be_x64_lv_step(o0, l_mid, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                cons(o0, cons(f1, tail(tail(out)))),
                cons(l_mid, cons(l1, tail(tail(out_lives))))
            ]
        }
    } else if (pairp(tail(out)) &&
        pairp(tail(tail(out))) &&
        al_truthy(&(xa_be_x64_lv_lea_dies_p(r, nth(2, out), nth(2, out_lives)))) &&
        al_truthy(&({
            let m0 = xa_be_x64_lv_straight_rw_mask(o0);
            let m1 = xa_be_x64_lv_straight_rw_mask(nth(1, out));
            let rb = (al_wrap((1 << (r & 63))) | al_wrap((1 << (base & 63))));
            ((m0 >= 0) && ((m1 >= 0) && (((m0 | m1) & rb) == 0)))
        }))) {
        let f2 = xa_be_x64_lv_fold_lea_mem(r, base, disp, nth(2, out));
        if f2.is_none() {
            None
        } else {
            let res = xa_be_x64_lv_prepend_rewritten(vec![f2, nth(1, out), o0], nth(2, out_lives), tail(tail(tail(out))), tail(tail(tail(out_lives))), lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            vec![rem, nth(0, res), nth(1, res), nth(2, res)]
        }
    } else {
        None
    }
}

/// The frame bytes `(off . width)` that `ins` stores at `[rbp + off]`, `'all` when it may write any frame slot
/// (rbp-based indexed stores and atomics, string moves, writing rbp or letting the frame address escape), else nil.
/// Stores through any other base register never reach the unescaped frame, as in the forward GPR slot cache.
pub fn xa_be_x64_xs_frame_write(ins: Val) -> Val {
    match head(ins) {
        3 | 142 | 96 => {
            if (nth(1, ins) == 5) {
                cons(nth(2, ins), 8)
            } else {
                None
            }
        }
        136 | 115 => {
            if (nth(1, ins) == 5) {
                cons(nth(2, ins), 4)
            } else {
                None
            }
        }
        144 => {
            if (nth(1, ins) == 5) {
                cons(nth(2, ins), 2)
            } else {
                None
            }
        }
        39 => {
            if (nth(1, ins) == 5) {
                cons(nth(2, ins), 1)
            } else {
                None
            }
        }
        41 | 43 | 45 | 188 | 190 | 211 | 248 => {
            if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
                sym("all")
            } else {
                None
            }
        }
        72 | 73 | 74 => {
            if (nth(1, ins) == 5) {
                sym("all")
            } else {
                None
            }
        }
        54 | 55 | 243 | 244 => {
            sym("all")
        }
        _ => {
            if (al_truthy(&(xa_be_x64_sh_rbp_escape_p(ins))) ||
                (!((xa_be_x64_rcs_def_mask(ins, None) & 32) == 0))) {
                sym("all")
            } else {
                None
            }
        }
    }
}

/// Same-block XMM fact update for an instruction kept as is: kill slot facts its frame store overlaps and every fact
/// about the XMM register it writes, then record a frame spill `movsd [rbp + off], x` (off within `smin..-8`).
pub fn xa_be_x64_xs_fwd_step(ins: Val, smin: Val, sm: Val, em: Val) -> Val {
    let w = xa_be_x64_xs_frame_write(ins);
    let sm1 = (if al_eq(w, sym("all")) { None } else { (if w.is_none() { sm } else { xa_be_x64_xs_kill_slot(sm, head(w), tail(w), None) }) });
    let x = xa_be_x64_xs_dst(ins);
    let sm2 = (if (x < 0) { sm1 } else { xa_be_x64_xs_kill_reg(sm1, x, None) });
    let em2 = (if (x < 0) { em } else { xa_be_x64_xs_kill_eq(em, x, None) });
    if ((head(ins) == 96) &&
        (nth(1, ins) == 5) &&
        (nth(2, ins) < 0) &&
        (nth(2, ins) >= smin) &&
        (!(al_truthy(&(xa_be_x64_list_longer_p(sm2, 24)))))) {
        cons(cons(cons(nth(2, ins), nth(3, ins)), sm2), em2)
    } else {
        cons(sm2, em2)
    }
}

/// Forward same-block XMM store-to-load forwarding and copy elimination over straight-line code: a reload of a frame
/// slot whose spilled value still sits in an XMM register becomes a register copy (or vanishes), and a copy between
/// registers already holding the same low lane vanishes. Labels, calls, jumps and returns clear every fact; frame
/// slots are raw (non-GC) scalar spills, so no copying-GC update can reach them.
pub fn xa_be_x64_xs_fwd(xs: Val, smin: Val, sm: Val, em: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 0) || ((xa_be_x64_xs_class(op) == 2) && (!(op == 5)) && (!(op == 6)))) {
            xa_be_x64_xs_fwd(r1, smin, None, None, cons(ins, acc))
        } else if ((op == 95) && (nth(2, ins) == 5) && (nth(3, ins) < 0) && (nth(3, ins) >= smin)) {
            let x = nth(1, ins);
            let off = nth(3, ins);
            let y = xa_be_x64_xs_slot_get(sm, off);
            let sm1 = xa_be_x64_xs_kill_reg(sm, x, None);
            let em1 = xa_be_x64_xs_kill_eq(em, x, None);
            if (y == x) {
                xa_be_x64_xs_fwd(r1, smin, sm, em, acc)
            } else if (y >= 0) {
                xa_be_x64_xs_fwd(r1, smin, cons(cons(off, x), sm1), cons(cons(x, y), em1), cons(vec![94, x, y], acc))
            } else {
                xa_be_x64_xs_fwd(r1, smin, (if al_truthy(&(xa_be_x64_list_longer_p(sm1, 24))) { None } else { cons(cons(off, x), sm1) }), em1, cons(ins, acc))
            }
        } else if (((op == 94) || (op == 152)) &&
            ((nth(1, ins) == nth(2, ins)) || al_truthy(&(xa_be_x64_xs_eq_p(em, nth(1, ins), nth(2, ins)))))) {
            xa_be_x64_xs_fwd(r1, smin, sm, em, acc)
        } else if ((op == 94) || (op == 152)) {
            let d = nth(1, ins);
            xa_be_x64_xs_fwd(r1, smin, xa_be_x64_xs_kill_reg(sm, d, None), cons(cons(d, nth(2, ins)), xa_be_x64_xs_kill_eq(em, d, None)), cons(ins, acc))
        } else {
            let st = xa_be_x64_xs_fwd_step(ins, smin, sm, em);
            xa_be_x64_xs_fwd(r1, smin, head(st), tail(st), cons(ins, acc))
        }
    }
}

/// Break partial-register false XMM dependencies before `cvtsi2sd d, r` and cross-register `sqrtsd`/`cvtss2sd`/
/// `cvtsd2ss` (`d != s`) by inserting a 0-latency `pxor d, d` (op 168, flag-preserving) unless `prev` already zeroed `d`.
// local
fn xa_be_x64_xs_dep_break(xs: Val, prev: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let need_p = (
            (op == 92) ||
            (((op == 90) || ((op == 116) || (op == 117))) && (!(nth(1, ins) == nth(2, ins))))
        );
        if (al_truthy(&(need_p)) &&
            (!(pairp(prev) &&
                (head(prev) == 168) &&
                (nth(1, prev) == nth(1, ins)) &&
                (nth(2, prev) == nth(1, ins))))) {
            let d = nth(1, ins);
            xa_be_x64_xs_dep_break(tail(xs), ins, cons(ins, cons(vec![168, d, d], acc)))
        } else {
            xa_be_x64_xs_dep_break(tail(xs), ins, cons(ins, acc))
        }
    }
}

/// Rewrite `jb Lf; je Lt; [jmp Lf]` (from ordered FP `==`) to `jne Lf; jb Lf; [jmp Lt]` (dropping `jmp Lt` when `Lt`
/// follows), or to the 2-branch `jne Lf; jae Lt` when `Lf:` is the immediate fallthrough label, so `<` and `>` share
/// one predictable `jne` and the carry branch only fires on NaN (0% taken on finite floats).
// local
fn xa_be_x64_fcmp_br_opt(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let i0 = head(xs);
        let r1 = tail(xs);
        let i1 = (if pairp(r1) { head(r1) } else { None });
        let r2 = (if pairp(r1) { tail(r1) } else { None });
        let i2 = (if pairp(r2) { head(r2) } else { None });
        if ((head(i0) == 5) &&
            (nth(1, i0) == "b") &&
            pairp(i1) &&
            (head(i1) == 5) &&
            (nth(1, i1) == "e") &&
            (!(nth(2, i0) == nth(2, i1))) &&
            pairp(i2)) {
            let lf = nth(2, i0);
            let lt = nth(2, i1);
            if ((head(i2) == 7) && (nth(1, i2) == lf)) {
                let r3 = tail(r2);
                let fall_t = (pairp(r3) && ((head(head(r3)) == 0) && (nth(1, head(r3)) == lt)));
                let a1 = cons(vec![5, "b", lf], cons(vec![5, "ne", lf], acc));
                xa_be_x64_fcmp_br_opt(r3, (if al_truthy(&(fall_t)) { a1 } else { cons(vec![7, lt], a1) }))
            } else if ((head(i2) == 0) && (nth(1, i2) == lf)) {
                xa_be_x64_fcmp_br_opt(r2, cons(vec![5, "ae", lt], cons(vec![5, "ne", lf], acc)))
            } else {
                xa_be_x64_fcmp_br_opt(r1, cons(i0, acc))
            }
        } else {
            xa_be_x64_fcmp_br_opt(r1, cons(i0, acc))
        }
    }
}

/// Scalar XMM machine peepholes for a function whose XMM use is purely scalar (never SIMD): same-block XMM
/// store-to-load forwarding and copy elimination (framed functions with an unescaped frame), then block-local XMM
/// liveness rewrites, emitting every remaining `movsd` register copy as a rename-eliminated full `movdqa`, followed by
/// low-mispredict `f64=` branch ordering and partial-XMM dependency breaking (`pxor` before `cvtsi2sd`/`sqrtsd`).
pub fn xa_be_x64_xs_peep(ir: Val, fr: Val, has_fp_get_p: Val, safe_slot_min: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        let s1 = if (al_truthy(&(xa_be_x64_fr_has_simd(fr))) ||
                (!(al_truthy(&(xa_be_x64_xs_scalar_ir_p(ir, None)))))) {
            ir
        } else {
            {
                let f = if (al_truthy(&(has_fp_get_p)) || al_truthy(&(xa_be_x64_fr_frameless_p(fr)))) {
                    ir
                } else {
                    xa_be_x64_xs_fwd(ir, safe_slot_min, None, None, None)
                };
                xa_be_x64_xs_bwd(reverse(f), 65535, None, None)
            }
        };
        xa_be_x64_xs_dep_break(xa_be_x64_fcmp_br_opt(s1, None), None, None)
    }
}

/// Scan template DAG `tdag` to compute node use-counts, `iv-uses`, `ones`/`zero`/`mul` flags, and `mul-inv`.
// local
fn xa_be_x64_avx_dag_info_loop(tdag: Val, i: Val, n: Val, uses: Val, iv_uses: Val, flg: Val, mul_inv: Val) -> Val {
    if (i >= n) {
        vec![uses, iv_uses, nth(0, flg), nth(1, flg), nth(2, flg), mul_inv]
    } else {
        let nd = al_vec_ref(tdag, i);
        let tag = head(nd);
        let ones = nth(0, flg);
        let zr = nth(1, flg);
        let hmul = nth(2, flg);
        if (al_eq(tag, sym("iv")) ||
            al_eq(tag, sym("inv")) ||
            al_eq(tag, sym("ld")) ||
            al_eq(tag, sym("acc"))) {
            xa_be_x64_avx_dag_info_loop(tdag, al_wrap((i + 1)), n, uses, iv_uses, flg, mul_inv)
        } else if al_eq(tag, sym("un")) {
            let op = nth(1, nd);
            let a = nth(2, nd);
            let u1 = i64_vec_set(uses, a, al_wrap((al_vec_ref(uses, a) + 1)));
            xa_be_x64_avx_dag_info_loop(tdag, al_wrap((i + 1)), n, u1, iv_uses, vec![
                (if al_truthy(&(ones)) { ones } else { al_eq(op, sym("not")) }),
                (if al_truthy(&(zr)) { zr } else { al_eq(op, sym("neg")) }),
                hmul
            ], mul_inv)
        } else if al_eq(tag, sym("sh")) {
            let a = nth(2, nd);
            let u1 = i64_vec_set(uses, a, al_wrap((al_vec_ref(uses, a) + 1)));
            xa_be_x64_avx_dag_info_loop(tdag, al_wrap((i + 1)), n, u1, iv_uses, flg, mul_inv)
        } else {
            let op = nth(1, nd);
            let a = nth(2, nd);
            let b = nth(3, nd);
            let u1 = i64_vec_set(uses, a, al_wrap((al_vec_ref(uses, a) + 1)));
            let u2 = i64_vec_set(u1, b, al_wrap((al_vec_ref(u1, b) + 1)));
            let mp = al_eq(op, sym("mul"));
            let mi1 = if al_truthy(&(mp)) {
                {
                    let na = al_vec_ref(tdag, a);
                    let nb = al_vec_ref(tdag, b);
                    if al_eq(head(nb), sym("inv")) {
                        map_put(mul_inv, nth(1, nb), true)
                    } else if al_eq(head(na), sym("inv")) {
                        map_put(mul_inv, nth(1, na), true)
                    } else {
                        mul_inv
                    }
                }
            } else {
                mul_inv
            };
            xa_be_x64_avx_dag_info_loop(tdag, al_wrap((i + 1)), n, u2, iv_uses, vec![ones, zr, (if al_truthy(&(hmul)) { hmul } else { mp })], mi1)
        }
    }
}

/// Add accumulator root references into `uses`.
// local
fn xa_be_x64_avx_dag_add_roots(roots: Val, uses: Val) -> Val {
    if roots.is_none() {
        uses
    } else {
        let tid = nth(2, head(roots));
        xa_be_x64_avx_dag_add_roots(tail(roots), i64_vec_set(uses, tid, al_wrap((al_vec_ref(uses, tid) + 1))))
    }
}

/// Sum total DAG uses per deduplicated `iv-vec` index into `iv-uses`.
// local
fn xa_be_x64_avx_dag_sum_ivs(tdag: Val, i: Val, n: Val, uses: Val, iv_uses: Val) -> Val {
    if (i >= n) {
        iv_uses
    } else {
        let nd = al_vec_ref(tdag, i);
        xa_be_x64_avx_dag_sum_ivs(tdag, al_wrap((i + 1)), n, uses, if al_eq(head(nd), sym("iv")) {
            {
                let idx = nth(1, nd);
                i64_vec_set(iv_uses, idx, al_wrap((al_vec_ref(iv_uses, idx) + al_vec_ref(uses, i))))
            }
        } else {
            iv_uses
        })
    }
}

/// Build a list `(0 1 k k+1 ... 15)` of free YMM register indices with reserved scratch `0` and `1` first.
pub fn xa_be_x64_avx_free_list(k: Val, acc: Val) -> Val {
    if (k >= 16) {
        cons(0, cons(1, reverse(acc)))
    } else {
        xa_be_x64_avx_free_list(al_wrap((k + 1)), cons(k, acc))
    }
}

/// Allocate sequential YMM registers for list `xs` starting at `nxt`, returning `(list vec-of-ymms next-ymm)`.
// local
fn xa_be_x64_avx_alloc_seq(xs: Val, nxt: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![xa_air_list_to_vec(reverse(acc)), nxt]
    } else {
        xa_be_x64_avx_alloc_seq(tail(xs), al_wrap((nxt + 1)), cons(nxt, acc))
    }
}

/// Allocate sequential YMM registers for each key in `ks`, returning `(list map next-ymm)`.
// local
fn xa_be_x64_avx_alloc_map(ks: Val, nxt: Val, m: Val) -> Val {
    if ks.is_none() {
        vec![m, nxt]
    } else {
        xa_be_x64_avx_alloc_map(tail(ks), al_wrap((nxt + 1)), map_put(m, head(ks), nxt))
    }
}

/// Extract IV register numbers from `ivs` alist.
// local
fn xa_be_x64_avx_iv_regs(ivs: Val, acc: Val) -> Val {
    if ivs.is_none() {
        reverse(acc)
    } else {
        xa_be_x64_avx_iv_regs(tail(ivs), cons(head(head(ivs)), acc))
    }
}

/// Assign pinned YMM registers (starting at `ymm2`, keeping `ymm0`/`ymm1` always free) for `nv` (`1` or `2`) 4-lane groups.
/// Returns a 10-slot vec: `0:inv-ys 1:mhi-m 2:ones-y 3:zero-y 4:delta-m 5:iv0 6:iv1 7:acc0 8:acc1 9:free`.
// local
fn xa_be_x64_avx_alloc_pins(plan: Val, info: Val, nv: i64) -> Val {
    let iv_vecs = nth(1, plan);
    let inv_consts = nth(2, plan);
    let acc_roots = nth(3, plan);
    let ivs = nth(4, plan);
    let ones_p = nth(2, info);
    let zero_p = nth(3, info);
    let mul_inv = nth(5, info);
    let r0 = xa_be_x64_avx_alloc_seq(inv_consts, 2, None);
    let r1 = xa_be_x64_avx_alloc_map(map_keys(mul_inv), nth(1, r0), HashMap::new());
    let n0 = nth(1, r1);
    let ones_y = (if al_truthy(&(ones_p)) { n0 } else { -1 });
    let n1 = (if al_truthy(&(ones_p)) { al_wrap((n0 + 1)) } else { n0 });
    let zero_y = (if al_truthy(&(zero_p)) { n1 } else { -1 });
    let n2 = (if al_truthy(&(zero_p)) { al_wrap((n1 + 1)) } else { n1 });
    let rd = xa_be_x64_avx_alloc_map(xa_be_x64_avx_iv_regs(ivs, None), n2, HashMap::new());
    let ri0 = xa_be_x64_avx_alloc_seq(iv_vecs, nth(1, rd), None);
    let ri1 = if (nv == 2) {
        xa_be_x64_avx_alloc_seq(iv_vecs, nth(1, ri0), None)
    } else {
        vec![None, nth(1, ri0)]
    };
    let ra0 = xa_be_x64_avx_alloc_seq(acc_roots, nth(1, ri1), None);
    let ra1 = if (nv == 2) {
        xa_be_x64_avx_alloc_seq(acc_roots, nth(1, ra0), None)
    } else {
        vec![None, nth(1, ra0)]
    };
    let end_y = nth(1, ra1);
    if (end_y > 16) {
        None
    } else {
        vec![
            nth(0, r0),
            nth(0, r1),
            ones_y,
            zero_y,
            nth(0, rd),
            nth(0, ri0),
            nth(0, ri1),
            nth(0, ra0),
            nth(0, ra1),
            xa_be_x64_avx_free_list(end_y, None)
        ]
    }
}

/// Emit GPR instructions computing affine `(base pos neg imm)` into `tmp`, prepended onto reversed `acc`.
// local
fn xa_be_x64_avx_emit_aff(tmp: Val, base: Val, pos: Val, neg: Val, imm: Val, acc: Val) -> Val {
    let init_st = (if (!base.is_none()) { vec![cons(vec![1, tmp, base], acc), pos, imm] } else { (if (!(imm == 0)) { vec![cons(vec![4, tmp, imm], acc), pos, 0] } else { (if pairp(pos) { vec![cons(vec![1, tmp, head(pos)], acc), tail(pos), imm] } else { vec![cons(vec![163, tmp, tmp], acc), None, 0] }) }) });
    let a2 = xa_be_x64_avx_emit_aff_ops(tmp, 24, neg, xa_be_x64_avx_emit_aff_ops(tmp, 23, nth(1, init_st), nth(0, init_st)));
    let rem_i = nth(2, init_st);
    if (rem_i == 0) {
        a2
    } else {
        cons(vec![11, tmp, rem_i], a2)
    }
}

/// Emit `(op tmp r)` for each register `r` in `rs`, prepended onto reversed `acc`.
// local
fn xa_be_x64_avx_emit_aff_ops(tmp: Val, op: Val, rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_be_x64_avx_emit_aff_ops(tmp, op, tail(rs), cons(vec![op, tmp, head(rs)], acc))
    }
}

/// Emit 256-bit AVX2 preheader broadcasts for invariant constants and `vpshufd $0xB1` high-dword multiplier copies.
pub fn xa_be_x64_avx_emit_consts(ics: Val, i: Val, inv_ys: Val, mhi_m: Val, tmp: Val, acc: Val) -> Val {
    if ics.is_none() {
        acc
    } else {
        let ck = head(ics);
        let y = al_vec_ref(inv_ys, i);
        let a1 = if al_eq(head(ck), sym("reg")) {
            xa_be_x64_avx_v256_bcast(y, tail(ck), acc)
        } else {
            xa_be_x64_avx_v256_bcast_imm(y, tail(ck), tmp, acc)
        };
        let mh = mhi_m.get(i);
        xa_be_x64_avx_emit_consts(tail(ics), al_wrap((i + 1)), inv_ys, mhi_m, tmp, (if mh.is_none() { a1 } else { cons(vec![255, mh, y, 177], a1) }))
    }
}

/// Emit 256-bit `ones` (`vpcmpeqb`) and `zero` (`vpxor`) constant masks when needed by `not`/`neg`.
pub fn xa_be_x64_avx_emit_v256_masks(pins: Val, acc: Val) -> Val {
    let oy = pins[2];
    let a1 = (if (oy < 0) { acc } else { cons(vec![131, oy, oy, oy], acc) });
    let zy = pins[3];
    if (zy < 0) {
        a1
    } else {
        cons(vec![113, zy, zy, zy], a1)
    }
}

/// Broadcast `1 * D` into each IV's delta YMM register `delta-m[r]`.
// local
fn xa_be_x64_avx_emit_deltas1(ivs: Val, delta_m: Val, tmp: Val, acc: Val) -> Val {
    if ivs.is_none() {
        acc
    } else {
        let ent = head(ivs);
        let d = tail(ent);
        xa_be_x64_avx_emit_deltas1(tail(ivs), delta_m, tmp, xa_be_x64_avx_v256_bcast(
            delta_m.get(head(ent)),
            tmp,
            xa_be_x64_avx_emit_aff(tmp, None, nth(1, d), nth(2, d), nth(3, d), acc)
        ))
    }
}

/// Scale every IV delta YMM in `delta-m` from `1 * D` to `scale-k * D` (`1..4`).
// local
fn xa_be_x64_avx_scale_deltas(ivs: Val, delta_m: Val, scale_k: i64, acc: Val) -> Val {
    if ivs.is_none() {
        acc
    } else {
        xa_be_x64_avx_scale_deltas(tail(ivs), delta_m, scale_k, xa_be_x64_avx_scale_y(delta_m.get(head(head(ivs))), scale_k, acc))
    }
}

/// Pack four 64-bit lanes `[r+o0, r+o1, r+o2, r+o3]` into `ymm_y` (`y >= 2`) via 100% VEX ops using scratch `ymm0`/`ymm1`/`tmp`.
// local
fn xa_be_x64_avx_pack4(y: Val, r: Val, o0: Val, o1: Val, o2: Val, o3: Val, tmp: Val, acc: Val) -> Val {
    let a0 = cons(vec![259, y, tmp], xa_be_x64_avx_emit_aff(tmp, r, nth(1, o0), nth(2, o0), nth(3, o0), acc));
    let a1 = cons(
        vec![252, y, y, 0],
        cons(vec![259, 0, tmp], xa_be_x64_avx_emit_aff(tmp, r, nth(1, o1), nth(2, o1), nth(3, o1), a0))
    );
    let a2 = cons(vec![259, 0, tmp], xa_be_x64_avx_emit_aff(tmp, r, nth(1, o2), nth(2, o2), nth(3, o2), a1));
    let a3 = cons(
        vec![252, 0, 0, 1],
        cons(vec![259, 1, tmp], xa_be_x64_avx_emit_aff(tmp, r, nth(1, o3), nth(2, o3), nth(3, o3), a2))
    );
    cons(vec![257, y, y, 0, 1], a3)
}

/// Pack 4-lane AVX2 IV vectors `iv0` (and `iv1 = iv0 + D` when `nv = 2`), optionally shifting `iv0` by `+D` for hybrid modes.
// local
fn xa_be_x64_avx_pack_ivs(iv_vecs: Val, i: Val, iv0_ys: Val, iv1_ys: Val, delta_m: Val, nv: i64, shift0_p: Val, tmp: Val, acc: Val) -> Val {
    if iv_vecs.is_none() {
        acc
    } else {
        let ivk = head(iv_vecs);
        let r = nth(0, ivk);
        let y0 = al_vec_ref(iv0_ys, i);
        let yd = delta_m.get(r);
        let a1 = xa_be_x64_avx_pack4(y0, r, nth(1, ivk), nth(2, ivk), nth(3, ivk), nth(4, ivk), tmp, acc);
        let a2 = (if al_truthy(&(shift0_p)) { cons(vec![172, y0, y0, yd], a1) } else { a1 });
        let a3 = (if (nv == 2) { cons(vec![172, al_vec_ref(iv1_ys, i), y0, yd], a2) } else { a2 });
        xa_be_x64_avx_pack_ivs(tail(iv_vecs), al_wrap((i + 1)), iv0_ys, iv1_ys, delta_m, nv, shift0_p, tmp, a3)
    }
}

/// Add invariant affine delta `d = (nil pos neg imm)` into GPR `tmp`.
// local
fn xa_be_x64_avx_emit_aff_add(tmp: Val, d: Val, acc: Val) -> Val {
    let a2 = xa_be_x64_avx_emit_aff_ops(tmp, 24, nth(2, d), xa_be_x64_avx_emit_aff_ops(tmp, 23, nth(1, d), acc));
    let im = nth(3, d);
    if (im == 0) {
        a2
    } else {
        cons(vec![11, tmp, im], a2)
    }
}

/// Emit identity initialization (`0` via `vpxor`, `-1` via `vpcmpeqb`) for each 256-bit AVX2 accumulator in `acc-roots`.
// local
fn xa_be_x64_avx_emit_acc_inits(acc_roots: Val, i: Val, acc_ys: Val, acc: Val) -> Val {
    if acc_roots.is_none() {
        acc
    } else {
        let rop = nth(1, head(acc_roots));
        let ya = al_vec_ref(acc_ys, i);
        xa_be_x64_avx_emit_acc_inits(tail(acc_roots), al_wrap((i + 1)), acc_ys, cons((if al_eq(rop, sym("and")) { vec![131, ya, ya, ya] } else { vec![113, ya, ya, ya] }), acc))
    }
}

/// Emit common 256-bit AVX2 preheader: constants, masks, `1*D` deltas, packed IVs (`iv0`/`iv1`), scaled deltas, and acc inits.
// local
fn xa_be_x64_avx_emit_v256_pre(plan: Val, pins: Val, nv: i64, shift0_p: Val, scale_k: i64, tmp: Val, acc: Val) -> Val {
    let a1 = xa_be_x64_avx_emit_consts(nth(2, plan), 0, pins[0], pins[1], tmp, acc);
    let a2 = xa_be_x64_avx_emit_v256_masks(pins, a1);
    let a3 = xa_be_x64_avx_emit_deltas1(nth(4, plan), pins[4], tmp, a2);
    let a4 = xa_be_x64_avx_pack_ivs(nth(1, plan), 0, pins[5], pins[6], pins[4], nv, shift0_p, tmp, a3);
    let a5 = xa_be_x64_avx_scale_deltas(nth(4, plan), pins[4], scale_k, a4);
    let a6 = xa_be_x64_avx_emit_acc_inits(nth(3, plan), 0, pins[7], a5);
    if (nv == 2) {
        xa_be_x64_avx_emit_acc_inits(nth(3, plan), 0, pins[8], a6)
    } else {
        a6
    }
}

/// Copy an `i64-vec` of length `n` into a fresh `i64-vec`.
// local
fn xa_be_x64_avx_copy_iv(src: Val, i: Val, n: Val, dst: Val) -> Val {
    if (i >= n) {
        dst
    } else {
        xa_be_x64_avx_copy_iv(src, al_wrap((i + 1)), n, i64_vec_set(dst, i, al_vec_ref(src, i)))
    }
}

/// Decrement remaining use of `cid`: frees dead temp YMM, or advances IV via `vpaddq` on final consumer.
// local
fn xa_be_x64_avx_v256_dec(cid: Val, keep_y: Val, tdag: Val, iv_vecs: Val, rem: Val, iv_rem: Val, loc: Val, iv_ys: Val, delta_m: Val, free: Val, acc: Val) -> Val {
    let r1 = al_wrap((al_vec_ref(rem, cid) - 1));
    let rem1 = i64_vec_set(rem, cid, r1);
    let nd = al_vec_ref(tdag, cid);
    let tag = head(nd);
    if al_eq(tag, sym("iv")) {
        let idx = nth(1, nd);
        let ir1 = al_wrap((al_vec_ref(iv_rem, idx) - 1));
        let ivr1 = i64_vec_set(iv_rem, idx, ir1);
        if (ir1 == 0) {
            let yiv = al_vec_ref(iv_ys, idx);
            let yd = delta_m.get(nth(0, nth(idx, iv_vecs)));
            vec![rem1, ivr1, free, cons(vec![172, yiv, yiv, yd], acc)]
        } else {
            vec![rem1, ivr1, free, acc]
        }
    } else if (al_eq(tag, sym("inv")) || al_eq(tag, sym("acc"))) {
        vec![rem1, iv_rem, free, acc]
    } else if ((r1 == 0) && (!(al_vec_ref(loc, cid) == keep_y))) {
        vec![rem1, iv_rem, cons(al_vec_ref(loc, cid), free), acc]
    } else {
        vec![rem1, iv_rem, free, acc]
    }
}

/// True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op (`rem[cid] == 1`).
// local
fn xa_be_x64_avx_temp_dies_p(cid: Val, tdag: Val, rem: Val) -> Val {
    let tag = head(al_vec_ref(tdag, cid));
    (
        (!(al_eq(tag, sym("iv")))) &&
        ((!(al_eq(tag, sym("inv")))) && ((!(al_eq(tag, sym("acc")))) && (al_vec_ref(rem, cid) == 1)))
    )
}

/// Emit first-class 256-bit AVX2 64-bit shift or rotate `(op ra k)` (4×64-bit lanes); returns `(list dst rem iv-rem free acc)` or nil.
// local
fn xa_be_x64_avx_emit_v256_sh(op: Val, a: Val, k: Val, tdag: Val, iv_vecs: Val, rem: Val, iv_rem: Val, loc: Val, iv_ys: Val, delta_m: Val, free: Val, acc: Val) -> Val {
    let ra = al_vec_ref(loc, a);
    let reuse = xa_be_x64_avx_temp_dies_p(a, tdag, rem);
    if (al_eq(op, sym("ror")) && (!(k == 32))) {
        if (free.is_none() || ((!al_truthy(&(reuse))) && tail(free).is_none())) {
            None
        } else {
            let t0 = (if al_truthy(&(reuse)) { ra } else { head(free) });
            let t1 = (if al_truthy(&(reuse)) { head(free) } else { head(tail(free)) });
            let f1 = (if al_truthy(&(reuse)) { tail(free) } else { tail(tail(free)) });
            let a1 = cons(
                vec![174, t0, t0, t1],
                cons(vec![253, t0, ra, k], cons(vec![254, t1, ra, al_wrap((64 - k))], acc))
            );
            cons(
                t0,
                xa_be_x64_avx_v256_dec(a, t0, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, cons(t1, f1), a1)
            )
        }
    } else if ((!al_truthy(&(reuse))) && free.is_none()) {
        None
    } else {
        let dst = (if al_truthy(&(reuse)) { ra } else { head(free) });
        let f1 = (if al_truthy(&(reuse)) { free } else { tail(free) });
        let ins = (if al_eq(op, sym("shr")) { vec![253, dst, ra, k] } else { (if al_eq(op, sym("shl")) { vec![254, dst, ra, k] } else { vec![255, dst, ra, 177] }) });
        cons(
            dst,
            xa_be_x64_avx_v256_dec(a, dst, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, f1, cons(ins, acc))
        )
    }
}

/// Emit first-class 256-bit AVX2 64-bit multiply `(a * b)` mod 2^64 (invariant or variable); returns `(list dst rem iv-rem free acc)` or nil.
// local
fn xa_be_x64_avx_emit_v256_mul(a: Val, b: Val, tdag: Val, iv_vecs: Val, rem: Val, iv_rem: Val, loc: Val, pins: Val, iv_ys: Val, delta_m: Val, free: Val, acc: Val) -> Val {
    let na = al_vec_ref(tdag, a);
    let nb = al_vec_ref(tdag, b);
    let inv_b = al_eq(head(nb), sym("inv"));
    let inv_a = ((!al_truthy(&(inv_b))) && al_eq(head(na), sym("inv")));
    if (al_truthy(&(inv_b)) || al_truthy(&(inv_a))) {
        let xid = (if al_truthy(&(inv_b)) { a } else { b });
        let mid = (if al_truthy(&(inv_b)) { b } else { a });
        let inv_idx = nth(1, (if al_truthy(&(inv_b)) { nb } else { na }));
        let rx = al_vec_ref(loc, xid);
        let ym = al_vec_ref(pins[0], inv_idx);
        let ymh = pins[1].get(inv_idx);
        let reuse_x = xa_be_x64_avx_temp_dies_p(xid, tdag, rem);
        if (free.is_none() ||
            tail(free).is_none() ||
            ((!al_truthy(&(reuse_x))) && tail(tail(free)).is_none())) {
            None
        } else {
            let t0 = (if al_truthy(&(reuse_x)) { rx } else { head(free) });
            let t1 = (if al_truthy(&(reuse_x)) { head(free) } else { head(tail(free)) });
            let t2 = (if al_truthy(&(reuse_x)) { head(tail(free)) } else { nth(2, free) });
            let f1 = (if al_truthy(&(reuse_x)) { tail(tail(free)) } else { tail(tail(tail(free))) });
            let a1 = cons(
                vec![172, t0, t0, t1],
                cons(
                    vec![254, t1, t1, 32],
                    cons(
                        vec![172, t1, t1, t2],
                        cons(
                            vec![251, t1, t1, ym],
                            cons(vec![251, t0, rx, ym], cons(vec![251, t2, rx, ymh], cons(vec![255, t1, rx, 177], acc)))
                        )
                    )
                )
            );
            let d1 = xa_be_x64_avx_v256_dec(xid, t0, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, cons(t1, cons(t2, f1)), a1);
            let d2 = xa_be_x64_avx_v256_dec(mid, t0, tdag, iv_vecs, nth(0, d1), nth(1, d1), loc, iv_ys, delta_m, nth(2, d1), nth(3, d1));
            cons(t0, d2)
        }
    } else if (free.is_none() || tail(free).is_none() || tail(tail(free)).is_none()) {
        None
    } else {
        let ra = al_vec_ref(loc, a);
        let rb = al_vec_ref(loc, b);
        let t0 = head(free);
        let t1 = head(tail(free));
        let t2 = nth(2, free);
        let f1 = tail(tail(tail(free)));
        let a1 = cons(
            vec![172, t0, t0, t1],
            cons(
                vec![254, t1, t1, 32],
                cons(
                    vec![172, t1, t1, t2],
                    cons(
                        vec![251, t0, ra, rb],
                        cons(
                            vec![251, t2, t2, ra],
                            cons(vec![251, t1, t1, rb], cons(vec![255, t2, rb, 177], cons(vec![255, t1, ra, 177], acc)))
                        )
                    )
                )
            )
        );
        let d1 = xa_be_x64_avx_v256_dec(a, t0, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, cons(t1, cons(t2, f1)), a1);
        let d2 = xa_be_x64_avx_v256_dec(b, t0, tdag, iv_vecs, nth(0, d1), nth(1, d1), loc, iv_ys, delta_m, nth(2, d1), nth(3, d1));
        cons(t0, d2)
    }
}

/// Emit one 256-bit AVX2 template DAG node `i`, returning `(list loc rem iv-rem free acc)` or nil on YMM exhaustion.
// local
fn xa_be_x64_avx_emit_v256_node(i: Val, tdag: Val, iv_vecs: Val, rem: Val, iv_rem: Val, loc: Val, pins: Val, iv_ys: Val, delta_m: Val, free: Val, acc: Val) -> Val {
    let nd = al_vec_ref(tdag, i);
    let tag = head(nd);
    if al_eq(tag, sym("iv")) {
        vec![i64_vec_set(loc, i, al_vec_ref(iv_ys, nth(1, nd))), rem, iv_rem, free, acc]
    } else if al_eq(tag, sym("inv")) {
        vec![i64_vec_set(loc, i, al_vec_ref(pins[0], nth(1, nd))), rem, iv_rem, free, acc]
    } else if al_eq(tag, sym("un")) {
        let op = nth(1, nd);
        let a = nth(2, nd);
        let ra = al_vec_ref(loc, a);
        let reuse = xa_be_x64_avx_temp_dies_p(a, tdag, rem);
        if ((!al_truthy(&(reuse))) && free.is_none()) {
            None
        } else {
            let dst = (if al_truthy(&(reuse)) { ra } else { head(free) });
            let f1 = (if al_truthy(&(reuse)) { free } else { tail(free) });
            let ins = (if al_eq(op, sym("not")) { vec![113, dst, ra, pins[2]] } else { vec![249, dst, pins[3], ra] });
            cons(
                i64_vec_set(loc, i, dst),
                xa_be_x64_avx_v256_dec(a, dst, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, f1, cons(ins, acc))
            )
        }
    } else if al_eq(tag, sym("sh")) {
        let sr = xa_be_x64_avx_emit_v256_sh(nth(1, nd), nth(2, nd), nth(3, nd), tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, free, acc);
        if sr.is_none() {
            None
        } else {
            cons(i64_vec_set(loc, i, head(sr)), tail(sr))
        }
    } else {
        let op = nth(1, nd);
        let a = nth(2, nd);
        let b = nth(3, nd);
        if al_eq(op, sym("mul")) {
            let mr = xa_be_x64_avx_emit_v256_mul(a, b, tdag, iv_vecs, rem, iv_rem, loc, pins, iv_ys, delta_m, free, acc);
            if mr.is_none() {
                None
            } else {
                cons(i64_vec_set(loc, i, head(mr)), tail(mr))
            }
        } else {
            let ra = al_vec_ref(loc, a);
            let rb = al_vec_ref(loc, b);
            let ra_ok = xa_be_x64_avx_temp_dies_p(a, tdag, rem);
            let rb_ok = (if (!al_truthy(&(ra_ok))) { xa_be_x64_avx_temp_dies_p(b, tdag, rem) } else { None });
            let reuse = (if al_truthy(&(ra_ok)) { ra_ok } else { rb_ok });
            if ((!al_truthy(&(reuse))) && free.is_none()) {
                None
            } else {
                let dst = (if al_truthy(&(ra_ok)) { ra } else { (if al_truthy(&(rb_ok)) { rb } else { head(free) }) });
                let f1 = (if al_truthy(&(reuse)) { free } else { tail(free) });
                let a1 = cons(xa_be_x64_avx_v256_bin(op, dst, ra, rb), acc);
                let d1 = xa_be_x64_avx_v256_dec(a, dst, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, f1, a1);
                let d2 = xa_be_x64_avx_v256_dec(b, dst, tdag, iv_vecs, nth(0, d1), nth(1, d1), loc, iv_ys, delta_m, nth(2, d1), nth(3, d1));
                cons(i64_vec_set(loc, i, dst), d2)
            }
        }
    }
}

/// Emit all 256-bit AVX2 DAG nodes `0..n-1`, returning `(list loc rem iv-rem free acc)` or nil.
pub fn xa_be_x64_avx_emit_v256_loop(i: Val, n: Val, tdag: Val, iv_vecs: Val, rem: Val, iv_rem: Val, loc: Val, pins: Val, iv_ys: Val, delta_m: Val, free: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![loc, rem, iv_rem, free, acc]
    } else {
        let r = xa_be_x64_avx_emit_v256_node(i, tdag, iv_vecs, rem, iv_rem, loc, pins, iv_ys, delta_m, free, acc);
        if r.is_none() {
            None
        } else {
            xa_be_x64_avx_emit_v256_loop(al_wrap((i + 1)), n, tdag, iv_vecs, nth(1, r), nth(2, r), nth(0, r), pins, iv_ys, delta_m, nth(3, r), nth(4, r))
        }
    }
}

/// Fold each DAG accumulator root into its 256-bit AVX2 accumulator `acc-ys[j]`.
// local
fn xa_be_x64_avx_emit_v256_accs(roots: Val, j: Val, tdag: Val, iv_vecs: Val, rem: Val, iv_rem: Val, loc: Val, iv_ys: Val, delta_m: Val, acc_ys: Val, free: Val, acc: Val) -> Val {
    if roots.is_none() {
        acc
    } else {
        let rt = head(roots);
        let rop = nth(1, rt);
        let tid = nth(2, rt);
        let ya = al_vec_ref(acc_ys, j);
        let ins = xa_be_x64_avx_v256_bin(rop, ya, ya, al_vec_ref(loc, tid));
        let d1 = xa_be_x64_avx_v256_dec(tid, -1, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, free, cons(ins, acc));
        xa_be_x64_avx_emit_v256_accs(tail(roots), al_wrap((j + 1)), tdag, iv_vecs, nth(0, d1), nth(1, d1), loc, iv_ys, delta_m, acc_ys, nth(2, d1), nth(3, d1))
    }
}

/// Emit one complete 4-lane 256-bit AVX2 DAG body + accumulator updates; returns reversed IR or nil.
// local
fn xa_be_x64_avx_emit_v256_dag(plan: Val, info: Val, pins: Val, iv_ys: Val, delta_m: Val, acc_ys: Val, free: Val, acc: Val) -> Val {
    let tdag = nth(0, plan);
    let nt = tdag.len();
    let iv_vecs = nth(1, plan);
    let ni = xa_list_len(iv_vecs);
    let rem = xa_be_x64_avx_copy_iv(nth(0, info), 0, nt, vec![0; (nt) as usize]);
    let iv_rem = xa_be_x64_avx_copy_iv(nth(1, info), 0, ni, vec![0; (ni) as usize]);
    let r = xa_be_x64_avx_emit_v256_loop(0, nt, tdag, iv_vecs, rem, iv_rem, vec![-1; (nt) as usize], pins, iv_ys, delta_m, free, acc);
    if r.is_none() {
        None
    } else {
        xa_be_x64_avx_emit_v256_accs(nth(3, plan), 0, tdag, iv_vecs, nth(1, r), nth(2, r), nth(0, r), iv_ys, delta_m, acc_ys, nth(3, r), nth(4, r))
    }
}

/// Decrement scalar DAG node use in hybrid emitter; advances scalar IV on final use unless ping-pong already stepped it.
// local
fn xa_be_x64_avx_sc_dec(cid: Val, keep_r: Val, tdag: Val, inv_consts: Val, rem: Val, loc: Val, pp_p: Val, iv_step: Val, free: Val, acc: Val) -> Val {
    let r1 = al_wrap((al_vec_ref(rem, cid) - 1));
    let rem1 = i64_vec_set(rem, cid, r1);
    let tag = head(al_vec_ref(tdag, cid));
    let pin_p = (
        (al_eq(tag, sym("iv")) && (!al_truthy(&(pp_p)))) ||
        (
            al_eq(tag, sym("inv")) &&
            al_eq(head(nth(nth(1, al_vec_ref(tdag, cid)), inv_consts)), sym("reg"))
        )
    );
    if (al_eq(tag, sym("iv")) && (!al_truthy(&(pp_p))) && (r1 == 0)) {
        vec![rem1, free, cons(iv_step, acc)]
    } else if (al_truthy(&(pin_p)) || (!(r1 == 0)) || (al_vec_ref(loc, cid) == keep_r)) {
        vec![rem1, free, acc]
    } else {
        vec![rem1, cons(al_vec_ref(loc, cid), free), acc]
    }
}

/// True when scalar DAG node `cid` is a modifiable temp dying at this use (`rem[cid] == 1`).
// local
fn xa_be_x64_avx_sc_dies_p(cid: Val, tdag: Val, inv_consts: Val, rem: Val, pp_p: Val) -> Val {
    let nd = al_vec_ref(tdag, cid);
    if (al_vec_ref(rem, cid) == 1) {
        al_or(
            (if al_eq(head(nd), sym("iv")) { pp_p } else { None }),
            || (
                (!(al_eq(head(nd), sym("iv")))) &&
                (!(al_eq(head(nd), sym("inv")) && al_eq(head(nth(nth(1, nd), inv_consts)), sym("reg"))))
            )
        )
    } else {
        None
    }
}

/// Emit one scalar GPR DAG node `i` for a hybrid scalar lane; returns `(list loc rem free acc)` or nil.
// local
fn xa_be_x64_avx_emit_sc_node(i: Val, tdag: Val, inv_consts: Val, rem: Val, loc: Val, r_iv: Val, pp_p: Val, iv_step: Val, free: Val, acc: Val) -> Val {
    let nd = al_vec_ref(tdag, i);
    let tag = head(nd);
    if al_eq(tag, sym("iv")) {
        vec![i64_vec_set(loc, i, r_iv), rem, free, acc]
    } else if al_eq(tag, sym("inv")) {
        let ck = nth(nth(1, nd), inv_consts);
        if al_eq(head(ck), sym("reg")) {
            vec![i64_vec_set(loc, i, tail(ck)), rem, free, acc]
        } else if free.is_none() {
            None
        } else {
            let dst = head(free);
            vec![i64_vec_set(loc, i, dst), rem, tail(free), cons(vec![4, dst, tail(ck)], acc)]
        }
    } else if (al_eq(tag, sym("un")) || al_eq(tag, sym("sh"))) {
        let op = nth(1, nd);
        let a = nth(2, nd);
        let ra = al_vec_ref(loc, a);
        let reuse = xa_be_x64_avx_sc_dies_p(a, tdag, inv_consts, rem, pp_p);
        if ((!al_truthy(&(reuse))) && free.is_none()) {
            None
        } else {
            let dst = (if al_truthy(&(reuse)) { ra } else { head(free) });
            let f1 = (if al_truthy(&(reuse)) { free } else { tail(free) });
            let a0 = (if al_truthy(&(reuse)) { acc } else { cons(vec![1, dst, ra], acc) });
            let ins = (if al_eq(op, sym("not")) { vec![62, dst] } else { (if al_eq(op, sym("neg")) { vec![61, dst] } else { (if al_eq(op, sym("shl")) { vec![34, dst, nth(3, nd)] } else { (if al_eq(op, sym("shr")) { vec![35, dst, nth(3, nd)] } else { vec![183, dst, nth(3, nd)] }) }) }) });
            let d1 = xa_be_x64_avx_sc_dec(a, dst, tdag, inv_consts, rem, loc, pp_p, iv_step, f1, cons(ins, a0));
            cons(i64_vec_set(loc, i, dst), d1)
        }
    } else {
        let op = nth(1, nd);
        let a = nth(2, nd);
        let b = nth(3, nd);
        let ra = al_vec_ref(loc, a);
        let rb = al_vec_ref(loc, b);
        let ra_ok = xa_be_x64_avx_sc_dies_p(a, tdag, inv_consts, rem, pp_p);
        let rb_ok = if (!al_truthy(&(ra_ok))) {
            if (!(al_eq(op, sym("sub")))) {
                xa_be_x64_avx_sc_dies_p(b, tdag, inv_consts, rem, pp_p)
            } else {
                None
            }
        } else {
            None
        };
        let reuse = (if al_truthy(&(ra_ok)) { ra_ok } else { rb_ok });
        if ((!al_truthy(&(reuse))) && free.is_none()) {
            None
        } else {
            let dst = (if al_truthy(&(ra_ok)) { ra } else { (if al_truthy(&(rb_ok)) { rb } else { head(free) }) });
            let f1 = (if al_truthy(&(reuse)) { free } else { tail(free) });
            let a1 = (if al_truthy(&(ra_ok)) { cons(xa_be_x64_avx_sc_bin(op, ra, rb), acc) } else { (if al_truthy(&(rb_ok)) { cons(xa_be_x64_avx_sc_bin(op, rb, ra), acc) } else { cons(xa_be_x64_avx_sc_bin(op, dst, rb), cons(vec![1, dst, ra], acc)) }) });
            let d1 = xa_be_x64_avx_sc_dec(a, dst, tdag, inv_consts, rem, loc, pp_p, iv_step, f1, a1);
            let d2 = xa_be_x64_avx_sc_dec(b, dst, tdag, inv_consts, nth(0, d1), loc, pp_p, iv_step, nth(1, d1), nth(2, d1));
            cons(i64_vec_set(loc, i, dst), d2)
        }
    }
}

/// Loop emitting all scalar DAG nodes `0..n-1` for one hybrid scalar lane.
// local
fn xa_be_x64_avx_emit_sc_loop(i: Val, n: Val, tdag: Val, inv_consts: Val, rem: Val, loc: Val, r_iv: Val, pp_p: Val, iv_step: Val, free: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![loc, rem, free, acc]
    } else {
        let r = xa_be_x64_avx_emit_sc_node(i, tdag, inv_consts, rem, loc, r_iv, pp_p, iv_step, free, acc);
        if r.is_none() {
            None
        } else {
            xa_be_x64_avx_emit_sc_loop(al_wrap((i + 1)), n, tdag, inv_consts, nth(1, r), nth(0, r), r_iv, pp_p, iv_step, nth(2, r), nth(3, r))
        }
    }
}

/// Emit one complete scalar lane for single-IV/single-acc hybrid loop, returning forward IR list or nil.
// local
fn xa_be_x64_avx_emit_sc_lane(plan: Val, info: Val, r_iv: Val, pp_p: Val, iv_step: Val, r_acc: Val, free: Val) -> Val {
    let tdag = nth(0, plan);
    let nt = tdag.len();
    let inv_consts = nth(2, plan);
    let rt = head(nth(3, plan));
    let rop = nth(1, rt);
    let tid = nth(2, rt);
    let rem = xa_be_x64_avx_copy_iv(nth(0, info), 0, nt, vec![0; (nt) as usize]);
    let a0 = (if al_truthy(&(pp_p)) { vec![iv_step] } else { None });
    let r = xa_be_x64_avx_emit_sc_loop(0, nt, tdag, inv_consts, rem, vec![-1; (nt) as usize], r_iv, pp_p, iv_step, free, a0);
    if r.is_none() {
        None
    } else {
        let loc = nth(0, r);
        let a1 = cons(xa_be_x64_avx_sc_bin(rop, r_acc, al_vec_ref(loc, tid)), nth(3, r));
        let d1 = xa_be_x64_avx_sc_dec(tid, -1, tdag, inv_consts, nth(1, r), loc, pp_p, iv_step, nth(2, r), a1);
        reverse(nth(2, d1))
    }
}

/// Split forward instruction list `xs` by taking up to `k` elements onto reversed `acc`; returns `(cons new-acc rest)`.
// local
fn xa_be_x64_avx_take_rev(xs: Val, k: i64, acc: Val) -> Val {
    if (xs.is_none() || (k <= 0)) {
        cons(acc, xs)
    } else {
        xa_be_x64_avx_take_rev(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))
    }
}

/// Interleave forward AVX2 instruction list `vxs` evenly across a list of forward scalar lane lists `slanes` onto reversed `acc`.
pub fn xa_be_x64_avx_interleave(slanes: Val, vxs: Val, n_rem: i64, acc: Val) -> Val {
    if slanes.is_none() {
        xa_rev_prepend(vxs, acc)
    } else {
        let a1 = xa_rev_prepend(head(slanes), acc);
        let vlen = xa_list_len(vxs);
        let q = (if (n_rem <= 1) { vlen } else { al_div(al_wrap((vlen + al_wrap((n_rem - 1)))), n_rem) });
        let tk = xa_be_x64_avx_take_rev(vxs, q, a1);
        xa_be_x64_avx_interleave(tail(slanes), tail(tk), al_wrap((n_rem - 1)), head(tk))
    }
}

/// Collect bitmask of GPRs referenced as `(reg . r)` inside `inv-consts`.
// local
fn xa_be_x64_avx_inv_reg_mask(ics: Val, m: Val) -> Val {
    if ics.is_none() {
        m
    } else {
        let ck = head(ics);
        xa_be_x64_avx_inv_reg_mask(tail(ics), (if al_eq(head(ck), sym("reg")) { (m | al_wrap((1 << (tail(ck) & 63)))) } else { m }))
    }
}

/// Collect all caller-saved GPRs in `cands` whose bit is 0 in `mask`.
// local
fn xa_be_x64_avx_free_gprs(mask: Val, cands: Val, acc: Val) -> Val {
    if cands.is_none() {
        reverse(acc)
    } else {
        xa_be_x64_avx_free_gprs(mask, tail(cands), (if ((mask & al_wrap((1 << (head(cands) & 63)))) == 0) { cons(head(cands), acc) } else { acc }))
    }
}

/// Pair up to `need` stashable GPRs from `cands` (absent from `forbid`) with spare XMMs (keeping `>= 3` XMMs free).
// local
fn xa_be_x64_avx_stash_gprs(cands: Val, forbid: Val, free_xs: Val, need: i64, acc: Val) -> Val {
    if (cands.is_none() || (need <= 0) || (xa_list_len(free_xs) <= 3)) {
        vec![reverse(acc), free_xs]
    } else {
        let r = head(cands);
        if (!((forbid & al_wrap((1 << (r & 63)))) == 0)) {
            xa_be_x64_avx_stash_gprs(tail(cands), forbid, free_xs, need, acc)
        } else {
            let rx = reverse(free_xs);
            let xs = head(rx);
            let f1 = reverse(tail(rx));
            xa_be_x64_avx_stash_gprs(tail(cands), (forbid | al_wrap((1 << (r & 63)))), f1, al_wrap((need - 1)), cons(cons(r, xs), acc))
        }
    }
}

/// Emit `(259 x r)` (`vmovq xmm, r`) saves for stashed `(r . x)` pairs, prepended onto reversed `acc`.
// local
fn xa_be_x64_avx_emit_stashes(stashes: Val, acc: Val) -> Val {
    if stashes.is_none() {
        acc
    } else {
        xa_be_x64_avx_emit_stashes(tail(stashes), cons(vec![259, tail(head(stashes)), head(head(stashes))], acc))
    }
}

/// Emit `(260 r x)` (`vmovq r, xmm`) restores for stashed `(r . x)` pairs, prepended onto reversed `acc`.
// local
fn xa_be_x64_avx_emit_restores(stashes: Val, acc: Val) -> Val {
    if stashes.is_none() {
        acc
    } else {
        xa_be_x64_avx_emit_restores(tail(stashes), cons(vec![260, head(head(stashes)), tail(head(stashes))], acc))
    }
}

/// Emit scalar accumulator identity init (`xor r, r` for xor/add/or, `mov r, -1` for and) onto reversed `acc`.
// local
fn xa_be_x64_avx_init_sc_acc(r: Val, rop: Val, acc: Val) -> Val {
    cons((if al_eq(rop, sym("and")) { vec![4, r, -1] } else { vec![163, r, r] }), acc)
}

/// Merge 2nd-group 256-bit AVX2 accumulators `acc1-ys` into `acc0-ys`.
// local
fn xa_be_x64_avx_merge_accs(roots: Val, j: Val, acc0_ys: Val, acc1_ys: Val, acc: Val) -> Val {
    if roots.is_none() {
        acc
    } else {
        let rop = nth(1, head(roots));
        let y0 = al_vec_ref(acc0_ys, j);
        let y1 = al_vec_ref(acc1_ys, j);
        xa_be_x64_avx_merge_accs(tail(roots), al_wrap((j + 1)), acc0_ys, acc1_ys, cons(xa_be_x64_avx_v256_bin(rop, y0, y0, y1), acc))
    }
}

/// Horizontally reduce each 4-lane 256-bit AVX2 accumulator `acc0-ys[j]` into its scalar GPR `r` via scratch `ymm0`/`tmp`.
// local
fn xa_be_x64_avx_hreduce_accs(roots: Val, j: Val, acc0_ys: Val, tmp: Val, acc: Val) -> Val {
    if roots.is_none() {
        acc
    } else {
        let rt = head(roots);
        let r = nth(0, rt);
        let rop = nth(1, rt);
        let y0 = al_vec_ref(acc0_ys, j);
        let a1 = cons(
            xa_be_x64_avx_sc_bin(rop, r, tmp),
            cons(
                vec![260, tmp, y0],
                cons(
                    xa_be_x64_avx_v256_bin(rop, y0, y0, 0),
                    cons(
                        vec![255, 0, y0, 238],
                        cons(xa_be_x64_avx_v256_bin(rop, y0, y0, 0), cons(vec![258, 0, y0, 1], acc))
                    )
                )
            )
        );
        xa_be_x64_avx_hreduce_accs(tail(roots), al_wrap((j + 1)), acc0_ys, tmp, a1)
    }
}

/// Locate the first `iv-vec` entry whose base GPR is `r`, returning `(cons index lane0-offset)`.
// local
fn xa_be_x64_avx_find_iv_vec(r: Val, iv_vecs: Val, i: Val) -> Val {
    if (nth(0, head(iv_vecs)) == r) {
        cons(i, nth(1, head(iv_vecs)))
    } else {
        xa_be_x64_avx_find_iv_vec(r, tail(iv_vecs), al_wrap((i + 1)))
    }
}

/// Recover final scalar value for each IV `r` as `lane0(ymmIV0) - off_0` (exact mod 2^64).
// local
fn xa_be_x64_avx_recover_ivs(ivs: Val, iv_vecs: Val, iv0_ys: Val, tmp: Val, acc: Val) -> Val {
    if ivs.is_none() {
        acc
    } else {
        let r = head(head(ivs));
        let iv_info = xa_be_x64_avx_find_iv_vec(r, iv_vecs, 0);
        let o0 = tail(iv_info);
        let a1 = cons(vec![260, r, al_vec_ref(iv0_ys, head(iv_info))], acc);
        let a2 = if (pairp(nth(1, o0)) || pairp(nth(2, o0)) || (!(nth(3, o0) == 0))) {
            cons(vec![24, r, tmp], xa_be_x64_avx_emit_aff(tmp, None, nth(1, o0), nth(2, o0), nth(3, o0), a1))
        } else {
            a1
        };
        xa_be_x64_avx_recover_ivs(tail(ivs), iv_vecs, iv0_ys, tmp, a2)
    }
}

/// Recover scalar IV `r` directly from live scalar `r = s_final + o0` as `r - o0` via `tmp`.
// local
fn xa_be_x64_avx_recover_sc_iv(r: Val, o0: Val, tmp: Val, acc: Val) -> Val {
    if (pairp(nth(1, o0)) || pairp(nth(2, o0)) || (!(nth(3, o0) == 0))) {
        cons(vec![24, r, tmp], xa_be_x64_avx_emit_aff(tmp, None, nth(1, o0), nth(2, o0), nth(3, o0), acc))
    } else {
        acc
    }
}

/// Emit trip-count guard jumping to `skip-lbl` unless strictly more than `4 * vstep` counter units remain.
// local
fn xa_be_x64_avx_emit_guard(kind: Val, cnt: Val, vstep0: Val, lim: Val, tmp: Val, skip_lbl: Val, acc: Val) -> Val {
    xa_be_x64_avx_emit_guard_k(kind, cnt, if (al_eq(kind, sym("jl-i")) && (!(al_truthy(&(xa_be_x64_i32_fits((lim - (4 * vstep0)))))))) {
        vstep0
    } else {
        al_wrap((4 * vstep0))
    }, lim, tmp, skip_lbl, acc)
}

/// Emit the guard of `xa-be-x64-avx-emit-guard` for minimum remaining counter units `vstep`.
// local
fn xa_be_x64_avx_emit_guard_k(kind: Val, cnt: Val, vstep: Val, lim: Val, tmp: Val, skip_lbl: Val, acc: Val) -> Val {
    let __xar_case_k = kind;
    if __xar_case_k == sym("js") {
        cons(vec![5, "ge", skip_lbl], cons(vec![10, cnt, al_wrap((0 - vstep))], acc))
    } else if __xar_case_k == sym("jl-i") {
        cons(vec![5, "ge", skip_lbl], cons(vec![10, cnt, al_wrap((lim - vstep))], acc))
    } else if __xar_case_k == sym("jl-r") {
        cons(
            vec![5, "le", skip_lbl],
            cons(
                vec![10, tmp, vstep],
                cons(vec![5, "o", skip_lbl], cons(vec![24, tmp, cnt], cons(vec![1, tmp, lim], acc)))
            )
        )
    } else if __xar_case_k == sym("jl-m") {
        cons(
            vec![5, "le", skip_lbl],
            cons(
                vec![10, tmp, vstep],
                cons(vec![5, "o", skip_lbl], cons(vec![24, tmp, cnt], cons(vec![2, tmp, 5, head(lim)], acc)))
            )
        )
    } else {
        cons(vec![5, "le", skip_lbl], cons(vec![10, cnt, vstep], acc))
    }
}

/// Emit counter bias (`js`/`jg`/`jne1`) or `tmp = lim - vstep` (`jl-r`/`jl-m`) right before entering a stepped loop.
// local
fn xa_be_x64_avx_emit_bias(kind: Val, cnt: Val, vstep: Val, lim: Val, tmp: Val, acc: Val) -> Val {
    let __xar_case_k = kind;
    if __xar_case_k == sym("js") {
        cons(vec![11, cnt, vstep], acc)
    } else if __xar_case_k == sym("jl-r") {
        cons(vec![12, tmp, vstep], cons(vec![1, tmp, lim], acc))
    } else if __xar_case_k == sym("jl-m") {
        cons(vec![12, tmp, vstep], cons(vec![2, tmp, 5, head(lim)], acc))
    } else if __xar_case_k == sym("jg") || __xar_case_k == sym("jne1") {
        cons(vec![12, cnt, vstep], acc)
    } else {
        acc
    }
}

/// Emit counter unbias after exiting a biased loop.
// local
fn xa_be_x64_avx_emit_unbias(kind: Val, cnt: Val, vstep: Val, acc: Val) -> Val {
    let __xar_case_k = kind;
    if __xar_case_k == sym("js") {
        cons(vec![12, cnt, vstep], acc)
    } else if __xar_case_k == sym("jg") || __xar_case_k == sym("jne1") {
        cons(vec![11, cnt, vstep], acc)
    } else {
        acc
    }
}

/// Emit backedge latch for a biased stepped loop.
// local
fn xa_be_x64_avx_emit_latch(kind: Val, cnt: Val, vstep: Val, lim: Val, tmp: Val, lbl: Val, acc: Val) -> Val {
    let __xar_case_k = kind;
    if __xar_case_k == sym("js") {
        cons(vec![5, "s", lbl], cons(vec![11, cnt, vstep], acc))
    } else if __xar_case_k == sym("jl-i") {
        cons(
            vec![5, "l", lbl],
            cons(vec![10, cnt, al_wrap((lim - vstep))], cons(vec![11, cnt, vstep], acc))
        )
    } else if __xar_case_k == sym("jl-r") || __xar_case_k == sym("jl-m") {
        cons(vec![5, "l", lbl], cons(vec![22, cnt, tmp], cons(vec![11, cnt, vstep], acc)))
    } else {
        cons(vec![5, "g", lbl], cons(vec![12, cnt, vstep], acc))
    }
}

/// Rewrite `orig-loop` (instructions between `L_hdr` and its backedge) with its backedge targeting `l-sc`.
pub fn xa_be_x64_avx_retarget_sc(orig_rev: Val, l_sc: Val) -> Val {
    let jcc = head(orig_rev);
    reverse(cons(vec![head(jcc), nth(1, jcc), l_sc], tail(orig_rev)))
}

/// Allocate `k` module-unique numeric local labels from `cmod`, returning `(cons lbls new-cmod)`.
pub fn xa_be_x64_avx_alloc_lbls(k: i64, cmod: Val, acc: Val) -> Val {
    if (k <= 0) {
        cons(reverse(acc), cmod)
    } else {
        let lp = xa_cmod_label(".Lavx_", cmod);
        xa_be_x64_avx_alloc_lbls(al_wrap((k - 1)), tail(lp), cons(head(lp), acc))
    }
}

/// Count `(iv ...)` nodes in `tdag`; hybrid scalar modes require exactly one `(iv 0)` node (at index 0).
// local
fn xa_be_x64_avx_count_iv_nodes(tdag: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_be_x64_avx_count_iv_nodes(tdag, al_wrap((i + 1)), n, (if al_eq(head(al_vec_ref(tdag, i)), sym("iv")) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Compute bitmask of all GPRs in list `rs`.
// local
fn xa_be_x64_avx_reg_list_mask(rs: Val, m: Val) -> Val {
    if rs.is_none() {
        m
    } else {
        xa_be_x64_avx_reg_list_mask(tail(rs), (m | al_wrap((1 << (head(rs) & 63)))))
    }
}

/// Emit a pair of zero-mov Mode-1 scalar lanes `(r0, stp0)` and `(r1, stp1)`; when `a1 < 0` and both results land in
/// `r0`/`r1`, tree-fold `(r1 rop r0)` then `(a0 rop r1)` to halve the `a0` dependency chain with zero extra GPRs/insns.
// local
fn xa_be_x64_avx_emit_pp_pair(plan: Val, info: Val, r0: Val, stp0: Val, r1: Val, stp1: Val, a0: Val, a1: Val) -> Val {
    let tdag = nth(0, plan);
    let nt = tdag.len();
    let ics = nth(2, plan);
    let rt = head(nth(3, plan));
    let rop = nth(1, rt);
    let tid = nth(2, rt);
    let rem0 = xa_be_x64_avx_copy_iv(nth(0, info), 0, nt, vec![0; (nt) as usize]);
    let rem1 = xa_be_x64_avx_copy_iv(nth(0, info), 0, nt, vec![0; (nt) as usize]);
    let c0 = xa_be_x64_avx_emit_sc_loop(0, nt, tdag, ics, rem0, vec![-1; (nt) as usize], r0, true, stp0, None, vec![stp0]);
    let c1 = if c0.is_none() {
        None
    } else {
        xa_be_x64_avx_emit_sc_loop(0, nt, tdag, ics, rem1, vec![-1; (nt) as usize], r1, true, stp1, None, vec![stp1])
    };
    if c1.is_none() {
        None
    } else {
        let k0 = al_vec_ref(nth(0, c0), tid);
        let k1 = al_vec_ref(nth(0, c1), tid);
        if ((a1 < 0) && (k0 == r0) && (k1 == r1) && (!(r0 == r1))) {
            vec![
                reverse(nth(3, c0)),
                reverse(cons(xa_be_x64_avx_sc_bin(rop, a0, r1), cons(xa_be_x64_avx_sc_bin(rop, r1, r0), nth(3, c1))))
            ]
        } else {
            vec![
                reverse(cons(xa_be_x64_avx_sc_bin(rop, a0, k0), nth(3, c0))),
                reverse(cons(xa_be_x64_avx_sc_bin(rop, (if (a1 >= 0) { a1 } else { a0 }), k1), nth(3, c1)))
            ]
        }
    }
}

/// Build Hybrid Mode 1 (`8s + 16v` zero-mov 2-round ping-pong = 24 lanes/iter, `vstep = 6 * step`), or nil.
// local
fn xa_be_x64_avx_try_hyb_pp(l_hdr: Val, latch: Val, plan: Val, info: Val, orig_rev: Val, free_gs: Val, forbid_st: Val, tmp: Val, cmod: Val) -> Val {
    let kind = nth(0, latch);
    let cnt = nth(1, latch);
    let step = nth(2, latch);
    let lim = nth(3, latch);
    let tdag = nth(0, plan);
    let iv_vecs = nth(1, plan);
    let acc_roots = nth(3, plan);
    let ivs = nth(4, plan);
    let u = nth(5, plan);
    let s6 = al_wrap((6 * step));
    let ok = if (u == 4) {
        if (xa_list_len(ivs) == 1) {
            if (xa_list_len(iv_vecs) == 1) {
                if (xa_list_len(acc_roots) == 1) {
                    if (xa_be_x64_avx_count_iv_nodes(tdag, 0, tdag.len(), 0) == 1) {
                        if al_eq(head(tdag[0]), sym("iv")) {
                            if (!(al_truthy(&(nth(4, info))))) {
                                if (tdag.len() <= 6) {
                                    if ((nth(0, info))[0] == 1) {
                                        if (xa_list_len(free_gs) >= 4) {
                                            if al_truthy(&(xa_be_x64_i32_fits((6 * step)))) {
                                                (if (!(al_eq(kind, sym("jl-i")))) { true } else { xa_be_x64_i32_fits((lim - (6 * step))) })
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
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if (!al_truthy(&(ok))) {
        None
    } else {
        let pins = xa_be_x64_avx_alloc_pins(plan, info, 2);
        if pins.is_none() {
            None
        } else {
            let s0 = head(head(ivs));
            let d = tail(head(ivs));
            let ivk = head(iv_vecs);
            let o0 = nth(1, ivk);
            let o1 = nth(2, ivk);
            let o2 = nth(3, ivk);
            let o3 = nth(4, ivk);
            let a0 = nth(0, head(acc_roots));
            let rop = nth(1, head(acc_roots));
            let s1 = nth(0, free_gs);
            let s2 = nth(1, free_gs);
            let s3 = nth(2, free_gs);
            let st12 = nth(3, free_gs);
            let rest_gs = tail(tail(tail(tail(free_gs))));
            let need_st = al_wrap((3 - xa_list_len(rest_gs)));
            let fb = (forbid_st | xa_be_x64_avx_reg_list_mask(free_gs, 0));
            let sr = if (need_st > 0) {
                xa_be_x64_avx_stash_gprs(vec![7, 8, 9, 10, 11, 0, 1, 2, 6], fb, pins[9], need_st, None)
            } else {
                vec![None, pins[9]]
            };
            let stashes = nth(0, sr);
            let fys = nth(1, sr);
            let pool = xa_append_fast(rest_gs, xa_be_x64_avx_iv_regs(stashes, None));
            if (xa_list_len(pool) < 2) {
                None
            } else {
                let p0 = nth(0, pool);
                let p1 = nth(1, pool);
                let a1 = (if (xa_list_len(pool) >= 3) { nth(2, pool) } else { -1 });
                let q0 = xa_be_x64_avx_emit_pp_pair(plan, info, s0, vec![148, p0, s0, st12, 0, 0], s1, vec![148, p1, s1, st12, 0, 0], a0, a1);
                let q1 = if q0.is_none() {
                    None
                } else {
                    xa_be_x64_avx_emit_pp_pair(plan, info, s2, vec![148, s0, s2, st12, 0, 0], s3, vec![148, s1, s3, st12, 0, 0], a0, a1)
                };
                let q2 = if q1.is_none() {
                    None
                } else {
                    xa_be_x64_avx_emit_pp_pair(plan, info, s0, vec![148, s2, s0, st12, 0, 0], s1, vec![148, s3, s1, st12, 0, 0], a0, a1)
                };
                let q3 = if q2.is_none() {
                    None
                } else {
                    xa_be_x64_avx_emit_pp_pair(plan, info, p0, vec![148, s0, p0, st12, 0, 0], p1, vec![148, s1, p1, st12, 0, 0], a0, a1)
                };
                let v0 = xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[5], pins[4], pins[7], fys, None);
                let v1 = xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[6], pins[4], pins[8], fys, None);
                if (q3.is_none() || v0.is_none() || v1.is_none()) {
                    None
                } else {
                    let al = xa_be_x64_avx_alloc_lbls(2, cmod, None);
                    let ls = head(al);
                    let cm1 = tail(al);
                    let l_hyb = nth(0, ls);
                    let l_sc = nth(1, ls);
                    let jlr_p = al_eq(kind, sym("jl-r"));
                    let p_00 = if al_truthy(&(jlr_p)) {
                        cons(vec![5, "o", l_sc], cons(vec![11, tmp, s6], cons(vec![1, tmp, lim], vec![vec![0, l_hdr]])))
                    } else {
                        vec![vec![0, l_hdr]]
                    };
                    let p_0 = xa_be_x64_avx_emit_guard(kind, cnt, s6, lim, tmp, l_sc, p_00);
                    let p_1 = cons(vec![5, "e", l_sc], cons(vec![28, tmp, tmp], cons(vec![16, tmp, "rt_has_avx2_fma"], p_0)));
                    let p_2 = xa_be_x64_avx_emit_v256_pre(plan, pins, 2, true, 3, tmp, p_1);
                    let p_3 = xa_be_x64_avx_emit_aff(s1, s0, nth(1, o1), nth(2, o1), nth(3, o1), p_2);
                    let p_4 = xa_be_x64_avx_emit_aff(s2, s0, nth(1, o2), nth(2, o2), nth(3, o2), p_3);
                    let p_5 = xa_be_x64_avx_emit_aff(s3, s0, nth(1, o3), nth(2, o3), nth(3, o3), p_4);
                    let p_6 = xa_be_x64_avx_emit_aff_add(s0, o0, p_5);
                    let p_7 = cons(
                        vec![148, st12, st12, st12, 1, 0],
                        xa_be_x64_avx_emit_aff(st12, None, nth(1, d), nth(2, d), nth(3, d), p_6)
                    );
                    let p_8 = xa_be_x64_avx_emit_stashes(stashes, p_7);
                    let p_9 = (if (a1 >= 0) { xa_be_x64_avx_init_sc_acc(a1, rop, p_8) } else { p_8 });
                    let p_10 = if al_truthy(&(jlr_p)) {
                        cons(vec![11, cnt, s6], p_9)
                    } else {
                        xa_be_x64_avx_emit_bias(kind, cnt, s6, lim, tmp, p_9)
                    };
                    let b_0 = cons(vec![0, l_hyb], cons(vec![191], p_10));
                    let b_1 = xa_be_x64_avx_interleave(q0, reverse(v0), 2, b_0);
                    let b_2 = xa_be_x64_avx_interleave(q1, reverse(v1), 2, b_1);
                    let b_3 = xa_be_x64_avx_interleave(q2, reverse(v0), 2, b_2);
                    let b_4 = xa_be_x64_avx_interleave(q3, reverse(v1), 2, b_3);
                    let e_0 = if al_truthy(&(jlr_p)) {
                        cons(vec![5, "l", l_hyb], cons(vec![22, cnt, lim], cons(vec![11, cnt, s6], b_4)))
                    } else {
                        xa_be_x64_avx_emit_latch(kind, cnt, s6, lim, tmp, l_hyb, b_4)
                    };
                    let e_1 = (if (a1 >= 0) { cons(xa_be_x64_avx_sc_bin(rop, a0, a1), e_0) } else { e_0 });
                    let e_2 = xa_be_x64_avx_merge_accs(acc_roots, 0, pins[7], pins[8], e_1);
                    let e_3 = xa_be_x64_avx_hreduce_accs(acc_roots, 0, pins[7], p0, e_2);
                    let e_4 = cons(vec![105], xa_be_x64_avx_emit_restores(stashes, e_3));
                    let e_5 = xa_be_x64_avx_recover_sc_iv(s0, o0, s1, e_4);
                    let e_6 = if al_truthy(&(jlr_p)) {
                        cons(vec![12, cnt, s6], e_5)
                    } else {
                        xa_be_x64_avx_emit_unbias(kind, cnt, s6, e_5)
                    };
                    let sc = cons(vec![0, l_sc], xa_be_x64_avx_retarget_sc(orig_rev, l_sc));
                    cons(xa_rev_prepend(e_6, sc), cm1)
                }
            }
        }
    }
}

/// Build Hybrid Mode 2 (`4s + 8v` = 12 lanes/iter for `nv=2`, or `4s + 4v` = 8 lanes/iter for `nv=1`), or nil.
// local
fn xa_be_x64_avx_try_hyb_heavy_nv(l_hdr: Val, latch: Val, plan: Val, info: Val, orig_rev: Val, free_gs: Val, forbid_st: Val, tmp: Val, cmod: Val, nv: i64) -> Val {
    let kind = nth(0, latch);
    let cnt = nth(1, latch);
    let step = nth(2, latch);
    let lim = nth(3, latch);
    let tdag = nth(0, plan);
    let iv_vecs = nth(1, plan);
    let acc_roots = nth(3, plan);
    let ivs = nth(4, plan);
    let u = nth(5, plan);
    let mult = al_wrap((nv + 1));
    let vstep = al_wrap((mult * step));
    let step2 = if ((u == 4) &&
            (xa_list_len(ivs) == 1) &&
            (xa_list_len(iv_vecs) == 1) &&
            (xa_list_len(acc_roots) == 1) &&
            (xa_be_x64_avx_count_iv_nodes(tdag, 0, tdag.len(), 0) == 1)) {
        {
            let ivk = head(iv_vecs);
            xa_be_x64_avx_step2(nth(1, ivk), nth(2, ivk), nth(3, ivk), nth(4, ivk), tail(head(ivs)))
        }
    } else {
        None
    };
    let ok = if (!step2.is_none()) {
        if (xa_list_len(free_gs) >= 2) {
            if al_truthy(&(xa_be_x64_i32_fits((mult * step)))) {
                (if (!(al_eq(kind, sym("jl-i")))) { true } else { xa_be_x64_i32_fits((lim - (mult * step))) })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if (!al_truthy(&(ok))) {
        None
    } else {
        let pins = xa_be_x64_avx_alloc_pins(plan, info, nv);
        if pins.is_none() {
            None
        } else {
            let s0 = head(head(ivs));
            let ivk = head(iv_vecs);
            let o0 = nth(1, ivk);
            let o1 = nth(2, ivk);
            let a0 = nth(0, head(acc_roots));
            let rop = nth(1, head(acc_roots));
            let s1 = nth(0, free_gs);
            let st2 = nth(1, free_gs);
            let rest_gs = tail(tail(free_gs));
            let need_st = al_wrap((4 - xa_list_len(rest_gs)));
            let fb = (forbid_st | xa_be_x64_avx_reg_list_mask(free_gs, 0));
            let sr = if (need_st > 0) {
                xa_be_x64_avx_stash_gprs(vec![10, 8, 9, 11, 0, 1, 2, 6, 7], fb, pins[9], need_st, None)
            } else {
                vec![None, pins[9]]
            };
            let stashes = nth(0, sr);
            let fys = nth(1, sr);
            let pool = xa_append_fast(rest_gs, xa_be_x64_avx_iv_regs(stashes, None));
            if (xa_list_len(pool) < 3) {
                None
            } else {
                let sc_t0 = nth(0, pool);
                let sc_t1 = nth(1, pool);
                let st_big = nth(2, pool);
                let a1 = (if (xa_list_len(pool) >= 4) { nth(3, pool) } else { -1 });
                let acc_b = (if (a1 >= 0) { a1 } else { a0 });
                let sc_free = vec![sc_t0, sc_t1];
                let l0 = xa_be_x64_avx_emit_sc_lane(plan, info, s0, None, vec![23, s0, st2], a0, sc_free);
                let l1 = xa_be_x64_avx_emit_sc_lane(plan, info, s1, None, vec![23, s1, st2], acc_b, sc_free);
                let l2 = xa_be_x64_avx_emit_sc_lane(plan, info, s0, None, vec![23, s0, st_big], a0, sc_free);
                let l3 = xa_be_x64_avx_emit_sc_lane(plan, info, s1, None, vec![23, s1, st_big], acc_b, sc_free);
                let v0 = xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[5], pins[4], pins[7], fys, None);
                let v1 = if (v0.is_none() || (nv == 1)) {
                    v0
                } else {
                    xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[6], pins[4], pins[8], fys, None)
                };
                if (l0.is_none() || l1.is_none() || l2.is_none() || l3.is_none() || v0.is_none() || v1.is_none()) {
                    None
                } else {
                    let al = xa_be_x64_avx_alloc_lbls(2, cmod, None);
                    let ls = head(al);
                    let cm1 = tail(al);
                    let l_hyb = nth(0, ls);
                    let l_sc = nth(1, ls);
                    let p_0 = xa_be_x64_avx_emit_guard(kind, cnt, vstep, lim, tmp, l_sc, vec![vec![0, l_hdr]]);
                    let p_1 = cons(vec![5, "e", l_sc], cons(vec![28, tmp, tmp], cons(vec![16, tmp, "rt_has_avx2_fma"], p_0)));
                    let p_2 = xa_be_x64_avx_emit_v256_pre(plan, pins, nv, true, mult, tmp, p_1);
                    let p_3 = xa_be_x64_avx_emit_aff(s1, s0, nth(1, o1), nth(2, o1), nth(3, o1), p_2);
                    let p_4 = xa_be_x64_avx_emit_aff_add(s0, o0, p_3);
                    let p_5 = xa_be_x64_avx_emit_aff(st2, None, nth(1, step2), nth(2, step2), nth(3, step2), p_4);
                    let p_6 = xa_be_x64_avx_emit_stashes(stashes, p_5);
                    let p_7 = cons(vec![148, st_big, st2, st2, (if (nv == 2) { 2 } else { 1 }), 0], p_6);
                    let p_8 = (if (a1 >= 0) { xa_be_x64_avx_init_sc_acc(a1, rop, p_7) } else { p_7 });
                    let p_9 = xa_be_x64_avx_emit_bias(kind, cnt, vstep, lim, tmp, p_8);
                    let b_0 = cons(vec![0, l_hyb], cons(vec![191], p_9));
                    let b_1 = if (nv == 2) {
                        xa_be_x64_avx_interleave(vec![l2, l3], reverse(v1), 2, xa_be_x64_avx_interleave(vec![l0, l1], reverse(v0), 2, b_0))
                    } else {
                        xa_be_x64_avx_interleave(vec![l0, l1, l2, l3], reverse(v0), 4, b_0)
                    };
                    let e_0 = xa_be_x64_avx_emit_latch(kind, cnt, vstep, lim, tmp, l_hyb, b_1);
                    let e_1 = (if (a1 >= 0) { cons(xa_be_x64_avx_sc_bin(rop, a0, a1), e_0) } else { e_0 });
                    let e_2 = (if (nv == 2) { xa_be_x64_avx_merge_accs(acc_roots, 0, pins[7], pins[8], e_1) } else { e_1 });
                    let e_3 = xa_be_x64_avx_hreduce_accs(acc_roots, 0, pins[7], sc_t0, e_2);
                    let e_4 = cons(vec![105], xa_be_x64_avx_emit_restores(stashes, e_3));
                    let e_5 = xa_be_x64_avx_recover_sc_iv(s0, o0, s1, e_4);
                    let e_6 = xa_be_x64_avx_emit_unbias(kind, cnt, vstep, e_5);
                    let sc = cons(vec![0, l_sc], xa_be_x64_avx_retarget_sc(orig_rev, l_sc));
                    cons(xa_rev_prepend(e_6, sc), cm1)
                }
            }
        }
    }
}

/// Build Pure 256-bit AVX2 mode (`0s + 8v` for `u=4, nv=2` or `0s + 4v` for `u=1,2,4, nv=1`), or nil.
// local
fn xa_be_x64_avx_try_pure_v256_nv(l_hdr: Val, latch: Val, plan: Val, info: Val, orig_rev: Val, tmp: Val, cmod: Val, nv: i64) -> Val {
    let kind = nth(0, latch);
    let cnt = nth(1, latch);
    let step = nth(2, latch);
    let lim = nth(3, latch);
    let u = nth(5, plan);
    let scale_k = {
        match u {
            4 => {
                nv
            }
            2 => {
                2
            }
            _ => {
                4
            }
        }
    };
    let vstep = al_wrap((scale_k * step));
    let lim_ok = if al_truthy(&(xa_be_x64_i32_fits((scale_k * step)))) {
        if (!(al_eq(kind, sym("jl-i")))) {
            true
        } else {
            xa_be_x64_i32_fits((lim - (scale_k * step)))
        }
    } else {
        None
    };
    if (!al_truthy(&(lim_ok))) {
        None
    } else {
        let pins = xa_be_x64_avx_alloc_pins(plan, info, nv);
        if pins.is_none() {
            None
        } else {
            let fys = pins[9];
            let b0 = xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[5], pins[4], pins[7], fys, None);
            let b1 = if (b0.is_none() || (nv == 1)) {
                b0
            } else {
                xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[6], pins[4], pins[8], fys, b0)
            };
            if b1.is_none() {
                None
            } else {
                let al = xa_be_x64_avx_alloc_lbls(2, cmod, None);
                let ls = head(al);
                let cm1 = tail(al);
                let l_vec = nth(0, ls);
                let l_sc = nth(1, ls);
                let a0 = xa_be_x64_avx_emit_guard(kind, cnt, vstep, lim, tmp, l_sc, vec![vec![0, l_hdr]]);
                let a1 = cons(vec![5, "e", l_sc], cons(vec![28, tmp, tmp], cons(vec![16, tmp, "rt_has_avx2_fma"], a0)));
                let a2 = xa_be_x64_avx_emit_v256_pre(plan, pins, nv, None, scale_k, tmp, a1);
                let a3 = xa_be_x64_avx_emit_bias(kind, cnt, vstep, lim, tmp, a2);
                let a4 = xa_append_fast(b1, cons(vec![0, l_vec], cons(vec![191], a3)));
                let a5 = xa_be_x64_avx_emit_latch(kind, cnt, vstep, lim, tmp, l_vec, a4);
                let a6 = (if (nv == 2) { xa_be_x64_avx_merge_accs(nth(3, plan), 0, pins[7], pins[8], a5) } else { a5 });
                let a7 = xa_be_x64_avx_hreduce_accs(nth(3, plan), 0, pins[7], tmp, a6);
                let a8 = cons(vec![105], xa_be_x64_avx_recover_ivs(nth(4, plan), nth(1, plan), pins[5], tmp, a7));
                let a9 = xa_be_x64_avx_emit_unbias(kind, cnt, vstep, a8);
                let sc = cons(vec![0, l_sc], xa_be_x64_avx_retarget_sc(orig_rev, l_sc));
                cons(xa_rev_prepend(a9, sc), cm1)
            }
        }
    }
}

/// Build guarded Hybrid Scalar+AVX2 or Pure 256-bit AVX2 loop IR using 100% first-class opcodes 0..260.
// local
fn xa_be_x64_avx_build_loop(l_hdr: Val, latch: Val, plan: Val, orig_rev: Val, entry_live: Val, exit_live: Val, cmod: Val) -> Val {
    let kind = nth(0, latch);
    let cnt = nth(1, latch);
    let lim = nth(3, latch);
    let copy_r = nth(5, latch);
    let def_m = nth(6, plan);
    let use_m = nth(7, plan);
    let tdag = nth(0, plan);
    let nt = tdag.len();
    let ni = xa_list_len(nth(1, plan));
    let busy_all = (48 | (entry_live | (exit_live | (def_m | (use_m | (al_wrap((1 << (cnt & 63))) | ((if al_eq(kind, sym("jl-r")) { al_wrap((1 << (lim & 63))) } else { 0 }) | (if (copy_r >= 0) { al_wrap((1 << (copy_r & 63))) } else { 0 }))))))));
    let tmp_cands = xa_be_x64_avx_free_gprs(busy_all, vec![11, 10, 0, 1, 2, 6, 7, 8, 9], None);
    let tmp = (if tmp_cands.is_none() { -1 } else { head(tmp_cands) });
    if ((tmp < 0) || (!((entry_live & 65536) == 0)) || (!((exit_live & 65536) == 0))) {
        None
    } else {
        let i0 = xa_be_x64_avx_dag_info_loop(tdag, 0, nt, vec![0; (nt) as usize], vec![0; (ni) as usize], vec![None, None, None], HashMap::new());
        let u1 = xa_be_x64_avx_dag_add_roots(nth(3, plan), nth(0, i0));
        let info = vec![
            u1,
            xa_be_x64_avx_dag_sum_ivs(tdag, 0, nt, u1, nth(1, i0)),
            nth(2, i0),
            nth(3, i0),
            nth(4, i0),
            nth(5, i0)
        ];
        let inv_rm = xa_be_x64_avx_inv_reg_mask(nth(2, plan), 0);
        let keep_tmp = if (al_eq(kind, sym("jl-r")) || al_eq(kind, sym("jl-m"))) {
            al_wrap((1 << (tmp & 63)))
        } else {
            0
        };
        let live_hyb = (48 | (entry_live | (exit_live | (inv_rm | (keep_tmp | (al_wrap((1 << (cnt & 63))) | ((if al_eq(kind, sym("jl-r")) { al_wrap((1 << (lim & 63))) } else { 0 }) | (if (copy_r >= 0) { al_wrap((1 << (copy_r & 63))) } else { 0 }))))))));
        let free_gs = xa_be_x64_avx_free_gprs(live_hyb, vec![2, 11, 6, 7, 9, 10, 0, 1, 8], None);
        let forbid_st = (61496 | ((exit_live & 65535) | (inv_rm | (keep_tmp | (al_wrap((1 << (cnt & 63))) | ((if al_eq(kind, sym("jl-r")) { al_wrap((1 << (lim & 63))) } else { 0 }) | ((if (copy_r >= 0) { al_wrap((1 << (copy_r & 63))) } else { 0 }) | ((if pairp(nth(4, plan)) { al_wrap((1 << (head(head(nth(4, plan))) & 63))) } else { 0 }) | (if pairp(nth(3, plan)) { al_wrap((1 << (nth(0, head(nth(3, plan))) & 63))) } else { 0 })))))))));
        let free_pp = (if al_eq(kind, sym("jl-r")) { cons(tmp, free_gs) } else { free_gs });
        let r1 = xa_be_x64_avx_try_hyb_pp(l_hdr, latch, plan, info, orig_rev, free_pp, forbid_st, tmp, cmod);
        if (!r1.is_none()) {
            r1
        } else {
            let r2 = xa_be_x64_avx_try_hyb_heavy_nv(l_hdr, latch, plan, info, orig_rev, free_gs, forbid_st, tmp, cmod, 2);
            if (!r2.is_none()) {
                r2
            } else {
                let r3 = xa_be_x64_avx_try_hyb_heavy_nv(l_hdr, latch, plan, info, orig_rev, free_gs, forbid_st, tmp, cmod, 1);
                if (!r3.is_none()) {
                    r3
                } else {
                    let r4 = if (nth(5, plan) == 4) {
                        xa_be_x64_avx_try_pure_v256_nv(l_hdr, latch, plan, info, orig_rev, tmp, cmod, 2)
                    } else {
                        None
                    };
                    if (!r4.is_none()) {
                        r4
                    } else {
                        xa_be_x64_avx_try_pure_v256_nv(l_hdr, latch, plan, info, orig_rev, tmp, cmod, 1)
                    }
                }
            }
        }
    }
}

/// Compute live-mask right after the exact backedge `jcc` at `skip-n` instructions from the end of `rev-body`
/// (fails closed with -1 if `skip-n < 0` or `rev-body` does not land on `jcc`, so a later backedge to the same header
/// inside the same `lv-split` block can never mask live uses between the first and second backedges).
pub fn xa_be_x64_avx_exit_live(rev_body: Val, skip_n: Val, live: Val, jcc: Val, lbl_to_bid: Val, live_in_m: Val, ret_mask: Val) -> Val {
    if (rev_body.is_none() || (skip_n < 0)) {
        -1
    } else if (skip_n == 0) {
        if (head(rev_body) == jcc) {
            live
        } else {
            -1
        }
    } else {
        xa_be_x64_avx_exit_live(tail(rev_body), al_wrap((skip_n - 1)), xa_be_x64_lv_step(head(rev_body), live, lbl_to_bid, live_in_m, None, ret_mask), jcc, lbl_to_bid, live_in_m, ret_mask)
    }
}

/// Collect instructions of a single-block loop starting right after `(0 l-hdr)` up to `(5/6 cc l-hdr)`.
/// Returns `(cons rev-loop-insts-incl-jcc rest-after-jcc)` or nil if another label/branch/call occurs first.
// local
fn xa_be_x64_avx_collect_loop(xs: Val, l_hdr: Val, n: Val, acc: Val) -> Val {
    if (xs.is_none() || (n > 160)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 5) || (op == 6)) && (nth(2, ins) == l_hdr)) {
            cons(cons(ins, acc), tail(xs))
        } else if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 9) ||
            (op == 21) ||
            (op == 59) ||
            (op == 60)) {
            None
        } else {
            xa_be_x64_avx_collect_loop(tail(xs), l_hdr, al_wrap((n + 1)), cons(ins, acc))
        }
    }
}

/// Retarget final write-only VEX destination in reversed `prep-rev` from `res-y` to `dst-y`, or prepend `vpor`.
pub fn xa_be_x64_avx_retarget_y(prep_rev: Val, res_y: Val, dst_y: Val) -> Val {
    if (res_y == dst_y) {
        prep_rev
    } else if (pairp(prep_rev) &&
        (nth(1, head(prep_rev)) == res_y) &&
        al_truthy(&({
            match head(head(prep_rev)) {
                113 | 172 | 174 | 249 | 250 | 251 | 252 | 253 | 254 | 255 | 264 | 265 => {
                    true
                }
                _ => {
                    None
                }
            }
        }))) {
        cons(cons(head(head(prep_rev)), cons(dst_y, tail(tail(head(prep_rev))))), tail(prep_rev))
    } else {
        cons(vec![174, dst_y, res_y, res_y], prep_rev)
    }
}

/// Build guarded 4-lane 256-bit AVX2 u64 load-prep + serial scalar fold loop IR (64 B hybrid or 64 B pure-AVX2 pipeline).
// local
fn xa_be_x64_lf_build(lh: Val, lf: Val, entry_live: Val, exit_live: Val, orig_rev: Val, cmod: Val) -> Val {
    let kind = nth(0, lf);
    let cnt = nth(1, lf);
    let lim = nth(2, lf);
    let idx_r = nth(3, lf);
    let step = nth(4, lf);
    let base = nth(5, lf);
    let disp = nth(6, lf);
    let tdag = nth(7, lf);
    let inv_consts = nth(8, lf);
    let k_out = nth(9, lf);
    let k_tid = nth(10, lf);
    let fold = nth(11, lf);
    let lane_wm = nth(12, lf);
    let lane_rm = nth(13, lf);
    let inv_rm = nth(14, lf);
    let lane0 = nth(16, lf);
    let busy = (48 | (entry_live | (exit_live | (lane_wm | (lane_rm | (inv_rm | (al_wrap((1 << (base & 63))) | (al_wrap((1 << (cnt & 63))) | (if al_eq(kind, sym("jl-r")) { al_wrap((1 << (lim & 63))) } else { 0 })))))))));
    let u_cands = xa_be_x64_avx_free_gprs(busy, vec![9, 10, 11, 2, 8, 6, 7, 0, 1], None);
    let lim_ok = if al_eq(kind, sym("jl-r")) {
        true
    } else {
        if al_truthy(&(xa_be_x64_i32_fits((lim + step)))) {
            xa_be_x64_i32_fits((4 * step))
        } else {
            None
        }
    };
    if (u_cands.is_none() || (!al_truthy(&(lim_ok)))) {
        None
    } else {
        let u_idx = head(u_cands);
        let nt = tdag.len();
        let i0 = xa_be_x64_avx_dag_info_loop(tdag, 0, nt, vec![0; (nt) as usize], vec![0; (1) as usize], vec![None, None, None], HashMap::new());
        let u1 = i64_vec_set(nth(0, i0), k_tid, al_wrap((al_vec_ref(nth(0, i0), k_tid) + 1)));
        let r0 = xa_be_x64_avx_alloc_seq(inv_consts, 2, None);
        let r1 = xa_be_x64_avx_alloc_map(map_keys(nth(5, i0)), nth(1, r0), HashMap::new());
        let n0 = nth(1, r1);
        let oy = (if al_truthy(&(nth(2, i0))) { n0 } else { -1 });
        let n1 = (if al_truthy(&(nth(2, i0))) { al_wrap((n0 + 1)) } else { n0 });
        let zy = (if al_truthy(&(nth(3, i0))) { n1 } else { -1 });
        let n2 = (if al_truthy(&(nth(3, i0))) { al_wrap((n1 + 1)) } else { n1 });
        if (n2 > 13) {
            None
        } else {
            let pins = vec![nth(0, r0), nth(0, r1), oy, zy, None, None, None, None, None, None];
            let idx_ok = (
                ((lane_rm & al_wrap((1 << (cnt & 63)))) == 0) &&
                (
                    (idx_r < 0) ||
                    (
                        ((idx_r == nth(15, lf)) || ((lane_rm & al_wrap((1 << (idx_r & 63)))) == 0)) &&
                        ((!(al_eq(kind, sym("jl-r")))) || (!(idx_r == lim)))
                    )
                )
            );
            let hyb_ok = if al_truthy(&(idx_ok)) {
                if (n2 <= 12) {
                    if pairp(lane0) {
                        if al_truthy(&(xa_be_x64_i32_fits((disp + 64)))) {
                            if (!al_truthy(&(xa_be_x64_lf_has_mul_p(fold)))) {
                                if al_eq(kind, sym("jl-r")) {
                                    pairp(tail(u_cands))
                                } else {
                                    xa_be_x64_i32_fits((lim - al_wrap((2 * step))))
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
                } else {
                    None
                }
            } else {
                None
            };
            let h64 = if al_truthy(&(hyb_ok)) {
                xa_be_x64_lf_build_hyb64(
                    lh,
                    lf,
                    u_idx,
                    (if al_eq(kind, sym("jl-r")) { head(tail(u_cands)) } else { -1 }),
                    pins,
                    n2,
                    tdag,
                    u1,
                    orig_rev,
                    cmod
                )
            } else {
                None
            };
            let sc32_ok = if h64.is_none() {
                if al_truthy(&(idx_ok)) {
                    if pairp(lane0) {
                        if al_truthy(&(xa_be_x64_lf_has_mul_p(fold))) {
                            if (xa_be_x64_lf_prep_mul_cnt(tdag, 0, nt, 0) <= 2) {
                                xa_be_x64_i32_fits((disp + 24))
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
            } else {
                None
            };
            let sc32 = if al_truthy(&(sc32_ok)) {
                xa_be_x64_lf_build_sc32(lh, lf, u_idx, exit_live, orig_rev, cmod)
            } else {
                None
            };
            let p64_ok = if h64.is_none() {
                if sc32.is_none() {
                    if al_truthy(&(idx_ok)) {
                        if (n2 <= 11) {
                            if al_truthy(&(xa_be_x64_i32_fits((disp + 64)))) {
                                if al_truthy(&(xa_be_x64_i32_fits((2 * step)))) {
                                    (if al_eq(kind, sym("jl-r")) { true } else { xa_be_x64_i32_fits((lim + al_wrap((2 * step)))) })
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
                } else {
                    None
                }
            } else {
                None
            };
            let p64 = if al_truthy(&(p64_ok)) {
                xa_be_x64_lf_build_pipe64(lh, lf, u_idx, pins, n2, tdag, u1, orig_rev, cmod)
            } else {
                None
            };
            if (!h64.is_none()) {
                h64
            } else if (!sc32.is_none()) {
                sc32
            } else if (!p64.is_none()) {
                p64
            } else {
                let fys = tail(xa_be_x64_avx_free_list(n2, None));
                let loc0 = i64_vec_set(vec![-1; (nt) as usize], 0, 0);
                let dr = xa_be_x64_avx_emit_v256_loop(1, nt, tdag, None, u1, vec![0; (1) as usize], loc0, pins, None, None, fys, None);
                if (dr.is_none() || (nth(3, dr)).is_none() || (tail(nth(3, dr))).is_none()) {
                    None
                } else {
                    let res_y = al_vec_ref(nth(0, dr), k_tid);
                    let t_y = head(nth(3, dr));
                    let hi_y = head(tail(nth(3, dr)));
                    let al = xa_be_x64_avx_alloc_lbls(3, cmod, None);
                    let ls = head(al);
                    let cm1 = tail(al);
                    let l_vec = nth(0, ls);
                    let l_sc = nth(1, ls);
                    let l_done = nth(2, ls);
                    let p0 = cons(
                        vec![5, "ge", l_sc],
                        cons(
                            (if al_eq(kind, sym("jl-r")) { vec![22, cnt, lim] } else { vec![10, cnt, lim] }),
                            vec![vec![0, lh]]
                        )
                    );
                    let p1 = if al_eq(kind, sym("jl-r")) {
                        cons(vec![5, "o", l_sc], cons(vec![11, u_idx, step], cons(vec![1, u_idx, lim], p0)))
                    } else {
                        p0
                    };
                    let p2 = cons(
                        vec![5, "l", l_sc],
                        cons(
                            vec![10, u_idx, al_wrap((4 * step))],
                            cons(
                                vec![5, "o", l_sc],
                                cons(
                                    vec![24, u_idx, cnt],
                                    cons((if al_eq(kind, sym("jl-r")) { vec![1, u_idx, lim] } else { vec![4, u_idx, lim] }), p1)
                                )
                            )
                        )
                    );
                    let p3 = cons(vec![5, "e", l_sc], cons(vec![28, u_idx, u_idx], cons(vec![16, u_idx, "rt_has_avx2_fma"], p2)));
                    let p4 = xa_be_x64_avx_emit_v256_masks(pins, xa_be_x64_avx_emit_consts(inv_consts, 0, pins[0], pins[1], u_idx, p3));
                    let p5 = if (step == 256) {
                        cons(vec![36, u_idx, 3], cons(vec![1, u_idx, cnt], p4))
                    } else {
                        cons(vec![1, u_idx, cnt], p4)
                    };
                    let b1 = xa_append_fast(
                        nth(4, dr),
                        cons(vec![210, 0, base, u_idx, disp, 0, 3], cons(vec![0, l_vec], cons(vec![191], p5)))
                    );
                    let b5 = xa_be_x64_lf_emit_fold4(res_y, hi_y, t_y, k_out, fold, b1);
                    let b6 = cons(
                        vec![5, "l", l_vec],
                        cons(
                            (if al_eq(kind, sym("jl-r")) { vec![22, cnt, lim] } else { vec![10, cnt, lim] }),
                            cons(vec![11, cnt, step], cons(vec![11, u_idx, 32], b5))
                        )
                    );
                    let e0 = cons(vec![105], b6);
                    let e1 = if ((idx_r >= 0) && (!((exit_live & al_wrap((1 << (idx_r & 63)))) == 0))) {
                        cons(vec![36, idx_r, 3], cons(vec![1, idx_r, cnt], e0))
                    } else {
                        e0
                    };
                    let sc = cons(
                        vec![0, l_sc],
                        xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), vec![vec![0, l_done]])
                    );
                    cons(xa_rev_prepend(cons(vec![7, l_done], e1), sc), cm1)
                }
            }
        }
    }
}

/// Emit scalar fold ops `fops` updating accumulator `v` using lane input `k-tmp`, prepended onto reversed `acc`.
// local
fn xa_be_x64_st_emit_fold(v: Val, k_tmp: Val, fops: Val, acc: Val) -> Val {
    if fops.is_none() {
        acc
    } else {
        let f = head(fops);
        let op = nth(0, f);
        let arg = nth(1, f);
        if (pairp(arg) && al_eq(head(arg), sym("imm")) && (!al_truthy(&(xa_be_x64_i32_fits(tail(arg)))))) {
            xa_be_x64_st_emit_fold(v, k_tmp, tail(fops), cons(xa_be_x64_avx_sc_bin(op, v, k_tmp), cons(vec![4, k_tmp, tail(arg)], acc)))
        } else {
            let ins = (if al_eq(op, sym("not")) { vec![62, v] } else { (if al_eq(op, sym("neg")) { vec![61, v] } else { (if al_eq(op, sym("shl")) { vec![34, v, arg] } else { (if al_eq(op, sym("shr")) { vec![35, v, arg] } else { (if al_eq(op, sym("ror")) { vec![183, v, arg] } else { (if al_eq(arg, sym("k")) { xa_be_x64_avx_sc_bin(op, v, k_tmp) } else { (if al_eq(head(arg), sym("reg")) { xa_be_x64_avx_sc_bin(op, v, tail(arg)) } else { (if al_eq(op, sym("mul")) { vec![77, v, v, tail(arg)] } else { vec![
                {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("add") {
                        11
                    } else if __xar_case_k == sym("sub") {
                        12
                    } else if __xar_case_k == sym("and") {
                        31
                    } else if __xar_case_k == sym("or") {
                        32
                    } else {
                        33
                    }
                },
                v,
                tail(arg)
            ] }) }) }) }) }) }) }) });
            xa_be_x64_st_emit_fold(v, k_tmp, tail(fops), cons(ins, acc))
        }
    }
}

/// Emit Mode 5 preheader guards (trip-count, signed overflow, and `rt_has_avx2_fma`) using only `g-tmp`.
// local
fn xa_be_x64_st_emit_guards(lh: Val, kind: Val, cnt: Val, lim: Val, step: Val, g_tmp: Val, l_sc: Val) -> Val {
    let a0 = vec![vec![0, lh]];
    let a1 = (if al_eq(kind, sym("jl-m")) { cons(
        vec![5, "o", l_sc],
        cons(
            vec![11, g_tmp, step],
            cons(vec![5, "ge", l_sc], cons(vec![22, cnt, g_tmp], cons(vec![2, g_tmp, 5, head(lim)], a0)))
        )
    ) } else { (if al_eq(kind, sym("jl-r")) { cons(
        vec![5, "o", l_sc],
        cons(
            vec![11, g_tmp, step],
            cons(vec![1, g_tmp, lim], cons(vec![5, "ge", l_sc], cons(vec![22, cnt, lim], a0)))
        )
    ) } else { cons(vec![5, "ge", l_sc], cons(vec![10, cnt, lim], a0)) }) });
    let a2 = cons(
        vec![5, "l", l_sc],
        cons(
            vec![10, g_tmp, al_wrap((4 * step))],
            cons(
                vec![5, "o", l_sc],
                cons(
                    vec![24, g_tmp, cnt],
                    cons(
                        (if al_eq(kind, sym("jl-m")) { vec![2, g_tmp, 5, head(lim)] } else { (if al_eq(kind, sym("jl-r")) { vec![1, g_tmp, lim] } else { vec![4, g_tmp, lim] }) }),
                        a1
                    )
                )
            )
        )
    );
    cons(vec![5, "e", l_sc], cons(vec![28, g_tmp, g_tmp], cons(vec![16, g_tmp, "rt_has_avx2_fma"], a2)))
}

/// Build 4 forward lane extract+fold lists for prepped Mode 5H vector `py`.
// local
fn xa_be_x64_st_fold_lanes(py: Val, hi: Val, ty: Val, k: Val, vs: Val, fops: Val) -> Val {
    vec![
        cons(
            vec![258, hi, py, 1],
            cons(vec![260, k, py], reverse(xa_be_x64_st_emit_fold(nth(0, vs), k, fops, None)))
        ),
        cons(
            vec![255, ty, py, 238],
            cons(vec![260, k, ty], reverse(xa_be_x64_st_emit_fold(nth(1, vs), k, fops, None)))
        ),
        cons(vec![260, k, hi], reverse(xa_be_x64_st_emit_fold(nth(2, vs), k, fops, None))),
        cons(
            vec![255, ty, hi, 238],
            cons(vec![260, k, ty], reverse(xa_be_x64_st_emit_fold(nth(3, vs), k, fops, None)))
        )
    ]
}

/// Emit one software-pipelined Mode 5H step: load `[base+u-idx+ndisp]` and interleave next prep with folding `psrc`.
// local
fn xa_be_x64_st_pipe_step(base: Val, u_idx: Val, ndisp: Val, prep_fwd: Val, psrc: Val, pdst: Val, hi: Val, ty: Val, k: Val, vs: Val, fops: Val, acc: Val) -> Val {
    let fs = xa_be_x64_st_fold_lanes(psrc, hi, ty, k, vs, fops);
    let a0 = cons(vec![210, 0, base, u_idx, ndisp, 0, 3], acc);
    if (psrc == pdst) {
        xa_be_x64_avx_interleave(vec![xa_append_fast(nth(0, fs), nth(1, fs)), nth(2, fs), nth(3, fs)], prep_fwd, 3, a0)
    } else {
        xa_be_x64_avx_interleave(fs, prep_fwd, 4, a0)
    }
}

/// Emit epilogue-only 4-lane scalar fold of Mode 5H prepped vector `py` onto reversed `acc`.
// local
fn xa_be_x64_st_fold_only(py: Val, hi: Val, ty: Val, k: Val, vs: Val, fops: Val, acc: Val) -> Val {
    let fs = xa_be_x64_st_fold_lanes(py, hi, ty, k, vs, fops);
    xa_rev_prepend(
        nth(3, fs),
        xa_rev_prepend(nth(2, fs), xa_rev_prepend(nth(1, fs), xa_rev_prepend(nth(0, fs), acc)))
    )
}

/// Emit 1 or 2 unpipelined stripes of Mode 5H onto reversed `acc`.
// local
fn xa_be_x64_st_emit_hyb(base: Val, u_idx: Val, disp: Val, ns: i64, prep_rev: Val, res_y: Val, t_y: Val, hi_y: Val, k_tmp: Val, vs: Val, fops: Val, acc: Val) -> Val {
    let b4 = xa_be_x64_st_fold_only(res_y, hi_y, t_y, k_tmp, vs, fops, xa_append_fast(prep_rev, cons(vec![210, 0, base, u_idx, disp, 0, 3], acc)));
    if (ns <= 1) {
        b4
    } else {
        xa_be_x64_st_emit_hyb(base, u_idx, (disp + 32), al_wrap((ns - 1)), prep_rev, res_y, t_y, hi_y, k_tmp, vs, fops, b4)
    }
}

/// Emit 1 or 2 stripes of Mode 5P (pure 256-bit AVX2 4-lane stripe) onto reversed `acc`.
// local
fn xa_be_x64_st_emit_pure(base: Val, u_idx: Val, disp: Val, ns: i64, dag_rev: Val, res_y: Val, ymm_v: Val, acc: Val) -> Val {
    let b0 = xa_append_fast(dag_rev, cons(vec![210, 0, base, u_idx, disp, 0, 3], acc));
    let b1 = (if (res_y == ymm_v) { b0 } else { cons(vec![174, ymm_v, res_y, res_y], b0) });
    if (ns <= 1) {
        b1
    } else {
        xa_be_x64_st_emit_pure(base, u_idx, (disp + 32), al_wrap((ns - 1)), dag_rev, res_y, ymm_v, b1)
    }
}

/// Build software-pipelined Mode 5H loop IR (`ns=2` 64 B/iter ping-pong or `ns=1` 32 B/iter), or nil on YMM exhaustion.
// local
fn xa_be_x64_st_build_pipe(lh: Val, st: Val, exit_live: Val, orig_rev: Val, cmod: Val, g_tmp: Val, u_idx: Val, k_tmp: Val, lim2: Val, pins: Val, n2: Val, tdag: Val, invs: Val, rtid: Val, u1: Val, fops: Val) -> Val {
    let kind = nth(0, st);
    let cnt = nth(1, st);
    let lim = nth(2, st);
    let idx_r = nth(3, st);
    let copy_r = nth(4, st);
    let step = nth(5, st);
    let tgd = nth(6, st);
    let ns = nth(7, st);
    let base = nth(8, st);
    let disp = nth(9, st);
    let vs = nth(10, st);
    let lim_r = (if al_eq(kind, sym("jl-m")) { tail(lim) } else { lim2 });
    let pa = n2;
    let pb = (if (ns == 2) { al_wrap((n2 + 1)) } else { n2 });
    let hi = (if (ns == 2) { al_wrap((n2 + 2)) } else { al_wrap((n2 + 1)) });
    let ty = al_wrap((hi + 1));
    let fys = tail(xa_be_x64_avx_free_list(al_wrap((ty + 1)), None));
    let loc0 = i64_vec_set(vec![-1; (tdag.len()) as usize], 0, 0);
    let dr = xa_be_x64_avx_emit_v256_loop(1, tdag.len(), tdag, None, u1, vec![0; (1) as usize], loc0, pins, None, None, fys, None);
    if dr.is_none() {
        None
    } else {
        let res_y = al_vec_ref(nth(0, dr), rtid);
        let pa_rev = xa_be_x64_avx_retarget_y(nth(4, dr), res_y, pa);
        let pb_rev = (if (ns == 2) { xa_be_x64_avx_retarget_y(nth(4, dr), res_y, pb) } else { pa_rev });
        let pa_fwd = reverse(pa_rev);
        let pb_fwd = reverse(pb_rev);
        let al = xa_be_x64_avx_alloc_lbls(3, cmod, None);
        let ls = head(al);
        let cm1 = tail(al);
        let l_vec = nth(0, ls);
        let l_sc = nth(1, ls);
        let l_done = nth(2, ls);
        let p0 = xa_be_x64_st_emit_guards(lh, kind, cnt, lim, step, g_tmp, l_sc);
        let p1 = xa_be_x64_avx_emit_v256_masks(pins, xa_be_x64_avx_emit_consts(invs, 0, pins[0], pins[1], u_idx, p0));
        let p3 = (if al_eq(kind, sym("jl-m")) { cons(vec![12, lim_r, step], cons(vec![2, lim_r, 5, head(lim)], p1)) } else { (if al_eq(kind, sym("jl-r")) { cons(vec![12, lim2, step], cons(vec![1, lim2, lim], p1)) } else { p1 }) });
        let p4 = if al_truthy(&(tgd)) {
            cons(vec![36, u_idx, 3], cons(vec![1, u_idx, cnt], p3))
        } else {
            cons(vec![1, u_idx, cnt], p3)
        };
        let p5 = xa_append_fast(pa_rev, cons(vec![210, 0, base, u_idx, disp, 0, 3], p4));
        let b0 = cons(vec![0, l_vec], cons(vec![191], p5));
        let b1 = if (ns == 2) {
            xa_be_x64_st_pipe_step(base, u_idx, (disp + 64), pa_fwd, pb, pa, hi, ty, k_tmp, vs, fops, xa_be_x64_st_pipe_step(base, u_idx, (disp + 32), pb_fwd, pa, pb, hi, ty, k_tmp, vs, fops, b0))
        } else {
            xa_be_x64_st_pipe_step(base, u_idx, (disp + 32), pa_fwd, pa, pa, hi, ty, k_tmp, vs, fops, b0)
        };
        let b2 = cons(
            vec![5, "l", l_vec],
            cons(
                (if al_eq(kind, sym("jl-i")) { vec![10, cnt, (lim - step)] } else { vec![22, cnt, lim_r] }),
                cons(vec![11, cnt, step], cons(vec![11, u_idx, al_wrap((32 * ns))], b1))
            )
        );
        let ep0 = if (ns == 2) {
            xa_be_x64_st_fold_only(pb, hi, ty, k_tmp, vs, fops, xa_be_x64_st_pipe_step(base, u_idx, (disp + 32), pb_fwd, pa, pb, hi, ty, k_tmp, vs, fops, b2))
        } else {
            xa_be_x64_st_fold_only(pa, hi, ty, k_tmp, vs, fops, b2)
        };
        let e1 = cons(vec![105], cons(vec![11, cnt, step], ep0));
        let e1b = if (al_eq(kind, sym("jl-m")) && (!((exit_live & al_wrap((1 << (lim_r & 63)))) == 0))) {
            cons(vec![2, lim_r, 5, head(lim)], e1)
        } else {
            e1
        };
        let e2 = if ((copy_r >= 0) && (!((exit_live & al_wrap((1 << (copy_r & 63)))) == 0))) {
            cons(vec![1, copy_r, cnt], e1b)
        } else {
            e1b
        };
        let e3 = if ((idx_r >= 0) && (!((exit_live & al_wrap((1 << (idx_r & 63)))) == 0))) {
            cons(vec![36, idx_r, 3], cons(vec![1, idx_r, cnt], e2))
        } else {
            e2
        };
        let sc = cons(
            vec![0, l_sc],
            xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), vec![vec![0, l_done]])
        );
        cons(xa_rev_prepend(cons(vec![7, l_done], e3), sc), cm1)
    }
}

/// Build guarded Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or software-pipelined Hybrid 5H) loop IR.
// local
fn xa_be_x64_st_build(lh: Val, st: Val, entry_live: Val, exit_live: Val, orig_rev: Val, cmod: Val) -> Val {
    let kind = nth(0, st);
    let cnt = nth(1, st);
    let lim = nth(2, st);
    let idx_r = nth(3, st);
    let copy_r = nth(4, st);
    let step = nth(5, st);
    let tgd = nth(6, st);
    let ns = nth(7, st);
    let base = nth(8, st);
    let disp = nth(9, st);
    let vs = nth(10, st);
    let mode = nth(11, st);
    let inv_rm = nth(12, st);
    let pure_p = al_eq(head(mode), sym("pure"));
    let v_m = xa_be_x64_avx_reg_list_mask(vs, 0);
    let lim_r = (if al_eq(kind, sym("jl-r")) { lim } else { (if al_eq(kind, sym("jl-m")) { tail(lim) } else { -1 }) });
    let ci_m = ((if (copy_r >= 0) { al_wrap((1 << (copy_r & 63))) } else { 0 }) | (if (idx_r >= 0) { al_wrap((1 << (idx_r & 63))) } else { 0 }));
    let core_m = (48 | (al_wrap((1 << (base & 63))) | (al_wrap((1 << (cnt & 63))) | (v_m | (inv_rm | (if al_eq(kind, sym("jl-r")) { al_wrap((1 << (lim & 63))) } else { 0 }))))));
    let g_cs = xa_be_x64_avx_free_gprs((core_m | (entry_live | (exit_live | ci_m))), vec![11, 10, 9, 2, 8, 6, 7, 0, 1], None);
    let v_cs = xa_be_x64_avx_free_gprs((core_m | ((exit_live & (65535 ^ ci_m)) | (if (lim_r >= 0) { al_wrap((1 << (lim_r & 63))) } else { 0 }))), vec![0, 2, 9, 10, 11, 8, 6, 7, 1], None);
    let lim_ok = if al_truthy(&(xa_be_x64_i32_fits((4 * step)))) {
        (if (!(al_eq(kind, sym("jl-i")))) { true } else { xa_be_x64_i32_fits((lim + step)) })
    } else {
        None
    };
    if (g_cs.is_none() ||
        v_cs.is_none() ||
        ((!al_truthy(&(pure_p))) && tail(v_cs).is_none()) ||
        (!al_truthy(&(lim_ok)))) {
        None
    } else {
        let g_tmp = head(g_cs);
        let u_idx = head(v_cs);
        let k_tmp = (if al_truthy(&(pure_p)) { -1 } else { head(tail(v_cs)) });
        let tdag = nth(1, mode);
        let invs = nth(2, mode);
        let rtid = nth(3, mode);
        let nt = tdag.len();
        let i0 = xa_be_x64_avx_dag_info_loop(tdag, 0, nt, vec![0; (nt) as usize], vec![0; (1) as usize], vec![None, None, None], HashMap::new());
        let u1 = i64_vec_set(nth(0, i0), rtid, al_wrap((al_vec_ref(nth(0, i0), rtid) + 1)));
        let r0 = xa_be_x64_avx_alloc_seq(invs, 2, None);
        let r1 = xa_be_x64_avx_alloc_map(map_keys(nth(5, i0)), nth(1, r0), HashMap::new());
        let n0 = nth(1, r1);
        let oy = (if al_truthy(&(nth(2, i0))) { n0 } else { -1 });
        let n1 = (if al_truthy(&(nth(2, i0))) { al_wrap((n0 + 1)) } else { n0 });
        let zy = (if al_truthy(&(nth(3, i0))) { n1 } else { -1 });
        let n2 = (if al_truthy(&(nth(3, i0))) { al_wrap((n1 + 1)) } else { n1 });
        if (n2 > (if al_truthy(&(pure_p)) { 12 } else { 13 })) {
            None
        } else {
            let pins = vec![nth(0, r0), nth(0, r1), oy, zy, None, None, None, None, None, None];
            let pipe_ok = if (!al_truthy(&(pure_p))) {
                if (al_wrap((n2 + (if (ns == 2) { 4 } else { 3 }))) <= 14) {
                    if al_truthy(&(xa_be_x64_i32_fits((disp + al_wrap((32 * ns)))))) {
                        (if al_eq(kind, sym("jl-m")) { true } else { (if al_eq(kind, sym("jl-i")) { xa_be_x64_i32_fits((lim - step)) } else { pairp(tail(tail(v_cs))) }) })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let pp0 = if al_truthy(&(pipe_ok)) {
                xa_be_x64_st_build_pipe(lh, st, exit_live, orig_rev, cmod, g_tmp, u_idx, k_tmp, (if al_eq(kind, sym("jl-r")) { nth(2, v_cs) } else { -1 }), pins, n2, tdag, invs, rtid, u1, nth(4, mode))
            } else {
                None
            };
            let pp = if ((!al_truthy(&(pure_p))) && (!pp0.is_none())) {
                xa_be_x64_st_try_avx512(
                    lh,
                    st,
                    exit_live,
                    pp0,
                    g_tmp,
                    u_idx,
                    tdag,
                    invs,
                    rtid,
                    u1,
                    nth(2, i0),
                    nth(3, i0),
                    nth(4, mode)
                )
            } else {
                pp0
            };
            if (!pp.is_none()) {
                pp
            } else {
                let ymm_v = (if al_truthy(&(pure_p)) { n2 } else { -1 });
                let fys = tail(xa_be_x64_avx_free_list((if al_truthy(&(pure_p)) { al_wrap((n2 + 1)) } else { n2 }), None));
                let loc0 = {
                    let l = i64_vec_set(vec![-1; (nt) as usize], 0, 0);
                    if al_truthy(&(pure_p)) {
                        i64_vec_set(l, 1, ymm_v)
                    } else {
                        l
                    }
                };
                let dr = xa_be_x64_avx_emit_v256_loop((if al_truthy(&(pure_p)) { 2 } else { 1 }), nt, tdag, None, u1, vec![0; (1) as usize], loc0, pins, None, None, fys, None);
                if (dr.is_none() ||
                    ((!al_truthy(&(pure_p))) && ((nth(3, dr)).is_none() || (tail(nth(3, dr))).is_none()))) {
                    None
                } else {
                    let res_y = al_vec_ref(nth(0, dr), rtid);
                    let al = xa_be_x64_avx_alloc_lbls(3, cmod, None);
                    let ls = head(al);
                    let cm1 = tail(al);
                    let l_vec = nth(0, ls);
                    let l_sc = nth(1, ls);
                    let l_done = nth(2, ls);
                    let p0 = xa_be_x64_st_emit_guards(lh, kind, cnt, lim, step, g_tmp, l_sc);
                    let p1 = xa_be_x64_avx_emit_v256_masks(pins, xa_be_x64_avx_emit_consts(invs, 0, pins[0], pins[1], u_idx, p0));
                    let p2 = if (!al_truthy(&(pure_p))) {
                        p1
                    } else {
                        cons(
                            vec![257, ymm_v, ymm_v, 0, 1],
                            cons(
                                vec![252, 0, 0, 1],
                                cons(
                                    vec![259, 1, nth(3, vs)],
                                    cons(
                                        vec![259, 0, nth(2, vs)],
                                        cons(
                                            vec![252, ymm_v, ymm_v, 0],
                                            cons(vec![259, 0, nth(1, vs)], cons(vec![259, ymm_v, nth(0, vs)], p1))
                                        )
                                    )
                                )
                            )
                        )
                    };
                    let p3 = (if al_eq(kind, sym("jl-m")) { cons(vec![2, lim_r, 5, head(lim)], p2) } else { p2 });
                    let p4 = if al_truthy(&(tgd)) {
                        cons(vec![36, u_idx, 3], cons(vec![1, u_idx, cnt], p3))
                    } else {
                        cons(vec![1, u_idx, cnt], p3)
                    };
                    let b0 = cons(vec![0, l_vec], cons(vec![191], p4));
                    let b1 = if al_truthy(&(pure_p)) {
                        xa_be_x64_st_emit_pure(base, u_idx, disp, ns, nth(4, dr), res_y, ymm_v, b0)
                    } else {
                        xa_be_x64_st_emit_hyb(base, u_idx, disp, ns, nth(4, dr), res_y, head(nth(3, dr)), head(tail(nth(3, dr))), k_tmp, vs, nth(4, mode), b0)
                    };
                    let b2 = cons(
                        vec![5, "l", l_vec],
                        cons(
                            (if al_eq(kind, sym("jl-i")) { vec![10, cnt, lim] } else { vec![22, cnt, lim_r] }),
                            cons(vec![11, cnt, step], cons(vec![11, u_idx, al_wrap((32 * ns))], b1))
                        )
                    );
                    let e0 = if (!al_truthy(&(pure_p))) {
                        b2
                    } else {
                        cons(
                            vec![260, nth(3, vs), 1],
                            cons(
                                vec![255, 1, 0, 238],
                                cons(
                                    vec![260, nth(2, vs), 0],
                                    cons(
                                        vec![260, nth(1, vs), 1],
                                        cons(vec![255, 1, ymm_v, 238], cons(vec![260, nth(0, vs), ymm_v], cons(vec![258, 0, ymm_v, 1], b2)))
                                    )
                                )
                            )
                        )
                    };
                    let e1 = cons(vec![105], e0);
                    let e2 = if ((copy_r >= 0) && (!((exit_live & al_wrap((1 << (copy_r & 63)))) == 0))) {
                        cons(vec![1, copy_r, cnt], e1)
                    } else {
                        e1
                    };
                    let e3 = if ((idx_r >= 0) && (!((exit_live & al_wrap((1 << (idx_r & 63)))) == 0))) {
                        cons(vec![36, idx_r, 3], cons(vec![1, idx_r, cnt], e2))
                    } else {
                        e2
                    };
                    let sc = cons(
                        vec![0, l_sc],
                        xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), vec![vec![0, l_done]])
                    );
                    cons(xa_rev_prepend(cons(vec![7, l_done], e3), sc), cm1)
                }
            }
        }
    }
}

/// Walk IR `xs`, rewriting eligible single-block counted loops (up to `budget` loops per function).
// local
fn xa_be_x64_avx_rewrite_ir(xs: Val, ir_all: Val, prev_lbl_p: Val, blks: Val, nb: Val, lbl_to_bid: Val, live_in_m: Val, ret_mask: Val, raw_hi: i64, cmod: Val, budget: i64, chg: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![reverse(acc), cmod, chg]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 0) &&
            (budget > 0) &&
            (!al_truthy(&(prev_lbl_p))) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
            (!(pairp(r1) && (head(head(r1)) == 0)))) {
            let lh = nth(1, ins);
            let col = xa_be_x64_avx_collect_loop(r1, lh, 0, None);
            let bid = (if col.is_none() { None } else { lbl_to_bid.get(lh) });
            if (col.is_none() || bid.is_none()) {
                xa_be_x64_avx_rewrite_ir(r1, ir_all, true, blks, nb, lbl_to_bid, live_in_m, ret_mask, raw_hi, cmod, budget, chg, cons(ins, acc))
            } else {
                let orig_rev = head(col);
                let after_jcc = tail(col);
                let blk = al_vec_ref(blks, bid);
                let nxt_b = al_wrap((bid + 1));
                let ft_raw = (if (al_truthy(&(blk[3])) && (nxt_b < nb)) { xa_be_x64_lv_get(live_in_m, nxt_b) } else { None });
                let ft_live = (if ft_raw.is_none() { 0 } else { ft_raw });
                let ent_raw = xa_be_x64_lv_get(live_in_m, bid);
                let entry_live = (if ent_raw.is_none() { 131071 } else { ent_raw });
                let exit_live = xa_be_x64_avx_exit_live(blk[2], al_wrap((xa_list_len(blk[2]) - xa_list_len(orig_rev))), ft_live, head(orig_rev), lbl_to_bid, live_in_m, ret_mask);
                let latch = (if (exit_live < 0) { None } else { xa_be_x64_avx_match_latch(tail(orig_rev), head(orig_rev)) });
                let plan = (if latch.is_none() { None } else { xa_be_x64_avx_analyze(latch, exit_live) });
                let built = (if (!plan.is_none()) { xa_be_x64_avx_build_loop(lh, latch, plan, orig_rev, entry_live, exit_live, cmod) } else { (if (exit_live < 0) { None } else { {
                    let rc = xa_be_x64_lf_count_refs(ir_all, lh, 0);
                    let lf = xa_be_x64_lf_analyze(orig_rev, acc, entry_live, exit_live, rc);
                    if (!lf.is_none()) {
                        xa_be_x64_lf_build(lh, lf, entry_live, exit_live, orig_rev, cmod)
                    } else {
                        let st = xa_be_x64_st_analyze_x(orig_rev, after_jcc, acc, entry_live, exit_live, rc, ir_all, lh, raw_hi);
                        if st.is_none() {
                            None
                        } else {
                            xa_be_x64_st_build(lh, st, entry_live, exit_live, orig_rev, cmod)
                        }
                    }
                } }) });
                if built.is_none() {
                    xa_be_x64_avx_rewrite_ir(r1, ir_all, true, blks, nb, lbl_to_bid, live_in_m, ret_mask, raw_hi, cmod, budget, chg, cons(ins, acc))
                } else {
                    xa_be_x64_avx_rewrite_ir(after_jcc, ir_all, None, blks, nb, lbl_to_bid, live_in_m, ret_mask, raw_hi, tail(built), al_wrap((budget - 1)), true, xa_rev_prepend(head(built), acc))
                }
            }
        } else {
            xa_be_x64_avx_rewrite_ir(r1, ir_all, (op == 0), blks, nb, lbl_to_bid, live_in_m, ret_mask, raw_hi, cmod, budget, chg, cons(ins, acc))
        }
    }
}

/// General-purpose x86-64 Hybrid Scalar + 256-bit AVX2 counted-loop auto-vectorizer over `(cons ir cmod)`.
/// Vectorizes pure 64-bit integer affine-IV, load-prep+fold, and 4-lane stripe loops behind `rt_has_avx2_fma`.
pub fn xa_be_x64_avx2_vec_wrap(pair: Val, air_fn: Val, fr: Val) -> Val {
    let ir = head(pair);
    let cmod = tail(pair);
    if (!(al_truthy(&(xa_be_x64_avx_fn_ok_p(ir, air_fn, fr, cmod))))) {
        pair
    } else {
        let ref_m = xa_be_x64_collect_ref_lbls(ir, HashMap::new());
        let mv_ret_p = (xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_fn), 0) >= 2);
        let sp = xa_be_x64_lv_split(ir, ref_m, None, 0, None, None, None, mv_ret_p, None, HashMap::new());
        let blks_raw = nth(0, sp);
        let lbl_to_bid = nth(1, sp);
        let ret_mask = (if al_truthy(&(nth(2, sp))) { 61759 } else { 61497 });
        if blks_raw.is_none() {
            pair
        } else {
            let blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, None, ret_mask, None);
            let nb = blks.len();
            let live_in_m = xa_be_x64_lv_solve(blks, nb);
            let rhi0 = if (fr.is_none() ||
                    al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
                    (!xa_be_x64_fr_prof_fid(fr).is_none()) ||
                    (xa_be_x64_fr_alloca_base(fr) < 0)) {
                0
            } else {
                al_wrap((0 - al_wrap((xa_be_x64_fr_top_used(fr) + al_wrap((8 * xa_list_len(xa_be_x64_fr_saved_raw_offs(fr))))))))
            };
            let rhi = if ((rhi0 < 0) &&
                    al_truthy(&({
                        let ok = xa_be_x64_lr_fn_ok(ir, rhi0, -1000000000, true);
                        (if (!ok.is_none()) { tail(ok) } else { None })
                    }))) {
                rhi0
            } else {
                0
            };
            if live_in_m.is_none() {
                pair
            } else {
                let rw = xa_be_x64_avx_rewrite_ir(ir, ir, None, blks, nb, lbl_to_bid, live_in_m, ret_mask, rhi, cmod, 4, None, None);
                if al_truthy(&(nth(2, rw))) {
                    cons(nth(0, rw), nth(1, rw))
                } else {
                    pair
                }
            }
        }
    }
}

