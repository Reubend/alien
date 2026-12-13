// [Alien pure view (rust) | 60 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Emit prologue + entry parameter setup
/// Push `cnt` tagged-nil (7) qwords in a counted prologue to zero-initialize GC spill/staging slots.
pub fn xa_be_x64_push_nil_slots(cnt: Val, st: Val) -> Val {
    if (cnt <= 0) {
        st
    } else {
        xa_be_x64_push_nil_slots(al_wrap((cnt - 1)), xa_be_x64_emit(vec![20, 7], st))
    }
}

/// Push callee-saved root GPRs directly into the counted GC frame area so GC scans and updates them.
pub fn xa_be_x64_push_roots(regs: Val, st: Val) -> Val {
    if regs.is_none() {
        st
    } else {
        xa_be_x64_push_roots(tail(regs), xa_be_x64_emit(vec![18, xa_be_x64_gpr_id(head(regs))], st))
    }
}

/// Save callee-saved GPRs to their raw rbp-relative slots in uncounted (non-GC) frames.
pub fn xa_be_x64_save_raw_roots(pairs: Val, st: Val) -> Val {
    if pairs.is_none() {
        st
    } else {
        let p = head(pairs);
        let rid = xa_be_x64_gpr_id(head(p));
        let off = tail(p);
        xa_be_x64_save_raw_roots(tail(pairs), xa_be_x64_emit(vec![3, 5, off, rid], st))
    }
}

/// Reload callee-saved root GPRs from the counted GC slots [rbp - 16 - 8*idx] during epilogue or catch entry.
pub fn xa_be_x64_restore_roots_counted(regs: Val, idx: Val, st: Val) -> Val {
    if regs.is_none() {
        st
    } else {
        let rid = xa_be_x64_gpr_id(head(regs));
        let off = xa_be_x64_gc_slot_off(idx);
        xa_be_x64_restore_roots_counted(tail(regs), al_wrap((idx + 1)), xa_be_x64_emit(vec![2, rid, 5, off], st))
    }
}

/// Reload callee-saved GPRs from their raw rbp-relative save slots in uncounted epilogues.
pub fn xa_be_x64_restore_roots_raw(pairs: Val, st: Val) -> Val {
    if pairs.is_none() {
        st
    } else {
        let p = head(pairs);
        let rid = xa_be_x64_gpr_id(head(p));
        let off = tail(p);
        xa_be_x64_restore_roots_raw(tail(pairs), xa_be_x64_emit(vec![2, rid, 5, off], st))
    }
}

/// When (prof-fid N) is set, increment call counter xpc_N_c and record entry RDTSC into the frame.
pub fn xa_be_x64_emit_prof_entry(fr: Val, st: Val) -> Val {
    let fid = xa_be_x64_fr_prof_fid(fr);
    if fid.is_none() {
        st
    } else {
        let clbl = concat("xpc_", fid.to_string(), "_c");
        let poff = xa_be_x64_fr_prof_off(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![16, 11, clbl], __th_1);
        let __th_3 = xa_be_x64_emit(vec![11, 11, 1], __th_2);
        let __th_4 = xa_be_x64_emit(vec![17, clbl, 11], __th_3);
        let __th_5 = xa_be_x64_emit(vec![18, 2], __th_4);
        let __th_6 = xa_be_x64_emit(vec![18, 0], __th_5);
        let __th_7 = xa_be_x64_emit(vec![68], __th_6);
        let __th_8 = xa_be_x64_emit(vec![34, 2, 32], __th_7);
        let __th_9 = xa_be_x64_emit(vec![25, 0, 2], __th_8);
        let __th_10 = xa_be_x64_emit(vec![3, 5, poff, 0], __th_9);
        let __th_11 = xa_be_x64_emit(vec![19, 0], __th_10);
        xa_be_x64_emit(vec![19, 2], __th_11)
    }
}

/// When (prof-fid N) is set, add elapsed RDTSC cycles since entry into accumulator xpc_N_t.
pub fn xa_be_x64_emit_prof_exit(fr: Val, st: Val) -> Val {
    let fid = xa_be_x64_fr_prof_fid(fr);
    if fid.is_none() {
        st
    } else {
        let tlbl = concat("xpc_", fid.to_string(), "_t");
        let poff = xa_be_x64_fr_prof_off(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![18, 2], __th_1);
        let __th_3 = xa_be_x64_emit(vec![18, 0], __th_2);
        let __th_4 = xa_be_x64_emit(vec![68], __th_3);
        let __th_5 = xa_be_x64_emit(vec![34, 2, 32], __th_4);
        let __th_6 = xa_be_x64_emit(vec![25, 0, 2], __th_5);
        let __th_7 = xa_be_x64_emit(vec![2, 11, 5, poff], __th_6);
        let __th_8 = xa_be_x64_emit(vec![24, 0, 11], __th_7);
        let __th_9 = xa_be_x64_emit(vec![16, 11, tlbl], __th_8);
        let __th_10 = xa_be_x64_emit(vec![23, 11, 0], __th_9);
        let __th_11 = xa_be_x64_emit(vec![17, tlbl, 11], __th_10);
        let __th_12 = xa_be_x64_emit(vec![19, 0], __th_11);
        xa_be_x64_emit(vec![19, 2], __th_12)
    }
}

/// Flatten string/symbol/list entry alias specifications into a list of assembly label names.
pub fn xa_be_x64_collect_entry_names(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let x = head(xs);
        if stringp(x) {
            xa_be_x64_collect_entry_names(tail(xs), cons(x, acc))
        } else if symbolp(x) {
            xa_be_x64_collect_entry_names(tail(xs), cons(symbol_to_string(x), acc))
        } else if pairp(x) {
            if al_truthy(&(xa_air_proper_list_p(x))) {
                xa_be_x64_collect_entry_names(xa_append_fast(x, tail(xs)), acc)
            } else {
                xa_be_x64_collect_entry_names(tail(xs), acc)
            }
        } else {
            xa_be_x64_collect_entry_names(tail(xs), acc)
        }
    }
}

/// Extract additional public entry labels declared via (entry ...) function attributes.
pub fn xa_be_x64_fn_entry_aliases(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else {
        let it = head(attrs);
        if (pairp(it) && (head(it).to_string() == "entry") && pairp(tail(it))) {
            xa_be_x64_fn_entry_aliases(tail(attrs), xa_be_x64_collect_entry_names(tail(it), acc))
        } else {
            xa_be_x64_fn_entry_aliases(tail(attrs), acc)
        }
    }
}

/// Emit label definitions for all extra function entry aliases at the function's start address.
pub fn xa_be_x64_emit_entry_aliases(aliases: Val, st: Val) -> Val {
    if aliases.is_none() {
        st
    } else {
        xa_be_x64_emit_entry_aliases(tail(aliases), xa_be_x64_emit(vec![0, head(aliases)], st))
    }
}

/// Emit the sandbox fuel tick: decrement the gs:[328] budget through r11 and `jl rt_sandbox_fuel_err` once it goes
/// negative (direct jump: only valid where rsp == 8 mod 16, i.e. a function entry or a frameless body).
pub fn xa_be_x64_emit_sb_fuel(st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit(vec![70, 11, 328], __th_1);
    let __th_3 = xa_be_x64_emit(vec![12, 11, 1], __th_2);
    let __th_4 = xa_be_x64_emit(vec![71, 328, 11], __th_3);
    xa_be_x64_emit(vec![5, "l", "rt_sandbox_fuel_err"], __th_4)
}

/// Loop-header sandbox fuel tick: frameless functions keep rsp == 8 (mod 16) so the direct `jl` matches the callee
/// ABI; framed bodies sit at rsp == 0 (mod 16), so branch to a cold stub that CALLs rt_sandbox_fuel_err instead.
pub fn xa_be_x64_emit_sb_fuel_loop(frameless_p: Val, st: Val) -> Val {
    if al_truthy(&(frameless_p)) {
        xa_be_x64_emit_sb_fuel(st)
    } else {
        let lr = xa_be_x64_new_lbl(".Lsbf_", st);
        let lsbf = head(lr);
        let __th_1 = tail(lr);
        let __th_2 = xa_be_x64_emit(vec![70, 11, 328], __th_1);
        let __th_3 = xa_be_x64_emit(vec![12, 11, 1], __th_2);
        let __th_4 = xa_be_x64_emit(vec![71, 328, 11], __th_3);
        let __th_5 = xa_be_x64_emit(vec![5, "l", lsbf], __th_4);
        let __th_6 = xa_be_x64_emit_cold(vec![0, lsbf], __th_5);
        let __th_7 = xa_be_x64_emit_cold(vec![9, "rt_sandbox_fuel_err"], __th_6);
        xa_be_x64_emit_cold(vec![75], __th_7)
    }
}

/// Emit the `gs:[504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
/// with unsigned-wrap trapping so a large `sub rsp` cannot jump into or past a guard page.
pub fn xa_be_x64_emit_stack_guard(frame_bytes: Val, st: Val) -> Val {
    if (frame_bytes <= 4096) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![70, 11, 504], __th_1);
        let __th_3 = xa_be_x64_emit(vec![22, 4, 11], __th_2);
        xa_be_x64_emit(vec![5, "be", "rt_sb_stack_err"], __th_3)
    } else if al_truthy(&(xa_be_x64_i32_fits(frame_bytes))) {
        let lr = xa_be_x64_new_lbl(".Lsg_", st);
        let lok = head(lr);
        let __th_1 = tail(lr);
        let __th_2 = xa_be_x64_emit(vec![70, 11, 504], __th_1);
        let __th_3 = xa_be_x64_emit(vec![28, 11, 11], __th_2);
        let __th_4 = xa_be_x64_emit(vec![5, "e", lok], __th_3);
        let __th_5 = xa_be_x64_emit(vec![11, 11, frame_bytes], __th_4);
        let __th_6 = xa_be_x64_emit(vec![5, "b", "rt_sb_stack_err"], __th_5);
        let __th_7 = xa_be_x64_emit(vec![22, 4, 11], __th_6);
        let __th_8 = xa_be_x64_emit(vec![5, "be", "rt_sb_stack_err"], __th_7);
        xa_be_x64_emit(vec![0, lok], __th_8)
    } else {
        let lr = xa_be_x64_new_lbl(".Lsg_", st);
        let lok = head(lr);
        let __th_1 = tail(lr);
        let __th_2 = xa_be_x64_emit(vec![70, 11, 504], __th_1);
        let __th_3 = xa_be_x64_emit(vec![28, 11, 11], __th_2);
        let __th_4 = xa_be_x64_emit(vec![5, "e", lok], __th_3);
        let __th_5 = xa_be_x64_emit(vec![7, "rt_sb_stack_err"], __th_4);
        xa_be_x64_emit(vec![0, lok], __th_5)
    }
}

/// Emit the function entry label(s), gs:[504] stack overflow guard (unless noguard), the sandbox frame-size cap and
/// fuel tick (sandbox JIT units), counted/uncounted/frameless frame setup, callee-root saves, and optional profiler hook.
/// A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
pub fn xa_be_x64_emit_prologue_opts(fn_lbl: Val, aliases: Val, noguard_p: Val, fr: Val, st: Val) -> Val {
    let counted_p = xa_be_x64_fr_counted_p(fr);
    let frameless_p = xa_be_x64_fr_frameless_p(fr);
    let n_tot = xa_be_x64_fr_n_tot(fr);
    let saved_roots = xa_be_x64_fr_saved_roots(fr);
    let k_roots = xa_list_len(saved_roots);
    let raw_sub = xa_be_x64_fr_raw_sub(fr);
    let tot_bytes = xa_be_x64_fr_tot_bytes(fr);
    let sb_p = (if (!al_truthy(&(noguard_p))) { xa_cmod_sandbox_p(nth(2, st)) } else { None });
    let _sb_fchk = if (al_truthy(&(sb_p)) && (tot_bytes > 32768)) {
        panic!("{}", "Sandbox frame size limit exceeded")
    } else {
        true
    };
    let _gc_fchk = (if al_truthy(&(counted_p)) { xa_frame_slots_check(n_tot) } else { 0 });
    let st0 = xa_be_x64_emit_entry_aliases(aliases, xa_be_x64_emit(vec![0, fn_lbl], st));
    let st1a = if al_truthy(&(noguard_p)) {
        st0
    } else {
        xa_be_x64_emit_stack_guard((if al_truthy(&(frameless_p)) { 0 } else { al_wrap((tot_bytes + 16)) }), st0)
    };
    let st1 = (if al_truthy(&(sb_p)) { xa_be_x64_emit_sb_fuel(st1a) } else { st1a });
    if al_truthy(&(frameless_p)) {
        st1
    } else if al_truthy(&(counted_p)) {
        let st2 = {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![18, 5], __th_1);
            let __th_3 = xa_be_x64_emit(vec![1, 5, 4], __th_2);
            xa_be_x64_emit(vec![20, n_tot], __th_3)
        };
        let st3 = xa_be_x64_push_roots(saved_roots, st2);
        let st4 = xa_be_x64_push_nil_slots(al_wrap((n_tot - k_roots)), st3);
        let st5 = (if (raw_sub > 0) { xa_be_x64_emit(vec![12, 4, raw_sub], st4) } else { st4 });
        xa_be_x64_emit_prof_entry(fr, st5)
    } else {
        let sraw = xa_be_x64_fr_saved_raw_offs(fr);
        let st2 = {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![18, 5], __th_1);
            let __th_3 = xa_be_x64_emit(vec![1, 5, 4], __th_2);
            xa_be_x64_emit(vec![20, xa_be_x64_nhr_hdr_tag(sraw)], __th_3)
        };
        let __th_1 = (if (raw_sub > 0) { xa_be_x64_emit(vec![12, 4, raw_sub], st2) } else { st2 });
        let __th_2 = xa_be_x64_save_raw_roots(sraw, __th_1);
        xa_be_x64_emit_prof_entry(fr, __th_2)
    }
}

/// Emit the standard guarded prologue with no extra entry aliases.
pub fn xa_be_x64_emit_prologue(fn_lbl: Val, fr: Val, st: Val) -> Val {
    xa_be_x64_emit_prologue_opts(fn_lbl, None, None, fr, st)
}

/// Restore callee-saved roots and tear down the rbp/rsp stack frame (no-op for frameless leaves).
pub fn xa_be_x64_emit_epilogue(fr: Val, st: Val) -> Val {
    if al_truthy(&(xa_be_x64_fr_frameless_p(fr))) {
        st
    } else if al_truthy(&(xa_be_x64_fr_counted_p(fr))) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_restore_roots_counted(xa_be_x64_fr_saved_roots(fr), 0, __th_1);
        let __th_3 = xa_be_x64_emit(vec![1, 4, 5], __th_2);
        xa_be_x64_emit(vec![19, 5], __th_3)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_restore_roots_raw(xa_be_x64_fr_saved_raw_offs(fr), __th_1);
        let __th_3 = xa_be_x64_emit(vec![1, 4, 5], __th_2);
        xa_be_x64_emit(vec![19, 5], __th_3)
    }
}

/// Build a fast lookup set of vreg ids whose RA live interval has a valid start position.
pub fn xa_be_x64_live_vids_map(ivs: Val, m: Val) -> Val {
    if ivs.is_none() {
        m
    } else {
        let iv = head(ivs);
        let s = xa_air_ra_iv_start(iv);
        xa_be_x64_live_vids_map(tail(ivs), (if (s >= 0) { map_put(m, xa_air_ra_iv_vid(iv), true) } else { m }))
    }
}

/// Largest vreg id a dense live-set bit table covers: 4000 slots (32000 bytes) stay below the 32 KiB young-generation
/// object limit and bound the whole-vector copy each `i64-vec-set` makes in the Stage-0 VM.
pub fn xa_be_x64_live_vids_cap() -> i64 {
    4000
}

/// Sets slot `vid` of an `nv`-slot dense live-set bit table for every interval with a valid start position, or nil
/// for an interval whose vreg id falls outside the table (RA leaves ids equal to their vreg index except on its
/// restart path), which sends the caller back to the hash set.
// local
// !unique: v: !i64-vec
fn xa_be_x64_live_vids_fill(ivs: Val, v: Vec<i64>, nv: i64) -> Val {
    if ivs.is_none() {
        v
    } else {
        let iv = head(ivs);
        let s = xa_air_ra_iv_start(iv);
        let vid = xa_air_ra_iv_vid(iv);
        if (s < 0) {
            xa_be_x64_live_vids_fill(tail(ivs), v, nv)
        } else if (numberp(vid) && (vid >= 0) && (vid < nv)) {
            xa_be_x64_live_vids_fill(tail(ivs), i64_vec_set(v, vid, 1), nv)
        } else {
            None
        }
    }
}

/// Live-vreg set of an RA interval list over `nv` vregs as a dense bit table, falling back to the hash set past the
/// dense cap or for an out-of-range id. Read it only through xa-be-x64-live-vid-p: a function's hundreds of live
/// vreg ids cost one vector slot each here instead of a hashed map insertion.
pub fn xa_be_x64_live_vids(ivs: Val, nv: i64) -> Val {
    if ((nv <= 0) || (nv > xa_be_x64_live_vids_cap())) {
        xa_be_x64_live_vids_map(ivs, HashMap::new())
    } else {
        let v = xa_be_x64_live_vids_fill(ivs, vec![0; (nv) as usize], nv);
        if v.is_none() {
            xa_be_x64_live_vids_map(ivs, HashMap::new())
        } else {
            v
        }
    }
}

/// True when vreg id `vid` has a live RA interval in either live-set representation (a nil id is never live).
pub fn xa_be_x64_live_vid_p(live_m: Val, vid: Val) -> Val {
    if i64_vecp(live_m) {
        (numberp(vid) && ((vid >= 0) && ((vid < live_m.len()) && (al_vec_ref(live_m, vid) == 1))))
    } else {
        live_m.contains_key(vid)
    }
}

/// Bounds-check an overflow argument slot against the 1024-qword gs:[512..] thread-context buffer.
pub fn xa_be_x64_extra_arg_slot_ok_p(eidx: Val, rk: Val) -> Val {
    let nq = (if al_eq(rk, sym("simd")) { 2 } else { 1 });
    (al_wrap((eidx + nq)) <= 1024)
}

/// Split incoming parameters into SysV register parcopy pairs (6 GPR, 8 XMM), gs:[512..]
/// overflow loads (skipping dead parameters), and `has-extra-p` so stale gs:[200] is always cleared.
pub fn xa_be_x64_entry_param_split(params: Val, gidx: Val, fidx: Val, eidx: Val, loc_map: Val, vmap: Val, live_m: Val, target: Val, reg_pairs: Val, extras: Val) -> Val {
    if params.is_none() {
        if (eidx > 1024) {
            panic!("{}", concat("x64 entry extra-args overflow: max 1024 qwords, got ", eidx.to_string()));
        } else {
            vec![reverse(reg_pairs), reverse(extras), (eidx > 0)]
        }
    } else {
        let p = head(params);
        let pname = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(pty));
        let fp_or_simd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
        let simd_p = al_eq(rk, sym("simd"));
        let vid0 = xa_air_ra_vmap_get(vmap, pname);
        let vid = (if vid0.is_none() { -1 } else { vid0 });
        let live_p = (if (vid >= 0) { xa_be_x64_live_vid_p(live_m, vid) } else { None });
        let loc_raw = (if (!al_truthy(&(live_p))) { None } else { loc_map.get(vid) });
        let loc = if ((!loc_raw.is_none()) && al_truthy(&(simd_p)) && al_truthy(&(xa_air_ra_raw_slot_p(loc_raw)))) {
            vec![sym("simd-slot"), nth(1, loc_raw)]
        } else {
            loc_raw
        };
        let targs = xa_air_ra_tgt_args(target);
        let tfp = xa_air_ra_tgt_fp(target);
        if al_truthy(&(fp_or_simd)) {
            if al_truthy(&(xa_air_int_fp_arg_reg_p(None, fidx))) {
                xa_be_x64_entry_param_split(tail(params), gidx, al_wrap((fidx + 1)), eidx, loc_map, vmap, live_m, target, (if loc.is_none() { reg_pairs } else { cons(cons(loc, nth(fidx, tfp)), reg_pairs) }), extras)
            } else {
                let next_eidx = al_wrap((eidx + (if al_truthy(&(simd_p)) { 2 } else { 1 })));
                if (!(al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(eidx, rk))))) {
                    panic!("{}", concat("x64 entry extra-args overflow at slot ", eidx.to_string()));
                } else {
                    xa_be_x64_entry_param_split(tail(params), gidx, al_wrap((fidx + 1)), next_eidx, loc_map, vmap, live_m, target, reg_pairs, (if loc.is_none() { extras } else { cons(vec![eidx, rk, loc], extras) }))
                }
            }
        } else if (gidx < 6) {
            xa_be_x64_entry_param_split(tail(params), al_wrap((gidx + 1)), fidx, eidx, loc_map, vmap, live_m, target, (if loc.is_none() { reg_pairs } else { cons(cons(loc, nth(gidx, targs)), reg_pairs) }), extras)
        } else {
            if (!(al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(eidx, sym("gpr")))))) {
                panic!("{}", concat("x64 entry extra-args overflow at slot ", eidx.to_string()));
            } else {
                xa_be_x64_entry_param_split(tail(params), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), loc_map, vmap, live_m, target, reg_pairs, (if loc.is_none() { extras } else { cons(vec![eidx, rk, loc], extras) }))
            }
        }
    }
}

/// Load overflow parameters (>6 GPR / >8 XMM) from gs:[512..] and clear gs:[200] extra-argc whenever
/// any overflow slot exists, even if all overflow parameters are dead.
pub fn xa_be_x64_load_extra_params(has_extra_p: Val, extras: Val, fr: Val, st: Val) -> Val {
    if (!al_truthy(&(has_extra_p))) {
        st
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_extra_params_loop(extras, fr, __th_1);
        xa_be_x64_emit(vec![150, 200, 0], __th_2)
    }
}

/// Emit per-slot loads from the thread-context extra-args buffer into allocated GPR/XMM/stack locations.
pub fn xa_be_x64_load_extra_params_loop(extras: Val, fr: Val, st: Val) -> Val {
    if extras.is_none() {
        st
    } else {
        let it = head(extras);
        let eidx = nth(0, it);
        let rk = nth(1, it);
        let _chk = if al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(eidx, rk))) {
            None
        } else {
            panic!("{}", concat("x64 callee extra-args overflow at slot ", eidx.to_string()))
        };
        let xloc = xa_be_x64_resolve_loc_typed(nth(2, it), al_eq(rk, sym("simd")), fr);
        let off = al_wrap((512 + al_wrap((8 * eidx))));
        let st1 = (if al_eq(rk, sym("simd")) { if al_eq(head(xloc), sym("xmm")) {
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![70, 11, 0], __th_1);
                xa_be_x64_emit(vec![97, tail(xloc), 11, off], __th_2)
            }
        } else {
            {
                let tx = xa_be_x64_pick_xmm_temp(fr, None);
                let tmp0 = xa_be_x64_fr_tmp0(fr);
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![98, 5, tmp0, tx], __th_1);
                let __th_3 = xa_be_x64_emit(vec![70, 11, 0], __th_2);
                let __th_4 = xa_be_x64_emit(vec![97, tx, 11, off], __th_3);
                let __th_5 = xa_be_x64_store_xmm(xloc, tx, fr, __th_4);
                xa_be_x64_emit(vec![97, tx, 5, tmp0], __th_5)
            }
        } } else { (if al_eq(rk, sym("fp")) { if al_eq(head(xloc), sym("xmm")) {
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![70, 11, off], __th_1);
                xa_be_x64_emit(vec![79, tail(xloc), 11], __th_2)
            }
        } else {
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![70, 11, off], __th_1);
                xa_be_x64_store_gpr(xloc, 11, __th_2)
            }
        } } else { (if al_eq(head(xloc), sym("gpr")) { xa_be_x64_emit(vec![70, tail(xloc), off], st) } else { {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![70, 11, off], __th_1);
            xa_be_x64_store_gpr(xloc, 11, __th_2)
        } }) }) });
        xa_be_x64_load_extra_params_loop(tail(extras), fr, st1)
    }
}

/// Build entry parallel-copy pairs capturing closure-self from r10 for live l.clo.self vregs.
pub fn xa_be_x64_clo_self_pairs(vids: Val, loc_map: Val, live_m: Val, acc: Val) -> Val {
    if vids.is_none() {
        reverse(acc)
    } else {
        let vid = head(vids);
        let live_p = xa_be_x64_live_vid_p(live_m, vid);
        let loc = (if al_truthy(&(live_p)) { loc_map.get(vid) } else { None });
        xa_be_x64_clo_self_pairs(tail(vids), loc_map, live_m, (if loc.is_none() { acc } else { cons(cons(loc, "r10"), acc) }))
    }
}

/// Resolve and emit cycle-free entry parameter and r10 closure-self copies plus overflow arg loads.
pub fn xa_be_x64_emit_entry_params(air_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, target: Val, clo_self_vids: Val, st: Val) -> Val {
    if al_truthy(&(xa_air_int_fn_v2_p(air_fn))) {
        xa_be_x64_emit_entry_params_v2(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st)
    } else {
        let params = xa_air_fn_params(air_fn);
        let live_m = xa_be_x64_fr_live_m(fr);
        let sp = xa_be_x64_entry_param_split(params, 0, 0, 0, loc_map, vmap, live_m, target, None, None);
        let clo_pairs = xa_be_x64_clo_self_pairs(clo_self_vids, loc_map, live_m, None);
        let reg_pairs = xa_append_fast(nth(0, sp), clo_pairs);
        let extras = nth(1, sp);
        let has_extra_p = nth(2, sp);
        let movs = (if reg_pairs.is_none() { None } else { xa_be_x64_resolve_parcopy_fr(reg_pairs, fr) });
        if (pairp(movs) && al_eq(head(movs), sym("err"))) {
            panic!("{}", concat("Entry parcopy error: ", nth(1, movs)));
        } else {
            let st1 = xa_be_x64_emit_parcopy_movs(movs, fr, st);
            xa_be_x64_load_extra_params(has_extra_p, extras, fr, st1)
        }
    }
}

/// Dispatch entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`.
pub fn xa_be_x64_emit_entry_params_dm(air_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, target: Val, clo_self_vids: Val, data_map: Val, st: Val) -> Val {
    let plan = xa_be_leaf_c_abi_plan(data_map);
    if (!plan.is_none()) {
        xa_be_x64_emit_entry_params_leaf_c_abi(
            air_fn,
            ra_res,
            loc_map,
            vmap,
            fr,
            target,
            clo_self_vids,
            plan,
            st
        )
    } else {
        xa_be_x64_emit_entry_params(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st)
    }
}

/// Map immediate multipliers 3, 5, and 9 to LEA SIB scale shifts (1, 2, 3) for single-cycle multiply.
pub fn xa_be_x64_mul_lea_sc(imm: Val) -> Val {
    if (imm == 3) {
        1
    } else if (imm == 5) {
        2
    } else if (imm == 9) {
        3
    } else {
        0
    }
}

/// Count trailing zero bits of a positive integer to compute log2 for power-of-two shift lowering, or -1 if non-power-of-two.
pub fn xa_be_x64_pow2_shift_loop(n: Val, sh: Val) -> Val {
    if (n == 1) {
        sh
    } else if ((n & 1) == 1) {
        -1
    } else {
        xa_be_x64_pow2_shift_loop((n >> 1), al_wrap((sh + 1)))
    }
}

/// Return log2(imm) when `imm >= 2` is an exact power of two for shift strength reduction, or -1 otherwise.
pub fn xa_be_x64_pow2_shift(imm: Val) -> Val {
    if ((imm >= 2) && ((imm & al_wrap((imm - 1))) == 0)) {
        xa_be_x64_pow2_shift_loop(imm, 0)
    } else {
        -1
    }
}

/// Return true if an AIR type string is a 64-bit GPR-wide value (`i64`, `val`, or `ptr`).
pub fn xa_be_x64_w64_p(dty: Val) -> Val {
    ((dty == "i64") || ((dty == "val") || (dty == "ptr")))
}

/// Helper for 2-operand ALU on GPRs (handles any combination of reg/mem/imm)
pub fn xa_be_x64_emit_alu_gpr(rr_op: Val, ri_op: Val, dst_xloc: Val, op_a0: Val, op_b0: Val, dty: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let comm_p = ((rr_op == 23) || ((rr_op == 37) || ((rr_op == 26) || ((rr_op == 25) || (rr_op == 27)))));
    let swap_ab = if al_truthy(&(comm_p)) {
        (
            al_eq(xa_air_v_op_tag(op_a0), sym("imm-i")) &&
            (!(al_eq(xa_air_v_op_tag(op_b0), sym("imm-i"))))
        )
    } else {
        None
    };
    let op_a = (if al_truthy(&(swap_ab)) { op_b0 } else { op_a0 });
    let op_b = (if al_truthy(&(swap_ab)) { op_a0 } else { op_b0 });
    let a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"));
    let b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"));
    let a_xloc = if al_truthy(&(a_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
    } else {
        None
    };
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
    } else {
        None
    };
    let dg = xa_be_x64_op_gpr_id(dst_xloc);
    let ag = (if al_truthy(&(a_var_p)) { xa_be_x64_op_gpr_id(a_xloc) } else { -1 });
    let bg = (if al_truthy(&(b_var_p)) { xa_be_x64_op_gpr_id(b_xloc) } else { -1 });
    let b_imm_ok = if (!ri_op.is_none()) {
        if al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) {
            xa_be_x64_i32_fits(xa_air_v_op_arg1(op_b))
        } else {
            None
        }
    } else {
        None
    };
    if ((rr_op == 26) &&
        al_truthy(&(xa_be_x64_w64_p(dty))) &&
        al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) &&
        (xa_air_v_op_arg1(op_b) == 4294967295)) {
        let r_d = (if (dg >= 0) { dg } else { 11 });
        if (ag >= 0) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![56, r_d, ag], __th_1);
            xa_be_x64_store_gpr(dst_xloc, r_d, __th_2)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![56, r_d, r_d], __th_2);
            xa_be_x64_store_gpr(dst_xloc, r_d, __th_3)
        }
    } else if ((rr_op == 24) &&
        al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) &&
        (xa_air_v_op_arg1(op_a) == 0) &&
        al_truthy(&(b_var_p))) {
        let r_d = (if (dg >= 0) { dg } else { 11 });
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_b, r_d, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![61, r_d], __th_2);
        let __th_4 = xa_be_x64_wrap_reg_width(r_d, dty, true, __th_3);
        xa_be_x64_store_gpr(dst_xloc, r_d, __th_4)
    } else if al_truthy(&(b_imm_ok)) {
        let r_d = (if (dg >= 0) { dg } else { 11 });
        let imm = xa_air_v_op_arg1(op_b);
        let w64_p = xa_be_x64_w64_p(dty);
        let mul_sc = (if ((ri_op == 77) && (ag >= 0) && (!((ag & 7) == 4))) { xa_be_x64_mul_lea_sc(imm) } else { 0 });
        let mul_sh = (if (ri_op == 77) { xa_be_x64_pow2_shift(imm) } else { -1 });
        let st1 = (if (al_truthy(&(w64_p)) &&
            (imm == 0) &&
            ((ri_op == 11) || (ri_op == 12) || (ri_op == 32) || (ri_op == 33))) { xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, st) } else { (if (al_truthy(&(w64_p)) && (((ri_op == 31) && (imm == -1)) || ((ri_op == 77) && (imm == 1)))) { xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, st) } else { (if ((imm == 0) && ((ri_op == 77) || (ri_op == 31))) { xa_be_x64_emit(vec![4, r_d, 0], st) } else { (if ((ri_op == 77) && (imm == 2) && (ag >= 0) && (!(r_d == ag)) && (!((ag & 7) == 4))) { xa_be_x64_emit(vec![148, r_d, ag, ag, 0, 0], st) } else { (if ((ri_op == 77) && (mul_sh > 0) && (mul_sh < 64)) { {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![34, r_d, mul_sh], __th_2)
        } } else { (if (mul_sc > 0) { xa_be_x64_emit(vec![148, r_d, ag, ag, mul_sc, 0], st) } else { (if ((ri_op == 11) && (ag >= 0) && (!(r_d == ag))) { xa_be_x64_emit(vec![14, r_d, ag, imm], st) } else { (if ((ri_op == 12) && (ag >= 0) && (!(r_d == ag)) && al_truthy(&(xa_be_x64_i32_fits((0 - imm))))) { xa_be_x64_emit(vec![14, r_d, ag, (0 - imm)], st) } else { {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(
                (if (ri_op == 77) { vec![77, r_d, r_d, imm] } else { vec![ri_op, r_d, imm] }),
                __th_2
            )
        } }) }) }) }) }) }) }) });
        let __th_1 = st1;
        let __th_2 = xa_be_x64_wrap_reg_width(r_d, dty, true, __th_1);
        xa_be_x64_store_gpr(dst_xloc, r_d, __th_2)
    } else if (dg >= 0) {
        let add_swap = ((bg & 7) == 4);
        let add_base = (if al_truthy(&(add_swap)) { bg } else { ag });
        let add_idx = (if al_truthy(&(add_swap)) { ag } else { bg });
        let can_lea3 = ((rr_op == 23) && ((ag >= 0) && ((bg >= 0) && ((!(dg == ag)) && (!((add_idx & 7) == 4))))));
        if al_truthy(&(can_lea3)) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![148, dg, add_base, add_idx, 0, 0], __th_1);
            xa_be_x64_wrap_reg_width(dg, dty, true, __th_2)
        } else if (al_truthy(&(comm_p)) && (bg == dg) && (!(ag == dg))) {
            let st1 = if (ag >= 0) {
                st
            } else {
                xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, st)
            };
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![rr_op, dg, (if (ag >= 0) { ag } else { 11 })], __th_1);
            xa_be_x64_wrap_reg_width(dg, dty, true, __th_2)
        } else if (al_truthy(&(comm_p)) && (ag >= 0) && (bg < 0) && (!(ag == dg))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_b, dg, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![rr_op, dg, ag], __th_2);
            xa_be_x64_wrap_reg_width(dg, dty, true, __th_3)
        } else if ((bg == dg) && (!(a_xloc == b_xloc))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![1, 11, bg], __th_1);
            let __th_3 = xa_be_x64_load_op_gpr(op_a, dg, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_x64_emit(vec![rr_op, dg, 11], __th_3);
            xa_be_x64_wrap_reg_width(dg, dty, true, __th_4)
        } else {
            let st1 = xa_be_x64_load_op_gpr(op_a, dg, loc_map, vmap, fr, None, data_map, st);
            if (bg >= 0) {
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit(vec![rr_op, dg, bg], __th_1);
                xa_be_x64_wrap_reg_width(dg, dty, true, __th_2)
            } else {
                let __th_1 = st1;
                let __th_2 = xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1);
                let __th_3 = xa_be_x64_emit(vec![rr_op, dg, 11], __th_2);
                xa_be_x64_wrap_reg_width(dg, dty, true, __th_3)
            }
        }
    } else if (bg >= 0) {
        let add_swap = ((bg & 7) == 4);
        let add_base = (if al_truthy(&(add_swap)) { bg } else { ag });
        let add_idx = (if al_truthy(&(add_swap)) { ag } else { bg });
        let can_lea3 = ((rr_op == 23) && ((ag >= 0) && (!((add_idx & 7) == 4))));
        let st1 = if al_truthy(&(can_lea3)) {
            xa_be_x64_emit(vec![148, 11, add_base, add_idx, 0, 0], st)
        } else {
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_x64_emit(vec![rr_op, 11, bg], __th_2)
            }
        };
        let __th_1 = st1;
        let __th_2 = xa_be_x64_wrap_reg_width(11, dty, true, __th_1);
        xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
    } else {
        let t0 = xa_be_x64_pick_gpr_temp((if (ag >= 0) { vec![ag] } else { None }));
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, t0], __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(op_a, t0, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_3);
        let __th_5 = xa_be_x64_emit(vec![rr_op, t0, 11], __th_4);
        let __th_6 = xa_be_x64_wrap_reg_width(t0, dty, true, __th_5);
        let __th_7 = xa_be_x64_store_gpr(dst_xloc, t0, __th_6);
        xa_be_x64_emit(vec![2, t0, 5, tmp0], __th_7)
    }
}

/// Emit ovf/carry arithmetic: sets res_dst and RFLAGS; optionally materializes flag_dst
pub fn xa_be_x64_emit_alu_ovf_core(rr_op: Val, cc: Val, d_res: Val, d_flag: Val, mat_flag_p: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(d_res);
    let fg = (if al_truthy(&(mat_flag_p)) { xa_be_x64_op_gpr_id(d_flag) } else { 0 });
    let a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"));
    let b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"));
    let a_xloc = if al_truthy(&(a_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
    } else {
        None
    };
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
    } else {
        None
    };
    let ag = (if al_truthy(&(a_var_p)) { xa_be_x64_op_gpr_id(a_xloc) } else { -1 });
    let bg = (if al_truthy(&(b_var_p)) { xa_be_x64_op_gpr_id(b_xloc) } else { -1 });
    let need_t0 = (if (dg < 0) { true } else { (if al_truthy(&(mat_flag_p)) { (fg < 0) } else { None }) });
    let forb = {
        let f1 = (if (dg >= 0) { vec![dg] } else { None });
        let f2 = (if (al_truthy(&(mat_flag_p)) && (fg >= 0)) { cons(fg, f1) } else { f1 });
        let f3 = (if (ag >= 0) { cons(ag, f2) } else { f2 });
        if (bg >= 0) {
            cons(bg, f3)
        } else {
            f3
        }
    };
    let t0 = (if al_truthy(&(need_t0)) { xa_be_x64_pick_gpr_temp(forb) } else { -1 });
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let r_res = (if (dg >= 0) { dg } else { t0 });
    let r_flg = (if (al_truthy(&(mat_flag_p)) && (fg >= 0)) { fg } else { t0 });
    let st0 = (if al_truthy(&(need_t0)) { xa_be_x64_emit(vec![3, 5, tmp0, t0], st) } else { st });
    let b_imm = if ((rr_op == 37) &&
            al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) &&
            al_truthy(&(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_b))))) {
        xa_air_v_op_arg1(op_b)
    } else {
        None
    };
    let st1 = (if (!b_imm.is_none()) { if (ag >= 0) {
        xa_be_x64_emit(vec![77, r_res, ag, b_imm], st0)
    } else {
        {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_load_op_gpr(op_a, r_res, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![77, r_res, r_res, b_imm], __th_2)
        }
    } } else { (if ((bg == r_res) && (!(a_xloc == b_xloc))) { {
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit(vec![1, 11, bg], __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(op_a, r_res, loc_map, vmap, fr, None, data_map, __th_2);
        xa_be_x64_emit(vec![rr_op, r_res, 11], __th_3)
    } } else { {
        let s1 = xa_be_x64_load_op_gpr(op_a, r_res, loc_map, vmap, fr, None, data_map, st0);
        if (bg >= 0) {
            xa_be_x64_emit(vec![rr_op, r_res, bg], s1)
        } else {
            let __th_1 = s1;
            let __th_2 = xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![rr_op, r_res, 11], __th_2)
        }
    } }) });
    let st2 = (if (dg < 0) { xa_be_x64_store_gpr(d_res, r_res, st1) } else { st1 });
    let st4 = if (!al_truthy(&(mat_flag_p))) {
        st2
    } else {
        {
            let st3 = {
                let __th_1 = st2;
                let __th_2 = xa_be_x64_emit(vec![140, cc, r_flg], __th_1);
                xa_be_x64_emit(vec![141, r_flg], __th_2)
            };
            if (fg < 0) {
                xa_be_x64_store_gpr(d_flag, r_flg, st3)
            } else {
                st3
            }
        }
    };
    if al_truthy(&(need_t0)) {
        xa_be_x64_emit(vec![2, t0, 5, tmp0], st4)
    } else {
        st4
    }
}

/// Emit overflow- or carry-checked arithmetic that materializes both result and b1 flag.
pub fn xa_be_x64_emit_alu_ovf(rr_op: Val, cc: Val, d_res: Val, d_flag: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    xa_be_x64_emit_alu_ovf_core(rr_op, cc, d_res, d_flag, true, op_a, op_b, loc_map, vmap, fr, data_map, st)
}

/// Map zero-comparison condition codes to flag predicates valid after `test r, r` (identical ZF/SF/OF=0/CF=0 to `cmp r, 0`).
pub fn xa_be_x64_test0_cc(cc: Val) -> Val {
    if ((cc == "e") || (cc == "ne") || (cc == "le") || (cc == "g")) {
        cc
    } else if (cc == "l") {
        "s"
    } else if (cc == "ge") {
        "ns"
    } else if (cc == "a") {
        "ne"
    } else if (cc == "be") {
        "e"
    } else {
        None
    }
}

/// Reverse an x86-64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown.
pub fn xa_be_x64_swap_cc(cc: Val) -> Val {
    if (cc == "e") {
        "e"
    } else if (cc == "ne") {
        "ne"
    } else if (cc == "l") {
        "g"
    } else if (cc == "g") {
        "l"
    } else if (cc == "le") {
        "ge"
    } else if (cc == "ge") {
        "le"
    } else if (cc == "b") {
        "a"
    } else if (cc == "a") {
        "b"
    } else if (cc == "be") {
        "ae"
    } else if (cc == "ae") {
        "be"
    } else {
        None
    }
}

/// Emit integer comparison into RFLAGS without clobbering any vreg; returns (cons eff-cc st1)
pub fn xa_be_x64_emit_cmp_flags_cc(cc0: Val, forbid: Val, op_a0: Val, op_b0: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let swap_cc = if ((!cc0.is_none()) &&
            al_eq(xa_air_v_op_tag(op_a0), sym("imm-i")) &&
            al_truthy(&(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_a0)))) &&
            al_eq(xa_air_v_op_tag(op_b0), sym("var"))) {
        xa_be_x64_swap_cc(cc0)
    } else {
        None
    };
    let cc = (if swap_cc.is_none() { cc0 } else { swap_cc });
    let op_a = (if swap_cc.is_none() { op_a0 } else { op_b0 });
    let op_b = (if swap_cc.is_none() { op_b0 } else { op_a0 });
    let a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"));
    let b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"));
    let a_xloc = if al_truthy(&(a_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
    } else {
        None
    };
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
    } else {
        None
    };
    let ag = (if al_truthy(&(a_var_p)) { xa_be_x64_op_gpr_id(a_xloc) } else { -1 });
    let bg = (if al_truthy(&(b_var_p)) { xa_be_x64_op_gpr_id(b_xloc) } else { -1 });
    let b_imm_ok = if al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) {
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_b))
    } else {
        None
    };
    let t0cc = if (al_truthy(&(b_imm_ok)) && (xa_air_v_op_arg1(op_b) == 0)) {
        xa_be_x64_test0_cc(cc)
    } else {
        None
    };
    if ((ag >= 0) && (!t0cc.is_none())) {
        cons(t0cc, xa_be_x64_emit(vec![28, ag, ag], st))
    } else if ((ag >= 0) && al_truthy(&(b_imm_ok))) {
        cons(cc, xa_be_x64_emit(vec![10, ag, xa_air_v_op_arg1(op_b)], st))
    } else if ((ag >= 0) && (bg >= 0)) {
        cons(cc, xa_be_x64_emit(vec![22, ag, bg], st))
    } else if (ag >= 0) {
        cons(
            cc,
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_x64_emit(vec![22, ag, 11], __th_2)
            }
        )
    } else if (!t0cc.is_none()) {
        cons(
            t0cc,
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_x64_emit(vec![28, 11, 11], __th_2)
            }
        )
    } else if al_truthy(&(b_imm_ok)) {
        cons(
            cc,
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_x64_emit(vec![10, 11, xa_air_v_op_arg1(op_b)], __th_2)
            }
        )
    } else if (bg >= 0) {
        cons(
            cc,
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_x64_emit(vec![22, 11, bg], __th_2)
            }
        )
    } else {
        let t0 = xa_be_x64_pick_gpr_temp(forbid);
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        cons(
            cc,
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, t0], __th_1);
                let __th_3 = xa_be_x64_load_op_gpr(op_a, t0, loc_map, vmap, fr, None, data_map, __th_2);
                let __th_4 = xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_3);
                let __th_5 = xa_be_x64_emit(vec![22, t0, 11], __th_4);
                xa_be_x64_emit(vec![2, t0, 5, tmp0], __th_5)
            }
        )
    }
}

/// Emit an integer comparison into RFLAGS discarding any `test r, r` condition-code remapping.
pub fn xa_be_x64_emit_cmp_flags(forbid: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    tail(xa_be_x64_emit_cmp_flags_cc(None, forbid, op_a, op_b, loc_map, vmap, fr, data_map, st))
}

/// Emit integer comparison -> 0/1 in d-xloc
pub fn xa_be_x64_emit_cmp_b1(cc: Val, d_xloc: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(d_xloc);
    let cres = xa_be_x64_emit_cmp_flags_cc(cc, (if (dg >= 0) { vec![dg] } else { None }), op_a, op_b, loc_map, vmap, fr, data_map, st);
    let eff_cc = head(cres);
    let st1 = tail(cres);
    if (dg >= 0) {
        let __th_1 = st1;
        let __th_2 = xa_be_x64_emit(vec![140, eff_cc, dg], __th_1);
        xa_be_x64_emit(vec![141, dg], __th_2)
    } else {
        let __th_1 = st1;
        let __th_2 = xa_be_x64_emit(vec![140, eff_cc, 11], __th_1);
        let __th_3 = xa_be_x64_emit(vec![141, 11], __th_2);
        xa_be_x64_store_gpr(d_xloc, 11, __th_3)
    }
}

/// Emit shifts (l.shl=34/57, l.shr=35/58, l.sar=36/67)
pub fn xa_be_x64_emit_shift(ri_op: Val, rcl_op: Val, skind: Val, dty: Val, dst_xloc: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(dst_xloc);
    let is_shr = (skind == "shr");
    let is_sar = (skind == "sar");
    if al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) {
        let cnt = al_mod(xa_air_v_op_arg1(op_b), 64);
        let r_d = (if (dg >= 0) { dg } else { 11 });
        let w64_p = xa_be_x64_w64_p(dty);
        let ag = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
        } else {
            -1
        };
        if (al_truthy(&(w64_p)) && (cnt == 0)) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_store_gpr(dst_xloc, r_d, __th_2)
        } else if (al_truthy(&(w64_p)) &&
            (ri_op == 34) &&
            (cnt == 1) &&
            (ag >= 0) &&
            (!(r_d == ag)) &&
            (!((ag & 7) == 4))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![148, r_d, ag, ag, 0, 0], __th_1);
            xa_be_x64_store_gpr(dst_xloc, r_d, __th_2)
        } else {
            let s0 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, st);
            let s1 = (if al_truthy(&(is_shr)) { xa_be_x64_wrap_reg_width(r_d, dty, None, s0) } else { (if al_truthy(&(is_sar)) { xa_be_x64_wrap_reg_width(r_d, dty, true, s0) } else { s0 }) });
            let __th_1 = s1;
            let __th_2 = xa_be_x64_emit(vec![ri_op, r_d, cnt], __th_1);
            let __th_3 = xa_be_x64_wrap_reg_width(r_d, dty, true, __th_2);
            xa_be_x64_store_gpr(dst_xloc, r_d, __th_3)
        }
    } else {
        let a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"));
        let a_xloc = if al_truthy(&(a_var_p)) {
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
        } else {
            None
        };
        let b_xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr);
        let ag = (if al_truthy(&(a_var_p)) { xa_be_x64_op_gpr_id(a_xloc) } else { -1 });
        let bg = xa_be_x64_op_gpr_id(b_xloc);
        if ((dg >= 0) && (!(dg == 1))) {
            let st1 = (if ((ag == 1) && (bg == dg)) { {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![1, 11, dg], __th_1);
                let __th_3 = xa_be_x64_emit(vec![1, dg, 1], __th_2);
                xa_be_x64_emit(vec![1, 1, 11], __th_3)
            } } else { (if (ag == 1) { {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_op_gpr(op_a, dg, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_x64_load_gpr(b_xloc, 1, __th_2)
            } } else { {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_gpr(b_xloc, 1, __th_1);
                xa_be_x64_load_op_gpr(op_a, dg, loc_map, vmap, fr, None, data_map, __th_2)
            } }) });
            let st1b = (if al_truthy(&(is_shr)) { xa_be_x64_wrap_reg_width(dg, dty, None, st1) } else { (if al_truthy(&(is_sar)) { xa_be_x64_wrap_reg_width(dg, dty, true, st1) } else { st1 }) });
            let __th_1 = st1b;
            let __th_2 = xa_be_x64_emit(vec![rcl_op, dg], __th_1);
            xa_be_x64_wrap_reg_width(dg, dty, true, __th_2)
        } else {
            let st1 = if (ag == 1) {
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_1);
                    xa_be_x64_load_gpr(b_xloc, 1, __th_2)
                }
            } else {
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_x64_load_gpr(b_xloc, 1, __th_1);
                    xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, __th_2)
                }
            };
            let st1b = (if al_truthy(&(is_shr)) { xa_be_x64_wrap_reg_width(11, dty, None, st1) } else { (if al_truthy(&(is_sar)) { xa_be_x64_wrap_reg_width(11, dty, true, st1) } else { st1 }) });
            let st2 = {
                let __th_1 = st1b;
                let __th_2 = xa_be_x64_emit(vec![rcl_op, 11], __th_1);
                xa_be_x64_wrap_reg_width(11, dty, true, __th_2)
            };
            xa_be_x64_store_gpr(dst_xloc, 11, st2)
        }
    }
}

/// Emit signed/unsigned div/rem (opstr: l.sdiv/l.udiv/l.srem/l.urem)
/// Narrow and sign- or zero-extend a GPR to match sub-64-bit AIR integer widths (i8, i16, i32).
pub fn xa_be_x64_wrap_reg_width(reg: Val, wty: Val, signed_p: Val, st: Val) -> Val {
    if (wty == "i8") {
        if al_truthy(&(signed_p)) {
            xa_be_x64_emit(vec![145, 8, reg, reg], st)
        } else {
            xa_be_x64_emit(vec![31, reg, 255], st)
        }
    } else if (wty == "i16") {
        if al_truthy(&(signed_p)) {
            xa_be_x64_emit(vec![145, 16, reg, reg], st)
        } else {
            xa_be_x64_emit(vec![31, reg, 65535], st)
        }
    } else if (wty == "i32") {
        if al_truthy(&(signed_p)) {
            xa_be_x64_emit(vec![145, 32, reg, reg], st)
        } else {
            xa_be_x64_emit(vec![56, reg, reg], st)
        }
    } else {
        st
    }
}

/// Lower signed/unsigned division and remainder with explicit zero-divisor trap (rt_div_zero)
/// and signed INT64_MIN / -1 overflow guard so x86-64 idiv never raises #DE.
/// Signed/unsigned div/rem (`l.sdiv`/`l.udiv`/`l.srem`/`l.urem`) with div-by-zero trap (skipped when `(attr nz t)`),
/// 32-bit `div r32` fast path when `(attr u32 t)` proves operands in `[0, 2^32-1]`, and INT64_MIN/-1 guard
/// (skipped when numerator is a known non-INT64_MIN immediate).
pub fn xa_be_x64_emit_divrem(opstr: Val, d0_ty: Val, dst_xloc: Val, op_a: Val, op_b: Val, attrs: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let signed_p = ((opstr == "l.sdiv") || (opstr == "l.srem"));
    let rem_p = ((opstr == "l.srem") || (opstr == "l.urem"));
    let nz_p = xa_be_x64_attr_flag_p(attrs, "nz");
    let wty = d0_ty.to_string();
    let u32_p = if (!al_truthy(&(signed_p))) {
        if (!al_truthy(&(rem_p))) {
            (if (wty == "i64") { xa_be_x64_attr_flag_p(attrs, "u32") } else { None })
        } else {
            None
        }
    } else {
        None
    };
    let st0 = {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(op_a, 0, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_wrap_reg_width(11, wty, signed_p, __th_3);
        xa_be_x64_wrap_reg_width(0, wty, signed_p, __th_4)
    };
    let st1 = if al_truthy(&(nz_p)) {
        st0
    } else {
        {
            let lz_r = xa_be_x64_new_lbl(".Ldivz_", st0);
            let ldivz = head(lz_r);
            let __th_1 = tail(lz_r);
            let __th_2 = xa_be_x64_emit(vec![28, 11, 11], __th_1);
            let __th_3 = xa_be_x64_emit(vec![5, "e", ldivz], __th_2);
            let __th_4 = xa_be_x64_emit_cold(vec![0, ldivz], __th_3);
            xa_be_x64_emit_trap_call_cold("rt_div_zero", fr, __th_4)
        }
    };
    if al_truthy(&(signed_p)) {
        xa_be_x64_emit_divrem_signed(rem_p, wty, dst_xloc, op_a, st1)
    } else {
        let res_r = (if al_truthy(&(rem_p)) { 2 } else { 0 });
        let st2 = {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![163, 2, 2], __th_1);
            let __th_3 = xa_be_x64_emit(vec![(if al_truthy(&(u32_p)) { 238 } else { 65 }), 11], __th_2);
            xa_be_x64_wrap_reg_width(res_r, wty, true, __th_3)
        };
        xa_be_x64_store_gpr(dst_xloc, res_r, st2)
    }
}

/// Compute byte address (base + off) into `addr-reg`
pub fn xa_be_x64_emit_addr_add(addr_reg: Val, op_base: Val, op_off: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"));
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
    } else {
        None
    };
    let bg = (if al_truthy(&(b_var_p)) { xa_be_x64_op_gpr_id(b_xloc) } else { -1 });
    let off_imm_p = if al_eq(xa_air_v_op_tag(op_off), sym("imm-i")) {
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))
    } else {
        None
    };
    if ((bg >= 0) && al_truthy(&(off_imm_p))) {
        let imm = xa_air_v_op_arg1(op_off);
        if (imm == 0) {
            if (addr_reg == bg) {
                st
            } else {
                xa_be_x64_emit(vec![1, addr_reg, bg], st)
            }
        } else {
            xa_be_x64_emit(vec![14, addr_reg, bg, imm], st)
        }
    } else if al_truthy(&(off_imm_p)) {
        let imm = xa_air_v_op_arg1(op_off);
        if (imm == 0) {
            xa_be_x64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![11, addr_reg, imm], __th_2)
        }
    } else {
        let o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"));
        let o_xloc = if al_truthy(&(o_var_p)) {
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr)
        } else {
            None
        };
        let og = (if al_truthy(&(o_var_p)) { xa_be_x64_op_gpr_id(o_xloc) } else { -1 });
        if ((bg >= 0) && (og >= 0) && ((!((og & 7) == 4)) || (!((bg & 7) == 4)))) {
            let swap_bo = ((og & 7) == 4);
            let lb = (if al_truthy(&(swap_bo)) { og } else { bg });
            let li = (if al_truthy(&(swap_bo)) { bg } else { og });
            xa_be_x64_emit(vec![148, addr_reg, lb, li, 0, 0], st)
        } else if (al_truthy(&(o_var_p)) && (og >= 0) && (!(og == addr_reg))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![23, addr_reg, og], __th_2)
        } else if (al_truthy(&(b_var_p)) && (bg >= 0) && (!(bg == addr_reg))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_off, addr_reg, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![23, addr_reg, bg], __th_2)
        } else {
            let t0 = xa_be_x64_pick_gpr_temp((if (bg >= 0) { vec![addr_reg, bg] } else { vec![addr_reg] }));
            let tmp2 = xa_be_x64_fr_tmp2(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![3, 5, tmp2, t0], __th_1);
            let __th_3 = xa_be_x64_load_op_gpr(op_off, t0, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_x64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_3);
            let __th_5 = xa_be_x64_emit(vec![23, addr_reg, t0], __th_4);
            xa_be_x64_emit(vec![2, t0, 5, tmp2], __th_5)
        }
    }
}

/// Load width `ty` from `[base_reg + disp]` into `dst-xloc` (using `r11` or `t0` if needed)
pub fn xa_be_x64_load_from_mem(dst_xloc: Val, ty: Val, base_reg: Val, disp: Val, fr: Val, st: Val) -> Val {
    if (ty == "f64") {
        let dx = xa_be_x64_op_xmm_id(dst_xloc);
        if (dx >= 0) {
            xa_be_x64_emit(vec![95, dx, base_reg, disp], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![2, 11, base_reg, disp], __th_1);
            xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
        }
    } else if (ty == "f32") {
        let dx = xa_be_x64_op_xmm_id(dst_xloc);
        if (dx >= 0) {
            xa_be_x64_emit(vec![114, dx, base_reg, disp], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![135, 11, base_reg, disp], __th_1);
            xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
        }
    } else if (ty == "b1") {
        let dg = xa_be_x64_op_gpr_id(dst_xloc);
        if (dg >= 0) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![38, dg, base_reg, disp], __th_1);
            let __th_3 = xa_be_x64_emit(vec![28, dg, dg], __th_2);
            let __th_4 = xa_be_x64_emit(vec![140, "ne", dg], __th_3);
            xa_be_x64_emit(vec![141, dg], __th_4)
        } else {
            let t0 = xa_be_x64_pick_gpr_temp(None);
            let tmp1 = xa_be_x64_fr_tmp1(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
            let __th_3 = xa_be_x64_emit(vec![38, t0, base_reg, disp], __th_2);
            let __th_4 = xa_be_x64_emit(vec![28, t0, t0], __th_3);
            let __th_5 = xa_be_x64_emit(vec![140, "ne", t0], __th_4);
            let __th_6 = xa_be_x64_emit(vec![141, t0], __th_5);
            let __th_7 = xa_be_x64_store_gpr(dst_xloc, t0, __th_6);
            xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_7)
        }
    } else if (ty == "i8") {
        let dg = xa_be_x64_op_gpr_id(dst_xloc);
        if (dg >= 0) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![38, dg, base_reg, disp], __th_1);
            xa_be_x64_wrap_reg_width(dg, "i8", true, __th_2)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![38, 11, base_reg, disp], __th_1);
            let __th_3 = xa_be_x64_wrap_reg_width(11, "i8", true, __th_2);
            xa_be_x64_store_gpr(dst_xloc, 11, __th_3)
        }
    } else if (ty == "i16") {
        let dg = xa_be_x64_op_gpr_id(dst_xloc);
        if (dg >= 0) {
            xa_be_x64_emit(vec![143, dg, base_reg, disp], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![143, 11, base_reg, disp], __th_1);
            xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
        }
    } else if (ty == "i32") {
        let dg = xa_be_x64_op_gpr_id(dst_xloc);
        if (dg >= 0) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![135, dg, base_reg, disp], __th_1);
            xa_be_x64_wrap_reg_width(dg, "i32", true, __th_2)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![135, 11, base_reg, disp], __th_1);
            let __th_3 = xa_be_x64_wrap_reg_width(11, "i32", true, __th_2);
            xa_be_x64_store_gpr(dst_xloc, 11, __th_3)
        }
    } else {
        let dg = xa_be_x64_op_gpr_id(dst_xloc);
        if (dg >= 0) {
            xa_be_x64_emit(vec![2, dg, base_reg, disp], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![2, 11, base_reg, disp], __th_1);
            xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
        }
    }
}

/// Clean 16-bit load via movsx (Op 143) or movzx (Op 245, when `zext-p`) r64, word ptr [base+disp].
pub fn xa_be_x64_load_i16_safe(dst_xloc: Val, base_reg: Val, disp: Val, zext_p: Val, fr: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(dst_xloc);
    let opc = (if al_truthy(&(zext_p)) { 245 } else { 143 });
    if (dg >= 0) {
        xa_be_x64_emit(vec![opc, dg, base_reg, disp], st)
    } else if (!(base_reg == 11)) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![opc, 11, base_reg, disp], __th_1);
        xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
    } else {
        let t0 = xa_be_x64_pick_gpr_temp(vec![base_reg]);
        let tmp1 = xa_be_x64_fr_tmp1(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
        let __th_3 = xa_be_x64_emit(vec![opc, t0, base_reg, disp], __th_2);
        let __th_4 = xa_be_x64_store_gpr(dst_xloc, t0, __th_3);
        xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_4)
    }
}

/// Single-copy atomic 16-bit load via 8B-aligned qword read (for l.load.acq / l.load.sc)
pub fn xa_be_x64_load_i16_atomic(dst_xloc: Val, op_base: Val, op_off: Val, zext_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(dst_xloc);
    let need_save_rcx = (!(dg == 1));
    let t0 = (if ((dg >= 0) && (!(dg == 1))) { dg } else { xa_be_x64_pick_gpr_temp(vec![1]) });
    let need_save_t0 = (!(dg == t0));
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let tmp3 = xa_be_x64_fr_tmp3(fr);
    let s0 = (if al_truthy(&(need_save_rcx)) { xa_be_x64_emit(vec![3, 5, tmp1, 1], st) } else { st });
    let s1 = (if al_truthy(&(need_save_t0)) { xa_be_x64_emit(vec![3, 5, tmp3, t0], s0) } else { s0 });
    let s2a = {
        let __th_1 = s1;
        let __th_2 = xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![1, 1, 11], __th_2);
        let __th_4 = xa_be_x64_emit(vec![31, 1, 7], __th_3);
        let __th_5 = xa_be_x64_emit(vec![34, 1, 3], __th_4);
        let __th_6 = xa_be_x64_emit(vec![31, 11, -8], __th_5);
        let __th_7 = xa_be_x64_emit(vec![2, t0, 11, 0], __th_6);
        let __th_8 = xa_be_x64_emit(vec![58, t0], __th_7);
        xa_be_x64_emit(vec![31, t0, 65535], __th_8)
    };
    let s2 = (if al_truthy(&(zext_p)) { s2a } else { xa_be_x64_wrap_reg_width(t0, "i16", true, s2a) });
    let s3 = (if al_truthy(&(need_save_rcx)) { xa_be_x64_emit(vec![2, 1, 5, tmp1], s2) } else { s2 });
    let s4 = xa_be_x64_store_gpr(dst_xloc, t0, s3);
    if al_truthy(&(need_save_t0)) {
        xa_be_x64_emit(vec![2, t0, 5, tmp3], s4)
    } else {
        s4
    }
}

/// Lower l.load / l.load.imm / l.load.vol / l.load.acq / l.load.sc, dispatching base+disp32
/// direct loads, computed addresses, and single-copy atomic 16-bit loads.
pub fn xa_be_x64_emit_load_ex(dst_xloc: Val, args: Val, dty: Val, atom_p: Val, zext_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { dty }).to_string();
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_base = nth(0, rem);
    let op_off = nth(1, rem);
    let b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"));
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
    } else {
        None
    };
    let bg = (if al_truthy(&(b_var_p)) { xa_be_x64_op_gpr_id(b_xloc) } else { -1 });
    let off_imm_p = if al_eq(xa_air_v_op_tag(op_off), sym("imm-i")) {
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))
    } else {
        None
    };
    let o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"));
    let og = if al_truthy(&(o_var_p)) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
    } else {
        -1
    };
    let dg = xa_be_x64_op_gpr_id(dst_xloc);
    if (al_truthy(&(atom_p)) && (mty == "i16")) {
        xa_be_x64_load_i16_atomic(dst_xloc, op_base, op_off, zext_p, loc_map, vmap, fr, data_map, st)
    } else if ((bg >= 0) && al_truthy(&(off_imm_p))) {
        let disp = xa_air_v_op_arg1(op_off);
        if (al_truthy(&(zext_p)) && (mty == "i8")) {
            let rd = (if (dg >= 0) { dg } else { 11 });
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![38, rd, bg, disp], __th_1);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        } else if (al_truthy(&(zext_p)) && (mty == "i32")) {
            let rd = (if (dg >= 0) { dg } else { 11 });
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![135, rd, bg, disp], __th_1);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        } else if (mty == "i16") {
            xa_be_x64_load_i16_safe(dst_xloc, bg, disp, zext_p, fr, st)
        } else {
            xa_be_x64_load_from_mem(dst_xloc, mty, bg, disp, fr, st)
        }
    } else if (((mty == "i8") || (mty == "b1")) &&
        (al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, og))) || al_truthy(&(xa_be_x64_sib_regs_ok_p(og, bg))))) {
        let swap_bo = (!(al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, og)))));
        let sb = (if al_truthy(&(swap_bo)) { og } else { bg });
        let si = (if al_truthy(&(swap_bo)) { bg } else { og });
        let rd = (if (dg >= 0) { dg } else { 11 });
        if (mty == "b1") {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![40, rd, sb, si], __th_1);
            let __th_3 = xa_be_x64_emit(vec![28, rd, rd], __th_2);
            let __th_4 = xa_be_x64_emit(vec![140, "ne", rd], __th_3);
            let __th_5 = xa_be_x64_emit(vec![141, rd], __th_4);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_5)
        } else if al_truthy(&(zext_p)) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![40, rd, sb, si], __th_1);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![40, rd, sb, si], __th_1);
            let __th_3 = xa_be_x64_wrap_reg_width(rd, "i8", true, __th_2);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_3)
        }
    } else if ((al_truthy(&(xa_be_x64_w64_p(mty))) ||
            (al_truthy(&(zext_p)) && ((mty == "i16") || (mty == "i32")))) &&
        (al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, og))) || al_truthy(&(xa_be_x64_sib_regs_ok_p(og, bg))))) {
        let swap_bo = (!(al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, og)))));
        let rd = (if (dg >= 0) { dg } else { 11 });
        let opc = (if (mty == "i16") { 246 } else { (if (mty == "i32") { 247 } else { 187 }) });
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(
            vec![
                opc,
                rd,
                (if al_truthy(&(swap_bo)) { og } else { bg }),
                (if al_truthy(&(swap_bo)) { bg } else { og })
            ],
            __th_1
        );
        xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
    } else {
        let use_t0 = ((dg < 0) && ((!(mty == "f64")) && (!(mty == "f32"))));
        let areg = (if al_truthy(&(use_t0)) { xa_be_x64_pick_gpr_temp(None) } else { 11 });
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let disp = (if al_truthy(&(off_imm_p)) { xa_air_v_op_arg1(op_off) } else { 0 });
        let st0 = (if al_truthy(&(use_t0)) { xa_be_x64_emit(vec![3, 5, tmp0, areg], st) } else { st });
        let st1 = if al_truthy(&(off_imm_p)) {
            xa_be_x64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, st0)
        } else {
            xa_be_x64_emit_addr_add(areg, op_base, op_off, loc_map, vmap, fr, data_map, st0)
        };
        let st2 = (if (al_truthy(&(zext_p)) && (mty == "i8")) { {
            let rd = (if (dg >= 0) { dg } else { 11 });
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![38, rd, areg, disp], __th_1);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        } } else { (if (al_truthy(&(zext_p)) && (mty == "i32")) { {
            let rd = (if (dg >= 0) { dg } else { 11 });
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![135, rd, areg, disp], __th_1);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        } } else { (if (mty == "i16") { xa_be_x64_load_i16_safe(dst_xloc, areg, disp, zext_p, fr, st1) } else { xa_be_x64_load_from_mem(dst_xloc, mty, areg, disp, fr, st1) }) }) });
        if al_truthy(&(use_t0)) {
            xa_be_x64_emit(vec![2, areg, 5, tmp0], st2)
        } else {
            st2
        }
    }
}

/// Lower `l.load*` without forced zero-extension via `xa-be-x64-emit-load-ex`.
pub fn xa_be_x64_emit_load(dst_xloc: Val, args: Val, dty: Val, atom_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    xa_be_x64_emit_load_ex(dst_xloc, args, dty, atom_p, None, loc_map, vmap, fr, data_map, st)
}

/// Emit a sequentially-consistent memory barrier via locked `xchg [rbp+tmp2], r11`.
pub fn xa_be_x64_emit_sc_fence(fr: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit(vec![4, 11, 0], __th_1);
    xa_be_x64_emit(vec![73, 5, xa_be_x64_fr_tmp2(fr), 11], __th_2)
}

/// Lower `l.fence`: emit hardware I/O fences via opcode 186 (0=lfence, 1=sfence, 2=mfence) for io-acq/io-rel/io-seq,
/// preserving legacy `(ord ...)` lowering otherwise. On x86-64 sfence orders stores only (not a full release fence).
pub fn xa_be_x64_emit_fence(ins: Val, args: Val, fr: Val, st: Val) -> Val {
    let io_ord = xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins));
    if (io_ord == "io-acq") {
        xa_be_x64_emit(vec![186, 0], st)
    } else if (io_ord == "io-rel") {
        xa_be_x64_emit(vec![186, 1], st)
    } else if (io_ord == "io-seq") {
        xa_be_x64_emit(vec![186, 2], st)
    } else {
        let ord = {
            let h = xa_air_v_get_attr(xa_air_inst_attrs(ins), "ord");
            if h.is_none() {
                "sc"
            } else {
                tail(h).to_string()
            }
        };
        if ((ord == "sc") || (ord == "acqrel")) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![4, 11, 0], __th_1);
            xa_be_x64_emit(vec![73, 5, xa_be_x64_fr_tmp2(fr), 11], __th_2)
        } else {
            st
        }
    }
}

/// Emit a typed store (f64/f32/b1/i8/i16/i32/i64/val) to [base+disp], using xchg or a
/// trailing SC fence when sequential consistency is required.
pub fn xa_be_x64_store_to_mem(ty: Val, base_reg: Val, disp: Val, op_val: Val, sc_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"));
    let v_xloc = if al_truthy(&(v_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
    } else {
        None
    };
    let vg = (if al_truthy(&(v_var_p)) { xa_be_x64_op_gpr_id(v_xloc) } else { -1 });
    let vx = (if al_truthy(&(v_var_p)) { xa_be_x64_op_xmm_id(v_xloc) } else { -1 });
    let st1 = (if (ty == "f64") { if (vx >= 0) {
        xa_be_x64_emit(vec![96, base_reg, disp, vx], st)
    } else {
        {
            let t0 = xa_be_x64_pick_xmm_temp(fr, None);
            let tmp1 = xa_be_x64_fr_tmp1(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp1, t0, __th_1);
            let __th_3 = xa_be_x64_load_op_xmm(op_val, t0, loc_map, vmap, fr, data_map, __th_2);
            let __th_4 = xa_be_x64_emit(vec![96, base_reg, disp, t0], __th_3);
            xa_be_x64_emit_xmm_tmp_rest(fr, t0, 5, tmp1, __th_4)
        }
    } } else { (if (ty == "f32") { {
        let need_cvt = ((!al_truthy(&(v_var_p))) && (!(al_eq(xa_air_v_op_tag(op_val), sym("imm-i")))));
        if ((vx >= 0) && (!al_truthy(&(need_cvt)))) {
            xa_be_x64_emit(vec![115, base_reg, disp, vx], st)
        } else {
            let t0 = xa_be_x64_pick_xmm_temp(fr, None);
            let tmp1 = xa_be_x64_fr_tmp1(fr);
            let s0 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp1, t0, st);
            let s1 = xa_be_x64_load_op_xmm(op_val, t0, loc_map, vmap, fr, data_map, s0);
            let s2 = (if al_truthy(&(need_cvt)) { xa_be_x64_emit(vec![117, t0, t0], s1) } else { s1 });
            let __th_1 = s2;
            let __th_2 = xa_be_x64_emit(vec![115, base_reg, disp, t0], __th_1);
            xa_be_x64_emit_xmm_tmp_rest(fr, t0, 5, tmp1, __th_2)
        }
    } } else { (if (ty == "b1") { if (!(base_reg == 11)) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![28, 11, 11], __th_2);
            let __th_4 = xa_be_x64_emit(vec![140, "ne", 11], __th_3);
            let __th_5 = xa_be_x64_emit(vec![141, 11], __th_4);
            xa_be_x64_emit(vec![39, base_reg, disp, 11], __th_5)
        }
    } else {
        {
            let t0 = xa_be_x64_pick_gpr_temp(vec![base_reg]);
            let tmp1 = xa_be_x64_fr_tmp1(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
            let __th_3 = xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_x64_emit(vec![28, t0, t0], __th_3);
            let __th_5 = xa_be_x64_emit(vec![140, "ne", t0], __th_4);
            let __th_6 = xa_be_x64_emit(vec![141, t0], __th_5);
            let __th_7 = xa_be_x64_emit(vec![39, base_reg, disp, t0], __th_6);
            xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_7)
        }
    } } else { (if (ty == "i8") { (if (vg >= 0) { xa_be_x64_emit(vec![39, base_reg, disp, vg], st) } else { (if (!(base_reg == 11)) { {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_x64_emit(vec![39, base_reg, disp, 11], __th_2)
    } } else { {
        let t0 = xa_be_x64_pick_gpr_temp(vec![base_reg]);
        let tmp1 = xa_be_x64_fr_tmp1(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![39, base_reg, disp, t0], __th_3);
        xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_4)
    } }) }) } else { (if (ty == "i16") { (if (vg >= 0) { xa_be_x64_emit(vec![144, base_reg, disp, vg], st) } else { (if (!(base_reg == 11)) { {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_x64_emit(vec![144, base_reg, disp, 11], __th_2)
    } } else { {
        let t0 = xa_be_x64_pick_gpr_temp(vec![base_reg]);
        let tmp1 = xa_be_x64_fr_tmp1(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![144, base_reg, disp, t0], __th_3);
        xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_4)
    } }) }) } else { (if (ty == "i32") { (if (vg >= 0) { xa_be_x64_emit(vec![136, base_reg, disp, vg], st) } else { (if (!(base_reg == 11)) { {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_x64_emit(vec![136, base_reg, disp, 11], __th_2)
    } } else { {
        let t0 = xa_be_x64_pick_gpr_temp(vec![base_reg]);
        let tmp1 = xa_be_x64_fr_tmp1(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![136, base_reg, disp, t0], __th_3);
        xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_4)
    } }) }) } else { (if al_truthy(&(sc_p)) { if (!(base_reg == 11)) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![73, base_reg, disp, 11], __th_2)
        }
    } else {
        {
            let t0 = xa_be_x64_pick_gpr_temp(vec![base_reg]);
            let tmp1 = xa_be_x64_fr_tmp1(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
            let __th_3 = xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_x64_emit(vec![73, base_reg, disp, t0], __th_3);
            xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_4)
        }
    } } else { if (vg >= 0) {
        xa_be_x64_emit(vec![3, base_reg, disp, vg], st)
    } else {
        {
            let imm32 = xa_be_x64_const_i32_if_ok(op_val, None, data_map);
            if (!imm32.is_none()) {
                xa_be_x64_emit(vec![142, base_reg, disp, imm32], st)
            } else if (!(base_reg == 11)) {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_x64_emit(vec![3, base_reg, disp, 11], __th_2)
            } else {
                let t0 = xa_be_x64_pick_gpr_temp(vec![base_reg]);
                let tmp1 = xa_be_x64_fr_tmp1(fr);
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![3, 5, tmp1, t0], __th_1);
                let __th_3 = xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2);
                let __th_4 = xa_be_x64_emit(vec![3, base_reg, disp, t0], __th_3);
                xa_be_x64_emit(vec![2, t0, 5, tmp1], __th_4)
            }
        }
    } }) }) }) }) }) }) });
    if (al_truthy(&(sc_p)) &&
        ((ty == "b1") ||
            (ty == "i8") ||
            (ty == "i16") ||
            (ty == "i32") ||
            (ty == "f32") ||
            (ty == "f64"))) {
        xa_be_x64_emit_sc_fence(fr, st1)
    } else {
        st1
    }
}

/// Lower l.store / l.store.vol / l.store.rel / l.store.sc using direct [base+disp32] or an address temp.
pub fn xa_be_x64_emit_store(args: Val, sc_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_base = nth(0, rem);
    let op_off = nth(1, rem);
    let op_val = nth(2, rem);
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { (if al_eq(xa_air_v_op_tag(op_val), sym("var")) { (if (xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_val))).is_none() { "i64" } else { "val" }) } else { "i64" }) }).to_string();
    let b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"));
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
    } else {
        None
    };
    let bg = (if al_truthy(&(b_var_p)) { xa_be_x64_op_gpr_id(b_xloc) } else { -1 });
    let off_imm_p = if al_eq(xa_air_v_op_tag(op_off), sym("imm-i")) {
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))
    } else {
        None
    };
    let o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"));
    let og = if al_truthy(&(o_var_p)) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
    } else {
        -1
    };
    let v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"));
    let v_xloc = if al_truthy(&(v_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
    } else {
        None
    };
    let vg = (if al_truthy(&(v_var_p)) { xa_be_x64_op_gpr_id(v_xloc) } else { -1 });
    if ((bg >= 0) && al_truthy(&(off_imm_p))) {
        xa_be_x64_store_to_mem(mty, bg, xa_air_v_op_arg1(op_off), op_val, sc_p, loc_map, vmap, fr, data_map, st)
    } else if ((!al_truthy(&(sc_p))) &&
        (mty == "i8") &&
        (al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, og))) || al_truthy(&(xa_be_x64_sib_regs_ok_p(og, bg))))) {
        let swap_bo = (!(al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, og)))));
        let sb = (if al_truthy(&(swap_bo)) { og } else { bg });
        let si = (if al_truthy(&(swap_bo)) { bg } else { og });
        if (vg >= 0) {
            xa_be_x64_emit(vec![41, sb, si, vg], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![41, sb, si, 11], __th_2)
        }
    } else if ((!al_truthy(&(sc_p))) &&
        al_truthy(&(xa_be_x64_w64_p(mty))) &&
        (al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, og))) || al_truthy(&(xa_be_x64_sib_regs_ok_p(og, bg))))) {
        let swap_bo = (!(al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, og)))));
        let sb = (if al_truthy(&(swap_bo)) { og } else { bg });
        let si = (if al_truthy(&(swap_bo)) { bg } else { og });
        if (vg >= 0) {
            xa_be_x64_emit(vec![188, sb, si, vg], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![188, sb, si, 11], __th_2)
        }
    } else if ((!al_truthy(&(sc_p))) &&
        (!(mty == "b1")) &&
        ((vg >= 0) ||
            (al_truthy(&(xa_be_x64_w64_p(mty))) &&
                (!((xa_be_x64_const_i32_if_ok(op_val, None, data_map)).is_none()))))) {
        let disp = (if al_truthy(&(off_imm_p)) { xa_air_v_op_arg1(op_off) } else { 0 });
        let st1 = if al_truthy(&(off_imm_p)) {
            xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st)
        } else {
            xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, st)
        };
        xa_be_x64_store_to_mem(mty, 11, disp, op_val, None, loc_map, vmap, fr, data_map, st1)
    } else {
        let areg = xa_be_x64_pick_gpr_temp((if (vg >= 0) { vec![vg] } else { None }));
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let disp = (if al_truthy(&(off_imm_p)) { xa_air_v_op_arg1(op_off) } else { 0 });
        let st0 = xa_be_x64_emit(vec![3, 5, tmp0, areg], st);
        let st1 = if al_truthy(&(off_imm_p)) {
            xa_be_x64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, st0)
        } else {
            xa_be_x64_emit_addr_add(areg, op_base, op_off, loc_map, vmap, fr, data_map, st0)
        };
        let __th_1 = st1;
        let __th_2 = xa_be_x64_store_to_mem(mty, areg, disp, op_val, sc_p, loc_map, vmap, fr, data_map, __th_1);
        xa_be_x64_emit(vec![2, areg, 5, tmp0], __th_2)
    }
}

/// Compute indexed byte address `base + idx * scale + disp` into areg without clobbering live vregs.
pub fn xa_be_x64_emit_idx_addr_clean(areg: Val, op_base: Val, op_idx: Val, op_sc: Val, op_disp: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"));
    let bg = if al_truthy(&(b_var_p)) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
    } else {
        -1
    };
    let sc_var_p = ((!op_sc.is_none()) && al_eq(xa_air_v_op_tag(op_sc), sym("var")));
    let sg = if al_truthy(&(sc_var_p)) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_sc), loc_map, vmap, fr))
    } else {
        -1
    };
    let disp_var_p = ((!op_disp.is_none()) && al_eq(xa_air_v_op_tag(op_disp), sym("var")));
    let dg = if al_truthy(&(disp_var_p)) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_disp), loc_map, vmap, fr))
    } else {
        -1
    };
    let sc_imm_p = ((!op_sc.is_none()) && al_eq(xa_air_v_op_tag(op_sc), sym("imm-i")));
    let sc_val = (if op_sc.is_none() { 8 } else { (if al_truthy(&(sc_imm_p)) { xa_air_v_op_arg1(op_sc) } else { -1 }) });
    let disp_imm_ok = if op_disp.is_none() {
        true
    } else {
        if al_eq(xa_air_v_op_tag(op_disp), sym("imm-i")) {
            xa_be_x64_i32_fits(xa_air_v_op_arg1(op_disp))
        } else {
            None
        }
    };
    let disp_val = (if op_disp.is_none() { 0 } else { (if al_truthy(&(disp_imm_ok)) { xa_air_v_op_arg1(op_disp) } else { 0 }) });
    let lsc = (if (sc_val == 1) { 0 } else { (if (sc_val == 2) { 1 } else { (if (sc_val == 4) { 2 } else { (if (sc_val == 8) { 3 } else { -1 }) }) }) });
    let use_r11_t0 = if (!(areg == 11)) {
        if (!(bg == 11)) {
            if (sc_val >= 0) {
                (if al_truthy(&(xa_be_x64_i32_fits(sc_val))) { disp_imm_ok } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if ((bg >= 0) && (!(bg == 11)) && (lsc >= 0) && al_truthy(&(disp_imm_ok))) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_x64_emit(vec![148, areg, bg, 11, lsc, disp_val], __th_2)
    } else {
        let forb0 = (if (bg >= 0) { vec![areg, bg] } else { vec![areg] });
        let forb1 = (if (sg >= 0) { cons(sg, forb0) } else { forb0 });
        let forb = (if (dg >= 0) { cons(dg, forb1) } else { forb1 });
        let t0 = (if al_truthy(&(use_r11_t0)) { 11 } else { xa_be_x64_pick_gpr_temp(forb) });
        let tmp1 = xa_be_x64_fr_tmp1(fr);
        let st0 = (if al_truthy(&(use_r11_t0)) { st } else { xa_be_x64_emit(vec![3, 5, tmp1, t0], st) });
        let st1 = xa_be_x64_load_op_gpr(op_idx, t0, loc_map, vmap, fr, None, data_map, st0);
        let st2 = (if (sc_val == 1) { st1 } else { (if (sc_val == 2) { xa_be_x64_emit(vec![34, t0, 1], st1) } else { (if (sc_val == 4) { xa_be_x64_emit(vec![34, t0, 2], st1) } else { (if (sc_val == 8) { xa_be_x64_emit(vec![34, t0, 3], st1) } else { (if ((sc_val >= 0) && al_truthy(&(xa_be_x64_i32_fits(sc_val)))) { xa_be_x64_emit(vec![77, t0, t0, sc_val], st1) } else { {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_load_op_gpr(op_sc, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![37, t0, 11], __th_2)
        } }) }) }) }) });
        let st3 = if ((!op_disp.is_none()) && (!al_truthy(&(disp_imm_ok)))) {
            {
                let __th_1 = st2;
                let __th_2 = xa_be_x64_load_op_gpr(op_disp, 11, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_x64_emit(vec![23, t0, 11], __th_2)
            }
        } else {
            st2
        };
        let st4 = {
            let __th_1 = st3;
            let __th_2 = xa_be_x64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![23, areg, t0], __th_2)
        };
        let st5 = if (al_truthy(&(disp_imm_ok)) && (!(disp_val == 0))) {
            xa_be_x64_emit(vec![11, areg, disp_val], st4)
        } else {
            st4
        };
        if al_truthy(&(use_r11_t0)) {
            st5
        } else {
            xa_be_x64_emit(vec![2, t0, 5, tmp1], st5)
        }
    }
}

/// Extract an optional disp32 displacement for x86-64 SIB addressing, or nil if dynamic/out-of-range.
pub fn xa_be_x64_sib_disp_val(op_disp: Val) -> Val {
    if op_disp.is_none() {
        0
    } else if (al_eq(xa_air_v_op_tag(op_disp), sym("imm-i")) &&
        al_truthy(&(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_disp))))) {
        xa_air_v_op_arg1(op_disp)
    } else {
        None
    }
}

/// Extract an immediate index scale factor (default 8 when omitted), or -1 if dynamic.
pub fn xa_be_x64_imm_scale(op_sc: Val) -> Val {
    if op_sc.is_none() {
        8
    } else if al_eq(xa_air_v_op_tag(op_sc), sym("imm-i")) {
        xa_air_v_op_arg1(op_sc)
    } else {
        -1
    }
}

/// Verify base/index GPRs are valid for direct x86-64 SIB encoding (rejecting r11 scratch and an rsp index).
pub fn xa_be_x64_sib_regs_ok_p(bg: Val, ig: Val) -> Val {
    ((bg >= 0) && ((!(bg == 11)) && ((ig >= 0) && ((!(ig == 11)) && (!(ig == 4))))))
}

/// Whether an immediate index scale has a register-only address form in xa-be-x64-emit-lea-scaled.
pub fn xa_be_x64_lea_scale_p(sc: Val) -> Val {
    ((sc == 1) || ((sc == 2) || ((sc == 4) || ((sc == 8) || (sc == 16)))))
}

/// r11 = bg + ig * sc for register-resident base and index (one lea-sib; scale 16 doubles the index first), so an
/// indexed f64/f32 access needs no saved temporary.
pub fn xa_be_x64_emit_lea_scaled(bg: Val, ig: Val, sc: Val, st: Val) -> Val {
    if (sc == 16) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![148, 11, ig, ig, 0, 0], __th_1);
        xa_be_x64_emit(vec![148, 11, bg, 11, 3, 0], __th_2)
    } else {
        xa_be_x64_emit(
            vec![
                148,
                11,
                bg,
                ig,
                (if (sc == 1) { 0 } else { (if (sc == 2) { 1 } else { (if (sc == 4) { 2 } else { 3 }) }) }),
                0
            ],
            st
        )
    }
}

/// Lower indexed l.loadx using direct x86-64 SIB loads (scales 1/4/8) when legal, else clean address calc.
pub fn xa_be_x64_emit_loadx_ex(dst_xloc: Val, args: Val, dty: Val, zext_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { dty }).to_string();
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_base = nth(0, rem);
    let op_idx = nth(1, rem);
    let nrem = xa_list_len(rem);
    let op_sc = (if (nrem >= 3) { nth(2, rem) } else { None });
    let op_disp = (if (nrem >= 4) { nth(3, rem) } else { None });
    let dg = xa_be_x64_op_gpr_id(dst_xloc);
    let bg = if al_eq(xa_air_v_op_tag(op_base), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
    } else {
        -1
    };
    let ig = if al_eq(xa_air_v_op_tag(op_idx), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
    } else {
        -1
    };
    let sc_val = xa_be_x64_imm_scale(op_sc);
    let disp_val = xa_be_x64_sib_disp_val(op_disp);
    let sib_both = xa_be_x64_sib_regs_ok_p(bg, ig);
    let sib_load_idx = ((!al_truthy(&(sib_both))) && ((bg >= 0) && ((!(bg == 11)) && (ig < 0))));
    let sib_load_base = (
        (!al_truthy(&(sib_both))) &&
        ((bg < 0) && ((ig >= 0) && ((!(ig == 11)) && (!((ig & 7) == 4)))))
    );
    let sib_ok = if (!disp_val.is_none()) {
        if al_truthy(&(sib_both)) {
            sib_both
        } else {
            (if al_truthy(&(sib_load_idx)) { sib_load_idx } else { sib_load_base })
        }
    } else {
        None
    };
    let sib_b = (if al_truthy(&(sib_load_base)) { 11 } else { bg });
    let sib_i = (if al_truthy(&(sib_load_idx)) { 11 } else { ig });
    if (al_truthy(&(sib_ok)) && (sc_val == 8) && ((mty == "i64") || (mty == "val") || (mty == "ptr"))) {
        let rd = (if (dg >= 0) { dg } else { 11 });
        let st0 = (if al_truthy(&(sib_load_idx)) { xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) } else { (if al_truthy(&(sib_load_base)) { xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) } else { st }) });
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit(
            if (disp_val == 0) {
                vec![44, rd, sib_b, sib_i]
            } else {
                vec![44, rd, sib_b, sib_i, disp_val]
            },
            __th_1
        );
        xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
    } else if (al_truthy(&(sib_ok)) && (sc_val == 1) && al_truthy(&(xa_be_x64_w64_p(mty)))) {
        let rd = (if (dg >= 0) { dg } else { 11 });
        let st0 = (if al_truthy(&(sib_load_idx)) { xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) } else { (if al_truthy(&(sib_load_base)) { xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) } else { st }) });
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit(
            if (disp_val == 0) {
                vec![187, rd, sib_b, sib_i]
            } else {
                vec![187, rd, sib_b, sib_i, disp_val]
            },
            __th_1
        );
        xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
    } else if (al_truthy(&(sib_ok)) && (sc_val == 4) && (mty == "i32")) {
        let rd = (if (dg >= 0) { dg } else { 11 });
        let opc = (if al_truthy(&(zext_p)) { 42 } else { 120 });
        let st0 = (if al_truthy(&(sib_load_idx)) { xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) } else { (if al_truthy(&(sib_load_base)) { xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) } else { st }) });
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit(
            if (disp_val == 0) {
                vec![opc, rd, sib_b, sib_i]
            } else {
                vec![opc, rd, sib_b, sib_i, disp_val]
            },
            __th_1
        );
        xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
    } else if (al_truthy(&(sib_ok)) &&
        (sc_val == 1) &&
        ((mty == "i32") || (al_truthy(&(zext_p)) && (mty == "i16")))) {
        let rd = (if (dg >= 0) { dg } else { 11 });
        let opc = (if (mty == "i16") { 246 } else { 247 });
        let st0 = (if al_truthy(&(sib_load_idx)) { xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) } else { (if al_truthy(&(sib_load_base)) { xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) } else { st }) });
        let st1 = xa_be_x64_emit(
            if (disp_val == 0) {
                vec![opc, rd, sib_b, sib_i]
            } else {
                vec![opc, rd, sib_b, sib_i, disp_val]
            },
            st0
        );
        let st2 = (if al_truthy(&(zext_p)) { st1 } else { xa_be_x64_wrap_reg_width(rd, "i32", true, st1) });
        xa_be_x64_store_gpr(dst_xloc, rd, st2)
    } else if (al_truthy(&(sib_ok)) && (sc_val == 1) && (mty == "i8")) {
        let rd = (if (dg >= 0) { dg } else { 11 });
        let st0 = (if al_truthy(&(sib_load_idx)) { xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) } else { (if al_truthy(&(sib_load_base)) { xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) } else { st }) });
        if al_truthy(&(zext_p)) {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit(
                if (disp_val == 0) {
                    vec![40, rd, sib_b, sib_i]
                } else {
                    vec![40, rd, sib_b, sib_i, disp_val]
                },
                __th_1
            );
            xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        } else {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit(
                if (disp_val == 0) {
                    vec![40, rd, sib_b, sib_i]
                } else {
                    vec![40, rd, sib_b, sib_i, disp_val]
                },
                __th_1
            );
            let __th_3 = xa_be_x64_wrap_reg_width(rd, "i8", true, __th_2);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_3)
        }
    } else if (al_truthy(&(sib_ok)) && (sc_val == 1) && (mty == "b1") && (dg >= 0)) {
        let st0 = (if al_truthy(&(sib_load_idx)) { xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, st) } else { (if al_truthy(&(sib_load_base)) { xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, st) } else { st }) });
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit(
            if (disp_val == 0) {
                vec![40, dg, sib_b, sib_i]
            } else {
                vec![40, dg, sib_b, sib_i, disp_val]
            },
            __th_1
        );
        let __th_3 = xa_be_x64_emit(vec![28, dg, dg], __th_2);
        let __th_4 = xa_be_x64_emit(vec![140, "ne", dg], __th_3);
        xa_be_x64_emit(vec![141, dg], __th_4)
    } else if (((mty == "f64") || (mty == "f32")) &&
        al_truthy(&(sib_both)) &&
        (!disp_val.is_none()) &&
        (xa_be_x64_op_xmm_id(dst_xloc) >= 0) &&
        ((sc_val == 1) || (sc_val == 2) || (sc_val == 4) || (sc_val == 8))) {
        xa_be_x64_emit(
            vec![
                (if (mty == "f64") { 196 } else { 197 }),
                xa_be_x64_op_xmm_id(dst_xloc),
                bg,
                ig,
                disp_val,
                (if (sc_val == 1) { 0 } else { (if (sc_val == 2) { 1 } else { (if (sc_val == 4) { 2 } else { 3 }) }) })
            ],
            st
        )
    } else if (((mty == "f64") || (mty == "f32")) &&
        al_truthy(&(sib_both)) &&
        (!disp_val.is_none()) &&
        al_truthy(&(xa_be_x64_lea_scale_p(sc_val)))) {
        xa_be_x64_load_from_mem(dst_xloc, mty, 11, disp_val, fr, xa_be_x64_emit_lea_scaled(bg, ig, sc_val, st))
    } else {
        let use_t0 = ((dg < 0) && ((!(mty == "f64")) && (!(mty == "f32"))));
        let areg = (if al_truthy(&(use_t0)) { xa_be_x64_pick_gpr_temp(None) } else { 11 });
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let st0 = (if al_truthy(&(use_t0)) { xa_be_x64_emit(vec![3, 5, tmp0, areg], st) } else { st });
        let lsh = (if (sc_val == 1) { 0 } else { (if (sc_val == 2) { 1 } else { (if (sc_val == 4) { 2 } else { (if (sc_val == 8) { 3 } else { -1 }) }) }) });
        let st1 = if ((!al_truthy(&(use_t0))) && al_truthy(&(sib_both)) && (!disp_val.is_none()) && (lsh >= 0)) {
            xa_be_x64_emit(vec![148, 11, bg, ig, lsh, disp_val], st0)
        } else {
            xa_be_x64_emit_idx_addr_clean(areg, op_base, op_idx, op_sc, op_disp, loc_map, vmap, fr, data_map, st0)
        };
        let st2 = (if (al_truthy(&(zext_p)) && (mty == "i8")) { {
            let rd = (if (dg >= 0) { dg } else { 11 });
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![38, rd, areg, 0], __th_1);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        } } else { (if (al_truthy(&(zext_p)) && (mty == "i32")) { {
            let rd = (if (dg >= 0) { dg } else { 11 });
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![135, rd, areg, 0], __th_1);
            xa_be_x64_store_gpr(dst_xloc, rd, __th_2)
        } } else { (if (mty == "i16") { xa_be_x64_load_i16_safe(dst_xloc, areg, 0, zext_p, fr, st1) } else { xa_be_x64_load_from_mem(dst_xloc, mty, areg, 0, fr, st1) }) }) });
        if al_truthy(&(use_t0)) {
            xa_be_x64_emit(vec![2, areg, 5, tmp0], st2)
        } else {
            st2
        }
    }
}

