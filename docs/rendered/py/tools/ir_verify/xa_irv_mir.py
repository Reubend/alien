# [Alien pure view (python) | 179 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# `(arch version)` of a MIR dump root: the `-v1` roots `xa-air-mir-dump` / `xa-air-a64-mir-dump` and their versioned
# `-v2` successors (whose entries carry a mandatory 7th evidence element), nil for any other head.
def xav_mir_dump_root_info(root) -> Any:
    id = xav_air_id(root)
    if al_equal(id, "xa-air-mir-dump"):
        return ["x64", 1]
    elif al_equal(id, "xa-air-mir-dump-v2"):
        return ["x64", 2]
    elif al_equal(id, "xa-air-a64-mir-dump"):
        return ["a64", 1]
    elif al_equal(id, "xa-air-a64-mir-dump-v2"):
        return ["a64", 2]
    else:
        return None

# True for a function entry's evidence element `(ev 1 SECTION ...)` (Section 5.5 of the W13 design).
def xav_mir_ev_elem_p(x) -> bool:
    return (
        pairp(x) and
        (
            al_bool((xav_list_len(x) >= 2)) and
            (al_equal(xav_air_id(head(x)), "ev") and al_equal(nth(1, x), 1))
        )
    )

# MIR function entry without its evidence element: a 7-element entry ending in `(ev ...)` keeps its first six
# elements (models that do not read the evidence see a `-v1` entry); any other entry is returned unchanged.
def xav_mir_dump_strip_ev(fe) -> Any:
    if (pairp(fe) and al_num_eq(xav_list_len(fe), 7) and al_truthy(xav_mir_ev_elem_p(nth(6, fe)))):
        return [nth(0, fe), nth(1, fe), nth(2, fe), nth(3, fe), nth(4, fe), nth(5, fe)]
    else:
        return fe

# Every entry of a MIR function list with its evidence element stripped (xav-mir-dump-strip-ev); a dotted or empty
# list is returned as is so the callers' shape checks still see it.
def xav_mir_dump_strip_ev_fns(fents) -> Any:
    if (pairp(fents) and (xav_list_len(fents) >= 0)):
        return xav_mir_dump_strip_ev_loop(fents, None)
    else:
        return fents

# Tail loop of xav-mir-dump-strip-ev-fns over a proper entry list.
# local
def xav_mir_dump_strip_ev_loop(fents, acc):
    if pairp(fents):
        return xav_mir_dump_strip_ev_loop(tail(fents), cons(xav_mir_dump_strip_ev(head(fents)), acc))
    else:
        return reverse(acc)

# First diagnostic for an entry of a `-v2` dump (`version` 2) that lacks the evidence element, or nil; `-v1` dumps
# carry none and always pass.
def xav_mir_dump_ev_err(version, fents) -> str | None:
    if (not al_equal(version, 2)):
        return None
    elif (not pairp(fents)):
        return None
    elif (not (pairp(head(fents)) and
        al_num_eq(xav_list_len(head(fents)), 7) and
        al_truthy(xav_mir_ev_elem_p(nth(6, head(fents)))))):
        return ("-v2 MIR dump entry lacks its (ev 1 ...) evidence element: " + (head(head(fents)) if (pairp(head(fents)) and stringp(head(head(fents)))) else "?"))
    else:
        return xav_mir_dump_ev_err(version, tail(fents))

# `(arch version)` (xav-mir-dump-root-info) of dump form `form` when its root is a `-v1` or `-v2` root of `arch`
# ("x64" or "a64"), else nil.
def xav_mir_dump_root_of(form, arch: str) -> Any:
    ri = (xav_mir_dump_root_info(head(form)) if pairp(form) else None)
    if (pairp(ri) and al_equal(head(ri), arch)):
        return ri
    else:
        return None

# Constrain the root to five elements, except for the x86-64 v2 linked-image extension. Readers must bind it or reject.
def xav_mir_dump_len_ok_p(ri, form) -> bool:
    n = xav_list_len(form)
    return (
        al_bool(al_num_eq(n, 5)) or
        (
            pairp(ri) and
            (al_equal(head(ri), "x64") and (al_equal(nth(1, ri), 2) and al_bool(al_num_eq(n, 6))))
        )
    )

# `-v2` evidence diagnostic (xav-mir-dump-ev-err) of a dump form whose root names `arch`, or nil.
def xav_mir_dump_form_ev_err(form, arch: str) -> str | None:
    ri = xav_mir_dump_root_of(form, arch)
    if pairp(ri):
        return xav_mir_dump_ev_err(nth(1, ri), nth(4, form))
    else:
        return None

# True when label `lbl` lies in a namespace the runtime, its M4b trampolines or the assembler define labels in (besides
# `rt_*`, which xav-check-inst-bounds refuses): `_start` and every `_`-prefixed name, `xa_*`, `m4b_*`, `acr_*`, the
# trampoline dot-labels `.Lm4b_*`, `.Lrt_*` and `.Lxa_*`, the C `main` wrapper and JIT veneer labels `.Lx64_*`
# and `.Ljit_*`, and the backend's switch-lowering labels `.Lswd_*` / `.Lswdr_*` (the ACR pass recognizes a dispatch
# by them) and legacy case tables `.Lctbl_*` (a local code label table, xav-amir-code-ref-p). The direct ELF assembler
# resolves every label through one table for the whole program, where a later definition overwrites an earlier one
# (xa-lbl-put), so a dump may define none of them: its block could take over a runtime label (the entry point, an
# internal jump of rt_unwind_return) or its own jumps could land in the runtime.
# local
def xav_amir_rt_reserved_lbl_p(lbl) -> bool:
    return (
        al_or(
            xav_str_starts_with_p(lbl, "_"),
            lambda: al_or(
                xav_str_starts_with_p(lbl, "xa_"),
                lambda: al_or(
                    xav_str_starts_with_p(lbl, "m4b_"),
                    lambda: al_or(
                        xav_str_starts_with_p(lbl, "acr_"),
                        lambda: al_or(
                            xav_str_starts_with_p(lbl, ".Lm4b_"),
                            lambda: al_or(
                                xav_str_starts_with_p(lbl, ".Lrt_"),
                                lambda: al_or(
                                    xav_str_starts_with_p(lbl, ".Lxa_"),
                                    lambda: al_or(
                                        xav_str_starts_with_p(lbl, ".Lx64_"),
                                        lambda: al_or(
                                            xav_str_starts_with_p(lbl, ".Ljit_"),
                                            lambda: al_or(
                                                xav_str_starts_with_p(lbl, ".Lswd_"),
                                                lambda: al_or(xav_str_starts_with_p(lbl, ".Lswdr_"), lambda: xav_str_starts_with_p(lbl, ".Lctbl_"))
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
        if stringp(lbl)
        else None
    )

# True when a dump may define the string label `lbl` in .text: function entries (`xfn_*`, `xfn:*`, bare or behind an
# XAO object prefix, xav-amir-user-ns-p) are admitted only as a function's first label (`entry-p`); later labels must
# be jump-table arm/default labels (`xjta_*`, `xjtd_*`), local `.L*` labels outside the runtime's dot namespaces
# (xav-amir-rt-reserved-lbl-p) without `#`, or numeric block labels. Disallowing mid-function `xfn_*` / `xfn:*`
# definitions prevents another unit from entering mid-body via `lea-rip` + `jmp-r` past entry guards.
# local
def xav_amir_text_lbl_ok_p(lbl, entry_p: bool) -> bool:
    return (
        al_or(
            (
                al_or(xav_amir_user_ns_p(lbl, "xfn_"), lambda: xav_amir_user_ns_p(lbl, "xfn:"))
                if al_truthy(entry_p)
                else None
            ),
            lambda: al_or(
                xav_str_starts_with_p(lbl, "xjta_"),
                lambda: al_or(
                    xav_str_starts_with_p(lbl, "xjtd_"),
                    lambda: (
                        al_bool((not al_truthy(xav_str_contains_p(lbl, "#"))))
                        if al_truthy(xav_str_starts_with_p(lbl, ".L"))
                        else None
                    )
                )
            )
        )
        if stringp(lbl)
        else None
    )

# True when `lbl` names an 8-byte .data slot the AIR backend loads a tagged Alien value from with `mov-rrip` (op 16):
# the `t` symbol and empty-string singletons and the program's interned symbol, bigint and quoted-constant slots,
# also behind an XAO object prefix (xav-rrip-nonfx-lbl-p, by exact namespace), never a code label of the dump, a C-ABI
# or M4b trampoline entry (`alien_*`, `main`, xav-amir-rt-tramp-code-lbl-p) nor a label of a runtime-reserved
# namespace dressed up as one (`rt_*`, `_*`, `xa_*`, `m4b_*`, `acr_*`, dot-labels).
# local
def xav_amir_rrip_val_lbl_p(lbl, code_lbls: XaiStrSet) -> bool:
    return (
        (
            (
                al_bool((not ((not (code_lbls is None)) and (lbl in code_lbls)))) and
                (
                    al_equal(lbl, "rt_val_t") or
                    (
                        al_equal(lbl, "rt_val_empty_str") or
                        al_bool((not (al_truthy(xav_str_starts_with_p(lbl, "rt_")) or
                            al_truthy(xav_amir_rt_reserved_lbl_p(lbl)) or
                            al_truthy(xav_amir_rt_tramp_code_lbl_p(lbl)) or
                            al_truthy(xav_str_starts_with_p(lbl, ".")))))
                    )
                )
            )
            if al_truthy(xav_rrip_nonfx_lbl_p(lbl))
            else None
        )
        if stringp(lbl)
        else None
    )

# True when `lbl` names a raw data word user MIR may read rip-relative (op 16, value kind raw): the CPU feature flags
# the backend tests before AVX2/FMA and FSGSBASE paths, and the profiling counters `xpc_<fid>_c` / `xpc_<fid>_t`, which
# are also the only labels mov-ripr (op 17) may write.
# local
def xav_amir_rrip_raw_lbl_p(lbl, code_lbls: XaiStrSet) -> bool:
    return (
        (
            (
                True
                if al_equal(lbl, "rt_has_avx2_fma")
                else (
                    True
                    if al_equal(lbl, "rt_has_f16c")
                    else (
                        True
                        if al_equal(lbl, "rt_has_sse41")
                        else (
                            True
                            if al_equal(lbl, "rt_has_avx512vl_dq")
                            else (
                                True
                                if al_equal(lbl, "rt_has_fsgsbase")
                                else (True if al_equal(lbl, "rt_hash_seed") else xav_str_starts_with_p(lbl, "xpc_"))
                            )
                        )
                    )
                )
            )
            if (not ((not (code_lbls is None)) and (lbl in code_lbls)))
            else None
        )
        if stringp(lbl)
        else None
    )

# True when label `lbl` names code of the M4b trampolines entered only by the runtime itself (`_start`, the `m4b_*`
# helpers, `xa_init_program` and the static-quote fixups `xa_qs_*`) or a C-ABI entry the backend wraps around the
# program (`main` and the `--lib` exports `alien_*`), whose address unprivileged MIR may not take.
# local
def xav_amir_rt_tramp_code_lbl_p(lbl) -> bool:
    return (
        al_or(
            xav_str_starts_with_p(lbl, "_"),
            lambda: al_or(
                xav_str_starts_with_p(lbl, "m4b_"),
                lambda: (
                    True
                    if al_equal(lbl, "xa_init_program")
                    else al_or(
                        xav_str_starts_with_p(lbl, "xa_qs_"),
                        lambda: (True if al_equal(lbl, "main") else xav_str_starts_with_p(lbl, "alien_"))
                    )
                )
            )
        )
        if stringp(lbl)
        else None
    )

# Internal runtime unwind, barrier, catch-hook, thread-start, context-switch and return-guard labels unprivileged MIR
# may never branch to, call, or address: each runs on a frame, register or thread layout only the runtime sets up
# (rt_try_catch / rt_sb_catch and the actor catch hooks rt_w2p_actor_catch / rt_acr_actor_catch reload the xa-try,
# sandbox or actor unwind state; rt_m4b_ur_arena_r15 is rt_unwind_return's arena step on the record in r9; the thread,
# worker and pool-job entries (`rt_*_entry`, `rt_*_main`, `rt_*_job`), the OS-thread and GC loops (`rt_*_loop`:
# rt_acr_node_conn_loop, rt_w2p_tcp_accept_loop, rt_w1s_gc_scan_minor_loop, ...) and the ACR worker routines
# (`rt_*_worker`: rt_acr_par_fut_worker, rt_acr_dio_spawn_worker, rt_acr_signal_worker, ...) expect a fresh stack,
# start descriptor or worker record; the ACR green-thread switch `rt_acr_ctx_*` and every `rt_lib_*` routine of the
# `--lib` C ABI (rt_lib_enter, rt_lib_run_init_on_tc, ...) load rsp/rbp/rip from memory, write the GS base or call a
# code pointer they are handed; the ACR thread-context and descriptor lifecycle wipes, frees, parks or finishes the
# context it is handed (rt_acr_clear_tc and rt_acr_clear_desc `rep stosq` at rdi, rt_acr_scrub_tc /
# rt_acr_scrub_qwords, every `rt_acr_tc_*` and `rt_acr_desc_*` routine, rt_acr_init_tc, the parks `rt_acr_park_*`
# and rt_acr_reactor_wait_park, rt_acr_actor_finish, rt_acr_finish_handoff, and the raw remap wrappers
# rt_acr_sys_mremap / rt_acr_madvise); the Tier-1 JIT installers (every `rt_w2s_jit_*` routine, such as
# rt_w2s_jit_cli_exec and rt_w2s_jit_cli_cleanup, rt_w2s_install_jit, rt_w2s_unpack_chunks and
# rt_w2s_cleanup_jit_chain) write and map code; rt_init_main_tc / rt_init_main_stk / rt_pal_init_fsgsbase set up the
# thread context), and every runtime-internal sublabel (an `rt_*` label with a dot, such as
# `rt_acr_ctx_switch.gs_done`). Audited by name against src/xa_acr*.aln and src/xa_air_rt*.aln.
# local
def xav_amir_internal_unwind_p(lbl) -> bool:
    if (not (stringp(lbl) and (al_len(lbl) >= 6) and al_truthy(string_eq_at(lbl, 0, "rt_")))):
        return None
    else:
        return al_or(
            (lambda __xar_k: (al_or(
                string_eq_at(lbl, 0, "rt_acr_ctx_"),
                lambda: al_or(
                    string_eq_at(lbl, 0, "rt_acr_tc_"),
                    lambda: al_or(
                        string_eq_at(lbl, 0, "rt_acr_desc_"),
                        lambda: al_or(
                            string_eq_at(lbl, 0, "rt_acr_scrub_"),
                            lambda: al_or(
                                string_eq_at(lbl, 0, "rt_acr_park_"),
                                lambda: (
                                    al_equal(lbl, "rt_acr_actor_catch") or
                                    (
                                        al_equal(lbl, "rt_acr_clear_tc") or
                                        (
                                            al_equal(lbl, "rt_acr_clear_desc") or
                                            (
                                                al_equal(lbl, "rt_acr_init_tc") or
                                                (
                                                    al_equal(lbl, "rt_acr_reactor_wait_park") or
                                                    (
                                                        al_equal(lbl, "rt_acr_actor_finish") or
                                                        (
                                                            al_equal(lbl, "rt_acr_finish_handoff") or
                                                            (al_equal(lbl, "rt_acr_sys_mremap") or al_equal(lbl, "rt_acr_madvise"))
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
            ) if al_equal(__xar_k, 97) else (al_equal(lbl, "rt_catch_barrier") if al_equal(__xar_k, 99) else ((al_equal(lbl, "rt_init_main_tc") or al_equal(lbl, "rt_init_main_stk")) if al_equal(__xar_k, 105) else (string_eq_at(lbl, 0, "rt_lib_") if al_equal(__xar_k, 108) else (al_equal(lbl, "rt_m4b_ur_arena_r15") if al_equal(__xar_k, 109) else ((
                al_equal(lbl, "rt_pal_pthread_trampoline") or
                (
                    al_equal(lbl, "rt_pal_pthread_trampoline_prep") or
                    (al_equal(lbl, "rt_pal_pthread_trampoline_fini") or al_equal(lbl, "rt_pal_init_fsgsbase"))
                )
            ) if al_equal(__xar_k, 112) else ((al_equal(lbl, "rt_sb_longjmp") or al_equal(lbl, "rt_sb_catch")) if al_equal(__xar_k, 115) else ((
                al_equal(lbl, "rt_try_catch") or
                (al_equal(lbl, "rt_tail_guard_ret") or al_equal(lbl, "rt_thr_pthread_start"))
            ) if al_equal(__xar_k, 116) else (al_or(
                string_eq_at(lbl, 0, "rt_w2s_jit_"),
                lambda: (
                    al_equal(lbl, "rt_w2p_actor_catch") or
                    (
                        al_equal(lbl, "rt_w2s_install_jit") or
                        (al_equal(lbl, "rt_w2s_unpack_chunks") or al_equal(lbl, "rt_w2s_cleanup_jit_chain"))
                    )
                )
            ) if al_equal(__xar_k, 119) else None))))))))))(al_at(lbl, 3)),
            lambda: al_or(
                xav_str_contains_p(lbl, "."),
                lambda: al_or(
                    xav_str_ends_with_p(lbl, "_entry"),
                    lambda: al_or(
                        xav_str_ends_with_p(lbl, "_main"),
                        lambda: al_or(
                            xav_str_ends_with_p(lbl, "_job"),
                            lambda: al_or(xav_str_ends_with_p(lbl, "_loop"), lambda: xav_str_ends_with_p(lbl, "_worker"))
                        )
                    )
                )
            )
        )

# Labels whose address unprivileged MIR may never materialize via `lea-rip` (op 15) or a quad-label data word (op 47):
# non-returning trap/unwind trampolines (including `rt_unwind_return`, `rt_bad_ret`, `rt_b_error`, `rt_err_*`,
# `rt_sb_do_longjmp`), internal unwind/barrier/catch-hook/thread-start/return-guard labels, the trampolines that
# transfer to a code address passed in a register (xav-amir-tramp-target-reg, so no indirect call bypasses that
# register's check), M4b trampoline code only the runtime enters (xav-amir-rt-tramp-code-lbl-p), and non-local
# dot-labels (e.g. `.Lm4b_ur_noar` inside `rt_unwind_return`).
# local
def xav_amir_forbid_lrip_p[V](lbl, local_lbls: dict[str, V]) -> bool:
    if al_truthy(xav_trap_label_p(lbl)):
        return True
    elif al_truthy(xav_amir_internal_unwind_p(lbl)):
        return True
    elif (not stringp(lbl)):
        return None
    elif (al_equal(lbl, "rt_tail_guard") or
        al_equal(lbl, "rt_tail_guard_chk") or
        al_equal(lbl, "rt_x64_wr_slow")):
        return True
    elif al_truthy(xav_amir_rt_tramp_code_lbl_p(lbl)):
        return True
    elif (xav_amir_tramp_target_reg(lbl) >= 0):
        return True
    elif (al_truthy(xav_str_starts_with_p(lbl, ".")) and (not (xav_lbl_key(lbl) in local_lbls))):
        return True
    else:
        return None

# True when `lbl` is a code label some function of the dump defines in its instruction stream (code-lbls) that is
# neither a function entry nor defined in the current function (local-lbls): the inside of another function, which
# no rip-relative reference may name (its blocks are verified only in that function's own states).
# local
def xav_amir_foreign_code_lbl_p[V](lbl, local_lbls: dict[str, V], fn_entries: XaiStrSet, code_lbls: XaiStrSet) -> bool:
    return (
        (
            lambda k:
                (
                    al_bool((k in code_lbls)) and
                    (al_bool((not (k in fn_entries))) and al_bool((not (k in local_lbls))))
                )
        )(xav_lbl_key(lbl))
        if (stringp(lbl) or numberp(lbl))
        else None
    )

# True when byte `c` is an ASCII letter or digit, the bytes of an XAO object prefix (xav-amir-objpfx-len).
# local
def xav_amir_alnum_byte_p(c: int) -> bool:
    return (
        (al_bool((c >= 48)) and al_bool((c <= 57))) or
        ((al_bool((c >= 65)) and al_bool((c <= 90))) or (al_bool((c >= 97)) and al_bool((c <= 122))))
    )

# Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII letter or digit, or `n`.
# local
def xav_amir_alnum_end(s: str, i: int, n: int) -> int:
    if ((i < n) and al_truthy(xav_amir_alnum_byte_p(al_at(s, i)))):
        return xav_amir_alnum_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII digit, or `n`.
# local
def xav_amir_digit_end(s: str, i: int, n: int) -> int:
    if ((i < n) and (al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xav_amir_digit_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Index past the `_`-ended all-digit groups of `s` from `i` (below `n`): the `<idx>_` suffix the linker appends to an
# object prefix whose hash another unit already took (`o<hash>_<idx>_`).
# local
def xav_amir_digit_groups_end(s: str, i: int, n: int) -> int:
    e = xav_amir_digit_end(s, i, n)
    if ((e > i) and (e < n) and al_num_eq(al_at(s, e), 95)):
        return xav_amir_digit_groups_end(s, al_wrap((e + 1)), n)
    else:
        return i

# Length of the XAO object prefix label `lbl` starts with, or 0 when it has none: xa-obj-sym, xa-fn-lbl-of and
# xa-clo-lbl-of spell a unit's labels `<prefix><ns><rest>` with an object prefix of letters and digits ended by `_`,
# behind at most one leading `_` and followed by any `_`-ended all-digit groups (`std_`, `o<hash>_`, `o<hash>_2_`,
# `_rt_`). A prefix never holds the `:` that ends a function namespace (`xfn:<name>`, `xclo:<name>`), never starts
# with `x` (a namespace of its own: `xfn_<id>`, `xclo_lam_*`) and is never the C export namespace `alien_`, whose rest
# is a user function name.
# local
def xav_amir_objpfx_len(lbl: str) -> int:
    n = al_len(lbl)
    s = (1 if ((n > 0) and al_num_eq(al_at(lbl, 0), 95)) else 0)
    e = xav_amir_alnum_end(lbl, s, n)
    if ((e > s) and
        (e < n) and
        al_num_eq(al_at(lbl, e), 95) and
        (not al_num_eq(al_at(lbl, s), 120)) and
        (not (al_num_eq(al_wrap((e - s)), 5) and al_truthy(string_eq_at(lbl, s, "alien"))))):
        return xav_amir_digit_groups_end(lbl, al_wrap((e + 1)), n)
    else:
        return 0

# True when label `lbl` lies in the user namespace `ns` (`xstr_`, `xfn_`, `xfn:`, ...): `ns` starts the label, bare or
# right behind its XAO object prefix (xav-amir-objpfx-len). A namespace spelled anywhere else, inside a user function
# name (`xclo:foo_xfn_1`, `xfn:foo_xsym_1`, `alien_xq_1`) or after another namespace (`xfn_foo_xbig_1`), never counts,
# so a label lies in one namespace at most.
# local
def xav_amir_user_ns_p(lbl: str, ns: str) -> bool:
    return string_eq_at(lbl, xav_amir_objpfx_len(lbl), ns)

# True when label `lbl` names a static data object the AIR backend materializes with lea-rip only to tag it at once: a
# string or byte vector `xstr_*` / `xbx_*` (the raw `xbx_dr_*` bytes included, which are never tagged), a closure
# `xclo_*` / `xclo:*` (by exact namespace, xav-amir-user-ns-p, so the closure `xclo:foo_xfn_1` of a function named
# `foo_xfn_1` is one) or a static builtin closure `rt_clo_*` (but the code routines rt_clo_name and
# rt_clo_name_in_table), never a code label of the dump, a function entry name or another runtime-reserved label. Its
# raw address counts as a local code label (fpm key 36, xav-amir-llbl-step) until its static-object tag
# (xav-static-data-tag-p) makes it a value, so no call, jump, trampoline, store, delivery or catch handler takes it
# as code and every word read through it is marked too (data bytes are never code).
# local
def xav_amir_static_obj_lbl_p(lbl, code_lbls: XaiStrSet) -> bool:
    return (
        (
            (
                (
                    al_or(
                        (
                            (
                                al_bool((not al_equal(lbl, "rt_clo_name"))) and
                                al_bool((not al_equal(lbl, "rt_clo_name_in_table")))
                            )
                            if al_truthy(xav_str_starts_with_p(lbl, "rt_clo_"))
                            else None
                        ),
                        lambda: (
                            (
                                (
                                    al_or(
                                        xav_amir_user_ns_p(lbl, "xstr_"),
                                        lambda: al_or(
                                            xav_amir_user_ns_p(lbl, "xbx_"),
                                            lambda: al_or(xav_amir_user_ns_p(lbl, "xclo_"), lambda: xav_amir_user_ns_p(lbl, "xclo:"))
                                        )
                                    )
                                    if (not al_truthy(xav_amir_rt_reserved_lbl_p(lbl)))
                                    else None
                                )
                                if (not al_truthy(xav_str_starts_with_p(lbl, ".")))
                                else None
                            )
                            if (not al_truthy(xav_str_starts_with_p(lbl, "rt_")))
                            else None
                        )
                    )
                    if (not al_truthy(xav_amir_user_ns_p(lbl, "xfn:")))
                    else None
                )
                if (not al_truthy(xav_amir_user_ns_p(lbl, "xfn_")))
                else None
            )
            if (not ((not (code_lbls is None)) and (xav_lbl_key(lbl) in code_lbls)))
            else None
        )
        if stringp(lbl)
        else None
    )

# True when lea-rip (op 15) may materialize label `lbl`, the classes AIR MIR takes the address of: a label of the
# current function (local-lbls: a catch handler, jump-table arm or the own entry), a function entry of the dump or, by
# name, an externally callable entry of another unit (xav-env-ext-call-p: `xfn:*`, `<pfx>xfn:*`, non-lambda
# `<pfx>xfn_*`; never bare `xfn_*` or any `xfn_lam_*`), a jump table (`xjtbl_*`), a static data object
# (xav-amir-static-obj-lbl-p) and the two dispatchers a ret-guarded `tailcall.rt` hands rt_tail_guard in r11
# (rt_b_apply, rt_b_funcall). Never any other runtime routine or data word (`rt_sa_main_tc`, `rt_val_t`,
# `rt_has_fsgsbase`, `rt_b_cons`, ...), a value slot or counter (`xsym_*`, `xq_*`, `xpc_*`), a runtime-reserved
# namespace (`acr_*`, `xa_*`, `m4b_*`, `_*`, dot-labels) or a numeric label the current function does not define.
# local
def xav_amir_lrip_lbl_ok_p[V](lbl, local_lbls: dict[str, V], fn_entries: XaiStrSet, code_lbls: XaiStrSet) -> bool:
    if (not (stringp(lbl) or numberp(lbl))):
        return None
    elif (xav_lbl_key(lbl) in local_lbls):
        return True
    elif (xav_lbl_key(lbl) in fn_entries):
        return True
    elif numberp(lbl):
        return None
    elif (al_equal(lbl, "rt_b_apply") or al_equal(lbl, "rt_b_funcall")):
        return True
    elif al_truthy(xav_amir_static_obj_lbl_p(lbl, code_lbls)):
        return True
    elif (al_truthy(xav_str_starts_with_p(lbl, "rt_")) or
        al_truthy(xav_str_starts_with_p(lbl, ".")) or
        al_truthy(xav_amir_rt_reserved_lbl_p(lbl))):
        return None
    else:
        return al_or(xav_env_ext_call_p(lbl), lambda: xav_amir_user_ns_p(lbl, "xjtbl_"))

# O(1) byte-dispatched membership test for the `rt_p*` runtime data globals (split out to stay compact).
# local
def xav_amir_rt_data_global_p_p(lbl: str) -> bool:
    return (
        al_equal(lbl, "rt_perm_lock") or
        (
            al_equal(lbl, "rt_perm_ptr") or
            (
                al_equal(lbl, "rt_perm_end") or
                (
                    al_equal(lbl, "rt_perm_chunk_head") or
                    (
                        al_equal(lbl, "rt_pool_lock") or
                        (
                            al_equal(lbl, "rt_pool_inited") or
                            (
                                al_equal(lbl, "rt_pool_nworkers") or
                                (
                                    al_equal(lbl, "rt_pool_wake_seq") or
                                    (
                                        al_equal(lbl, "rt_pool_stop") or
                                        (
                                            al_equal(lbl, "rt_pool_l0_lock") or
                                            (
                                                al_equal(lbl, "rt_pool_l0_job") or
                                                (
                                                    al_equal(lbl, "rt_pool_l0_gen") or
                                                    (
                                                        al_equal(lbl, "rt_pool_l0_done") or
                                                        (
                                                            al_equal(lbl, "rt_pool_l0_scratch") or
                                                            (
                                                                al_equal(lbl, "rt_pool_l0_inline_job") or
                                                                (
                                                                    al_equal(lbl, "rt_pool_l1_lock") or
                                                                    (
                                                                        al_equal(lbl, "rt_pool_l1_job") or
                                                                        (
                                                                            al_equal(lbl, "rt_pool_l1_done") or
                                                                            (
                                                                                al_equal(lbl, "rt_pool_l1_helpers") or
                                                                                (
                                                                                    al_equal(lbl, "rt_pool_l1_inline_job") or
                                                                                    (
                                                                                        al_equal(lbl, "rt_pool_fut_lock") or
                                                                                        (
                                                                                            al_equal(lbl, "rt_pool_fut_ring") or
                                                                                            (
                                                                                                al_equal(lbl, "rt_pool_fut_head") or
                                                                                                (
                                                                                                    al_equal(lbl, "rt_pool_fut_tail") or
                                                                                                    (
                                                                                                        al_equal(lbl, "rt_peer_lock") or
                                                                                                        (
                                                                                                            al_equal(lbl, "rt_peer_buckets") or
                                                                                                            (
                                                                                                                al_equal(lbl, "rt_proc_lock") or
                                                                                                                (
                                                                                                                    al_equal(lbl, "rt_proc_generation") or
                                                                                                                    (al_equal(lbl, "rt_proc_tab") or al_equal(lbl, "rt_pal_futex_table"))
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

# O(1) byte-dispatched membership test for runtime .data/.bss globals outside the prefix families of xav-amir-rt-data-lbl-p.
# local
def xav_amir_rt_data_global_p(lbl: str, c3: int) -> bool:
    __xar_case_k = c3
    if al_equal(__xar_case_k, 97):
        return (
            al_equal(lbl, "rt_arena_stack") or
            (al_equal(lbl, "rt_actor_lock") or al_equal(lbl, "rt_actor_buckets"))
        )
    elif al_equal(__xar_case_k, 99):
        return (
            al_equal(lbl, "rt_cli_call_args") or
            (
                al_equal(lbl, "rt_cli_argc") or
                (
                    al_equal(lbl, "rt_cli_argv") or
                    (
                        al_equal(lbl, "rt_cli_envp") or
                        (
                            al_equal(lbl, "rt_const_roots_head") or
                            (
                                al_equal(lbl, "rt_const_frozen") or
                                (al_equal(lbl, "rt_cpend_next") or al_equal(lbl, "rt_conn_pend"))
                            )
                        )
                    )
                )
            )
        )
    elif al_equal(__xar_case_k, 100):
        return (
            al_equal(lbl, "rt_dyn_roots_head") or
            (al_equal(lbl, "rt_dead_thr_lock") or al_equal(lbl, "rt_dead_thr_head"))
        )
    elif al_equal(__xar_case_k, 104):
        return (al_equal(lbl, "rt_hash_seed") or (al_equal(lbl, "rt_hs_next") or al_equal(lbl, "rt_hs_slots")))
    elif al_equal(__xar_case_k, 106):
        return al_equal(lbl, "rt_jit_symtab")
    elif al_equal(__xar_case_k, 108):
        return (al_equal(lbl, "rt_listen_fd") or al_equal(lbl, "rt_listen_port"))
    elif al_equal(__xar_case_k, 109):
        return (
            al_equal(lbl, "rt_mut_roots_head") or
            (
                al_equal(lbl, "rt_main_stk_limit") or
                (
                    al_equal(lbl, "rt_multicore_active") or
                    (
                        al_equal(lbl, "rt_mon_fl_lock") or
                        (
                            al_equal(lbl, "rt_mon_freelist") or
                            (
                                al_equal(lbl, "rt_msg_slab_lock") or
                                (
                                    al_equal(lbl, "rt_msg_slab_head") or
                                    (
                                        al_equal(lbl, "rt_msg_slab_cnt") or
                                        (al_equal(lbl, "rt_mmap_tab") or al_equal(lbl, "rt_media_hw_flags"))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    elif al_equal(__xar_case_k, 110):
        return (
            al_equal(lbl, "rt_node_id") or
            (
                al_equal(lbl, "rt_next_local_id") or
                (al_equal(lbl, "rt_nur_rsv_base") or al_equal(lbl, "rt_nur_rsv_end"))
            )
        )
    elif al_equal(__xar_case_k, 112):
        return xav_amir_rt_data_global_p_p(lbl)
    elif al_equal(__xar_case_k, 114):
        return (
            al_equal(lbl, "rt_rem_head") or
            (al_equal(lbl, "rt_remote_pend") or al_equal(lbl, "rt_rl_stdin_poison"))
        )
    elif al_equal(__xar_case_k, 115):
        return (
            al_equal(lbl, "rt_static_roots_start") or
            (
                al_equal(lbl, "rt_static_roots_end") or
                (
                    al_equal(lbl, "rt_str_empty") or
                    (
                        al_equal(lbl, "rt_sym_lock") or
                        (
                            al_equal(lbl, "rt_sym_buckets") or
                            (
                                al_equal(lbl, "rt_semi_size") or
                                (al_equal(lbl, "rt_shm_generation") or al_equal(lbl, "rt_shm_tab"))
                            )
                        )
                    )
                )
            )
        )
    elif al_equal(__xar_case_k, 116):
        return al_equal(lbl, "rt_tcp_conn_cnt")
    elif al_equal(__xar_case_k, 117):
        return (
            al_equal(lbl, "rt_user_cli_list") or
            (
                al_equal(lbl, "rt_ux_fd_lock") or
                (
                    al_equal(lbl, "rt_ux_fd_generation") or
                    (al_equal(lbl, "rt_unix_fd_tab") or al_equal(lbl, "rt_uring_tab"))
                )
            )
        )
    elif al_equal(__xar_case_k, 119):
        return al_equal(lbl, "rt_weak_swept")
    elif al_equal(__xar_case_k, 120):
        return (
            al_equal(lbl, "rt_xf_blk_lock") or
            (al_equal(lbl, "rt_xf_blk_head") or al_equal(lbl, "rt_xf_blk_cnt"))
        )
    else:
        return None

# True when label `lbl` names a runtime data word or static object rather than code, which no direct call or jump may
# target (its bytes are no instructions): the data tables `rt_d_*` (every `'data` declaration of the AIR runtime), the
# feature flags `rt_has_*`, the main thread-context saves `rt_sa_*`, the option words `rt_opt_*`, the static builtin
# closures `rt_clo_*` (but the code routines rt_clo_name and rt_clo_name_in_table) and `rt_acr_clo_*`, the value
# slots rt_val_t and rt_val_empty_str, and the runtime data globals. Audited by name against src/xa_air_rt*.aln,
# src/xa_acr_runtime.aln and src/xa_comp_mod*.aln.
# local
def xav_amir_rt_data_lbl_p(lbl) -> bool:
    if (not (stringp(lbl) and (al_len(lbl) >= 5) and al_truthy(string_eq_at(lbl, 0, "rt_")))):
        return None
    else:
        c3 = al_at(lbl, 3)
        return al_or(
            (lambda __xar_k: (string_eq_at(lbl, 0, "rt_acr_clo_") if al_equal(__xar_k, 97) else ((
                (
                    al_bool((not al_equal(lbl, "rt_clo_name"))) and
                    al_bool((not al_equal(lbl, "rt_clo_name_in_table")))
                )
                if al_truthy(string_eq_at(lbl, 0, "rt_clo_"))
                else None
            ) if al_equal(__xar_k, 99) else (string_eq_at(lbl, 0, "rt_d_") if al_equal(__xar_k, 100) else (string_eq_at(lbl, 0, "rt_has_") if al_equal(__xar_k, 104) else (string_eq_at(lbl, 0, "rt_opt_") if al_equal(__xar_k, 111) else (string_eq_at(lbl, 0, "rt_sa_") if al_equal(__xar_k, 115) else ((al_equal(lbl, "rt_val_t") or al_equal(lbl, "rt_val_empty_str")) if al_equal(__xar_k, 118) else None))))))))(c3),
            lambda: xav_amir_rt_data_global_p(lbl, c3)
        )

# Scan one MIR instruction list `insts` for D4a privileged ISA opcodes (`227..234`, `237`) with zero helper calls.
# local
def xav_amir_unpriv_d4a_insts(insts, fn_name: str, idx: int) -> str | None:
    if (insts is None):
        return None
    else:
        ins = head(insts)
        if (pairp(ins) and
            al_truthy((
                lambda op:
                    (
                        (al_bool((op >= 227)) and (al_bool((op <= 234)) or al_bool(al_num_eq(op, 237))))
                        if al_truthy(fixnump(op))
                        else None
                    )
            )(head(ins)))):
            return (fn_name + "@" + str(idx) + ": forbidden privileged ISA op in unprivileged AIR-bound MIR: " + str(head(ins)))
        else:
            return xav_amir_unpriv_d4a_insts(tail(insts), fn_name, al_wrap((idx + 1)))

# Reject any D4a privileged ISA opcode (`227..234`, `237`) across all MIR entries of an unprivileged AIR-bound dump.
def xav_amir_check_unpriv_d4a_fns(mir_fns) -> str | None:
    if (mir_fns is None):
        return None
    else:
        fe = head(mir_fns)
        t4 = (
            tail(tail(tail(tail(fe))))
            if (pairp(fe) and pairp(tail(fe)) and pairp(tail(tail(fe))) and pairp(tail(tail(tail(fe)))))
            else None
        )
        e = (
            xav_amir_unpriv_d4a_insts(head(t4), str(head(fe)), 0)
            if (pairp(t4) and pairp(head(t4)))
            else None
        )
        if (not (e is None)):
            return e
        else:
            return xav_amir_check_unpriv_d4a_fns(tail(mir_fns))

# True when x86-64 bounds-option value `bopts` enables linked-image CPU-feature FMA/F16C opcodes (`t` or odd bitmask).
# local
def xav_bopts_fpx_p(bopts) -> bool:
    return (
        True
        if al_eq(bopts, True)
        else (al_bool((not al_num_eq((bopts & 1), 0))) if al_truthy(fixnump(bopts)) else None)
    )

# True when x86-64 bounds-option value `bopts` enables the narrow Typed Alien-S `l.isa` matrix under `--strict-unpriv`.
# local
def xav_bopts_priv_p(bopts) -> bool:
    return (al_bool((not al_num_eq((bopts & 2), 0))) if al_truthy(fixnump(bopts)) else None)

# Validate D4a privileged & entropy x86-64 MIR opcodes `227..237` (rejecting privileged ops under `--strict-unpriv`
# unless `--allow-priv-isa` is also active).
# local
def xav_amir_check_d4a_isa(ins, fn_name: str, idx: int, strict_p: bool, allow_priv: bool, op: int, alen: int) -> str | None:
    if (al_num_eq(op, 235) or al_num_eq(op, 236)):
        if (al_num_eq(alen, 2) and al_truthy(xav_reg_ok_p(xav_i1(ins)))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid rdrand/rdseed operand in op " + str(op))
    elif (al_truthy(strict_p) and (not al_truthy(allow_priv))):
        return (fn_name + "@" + str(idx) + ": forbidden privileged ISA op under --strict-unpriv: " + str(op))
    elif (not al_num_eq(alen, 1)):
        return (fn_name + "@" + str(idx) + ": unexpected operands on 0-arg op " + str(op))
    else:
        return None

# Validate 128-bit lane-selector AVX2 opcodes `257`/`258` and AVX `vcmppd` (`270`, 5-bit predicate `0..31`).
# local
def xav_amir_check_avx2_lane(ins, fn_name: str, idx: int, op: int, alen: int) -> str | None:
    if al_num_eq(op, 257):
        if (al_num_eq(alen, 5) and
            al_truthy(xav_reg_ok_p(xav_i1(ins))) and
            al_truthy(xav_reg_ok_p(xav_i2(ins))) and
            al_truthy(xav_reg_ok_p(xav_i3(ins))) and
            al_truthy(fixnump(xav_i4(ins))) and
            (al_num_eq(xav_i4(ins), 0) or al_num_eq(xav_i4(ins), 1))):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid vinserti128 operand in op 257")
    elif al_num_eq(op, 270):
        if (al_num_eq(alen, 5) and
            al_truthy(xav_reg_ok_p(xav_i1(ins))) and
            al_truthy(xav_reg_ok_p(xav_i2(ins))) and
            al_truthy(xav_reg_ok_p(xav_i3(ins))) and
            al_truthy(fixnump(xav_i4(ins))) and
            (xav_i4(ins) >= 0) and
            (xav_i4(ins) <= 31)):
            return None
        else:
            return (fn_name + "@" + str(idx) + ": invalid vcmppd operand in op 270")
    elif (al_num_eq(alen, 4) and
        al_truthy(xav_reg_ok_p(xav_i1(ins))) and
        al_truthy(xav_reg_ok_p(xav_i2(ins))) and
        al_truthy(fixnump(xav_i3(ins))) and
        (al_num_eq(xav_i3(ins), 0) or al_num_eq(xav_i3(ins), 1))):
        return None
    else:
        return (fn_name + "@" + str(idx) + ": invalid vextracti128 operand in op 258")

# Check structure and operand bounds for AIR-emitted x86-64 MIR via O(1) `case op` dispatch.
# Handles extended opcodes (AIR SIMD 164..176, FSGSBASE 177..178, paddb 179, movdqu-xrip 180, pcmpgtb 181, ror r64 183,
# minsd/maxsd 184..185, I/O fences 186, scale-1 SIB qword load/store 187/188, tzcnt 189, SIB qword read-modify-write 190, align32 191,
# SSE SIB movsd/movss 196/197, SIB vector moves 210/211, AVX2 int 249..260; rejects Win64
# probe 182); label ops route to `xav-amir-check-inst-labels`.
def xav_amir_check_inst_bounds[V](ins, fn_name: str, idx: int, local_lbls: dict[str, V], fn_entries: XaiStrSet, code_lbls: XaiStrSet, strict_p: bool, bopts):
    if (not pairp(ins)):
        return (fn_name + "@" + str(idx) + ": MIR instruction is not a list")
    else:
        op = head(ins)
        alen = xav_list_len(ins)
        if ((not numberp(op)) or
            (op < 0) or
            (op > 272) or
            al_num_eq(op, 146) or
            al_num_eq(op, 147) or
            al_num_eq(op, 149) or
            al_num_eq(op, 182)):
            return (fn_name + "@" + str(idx) + ": MIR opcode out of range 0..272: " + str(op))
        else:
            __xar_case_k = op
            if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 180):
                return xav_amir_check_inst_labels(ins, fn_name, idx, local_lbls, fn_entries, code_lbls, strict_p, op, alen)
            elif al_equal(__xar_case_k, 177) or al_equal(__xar_case_k, 178):
                if (not (al_num_eq(alen, 2) and al_truthy(xav_reg_ok_p(xav_i1(ins))))):
                    return (fn_name + "@" + str(idx) + ": invalid FSGSBASE reg operand in op " + str(op))
                elif al_num_eq(op, 177):
                    return (fn_name + "@" + str(idx) + ": forbidden rdgsbase: the GS base is the thread-context pointer")
                else:
                    return (fn_name + "@" + str(idx) + ": forbidden wrgsbase: the GS base is the thread-context pointer")
            elif al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 259) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid SIMD reg-reg operand in op " + str(op))
            elif al_equal(__xar_case_k, 263):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid reg-reg operand in op 263")
            elif al_equal(__xar_case_k, 171):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid vpmovsxdq-ym operand in op 171")
            elif al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226):
                return xav_check_fpx_inst(ins, fn_name, idx, op, alen)
            elif al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224):
                return xav_check_fpx_inst(ins, fn_name, idx, op, alen)
            elif al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid VEX yyy operand in op " + str(op))
            elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
                if (not ((al_num_eq(alen, 4) or al_num_eq(alen, 5)) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins))) and
                    (al_num_eq(alen, 4) or al_truthy(xav_i32_ok_p(xav_i4(ins)))))):
                    return (fn_name + "@" + str(idx) + ": invalid SIB load operand in op " + str(op))
                elif al_num_eq(xav_i3(ins), 4):
                    return (fn_name + "@" + str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + str(op))
                else:
                    return None
            elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197):
                if (not (al_num_eq(alen, 6) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i4(ins))) and
                    al_truthy(fixnump(nth(5, ins))) and
                    (nth(5, ins) >= 0) and
                    (nth(5, ins) <= 3))):
                    return (fn_name + "@" + str(idx) + ": invalid SSE SIB load operand in op " + str(op))
                elif al_num_eq(xav_i3(ins), 4):
                    return (fn_name + "@" + str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + str(op))
                else:
                    return None
            elif al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211):
                if (not (al_num_eq(alen, 7) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i4(ins))) and
                    al_truthy(fixnump(xav_i5(ins))) and
                    (xav_i5(ins) >= 0) and
                    (xav_i5(ins) <= 3) and
                    al_truthy(fixnump(nth(6, ins))) and
                    (nth(6, ins) >= 0) and
                    (nth(6, ins) <= 3))):
                    return (fn_name + "@" + str(idx) + ": invalid SIB vector move operand in op " + str(op))
                elif al_num_eq((xav_i2(ins) if al_num_eq(op, 211) else xav_i3(ins)), 4):
                    return (fn_name + "@" + str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + str(op))
                else:
                    return None
            elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 248):
                if (not ((al_num_eq(alen, 4) or al_num_eq(alen, 5)) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins))) and
                    (al_num_eq(alen, 4) or al_truthy(xav_i32_ok_p(xav_i4(ins)))))):
                    return (fn_name + "@" + str(idx) + ": invalid SIB store operand in op " + str(op))
                elif al_num_eq(xav_i2(ins), 4):
                    return (fn_name + "@" + str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + str(op))
                else:
                    return None
            elif al_equal(__xar_case_k, 140):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_valid_cc_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid setcc operand in op 140")
            elif al_equal(__xar_case_k, 141):
                if (al_num_eq(alen, 2) and al_truthy(xav_reg_ok_p(xav_i1(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid movzx-rb operand in op 141")
            elif al_equal(__xar_case_k, 142):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i2(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid mov-mi64 operand in op 142")
            elif al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid movsx/movzx-rm operand in op " + str(op))
            elif al_equal(__xar_case_k, 144):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid mov-mr16 operand in op 144")
            elif al_equal(__xar_case_k, 145):
                if (al_num_eq(alen, 4) and
                    al_truthy(fixnump(xav_i1(ins))) and
                    (al_num_eq(xav_i1(ins), 8) or al_num_eq(xav_i1(ins), 16) or al_num_eq(xav_i1(ins), 32)) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid movsx-rr operand in op 145")
            elif al_equal(__xar_case_k, 148):
                if (not (al_num_eq(alen, 6) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins))) and
                    al_truthy(fixnump(xav_i4(ins))) and
                    (xav_i4(ins) >= 0) and
                    (xav_i4(ins) <= 3) and
                    al_truthy(xav_i32_ok_p(xav_i5(ins))))):
                    return (fn_name + "@" + str(idx) + ": invalid lea-sib operand in op 148")
                elif al_num_eq(xav_i3(ins), 4):
                    return (fn_name + "@" + str(idx) + ": forbidden rsp (reg 4) as lea-sib index in op 148")
                else:
                    return None
            elif al_equal(__xar_case_k, 150):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_i32_ok_p(xav_i1(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid mov-gsi64 operand in op 150")
            elif al_equal(__xar_case_k, 151):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid movdqu-mx operand in op 151")
            elif al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid SSE/SHA-NI reg-reg operand in op " + str(op))
            elif al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 239) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 265):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(fixnump(xav_i3(ins))) and
                    (xav_i3(ins) >= 0) and
                    (xav_i3(ins) <= 255)):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid SSE/SSSE3 xxi imm8 operand in op " + str(op))
            elif al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 270):
                return xav_amir_check_avx2_lane(ins, fn_name, idx, op, alen)
            elif al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162):
                if (al_num_eq(alen, 4) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid scalar FMA operands")
            elif al_equal(__xar_case_k, 163):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid xor-rr32 operands")
            elif al_equal(__xar_case_k, 53):
                if al_truthy(strict_p):
                    return (fn_name + "@" + str(idx) + ": forbidden raw syscall under --strict-unpriv")
                else:
                    return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
            elif al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 229) or al_equal(__xar_case_k, 230) or al_equal(__xar_case_k, 231) or al_equal(__xar_case_k, 232) or al_equal(__xar_case_k, 233) or al_equal(__xar_case_k, 234) or al_equal(__xar_case_k, 235) or al_equal(__xar_case_k, 236) or al_equal(__xar_case_k, 237):
                return xav_amir_check_d4a_isa(ins, fn_name, idx, strict_p, xav_bopts_priv_p(bopts), op, alen)
            elif al_equal(__xar_case_k, 183):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(fixnump(xav_i2(ins))) and
                    (xav_i2(ins) >= 0) and
                    (xav_i2(ins) <= 63)):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": rotate immediate out of 0..63 in op 183")
            elif al_equal(__xar_case_k, 186):
                if (al_num_eq(alen, 2) and
                    al_truthy(fixnump(xav_i1(ins))) and
                    (xav_i1(ins) >= 0) and
                    (xav_i1(ins) <= 2)):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": fence kind out of 0..2 in op 186")
            elif al_equal(__xar_case_k, 190):
                if (not (al_num_eq(alen, 6) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i3(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i4(ins))) and
                    al_truthy(fixnump(xav_i5(ins))) and
                    (xav_i5(ins) >= 23) and
                    (xav_i5(ins) <= 27))):
                    return (fn_name + "@" + str(idx) + ": invalid SIB read-modify-write operand in op 190")
                elif al_num_eq(xav_i2(ins), 4):
                    return (fn_name + "@" + str(idx) + ": forbidden rsp (reg 4) as SIB index in op 190")
                else:
                    return None
            elif al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267):
                if (al_num_eq(alen, 1) or
                    (al_num_eq(alen, 2) and
                        al_truthy(fixnump(xav_i1(ins))) and
                        (xav_i1(ins) >= 0) and
                        (xav_i1(ins) <= (63 if al_num_eq(op, 267) else 31)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid align operand in op " + str(op))
            elif al_equal(__xar_case_k, 189):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_reg_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid tzcnt-rr operands")
            elif al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 238):
                if (al_num_eq(alen, 2) and al_truthy(xav_reg_ok_p(xav_i1(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid unary reg operand in op " + str(op))
            elif al_equal(__xar_case_k, 266):
                if (al_num_eq(alen, 3) and
                    al_truthy(xav_reg_ok_p(xav_i1(ins))) and
                    al_truthy(xav_i32_ok_p(xav_i2(ins)))):
                    return None
                else:
                    return (fn_name + "@" + str(idx) + ": invalid add32-ri operands")
            else:
                return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)

# Label, branch-target and rip-relative checks of xav-amir-check-inst-bounds via O(1) `case op` dispatch.
# local
def xav_amir_check_inst_labels[V](ins: list[Any], fn_name: str, idx: int, local_lbls: dict[str, V], fn_entries: XaiStrSet, code_lbls: XaiStrSet, strict_p: bool, op, alen: int):
    __xar_case_k = op
    if al_equal(__xar_case_k, 0):
        if (al_num_eq(alen, 2) and al_truthy(xav_amir_rt_reserved_lbl_p(xav_i1(ins)))):
            return (fn_name + "@" + str(idx) + ": forbidden label definition in a runtime-reserved namespace: " + str(xav_i1(ins)))
        elif (al_num_eq(alen, 2) and
            stringp(xav_i1(ins)) and
            (not al_truthy(string_eq_at(xav_i1(ins), 0, "rt_"))) and
            (not al_truthy(xav_amir_text_lbl_ok_p(xav_i1(ins), al_bool(al_num_eq(idx, 0)))))):
            return (fn_name + "@" + str(idx) + ": forbidden label definition outside the user code namespaces: " + str(xav_i1(ins)))
        else:
            return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
    elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
        if (al_num_eq(alen, 3) and
            al_truthy(xav_valid_cc_p(xav_i1(ins))) and
            al_truthy(xav_lbl_operand_ok_p(xav_i2(ins))) and
            (not (xav_lbl_key(xav_i2(ins)) in local_lbls)) and
            (xav_lbl_key(xav_i2(ins)) in fn_entries)):
            return None
        elif (al_num_eq(alen, 3) and stringp(xav_i2(ins))):
            tgt = xav_i2(ins)
            if al_truthy(string_eq_at(tgt, 0, "rt_")):
                if al_equal(tgt, "rt_x64_wr_slow"):
                    return (fn_name + "@" + str(idx) + ": forbidden conditional branch to call-only runtime leaf: " + tgt)
                elif (not al_truthy((xav_amir_rt_strict_unpriv_p(tgt) if al_truthy(strict_p) else xav_amir_rt_callable_p(tgt)))):
                    return (fn_name + "@" + str(idx) + ": forbidden conditional branch to non-user-callable runtime routine: " + tgt)
                else:
                    return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
            elif (al_truthy(strict_p) and al_truthy(xav_amir_strict_cross_unit_lbl_p(tgt, fn_entries))):
                return (fn_name + "@" + str(idx) + ": forbidden cross-unit conditional branch under --strict-unpriv: " + tgt)
            else:
                return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
        else:
            return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
    elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9):
        if (al_num_eq(alen, 2) and stringp(xav_i1(ins))):
            tgt = xav_i1(ins)
            if al_truthy(string_eq_at(tgt, 0, "rt_")):
                if al_truthy(xav_amir_internal_unwind_p(tgt)):
                    return (fn_name + "@" + str(idx) + ": forbidden branch/call to internal runtime unwind trampoline: " + tgt)
                elif al_truthy(xav_amir_rt_data_lbl_p(tgt)):
                    return (fn_name + "@" + str(idx) + ": forbidden branch/call to a runtime data label: " + tgt)
                elif ((not al_num_eq(op, 9)) and al_equal(tgt, "rt_x64_wr_slow")):
                    return (fn_name + "@" + str(idx) + ": forbidden tail jump to call-only runtime leaf: " + tgt)
                elif (not al_truthy(xav_amir_rt_callable_fast_p(tgt))):
                    return (fn_name + "@" + str(idx) + ": forbidden branch/call to non-user-callable runtime routine: " + tgt)
                elif (al_truthy(strict_p) and (not al_truthy(xav_amir_rt_strict_unpriv_fast_p(tgt)))):
                    return (fn_name + "@" + str(idx) + ": forbidden effectful runtime routine under --strict-unpriv: " + tgt)
                else:
                    return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
            elif (al_truthy(strict_p) and al_truthy(xav_amir_strict_cross_unit_lbl_p(tgt, fn_entries))):
                return (fn_name + "@" + str(idx) + ": forbidden cross-unit call/jump under --strict-unpriv: " + tgt)
            else:
                return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
        else:
            return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
    elif al_equal(__xar_case_k, 15):
        if (not (al_num_eq(alen, 3) and
            al_truthy(xav_reg_ok_p(xav_i1(ins))) and
            al_truthy(xav_lbl_operand_ok_p(xav_i2(ins))))):
            return (fn_name + "@" + str(idx) + ": invalid rip-load operand in op 15")
        elif al_truthy(xav_amir_forbid_lrip_p(xav_i2(ins), local_lbls)):
            return (fn_name + "@" + str(idx) + ": forbidden lea-rip of trap/unwind/non-local label: " + str(xav_i2(ins)))
        elif al_truthy(xav_amir_foreign_code_lbl_p(xav_i2(ins), local_lbls, fn_entries, code_lbls)):
            return (fn_name + "@" + str(idx) + ": rip-relative reference to another function's internal code label: " + str(xav_i2(ins)))
        elif (not al_truthy(xav_amir_lrip_lbl_ok_p(xav_i2(ins), local_lbls, fn_entries, code_lbls))):
            return (fn_name + "@" + str(idx) + ": forbidden lea-rip of a label outside the user code and static data namespaces: " + str(xav_i2(ins)))
        elif (al_truthy(strict_p) and (not al_truthy(xav_amir_clo_strict_unpriv_p(xav_i2(ins))))):
            return (fn_name + "@" + str(idx) + ": forbidden lea-rip of effectful builtin closure under --strict-unpriv: " + str(xav_i2(ins)))
        elif (al_truthy(strict_p) and al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i2(ins), fn_entries))):
            return (fn_name + "@" + str(idx) + ": forbidden cross-unit lea-rip under --strict-unpriv: " + str(xav_i2(ins)))
        else:
            return None
    elif al_equal(__xar_case_k, 16):
        if (al_num_eq(alen, 3) and
            al_truthy(xav_amir_foreign_code_lbl_p(xav_i2(ins), local_lbls, fn_entries, code_lbls))):
            return (fn_name + "@" + str(idx) + ": rip-relative reference to another function's internal code label: " + str(xav_i2(ins)))
        elif (al_num_eq(alen, 3) and
            (not al_truthy(xav_amir_rrip_val_lbl_p(xav_i2(ins), code_lbls))) and
            (not al_truthy(xav_amir_rrip_raw_lbl_p(xav_i2(ins), code_lbls)))):
            return (fn_name + "@" + str(idx) + ": forbidden mov-rrip of a label that is no value slot, flag or counter: " + str(xav_i2(ins)))
        elif (al_truthy(strict_p) and
            al_num_eq(alen, 3) and
            al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i2(ins), fn_entries))):
            return (fn_name + "@" + str(idx) + ": forbidden cross-unit mov-rrip under --strict-unpriv: " + str(xav_i2(ins)))
        else:
            return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
    elif al_equal(__xar_case_k, 17):
        if (al_num_eq(alen, 3) and
            al_truthy(xav_amir_foreign_code_lbl_p(xav_i1(ins), local_lbls, fn_entries, code_lbls))):
            return (fn_name + "@" + str(idx) + ": rip-relative reference to another function's internal code label: " + str(xav_i1(ins)))
        elif (al_num_eq(alen, 3) and
            (not (stringp(xav_i1(ins)) and al_truthy(string_eq_at(xav_i1(ins), 0, "xpc_"))))):
            return (fn_name + "@" + str(idx) + ": forbidden mov-ripr to a label that is no profiling counter: " + str(xav_i1(ins)))
        else:
            return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
    elif al_equal(__xar_case_k, 47):
        if (al_num_eq(alen, 2) and
            al_truthy(xav_lbl_operand_ok_p(xav_i1(ins))) and
            (al_truthy((
                    lambda k:
                        (al_bool((k in code_lbls)) and al_bool((not (k in fn_entries))))
                )(xav_lbl_key(xav_i1(ins)))) or
                (stringp(xav_i1(ins)) and al_truthy(xav_amir_user_ns_p(xav_i1(ins), "xjtbl_"))) or
                al_truthy(xav_amir_forbid_lrip_p(xav_i1(ins), local_lbls)) or
                (not al_truthy(xav_amir_lrip_lbl_ok_p(xav_i1(ins), local_lbls, fn_entries, code_lbls))) or
                (al_truthy(strict_p) and (not al_truthy(xav_amir_clo_strict_unpriv_p(xav_i1(ins))))) or
                (al_truthy(strict_p) and al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i1(ins), fn_entries))))):
            return (fn_name + "@" + str(idx) + ": quad-label data word names a non-entry code label or forbidden runtime label: " + str(xav_i1(ins)))
        else:
            return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)
    elif al_equal(__xar_case_k, 180):
        if (not (al_num_eq(alen, 3) and
            al_truthy(xav_reg_ok_p(xav_i1(ins))) and
            al_truthy(xav_lbl_operand_ok_p(xav_i2(ins))))):
            return (fn_name + "@" + str(idx) + ": invalid movdqu-xrip operand in op 180")
        elif (not al_truthy(xav_amir_static_obj_lbl_p(xav_i2(ins), code_lbls))):
            return (fn_name + "@" + str(idx) + ": forbidden movdqu-xrip of a non-static-data label: " + str(xav_i2(ins)))
        elif (al_truthy(strict_p) and al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i2(ins), fn_entries))):
            return (fn_name + "@" + str(idx) + ": forbidden cross-unit movdqu-xrip under --strict-unpriv: " + str(xav_i2(ins)))
        else:
            return None
    else:
        return xav_check_inst_bounds(ins, fn_name, idx, local_lbls, fn_entries)

# Validate register indices, immediates, and jump/call targets for every lowered x86-64 MIR instruction in a function.
def xav_amir_check_bounds_loop[V](insts: list[Any], idx: int, fn_name: str, local_lbls: dict[str, V], fn_entries: XaiStrSet, code_lbls: XaiStrSet, strict_p: bool, bopts):
    if (insts is None):
        return None
    else:
        e = xav_amir_check_inst_bounds(head(insts), fn_name, idx, local_lbls, fn_entries, code_lbls, strict_p, bopts)
        if (not (e is None)):
            return e
        else:
            return xav_amir_check_bounds_loop(tail(insts), al_wrap((idx + 1)), fn_name, local_lbls, fn_entries, code_lbls, strict_p, bopts)

# True when `insts` contains any FMA3/F16C/SSE4.1/AVX-512VL+DQ opcode (`215`, `216`, `225`, `226`, `262`, `264`, `265`) requiring CPU feature guard proof.
# local
def xav_amir_has_fpx_op_p(insts: list[Any]) -> bool:
    if (insts is None):
        return None
    elif al_truthy((
        lambda op:
            (
                al_bool(al_num_eq(op, 215)) or
                (
                    al_bool(al_num_eq(op, 216)) or
                    (
                        al_bool(al_num_eq(op, 225)) or
                        (
                            al_bool(al_num_eq(op, 226)) or
                            (al_bool(al_num_eq(op, 262)) or (al_bool(al_num_eq(op, 264)) or al_bool(al_num_eq(op, 265))))
                        )
                    )
                )
            )
    )(head(head(insts)))):
        return True
    else:
        return xav_amir_has_fpx_op_p(tail(insts))

# Read GPR `r`'s 3-bit feature-flag tag (`0` none, `1` `rt_has_avx2_fma`, `2` `rt_has_f16c`, `3` `rt_has_sse41`, `4` `rt_has_avx512vl_dq`) from packed mask `rm`.
# local
def xav_fpx_rm_get(rm: int, r: int) -> int:
    return ((rm >> (al_wrap((r * 3)) & 63)) & 7)

# Set GPR `r`'s 3-bit feature-flag tag in packed mask `rm` to `v` (`0..4`).
# local
def xav_fpx_rm_set(rm: int, r: int, v: int) -> int:
    sh = al_wrap((r * 3))
    return ((rm & (al_wrap((7 << (sh & 63))) ^ 281474976710655)) | al_wrap((v << (sh & 63))))

# Clear every GPR in `wmask` from packed 32-bit feature-flag register map `rm`.
# local
def xav_fpx_rm_clr_mask(rm: int, wmask: int, r: int) -> int:
    if (al_num_eq(rm, 0) or al_num_eq(wmask, 0) or (r >= 16)):
        return rm
    elif al_num_eq((wmask & 1), 0):
        return xav_fpx_rm_clr_mask(rm, (wmask >> 1), al_wrap((r + 1)))
    else:
        return xav_fpx_rm_clr_mask(xav_fpx_rm_set(rm, r, 0), (wmask >> 1), al_wrap((r + 1)))

# Pointwise intersection of two packed feature-flag register maps `ra` and `rb`.
# local
def xav_fpx_rm_meet(ra: int, rb: int, r: int, acc: int) -> int:
    if (al_num_eq(ra, 0) or al_num_eq(rb, 0) or (r >= 16)):
        return acc
    else:
        va = xav_fpx_rm_get(ra, r)
        vb = xav_fpx_rm_get(rb, r)
        return xav_fpx_rm_meet(ra, rb, al_wrap((r + 1)), (xav_fpx_rm_set(acc, r, va) if ((va > 0) and al_num_eq(va, vb)) else acc))

# Intersect two `[rbp+disp] -> flag-id` spill-slot maps at a CFG merge point.
# local
def xav_fpx_sm_meet(a: dict[Any, Any], b: dict[Any, Any], ks: list[Any], acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        va = a.get(k)
        vb = b.get(k)
        return xav_fpx_sm_meet(a, b, tail(ks), (map_put(acc, k, va) if ((not (va is None)) and al_equal(va, vb)) else acc))

# Drop every 8-byte spill slot in `sm` overlapping `[wdisp, wdisp + 8)`.
# local
def xav_fpx_sm_kill(sm: dict[Any, Any], ks: list[Any], wdisp: int, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return acc
    else:
        d = head(ks)
        return xav_fpx_sm_kill(sm, tail(ks), wdisp, (
            acc
            if ((d < al_wrap((wdisp + 8))) and (al_wrap((d + 8)) > wdisp))
            else map_put(acc, d, sm.get(d))
        ))

# True when MIR opcode `op` never modifies EFLAGS on x86-64.
# local
def xav_fpx_keep_flags_p(op: int) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 142):
        return True
    else:
        return None

# True when MIR opcode `op` writes no stack memory (safe to preserve `[rbp+disp]` spill-slot facts).
# local
def xav_fpx_keep_sm_p(op: int) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 259) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269) or al_equal(__xar_case_k, 270) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        return True
    else:
        return None

# Sound abstract step of MIR feature-guard state `#(gm rm sm cc)` across one x86-64 MIR instruction `ins`.
# local
def xav_amir_fpx_step(st: list[Any], ins: list[Any]) -> list[Any]:
    op = head(ins)
    gm = al_at(st, 0)
    rm = al_at(st, 1)
    sm = al_at(st, 2)
    cc = al_at(st, 3)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0):
        return st
    elif al_equal(__xar_case_k, 16):
        d = xav_i1(ins)
        lbl = xav_i2(ins)
        fid = (1 if al_equal(lbl, "rt_has_avx2_fma") else (2 if al_equal(lbl, "rt_has_f16c") else (3 if al_equal(lbl, "rt_has_sse41") else (4 if al_equal(lbl, "rt_has_avx512vl_dq") else 0))))
        sm1 = ({} if (al_num_eq(d, 4) or al_num_eq(d, 5)) else sm)
        return [gm, xav_fpx_rm_set(rm, d, fid), sm1, cc]
    elif al_equal(__xar_case_k, 1):
        d = xav_i1(ins)
        s = xav_i2(ins)
        sm1 = ({} if (al_num_eq(d, 4) or al_num_eq(d, 5)) else sm)
        return [gm, xav_fpx_rm_set(rm, d, xav_fpx_rm_get(rm, s)), sm1, cc]
    elif al_equal(__xar_case_k, 3):
        b = xav_i1(ins)
        disp = xav_i2(ins)
        s = xav_i3(ins)
        if (al_num_eq(b, 5) and al_truthy(fixnump(disp))):
            v = xav_fpx_rm_get(rm, s)
            sm0 = (sm if al_num_eq(al_len(sm), 0) else xav_fpx_sm_kill(sm, map_keys(sm), disp, {}))
            return [gm, rm, (map_put(sm0, disp, v) if (v > 0) else sm0), cc]
        else:
            return [gm, rm, {}, cc]
    elif al_equal(__xar_case_k, 2):
        d = xav_i1(ins)
        b = xav_i2(ins)
        disp = xav_i3(ins)
        v = (al_map_get_or(sm, disp, 0) if (al_num_eq(b, 5) and al_truthy(fixnump(disp))) else 0)
        sm1 = ({} if (al_num_eq(d, 4) or al_num_eq(d, 5)) else sm)
        return [gm, xav_fpx_rm_set(rm, d, v), sm1, cc]
    elif al_equal(__xar_case_k, 28):
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        return [gm, rm, sm, (xav_fpx_rm_get(rm, r1) if al_equal(r1, r2) else 0)]
    elif al_equal(__xar_case_k, 10):
        return [gm, rm, sm, (xav_fpx_rm_get(rm, xav_i1(ins)) if al_equal(xav_i2(ins), 0) else 0)]
    elif al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59):
        return [gm, 0, {}, 0]
    else:
        _rm, wmask, _xr, _xw = xav_amir_rw_masks(ins)
        rm1 = xav_fpx_rm_clr_mask(rm, wmask, 0)
        sm1 = (sm if (al_num_eq((wmask & 48), 0) and al_truthy(xav_fpx_keep_sm_p(op))) else {})
        cc1 = (cc if al_truthy(xav_fpx_keep_flags_p(op)) else 0)
        return [gm, rm1, sm1, cc1]

# Meet two MIR feature-guard states `#(gm rm sm cc)` and propagate to instruction index `dst`.
# local
def xav_amir_fpx_prop(dst: int, st: list[Any], states: list[Any], wl: list[Any]) -> tuple[list[Any], list[Any]]:
    if ((dst < 0) or (dst >= al_len(states))):
        return cons(states, wl)
    else:
        cur = al_at(states, dst)
        if (cur is None):
            return cons(vec_set(states, dst, st), cons(dst, wl))
        else:
            gm = (al_at(cur, 0) & al_at(st, 0))
            rm = xav_fpx_rm_meet(al_at(cur, 1), al_at(st, 1), 0, 0)
            sm = (
                {}
                if (al_num_eq(al_len(al_at(cur, 2)), 0) or al_num_eq(al_len(al_at(st, 2)), 0))
                else xav_fpx_sm_meet(al_at(cur, 2), al_at(st, 2), map_keys(al_at(cur, 2)), {})
            )
            cc = (al_at(cur, 3) if al_num_eq(al_at(cur, 3), al_at(st, 3)) else 0)
            jn = [gm, rm, sm, cc]
            if al_equal(jn, cur):
                return cons(states, wl)
            else:
                return cons(vec_set(states, dst, jn), cons(dst, wl))

# Propagate `st` to every target index in `tgts`, returning `(states1 . wl1)`.
# local
def xav_amir_fpx_prop_list(tgts: list[Any], st: list[Any], states: list[Any], wl: list[Any]) -> tuple[list[Any], list[Any]]:
    if (tgts is None):
        return cons(states, wl)
    else:
        r = xav_amir_fpx_prop(head(tgts), st, states, wl)
        return xav_amir_fpx_prop_list(tail(tgts), st, head(r), tail(r))

# Collect instruction indices of all jump-table targets listed in `jtbls`.
# local
def xav_amir_fpx_jtbl_idxs(jtbls, l2i: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (not pairp(jtbls)):
        return acc
    else:
        jt = head(jtbls)
        return xav_amir_fpx_jtbl_idxs(tail(jtbls), l2i, (xav_amir_fpx_jtbl_lbls(tail(jt), l2i, acc) if pairp(jt) else acc))

# Append resolved local indices for one jump table's target label list `lbls`.
# local
def xav_amir_fpx_jtbl_lbls(lbls, l2i: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (not pairp(lbls)):
        return acc
    else:
        k = xav_lbl_key(head(lbls))
        return xav_amir_fpx_jtbl_lbls(tail(lbls), l2i, (cons(l2i.get(k), acc) if (k in l2i) else acc))

# Build label->index map `l2i` over instruction vector `iv[i..n)`.
# local
def xav_amir_fpx_index_lbls(iv: list[Any], i: int, n: int, l2i: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return l2i
    else:
        ins = al_at(iv, i)
        return xav_amir_fpx_index_lbls(iv, al_wrap((i + 1)), n, (map_put(l2i, xav_lbl_key(xav_i1(ins)), i) if al_num_eq(head(ins), 0) else l2i))

# Collect local label indices whose address is taken via `(15 r lbl)` (conservative extra entries, e.g. catch handlers).
# local
def xav_amir_fpx_extra_entries(iv: list[Any], i: int, n: int, l2i: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (i >= n):
        return acc
    else:
        ins = al_at(iv, i)
        if al_num_eq(head(ins), 15):
            k = xav_lbl_key(xav_i2(ins))
            return xav_amir_fpx_extra_entries(iv, al_wrap((i + 1)), n, l2i, (cons(l2i.get(k), acc) if (k in l2i) else acc))
        else:
            return xav_amir_fpx_extra_entries(iv, al_wrap((i + 1)), n, l2i, acc)

# Fixed-point forward MUST-analysis computing proven CPU-feature guard masks `(rt_has_avx2_fma=1, rt_has_f16c=2)`.
# local
def xav_amir_fpx_wl(wl: list[Any], iv: list[Any], n: int, l2i: dict[Any, Any], jt_idxs: list[Any], states: list[Any]) -> list[Any]:
    if (wl is None):
        return states
    else:
        i = head(wl)
        rem = tail(wl)
        st = al_at(states, i)
        ins = al_at(iv, i)
        op = head(ins)
        st1 = xav_amir_fpx_step(st, ins)
        cc0 = al_at(st, 3)
        if al_num_eq(op, 21):
            return xav_amir_fpx_wl(rem, iv, n, l2i, jt_idxs, states)
        elif al_num_eq(op, 7):
            k = xav_lbl_key(xav_i1(ins))
            r = (xav_amir_fpx_prop(l2i.get(k), st1, states, rem) if (k in l2i) else cons(states, rem))
            return xav_amir_fpx_wl(tail(r), iv, n, l2i, jt_idxs, head(r))
        elif (al_num_eq(op, 8) or al_num_eq(op, 60)):
            r = xav_amir_fpx_prop_list(jt_idxs, st1, states, rem)
            return xav_amir_fpx_wl(tail(r), iv, n, l2i, jt_idxs, head(r))
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            ccs = xav_i1(ins)
            k = xav_lbl_key(xav_i2(ins))
            gbit = (al_wrap((1 << (al_wrap((cc0 - 1)) & 63))) if (cc0 > 0) else 0)
            st_t = (
                [(al_at(st1, 0) | gbit), al_at(st1, 1), al_at(st1, 2), 0]
                if (al_equal(ccs, "ne") and (gbit > 0))
                else st1
            )
            st_f = (
                [(al_at(st1, 0) | gbit), al_at(st1, 1), al_at(st1, 2), 0]
                if (al_equal(ccs, "e") and (gbit > 0))
                else st1
            )
            r1 = xav_amir_fpx_prop(al_wrap((i + 1)), st_f, states, rem)
            r2 = (xav_amir_fpx_prop(l2i.get(k), st_t, head(r1), tail(r1)) if (k in l2i) else r1)
            return xav_amir_fpx_wl(tail(r2), iv, n, l2i, jt_idxs, head(r2))
        elif (al_num_eq(op, 9) and al_truthy(xav_trap_label_p(xav_i1(ins)))):
            return xav_amir_fpx_wl(rem, iv, n, l2i, jt_idxs, states)
        else:
            r = xav_amir_fpx_prop(al_wrap((i + 1)), st1, states, rem)
            return xav_amir_fpx_wl(tail(r), iv, n, l2i, jt_idxs, head(r))

# Scan `iv[i..n)` verifying that every `215/216` (FMA3), `225/226` (F16C), `262` (SSE4.1), and `264/265` (AVX-512VL+DQ) instruction is dominated by its flag guard.
# local
def xav_amir_fpx_check_sites(iv: list[Any], states: list[Any], i: int, n: int, fn_name: str) -> str | None:
    if (i >= n):
        return None
    else:
        op = head(al_at(iv, i))
        need = (1 if (al_num_eq(op, 215) or al_num_eq(op, 216)) else (2 if (al_num_eq(op, 225) or al_num_eq(op, 226)) else (4 if al_num_eq(op, 262) else (8 if (al_num_eq(op, 264) or al_num_eq(op, 265)) else 0))))
        if al_num_eq(need, 0):
            return xav_amir_fpx_check_sites(iv, states, al_wrap((i + 1)), n, fn_name)
        else:
            st = al_at(states, i)
            gm = (0 if (st is None) else al_at(st, 0))
            if (not al_num_eq((gm & need), 0)):
                return xav_amir_fpx_check_sites(iv, states, al_wrap((i + 1)), n, fn_name)
            else:
                return (fn_name + "@" + str(i) + ": numeric SIMD opcode " + str(op) + " requires proven " + ("rt_has_avx2_fma" if al_num_eq(need, 1) else ("rt_has_f16c" if al_num_eq(need, 2) else ("rt_has_sse41" if al_num_eq(need, 4) else "rt_has_avx512vl_dq"))) + " guard or byte-grounded CPU feature evidence")

# Fill vector `v` from list `xs` starting at index `i`.
# local
# !unique: v: (!vec any)
def xav_amir_fpx_l2v(xs: list[Any], v: list[Any], i: int) -> list[Any]:
    if (xs is None):
        return v
    else:
        return xav_amir_fpx_l2v(tail(xs), map_put(v, i, head(xs)), al_wrap((i + 1)))

# Verify MIR-level CPU feature guards for FMA3 (`215`/`216`) and F16C (`225`/`226`) ops when `--image` is not active.
def xav_amir_fpx_guard_err(insts: list[Any], fn_name: str, jtbls) -> str | None:
    if (not al_truthy(xav_amir_has_fpx_op_p(insts))):
        return None
    else:
        n = xav_list_len(insts)
        iv = xav_amir_fpx_l2v(insts, ([None] * n), 0)
        l2i = xav_amir_fpx_index_lbls(iv, 0, n, {})
        jt_idxs = xav_amir_fpx_jtbl_idxs(jtbls, l2i, None)
        seeds = cons(0, xav_amir_fpx_extra_entries(iv, 0, n, l2i, None))
        r0 = xav_amir_fpx_prop_list(seeds, [0, 0, {}, 0], ([None] * n), None)
        states = xav_amir_fpx_wl(tail(r0), iv, n, l2i, jt_idxs, head(r0))
        return xav_amir_fpx_check_sites(iv, states, 0, n, fn_name)

# RW masks extending xav-inst-rw-masks for R5 opcodes 140..150 with direct O(1) handling of the top hot MIR opcodes
# (avoiding a second dispatch into xav-inst-rw-masks on ~90% of instructions).
def xav_amir_rw_masks(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267):
        return (0, 0, 0, 0)
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14):
        return (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 3):
        return ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), 0, 0, 0)
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 70):
        return (0, xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 142):
        return (xav_bitm(xav_i1(ins)), 0, 0, 0)
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 266):
        b = xav_bitm(xav_i1(ins))
        return (b, b, 0, 0)
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
        return ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), 0, 0, 0)
    elif al_equal(__xar_case_k, 140):
        b = xav_bitm(xav_i2(ins))
        return (b, b, 0, 0)
    elif al_equal(__xar_case_k, 141):
        b = xav_bitm(xav_i1(ins))
        return (b, b, 0, 0)
    elif al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 144):
        return ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), 0, 0, 0)
    elif al_equal(__xar_case_k, 145):
        return (xav_bitm(xav_i3(ins)), xav_bitm(xav_i2(ins)), 0, 0)
    elif al_equal(__xar_case_k, 148):
        return ((xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)), 0, 0)
    else:
        return xav_inst_rw_masks(ins)

# Memory access classification extending xav-mem-access-info for R5 opcodes 142..144 with direct hot-op fast paths.
def xav_amir_mem_info(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 267) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 145) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 191):
        return (0, 0, 0, 0)
    elif al_equal(__xar_case_k, 2):
        return (1, xav_i2(ins), xav_i3(ins), 8)
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 142):
        return (3, xav_i1(ins), xav_i2(ins), 8)
    elif al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245):
        return (1, xav_i2(ins), xav_i3(ins), 2)
    elif al_equal(__xar_case_k, 144):
        return (4, xav_i1(ins), xav_i2(ins), 2)
    else:
        return xav_mem_access_info(ins)

# AIR MIR abstract state (14-element flat vector for O(1) indexed access):
#   0: rsp           (int <= 0, multiple of 8)
#   1: nslots        (int >= 0 from prologue push-i)
#   2: flags         (bit 0=framed, 1=has-pushi, 2=rbp-saved, 3=rbx-saved, 4=r14-saved, 5=r15-saved,
#                     6=rbx-dirty, 7=r14-dirty, 8=r15-dirty, 9=in-gc-pro, 10=running-count frame: prologue
#                     header below meta-ngc, count stores (142 rbp -8 c) before safepoints, see xa-be-x64-gcd;
#                     11=r9-catch-ptr: r9 holds a checked non-null catch-frame pointer from gs:[208];
#                     12=mv-marker-ok: gs:[224]==rsp proven; 13=r11-mv-cnt: r11==gs:[216] while bit 12 set;
#                     14=mv-regs-clean: rdx/rcx/r8 untouched since user call or catch-handler entry)
#   3: alloc-mask    (16-bit mask of GPRs holding fresh heap ptrs from r12/rt_alloc or r12+8k)
#   4: r12-bump      (16-bit mask of GPRs holding r12+8k / alloc+8k)
#   5: vk            (32-bit packed value-kind: 0=uninit, 1=tagged, 2=raw, 3=any)
#   6: raw-slots     (packed rbp-off -> t|'alloc|'nfx|'nfx-nil|'fx|'uninit|'clob|'adr slot tags, xav-rs-get / xav-rs-put)
#   7: saved-offs    (nil when empty, or 5-element i64 vec [o3 o12 o13 o14 o15], 0 = absent)
#   8: aux           (60-bit packed provenance masks: bits 0..15 = hdr-mask, bits 16..31 = fx-mask, bits 32..47 = untag-mask,
#                     bits 48..59 = dec-mask of rax..r11, xav-amir-dec-has-p)
#   9: nfx           (60-bit packed word: bits 0..15 MAY non-fixnum GPR mask [fxor], bits 16..31 MUST constant-7 GPR
#                     mask `nilm` [fxand], bits 32..59 MUST constant-7 frame-slot mask `nilsm` [-16..-232] [fxand])
#  10: fp-map        (HAMT map of GPR -> entry_rsp-relative i64 offset or 'raw for rbp/rsp-derived pointer copies;
#                     keys 16..31 hold the catch-record provenance of GPR key-16, see xav-fpm-tc-kind; keys 32..34
#                     the catch-chain facts, xav-fpm-drop-catch-facts; key 35 the catch stack, xav-amir-cstack-step;
#                     keys 36 and 37 the local-code-label and exact-label-address GPR masks, xav-amir-llbl-step;
#                     keys 38 and 39 no-heap-regs metadata/state, key 40 the function's allocated but unwritten stack
#                     bytes, xav-fpm-us; never holds ubnds or slot-13 `cd`/R2-03 fields)
#  11: ubnds         (HAMT map of GPR 0..15 -> exclusive unsigned upper bound u > 0)
#  12: um            (16-bit bitmask of GPRs present in ubnds)
#  13: cd            (57-bit packed call-clobber & R2-03 word, kept out of fp-map so P3's empty-fpm fast paths survive:
#                     bits 0..15 call-clobbered dead GPR mask, 16..19 multi-value publication word `count | 8*bad`,
#                     bit 20 sticky 'clob-spill marker, bits 21..36 R2-03 extra address-provenance GPR mask (`adr`),
#                     bits 37..52 known non-nil non-fixnum GPR mask (`ptr60`), bit 53 sticky XMM taint (`k57`),
#                     bit 54 sticky `xpc_*` counter taint (`k58`), bit 55 sticky writable-TC-word taint (`k59`),
#                     bit 56 function-constant `need-ptr60` gate enabling `ptr60` / `'nfx-nil` refinement)
#  14..17: cfa, cfb, cfm, cfe (closure CFI provenance, closure-environment identity and sandbox fuel facts, Section
#                     9d in xa_irv_mir_policy.aln): built fail-closed here (every GPR forged and static-derived, no guard,
#                     code-word, entry, environment or fuel proof, every frame and TC word forged) and set exactly by
#                     xav-amir-mk-stf after each instruction.
def xav_amir_mk_st(rsp: int, nslots: int, flags: int, amask: int, r12b: int, vk: int, rslots: XaiRslotsMap, soffs, aux: int, nfx: int, fpm: XaiFpMap, ubnds: XaiIntIntMap, um: int, cd: int) -> XaiAmirSt:
    return [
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

# Call-clobbered dead GPR mask (bits 0..15) of a packed state slot-13 word (xav-amir-mk-st).
# macro
def xav_cd_dead(cd):
    return [sym("fxand"), cd, 65535]

# Multi-value publication word `count | 8*bad` (bits 16..19) of a packed state slot-13 word.
# macro
def xav_cd_mv(cd):
    return [sym("fxand"), [sym("fxshr"), cd, 16], 15]

# Pack a state slot-13 word from its dead GPR mask, multi-value publication word, sticky `'clob`-spill bit 20, R2-03 bits 21..56, and bt-rr CF-only bit 57.
def xav_cd_pack(dead: int, mv: int, hi: int) -> int:
    return (dead | (al_wrap((mv << 16)) | (hi & 288230376150663168)))

# Join two slot-13 words at a CFG merge: dead masks, spill bit, and R2-03 `adr`/`ptr60`/taint bits unite, while
# multi-value publication words keep the larger proven count (more registers checked at `ret`) and either bad flag.
def xav_cd_join(a: int, b: int) -> int:
    if al_num_eq(a, b):
        return a
    else:
        ma = xav_cd_mv(a)
        mb = xav_cd_mv(b)
        ka = (ma & 7)
        kb = (mb & 7)
        mv = ((ka if (ka > kb) else kb) | ((ma | mb) & 8))
        return xav_cd_pack((xav_cd_dead(a) | xav_cd_dead(b)), mv, (a | b))

# Test whether register `r` is marked as holding a loaded heap-object header word in packed provenance mask `aux`.
def xav_amir_hdr_has_p(aux: int, r: int) -> bool:
    return al_bool((not al_num_eq((aux & xav_bit(r)), 0)))

# Test whether register `r` is proven to hold a fixnum (low 3 bits zero) in packed provenance mask `aux`.
def xav_amir_fx_has_p(aux: int, r: int) -> bool:
    return al_bool((not al_num_eq(((aux >> 16) & xav_bit(r)), 0)))

# Test whether register `r` holds a proven untagged heap-object header pointer (`obj - 5|-2|-1`) in packed provenance mask `aux`.
def xav_amir_untag_has_p(aux: int, r: int) -> bool:
    return al_bool((not al_num_eq(((aux >> 32) & xav_bit(r)), 0)))

# Test whether register `r` (rax..r11 only) holds a decoded fixnum in packed provenance mask `aux` (bits 48..59): the
# `sar r, 3` of a fixnum candidate (xav-amir-fx-cand-p), or a `mov` copy of one, not rewritten since.
def xav_amir_dec_has_p(aux: int, r: int) -> bool:
    return (al_bool((r < 12)) and al_bool((not al_num_eq(((aux >> 48) & xav_bit(r)), 0))))

# True when GPR `r` holds a tagged or any (1/3) word not known to be a non-fixnum (nfx): the operand the legacy
# `sar d, 3; imul d, s` fixnum-product idiom (xav-update-vkind) trusts to be a fixnum.
def xav_amir_fx_cand_p(vk: int, nfx: int, r: int) -> bool:
    k = xav_vk_get(vk, r)
    return (
        (al_bool(al_num_eq(k, 1)) or al_bool(al_num_eq(k, 3))) and
        al_bool((not al_truthy(xav_nfx_p(nfx, r))))
    )

# True when `imul d, s` multiplies a decoded fixnum (xav-amir-dec-has-p) by a fixnum candidate: the product of the
# legacy idiom, now also when the decoded operand was copied or other instructions ran between the `sar` and `imul`.
def xav_amir_dec_prod_p(aux: int, vk: int, nfx: int, d: int, s: int) -> bool:
    return al_or(
        (xav_amir_fx_cand_p(vk, nfx, s) if al_truthy(xav_amir_dec_has_p(aux, d)) else None),
        lambda: (xav_amir_fx_cand_p(vk, nfx, d) if al_truthy(xav_amir_dec_has_p(aux, s)) else None)
    )

# Decoded-fixnum mask (rax..r11 as bits 0..11) after `ins`: every register it writes loses its bit, then a
# `sar r, 3` of a fixnum candidate sets r and a `mov d, s` copies s's bit to d (`notw`: the unwritten GPRs).
def xav_amir_step_dec(ins: list[Any], aux: int, vk: int, nfx: int, notw: int) -> int:
    op = head(ins)
    d0 = ((aux >> 48) & (notw & 4095))
    r = (xav_i1(ins) if (al_num_eq(op, 36) or al_num_eq(op, 1)) else -1)
    if ((not al_truthy(fixnump(r))) or (r < 0) or (r >= 12)):
        return d0
    elif al_num_eq(op, 36):
        if (al_equal(xav_i2(ins), 3) and al_truthy(xav_amir_fx_cand_p(vk, nfx, r))):
            return (d0 | xav_bit(r))
        else:
            return d0
    elif (al_truthy(fixnump(xav_i2(ins))) and al_truthy(xav_amir_dec_has_p(aux, xav_i2(ins)))):
        return (d0 | xav_bit(r))
    else:
        return d0

# Pack 16-bit header-word (`hdr`), proven-fixnum (`fx`), and untagged header-pointer (`untag`) masks into one 48-bit `aux` word.
def xav_amir_pack_aux(hdr: int, fx: int, untag: int) -> int:
    return ((hdr & 65535) | (al_wrap(((fx & 65535) << 16)) | al_wrap(((untag & 65535) << 32))))

# Check whether register `r` is a valid tagged heap-object pointer base for header untagging: tagged (1) or any (3)
# kind (raw-classified non-heap words, see xav-amir-raw-load-p, never qualify) and not a stack, nursery or limit
# register, a fresh allocation, a proven fixnum, a proven constant 7 (`nilm`), a loaded header word or an already-untagged header pointer (R2-03).
def xav_amir_tag_ptr_base_p(r: int, vk: int, amask: int, aux: int, nfx: int) -> bool:
    k = xav_vk_get(vk, r)
    return (
        al_bool((not al_num_eq(r, 4))) and
        (
            al_bool((not al_num_eq(r, 5))) and
            (
                al_bool((not al_num_eq(r, 12))) and
                (
                    al_bool((not al_num_eq(r, 13))) and
                    (
                        al_bool(al_num_eq((amask & xav_bit(r)), 0)) and
                        (
                            (al_bool(al_num_eq(k, 1)) or al_bool(al_num_eq(k, 3))) and
                            (
                                al_bool((not al_truthy(xav_amir_hdr_has_p(aux, r)))) and
                                (
                                    al_bool((not al_truthy(xav_amir_untag_has_p(aux, r)))) and
                                    (
                                        al_bool((not al_truthy(xav_amir_fx_has_p(aux, r)))) and
                                        al_bool((not al_truthy(xav_nilm_p(nfx, r))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Update packed header-word (`hdr`), proven-fixnum (`fx`), untagged header-pointer (`untag`), and decoded-fixnum (`dec`,
# xav-amir-step-dec) register provenance masks across one MIR instruction to soundly allow fixnum math while blocking tag laundering.
def xav_amir_step_aux(ins: list[Any], prev_ins, prev_aux: int, st: XaiAmirSt, wmask: int) -> int:
    op = head(ins)
    amask = al_at(st, 3)
    vk = al_at(st, 5)
    aux = al_at(st, 8)
    nfx = al_at(st, 9)
    fpm = al_at(st, 10)
    cd = al_at(st, 13)
    notw = ((wmask ^ 65535) & 65535)
    h0 = (aux & notw)
    fx0 = ((aux >> 16) & notw)
    u0 = ((aux >> 32) & notw)
    h1 = ((h0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 2) and
        (al_num_eq(xav_i3(ins), -5) or al_num_eq(xav_i3(ins), -2) or al_num_eq(xav_i3(ins), -1)) and
        al_truthy(xav_amir_tag_ptr_base_p(xav_i2(ins), vk, amask, aux, nfx))) else ((h0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 2) and
        al_num_eq(xav_i3(ins), 0) and
        al_truthy(xav_amir_untag_has_p(aux, xav_i2(ins)))) else ((h0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 1) and al_truthy(xav_amir_hdr_has_p(aux, xav_i2(ins)))) else h0)))
    u1 = ((u0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 11) and
        (al_num_eq(xav_i2(ins), -5) or al_num_eq(xav_i2(ins), -2) or al_num_eq(xav_i2(ins), -1)) and
        al_truthy(xav_amir_tag_ptr_base_p(xav_i1(ins), vk, amask, aux, nfx))) else ((u0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 12) and
        (al_num_eq(xav_i2(ins), 5) or al_num_eq(xav_i2(ins), 2) or al_num_eq(xav_i2(ins), 1)) and
        al_truthy(xav_amir_tag_ptr_base_p(xav_i1(ins), vk, amask, aux, nfx))) else ((u0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 14) and
        (al_num_eq(xav_i3(ins), -5) or al_num_eq(xav_i3(ins), -2) or al_num_eq(xav_i3(ins), -1)) and
        al_truthy(xav_amir_tag_ptr_base_p(xav_i2(ins), vk, amask, aux, nfx))) else ((u0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 1) and al_truthy(xav_amir_untag_has_p(aux, xav_i2(ins)))) else u0))))
    fx1 = ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 34) and
        (((xav_i2(ins) & 63) >= 3) or al_truthy(xav_amir_fx_has_p(aux, xav_i1(ins)))) and
        (not al_truthy(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd)))) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 4) and al_equal((xav_i2(ins) % 8), 0)) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 31) and
        al_num_eq((xav_i2(ins) & 7), 0) and
        (al_equal(xav_i2(ins), 0) or
            ((not al_truthy(xav_amir_nfx_ptr_p(nfx, cd, xav_i1(ins)))) and
                (not al_truthy(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd)))))) else ((fx0 | xav_bitm(xav_i1(ins))) if ((al_num_eq(op, 24) or al_num_eq(op, 27) or al_num_eq(op, 163)) and
        al_num_eq(xav_i1(ins), xav_i2(ins))) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 77) and
        (al_equal((xav_i3(ins) % 8), 0) or al_truthy(xav_amir_fx_has_p(aux, xav_i2(ins)))) and
        (not al_truthy(xav_amir_adr_reg_p(xav_i2(ins), amask, aux, fpm, cd)))) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 1) and al_truthy(xav_amir_fx_has_p(aux, xav_i2(ins)))) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 37) and
        (not al_truthy(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd))) and
        (not al_truthy(xav_amir_adr_reg_p(xav_i2(ins), amask, aux, fpm, cd))) and
        (al_truthy(xav_amir_fx_has_p(aux, xav_i1(ins))) or
            al_truthy(xav_amir_fx_has_p(aux, xav_i2(ins))))) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 26) and
        (not al_truthy(xav_amir_nfx_ptr_p(nfx, cd, xav_i1(ins)))) and
        (not al_truthy(xav_amir_nfx_ptr_p(nfx, cd, xav_i2(ins)))) and
        (not al_truthy(xav_amir_adr_reg_p(xav_i1(ins), amask, aux, fpm, cd))) and
        (not al_truthy(xav_amir_adr_reg_p(xav_i2(ins), amask, aux, fpm, cd))) and
        (al_truthy(xav_amir_fx_has_p(aux, xav_i1(ins))) or
            al_truthy(xav_amir_fx_has_p(aux, xav_i2(ins))))) else ((fx0 | xav_bitm(xav_i1(ins))) if ((al_num_eq(op, 23) or al_num_eq(op, 24) or al_num_eq(op, 25) or al_num_eq(op, 27)) and
        al_truthy(xav_amir_fx_has_p(aux, xav_i1(ins))) and
        al_truthy(xav_amir_fx_has_p(aux, xav_i2(ins)))) else ((fx0 | xav_bitm(xav_i1(ins))) if ((al_num_eq(op, 11) or al_num_eq(op, 12)) and
        al_num_eq((xav_i2(ins) & 7), 0) and
        al_truthy(xav_amir_fx_has_p(aux, xav_i1(ins)))) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 14) and
        al_num_eq((xav_i3(ins) & 7), 0) and
        al_truthy(xav_amir_fx_has_p(aux, xav_i2(ins)))) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 148) and
        al_num_eq((xav_i5(ins) & 7), 0) and
        al_truthy(xav_amir_fx_has_p(aux, xav_i2(ins))) and
        ((al_num_eq(xav_i4(ins), 3) and
                (not al_truthy(xav_amir_adr_reg_p(xav_i3(ins), amask, aux, fpm, cd)))) or
            al_truthy(xav_amir_fx_has_p(aux, xav_i3(ins))))) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 12) and
        al_num_eq(xav_i2(ins), 8) and
        (not (prev_ins is None)) and
        al_num_eq(head(prev_ins), 35) and
        al_num_eq(xav_i1(prev_ins), xav_i1(ins)) and
        al_num_eq(xav_i2(prev_ins), 8) and
        al_truthy(xav_amir_hdr_has_p(prev_aux, xav_i1(ins)))) else ((fx0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 14) and
        al_num_eq(xav_i3(ins), -8) and
        (not (prev_ins is None)) and
        al_num_eq(head(prev_ins), 35) and
        al_num_eq(xav_i1(prev_ins), xav_i2(ins)) and
        al_num_eq(xav_i2(prev_ins), 8) and
        al_truthy(xav_amir_hdr_has_p(prev_aux, xav_i2(ins)))) else fx0))))))))))))))
    return (xav_amir_pack_aux(h1, fx1, u1) | al_wrap((xav_amir_step_dec(ins, aux, vk, nfx, notw) << 48)))

# Proven-fixnum provenance through the frame: an 8-byte `mov-rm` reload of an aligned slot tagged 'fx (last written
# with a proven fixnum, see the AIR mov-mr rule) sets the destination's `fx` bit in packed provenance mask `aux`.
def xav_amir_fx_slot_load(aux: int, ins: list[Any], rsp: int, framed: bool, rslots: XaiRslotsMap, fpm: XaiFpMap) -> int:
    if ((not al_truthy(framed)) or (not al_num_eq(head(ins), 2)) or al_eq(rslots, 0)):
        return aux
    else:
        be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm)
        if (not numberp(be)):
            return aux
        else:
            roff = al_wrap((al_wrap((be + xav_i3(ins))) + 8))
            if (al_num_eq((roff & 7), 0) and al_eq(xav_rs_get(rslots, roff), sym("fx"))):
                return (aux | al_wrap((xav_bitm(xav_i1(ins)) << 16)))
            else:
                return aux

# Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its saved-status bit in the MIR abstract state flags.
def xav_amir_cs_saved_bit(r: int) -> int:
    __xar_case_k = r
    if al_equal(__xar_case_k, 3):
        return 8
    elif al_equal(__xar_case_k, 14):
        return 16
    elif al_equal(__xar_case_k, 15):
        return 32
    else:
        return 0

# Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its dirty-status bit in the MIR abstract state flags.
def xav_amir_cs_dirty_bit(r: int) -> int:
    __xar_case_k = r
    if al_equal(__xar_case_k, 3):
        return 64
    elif al_equal(__xar_case_k, 14):
        return 128
    elif al_equal(__xar_case_k, 15):
        return 256
    else:
        return 0

# Expected negative rbp save offset for `r12` or `r13` declared by `fpm` key 38 (`nhr-meta`), or `0` when undeclared.
def xav_amir_nhr_exp_off(fpm: XaiFpMap, r: int) -> int:
    if al_num_eq(al_len(fpm), 0):
        return 0
    else:
        meta = al_map_get_or(fpm, 38, 0)
        q = (((meta >> 4) & 15) if al_num_eq(r, 12) else ((meta & 15) if al_num_eq(r, 13) else 0))
        if al_num_eq(q, 0):
            return 0
        else:
            return al_wrap((0 - al_wrap((q << 3))))

# True when `r12` (`r=12`) or `r13` (`r=13`) has been saved into its declared no-heap-regs frame slot.
def xav_amir_nhr_saved_p(fpm: XaiFpMap, r: int) -> bool:
    return (
        al_bool((al_len(fpm) > 0)) and
        al_bool((not al_num_eq((al_map_get_or(fpm, 39, 0) & (1 if al_num_eq(r, 12) else 2)), 0)))
    )

# True when either `r12` or `r13` is currently dirty (written since save and not yet restored).
def xav_amir_nhr_dirty_p(fpm: XaiFpMap) -> bool:
    return (al_bool((al_len(fpm) > 0)) and al_bool((not al_num_eq((al_map_get_or(fpm, 39, 0) & 12), 0))))

# True when `r` (`12` or `13`) is currently dirty in `fpm` key 39.
def xav_amir_nhr_reg_dirty_p(fpm: XaiFpMap, r: int) -> bool:
    return (
        al_bool((al_len(fpm) > 0)) and
        al_bool((not al_num_eq((al_map_get_or(fpm, 39, 0) & (4 if al_num_eq(r, 12) else 8)), 0)))
    )

# True when `r` (`12` or `13`) may still hold bits of the caller's heap register on some path: set by its save and by
# a reload from its save slot, kept by a partial 8-bit `setcc` write (bits 8..63 stay the caller's), cleared by a full
# 64-bit write (`(141 r)` zext included) and unioned at joins (xav-fpm-merge ORs key 39), so a branch that skips the
# write still blocks the read after the join.
def xav_amir_nhr_reg_partial_p(fpm: XaiFpMap, r: int) -> bool:
    return (
        al_bool((al_len(fpm) > 0)) and
        al_bool((not al_num_eq((al_map_get_or(fpm, 39, 0) & (16 if al_num_eq(r, 12) else 32)), 0)))
    )

# True when `fpm` declares an `r12` or `r13` no-heap-regs save slot (`fpm` key 38) that has not yet been saved.
def xav_amir_nhr_unsaved_decl_p(fpm: XaiFpMap) -> bool:
    return (
        al_bool((al_len(fpm) > 0)) and
        (
            al_bool((38 in fpm)) and
            (
                (
                    al_bool((not al_num_eq(xav_amir_nhr_exp_off(fpm, 12), 0))) and
                    al_bool((not al_truthy(xav_amir_nhr_saved_p(fpm, 12))))
                ) or
                (
                    al_bool((not al_num_eq(xav_amir_nhr_exp_off(fpm, 13), 0))) and
                    al_bool((not al_truthy(xav_amir_nhr_saved_p(fpm, 13))))
                )
            )
        )
    )

# True when runtime symbol `tgt` is proven non-allocating and free of `r12`/`r13` reads/writes.
def xav_amir_rt_nhr_safe_p(tgt: str, strict_noalloc: XaiStrSet) -> bool:
    return (
        (
            (
                al_bool((tgt in strict_noalloc)) and
                (
                    al_bool((not al_equal(tgt, "rt_rem_slot"))) and
                    (
                        al_bool((not al_equal(tgt, "rt_w1d_in_nursery"))) and
                        (
                            al_bool((not al_equal(tgt, "rt_w1d_vec_writable"))) and
                            (
                                al_bool((not al_equal(tgt, "rt_x64_wr_slow"))) and
                                (
                                    al_bool((not al_equal(tgt, "rt_w1d_hash_seed"))) and
                                    al_bool((not al_truthy(string_eq_at(tgt, 0, "rt_arena_"))))
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(string_eq_at(tgt, 0, "rt_"))
            else None
        )
        if (al_len(tgt) >= 3)
        else None
    )

# Collect local label definitions `(0 lbl)` of one MIR function into a lookup map.
# local
def xav_amir_nhr_local_lbls(insts: list[Any], m: XaiStrSet) -> XaiStrSet:
    if (insts is None):
        return m
    else:
        ins = head(insts)
        return xav_amir_nhr_local_lbls(tail(insts), (map_put(m, xav_lbl_key(nth(1, ins)), True) if (pairp(ins) and al_num_eq(head(ins), 0)) else m))

# Explicit audited allow-list of strictly non-returning pure hardware/bounds fatal traps: every routine in this list
# tailcalls `rt_fatal_str` (`src/xa_air_rt_core.aln` / `src/xa_air_rt_w2_sb_iso.aln`), which unconditionally calls
# `exit_group(1)` (uncatchable) when `tc.sandbox == 0` and `act_catch == 0` (guaranteed in closed-world `--strict-unpriv`
# no-TC dumps where `xav-amir-dump-no-tc-p` holds) and never resumes any caller on Tier-A unwinds either. Compact
# unframed `push r12/r13` callers are gated strictly to closed-world no-TC dumps (`closed-fatal-ok`).
def xav_amir_ipra_noreturn_p(tgt: str) -> bool:
    return (
        al_equal(tgt, "rt_prim_oob") or
        (
            al_equal(tgt, "rt_prim_oob_val") or
            (
                al_equal(tgt, "rt_div_zero") or
                (
                    al_equal(tgt, "rt_gc_oom") or
                    (
                        al_equal(tgt, "rt_fatal") or
                        (
                            al_equal(tgt, "rt_fatal_str") or
                            (
                                al_equal(tgt, "rt_err_pair") or
                                (
                                    al_equal(tgt, "rt_err_pair_val") or
                                    (
                                        al_equal(tgt, "rt_err_not_num") or
                                        (
                                            al_equal(tgt, "rt_err_not_num_val") or
                                            (
                                                al_equal(tgt, "rt_err_not_str") or
                                                (
                                                    al_equal(tgt, "rt_err_not_str_val") or
                                                    (
                                                        al_equal(tgt, "rt_err_not_vec") or
                                                        (
                                                            al_equal(tgt, "rt_err_arity") or
                                                            (
                                                                al_equal(tgt, "rt_err_notfn") or
                                                                (
                                                                    al_equal(tgt, "rt_err_type") or
                                                                    (
                                                                        al_equal(tgt, "rt_err_type_val") or
                                                                        (
                                                                            al_equal(tgt, "rt_err_i64raw_ovf") or
                                                                            (
                                                                                al_equal(tgt, "rt_err_not_map") or
                                                                                (
                                                                                    al_equal(tgt, "rt_err_not_slice") or
                                                                                    (
                                                                                        al_equal(tgt, "rt_err_i32_rng") or
                                                                                        (al_equal(tgt, "rt_err_u8_rng") or al_equal(tgt, "rt_err_depth"))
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

# Explicit audited allow-list of strictly non-returning `rt_fatal_str`-backed traps (which always call
# `rt_restore_heap_regs` before any unwind or exit; excludes `rt_unwind_return`, `rt_b_error*`, `rt_sb_do_longjmp`,
# `rt_sb_unwind*`, `rt_err_user`, and returning helpers like `rt_err_i64_msg`).
def xav_amir_nhr_fatal_trap_p(tgt: str) -> bool:
    return al_or(
        xav_amir_ipra_noreturn_p(tgt),
        lambda: (
            al_equal(tgt, "rt_sb_stack_err") or
            (
                al_equal(tgt, "rt_sandbox_fuel_err") or
                (
                    al_equal(tgt, "rt_sandbox_stack_err") or
                    (
                        al_equal(tgt, "rt_sandbox_mem_err") or
                        (
                            al_equal(tgt, "rt_sb_cap_err") or
                            (
                                al_equal(tgt, "rt_err_str_big") or
                                (
                                    al_equal(tgt, "rt_err_str_big_val") or
                                    (
                                        al_equal(tgt, "rt_err_i64_val") or
                                        (
                                            al_equal(tgt, "rt_err_expects") or
                                            (
                                                al_equal(tgt, "rt_err_arity_clo") or
                                                (
                                                    al_equal(tgt, "rt_err_len_type") or
                                                    (
                                                        al_equal(tgt, "rt_err_vsz") or
                                                        (
                                                            al_equal(tgt, "rt_err_not_f64") or
                                                            (
                                                                al_equal(tgt, "rt_err_not_i64v") or
                                                                (
                                                                    al_equal(tgt, "rt_err_not_f64v") or
                                                                    (
                                                                        al_equal(tgt, "rt_err_not_f32v") or
                                                                        (
                                                                            al_equal(tgt, "rt_err_not_i32v") or
                                                                            (
                                                                                al_equal(tgt, "rt_err_not_u8v") or
                                                                                (
                                                                                    al_equal(tgt, "rt_err_f32add_len") or
                                                                                    (
                                                                                        al_equal(tgt, "rt_err_i32add_len") or
                                                                                        (
                                                                                            al_equal(tgt, "rt_err_nul") or
                                                                                            (
                                                                                                al_equal(tgt, "rt_err_io") or
                                                                                                (
                                                                                                    al_equal(tgt, "rt_err_f64_int") or
                                                                                                    (
                                                                                                        al_equal(tgt, "rt_err_arena_depth") or
                                                                                                        (
                                                                                                            al_equal(tgt, "rt_err_catch_depth") or
                                                                                                            (
                                                                                                                al_equal(tgt, "rt_bad_ret") or
                                                                                                                (
                                                                                                                    al_equal(tgt, "rt_type_err") or
                                                                                                                    (
                                                                                                                        al_equal(tgt, "rt_fx_ovf") or
                                                                                                                        (
                                                                                                                            al_equal(tgt, "rt_oob_err") or
                                                                                                                            (
                                                                                                                                al_equal(tgt, "rt_cap_err") or
                                                                                                                                (
                                                                                                                                    al_equal(tgt, "rt_contract_err") or
                                                                                                                                    (al_equal(tgt, "rt_io_err") or (al_equal(tgt, "rt_oom") or al_equal(tgt, "rt_bytes_notstr")))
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

# True when every target label string in `tgts` is a defined local label in `l2b`.
# local
def xav_amir_jtbl_tgts_local_p(tgts, l2b) -> bool:
    if (tgts is None):
        return True
    elif ((not pairp(tgts)) or (not stringp(head(tgts))) or (not (xav_lbl_key(head(tgts)) in l2b))):
        return None
    else:
        return xav_amir_jtbl_tgts_local_p(tail(tgts), l2b)

# True when jump-table `tlbl` (in this unit's `xjtbl_` namespace) appears in function metadata `jtbls` and every
# target label in that table is a local label in `l2b`.
def xav_amir_jtbl_meta_local_p(jtbls, tlbl, l2b) -> bool:
    if ((not stringp(tlbl)) or (not al_truthy(string_eq_at(tlbl, 0, "xjtbl_"))) or (not pairp(jtbls))):
        return None
    elif (pairp(head(jtbls)) and al_equal(head(head(jtbls)), tlbl)):
        return (xav_amir_jtbl_tgts_local_p(tail(head(jtbls)), l2b) if pairp(tail(head(jtbls))) else None)
    else:
        return xav_amir_jtbl_meta_local_p(tail(jtbls), tlbl, l2b)

# Exact 2-element instruction predicate `(op a1)` for frame prologue matching.
# local
def xav_amir_ins2_p(ins, op: int, a1) -> bool:
    return (
        pairp(ins) and
        (
            al_bool(al_num_eq(head(ins), op)) and
            (pairp(tail(ins)) and (al_equal(nth(1, ins), a1) and al_bool((tail(tail(ins)) is None))))
        )
    )

# Exact 3-element instruction predicate `(op a1 a2)` for frame prologue matching.
# local
def xav_amir_ins3_p(ins, op: int, a1, a2) -> bool:
    return (
        pairp(ins) and
        (
            al_bool(al_num_eq(head(ins), op)) and
            (
                pairp(tail(ins)) and
                (
                    pairp(tail(tail(ins))) and
                    (
                        al_equal(nth(1, ins), a1) and
                        (al_equal(nth(2, ins), a2) and al_bool((tail(tail(tail(ins))) is None)))
                    )
                )
            )
        )
    )

# Payload bits (OR of every `(q12<<4)|q13`) of the valid framed `0x5A5A5A__` NHR headers that the frame prologues
# `push rbp; mov rbp, rsp; push-i imm` of `insts` push, wherever they sit: at entry, behind the entry stack and fuel
# guards, after a shrink-wrapped prefix of argument checks and early exits (xa-be-x64-shrink-wrap-ex) or on a cold-call
# bridge (xa-be-x64-cold-call-wrap); 0 when there is none. Each header still binds only its own frame on its own paths:
# fpm key 38 is set only by a header pushed in prologue position (xav-amir-step-pushi-pro), and the path-sensitive
# step checks refuse every heap-register use outside such a frame.
# local
def xav_amir_nhr_pro_hdr(insts: list[Any]) -> int:
    return xav_amir_nhr_pro_hdr_loop(insts, 0)

# Loop of xav-amir-nhr-pro-hdr over every 3-instruction window of `insts`, OR-ing header payloads into `acc`.
# local
def xav_amir_nhr_pro_hdr_loop(insts: list[Any], acc: int) -> int:
    if (not (pairp(insts) and pairp(tail(insts)) and pairp(tail(tail(insts))))):
        return acc
    else:
        i2 = head(tail(tail(insts)))
        return xav_amir_nhr_pro_hdr_loop(tail(insts), (
            (acc | xav_amir_nhr_hdr_meta(nth(1, i2)))
            if (al_truthy(xav_amir_ins2_p(head(insts), 18, 5)) and
                al_truthy(xav_amir_ins3_p(head(tail(insts)), 1, 5, 4)) and
                pairp(i2) and
                al_num_eq(head(i2), 20) and
                pairp(tail(i2)) and
                al_truthy(fixnump(nth(1, i2))) and
                (tail(tail(i2)) is None))
            else acc
        ))

# Scan unframed `insts` for ordered compact `push -> pop` pairs of `r12`/`r13` (rejecting any function containing
# `push rbp`). Exact path-sensitive save-before-read/write and restore-before-exit enforcement runs unconditionally
# in `xav-amir-verify-fn` (`xav-amir-step-regs` / `soffs` / `xav-amir-st-merge`).
# local
def xav_amir_nhr_compact_mask(insts: list[Any], p12: int, p13: int) -> int:
    if (not pairp(insts)):
        return ((4096 if al_num_eq(p12, 3) else 0) | (8192 if al_num_eq(p13, 3) else 0))
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else -1)
        a1 = (nth(1, ins) if (pairp(ins) and pairp(tail(ins))) else None)
        if (al_num_eq(op, 18) and al_equal(a1, 5)):
            return 0
        else:
            return xav_amir_nhr_compact_mask(tail(insts), ((p12 | 1) if (al_num_eq(op, 18) and al_equal(a1, 12)) else ((p12 | 2) if (al_num_eq(op, 19) and al_equal(a1, 12) and (not al_num_eq((p12 & 1), 0))) else p12)), ((p13 | 1) if (al_num_eq(op, 18) and al_equal(a1, 13)) else ((p13 | 2) if (al_num_eq(op, 19) and al_equal(a1, 13) and (not al_num_eq((p13 & 1), 0))) else p13)))

# Determine which heap registers (`r12`=4096, `r13`=8192) a function is eligible to borrow for `mir-nhr`: the
# framed `0x5A5A5A__` header bits `q12`/`q13` (xav-amir-nhr-pro-hdr), or ordered unframed compact `push`/`pop` pairs.
# local
def xav_amir_nhr_allowed_mask(insts: list[Any]) -> int:
    hm = xav_amir_nhr_pro_hdr(insts)
    if (hm > 0):
        return ((0 if al_num_eq(((hm >> 4) & 15), 0) else 4096) | (0 if al_num_eq((hm & 15), 0) else 8192))
    else:
        return xav_amir_nhr_compact_mask(insts, 0, 0)

# True when `insts` opens with the canonical pre-prologue entry stack guard
# `@0: (0 nm) @1: (70 11 504) @2: (22 4 11) @3: (5 "be" "rt_sb_stack_err")` before any `r12`/`r13` save or write.
# local
def xav_amir_nhr_entry_sguard_p(insts: list[Any], nm: str) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                xav_amir_ins3_p(nth(3, insts), 5, "be", "rt_sb_stack_err")
                                if al_truthy(xav_amir_ins3_p(nth(2, insts), 22, 4, 11))
                                else None
                            )
                            if al_truthy(xav_amir_ins3_p(nth(1, insts), 70, 11, 504))
                            else None
                        )
                        if al_truthy(xav_amir_ins2_p(nth(0, insts), 0, nm))
                        else None
                    )
                    if pairp(tail(tail(tail(insts))))
                    else None
                )
                if pairp(tail(tail(insts)))
                else None
            )
            if pairp(tail(insts))
            else None
        )
        if pairp(insts)
        else None
    )

# Scan one MIR function's instruction stream for independent MIR-level no-heap-regs eligibility; returns
# `(values deps trap-kind)` where `deps` is `t` (no user-call deps), a callee-label list, or `nil` if disqualified,
# and `trap-kind` is `0` (trap-free), `1` (pure IPRA-noreturn fatal traps only), or `2` (framed-NHR fatal traps).
# Rejects out-of-range/reserved opcodes, syscall/`rep`/indirect-call/FSGSBASE ops, cross-block `op 60` jump tables
# (`icache` `imap` uses 0-based `insts` indexing and `xav-amir-jtbl-find-mov` aborts on `op 9` or any dst write),
# and `tk=2` header-dependent traps in functions lacking a framed `0x5A5A5A__` header (`has-framed-hdr`), except
# the canonical pre-prologue entry stack guard at `@3` (`has-entry-sg`, whose caller-visible `tk=2` is still
# enforced via `entry-sg-set` and whose post-push reachability is still rejected path-sensitively by `nhr-call-err`).
# local
def xav_amir_nhr_scan_insts(insts: list[Any], idx: int, blk_start: int, imap, l2b: XaiStrSet, strict_noalloc: XaiStrSet, allow_r1213: int, has_framed_hdr: bool, has_entry_sg: bool, jtbls, deps, tk: int):
    if ((deps is None) or (insts is None)):
        return (deps, tk)
    elif (not pairp(head(insts))):
        return (None, 0)
    else:
        ins = head(insts)
        op = head(ins)
        next_bs = (
            al_wrap((idx + 1))
            if (numberp(op) and
                (al_num_eq(op, 0) or
                    al_num_eq(op, 5) or
                    al_num_eq(op, 6) or
                    al_num_eq(op, 7) or
                    al_num_eq(op, 8) or
                    al_num_eq(op, 21) or
                    al_num_eq(op, 60)))
            else blk_start
        )
        if ((not numberp(op)) or
            (op < 0) or
            (op > 272) or
            al_num_eq(op, 146) or
            al_num_eq(op, 147) or
            al_num_eq(op, 149) or
            al_num_eq(op, 182)):
            return (None, 0)
        else:
            rmask, wmask, _xrm, _xwm = xav_amir_rw_masks(ins)
            d1, tk1 = ((None, 0) if (al_num_eq(op, 53) or
    al_num_eq(op, 54) or
    al_num_eq(op, 55) or
    al_num_eq(op, 243) or
    al_num_eq(op, 244) or
    al_num_eq(op, 59) or
    al_num_eq(op, 177) or
    al_num_eq(op, 178)) else ((
    lambda tlbl:
        (
            (deps, tk)
            if ((not (tlbl is None)) and al_truthy(xav_amir_jtbl_meta_local_p(jtbls, tlbl, l2b)))
            else (None, 0)
        )
)((
        xav_amir_jtbl_find_mov(imap, blk_start, al_wrap((idx - 1)), xav_i1(ins), 3)
        if (pairp(jtbls) and (not (imap is None)))
        else None
    )) if al_num_eq(op, 60) else ((None, 0) if (al_num_eq(op, 20) and numberp(nth(1, ins)) and (nth(1, ins) > 0) and (nth(1, ins) < 65536)) else ((None, 0) if (not al_num_eq((((rmask | wmask) & 12288) & (allow_r1213 ^ 65535)), 0)) else ((None, 0) if ((al_num_eq(op, 71) or al_num_eq(op, 150)) and
    numberp(nth(1, ins)) and
    (al_num_eq(nth(1, ins), 208) or al_num_eq(nth(1, ins), 70016) or al_num_eq(nth(1, ins), 70024))) else ((
    lambda tgt:
        ((deps, tk) if ((not al_num_eq(op, 9)) and (xav_lbl_key(tgt) in l2b)) else ((None, 0) if (not stringp(tgt)) else ((deps, (tk if (tk > 1) else 1)) if al_truthy(xav_amir_ipra_noreturn_p(tgt)) else (((deps, 2) if (al_truthy(has_framed_hdr) or al_num_eq(allow_r1213, 0)) else ((deps, tk) if (al_truthy(has_entry_sg) and al_num_eq(idx, 3) and al_equal(tgt, "rt_sb_stack_err")) else (None, 0))) if al_truthy(xav_amir_nhr_fatal_trap_p(tgt)) else ((
            (deps, 2)
            if ((al_truthy(has_framed_hdr) or al_num_eq(allow_r1213, 0)) and
                al_truthy(xav_amir_rt_nhr_safe_p(tgt, strict_noalloc)))
            else (None, 0)
        ) if ((al_len(tgt) >= 3) and al_truthy(string_eq_at(tgt, 0, "rt_"))) else (cons(tgt, (None if al_eq(deps, True) else deps)), tk))))))
)((nth(2, ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else nth(1, ins))) if (al_num_eq(op, 9) or
    al_num_eq(op, 7) or
    al_num_eq(op, 8) or
    al_num_eq(op, 5) or
    al_num_eq(op, 6)) else (deps, tk)))))))
            return xav_amir_nhr_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, strict_noalloc, allow_r1213, has_framed_hdr, has_entry_sg, jtbls, d1, tk1)

# Collect optimistic MIR no-heap-regs candidates (`cands`: fn -> body trap-kind `0`/`1`/`2`), user-callee edges,
# `compact-set` (compact unframed candidates that borrow `r12`/`r13` without a framed `0x5A5A5A__` header), and
# `entry-sg-set` (compact candidates with a canonical pre-prologue `rt_sb_stack_err` guard, caller-visible `tk=2`).
# local
def xav_amir_nhr_init(fents: list[Any], strict_noalloc: XaiStrSet, icache: dict[Any, Any], cands: XaiStrIntMap, edges: list[Any], compact_set: XaiStrSet, entry_sg_set: XaiStrSet) -> tuple[XaiStrIntMap, list[Any], XaiStrSet, XaiStrSet]:
    if (fents is None):
        return (cands, edges, compact_set, entry_sg_set)
    else:
        fe = head(fents)
        flen = (xav_list_len(fe) if pairp(fe) else -1)
        nm = (str(nth(0, fe)) if (flen >= 5) else None)
        ngc = (nth(1, fe) if (flen >= 5) else 1)
        insts = (nth(4, fe) if (flen >= 5) else None)
        jtbls = (nth(5, fe) if al_num_eq(flen, 6) else None)
        imap = (
            nth(1, icache.get(nm))
            if ((not (nm is None)) and (not (icache is None)) and (nm in icache))
            else None
        )
        if ((nm is None) or (not al_num_eq(ngc, 0))):
            return xav_amir_nhr_init(tail(fents), strict_noalloc, icache, cands, edges, compact_set, entry_sg_set)
        else:
            has_framed_hdr = al_bool((xav_amir_nhr_pro_hdr(insts) > 0))
            allow_r1213 = xav_amir_nhr_allowed_mask(insts)
            is_compact = (al_bool((not al_truthy(has_framed_hdr))) and al_bool((not al_num_eq(allow_r1213, 0))))
            has_entry_sg = (xav_amir_nhr_entry_sguard_p(insts, nm) if al_truthy(is_compact) else None)
            deps, tk = xav_amir_nhr_scan_insts(insts, 0, 0, imap, xav_amir_nhr_local_lbls(insts, {}), strict_noalloc, allow_r1213, has_framed_hdr, has_entry_sg, jtbls, True, 0)
            return xav_amir_nhr_init(tail(fents), strict_noalloc, icache, (map_put(cands, nm, tk) if al_truthy(deps) else cands), (cons(cons(nm, deps), edges) if pairp(deps) else edges), (map_put(compact_set, nm, True) if (al_truthy(deps) and al_truthy(is_compact)) else compact_set), (
                map_put(entry_sg_set, nm, True)
                if (al_truthy(deps) and al_truthy(has_entry_sg))
                else entry_sg_set
            ))

# True when every callee label in `ds` remains in `cands`.
# local
def xav_amir_nhr_deps_ok_p(ds: list[Any], cands: XaiStrIntMap) -> bool:
    if (ds is None):
        return True
    elif (not (head(ds) in cands)):
        return None
    else:
        return xav_amir_nhr_deps_ok_p(tail(ds), cands)

# One GFP pruning sweep over MIR no-heap-regs call-graph edges.
# local
def xav_amir_nhr_prune_pass(edges: list[Any], cands: XaiStrIntMap, keep: list[Any], chg: bool):
    if (edges is None):
        return [cands, keep, chg]
    else:
        e = head(edges)
        nm = head(e)
        if (not (nm in cands)):
            return xav_amir_nhr_prune_pass(tail(edges), cands, keep, chg)
        elif al_truthy(xav_amir_nhr_deps_ok_p(tail(e), cands)):
            return xav_amir_nhr_prune_pass(tail(edges), cands, cons(e, keep), chg)
        else:
            return xav_amir_nhr_prune_pass(tail(edges), map_del(cands, nm), keep, True)

# Iterate MIR no-heap-regs GFP pruning to convergence, returning `(values surviving-cands surviving-edges)`.
# local
def xav_amir_nhr_fix(edges: list[Any], cands: XaiStrIntMap) -> tuple[XaiStrIntMap, list[Any]]:
    pr = xav_amir_nhr_prune_pass(edges, cands, None, None)
    if al_truthy(nth(2, pr)):
        return xav_amir_nhr_fix(nth(1, pr), nth(0, pr))
    else:
        return (nth(0, pr), nth(1, pr))

# Maximum caller-visible transitive trap kind (`0` < `1` < `2`) across callee labels `ds` in `cands`; callees
# carrying a pre-prologue entry stack guard (`entry-sg-set`) expose caller-visible `tk=2`.
# local
def xav_amir_nhr_max_tk(ds: list[Any], cands: XaiStrIntMap, entry_sg_set: XaiStrSet, acc: int) -> int:
    if (ds is None):
        return acc
    else:
        v = (2 if (head(ds) in entry_sg_set) else al_map_get_or(cands, head(ds), 2))
        return xav_amir_nhr_max_tk(tail(ds), cands, entry_sg_set, (v if (v > acc) else acc))

# One LFP pass propagating caller-visible transitive trap kinds (`0`=trap-free, `1`=IPRA-noreturn fatal, `2`=framed-NHR fatal).
# local
def xav_amir_nhr_tk_pass(edges: list[Any], cands: XaiStrIntMap, entry_sg_set: XaiStrSet, chg: bool) -> tuple[XaiStrIntMap, bool]:
    if (edges is None):
        return (cands, chg)
    else:
        e = head(edges)
        nm = head(e)
        ov = al_map_get_or(cands, nm, 2)
        nv = xav_amir_nhr_max_tk(tail(e), cands, entry_sg_set, ov)
        if al_num_eq(nv, ov):
            return xav_amir_nhr_tk_pass(tail(edges), cands, entry_sg_set, chg)
        else:
            return xav_amir_nhr_tk_pass(tail(edges), map_put(cands, nm, nv), entry_sg_set, True)

# Iterate NHR trap-kind LFP to convergence, failing closed to empty map if step cap expires.
# local
def xav_amir_nhr_tk_fix(edges: list[Any], cands: XaiStrIntMap, entry_sg_set: XaiStrSet, steps: int) -> XaiStrIntMap:
    if (steps <= 0):
        return {}
    else:
        c2, chg = xav_amir_nhr_tk_pass(edges, cands, entry_sg_set, None)
        if al_truthy(chg):
            return xav_amir_nhr_tk_fix(edges, c2, entry_sg_set, al_wrap((steps - 1)))
        else:
            return c2

# Prune any compact `r12`/`r13`-borrowing candidate in `ks` whose converged body trap kind reached `2`
# (header-dependent traps / `rt-nhr-safe`), returning `(values pruned-cands changed-p)`.
# local
def xav_amir_nhr_drop_compact_tk2(ks: list[Any], cands: XaiStrIntMap, chg: bool) -> tuple[XaiStrIntMap, bool]:
    if (ks is None):
        return (cands, chg)
    elif ((head(ks) in cands) and (al_map_get_or(cands, head(ks), 0) >= 2)):
        return xav_amir_nhr_drop_compact_tk2(tail(ks), map_del(cands, head(ks)), True)
    else:
        return xav_amir_nhr_drop_compact_tk2(tail(ks), cands, chg)

# Promote every surviving entry-stack-guard function in `ks` to caller-visible `tk=2` in the final `mir-nhr` map
# so `xav-amir-nhr-call-err` allows framed NHR callers while rejecting compact unframed `push r12/r13` callers.
# local
def xav_amir_nhr_mark_entry_sg_tk2(ks: list[Any], cands: XaiStrIntMap) -> XaiStrIntMap:
    if (ks is None):
        return cands
    elif (head(ks) in cands):
        return xav_amir_nhr_mark_entry_sg_tk2(tail(ks), map_put(cands, head(ks), 2))
    else:
        return xav_amir_nhr_mark_entry_sg_tk2(tail(ks), cands)

# Joint GFP+LFP fixpoint: prune unreachable/disqualified callees, propagate transitive trap kinds, then drop any
# compact `r12`/`r13` candidate with body `tk == 2` and re-prune cascading callers until convergence (fail closed on cap).
# local
def xav_amir_nhr_joint_fix(edges: list[Any], cands: XaiStrIntMap, compact_set: XaiStrSet, entry_sg_set: XaiStrSet, steps: int) -> XaiStrIntMap:
    if (steps <= 0):
        return {}
    else:
        c1, e1 = xav_amir_nhr_fix(edges, cands)
        c2 = (
            c1
            if (e1 is None)
            else xav_amir_nhr_tk_fix(e1, c1, entry_sg_set, al_wrap((2 + al_wrap((4 * al_len(c1))))))
        )
        if al_num_eq(al_len(compact_set), 0):
            return c2
        else:
            c3, chg = xav_amir_nhr_drop_compact_tk2(map_keys(compact_set), c2, None)
            if al_truthy(chg):
                return xav_amir_nhr_joint_fix(e1, c3, compact_set, entry_sg_set, al_wrap((steps - 1)))
            else:
                return c3

# Independently compute the map of MIR functions in `fents` proven free of allocation, unwinding traps, and unsaved
# `r12`/`r13` use, mapping each qualifying function name to its caller-visible transitive trap kind (`0`=trap-free,
# `1`=IPRA-noreturn fatal traps only, `2`=framed-NHR fatal traps or pre-prologue entry stack guard). Compact unframed
# `r12`/`r13` candidates whose body transitive trap kind reaches `2` (and their cascading callers) are pruned.
def xav_amir_compute_nhr_set(fents: list[Any], strict_noalloc: XaiStrSet, icache: dict[Any, Any]) -> XaiStrIntMap:
    c0, e0, cmp0, esg0 = xav_amir_nhr_init(fents, strict_noalloc, icache, {}, None, {}, {})
    res = (
        (
            c0
            if al_num_eq(al_len(cmp0), 0)
            else (lambda c1, _chg: c1)(*(xav_amir_nhr_drop_compact_tk2(map_keys(cmp0), c0, None)))
        )
        if (e0 is None)
        else xav_amir_nhr_joint_fix(e0, c0, cmp0, esg0, al_wrap((2 + al_len(c0))))
    )
    if al_num_eq(al_len(esg0), 0):
        return res
    else:
        return xav_amir_nhr_mark_entry_sg_tk2(map_keys(esg0), res)

# True when no instruction in `insts` writes `gs:` (TC/catch/sandbox state) or calls any sandbox/unwind routine.
# local
def xav_amir_insts_no_tc_p(insts: list[Any]) -> bool:
    if (insts is None):
        return True
    elif (not pairp(head(insts))):
        return None
    else:
        ins = head(insts)
        op = head(ins)
        tgt = (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else (xav_i1(ins) if (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)) else None))
        if (al_num_eq(op, 71) or
            al_num_eq(op, 150) or
            (stringp(tgt) and
                (al_equal(tgt, "rt_unwind_return") or
                    al_equal(tgt, "rt_b_error") or
                    al_equal(tgt, "rt_b_error_sb") or
                    al_truthy(string_eq_at(tgt, 0, "rt_sb_")) or
                    al_truthy(string_eq_at(tgt, 0, "rt_sandbox_")) or
                    al_truthy(string_eq_at(tgt, 0, "rt_b_xa_jit_sandbox"))))):
            return None
        else:
            return xav_amir_insts_no_tc_p(tail(insts))

# True when the entire MIR dump contains zero `gs:` writes and zero sandbox/unwind calls (closed-world `no-tc` dump).
def xav_amir_dump_no_tc_p(fents: list[Any]) -> bool:
    if (fents is None):
        return True
    elif (not (pairp(head(fents)) and (xav_list_len(head(fents)) >= 5))):
        return None
    elif (not al_truthy(xav_amir_insts_no_tc_p(nth(4, head(fents))))):
        return None
    else:
        return xav_amir_dump_no_tc_p(tail(fents))

# Drop frame-local no-heap-regs metadata on frame teardown while retaining any unrestored `r12`/`r13` dirty bits.
def xav_amir_nhr_teardown_fpm(fpm: XaiFpMap) -> XaiFpMap:
    f1 = (map_del(fpm, 38) if (38 in fpm) else fpm)
    cs = (al_map_get_or(f1, 39, 0) & 12)
    if al_num_eq(cs, 0):
        if (39 in f1):
            return map_del(f1, 39)
        else:
            return f1
    else:
        return map_put(f1, 39, cs)

# AIR GC-slot range: [-8*(nslots+1) .. -16] (slots 0..nslots-1; saved roots occupy first k slots!)
def xav_amir_is_gc_slot_p(framed: bool, has_pushi: bool, nslots: int, off: int) -> bool:
    return (
        (
            (
                al_bool((nslots > 0)) and
                (al_bool((off <= -16)) and al_bool((off >= al_wrap((-8 * al_wrap((nslots + 1)))))))
            )
            if al_truthy(has_pushi)
            else None
        )
        if al_truthy(framed)
        else None
    )

# Taint every 8-byte aligned GC root slot overlapping `[lo, hi)` within `[gc-lo, -8)` as holding raw/unrooted data.
def xav_amir_taint_gc_range(lo: int, hi: int, gc_lo: int, rslots: XaiRslotsMap) -> XaiRslotsMap:
    alo = (lo if (lo > gc_lo) else gc_lo)
    ahi = (hi if (hi < -8) else -8)
    if (alo >= ahi):
        return rslots
    else:
        return xav_taint_gc_loop(xav_align_down_8(alo), xav_align_down_8(al_wrap((ahi - 1))), rslots)

# Clip an AIR stack store span [lo, hi) below the frame header (-8) and apply coverage-aware raw tainting at any depth
# (no floor: a raw spill far below the GC window must not leave a stale clean tag that a later 8-byte reload trusts).
def xav_amir_taint_store_range(lo: int, hi: int, rslots: XaiRslotsMap) -> XaiRslotsMap:
    ahi = (hi if (hi < -8) else -8)
    if (lo >= ahi):
        return rslots
    else:
        return xav_taint_store_loop(xav_align_down_8(lo), xav_align_down_8(al_wrap((ahi - 1))), lo, hi, rslots)

# Check whether any tainted stack offset in overflow map `ov` falls inside the active GC root-slot range.
def xav_amir_rslots_has_gc_loop(ks: XaiIntList, ov: XaiRslotsOv, framed: bool, has_pushi: bool, nslots: int) -> bool:
    if (ks is None):
        return None
    elif al_truthy((
        lambda v:
            (
                (
                    (
                        xav_amir_is_gc_slot_p(framed, has_pushi, nslots, head(ks))
                        if (not al_eq(v, sym("fx")))
                        else None
                    )
                    if (not al_eq(v, sym("nfx-nil")))
                    else None
                )
                if (not al_eq(v, sym("nfx")))
                else None
            )
    )(ov.get(head(ks)))):
        return True
    else:
        return xav_amir_rslots_has_gc_loop(tail(ks), ov, framed, has_pushi, nslots)

# Fast-path check for whether any active GC root slot is currently tainted with raw/uninitialized data at a safepoint.
def xav_amir_rslots_has_gc_p(rslots: XaiRslotsMap, framed: bool, has_pushi: bool, nslots: int) -> bool:
    if ((not al_truthy(framed)) or (not al_truthy(has_pushi)) or (nslots <= 0) or al_eq(rslots, 0)):
        return None
    elif numberp(rslots):
        return xav_rs_word_bad_p(rslots, 0, 19, nslots, nslots)
    else:
        return al_or(
            xav_rs_word_bad_p(head(rslots), 0, 19, nslots, nslots),
            lambda: al_or(
                (xav_rs_word_bad_p(head(tail(rslots)), 19, 19, nslots, nslots) if (nslots > 19) else None),
                lambda: (
                    lambda ov:
                        (
                            xav_amir_rslots_has_gc_loop(map_keys(ov), ov, framed, has_pushi, nslots)
                            if (al_len(ov) > 0)
                            else None
                        )
                )(tail(tail(rslots)))
            )
        )

# Map a callee-saved register (`3, 12, 13, 14, 15`) to its slot index `0..4` in the compact `soffs` vector, or `-1`.
# local
def xav_amir_soffs_idx(r: int) -> int:
    __xar_case_k = r
    if al_equal(__xar_case_k, 3):
        return 0
    elif al_equal(__xar_case_k, 12):
        return 1
    elif al_equal(__xar_case_k, 13):
        return 2
    elif al_equal(__xar_case_k, 14):
        return 3
    elif al_equal(__xar_case_k, 15):
        return 4
    else:
        return -1

# Return the saved rbp-relative negative offset of callee-saved register `r` in `soffs`, or `0` if unsaved.
def xav_amir_soffs_get(soffs, r: int) -> int:
    if (soffs is None):
        return 0
    else:
        si = xav_amir_soffs_idx(r)
        if (si < 0):
            return 0
        else:
            return al_at(soffs, si)

# Record saved strictly negative offset `off < 0` for callee-saved register `r` in the 5-slot `soffs` vector.
# Fails closed if a non-negative offset is ever passed (0 is reserved as the absent sentinel).
def xav_amir_soffs_put(soffs, r: int, off: int):
    if (off >= 0):
        raise RuntimeError(("xav-amir-soffs-put: non-negative save offset " + str(off)))
    else:
        o0 = (0 if (soffs is None) else al_at(soffs, 0))
        o1 = (0 if (soffs is None) else al_at(soffs, 1))
        o2 = (0 if (soffs is None) else al_at(soffs, 2))
        o3 = (0 if (soffs is None) else al_at(soffs, 3))
        o4 = (0 if (soffs is None) else al_at(soffs, 4))
        __xar_case_k = r
        if al_equal(__xar_case_k, 3):
            return [off, o1, o2, o3, o4]
        elif al_equal(__xar_case_k, 12):
            return [o0, off, o2, o3, o4]
        elif al_equal(__xar_case_k, 13):
            return [o0, o1, off, o3, o4]
        elif al_equal(__xar_case_k, 14):
            return [o0, o1, o2, off, o4]
        elif al_equal(__xar_case_k, 15):
            return [o0, o1, o2, o3, off]
        else:
            return soffs

# Clear saved slot `r` from the 5-slot `soffs` vector, collapsing to `nil` when all five slots are absent.
def xav_amir_soffs_del(soffs, r: int):
    if (soffs is None):
        return None
    else:
        o0 = (0 if al_num_eq(r, 3) else al_at(soffs, 0))
        o1 = (0 if al_num_eq(r, 12) else al_at(soffs, 1))
        o2 = (0 if al_num_eq(r, 13) else al_at(soffs, 2))
        o3 = (0 if al_num_eq(r, 14) else al_at(soffs, 3))
        o4 = (0 if al_num_eq(r, 15) else al_at(soffs, 4))
        if (al_num_eq(o0, 0) and
            al_num_eq(o1, 0) and
            al_num_eq(o2, 0) and
            al_num_eq(o3, 0) and
            al_num_eq(o4, 0)):
            return None
        else:
            return [o0, o1, o2, o3, o4]

# Count how many callee-saved registers are recorded in `soffs` (`0..5`).
def xav_amir_soffs_count(soffs) -> int:
    if (soffs is None):
        return 0
    else:
        return al_wrap(((0 if al_num_eq(al_at(soffs, 0), 0) else 1) + al_wrap(((0 if al_num_eq(al_at(soffs, 1), 0) else 1) + al_wrap(((0 if al_num_eq(al_at(soffs, 2), 0) else 1) + al_wrap(((0 if al_num_eq(al_at(soffs, 3), 0) else 1) + (0 if al_num_eq(al_at(soffs, 4), 0) else 1)))))))))

# True when single saved slot `off` (0 = absent) overlaps half-open `[lo, hi)`.
# local
def xav_soffs_slot_ov_p(off: int, lo: int, hi: int) -> bool:
    return (
        al_bool((not al_num_eq(off, 0))) and
        (al_bool((lo < al_wrap((off + 8)))) and al_bool((hi > off)))
    )

# Check whether a stack write spanning `[lo, hi)` overlaps any 8-byte slot holding a saved callee-saved register.
def xav_amir_soffs_overlap_p(soffs, lo: int, hi: int) -> bool:
    if (soffs is None):
        return None
    else:
        return al_or(
            xav_soffs_slot_ov_p(al_at(soffs, 0), lo, hi),
            lambda: al_or(
                xav_soffs_slot_ov_p(al_at(soffs, 1), lo, hi),
                lambda: al_or(
                    xav_soffs_slot_ov_p(al_at(soffs, 2), lo, hi),
                    lambda: al_or(
                        xav_soffs_slot_ov_p(al_at(soffs, 3), lo, hi),
                        lambda: xav_soffs_slot_ov_p(al_at(soffs, 4), lo, hi)
                    )
                )
            )
        )

# Check whether a stack access spanning `[lo, hi)` overlaps any 8-byte slot holding saved `r12` or `r13`.
def xav_amir_soffs_r1213_overlap_p(soffs, lo: int, hi: int) -> bool:
    if (soffs is None):
        return None
    else:
        return al_or(
            xav_soffs_slot_ov_p(al_at(soffs, 1), lo, hi),
            lambda: xav_soffs_slot_ov_p(al_at(soffs, 2), lo, hi)
        )

# True if any saved callee-saved slot [rbp+off..off+8) lies below nrsp (i.e. off < nrsp + 8).
def xav_amir_soffs_popped_p(soffs, nrsp_rbp: int) -> bool:
    if (soffs is None):
        return None
    else:
        return (
            (al_bool((not al_num_eq(al_at(soffs, 0), 0))) and al_bool((al_at(soffs, 0) < nrsp_rbp))) or
            (
                (al_bool((not al_num_eq(al_at(soffs, 1), 0))) and al_bool((al_at(soffs, 1) < nrsp_rbp))) or
                (
                    (al_bool((not al_num_eq(al_at(soffs, 2), 0))) and al_bool((al_at(soffs, 2) < nrsp_rbp))) or
                    (
                        (al_bool((not al_num_eq(al_at(soffs, 3), 0))) and al_bool((al_at(soffs, 3) < nrsp_rbp))) or
                        (al_bool((not al_num_eq(al_at(soffs, 4), 0))) and al_bool((al_at(soffs, 4) < nrsp_rbp)))
                    )
                )
            )
        )

# Return true when two compact `soffs` representations hold identical saved-register offsets.
def xav_amir_soffs_eq_p(a, b) -> bool:
    if al_eq(a, b):
        return True
    elif ((a is None) or (b is None)):
        return None
    else:
        return (
            al_bool(al_num_eq(al_at(a, 0), al_at(b, 0))) and
            (
                al_bool(al_num_eq(al_at(a, 1), al_at(b, 1))) and
                (
                    al_bool(al_num_eq(al_at(a, 2), al_at(b, 2))) and
                    (al_bool(al_num_eq(al_at(a, 3), al_at(b, 3))) and al_bool(al_num_eq(al_at(a, 4), al_at(b, 4))))
                )
            )
        )

# Check structural equality of two 18-slot AIR MIR abstract state vectors to detect worklist fixed-point convergence.
def xav_amir_st_eq_p(s1: XaiAmirSt, s2: XaiAmirSt) -> bool:
    return (
        True
        if al_eq(s1, s2)
        else (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            xav_ubnd_eq_p(al_at(s1, 11), al_at(s1, 12), al_at(s2, 11), al_at(s2, 12))
                                                                            if al_truthy(xav_fpm_eq_p(al_at(s1, 10), al_at(s2, 10)))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xav_rslots_eq_p(al_at(s1, 6), al_at(s2, 6)))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xav_amir_soffs_eq_p(al_at(s1, 7), al_at(s2, 7)))
                                                                    else None
                                                                )
                                                                if al_num_eq(al_at(s1, 13), al_at(s2, 13))
                                                                else None
                                                            )
                                                            if al_num_eq(al_at(s1, 12), al_at(s2, 12))
                                                            else None
                                                        )
                                                        if al_num_eq(al_at(s1, 9), al_at(s2, 9))
                                                        else None
                                                    )
                                                    if al_num_eq(al_at(s1, 8), al_at(s2, 8))
                                                    else None
                                                )
                                                if al_num_eq(al_at(s1, 5), al_at(s2, 5))
                                                else None
                                            )
                                            if al_num_eq(al_at(s1, 4), al_at(s2, 4))
                                            else None
                                        )
                                        if al_num_eq(al_at(s1, 3), al_at(s2, 3))
                                        else None
                                    )
                                    if al_num_eq(al_at(s1, 2), al_at(s2, 2))
                                    else None
                                )
                                if al_num_eq(al_at(s1, 1), al_at(s2, 1))
                                else None
                            )
                            if al_truthy(xav_cfm_eq_p(al_at(s1, 16), al_at(s2, 16)))
                            else None
                        )
                        if al_num_eq(al_at(s1, 17), al_at(s2, 17))
                        else None
                    )
                    if al_num_eq(al_at(s1, 15), al_at(s2, 15))
                    else None
                )
                if al_num_eq(al_at(s1, 14), al_at(s2, 14))
                else None
            )
            if al_num_eq(al_at(s1, 0), al_at(s2, 0))
            else None
        )
    )

# Merge AIR MIR states at CFG join: rsp, framed(1), has-pushi(2), rbp-saved(4), saved-cs(56), nslots and the catch
# records this function installed (fpm key 35) MUST match! The dirty bits (448) and the freed-header flag (32768, set
# by `mov rsp, rbp`) join by union.
def xav_amir_st_merge(old: XaiAmirSt, new: XaiAmirSt, fn_name: str, blk: int) -> tuple[bool, Any]:
    rsp1 = al_at(old, 0)
    rsp2 = al_at(new, 0)
    ns1 = al_at(old, 1)
    ns2 = al_at(new, 1)
    fl1 = al_at(old, 2)
    fl2 = al_at(new, 2)
    fpm1 = al_at(old, 10)
    fpm2 = al_at(new, 10)
    if (not al_num_eq(rsp1, rsp2)):
        return (None, (fn_name + " blk#" + str(blk) + ": MIR stack depth mismatch at merge (" + str(rsp1) + " vs " + str(rsp2) + ")"))
    elif (not al_num_eq((fl1 & 1087), (fl2 & 1087))):
        return (None, (fn_name + " blk#" + str(blk) + ": MIR frame state mismatch at merge (" + str((fl1 & 1087)) + " vs " + str((fl2 & 1087)) + ")"))
    elif (al_truthy(xav_flag_pm(fl1, 2)) and
        (not al_num_eq(ns1, ns2)) and
        (not al_truthy(xav_flag_pm(fl1, 1024)))):
        return (None, (fn_name + " blk#" + str(blk) + ": MIR nslots mismatch at merge (" + str(ns1) + " vs " + str(ns2) + ")"))
    elif (not al_truthy(xav_amir_soffs_eq_p(al_at(old, 7), al_at(new, 7)))):
        return (None, (fn_name + " blk#" + str(blk) + ": MIR saved-root slot offsets mismatch at merge"))
    elif ((not al_eq(fpm1, fpm2)) and
        (not (al_num_eq(al_len(fpm1), 0) and al_num_eq(al_len(fpm2), 0))) and
        (not al_equal(al_map_get_or(fpm1, 35, None), al_map_get_or(fpm2, 35, None)))):
        return (None, (fn_name + " blk#" + str(blk) + ": MIR catch record nesting mismatch at merge"))
    elif ((not al_eq(fpm1, fpm2)) and
        (not (al_num_eq(al_len(fpm1), 0) and al_num_eq(al_len(fpm2), 0))) and
        (not al_num_eq(al_map_get_or(fpm1, 38, 0), al_map_get_or(fpm2, 38, 0)))):
        return (None, (fn_name + " blk#" + str(blk) + ": MIR no-heap-regs frame header mismatch at merge"))
    elif ((not al_eq(fpm1, fpm2)) and
        (not (al_num_eq(al_len(fpm1), 0) and al_num_eq(al_len(fpm2), 0))) and
        (not al_num_eq((al_map_get_or(fpm1, 39, 0) & 3), (al_map_get_or(fpm2, 39, 0) & 3)))):
        return (None, (fn_name + " blk#" + str(blk) + ": MIR no-heap-regs saved-reg state mismatch at merge"))
    else:
        struct_fl = (fl1 & 1087)
        dirty_fl = ((fl1 | fl2) & 33216)
        pro_fl = ((fl1 & fl2) & 31232)
        mfl = ((struct_fl | (dirty_fl | pro_fl)) | al_wrap(((xav_hi(fl1) if (xav_hi(fl1) > xav_hi(fl2)) else xav_hi(fl2)) << 16)))
        mns = (ns2 if (ns2 < ns1) else ns1)
        mam = (al_at(old, 3) & al_at(new, 3))
        mb1 = (al_at(old, 4) & al_at(new, 4))
        mvk = xav_vk_join(al_at(old, 5), al_at(new, 5))
        mrs = xav_rslots_merge(al_at(old, 6), al_at(new, 6))
        maux = (al_at(old, 8) & al_at(new, 8))
        mnfx = xav_nfx_merge(al_at(old, 9), al_at(new, 9))
        mfpm = xav_fpm_merge(fpm1, fpm2)
        mcd = xav_cd_join(al_at(old, 13), al_at(new, 13))
        mub, mum = xav_ubnd_merge(al_at(old, 11), al_at(old, 12), al_at(new, 11), al_at(new, 12))
        mca, mcb, mcm, mce = xav_amir_cfi_join(old, new)
        if (al_num_eq(mns, ns1) and
            al_num_eq(mfl, fl1) and
            al_num_eq(mam, al_at(old, 3)) and
            al_num_eq(mb1, al_at(old, 4)) and
            al_num_eq(mvk, al_at(old, 5)) and
            al_num_eq(maux, al_at(old, 8)) and
            al_num_eq(mnfx, al_at(old, 9)) and
            al_num_eq(mum, al_at(old, 12)) and
            al_num_eq(mcd, al_at(old, 13)) and
            al_eq(mrs, al_at(old, 6)) and
            al_eq(mfpm, fpm1) and
            al_eq(mub, al_at(old, 11)) and
            al_num_eq(mca, al_at(old, 14)) and
            al_num_eq(mcb, al_at(old, 15)) and
            al_eq(mcm, al_at(old, 16)) and
            al_num_eq(mce, al_at(old, 17))):
            return (True, old)
        else:
            return (True, [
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

# Running-count AIR frames (xa-be-x64-gcd, flag bit 1024): mark the slots of rbp-offset range [lo, hi) below the
# active GC window (slots start at -16) and no deeper than -408 as 'uninit, freshly reserved or left unscanned across
# a GC-capable call; with KEEP-RAW, slots known raw stay raw.
def xav_amir_uninit_below_window(lo, hi, nslots, rslots, keep_raw):
    top = (al_wrap((-8 * al_wrap((nslots + 1)))) if (nslots > 0) else -8)
    h = (hi if (hi < top) else top)
    l = (lo if (lo > -408) else -408)
    if (l >= h):
        return rslots
    else:
        return xav_uninit_range_loop(xav_align_down_8(al_wrap((h - 1))), (al_wrap((l + 7)) & -8), rslots, keep_raw)

# True when the rbp-offset byte range [lo, lo+w) overlaps a GC slot of an n-slot AIR frame (slot i at -16-8i)
# marked 'uninit: never written since reserved, or left unscanned across a GC-capable call.
def xav_amir_uninit_gc_read_p(rslots, lo, w, n):
    if al_eq(rslots, 0):
        return None
    else:
        s = xav_align_down_8(lo)
        if (s >= al_wrap((lo + w))):
            return None
        elif ((s <= -16) and
            (s >= al_wrap((-8 * al_wrap((n + 1))))) and
            al_eq(xav_rs_get(rslots, s), sym("uninit"))):
            return True
        else:
            return xav_amir_uninit_gc_read_p(rslots, al_wrap((s + 8)), al_wrap((w - al_wrap((al_wrap((s + 8)) - lo)))), n)

# AIR GC-root window check at a GC call on overflow map `ov`.
def xav_amir_rslots_bad_loop(ks, ov: XaiRslotsOv, framed, has_pushi, lo, hi):
    if (ks is None):
        return None
    elif al_truthy((
        lambda v:
            (None if (al_eq(v, sym("nfx")) or al_eq(v, sym("nfx-nil")) or al_eq(v, sym("fx"))) else (xav_amir_is_gc_slot_p(framed, has_pushi, lo, head(ks)) if al_eq(v, sym("uninit")) else xav_amir_is_gc_slot_p(framed, has_pushi, hi, head(ks))))
    )(ov.get(head(ks)))):
        return True
    else:
        return xav_amir_rslots_bad_loop(tail(ks), ov, framed, has_pushi, lo, hi)

# True when an AIR GC call would scan a bad slot (see xav-amir-rslots-bad-loop); HI below LO counts as LO.
def xav_amir_rslots_bad_p(rslots, framed, has_pushi, lo, hi):
    h = (hi if (hi > lo) else lo)
    if ((not al_truthy(framed)) or (not al_truthy(has_pushi)) or (h <= 0) or al_eq(rslots, 0)):
        return None
    elif numberp(rslots):
        return xav_rs_word_bad_p(rslots, 0, 19, lo, h)
    else:
        return al_or(
            xav_rs_word_bad_p(head(rslots), 0, 19, lo, h),
            lambda: al_or(
                (xav_rs_word_bad_p(head(tail(rslots)), 19, 19, lo, h) if (h > 19) else None),
                lambda: (
                    lambda ov:
                        (
                            xav_amir_rslots_bad_loop(map_keys(ov), ov, framed, has_pushi, lo, h)
                            if (al_len(ov) > 0)
                            else None
                        )
                )(tail(tail(rslots)))
            )
        )

# AIR running GC slot count store (142 rbp -8 c): only in a running-count frame body (bit 1024, prologue done), never
# below its saved callee roots, within the allocated stack, and never covering a raw/uninit slot (all slots below the
# new count must hold GC-safe values).
def xav_amir_count_store(ins, st: XaiAmirSt, fn_name, idx):
    c = xav_i3(ins)
    rsp = al_at(st, 0)
    flags = al_at(st, 2)
    soffs = al_at(st, 7)
    framed = xav_flag_pm(flags, 1)
    has_pushi = xav_flag_pm(flags, 2)
    if (not (al_truthy(framed) and
        al_truthy(has_pushi) and
        al_truthy(xav_flag_pm(flags, 1024)) and
        (not al_truthy(xav_flag_pm(flags, 512))))):
        return (None, st, (fn_name + "@" + str(idx) + ": GC slot count store outside a running-count frame body"))
    elif (c < xav_amir_soffs_count(soffs)):
        return (None, st, (fn_name + "@" + str(idx) + ": GC slot count " + str(c) + " below the saved callee roots"))
    elif (c > 50):
        return (None, st, (fn_name + "@" + str(idx) + ": GC slot count " + str(c) + " above the running-count limit 50"))
    elif (rsp > al_wrap((-8 * al_wrap((c + 2))))):
        return (None, st, (fn_name + "@" + str(idx) + ": GC slot count " + str(c) + " exceeds allocated stack rsp=" + str(rsp)))
    elif al_truthy(xav_amir_rslots_has_gc_p(al_at(st, 6), framed, has_pushi, c)):
        return (None, st, (fn_name + "@" + str(idx) + ": GC slot count " + str(c) + " covers a raw/uninit slot"))
    else:
        return (True, xav_amir_mk_st(rsp, c, xav_hi_set(flags, c), al_at(st, 3), al_at(st, 4), al_at(st, 5), al_at(st, 6), soffs, al_at(st, 8), al_at(st, 9), al_at(st, 10), al_at(st, 11), al_at(st, 12), al_at(st, 13)), None)

# Thread-context words that hold Alien values: aligned 8-byte slots in the GC-scanned mv-roots (232..263), root-stash
# (65480) and JEV/parse cache (69744..69799) regions plus the extra-args buffer (512..8703). Every unaligned offset
# and every other gs: word (TC base, nursery/old-space bounds, stack limit, catch chain, MV count/marker, JIT root
# table pointers, sandbox state, counters) is a raw machine word (R2-03).
def xav_tc_value_off_p(off: int) -> bool:
    return (
        al_bool(al_num_eq((off & 7), 0)) and
        (
            (al_bool((off >= 232)) and al_bool((off < 264))) or
            (
                (al_bool((off >= 512)) and al_bool((off < 8704))) or
                (
                    (al_bool((off >= 65480)) and al_bool((off < 65488))) or
                    (al_bool((off >= 69744)) and al_bool((off < 69800)))
                )
            )
        )
    )

# True when a 64-bit load of `[base+disp]` through TC provenance `p` does not read an aligned Alien-value word
# (xav-tc-value-off-p through the exact TC base 'tcb): raw TC words (gs:[328] fuel, gs:[216] mv-count, nursery/FFI
# heap bounds, catch-record fields including `[ctop+24]`), unaligned TC slices and unknown offsets all load raw (2).
# local
def xav_tc_raw_load_p(p, disp) -> bool:
    if (p is None):
        return None
    elif (pairp(p) and
        al_eq(head(p), sym("tcb")) and
        numberp(tail(p)) and
        numberp(disp) and
        (disp >= -1000000000) and
        (disp <= 1000000000)):
        return al_bool((not al_truthy(xav_tc_value_off_p(al_wrap((tail(p) + disp))))))
    else:
        return True

# True when an AIR MIR load leaves a word that is never an Alien value in its destination, which must then be raw (2)
# rather than "any" (3), so it can neither enter a GC root nor serve as a header-untag base (R2-03): a frame header or
# caller-frame word (the [rbp-8] slot count, saved rbp, return address, anything above, an unaligned frame word, or any
# unframed rbp/rsp/fp-copy stack load), a frame slot still marked 'uninit since `sub rsp` reserved it (`rc-frame` nil:
# outside running-count frames, where 'uninit only ever means never written; a running-count frame also marks slots
# left unscanned across a GC call 'uninit, and the compiler legitimately keeps fixnums there), a loaded heap-object
# header word (`aux1`: provenance after the load), or a thread-context word outside xav-tc-value-off-p (both direct
# gs: and 'tcb-based loads, unaligned offsets, catch-record words and unknown TC offsets included, plus any SIB load
# with a frame- or TC-derived base or index). Covers mov-rm (2), mov-rgs (70), SIB loads (44) and lock xadd / xchg /
# cmpxchg (72..74). A load through any other raw base stays "any": the backend addresses heap fields through raw
# `lea r, [obj + off - tag]` pointers.
def xav_amir_raw_load_p(ins: list[Any], st: XaiAmirSt, rc_frame: bool, aux1: int) -> bool:
    rsp = al_at(st, 0)
    framed = xav_flag_pm(al_at(st, 2), 1)
    rslots = al_at(st, 6)
    fpm = al_at(st, 10)
    cd = al_at(st, 13)
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 70):
        return al_bool((not al_truthy(xav_tc_value_off_p(nth(2, ins)))))
    elif al_equal(__xar_case_k, 2):
        base = nth(2, ins)
        off = nth(3, ins)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if al_eq(be, sym("raw")):
            return True
        elif (al_truthy(framed) and numberp(be)):
            roff = al_wrap((al_wrap((be + off)) + 8))
            return (
                True
                if (not al_num_eq((roff & 7), 0))
                else (
                    True
                    if (roff > -16)
                    else (
                        al_eq(xav_rs_get(rslots, roff), sym("uninit"))
                        if al_truthy((True if (not al_truthy(rc_frame)) else xav_cd_k57_p(cd)))
                        else None
                    )
                )
            )
        elif numberp(be):
            return True
        elif al_truthy(xav_tc_raw_load_p(xav_fpm_tc_prov(fpm, base), off)):
            return True
        else:
            return xav_amir_hdr_has_p(aux1, nth(1, ins))
    elif al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187):
        return (
            al_bool((not (xav_fp_base_ea(nth(2, ins), rsp, framed, fpm) is None))) or
            (
                al_bool((not (xav_fp_base_ea(nth(3, ins), rsp, framed, fpm) is None))) or
                (
                    al_bool((not (xav_fpm_tc_prov(fpm, nth(2, ins)) is None))) or
                    al_bool((not (xav_fpm_tc_prov(fpm, nth(3, ins)) is None)))
                )
            )
        )
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        return (
            True
            if (not (xav_fp_base_ea(nth(1, ins), rsp, framed, fpm) is None))
            else xav_tc_raw_load_p(xav_fpm_tc_prov(fpm, nth(1, ins)), nth(2, ins))
        )
    else:
        return None

# Runtime helpers proven to always return a tagged 61-bit fixnum (low 3 bits == 0, never nil, pointer, or BigInt),
# so AIR MIR sets `aux.fx` on `rax` after calling them (allowing `imul` by an odd immediate to stay tagged).
def xav_rt_fx_ret_p(tgt) -> bool:
    if (not (stringp(tgt) and (al_len(tgt) >= 8) and al_truthy(string_eq_at(tgt, 0, "rt_b_")))):
        return None
    else:
        __xar_case_k = al_at(tgt, 5)
        if al_equal(__xar_case_k, 99):
            return al_equal(tgt, "rt_b_char_code_at")
        elif al_equal(__xar_case_k, 102):
            return (
                al_equal(tgt, "rt_b_f64_vec_len") or
                (
                    al_equal(tgt, "rt_b_f32_vec_len") or
                    (
                        al_equal(tgt, "rt_b_fx_add") or
                        (
                            al_equal(tgt, "rt_b_fx_sub") or
                            (
                                al_equal(tgt, "rt_b_fx_mul") or
                                (
                                    al_equal(tgt, "rt_b_fx_div") or
                                    (
                                        al_equal(tgt, "rt_b_fx_mod") or
                                        (
                                            al_equal(tgt, "rt_b_fxand") or
                                            (
                                                al_equal(tgt, "rt_b_fxor") or
                                                (al_equal(tgt, "rt_b_fxxor") or (al_equal(tgt, "rt_b_fxshl") or al_equal(tgt, "rt_b_fxshr")))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 105):
            return (
                al_equal(tgt, "rt_b_i64_vec_len") or
                (al_equal(tgt, "rt_b_i32_vec_len") or al_equal(tgt, "rt_b_i32_vec_ref"))
            )
        elif al_equal(__xar_case_k, 108):
            return (al_equal(tgt, "rt_b_len") or al_equal(tgt, "rt_b_length"))
        elif al_equal(__xar_case_k, 109):
            return al_equal(tgt, "rt_b_map_len")
        elif al_equal(__xar_case_k, 112):
            return al_equal(tgt, "rt_b_pvec_len")
        elif al_equal(__xar_case_k, 115):
            return (
                al_equal(tgt, "rt_b_string_length") or
                (al_equal(tgt, "rt_b_slice_len") or al_equal(tgt, "rt_b_slice_ref"))
            )
        elif al_equal(__xar_case_k, 117):
            return (al_equal(tgt, "rt_b_u8_vec_len") or al_equal(tgt, "rt_b_u8_vec_ref"))
        elif al_equal(__xar_case_k, 118):
            return al_equal(tgt, "rt_b_vec_len")
        else:
            return None

# Destination register of an xav-amir-raw-load-p load: cmpxchg (74) leaves the old value in rax.
def xav_amir_load_dst(ins: list[Any]) -> int:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 74):
        return 0
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
        return nth(3, ins)
    else:
        return nth(1, ins)

# Update value-kind, raw-slots & nfx for AIR MIR non-call instructions (handles R5 140..150 & l.tag add-ri on alloc-ptr!)
def xav_amir_update_vkind(ins: list[Any], prev_ins, prev_vk: int, prev_aux: int, prev_nfx: int, rsp: int, framed: bool, has_pushi: bool, nslots: int, amask: int, aux: int, vk: int, rslots: XaiRslotsMap, nfx: int, code_lbls: XaiStrSet, fpm: XaiFpMap, cd: int):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1):
        d = xav_i1(ins)
        s = xav_i2(ins)
        return (xav_vk_set(vk, d, xav_vk_get(vk, s)), rslots, xav_nfx_put(nfx, d, xav_nfx_p(nfx, s)))
    elif al_equal(__xar_case_k, 4):
        d = xav_i1(ins)
        imm = xav_i2(ins)
        is_nil = al_equal(imm, 7)
        return (xav_vk_set(vk, d, (1 if (al_truthy(is_nil) or al_equal((imm % 8), 0)) else 2)), rslots, xav_nfx_put(nfx, d, is_nil))
    elif al_equal(__xar_case_k, 140):
        d = xav_i2(ins)
        return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245):
        d = xav_i1(ins)
        return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 145):
        d = xav_i2(ins)
        return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 16):
        d = xav_i1(ins)
        lbl = xav_i2(ins)
        if al_truthy(xav_amir_rrip_val_lbl_p(lbl, code_lbls)):
            return xav_update_vkind(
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
        else:
            return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 142):
        base = xav_i1(ins)
        off = xav_i2(ins)
        imm = xav_i3(ins)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if (al_truthy(framed) and numberp(be)):
            roff = al_wrap((al_wrap((be + off)) + 8))
            if (al_num_eq((roff & 7), 0) and (roff <= -16)):
                nv = ((sym("nfx-nil") if al_truthy(xav_cd_np60_p(cd)) else sym("nfx")) if al_equal(imm, 7) else (sym("fx") if al_equal((imm % 8), 0) else True))
                return (vk, xav_rs_put(rslots, roff, nv), nfx)
            else:
                return (vk, xav_amir_taint_store_range(roff, al_wrap((roff + 8)), rslots), nfx)
        else:
            return (vk, rslots, nfx)
    elif al_equal(__xar_case_k, 148):
        dst = xav_i1(ins)
        base = xav_i2(ins)
        idx = xav_i3(ins)
        scale = xav_i4(ins)
        disp = xav_i5(ins)
        bk = xav_vk_get(vk, base)
        sh3 = (
            al_bool(al_num_eq(scale, 3)) and
            al_bool((not al_truthy(xav_amir_adr_reg_p(idx, amask, aux, fpm, cd))))
        )
        ik = (1 if al_truthy(sh3) else xav_vk_get(vk, idx))
        infx = (None if al_truthy(sh3) else xav_nfx_p(nfx, idx))
        k = (2 if (al_num_eq(bk, 2) or
            al_num_eq(ik, 2) or
            al_truthy(xav_nfx_p(nfx, base)) or
            al_truthy(infx) or
            (not al_num_eq((disp & 7), 0))) else (1 if (al_num_eq(bk, 1) and al_num_eq(ik, 1)) else 3))
        return (xav_vk_set(vk, dst, k), rslots, xav_nfx_clr(nfx, dst))
    elif al_equal(__xar_case_k, 150):
        return (vk, rslots, nfx)
    elif al_equal(__xar_case_k, 31):
        d = xav_i1(ins)
        imm = xav_i2(ins)
        if ((not al_equal(imm, 0)) and
            (al_truthy(xav_amir_nfx_ptr_p(nfx, cd, d)) or
                al_truthy(xav_amir_adr_reg_p(d, amask, aux, fpm, cd)))):
            return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        else:
            return xav_update_vkind(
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
    elif al_equal(__xar_case_k, 34):
        d = xav_i1(ins)
        cnt = (xav_i2(ins) & 63)
        if ((not al_num_eq(cnt, 0)) and al_truthy(xav_amir_adr_reg_p(d, amask, aux, fpm, cd))):
            return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        else:
            return xav_update_vkind(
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
    elif al_equal(__xar_case_k, 77):
        d = xav_i1(ins)
        s = xav_i2(ins)
        imm = xav_i3(ins)
        if ((not al_equal(imm, 0)) and al_truthy(xav_amir_adr_reg_p(s, amask, aux, fpm, cd))):
            return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        else:
            return xav_update_vkind(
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
    elif al_equal(__xar_case_k, 12):
        dst = xav_i1(ins)
        imm = xav_i2(ins)
        if (al_num_eq(imm, 8) and
            (not (prev_ins is None)) and
            al_num_eq(head(prev_ins), 35) and
            al_num_eq(xav_i1(prev_ins), dst) and
            al_num_eq(xav_i2(prev_ins), 8) and
            al_truthy(xav_amir_hdr_has_p(prev_aux, dst))):
            return (xav_vk_set(vk, dst, 1), rslots, xav_nfx_clr(nfx, dst))
        else:
            return xav_update_vkind(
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
    elif al_equal(__xar_case_k, 26):
        d = xav_i1(ins)
        s = xav_i2(ins)
        is_bad = al_or(
            xav_amir_nfx_ptr_p(nfx, cd, d),
            lambda: al_or(
                xav_amir_nfx_ptr_p(nfx, cd, s),
                lambda: al_or(
                    xav_amir_adr_reg_p(d, amask, aux, fpm, cd),
                    lambda: xav_amir_adr_reg_p(s, amask, aux, fpm, cd)
                )
            )
        )
        is_fx_and = (
            al_or(xav_amir_fx_has_p(aux, d), lambda: xav_amir_fx_has_p(aux, s))
            if (not al_truthy(is_bad))
            else None
        )
        if al_truthy(is_bad):
            return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        elif al_truthy(is_fx_and):
            return (xav_vk_set(vk, d, 1), rslots, xav_nfx_clr(nfx, d))
        else:
            return xav_update_vkind(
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
    elif al_equal(__xar_case_k, 37):
        d = xav_i1(ins)
        s = xav_i2(ins)
        is_adr = al_or(
            xav_amir_adr_reg_p(d, amask, aux, fpm, cd),
            lambda: xav_amir_adr_reg_p(s, amask, aux, fpm, cd)
        )
        is_fx_prod = (
            al_or(
                xav_amir_fx_has_p(aux, d),
                lambda: al_or(xav_amir_fx_has_p(aux, s), lambda: xav_amir_dec_prod_p(aux, vk, nfx, d, s))
            )
            if (not al_truthy(is_adr))
            else None
        )
        if al_truthy(is_adr):
            return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        elif al_truthy(is_fx_prod):
            return (xav_vk_set(vk, d, 1), rslots, xav_nfx_clr(nfx, d))
        else:
            return xav_update_vkind(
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
    elif al_equal(__xar_case_k, 11):
        dst = xav_i1(ins)
        imm = xav_i2(ins)
        if ((not al_num_eq((amask & xav_bitm(dst)), 0)) and (imm >= 1) and (imm <= 6)):
            return (xav_vk_set(vk, dst, 1), rslots, xav_nfx_set(nfx, dst))
        else:
            return xav_update_vkind(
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
    elif al_equal(__xar_case_k, 14):
        dst = xav_i1(ins)
        base = xav_i2(ins)
        disp = xav_i3(ins)
        if ((not al_num_eq((amask & xav_bitm(base)), 0)) and numberp(disp) and (disp >= 1) and (disp <= 6)):
            return (xav_vk_set(vk, dst, 1), rslots, xav_nfx_set(nfx, dst))
        elif (al_num_eq(disp, -8) and
            (not (prev_ins is None)) and
            al_num_eq(head(prev_ins), 35) and
            al_num_eq(xav_i1(prev_ins), base) and
            al_num_eq(xav_i2(prev_ins), 8) and
            al_truthy(xav_amir_hdr_has_p(prev_aux, base))):
            return (xav_vk_set(vk, dst, 1), rslots, xav_nfx_clr(nfx, dst))
        elif (al_num_eq(base, 12) and al_num_eq((amask & 4096), 0)):
            return xav_amir_vk_lea_borrowed_r12(dst, disp, prev_ins, vk, rslots, nfx, code_lbls)
        else:
            return xav_update_vkind(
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
    elif al_equal(__xar_case_k, 2):
        dst = xav_i1(ins)
        base = xav_i2(ins)
        off = xav_i3(ins)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if al_eq(be, sym("raw")):
            return (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
        elif (al_truthy(framed) and numberp(be)):
            roff = al_wrap((al_wrap((be + off)) + 8))
            return (xav_vk_set(
                vk,
                dst,
                xav_frame_load_kind(roff, -16, rslots, xav_amir_is_gc_slot_p(framed, has_pushi, nslots, roff))
            ), rslots, xav_nfx_put(
                nfx,
                dst,
                (
                    (lambda rt: (al_eq(rt, sym("nfx")) or al_eq(rt, sym("nfx-nil"))))(xav_rs_get(rslots, roff))
                    if al_num_eq((roff & 7), 0)
                    else None
                )
            ))
        elif numberp(be):
            return (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
        else:
            return (xav_vk_set(vk, dst, 3), rslots, xav_nfx_clr(nfx, dst))
    elif al_equal(__xar_case_k, 3):
        b = xav_i1(ins)
        if (al_truthy(xav_fpm_bare_p(fpm)) and (not al_num_eq(b, 4)) and (not al_num_eq(b, 5))):
            return (vk, rslots, nfx)
        else:
            return xav_amir_vk_mov_mr(ins, rsp, framed, amask, aux, vk, rslots, nfx, fpm, cd)
    else:
        return xav_amir_update_vkind_b(ins, prev_ins, prev_vk, prev_aux, prev_nfx, rsp, framed, has_pushi, nslots, amask, aux, vk, rslots, nfx, code_lbls, fpm, cd)

# Continues xav-amir-update-vkind for partial, lock RMW and float/SIMD stores over AIR slots; others defer to xav-update-vkind.
# local
def xav_amir_update_vkind_b(ins: list[Any], prev_ins, prev_vk: int, prev_aux: int, prev_nfx: int, rsp: int, framed: bool, has_pushi: bool, nslots: int, amask: int, aux: int, vk: int, rslots: XaiRslotsMap, nfx: int, code_lbls: XaiStrSet, fpm: XaiFpMap, cd: int):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 136):
        return xav_amir_vk_partial_mr(
            ins,
            (lambda __xar_k: (4 if al_equal(__xar_k, 136) else (2 if al_equal(__xar_k, 144) else 1)))(op),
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
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        base = xav_i1(ins)
        off = xav_i2(ins)
        src = xav_i3(ins)
        d = (0 if al_num_eq(op, 74) else src)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        fp = (numberp(be) if al_truthy(framed) else None)
        roff = (al_wrap((al_wrap((be + off)) + 8)) if al_truthy(fp) else 0)
        lk = (2 if al_eq(be, sym("raw")) else (xav_frame_load_kind(roff, -16, rslots, xav_amir_is_gc_slot_p(framed, has_pushi, nslots, roff)) if al_truthy(fp) else (2 if numberp(be) else 3)))
        dk = (xav_vk_join1(lk, xav_vk_get(vk, 0)) if al_num_eq(op, 74) else lk)
        ln = (
            (
                (lambda rt: (al_eq(rt, sym("nfx")) or al_eq(rt, sym("nfx-nil"))))(xav_rs_get(rslots, roff))
                if al_num_eq((roff & 7), 0)
                else None
            )
            if al_truthy(fp)
            else None
        )
        dnfx = ((ln if al_truthy(ln) else xav_nfx_p(nfx, 0)) if al_num_eq(op, 74) else ln)
        nrslots = (
            xav_amir_rmw_rslots(op, roff, src, amask, aux, nfx, rslots, fpm, cd)
            if al_truthy(fp)
            else rslots
        )
        return (xav_vk_set(vk, d, dk), nrslots, xav_nfx_put(nfx, d, dnfx))
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        base = xav_i1(ins)
        off = xav_i2(ins)
        width = (lambda __xar_k: (4 if al_equal(__xar_k, 115) else (8 if al_equal(__xar_k, 96) else (16 if al_equal(__xar_k, 98) or al_equal(__xar_k, 151) else 32))))(op)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if (al_truthy(framed) and numberp(be)):
            roff = al_wrap((al_wrap((be + off)) + 8))
            if (al_num_eq(op, 96) and al_num_eq((roff & 7), 0) and (roff <= -16)):
                return (vk, xav_rs_put(rslots, roff, (sym("adr") if al_truthy(xav_cd_k57_p(cd)) else True)), nfx)
            else:
                r1 = xav_amir_taint_store_range(roff, al_wrap((roff + width)), rslots)
                return (vk, (
                    r1
                    if (not al_truthy(xav_cd_k57_p(cd)))
                    else xav_amir_adr_store_range(xav_align_down_8(roff), al_wrap((roff + width)), r1)
                ), nfx)
        else:
            return (vk, rslots, nfx)
    elif al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64):
        r = xav_i1(ins)
        if (al_truthy(xav_amir_adr_reg_p(0, amask, aux, fpm, cd)) or
            al_truthy(xav_amir_adr_reg_p(r, amask, aux, fpm, cd))):
            return (xav_vk_set(xav_vk_set(vk, 0, 2), 2, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 0), 2))
        else:
            return xav_update_vkind(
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
    else:
        return xav_update_vkind(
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

# GPR whose value `ins` copies out of the general registers into memory, a push slot or an XMM register, or -1:
# every GPR store (qword, dword, word and byte, rip-relative, gs:, indexed, xadd/xchg/cmpxchg), push, and the
# GPR-to-XMM movq/cvtsi2sd (79/92). A frame address copied there would reload with no frame provenance.
def xav_amir_escape_src(ins: list[Any]) -> int:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        return xav_i3(ins)
    elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 259):
        return xav_i2(ins)
    elif al_equal(__xar_case_k, 18):
        return xav_i1(ins)
    elif al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        return 0
    else:
        return -1

# The only frame addresses a GPR may hand out: the canonical prologue `push rbp` (the caller's frame pointer, checked
# by the push rules), rbp and rsp saved into the free catch record h.catch.enter fills (`[slot+8]` and `[slot+16]`
# through an exact 'cslot base, see xav-fpm-tc-kind; never a copy, a lea result or another register), and the
# multi-value marker `gs:[224]` set to the caller's post-return rsp (exactly entry_rsp + 8).
def xav_amir_escape_allowed_p(ins: list[Any], rsp: int, framed: bool, fpm: XaiFpMap) -> bool:
    op = head(ins)
    if al_num_eq(op, 18):
        return al_bool(al_num_eq(xav_i1(ins), 5))
    elif al_num_eq(op, 3):
        return (
            al_eq(xav_fpm_tc_kind(fpm, xav_i1(ins)), sym("cslot")) and
            (
                (al_equal(xav_i2(ins), 8) and al_bool(al_num_eq(xav_i3(ins), 5))) or
                (al_equal(xav_i2(ins), 16) and al_bool(al_num_eq(xav_i3(ins), 4)))
            )
        )
    elif al_num_eq(op, 71):
        return (al_equal(xav_i1(ins), 224) and al_equal(xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm), 8))
    else:
        return None

# Frame-escape check: "", or why `ins` copies a frame-derived GPR out of the register file outside
# xav-amir-escape-allowed-p (its reload, pop or XMM round trip would carry no frame provenance).
def xav_amir_escape_err(ins: list[Any], rsp: int, framed: bool, fpm: XaiFpMap) -> str:
    src = xav_amir_escape_src(ins)
    if (src < 0):
        return ""
    elif (xav_fp_base_ea(src, rsp, framed, fpm) is None):
        return ""
    elif al_truthy(xav_amir_escape_allowed_p(ins, rsp, framed, fpm)):
        return ""
    elif al_num_eq(head(ins), 18):
        return "frame-derived address escapes through push"
    elif (al_num_eq(head(ins), 79) or al_num_eq(head(ins), 92) or al_num_eq(head(ins), 259)):
        return "frame-derived address escapes into an XMM register"
    else:
        return "frame-derived address escapes through a memory store"

# TC escape check: "" or why `ins` copies a TC-derived GPR (any kind, offset or 'raw) out of the register file,
# where a reload, pop or XMM round trip would carry no TC provenance. The only exits are the h.catch.enter prev link
# (an exact 'ctop stored at `[cslot+0]`) and gs:[208] (xav-amir-implicit-mem-err admits only an exact 'cslot or
# 'cprev there).
def xav_amir_tc_escape_err(ins: list[Any], fpm: XaiFpMap) -> str:
    if al_truthy(xav_fpm_bare_p(fpm)):
        return ""
    else:
        src = xav_amir_escape_src(ins)
        op = head(ins)
        if (src < 0):
            return ""
        elif (xav_fpm_tc_prov(fpm, src) is None):
            return ""
        elif (al_num_eq(op, 3) and
            al_eq(xav_fpm_tc_kind(fpm, xav_i1(ins)), sym("cslot")) and
            al_equal(xav_i2(ins), 0) and
            al_eq(xav_fpm_tc_kind(fpm, src), sym("ctop"))):
            return ""
        elif (al_num_eq(op, 71) and al_equal(xav_i1(ins), 208)):
            return ""
        elif al_num_eq(op, 18):
            return "thread-context address escapes through push"
        elif (al_num_eq(op, 79) or al_num_eq(op, 92) or al_num_eq(op, 259)):
            return "thread-context address escapes into an XMM register"
        else:
            return "thread-context address escapes through a memory store"

# True when unprivileged MIR store `ins` (through a 'tcb base, or directly with `gs:` op 71/150) may write the
# thread-context bytes `[off, off+w)`: mv-count and mv-marker gs:[216..232) (a write there forgets the multi-value
# proofs, xav-amir-step-inst), mv-roots gs:[232..264), the sandbox fuel gs:[328] only as the direct qword `mov` the
# fuel tick makes (whose value xav-amir-cfi-sink-err requires to be the current fuel minus a positive immediate, so
# guest code can never reset or raise its budget), extra-args gs:[512..8704),
# extra-argc gs:[200] only as an immediate qword count in 0..1024 (every collection scans gs:[512 .. 512 + 8*count) as
# roots, so a larger count would make it scan the catch records, the arena stack and memory past the TC block), and,
# as the direct qword stores of exactly r12 / r13 that `call.ext` makes, the FFI heap pointer and limit gs:[70016] /
# gs:[70024]. Every other byte is runtime state no unprivileged code may write: the TC base, the GC heap words, the
# sandbox mode, budgets and xa-try / rt_sb_longjmp unwind record gs:[320..512) (saved rbp, rsp, rip, rbx, r14, r15),
# the capability mask, the stack limits, the actor hook and arena words, both catch-record stacks and the FFI frame
# chain; gs:[208] has its own catch-record rules.
def xav_tc_writable_p(ins: list[Any], off: int, w: int) -> bool:
    op = head(ins)
    end = al_wrap((off + w))
    imm = (nth(2, ins) if al_num_eq(op, 150) else (nth(3, ins) if al_num_eq(op, 142) else None))
    return (
        (al_bool((off >= 216)) and al_bool((end <= 264))) or
        (
            (al_bool(al_num_eq(op, 71)) and al_bool(al_num_eq(off, 328))) or
            (
                (al_bool((off >= 512)) and al_bool((end <= 8704))) or
                (
                    (
                        al_bool(al_num_eq(off, 200)) and
                        (
                            al_bool(al_num_eq(w, 8)) and
                            (numberp(imm) and (al_bool((imm >= 0)) and al_bool((imm <= 1024))))
                        )
                    ) or
                    (
                        (al_bool(al_num_eq(op, 71)) and (al_bool(al_num_eq(off, 70016)) and al_equal(nth(2, ins), 12))) or
                        (al_bool(al_num_eq(op, 71)) and (al_bool(al_num_eq(off, 70024)) and al_equal(nth(2, ins), 13)))
                    )
                )
            )
        )
    )

# True when the `w` thread-context bytes at `off` overlap extra-argc gs:[200], the GC root count of extra-args.
# local
def xav_tc_argc_overlap_p(off: int, w: int) -> bool:
    return (al_bool((off < 208)) and al_bool((al_wrap((off + w)) > 200)))

# Write check for a `w`-byte store at `[base+disp]` through a TC-derived base: "" or why it is refused. An unknown
# base, offset or displacement fails closed, and so does any write into an active catch record ('ctop, 'cprev);
# through 'tcb a write may not touch gs:[0], the catch chain gs:[208], either catch-record stack, bytes outside the
# 128 KiB TC block or any other word outside xav-tc-writable-p; through 'cslot it must fill one field of the free
# record as h.catch.enter does (xav-amir-cslot-write-err).
def xav_amir_tc_write_err(ins: list[Any], base: int, disp, w: int, fpm: XaiFpMap, hlbl_p: bool) -> str:
    p = xav_fpm_tc_prov(fpm, base)
    if (p is None):
        return ""
    elif ((not pairp(p)) or
        (not numberp(tail(p))) or
        (not (numberp(disp) and (disp >= -1000000000) and (disp <= 1000000000)))):
        return "store through thread-context address of unknown offset"
    else:
        e = al_wrap((tail(p) + disp))
        end = al_wrap((e + w))
        if al_eq(head(p), sym("tcb")):
            if ((e < 8) and (end > 0)):
                return "forbidden write to thread-context base gs:[0]"
            elif ((e < 216) and (end > 208)):
                return "catch chain gs:[208] set to a value that is not a catch record"
            elif al_truthy(xav_tc_catch_stack_overlap_p(e, w)):
                return "forbidden write into the catch-record stack through gs:[0]"
            elif ((e < 0) or (end > 131072)):
                return "store through thread-context address outside the TC block"
            elif al_truthy(xav_tc_writable_p(ins, e, w)):
                return ""
            elif al_truthy(xav_tc_argc_overlap_p(e, w)):
                return "extra-argc gs:[200] set to anything but an immediate count in 0..1024"
            else:
                return ("forbidden write to private thread-context slot gs:[" + str(e) + "] through gs:[0]")
        elif al_eq(head(p), sym("cslot")):
            return xav_amir_cslot_write_err(ins, e, w, fpm, hlbl_p)
        else:
            return "forbidden write into an active catch record"

# Free catch-record write check at record offset `e` (`w` bytes) through 'cslot: only a qword `mov` filling one of the
# four h.catch.enter fields with its value, the prev link (an exact 'ctop), rbp, rsp or the handler (`hlbl-p`: a local
# code label materialized by lea-rip earlier in the block, which xav-amir-exec-blk gives a catch edge), so an unwind
# can neither restore a forged rbp/rsp nor resume at an unverified address on this frame's stack; and only once the
# free slot is proven inside the catch-record stack (fpm key 34 'cbound: the chain is empty, or the h.catch.enter
# depth check passed, xav-amir-cbound-blk), so a record never lands on the TC words past the stack's end.
def xav_amir_cslot_write_err(ins: list[Any], e: int, w: int, fpm: XaiFpMap, hlbl_p: bool) -> str:
    src = (nth(3, ins) if al_num_eq(head(ins), 3) else -1)
    if ((src < 0) or (not al_num_eq(w, 8))):
        return "malformed write into the free catch record"
    elif (al_num_eq(e, 0) and (not al_eq(xav_fpm_tc_kind(fpm, src), sym("ctop")))):
        return "catch record prev link is not the catch chain top"
    elif (al_num_eq(e, 8) and (not al_num_eq(src, 5))):
        return "catch record saved rbp is not rbp"
    elif (al_num_eq(e, 16) and (not al_num_eq(src, 4))):
        return "catch record saved rsp is not rsp"
    elif (al_num_eq(e, 24) and (not al_truthy(hlbl_p))):
        return "catch record handler is not a local code label"
    elif (not (al_num_eq(e, 0) or al_num_eq(e, 8) or al_num_eq(e, 16) or al_num_eq(e, 24))):
        return "malformed write into the free catch record"
    elif (not al_eq(al_map_get_or(fpm, 34, None), sym("cbound"))):
        return "catch record slot not proven inside the catch-record stack (missing catch depth check)"
    else:
        return ""

# Install check for gs:[208] := the free 'cslot: "" when all four h.catch.enter fields of this record were written
# since gs:[208] last changed (fpm key 33, xav-amir-cslot-fill-step) and its saved rsp is the rsp at the lea-rip of
# its handler; else why not, since an unwind would restore a stale rbp/rsp/handler or an rsp the handler was not
# materialized for.
def xav_amir_cslot_install_err(fpm: XaiFpMap) -> str:
    fs = al_map_get_or(fpm, 33, None)
    if (not (pairp(fs) and al_equal(nth(0, fs), 15))):
        return "catch record installed before its four h.catch.enter fields were written"
    elif (not al_equal(nth(1, fs), nth(2, fs))):
        return "catch record saved rsp differs from the rsp of its handler's catch edge"
    else:
        return ""

# Fill state of the free catch record after `ins` (fpm key 33, `(mask saved-rsp handler-rsp handler-label)`), from the
# state `fpm` before it into `fpm1`: a `mov` through a 'cslot base (already checked by xav-amir-cslot-write-err)
# records the h.catch.enter field it filled (bit 1 prev link, 2 rbp, 4 rsp, 8 handler), the rsp it saved, and for the
# handler the rsp at its lea-rip and its local label (the 4th and 3rd elements of the synthetic lea-rip `prev-ins`,
# xav-amir-lrip-prev), which xav-amir-cstack-step pushes on the catch stack at the install.
def xav_amir_cslot_fill_step(ins: list[Any], prev_ins, rsp: int, fpm: XaiFpMap, fpm1: XaiFpMap) -> XaiFpMap:
    p = (xav_fpm_tc_prov(fpm, nth(1, ins)) if al_num_eq(head(ins), 3) else None)
    disp = nth(2, ins)
    if (not (pairp(p) and
        al_eq(head(p), sym("cslot")) and
        numberp(tail(p)) and
        numberp(disp) and
        (disp >= -1000000000) and
        (disp <= 1000000000))):
        return fpm1
    else:
        e = al_wrap((tail(p) + disp))
        old = al_map_get_or(fpm, 33, None)
        fs = (old if pairp(old) else [0, None, None, None])
        mask = nth(0, fs)
        if al_num_eq(e, 0):
            return map_put(fpm1, 33, [(mask | 1), nth(1, fs), nth(2, fs), nth(3, fs)])
        elif al_num_eq(e, 8):
            return map_put(fpm1, 33, [(mask | 2), nth(1, fs), nth(2, fs), nth(3, fs)])
        elif al_num_eq(e, 16):
            return map_put(fpm1, 33, [(mask | 4), rsp, nth(2, fs), nth(3, fs)])
        elif al_num_eq(e, 24):
            return map_put(fpm1, 33, [
                (mask | 8),
                nth(1, fs),
                (nth(3, prev_ins) if (pairp(prev_ins) and (xav_list_len(prev_ins) >= 4)) else rsp),
                (nth(2, prev_ins) if pairp(prev_ins) else None)
            ])
        else:
            return fpm1

# Catch stack after `ins` (fpm key 35: the records this function installed and has not popped, innermost first, each
# `(handler-label . saved-rsp)`), from the state `fpm` before it into `fpm1`: gs:[208] := the free 'cslot (its install
# check passed) pushes the record, gs:[208] := 'cprev pops the innermost one (xav-amir-implicit-mem-err refuses a pop
# of a record this function did not install). Every verified function returns or tail-jumps with an empty catch stack,
# so a call leaves gs:[208] as it was and an unwind into a handler of this function comes only from its own throw
# points (xav-amir-throw-edge).
def xav_amir_cstack_step(ins: list[Any], fpm: XaiFpMap, fpm1: XaiFpMap) -> XaiFpMap:
    if (not (al_num_eq(head(ins), 71) and al_equal(nth(1, ins), 208))):
        return fpm1
    else:
        kind = xav_fpm_tc_kind(fpm, nth(2, ins))
        cs = al_map_get_or(fpm, 35, None)
        if al_eq(kind, sym("cslot")):
            fs = al_map_get_or(fpm, 33, None)
            return map_put(fpm1, 35, cons(cons(nth(3, fs), nth(1, fs)), cs))
        elif (al_eq(kind, sym("cprev")) and pairp(cs)):
            if pairp(tail(cs)):
                return map_put(fpm1, 35, tail(cs))
            elif (35 in fpm1):
                return map_del(fpm1, 35)
            else:
                return fpm1
        else:
            return fpm1

# True when mov-mr `ins` stores the register that `prev-ins` (the same-block lea-rip provenance, xav-amir-lrip-prev)
# just loaded with the address of a non-entry local block label: the only handler a catch record may name (the entry
# block is entered only by calls and tail transfers, so it gets no handler registration edge, xav-amir-exec-blk).
def xav_amir_hlbl_p(ins: list[Any], prev_ins, l2b: XaiStrIntMap) -> bool:
    return (
        (
            (
                (
                    (
                        (lambda k: (al_bool((k in l2b)) and al_bool((l2b.get(k) > 0))))(xav_lbl_key(nth(2, prev_ins)))
                        if (stringp(nth(2, prev_ins)) or numberp(nth(2, prev_ins)))
                        else None
                    )
                    if al_equal(nth(1, prev_ins), nth(3, ins))
                    else None
                )
                if al_eq(head(prev_ins), 15)
                else None
            )
            if pairp(prev_ins)
            else None
        )
        if al_num_eq(head(ins), 3)
        else None
    )

# Direct `gs:` store check (op 71/150) at an offset outside gs:[0..8) and the catch chain gs:[201..216), which
# xav-amir-implicit-mem-err checks first: "" or why it is refused (either catch-record stack, bytes outside the TC
# block, or any word outside xav-tc-writable-p).
def xav_amir_gs_store_err(ins: list[Any]) -> str:
    off = nth(1, ins)
    if (not numberp(off)):
        return "direct gs: write at a non-constant offset"
    elif al_truthy(xav_tc_catch_stack_overlap_p(off, 8)):
        return "forbidden direct gs: write into the catch-record stack"
    elif ((off < 0) or (al_wrap((off + 8)) > 131072)):
        return "direct gs: write outside the 128 KiB thread-context block"
    elif al_truthy(xav_tc_writable_p(ins, off, 8)):
        return ""
    elif al_truthy(xav_tc_argc_overlap_p(off, 8)):
        return "extra-argc gs:[200] set to anything but an immediate count in 0..1024"
    else:
        return ("forbidden direct gs: write to private thread-context slot gs:[" + str(off) + "]")

# Memory written behind the frame checks' back: a frame or thread-context address, or a local code label or jump-table
# address (fpm key 36), handed to an instruction that copies or writes through it on its own (`rep movs` via rsi and
# rdi; `syscall` via the pointer arguments rdi, rsi, rdx, r10, r8 and r9), an exact label address (fpm key 37) as a
# `rep movs` pointer (the destination rdi or the source rsi) or a `syscall` argument (whose result the kernel may set
# to it, unmarked), and direct `gs:` stores (op 71/150),
# checked like stores through 'tcb: never the thread-context self-pointer `gs:[0]`, a catch chain `gs:[208]` written
# unaligned or set to anything but a catch record ('cprev popping a record this function installed, or a 'cslot
# record whose four fields are written and consistent, xav-amir-cslot-install-err; never 0, which would drop the
# callers' records), which would turn the catch-record save of rbp/rsp into a store anywhere, and no other word
# outside xav-tc-writable-p (xav-amir-gs-store-err). "", or why.
def xav_amir_implicit_mem_err(ins: list[Any], fpm: XaiFpMap) -> str:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55):
        if (not al_num_eq((xav_fp_mask(fpm) & 192), 0)):
            return "rep movs through a frame-derived rsi/rdi"
        elif al_truthy(xav_tc_any_p(fpm, 192, 0)):
            return "rep movs through a thread-context rsi/rdi"
        elif ((al_len(fpm) > 0) and (not al_num_eq((al_map_get_or(fpm, 36, 0) & 192), 0))):
            return "rep movs through a local code label or jump-table rsi/rdi"
        elif ((al_len(fpm) > 0) and (not al_num_eq((al_map_get_or(fpm, 37, 0) & 128), 0))):
            return "rep movs writes through a rip-relative label address in rdi"
        elif ((al_len(fpm) > 0) and (not al_num_eq((al_map_get_or(fpm, 37, 0) & 64), 0))):
            return "rep movs reads through a rip-relative label address in rsi"
        else:
            return ""
    elif al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        if (not al_num_eq((xav_fp_mask(fpm) & 128), 0)):
            return "rep stos through a frame-derived rdi"
        elif al_truthy(xav_tc_any_p(fpm, 128, 0)):
            return "rep stos through a thread-context rdi"
        elif ((al_len(fpm) > 0) and (not al_num_eq((al_map_get_or(fpm, 36, 0) & 128), 0))):
            return "rep stos through a local code label or jump-table rdi"
        elif ((al_len(fpm) > 0) and (not al_num_eq((al_map_get_or(fpm, 37, 0) & 128), 0))):
            return "rep stos writes through a rip-relative label address in rdi"
        else:
            return ""
    elif al_equal(__xar_case_k, 53):
        if (not al_num_eq((xav_fp_mask(fpm) & 1988), 0)):
            return "frame-derived address passed to syscall"
        elif al_truthy(xav_tc_any_p(fpm, 1988, 0)):
            return "thread-context address passed to syscall"
        elif ((al_len(fpm) > 0) and (not al_num_eq((al_map_get_or(fpm, 36, 0) & 1988), 0))):
            return "local code label passed to syscall"
        elif ((al_len(fpm) > 0) and (not al_num_eq((al_map_get_or(fpm, 37, 0) & 1988), 0))):
            return "rip-relative label address passed to syscall"
        else:
            return ""
    elif al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 150):
        off = xav_i1(ins)
        if (numberp(off) and (off > -8) and (off < 8)):
            return "forbidden write to thread-context base gs:[0]"
        elif (al_num_eq(op, 71) and
            numberp(off) and
            (off > 200) and
            (off < 216) and
            ((not al_equal(off, 208)) or
                ((not al_eq(xav_fpm_tc_kind(fpm, xav_i2(ins)), sym("cslot"))) and
                    (not al_eq(xav_fpm_tc_kind(fpm, xav_i2(ins)), sym("cprev")))))):
            return "catch chain gs:[208] set to a value that is not a catch record"
        elif (al_num_eq(op, 150) and numberp(off) and (off > 200) and (off < 216)):
            return "catch chain gs:[208] cleared or set to a value that is not a catch record"
        elif (al_num_eq(op, 71) and
            al_equal(off, 208) and
            al_eq(xav_fpm_tc_kind(fpm, xav_i2(ins)), sym("cslot"))):
            return xav_amir_cslot_install_err(fpm)
        elif (al_num_eq(op, 71) and al_equal(off, 208) and (al_map_get_or(fpm, 35, None) is None)):
            return "catch chain gs:[208] popped below the catch records this function installed"
        elif al_equal(off, 208):
            return ""
        else:
            return xav_amir_gs_store_err(ins)
    else:
        return ""

# Running-count frames: return the rbp-relative offset if `ins` computes an address inside an uncounted GC slot
# `[-8*(meta-ngc+1) .. gc-lo)` in a non-rbp/rsp GPR via `lea` (14), `add` (11), `sub` (12), `mov` (1), or `cmovcc` (76).
# local
def xav_amir_uncounted_gc_addr_off(ins: list[Any], rsp: int, framed: bool, fpm: XaiFpMap, meta_ngc: int, gc_lo: int) -> int | None:
    op = head(ins)
    fea = (lambda __xar_k: ((
        lambda d:
            (
                None
                if (al_num_eq(d, 4) or al_num_eq(d, 5))
                else (
                    lambda be:
                        (xav_fpm_add_off(be, nth(3, ins)) if numberp(be) else None)
                )(xav_fp_base_ea(nth(2, ins), rsp, framed, fpm))
            )
    )(nth(1, ins)) if al_equal(__xar_k, 14) else ((
        lambda d:
            (
                (lambda be: (xav_fpm_add_off(be, nth(2, ins)) if numberp(be) else None))(fpm.get(d))
                if ((not al_num_eq(d, 4)) and (not al_num_eq(d, 5)) and (d in fpm))
                else None
            )
    )(nth(1, ins)) if al_equal(__xar_k, 11) else ((
        lambda d, imm:
            (
                (lambda be: (xav_fpm_add_off(be, al_wrap((0 - imm))) if numberp(be) else None))(fpm.get(d))
                if ((not al_num_eq(d, 4)) and
                    (not al_num_eq(d, 5)) and
                    (d in fpm) and
                    numberp(imm) and
                    (imm >= -1000000000) and
                    (imm <= 1000000000))
                else None
            )
    )(nth(1, ins), nth(2, ins)) if al_equal(__xar_k, 12) else ((
        lambda d:
            (
                None
                if (al_num_eq(d, 4) or al_num_eq(d, 5))
                else xav_fp_base_ea(nth(2, ins), rsp, framed, fpm)
            )
    )(nth(1, ins)) if al_equal(__xar_k, 1) else ((
        lambda d:
            (
                None
                if (al_num_eq(d, 4) or al_num_eq(d, 5))
                else xav_fp_base_ea(nth(3, ins), rsp, framed, fpm)
            )
    )(nth(2, ins)) if al_equal(__xar_k, 76) else None))))))(op)
    if numberp(fea):
        loff = al_wrap((fea + 8))
        if ((loff >= al_wrap((-8 * al_wrap((meta_ngc + 1))))) and (loff < gc_lo)):
            return loff
        else:
            return None
    else:
        return None

# Running-count frames: return an error suffix (or `""`) if any GPR in `fpm` points into an uncounted GC slot
# `[-8*(meta-ngc+1) .. gc-lo)` (address formed at a higher count and kept across a count-lowering store) or if a
# SysV call-argument register (`rax/rcx/rdx/rsi/rdi/r8/r9`) holds a frame address of unknown offset (`'raw`) while
# uncounted GC slots exist (`nslots < meta-ngc`), blocking ALU/`lea-sib` bypasses of the uncounted GC-slot check.
# local
def xav_amir_fpm_uncounted_gc_err(fpm: XaiFpMap, r: int, nslots: int, meta_ngc: int, gc_lo: int) -> str:
    if ((r >= 16) or al_truthy(xav_fpm_bare_p(fpm))):
        return ""
    elif (r in fpm):
        v = fpm.get(r)
        if numberp(v):
            loff = al_wrap((v + 8))
            if ((loff >= al_wrap((-8 * al_wrap((meta_ngc + 1))))) and (loff < gc_lo)):
                return ("address of GC slot [rbp" + str(loff) + "] escapes outside the counted window (nslots=" + str(nslots) + ")")
            else:
                return xav_amir_fpm_uncounted_gc_err(fpm, al_wrap((r + 1)), nslots, meta_ngc, gc_lo)
        elif (al_eq(v, sym("raw")) and (nslots < meta_ngc) and (not al_num_eq((967 & xav_bit(r)), 0))):
            return ("frame-derived address of unknown offset in " + xav_reg_name(r) + " escapes at GC call outside the counted window (nslots=" + str(nslots) + ")")
        else:
            return xav_amir_fpm_uncounted_gc_err(fpm, al_wrap((r + 1)), nslots, meta_ngc, gc_lo)
    else:
        return xav_amir_fpm_uncounted_gc_err(fpm, al_wrap((r + 1)), nslots, meta_ngc, gc_lo)

# True when a `w`-byte store at `[base+disp]` goes through a 'tcb base into the multi-value words gs:[208..232)
# (mv-count gs:[216], mv-marker gs:[224]), whose proofs (flags 4096/8192/16384) assume only a callee's return set
# them, so the store must forget them like a direct `gs:` store does.
def xav_amir_tcb_mv_write_p(fpm: XaiFpMap, base: int, disp, w: int) -> bool:
    p = xav_fpm_tc_prov(fpm, base)
    return (
        (
            (
                (
                    (
                        (
                            (
                                lambda e:
                                    (al_bool((e < 232)) and al_bool((al_wrap((e + w)) > 208)))
                            )(al_wrap((tail(p) + disp)))
                            if (disp <= 1000000000)
                            else None
                        )
                        if (disp >= -1000000000)
                        else None
                    )
                    if numberp(disp)
                    else None
                )
                if numberp(tail(p))
                else None
            )
            if al_eq(head(p), sym("tcb"))
            else None
        )
        if pairp(p)
        else None
    )

# Provenance state in which `ins` is stepped when it completes a pair whose result never depends on the old value of
# its destination `d`: `setcc d` + `movzx d` (0 or 1), and `bsf`/`bsr d, s` + `cmove d, t` with `s` and `t` both
# distinct from `d` (a zero source, the only case where bsf/bsr keep `d`, takes `t`). `d` then carries only what the
# first instruction derived from `s` ('raw of each kind `s` has), so the destination read of xav-amir-rw-masks taints
# only where the old value can survive; any other instruction is stepped in `fpm` itself.
def xav_amir_pair_fpm(ins: list[Any], prev_ins, fpm: XaiFpMap) -> XaiFpMap:
    op = head(ins)
    if al_truthy(xav_amir_bsx_nz_p(ins, fpm)):
        d = nth(1, ins)
        s = nth(2, ins)
        f0 = xav_fpm_del_mask(fpm, xav_bit(d))
        f1 = (f0 if al_num_eq((xav_fp_mask(fpm) & xav_bit(s)), 0) else map_put(f0, d, sym("raw")))
        if (al_wrap((s + 16)) in fpm):
            return map_put(f1, al_wrap((d + 16)), sym("raw"))
        else:
            return f1
    elif (not pairp(prev_ins)):
        return fpm
    elif (al_num_eq(op, 141) and al_eq(head(prev_ins), 140) and al_equal(nth(2, prev_ins), nth(1, ins))):
        return xav_fpm_del_mask(fpm, xav_bit(nth(1, ins)))
    elif al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins)):
        d = nth(2, ins)
        s = nth(2, prev_ins)
        f0 = xav_fpm_del_mask(fpm, xav_bit(d))
        f1 = (f0 if al_num_eq((xav_fp_mask(fpm) & xav_bit(s)), 0) else map_put(f0, d, sym("raw")))
        if (al_wrap((s + 16)) in fpm):
            return map_put(f1, al_wrap((d + 16)), sym("raw"))
        else:
            return f1
    else:
        return fpm

# `fpm` at an unwind for every GPR of `mask` from `r` up (the caller-saved GPRs a runtime call on the unwind path may
# write): such a register holds either its old value or a runtime one, so one that held a frame or TC pointer becomes
# a pointer of that kind and unknown offset ('raw) rather than untracked (a handler must not receive an rbp copy or the
# TC base laundered), and an untracked one stays untracked.
def xav_fpm_call_clobber(fpm: XaiFpMap, mask: int, r: int) -> XaiFpMap:
    if ((r >= 16) or al_truthy(xav_fpm_bare_p(fpm))):
        return fpm
    elif al_num_eq((mask & xav_bit(r)), 0):
        return xav_fpm_call_clobber(fpm, mask, al_wrap((r + 1)))
    else:
        f1 = (map_put(fpm, r, sym("raw")) if (r in fpm) else fpm)
        f2 = (map_put(f1, al_wrap((r + 16)), sym("raw")) if (al_wrap((r + 16)) in f1) else f1)
        return xav_fpm_call_clobber(f2, mask, al_wrap((r + 1)))

# True when GPR `r` of state `st` may be handed to a catch handler as a catch-return value: no frame or TC provenance,
# no local code label or exact label address (fpm keys 36, 37), no defense-in-depth R2-03 extra address mark (`cd.adr`,
# where all current `cd.adr` producers also leave vk raw: the handler receives it in an unmarked rax, see
# xav-amir-handler-st), no call-clobbered dead value (`cd.dead`), and a value the handler may root (tagged or any),
# never a raw or uninitialized word (a forged word stays forged in the handler, xav-amir-handler-dlv-cfi).
def xav_amir_deliver_ok_p(st: XaiAmirSt, r: int) -> bool:
    fpm = al_at(st, 10)
    cd = al_at(st, 13)
    b = xav_bitm(r)
    k = xav_vk_get(al_at(st, 5), r)
    return (
        (
            al_bool(al_num_eq(((xav_cd_dead(cd) | xav_cd_adr(cd)) & b), 0)) and
            (al_bool(al_num_eq(k, 1)) or al_bool(al_num_eq(k, 3)))
        )
        if al_truthy(al_or(
            xav_fpm_bare_p(fpm),
            lambda: (
                al_bool((not (r in fpm))) and
                (
                    al_bool((not (al_wrap((r + 16)) in fpm))) and
                    al_bool(al_num_eq(((al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0)) & b), 0))
                )
            )
        ))
        else None
    )

# "" or why state `st` may not deliver a `k`-value h.catch-ret: the handler takes rdi (copied into rax) as a tagged
# value with no provenance or code-label mark and, once its multi-value count check passes, rdx, rcx and r8 as the
# 2nd..4th values (xav-amir-handler-st), so each delivered register must pass xav-amir-deliver-ok-p (rt_unwind_return
# delivers rdi alone and clears the multi-value marker).
def xav_amir_deliver_err(st: XaiAmirSt, k: int) -> str:
    r = (7 if (not al_truthy(xav_amir_deliver_ok_p(st, 7))) else (2 if ((k >= 2) and (not al_truthy(xav_amir_deliver_ok_p(st, 2)))) else (1 if ((k >= 3) and (not al_truthy(xav_amir_deliver_ok_p(st, 1)))) else (8 if ((k >= 4) and (not al_truthy(xav_amir_deliver_ok_p(st, 8)))) else -1))))
    if (r < 0):
        return ""
    elif (not al_num_eq(((al_map_get_or(al_at(st, 10), 36, 0) | al_map_get_or(al_at(st, 10), 37, 0)) & xav_bitm(r)), 0)):
        return ("catch-return value " + xav_reg_name(r) + " is a local code label or label address")
    elif (not al_num_eq((xav_cd_dead(al_at(st, 13)) & xav_bitm(r)), 0)):
        return ("catch-return value " + xav_reg_name(r) + " is a call-clobbered dead register")
    else:
        return ("catch-return value " + xav_reg_name(r) + " is a frame or thread-context pointer or a raw word")

# Clear the GPR bits of `mask` from the local-code-label and exact-label-address register masks (fpm keys 36 and 37),
# removing a key when it becomes zero.
# local
def xav_amir_llbl_clr(fpm: XaiFpMap, mask: int) -> XaiFpMap:
    if al_truthy(xav_fpm_bare_p(fpm)):
        return fpm
    else:
        keep = ((mask ^ 65535) & 65535)
        m0 = al_map_get_or(fpm, 36, 0)
        e0 = al_map_get_or(fpm, 37, 0)
        m1 = (m0 & keep)
        e1 = (e0 & keep)
        f1 = (fpm if al_num_eq(m0, m1) else (map_del(fpm, 36) if al_num_eq(m1, 0) else map_put(fpm, 36, m1)))
        if al_num_eq(e0, e1):
            return f1
        elif al_num_eq(e1, 0):
            return map_del(f1, 37)
        else:
            return map_put(f1, 37, e1)

# True when GPR `r` holds a local code label or a pointer into a jump table or a local label (fpm key 36): such a
# register may not reach an indirect transfer, be stored, or serve as a load or store address (xav-amir-llbl-step).
# local
def xav_amir_llbl_reg_p(fpm: XaiFpMap, r) -> bool:
    return (
        al_bool((al_len(fpm) > 0)) and
        (
            numberp(r) and
            (
                al_bool((r >= 0)) and
                (al_bool((r < 16)) and al_bool((not al_num_eq((al_map_get_or(fpm, 36, 0) & xav_bitm(r)), 0))))
            )
        )
    )

# True when GPR `r` may hold the exact address of a rip-relative label (fpm key 37): user code never reads or writes
# through one (xav-amir-step-inst; AIR MIR reads a static object only through its tagged pointer), so no runtime
# `.data`/`.bss` word, static object header or code byte is a user load or store target.
# local
def xav_amir_elbl_reg_p(fpm: XaiFpMap, r) -> bool:
    return (
        al_bool((al_len(fpm) > 0)) and
        (
            numberp(r) and
            (
                al_bool((r >= 0)) and
                (al_bool((r < 16)) and al_bool((not al_num_eq((al_map_get_or(fpm, 37, 0) & xav_bitm(r)), 0))))
            )
        )
    )

# True when the rip-relative label `lbl` names a non-entry local block label (`l2b[lbl] > 0`, e.g. a catch handler)
# or a jump table (`xjtbl_*`, bare or behind an XAO object prefix such as `std_xjtbl_1` (xav-amir-user-ns-p), whose
# words are local block labels of the function that dispatches through it, and the legacy `.Lctbl_*` case tables,
# which AIR MIR never emits), so its address and every word read through it count as local code labels (fpm key 36).
# local
def xav_amir_code_ref_p(lbl, l2b: XaiStrIntMap) -> bool:
    if (not (stringp(lbl) or numberp(lbl))):
        return None
    elif (stringp(lbl) and
        (al_truthy(xav_amir_user_ns_p(lbl, "xjtbl_")) or al_truthy(xav_str_contains_p(lbl, ".Lctbl_")))):
        return True
    else:
        k = xav_lbl_key(lbl)
        return (al_bool((k in l2b)) and al_bool((l2b.get(k) > 0)))

# Runtime trampolines that transfer control to a code address passed in a register (`rt_tail_guard`: r11, the target
# it jumps or calls after the epilogue; `rt_clone_thread`, `rt_jit_invoke_tramp` and the PAL thread wrappers around
# rt_clone_thread / pthread_create, `rt_pal_spawn_thread` and every `rt_pal_thread_spawn*` routine
# (rt_pal_thread_spawn, rt_pal_thread_spawn_tc, rt_pal_thread_spawn_tc_opts, which rt_pal_thread_spawn_tc tail-calls,
# and rt_pal_thread_spawn_tc_lib, each taking its entry first): rdi, the entry they run; `rt_alloc_clo`: rdi, the code
# pointer of the closure it returns, which rt_call_clo jumps to and which reloads unmarked from the closure), or -1: a
# direct call or jump to one is an indirect transfer through that register (xav-amir-step-inst), and none of them may
# be materialized (xav-amir-forbid-lrip-p).
# local
def xav_amir_tramp_target_reg(lbl) -> int:
    if (not stringp(lbl)):
        return -1
    elif al_equal(lbl, "rt_tail_guard"):
        return 11
    elif (al_equal(lbl, "rt_clone_thread") or
        al_equal(lbl, "rt_jit_invoke_tramp") or
        al_equal(lbl, "rt_pal_spawn_thread") or
        al_truthy(xav_str_starts_with_p(lbl, "rt_pal_thread_spawn")) or
        al_equal(lbl, "rt_alloc_clo")):
        return 7
    else:
        return -1

# True when the TC bytes `[off, off+w)` lie inside one word that never holds a code address, so a load of them may
# leave fpm key 36 clear: the plain-data words (xav-tc-clean-p), the TC self pointer gs:[0], the catch chain
# gs:[208], the multi-value marker gs:[224] (a stack address) and the stack limit gs:[504]. Every other word may: the
# xa-try / sandbox unwind rip gs:[360] (rt_try_catch or rt_sb_catch), the actor catch hook gs:[63392]
# (rt_w2p_actor_catch or rt_acr_actor_catch), the handlers of both catch-record stacks, and any word not audited.
# local
def xav_tc_code_free_p(off: int, w: int) -> bool:
    end = al_wrap((off + w))
    return al_or(
        xav_tc_clean_p(off, w),
        lambda: (
            (al_bool((off >= 0)) and al_bool((end <= 8))) or
            (
                (al_bool((off >= 208)) and al_bool((end <= 216))) or
                (
                    (al_bool((off >= 224)) and al_bool((end <= 232))) or
                    (al_bool((off >= 504)) and al_bool((end <= 512)))
                )
            )
        )
    )

# True when loading `w` bytes at `[base+disp]` through TC provenance `p` may read a code address: any byte outside
# `[0..24)` of a catch record (its handler word `[24..32)`, and the neighbouring records of the contiguous
# catch-record stack, e.g. `[cslot-8]` is `[ctop+24]` and `[ctop-8]` the previous record's handler), any TC word
# outside xav-tc-code-free-p through the TC base, and an unknown TC base, kind or offset.
# local
def xav_tc_handler_load_p(p, disp, w: int) -> bool:
    if (p is None):
        return None
    elif ((not pairp(p)) or
        (not numberp(tail(p))) or
        (not (numberp(disp) and (disp >= -1000000000) and (disp <= 1000000000)))):
        return True
    else:
        e = al_wrap((tail(p) + disp))
        if al_eq(head(p), sym("tcb")):
            return al_bool((not al_truthy(xav_tc_code_free_p(e, w))))
        else:
            return (al_bool((e < 0)) or al_bool((al_wrap((e + w)) > 24)))

# True when the direct `gs:` load `(70 d off)` may read a code address (fpm key 36): an offset that is not an i32
# constant or a word outside xav-tc-code-free-p.
# local
def xav_tc_gs_code_load_p(off) -> bool:
    return al_bool((not (numberp(off) and
        (off >= -2147483648) and
        (off <= 2147483647) and
        al_truthy(xav_tc_code_free_p(off, 8)))))

# Advance the internal-local-label register mask (fpm key 36) across one non-call instruction: a rip-relative `lea` or
# `mov` (15/16) of a non-entry local block label or a jump table (xav-amir-code-ref-p) or a `lea` of a static data
# object (xav-amir-static-obj-lbl-p), a load that may read a code address from the thread context (a catch-record
# handler or neighbouring record, xav-tc-handler-load-p, or a direct `gs:` word outside xav-tc-code-free-p), any GPR
# load (plain, partial or indexed) whose base or index is itself marked (a word of a jump table, of a local label or
# of an untagged static object), and arithmetic on an exact label address (fpm key 37, below) set bit `d`;
# copies/ALU propagate any read bit into `wmask`, constants/clean loads/zeroing idioms clear `wmask`, and the
# static-object tag right after a static object's `lea` (xav-static-data-tag-p via the synthetic lea-rip `prev-ins`)
# makes an ordinary value. Key 37 marks a register that may hold the exact address of a rip-relative `lea` label that
# is not itself marked (a function entry, or rt_b_apply / rt_b_funcall for rt_tail_guard): copies and `cmovcc` keep
# it, and every other computation from it marks its result with key 36 instead, so `entry + offset` never reaches an
# indirect transfer. No XMM register ever holds a marked word: xav-amir-step-inst rejects an XMM load of a handler
# word or through a marked base, and xav-amir-llbl-escape-err a GPR-to-XMM move of a marked GPR.
# local
def xav_amir_llbl_step(ins: list[Any], prev_ins, fpm: XaiFpMap, fpm1: XaiFpMap, l2b: XaiStrIntMap, rmask: int, wmask: int, code_lbls: XaiStrSet) -> XaiFpMap:
    op = head(ins)
    m0 = al_map_get_or(fpm, 36, 0)
    m1 = ((
        lambda b:
            (
                (m0 | b)
                if (al_truthy(xav_amir_code_ref_p(nth(2, ins), l2b)) or
                    (al_num_eq(op, 15) and al_truthy(xav_amir_static_obj_lbl_p(nth(2, ins), code_lbls))))
                else (m0 & ((b ^ 65535) & 65535))
            )
    )(xav_bit(nth(1, ins))) if (al_num_eq(op, 15) or al_num_eq(op, 16)) else ((
        lambda b:
            ((m0 | b) if al_truthy(xav_tc_gs_code_load_p(nth(2, ins))) else (m0 & ((b ^ 65535) & 65535)))
    )(xav_bit(nth(1, ins))) if al_num_eq(op, 70) else ((
        lambda b, w:
            (
                (m0 | b)
                if (al_truthy(xav_amir_llbl_reg_p(fpm, nth(2, ins))) or
                    al_truthy(xav_tc_handler_load_p(xav_fpm_tc_prov(fpm, nth(2, ins)), nth(3, ins), w)))
                else (m0 & ((b ^ 65535) & 65535))
            )
    )(xav_bit(nth(1, ins)), (lambda __xar_k: (1 if al_equal(__xar_k, 38) else (2 if al_equal(__xar_k, 143) or al_equal(__xar_k, 245) else (4 if al_equal(__xar_k, 135) else 8))))(op)) if (al_num_eq(op, 2) or
        al_num_eq(op, 38) or
        al_num_eq(op, 135) or
        al_num_eq(op, 143) or
        al_num_eq(op, 245)) else ((
        lambda b:
            (
                (m0 | b)
                if (al_truthy(xav_amir_llbl_reg_p(fpm, nth(2, ins))) or
                    (not (xav_fpm_tc_prov(fpm, nth(2, ins)) is None)))
                else (m0 & ((b ^ 65535) & 65535))
            )
    )(xav_bit(nth(1, ins))) if al_num_eq(op, 261) else ((
        lambda b:
            (
                (m0 | b)
                if (al_truthy(xav_amir_llbl_reg_p(fpm, nth(2, ins))) or
                    al_truthy(xav_amir_llbl_reg_p(fpm, nth(3, ins))) or
                    (not (xav_fpm_tc_prov(fpm, nth(2, ins)) is None)) or
                    (not (xav_fpm_tc_prov(fpm, nth(3, ins)) is None)))
                else (m0 & ((b ^ 65535) & 65535))
            )
    )(xav_bit(nth(1, ins))) if (al_num_eq(op, 40) or
        al_num_eq(op, 42) or
        al_num_eq(op, 44) or
        al_num_eq(op, 187) or
        al_num_eq(op, 120) or
        al_num_eq(op, 246) or
        al_num_eq(op, 247)) else (((m0 & ((2051 ^ 65535) & 65535)) | 2) if al_num_eq(op, 53) else (m0 if (al_num_eq(m0, 0) or al_num_eq(wmask, 0)) else (m0 if (al_num_eq(op, 9) or al_num_eq(op, 59)) else ((m0 & ((wmask ^ 65535) & 65535)) if (al_num_eq(op, 4) or
        al_num_eq(op, 80) or
        al_num_eq(op, 93) or
        al_num_eq(op, 260) or
        al_num_eq(op, 271) or
        al_num_eq(op, 272) or
        al_truthy(xav_amir_setcc_zext_p(ins, prev_ins)) or
        ((al_num_eq(op, 24) or al_num_eq(op, 27) or al_num_eq(op, 163)) and
            al_equal(nth(1, ins), nth(2, ins)))) else ((m0 & ((wmask ^ 65535) & 65535)) if ((al_num_eq(op, 11) and
            al_truthy(xav_amir_static_tag_p(prev_ins, nth(1, ins), nth(2, ins), code_lbls))) or
        (al_num_eq(op, 14) and
            al_truthy(xav_amir_static_tag_p(prev_ins, nth(2, ins), nth(3, ins), code_lbls)))) else ((
        lambda b:
            ((m0 & ((b ^ 65535) & 65535)) if al_num_eq((m0 & xav_bit(nth(2, ins))), 0) else (m0 | b))
    )(xav_bit(nth(1, ins))) if al_num_eq(op, 1) else ((
        lambda b, s:
            ((m0 & ((b ^ 65535) & 65535)) if al_num_eq((m0 & xav_bit(s)), 0) else (m0 | b))
    )(xav_bit(nth(1, ins)), nth(2, ins)) if al_truthy(xav_amir_bsx_nz_p(ins, fpm)) else ((
        lambda b, s, treg:
            (
                (m0 & ((b ^ 65535) & 65535))
                if al_num_eq((m0 & (xav_bit(s) | xav_bit(treg))), 0)
                else (m0 | b)
            )
    )(xav_bit(nth(2, ins)), nth(2, prev_ins), nth(3, ins)) if al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins)) else ((
        lambda d, s:
            (
                (m0 | xav_bit(d))
                if ((not al_num_eq((m0 & xav_bit(d)), 0)) or (not al_num_eq((m0 & xav_bit(s)), 0)))
                else m0
            )
    )(nth(2, ins), nth(3, ins)) if al_num_eq(op, 76) else ((m0 | wmask) if (not al_num_eq((rmask & m0), 0)) else (m0 & ((wmask ^ 65535) & 65535)))))))))))))))))
    e0 = al_map_get_or(fpm, 37, 0)
    e1, pm = xav_amir_elbl_step(ins, prev_ins, e0, rmask, wmask, l2b, code_lbls, xav_amir_bsx_nz_p(ins, fpm))
    m2 = (m1 | pm)
    e2 = (e1 & ((m2 ^ 65535) & 65535))
    f1 = ((map_del(fpm1, 36) if (36 in fpm1) else fpm1) if al_num_eq(m2, 0) else map_put(fpm1, 36, m2))
    if al_num_eq(e2, 0):
        if (37 in f1):
            return map_del(f1, 37)
        else:
            return f1
    else:
        return map_put(f1, 37, e2)

# True when `ins` is `movzx-rb r` (141) right after `setcc cc, r` (140) in the same block: r becomes the flag value
# 0 or 1 whatever it held before, so no local code label or exact label address mark survives in it.
def xav_amir_setcc_zext_p(ins: list[Any], prev_ins) -> bool:
    return (
        al_bool(al_num_eq(head(ins), 141)) and
        (pairp(prev_ins) and (al_eq(head(prev_ins), 140) and al_equal(nth(2, prev_ins), nth(1, ins))))
    )

# True when `ins` is `cmove d, t` (76 "e") right after `bsf`/`bsr d, s` (78 / 139) `prev-ins` with `s` and `t` both
# distinct from `d`: a zero source, the only case where bsf/bsr keep `d`, sets ZF and the cmove then takes `t`, so the
# pair reads `s` and `t` and fully defines `d` (the clz/ctz lowering, any allocatable `d` including r10). `cmovne`,
# `s == d` (bsf/bsr then read `d` as its source) and `t == d` all let the old `d` survive.
def xav_amir_bsx_cmove_p(ins: list[Any], prev_ins) -> bool:
    return (
        al_bool(al_num_eq(head(ins), 76)) and
        (
            al_equal(nth(1, ins), "e") and
            (
                pairp(prev_ins) and
                (
                    (al_eq(head(prev_ins), 78) or al_eq(head(prev_ins), 139)) and
                    (
                        al_equal(nth(1, prev_ins), nth(2, ins)) and
                        (
                            al_bool((not al_equal(nth(2, prev_ins), nth(1, prev_ins)))) and
                            al_bool((not al_equal(nth(3, ins), nth(2, ins))))
                        )
                    )
                )
            )
        )
    )

# True when `ins` reads GPRs only as memory addresses or leaves its written GPRs independent of their values (loads
# of every width, xadd / xchg, which load their register from memory, pop, syscall): such a read of an exact label
# address (fpm key 37) computes no code address in a register (a load or store through one is rejected outright,
# xav-amir-step-inst, and a word stored or modified in memory is untracked, docs/internals.md). Never `rep movs`
# (54/55), which leaves `rsi + n*rcx` and `rdi + n*rcx` in rsi and rdi (the
# marked address itself with rcx = 0, touching no memory), so a marked rcx, rsi or rdi marks all three key 36, nor
# `lock cmpxchg` (74), which keeps rax when the memory word equals it (xav-amir-elbl-step keeps rax's own mark).
# local
def xav_amir_addr_read_op_p(op: int) -> bool:
    return (
        al_bool(al_num_eq(op, 2)) or
        (
            al_bool(al_num_eq(op, 16)) or
            (
                al_bool(al_num_eq(op, 19)) or
                (
                    al_bool(al_num_eq(op, 38)) or
                    (
                        al_bool(al_num_eq(op, 40)) or
                        (
                            al_bool(al_num_eq(op, 42)) or
                            (
                                al_bool(al_num_eq(op, 44)) or
                                (
                                    al_bool(al_num_eq(op, 187)) or
                                    (
                                        al_bool(al_num_eq(op, 53)) or
                                        (
                                            al_bool(al_num_eq(op, 70)) or
                                            (
                                                al_bool(al_num_eq(op, 72)) or
                                                (
                                                    al_bool(al_num_eq(op, 73)) or
                                                    (
                                                        al_bool(al_num_eq(op, 120)) or
                                                        (
                                                            al_bool(al_num_eq(op, 135)) or
                                                            (
                                                                al_bool(al_num_eq(op, 143)) or
                                                                (
                                                                    al_bool(al_num_eq(op, 245)) or
                                                                    (al_bool(al_num_eq(op, 246)) or (al_bool(al_num_eq(op, 247)) or al_bool(al_num_eq(op, 261))))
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

# True when `prev-ins` (the synthetic same-block lea-rip of xav-amir-lrip-prev) shows register `r` still holding the
# raw address of a static .rodata object that `tag` tags (xav-static-data-tag-p): the only arithmetic AIR code does on
# a rip-relative label address, which turns the object's raw address (fpm key 36, xav-amir-static-obj-lbl-p) into a
# value.
# local
def xav_amir_static_tag_p(prev_ins, r: int, tag, code_lbls: XaiStrSet) -> bool:
    return (
        (
            (
                (
                    (
                        (xav_static_data_tag_p(nth(2, prev_ins), tag, code_lbls) if (tag <= 7) else None)
                        if (tag >= 1)
                        else None
                    )
                    if numberp(tag)
                    else None
                )
                if al_equal(nth(1, prev_ins), r)
                else None
            )
            if al_eq(head(prev_ins), 15)
            else None
        )
        if pairp(prev_ins)
        else None
    )

# Exact-label-address mask (fpm key 37) after `ins` from `e0`, with the GPRs whose result must be marked a local code
# label (key 36) instead: (values e1 promoted). A rip-relative `lea` of a label that is neither a local code label nor
# a static data object (both key 36, xav-amir-llbl-step) sets its register, `mov`, `cmovcc` and `lea r, [s+0]` copy
# the bit, `lock cmpxchg` keeps rax's own bit (rax is unchanged when the memory word equals it, else that untracked
# word), every write that does not compute from a marked register clears it, and every other computation from a marked
# register (add/sub of any immediate, `lea` with a displacement, reg-reg ALU, partial moves, shifts, lea-sib,
# `rep movs`, ...) promotes its written GPRs to key 36.
# local
def xav_amir_elbl_step(ins: list[Any], prev_ins, e0: int, rmask: int, wmask: int, l2b: XaiStrIntMap, code_lbls: XaiStrSet, nz_bsx_p: bool):
    op = head(ins)
    notw = ((wmask ^ 65535) & 65535)
    if al_num_eq(op, 15):
        b = xav_bit(nth(1, ins))
        if (al_truthy(xav_amir_code_ref_p(nth(2, ins), l2b)) or
            al_truthy(xav_amir_static_obj_lbl_p(nth(2, ins), code_lbls))):
            return ((e0 & ((b ^ 65535) & 65535)), 0)
        else:
            return (((e0 & ((b ^ 65535) & 65535)) | b), 0)
    elif al_num_eq(e0, 0):
        return (0, 0)
    elif al_num_eq(op, 74):
        return (e0, 0)
    elif al_truthy(xav_amir_setcc_zext_p(ins, prev_ins)):
        return ((e0 & notw), 0)
    elif al_num_eq(op, 1):
        b = xav_bit(nth(1, ins))
        e1 = (e0 & notw)
        return ((e1 if al_num_eq((e0 & xav_bit(nth(2, ins))), 0) else (e1 | b)), 0)
    elif al_truthy(nz_bsx_p):
        b = xav_bit(nth(1, ins))
        s = nth(2, ins)
        e1 = (e0 & notw)
        return (e1, (0 if al_num_eq((e0 & xav_bit(s)), 0) else b))
    elif al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins)):
        b = xav_bit(nth(2, ins))
        s = nth(2, prev_ins)
        treg = nth(3, ins)
        e1 = (e0 & notw)
        s_e = al_bool((not al_num_eq((e0 & xav_bit(s)), 0)))
        t_e = al_bool((not al_num_eq((e0 & xav_bit(treg)), 0)))
        return (((e1 | b) if al_truthy(t_e) else e1), (b if al_truthy(s_e) else 0))
    elif al_num_eq(op, 76):
        b = xav_bit(nth(2, ins))
        return ((e0 if al_num_eq((e0 & (b | xav_bit(nth(3, ins)))), 0) else (e0 | b)), 0)
    elif (al_num_eq(op, 14) and (not al_num_eq((e0 & xav_bit(nth(2, ins))), 0))):
        b = xav_bit(nth(1, ins))
        e1 = (e0 & notw)
        if al_equal(nth(3, ins), 0):
            return ((e1 | b), 0)
        else:
            return (e1, b)
    elif ((al_num_eq(op, 11) or al_num_eq(op, 12)) and (not al_num_eq((e0 & xav_bit(nth(1, ins))), 0))):
        if al_equal(nth(2, ins), 0):
            return (e0, 0)
        else:
            return ((e0 & notw), xav_bit(nth(1, ins)))
    elif (al_num_eq(wmask, 0) or al_num_eq((rmask & e0), 0) or al_truthy(xav_amir_addr_read_op_p(op))):
        return ((e0 & notw), 0)
    else:
        return ((e0 & notw), wmask)

# Local-code-label escape check: "", or why `ins` copies a local code label (fpm key 36) out of the register file
# outside the h.catch.enter handler slot `[cslot+24]`, preventing spill-and-reload indirect jumps to local labels.
# local
def xav_amir_llbl_escape_err(ins: list[Any], prev_ins, fpm: XaiFpMap, l2b: XaiStrIntMap) -> str:
    if al_truthy(xav_fpm_bare_p(fpm)):
        return ""
    else:
        src = xav_amir_escape_src(ins)
        m0 = al_map_get_or(fpm, 36, 0)
        if ((src < 0) or al_num_eq((m0 & xav_bitm(src)), 0)):
            return ""
        elif (al_num_eq(head(ins), 3) and
            al_eq(xav_fpm_tc_kind(fpm, xav_i1(ins)), sym("cslot")) and
            al_equal(xav_i2(ins), 24) and
            al_truthy(xav_amir_hlbl_p(ins, prev_ins, l2b))):
            return ""
        else:
            return "local code label escapes register file outside h.catch.enter handler slot"

# Exact-label-address escape check: "", or why `ins` copies an exact label address (fpm key 37) where the verifier
# would lose its mark although it tracks the destination: an XMM register, a frame slot (push, or a store whose base
# is rbp, rsp or a frame copy, `be` non-nil) or a thread-context word (a direct `gs:` store, or a store through a TC
# pointer, `tcbp` non-nil: the multi-value words take any value and reload unmarked from the code-free
# allowlist), from which a reload or round trip could take arithmetic unmarked (MED-1: `entry + offset`), or a global
# (mov-ripr, whose only target, a profiling counter, mov-rrip reloads raw and unmarked). A store to other memory is
# allowed (a closure's code pointer) and reloads untracked, like every word read through an untracked pointer
# (docs/internals.md).
# local
def xav_amir_elbl_escape_err(ins: list[Any], be, tcbp, fpm: XaiFpMap) -> str:
    if al_truthy(xav_fpm_bare_p(fpm)):
        return ""
    else:
        src = xav_amir_escape_src(ins)
        op = head(ins)
        if ((src < 0) or al_num_eq((al_map_get_or(fpm, 37, 0) & xav_bitm(src)), 0)):
            return ""
        elif (al_num_eq(op, 79) or al_num_eq(op, 92) or al_num_eq(op, 259)):
            return "rip-relative label address escapes into an XMM register"
        elif (al_num_eq(op, 18) or (not (be is None))):
            return "rip-relative label address escapes into a frame slot"
        elif (al_num_eq(op, 71) or (not (tcbp is None))):
            return "rip-relative label address escapes into the thread context"
        elif al_num_eq(op, 17):
            return "rip-relative label address escapes into a global"
        else:
            return ""

# Entry state of the handler of the catch record `(label . rsp-h)` on top of this function's catch stack for an unwind
# from throw state `s` (xav-amir-throw-edge): the frame as `s` holds it (slots, GC count, saved roots), rsp and rbp
# restored from the record (rsp-h), the record popped (catch stack `rest`); rax the delivered value (tagged and
# unmarked: both unwind paths copy rdi into rax, and every delivery site refuses an rdi with provenance or an fpm key
# 36/37/56 mark, xav-amir-deliver-err), r9 and r10 the popped record and its prev link (TC pointers of unknown
# offset), r11 the handler address (both unwind paths enter through `jmp r11`, so r11 is a local code label, fpm key
# 36, and the handler can never call or jump back into itself in an unchecked state), rbx/r14/r15 what the thrower
# left (raw, dirty, frame and TC pointers of unknown offset), the other caller-saved GPRs raw with the provenance `s`
# gives them, rcx/rdx/rsi/r8 dead (state slot 13: the unwinder or a throwing callee may leave anything there; the
# multi-value receiver's verified count check revives rdx/rcx/r8, xav-amir-make-edges-fx), and the multi-value
# registers clean for that count check (rt_unwind_return clears the marker; a catch-ret tail checks every value it
# delivers).
def xav_amir_handler_st(s: XaiAmirSt, rsp_h: int, rest: list[Any]) -> XaiAmirSt:
    fc = xav_amir_llbl_clr(xav_fpm_catch_changed(al_at(s, 10)), 1537)
    f0 = map_put(fc, 36, (al_map_get_or(fc, 36, 0) | 2048))
    f1 = xav_fpm_tc_taint_mask(xav_fpm_del_mask(f0, 3585), 1536, 0)
    f2 = xav_fpm_tc_taint_mask(xav_fpm_taint_mask(f1, 49160, 0), 49160, 0)
    f3 = (map_put(f2, 35, rest) if pairp(rest) else (map_del(f2, 35) if (35 in f2) else f2))
    scd = al_at(s, 13)
    hcd0 = xav_cd_pack((326 | (xav_cd_dead(scd) & ((3585 ^ 65535) & 65535))), 0, scd)
    hcd = xav_cd_clr_ptr60(xav_cd_clr_adr(hcd0, 1), 61439)
    return xav_amir_st_cfi(
        xav_amir_mk_st(rsp_h, al_at(s, 1), xav_flag_set(xav_flag_set(xav_flag_clr(al_at(s, 2), 14848), 16384), 448), 4096, 0, xav_vk_set(xav_vk_clobber_mask_loop(al_at(s, 5), 53198, 0), 0, 1), al_at(s, 6), al_at(s, 7), xav_amir_pack_aux(0, 0, 0), (al_at(s, 9) & 4096), f3, {}, 0, hcd),
        4294901758,
        0,
        al_at(s, 16)
    )

# Catch edge of throw point `ins` at index `idx`, stepped from `st` to `nst`: when this function's catch stack (fpm key
# 35, xav-amir-cstack-step) is non-empty, every call (a callee may execute h.catch-ret) and every call, jump or
# conditional jump to a trap label (rt_unwind_return unwinds; the others are fatal, counted all the same) may unwind
# into the handler of the innermost record, which is entered in xav-amir-handler-st of the state after the call (or at
# the trap), with each caller-saved GPR that held a frame or TC pointer before it tainted (the thrower may leave it as
# it was, xav-fpm-call-clobber); the inline catch-ret tail passes its own state as `nst` with `tail-p`. The throw
# point's rsp may not lie above the record's saved rsp, whose frame the call's return address, a callee's frame or
# rt_unwind_return's saves would overwrite, nor may the record's saved rsp lie above the active GC root window
# `-8*(nhi+2)` (running-count HI). Returns (values ok edges err).
def xav_amir_throw_edge(ins: list[Any], st: XaiAmirSt, nst: XaiAmirSt, tail_p: bool, l2b: XaiStrIntMap, fn_name: str, idx: int, edges: XaiEdgeList):
    fpm_st = al_at(st, 10)
    if al_num_eq(al_len(fpm_st), 0):
        return (True, edges, "")
    else:
        cs = al_map_get_or(fpm_st, 35, None)
        if (not pairp(cs)):
            return (True, edges, "")
        else:
            op = head(ins)
            tgt = (xav_i1(ins) if (al_num_eq(op, 9) or al_num_eq(op, 7) or al_num_eq(op, 8)) else (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else None))
            trap = (xav_trap_label_p(tgt) if (not (tgt is None)) else None)
            s = (nst if al_truthy(tail_p) else (None if al_equal(tgt, "rt_x64_wr_slow") else (xav_amir_st_cfi_of(
                xav_amir_mk_st(al_at(nst, 0), al_at(nst, 1), al_at(nst, 2), al_at(nst, 3), al_at(nst, 4), al_at(nst, 5), al_at(nst, 6), al_at(nst, 7), al_at(nst, 8), al_at(nst, 9), xav_fpm_call_clobber(fpm_st, 4039, 0), al_at(nst, 11), al_at(nst, 12), al_at(nst, 13)),
                nst
            ) if (al_truthy(trap) or al_num_eq(op, 9) or al_num_eq(op, 59)) else None)))
            top = head(cs)
            s_ns = (0 if (s is None) else al_at(s, 1))
            s_fl = (0 if (s is None) else al_at(s, 2))
            s_nhi = (xav_hi(s_fl) if (xav_hi(s_fl) > s_ns) else s_ns)
            if (s is None):
                return (True, edges, "")
            elif (al_at(st, 0) > tail(top)):
                return (None, edges, (fn_name + "@" + str(idx) + ": unwind from rsp=" + str(al_at(st, 0)) + " above the saved rsp=" + str(tail(top)) + " of the catch record it targets"))
            elif (al_truthy(xav_flag_pm(s_fl, 1)) and
                al_truthy(xav_flag_pm(s_fl, 2)) and
                (s_nhi > 0) and
                (tail(top) > al_wrap((-8 * al_wrap((s_nhi + 2)))))):
                return (None, edges, (fn_name + "@" + str(idx) + ": unwind to saved rsp=" + str(tail(top)) + " above active GC root slots (nhi=" + str(s_nhi) + ")"))
            elif ((38 in fpm_st) or (not al_num_eq(al_map_get_or(fpm_st, 39, 0), 0))):
                return (None, edges, (fn_name + "@" + str(idx) + ": R4 violation: unwind into catch handler while r12/r13 borrowed"))
            elif ((not al_truthy(xav_flag_pm(s_fl, 1))) and (not (al_at(st, 7) is None))):
                return (None, edges, (fn_name + "@" + str(idx) + ": R3 violation: unwind with live compact callee-save slot"))
            else:
                return (True, cons(
                    cons(
                        l2b.get(xav_lbl_key(head(top))),
                        xav_amir_handler_dlv_cfi(xav_amir_handler_st(s, tail(top), tail(cs)), (nst if al_truthy(tail_p) else st), tail_p, (al_bool((not al_truthy(tail_p))) and al_equal(tgt, "rt_unwind_return")))
                    ),
                    edges
                ), "")

# Handler entry state `hst` (xav-amir-handler-st) for a delivery from throw state `s` of this function (the state
# before the transfer: a `call rt_unwind_return` step already clobbers rdi's marks): rax takes the F/S marks of the
# delivered rdi (an rt_unwind_return transfer `uw-p`, or the inline catch-ret tail `tail-p`, which
# also delivers rdx, rcx and r8 with their own marks), so a forged word never comes back as a clean value.
def xav_amir_handler_dlv_cfi(hst: XaiAmirSt, s: XaiAmirSt, tail_p: bool, uw_p: bool) -> XaiAmirSt:
    if (not (al_truthy(tail_p) or al_truthy(uw_p))):
        return hst
    else:
        as_ = al_at(s, 14)
        a1 = xav_cfa_put(al_at(hst, 14), 0, xav_cfi_has_p(as_, 0, 7), xav_cfi_has_p(as_, 16, 7), None)
        a2 = (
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
            if al_truthy(tail_p)
            else a1
        )
        return xav_amir_st_cfi(hst, a2, al_at(hst, 15), al_at(hst, 16))

# GC-root check of a store of `w` bytes into the thread context at offset `off` (direct gs: or through the exact TC
# base) by `ins` in value-kind state `vk`: every collection scans mv-roots gs:[232..264) and extra-args
# gs:[512 .. 512 + 8*gs:[200]) as roots, and multi-value receivers, catch handlers and callees load them as tagged
# values, so a store overlapping gs:[232..264) or gs:[512..8704) must be an aligned qword of a value (a GPR of kind
# tagged or any, an immediate fixnum or nil), never a raw or uninitialized word or a partial, XMM or atomic store.
# "" or why.
def xav_amir_root_word_store_err(ins: list[Any], off, w: int, vk: int) -> str:
    rgn = ("" if (not numberp(off)) else ("mv-roots gs:[232..264)" if ((off < 264) and (al_wrap((off + w)) > 232)) else ("extra-args gs:[512..8704)" if ((off < 8704) and (al_wrap((off + w)) > 512)) else "")))
    if al_equal(rgn, ""):
        return ""
    elif (not (al_num_eq(w, 8) and al_num_eq((off & 7), 0))):
        return ("partial or unaligned store into the GC-scanned " + rgn)
    else:
        op = head(ins)
        if (al_num_eq(op, 71) or al_num_eq(op, 3)):
            k = xav_vk_get(vk, (nth(2, ins) if al_num_eq(op, 71) else nth(3, ins)))
            if (al_num_eq(k, 1) or al_num_eq(k, 3)):
                return ""
            else:
                return ("raw word stored into the GC-scanned " + rgn)
        elif (al_num_eq(op, 150) or al_num_eq(op, 142)):
            imm = (nth(2, ins) if al_num_eq(op, 150) else nth(3, ins))
            if (al_equal(imm, 7) or al_equal((imm % 8), 0)):
                return ""
            else:
                return ("raw immediate stored into the GC-scanned " + rgn)
        else:
            return ("XMM or atomic store into the GC-scanned " + rgn)

