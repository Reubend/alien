// [Alien pure view (rust) | 179 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// `(arch version)` of a MIR dump root: the `-v1` roots `xa-air-mir-dump` / `xa-air-a64-mir-dump` and their versioned
/// `-v2` successors (whose entries carry a mandatory 7th evidence element), nil for any other head.
pub fn xav_mir_dump_root_info(root: Val) -> Val {
    let id = xav_air_id(root);
    if (id == "xa-air-mir-dump") {
        vec!["x64", 1]
    } else if (id == "xa-air-mir-dump-v2") {
        vec!["x64", 2]
    } else if (id == "xa-air-a64-mir-dump") {
        vec!["a64", 1]
    } else if (id == "xa-air-a64-mir-dump-v2") {
        vec!["a64", 2]
    } else {
        None
    }
}

/// True for a function entry's evidence element `(ev 1 SECTION ...)` (Section 5.5 of the W13 design).
pub fn xav_mir_ev_elem_p(x: Val) -> bool {
    (pairp(x) && ((xav_list_len(x) >= 2) && ((xav_air_id(head(x)) == "ev") && (nth(1, x) == 1))))
}

/// MIR function entry without its evidence element: a 7-element entry ending in `(ev ...)` keeps its first six
/// elements (models that do not read the evidence see a `-v1` entry); any other entry is returned unchanged.
pub fn xav_mir_dump_strip_ev(fe: Val) -> Val {
    if (pairp(fe) && (xav_list_len(fe) == 7) && al_truthy(&(xav_mir_ev_elem_p(nth(6, fe))))) {
        vec![nth(0, fe), nth(1, fe), nth(2, fe), nth(3, fe), nth(4, fe), nth(5, fe)]
    } else {
        fe
    }
}

/// Every entry of a MIR function list with its evidence element stripped (xav-mir-dump-strip-ev); a dotted or empty
/// list is returned as is so the callers' shape checks still see it.
pub fn xav_mir_dump_strip_ev_fns(fents: Val) -> Val {
    if (pairp(fents) && (xav_list_len(fents) >= 0)) {
        xav_mir_dump_strip_ev_loop(fents, None)
    } else {
        fents
    }
}

/// Tail loop of xav-mir-dump-strip-ev-fns over a proper entry list.
// local
fn xav_mir_dump_strip_ev_loop(fents: Val, acc: Val) -> Val {
    if pairp(fents) {
        xav_mir_dump_strip_ev_loop(tail(fents), cons(xav_mir_dump_strip_ev(head(fents)), acc))
    } else {
        reverse(acc)
    }
}

/// First diagnostic for an entry of a `-v2` dump (`version` 2) that lacks the evidence element, or nil; `-v1` dumps
/// carry none and always pass.
pub fn xav_mir_dump_ev_err(version: Val, fents: Val) -> Option<String> {
    if (!(version == 2)) {
        None
    } else if (!pairp(fents)) {
        None
    } else if (!(pairp(head(fents)) &&
        (xav_list_len(head(fents)) == 7) &&
        al_truthy(&(xav_mir_ev_elem_p(nth(6, head(fents))))))) {
        concat("-v2 MIR dump entry lacks its (ev 1 ...) evidence element: ", (if (pairp(head(fents)) && stringp(head(head(fents)))) { head(head(fents)) } else { "?" }))
    } else {
        xav_mir_dump_ev_err(version, tail(fents))
    }
}

/// `(arch version)` (xav-mir-dump-root-info) of dump form `form` when its root is a `-v1` or `-v2` root of `arch`
/// ("x64" or "a64"), else nil.
pub fn xav_mir_dump_root_of(form: Val, arch: String) -> Val {
    let ri = (if pairp(form) { xav_mir_dump_root_info(head(form)) } else { None });
    if (pairp(ri) && (head(ri) == arch)) {
        ri
    } else {
        None
    }
}

/// Constrain the root to five elements, except for the x86-64 v2 linked-image extension. Readers must bind it or reject.
pub fn xav_mir_dump_len_ok_p(ri: Val, form: Val) -> bool {
    let n = xav_list_len(form);
    ((n == 5) || (pairp(ri) && ((head(ri) == "x64") && ((nth(1, ri) == 2) && (n == 6)))))
}

/// `-v2` evidence diagnostic (xav-mir-dump-ev-err) of a dump form whose root names `arch`, or nil.
pub fn xav_mir_dump_form_ev_err(form: Val, arch: String) -> Option<String> {
    let ri = xav_mir_dump_root_of(form, arch);
    if pairp(ri) {
        xav_mir_dump_ev_err(nth(1, ri), nth(4, form))
    } else {
        None
    }
}

/// True when label `lbl` lies in a namespace the runtime, its M4b trampolines or the assembler define labels in (besides
/// `rt_*`, which xav-check-inst-bounds refuses): `_start` and every `_`-prefixed name, `xa_*`, `m4b_*`, `acr_*`, the
/// trampoline dot-labels `.Lm4b_*`, `.Lrt_*` and `.Lxa_*`, the C `main` wrapper and JIT veneer labels `.Lx64_*`
/// and `.Ljit_*`, and the backend's switch-lowering labels `.Lswd_*` / `.Lswdr_*` (the ACR pass recognizes a dispatch
/// by them) and legacy case tables `.Lctbl_*` (a local code label table, xav-amir-code-ref-p). The direct ELF assembler
/// resolves every label through one table for the whole program, where a later definition overwrites an earlier one
/// (xa-lbl-put), so a dump may define none of them: its block could take over a runtime label (the entry point, an
/// internal jump of rt_unwind_return) or its own jumps could land in the runtime.
// local
fn xav_amir_rt_reserved_lbl_p(lbl: Val) -> bool {
    if stringp(lbl) {
        al_or(
            xav_str_starts_with_p(lbl, "_"),
            || al_or(
                xav_str_starts_with_p(lbl, "xa_"),
                || al_or(
                    xav_str_starts_with_p(lbl, "m4b_"),
                    || al_or(
                        xav_str_starts_with_p(lbl, "acr_"),
                        || al_or(
                            xav_str_starts_with_p(lbl, ".Lm4b_"),
                            || al_or(
                                xav_str_starts_with_p(lbl, ".Lrt_"),
                                || al_or(
                                    xav_str_starts_with_p(lbl, ".Lxa_"),
                                    || al_or(
                                        xav_str_starts_with_p(lbl, ".Lx64_"),
                                        || al_or(
                                            xav_str_starts_with_p(lbl, ".Ljit_"),
                                            || al_or(
                                                xav_str_starts_with_p(lbl, ".Lswd_"),
                                                || al_or(xav_str_starts_with_p(lbl, ".Lswdr_"), || xav_str_starts_with_p(lbl, ".Lctbl_"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    } else {
        None
    }
}

/// True when a dump may define the string label `lbl` in .text: function entries (`xfn_*`, `xfn:*`, bare or behind an
/// XAO object prefix, xav-amir-user-ns-p) are admitted only as a function's first label (`entry-p`); later labels must
/// be jump-table arm/default labels (`xjta_*`, `xjtd_*`), local `.L*` labels outside the runtime's dot namespaces
/// (xav-amir-rt-reserved-lbl-p) without `#`, or numeric block labels. Disallowing mid-function `xfn_*` / `xfn:*`
/// definitions prevents another unit from entering mid-body via `lea-rip` + `jmp-r` past entry guards.
// local
fn xav_amir_text_lbl_ok_p(lbl: Val, entry_p: bool) -> bool {
    if stringp(lbl) {
        al_or(
            if al_truthy(&(entry_p)) {
                al_or(xav_amir_user_ns_p(lbl, "xfn_"), || xav_amir_user_ns_p(lbl, "xfn:"))
            } else {
                None
            },
            || al_or(
                xav_str_starts_with_p(lbl, "xjta_"),
                || al_or(
                    xav_str_starts_with_p(lbl, "xjtd_"),
                    || if al_truthy(&(xav_str_starts_with_p(lbl, ".L"))) {
                        (!(al_truthy(&(xav_str_contains_p(lbl, "#")))))
                    } else {
                        None
                    }
                )
            )
        )
    } else {
        None
    }
}

/// True when `lbl` names an 8-byte .data slot the AIR backend loads a tagged Alien value from with `mov-rrip` (op 16):
/// the `t` symbol and empty-string singletons and the program's interned symbol, bigint and quoted-constant slots,
/// also behind an XAO object prefix (xav-rrip-nonfx-lbl-p, by exact namespace), never a code label of the dump, a C-ABI
/// or M4b trampoline entry (`alien_*`, `main`, xav-amir-rt-tramp-code-lbl-p) nor a label of a runtime-reserved
/// namespace dressed up as one (`rt_*`, `_*`, `xa_*`, `m4b_*`, `acr_*`, dot-labels).
// local
fn xav_amir_rrip_val_lbl_p(lbl: Val, code_lbls: XaiStrSet) -> bool {
    if stringp(lbl) {
        if al_truthy(&(xav_rrip_nonfx_lbl_p(lbl))) {
            (
                (!((!code_lbls.is_none()) && code_lbls.contains_key(lbl))) &&
                (
                    (lbl == "rt_val_t") ||
                    (
                        (lbl == "rt_val_empty_str") ||
                        (!(al_truthy(&(xav_str_starts_with_p(lbl, "rt_"))) ||
                            al_truthy(&(xav_amir_rt_reserved_lbl_p(lbl))) ||
                            al_truthy(&(xav_amir_rt_tramp_code_lbl_p(lbl))) ||
                            al_truthy(&(xav_str_starts_with_p(lbl, ".")))))
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `lbl` names a raw data word user MIR may read rip-relative (op 16, value kind raw): the CPU feature flags
/// the backend tests before AVX2/FMA and FSGSBASE paths, and the profiling counters `xpc_<fid>_c` / `xpc_<fid>_t`, which
/// are also the only labels mov-ripr (op 17) may write.
// local
fn xav_amir_rrip_raw_lbl_p(lbl: Val, code_lbls: XaiStrSet) -> bool {
    if stringp(lbl) {
        if (!((!code_lbls.is_none()) && code_lbls.contains_key(lbl))) {
            if (lbl == "rt_has_avx2_fma") {
                true
            } else {
                if (lbl == "rt_has_f16c") {
                    true
                } else {
                    if (lbl == "rt_has_sse41") {
                        true
                    } else {
                        if (lbl == "rt_has_avx512vl_dq") {
                            true
                        } else {
                            if (lbl == "rt_has_fsgsbase") {
                                true
                            } else {
                                (if (lbl == "rt_hash_seed") { true } else { xav_str_starts_with_p(lbl, "xpc_") })
                            }
                        }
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

/// True when label `lbl` names code of the M4b trampolines entered only by the runtime itself (`_start`, the `m4b_*`
/// helpers, `xa_init_program` and the static-quote fixups `xa_qs_*`) or a C-ABI entry the backend wraps around the
/// program (`main` and the `--lib` exports `alien_*`), whose address unprivileged MIR may not take.
// local
fn xav_amir_rt_tramp_code_lbl_p(lbl: Val) -> bool {
    if stringp(lbl) {
        al_or(
            xav_str_starts_with_p(lbl, "_"),
            || al_or(
                xav_str_starts_with_p(lbl, "m4b_"),
                || if (lbl == "xa_init_program") {
                    true
                } else {
                    al_or(
                        xav_str_starts_with_p(lbl, "xa_qs_"),
                        || (if (lbl == "main") { true } else { xav_str_starts_with_p(lbl, "alien_") })
                    )
                }
            )
        )
    } else {
        None
    }
}

/// Internal runtime unwind, barrier, catch-hook, thread-start, context-switch and return-guard labels unprivileged MIR
/// may never branch to, call, or address: each runs on a frame, register or thread layout only the runtime sets up
/// (rt_try_catch / rt_sb_catch and the actor catch hooks rt_w2p_actor_catch / rt_acr_actor_catch reload the xa-try,
/// sandbox or actor unwind state; rt_m4b_ur_arena_r15 is rt_unwind_return's arena step on the record in r9; the thread,
/// worker and pool-job entries (`rt_*_entry`, `rt_*_main`, `rt_*_job`), the OS-thread and GC loops (`rt_*_loop`:
/// rt_acr_node_conn_loop, rt_w2p_tcp_accept_loop, rt_w1s_gc_scan_minor_loop, ...) and the ACR worker routines
/// (`rt_*_worker`: rt_acr_par_fut_worker, rt_acr_dio_spawn_worker, rt_acr_signal_worker, ...) expect a fresh stack,
/// start descriptor or worker record; the ACR green-thread switch `rt_acr_ctx_*` and every `rt_lib_*` routine of the
/// `--lib` C ABI (rt_lib_enter, rt_lib_run_init_on_tc, ...) load rsp/rbp/rip from memory, write the GS base or call a
/// code pointer they are handed; the ACR thread-context and descriptor lifecycle wipes, frees, parks or finishes the
/// context it is handed (rt_acr_clear_tc and rt_acr_clear_desc `rep stosq` at rdi, rt_acr_scrub_tc /
/// rt_acr_scrub_qwords, every `rt_acr_tc_*` and `rt_acr_desc_*` routine, rt_acr_init_tc, the parks `rt_acr_park_*`
/// and rt_acr_reactor_wait_park, rt_acr_actor_finish, rt_acr_finish_handoff, and the raw remap wrappers
/// rt_acr_sys_mremap / rt_acr_madvise); the Tier-1 JIT installers (every `rt_w2s_jit_*` routine, such as
/// rt_w2s_jit_cli_exec and rt_w2s_jit_cli_cleanup, rt_w2s_install_jit, rt_w2s_unpack_chunks and
/// rt_w2s_cleanup_jit_chain) write and map code; rt_init_main_tc / rt_init_main_stk / rt_pal_init_fsgsbase set up the
/// thread context), and every runtime-internal sublabel (an `rt_*` label with a dot, such as
/// `rt_acr_ctx_switch.gs_done`). Audited by name against src/xa_acr*.aln and src/xa_air_rt*.aln.
// local
fn xav_amir_internal_unwind_p(lbl: Val) -> bool {
    if (!(stringp(lbl) && (lbl.len() >= 6) && al_truthy(&(string_eq_at(lbl, 0, "rt_"))))) {
        None
    } else {
        al_or(
            {
                match al_at(lbl, 3) {
                    97 => {
                        al_or(
                            string_eq_at(lbl, 0, "rt_acr_ctx_"),
                            || al_or(
                                string_eq_at(lbl, 0, "rt_acr_tc_"),
                                || al_or(
                                    string_eq_at(lbl, 0, "rt_acr_desc_"),
                                    || al_or(
                                        string_eq_at(lbl, 0, "rt_acr_scrub_"),
                                        || al_or(
                                            string_eq_at(lbl, 0, "rt_acr_park_"),
                                            || (
                                                (lbl == "rt_acr_actor_catch") ||
                                                (
                                                    (lbl == "rt_acr_clear_tc") ||
                                                    (
                                                        (lbl == "rt_acr_clear_desc") ||
                                                        (
                                                            (lbl == "rt_acr_init_tc") ||
                                                            (
                                                                (lbl == "rt_acr_reactor_wait_park") ||
                                                                (
                                                                    (lbl == "rt_acr_actor_finish") ||
                                                                    (
                                                                        (lbl == "rt_acr_finish_handoff") ||
                                                                        ((lbl == "rt_acr_sys_mremap") || (lbl == "rt_acr_madvise"))
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    }
                    99 => {
                        (lbl == "rt_catch_barrier")
                    }
                    105 => {
                        ((lbl == "rt_init_main_tc") || (lbl == "rt_init_main_stk"))
                    }
                    108 => {
                        string_eq_at(lbl, 0, "rt_lib_")
                    }
                    109 => {
                        (lbl == "rt_m4b_ur_arena_r15")
                    }
                    112 => {
                        (
                            (lbl == "rt_pal_pthread_trampoline") ||
                            (
                                (lbl == "rt_pal_pthread_trampoline_prep") ||
                                ((lbl == "rt_pal_pthread_trampoline_fini") || (lbl == "rt_pal_init_fsgsbase"))
                            )
                        )
                    }
                    115 => {
                        ((lbl == "rt_sb_longjmp") || (lbl == "rt_sb_catch"))
                    }
                    116 => {
                        ((lbl == "rt_try_catch") || ((lbl == "rt_tail_guard_ret") || (lbl == "rt_thr_pthread_start")))
                    }
                    119 => {
                        al_or(
                            string_eq_at(lbl, 0, "rt_w2s_jit_"),
                            || (
                                (lbl == "rt_w2p_actor_catch") ||
                                (
                                    (lbl == "rt_w2s_install_jit") ||
                                    ((lbl == "rt_w2s_unpack_chunks") || (lbl == "rt_w2s_cleanup_jit_chain"))
                                )
                            )
                        )
                    }
                    _ => {
                        None
                    }
                }
            },
            || al_or(
                xav_str_contains_p(lbl, "."),
                || al_or(
                    xav_str_ends_with_p(lbl, "_entry"),
                    || al_or(
                        xav_str_ends_with_p(lbl, "_main"),
                        || al_or(
                            xav_str_ends_with_p(lbl, "_job"),
                            || al_or(xav_str_ends_with_p(lbl, "_loop"), || xav_str_ends_with_p(lbl, "_worker"))
                        )
                    )
                )
            )
        )
    }
}

/// Labels whose address unprivileged MIR may never materialize via `lea-rip` (op 15) or a quad-label data word (op 47):
/// non-returning trap/unwind trampolines (including `rt_unwind_return`, `rt_bad_ret`, `rt_b_error`, `rt_err_*`,
/// `rt_sb_do_longjmp`), internal unwind/barrier/catch-hook/thread-start/return-guard labels, the trampolines that
/// transfer to a code address passed in a register (xav-amir-tramp-target-reg, so no indirect call bypasses that
/// register's check), M4b trampoline code only the runtime enters (xav-amir-rt-tramp-code-lbl-p), and non-local
/// dot-labels (e.g. `.Lm4b_ur_noar` inside `rt_unwind_return`).
// local
fn xav_amir_forbid_lrip_p<V>(lbl: Val, local_lbls: HashMap<String, V>) -> bool {
    if al_truthy(&(xav_trap_label_p(lbl))) {
        true
    } else if al_truthy(&(xav_amir_internal_unwind_p(lbl))) {
        true
    } else if (!stringp(lbl)) {
        None
    } else if ((lbl == "rt_tail_guard") || (lbl == "rt_tail_guard_chk") || (lbl == "rt_x64_wr_slow")) {
        true
    } else if al_truthy(&(xav_amir_rt_tramp_code_lbl_p(lbl))) {
        true
    } else if (xav_amir_tramp_target_reg(lbl) >= 0) {
        true
    } else if (al_truthy(&(xav_str_starts_with_p(lbl, "."))) && (!local_lbls.contains_key(xav_lbl_key(lbl)))) {
        true
    } else {
        None
    }
}

/// True when `lbl` is a code label some function of the dump defines in its instruction stream (code-lbls) that is
/// neither a function entry nor defined in the current function (local-lbls): the inside of another function, which
/// no rip-relative reference may name (its blocks are verified only in that function's own states).
// local
fn xav_amir_foreign_code_lbl_p<V>(lbl: Val, local_lbls: HashMap<String, V>, fn_entries: XaiStrSet, code_lbls: XaiStrSet) -> bool {
    if (stringp(lbl) || numberp(lbl)) {
        {
            let k = xav_lbl_key(lbl);
            (code_lbls.contains_key(k) && ((!fn_entries.contains_key(k)) && (!local_lbls.contains_key(k))))
        }
    } else {
        None
    }
}

/// True when byte `c` is an ASCII letter or digit, the bytes of an XAO object prefix (xav-amir-objpfx-len).
// local
fn xav_amir_alnum_byte_p(c: i64) -> bool {
    (((c >= 48) && (c <= 57)) || (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122))))
}

/// Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII letter or digit, or `n`.
// local
fn xav_amir_alnum_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && al_truthy(&(xav_amir_alnum_byte_p(al_at(s, i))))) {
        xav_amir_alnum_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII digit, or `n`.
// local
fn xav_amir_digit_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && (al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xav_amir_digit_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Index past the `_`-ended all-digit groups of `s` from `i` (below `n`): the `<idx>_` suffix the linker appends to an
/// object prefix whose hash another unit already took (`o<hash>_<idx>_`).
// local
fn xav_amir_digit_groups_end(s: String, i: i64, n: i64) -> i64 {
    let e = xav_amir_digit_end(s, i, n);
    if ((e > i) && (e < n) && (al_at(s, e) == 95)) {
        xav_amir_digit_groups_end(s, al_wrap((e + 1)), n)
    } else {
        i
    }
}

/// Length of the XAO object prefix label `lbl` starts with, or 0 when it has none: xa-obj-sym, xa-fn-lbl-of and
/// xa-clo-lbl-of spell a unit's labels `<prefix><ns><rest>` with an object prefix of letters and digits ended by `_`,
/// behind at most one leading `_` and followed by any `_`-ended all-digit groups (`std_`, `o<hash>_`, `o<hash>_2_`,
/// `_rt_`). A prefix never holds the `:` that ends a function namespace (`xfn:<name>`, `xclo:<name>`), never starts
/// with `x` (a namespace of its own: `xfn_<id>`, `xclo_lam_*`) and is never the C export namespace `alien_`, whose rest
/// is a user function name.
// local
fn xav_amir_objpfx_len(lbl: String) -> i64 {
    let n = lbl.len();
    let s = (if ((n > 0) && (al_at(lbl, 0) == 95)) { 1 } else { 0 });
    let e = xav_amir_alnum_end(lbl, s, n);
    if ((e > s) &&
        (e < n) &&
        (al_at(lbl, e) == 95) &&
        (!(al_at(lbl, s) == 120)) &&
        (!((al_wrap((e - s)) == 5) && al_truthy(&(string_eq_at(lbl, s, "alien")))))) {
        xav_amir_digit_groups_end(lbl, al_wrap((e + 1)), n)
    } else {
        0
    }
}

/// True when label `lbl` lies in the user namespace `ns` (`xstr_`, `xfn_`, `xfn:`, ...): `ns` starts the label, bare or
/// right behind its XAO object prefix (xav-amir-objpfx-len). A namespace spelled anywhere else, inside a user function
/// name (`xclo:foo_xfn_1`, `xfn:foo_xsym_1`, `alien_xq_1`) or after another namespace (`xfn_foo_xbig_1`), never counts,
/// so a label lies in one namespace at most.
// local
fn xav_amir_user_ns_p(lbl: String, ns: String) -> bool {
    string_eq_at(lbl, xav_amir_objpfx_len(lbl), ns)
}

/// True when label `lbl` names a static data object the AIR backend materializes with lea-rip only to tag it at once: a
/// string or byte vector `xstr_*` / `xbx_*` (the raw `xbx_dr_*` bytes included, which are never tagged), a closure
/// `xclo_*` / `xclo:*` (by exact namespace, xav-amir-user-ns-p, so the closure `xclo:foo_xfn_1` of a function named
/// `foo_xfn_1` is one) or a static builtin closure `rt_clo_*` (but the code routines rt_clo_name and
/// rt_clo_name_in_table), never a code label of the dump, a function entry name or another runtime-reserved label. Its
/// raw address counts as a local code label (fpm key 36, xav-amir-llbl-step) until its static-object tag
/// (xav-static-data-tag-p) makes it a value, so no call, jump, trampoline, store, delivery or catch handler takes it
/// as code and every word read through it is marked too (data bytes are never code).
// local
fn xav_amir_static_obj_lbl_p(lbl: Val, code_lbls: XaiStrSet) -> bool {
    if stringp(lbl) {
        if (!((!code_lbls.is_none()) && code_lbls.contains_key(xav_lbl_key(lbl)))) {
            if (!(al_truthy(&(xav_amir_user_ns_p(lbl, "xfn_"))))) {
                if (!(al_truthy(&(xav_amir_user_ns_p(lbl, "xfn:"))))) {
                    al_or(
                        if al_truthy(&(xav_str_starts_with_p(lbl, "rt_clo_"))) {
                            ((!(lbl == "rt_clo_name")) && (!(lbl == "rt_clo_name_in_table")))
                        } else {
                            None
                        },
                        || if (!(al_truthy(&(xav_str_starts_with_p(lbl, "rt_"))))) {
                            if (!(al_truthy(&(xav_str_starts_with_p(lbl, "."))))) {
                                if (!al_truthy(&(xav_amir_rt_reserved_lbl_p(lbl)))) {
                                    al_or(
                                        xav_amir_user_ns_p(lbl, "xstr_"),
                                        || al_or(
                                            xav_amir_user_ns_p(lbl, "xbx_"),
                                            || al_or(xav_amir_user_ns_p(lbl, "xclo_"), || xav_amir_user_ns_p(lbl, "xclo:"))
                                        )
                                    )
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

/// True when lea-rip (op 15) may materialize label `lbl`, the classes AIR MIR takes the address of: a label of the
/// current function (local-lbls: a catch handler, jump-table arm or the own entry), a function entry of the dump or, by
/// name, an externally callable entry of another unit (xav-env-ext-call-p: `xfn:*`, `<pfx>xfn:*`, non-lambda
/// `<pfx>xfn_*`; never bare `xfn_*` or any `xfn_lam_*`), a jump table (`xjtbl_*`), a static data object
/// (xav-amir-static-obj-lbl-p) and the two dispatchers a ret-guarded `tailcall.rt` hands rt_tail_guard in r11
/// (rt_b_apply, rt_b_funcall). Never any other runtime routine or data word (`rt_sa_main_tc`, `rt_val_t`,
/// `rt_has_fsgsbase`, `rt_b_cons`, ...), a value slot or counter (`xsym_*`, `xq_*`, `xpc_*`), a runtime-reserved
/// namespace (`acr_*`, `xa_*`, `m4b_*`, `_*`, dot-labels) or a numeric label the current function does not define.
// local
fn xav_amir_lrip_lbl_ok_p<V>(lbl: Val, local_lbls: HashMap<String, V>, fn_entries: XaiStrSet, code_lbls: XaiStrSet) -> bool {
    if (!(stringp(lbl) || numberp(lbl))) {
        None
    } else if local_lbls.contains_key(xav_lbl_key(lbl)) {
        true
    } else if fn_entries.contains_key(xav_lbl_key(lbl)) {
        true
    } else if numberp(lbl) {
        None
    } else if ((lbl == "rt_b_apply") || (lbl == "rt_b_funcall")) {
        true
    } else if al_truthy(&(xav_amir_static_obj_lbl_p(lbl, code_lbls))) {
        true
    } else if (al_truthy(&(xav_str_starts_with_p(lbl, "rt_"))) ||
        al_truthy(&(xav_str_starts_with_p(lbl, "."))) ||
        al_truthy(&(xav_amir_rt_reserved_lbl_p(lbl)))) {
        None
    } else {
        al_or(xav_env_ext_call_p(lbl), || xav_amir_user_ns_p(lbl, "xjtbl_"))
    }
}

/// O(1) byte-dispatched membership test for the `rt_p*` runtime data globals (split out to stay compact).
// local
fn xav_amir_rt_data_global_p_p(lbl: String) -> bool {
    (
        (lbl == "rt_perm_lock") ||
        (
            (lbl == "rt_perm_ptr") ||
            (
                (lbl == "rt_perm_end") ||
                (
                    (lbl == "rt_perm_chunk_head") ||
                    (
                        (lbl == "rt_pool_lock") ||
                        (
                            (lbl == "rt_pool_inited") ||
                            (
                                (lbl == "rt_pool_nworkers") ||
                                (
                                    (lbl == "rt_pool_wake_seq") ||
                                    (
                                        (lbl == "rt_pool_stop") ||
                                        (
                                            (lbl == "rt_pool_l0_lock") ||
                                            (
                                                (lbl == "rt_pool_l0_job") ||
                                                (
                                                    (lbl == "rt_pool_l0_gen") ||
                                                    (
                                                        (lbl == "rt_pool_l0_done") ||
                                                        (
                                                            (lbl == "rt_pool_l0_scratch") ||
                                                            (
                                                                (lbl == "rt_pool_l0_inline_job") ||
                                                                (
                                                                    (lbl == "rt_pool_l1_lock") ||
                                                                    (
                                                                        (lbl == "rt_pool_l1_job") ||
                                                                        (
                                                                            (lbl == "rt_pool_l1_done") ||
                                                                            (
                                                                                (lbl == "rt_pool_l1_helpers") ||
                                                                                (
                                                                                    (lbl == "rt_pool_l1_inline_job") ||
                                                                                    (
                                                                                        (lbl == "rt_pool_fut_lock") ||
                                                                                        (
                                                                                            (lbl == "rt_pool_fut_ring") ||
                                                                                            (
                                                                                                (lbl == "rt_pool_fut_head") ||
                                                                                                (
                                                                                                    (lbl == "rt_pool_fut_tail") ||
                                                                                                    (
                                                                                                        (lbl == "rt_peer_lock") ||
                                                                                                        (
                                                                                                            (lbl == "rt_peer_buckets") ||
                                                                                                            (
                                                                                                                (lbl == "rt_proc_lock") ||
                                                                                                                ((lbl == "rt_proc_generation") || ((lbl == "rt_proc_tab") || (lbl == "rt_pal_futex_table")))
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// O(1) byte-dispatched membership test for runtime .data/.bss globals outside the prefix families of xav-amir-rt-data-lbl-p.
// local
fn xav_amir_rt_data_global_p(lbl: String, c3: i64) -> bool {
    match c3 {
        97 => {
            ((lbl == "rt_arena_stack") || ((lbl == "rt_actor_lock") || (lbl == "rt_actor_buckets")))
        }
        99 => {
            (
                (lbl == "rt_cli_call_args") ||
                (
                    (lbl == "rt_cli_argc") ||
                    (
                        (lbl == "rt_cli_argv") ||
                        (
                            (lbl == "rt_cli_envp") ||
                            (
                                (lbl == "rt_const_roots_head") ||
                                ((lbl == "rt_const_frozen") || ((lbl == "rt_cpend_next") || (lbl == "rt_conn_pend")))
                            )
                        )
                    )
                )
            )
        }
        100 => {
            ((lbl == "rt_dyn_roots_head") || ((lbl == "rt_dead_thr_lock") || (lbl == "rt_dead_thr_head")))
        }
        104 => {
            ((lbl == "rt_hash_seed") || ((lbl == "rt_hs_next") || (lbl == "rt_hs_slots")))
        }
        106 => {
            (lbl == "rt_jit_symtab")
        }
        108 => {
            ((lbl == "rt_listen_fd") || (lbl == "rt_listen_port"))
        }
        109 => {
            (
                (lbl == "rt_mut_roots_head") ||
                (
                    (lbl == "rt_main_stk_limit") ||
                    (
                        (lbl == "rt_multicore_active") ||
                        (
                            (lbl == "rt_mon_fl_lock") ||
                            (
                                (lbl == "rt_mon_freelist") ||
                                (
                                    (lbl == "rt_msg_slab_lock") ||
                                    (
                                        (lbl == "rt_msg_slab_head") ||
                                        ((lbl == "rt_msg_slab_cnt") || ((lbl == "rt_mmap_tab") || (lbl == "rt_media_hw_flags")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        }
        110 => {
            (
                (lbl == "rt_node_id") ||
                ((lbl == "rt_next_local_id") || ((lbl == "rt_nur_rsv_base") || (lbl == "rt_nur_rsv_end")))
            )
        }
        112 => {
            xav_amir_rt_data_global_p_p(lbl)
        }
        114 => {
            ((lbl == "rt_rem_head") || ((lbl == "rt_remote_pend") || (lbl == "rt_rl_stdin_poison")))
        }
        115 => {
            (
                (lbl == "rt_static_roots_start") ||
                (
                    (lbl == "rt_static_roots_end") ||
                    (
                        (lbl == "rt_str_empty") ||
                        (
                            (lbl == "rt_sym_lock") ||
                            (
                                (lbl == "rt_sym_buckets") ||
                                ((lbl == "rt_semi_size") || ((lbl == "rt_shm_generation") || (lbl == "rt_shm_tab")))
                            )
                        )
                    )
                )
            )
        }
        116 => {
            (lbl == "rt_tcp_conn_cnt")
        }
        117 => {
            (
                (lbl == "rt_user_cli_list") ||
                (
                    (lbl == "rt_ux_fd_lock") ||
                    ((lbl == "rt_ux_fd_generation") || ((lbl == "rt_unix_fd_tab") || (lbl == "rt_uring_tab")))
                )
            )
        }
        119 => {
            (lbl == "rt_weak_swept")
        }
        120 => {
            ((lbl == "rt_xf_blk_lock") || ((lbl == "rt_xf_blk_head") || (lbl == "rt_xf_blk_cnt")))
        }
        _ => {
            None
        }
    }
}

/// True when label `lbl` names a runtime data word or static object rather than code, which no direct call or jump may
/// target (its bytes are no instructions): the data tables `rt_d_*` (every `'data` declaration of the AIR runtime), the
/// feature flags `rt_has_*`, the main thread-context saves `rt_sa_*`, the option words `rt_opt_*`, the static builtin
/// closures `rt_clo_*` (but the code routines rt_clo_name and rt_clo_name_in_table) and `rt_acr_clo_*`, the value
/// slots rt_val_t and rt_val_empty_str, and the runtime data globals. Audited by name against src/xa_air_rt*.aln,
/// src/xa_acr_runtime.aln and src/xa_comp_mod*.aln.
// local
fn xav_amir_rt_data_lbl_p(lbl: Val) -> bool {
    if (!(stringp(lbl) && (lbl.len() >= 5) && al_truthy(&(string_eq_at(lbl, 0, "rt_"))))) {
        None
    } else {
        let c3 = al_at(lbl, 3);
        al_or(
            {
                match c3 {
                    97 => {
                        string_eq_at(lbl, 0, "rt_acr_clo_")
                    }
                    99 => {
                        if al_truthy(&(string_eq_at(lbl, 0, "rt_clo_"))) {
                            ((!(lbl == "rt_clo_name")) && (!(lbl == "rt_clo_name_in_table")))
                        } else {
                            None
                        }
                    }
                    100 => {
                        string_eq_at(lbl, 0, "rt_d_")
                    }
                    104 => {
                        string_eq_at(lbl, 0, "rt_has_")
                    }
                    111 => {
                        string_eq_at(lbl, 0, "rt_opt_")
                    }
                    115 => {
                        string_eq_at(lbl, 0, "rt_sa_")
                    }
                    118 => {
                        ((lbl == "rt_val_t") || (lbl == "rt_val_empty_str"))
                    }
                    _ => {
                        None
                    }
                }
            },
            || xav_amir_rt_data_global_p(lbl, c3)
        )
    }
}

/// Scan one MIR instruction list `insts` for D4a privileged ISA opcodes (`227..234`, `237`) with zero helper calls.
// local
fn xav_amir_unpriv_d4a_insts(insts: Val, fn_name: String, idx: i64) -> Option<String> {
    if insts.is_none() {
        None
    } else {
        let ins = head(insts);
        if (pairp(ins) &&
            al_truthy(&({
                let op = head(ins);
                (if al_truthy(&(fixnump(op))) { ((op >= 227) && ((op <= 234) || (op == 237))) } else { None })
            }))) {
            concat(fn_name, "@", idx.to_string(), ": forbidden privileged ISA op in unprivileged AIR-bound MIR: ", head(ins).to_string())
        } else {
            xav_amir_unpriv_d4a_insts(tail(insts), fn_name, al_wrap((idx + 1)))
        }
    }
}

/// Reject any D4a privileged ISA opcode (`227..234`, `237`) across all MIR entries of an unprivileged AIR-bound dump.
pub fn xav_amir_check_unpriv_d4a_fns(mir_fns: Val) -> Option<String> {
    if mir_fns.is_none() {
        None
    } else {
        let fe = head(mir_fns);
        let t4 = if (pairp(fe) && pairp(tail(fe)) && pairp(tail(tail(fe))) && pairp(tail(tail(tail(fe))))) {
            tail(tail(tail(tail(fe))))
        } else {
            None
        };
        let e = if (pairp(t4) && pairp(head(t4))) {
            xav_amir_unpriv_d4a_insts(head(t4), head(fe).to_string(), 0)
        } else {
            None
        };
        if (!e.is_none()) {
            e
        } else {
            xav_amir_check_unpriv_d4a_fns(tail(mir_fns))
        }
    }
}

/// True when x86-64 bounds-option value `bopts` enables linked-image CPU-feature FMA/F16C opcodes (`t` or odd bitmask).
// local
fn xav_bopts_fpx_p(bopts: Val) -> bool {
    if al_eq(bopts, true) {
        true
    } else {
        (if al_truthy(&(fixnump(bopts))) { (!((bopts & 1) == 0)) } else { None })
    }
}

/// True when x86-64 bounds-option value `bopts` enables the narrow Typed Alien-S `l.isa` matrix under `--strict-unpriv`.
// local
fn xav_bopts_priv_p(bopts: Val) -> bool {
    (if al_truthy(&(fixnump(bopts))) { (!((bopts & 2) == 0)) } else { None })
}

/// Validate D4a privileged & entropy x86-64 MIR opcodes `227..237` (rejecting privileged ops under `--strict-unpriv`
/// unless `--allow-priv-isa` is also active).
// local
fn xav_amir_check_d4a_isa(ins: Val, fn_name: String, idx: i64, strict_p: bool, allow_priv: bool, op: i64, alen: i64) -> Option<String> {
    if ((op == 235) || (op == 236)) {
        if ((alen == 2) && al_truthy(&(xav_reg_ok_p(xav_i1(ins))))) {
            None
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid rdrand/rdseed operand in op ", op.to_string())
        }
    } else if (al_truthy(&(strict_p)) && (!al_truthy(&(allow_priv)))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden privileged ISA op under --strict-unpriv: ", op.to_string())
    } else if (!(alen == 1)) {
        concat(fn_name, "@", idx.to_string(), ": unexpected operands on 0-arg op ", op.to_string())
    } else {
        None
    }
}

/// Validate 128-bit lane-selector AVX2 opcodes `257`/`258` and AVX `vcmppd` (`270`, 5-bit predicate `0..31`).
// local
fn xav_amir_check_avx2_lane(ins: Val, fn_name: String, idx: i64, op: i64, alen: i64) -> Option<String> {
    if (op == 257) {
        if ((alen == 5) &&
            al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
            al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
            al_truthy(&(xav_reg_ok_p(xav_i3(ins)))) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            ((xav_i4(ins) == 0) || (xav_i4(ins) == 1))) {
            None
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid vinserti128 operand in op 257")
        }
    } else if (op == 270) {
        if ((alen == 5) &&
            al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
            al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
            al_truthy(&(xav_reg_ok_p(xav_i3(ins)))) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            (xav_i4(ins) >= 0) &&
            (xav_i4(ins) <= 31)) {
            None
        } else {
            concat(fn_name, "@", idx.to_string(), ": invalid vcmppd operand in op 270")
        }
    } else if ((alen == 4) &&
        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
        al_truthy(&(fixnump(xav_i3(ins)))) &&
        ((xav_i3(ins) == 0) || (xav_i3(ins) == 1))) {
        None
    } else {
        concat(fn_name, "@", idx.to_string(), ": invalid vextracti128 operand in op 258")
    }
}

/// Check structure and operand bounds for AIR-emitted x86-64 MIR via O(1) `case op` dispatch.
/// Handles extended opcodes (AIR SIMD 164..176, FSGSBASE 177..178, paddb 179, movdqu-xrip 180, pcmpgtb 181, ror r64 183,
/// minsd/maxsd 184..185, I/O fences 186, scale-1 SIB qword load/store 187/188, tzcnt 189, SIB qword read-modify-write 190, align32 191,
/// SSE SIB movsd/movss 196/197, SIB vector moves 210/211, AVX2 int 249..260; rejects Win64
/// probe 182); label ops route to `xav-amir-check-inst-labels`.
pub fn xav_amir_check_inst_bounds<V>(ins: Val, fn_name: String, idx: i64, local_lbls: HashMap<String, V>, fn_entries: XaiStrSet, code_lbls: XaiStrSet, strict_p: bool, bopts: Val) -> Val {
    if (!pairp(ins)) {
        concat(fn_name, "@", idx.to_string(), ": MIR instruction is not a list")
    } else {
        let op = head(ins);
        let alen = xav_list_len(ins);
        if ((!numberp(op)) ||
            (op < 0) ||
            (op > 272) ||
            (op == 146) ||
            (op == 147) ||
            (op == 149) ||
            (op == 182)) {
            concat(fn_name, "@", idx.to_string(), ": MIR opcode out of range 0..272: ", op.to_string())
        } else {
            match op {
                0 | 5 | 6 | 7 | 8 | 9 | 15 | 16 | 17 | 47 | 180 => {
                    xav_amir_check_inst_labels(ins, fn_name, idx, local_lbls, fn_entries, code_lbls, strict_p, op, alen)
                }
                177 | 178 => {
                    if (!((alen == 2) && al_truthy(&(xav_reg_ok_p(xav_i1(ins)))))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid FSGSBASE reg operand in op ", op.to_string())
                    } else if (op == 177) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden rdgsbase: the GS base is the thread-context pointer")
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": forbidden wrgsbase: the GS base is the thread-context pointer")
                    }
                }
                164 | 165 | 166 | 167 | 168 | 169 | 170 | 173 | 214 | 256 | 259 | 260 | 271 | 272 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid SIMD reg-reg operand in op ", op.to_string())
                    }
                }
                263 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid reg-reg operand in op 263")
                    }
                }
                171 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid vpmovsxdq-ym operand in op 171")
                    }
                }
                215 | 216 | 225 | 226 => {
                    xav_check_fpx_inst(ins, fn_name, idx, op, alen)
                }
                217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 => {
                    xav_check_fpx_inst(ins, fn_name, idx, op, alen)
                }
                172 | 174 | 175 | 176 | 212 | 213 | 249 | 250 | 251 | 252 | 264 | 268 | 269 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid VEX yyy operand in op ", op.to_string())
                    }
                }
                40 | 42 | 44 | 187 | 120 | 246 | 247 => {
                    if (!(((alen == 4) || (alen == 5)) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins)))) &&
                        ((alen == 4) || al_truthy(&(xav_i32_ok_p(xav_i4(ins))))))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid SIB load operand in op ", op.to_string())
                    } else if (xav_i3(ins) == 4) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden rsp (reg 4) as SIB index in op ", op.to_string())
                    } else {
                        None
                    }
                }
                196 | 197 => {
                    if (!((alen == 6) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i4(ins)))) &&
                        al_truthy(&(fixnump(nth(5, ins)))) &&
                        (nth(5, ins) >= 0) &&
                        (nth(5, ins) <= 3))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid SSE SIB load operand in op ", op.to_string())
                    } else if (xav_i3(ins) == 4) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden rsp (reg 4) as SIB index in op ", op.to_string())
                    } else {
                        None
                    }
                }
                210 | 211 => {
                    if (!((alen == 7) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i4(ins)))) &&
                        al_truthy(&(fixnump(xav_i5(ins)))) &&
                        (xav_i5(ins) >= 0) &&
                        (xav_i5(ins) <= 3) &&
                        al_truthy(&(fixnump(nth(6, ins)))) &&
                        (nth(6, ins) >= 0) &&
                        (nth(6, ins) <= 3))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid SIB vector move operand in op ", op.to_string())
                    } else if ((if (op == 211) { xav_i2(ins) } else { xav_i3(ins) }) == 4) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden rsp (reg 4) as SIB index in op ", op.to_string())
                    } else {
                        None
                    }
                }
                41 | 43 | 45 | 188 | 248 => {
                    if (!(((alen == 4) || (alen == 5)) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins)))) &&
                        ((alen == 4) || al_truthy(&(xav_i32_ok_p(xav_i4(ins))))))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid SIB store operand in op ", op.to_string())
                    } else if (xav_i2(ins) == 4) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden rsp (reg 4) as SIB index in op ", op.to_string())
                    } else {
                        None
                    }
                }
                140 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_valid_cc_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid setcc operand in op 140")
                    }
                }
                141 => {
                    if ((alen == 2) && al_truthy(&(xav_reg_ok_p(xav_i1(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid movzx-rb operand in op 141")
                    }
                }
                142 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid mov-mi64 operand in op 142")
                    }
                }
                143 | 245 | 261 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid movsx/movzx-rm operand in op ", op.to_string())
                    }
                }
                144 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid mov-mr16 operand in op 144")
                    }
                }
                145 => {
                    if ((alen == 4) &&
                        al_truthy(&(fixnump(xav_i1(ins)))) &&
                        ((xav_i1(ins) == 8) || (xav_i1(ins) == 16) || (xav_i1(ins) == 32)) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid movsx-rr operand in op 145")
                    }
                }
                148 => {
                    if (!((alen == 6) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins)))) &&
                        al_truthy(&(fixnump(xav_i4(ins)))) &&
                        (xav_i4(ins) >= 0) &&
                        (xav_i4(ins) <= 3) &&
                        al_truthy(&(xav_i32_ok_p(xav_i5(ins)))))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid lea-sib operand in op 148")
                    } else if (xav_i3(ins) == 4) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden rsp (reg 4) as lea-sib index in op 148")
                    } else {
                        None
                    }
                }
                150 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_i32_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid mov-gsi64 operand in op 150")
                    }
                }
                151 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid movdqu-mx operand in op 151")
                    }
                }
                152 | 153 | 154 | 156 | 158 | 159 | 160 | 179 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 240 | 241 | 242 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid SSE/SHA-NI reg-reg operand in op ", op.to_string())
                    }
                }
                155 | 157 | 239 | 253 | 254 | 255 | 262 | 265 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(fixnump(xav_i3(ins)))) &&
                        (xav_i3(ins) >= 0) &&
                        (xav_i3(ins) <= 255)) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid SSE/SSSE3 xxi imm8 operand in op ", op.to_string())
                    }
                }
                257 | 258 | 270 => {
                    xav_amir_check_avx2_lane(ins, fn_name, idx, op, alen)
                }
                161 | 162 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid scalar FMA operands")
                    }
                }
                163 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid xor-rr32 operands")
                    }
                }
                53 => {
                    if al_truthy(&(strict_p)) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden raw syscall under --strict-unpriv")
                    } else {
                        xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
                    }
                }
                227 | 228 | 229 | 230 | 231 | 232 | 233 | 234 | 235 | 236 | 237 => {
                    xav_amir_check_d4a_isa(ins, fn_name, idx, strict_p, xav_bopts_priv_p(bopts), op, alen)
                }
                183 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(fixnump(xav_i2(ins)))) &&
                        (xav_i2(ins) >= 0) &&
                        (xav_i2(ins) <= 63)) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": rotate immediate out of 0..63 in op 183")
                    }
                }
                186 => {
                    if ((alen == 2) && al_truthy(&(fixnump(xav_i1(ins)))) && (xav_i1(ins) >= 0) && (xav_i1(ins) <= 2)) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": fence kind out of 0..2 in op 186")
                    }
                }
                190 => {
                    if (!((alen == 6) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i4(ins)))) &&
                        al_truthy(&(fixnump(xav_i5(ins)))) &&
                        (xav_i5(ins) >= 23) &&
                        (xav_i5(ins) <= 27))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid SIB read-modify-write operand in op 190")
                    } else if (xav_i2(ins) == 4) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden rsp (reg 4) as SIB index in op 190")
                    } else {
                        None
                    }
                }
                191 | 267 => {
                    if ((alen == 1) ||
                        ((alen == 2) &&
                            al_truthy(&(fixnump(xav_i1(ins)))) &&
                            (xav_i1(ins) >= 0) &&
                            (xav_i1(ins) <= (if (op == 267) { 63 } else { 31 })))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid align operand in op ", op.to_string())
                    }
                }
                189 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid tzcnt-rr operands")
                    }
                }
                207 | 238 => {
                    if ((alen == 2) && al_truthy(&(xav_reg_ok_p(xav_i1(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid unary reg operand in op ", op.to_string())
                    }
                }
                266 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid add32-ri operands")
                    }
                }
                _ => {
                    xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
                }
            }
        }
    }
}

/// Label, branch-target and rip-relative checks of xav-amir-check-inst-bounds via O(1) `case op` dispatch.
// local
fn xav_amir_check_inst_labels<V>(ins: Vec<Val>, fn_name: String, idx: i64, local_lbls: HashMap<String, V>, fn_entries: XaiStrSet, code_lbls: XaiStrSet, strict_p: bool, op: Val, alen: i64) -> Val {
    match op {
        0 => {
            if ((alen == 2) && al_truthy(&(xav_amir_rt_reserved_lbl_p(xav_i1(ins))))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden label definition in a runtime-reserved namespace: ", xav_i1(ins).to_string())
            } else if ((alen == 2) &&
                stringp(xav_i1(ins)) &&
                (!(al_truthy(&(string_eq_at(xav_i1(ins), 0, "rt_"))))) &&
                (!(al_truthy(&(xav_amir_text_lbl_ok_p(xav_i1(ins), (idx == 0))))))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden label definition outside the user code namespaces: ", xav_i1(ins).to_string())
            } else {
                xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
            }
        }
        5 | 6 => {
            if ((alen == 3) &&
                al_truthy(&(xav_valid_cc_p(xav_i1(ins)))) &&
                al_truthy(&(xav_lbl_operand_ok_p(xav_i2(ins)))) &&
                (!local_lbls.contains_key(xav_lbl_key(xav_i2(ins)))) &&
                fn_entries.contains_key(xav_lbl_key(xav_i2(ins)))) {
                None
            } else if ((alen == 3) && stringp(xav_i2(ins))) {
                let tgt = xav_i2(ins);
                if al_truthy(&(string_eq_at(tgt, 0, "rt_"))) {
                    if (tgt == "rt_x64_wr_slow") {
                        concat(fn_name, "@", idx.to_string(), ": forbidden conditional branch to call-only runtime leaf: ", tgt)
                    } else if (!(al_truthy(&(if al_truthy(&(strict_p)) {
                        xav_amir_rt_strict_unpriv_p(tgt)
                    } else {
                        xav_amir_rt_callable_p(tgt)
                    })))) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden conditional branch to non-user-callable runtime routine: ", tgt)
                    } else {
                        xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
                    }
                } else if (al_truthy(&(strict_p)) && al_truthy(&(xav_amir_strict_cross_unit_lbl_p(tgt, fn_entries)))) {
                    concat(fn_name, "@", idx.to_string(), ": forbidden cross-unit conditional branch under --strict-unpriv: ", tgt)
                } else {
                    xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
                }
            } else {
                xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
            }
        }
        7 | 8 | 9 => {
            if ((alen == 2) && stringp(xav_i1(ins))) {
                let tgt = xav_i1(ins);
                if al_truthy(&(string_eq_at(tgt, 0, "rt_"))) {
                    if al_truthy(&(xav_amir_internal_unwind_p(tgt))) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden branch/call to internal runtime unwind trampoline: ", tgt)
                    } else if al_truthy(&(xav_amir_rt_data_lbl_p(tgt))) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden branch/call to a runtime data label: ", tgt)
                    } else if ((!(op == 9)) && (tgt == "rt_x64_wr_slow")) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden tail jump to call-only runtime leaf: ", tgt)
                    } else if (!al_truthy(&(xav_amir_rt_callable_fast_p(tgt)))) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden branch/call to non-user-callable runtime routine: ", tgt)
                    } else if (al_truthy(&(strict_p)) && (!al_truthy(&(xav_amir_rt_strict_unpriv_fast_p(tgt))))) {
                        concat(fn_name, "@", idx.to_string(), ": forbidden effectful runtime routine under --strict-unpriv: ", tgt)
                    } else {
                        xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
                    }
                } else if (al_truthy(&(strict_p)) && al_truthy(&(xav_amir_strict_cross_unit_lbl_p(tgt, fn_entries)))) {
                    concat(fn_name, "@", idx.to_string(), ": forbidden cross-unit call/jump under --strict-unpriv: ", tgt)
                } else {
                    xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
                }
            } else {
                xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
            }
        }
        15 => {
            if (!((alen == 3) &&
                al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                al_truthy(&(xav_lbl_operand_ok_p(xav_i2(ins)))))) {
                concat(fn_name, "@", idx.to_string(), ": invalid rip-load operand in op 15")
            } else if al_truthy(&(xav_amir_forbid_lrip_p(xav_i2(ins), local_lbls))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden lea-rip of trap/unwind/non-local label: ", xav_i2(ins).to_string())
            } else if al_truthy(&(xav_amir_foreign_code_lbl_p(xav_i2(ins), local_lbls, fn_entries, code_lbls))) {
                concat(fn_name, "@", idx.to_string(), ": rip-relative reference to another function's internal code label: ", xav_i2(ins).to_string())
            } else if (!(al_truthy(&(xav_amir_lrip_lbl_ok_p(xav_i2(ins), local_lbls, fn_entries, code_lbls))))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden lea-rip of a label outside the user code and static data namespaces: ", xav_i2(ins).to_string())
            } else if (al_truthy(&(strict_p)) && (!al_truthy(&(xav_amir_clo_strict_unpriv_p(xav_i2(ins)))))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden lea-rip of effectful builtin closure under --strict-unpriv: ", xav_i2(ins).to_string())
            } else if (al_truthy(&(strict_p)) &&
                al_truthy(&(xav_amir_strict_cross_unit_lbl_p(xav_i2(ins), fn_entries)))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden cross-unit lea-rip under --strict-unpriv: ", xav_i2(ins).to_string())
            } else {
                None
            }
        }
        16 => {
            if ((alen == 3) &&
                al_truthy(&(xav_amir_foreign_code_lbl_p(xav_i2(ins), local_lbls, fn_entries, code_lbls)))) {
                concat(fn_name, "@", idx.to_string(), ": rip-relative reference to another function's internal code label: ", xav_i2(ins).to_string())
            } else if ((alen == 3) &&
                (!(al_truthy(&(xav_amir_rrip_val_lbl_p(xav_i2(ins), code_lbls))))) &&
                (!(al_truthy(&(xav_amir_rrip_raw_lbl_p(xav_i2(ins), code_lbls)))))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden mov-rrip of a label that is no value slot, flag or counter: ", xav_i2(ins).to_string())
            } else if (al_truthy(&(strict_p)) &&
                (alen == 3) &&
                al_truthy(&(xav_amir_strict_cross_unit_lbl_p(xav_i2(ins), fn_entries)))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden cross-unit mov-rrip under --strict-unpriv: ", xav_i2(ins).to_string())
            } else {
                xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
            }
        }
        17 => {
            if ((alen == 3) &&
                al_truthy(&(xav_amir_foreign_code_lbl_p(xav_i1(ins), local_lbls, fn_entries, code_lbls)))) {
                concat(fn_name, "@", idx.to_string(), ": rip-relative reference to another function's internal code label: ", xav_i1(ins).to_string())
            } else if ((alen == 3) && (!(stringp(xav_i1(ins)) && al_truthy(&(string_eq_at(xav_i1(ins), 0, "xpc_")))))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden mov-ripr to a label that is no profiling counter: ", xav_i1(ins).to_string())
            } else {
                xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
            }
        }
        47 => {
            if ((alen == 2) &&
                al_truthy(&(xav_lbl_operand_ok_p(xav_i1(ins)))) &&
                (al_truthy(&({
                        let k = xav_lbl_key(xav_i1(ins));
                        (code_lbls.contains_key(k) && (!fn_entries.contains_key(k)))
                    })) ||
                    (stringp(xav_i1(ins)) && al_truthy(&(xav_amir_user_ns_p(xav_i1(ins), "xjtbl_")))) ||
                    al_truthy(&(xav_amir_forbid_lrip_p(xav_i1(ins), local_lbls))) ||
                    (!(al_truthy(&(xav_amir_lrip_lbl_ok_p(xav_i1(ins), local_lbls, fn_entries, code_lbls))))) ||
                    (al_truthy(&(strict_p)) && (!al_truthy(&(xav_amir_clo_strict_unpriv_p(xav_i1(ins)))))) ||
                    (al_truthy(&(strict_p)) &&
                        al_truthy(&(xav_amir_strict_cross_unit_lbl_p(xav_i1(ins), fn_entries)))))) {
                concat(fn_name, "@", idx.to_string(), ": quad-label data word names a non-entry code label or forbidden runtime label: ", xav_i1(ins).to_string())
            } else {
                xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
            }
        }
        180 => {
            if (!((alen == 3) &&
                al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                al_truthy(&(xav_lbl_operand_ok_p(xav_i2(ins)))))) {
                concat(fn_name, "@", idx.to_string(), ": invalid movdqu-xrip operand in op 180")
            } else if (!(al_truthy(&(xav_amir_static_obj_lbl_p(xav_i2(ins), code_lbls))))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden movdqu-xrip of a non-static-data label: ", xav_i2(ins).to_string())
            } else if (al_truthy(&(strict_p)) &&
                al_truthy(&(xav_amir_strict_cross_unit_lbl_p(xav_i2(ins), fn_entries)))) {
                concat(fn_name, "@", idx.to_string(), ": forbidden cross-unit movdqu-xrip under --strict-unpriv: ", xav_i2(ins).to_string())
            } else {
                None
            }
        }
        _ => {
            xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
        }
    }
}

/// Validate register indices, immediates, and jump/call targets for every lowered x86-64 MIR instruction in a function.
pub fn xav_amir_check_bounds_loop<V>(insts: Vec<Val>, idx: i64, fn_name: String, local_lbls: HashMap<String, V>, fn_entries: XaiStrSet, code_lbls: XaiStrSet, strict_p: bool, bopts: Val) -> Val {
    if insts.is_none() {
        None
    } else {
        let e = xav_amir_check_inst_bounds(head(insts), fn_name, idx, local_lbls, fn_entries, code_lbls, strict_p, bopts);
        if (!e.is_none()) {
            e
        } else {
            xav_amir_check_bounds_loop(tail(insts), al_wrap((idx + 1)), fn_name, local_lbls, fn_entries, code_lbls, strict_p, bopts)
        }
    }
}

/// True when `insts` contains any FMA3/F16C/SSE4.1/AVX-512VL+DQ opcode (`215`, `216`, `225`, `226`, `262`, `264`, `265`) requiring CPU feature guard proof.
// local
fn xav_amir_has_fpx_op_p(insts: Vec<Val>) -> bool {
    if insts.is_none() {
        None
    } else if al_truthy(&({
        let op = head(head(insts));
        (
            (op == 215) ||
            ((op == 216) || ((op == 225) || ((op == 226) || ((op == 262) || ((op == 264) || (op == 265))))))
        )
    })) {
        true
    } else {
        xav_amir_has_fpx_op_p(tail(insts))
    }
}

/// Read GPR `r`'s 3-bit feature-flag tag (`0` none, `1` `rt_has_avx2_fma`, `2` `rt_has_f16c`, `3` `rt_has_sse41`, `4` `rt_has_avx512vl_dq`) from packed mask `rm`.
// local
fn xav_fpx_rm_get(rm: i64, r: i64) -> i64 {
    ((rm >> (al_wrap((r * 3)) & 63)) & 7)
}

/// Set GPR `r`'s 3-bit feature-flag tag in packed mask `rm` to `v` (`0..4`).
// local
fn xav_fpx_rm_set(rm: i64, r: i64, v: i64) -> i64 {
    let sh = al_wrap((r * 3));
    ((rm & (al_wrap((7 << (sh & 63))) ^ 281474976710655)) | al_wrap((v << (sh & 63))))
}

/// Clear every GPR in `wmask` from packed 32-bit feature-flag register map `rm`.
// local
fn xav_fpx_rm_clr_mask(rm: i64, wmask: i64, r: i64) -> i64 {
    if ((rm == 0) || (wmask == 0) || (r >= 16)) {
        rm
    } else if ((wmask & 1) == 0) {
        xav_fpx_rm_clr_mask(rm, (wmask >> 1), al_wrap((r + 1)))
    } else {
        xav_fpx_rm_clr_mask(xav_fpx_rm_set(rm, r, 0), (wmask >> 1), al_wrap((r + 1)))
    }
}

/// Pointwise intersection of two packed feature-flag register maps `ra` and `rb`.
// local
fn xav_fpx_rm_meet(ra: i64, rb: i64, r: i64, acc: i64) -> i64 {
    if ((ra == 0) || (rb == 0) || (r >= 16)) {
        acc
    } else {
        let va = xav_fpx_rm_get(ra, r);
        let vb = xav_fpx_rm_get(rb, r);
        xav_fpx_rm_meet(ra, rb, al_wrap((r + 1)), (if ((va > 0) && (va == vb)) { xav_fpx_rm_set(acc, r, va) } else { acc }))
    }
}

/// Intersect two `[rbp+disp] -> flag-id` spill-slot maps at a CFG merge point.
// local
fn xav_fpx_sm_meet(a: HashMap<Val, Val>, b: HashMap<Val, Val>, ks: Vec<Val>, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let va = a.get(k);
        let vb = b.get(k);
        xav_fpx_sm_meet(a, b, tail(ks), (if ((!va.is_none()) && (va == vb)) { map_put(acc, k, va) } else { acc }))
    }
}

/// Drop every 8-byte spill slot in `sm` overlapping `[wdisp, wdisp + 8)`.
// local
fn xav_fpx_sm_kill(sm: HashMap<Val, Val>, ks: Vec<Val>, wdisp: i64, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        acc
    } else {
        let d = head(ks);
        xav_fpx_sm_kill(sm, tail(ks), wdisp, if ((d < al_wrap((wdisp + 8))) && (al_wrap((d + 8)) > wdisp)) {
            acc
        } else {
            map_put(acc, d, sm.get(d))
        })
    }
}

/// True when MIR opcode `op` never modifies EFLAGS on x86-64.
// local
fn xav_fpx_keep_flags_p(op: i64) -> bool {
    match op {
        0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 14 | 15 | 16 | 17 | 18 | 19 | 79 | 80 | 142 => {
            true
        }
        _ => {
            None
        }
    }
}

/// True when MIR opcode `op` writes no stack memory (safe to preserve `[rbp+disp]` spill-slot facts).
// local
fn xav_fpx_keep_sm_p(op: i64) -> bool {
    match op {
        0 | 1 | 2 | 4 | 5 | 6 | 7 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 76 | 79 | 80 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 93 | 94 | 95 | 97 | 140 | 141 | 163 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 249 | 250 | 251 | 252 | 253 | 254 | 255 | 256 | 257 | 258 | 259 | 260 | 262 | 263 | 264 | 265 | 266 | 268 | 269 | 270 | 271 | 272 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Sound abstract step of MIR feature-guard state `#(gm rm sm cc)` across one x86-64 MIR instruction `ins`.
// local
fn xav_amir_fpx_step(st: Vec<Val>, ins: Vec<Val>) -> Vec<Val> {
    let op = head(ins);
    let gm = al_at(st, 0);
    let rm = al_at(st, 1);
    let sm = al_at(st, 2);
    let cc = al_at(st, 3);
    match op {
        0 => {
            st
        }
        16 => {
            let d = xav_i1(ins);
            let lbl = xav_i2(ins);
            let fid = (if (lbl == "rt_has_avx2_fma") { 1 } else { (if (lbl == "rt_has_f16c") { 2 } else { (if (lbl == "rt_has_sse41") { 3 } else { (if (lbl == "rt_has_avx512vl_dq") { 4 } else { 0 }) }) }) });
            let sm1 = (if ((d == 4) || (d == 5)) { HashMap::new() } else { sm });
            vec![gm, xav_fpx_rm_set(rm, d, fid), sm1, cc]
        }
        1 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            let sm1 = (if ((d == 4) || (d == 5)) { HashMap::new() } else { sm });
            vec![gm, xav_fpx_rm_set(rm, d, xav_fpx_rm_get(rm, s)), sm1, cc]
        }
        3 => {
            let b = xav_i1(ins);
            let disp = xav_i2(ins);
            let s = xav_i3(ins);
            if ((b == 5) && al_truthy(&(fixnump(disp)))) {
                let v = xav_fpx_rm_get(rm, s);
                let sm0 = (if (sm.len() == 0) { sm } else { xav_fpx_sm_kill(sm, map_keys(sm), disp, HashMap::new()) });
                vec![gm, rm, (if (v > 0) { map_put(sm0, disp, v) } else { sm0 }), cc]
            } else {
                vec![gm, rm, HashMap::new(), cc]
            }
        }
        2 => {
            let d = xav_i1(ins);
            let b = xav_i2(ins);
            let disp = xav_i3(ins);
            let v = (if ((b == 5) && al_truthy(&(fixnump(disp)))) { al_map_get_or(sm, disp, 0) } else { 0 });
            let sm1 = (if ((d == 4) || (d == 5)) { HashMap::new() } else { sm });
            vec![gm, xav_fpx_rm_set(rm, d, v), sm1, cc]
        }
        28 => {
            let r1 = xav_i1(ins);
            let r2 = xav_i2(ins);
            vec![gm, rm, sm, (if (r1 == r2) { xav_fpx_rm_get(rm, r1) } else { 0 })]
        }
        10 => {
            vec![gm, rm, sm, (if (xav_i2(ins) == 0) { xav_fpx_rm_get(rm, xav_i1(ins)) } else { 0 })]
        }
        9 | 59 => {
            vec![gm, 0, HashMap::new(), 0]
        }
        _ => {
            let (_rm, wmask, _xr, _xw) = xav_amir_rw_masks(ins);
            let rm1 = xav_fpx_rm_clr_mask(rm, wmask, 0);
            let sm1 = (if (((wmask & 48) == 0) && al_truthy(&(xav_fpx_keep_sm_p(op)))) { sm } else { HashMap::new() });
            let cc1 = (if al_truthy(&(xav_fpx_keep_flags_p(op))) { cc } else { 0 });
            vec![gm, rm1, sm1, cc1]
        }
    }
}

/// Meet two MIR feature-guard states `#(gm rm sm cc)` and propagate to instruction index `dst`.
// local
fn xav_amir_fpx_prop(dst: i64, st: Vec<Val>, states: Vec<Val>, wl: Vec<Val>) -> (Vec<Val>, Vec<Val>) {
    if ((dst < 0) || (dst >= states.len())) {
        cons(states, wl)
    } else {
        let cur = al_at(states, dst);
        if cur.is_none() {
            cons(vec_set(states, dst, st), cons(dst, wl))
        } else {
            let gm = (al_at(cur, 0) & al_at(st, 0));
            let rm = xav_fpx_rm_meet(al_at(cur, 1), al_at(st, 1), 0, 0);
            let sm = if (((al_at(cur, 2)).len() == 0) || ((al_at(st, 2)).len() == 0)) {
                HashMap::new()
            } else {
                xav_fpx_sm_meet(al_at(cur, 2), al_at(st, 2), map_keys(al_at(cur, 2)), HashMap::new())
            };
            let cc = (if (al_at(cur, 3) == al_at(st, 3)) { al_at(cur, 3) } else { 0 });
            let jn = vec![gm, rm, sm, cc];
            if (jn == cur) {
                cons(states, wl)
            } else {
                cons(vec_set(states, dst, jn), cons(dst, wl))
            }
        }
    }
}

/// Propagate `st` to every target index in `tgts`, returning `(states1 . wl1)`.
// local
fn xav_amir_fpx_prop_list(tgts: Vec<Val>, st: Vec<Val>, states: Vec<Val>, wl: Vec<Val>) -> (Vec<Val>, Vec<Val>) {
    if tgts.is_none() {
        cons(states, wl)
    } else {
        let r = xav_amir_fpx_prop(head(tgts), st, states, wl);
        xav_amir_fpx_prop_list(tail(tgts), st, head(r), tail(r))
    }
}

/// Collect instruction indices of all jump-table targets listed in `jtbls`.
// local
fn xav_amir_fpx_jtbl_idxs(jtbls: Val, l2i: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(jtbls)) {
        acc
    } else {
        let jt = head(jtbls);
        xav_amir_fpx_jtbl_idxs(tail(jtbls), l2i, (if pairp(jt) { xav_amir_fpx_jtbl_lbls(tail(jt), l2i, acc) } else { acc }))
    }
}

/// Append resolved local indices for one jump table's target label list `lbls`.
// local
fn xav_amir_fpx_jtbl_lbls(lbls: Val, l2i: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(lbls)) {
        acc
    } else {
        let k = xav_lbl_key(head(lbls));
        xav_amir_fpx_jtbl_lbls(tail(lbls), l2i, (if l2i.contains_key(k) { cons(l2i.get(k), acc) } else { acc }))
    }
}

/// Build label->index map `l2i` over instruction vector `iv[i..n)`.
// local
fn xav_amir_fpx_index_lbls(iv: Vec<Val>, i: i64, n: i64, l2i: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        l2i
    } else {
        let ins = al_at(iv, i);
        xav_amir_fpx_index_lbls(iv, al_wrap((i + 1)), n, (if (head(ins) == 0) { map_put(l2i, xav_lbl_key(xav_i1(ins)), i) } else { l2i }))
    }
}

/// Collect local label indices whose address is taken via `(15 r lbl)` (conservative extra entries, e.g. catch handlers).
// local
fn xav_amir_fpx_extra_entries(iv: Vec<Val>, i: i64, n: i64, l2i: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        acc
    } else {
        let ins = al_at(iv, i);
        if (head(ins) == 15) {
            let k = xav_lbl_key(xav_i2(ins));
            xav_amir_fpx_extra_entries(iv, al_wrap((i + 1)), n, l2i, (if l2i.contains_key(k) { cons(l2i.get(k), acc) } else { acc }))
        } else {
            xav_amir_fpx_extra_entries(iv, al_wrap((i + 1)), n, l2i, acc)
        }
    }
}

/// Fixed-point forward MUST-analysis computing proven CPU-feature guard masks `(rt_has_avx2_fma=1, rt_has_f16c=2)`.
// local
fn xav_amir_fpx_wl(wl: Vec<Val>, iv: Vec<Val>, n: i64, l2i: HashMap<Val, Val>, jt_idxs: Vec<Val>, states: Vec<Val>) -> Vec<Val> {
    if wl.is_none() {
        states
    } else {
        let i = head(wl);
        let rem = tail(wl);
        let st = al_at(states, i);
        let ins = al_at(iv, i);
        let op = head(ins);
        let st1 = xav_amir_fpx_step(st, ins);
        let cc0 = al_at(st, 3);
        if (op == 21) {
            xav_amir_fpx_wl(rem, iv, n, l2i, jt_idxs, states)
        } else if (op == 7) {
            let k = xav_lbl_key(xav_i1(ins));
            let r = if l2i.contains_key(k) {
                xav_amir_fpx_prop(l2i.get(k), st1, states, rem)
            } else {
                cons(states, rem)
            };
            xav_amir_fpx_wl(tail(r), iv, n, l2i, jt_idxs, head(r))
        } else if ((op == 8) || (op == 60)) {
            let r = xav_amir_fpx_prop_list(jt_idxs, st1, states, rem);
            xav_amir_fpx_wl(tail(r), iv, n, l2i, jt_idxs, head(r))
        } else if ((op == 5) || (op == 6)) {
            let ccs = xav_i1(ins);
            let k = xav_lbl_key(xav_i2(ins));
            let gbit = (if (cc0 > 0) { al_wrap((1 << (al_wrap((cc0 - 1)) & 63))) } else { 0 });
            let st_t = if ((ccs == "ne") && (gbit > 0)) {
                vec![(al_at(st1, 0) | gbit), al_at(st1, 1), al_at(st1, 2), 0]
            } else {
                st1
            };
            let st_f = if ((ccs == "e") && (gbit > 0)) {
                vec![(al_at(st1, 0) | gbit), al_at(st1, 1), al_at(st1, 2), 0]
            } else {
                st1
            };
            let r1 = xav_amir_fpx_prop(al_wrap((i + 1)), st_f, states, rem);
            let r2 = (if l2i.contains_key(k) { xav_amir_fpx_prop(l2i.get(k), st_t, head(r1), tail(r1)) } else { r1 });
            xav_amir_fpx_wl(tail(r2), iv, n, l2i, jt_idxs, head(r2))
        } else if ((op == 9) && al_truthy(&(xav_trap_label_p(xav_i1(ins))))) {
            xav_amir_fpx_wl(rem, iv, n, l2i, jt_idxs, states)
        } else {
            let r = xav_amir_fpx_prop(al_wrap((i + 1)), st1, states, rem);
            xav_amir_fpx_wl(tail(r), iv, n, l2i, jt_idxs, head(r))
        }
    }
}

/// Scan `iv[i..n)` verifying that every `215/216` (FMA3), `225/226` (F16C), `262` (SSE4.1), and `264/265` (AVX-512VL+DQ) instruction is dominated by its flag guard.
// local
fn xav_amir_fpx_check_sites(iv: Vec<Val>, states: Vec<Val>, i: i64, n: i64, fn_name: String) -> Option<String> {
    if (i >= n) {
        None
    } else {
        let op = head(al_at(iv, i));
        let need = (if ((op == 215) || (op == 216)) { 1 } else { (if ((op == 225) || (op == 226)) { 2 } else { (if (op == 262) { 4 } else { (if ((op == 264) || (op == 265)) { 8 } else { 0 }) }) }) });
        if (need == 0) {
            xav_amir_fpx_check_sites(iv, states, al_wrap((i + 1)), n, fn_name)
        } else {
            let st = al_at(states, i);
            let gm = (if st.is_none() { 0 } else { al_at(st, 0) });
            if (!((gm & need) == 0)) {
                xav_amir_fpx_check_sites(iv, states, al_wrap((i + 1)), n, fn_name)
            } else {
                concat(fn_name, "@", i.to_string(), ": numeric SIMD opcode ", op.to_string(), " requires proven ", (if (need == 1) { "rt_has_avx2_fma" } else { (if (need == 2) { "rt_has_f16c" } else { (if (need == 4) { "rt_has_sse41" } else { "rt_has_avx512vl_dq" }) }) }), " guard or byte-grounded CPU feature evidence")
            }
        }
    }
}

/// Fill vector `v` from list `xs` starting at index `i`.
// local
// !unique: v: (!vec any)
fn xav_amir_fpx_l2v(xs: Vec<Val>, v: Vec<Val>, i: i64) -> Vec<Val> {
    if xs.is_none() {
        v
    } else {
        xav_amir_fpx_l2v(tail(xs), map_put(v, i, head(xs)), al_wrap((i + 1)))
    }
}

/// Verify MIR-level CPU feature guards for FMA3 (`215`/`216`) and F16C (`225`/`226`) ops when `--image` is not active.
pub fn xav_amir_fpx_guard_err(insts: Vec<Val>, fn_name: String, jtbls: Val) -> Option<String> {
    if (!al_truthy(&(xav_amir_has_fpx_op_p(insts)))) {
        None
    } else {
        let n = xav_list_len(insts);
        let iv = xav_amir_fpx_l2v(insts, vec![None; (n) as usize], 0);
        let l2i = xav_amir_fpx_index_lbls(iv, 0, n, HashMap::new());
        let jt_idxs = xav_amir_fpx_jtbl_idxs(jtbls, l2i, None);
        let seeds = cons(0, xav_amir_fpx_extra_entries(iv, 0, n, l2i, None));
        let r0 = xav_amir_fpx_prop_list(seeds, vec![0, 0, HashMap::new(), 0], vec![None; (n) as usize], None);
        let states = xav_amir_fpx_wl(tail(r0), iv, n, l2i, jt_idxs, head(r0));
        xav_amir_fpx_check_sites(iv, states, 0, n, fn_name)
    }
}

/// RW masks extending xav-inst-rw-masks for R5 opcodes 140..150 with direct O(1) handling of the top hot MIR opcodes
/// (avoiding a second dispatch into xav-inst-rw-masks on ~90% of instructions).
pub fn xav_amir_rw_masks(ins: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 5 | 6 | 7 | 8 | 9 | 20 | 21 | 75 | 150 | 186 | 191 | 267 => {
            (0, 0, 0, 0)
        }
        1 | 2 | 14 => {
            (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
        }
        3 => {
            ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), 0, 0, 0)
        }
        4 | 15 | 16 | 19 | 70 => {
            (0, xav_bitm(xav_i1(ins)), 0, 0)
        }
        10 | 13 | 18 | 142 => {
            (xav_bitm(xav_i1(ins)), 0, 0, 0)
        }
        11 | 12 | 31 | 32 | 33 | 34 | 35 | 36 | 266 => {
            let b = xav_bitm(xav_i1(ins));
            (b, b, 0, 0)
        }
        22 | 28 | 263 => {
            ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), 0, 0, 0)
        }
        140 => {
            let b = xav_bitm(xav_i2(ins));
            (b, b, 0, 0)
        }
        141 => {
            let b = xav_bitm(xav_i1(ins));
            (b, b, 0, 0)
        }
        143 | 245 | 261 => {
            (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
        }
        144 => {
            ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), 0, 0, 0)
        }
        145 => {
            (xav_bitm(xav_i3(ins)), xav_bitm(xav_i2(ins)), 0, 0)
        }
        148 => {
            ((xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)), 0, 0)
        }
        _ => {
            xav_inst_rw_masks(ins)
        }
    }
}

/// Memory access classification extending xav-mem-access-info for R5 opcodes 142..144 with direct hot-op fast paths.
pub fn xav_amir_mem_info(ins: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 1 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 18 | 19 | 20 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 266 | 267 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 70 | 71 | 75 | 76 | 77 | 140 | 141 | 145 | 148 | 150 | 163 | 186 | 191 => {
            (0, 0, 0, 0)
        }
        2 => {
            (1, xav_i2(ins), xav_i3(ins), 8)
        }
        3 | 142 => {
            (3, xav_i1(ins), xav_i2(ins), 8)
        }
        143 | 245 => {
            (1, xav_i2(ins), xav_i3(ins), 2)
        }
        144 => {
            (4, xav_i1(ins), xav_i2(ins), 2)
        }
        _ => {
            xav_mem_access_info(ins)
        }
    }
}

/// AIR MIR abstract state (14-element flat vector for O(1) indexed access):
///   0: rsp           (int <= 0, multiple of 8)
///   1: nslots        (int >= 0 from prologue push-i)
///   2: flags         (bit 0=framed, 1=has-pushi, 2=rbp-saved, 3=rbx-saved, 4=r14-saved, 5=r15-saved,
///                     6=rbx-dirty, 7=r14-dirty, 8=r15-dirty, 9=in-gc-pro, 10=running-count frame: prologue
///                     header below meta-ngc, count stores (142 rbp -8 c) before safepoints, see xa-be-x64-gcd;
///                     11=r9-catch-ptr: r9 holds a checked non-null catch-frame pointer from gs:[208];
///                     12=mv-marker-ok: gs:[224]==rsp proven; 13=r11-mv-cnt: r11==gs:[216] while bit 12 set;
///                     14=mv-regs-clean: rdx/rcx/r8 untouched since user call or catch-handler entry)
///   3: alloc-mask    (16-bit mask of GPRs holding fresh heap ptrs from r12/rt_alloc or r12+8k)
///   4: r12-bump      (16-bit mask of GPRs holding r12+8k / alloc+8k)
///   5: vk            (32-bit packed value-kind: 0=uninit, 1=tagged, 2=raw, 3=any)
///   6: raw-slots     (packed rbp-off -> t|'alloc|'nfx|'nfx-nil|'fx|'uninit|'clob|'adr slot tags, xav-rs-get / xav-rs-put)
///   7: saved-offs    (nil when empty, or 5-element i64 vec [o3 o12 o13 o14 o15], 0 = absent)
///   8: aux           (60-bit packed provenance masks: bits 0..15 = hdr-mask, bits 16..31 = fx-mask, bits 32..47 = untag-mask,
///                     bits 48..59 = dec-mask of rax..r11, xav-amir-dec-has-p)
///   9: nfx           (60-bit packed word: bits 0..15 MAY non-fixnum GPR mask [fxor], bits 16..31 MUST constant-7 GPR
///                     mask `nilm` [fxand], bits 32..59 MUST constant-7 frame-slot mask `nilsm` [-16..-232] [fxand])
///  10: fp-map        (HAMT map of GPR -> entry_rsp-relative i64 offset or 'raw for rbp/rsp-derived pointer copies;
///                     keys 16..31 hold the catch-record provenance of GPR key-16, see xav-fpm-tc-kind; keys 32..34
///                     the catch-chain facts, xav-fpm-drop-catch-facts; key 35 the catch stack, xav-amir-cstack-step;
///                     keys 36 and 37 the local-code-label and exact-label-address GPR masks, xav-amir-llbl-step;
///                     keys 38 and 39 no-heap-regs metadata/state, key 40 the function's allocated but unwritten stack
///                     bytes, xav-fpm-us; never holds ubnds or slot-13 `cd`/R2-03 fields)
///  11: ubnds         (HAMT map of GPR 0..15 -> exclusive unsigned upper bound u > 0)
///  12: um            (16-bit bitmask of GPRs present in ubnds)
///  13: cd            (57-bit packed call-clobber & R2-03 word, kept out of fp-map so P3's empty-fpm fast paths survive:
///                     bits 0..15 call-clobbered dead GPR mask, 16..19 multi-value publication word `count | 8*bad`,
///                     bit 20 sticky 'clob-spill marker, bits 21..36 R2-03 extra address-provenance GPR mask (`adr`),
///                     bits 37..52 known non-nil non-fixnum GPR mask (`ptr60`), bit 53 sticky XMM taint (`k57`),
///                     bit 54 sticky `xpc_*` counter taint (`k58`), bit 55 sticky writable-TC-word taint (`k59`),
///                     bit 56 function-constant `need-ptr60` gate enabling `ptr60` / `'nfx-nil` refinement)
///  14..17: cfa, cfb, cfm, cfe (closure CFI provenance, closure-environment identity and sandbox fuel facts, Section
///                     9d in xa_irv_mir_policy.aln): built fail-closed here (every GPR forged and static-derived, no guard,
///                     code-word, entry, environment or fuel proof, every frame and TC word forged) and set exactly by
///                     xav-amir-mk-stf after each instruction.
pub fn xav_amir_mk_st(rsp: i64, nslots: i64, flags: i64, amask: i64, r12b: i64, vk: i64, rslots: XaiRslotsMap, soffs: Val, aux: i64, nfx: i64, fpm: XaiFpMap, ubnds: XaiIntIntMap, um: i64, cd: i64) -> XaiAmirSt {
    vec![
        rsp,
        nslots,
        flags,
        amask,
        r12b,
        vk,
        rslots,
        soffs,
        aux,
        nfx,
        fpm,
        ubnds,
        um,
        cd,
        4294967295,
        0,
        sym("all"),
        0
    ]
}

/// Call-clobbered dead GPR mask (bits 0..15) of a packed state slot-13 word (xav-amir-mk-st).
// macro
pub fn xav_cd_dead(cd: Val) -> Val {
    vec![sym("fxand"), cd, 65535]
}

/// Multi-value publication word `count | 8*bad` (bits 16..19) of a packed state slot-13 word.
// macro
pub fn xav_cd_mv(cd: Val) -> Val {
    vec![sym("fxand"), vec![sym("fxshr"), cd, 16], 15]
}

/// Pack a state slot-13 word from its dead GPR mask, multi-value publication word, sticky `'clob`-spill bit 20, R2-03 bits 21..56, and bt-rr CF-only bit 57.
pub fn xav_cd_pack(dead: i64, mv: i64, hi: i64) -> i64 {
    (dead | (al_wrap((mv << 16)) | (hi & 288230376150663168)))
}

/// Join two slot-13 words at a CFG merge: dead masks, spill bit, and R2-03 `adr`/`ptr60`/taint bits unite, while
/// multi-value publication words keep the larger proven count (more registers checked at `ret`) and either bad flag.
pub fn xav_cd_join(a: i64, b: i64) -> i64 {
    if (a == b) {
        a
    } else {
        let ma = xav_cd_mv(a);
        let mb = xav_cd_mv(b);
        let ka = (ma & 7);
        let kb = (mb & 7);
        let mv = ((if (ka > kb) { ka } else { kb }) | ((ma | mb) & 8));
        xav_cd_pack((xav_cd_dead(a) | xav_cd_dead(b)), mv, (a | b))
    }
}

/// Test whether register `r` is marked as holding a loaded heap-object header word in packed provenance mask `aux`.
pub fn xav_amir_hdr_has_p(aux: i64, r: i64) -> bool {
    (!((aux & xav_bit(r)) == 0))
}

/// Test whether register `r` is proven to hold a fixnum (low 3 bits zero) in packed provenance mask `aux`.
pub fn xav_amir_fx_has_p(aux: i64, r: i64) -> bool {
    (!(((aux >> 16) & xav_bit(r)) == 0))
}

/// Test whether register `r` holds a proven untagged heap-object header pointer (`obj - 5|-2|-1`) in packed provenance mask `aux`.
pub fn xav_amir_untag_has_p(aux: i64, r: i64) -> bool {
    (!(((aux >> 32) & xav_bit(r)) == 0))
}

/// Test whether register `r` (rax..r11 only) holds a decoded fixnum in packed provenance mask `aux` (bits 48..59): the
/// `sar r, 3` of a fixnum candidate (xav-amir-fx-cand-p), or a `mov` copy of one, not rewritten since.
pub fn xav_amir_dec_has_p(aux: i64, r: i64) -> bool {
    ((r < 12) && (!(((aux >> 48) & xav_bit(r)) == 0)))
}

/// True when GPR `r` holds a tagged or any (1/3) word not known to be a non-fixnum (nfx): the operand the legacy
/// `sar d, 3; imul d, s` fixnum-product idiom (xav-update-vkind) trusts to be a fixnum.
pub fn xav_amir_fx_cand_p(vk: i64, nfx: i64, r: i64) -> bool {
    let k = xav_vk_get(vk, r);
    (((k == 1) || (k == 3)) && (!(al_truthy(&(xav_nfx_p(nfx, r))))))
}

/// True when `imul d, s` multiplies a decoded fixnum (xav-amir-dec-has-p) by a fixnum candidate: the product of the
/// legacy idiom, now also when the decoded operand was copied or other instructions ran between the `sar` and `imul`.
pub fn xav_amir_dec_prod_p(aux: i64, vk: i64, nfx: i64, d: i64, s: i64) -> bool {
    al_or(
        (if al_truthy(&(xav_amir_dec_has_p(aux, d))) { xav_amir_fx_cand_p(vk, nfx, s) } else { None }),
        || (if al_truthy(&(xav_amir_dec_has_p(aux, s))) { xav_amir_fx_cand_p(vk, nfx, d) } else { None })
    )
}

/// Decoded-fixnum mask (rax..r11 as bits 0..11) after `ins`: every register it writes loses its bit, then a
/// `sar r, 3` of a fixnum candidate sets r and a `mov d, s` copies s's bit to d (`notw`: the unwritten GPRs).
pub fn xav_amir_step_dec(ins: Vec<Val>, aux: i64, vk: i64, nfx: i64, notw: i64) -> i64 {
    let op = head(ins);
    let d0 = ((aux >> 48) & (notw & 4095));
    let r = (if ((op == 36) || (op == 1)) { xav_i1(ins) } else { -1 });
    if ((!al_truthy(&(fixnump(r)))) || (r < 0) || (r >= 12)) {
        d0
    } else if (op == 36) {
        if ((xav_i2(ins) == 3) && al_truthy(&(xav_amir_fx_cand_p(vk, nfx, r)))) {
            (d0 | xav_bit(r))
        } else {
            d0
        }
    } else if (al_truthy(&(fixnump(xav_i2(ins)))) && al_truthy(&(xav_amir_dec_has_p(aux, xav_i2(ins))))) {
        (d0 | xav_bit(r))
    } else {
        d0
    }
}

/// Pack 16-bit header-word (`hdr`), proven-fixnum (`fx`), and untagged header-pointer (`untag`) masks into one 48-bit `aux` word.
pub fn xav_amir_pack_aux(hdr: i64, fx: i64, untag: i64) -> i64 {
    ((hdr & 65535) | (al_wrap(((fx & 65535) << 16)) | al_wrap(((untag & 65535) << 32))))
}

/// Check whether register `r` is a valid tagged heap-object pointer base for header untagging: tagged (1) or any (3)
/// kind (raw-classified non-heap words, see xav-amir-raw-load-p, never qualify) and not a stack, nursery or limit
/// register, a fresh allocation, a proven fixnum, a proven constant 7 (`nilm`), a loaded header word or an already-untagged header pointer (R2-03).
pub fn xav_amir_tag_ptr_base_p(r: i64, vk: i64, amask: i64, aux: i64, nfx: i64) -> bool {
    let k = xav_vk_get(vk, r);
    (
        (!(r == 4)) &&
        (
            (!(r == 5)) &&
            (
                (!(r == 12)) &&
                (
                    (!(r == 13)) &&
                    (
                        ((amask & xav_bit(r)) == 0) &&
                        (
                            ((k == 1) || (k == 3)) &&
                            (
                                (!(al_truthy(&(xav_amir_hdr_has_p(aux, r))))) &&
                                (
                                    (!(al_truthy(&(xav_amir_untag_has_p(aux, r))))) &&
                                    ((!(al_truthy(&(xav_amir_fx_has_p(aux, r))))) && (!(al_truthy(&(xav_nilm_p(nfx, r))))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Update packed header-word (`hdr`), proven-fixnum (`fx`), untagged header-pointer (`untag`), and decoded-fixnum (`dec`,
/// xav-amir-step-dec) register provenance masks across one MIR instruction to soundly allow fixnum math while blocking tag laundering.
pub fn xav_amir_step_aux(ins: Vec<Val>, prev_ins: Val, prev_aux: i64, st: XaiAmirSt, wmask: i64) -> i64 {
    let op = head(ins);
    let amask = al_at(st, 3);
    let vk = al_at(st, 5);
    let aux = al_at(st, 8);
    let nfx = al_at(st, 9);
    let fpm = al_at(st, 10);
    let cd = al_at(st, 13);
    let notw = ((wmask ^ 65535) & 65535);
    let h0 = (aux & notw);
    let fx0 = ((aux >> 16) & notw);
    let u0 = ((aux >> 32) & notw);
    let h1 = (if ((op == 2) &&
        ((xav_i3(ins) == -5) || (xav_i3(ins) == -2) || (xav_i3(ins) == -1)) &&
        al_truthy(&(xav_amir_tag_ptr_base_p(xav_i2(ins), vk, amask, aux, nfx)))) { (h0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 2) && (xav_i3(ins) == 0) && al_truthy(&(xav_amir_untag_has_p(aux, xav_i2(ins))))) { (h0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 1) && al_truthy(&(xav_amir_hdr_has_p(aux, xav_i2(ins))))) { (h0 | xav_bitm(xav_i1(ins))) } else { h0 }) }) });
    let u1 = (if ((op == 11) &&
        ((xav_i2(ins) == -5) || (xav_i2(ins) == -2) || (xav_i2(ins) == -1)) &&
        al_truthy(&(xav_amir_tag_ptr_base_p(xav_i1(ins), vk, amask, aux, nfx)))) { (u0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 12) &&
        ((xav_i2(ins) == 5) || (xav_i2(ins) == 2) || (xav_i2(ins) == 1)) &&
        al_truthy(&(xav_amir_tag_ptr_base_p(xav_i1(ins), vk, amask, aux, nfx)))) { (u0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 14) &&
        ((xav_i3(ins) == -5) || (xav_i3(ins) == -2) || (xav_i3(ins) == -1)) &&
        al_truthy(&(xav_amir_tag_ptr_base_p(xav_i2(ins), vk, amask, aux, nfx)))) { (u0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 1) && al_truthy(&(xav_amir_untag_has_p(aux, xav_i2(ins))))) { (u0 | xav_bitm(xav_i1(ins))) } else { u0 }) }) }) });
    let fx1 = (if ((op == 34) &&
        (((xav_i2(ins) & 63) >= 3) || al_truthy(&(xav_amir_fx_has_p(aux, xav_i1(ins))))) &&
        (!(al_truthy(&(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd)))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 4) && (al_mod(xav_i2(ins), 8) == 0)) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 31) &&
        ((xav_i2(ins) & 7) == 0) &&
        ((xav_i2(ins) == 0) ||
            ((!(al_truthy(&(xav_amir_nfx_ptr_p(nfx, cd, xav_i1(ins)))))) &&
                (!(al_truthy(&(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd)))))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if (((op == 24) || (op == 27) || (op == 163)) && (xav_i1(ins) == xav_i2(ins))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 77) &&
        ((al_mod(xav_i3(ins), 8) == 0) || al_truthy(&(xav_amir_fx_has_p(aux, xav_i2(ins))))) &&
        (!(al_truthy(&(xav_amir_adr_reg_p(xav_i2(ins), amask, aux, fpm, cd)))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 1) && al_truthy(&(xav_amir_fx_has_p(aux, xav_i2(ins))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 37) &&
        (!(al_truthy(&(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd))))) &&
        (!(al_truthy(&(xav_amir_adr_reg_p(xav_i2(ins), amask, aux, fpm, cd))))) &&
        (al_truthy(&(xav_amir_fx_has_p(aux, xav_i1(ins)))) ||
            al_truthy(&(xav_amir_fx_has_p(aux, xav_i2(ins)))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 26) &&
        (!(al_truthy(&(xav_amir_nfx_ptr_p(nfx, cd, xav_i1(ins)))))) &&
        (!(al_truthy(&(xav_amir_nfx_ptr_p(nfx, cd, xav_i2(ins)))))) &&
        (!(al_truthy(&(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd))))) &&
        (!(al_truthy(&(xav_amir_adr_reg_p(xav_i2(ins), amask, aux, fpm, cd))))) &&
        (al_truthy(&(xav_amir_fx_has_p(aux, xav_i1(ins)))) ||
            al_truthy(&(xav_amir_fx_has_p(aux, xav_i2(ins)))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if (((op == 23) || (op == 24) || (op == 25) || (op == 27)) &&
        al_truthy(&(xav_amir_fx_has_p(aux, xav_i1(ins)))) &&
        al_truthy(&(xav_amir_fx_has_p(aux, xav_i2(ins))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if (((op == 11) || (op == 12)) &&
        ((xav_i2(ins) & 7) == 0) &&
        al_truthy(&(xav_amir_fx_has_p(aux, xav_i1(ins))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 14) && ((xav_i3(ins) & 7) == 0) && al_truthy(&(xav_amir_fx_has_p(aux, xav_i2(ins))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 148) &&
        ((xav_i5(ins) & 7) == 0) &&
        al_truthy(&(xav_amir_fx_has_p(aux, xav_i2(ins)))) &&
        (((xav_i4(ins) == 3) && (!(al_truthy(&(xav_amir_adr_reg_p(xav_i3(ins), amask, aux, fpm, cd)))))) ||
            al_truthy(&(xav_amir_fx_has_p(aux, xav_i3(ins)))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 12) &&
        (xav_i2(ins) == 8) &&
        (!prev_ins.is_none()) &&
        (head(prev_ins) == 35) &&
        (xav_i1(prev_ins) == xav_i1(ins)) &&
        (xav_i2(prev_ins) == 8) &&
        al_truthy(&(xav_amir_hdr_has_p(prev_aux, xav_i1(ins))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { (if ((op == 14) &&
        (xav_i3(ins) == -8) &&
        (!prev_ins.is_none()) &&
        (head(prev_ins) == 35) &&
        (xav_i1(prev_ins) == xav_i2(ins)) &&
        (xav_i2(prev_ins) == 8) &&
        al_truthy(&(xav_amir_hdr_has_p(prev_aux, xav_i2(ins))))) { (fx0 | xav_bitm(xav_i1(ins))) } else { fx0 }) }) }) }) }) }) }) }) }) }) }) }) }) });
    (xav_amir_pack_aux(h1, fx1, u1) | al_wrap((xav_amir_step_dec(ins, aux, vk, nfx, notw) << 48)))
}

/// Proven-fixnum provenance through the frame: an 8-byte `mov-rm` reload of an aligned slot tagged 'fx (last written
/// with a proven fixnum, see the AIR mov-mr rule) sets the destination's `fx` bit in packed provenance mask `aux`.
pub fn xav_amir_fx_slot_load(aux: i64, ins: Vec<Val>, rsp: i64, framed: bool, rslots: XaiRslotsMap, fpm: XaiFpMap) -> i64 {
    if ((!al_truthy(&(framed))) || (!(head(ins) == 2)) || al_eq(rslots, 0)) {
        aux
    } else {
        let be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm);
        if (!numberp(be)) {
            aux
        } else {
            let roff = al_wrap((al_wrap((be + xav_i3(ins))) + 8));
            if (((roff & 7) == 0) && al_eq(xav_rs_get(rslots, roff), sym("fx"))) {
                (aux | al_wrap((xav_bitm(xav_i1(ins)) << 16)))
            } else {
                aux
            }
        }
    }
}

/// Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its saved-status bit in the MIR abstract state flags.
pub fn xav_amir_cs_saved_bit(r: i64) -> i64 {
    match r {
        3 => {
            8
        }
        14 => {
            16
        }
        15 => {
            32
        }
        _ => {
            0
        }
    }
}

/// Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its dirty-status bit in the MIR abstract state flags.
pub fn xav_amir_cs_dirty_bit(r: i64) -> i64 {
    match r {
        3 => {
            64
        }
        14 => {
            128
        }
        15 => {
            256
        }
        _ => {
            0
        }
    }
}

/// Expected negative rbp save offset for `r12` or `r13` declared by `fpm` key 38 (`nhr-meta`), or `0` when undeclared.
pub fn xav_amir_nhr_exp_off(fpm: XaiFpMap, r: i64) -> i64 {
    if (fpm.len() == 0) {
        0
    } else {
        let meta = al_map_get_or(fpm, 38, 0);
        let q = (if (r == 12) { ((meta >> 4) & 15) } else { (if (r == 13) { (meta & 15) } else { 0 }) });
        if (q == 0) {
            0
        } else {
            al_wrap((0 - al_wrap((q << 3))))
        }
    }
}

/// True when `r12` (`r=12`) or `r13` (`r=13`) has been saved into its declared no-heap-regs frame slot.
pub fn xav_amir_nhr_saved_p(fpm: XaiFpMap, r: i64) -> bool {
    ((fpm.len() > 0) && (!((al_map_get_or(fpm, 39, 0) & (if (r == 12) { 1 } else { 2 })) == 0)))
}

/// True when either `r12` or `r13` is currently dirty (written since save and not yet restored).
pub fn xav_amir_nhr_dirty_p(fpm: XaiFpMap) -> bool {
    ((fpm.len() > 0) && (!((al_map_get_or(fpm, 39, 0) & 12) == 0)))
}

/// True when `r` (`12` or `13`) is currently dirty in `fpm` key 39.
pub fn xav_amir_nhr_reg_dirty_p(fpm: XaiFpMap, r: i64) -> bool {
    ((fpm.len() > 0) && (!((al_map_get_or(fpm, 39, 0) & (if (r == 12) { 4 } else { 8 })) == 0)))
}

/// True when `r` (`12` or `13`) may still hold bits of the caller's heap register on some path: set by its save and by
/// a reload from its save slot, kept by a partial 8-bit `setcc` write (bits 8..63 stay the caller's), cleared by a full
/// 64-bit write (`(141 r)` zext included) and unioned at joins (xav-fpm-merge ORs key 39), so a branch that skips the
/// write still blocks the read after the join.
pub fn xav_amir_nhr_reg_partial_p(fpm: XaiFpMap, r: i64) -> bool {
    ((fpm.len() > 0) && (!((al_map_get_or(fpm, 39, 0) & (if (r == 12) { 16 } else { 32 })) == 0)))
}

/// True when `fpm` declares an `r12` or `r13` no-heap-regs save slot (`fpm` key 38) that has not yet been saved.
pub fn xav_amir_nhr_unsaved_decl_p(fpm: XaiFpMap) -> bool {
    (
        (fpm.len() > 0) &&
        (
            fpm.contains_key(38) &&
            (
                ((!(xav_amir_nhr_exp_off(fpm, 12) == 0)) && (!(al_truthy(&(xav_amir_nhr_saved_p(fpm, 12)))))) ||
                ((!(xav_amir_nhr_exp_off(fpm, 13) == 0)) && (!(al_truthy(&(xav_amir_nhr_saved_p(fpm, 13))))))
            )
        )
    )
}

/// True when runtime symbol `tgt` is proven non-allocating and free of `r12`/`r13` reads/writes.
pub fn xav_amir_rt_nhr_safe_p(tgt: String, strict_noalloc: XaiStrSet) -> bool {
    if (tgt.len() >= 3) {
        if al_truthy(&(string_eq_at(tgt, 0, "rt_"))) {
            (
                strict_noalloc.contains_key(tgt) &&
                (
                    (!(tgt == "rt_rem_slot")) &&
                    (
                        (!(tgt == "rt_w1d_in_nursery")) &&
                        (
                            (!(tgt == "rt_w1d_vec_writable")) &&
                            (
                                (!(tgt == "rt_x64_wr_slow")) &&
                                ((!(tgt == "rt_w1d_hash_seed")) && (!(al_truthy(&(string_eq_at(tgt, 0, "rt_arena_"))))))
                            )
                        )
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Collect local label definitions `(0 lbl)` of one MIR function into a lookup map.
// local
fn xav_amir_nhr_local_lbls(insts: Vec<Val>, m: XaiStrSet) -> XaiStrSet {
    if insts.is_none() {
        m
    } else {
        let ins = head(insts);
        xav_amir_nhr_local_lbls(tail(insts), (if (pairp(ins) && (head(ins) == 0)) { map_put(m, xav_lbl_key(nth(1, ins)), true) } else { m }))
    }
}

/// Explicit audited allow-list of strictly non-returning pure hardware/bounds fatal traps: every routine in this list
/// tailcalls `rt_fatal_str` (`src/xa_air_rt_core.aln` / `src/xa_air_rt_w2_sb_iso.aln`), which unconditionally calls
/// `exit_group(1)` (uncatchable) when `tc.sandbox == 0` and `act_catch == 0` (guaranteed in closed-world `--strict-unpriv`
/// no-TC dumps where `xav-amir-dump-no-tc-p` holds) and never resumes any caller on Tier-A unwinds either. Compact
/// unframed `push r12/r13` callers are gated strictly to closed-world no-TC dumps (`closed-fatal-ok`).
pub fn xav_amir_ipra_noreturn_p(tgt: String) -> bool {
    (
        (tgt == "rt_prim_oob") ||
        (
            (tgt == "rt_prim_oob_val") ||
            (
                (tgt == "rt_div_zero") ||
                (
                    (tgt == "rt_gc_oom") ||
                    (
                        (tgt == "rt_fatal") ||
                        (
                            (tgt == "rt_fatal_str") ||
                            (
                                (tgt == "rt_err_pair") ||
                                (
                                    (tgt == "rt_err_pair_val") ||
                                    (
                                        (tgt == "rt_err_not_num") ||
                                        (
                                            (tgt == "rt_err_not_num_val") ||
                                            (
                                                (tgt == "rt_err_not_str") ||
                                                (
                                                    (tgt == "rt_err_not_str_val") ||
                                                    (
                                                        (tgt == "rt_err_not_vec") ||
                                                        (
                                                            (tgt == "rt_err_arity") ||
                                                            (
                                                                (tgt == "rt_err_notfn") ||
                                                                (
                                                                    (tgt == "rt_err_type") ||
                                                                    (
                                                                        (tgt == "rt_err_type_val") ||
                                                                        (
                                                                            (tgt == "rt_err_i64raw_ovf") ||
                                                                            (
                                                                                (tgt == "rt_err_not_map") ||
                                                                                (
                                                                                    (tgt == "rt_err_not_slice") ||
                                                                                    ((tgt == "rt_err_i32_rng") || ((tgt == "rt_err_u8_rng") || (tgt == "rt_err_depth")))
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Explicit audited allow-list of strictly non-returning `rt_fatal_str`-backed traps (which always call
/// `rt_restore_heap_regs` before any unwind or exit; excludes `rt_unwind_return`, `rt_b_error*`, `rt_sb_do_longjmp`,
/// `rt_sb_unwind*`, `rt_err_user`, and returning helpers like `rt_err_i64_msg`).
pub fn xav_amir_nhr_fatal_trap_p(tgt: String) -> bool {
    al_or(
        xav_amir_ipra_noreturn_p(tgt),
        || (
            (tgt == "rt_sb_stack_err") ||
            (
                (tgt == "rt_sandbox_fuel_err") ||
                (
                    (tgt == "rt_sandbox_stack_err") ||
                    (
                        (tgt == "rt_sandbox_mem_err") ||
                        (
                            (tgt == "rt_sb_cap_err") ||
                            (
                                (tgt == "rt_err_str_big") ||
                                (
                                    (tgt == "rt_err_str_big_val") ||
                                    (
                                        (tgt == "rt_err_i64_val") ||
                                        (
                                            (tgt == "rt_err_expects") ||
                                            (
                                                (tgt == "rt_err_arity_clo") ||
                                                (
                                                    (tgt == "rt_err_len_type") ||
                                                    (
                                                        (tgt == "rt_err_vsz") ||
                                                        (
                                                            (tgt == "rt_err_not_f64") ||
                                                            (
                                                                (tgt == "rt_err_not_i64v") ||
                                                                (
                                                                    (tgt == "rt_err_not_f64v") ||
                                                                    (
                                                                        (tgt == "rt_err_not_f32v") ||
                                                                        (
                                                                            (tgt == "rt_err_not_i32v") ||
                                                                            (
                                                                                (tgt == "rt_err_not_u8v") ||
                                                                                (
                                                                                    (tgt == "rt_err_f32add_len") ||
                                                                                    (
                                                                                        (tgt == "rt_err_i32add_len") ||
                                                                                        (
                                                                                            (tgt == "rt_err_nul") ||
                                                                                            (
                                                                                                (tgt == "rt_err_io") ||
                                                                                                (
                                                                                                    (tgt == "rt_err_f64_int") ||
                                                                                                    (
                                                                                                        (tgt == "rt_err_arena_depth") ||
                                                                                                        (
                                                                                                            (tgt == "rt_err_catch_depth") ||
                                                                                                            (
                                                                                                                (tgt == "rt_bad_ret") ||
                                                                                                                (
                                                                                                                    (tgt == "rt_type_err") ||
                                                                                                                    (
                                                                                                                        (tgt == "rt_fx_ovf") ||
                                                                                                                        (
                                                                                                                            (tgt == "rt_oob_err") ||
                                                                                                                            (
                                                                                                                                (tgt == "rt_cap_err") ||
                                                                                                                                (
                                                                                                                                    (tgt == "rt_contract_err") ||
                                                                                                                                    ((tgt == "rt_io_err") || ((tgt == "rt_oom") || (tgt == "rt_bytes_notstr")))
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when every target label string in `tgts` is a defined local label in `l2b`.
// local
fn xav_amir_jtbl_tgts_local_p(tgts: Val, l2b: Val) -> bool {
    if tgts.is_none() {
        true
    } else if ((!pairp(tgts)) || (!stringp(head(tgts))) || (!l2b.contains_key(xav_lbl_key(head(tgts))))) {
        None
    } else {
        xav_amir_jtbl_tgts_local_p(tail(tgts), l2b)
    }
}

/// True when jump-table `tlbl` (in this unit's `xjtbl_` namespace) appears in function metadata `jtbls` and every
/// target label in that table is a local label in `l2b`.
pub fn xav_amir_jtbl_meta_local_p(jtbls: Val, tlbl: Val, l2b: Val) -> bool {
    if ((!stringp(tlbl)) || (!(al_truthy(&(string_eq_at(tlbl, 0, "xjtbl_"))))) || (!pairp(jtbls))) {
        None
    } else if (pairp(head(jtbls)) && (head(head(jtbls)) == tlbl)) {
        if pairp(tail(head(jtbls))) {
            xav_amir_jtbl_tgts_local_p(tail(head(jtbls)), l2b)
        } else {
            None
        }
    } else {
        xav_amir_jtbl_meta_local_p(tail(jtbls), tlbl, l2b)
    }
}

/// Exact 2-element instruction predicate `(op a1)` for frame prologue matching.
// local
fn xav_amir_ins2_p(ins: Val, op: i64, a1: Val) -> bool {
    (
        pairp(ins) &&
        ((head(ins) == op) && (pairp(tail(ins)) && ((nth(1, ins) == a1) && tail(tail(ins)).is_none())))
    )
}

/// Exact 3-element instruction predicate `(op a1 a2)` for frame prologue matching.
// local
fn xav_amir_ins3_p(ins: Val, op: i64, a1: Val, a2: Val) -> bool {
    (
        pairp(ins) &&
        (
            (head(ins) == op) &&
            (
                pairp(tail(ins)) &&
                (
                    pairp(tail(tail(ins))) &&
                    ((nth(1, ins) == a1) && ((nth(2, ins) == a2) && tail(tail(tail(ins))).is_none()))
                )
            )
        )
    )
}

/// Payload bits (OR of every `(q12<<4)|q13`) of the valid framed `0x5A5A5A__` NHR headers that the frame prologues
/// `push rbp; mov rbp, rsp; push-i imm` of `insts` push, wherever they sit: at entry, behind the entry stack and fuel
/// guards, after a shrink-wrapped prefix of argument checks and early exits (xa-be-x64-shrink-wrap-ex) or on a cold-call
/// bridge (xa-be-x64-cold-call-wrap); 0 when there is none. Each header still binds only its own frame on its own paths:
/// fpm key 38 is set only by a header pushed in prologue position (xav-amir-step-pushi-pro), and the path-sensitive
/// step checks refuse every heap-register use outside such a frame.
// local
fn xav_amir_nhr_pro_hdr(insts: Vec<Val>) -> i64 {
    xav_amir_nhr_pro_hdr_loop(insts, 0)
}

/// Loop of xav-amir-nhr-pro-hdr over every 3-instruction window of `insts`, OR-ing header payloads into `acc`.
// local
fn xav_amir_nhr_pro_hdr_loop(insts: Vec<Val>, acc: i64) -> i64 {
    if (!(pairp(insts) && pairp(tail(insts)) && pairp(tail(tail(insts))))) {
        acc
    } else {
        let i2 = head(tail(tail(insts)));
        xav_amir_nhr_pro_hdr_loop(tail(insts), if (al_truthy(&(xav_amir_ins2_p(head(insts), 18, 5))) &&
                al_truthy(&(xav_amir_ins3_p(head(tail(insts)), 1, 5, 4))) &&
                pairp(i2) &&
                (head(i2) == 20) &&
                pairp(tail(i2)) &&
                al_truthy(&(fixnump(nth(1, i2)))) &&
                tail(tail(i2)).is_none()) {
            (acc | xav_amir_nhr_hdr_meta(nth(1, i2)))
        } else {
            acc
        })
    }
}

/// Scan unframed `insts` for ordered compact `push -> pop` pairs of `r12`/`r13` (rejecting any function containing
/// `push rbp`). Exact path-sensitive save-before-read/write and restore-before-exit enforcement runs unconditionally
/// in `xav-amir-verify-fn` (`xav-amir-step-regs` / `soffs` / `xav-amir-st-merge`).
// local
fn xav_amir_nhr_compact_mask(insts: Vec<Val>, p12: i64, p13: i64) -> i64 {
    if (!pairp(insts)) {
        ((if (p12 == 3) { 4096 } else { 0 }) | (if (p13 == 3) { 8192 } else { 0 }))
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        let a1 = (if (pairp(ins) && pairp(tail(ins))) { nth(1, ins) } else { None });
        if ((op == 18) && (a1 == 5)) {
            0
        } else {
            xav_amir_nhr_compact_mask(tail(insts), (if ((op == 18) && (a1 == 12)) { (p12 | 1) } else { (if ((op == 19) && (a1 == 12) && (!((p12 & 1) == 0))) { (p12 | 2) } else { p12 }) }), (if ((op == 18) && (a1 == 13)) { (p13 | 1) } else { (if ((op == 19) && (a1 == 13) && (!((p13 & 1) == 0))) { (p13 | 2) } else { p13 }) }))
        }
    }
}

/// Determine which heap registers (`r12`=4096, `r13`=8192) a function is eligible to borrow for `mir-nhr`: the
/// framed `0x5A5A5A__` header bits `q12`/`q13` (xav-amir-nhr-pro-hdr), or ordered unframed compact `push`/`pop` pairs.
// local
fn xav_amir_nhr_allowed_mask(insts: Vec<Val>) -> i64 {
    let hm = xav_amir_nhr_pro_hdr(insts);
    if (hm > 0) {
        ((if (((hm >> 4) & 15) == 0) { 0 } else { 4096 }) | (if ((hm & 15) == 0) { 0 } else { 8192 }))
    } else {
        xav_amir_nhr_compact_mask(insts, 0, 0)
    }
}

/// True when `insts` opens with the canonical pre-prologue entry stack guard
/// `@0: (0 nm) @1: (70 11 504) @2: (22 4 11) @3: (5 "be" "rt_sb_stack_err")` before any `r12`/`r13` save or write.
// local
fn xav_amir_nhr_entry_sguard_p(insts: Vec<Val>, nm: String) -> bool {
    if pairp(insts) {
        if pairp(tail(insts)) {
            if pairp(tail(tail(insts))) {
                if pairp(tail(tail(tail(insts)))) {
                    if al_truthy(&(xav_amir_ins2_p(nth(0, insts), 0, nm))) {
                        if al_truthy(&(xav_amir_ins3_p(nth(1, insts), 70, 11, 504))) {
                            if al_truthy(&(xav_amir_ins3_p(nth(2, insts), 22, 4, 11))) {
                                xav_amir_ins3_p(nth(3, insts), 5, "be", "rt_sb_stack_err")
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
}

/// Scan one MIR function's instruction stream for independent MIR-level no-heap-regs eligibility; returns
/// `(values deps trap-kind)` where `deps` is `t` (no user-call deps), a callee-label list, or `nil` if disqualified,
/// and `trap-kind` is `0` (trap-free), `1` (pure IPRA-noreturn fatal traps only), or `2` (framed-NHR fatal traps).
/// Rejects out-of-range/reserved opcodes, syscall/`rep`/indirect-call/FSGSBASE ops, cross-block `op 60` jump tables
/// (`icache` `imap` uses 0-based `insts` indexing and `xav-amir-jtbl-find-mov` aborts on `op 9` or any dst write),
/// and `tk=2` header-dependent traps in functions lacking a framed `0x5A5A5A__` header (`has-framed-hdr`), except
/// the canonical pre-prologue entry stack guard at `@3` (`has-entry-sg`, whose caller-visible `tk=2` is still
/// enforced via `entry-sg-set` and whose post-push reachability is still rejected path-sensitively by `nhr-call-err`).
// local
fn xav_amir_nhr_scan_insts(insts: Vec<Val>, idx: i64, blk_start: i64, imap: Val, l2b: XaiStrSet, strict_noalloc: XaiStrSet, allow_r1213: i64, has_framed_hdr: bool, has_entry_sg: bool, jtbls: Val, deps: Val, tk: i64) -> Val {
    if (deps.is_none() || insts.is_none()) {
        (deps, tk)
    } else if (!pairp(head(insts))) {
        (None, 0)
    } else {
        let ins = head(insts);
        let op = head(ins);
        let next_bs = if (numberp(op) &&
                ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 21) || (op == 60))) {
            al_wrap((idx + 1))
        } else {
            blk_start
        };
        if ((!numberp(op)) ||
            (op < 0) ||
            (op > 272) ||
            (op == 146) ||
            (op == 147) ||
            (op == 149) ||
            (op == 182)) {
            (None, 0)
        } else {
            let (rmask, wmask, _xrm, _xwm) = xav_amir_rw_masks(ins);
            let (d1, tk1) = (if ((op == 53) ||
    (op == 54) ||
    (op == 55) ||
    (op == 243) ||
    (op == 244) ||
    (op == 59) ||
    (op == 177) ||
    (op == 178)) { (None, 0) } else { (if (op == 60) { {
    let tlbl = if (pairp(jtbls) && (!imap.is_none())) {
        xav_amir_jtbl_find_mov(imap, blk_start, al_wrap((idx - 1)), xav_i1(ins), 3)
    } else {
        None
    };
    if ((!tlbl.is_none()) && al_truthy(&(xav_amir_jtbl_meta_local_p(jtbls, tlbl, l2b)))) {
        (deps, tk)
    } else {
        (None, 0)
    }
} } else { (if ((op == 20) && numberp(nth(1, ins)) && (nth(1, ins) > 0) && (nth(1, ins) < 65536)) { (None, 0) } else { (if (!((((rmask | wmask) & 12288) & (allow_r1213 ^ 65535)) == 0)) { (None, 0) } else { (if (((op == 71) || (op == 150)) &&
    numberp(nth(1, ins)) &&
    ((nth(1, ins) == 208) || (nth(1, ins) == 70016) || (nth(1, ins) == 70024))) { (None, 0) } else { (if ((op == 9) || (op == 7) || (op == 8) || (op == 5) || (op == 6)) { {
    let tgt = (if ((op == 5) || (op == 6)) { nth(2, ins) } else { nth(1, ins) });
    if ((!(op == 9)) && l2b.contains_key(xav_lbl_key(tgt))) {
        (deps, tk)
    } else if (!stringp(tgt)) {
        (None, 0)
    } else if al_truthy(&(xav_amir_ipra_noreturn_p(tgt))) {
        (deps, (if (tk > 1) { tk } else { 1 }))
    } else if al_truthy(&(xav_amir_nhr_fatal_trap_p(tgt))) {
        if (al_truthy(&(has_framed_hdr)) || (allow_r1213 == 0)) {
            (deps, 2)
        } else if (al_truthy(&(has_entry_sg)) && (idx == 3) && (tgt == "rt_sb_stack_err")) {
            (deps, tk)
        } else {
            (None, 0)
        }
    } else if ((tgt.len() >= 3) && al_truthy(&(string_eq_at(tgt, 0, "rt_")))) {
        if ((al_truthy(&(has_framed_hdr)) || (allow_r1213 == 0)) &&
            al_truthy(&(xav_amir_rt_nhr_safe_p(tgt, strict_noalloc)))) {
            (deps, 2)
        } else {
            (None, 0)
        }
    } else {
        (cons(tgt, (if al_eq(deps, true) { None } else { deps })), tk)
    }
} } else { (deps, tk) }) }) }) }) }) });
            xav_amir_nhr_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, strict_noalloc, allow_r1213, has_framed_hdr, has_entry_sg, jtbls, d1, tk1)
        }
    }
}

/// Collect optimistic MIR no-heap-regs candidates (`cands`: fn -> body trap-kind `0`/`1`/`2`), user-callee edges,
/// `compact-set` (compact unframed candidates that borrow `r12`/`r13` without a framed `0x5A5A5A__` header), and
/// `entry-sg-set` (compact candidates with a canonical pre-prologue `rt_sb_stack_err` guard, caller-visible `tk=2`).
// local
fn xav_amir_nhr_init(fents: Vec<Val>, strict_noalloc: XaiStrSet, icache: HashMap<Val, Val>, cands: XaiStrIntMap, edges: Vec<Val>, compact_set: XaiStrSet, entry_sg_set: XaiStrSet) -> (XaiStrIntMap, Vec<Val>, XaiStrSet, XaiStrSet) {
    if fents.is_none() {
        (cands, edges, compact_set, entry_sg_set)
    } else {
        let fe = head(fents);
        let flen = (if pairp(fe) { xav_list_len(fe) } else { -1 });
        let nm = (if (flen >= 5) { (nth(0, fe)).to_string() } else { None });
        let ngc = (if (flen >= 5) { nth(1, fe) } else { 1 });
        let insts = (if (flen >= 5) { nth(4, fe) } else { None });
        let jtbls = (if (flen == 6) { nth(5, fe) } else { None });
        let imap = if ((!nm.is_none()) && (!icache.is_none()) && icache.contains_key(nm)) {
            nth(1, icache.get(nm))
        } else {
            None
        };
        if (nm.is_none() || (!(ngc == 0))) {
            xav_amir_nhr_init(tail(fents), strict_noalloc, icache, cands, edges, compact_set, entry_sg_set)
        } else {
            let has_framed_hdr = (xav_amir_nhr_pro_hdr(insts) > 0);
            let allow_r1213 = xav_amir_nhr_allowed_mask(insts);
            let is_compact = ((!al_truthy(&(has_framed_hdr))) && (!(allow_r1213 == 0)));
            let has_entry_sg = (if al_truthy(&(is_compact)) { xav_amir_nhr_entry_sguard_p(insts, nm) } else { None });
            let (deps, tk) = xav_amir_nhr_scan_insts(insts, 0, 0, imap, xav_amir_nhr_local_lbls(insts, HashMap::new()), strict_noalloc, allow_r1213, has_framed_hdr, has_entry_sg, jtbls, true, 0);
            xav_amir_nhr_init(tail(fents), strict_noalloc, icache, (if al_truthy(&(deps)) { map_put(cands, nm, tk) } else { cands }), (if pairp(deps) { cons(cons(nm, deps), edges) } else { edges }), if (al_truthy(&(deps)) && al_truthy(&(is_compact))) {
                map_put(compact_set, nm, true)
            } else {
                compact_set
            }, if (al_truthy(&(deps)) && al_truthy(&(has_entry_sg))) {
                map_put(entry_sg_set, nm, true)
            } else {
                entry_sg_set
            })
        }
    }
}

/// True when every callee label in `ds` remains in `cands`.
// local
fn xav_amir_nhr_deps_ok_p(ds: Vec<Val>, cands: XaiStrIntMap) -> bool {
    if ds.is_none() {
        true
    } else if (!cands.contains_key(head(ds))) {
        None
    } else {
        xav_amir_nhr_deps_ok_p(tail(ds), cands)
    }
}

/// One GFP pruning sweep over MIR no-heap-regs call-graph edges.
// local
fn xav_amir_nhr_prune_pass(edges: Vec<Val>, cands: XaiStrIntMap, keep: Vec<Val>, chg: bool) -> Val {
    if edges.is_none() {
        vec![cands, keep, chg]
    } else {
        let e = head(edges);
        let nm = head(e);
        if (!cands.contains_key(nm)) {
            xav_amir_nhr_prune_pass(tail(edges), cands, keep, chg)
        } else if al_truthy(&(xav_amir_nhr_deps_ok_p(tail(e), cands))) {
            xav_amir_nhr_prune_pass(tail(edges), cands, cons(e, keep), chg)
        } else {
            xav_amir_nhr_prune_pass(tail(edges), map_del(cands, nm), keep, true)
        }
    }
}

/// Iterate MIR no-heap-regs GFP pruning to convergence, returning `(values surviving-cands surviving-edges)`.
// local
fn xav_amir_nhr_fix(edges: Vec<Val>, cands: XaiStrIntMap) -> (XaiStrIntMap, Vec<Val>) {
    let pr = xav_amir_nhr_prune_pass(edges, cands, None, None);
    if al_truthy(&(nth(2, pr))) {
        xav_amir_nhr_fix(nth(1, pr), nth(0, pr))
    } else {
        (nth(0, pr), nth(1, pr))
    }
}

/// Maximum caller-visible transitive trap kind (`0` < `1` < `2`) across callee labels `ds` in `cands`; callees
/// carrying a pre-prologue entry stack guard (`entry-sg-set`) expose caller-visible `tk=2`.
// local
fn xav_amir_nhr_max_tk(ds: Vec<Val>, cands: XaiStrIntMap, entry_sg_set: XaiStrSet, acc: i64) -> i64 {
    if ds.is_none() {
        acc
    } else {
        let v = (if entry_sg_set.contains_key(head(ds)) { 2 } else { al_map_get_or(cands, head(ds), 2) });
        xav_amir_nhr_max_tk(tail(ds), cands, entry_sg_set, (if (v > acc) { v } else { acc }))
    }
}

/// One LFP pass propagating caller-visible transitive trap kinds (`0`=trap-free, `1`=IPRA-noreturn fatal, `2`=framed-NHR fatal).
// local
fn xav_amir_nhr_tk_pass(edges: Vec<Val>, cands: XaiStrIntMap, entry_sg_set: XaiStrSet, chg: bool) -> (XaiStrIntMap, bool) {
    if edges.is_none() {
        (cands, chg)
    } else {
        let e = head(edges);
        let nm = head(e);
        let ov = al_map_get_or(cands, nm, 2);
        let nv = xav_amir_nhr_max_tk(tail(e), cands, entry_sg_set, ov);
        if (nv == ov) {
            xav_amir_nhr_tk_pass(tail(edges), cands, entry_sg_set, chg)
        } else {
            xav_amir_nhr_tk_pass(tail(edges), map_put(cands, nm, nv), entry_sg_set, true)
        }
    }
}

/// Iterate NHR trap-kind LFP to convergence, failing closed to empty map if step cap expires.
// local
fn xav_amir_nhr_tk_fix(edges: Vec<Val>, cands: XaiStrIntMap, entry_sg_set: XaiStrSet, steps: i64) -> XaiStrIntMap {
    if (steps <= 0) {
        HashMap::new()
    } else {
        let (c2, chg) = xav_amir_nhr_tk_pass(edges, cands, entry_sg_set, None);
        if al_truthy(&(chg)) {
            xav_amir_nhr_tk_fix(edges, c2, entry_sg_set, al_wrap((steps - 1)))
        } else {
            c2
        }
    }
}

/// Prune any compact `r12`/`r13`-borrowing candidate in `ks` whose converged body trap kind reached `2`
/// (header-dependent traps / `rt-nhr-safe`), returning `(values pruned-cands changed-p)`.
// local
fn xav_amir_nhr_drop_compact_tk2(ks: Vec<Val>, cands: XaiStrIntMap, chg: bool) -> (XaiStrIntMap, bool) {
    if ks.is_none() {
        (cands, chg)
    } else if (cands.contains_key(head(ks)) && (al_map_get_or(cands, head(ks), 0) >= 2)) {
        xav_amir_nhr_drop_compact_tk2(tail(ks), map_del(cands, head(ks)), true)
    } else {
        xav_amir_nhr_drop_compact_tk2(tail(ks), cands, chg)
    }
}

/// Promote every surviving entry-stack-guard function in `ks` to caller-visible `tk=2` in the final `mir-nhr` map
/// so `xav-amir-nhr-call-err` allows framed NHR callers while rejecting compact unframed `push r12/r13` callers.
// local
fn xav_amir_nhr_mark_entry_sg_tk2(ks: Vec<Val>, cands: XaiStrIntMap) -> XaiStrIntMap {
    if ks.is_none() {
        cands
    } else if cands.contains_key(head(ks)) {
        xav_amir_nhr_mark_entry_sg_tk2(tail(ks), map_put(cands, head(ks), 2))
    } else {
        xav_amir_nhr_mark_entry_sg_tk2(tail(ks), cands)
    }
}

/// Joint GFP+LFP fixpoint: prune unreachable/disqualified callees, propagate transitive trap kinds, then drop any
/// compact `r12`/`r13` candidate with body `tk == 2` and re-prune cascading callers until convergence (fail closed on cap).
// local
fn xav_amir_nhr_joint_fix(edges: Vec<Val>, cands: XaiStrIntMap, compact_set: XaiStrSet, entry_sg_set: XaiStrSet, steps: i64) -> XaiStrIntMap {
    if (steps <= 0) {
        HashMap::new()
    } else {
        let (c1, e1) = xav_amir_nhr_fix(edges, cands);
        let c2 = if e1.is_none() {
            c1
        } else {
            xav_amir_nhr_tk_fix(e1, c1, entry_sg_set, al_wrap((2 + al_wrap((4 * c1.len())))))
        };
        if (compact_set.len() == 0) {
            c2
        } else {
            let (c3, chg) = xav_amir_nhr_drop_compact_tk2(map_keys(compact_set), c2, None);
            if al_truthy(&(chg)) {
                xav_amir_nhr_joint_fix(e1, c3, compact_set, entry_sg_set, al_wrap((steps - 1)))
            } else {
                c3
            }
        }
    }
}

/// Independently compute the map of MIR functions in `fents` proven free of allocation, unwinding traps, and unsaved
/// `r12`/`r13` use, mapping each qualifying function name to its caller-visible transitive trap kind (`0`=trap-free,
/// `1`=IPRA-noreturn fatal traps only, `2`=framed-NHR fatal traps or pre-prologue entry stack guard). Compact unframed
/// `r12`/`r13` candidates whose body transitive trap kind reaches `2` (and their cascading callers) are pruned.
pub fn xav_amir_compute_nhr_set(fents: Vec<Val>, strict_noalloc: XaiStrSet, icache: HashMap<Val, Val>) -> XaiStrIntMap {
    let (c0, e0, cmp0, esg0) = xav_amir_nhr_init(fents, strict_noalloc, icache, HashMap::new(), None, HashMap::new(), HashMap::new());
    let res = if e0.is_none() {
        if (cmp0.len() == 0) {
            c0
        } else {
            {
                let (c1, _chg) = xav_amir_nhr_drop_compact_tk2(map_keys(cmp0), c0, None);
                c1
            }
        }
    } else {
        xav_amir_nhr_joint_fix(e0, c0, cmp0, esg0, al_wrap((2 + c0.len())))
    };
    if (esg0.len() == 0) {
        res
    } else {
        xav_amir_nhr_mark_entry_sg_tk2(map_keys(esg0), res)
    }
}

/// True when no instruction in `insts` writes `gs:` (TC/catch/sandbox state) or calls any sandbox/unwind routine.
// local
fn xav_amir_insts_no_tc_p(insts: Vec<Val>) -> bool {
    if insts.is_none() {
        true
    } else if (!pairp(head(insts))) {
        None
    } else {
        let ins = head(insts);
        let op = head(ins);
        let tgt = (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { (if ((op == 7) || (op == 8) || (op == 9)) { xav_i1(ins) } else { None }) });
        if ((op == 71) ||
            (op == 150) ||
            (stringp(tgt) &&
                ((tgt == "rt_unwind_return") ||
                    (tgt == "rt_b_error") ||
                    (tgt == "rt_b_error_sb") ||
                    al_truthy(&(string_eq_at(tgt, 0, "rt_sb_"))) ||
                    al_truthy(&(string_eq_at(tgt, 0, "rt_sandbox_"))) ||
                    al_truthy(&(string_eq_at(tgt, 0, "rt_b_xa_jit_sandbox")))))) {
            None
        } else {
            xav_amir_insts_no_tc_p(tail(insts))
        }
    }
}

/// True when the entire MIR dump contains zero `gs:` writes and zero sandbox/unwind calls (closed-world `no-tc` dump).
pub fn xav_amir_dump_no_tc_p(fents: Vec<Val>) -> bool {
    if fents.is_none() {
        true
    } else if (!(pairp(head(fents)) && (xav_list_len(head(fents)) >= 5))) {
        None
    } else if (!(al_truthy(&(xav_amir_insts_no_tc_p(nth(4, head(fents))))))) {
        None
    } else {
        xav_amir_dump_no_tc_p(tail(fents))
    }
}

/// Drop frame-local no-heap-regs metadata on frame teardown while retaining any unrestored `r12`/`r13` dirty bits.
pub fn xav_amir_nhr_teardown_fpm(fpm: XaiFpMap) -> XaiFpMap {
    let f1 = (if fpm.contains_key(38) { map_del(fpm, 38) } else { fpm });
    let cs = (al_map_get_or(f1, 39, 0) & 12);
    if (cs == 0) {
        if f1.contains_key(39) {
            map_del(f1, 39)
        } else {
            f1
        }
    } else {
        map_put(f1, 39, cs)
    }
}

/// AIR GC-slot range: [-8*(nslots+1) .. -16] (slots 0..nslots-1; saved roots occupy first k slots!)
pub fn xav_amir_is_gc_slot_p(framed: bool, has_pushi: bool, nslots: i64, off: i64) -> bool {
    if al_truthy(&(framed)) {
        if al_truthy(&(has_pushi)) {
            ((nslots > 0) && ((off <= -16) && (off >= al_wrap((-8 * al_wrap((nslots + 1)))))))
        } else {
            None
        }
    } else {
        None
    }
}

/// Taint every 8-byte aligned GC root slot overlapping `[lo, hi)` within `[gc-lo, -8)` as holding raw/unrooted data.
pub fn xav_amir_taint_gc_range(lo: i64, hi: i64, gc_lo: i64, rslots: XaiRslotsMap) -> XaiRslotsMap {
    let alo = (if (lo > gc_lo) { lo } else { gc_lo });
    let ahi = (if (hi < -8) { hi } else { -8 });
    if (alo >= ahi) {
        rslots
    } else {
        xav_taint_gc_loop(xav_align_down_8(alo), xav_align_down_8(al_wrap((ahi - 1))), rslots)
    }
}

/// Clip an AIR stack store span [lo, hi) below the frame header (-8) and apply coverage-aware raw tainting at any depth
/// (no floor: a raw spill far below the GC window must not leave a stale clean tag that a later 8-byte reload trusts).
pub fn xav_amir_taint_store_range(lo: i64, hi: i64, rslots: XaiRslotsMap) -> XaiRslotsMap {
    let ahi = (if (hi < -8) { hi } else { -8 });
    if (lo >= ahi) {
        rslots
    } else {
        xav_taint_store_loop(xav_align_down_8(lo), xav_align_down_8(al_wrap((ahi - 1))), lo, hi, rslots)
    }
}

/// Check whether any tainted stack offset in overflow map `ov` falls inside the active GC root-slot range.
pub fn xav_amir_rslots_has_gc_loop(ks: XaiIntList, ov: XaiRslotsOv, framed: bool, has_pushi: bool, nslots: i64) -> bool {
    if ks.is_none() {
        None
    } else if al_truthy(&({
        let v = ov.get(head(ks));
        if (!(al_eq(v, sym("nfx")))) {
            if (!(al_eq(v, sym("nfx-nil")))) {
                if (!(al_eq(v, sym("fx")))) {
                    xav_amir_is_gc_slot_p(framed, has_pushi, nslots, head(ks))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    })) {
        true
    } else {
        xav_amir_rslots_has_gc_loop(tail(ks), ov, framed, has_pushi, nslots)
    }
}

/// Fast-path check for whether any active GC root slot is currently tainted with raw/uninitialized data at a safepoint.
pub fn xav_amir_rslots_has_gc_p(rslots: XaiRslotsMap, framed: bool, has_pushi: bool, nslots: i64) -> bool {
    if ((!al_truthy(&(framed))) || (!al_truthy(&(has_pushi))) || (nslots <= 0) || al_eq(rslots, 0)) {
        None
    } else if numberp(rslots) {
        xav_rs_word_bad_p(rslots, 0, 19, nslots, nslots)
    } else {
        al_or(
            xav_rs_word_bad_p(head(rslots), 0, 19, nslots, nslots),
            || al_or(
                if (nslots > 19) {
                    xav_rs_word_bad_p(head(tail(rslots)), 19, 19, nslots, nslots)
                } else {
                    None
                },
                || {
                    let ov = tail(tail(rslots));
                    if (ov.len() > 0) {
                        xav_amir_rslots_has_gc_loop(map_keys(ov), ov, framed, has_pushi, nslots)
                    } else {
                        None
                    }
                }
            )
        )
    }
}

/// Map a callee-saved register (`3, 12, 13, 14, 15`) to its slot index `0..4` in the compact `soffs` vector, or `-1`.
// local
fn xav_amir_soffs_idx(r: i64) -> i64 {
    match r {
        3 => {
            0
        }
        12 => {
            1
        }
        13 => {
            2
        }
        14 => {
            3
        }
        15 => {
            4
        }
        _ => {
            -1
        }
    }
}

/// Return the saved rbp-relative negative offset of callee-saved register `r` in `soffs`, or `0` if unsaved.
pub fn xav_amir_soffs_get(soffs: Val, r: i64) -> i64 {
    if soffs.is_none() {
        0
    } else {
        let si = xav_amir_soffs_idx(r);
        if (si < 0) {
            0
        } else {
            al_at(soffs, si)
        }
    }
}

/// Record saved strictly negative offset `off < 0` for callee-saved register `r` in the 5-slot `soffs` vector.
/// Fails closed if a non-negative offset is ever passed (0 is reserved as the absent sentinel).
pub fn xav_amir_soffs_put(soffs: Val, r: i64, off: i64) -> Val {
    if (off >= 0) {
        panic!("{}", concat("xav-amir-soffs-put: non-negative save offset ", off.to_string()));
    } else {
        let o0 = (if soffs.is_none() { 0 } else { al_at(soffs, 0) });
        let o1 = (if soffs.is_none() { 0 } else { al_at(soffs, 1) });
        let o2 = (if soffs.is_none() { 0 } else { al_at(soffs, 2) });
        let o3 = (if soffs.is_none() { 0 } else { al_at(soffs, 3) });
        let o4 = (if soffs.is_none() { 0 } else { al_at(soffs, 4) });
        match r {
            3 => {
                vec![off, o1, o2, o3, o4]
            }
            12 => {
                vec![o0, off, o2, o3, o4]
            }
            13 => {
                vec![o0, o1, off, o3, o4]
            }
            14 => {
                vec![o0, o1, o2, off, o4]
            }
            15 => {
                vec![o0, o1, o2, o3, off]
            }
            _ => {
                soffs
            }
        }
    }
}

/// Clear saved slot `r` from the 5-slot `soffs` vector, collapsing to `nil` when all five slots are absent.
pub fn xav_amir_soffs_del(soffs: Val, r: i64) -> Val {
    if soffs.is_none() {
        None
    } else {
        let o0 = (if (r == 3) { 0 } else { al_at(soffs, 0) });
        let o1 = (if (r == 12) { 0 } else { al_at(soffs, 1) });
        let o2 = (if (r == 13) { 0 } else { al_at(soffs, 2) });
        let o3 = (if (r == 14) { 0 } else { al_at(soffs, 3) });
        let o4 = (if (r == 15) { 0 } else { al_at(soffs, 4) });
        if ((o0 == 0) && (o1 == 0) && (o2 == 0) && (o3 == 0) && (o4 == 0)) {
            None
        } else {
            vec![o0, o1, o2, o3, o4]
        }
    }
}

/// Count how many callee-saved registers are recorded in `soffs` (`0..5`).
pub fn xav_amir_soffs_count(soffs: Val) -> i64 {
    if soffs.is_none() {
        0
    } else {
        al_wrap(((if (al_at(soffs, 0) == 0) { 0 } else { 1 }) + al_wrap(((if (al_at(soffs, 1) == 0) { 0 } else { 1 }) + al_wrap(((if (al_at(soffs, 2) == 0) { 0 } else { 1 }) + al_wrap(((if (al_at(soffs, 3) == 0) { 0 } else { 1 }) + (if (al_at(soffs, 4) == 0) { 0 } else { 1 })))))))))
    }
}

/// True when single saved slot `off` (0 = absent) overlaps half-open `[lo, hi)`.
// local
fn xav_soffs_slot_ov_p(off: i64, lo: i64, hi: i64) -> bool {
    ((!(off == 0)) && ((lo < al_wrap((off + 8))) && (hi > off)))
}

/// Check whether a stack write spanning `[lo, hi)` overlaps any 8-byte slot holding a saved callee-saved register.
pub fn xav_amir_soffs_overlap_p(soffs: Val, lo: i64, hi: i64) -> bool {
    if soffs.is_none() {
        None
    } else {
        al_or(
            xav_soffs_slot_ov_p(al_at(soffs, 0), lo, hi),
            || al_or(
                xav_soffs_slot_ov_p(al_at(soffs, 1), lo, hi),
                || al_or(
                    xav_soffs_slot_ov_p(al_at(soffs, 2), lo, hi),
                    || al_or(
                        xav_soffs_slot_ov_p(al_at(soffs, 3), lo, hi),
                        || xav_soffs_slot_ov_p(al_at(soffs, 4), lo, hi)
                    )
                )
            )
        )
    }
}

/// Check whether a stack access spanning `[lo, hi)` overlaps any 8-byte slot holding saved `r12` or `r13`.
pub fn xav_amir_soffs_r1213_overlap_p(soffs: Val, lo: i64, hi: i64) -> bool {
    if soffs.is_none() {
        None
    } else {
        al_or(
            xav_soffs_slot_ov_p(al_at(soffs, 1), lo, hi),
            || xav_soffs_slot_ov_p(al_at(soffs, 2), lo, hi)
        )
    }
}

/// True if any saved callee-saved slot [rbp+off..off+8) lies below nrsp (i.e. off < nrsp + 8).
pub fn xav_amir_soffs_popped_p(soffs: Val, nrsp_rbp: i64) -> bool {
    if soffs.is_none() {
        None
    } else {
        (
            ((!(al_at(soffs, 0) == 0)) && (al_at(soffs, 0) < nrsp_rbp)) ||
            (
                ((!(al_at(soffs, 1) == 0)) && (al_at(soffs, 1) < nrsp_rbp)) ||
                (
                    ((!(al_at(soffs, 2) == 0)) && (al_at(soffs, 2) < nrsp_rbp)) ||
                    (
                        ((!(al_at(soffs, 3) == 0)) && (al_at(soffs, 3) < nrsp_rbp)) ||
                        ((!(al_at(soffs, 4) == 0)) && (al_at(soffs, 4) < nrsp_rbp))
                    )
                )
            )
        )
    }
}

/// Return true when two compact `soffs` representations hold identical saved-register offsets.
pub fn xav_amir_soffs_eq_p(a: Val, b: Val) -> bool {
    if al_eq(a, b) {
        true
    } else if (a.is_none() || b.is_none()) {
        None
    } else {
        (
            (al_at(a, 0) == al_at(b, 0)) &&
            (
                (al_at(a, 1) == al_at(b, 1)) &&
                ((al_at(a, 2) == al_at(b, 2)) && ((al_at(a, 3) == al_at(b, 3)) && (al_at(a, 4) == al_at(b, 4))))
            )
        )
    }
}

/// Check structural equality of two 18-slot AIR MIR abstract state vectors to detect worklist fixed-point convergence.
pub fn xav_amir_st_eq_p(s1: XaiAmirSt, s2: XaiAmirSt) -> bool {
    if al_eq(s1, s2) {
        true
    } else {
        if (al_at(s1, 0) == al_at(s2, 0)) {
            if (al_at(s1, 14) == al_at(s2, 14)) {
                if (al_at(s1, 15) == al_at(s2, 15)) {
                    if (al_at(s1, 17) == al_at(s2, 17)) {
                        if al_truthy(&(xav_cfm_eq_p(al_at(s1, 16), al_at(s2, 16)))) {
                            if (al_at(s1, 1) == al_at(s2, 1)) {
                                if (al_at(s1, 2) == al_at(s2, 2)) {
                                    if (al_at(s1, 3) == al_at(s2, 3)) {
                                        if (al_at(s1, 4) == al_at(s2, 4)) {
                                            if (al_at(s1, 5) == al_at(s2, 5)) {
                                                if (al_at(s1, 8) == al_at(s2, 8)) {
                                                    if (al_at(s1, 9) == al_at(s2, 9)) {
                                                        if (al_at(s1, 12) == al_at(s2, 12)) {
                                                            if (al_at(s1, 13) == al_at(s2, 13)) {
                                                                if al_truthy(&(xav_amir_soffs_eq_p(al_at(s1, 7), al_at(s2, 7)))) {
                                                                    if al_truthy(&(xav_rslots_eq_p(al_at(s1, 6), al_at(s2, 6)))) {
                                                                        if al_truthy(&(xav_fpm_eq_p(al_at(s1, 10), al_at(s2, 10)))) {
                                                                            xav_ubnd_eq_p(al_at(s1, 11), al_at(s1, 12), al_at(s2, 11), al_at(s2, 12))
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
    }
}

/// Merge AIR MIR states at CFG join: rsp, framed(1), has-pushi(2), rbp-saved(4), saved-cs(56), nslots and the catch
/// records this function installed (fpm key 35) MUST match! The dirty bits (448) and the freed-header flag (32768, set
/// by `mov rsp, rbp`) join by union.
pub fn xav_amir_st_merge(old: XaiAmirSt, new: XaiAmirSt, fn_name: String, blk: i64) -> (bool, Val) {
    let rsp1 = al_at(old, 0);
    let rsp2 = al_at(new, 0);
    let ns1 = al_at(old, 1);
    let ns2 = al_at(new, 1);
    let fl1 = al_at(old, 2);
    let fl2 = al_at(new, 2);
    let fpm1 = al_at(old, 10);
    let fpm2 = al_at(new, 10);
    if (!(rsp1 == rsp2)) {
        (None, concat(fn_name, " blk#", blk.to_string(), ": MIR stack depth mismatch at merge (", rsp1.to_string(), " vs ", rsp2.to_string(), ")"))
    } else if (!((fl1 & 1087) == (fl2 & 1087))) {
        (None, concat(fn_name, " blk#", blk.to_string(), ": MIR frame state mismatch at merge (", (fl1 & 1087).to_string(), " vs ", (fl2 & 1087).to_string(), ")"))
    } else if (al_truthy(&(xav_flag_pm(fl1, 2))) &&
        (!(ns1 == ns2)) &&
        (!(al_truthy(&(xav_flag_pm(fl1, 1024)))))) {
        (None, concat(fn_name, " blk#", blk.to_string(), ": MIR nslots mismatch at merge (", ns1.to_string(), " vs ", ns2.to_string(), ")"))
    } else if (!(al_truthy(&(xav_amir_soffs_eq_p(al_at(old, 7), al_at(new, 7)))))) {
        (None, concat(fn_name, " blk#", blk.to_string(), ": MIR saved-root slot offsets mismatch at merge"))
    } else if ((!(al_eq(fpm1, fpm2))) &&
        (!((fpm1.len() == 0) && (fpm2.len() == 0))) &&
        (!(al_map_get_or(fpm1, 35, None) == al_map_get_or(fpm2, 35, None)))) {
        (None, concat(fn_name, " blk#", blk.to_string(), ": MIR catch record nesting mismatch at merge"))
    } else if ((!(al_eq(fpm1, fpm2))) &&
        (!((fpm1.len() == 0) && (fpm2.len() == 0))) &&
        (!(al_map_get_or(fpm1, 38, 0) == al_map_get_or(fpm2, 38, 0)))) {
        (None, concat(fn_name, " blk#", blk.to_string(), ": MIR no-heap-regs frame header mismatch at merge"))
    } else if ((!(al_eq(fpm1, fpm2))) &&
        (!((fpm1.len() == 0) && (fpm2.len() == 0))) &&
        (!((al_map_get_or(fpm1, 39, 0) & 3) == (al_map_get_or(fpm2, 39, 0) & 3)))) {
        (None, concat(fn_name, " blk#", blk.to_string(), ": MIR no-heap-regs saved-reg state mismatch at merge"))
    } else {
        let struct_fl = (fl1 & 1087);
        let dirty_fl = ((fl1 | fl2) & 33216);
        let pro_fl = ((fl1 & fl2) & 31232);
        let mfl = ((struct_fl | (dirty_fl | pro_fl)) | al_wrap(((if (xav_hi(fl1) > xav_hi(fl2)) { xav_hi(fl1) } else { xav_hi(fl2) }) << 16)));
        let mns = (if (ns2 < ns1) { ns2 } else { ns1 });
        let mam = (al_at(old, 3) & al_at(new, 3));
        let mb1 = (al_at(old, 4) & al_at(new, 4));
        let mvk = xav_vk_join(al_at(old, 5), al_at(new, 5));
        let mrs = xav_rslots_merge(al_at(old, 6), al_at(new, 6));
        let maux = (al_at(old, 8) & al_at(new, 8));
        let mnfx = xav_nfx_merge(al_at(old, 9), al_at(new, 9));
        let mfpm = xav_fpm_merge(fpm1, fpm2);
        let mcd = xav_cd_join(al_at(old, 13), al_at(new, 13));
        let (mub, mum) = xav_ubnd_merge(al_at(old, 11), al_at(old, 12), al_at(new, 11), al_at(new, 12));
        let (mca, mcb, mcm, mce) = xav_amir_cfi_join(old, new);
        if ((mns == ns1) &&
            (mfl == fl1) &&
            (mam == al_at(old, 3)) &&
            (mb1 == al_at(old, 4)) &&
            (mvk == al_at(old, 5)) &&
            (maux == al_at(old, 8)) &&
            (mnfx == al_at(old, 9)) &&
            (mum == al_at(old, 12)) &&
            (mcd == al_at(old, 13)) &&
            al_eq(mrs, al_at(old, 6)) &&
            al_eq(mfpm, fpm1) &&
            al_eq(mub, al_at(old, 11)) &&
            (mca == al_at(old, 14)) &&
            (mcb == al_at(old, 15)) &&
            al_eq(mcm, al_at(old, 16)) &&
            (mce == al_at(old, 17))) {
            (true, old)
        } else {
            (true, vec![
                rsp1,
                mns,
                mfl,
                mam,
                mb1,
                mvk,
                mrs,
                al_at(old, 7),
                maux,
                mnfx,
                mfpm,
                mub,
                mum,
                mcd,
                mca,
                mcb,
                mcm,
                mce
            ])
        }
    }
}

/// Running-count AIR frames (xa-be-x64-gcd, flag bit 1024): mark the slots of rbp-offset range [lo, hi) below the
/// active GC window (slots start at -16) and no deeper than -408 as 'uninit, freshly reserved or left unscanned across
/// a GC-capable call; with KEEP-RAW, slots known raw stay raw.
pub fn xav_amir_uninit_below_window(lo: Val, hi: Val, nslots: Val, rslots: Val, keep_raw: Val) -> Val {
    let top = (if (nslots > 0) { al_wrap((-8 * al_wrap((nslots + 1)))) } else { -8 });
    let h = (if (hi < top) { hi } else { top });
    let l = (if (lo > -408) { lo } else { -408 });
    if (l >= h) {
        rslots
    } else {
        xav_uninit_range_loop(xav_align_down_8(al_wrap((h - 1))), (al_wrap((l + 7)) & -8), rslots, keep_raw)
    }
}

/// True when the rbp-offset byte range [lo, lo+w) overlaps a GC slot of an n-slot AIR frame (slot i at -16-8i)
/// marked 'uninit: never written since reserved, or left unscanned across a GC-capable call.
pub fn xav_amir_uninit_gc_read_p(rslots: Val, lo: Val, w: Val, n: Val) -> Val {
    if al_eq(rslots, 0) {
        None
    } else {
        let s = xav_align_down_8(lo);
        if (s >= al_wrap((lo + w))) {
            None
        } else if ((s <= -16) &&
            (s >= al_wrap((-8 * al_wrap((n + 1))))) &&
            al_eq(xav_rs_get(rslots, s), sym("uninit"))) {
            true
        } else {
            xav_amir_uninit_gc_read_p(rslots, al_wrap((s + 8)), al_wrap((w - al_wrap((al_wrap((s + 8)) - lo)))), n)
        }
    }
}

/// AIR GC-root window check at a GC call on overflow map `ov`.
pub fn xav_amir_rslots_bad_loop(ks: Val, ov: XaiRslotsOv, framed: Val, has_pushi: Val, lo: Val, hi: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&({
        let v = ov.get(head(ks));
        if (al_eq(v, sym("nfx")) || al_eq(v, sym("nfx-nil")) || al_eq(v, sym("fx"))) {
            None
        } else if al_eq(v, sym("uninit")) {
            xav_amir_is_gc_slot_p(framed, has_pushi, lo, head(ks))
        } else {
            xav_amir_is_gc_slot_p(framed, has_pushi, hi, head(ks))
        }
    })) {
        true
    } else {
        xav_amir_rslots_bad_loop(tail(ks), ov, framed, has_pushi, lo, hi)
    }
}

/// True when an AIR GC call would scan a bad slot (see xav-amir-rslots-bad-loop); HI below LO counts as LO.
pub fn xav_amir_rslots_bad_p(rslots: Val, framed: Val, has_pushi: Val, lo: Val, hi: Val) -> Val {
    let h = (if (hi > lo) { hi } else { lo });
    if ((!al_truthy(&(framed))) || (!al_truthy(&(has_pushi))) || (h <= 0) || al_eq(rslots, 0)) {
        None
    } else if numberp(rslots) {
        xav_rs_word_bad_p(rslots, 0, 19, lo, h)
    } else {
        al_or(
            xav_rs_word_bad_p(head(rslots), 0, 19, lo, h),
            || al_or(
                (if (h > 19) { xav_rs_word_bad_p(head(tail(rslots)), 19, 19, lo, h) } else { None }),
                || {
                    let ov = tail(tail(rslots));
                    if (ov.len() > 0) {
                        xav_amir_rslots_bad_loop(map_keys(ov), ov, framed, has_pushi, lo, h)
                    } else {
                        None
                    }
                }
            )
        )
    }
}

/// AIR running GC slot count store (142 rbp -8 c): only in a running-count frame body (bit 1024, prologue done), never
/// below its saved callee roots, within the allocated stack, and never covering a raw/uninit slot (all slots below the
/// new count must hold GC-safe values).
pub fn xav_amir_count_store(ins: Val, st: XaiAmirSt, fn_name: Val, idx: Val) -> Val {
    let c = xav_i3(ins);
    let rsp = al_at(st, 0);
    let flags = al_at(st, 2);
    let soffs = al_at(st, 7);
    let framed = xav_flag_pm(flags, 1);
    let has_pushi = xav_flag_pm(flags, 2);
    if (!(al_truthy(&(framed)) &&
        al_truthy(&(has_pushi)) &&
        al_truthy(&(xav_flag_pm(flags, 1024))) &&
        (!(al_truthy(&(xav_flag_pm(flags, 512))))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": GC slot count store outside a running-count frame body"))
    } else if (c < xav_amir_soffs_count(soffs)) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": GC slot count ", c.to_string(), " below the saved callee roots"))
    } else if (c > 50) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": GC slot count ", c.to_string(), " above the running-count limit 50"))
    } else if (rsp > al_wrap((-8 * al_wrap((c + 2))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": GC slot count ", c.to_string(), " exceeds allocated stack rsp=", rsp.to_string()))
    } else if al_truthy(&(xav_amir_rslots_has_gc_p(al_at(st, 6), framed, has_pushi, c))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": GC slot count ", c.to_string(), " covers a raw/uninit slot"))
    } else {
        (true, xav_amir_mk_st(rsp, c, xav_hi_set(flags, c), al_at(st, 3), al_at(st, 4), al_at(st, 5), al_at(st, 6), soffs, al_at(st, 8), al_at(st, 9), al_at(st, 10), al_at(st, 11), al_at(st, 12), al_at(st, 13)), None)
    }
}

/// Thread-context words that hold Alien values: aligned 8-byte slots in the GC-scanned mv-roots (232..263), root-stash
/// (65480) and JEV/parse cache (69744..69799) regions plus the extra-args buffer (512..8703). Every unaligned offset
/// and every other gs: word (TC base, nursery/old-space bounds, stack limit, catch chain, MV count/marker, JIT root
/// table pointers, sandbox state, counters) is a raw machine word (R2-03).
pub fn xav_tc_value_off_p(off: i64) -> bool {
    (
        ((off & 7) == 0) &&
        (
            ((off >= 232) && (off < 264)) ||
            (
                ((off >= 512) && (off < 8704)) ||
                (((off >= 65480) && (off < 65488)) || ((off >= 69744) && (off < 69800)))
            )
        )
    )
}

/// True when a 64-bit load of `[base+disp]` through TC provenance `p` does not read an aligned Alien-value word
/// (xav-tc-value-off-p through the exact TC base 'tcb): raw TC words (gs:[328] fuel, gs:[216] mv-count, nursery/FFI
/// heap bounds, catch-record fields including `[ctop+24]`), unaligned TC slices and unknown offsets all load raw (2).
// local
fn xav_tc_raw_load_p(p: Val, disp: Val) -> bool {
    if p.is_none() {
        None
    } else if (pairp(p) &&
        al_eq(head(p), sym("tcb")) &&
        numberp(tail(p)) &&
        numberp(disp) &&
        (disp >= -1000000000) &&
        (disp <= 1000000000)) {
        (!(al_truthy(&(xav_tc_value_off_p(al_wrap((tail(p) + disp)))))))
    } else {
        true
    }
}

/// True when an AIR MIR load leaves a word that is never an Alien value in its destination, which must then be raw (2)
/// rather than "any" (3), so it can neither enter a GC root nor serve as a header-untag base (R2-03): a frame header or
/// caller-frame word (the [rbp-8] slot count, saved rbp, return address, anything above, an unaligned frame word, or any
/// unframed rbp/rsp/fp-copy stack load), a frame slot still marked 'uninit since `sub rsp` reserved it (`rc-frame` nil:
/// outside running-count frames, where 'uninit only ever means never written; a running-count frame also marks slots
/// left unscanned across a GC call 'uninit, and the compiler legitimately keeps fixnums there), a loaded heap-object
/// header word (`aux1`: provenance after the load), or a thread-context word outside xav-tc-value-off-p (both direct
/// gs: and 'tcb-based loads, unaligned offsets, catch-record words and unknown TC offsets included, plus any SIB load
/// with a frame- or TC-derived base or index). Covers mov-rm (2), mov-rgs (70), SIB loads (44) and lock xadd / xchg /
/// cmpxchg (72..74). A load through any other raw base stays "any": the backend addresses heap fields through raw
/// `lea r, [obj + off - tag]` pointers.
pub fn xav_amir_raw_load_p(ins: Vec<Val>, st: XaiAmirSt, rc_frame: bool, aux1: i64) -> bool {
    let rsp = al_at(st, 0);
    let framed = xav_flag_pm(al_at(st, 2), 1);
    let rslots = al_at(st, 6);
    let fpm = al_at(st, 10);
    let cd = al_at(st, 13);
    match head(ins) {
        70 => {
            (!(al_truthy(&(xav_tc_value_off_p(nth(2, ins))))))
        }
        2 => {
            let base = nth(2, ins);
            let off = nth(3, ins);
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if al_eq(be, sym("raw")) {
                true
            } else if (al_truthy(&(framed)) && numberp(be)) {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                if (!((roff & 7) == 0)) {
                    true
                } else {
                    if (roff > -16) {
                        true
                    } else {
                        if al_truthy(&((if (!al_truthy(&(rc_frame))) { true } else { xav_cd_k57_p(cd) }))) {
                            al_eq(xav_rs_get(rslots, roff), sym("uninit"))
                        } else {
                            None
                        }
                    }
                }
            } else if numberp(be) {
                true
            } else if al_truthy(&(xav_tc_raw_load_p(xav_fpm_tc_prov(fpm, base), off))) {
                true
            } else {
                xav_amir_hdr_has_p(aux1, nth(1, ins))
            }
        }
        44 | 187 => {
            (
                (!((xav_fp_base_ea(nth(2, ins), rsp, framed, fpm)).is_none())) ||
                (
                    (!((xav_fp_base_ea(nth(3, ins), rsp, framed, fpm)).is_none())) ||
                    (
                        (!((xav_fpm_tc_prov(fpm, nth(2, ins))).is_none())) ||
                        (!((xav_fpm_tc_prov(fpm, nth(3, ins))).is_none()))
                    )
                )
            )
        }
        72 | 73 | 74 => {
            if (!((xav_fp_base_ea(nth(1, ins), rsp, framed, fpm)).is_none())) {
                true
            } else {
                xav_tc_raw_load_p(xav_fpm_tc_prov(fpm, nth(1, ins)), nth(2, ins))
            }
        }
        _ => {
            None
        }
    }
}

/// Runtime helpers proven to always return a tagged 61-bit fixnum (low 3 bits == 0, never nil, pointer, or BigInt),
/// so AIR MIR sets `aux.fx` on `rax` after calling them (allowing `imul` by an odd immediate to stay tagged).
pub fn xav_rt_fx_ret_p(tgt: Val) -> bool {
    if (!(stringp(tgt) && (tgt.len() >= 8) && al_truthy(&(string_eq_at(tgt, 0, "rt_b_"))))) {
        None
    } else {
        match al_at(tgt, 5) {
            99 => {
                (tgt == "rt_b_char_code_at")
            }
            102 => {
                (
                    (tgt == "rt_b_f64_vec_len") ||
                    (
                        (tgt == "rt_b_f32_vec_len") ||
                        (
                            (tgt == "rt_b_fx_add") ||
                            (
                                (tgt == "rt_b_fx_sub") ||
                                (
                                    (tgt == "rt_b_fx_mul") ||
                                    (
                                        (tgt == "rt_b_fx_div") ||
                                        (
                                            (tgt == "rt_b_fx_mod") ||
                                            (
                                                (tgt == "rt_b_fxand") ||
                                                (
                                                    (tgt == "rt_b_fxor") ||
                                                    ((tgt == "rt_b_fxxor") || ((tgt == "rt_b_fxshl") || (tgt == "rt_b_fxshr")))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            }
            105 => {
                ((tgt == "rt_b_i64_vec_len") || ((tgt == "rt_b_i32_vec_len") || (tgt == "rt_b_i32_vec_ref")))
            }
            108 => {
                ((tgt == "rt_b_len") || (tgt == "rt_b_length"))
            }
            109 => {
                (tgt == "rt_b_map_len")
            }
            112 => {
                (tgt == "rt_b_pvec_len")
            }
            115 => {
                ((tgt == "rt_b_string_length") || ((tgt == "rt_b_slice_len") || (tgt == "rt_b_slice_ref")))
            }
            117 => {
                ((tgt == "rt_b_u8_vec_len") || (tgt == "rt_b_u8_vec_ref"))
            }
            118 => {
                (tgt == "rt_b_vec_len")
            }
            _ => {
                None
            }
        }
    }
}

/// Destination register of an xav-amir-raw-load-p load: cmpxchg (74) leaves the old value in rax.
pub fn xav_amir_load_dst(ins: Vec<Val>) -> i64 {
    match head(ins) {
        74 => {
            0
        }
        72 | 73 => {
            nth(3, ins)
        }
        _ => {
            nth(1, ins)
        }
    }
}

/// Update value-kind, raw-slots & nfx for AIR MIR non-call instructions (handles R5 140..150 & l.tag add-ri on alloc-ptr!)
pub fn xav_amir_update_vkind(ins: Vec<Val>, prev_ins: Val, prev_vk: i64, prev_aux: i64, prev_nfx: i64, rsp: i64, framed: bool, has_pushi: bool, nslots: i64, amask: i64, aux: i64, vk: i64, rslots: XaiRslotsMap, nfx: i64, code_lbls: XaiStrSet, fpm: XaiFpMap, cd: i64) -> Val {
    let op = head(ins);
    match op {
        1 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            (xav_vk_set(vk, d, xav_vk_get(vk, s)), rslots, xav_nfx_put(nfx, d, xav_nfx_p(nfx, s)))
        }
        4 => {
            let d = xav_i1(ins);
            let imm = xav_i2(ins);
            let is_nil = (imm == 7);
            (xav_vk_set(vk, d, (if (al_truthy(&(is_nil)) || (al_mod(imm, 8) == 0)) { 1 } else { 2 })), rslots, xav_nfx_put(nfx, d, is_nil))
        }
        140 => {
            let d = xav_i2(ins);
            (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        }
        141 | 143 | 245 => {
            let d = xav_i1(ins);
            (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        }
        145 => {
            let d = xav_i2(ins);
            (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        }
        16 => {
            let d = xav_i1(ins);
            let lbl = xav_i2(ins);
            if al_truthy(&(xav_amir_rrip_val_lbl_p(lbl, code_lbls))) {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            } else {
                (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
            }
        }
        142 => {
            let base = xav_i1(ins);
            let off = xav_i2(ins);
            let imm = xav_i3(ins);
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if (al_truthy(&(framed)) && numberp(be)) {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                if (((roff & 7) == 0) && (roff <= -16)) {
                    let nv = (if (imm == 7) { (if al_truthy(&(xav_cd_np60_p(cd))) { sym("nfx-nil") } else { sym("nfx") }) } else { (if (al_mod(imm, 8) == 0) { sym("fx") } else { true }) });
                    (vk, xav_rs_put(rslots, roff, nv), nfx)
                } else {
                    (vk, xav_amir_taint_store_range(roff, al_wrap((roff + 8)), rslots), nfx)
                }
            } else {
                (vk, rslots, nfx)
            }
        }
        148 => {
            let dst = xav_i1(ins);
            let base = xav_i2(ins);
            let idx = xav_i3(ins);
            let scale = xav_i4(ins);
            let disp = xav_i5(ins);
            let bk = xav_vk_get(vk, base);
            let sh3 = ((scale == 3) && (!(al_truthy(&(xav_amir_adr_reg_p(idx, amask, aux, fpm, cd))))));
            let ik = (if al_truthy(&(sh3)) { 1 } else { xav_vk_get(vk, idx) });
            let infx = (if al_truthy(&(sh3)) { None } else { xav_nfx_p(nfx, idx) });
            let k = (if ((bk == 2) ||
                (ik == 2) ||
                al_truthy(&(xav_nfx_p(nfx, base))) ||
                al_truthy(&(infx)) ||
                (!((disp & 7) == 0))) { 2 } else { (if ((bk == 1) && (ik == 1)) { 1 } else { 3 }) });
            (xav_vk_set(vk, dst, k), rslots, xav_nfx_clr(nfx, dst))
        }
        150 => {
            (vk, rslots, nfx)
        }
        31 => {
            let d = xav_i1(ins);
            let imm = xav_i2(ins);
            if ((!(imm == 0)) &&
                (al_truthy(&(xav_amir_nfx_ptr_p(nfx, cd, d))) ||
                    al_truthy(&(xav_amir_adr_reg_p(d, amask, aux, fpm, cd))))) {
                (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
            } else {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            }
        }
        34 => {
            let d = xav_i1(ins);
            let cnt = (xav_i2(ins) & 63);
            if ((!(cnt == 0)) && al_truthy(&(xav_amir_adr_reg_p(d, amask, aux, fpm, cd)))) {
                (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
            } else {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            }
        }
        77 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            let imm = xav_i3(ins);
            if ((!(imm == 0)) && al_truthy(&(xav_amir_adr_reg_p(s, amask, aux, fpm, cd)))) {
                (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
            } else {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            }
        }
        12 => {
            let dst = xav_i1(ins);
            let imm = xav_i2(ins);
            if ((imm == 8) &&
                (!prev_ins.is_none()) &&
                (head(prev_ins) == 35) &&
                (xav_i1(prev_ins) == dst) &&
                (xav_i2(prev_ins) == 8) &&
                al_truthy(&(xav_amir_hdr_has_p(prev_aux, dst)))) {
                (xav_vk_set(vk, dst, 1), rslots, xav_nfx_clr(nfx, dst))
            } else {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            }
        }
        26 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            let is_bad = al_or(
                xav_amir_nfx_ptr_p(nfx, cd, d),
                || al_or(
                    xav_amir_nfx_ptr_p(nfx, cd, s),
                    || al_or(xav_amir_adr_reg_p(d, amask, aux, fpm, cd), || xav_amir_adr_reg_p(s, amask, aux, fpm, cd))
                )
            );
            let is_fx_and = if (!al_truthy(&(is_bad))) {
                al_or(xav_amir_fx_has_p(aux, d), || xav_amir_fx_has_p(aux, s))
            } else {
                None
            };
            if al_truthy(&(is_bad)) {
                (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
            } else if al_truthy(&(is_fx_and)) {
                (xav_vk_set(vk, d, 1), rslots, xav_nfx_clr(nfx, d))
            } else {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            }
        }
        37 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            let is_adr = al_or(xav_amir_adr_reg_p(d, amask, aux, fpm, cd), || xav_amir_adr_reg_p(s, amask, aux, fpm, cd));
            let is_fx_prod = if (!al_truthy(&(is_adr))) {
                al_or(
                    xav_amir_fx_has_p(aux, d),
                    || al_or(xav_amir_fx_has_p(aux, s), || xav_amir_dec_prod_p(aux, vk, nfx, d, s))
                )
            } else {
                None
            };
            if al_truthy(&(is_adr)) {
                (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
            } else if al_truthy(&(is_fx_prod)) {
                (xav_vk_set(vk, d, 1), rslots, xav_nfx_clr(nfx, d))
            } else {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            }
        }
        11 => {
            let dst = xav_i1(ins);
            let imm = xav_i2(ins);
            if ((!((amask & xav_bitm(dst)) == 0)) && (imm >= 1) && (imm <= 6)) {
                (xav_vk_set(vk, dst, 1), rslots, xav_nfx_set(nfx, dst))
            } else {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            }
        }
        14 => {
            let dst = xav_i1(ins);
            let base = xav_i2(ins);
            let disp = xav_i3(ins);
            if ((!((amask & xav_bitm(base)) == 0)) && numberp(disp) && (disp >= 1) && (disp <= 6)) {
                (xav_vk_set(vk, dst, 1), rslots, xav_nfx_set(nfx, dst))
            } else if ((disp == -8) &&
                (!prev_ins.is_none()) &&
                (head(prev_ins) == 35) &&
                (xav_i1(prev_ins) == base) &&
                (xav_i2(prev_ins) == 8) &&
                al_truthy(&(xav_amir_hdr_has_p(prev_aux, base)))) {
                (xav_vk_set(vk, dst, 1), rslots, xav_nfx_clr(nfx, dst))
            } else if ((base == 12) && ((amask & 4096) == 0)) {
                xav_amir_vk_lea_borrowed_r12(dst, disp, prev_ins, vk, rslots, nfx, code_lbls)
            } else {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            }
        }
        2 => {
            let dst = xav_i1(ins);
            let base = xav_i2(ins);
            let off = xav_i3(ins);
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if al_eq(be, sym("raw")) {
                (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
            } else if (al_truthy(&(framed)) && numberp(be)) {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                (xav_vk_set(
                    vk,
                    dst,
                    xav_frame_load_kind(roff, -16, rslots, xav_amir_is_gc_slot_p(framed, has_pushi, nslots, roff))
                ), rslots, xav_nfx_put(
                    nfx,
                    dst,
                    if ((roff & 7) == 0) {
                        {
                            let rt = xav_rs_get(rslots, roff);
                            (al_eq(rt, sym("nfx")) || al_eq(rt, sym("nfx-nil")))
                        }
                    } else {
                        None
                    }
                ))
            } else if numberp(be) {
                (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
            } else {
                (xav_vk_set(vk, dst, 3), rslots, xav_nfx_clr(nfx, dst))
            }
        }
        3 => {
            let b = xav_i1(ins);
            if (al_truthy(&(xav_fpm_bare_p(fpm))) && (!(b == 4)) && (!(b == 5))) {
                (vk, rslots, nfx)
            } else {
                xav_amir_vk_mov_mr(ins, rsp, framed, amask, aux, vk, rslots, nfx, fpm, cd)
            }
        }
        _ => {
            xav_amir_update_vkind_b(ins, prev_ins, prev_vk, prev_aux, prev_nfx, rsp, framed, has_pushi, nslots, amask, aux, vk, rslots, nfx, code_lbls, fpm, cd)
        }
    }
}

/// Continues xav-amir-update-vkind for partial, lock RMW and float/SIMD stores over AIR slots; others defer to xav-update-vkind.
// local
fn xav_amir_update_vkind_b(ins: Vec<Val>, prev_ins: Val, prev_vk: i64, prev_aux: i64, prev_nfx: i64, rsp: i64, framed: bool, has_pushi: bool, nslots: i64, amask: i64, aux: i64, vk: i64, rslots: XaiRslotsMap, nfx: i64, code_lbls: XaiStrSet, fpm: XaiFpMap, cd: i64) -> Val {
    let op = head(ins);
    match op {
        39 | 144 | 136 => {
            xav_amir_vk_partial_mr(
                ins,
                {
                    match op {
                        136 => {
                            4
                        }
                        144 => {
                            2
                        }
                        _ => {
                            1
                        }
                    }
                },
                rsp,
                framed,
                amask,
                aux,
                vk,
                rslots,
                nfx,
                fpm,
                cd
            )
        }
        72 | 73 | 74 => {
            let base = xav_i1(ins);
            let off = xav_i2(ins);
            let src = xav_i3(ins);
            let d = (if (op == 74) { 0 } else { src });
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            let fp = (if al_truthy(&(framed)) { numberp(be) } else { None });
            let roff = (if al_truthy(&(fp)) { al_wrap((al_wrap((be + off)) + 8)) } else { 0 });
            let lk = (if al_eq(be, sym("raw")) { 2 } else { (if al_truthy(&(fp)) { xav_frame_load_kind(roff, -16, rslots, xav_amir_is_gc_slot_p(framed, has_pushi, nslots, roff)) } else { (if numberp(be) { 2 } else { 3 }) }) });
            let dk = (if (op == 74) { xav_vk_join1(lk, xav_vk_get(vk, 0)) } else { lk });
            let ln = if al_truthy(&(fp)) {
                if ((roff & 7) == 0) {
                    {
                        let rt = xav_rs_get(rslots, roff);
                        (al_eq(rt, sym("nfx")) || al_eq(rt, sym("nfx-nil")))
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let dnfx = (if (op == 74) { (if al_truthy(&(ln)) { ln } else { xav_nfx_p(nfx, 0) }) } else { ln });
            let nrslots = if al_truthy(&(fp)) {
                xav_amir_rmw_rslots(op, roff, src, amask, aux, nfx, rslots, fpm, cd)
            } else {
                rslots
            };
            (xav_vk_set(vk, d, dk), nrslots, xav_nfx_put(nfx, d, dnfx))
        }
        96 | 98 | 107 | 115 | 122 | 128 | 151 => {
            let base = xav_i1(ins);
            let off = xav_i2(ins);
            let width = {
                match op {
                    115 => {
                        4
                    }
                    96 => {
                        8
                    }
                    98 | 151 => {
                        16
                    }
                    _ => {
                        32
                    }
                }
            };
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if (al_truthy(&(framed)) && numberp(be)) {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                if ((op == 96) && ((roff & 7) == 0) && (roff <= -16)) {
                    (vk, xav_rs_put(rslots, roff, (if al_truthy(&(xav_cd_k57_p(cd))) { sym("adr") } else { true })), nfx)
                } else {
                    let r1 = xav_amir_taint_store_range(roff, al_wrap((roff + width)), rslots);
                    (vk, if (!al_truthy(&(xav_cd_k57_p(cd)))) {
                        r1
                    } else {
                        xav_amir_adr_store_range(xav_align_down_8(roff), al_wrap((roff + width)), r1)
                    }, nfx)
                }
            } else {
                (vk, rslots, nfx)
            }
        }
        63 | 64 => {
            let r = xav_i1(ins);
            if (al_truthy(&(xav_amir_adr_reg_p(0, amask, aux, fpm, cd))) ||
                al_truthy(&(xav_amir_adr_reg_p(r, amask, aux, fpm, cd)))) {
                (xav_vk_set(xav_vk_set(vk, 0, 2), 2, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 0), 2))
            } else {
                xav_update_vkind(
                    ins,
                    prev_ins,
                    prev_vk,
                    prev_nfx,
                    rsp,
                    framed,
                    nslots,
                    vk,
                    rslots,
                    None,
                    nfx,
                    code_lbls,
                    fpm
                )
            }
        }
        _ => {
            xav_update_vkind(
                ins,
                prev_ins,
                prev_vk,
                prev_nfx,
                rsp,
                framed,
                nslots,
                vk,
                rslots,
                None,
                nfx,
                code_lbls,
                fpm
            )
        }
    }
}

/// GPR whose value `ins` copies out of the general registers into memory, a push slot or an XMM register, or -1:
/// every GPR store (qword, dword, word and byte, rip-relative, gs:, indexed, xadd/xchg/cmpxchg), push, and the
/// GPR-to-XMM movq/cvtsi2sd (79/92). A frame address copied there would reload with no frame provenance.
pub fn xav_amir_escape_src(ins: Vec<Val>) -> i64 {
    match head(ins) {
        3 | 39 | 41 | 43 | 45 | 188 | 190 | 248 | 72 | 73 | 74 | 136 | 144 => {
            xav_i3(ins)
        }
        17 | 71 | 79 | 92 | 259 => {
            xav_i2(ins)
        }
        18 => {
            xav_i1(ins)
        }
        243 | 244 => {
            0
        }
        _ => {
            -1
        }
    }
}

/// The only frame addresses a GPR may hand out: the canonical prologue `push rbp` (the caller's frame pointer, checked
/// by the push rules), rbp and rsp saved into the free catch record h.catch.enter fills (`[slot+8]` and `[slot+16]`
/// through an exact 'cslot base, see xav-fpm-tc-kind; never a copy, a lea result or another register), and the
/// multi-value marker `gs:[224]` set to the caller's post-return rsp (exactly entry_rsp + 8).
pub fn xav_amir_escape_allowed_p(ins: Vec<Val>, rsp: i64, framed: bool, fpm: XaiFpMap) -> bool {
    let op = head(ins);
    if (op == 18) {
        (xav_i1(ins) == 5)
    } else if (op == 3) {
        (
            al_eq(xav_fpm_tc_kind(fpm, xav_i1(ins)), sym("cslot")) &&
            (((xav_i2(ins) == 8) && (xav_i3(ins) == 5)) || ((xav_i2(ins) == 16) && (xav_i3(ins) == 4)))
        )
    } else if (op == 71) {
        ((xav_i1(ins) == 224) && (xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm) == 8))
    } else {
        None
    }
}

/// Frame-escape check: "", or why `ins` copies a frame-derived GPR out of the register file outside
/// xav-amir-escape-allowed-p (its reload, pop or XMM round trip would carry no frame provenance).
pub fn xav_amir_escape_err(ins: Vec<Val>, rsp: i64, framed: bool, fpm: XaiFpMap) -> String {
    let src = xav_amir_escape_src(ins);
    if (src < 0) {
        ""
    } else if (xav_fp_base_ea(src, rsp, framed, fpm)).is_none() {
        ""
    } else if al_truthy(&(xav_amir_escape_allowed_p(ins, rsp, framed, fpm))) {
        ""
    } else if (head(ins) == 18) {
        "frame-derived address escapes through push"
    } else if ((head(ins) == 79) || (head(ins) == 92) || (head(ins) == 259)) {
        "frame-derived address escapes into an XMM register"
    } else {
        "frame-derived address escapes through a memory store"
    }
}

/// TC escape check: "" or why `ins` copies a TC-derived GPR (any kind, offset or 'raw) out of the register file,
/// where a reload, pop or XMM round trip would carry no TC provenance. The only exits are the h.catch.enter prev link
/// (an exact 'ctop stored at `[cslot+0]`) and gs:[208] (xav-amir-implicit-mem-err admits only an exact 'cslot or
/// 'cprev there).
pub fn xav_amir_tc_escape_err(ins: Vec<Val>, fpm: XaiFpMap) -> String {
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        ""
    } else {
        let src = xav_amir_escape_src(ins);
        let op = head(ins);
        if (src < 0) {
            ""
        } else if (xav_fpm_tc_prov(fpm, src)).is_none() {
            ""
        } else if ((op == 3) &&
            al_eq(xav_fpm_tc_kind(fpm, xav_i1(ins)), sym("cslot")) &&
            (xav_i2(ins) == 0) &&
            al_eq(xav_fpm_tc_kind(fpm, src), sym("ctop"))) {
            ""
        } else if ((op == 71) && (xav_i1(ins) == 208)) {
            ""
        } else if (op == 18) {
            "thread-context address escapes through push"
        } else if ((op == 79) || (op == 92) || (op == 259)) {
            "thread-context address escapes into an XMM register"
        } else {
            "thread-context address escapes through a memory store"
        }
    }
}

/// True when unprivileged MIR store `ins` (through a 'tcb base, or directly with `gs:` op 71/150) may write the
/// thread-context bytes `[off, off+w)`: mv-count and mv-marker gs:[216..232) (a write there forgets the multi-value
/// proofs, xav-amir-step-inst), mv-roots gs:[232..264), the sandbox fuel gs:[328] only as the direct qword `mov` the
/// fuel tick makes (whose value xav-amir-cfi-sink-err requires to be the current fuel minus a positive immediate, so
/// guest code can never reset or raise its budget), extra-args gs:[512..8704),
/// extra-argc gs:[200] only as an immediate qword count in 0..1024 (every collection scans gs:[512 .. 512 + 8*count) as
/// roots, so a larger count would make it scan the catch records, the arena stack and memory past the TC block), and,
/// as the direct qword stores of exactly r12 / r13 that `call.ext` makes, the FFI heap pointer and limit gs:[70016] /
/// gs:[70024]. Every other byte is runtime state no unprivileged code may write: the TC base, the GC heap words, the
/// sandbox mode, budgets and xa-try / rt_sb_longjmp unwind record gs:[320..512) (saved rbp, rsp, rip, rbx, r14, r15),
/// the capability mask, the stack limits, the actor hook and arena words, both catch-record stacks and the FFI frame
/// chain; gs:[208] has its own catch-record rules.
pub fn xav_tc_writable_p(ins: Vec<Val>, off: i64, w: i64) -> bool {
    let op = head(ins);
    let end = al_wrap((off + w));
    let imm = (if (op == 150) { nth(2, ins) } else { (if (op == 142) { nth(3, ins) } else { None }) });
    (
        ((off >= 216) && (end <= 264)) ||
        (
            ((op == 71) && (off == 328)) ||
            (
                ((off >= 512) && (end <= 8704)) ||
                (
                    ((off == 200) && ((w == 8) && (numberp(imm) && ((imm >= 0) && (imm <= 1024))))) ||
                    (
                        ((op == 71) && ((off == 70016) && (nth(2, ins) == 12))) ||
                        ((op == 71) && ((off == 70024) && (nth(2, ins) == 13)))
                    )
                )
            )
        )
    )
}

/// True when the `w` thread-context bytes at `off` overlap extra-argc gs:[200], the GC root count of extra-args.
// local
fn xav_tc_argc_overlap_p(off: i64, w: i64) -> bool {
    ((off < 208) && (al_wrap((off + w)) > 200))
}

/// Write check for a `w`-byte store at `[base+disp]` through a TC-derived base: "" or why it is refused. An unknown
/// base, offset or displacement fails closed, and so does any write into an active catch record ('ctop, 'cprev);
/// through 'tcb a write may not touch gs:[0], the catch chain gs:[208], either catch-record stack, bytes outside the
/// 128 KiB TC block or any other word outside xav-tc-writable-p; through 'cslot it must fill one field of the free
/// record as h.catch.enter does (xav-amir-cslot-write-err).
pub fn xav_amir_tc_write_err(ins: Vec<Val>, base: i64, disp: Val, w: i64, fpm: XaiFpMap, hlbl_p: bool) -> String {
    let p = xav_fpm_tc_prov(fpm, base);
    if p.is_none() {
        ""
    } else if ((!pairp(p)) ||
        (!numberp(tail(p))) ||
        (!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000)))) {
        "store through thread-context address of unknown offset"
    } else {
        let e = al_wrap((tail(p) + disp));
        let end = al_wrap((e + w));
        if al_eq(head(p), sym("tcb")) {
            if ((e < 8) && (end > 0)) {
                "forbidden write to thread-context base gs:[0]"
            } else if ((e < 216) && (end > 208)) {
                "catch chain gs:[208] set to a value that is not a catch record"
            } else if al_truthy(&(xav_tc_catch_stack_overlap_p(e, w))) {
                "forbidden write into the catch-record stack through gs:[0]"
            } else if ((e < 0) || (end > 131072)) {
                "store through thread-context address outside the TC block"
            } else if al_truthy(&(xav_tc_writable_p(ins, e, w))) {
                ""
            } else if al_truthy(&(xav_tc_argc_overlap_p(e, w))) {
                "extra-argc gs:[200] set to anything but an immediate count in 0..1024"
            } else {
                concat("forbidden write to private thread-context slot gs:[", e.to_string(), "] through gs:[0]")
            }
        } else if al_eq(head(p), sym("cslot")) {
            xav_amir_cslot_write_err(ins, e, w, fpm, hlbl_p)
        } else {
            "forbidden write into an active catch record"
        }
    }
}

/// Free catch-record write check at record offset `e` (`w` bytes) through 'cslot: only a qword `mov` filling one of the
/// four h.catch.enter fields with its value, the prev link (an exact 'ctop), rbp, rsp or the handler (`hlbl-p`: a local
/// code label materialized by lea-rip earlier in the block, which xav-amir-exec-blk gives a catch edge), so an unwind
/// can neither restore a forged rbp/rsp nor resume at an unverified address on this frame's stack; and only once the
/// free slot is proven inside the catch-record stack (fpm key 34 'cbound: the chain is empty, or the h.catch.enter
/// depth check passed, xav-amir-cbound-blk), so a record never lands on the TC words past the stack's end.
pub fn xav_amir_cslot_write_err(ins: Vec<Val>, e: i64, w: i64, fpm: XaiFpMap, hlbl_p: bool) -> String {
    let src = (if (head(ins) == 3) { nth(3, ins) } else { -1 });
    if ((src < 0) || (!(w == 8))) {
        "malformed write into the free catch record"
    } else if ((e == 0) && (!(al_eq(xav_fpm_tc_kind(fpm, src), sym("ctop"))))) {
        "catch record prev link is not the catch chain top"
    } else if ((e == 8) && (!(src == 5))) {
        "catch record saved rbp is not rbp"
    } else if ((e == 16) && (!(src == 4))) {
        "catch record saved rsp is not rsp"
    } else if ((e == 24) && (!al_truthy(&(hlbl_p)))) {
        "catch record handler is not a local code label"
    } else if (!((e == 0) || (e == 8) || (e == 16) || (e == 24))) {
        "malformed write into the free catch record"
    } else if (!(al_eq(al_map_get_or(fpm, 34, None), sym("cbound")))) {
        "catch record slot not proven inside the catch-record stack (missing catch depth check)"
    } else {
        ""
    }
}

/// Install check for gs:[208] := the free 'cslot: "" when all four h.catch.enter fields of this record were written
/// since gs:[208] last changed (fpm key 33, xav-amir-cslot-fill-step) and its saved rsp is the rsp at the lea-rip of
/// its handler; else why not, since an unwind would restore a stale rbp/rsp/handler or an rsp the handler was not
/// materialized for.
pub fn xav_amir_cslot_install_err(fpm: XaiFpMap) -> String {
    let fs = al_map_get_or(fpm, 33, None);
    if (!(pairp(fs) && (nth(0, fs) == 15))) {
        "catch record installed before its four h.catch.enter fields were written"
    } else if (!(nth(1, fs) == nth(2, fs))) {
        "catch record saved rsp differs from the rsp of its handler's catch edge"
    } else {
        ""
    }
}

/// Fill state of the free catch record after `ins` (fpm key 33, `(mask saved-rsp handler-rsp handler-label)`), from the
/// state `fpm` before it into `fpm1`: a `mov` through a 'cslot base (already checked by xav-amir-cslot-write-err)
/// records the h.catch.enter field it filled (bit 1 prev link, 2 rbp, 4 rsp, 8 handler), the rsp it saved, and for the
/// handler the rsp at its lea-rip and its local label (the 4th and 3rd elements of the synthetic lea-rip `prev-ins`,
/// xav-amir-lrip-prev), which xav-amir-cstack-step pushes on the catch stack at the install.
pub fn xav_amir_cslot_fill_step(ins: Vec<Val>, prev_ins: Val, rsp: i64, fpm: XaiFpMap, fpm1: XaiFpMap) -> XaiFpMap {
    let p = (if (head(ins) == 3) { xav_fpm_tc_prov(fpm, nth(1, ins)) } else { None });
    let disp = nth(2, ins);
    if (!(pairp(p) &&
        al_eq(head(p), sym("cslot")) &&
        numberp(tail(p)) &&
        numberp(disp) &&
        (disp >= -1000000000) &&
        (disp <= 1000000000))) {
        fpm1
    } else {
        let e = al_wrap((tail(p) + disp));
        let old = al_map_get_or(fpm, 33, None);
        let fs = (if pairp(old) { old } else { vec![0, None, None, None] });
        let mask = nth(0, fs);
        if (e == 0) {
            map_put(fpm1, 33, vec![(mask | 1), nth(1, fs), nth(2, fs), nth(3, fs)])
        } else if (e == 8) {
            map_put(fpm1, 33, vec![(mask | 2), nth(1, fs), nth(2, fs), nth(3, fs)])
        } else if (e == 16) {
            map_put(fpm1, 33, vec![(mask | 4), rsp, nth(2, fs), nth(3, fs)])
        } else if (e == 24) {
            map_put(fpm1, 33, vec![
                (mask | 8),
                nth(1, fs),
                (if (pairp(prev_ins) && (xav_list_len(prev_ins) >= 4)) { nth(3, prev_ins) } else { rsp }),
                (if pairp(prev_ins) { nth(2, prev_ins) } else { None })
            ])
        } else {
            fpm1
        }
    }
}

/// Catch stack after `ins` (fpm key 35: the records this function installed and has not popped, innermost first, each
/// `(handler-label . saved-rsp)`), from the state `fpm` before it into `fpm1`: gs:[208] := the free 'cslot (its install
/// check passed) pushes the record, gs:[208] := 'cprev pops the innermost one (xav-amir-implicit-mem-err refuses a pop
/// of a record this function did not install). Every verified function returns or tail-jumps with an empty catch stack,
/// so a call leaves gs:[208] as it was and an unwind into a handler of this function comes only from its own throw
/// points (xav-amir-throw-edge).
pub fn xav_amir_cstack_step(ins: Vec<Val>, fpm: XaiFpMap, fpm1: XaiFpMap) -> XaiFpMap {
    if (!((head(ins) == 71) && (nth(1, ins) == 208))) {
        fpm1
    } else {
        let kind = xav_fpm_tc_kind(fpm, nth(2, ins));
        let cs = al_map_get_or(fpm, 35, None);
        if al_eq(kind, sym("cslot")) {
            let fs = al_map_get_or(fpm, 33, None);
            map_put(fpm1, 35, cons(cons(nth(3, fs), nth(1, fs)), cs))
        } else if (al_eq(kind, sym("cprev")) && pairp(cs)) {
            if pairp(tail(cs)) {
                map_put(fpm1, 35, tail(cs))
            } else if fpm1.contains_key(35) {
                map_del(fpm1, 35)
            } else {
                fpm1
            }
        } else {
            fpm1
        }
    }
}

/// True when mov-mr `ins` stores the register that `prev-ins` (the same-block lea-rip provenance, xav-amir-lrip-prev)
/// just loaded with the address of a non-entry local block label: the only handler a catch record may name (the entry
/// block is entered only by calls and tail transfers, so it gets no handler registration edge, xav-amir-exec-blk).
pub fn xav_amir_hlbl_p(ins: Vec<Val>, prev_ins: Val, l2b: XaiStrIntMap) -> bool {
    if (head(ins) == 3) {
        if pairp(prev_ins) {
            if al_eq(head(prev_ins), 15) {
                if (nth(1, prev_ins) == nth(3, ins)) {
                    if (stringp(nth(2, prev_ins)) || numberp(nth(2, prev_ins))) {
                        {
                            let k = xav_lbl_key(nth(2, prev_ins));
                            (l2b.contains_key(k) && (l2b.get(k) > 0))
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

/// Direct `gs:` store check (op 71/150) at an offset outside gs:[0..8) and the catch chain gs:[201..216), which
/// xav-amir-implicit-mem-err checks first: "" or why it is refused (either catch-record stack, bytes outside the TC
/// block, or any word outside xav-tc-writable-p).
pub fn xav_amir_gs_store_err(ins: Vec<Val>) -> String {
    let off = nth(1, ins);
    if (!numberp(off)) {
        "direct gs: write at a non-constant offset"
    } else if al_truthy(&(xav_tc_catch_stack_overlap_p(off, 8))) {
        "forbidden direct gs: write into the catch-record stack"
    } else if ((off < 0) || (al_wrap((off + 8)) > 131072)) {
        "direct gs: write outside the 128 KiB thread-context block"
    } else if al_truthy(&(xav_tc_writable_p(ins, off, 8))) {
        ""
    } else if al_truthy(&(xav_tc_argc_overlap_p(off, 8))) {
        "extra-argc gs:[200] set to anything but an immediate count in 0..1024"
    } else {
        concat("forbidden direct gs: write to private thread-context slot gs:[", off.to_string(), "]")
    }
}

/// Memory written behind the frame checks' back: a frame or thread-context address, or a local code label or jump-table
/// address (fpm key 36), handed to an instruction that copies or writes through it on its own (`rep movs` via rsi and
/// rdi; `syscall` via the pointer arguments rdi, rsi, rdx, r10, r8 and r9), an exact label address (fpm key 37) as a
/// `rep movs` pointer (the destination rdi or the source rsi) or a `syscall` argument (whose result the kernel may set
/// to it, unmarked), and direct `gs:` stores (op 71/150),
/// checked like stores through 'tcb: never the thread-context self-pointer `gs:[0]`, a catch chain `gs:[208]` written
/// unaligned or set to anything but a catch record ('cprev popping a record this function installed, or a 'cslot
/// record whose four fields are written and consistent, xav-amir-cslot-install-err; never 0, which would drop the
/// callers' records), which would turn the catch-record save of rbp/rsp into a store anywhere, and no other word
/// outside xav-tc-writable-p (xav-amir-gs-store-err). "", or why.
pub fn xav_amir_implicit_mem_err(ins: Vec<Val>, fpm: XaiFpMap) -> String {
    let op = head(ins);
    match op {
        54 | 55 => {
            if (!((xav_fp_mask(fpm) & 192) == 0)) {
                "rep movs through a frame-derived rsi/rdi"
            } else if al_truthy(&(xav_tc_any_p(fpm, 192, 0))) {
                "rep movs through a thread-context rsi/rdi"
            } else if ((fpm.len() > 0) && (!((al_map_get_or(fpm, 36, 0) & 192) == 0))) {
                "rep movs through a local code label or jump-table rsi/rdi"
            } else if ((fpm.len() > 0) && (!((al_map_get_or(fpm, 37, 0) & 128) == 0))) {
                "rep movs writes through a rip-relative label address in rdi"
            } else if ((fpm.len() > 0) && (!((al_map_get_or(fpm, 37, 0) & 64) == 0))) {
                "rep movs reads through a rip-relative label address in rsi"
            } else {
                ""
            }
        }
        243 | 244 => {
            if (!((xav_fp_mask(fpm) & 128) == 0)) {
                "rep stos through a frame-derived rdi"
            } else if al_truthy(&(xav_tc_any_p(fpm, 128, 0))) {
                "rep stos through a thread-context rdi"
            } else if ((fpm.len() > 0) && (!((al_map_get_or(fpm, 36, 0) & 128) == 0))) {
                "rep stos through a local code label or jump-table rdi"
            } else if ((fpm.len() > 0) && (!((al_map_get_or(fpm, 37, 0) & 128) == 0))) {
                "rep stos writes through a rip-relative label address in rdi"
            } else {
                ""
            }
        }
        53 => {
            if (!((xav_fp_mask(fpm) & 1988) == 0)) {
                "frame-derived address passed to syscall"
            } else if al_truthy(&(xav_tc_any_p(fpm, 1988, 0))) {
                "thread-context address passed to syscall"
            } else if ((fpm.len() > 0) && (!((al_map_get_or(fpm, 36, 0) & 1988) == 0))) {
                "local code label passed to syscall"
            } else if ((fpm.len() > 0) && (!((al_map_get_or(fpm, 37, 0) & 1988) == 0))) {
                "rip-relative label address passed to syscall"
            } else {
                ""
            }
        }
        71 | 150 => {
            let off = xav_i1(ins);
            if (numberp(off) && (off > -8) && (off < 8)) {
                "forbidden write to thread-context base gs:[0]"
            } else if ((op == 71) &&
                numberp(off) &&
                (off > 200) &&
                (off < 216) &&
                ((!(off == 208)) ||
                    ((!(al_eq(xav_fpm_tc_kind(fpm, xav_i2(ins)), sym("cslot")))) &&
                        (!(al_eq(xav_fpm_tc_kind(fpm, xav_i2(ins)), sym("cprev"))))))) {
                "catch chain gs:[208] set to a value that is not a catch record"
            } else if ((op == 150) && numberp(off) && (off > 200) && (off < 216)) {
                "catch chain gs:[208] cleared or set to a value that is not a catch record"
            } else if ((op == 71) && (off == 208) && al_eq(xav_fpm_tc_kind(fpm, xav_i2(ins)), sym("cslot"))) {
                xav_amir_cslot_install_err(fpm)
            } else if ((op == 71) && (off == 208) && (al_map_get_or(fpm, 35, None)).is_none()) {
                "catch chain gs:[208] popped below the catch records this function installed"
            } else if (off == 208) {
                ""
            } else {
                xav_amir_gs_store_err(ins)
            }
        }
        _ => {
            ""
        }
    }
}

/// Running-count frames: return the rbp-relative offset if `ins` computes an address inside an uncounted GC slot
/// `[-8*(meta-ngc+1) .. gc-lo)` in a non-rbp/rsp GPR via `lea` (14), `add` (11), `sub` (12), `mov` (1), or `cmovcc` (76).
// local
fn xav_amir_uncounted_gc_addr_off(ins: Vec<Val>, rsp: i64, framed: bool, fpm: XaiFpMap, meta_ngc: i64, gc_lo: i64) -> Option<i64> {
    let op = head(ins);
    let fea = {
        match op {
            14 => {
                let d = nth(1, ins);
                if ((d == 4) || (d == 5)) {
                    None
                } else {
                    let be = xav_fp_base_ea(nth(2, ins), rsp, framed, fpm);
                    if numberp(be) {
                        xav_fpm_add_off(be, nth(3, ins))
                    } else {
                        None
                    }
                }
            }
            11 => {
                let d = nth(1, ins);
                if ((!(d == 4)) && (!(d == 5)) && fpm.contains_key(d)) {
                    let be = fpm.get(d);
                    if numberp(be) {
                        xav_fpm_add_off(be, nth(2, ins))
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
            12 => {
                let d = nth(1, ins);
                let imm = nth(2, ins);
                if ((!(d == 4)) &&
                    (!(d == 5)) &&
                    fpm.contains_key(d) &&
                    numberp(imm) &&
                    (imm >= -1000000000) &&
                    (imm <= 1000000000)) {
                    let be = fpm.get(d);
                    if numberp(be) {
                        xav_fpm_add_off(be, al_wrap((0 - imm)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
            1 => {
                let d = nth(1, ins);
                if ((d == 4) || (d == 5)) {
                    None
                } else {
                    xav_fp_base_ea(nth(2, ins), rsp, framed, fpm)
                }
            }
            76 => {
                let d = nth(2, ins);
                if ((d == 4) || (d == 5)) {
                    None
                } else {
                    xav_fp_base_ea(nth(3, ins), rsp, framed, fpm)
                }
            }
            _ => {
                None
            }
        }
    };
    if numberp(fea) {
        let loff = al_wrap((fea + 8));
        if ((loff >= al_wrap((-8 * al_wrap((meta_ngc + 1))))) && (loff < gc_lo)) {
            loff
        } else {
            None
        }
    } else {
        None
    }
}

/// Running-count frames: return an error suffix (or `""`) if any GPR in `fpm` points into an uncounted GC slot
/// `[-8*(meta-ngc+1) .. gc-lo)` (address formed at a higher count and kept across a count-lowering store) or if a
/// SysV call-argument register (`rax/rcx/rdx/rsi/rdi/r8/r9`) holds a frame address of unknown offset (`'raw`) while
/// uncounted GC slots exist (`nslots < meta-ngc`), blocking ALU/`lea-sib` bypasses of the uncounted GC-slot check.
// local
fn xav_amir_fpm_uncounted_gc_err(fpm: XaiFpMap, r: i64, nslots: i64, meta_ngc: i64, gc_lo: i64) -> String {
    if ((r >= 16) || al_truthy(&(xav_fpm_bare_p(fpm)))) {
        ""
    } else if fpm.contains_key(r) {
        let v = fpm.get(r);
        if numberp(v) {
            let loff = al_wrap((v + 8));
            if ((loff >= al_wrap((-8 * al_wrap((meta_ngc + 1))))) && (loff < gc_lo)) {
                concat("address of GC slot [rbp", loff.to_string(), "] escapes outside the counted window (nslots=", nslots.to_string(), ")")
            } else {
                xav_amir_fpm_uncounted_gc_err(fpm, al_wrap((r + 1)), nslots, meta_ngc, gc_lo)
            }
        } else if (al_eq(v, sym("raw")) && (nslots < meta_ngc) && (!((967 & xav_bit(r)) == 0))) {
            concat("frame-derived address of unknown offset in ", xav_reg_name(r), " escapes at GC call outside the counted window (nslots=", nslots.to_string(), ")")
        } else {
            xav_amir_fpm_uncounted_gc_err(fpm, al_wrap((r + 1)), nslots, meta_ngc, gc_lo)
        }
    } else {
        xav_amir_fpm_uncounted_gc_err(fpm, al_wrap((r + 1)), nslots, meta_ngc, gc_lo)
    }
}

/// True when a `w`-byte store at `[base+disp]` goes through a 'tcb base into the multi-value words gs:[208..232)
/// (mv-count gs:[216], mv-marker gs:[224]), whose proofs (flags 4096/8192/16384) assume only a callee's return set
/// them, so the store must forget them like a direct `gs:` store does.
pub fn xav_amir_tcb_mv_write_p(fpm: XaiFpMap, base: i64, disp: Val, w: i64) -> bool {
    let p = xav_fpm_tc_prov(fpm, base);
    if pairp(p) {
        if al_eq(head(p), sym("tcb")) {
            if numberp(tail(p)) {
                if numberp(disp) {
                    if (disp >= -1000000000) {
                        if (disp <= 1000000000) {
                            {
                                let e = al_wrap((tail(p) + disp));
                                ((e < 232) && (al_wrap((e + w)) > 208))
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
}

/// Provenance state in which `ins` is stepped when it completes a pair whose result never depends on the old value of
/// its destination `d`: `setcc d` + `movzx d` (0 or 1), and `bsf`/`bsr d, s` + `cmove d, t` with `s` and `t` both
/// distinct from `d` (a zero source, the only case where bsf/bsr keep `d`, takes `t`). `d` then carries only what the
/// first instruction derived from `s` ('raw of each kind `s` has), so the destination read of xav-amir-rw-masks taints
/// only where the old value can survive; any other instruction is stepped in `fpm` itself.
pub fn xav_amir_pair_fpm(ins: Vec<Val>, prev_ins: Val, fpm: XaiFpMap) -> XaiFpMap {
    let op = head(ins);
    if al_truthy(&(xav_amir_bsx_nz_p(ins, fpm))) {
        let d = nth(1, ins);
        let s = nth(2, ins);
        let f0 = xav_fpm_del_mask(fpm, xav_bit(d));
        let f1 = (if ((xav_fp_mask(fpm) & xav_bit(s)) == 0) { f0 } else { map_put(f0, d, sym("raw")) });
        if fpm.contains_key(al_wrap((s + 16))) {
            map_put(f1, al_wrap((d + 16)), sym("raw"))
        } else {
            f1
        }
    } else if (!pairp(prev_ins)) {
        fpm
    } else if ((op == 141) && al_eq(head(prev_ins), 140) && (nth(2, prev_ins) == nth(1, ins))) {
        xav_fpm_del_mask(fpm, xav_bit(nth(1, ins)))
    } else if al_truthy(&(xav_amir_bsx_cmove_p(ins, prev_ins))) {
        let d = nth(2, ins);
        let s = nth(2, prev_ins);
        let f0 = xav_fpm_del_mask(fpm, xav_bit(d));
        let f1 = (if ((xav_fp_mask(fpm) & xav_bit(s)) == 0) { f0 } else { map_put(f0, d, sym("raw")) });
        if fpm.contains_key(al_wrap((s + 16))) {
            map_put(f1, al_wrap((d + 16)), sym("raw"))
        } else {
            f1
        }
    } else {
        fpm
    }
}

/// `fpm` at an unwind for every GPR of `mask` from `r` up (the caller-saved GPRs a runtime call on the unwind path may
/// write): such a register holds either its old value or a runtime one, so one that held a frame or TC pointer becomes
/// a pointer of that kind and unknown offset ('raw) rather than untracked (a handler must not receive an rbp copy or the
/// TC base laundered), and an untracked one stays untracked.
pub fn xav_fpm_call_clobber(fpm: XaiFpMap, mask: i64, r: i64) -> XaiFpMap {
    if ((r >= 16) || al_truthy(&(xav_fpm_bare_p(fpm)))) {
        fpm
    } else if ((mask & xav_bit(r)) == 0) {
        xav_fpm_call_clobber(fpm, mask, al_wrap((r + 1)))
    } else {
        let f1 = (if fpm.contains_key(r) { map_put(fpm, r, sym("raw")) } else { fpm });
        let f2 = if f1.contains_key(al_wrap((r + 16))) {
            map_put(f1, al_wrap((r + 16)), sym("raw"))
        } else {
            f1
        };
        xav_fpm_call_clobber(f2, mask, al_wrap((r + 1)))
    }
}

/// True when GPR `r` of state `st` may be handed to a catch handler as a catch-return value: no frame or TC provenance,
/// no local code label or exact label address (fpm keys 36, 37), no defense-in-depth R2-03 extra address mark (`cd.adr`,
/// where all current `cd.adr` producers also leave vk raw: the handler receives it in an unmarked rax, see
/// xav-amir-handler-st), no call-clobbered dead value (`cd.dead`), and a value the handler may root (tagged or any),
/// never a raw or uninitialized word (a forged word stays forged in the handler, xav-amir-handler-dlv-cfi).
pub fn xav_amir_deliver_ok_p(st: XaiAmirSt, r: i64) -> bool {
    let fpm = al_at(st, 10);
    let cd = al_at(st, 13);
    let b = xav_bitm(r);
    let k = xav_vk_get(al_at(st, 5), r);
    if al_truthy(&(al_or(
            xav_fpm_bare_p(fpm),
            || (
                (!fpm.contains_key(r)) &&
                (
                    (!(fpm.contains_key(al_wrap((r + 16))))) &&
                    (((al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0)) & b) == 0)
                )
            )
        ))) {
        ((((xav_cd_dead(cd) | xav_cd_adr(cd)) & b) == 0) && ((k == 1) || (k == 3)))
    } else {
        None
    }
}

/// "" or why state `st` may not deliver a `k`-value h.catch-ret: the handler takes rdi (copied into rax) as a tagged
/// value with no provenance or code-label mark and, once its multi-value count check passes, rdx, rcx and r8 as the
/// 2nd..4th values (xav-amir-handler-st), so each delivered register must pass xav-amir-deliver-ok-p (rt_unwind_return
/// delivers rdi alone and clears the multi-value marker).
pub fn xav_amir_deliver_err(st: XaiAmirSt, k: i64) -> String {
    let r = (if (!(al_truthy(&(xav_amir_deliver_ok_p(st, 7))))) { 7 } else { (if ((k >= 2) && (!(al_truthy(&(xav_amir_deliver_ok_p(st, 2)))))) { 2 } else { (if ((k >= 3) && (!(al_truthy(&(xav_amir_deliver_ok_p(st, 1)))))) { 1 } else { (if ((k >= 4) && (!(al_truthy(&(xav_amir_deliver_ok_p(st, 8)))))) { 8 } else { -1 }) }) }) });
    if (r < 0) {
        ""
    } else if (!(((al_map_get_or(al_at(st, 10), 36, 0) | al_map_get_or(al_at(st, 10), 37, 0)) & xav_bitm(r)) == 0)) {
        concat("catch-return value ", xav_reg_name(r), " is a local code label or label address")
    } else if (!((xav_cd_dead(al_at(st, 13)) & xav_bitm(r)) == 0)) {
        concat("catch-return value ", xav_reg_name(r), " is a call-clobbered dead register")
    } else {
        concat("catch-return value ", xav_reg_name(r), " is a frame or thread-context pointer or a raw word")
    }
}

/// Clear the GPR bits of `mask` from the local-code-label and exact-label-address register masks (fpm keys 36 and 37),
/// removing a key when it becomes zero.
// local
fn xav_amir_llbl_clr(fpm: XaiFpMap, mask: i64) -> XaiFpMap {
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        fpm
    } else {
        let keep = ((mask ^ 65535) & 65535);
        let m0 = al_map_get_or(fpm, 36, 0);
        let e0 = al_map_get_or(fpm, 37, 0);
        let m1 = (m0 & keep);
        let e1 = (e0 & keep);
        let f1 = (if (m0 == m1) { fpm } else { (if (m1 == 0) { map_del(fpm, 36) } else { map_put(fpm, 36, m1) }) });
        if (e0 == e1) {
            f1
        } else if (e1 == 0) {
            map_del(f1, 37)
        } else {
            map_put(f1, 37, e1)
        }
    }
}

/// True when GPR `r` holds a local code label or a pointer into a jump table or a local label (fpm key 36): such a
/// register may not reach an indirect transfer, be stored, or serve as a load or store address (xav-amir-llbl-step).
// local
fn xav_amir_llbl_reg_p(fpm: XaiFpMap, r: Val) -> bool {
    (
        (fpm.len() > 0) &&
        (numberp(r) && ((r >= 0) && ((r < 16) && (!((al_map_get_or(fpm, 36, 0) & xav_bitm(r)) == 0)))))
    )
}

/// True when GPR `r` may hold the exact address of a rip-relative label (fpm key 37): user code never reads or writes
/// through one (xav-amir-step-inst; AIR MIR reads a static object only through its tagged pointer), so no runtime
/// `.data`/`.bss` word, static object header or code byte is a user load or store target.
// local
fn xav_amir_elbl_reg_p(fpm: XaiFpMap, r: Val) -> bool {
    (
        (fpm.len() > 0) &&
        (numberp(r) && ((r >= 0) && ((r < 16) && (!((al_map_get_or(fpm, 37, 0) & xav_bitm(r)) == 0)))))
    )
}

/// True when the rip-relative label `lbl` names a non-entry local block label (`l2b[lbl] > 0`, e.g. a catch handler)
/// or a jump table (`xjtbl_*`, bare or behind an XAO object prefix such as `std_xjtbl_1` (xav-amir-user-ns-p), whose
/// words are local block labels of the function that dispatches through it, and the legacy `.Lctbl_*` case tables,
/// which AIR MIR never emits), so its address and every word read through it count as local code labels (fpm key 36).
// local
fn xav_amir_code_ref_p(lbl: Val, l2b: XaiStrIntMap) -> bool {
    if (!(stringp(lbl) || numberp(lbl))) {
        None
    } else if (stringp(lbl) &&
        (al_truthy(&(xav_amir_user_ns_p(lbl, "xjtbl_"))) ||
            al_truthy(&(xav_str_contains_p(lbl, ".Lctbl_"))))) {
        true
    } else {
        let k = xav_lbl_key(lbl);
        (l2b.contains_key(k) && (l2b.get(k) > 0))
    }
}

/// Runtime trampolines that transfer control to a code address passed in a register (`rt_tail_guard`: r11, the target
/// it jumps or calls after the epilogue; `rt_clone_thread`, `rt_jit_invoke_tramp` and the PAL thread wrappers around
/// rt_clone_thread / pthread_create, `rt_pal_spawn_thread` and every `rt_pal_thread_spawn*` routine
/// (rt_pal_thread_spawn, rt_pal_thread_spawn_tc, rt_pal_thread_spawn_tc_opts, which rt_pal_thread_spawn_tc tail-calls,
/// and rt_pal_thread_spawn_tc_lib, each taking its entry first): rdi, the entry they run; `rt_alloc_clo`: rdi, the code
/// pointer of the closure it returns, which rt_call_clo jumps to and which reloads unmarked from the closure), or -1: a
/// direct call or jump to one is an indirect transfer through that register (xav-amir-step-inst), and none of them may
/// be materialized (xav-amir-forbid-lrip-p).
// local
fn xav_amir_tramp_target_reg(lbl: Val) -> i64 {
    if (!stringp(lbl)) {
        -1
    } else if (lbl == "rt_tail_guard") {
        11
    } else if ((lbl == "rt_clone_thread") ||
        (lbl == "rt_jit_invoke_tramp") ||
        (lbl == "rt_pal_spawn_thread") ||
        al_truthy(&(xav_str_starts_with_p(lbl, "rt_pal_thread_spawn"))) ||
        (lbl == "rt_alloc_clo")) {
        7
    } else {
        -1
    }
}

/// True when the TC bytes `[off, off+w)` lie inside one word that never holds a code address, so a load of them may
/// leave fpm key 36 clear: the plain-data words (xav-tc-clean-p), the TC self pointer gs:[0], the catch chain
/// gs:[208], the multi-value marker gs:[224] (a stack address) and the stack limit gs:[504]. Every other word may: the
/// xa-try / sandbox unwind rip gs:[360] (rt_try_catch or rt_sb_catch), the actor catch hook gs:[63392]
/// (rt_w2p_actor_catch or rt_acr_actor_catch), the handlers of both catch-record stacks, and any word not audited.
// local
fn xav_tc_code_free_p(off: i64, w: i64) -> bool {
    let end = al_wrap((off + w));
    al_or(
        xav_tc_clean_p(off, w),
        || (
            ((off >= 0) && (end <= 8)) ||
            (
                ((off >= 208) && (end <= 216)) ||
                (((off >= 224) && (end <= 232)) || ((off >= 504) && (end <= 512)))
            )
        )
    )
}

/// True when loading `w` bytes at `[base+disp]` through TC provenance `p` may read a code address: any byte outside
/// `[0..24)` of a catch record (its handler word `[24..32)`, and the neighbouring records of the contiguous
/// catch-record stack, e.g. `[cslot-8]` is `[ctop+24]` and `[ctop-8]` the previous record's handler), any TC word
/// outside xav-tc-code-free-p through the TC base, and an unknown TC base, kind or offset.
// local
fn xav_tc_handler_load_p(p: Val, disp: Val, w: i64) -> bool {
    if p.is_none() {
        None
    } else if ((!pairp(p)) ||
        (!numberp(tail(p))) ||
        (!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000)))) {
        true
    } else {
        let e = al_wrap((tail(p) + disp));
        if al_eq(head(p), sym("tcb")) {
            (!(al_truthy(&(xav_tc_code_free_p(e, w)))))
        } else {
            ((e < 0) || (al_wrap((e + w)) > 24))
        }
    }
}

/// True when the direct `gs:` load `(70 d off)` may read a code address (fpm key 36): an offset that is not an i32
/// constant or a word outside xav-tc-code-free-p.
// local
fn xav_tc_gs_code_load_p(off: Val) -> bool {
    (!(numberp(off) &&
        (off >= -2147483648) &&
        (off <= 2147483647) &&
        al_truthy(&(xav_tc_code_free_p(off, 8)))))
}

/// Advance the internal-local-label register mask (fpm key 36) across one non-call instruction: a rip-relative `lea` or
/// `mov` (15/16) of a non-entry local block label or a jump table (xav-amir-code-ref-p) or a `lea` of a static data
/// object (xav-amir-static-obj-lbl-p), a load that may read a code address from the thread context (a catch-record
/// handler or neighbouring record, xav-tc-handler-load-p, or a direct `gs:` word outside xav-tc-code-free-p), any GPR
/// load (plain, partial or indexed) whose base or index is itself marked (a word of a jump table, of a local label or
/// of an untagged static object), and arithmetic on an exact label address (fpm key 37, below) set bit `d`;
/// copies/ALU propagate any read bit into `wmask`, constants/clean loads/zeroing idioms clear `wmask`, and the
/// static-object tag right after a static object's `lea` (xav-static-data-tag-p via the synthetic lea-rip `prev-ins`)
/// makes an ordinary value. Key 37 marks a register that may hold the exact address of a rip-relative `lea` label that
/// is not itself marked (a function entry, or rt_b_apply / rt_b_funcall for rt_tail_guard): copies and `cmovcc` keep
/// it, and every other computation from it marks its result with key 36 instead, so `entry + offset` never reaches an
/// indirect transfer. No XMM register ever holds a marked word: xav-amir-step-inst rejects an XMM load of a handler
/// word or through a marked base, and xav-amir-llbl-escape-err a GPR-to-XMM move of a marked GPR.
// local
fn xav_amir_llbl_step(ins: Vec<Val>, prev_ins: Val, fpm: XaiFpMap, fpm1: XaiFpMap, l2b: XaiStrIntMap, rmask: i64, wmask: i64, code_lbls: XaiStrSet) -> XaiFpMap {
    let op = head(ins);
    let m0 = al_map_get_or(fpm, 36, 0);
    let m1 = (if ((op == 15) || (op == 16)) { {
        let b = xav_bit(nth(1, ins));
        if (al_truthy(&(xav_amir_code_ref_p(nth(2, ins), l2b))) ||
            ((op == 15) && al_truthy(&(xav_amir_static_obj_lbl_p(nth(2, ins), code_lbls))))) {
            (m0 | b)
        } else {
            (m0 & ((b ^ 65535) & 65535))
        }
    } } else { (if (op == 70) { {
        let b = xav_bit(nth(1, ins));
        if al_truthy(&(xav_tc_gs_code_load_p(nth(2, ins)))) {
            (m0 | b)
        } else {
            (m0 & ((b ^ 65535) & 65535))
        }
    } } else { (if ((op == 2) || (op == 38) || (op == 135) || (op == 143) || (op == 245)) { {
        let b = xav_bit(nth(1, ins));
        let w = {
            match op {
                38 => {
                    1
                }
                143 | 245 => {
                    2
                }
                135 => {
                    4
                }
                _ => {
                    8
                }
            }
        };
        if (al_truthy(&(xav_amir_llbl_reg_p(fpm, nth(2, ins)))) ||
            al_truthy(&(xav_tc_handler_load_p(xav_fpm_tc_prov(fpm, nth(2, ins)), nth(3, ins), w)))) {
            (m0 | b)
        } else {
            (m0 & ((b ^ 65535) & 65535))
        }
    } } else { (if (op == 261) { {
        let b = xav_bit(nth(1, ins));
        if (al_truthy(&(xav_amir_llbl_reg_p(fpm, nth(2, ins)))) ||
            (!((xav_fpm_tc_prov(fpm, nth(2, ins))).is_none()))) {
            (m0 | b)
        } else {
            (m0 & ((b ^ 65535) & 65535))
        }
    } } else { (if ((op == 40) ||
        (op == 42) ||
        (op == 44) ||
        (op == 187) ||
        (op == 120) ||
        (op == 246) ||
        (op == 247)) { {
        let b = xav_bit(nth(1, ins));
        if (al_truthy(&(xav_amir_llbl_reg_p(fpm, nth(2, ins)))) ||
            al_truthy(&(xav_amir_llbl_reg_p(fpm, nth(3, ins)))) ||
            (!((xav_fpm_tc_prov(fpm, nth(2, ins))).is_none())) ||
            (!((xav_fpm_tc_prov(fpm, nth(3, ins))).is_none()))) {
            (m0 | b)
        } else {
            (m0 & ((b ^ 65535) & 65535))
        }
    } } else { (if (op == 53) { ((m0 & ((2051 ^ 65535) & 65535)) | 2) } else { (if ((m0 == 0) || (wmask == 0)) { m0 } else { (if ((op == 9) || (op == 59)) { m0 } else { (if ((op == 4) ||
        (op == 80) ||
        (op == 93) ||
        (op == 260) ||
        (op == 271) ||
        (op == 272) ||
        al_truthy(&(xav_amir_setcc_zext_p(ins, prev_ins))) ||
        (((op == 24) || (op == 27) || (op == 163)) && (nth(1, ins) == nth(2, ins)))) { (m0 & ((wmask ^ 65535) & 65535)) } else { (if (((op == 11) &&
            al_truthy(&(xav_amir_static_tag_p(prev_ins, nth(1, ins), nth(2, ins), code_lbls)))) ||
        ((op == 14) &&
            al_truthy(&(xav_amir_static_tag_p(prev_ins, nth(2, ins), nth(3, ins), code_lbls))))) { (m0 & ((wmask ^ 65535) & 65535)) } else { (if (op == 1) { {
        let b = xav_bit(nth(1, ins));
        if ((m0 & xav_bit(nth(2, ins))) == 0) {
            (m0 & ((b ^ 65535) & 65535))
        } else {
            (m0 | b)
        }
    } } else { (if al_truthy(&(xav_amir_bsx_nz_p(ins, fpm))) { {
        let b = xav_bit(nth(1, ins));
        let s = nth(2, ins);
        if ((m0 & xav_bit(s)) == 0) {
            (m0 & ((b ^ 65535) & 65535))
        } else {
            (m0 | b)
        }
    } } else { (if al_truthy(&(xav_amir_bsx_cmove_p(ins, prev_ins))) { {
        let b = xav_bit(nth(2, ins));
        let s = nth(2, prev_ins);
        let treg = nth(3, ins);
        if ((m0 & (xav_bit(s) | xav_bit(treg))) == 0) {
            (m0 & ((b ^ 65535) & 65535))
        } else {
            (m0 | b)
        }
    } } else { (if (op == 76) { {
        let d = nth(2, ins);
        let s = nth(3, ins);
        if ((!((m0 & xav_bit(d)) == 0)) || (!((m0 & xav_bit(s)) == 0))) {
            (m0 | xav_bit(d))
        } else {
            m0
        }
    } } else { (if (!((rmask & m0) == 0)) { (m0 | wmask) } else { (m0 & ((wmask ^ 65535) & 65535)) }) }) }) }) }) }) }) }) }) }) }) }) }) }) });
    let e0 = al_map_get_or(fpm, 37, 0);
    let (e1, pm) = xav_amir_elbl_step(ins, prev_ins, e0, rmask, wmask, l2b, code_lbls, xav_amir_bsx_nz_p(ins, fpm));
    let m2 = (m1 | pm);
    let e2 = (e1 & ((m2 ^ 65535) & 65535));
    let f1 = if (m2 == 0) {
        (if fpm1.contains_key(36) { map_del(fpm1, 36) } else { fpm1 })
    } else {
        map_put(fpm1, 36, m2)
    };
    if (e2 == 0) {
        if f1.contains_key(37) {
            map_del(f1, 37)
        } else {
            f1
        }
    } else {
        map_put(f1, 37, e2)
    }
}

/// True when `ins` is `movzx-rb r` (141) right after `setcc cc, r` (140) in the same block: r becomes the flag value
/// 0 or 1 whatever it held before, so no local code label or exact label address mark survives in it.
pub fn xav_amir_setcc_zext_p(ins: Vec<Val>, prev_ins: Val) -> bool {
    (
        (head(ins) == 141) &&
        (pairp(prev_ins) && (al_eq(head(prev_ins), 140) && (nth(2, prev_ins) == nth(1, ins))))
    )
}

/// True when `ins` is `cmove d, t` (76 "e") right after `bsf`/`bsr d, s` (78 / 139) `prev-ins` with `s` and `t` both
/// distinct from `d`: a zero source, the only case where bsf/bsr keep `d`, sets ZF and the cmove then takes `t`, so the
/// pair reads `s` and `t` and fully defines `d` (the clz/ctz lowering, any allocatable `d` including r10). `cmovne`,
/// `s == d` (bsf/bsr then read `d` as its source) and `t == d` all let the old `d` survive.
pub fn xav_amir_bsx_cmove_p(ins: Vec<Val>, prev_ins: Val) -> bool {
    (
        (head(ins) == 76) &&
        (
            (nth(1, ins) == "e") &&
            (
                pairp(prev_ins) &&
                (
                    (al_eq(head(prev_ins), 78) || al_eq(head(prev_ins), 139)) &&
                    (
                        (nth(1, prev_ins) == nth(2, ins)) &&
                        ((!(nth(2, prev_ins) == nth(1, prev_ins))) && (!(nth(3, ins) == nth(2, ins))))
                    )
                )
            )
        )
    )
}

/// True when `ins` reads GPRs only as memory addresses or leaves its written GPRs independent of their values (loads
/// of every width, xadd / xchg, which load their register from memory, pop, syscall): such a read of an exact label
/// address (fpm key 37) computes no code address in a register (a load or store through one is rejected outright,
/// xav-amir-step-inst, and a word stored or modified in memory is untracked, docs/internals.md). Never `rep movs`
/// (54/55), which leaves `rsi + n*rcx` and `rdi + n*rcx` in rsi and rdi (the
/// marked address itself with rcx = 0, touching no memory), so a marked rcx, rsi or rdi marks all three key 36, nor
/// `lock cmpxchg` (74), which keeps rax when the memory word equals it (xav-amir-elbl-step keeps rax's own mark).
// local
fn xav_amir_addr_read_op_p(op: i64) -> bool {
    (
        (op == 2) ||
        (
            (op == 16) ||
            (
                (op == 19) ||
                (
                    (op == 38) ||
                    (
                        (op == 40) ||
                        (
                            (op == 42) ||
                            (
                                (op == 44) ||
                                (
                                    (op == 187) ||
                                    (
                                        (op == 53) ||
                                        (
                                            (op == 70) ||
                                            (
                                                (op == 72) ||
                                                (
                                                    (op == 73) ||
                                                    (
                                                        (op == 120) ||
                                                        ((op == 135) || ((op == 143) || ((op == 245) || ((op == 246) || ((op == 247) || (op == 261))))))
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when `prev-ins` (the synthetic same-block lea-rip of xav-amir-lrip-prev) shows register `r` still holding the
/// raw address of a static .rodata object that `tag` tags (xav-static-data-tag-p): the only arithmetic AIR code does on
/// a rip-relative label address, which turns the object's raw address (fpm key 36, xav-amir-static-obj-lbl-p) into a
/// value.
// local
fn xav_amir_static_tag_p(prev_ins: Val, r: i64, tag: Val, code_lbls: XaiStrSet) -> bool {
    if pairp(prev_ins) {
        if al_eq(head(prev_ins), 15) {
            if (nth(1, prev_ins) == r) {
                if numberp(tag) {
                    if (tag >= 1) {
                        (if (tag <= 7) { xav_static_data_tag_p(nth(2, prev_ins), tag, code_lbls) } else { None })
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

/// Exact-label-address mask (fpm key 37) after `ins` from `e0`, with the GPRs whose result must be marked a local code
/// label (key 36) instead: (values e1 promoted). A rip-relative `lea` of a label that is neither a local code label nor
/// a static data object (both key 36, xav-amir-llbl-step) sets its register, `mov`, `cmovcc` and `lea r, [s+0]` copy
/// the bit, `lock cmpxchg` keeps rax's own bit (rax is unchanged when the memory word equals it, else that untracked
/// word), every write that does not compute from a marked register clears it, and every other computation from a marked
/// register (add/sub of any immediate, `lea` with a displacement, reg-reg ALU, partial moves, shifts, lea-sib,
/// `rep movs`, ...) promotes its written GPRs to key 36.
// local
fn xav_amir_elbl_step(ins: Vec<Val>, prev_ins: Val, e0: i64, rmask: i64, wmask: i64, l2b: XaiStrIntMap, code_lbls: XaiStrSet, nz_bsx_p: bool) -> Val {
    let op = head(ins);
    let notw = ((wmask ^ 65535) & 65535);
    if (op == 15) {
        let b = xav_bit(nth(1, ins));
        if (al_truthy(&(xav_amir_code_ref_p(nth(2, ins), l2b))) ||
            al_truthy(&(xav_amir_static_obj_lbl_p(nth(2, ins), code_lbls)))) {
            ((e0 & ((b ^ 65535) & 65535)), 0)
        } else {
            (((e0 & ((b ^ 65535) & 65535)) | b), 0)
        }
    } else if (e0 == 0) {
        (0, 0)
    } else if (op == 74) {
        (e0, 0)
    } else if al_truthy(&(xav_amir_setcc_zext_p(ins, prev_ins))) {
        ((e0 & notw), 0)
    } else if (op == 1) {
        let b = xav_bit(nth(1, ins));
        let e1 = (e0 & notw);
        ((if ((e0 & xav_bit(nth(2, ins))) == 0) { e1 } else { (e1 | b) }), 0)
    } else if al_truthy(&(nz_bsx_p)) {
        let b = xav_bit(nth(1, ins));
        let s = nth(2, ins);
        let e1 = (e0 & notw);
        (e1, (if ((e0 & xav_bit(s)) == 0) { 0 } else { b }))
    } else if al_truthy(&(xav_amir_bsx_cmove_p(ins, prev_ins))) {
        let b = xav_bit(nth(2, ins));
        let s = nth(2, prev_ins);
        let treg = nth(3, ins);
        let e1 = (e0 & notw);
        let s_e = (!((e0 & xav_bit(s)) == 0));
        let t_e = (!((e0 & xav_bit(treg)) == 0));
        ((if al_truthy(&(t_e)) { (e1 | b) } else { e1 }), (if al_truthy(&(s_e)) { b } else { 0 }))
    } else if (op == 76) {
        let b = xav_bit(nth(2, ins));
        ((if ((e0 & (b | xav_bit(nth(3, ins)))) == 0) { e0 } else { (e0 | b) }), 0)
    } else if ((op == 14) && (!((e0 & xav_bit(nth(2, ins))) == 0))) {
        let b = xav_bit(nth(1, ins));
        let e1 = (e0 & notw);
        if (nth(3, ins) == 0) {
            ((e1 | b), 0)
        } else {
            (e1, b)
        }
    } else if (((op == 11) || (op == 12)) && (!((e0 & xav_bit(nth(1, ins))) == 0))) {
        if (nth(2, ins) == 0) {
            (e0, 0)
        } else {
            ((e0 & notw), xav_bit(nth(1, ins)))
        }
    } else if ((wmask == 0) || ((rmask & e0) == 0) || al_truthy(&(xav_amir_addr_read_op_p(op)))) {
        ((e0 & notw), 0)
    } else {
        ((e0 & notw), wmask)
    }
}

/// Local-code-label escape check: "", or why `ins` copies a local code label (fpm key 36) out of the register file
/// outside the h.catch.enter handler slot `[cslot+24]`, preventing spill-and-reload indirect jumps to local labels.
// local
fn xav_amir_llbl_escape_err(ins: Vec<Val>, prev_ins: Val, fpm: XaiFpMap, l2b: XaiStrIntMap) -> String {
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        ""
    } else {
        let src = xav_amir_escape_src(ins);
        let m0 = al_map_get_or(fpm, 36, 0);
        if ((src < 0) || ((m0 & xav_bitm(src)) == 0)) {
            ""
        } else if ((head(ins) == 3) &&
            al_eq(xav_fpm_tc_kind(fpm, xav_i1(ins)), sym("cslot")) &&
            (xav_i2(ins) == 24) &&
            al_truthy(&(xav_amir_hlbl_p(ins, prev_ins, l2b)))) {
            ""
        } else {
            "local code label escapes register file outside h.catch.enter handler slot"
        }
    }
}

/// Exact-label-address escape check: "", or why `ins` copies an exact label address (fpm key 37) where the verifier
/// would lose its mark although it tracks the destination: an XMM register, a frame slot (push, or a store whose base
/// is rbp, rsp or a frame copy, `be` non-nil) or a thread-context word (a direct `gs:` store, or a store through a TC
/// pointer, `tcbp` non-nil: the multi-value words take any value and reload unmarked from the code-free
/// allowlist), from which a reload or round trip could take arithmetic unmarked (MED-1: `entry + offset`), or a global
/// (mov-ripr, whose only target, a profiling counter, mov-rrip reloads raw and unmarked). A store to other memory is
/// allowed (a closure's code pointer) and reloads untracked, like every word read through an untracked pointer
/// (docs/internals.md).
// local
fn xav_amir_elbl_escape_err(ins: Vec<Val>, be: Val, tcbp: Val, fpm: XaiFpMap) -> String {
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        ""
    } else {
        let src = xav_amir_escape_src(ins);
        let op = head(ins);
        if ((src < 0) || ((al_map_get_or(fpm, 37, 0) & xav_bitm(src)) == 0)) {
            ""
        } else if ((op == 79) || (op == 92) || (op == 259)) {
            "rip-relative label address escapes into an XMM register"
        } else if ((op == 18) || (!be.is_none())) {
            "rip-relative label address escapes into a frame slot"
        } else if ((op == 71) || (!tcbp.is_none())) {
            "rip-relative label address escapes into the thread context"
        } else if (op == 17) {
            "rip-relative label address escapes into a global"
        } else {
            ""
        }
    }
}

/// Entry state of the handler of the catch record `(label . rsp-h)` on top of this function's catch stack for an unwind
/// from throw state `s` (xav-amir-throw-edge): the frame as `s` holds it (slots, GC count, saved roots), rsp and rbp
/// restored from the record (rsp-h), the record popped (catch stack `rest`); rax the delivered value (tagged and
/// unmarked: both unwind paths copy rdi into rax, and every delivery site refuses an rdi with provenance or an fpm key
/// 36/37/56 mark, xav-amir-deliver-err), r9 and r10 the popped record and its prev link (TC pointers of unknown
/// offset), r11 the handler address (both unwind paths enter through `jmp r11`, so r11 is a local code label, fpm key
/// 36, and the handler can never call or jump back into itself in an unchecked state), rbx/r14/r15 what the thrower
/// left (raw, dirty, frame and TC pointers of unknown offset), the other caller-saved GPRs raw with the provenance `s`
/// gives them, rcx/rdx/rsi/r8 dead (state slot 13: the unwinder or a throwing callee may leave anything there; the
/// multi-value receiver's verified count check revives rdx/rcx/r8, xav-amir-make-edges-fx), and the multi-value
/// registers clean for that count check (rt_unwind_return clears the marker; a catch-ret tail checks every value it
/// delivers).
pub fn xav_amir_handler_st(s: XaiAmirSt, rsp_h: i64, rest: Vec<Val>) -> XaiAmirSt {
    let fc = xav_amir_llbl_clr(xav_fpm_catch_changed(al_at(s, 10)), 1537);
    let f0 = map_put(fc, 36, (al_map_get_or(fc, 36, 0) | 2048));
    let f1 = xav_fpm_tc_taint_mask(xav_fpm_del_mask(f0, 3585), 1536, 0);
    let f2 = xav_fpm_tc_taint_mask(xav_fpm_taint_mask(f1, 49160, 0), 49160, 0);
    let f3 = (if pairp(rest) { map_put(f2, 35, rest) } else { (if f2.contains_key(35) { map_del(f2, 35) } else { f2 }) });
    let scd = al_at(s, 13);
    let hcd0 = xav_cd_pack((326 | (xav_cd_dead(scd) & ((3585 ^ 65535) & 65535))), 0, scd);
    let hcd = xav_cd_clr_ptr60(xav_cd_clr_adr(hcd0, 1), 61439);
    xav_amir_st_cfi(
        xav_amir_mk_st(rsp_h, al_at(s, 1), xav_flag_set(xav_flag_set(xav_flag_clr(al_at(s, 2), 14848), 16384), 448), 4096, 0, xav_vk_set(xav_vk_clobber_mask_loop(al_at(s, 5), 53198, 0), 0, 1), al_at(s, 6), al_at(s, 7), xav_amir_pack_aux(0, 0, 0), (al_at(s, 9) & 4096), f3, HashMap::new(), 0, hcd),
        4294901758,
        0,
        al_at(s, 16)
    )
}

/// Catch edge of throw point `ins` at index `idx`, stepped from `st` to `nst`: when this function's catch stack (fpm key
/// 35, xav-amir-cstack-step) is non-empty, every call (a callee may execute h.catch-ret) and every call, jump or
/// conditional jump to a trap label (rt_unwind_return unwinds; the others are fatal, counted all the same) may unwind
/// into the handler of the innermost record, which is entered in xav-amir-handler-st of the state after the call (or at
/// the trap), with each caller-saved GPR that held a frame or TC pointer before it tainted (the thrower may leave it as
/// it was, xav-fpm-call-clobber); the inline catch-ret tail passes its own state as `nst` with `tail-p`. The throw
/// point's rsp may not lie above the record's saved rsp, whose frame the call's return address, a callee's frame or
/// rt_unwind_return's saves would overwrite, nor may the record's saved rsp lie above the active GC root window
/// `-8*(nhi+2)` (running-count HI). Returns (values ok edges err).
pub fn xav_amir_throw_edge(ins: Vec<Val>, st: XaiAmirSt, nst: XaiAmirSt, tail_p: bool, l2b: XaiStrIntMap, fn_name: String, idx: i64, edges: XaiEdgeList) -> Val {
    let fpm_st = al_at(st, 10);
    if (fpm_st.len() == 0) {
        (true, edges, "")
    } else {
        let cs = al_map_get_or(fpm_st, 35, None);
        if (!pairp(cs)) {
            (true, edges, "")
        } else {
            let op = head(ins);
            let tgt = (if ((op == 9) || (op == 7) || (op == 8)) { xav_i1(ins) } else { (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { None }) });
            let trap = (if (!tgt.is_none()) { xav_trap_label_p(tgt) } else { None });
            let s = (if al_truthy(&(tail_p)) { nst } else { (if (tgt == "rt_x64_wr_slow") { None } else { (if (al_truthy(&(trap)) || (op == 9) || (op == 59)) { xav_amir_st_cfi_of(
                xav_amir_mk_st(al_at(nst, 0), al_at(nst, 1), al_at(nst, 2), al_at(nst, 3), al_at(nst, 4), al_at(nst, 5), al_at(nst, 6), al_at(nst, 7), al_at(nst, 8), al_at(nst, 9), xav_fpm_call_clobber(fpm_st, 4039, 0), al_at(nst, 11), al_at(nst, 12), al_at(nst, 13)),
                nst
            ) } else { None }) }) });
            let top = head(cs);
            let s_ns = (if s.is_none() { 0 } else { al_at(s, 1) });
            let s_fl = (if s.is_none() { 0 } else { al_at(s, 2) });
            let s_nhi = (if (xav_hi(s_fl) > s_ns) { xav_hi(s_fl) } else { s_ns });
            if s.is_none() {
                (true, edges, "")
            } else if (al_at(st, 0) > tail(top)) {
                (None, edges, concat(fn_name, "@", idx.to_string(), ": unwind from rsp=", (al_at(st, 0)).to_string(), " above the saved rsp=", tail(top).to_string(), " of the catch record it targets"))
            } else if (al_truthy(&(xav_flag_pm(s_fl, 1))) &&
                al_truthy(&(xav_flag_pm(s_fl, 2))) &&
                (s_nhi > 0) &&
                (tail(top) > al_wrap((-8 * al_wrap((s_nhi + 2)))))) {
                (None, edges, concat(fn_name, "@", idx.to_string(), ": unwind to saved rsp=", tail(top).to_string(), " above active GC root slots (nhi=", s_nhi.to_string(), ")"))
            } else if (fpm_st.contains_key(38) || (!(al_map_get_or(fpm_st, 39, 0) == 0))) {
                (None, edges, concat(fn_name, "@", idx.to_string(), ": R4 violation: unwind into catch handler while r12/r13 borrowed"))
            } else if ((!(al_truthy(&(xav_flag_pm(s_fl, 1))))) && (!((al_at(st, 7)).is_none()))) {
                (None, edges, concat(fn_name, "@", idx.to_string(), ": R3 violation: unwind with live compact callee-save slot"))
            } else {
                (true, cons(
                    cons(
                        l2b.get(xav_lbl_key(head(top))),
                        xav_amir_handler_dlv_cfi(xav_amir_handler_st(s, tail(top), tail(cs)), (if al_truthy(&(tail_p)) { nst } else { st }), tail_p, ((!al_truthy(&(tail_p))) && (tgt == "rt_unwind_return")))
                    ),
                    edges
                ), "")
            }
        }
    }
}

/// Handler entry state `hst` (xav-amir-handler-st) for a delivery from throw state `s` of this function (the state
/// before the transfer: a `call rt_unwind_return` step already clobbers rdi's marks): rax takes the F/S marks of the
/// delivered rdi (an rt_unwind_return transfer `uw-p`, or the inline catch-ret tail `tail-p`, which
/// also delivers rdx, rcx and r8 with their own marks), so a forged word never comes back as a clean value.
pub fn xav_amir_handler_dlv_cfi(hst: XaiAmirSt, s: XaiAmirSt, tail_p: bool, uw_p: bool) -> XaiAmirSt {
    if (!(al_truthy(&(tail_p)) || al_truthy(&(uw_p)))) {
        hst
    } else {
        let as_ = al_at(s, 14);
        let a1 = xav_cfa_put(al_at(hst, 14), 0, xav_cfi_has_p(as_, 0, 7), xav_cfi_has_p(as_, 16, 7), None);
        let a2 = if al_truthy(&(tail_p)) {
            xav_cfa_put(
                xav_cfa_put(
                    xav_cfa_put(a1, 2, xav_cfi_has_p(as_, 0, 2), xav_cfi_has_p(as_, 16, 2), None),
                    1,
                    xav_cfi_has_p(as_, 0, 1),
                    xav_cfi_has_p(as_, 16, 1),
                    None
                ),
                8,
                xav_cfi_has_p(as_, 0, 8),
                xav_cfi_has_p(as_, 16, 8),
                None
            )
        } else {
            a1
        };
        xav_amir_st_cfi(hst, a2, al_at(hst, 15), al_at(hst, 16))
    }
}

/// GC-root check of a store of `w` bytes into the thread context at offset `off` (direct gs: or through the exact TC
/// base) by `ins` in value-kind state `vk`: every collection scans mv-roots gs:[232..264) and extra-args
/// gs:[512 .. 512 + 8*gs:[200]) as roots, and multi-value receivers, catch handlers and callees load them as tagged
/// values, so a store overlapping gs:[232..264) or gs:[512..8704) must be an aligned qword of a value (a GPR of kind
/// tagged or any, an immediate fixnum or nil), never a raw or uninitialized word or a partial, XMM or atomic store.
/// "" or why.
pub fn xav_amir_root_word_store_err(ins: Vec<Val>, off: Val, w: i64, vk: i64) -> String {
    let rgn = (if (!numberp(off)) { "" } else { (if ((off < 264) && (al_wrap((off + w)) > 232)) { "mv-roots gs:[232..264)" } else { (if ((off < 8704) && (al_wrap((off + w)) > 512)) { "extra-args gs:[512..8704)" } else { "" }) }) });
    if (rgn == "") {
        ""
    } else if (!((w == 8) && ((off & 7) == 0))) {
        concat("partial or unaligned store into the GC-scanned ", rgn)
    } else {
        let op = head(ins);
        if ((op == 71) || (op == 3)) {
            let k = xav_vk_get(vk, (if (op == 71) { nth(2, ins) } else { nth(3, ins) }));
            if ((k == 1) || (k == 3)) {
                ""
            } else {
                concat("raw word stored into the GC-scanned ", rgn)
            }
        } else if ((op == 150) || (op == 142)) {
            let imm = (if (op == 150) { nth(2, ins) } else { nth(3, ins) });
            if ((imm == 7) || (al_mod(imm, 8) == 0)) {
                ""
            } else {
                concat("raw immediate stored into the GC-scanned ", rgn)
            }
        } else {
            concat("XMM or atomic store into the GC-scanned ", rgn)
        }
    }
}

