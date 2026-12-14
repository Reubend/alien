// [Alien pure view (js) | 179 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * `(arch version)` of a MIR dump root: the `-v1` roots `xa-air-mir-dump` / `xa-air-a64-mir-dump` and their versioned
 * `-v2` successors (whose entries carry a mandatory 7th evidence element), nil for any other head.
 */
/** @returns {unknown} */
function xavMirDumpRootInfo(root) {
  const id = xavAirId(root);
  if (al_equal(id, "xa-air-mir-dump")) {
    return ["x64", 1n];
  } else if (al_equal(id, "xa-air-mir-dump-v2")) {
    return ["x64", 2n];
  } else if (al_equal(id, "xa-air-a64-mir-dump")) {
    return ["a64", 1n];
  } else if (al_equal(id, "xa-air-a64-mir-dump-v2")) {
    return ["a64", 2n];
  } else {
    return null;
  }
}

/** True for a function entry's evidence element `(ev 1 SECTION ...)` (Section 5.5 of the W13 design). */
/** @returns {boolean} */
function xavMirEvElemP(x) {
  return (
    pairp(x) &&
    (
      al_bool((xavListLen(x) >= 2n)) &&
      (al_equal(xavAirId(head(x)), "ev") && al_equal(nth(1n, x), 1n))
    )
  );
}

/**
 * MIR function entry without its evidence element: a 7-element entry ending in `(ev ...)` keeps its first six
 * elements (models that do not read the evidence see a `-v1` entry); any other entry is returned unchanged.
 */
/** @returns {unknown} */
function xavMirDumpStripEv(fe) {
  if ((pairp(fe) && (xavListLen(fe) === 7n) && al_truthy(xavMirEvElemP(nth(6n, fe))))) {
    return [nth(0n, fe), nth(1n, fe), nth(2n, fe), nth(3n, fe), nth(4n, fe), nth(5n, fe)];
  } else {
    return fe;
  }
}

/**
 * Every entry of a MIR function list with its evidence element stripped (xav-mir-dump-strip-ev); a dotted or empty
 * list is returned as is so the callers' shape checks still see it.
 */
/** @returns {unknown} */
function xavMirDumpStripEvFns(fents) {
  if ((pairp(fents) && (xavListLen(fents) >= 0n))) {
    return xavMirDumpStripEvLoop(fents, null);
  } else {
    return fents;
  }
}

/** Tail loop of xav-mir-dump-strip-ev-fns over a proper entry list. */
// local
function xavMirDumpStripEvLoop(fents, acc) {
  if (pairp(fents)) {
    return xavMirDumpStripEvLoop(tail(fents), cons(xavMirDumpStripEv(head(fents)), acc));
  } else {
    return reverse(acc);
  }
}

/**
 * First diagnostic for an entry of a `-v2` dump (`version` 2) that lacks the evidence element, or nil; `-v1` dumps
 * carry none and always pass.
 */
/** @returns {(string | null)} */
function xavMirDumpEvErr(version, fents) {
  if ((!(al_equal(version, 2n)))) {
    return null;
  } else if ((!pairp(fents))) {
    return null;
  } else if ((!(pairp(head(fents)) &&
    (xavListLen(head(fents)) === 7n) &&
    al_truthy(xavMirEvElemP(nth(6n, head(fents))))))) {
    return ("-v2 MIR dump entry lacks its (ev 1 ...) evidence element: " + ((pairp(head(fents)) && stringp(head(head(fents)))) ? head(head(fents)) : "?"));
  } else {
    return xavMirDumpEvErr(version, tail(fents));
  }
}

/**
 * `(arch version)` (xav-mir-dump-root-info) of dump form `form` when its root is a `-v1` or `-v2` root of `arch`
 * ("x64" or "a64"), else nil.
 */
/** @param {string} arch @returns {unknown} */
function xavMirDumpRootOf(form, arch) {
  const ri = (pairp(form) ? xavMirDumpRootInfo(head(form)) : null);
  if ((pairp(ri) && al_equal(head(ri), arch))) {
    return ri;
  } else {
    return null;
  }
}

/** Constrain the root to five elements, except for the x86-64 v2 linked-image extension. Readers must bind it or reject. */
/** @returns {boolean} */
function xavMirDumpLenOkP(ri, form) {
  const n = xavListLen(form);
  return (
    al_bool((n === 5n)) ||
    (pairp(ri) && (al_equal(head(ri), "x64") && (al_equal(nth(1n, ri), 2n) && al_bool((n === 6n)))))
  );
}

/** `-v2` evidence diagnostic (xav-mir-dump-ev-err) of a dump form whose root names `arch`, or nil. */
/** @param {string} arch @returns {(string | null)} */
function xavMirDumpFormEvErr(form, arch) {
  const ri = xavMirDumpRootOf(form, arch);
  if (pairp(ri)) {
    return xavMirDumpEvErr(nth(1n, ri), nth(4n, form));
  } else {
    return null;
  }
}

/**
 * True when label `lbl` lies in a namespace the runtime, its M4b trampolines or the assembler define labels in (besides
 * `rt_*`, which xav-check-inst-bounds refuses): `_start` and every `_`-prefixed name, `xa_*`, `m4b_*`, `acr_*`, the
 * trampoline dot-labels `.Lm4b_*`, `.Lrt_*` and `.Lxa_*`, the C `main` wrapper and JIT veneer labels `.Lx64_*`
 * and `.Ljit_*`, and the backend's switch-lowering labels `.Lswd_*` / `.Lswdr_*` (the ACR pass recognizes a dispatch
 * by them) and legacy case tables `.Lctbl_*` (a local code label table, xav-amir-code-ref-p). The direct ELF assembler
 * resolves every label through one table for the whole program, where a later definition overwrites an earlier one
 * (xa-lbl-put), so a dump may define none of them: its block could take over a runtime label (the entry point, an
 * internal jump of rt_unwind_return) or its own jumps could land in the runtime.
 */
// local
/** @returns {boolean} */
function xavAmirRtReservedLblP(lbl) {
  return (
    stringp(lbl)
      ? al_or(
        xavStrStartsWithP(lbl, "_"),
        () => al_or(
          xavStrStartsWithP(lbl, "xa_"),
          () => al_or(
            xavStrStartsWithP(lbl, "m4b_"),
            () => al_or(
              xavStrStartsWithP(lbl, "acr_"),
              () => al_or(
                xavStrStartsWithP(lbl, ".Lm4b_"),
                () => al_or(
                  xavStrStartsWithP(lbl, ".Lrt_"),
                  () => al_or(
                    xavStrStartsWithP(lbl, ".Lxa_"),
                    () => al_or(
                      xavStrStartsWithP(lbl, ".Lx64_"),
                      () => al_or(
                        xavStrStartsWithP(lbl, ".Ljit_"),
                        () => al_or(
                          xavStrStartsWithP(lbl, ".Lswd_"),
                          () => al_or(xavStrStartsWithP(lbl, ".Lswdr_"), () => xavStrStartsWithP(lbl, ".Lctbl_"))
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
      : null
  );
}

/**
 * True when a dump may define the string label `lbl` in .text: function entries (`xfn_*`, `xfn:*`, bare or behind an
 * XAO object prefix, xav-amir-user-ns-p) are admitted only as a function's first label (`entry-p`); later labels must
 * be jump-table arm/default labels (`xjta_*`, `xjtd_*`), local `.L*` labels outside the runtime's dot namespaces
 * (xav-amir-rt-reserved-lbl-p) without `#`, or numeric block labels. Disallowing mid-function `xfn_*` / `xfn:*`
 * definitions prevents another unit from entering mid-body via `lea-rip` + `jmp-r` past entry guards.
 */
// local
/** @param {boolean} entryP @returns {boolean} */
function xavAmirTextLblOkP(lbl, entryP) {
  return (
    stringp(lbl)
      ? al_or(
        (
          al_truthy(entryP)
            ? al_or(xavAmirUserNsP(lbl, "xfn_"), () => xavAmirUserNsP(lbl, "xfn:"))
            : null
        ),
        () => al_or(
          xavStrStartsWithP(lbl, "xjta_"),
          () => al_or(
            xavStrStartsWithP(lbl, "xjtd_"),
            () => (
              al_truthy(xavStrStartsWithP(lbl, ".L"))
                ? al_bool((!(al_truthy(xavStrContainsP(lbl, "#")))))
                : null
            )
          )
        )
      )
      : null
  );
}

/**
 * True when `lbl` names an 8-byte .data slot the AIR backend loads a tagged Alien value from with `mov-rrip` (op 16):
 * the `t` symbol and empty-string singletons and the program's interned symbol, bigint and quoted-constant slots,
 * also behind an XAO object prefix (xav-rrip-nonfx-lbl-p, by exact namespace), never a code label of the dump, a C-ABI
 * or M4b trampoline entry (`alien_*`, `main`, xav-amir-rt-tramp-code-lbl-p) nor a label of a runtime-reserved
 * namespace dressed up as one (`rt_*`, `_*`, `xa_*`, `m4b_*`, `acr_*`, dot-labels).
 */
// local
/** @param {XaiStrSet} codeLbls @returns {boolean} */
function xavAmirRripValLblP(lbl, codeLbls) {
  return (
    stringp(lbl)
      ? (
        al_truthy(xavRripNonfxLblP(lbl))
          ? (
            al_bool((!((!(codeLbls === null)) && codeLbls.has(lbl)))) &&
            (
              al_equal(lbl, "rt_val_t") ||
              (
                al_equal(lbl, "rt_val_empty_str") ||
                al_bool((!(al_truthy(xavStrStartsWithP(lbl, "rt_")) ||
                  al_truthy(xavAmirRtReservedLblP(lbl)) ||
                  al_truthy(xavAmirRtTrampCodeLblP(lbl)) ||
                  al_truthy(xavStrStartsWithP(lbl, ".")))))
              )
            )
          )
          : null
      )
      : null
  );
}

/**
 * True when `lbl` names a raw data word user MIR may read rip-relative (op 16, value kind raw): the CPU feature flags
 * the backend tests before AVX2/FMA and FSGSBASE paths, and the profiling counters `xpc_<fid>_c` / `xpc_<fid>_t`, which
 * are also the only labels mov-ripr (op 17) may write.
 */
// local
/** @param {XaiStrSet} codeLbls @returns {boolean} */
function xavAmirRripRawLblP(lbl, codeLbls) {
  return (
    stringp(lbl)
      ? (
        (!((!(codeLbls === null)) && codeLbls.has(lbl)))
          ? (
            al_equal(lbl, "rt_has_avx2_fma")
              ? true
              : (
                al_equal(lbl, "rt_has_f16c")
                  ? true
                  : (
                    al_equal(lbl, "rt_has_sse41")
                      ? true
                      : (
                        al_equal(lbl, "rt_has_avx512vl_dq")
                          ? true
                          : (
                            al_equal(lbl, "rt_has_fsgsbase")
                              ? true
                              : (al_equal(lbl, "rt_hash_seed") ? true : xavStrStartsWithP(lbl, "xpc_"))
                          )
                      )
                  )
              )
          )
          : null
      )
      : null
  );
}

/**
 * True when label `lbl` names code of the M4b trampolines entered only by the runtime itself (`_start`, the `m4b_*`
 * helpers, `xa_init_program` and the static-quote fixups `xa_qs_*`) or a C-ABI entry the backend wraps around the
 * program (`main` and the `--lib` exports `alien_*`), whose address unprivileged MIR may not take.
 */
// local
/** @returns {boolean} */
function xavAmirRtTrampCodeLblP(lbl) {
  return (
    stringp(lbl)
      ? al_or(
        xavStrStartsWithP(lbl, "_"),
        () => al_or(
          xavStrStartsWithP(lbl, "m4b_"),
          () => (
            al_equal(lbl, "xa_init_program")
              ? true
              : al_or(
                xavStrStartsWithP(lbl, "xa_qs_"),
                () => (al_equal(lbl, "main") ? true : xavStrStartsWithP(lbl, "alien_"))
              )
          )
        )
      )
      : null
  );
}

/**
 * Internal runtime unwind, barrier, catch-hook, thread-start, context-switch and return-guard labels unprivileged MIR
 * may never branch to, call, or address: each runs on a frame, register or thread layout only the runtime sets up
 * (rt_try_catch / rt_sb_catch and the actor catch hooks rt_w2p_actor_catch / rt_acr_actor_catch reload the xa-try,
 * sandbox or actor unwind state; rt_m4b_ur_arena_r15 is rt_unwind_return's arena step on the record in r9; the thread,
 * worker and pool-job entries (`rt_*_entry`, `rt_*_main`, `rt_*_job`), the OS-thread and GC loops (`rt_*_loop`:
 * rt_acr_node_conn_loop, rt_w2p_tcp_accept_loop, rt_w1s_gc_scan_minor_loop, ...) and the ACR worker routines
 * (`rt_*_worker`: rt_acr_par_fut_worker, rt_acr_dio_spawn_worker, rt_acr_signal_worker, ...) expect a fresh stack,
 * start descriptor or worker record; the ACR green-thread switch `rt_acr_ctx_*` and every `rt_lib_*` routine of the
 * `--lib` C ABI (rt_lib_enter, rt_lib_run_init_on_tc, ...) load rsp/rbp/rip from memory, write the GS base or call a
 * code pointer they are handed; the ACR thread-context and descriptor lifecycle wipes, frees, parks or finishes the
 * context it is handed (rt_acr_clear_tc and rt_acr_clear_desc `rep stosq` at rdi, rt_acr_scrub_tc /
 * rt_acr_scrub_qwords, every `rt_acr_tc_*` and `rt_acr_desc_*` routine, rt_acr_init_tc, the parks `rt_acr_park_*`
 * and rt_acr_reactor_wait_park, rt_acr_actor_finish, rt_acr_finish_handoff, and the raw remap wrappers
 * rt_acr_sys_mremap / rt_acr_madvise); the Tier-1 JIT installers (every `rt_w2s_jit_*` routine, such as
 * rt_w2s_jit_cli_exec and rt_w2s_jit_cli_cleanup, rt_w2s_install_jit, rt_w2s_unpack_chunks and
 * rt_w2s_cleanup_jit_chain) write and map code; rt_init_main_tc / rt_init_main_stk / rt_pal_init_fsgsbase set up the
 * thread context), and every runtime-internal sublabel (an `rt_*` label with a dot, such as
 * `rt_acr_ctx_switch.gs_done`). Audited by name against src/xa_acr*.aln and src/xa_air_rt*.aln.
 */
// local
/** @returns {boolean} */
function xavAmirInternalUnwindP(lbl) {
  if ((!(stringp(lbl) && (al_len(lbl) >= 6n) && al_truthy(stringEqAt(lbl, 0n, "rt_"))))) {
    return null;
  } else {
    return al_or(
      (() => {
        switch (al_at(lbl, 3n)) {
          case 97n:
          {
            return al_or(
              stringEqAt(lbl, 0n, "rt_acr_ctx_"),
              () => al_or(
                stringEqAt(lbl, 0n, "rt_acr_tc_"),
                () => al_or(
                  stringEqAt(lbl, 0n, "rt_acr_desc_"),
                  () => al_or(
                    stringEqAt(lbl, 0n, "rt_acr_scrub_"),
                    () => al_or(
                      stringEqAt(lbl, 0n, "rt_acr_park_"),
                      () => (
                        al_equal(lbl, "rt_acr_actor_catch") ||
                        (
                          al_equal(lbl, "rt_acr_clear_tc") ||
                          (
                            al_equal(lbl, "rt_acr_clear_desc") ||
                            (
                              al_equal(lbl, "rt_acr_init_tc") ||
                              (
                                al_equal(lbl, "rt_acr_reactor_wait_park") ||
                                (
                                  al_equal(lbl, "rt_acr_actor_finish") ||
                                  (
                                    al_equal(lbl, "rt_acr_finish_handoff") ||
                                    (al_equal(lbl, "rt_acr_sys_mremap") || al_equal(lbl, "rt_acr_madvise"))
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
            );
          }
          case 99n:
          {
            return al_equal(lbl, "rt_catch_barrier");
          }
          case 105n:
          {
            return (al_equal(lbl, "rt_init_main_tc") || al_equal(lbl, "rt_init_main_stk"));
          }
          case 108n:
          {
            return stringEqAt(lbl, 0n, "rt_lib_");
          }
          case 109n:
          {
            return al_equal(lbl, "rt_m4b_ur_arena_r15");
          }
          case 112n:
          {
            return (
              al_equal(lbl, "rt_pal_pthread_trampoline") ||
              (
                al_equal(lbl, "rt_pal_pthread_trampoline_prep") ||
                (al_equal(lbl, "rt_pal_pthread_trampoline_fini") || al_equal(lbl, "rt_pal_init_fsgsbase"))
              )
            );
          }
          case 115n:
          {
            return (al_equal(lbl, "rt_sb_longjmp") || al_equal(lbl, "rt_sb_catch"));
          }
          case 116n:
          {
            return (
              al_equal(lbl, "rt_try_catch") ||
              (al_equal(lbl, "rt_tail_guard_ret") || al_equal(lbl, "rt_thr_pthread_start"))
            );
          }
          case 119n:
          {
            return al_or(
              stringEqAt(lbl, 0n, "rt_w2s_jit_"),
              () => (
                al_equal(lbl, "rt_w2p_actor_catch") ||
                (
                  al_equal(lbl, "rt_w2s_install_jit") ||
                  (al_equal(lbl, "rt_w2s_unpack_chunks") || al_equal(lbl, "rt_w2s_cleanup_jit_chain"))
                )
              )
            );
          }
          default:
          {
            return null;
          }
        }
      })(),
      () => al_or(
        xavStrContainsP(lbl, "."),
        () => al_or(
          xavStrEndsWithP(lbl, "_entry"),
          () => al_or(
            xavStrEndsWithP(lbl, "_main"),
            () => al_or(
              xavStrEndsWithP(lbl, "_job"),
              () => al_or(xavStrEndsWithP(lbl, "_loop"), () => xavStrEndsWithP(lbl, "_worker"))
            )
          )
        )
      )
    );
  }
}

/**
 * Labels whose address unprivileged MIR may never materialize via `lea-rip` (op 15) or a quad-label data word (op 47):
 * non-returning trap/unwind trampolines (including `rt_unwind_return`, `rt_bad_ret`, `rt_b_error`, `rt_err_*`,
 * `rt_sb_do_longjmp`), internal unwind/barrier/catch-hook/thread-start/return-guard labels, the trampolines that
 * transfer to a code address passed in a register (xav-amir-tramp-target-reg, so no indirect call bypasses that
 * register's check), M4b trampoline code only the runtime enters (xav-amir-rt-tramp-code-lbl-p), and non-local
 * dot-labels (e.g. `.Lm4b_ur_noar` inside `rt_unwind_return`).
 */
// local
/** @template V @param {ReadonlyMap<string, V>} localLbls @returns {boolean} */
function xavAmirForbidLripP(lbl, localLbls) {
  if (al_truthy(xavTrapLabelP(lbl))) {
    return true;
  } else if (al_truthy(xavAmirInternalUnwindP(lbl))) {
    return true;
  } else if ((!stringp(lbl))) {
    return null;
  } else if ((al_equal(lbl, "rt_tail_guard") ||
    al_equal(lbl, "rt_tail_guard_chk") ||
    al_equal(lbl, "rt_x64_wr_slow"))) {
    return true;
  } else if (al_truthy(xavAmirRtTrampCodeLblP(lbl))) {
    return true;
  } else if ((xavAmirTrampTargetReg(lbl) >= 0n)) {
    return true;
  } else if ((al_truthy(xavStrStartsWithP(lbl, ".")) && (!localLbls.has(xavLblKey(lbl))))) {
    return true;
  } else {
    return null;
  }
}

/**
 * True when `lbl` is a code label some function of the dump defines in its instruction stream (code-lbls) that is
 * neither a function entry nor defined in the current function (local-lbls): the inside of another function, which
 * no rip-relative reference may name (its blocks are verified only in that function's own states).
 */
// local
/** @template V @param {ReadonlyMap<string, V>} localLbls @param {XaiStrSet} fnEntries @param {XaiStrSet} codeLbls @returns {boolean} */
function xavAmirForeignCodeLblP(lbl, localLbls, fnEntries, codeLbls) {
  return (
    (stringp(lbl) || numberp(lbl))
      ? (() => {
        const k = xavLblKey(lbl);
        return (al_bool(codeLbls.has(k)) && (al_bool((!fnEntries.has(k))) && al_bool((!localLbls.has(k)))));
      })()
      : null
  );
}

/** True when byte `c` is an ASCII letter or digit, the bytes of an XAO object prefix (xav-amir-objpfx-len). */
// local
/** @param {bigint} c @returns {boolean} */
function xavAmirAlnumByteP(c) {
  return (
    (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
    ((al_bool((c >= 65n)) && al_bool((c <= 90n))) || (al_bool((c >= 97n)) && al_bool((c <= 122n))))
  );
}

/** Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII letter or digit, or `n`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xavAmirAlnumEnd(s, i, n) {
  if (((i < n) && al_truthy(xavAmirAlnumByteP(al_at(s, i))))) {
    return xavAmirAlnumEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII digit, or `n`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xavAmirDigitEnd(s, i, n) {
  if (((i < n) && (al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xavAmirDigitEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/**
 * Index past the `_`-ended all-digit groups of `s` from `i` (below `n`): the `<idx>_` suffix the linker appends to an
 * object prefix whose hash another unit already took (`o<hash>_<idx>_`).
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xavAmirDigitGroupsEnd(s, i, n) {
  const e = xavAmirDigitEnd(s, i, n);
  if (((e > i) && (e < n) && (al_at(s, e) === 95n))) {
    return xavAmirDigitGroupsEnd(s, al_wrap((e + 1n)), n);
  } else {
    return i;
  }
}

/**
 * Length of the XAO object prefix label `lbl` starts with, or 0 when it has none: xa-obj-sym, xa-fn-lbl-of and
 * xa-clo-lbl-of spell a unit's labels `<prefix><ns><rest>` with an object prefix of letters and digits ended by `_`,
 * behind at most one leading `_` and followed by any `_`-ended all-digit groups (`std_`, `o<hash>_`, `o<hash>_2_`,
 * `_rt_`). A prefix never holds the `:` that ends a function namespace (`xfn:<name>`, `xclo:<name>`), never starts
 * with `x` (a namespace of its own: `xfn_<id>`, `xclo_lam_*`) and is never the C export namespace `alien_`, whose rest
 * is a user function name.
 */
// local
/** @param {string} lbl @returns {bigint} */
function xavAmirObjpfxLen(lbl) {
  const n = al_len(lbl);
  const s = (((n > 0n) && (al_at(lbl, 0n) === 95n)) ? 1n : 0n);
  const e = xavAmirAlnumEnd(lbl, s, n);
  if (((e > s) &&
    (e < n) &&
    (al_at(lbl, e) === 95n) &&
    (!(al_at(lbl, s) === 120n)) &&
    (!((al_wrap((e - s)) === 5n) && al_truthy(stringEqAt(lbl, s, "alien")))))) {
    return xavAmirDigitGroupsEnd(lbl, al_wrap((e + 1n)), n);
  } else {
    return 0n;
  }
}

/**
 * True when label `lbl` lies in the user namespace `ns` (`xstr_`, `xfn_`, `xfn:`, ...): `ns` starts the label, bare or
 * right behind its XAO object prefix (xav-amir-objpfx-len). A namespace spelled anywhere else, inside a user function
 * name (`xclo:foo_xfn_1`, `xfn:foo_xsym_1`, `alien_xq_1`) or after another namespace (`xfn_foo_xbig_1`), never counts,
 * so a label lies in one namespace at most.
 */
// local
/** @param {string} lbl @param {string} ns @returns {boolean} */
function xavAmirUserNsP(lbl, ns) {
  return stringEqAt(lbl, xavAmirObjpfxLen(lbl), ns);
}

/**
 * True when label `lbl` names a static data object the AIR backend materializes with lea-rip only to tag it at once: a
 * string or byte vector `xstr_*` / `xbx_*` (the raw `xbx_dr_*` bytes included, which are never tagged), a closure
 * `xclo_*` / `xclo:*` (by exact namespace, xav-amir-user-ns-p, so the closure `xclo:foo_xfn_1` of a function named
 * `foo_xfn_1` is one) or a static builtin closure `rt_clo_*` (but the code routines rt_clo_name and
 * rt_clo_name_in_table), never a code label of the dump, a function entry name or another runtime-reserved label. Its
 * raw address counts as a local code label (fpm key 36, xav-amir-llbl-step) until its static-object tag
 * (xav-static-data-tag-p) makes it a value, so no call, jump, trampoline, store, delivery or catch handler takes it
 * as code and every word read through it is marked too (data bytes are never code).
 */
// local
/** @param {XaiStrSet} codeLbls @returns {boolean} */
function xavAmirStaticObjLblP(lbl, codeLbls) {
  return (
    stringp(lbl)
      ? (
        (!((!(codeLbls === null)) && codeLbls.has(xavLblKey(lbl))))
          ? (
            (!(al_truthy(xavAmirUserNsP(lbl, "xfn_"))))
              ? (
                (!(al_truthy(xavAmirUserNsP(lbl, "xfn:"))))
                  ? al_or(
                    (
                      al_truthy(xavStrStartsWithP(lbl, "rt_clo_"))
                        ? (
                          al_bool((!(al_equal(lbl, "rt_clo_name")))) &&
                          al_bool((!(al_equal(lbl, "rt_clo_name_in_table"))))
                        )
                        : null
                    ),
                    () => (
                      (!(al_truthy(xavStrStartsWithP(lbl, "rt_"))))
                        ? (
                          (!(al_truthy(xavStrStartsWithP(lbl, "."))))
                            ? (
                              (!al_truthy(xavAmirRtReservedLblP(lbl)))
                                ? al_or(
                                  xavAmirUserNsP(lbl, "xstr_"),
                                  () => al_or(
                                    xavAmirUserNsP(lbl, "xbx_"),
                                    () => al_or(xavAmirUserNsP(lbl, "xclo_"), () => xavAmirUserNsP(lbl, "xclo:"))
                                  )
                                )
                                : null
                            )
                            : null
                        )
                        : null
                    )
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * True when lea-rip (op 15) may materialize label `lbl`, the classes AIR MIR takes the address of: a label of the
 * current function (local-lbls: a catch handler, jump-table arm or the own entry), a function entry of the dump or, by
 * name, an externally callable entry of another unit (xav-env-ext-call-p: `xfn:*`, `<pfx>xfn:*`, non-lambda
 * `<pfx>xfn_*`; never bare `xfn_*` or any `xfn_lam_*`), a jump table (`xjtbl_*`), a static data object
 * (xav-amir-static-obj-lbl-p) and the two dispatchers a ret-guarded `tailcall.rt` hands rt_tail_guard in r11
 * (rt_b_apply, rt_b_funcall). Never any other runtime routine or data word (`rt_sa_main_tc`, `rt_val_t`,
 * `rt_has_fsgsbase`, `rt_b_cons`, ...), a value slot or counter (`xsym_*`, `xq_*`, `xpc_*`), a runtime-reserved
 * namespace (`acr_*`, `xa_*`, `m4b_*`, `_*`, dot-labels) or a numeric label the current function does not define.
 */
// local
/** @template V @param {ReadonlyMap<string, V>} localLbls @param {XaiStrSet} fnEntries @param {XaiStrSet} codeLbls @returns {boolean} */
function xavAmirLripLblOkP(lbl, localLbls, fnEntries, codeLbls) {
  if ((!(stringp(lbl) || numberp(lbl)))) {
    return null;
  } else if (localLbls.has(xavLblKey(lbl))) {
    return true;
  } else if (fnEntries.has(xavLblKey(lbl))) {
    return true;
  } else if (numberp(lbl)) {
    return null;
  } else if ((al_equal(lbl, "rt_b_apply") || al_equal(lbl, "rt_b_funcall"))) {
    return true;
  } else if (al_truthy(xavAmirStaticObjLblP(lbl, codeLbls))) {
    return true;
  } else if ((al_truthy(xavStrStartsWithP(lbl, "rt_")) ||
    al_truthy(xavStrStartsWithP(lbl, ".")) ||
    al_truthy(xavAmirRtReservedLblP(lbl)))) {
    return null;
  } else {
    return al_or(xavEnvExtCallP(lbl), () => xavAmirUserNsP(lbl, "xjtbl_"));
  }
}

/** O(1) byte-dispatched membership test for the `rt_p*` runtime data globals (split out to stay compact). */
// local
/** @param {string} lbl @returns {boolean} */
function xavAmirRtDataGlobalPP(lbl) {
  return (
    al_equal(lbl, "rt_perm_lock") ||
    (
      al_equal(lbl, "rt_perm_ptr") ||
      (
        al_equal(lbl, "rt_perm_end") ||
        (
          al_equal(lbl, "rt_perm_chunk_head") ||
          (
            al_equal(lbl, "rt_pool_lock") ||
            (
              al_equal(lbl, "rt_pool_inited") ||
              (
                al_equal(lbl, "rt_pool_nworkers") ||
                (
                  al_equal(lbl, "rt_pool_wake_seq") ||
                  (
                    al_equal(lbl, "rt_pool_stop") ||
                    (
                      al_equal(lbl, "rt_pool_l0_lock") ||
                      (
                        al_equal(lbl, "rt_pool_l0_job") ||
                        (
                          al_equal(lbl, "rt_pool_l0_gen") ||
                          (
                            al_equal(lbl, "rt_pool_l0_done") ||
                            (
                              al_equal(lbl, "rt_pool_l0_scratch") ||
                              (
                                al_equal(lbl, "rt_pool_l0_inline_job") ||
                                (
                                  al_equal(lbl, "rt_pool_l1_lock") ||
                                  (
                                    al_equal(lbl, "rt_pool_l1_job") ||
                                    (
                                      al_equal(lbl, "rt_pool_l1_done") ||
                                      (
                                        al_equal(lbl, "rt_pool_l1_helpers") ||
                                        (
                                          al_equal(lbl, "rt_pool_l1_inline_job") ||
                                          (
                                            al_equal(lbl, "rt_pool_fut_lock") ||
                                            (
                                              al_equal(lbl, "rt_pool_fut_ring") ||
                                              (
                                                al_equal(lbl, "rt_pool_fut_head") ||
                                                (
                                                  al_equal(lbl, "rt_pool_fut_tail") ||
                                                  (
                                                    al_equal(lbl, "rt_peer_lock") ||
                                                    (
                                                      al_equal(lbl, "rt_peer_buckets") ||
                                                      (
                                                        al_equal(lbl, "rt_proc_lock") ||
                                                        (
                                                          al_equal(lbl, "rt_proc_generation") ||
                                                          (al_equal(lbl, "rt_proc_tab") || al_equal(lbl, "rt_pal_futex_table"))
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
  );
}

/** O(1) byte-dispatched membership test for runtime .data/.bss globals outside the prefix families of xav-amir-rt-data-lbl-p. */
// local
/** @param {string} lbl @param {bigint} c3 @returns {boolean} */
function xavAmirRtDataGlobalP(lbl, c3) {
  switch (c3) {
    case 97n:
    {
      return (
        al_equal(lbl, "rt_arena_stack") ||
        (al_equal(lbl, "rt_actor_lock") || al_equal(lbl, "rt_actor_buckets"))
      );
    }
    case 99n:
    {
      return (
        al_equal(lbl, "rt_cli_call_args") ||
        (
          al_equal(lbl, "rt_cli_argc") ||
          (
            al_equal(lbl, "rt_cli_argv") ||
            (
              al_equal(lbl, "rt_cli_envp") ||
              (
                al_equal(lbl, "rt_const_roots_head") ||
                (
                  al_equal(lbl, "rt_const_frozen") ||
                  (al_equal(lbl, "rt_cpend_next") || al_equal(lbl, "rt_conn_pend"))
                )
              )
            )
          )
        )
      );
    }
    case 100n:
    {
      return (
        al_equal(lbl, "rt_dyn_roots_head") ||
        (al_equal(lbl, "rt_dead_thr_lock") || al_equal(lbl, "rt_dead_thr_head"))
      );
    }
    case 104n:
    {
      return (al_equal(lbl, "rt_hash_seed") || (al_equal(lbl, "rt_hs_next") || al_equal(lbl, "rt_hs_slots")));
    }
    case 106n:
    {
      return al_equal(lbl, "rt_jit_symtab");
    }
    case 108n:
    {
      return (al_equal(lbl, "rt_listen_fd") || al_equal(lbl, "rt_listen_port"));
    }
    case 109n:
    {
      return (
        al_equal(lbl, "rt_mut_roots_head") ||
        (
          al_equal(lbl, "rt_main_stk_limit") ||
          (
            al_equal(lbl, "rt_multicore_active") ||
            (
              al_equal(lbl, "rt_mon_fl_lock") ||
              (
                al_equal(lbl, "rt_mon_freelist") ||
                (
                  al_equal(lbl, "rt_msg_slab_lock") ||
                  (
                    al_equal(lbl, "rt_msg_slab_head") ||
                    (
                      al_equal(lbl, "rt_msg_slab_cnt") ||
                      (al_equal(lbl, "rt_mmap_tab") || al_equal(lbl, "rt_media_hw_flags"))
                    )
                  )
                )
              )
            )
          )
        )
      );
    }
    case 110n:
    {
      return (
        al_equal(lbl, "rt_node_id") ||
        (
          al_equal(lbl, "rt_next_local_id") ||
          (al_equal(lbl, "rt_nur_rsv_base") || al_equal(lbl, "rt_nur_rsv_end"))
        )
      );
    }
    case 112n:
    {
      return xavAmirRtDataGlobalPP(lbl);
    }
    case 114n:
    {
      return (
        al_equal(lbl, "rt_rem_head") ||
        (al_equal(lbl, "rt_remote_pend") || al_equal(lbl, "rt_rl_stdin_poison"))
      );
    }
    case 115n:
    {
      return (
        al_equal(lbl, "rt_static_roots_start") ||
        (
          al_equal(lbl, "rt_static_roots_end") ||
          (
            al_equal(lbl, "rt_str_empty") ||
            (
              al_equal(lbl, "rt_sym_lock") ||
              (
                al_equal(lbl, "rt_sym_buckets") ||
                (
                  al_equal(lbl, "rt_semi_size") ||
                  (al_equal(lbl, "rt_shm_generation") || al_equal(lbl, "rt_shm_tab"))
                )
              )
            )
          )
        )
      );
    }
    case 116n:
    {
      return al_equal(lbl, "rt_tcp_conn_cnt");
    }
    case 117n:
    {
      return (
        al_equal(lbl, "rt_user_cli_list") ||
        (
          al_equal(lbl, "rt_ux_fd_lock") ||
          (
            al_equal(lbl, "rt_ux_fd_generation") ||
            (al_equal(lbl, "rt_unix_fd_tab") || al_equal(lbl, "rt_uring_tab"))
          )
        )
      );
    }
    case 119n:
    {
      return al_equal(lbl, "rt_weak_swept");
    }
    case 120n:
    {
      return (
        al_equal(lbl, "rt_xf_blk_lock") ||
        (al_equal(lbl, "rt_xf_blk_head") || al_equal(lbl, "rt_xf_blk_cnt"))
      );
    }
    default:
    {
      return null;
    }
  }
}

/**
 * True when label `lbl` names a runtime data word or static object rather than code, which no direct call or jump may
 * target (its bytes are no instructions): the data tables `rt_d_*` (every `'data` declaration of the AIR runtime), the
 * feature flags `rt_has_*`, the main thread-context saves `rt_sa_*`, the option words `rt_opt_*`, the static builtin
 * closures `rt_clo_*` (but the code routines rt_clo_name and rt_clo_name_in_table) and `rt_acr_clo_*`, the value
 * slots rt_val_t and rt_val_empty_str, and the runtime data globals. Audited by name against src/xa_air_rt*.aln,
 * src/xa_acr_runtime.aln and src/xa_comp_mod*.aln.
 */
// local
/** @returns {boolean} */
function xavAmirRtDataLblP(lbl) {
  if ((!(stringp(lbl) && (al_len(lbl) >= 5n) && al_truthy(stringEqAt(lbl, 0n, "rt_"))))) {
    return null;
  } else {
    const c3 = al_at(lbl, 3n);
    return al_or(
      (() => {
        switch (c3) {
          case 97n:
          {
            return stringEqAt(lbl, 0n, "rt_acr_clo_");
          }
          case 99n:
          {
            return (
              al_truthy(stringEqAt(lbl, 0n, "rt_clo_"))
                ? (
                  al_bool((!(al_equal(lbl, "rt_clo_name")))) &&
                  al_bool((!(al_equal(lbl, "rt_clo_name_in_table"))))
                )
                : null
            );
          }
          case 100n:
          {
            return stringEqAt(lbl, 0n, "rt_d_");
          }
          case 104n:
          {
            return stringEqAt(lbl, 0n, "rt_has_");
          }
          case 111n:
          {
            return stringEqAt(lbl, 0n, "rt_opt_");
          }
          case 115n:
          {
            return stringEqAt(lbl, 0n, "rt_sa_");
          }
          case 118n:
          {
            return (al_equal(lbl, "rt_val_t") || al_equal(lbl, "rt_val_empty_str"));
          }
          default:
          {
            return null;
          }
        }
      })(),
      () => xavAmirRtDataGlobalP(lbl, c3)
    );
  }
}

/** Scan one MIR instruction list `insts` for D4a privileged ISA opcodes (`227..234`, `237`) with zero helper calls. */
// local
/** @param {string} fnName @param {bigint} idx @returns {(string | null)} */
function xavAmirUnprivD4aInsts(insts, fnName, idx) {
  if ((insts === null)) {
    return null;
  } else {
    const ins = head(insts);
    if ((pairp(ins) &&
      al_truthy((() => {
        const op = head(ins);
        return (
          al_truthy(fixnump(op))
            ? (al_bool((op >= 227n)) && (al_bool((op <= 234n)) || al_bool((op === 237n))))
            : null
        );
      })()))) {
      return (fnName + "@" + al_str(idx) + ": forbidden privileged ISA op in unprivileged AIR-bound MIR: " + al_str(head(ins)));
    } else {
      return xavAmirUnprivD4aInsts(tail(insts), fnName, al_wrap((idx + 1n)));
    }
  }
}

/** Reject any D4a privileged ISA opcode (`227..234`, `237`) across all MIR entries of an unprivileged AIR-bound dump. */
/** @returns {(string | null)} */
function xavAmirCheckUnprivD4aFns(mirFns) {
  if ((mirFns === null)) {
    return null;
  } else {
    const fe = head(mirFns);
    const t4 = (
      (pairp(fe) && pairp(tail(fe)) && pairp(tail(tail(fe))) && pairp(tail(tail(tail(fe)))))
        ? tail(tail(tail(tail(fe))))
        : null
    );
    const e = ((pairp(t4) && pairp(head(t4))) ? xavAmirUnprivD4aInsts(head(t4), al_str(head(fe)), 0n) : null);
    if ((!(e === null))) {
      return e;
    } else {
      return xavAmirCheckUnprivD4aFns(tail(mirFns));
    }
  }
}

/** True when x86-64 bounds-option value `bopts` enables linked-image CPU-feature FMA/F16C opcodes (`t` or odd bitmask). */
// local
/** @returns {boolean} */
function xavBoptsFpxP(bopts) {
  return (
    al_eq(bopts, true)
      ? true
      : (al_truthy(fixnump(bopts)) ? al_bool((!((bopts & 1n) === 0n))) : null)
  );
}

/** True when x86-64 bounds-option value `bopts` enables the narrow Typed Alien-S `l.isa` matrix under `--strict-unpriv`. */
// local
/** @returns {boolean} */
function xavBoptsPrivP(bopts) {
  return (al_truthy(fixnump(bopts)) ? al_bool((!((bopts & 2n) === 0n))) : null);
}

/**
 * Validate D4a privileged & entropy x86-64 MIR opcodes `227..237` (rejecting privileged ops under `--strict-unpriv`
 * unless `--allow-priv-isa` is also active).
 */
// local
/** @param {string} fnName @param {bigint} idx @param {boolean} strictP @param {boolean} allowPriv @param {bigint} op @param {bigint} alen @returns {(string | null)} */
function xavAmirCheckD4aIsa(ins, fnName, idx, strictP, allowPriv, op, alen) {
  if (((op === 235n) || (op === 236n))) {
    if (((alen === 2n) && al_truthy(xavRegOkP(xavI1(ins))))) {
      return null;
    } else {
      return (fnName + "@" + al_str(idx) + ": invalid rdrand/rdseed operand in op " + al_str(op));
    }
  } else if ((al_truthy(strictP) && (!al_truthy(allowPriv)))) {
    return (fnName + "@" + al_str(idx) + ": forbidden privileged ISA op under --strict-unpriv: " + al_str(op));
  } else if ((!(alen === 1n))) {
    return (fnName + "@" + al_str(idx) + ": unexpected operands on 0-arg op " + al_str(op));
  } else {
    return null;
  }
}

/** Validate 128-bit lane-selector AVX2 opcodes `257`/`258` and AVX `vcmppd` (`270`, 5-bit predicate `0..31`). */
// local
/** @param {string} fnName @param {bigint} idx @param {bigint} op @param {bigint} alen @returns {(string | null)} */
function xavAmirCheckAvx2Lane(ins, fnName, idx, op, alen) {
  if ((op === 257n)) {
    if (((alen === 5n) &&
      al_truthy(xavRegOkP(xavI1(ins))) &&
      al_truthy(xavRegOkP(xavI2(ins))) &&
      al_truthy(xavRegOkP(xavI3(ins))) &&
      al_truthy(fixnump(xavI4(ins))) &&
      ((xavI4(ins) === 0n) || (xavI4(ins) === 1n)))) {
      return null;
    } else {
      return (fnName + "@" + al_str(idx) + ": invalid vinserti128 operand in op 257");
    }
  } else if ((op === 270n)) {
    if (((alen === 5n) &&
      al_truthy(xavRegOkP(xavI1(ins))) &&
      al_truthy(xavRegOkP(xavI2(ins))) &&
      al_truthy(xavRegOkP(xavI3(ins))) &&
      al_truthy(fixnump(xavI4(ins))) &&
      (xavI4(ins) >= 0n) &&
      (xavI4(ins) <= 31n))) {
      return null;
    } else {
      return (fnName + "@" + al_str(idx) + ": invalid vcmppd operand in op 270");
    }
  } else if (((alen === 4n) &&
    al_truthy(xavRegOkP(xavI1(ins))) &&
    al_truthy(xavRegOkP(xavI2(ins))) &&
    al_truthy(fixnump(xavI3(ins))) &&
    ((xavI3(ins) === 0n) || (xavI3(ins) === 1n)))) {
    return null;
  } else {
    return (fnName + "@" + al_str(idx) + ": invalid vextracti128 operand in op 258");
  }
}

/**
 * Check structure and operand bounds for AIR-emitted x86-64 MIR via O(1) `case op` dispatch.
 * Handles extended opcodes (AIR SIMD 164..176, FSGSBASE 177..178, paddb 179, movdqu-xrip 180, pcmpgtb 181, ror r64 183,
 * minsd/maxsd 184..185, I/O fences 186, scale-1 SIB qword load/store 187/188, tzcnt 189, SIB qword read-modify-write 190, align32 191,
 * SSE SIB movsd/movss 196/197, SIB vector moves 210/211, AVX2 int 249..260; rejects Win64
 * probe 182); label ops route to `xav-amir-check-inst-labels`.
 */
/** @template V @param {string} fnName @param {bigint} idx @param {ReadonlyMap<string, V>} localLbls @param {XaiStrSet} fnEntries @param {XaiStrSet} codeLbls @param {boolean} strictP */
function xavAmirCheckInstBounds(ins, fnName, idx, localLbls, fnEntries, codeLbls, strictP, bopts) {
  if ((!pairp(ins))) {
    return (fnName + "@" + al_str(idx) + ": MIR instruction is not a list");
  } else {
    const op = head(ins);
    const alen = xavListLen(ins);
    if (((!numberp(op)) ||
      (op < 0n) ||
      (op > 272n) ||
      (op === 146n) ||
      (op === 147n) ||
      (op === 149n) ||
      (op === 182n))) {
      return (fnName + "@" + al_str(idx) + ": MIR opcode out of range 0..272: " + al_str(op));
    } else {
      switch (op) {
        case 0n:
        case 5n:
        case 6n:
        case 7n:
        case 8n:
        case 9n:
        case 15n:
        case 16n:
        case 17n:
        case 47n:
        case 180n:
        {
          return xavAmirCheckInstLabels(ins, fnName, idx, localLbls, fnEntries, codeLbls, strictP, op, alen);
        }
        case 177n:
        case 178n:
        {
          if ((!((alen === 2n) && al_truthy(xavRegOkP(xavI1(ins)))))) {
            return (fnName + "@" + al_str(idx) + ": invalid FSGSBASE reg operand in op " + al_str(op));
          } else if ((op === 177n)) {
            return (fnName + "@" + al_str(idx) + ": forbidden rdgsbase: the GS base is the thread-context pointer");
          } else {
            return (fnName + "@" + al_str(idx) + ": forbidden wrgsbase: the GS base is the thread-context pointer");
          }
        }
        case 164n:
        case 165n:
        case 166n:
        case 167n:
        case 168n:
        case 169n:
        case 170n:
        case 173n:
        case 214n:
        case 256n:
        case 259n:
        case 260n:
        case 271n:
        case 272n:
        {
          if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavRegOkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid SIMD reg-reg operand in op " + al_str(op));
          }
        }
        case 263n:
        {
          if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavRegOkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid reg-reg operand in op 263");
          }
        }
        case 171n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavI32OkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid vpmovsxdq-ym operand in op 171");
          }
        }
        case 215n:
        case 216n:
        case 225n:
        case 226n:
        {
          return xavCheckFpxInst(ins, fnName, idx, op, alen);
        }
        case 217n:
        case 218n:
        case 219n:
        case 220n:
        case 221n:
        case 222n:
        case 223n:
        case 224n:
        {
          return xavCheckFpxInst(ins, fnName, idx, op, alen);
        }
        case 172n:
        case 174n:
        case 175n:
        case 176n:
        case 212n:
        case 213n:
        case 249n:
        case 250n:
        case 251n:
        case 252n:
        case 264n:
        case 268n:
        case 269n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid VEX yyy operand in op " + al_str(op));
          }
        }
        case 40n:
        case 42n:
        case 44n:
        case 187n:
        case 120n:
        case 246n:
        case 247n:
        {
          if ((!(((alen === 4n) || (alen === 5n)) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))) &&
            ((alen === 4n) || al_truthy(xavI32OkP(xavI4(ins))))))) {
            return (fnName + "@" + al_str(idx) + ": invalid SIB load operand in op " + al_str(op));
          } else if ((xavI3(ins) === 4n)) {
            return (fnName + "@" + al_str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + al_str(op));
          } else {
            return null;
          }
        }
        case 196n:
        case 197n:
        {
          if ((!((alen === 6n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))) &&
            al_truthy(xavI32OkP(xavI4(ins))) &&
            al_truthy(fixnump(nth(5n, ins))) &&
            (nth(5n, ins) >= 0n) &&
            (nth(5n, ins) <= 3n)))) {
            return (fnName + "@" + al_str(idx) + ": invalid SSE SIB load operand in op " + al_str(op));
          } else if ((xavI3(ins) === 4n)) {
            return (fnName + "@" + al_str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + al_str(op));
          } else {
            return null;
          }
        }
        case 210n:
        case 211n:
        {
          if ((!((alen === 7n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))) &&
            al_truthy(xavI32OkP(xavI4(ins))) &&
            al_truthy(fixnump(xavI5(ins))) &&
            (xavI5(ins) >= 0n) &&
            (xavI5(ins) <= 3n) &&
            al_truthy(fixnump(nth(6n, ins))) &&
            (nth(6n, ins) >= 0n) &&
            (nth(6n, ins) <= 3n)))) {
            return (fnName + "@" + al_str(idx) + ": invalid SIB vector move operand in op " + al_str(op));
          } else if ((((op === 211n) ? xavI2(ins) : xavI3(ins)) === 4n)) {
            return (fnName + "@" + al_str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + al_str(op));
          } else {
            return null;
          }
        }
        case 41n:
        case 43n:
        case 45n:
        case 188n:
        case 248n:
        {
          if ((!(((alen === 4n) || (alen === 5n)) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))) &&
            ((alen === 4n) || al_truthy(xavI32OkP(xavI4(ins))))))) {
            return (fnName + "@" + al_str(idx) + ": invalid SIB store operand in op " + al_str(op));
          } else if ((xavI2(ins) === 4n)) {
            return (fnName + "@" + al_str(idx) + ": forbidden rsp (reg 4) as SIB index in op " + al_str(op));
          } else {
            return null;
          }
        }
        case 140n:
        {
          if (((alen === 3n) && al_truthy(xavValidCcP(xavI1(ins))) && al_truthy(xavRegOkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid setcc operand in op 140");
          }
        }
        case 141n:
        {
          if (((alen === 2n) && al_truthy(xavRegOkP(xavI1(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid movzx-rb operand in op 141");
          }
        }
        case 142n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavI32OkP(xavI2(ins))) &&
            al_truthy(xavI32OkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid mov-mi64 operand in op 142");
          }
        }
        case 143n:
        case 245n:
        case 261n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavI32OkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid movsx/movzx-rm operand in op " + al_str(op));
          }
        }
        case 144n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavI32OkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid mov-mr16 operand in op 144");
          }
        }
        case 145n:
        {
          if (((alen === 4n) &&
            al_truthy(fixnump(xavI1(ins))) &&
            ((xavI1(ins) === 8n) || (xavI1(ins) === 16n) || (xavI1(ins) === 32n)) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid movsx-rr operand in op 145");
          }
        }
        case 148n:
        {
          if ((!((alen === 6n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))) &&
            al_truthy(fixnump(xavI4(ins))) &&
            (xavI4(ins) >= 0n) &&
            (xavI4(ins) <= 3n) &&
            al_truthy(xavI32OkP(xavI5(ins)))))) {
            return (fnName + "@" + al_str(idx) + ": invalid lea-sib operand in op 148");
          } else if ((xavI3(ins) === 4n)) {
            return (fnName + "@" + al_str(idx) + ": forbidden rsp (reg 4) as lea-sib index in op 148");
          } else {
            return null;
          }
        }
        case 150n:
        {
          if (((alen === 3n) && al_truthy(xavI32OkP(xavI1(ins))) && al_truthy(xavI32OkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid mov-gsi64 operand in op 150");
          }
        }
        case 151n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavI32OkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid movdqu-mx operand in op 151");
          }
        }
        case 152n:
        case 153n:
        case 154n:
        case 156n:
        case 158n:
        case 159n:
        case 160n:
        case 179n:
        case 181n:
        case 184n:
        case 185n:
        case 192n:
        case 193n:
        case 194n:
        case 195n:
        case 198n:
        case 199n:
        case 200n:
        case 201n:
        case 202n:
        case 203n:
        case 204n:
        case 205n:
        case 206n:
        case 208n:
        case 209n:
        case 240n:
        case 241n:
        case 242n:
        {
          if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavRegOkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid SSE/SHA-NI reg-reg operand in op " + al_str(op));
          }
        }
        case 155n:
        case 157n:
        case 239n:
        case 253n:
        case 254n:
        case 255n:
        case 262n:
        case 265n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(fixnump(xavI3(ins))) &&
            (xavI3(ins) >= 0n) &&
            (xavI3(ins) <= 255n))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid SSE/SSSE3 xxi imm8 operand in op " + al_str(op));
          }
        }
        case 257n:
        case 258n:
        case 270n:
        {
          return xavAmirCheckAvx2Lane(ins, fnName, idx, op, alen);
        }
        case 161n:
        case 162n:
        {
          if (((alen === 4n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid scalar FMA operands");
          }
        }
        case 163n:
        {
          if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavRegOkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid xor-rr32 operands");
          }
        }
        case 53n:
        {
          if (al_truthy(strictP)) {
            return (fnName + "@" + al_str(idx) + ": forbidden raw syscall under --strict-unpriv");
          } else {
            return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
          }
        }
        case 227n:
        case 228n:
        case 229n:
        case 230n:
        case 231n:
        case 232n:
        case 233n:
        case 234n:
        case 235n:
        case 236n:
        case 237n:
        {
          return xavAmirCheckD4aIsa(ins, fnName, idx, strictP, xavBoptsPrivP(bopts), op, alen);
        }
        case 183n:
        {
          if (((alen === 3n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(fixnump(xavI2(ins))) &&
            (xavI2(ins) >= 0n) &&
            (xavI2(ins) <= 63n))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": rotate immediate out of 0..63 in op 183");
          }
        }
        case 186n:
        {
          if (((alen === 2n) && al_truthy(fixnump(xavI1(ins))) && (xavI1(ins) >= 0n) && (xavI1(ins) <= 2n))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": fence kind out of 0..2 in op 186");
          }
        }
        case 190n:
        {
          if ((!((alen === 6n) &&
            al_truthy(xavRegOkP(xavI1(ins))) &&
            al_truthy(xavRegOkP(xavI2(ins))) &&
            al_truthy(xavRegOkP(xavI3(ins))) &&
            al_truthy(xavI32OkP(xavI4(ins))) &&
            al_truthy(fixnump(xavI5(ins))) &&
            (xavI5(ins) >= 23n) &&
            (xavI5(ins) <= 27n)))) {
            return (fnName + "@" + al_str(idx) + ": invalid SIB read-modify-write operand in op 190");
          } else if ((xavI2(ins) === 4n)) {
            return (fnName + "@" + al_str(idx) + ": forbidden rsp (reg 4) as SIB index in op 190");
          } else {
            return null;
          }
        }
        case 191n:
        case 267n:
        {
          if (((alen === 1n) ||
            ((alen === 2n) &&
              al_truthy(fixnump(xavI1(ins))) &&
              (xavI1(ins) >= 0n) &&
              (xavI1(ins) <= ((op === 267n) ? 63n : 31n))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid align operand in op " + al_str(op));
          }
        }
        case 189n:
        {
          if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavRegOkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid tzcnt-rr operands");
          }
        }
        case 207n:
        case 238n:
        {
          if (((alen === 2n) && al_truthy(xavRegOkP(xavI1(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid unary reg operand in op " + al_str(op));
          }
        }
        case 266n:
        {
          if (((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavI32OkP(xavI2(ins))))) {
            return null;
          } else {
            return (fnName + "@" + al_str(idx) + ": invalid add32-ri operands");
          }
        }
        default:
        {
          return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
        }
      }
    }
  }
}

/** Label, branch-target and rip-relative checks of xav-amir-check-inst-bounds via O(1) `case op` dispatch. */
// local
/** @template V @param {readonly unknown[]} ins @param {string} fnName @param {bigint} idx @param {ReadonlyMap<string, V>} localLbls @param {XaiStrSet} fnEntries @param {XaiStrSet} codeLbls @param {boolean} strictP @param {bigint} alen */
function xavAmirCheckInstLabels(ins, fnName, idx, localLbls, fnEntries, codeLbls, strictP, op, alen) {
  switch (op) {
    case 0n:
    {
      if (((alen === 2n) && al_truthy(xavAmirRtReservedLblP(xavI1(ins))))) {
        return (fnName + "@" + al_str(idx) + ": forbidden label definition in a runtime-reserved namespace: " + al_str(xavI1(ins)));
      } else if (((alen === 2n) &&
        stringp(xavI1(ins)) &&
        (!(al_truthy(stringEqAt(xavI1(ins), 0n, "rt_")))) &&
        (!(al_truthy(xavAmirTextLblOkP(xavI1(ins), al_bool((idx === 0n)))))))) {
        return (fnName + "@" + al_str(idx) + ": forbidden label definition outside the user code namespaces: " + al_str(xavI1(ins)));
      } else {
        return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
      }
    }
    case 5n:
    case 6n:
    {
      if (((alen === 3n) &&
        al_truthy(xavValidCcP(xavI1(ins))) &&
        al_truthy(xavLblOperandOkP(xavI2(ins))) &&
        (!localLbls.has(xavLblKey(xavI2(ins)))) &&
        fnEntries.has(xavLblKey(xavI2(ins))))) {
        return null;
      } else if (((alen === 3n) && stringp(xavI2(ins)))) {
        const tgt = xavI2(ins);
        if (al_truthy(stringEqAt(tgt, 0n, "rt_"))) {
          if (al_equal(tgt, "rt_x64_wr_slow")) {
            return (fnName + "@" + al_str(idx) + ": forbidden conditional branch to call-only runtime leaf: " + tgt);
          } else if ((!(al_truthy((al_truthy(strictP) ? xavAmirRtStrictUnprivP(tgt) : xavAmirRtCallableP(tgt)))))) {
            return (fnName + "@" + al_str(idx) + ": forbidden conditional branch to non-user-callable runtime routine: " + tgt);
          } else {
            return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
          }
        } else if ((al_truthy(strictP) && al_truthy(xavAmirStrictCrossUnitLblP(tgt, fnEntries)))) {
          return (fnName + "@" + al_str(idx) + ": forbidden cross-unit conditional branch under --strict-unpriv: " + tgt);
        } else {
          return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
        }
      } else {
        return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
      }
    }
    case 7n:
    case 8n:
    case 9n:
    {
      if (((alen === 2n) && stringp(xavI1(ins)))) {
        const tgt = xavI1(ins);
        if (al_truthy(stringEqAt(tgt, 0n, "rt_"))) {
          if (al_truthy(xavAmirInternalUnwindP(tgt))) {
            return (fnName + "@" + al_str(idx) + ": forbidden branch/call to internal runtime unwind trampoline: " + tgt);
          } else if (al_truthy(xavAmirRtDataLblP(tgt))) {
            return (fnName + "@" + al_str(idx) + ": forbidden branch/call to a runtime data label: " + tgt);
          } else if (((!(op === 9n)) && al_equal(tgt, "rt_x64_wr_slow"))) {
            return (fnName + "@" + al_str(idx) + ": forbidden tail jump to call-only runtime leaf: " + tgt);
          } else if ((!al_truthy(xavAmirRtCallableFastP(tgt)))) {
            return (fnName + "@" + al_str(idx) + ": forbidden branch/call to non-user-callable runtime routine: " + tgt);
          } else if ((al_truthy(strictP) && (!al_truthy(xavAmirRtStrictUnprivFastP(tgt))))) {
            return (fnName + "@" + al_str(idx) + ": forbidden effectful runtime routine under --strict-unpriv: " + tgt);
          } else {
            return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
          }
        } else if ((al_truthy(strictP) && al_truthy(xavAmirStrictCrossUnitLblP(tgt, fnEntries)))) {
          return (fnName + "@" + al_str(idx) + ": forbidden cross-unit call/jump under --strict-unpriv: " + tgt);
        } else {
          return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
        }
      } else {
        return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
      }
    }
    case 15n:
    {
      if ((!((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavLblOperandOkP(xavI2(ins)))))) {
        return (fnName + "@" + al_str(idx) + ": invalid rip-load operand in op 15");
      } else if (al_truthy(xavAmirForbidLripP(xavI2(ins), localLbls))) {
        return (fnName + "@" + al_str(idx) + ": forbidden lea-rip of trap/unwind/non-local label: " + al_str(xavI2(ins)));
      } else if (al_truthy(xavAmirForeignCodeLblP(xavI2(ins), localLbls, fnEntries, codeLbls))) {
        return (fnName + "@" + al_str(idx) + ": rip-relative reference to another function's internal code label: " + al_str(xavI2(ins)));
      } else if ((!(al_truthy(xavAmirLripLblOkP(xavI2(ins), localLbls, fnEntries, codeLbls))))) {
        return (fnName + "@" + al_str(idx) + ": forbidden lea-rip of a label outside the user code and static data namespaces: " + al_str(xavI2(ins)));
      } else if ((al_truthy(strictP) && (!al_truthy(xavAmirCloStrictUnprivP(xavI2(ins)))))) {
        return (fnName + "@" + al_str(idx) + ": forbidden lea-rip of effectful builtin closure under --strict-unpriv: " + al_str(xavI2(ins)));
      } else if ((al_truthy(strictP) && al_truthy(xavAmirStrictCrossUnitLblP(xavI2(ins), fnEntries)))) {
        return (fnName + "@" + al_str(idx) + ": forbidden cross-unit lea-rip under --strict-unpriv: " + al_str(xavI2(ins)));
      } else {
        return null;
      }
    }
    case 16n:
    {
      if (((alen === 3n) && al_truthy(xavAmirForeignCodeLblP(xavI2(ins), localLbls, fnEntries, codeLbls)))) {
        return (fnName + "@" + al_str(idx) + ": rip-relative reference to another function's internal code label: " + al_str(xavI2(ins)));
      } else if (((alen === 3n) &&
        (!(al_truthy(xavAmirRripValLblP(xavI2(ins), codeLbls)))) &&
        (!(al_truthy(xavAmirRripRawLblP(xavI2(ins), codeLbls)))))) {
        return (fnName + "@" + al_str(idx) + ": forbidden mov-rrip of a label that is no value slot, flag or counter: " + al_str(xavI2(ins)));
      } else if ((al_truthy(strictP) &&
        (alen === 3n) &&
        al_truthy(xavAmirStrictCrossUnitLblP(xavI2(ins), fnEntries)))) {
        return (fnName + "@" + al_str(idx) + ": forbidden cross-unit mov-rrip under --strict-unpriv: " + al_str(xavI2(ins)));
      } else {
        return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
      }
    }
    case 17n:
    {
      if (((alen === 3n) && al_truthy(xavAmirForeignCodeLblP(xavI1(ins), localLbls, fnEntries, codeLbls)))) {
        return (fnName + "@" + al_str(idx) + ": rip-relative reference to another function's internal code label: " + al_str(xavI1(ins)));
      } else if (((alen === 3n) && (!(stringp(xavI1(ins)) && al_truthy(stringEqAt(xavI1(ins), 0n, "xpc_")))))) {
        return (fnName + "@" + al_str(idx) + ": forbidden mov-ripr to a label that is no profiling counter: " + al_str(xavI1(ins)));
      } else {
        return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
      }
    }
    case 47n:
    {
      if (((alen === 2n) &&
        al_truthy(xavLblOperandOkP(xavI1(ins))) &&
        (al_truthy((() => {
            const k = xavLblKey(xavI1(ins));
            return (al_bool(codeLbls.has(k)) && al_bool((!fnEntries.has(k))));
          })()) ||
          (stringp(xavI1(ins)) && al_truthy(xavAmirUserNsP(xavI1(ins), "xjtbl_"))) ||
          al_truthy(xavAmirForbidLripP(xavI1(ins), localLbls)) ||
          (!(al_truthy(xavAmirLripLblOkP(xavI1(ins), localLbls, fnEntries, codeLbls)))) ||
          (al_truthy(strictP) && (!al_truthy(xavAmirCloStrictUnprivP(xavI1(ins))))) ||
          (al_truthy(strictP) && al_truthy(xavAmirStrictCrossUnitLblP(xavI1(ins), fnEntries)))))) {
        return (fnName + "@" + al_str(idx) + ": quad-label data word names a non-entry code label or forbidden runtime label: " + al_str(xavI1(ins)));
      } else {
        return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
      }
    }
    case 180n:
    {
      if ((!((alen === 3n) && al_truthy(xavRegOkP(xavI1(ins))) && al_truthy(xavLblOperandOkP(xavI2(ins)))))) {
        return (fnName + "@" + al_str(idx) + ": invalid movdqu-xrip operand in op 180");
      } else if ((!(al_truthy(xavAmirStaticObjLblP(xavI2(ins), codeLbls))))) {
        return (fnName + "@" + al_str(idx) + ": forbidden movdqu-xrip of a non-static-data label: " + al_str(xavI2(ins)));
      } else if ((al_truthy(strictP) && al_truthy(xavAmirStrictCrossUnitLblP(xavI2(ins), fnEntries)))) {
        return (fnName + "@" + al_str(idx) + ": forbidden cross-unit movdqu-xrip under --strict-unpriv: " + al_str(xavI2(ins)));
      } else {
        return null;
      }
    }
    default:
    {
      return xavCheckInstBounds(ins, fnName, idx, localLbls, fnEntries);
    }
  }
}

/** Validate register indices, immediates, and jump/call targets for every lowered x86-64 MIR instruction in a function. */
/** @template V @param {readonly unknown[]} insts @param {bigint} idx @param {string} fnName @param {ReadonlyMap<string, V>} localLbls @param {XaiStrSet} fnEntries @param {XaiStrSet} codeLbls @param {boolean} strictP */
function xavAmirCheckBoundsLoop(insts, idx, fnName, localLbls, fnEntries, codeLbls, strictP, bopts) {
  if ((insts === null)) {
    return null;
  } else {
    const e = xavAmirCheckInstBounds(head(insts), fnName, idx, localLbls, fnEntries, codeLbls, strictP, bopts);
    if ((!(e === null))) {
      return e;
    } else {
      return xavAmirCheckBoundsLoop(tail(insts), al_wrap((idx + 1n)), fnName, localLbls, fnEntries, codeLbls, strictP, bopts);
    }
  }
}

/** True when `insts` contains any FMA3/F16C/SSE4.1/AVX-512VL+DQ opcode (`215`, `216`, `225`, `226`, `262`, `264`, `265`) requiring CPU feature guard proof. */
// local
/** @param {readonly unknown[]} insts @returns {boolean} */
function xavAmirHasFpxOpP(insts) {
  if ((insts === null)) {
    return null;
  } else if (al_truthy((() => {
    const op = head(head(insts));
    return (
      al_bool((op === 215n)) ||
      (
        al_bool((op === 216n)) ||
        (
          al_bool((op === 225n)) ||
          (
            al_bool((op === 226n)) ||
            (al_bool((op === 262n)) || (al_bool((op === 264n)) || al_bool((op === 265n))))
          )
        )
      )
    );
  })())) {
    return true;
  } else {
    return xavAmirHasFpxOpP(tail(insts));
  }
}

/** Read GPR `r`'s 3-bit feature-flag tag (`0` none, `1` `rt_has_avx2_fma`, `2` `rt_has_f16c`, `3` `rt_has_sse41`, `4` `rt_has_avx512vl_dq`) from packed mask `rm`. */
// local
/** @param {bigint} rm @param {bigint} r @returns {bigint} */
function xavFpxRmGet(rm, r) {
  return ((rm >> (al_wrap((r * 3n)) & 63n)) & 7n);
}

/** Set GPR `r`'s 3-bit feature-flag tag in packed mask `rm` to `v` (`0..4`). */
// local
/** @param {bigint} rm @param {bigint} r @param {bigint} v @returns {bigint} */
function xavFpxRmSet(rm, r, v) {
  const sh = al_wrap((r * 3n));
  return ((rm & (al_wrap((7n << (sh & 63n))) ^ 281474976710655n)) | al_wrap((v << (sh & 63n))));
}

/** Clear every GPR in `wmask` from packed 32-bit feature-flag register map `rm`. */
// local
/** @param {bigint} rm @param {bigint} wmask @param {bigint} r @returns {bigint} */
function xavFpxRmClrMask(rm, wmask, r) {
  if (((rm === 0n) || (wmask === 0n) || (r >= 16n))) {
    return rm;
  } else if (((wmask & 1n) === 0n)) {
    return xavFpxRmClrMask(rm, (wmask >> 1n), al_wrap((r + 1n)));
  } else {
    return xavFpxRmClrMask(xavFpxRmSet(rm, r, 0n), (wmask >> 1n), al_wrap((r + 1n)));
  }
}

/** Pointwise intersection of two packed feature-flag register maps `ra` and `rb`. */
// local
/** @param {bigint} ra @param {bigint} rb @param {bigint} r @param {bigint} acc @returns {bigint} */
function xavFpxRmMeet(ra, rb, r, acc) {
  if (((ra === 0n) || (rb === 0n) || (r >= 16n))) {
    return acc;
  } else {
    const va = xavFpxRmGet(ra, r);
    const vb = xavFpxRmGet(rb, r);
    return xavFpxRmMeet(ra, rb, al_wrap((r + 1n)), (((va > 0n) && (va === vb)) ? xavFpxRmSet(acc, r, va) : acc));
  }
}

/** Intersect two `[rbp+disp] -> flag-id` spill-slot maps at a CFG merge point. */
// local
/** @param {ReadonlyMap<unknown, unknown>} a @param {ReadonlyMap<unknown, unknown>} b @param {readonly unknown[]} ks @param {ReadonlyMap<unknown, unknown>} acc @returns {ReadonlyMap<unknown, unknown>} */
function xavFpxSmMeet(a, b, ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const va = (a.get(k) ?? null);
    const vb = (b.get(k) ?? null);
    return xavFpxSmMeet(a, b, tail(ks), (((!(va === null)) && al_equal(va, vb)) ? mapPut(acc, k, va) : acc));
  }
}

/** Drop every 8-byte spill slot in `sm` overlapping `[wdisp, wdisp + 8)`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} sm @param {readonly unknown[]} ks @param {bigint} wdisp @param {ReadonlyMap<unknown, unknown>} acc @returns {ReadonlyMap<unknown, unknown>} */
function xavFpxSmKill(sm, ks, wdisp, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const d = head(ks);
    return xavFpxSmKill(sm, tail(ks), wdisp, (
      ((d < al_wrap((wdisp + 8n))) && (al_wrap((d + 8n)) > wdisp))
        ? acc
        : mapPut(acc, d, (sm.get(d) ?? null))
    ));
  }
}

/** True when MIR opcode `op` never modifies EFLAGS on x86-64. */
// local
/** @param {bigint} op @returns {boolean} */
function xavFpxKeepFlagsP(op) {
  switch (op) {
    case 0n:
    case 1n:
    case 2n:
    case 3n:
    case 4n:
    case 5n:
    case 6n:
    case 7n:
    case 14n:
    case 15n:
    case 16n:
    case 17n:
    case 18n:
    case 19n:
    case 79n:
    case 80n:
    case 142n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when MIR opcode `op` writes no stack memory (safe to preserve `[rbp+disp]` spill-slot facts). */
// local
/** @param {bigint} op @returns {boolean} */
function xavFpxKeepSmP(op) {
  switch (op) {
    case 0n:
    case 1n:
    case 2n:
    case 4n:
    case 5n:
    case 6n:
    case 7n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 14n:
    case 15n:
    case 16n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 76n:
    case 79n:
    case 80n:
    case 82n:
    case 83n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 92n:
    case 93n:
    case 94n:
    case 95n:
    case 97n:
    case 140n:
    case 141n:
    case 163n:
    case 215n:
    case 216n:
    case 217n:
    case 218n:
    case 219n:
    case 220n:
    case 221n:
    case 222n:
    case 223n:
    case 224n:
    case 225n:
    case 226n:
    case 249n:
    case 250n:
    case 251n:
    case 252n:
    case 253n:
    case 254n:
    case 255n:
    case 256n:
    case 257n:
    case 258n:
    case 259n:
    case 260n:
    case 262n:
    case 263n:
    case 264n:
    case 265n:
    case 266n:
    case 268n:
    case 269n:
    case 270n:
    case 271n:
    case 272n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Sound abstract step of MIR feature-guard state `#(gm rm sm cc)` across one x86-64 MIR instruction `ins`. */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @returns {readonly unknown[]} */
function xavAmirFpxStep(st, ins) {
  const op = head(ins);
  const gm = al_at(st, 0n);
  const rm = al_at(st, 1n);
  const sm = al_at(st, 2n);
  const cc = al_at(st, 3n);
  switch (op) {
    case 0n:
    {
      return st;
    }
    case 16n:
    {
      const d = xavI1(ins);
      const lbl = xavI2(ins);
      const fid = (al_equal(lbl, "rt_has_avx2_fma") ? 1n : (al_equal(lbl, "rt_has_f16c") ? 2n : (al_equal(lbl, "rt_has_sse41") ? 3n : (al_equal(lbl, "rt_has_avx512vl_dq") ? 4n : 0n))));
      const sm1 = (((d === 4n) || (d === 5n)) ? new Map() : sm);
      return [gm, xavFpxRmSet(rm, d, fid), sm1, cc];
    }
    case 1n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      const sm1 = (((d === 4n) || (d === 5n)) ? new Map() : sm);
      return [gm, xavFpxRmSet(rm, d, xavFpxRmGet(rm, s)), sm1, cc];
    }
    case 3n:
    {
      const b = xavI1(ins);
      const disp = xavI2(ins);
      const s = xavI3(ins);
      if (((b === 5n) && al_truthy(fixnump(disp)))) {
        const v = xavFpxRmGet(rm, s);
        const sm0 = ((al_len(sm) === 0n) ? sm : xavFpxSmKill(sm, mapKeys(sm), disp, new Map()));
        return [gm, rm, ((v > 0n) ? mapPut(sm0, disp, v) : sm0), cc];
      } else {
        return [gm, rm, new Map(), cc];
      }
    }
    case 2n:
    {
      const d = xavI1(ins);
      const b = xavI2(ins);
      const disp = xavI3(ins);
      const v = (((b === 5n) && al_truthy(fixnump(disp))) ? al_map_get_or(sm, disp, 0n) : 0n);
      const sm1 = (((d === 4n) || (d === 5n)) ? new Map() : sm);
      return [gm, xavFpxRmSet(rm, d, v), sm1, cc];
    }
    case 28n:
    {
      const r1 = xavI1(ins);
      const r2 = xavI2(ins);
      return [gm, rm, sm, (al_equal(r1, r2) ? xavFpxRmGet(rm, r1) : 0n)];
    }
    case 10n:
    {
      return [gm, rm, sm, (al_equal(xavI2(ins), 0n) ? xavFpxRmGet(rm, xavI1(ins)) : 0n)];
    }
    case 9n:
    case 59n:
    {
      return [gm, 0n, new Map(), 0n];
    }
    default:
    {
      const [_rm, wmask, _xr, _xw] = xavAmirRwMasks(ins);
      const rm1 = xavFpxRmClrMask(rm, wmask, 0n);
      const sm1 = ((((wmask & 48n) === 0n) && al_truthy(xavFpxKeepSmP(op))) ? sm : new Map());
      const cc1 = (al_truthy(xavFpxKeepFlagsP(op)) ? cc : 0n);
      return [gm, rm1, sm1, cc1];
    }
  }
}

/** Meet two MIR feature-guard states `#(gm rm sm cc)` and propagate to instruction index `dst`. */
// local
/** @param {bigint} dst @param {readonly unknown[]} st @param {readonly unknown[]} states @param {readonly unknown[]} wl @returns {[readonly unknown[], readonly unknown[]]} */
function xavAmirFpxProp(dst, st, states, wl) {
  if (((dst < 0n) || (dst >= al_len(states)))) {
    return cons(states, wl);
  } else {
    const cur = al_at(states, dst);
    if ((cur === null)) {
      return cons(vecSet(states, dst, st), cons(dst, wl));
    } else {
      const gm = (al_at(cur, 0n) & al_at(st, 0n));
      const rm = xavFpxRmMeet(al_at(cur, 1n), al_at(st, 1n), 0n, 0n);
      const sm = (
        ((al_len(al_at(cur, 2n)) === 0n) || (al_len(al_at(st, 2n)) === 0n))
          ? new Map()
          : xavFpxSmMeet(al_at(cur, 2n), al_at(st, 2n), mapKeys(al_at(cur, 2n)), new Map())
      );
      const cc = ((al_at(cur, 3n) === al_at(st, 3n)) ? al_at(cur, 3n) : 0n);
      const jn = [gm, rm, sm, cc];
      if (al_equal(jn, cur)) {
        return cons(states, wl);
      } else {
        return cons(vecSet(states, dst, jn), cons(dst, wl));
      }
    }
  }
}

/** Propagate `st` to every target index in `tgts`, returning `(states1 . wl1)`. */
// local
/** @param {readonly unknown[]} tgts @param {readonly unknown[]} st @param {readonly unknown[]} states @param {readonly unknown[]} wl @returns {[readonly unknown[], readonly unknown[]]} */
function xavAmirFpxPropList(tgts, st, states, wl) {
  if ((tgts === null)) {
    return cons(states, wl);
  } else {
    const r = xavAmirFpxProp(head(tgts), st, states, wl);
    return xavAmirFpxPropList(tail(tgts), st, head(r), tail(r));
  }
}

/** Collect instruction indices of all jump-table targets listed in `jtbls`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} l2i @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavAmirFpxJtblIdxs(jtbls, l2i, acc) {
  if ((!pairp(jtbls))) {
    return acc;
  } else {
    const jt = head(jtbls);
    return xavAmirFpxJtblIdxs(tail(jtbls), l2i, (pairp(jt) ? xavAmirFpxJtblLbls(tail(jt), l2i, acc) : acc));
  }
}

/** Append resolved local indices for one jump table's target label list `lbls`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} l2i @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavAmirFpxJtblLbls(lbls, l2i, acc) {
  if ((!pairp(lbls))) {
    return acc;
  } else {
    const k = xavLblKey(head(lbls));
    return xavAmirFpxJtblLbls(tail(lbls), l2i, (l2i.has(k) ? cons((l2i.get(k) ?? null), acc) : acc));
  }
}

/** Build label->index map `l2i` over instruction vector `iv[i..n)`. */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {ReadonlyMap<unknown, unknown>} l2i @returns {ReadonlyMap<unknown, unknown>} */
function xavAmirFpxIndexLbls(iv, i, n, l2i) {
  if ((i >= n)) {
    return l2i;
  } else {
    const ins = al_at(iv, i);
    return xavAmirFpxIndexLbls(iv, al_wrap((i + 1n)), n, ((head(ins) === 0n) ? mapPut(l2i, xavLblKey(xavI1(ins)), i) : l2i));
  }
}

/** Collect local label indices whose address is taken via `(15 r lbl)` (conservative extra entries, e.g. catch handlers). */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {ReadonlyMap<unknown, unknown>} l2i @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavAmirFpxExtraEntries(iv, i, n, l2i, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_at(iv, i);
    if ((head(ins) === 15n)) {
      const k = xavLblKey(xavI2(ins));
      return xavAmirFpxExtraEntries(iv, al_wrap((i + 1n)), n, l2i, (l2i.has(k) ? cons((l2i.get(k) ?? null), acc) : acc));
    } else {
      return xavAmirFpxExtraEntries(iv, al_wrap((i + 1n)), n, l2i, acc);
    }
  }
}

/** Fixed-point forward MUST-analysis computing proven CPU-feature guard masks `(rt_has_avx2_fma=1, rt_has_f16c=2)`. */
// local
/** @param {readonly unknown[]} wl @param {readonly unknown[]} iv @param {bigint} n @param {ReadonlyMap<unknown, unknown>} l2i @param {readonly unknown[]} jtIdxs @param {readonly unknown[]} states @returns {readonly unknown[]} */
function xavAmirFpxWl(wl, iv, n, l2i, jtIdxs, states) {
  if ((wl === null)) {
    return states;
  } else {
    const i = head(wl);
    const rem = tail(wl);
    const st = al_at(states, i);
    const ins = al_at(iv, i);
    const op = head(ins);
    const st1 = xavAmirFpxStep(st, ins);
    const cc0 = al_at(st, 3n);
    if ((op === 21n)) {
      return xavAmirFpxWl(rem, iv, n, l2i, jtIdxs, states);
    } else if ((op === 7n)) {
      const k = xavLblKey(xavI1(ins));
      const r = (l2i.has(k) ? xavAmirFpxProp((l2i.get(k) ?? null), st1, states, rem) : cons(states, rem));
      return xavAmirFpxWl(tail(r), iv, n, l2i, jtIdxs, head(r));
    } else if (((op === 8n) || (op === 60n))) {
      const r = xavAmirFpxPropList(jtIdxs, st1, states, rem);
      return xavAmirFpxWl(tail(r), iv, n, l2i, jtIdxs, head(r));
    } else if (((op === 5n) || (op === 6n))) {
      const ccs = xavI1(ins);
      const k = xavLblKey(xavI2(ins));
      const gbit = ((cc0 > 0n) ? al_wrap((1n << (al_wrap((cc0 - 1n)) & 63n))) : 0n);
      const stT = (
        (al_equal(ccs, "ne") && (gbit > 0n))
          ? [(al_at(st1, 0n) | gbit), al_at(st1, 1n), al_at(st1, 2n), 0n]
          : st1
      );
      const stF = (
        (al_equal(ccs, "e") && (gbit > 0n))
          ? [(al_at(st1, 0n) | gbit), al_at(st1, 1n), al_at(st1, 2n), 0n]
          : st1
      );
      const r1 = xavAmirFpxProp(al_wrap((i + 1n)), stF, states, rem);
      const r2 = (l2i.has(k) ? xavAmirFpxProp((l2i.get(k) ?? null), stT, head(r1), tail(r1)) : r1);
      return xavAmirFpxWl(tail(r2), iv, n, l2i, jtIdxs, head(r2));
    } else if (((op === 9n) && al_truthy(xavTrapLabelP(xavI1(ins))))) {
      return xavAmirFpxWl(rem, iv, n, l2i, jtIdxs, states);
    } else {
      const r = xavAmirFpxProp(al_wrap((i + 1n)), st1, states, rem);
      return xavAmirFpxWl(tail(r), iv, n, l2i, jtIdxs, head(r));
    }
  }
}

/** Scan `iv[i..n)` verifying that every `215/216` (FMA3), `225/226` (F16C), `262` (SSE4.1), and `264/265` (AVX-512VL+DQ) instruction is dominated by its flag guard. */
// local
/** @param {readonly unknown[]} iv @param {readonly unknown[]} states @param {bigint} i @param {bigint} n @param {string} fnName @returns {(string | null)} */
function xavAmirFpxCheckSites(iv, states, i, n, fnName) {
  if ((i >= n)) {
    return null;
  } else {
    const op = head(al_at(iv, i));
    const need = (((op === 215n) || (op === 216n)) ? 1n : (((op === 225n) || (op === 226n)) ? 2n : ((op === 262n) ? 4n : (((op === 264n) || (op === 265n)) ? 8n : 0n))));
    if ((need === 0n)) {
      return xavAmirFpxCheckSites(iv, states, al_wrap((i + 1n)), n, fnName);
    } else {
      const st = al_at(states, i);
      const gm = ((st === null) ? 0n : al_at(st, 0n));
      if ((!((gm & need) === 0n))) {
        return xavAmirFpxCheckSites(iv, states, al_wrap((i + 1n)), n, fnName);
      } else {
        return (fnName + "@" + al_str(i) + ": numeric SIMD opcode " + al_str(op) + " requires proven " + ((need === 1n) ? "rt_has_avx2_fma" : ((need === 2n) ? "rt_has_f16c" : ((need === 4n) ? "rt_has_sse41" : "rt_has_avx512vl_dq"))) + " guard or byte-grounded CPU feature evidence");
      }
    }
  }
}

/** Fill vector `v` from list `xs` starting at index `i`. */
// local
/** @param {readonly unknown[]} xs @param {readonly unknown[]} v @param {bigint} i @unique v: (!vec any) @returns {readonly unknown[]} */
function xavAmirFpxL2v(xs, v, i) {
  if ((xs === null)) {
    return v;
  } else {
    return xavAmirFpxL2v(tail(xs), mapPut(v, i, head(xs)), al_wrap((i + 1n)));
  }
}

/** Verify MIR-level CPU feature guards for FMA3 (`215`/`216`) and F16C (`225`/`226`) ops when `--image` is not active. */
/** @param {readonly unknown[]} insts @param {string} fnName @returns {(string | null)} */
function xavAmirFpxGuardErr(insts, fnName, jtbls) {
  if ((!al_truthy(xavAmirHasFpxOpP(insts)))) {
    return null;
  } else {
    const n = xavListLen(insts);
    const iv = xavAmirFpxL2v(insts, new Array(al_idx(n)).fill(null), 0n);
    const l2i = xavAmirFpxIndexLbls(iv, 0n, n, new Map());
    const jtIdxs = xavAmirFpxJtblIdxs(jtbls, l2i, null);
    const seeds = cons(0n, xavAmirFpxExtraEntries(iv, 0n, n, l2i, null));
    const r0 = xavAmirFpxPropList(seeds, [0n, 0n, new Map(), 0n], new Array(al_idx(n)).fill(null), null);
    const states = xavAmirFpxWl(tail(r0), iv, n, l2i, jtIdxs, head(r0));
    return xavAmirFpxCheckSites(iv, states, 0n, n, fnName);
  }
}

/**
 * RW masks extending xav-inst-rw-masks for R5 opcodes 140..150 with direct O(1) handling of the top hot MIR opcodes
 * (avoiding a second dispatch into xav-inst-rw-masks on ~90% of instructions).
 */
function xavAmirRwMasks(ins) {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 20n:
    case 21n:
    case 75n:
    case 150n:
    case 186n:
    case 191n:
    case 267n:
    {
      return [0n, 0n, 0n, 0n];
    }
    case 1n:
    case 2n:
    case 14n:
    {
      return [xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 3n:
    {
      return [(xavBitm(xavI1(ins)) | xavBitm(xavI3(ins))), 0n, 0n, 0n];
    }
    case 4n:
    case 15n:
    case 16n:
    case 19n:
    case 70n:
    {
      return [0n, xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 10n:
    case 13n:
    case 18n:
    case 142n:
    {
      return [xavBitm(xavI1(ins)), 0n, 0n, 0n];
    }
    case 11n:
    case 12n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 266n:
    {
      const b = xavBitm(xavI1(ins));
      return [b, b, 0n, 0n];
    }
    case 22n:
    case 28n:
    case 263n:
    {
      return [(xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), 0n, 0n, 0n];
    }
    case 140n:
    {
      const b = xavBitm(xavI2(ins));
      return [b, b, 0n, 0n];
    }
    case 141n:
    {
      const b = xavBitm(xavI1(ins));
      return [b, b, 0n, 0n];
    }
    case 143n:
    case 245n:
    case 261n:
    {
      return [xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 144n:
    {
      return [(xavBitm(xavI1(ins)) | xavBitm(xavI3(ins))), 0n, 0n, 0n];
    }
    case 145n:
    {
      return [xavBitm(xavI3(ins)), xavBitm(xavI2(ins)), 0n, 0n];
    }
    case 148n:
    {
      return [(xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI1(ins)), 0n, 0n];
    }
    default:
    {
      return xavInstRwMasks(ins);
    }
  }
}

/** Memory access classification extending xav-mem-access-info for R5 opcodes 142..144 with direct hot-op fast paths. */
function xavAmirMemInfo(ins) {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 1n:
    case 4n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 14n:
    case 15n:
    case 16n:
    case 18n:
    case 19n:
    case 20n:
    case 21n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 266n:
    case 267n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 70n:
    case 71n:
    case 75n:
    case 76n:
    case 77n:
    case 140n:
    case 141n:
    case 145n:
    case 148n:
    case 150n:
    case 163n:
    case 186n:
    case 191n:
    {
      return [0n, 0n, 0n, 0n];
    }
    case 2n:
    {
      return [1n, xavI2(ins), xavI3(ins), 8n];
    }
    case 3n:
    case 142n:
    {
      return [3n, xavI1(ins), xavI2(ins), 8n];
    }
    case 143n:
    case 245n:
    {
      return [1n, xavI2(ins), xavI3(ins), 2n];
    }
    case 144n:
    {
      return [4n, xavI1(ins), xavI2(ins), 2n];
    }
    default:
    {
      return xavMemAccessInfo(ins);
    }
  }
}

/**
 * AIR MIR abstract state (14-element flat vector for O(1) indexed access):
 *   0: rsp           (int <= 0, multiple of 8)
 *   1: nslots        (int >= 0 from prologue push-i)
 *   2: flags         (bit 0=framed, 1=has-pushi, 2=rbp-saved, 3=rbx-saved, 4=r14-saved, 5=r15-saved,
 *                     6=rbx-dirty, 7=r14-dirty, 8=r15-dirty, 9=in-gc-pro, 10=running-count frame: prologue
 *                     header below meta-ngc, count stores (142 rbp -8 c) before safepoints, see xa-be-x64-gcd;
 *                     11=r9-catch-ptr: r9 holds a checked non-null catch-frame pointer from gs:[208];
 *                     12=mv-marker-ok: gs:[224]==rsp proven; 13=r11-mv-cnt: r11==gs:[216] while bit 12 set;
 *                     14=mv-regs-clean: rdx/rcx/r8 untouched since user call or catch-handler entry)
 *   3: alloc-mask    (16-bit mask of GPRs holding fresh heap ptrs from r12/rt_alloc or r12+8k)
 *   4: r12-bump      (16-bit mask of GPRs holding r12+8k / alloc+8k)
 *   5: vk            (32-bit packed value-kind: 0=uninit, 1=tagged, 2=raw, 3=any)
 *   6: raw-slots     (packed rbp-off -> t|'alloc|'nfx|'nfx-nil|'fx|'uninit|'clob|'adr slot tags, xav-rs-get / xav-rs-put)
 *   7: saved-offs    (nil when empty, or 5-element i64 vec [o3 o12 o13 o14 o15], 0 = absent)
 *   8: aux           (60-bit packed provenance masks: bits 0..15 = hdr-mask, bits 16..31 = fx-mask, bits 32..47 = untag-mask,
 *                     bits 48..59 = dec-mask of rax..r11, xav-amir-dec-has-p)
 *   9: nfx           (60-bit packed word: bits 0..15 MAY non-fixnum GPR mask [fxor], bits 16..31 MUST constant-7 GPR
 *                     mask `nilm` [fxand], bits 32..59 MUST constant-7 frame-slot mask `nilsm` [-16..-232] [fxand])
 *  10: fp-map        (HAMT map of GPR -> entry_rsp-relative i64 offset or 'raw for rbp/rsp-derived pointer copies;
 *                     keys 16..31 hold the catch-record provenance of GPR key-16, see xav-fpm-tc-kind; keys 32..34
 *                     the catch-chain facts, xav-fpm-drop-catch-facts; key 35 the catch stack, xav-amir-cstack-step;
 *                     keys 36 and 37 the local-code-label and exact-label-address GPR masks, xav-amir-llbl-step;
 *                     keys 38 and 39 no-heap-regs metadata/state, key 40 the function's allocated but unwritten stack
 *                     bytes, xav-fpm-us; never holds ubnds or slot-13 `cd`/R2-03 fields)
 *  11: ubnds         (HAMT map of GPR 0..15 -> exclusive unsigned upper bound u > 0)
 *  12: um            (16-bit bitmask of GPRs present in ubnds)
 *  13: cd            (57-bit packed call-clobber & R2-03 word, kept out of fp-map so P3's empty-fpm fast paths survive:
 *                     bits 0..15 call-clobbered dead GPR mask, 16..19 multi-value publication word `count | 8*bad`,
 *                     bit 20 sticky 'clob-spill marker, bits 21..36 R2-03 extra address-provenance GPR mask (`adr`),
 *                     bits 37..52 known non-nil non-fixnum GPR mask (`ptr60`), bit 53 sticky XMM taint (`k57`),
 *                     bit 54 sticky `xpc_*` counter taint (`k58`), bit 55 sticky writable-TC-word taint (`k59`),
 *                     bit 56 function-constant `need-ptr60` gate enabling `ptr60` / `'nfx-nil` refinement)
 *  14..17: cfa, cfb, cfm, cfe (closure CFI provenance, closure-environment identity and sandbox fuel facts, Section
 *                     9d in xa_irv_mir_policy.aln): built fail-closed here (every GPR forged and static-derived, no guard,
 *                     code-word, entry, environment or fuel proof, every frame and TC word forged) and set exactly by
 *                     xav-amir-mk-stf after each instruction.
 */
/** @param {bigint} rsp @param {bigint} nslots @param {bigint} flags @param {bigint} amask @param {bigint} r12b @param {bigint} vk @param {XaiRslotsMap} rslots @param {bigint} aux @param {bigint} nfx @param {XaiFpMap} fpm @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} cd @returns {XaiAmirSt} */
function xavAmirMkSt(rsp, nslots, flags, amask, r12b, vk, rslots, soffs, aux, nfx, fpm, ubnds, um, cd) {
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
    4294967295n,
    0n,
    sym("all"),
    0n
  ];
}

/** Call-clobbered dead GPR mask (bits 0..15) of a packed state slot-13 word (xav-amir-mk-st). */
// macro
function xavCdDead(cd) {
  return [sym("fxand"), cd, 65535n];
}

/** Multi-value publication word `count | 8*bad` (bits 16..19) of a packed state slot-13 word. */
// macro
function xavCdMv(cd) {
  return [sym("fxand"), [sym("fxshr"), cd, 16n], 15n];
}

/** Pack a state slot-13 word from its dead GPR mask, multi-value publication word, sticky `'clob`-spill bit 20, R2-03 bits 21..56, and bt-rr CF-only bit 57. */
/** @param {bigint} dead @param {bigint} mv @param {bigint} hi @returns {bigint} */
function xavCdPack(dead, mv, hi) {
  return (dead | (al_wrap((mv << 16n)) | (hi & 288230376150663168n)));
}

/**
 * Join two slot-13 words at a CFG merge: dead masks, spill bit, and R2-03 `adr`/`ptr60`/taint bits unite, while
 * multi-value publication words keep the larger proven count (more registers checked at `ret`) and either bad flag.
 */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xavCdJoin(a, b) {
  if ((a === b)) {
    return a;
  } else {
    const ma = xavCdMv(a);
    const mb = xavCdMv(b);
    const ka = (ma & 7n);
    const kb = (mb & 7n);
    const mv = (((ka > kb) ? ka : kb) | ((ma | mb) & 8n));
    return xavCdPack((xavCdDead(a) | xavCdDead(b)), mv, (a | b));
  }
}

/** Test whether register `r` is marked as holding a loaded heap-object header word in packed provenance mask `aux`. */
/** @param {bigint} aux @param {bigint} r @returns {boolean} */
function xavAmirHdrHasP(aux, r) {
  return al_bool((!((aux & xavBit(r)) === 0n)));
}

/** Test whether register `r` is proven to hold a fixnum (low 3 bits zero) in packed provenance mask `aux`. */
/** @param {bigint} aux @param {bigint} r @returns {boolean} */
function xavAmirFxHasP(aux, r) {
  return al_bool((!(((aux >> 16n) & xavBit(r)) === 0n)));
}

/** Test whether register `r` holds a proven untagged heap-object header pointer (`obj - 5|-2|-1`) in packed provenance mask `aux`. */
/** @param {bigint} aux @param {bigint} r @returns {boolean} */
function xavAmirUntagHasP(aux, r) {
  return al_bool((!(((aux >> 32n) & xavBit(r)) === 0n)));
}

/**
 * Test whether register `r` (rax..r11 only) holds a decoded fixnum in packed provenance mask `aux` (bits 48..59): the
 * `sar r, 3` of a fixnum candidate (xav-amir-fx-cand-p), or a `mov` copy of one, not rewritten since.
 */
/** @param {bigint} aux @param {bigint} r @returns {boolean} */
function xavAmirDecHasP(aux, r) {
  return (al_bool((r < 12n)) && al_bool((!(((aux >> 48n) & xavBit(r)) === 0n))));
}

/**
 * True when GPR `r` holds a tagged or any (1/3) word not known to be a non-fixnum (nfx): the operand the legacy
 * `sar d, 3; imul d, s` fixnum-product idiom (xav-update-vkind) trusts to be a fixnum.
 */
/** @param {bigint} vk @param {bigint} nfx @param {bigint} r @returns {boolean} */
function xavAmirFxCandP(vk, nfx, r) {
  const k = xavVkGet(vk, r);
  return ((al_bool((k === 1n)) || al_bool((k === 3n))) && al_bool((!(al_truthy(xavNfxP(nfx, r))))));
}

/**
 * True when `imul d, s` multiplies a decoded fixnum (xav-amir-dec-has-p) by a fixnum candidate: the product of the
 * legacy idiom, now also when the decoded operand was copied or other instructions ran between the `sar` and `imul`.
 */
/** @param {bigint} aux @param {bigint} vk @param {bigint} nfx @param {bigint} d @param {bigint} s @returns {boolean} */
function xavAmirDecProdP(aux, vk, nfx, d, s) {
  return al_or(
    (al_truthy(xavAmirDecHasP(aux, d)) ? xavAmirFxCandP(vk, nfx, s) : null),
    () => (al_truthy(xavAmirDecHasP(aux, s)) ? xavAmirFxCandP(vk, nfx, d) : null)
  );
}

/**
 * Decoded-fixnum mask (rax..r11 as bits 0..11) after `ins`: every register it writes loses its bit, then a
 * `sar r, 3` of a fixnum candidate sets r and a `mov d, s` copies s's bit to d (`notw`: the unwritten GPRs).
 */
/** @param {readonly unknown[]} ins @param {bigint} aux @param {bigint} vk @param {bigint} nfx @param {bigint} notw @returns {bigint} */
function xavAmirStepDec(ins, aux, vk, nfx, notw) {
  const op = head(ins);
  const d0 = ((aux >> 48n) & (notw & 4095n));
  const r = (((op === 36n) || (op === 1n)) ? xavI1(ins) : -1n);
  if (((!al_truthy(fixnump(r))) || (r < 0n) || (r >= 12n))) {
    return d0;
  } else if ((op === 36n)) {
    if ((al_equal(xavI2(ins), 3n) && al_truthy(xavAmirFxCandP(vk, nfx, r)))) {
      return (d0 | xavBit(r));
    } else {
      return d0;
    }
  } else if ((al_truthy(fixnump(xavI2(ins))) && al_truthy(xavAmirDecHasP(aux, xavI2(ins))))) {
    return (d0 | xavBit(r));
  } else {
    return d0;
  }
}

/** Pack 16-bit header-word (`hdr`), proven-fixnum (`fx`), and untagged header-pointer (`untag`) masks into one 48-bit `aux` word. */
/** @param {bigint} hdr @param {bigint} fx_2 @param {bigint} untag @returns {bigint} */
function xavAmirPackAux(hdr, fx_2, untag) {
  return ((hdr & 65535n) | (al_wrap(((fx_2 & 65535n) << 16n)) | al_wrap(((untag & 65535n) << 32n))));
}

/**
 * Check whether register `r` is a valid tagged heap-object pointer base for header untagging: tagged (1) or any (3)
 * kind (raw-classified non-heap words, see xav-amir-raw-load-p, never qualify) and not a stack, nursery or limit
 * register, a fresh allocation, a proven fixnum, a proven constant 7 (`nilm`), a loaded header word or an already-untagged header pointer (R2-03).
 */
/** @param {bigint} r @param {bigint} vk @param {bigint} amask @param {bigint} aux @param {bigint} nfx @returns {boolean} */
function xavAmirTagPtrBaseP(r, vk, amask, aux, nfx) {
  const k = xavVkGet(vk, r);
  return (
    al_bool((!(r === 4n))) &&
    (
      al_bool((!(r === 5n))) &&
      (
        al_bool((!(r === 12n))) &&
        (
          al_bool((!(r === 13n))) &&
          (
            al_bool(((amask & xavBit(r)) === 0n)) &&
            (
              (al_bool((k === 1n)) || al_bool((k === 3n))) &&
              (
                al_bool((!(al_truthy(xavAmirHdrHasP(aux, r))))) &&
                (
                  al_bool((!(al_truthy(xavAmirUntagHasP(aux, r))))) &&
                  (al_bool((!(al_truthy(xavAmirFxHasP(aux, r))))) && al_bool((!(al_truthy(xavNilmP(nfx, r))))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/**
 * Update packed header-word (`hdr`), proven-fixnum (`fx`), untagged header-pointer (`untag`), and decoded-fixnum (`dec`,
 * xav-amir-step-dec) register provenance masks across one MIR instruction to soundly allow fixnum math while blocking tag laundering.
 */
/** @param {readonly unknown[]} ins @param {bigint} prevAux @param {XaiAmirSt} st @param {bigint} wmask @returns {bigint} */
function xavAmirStepAux(ins, prevIns, prevAux, st, wmask) {
  const op = head(ins);
  const amask = al_at(st, 3n);
  const vk = al_at(st, 5n);
  const aux = al_at(st, 8n);
  const nfx = al_at(st, 9n);
  const fpm = al_at(st, 10n);
  const cd = al_at(st, 13n);
  const notw = ((wmask ^ 65535n) & 65535n);
  const h0 = (aux & notw);
  const fx0 = ((aux >> 16n) & notw);
  const u0 = ((aux >> 32n) & notw);
  const h1 = (((op === 2n) &&
    ((xavI3(ins) === -5n) || (xavI3(ins) === -2n) || (xavI3(ins) === -1n)) &&
    al_truthy(xavAmirTagPtrBaseP(xavI2(ins), vk, amask, aux, nfx))) ? (h0 | xavBitm(xavI1(ins))) : (((op === 2n) && (xavI3(ins) === 0n) && al_truthy(xavAmirUntagHasP(aux, xavI2(ins)))) ? (h0 | xavBitm(xavI1(ins))) : (((op === 1n) && al_truthy(xavAmirHdrHasP(aux, xavI2(ins)))) ? (h0 | xavBitm(xavI1(ins))) : h0)));
  const u1 = (((op === 11n) &&
    ((xavI2(ins) === -5n) || (xavI2(ins) === -2n) || (xavI2(ins) === -1n)) &&
    al_truthy(xavAmirTagPtrBaseP(xavI1(ins), vk, amask, aux, nfx))) ? (u0 | xavBitm(xavI1(ins))) : (((op === 12n) &&
    ((xavI2(ins) === 5n) || (xavI2(ins) === 2n) || (xavI2(ins) === 1n)) &&
    al_truthy(xavAmirTagPtrBaseP(xavI1(ins), vk, amask, aux, nfx))) ? (u0 | xavBitm(xavI1(ins))) : (((op === 14n) &&
    ((xavI3(ins) === -5n) || (xavI3(ins) === -2n) || (xavI3(ins) === -1n)) &&
    al_truthy(xavAmirTagPtrBaseP(xavI2(ins), vk, amask, aux, nfx))) ? (u0 | xavBitm(xavI1(ins))) : (((op === 1n) && al_truthy(xavAmirUntagHasP(aux, xavI2(ins)))) ? (u0 | xavBitm(xavI1(ins))) : u0))));
  const fx1 = (((op === 34n) &&
    (((xavI2(ins) & 63n) >= 3n) || al_truthy(xavAmirFxHasP(aux, xavI1(ins)))) &&
    (!(al_truthy(xavAmirAdrRegP(xavI1(ins), amask, aux, fpm, cd))))) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 4n) && al_equal(al_mod(xavI2(ins), 8n), 0n)) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 31n) &&
    ((xavI2(ins) & 7n) === 0n) &&
    (al_equal(xavI2(ins), 0n) ||
      ((!(al_truthy(xavAmirNfxPtrP(nfx, cd, xavI1(ins))))) &&
        (!(al_truthy(xavAmirAdrRegP(xavI1(ins), amask, aux, fpm, cd))))))) ? (fx0 | xavBitm(xavI1(ins))) : ((((op === 24n) || (op === 27n) || (op === 163n)) && (xavI1(ins) === xavI2(ins))) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 77n) &&
    (al_equal(al_mod(xavI3(ins), 8n), 0n) || al_truthy(xavAmirFxHasP(aux, xavI2(ins)))) &&
    (!(al_truthy(xavAmirAdrRegP(xavI2(ins), amask, aux, fpm, cd))))) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 1n) && al_truthy(xavAmirFxHasP(aux, xavI2(ins)))) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 37n) &&
    (!(al_truthy(xavAmirAdrRegP(xavI1(ins), amask, aux, fpm, cd)))) &&
    (!(al_truthy(xavAmirAdrRegP(xavI2(ins), amask, aux, fpm, cd)))) &&
    (al_truthy(xavAmirFxHasP(aux, xavI1(ins))) || al_truthy(xavAmirFxHasP(aux, xavI2(ins))))) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 26n) &&
    (!(al_truthy(xavAmirNfxPtrP(nfx, cd, xavI1(ins))))) &&
    (!(al_truthy(xavAmirNfxPtrP(nfx, cd, xavI2(ins))))) &&
    (!(al_truthy(xavAmirAdrRegP(xavI1(ins), amask, aux, fpm, cd)))) &&
    (!(al_truthy(xavAmirAdrRegP(xavI2(ins), amask, aux, fpm, cd)))) &&
    (al_truthy(xavAmirFxHasP(aux, xavI1(ins))) || al_truthy(xavAmirFxHasP(aux, xavI2(ins))))) ? (fx0 | xavBitm(xavI1(ins))) : ((((op === 23n) || (op === 24n) || (op === 25n) || (op === 27n)) &&
    al_truthy(xavAmirFxHasP(aux, xavI1(ins))) &&
    al_truthy(xavAmirFxHasP(aux, xavI2(ins)))) ? (fx0 | xavBitm(xavI1(ins))) : ((((op === 11n) || (op === 12n)) &&
    ((xavI2(ins) & 7n) === 0n) &&
    al_truthy(xavAmirFxHasP(aux, xavI1(ins)))) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 14n) && ((xavI3(ins) & 7n) === 0n) && al_truthy(xavAmirFxHasP(aux, xavI2(ins)))) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 148n) &&
    ((xavI5(ins) & 7n) === 0n) &&
    al_truthy(xavAmirFxHasP(aux, xavI2(ins))) &&
    (((xavI4(ins) === 3n) && (!(al_truthy(xavAmirAdrRegP(xavI3(ins), amask, aux, fpm, cd))))) ||
      al_truthy(xavAmirFxHasP(aux, xavI3(ins))))) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 12n) &&
    (xavI2(ins) === 8n) &&
    (!(prevIns === null)) &&
    (head(prevIns) === 35n) &&
    (xavI1(prevIns) === xavI1(ins)) &&
    (xavI2(prevIns) === 8n) &&
    al_truthy(xavAmirHdrHasP(prevAux, xavI1(ins)))) ? (fx0 | xavBitm(xavI1(ins))) : (((op === 14n) &&
    (xavI3(ins) === -8n) &&
    (!(prevIns === null)) &&
    (head(prevIns) === 35n) &&
    (xavI1(prevIns) === xavI2(ins)) &&
    (xavI2(prevIns) === 8n) &&
    al_truthy(xavAmirHdrHasP(prevAux, xavI2(ins)))) ? (fx0 | xavBitm(xavI1(ins))) : fx0))))))))))))));
  return (xavAmirPackAux(h1, fx1, u1) | al_wrap((xavAmirStepDec(ins, aux, vk, nfx, notw) << 48n)));
}

/**
 * Proven-fixnum provenance through the frame: an 8-byte `mov-rm` reload of an aligned slot tagged 'fx (last written
 * with a proven fixnum, see the AIR mov-mr rule) sets the destination's `fx` bit in packed provenance mask `aux`.
 */
/** @param {bigint} aux @param {readonly unknown[]} ins @param {bigint} rsp @param {boolean} framed @param {XaiRslotsMap} rslots @param {XaiFpMap} fpm @returns {bigint} */
function xavAmirFxSlotLoad(aux, ins, rsp, framed, rslots, fpm) {
  if (((!al_truthy(framed)) || (!(head(ins) === 2n)) || al_eq(rslots, 0n))) {
    return aux;
  } else {
    const be = xavFpBaseEa(xavI2(ins), rsp, framed, fpm);
    if ((!numberp(be))) {
      return aux;
    } else {
      const roff = al_wrap((al_wrap((be + xavI3(ins))) + 8n));
      if ((((roff & 7n) === 0n) && al_eq(xavRsGet(rslots, roff), sym("fx")))) {
        return (aux | al_wrap((xavBitm(xavI1(ins)) << 16n)));
      } else {
        return aux;
      }
    }
  }
}

/** Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its saved-status bit in the MIR abstract state flags. */
/** @param {bigint} r @returns {bigint} */
function xavAmirCsSavedBit(r) {
  switch (r) {
    case 3n:
    {
      return 8n;
    }
    case 14n:
    {
      return 16n;
    }
    case 15n:
    {
      return 32n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its dirty-status bit in the MIR abstract state flags. */
/** @param {bigint} r @returns {bigint} */
function xavAmirCsDirtyBit(r) {
  switch (r) {
    case 3n:
    {
      return 64n;
    }
    case 14n:
    {
      return 128n;
    }
    case 15n:
    {
      return 256n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** Expected negative rbp save offset for `r12` or `r13` declared by `fpm` key 38 (`nhr-meta`), or `0` when undeclared. */
/** @param {XaiFpMap} fpm @param {bigint} r @returns {bigint} */
function xavAmirNhrExpOff(fpm, r) {
  if ((al_len(fpm) === 0n)) {
    return 0n;
  } else {
    const meta = al_map_get_or(fpm, 38n, 0n);
    const q = ((r === 12n) ? ((meta >> 4n) & 15n) : ((r === 13n) ? (meta & 15n) : 0n));
    if ((q === 0n)) {
      return 0n;
    } else {
      return al_wrap((0n - al_wrap((q << 3n))));
    }
  }
}

/** True when `r12` (`r=12`) or `r13` (`r=13`) has been saved into its declared no-heap-regs frame slot. */
/** @param {XaiFpMap} fpm @param {bigint} r @returns {boolean} */
function xavAmirNhrSavedP(fpm, r) {
  return (
    al_bool((al_len(fpm) > 0n)) &&
    al_bool((!((al_map_get_or(fpm, 39n, 0n) & ((r === 12n) ? 1n : 2n)) === 0n)))
  );
}

/** True when either `r12` or `r13` is currently dirty (written since save and not yet restored). */
/** @param {XaiFpMap} fpm @returns {boolean} */
function xavAmirNhrDirtyP(fpm) {
  return (al_bool((al_len(fpm) > 0n)) && al_bool((!((al_map_get_or(fpm, 39n, 0n) & 12n) === 0n))));
}

/** True when `r` (`12` or `13`) is currently dirty in `fpm` key 39. */
/** @param {XaiFpMap} fpm @param {bigint} r @returns {boolean} */
function xavAmirNhrRegDirtyP(fpm, r) {
  return (
    al_bool((al_len(fpm) > 0n)) &&
    al_bool((!((al_map_get_or(fpm, 39n, 0n) & ((r === 12n) ? 4n : 8n)) === 0n)))
  );
}

/**
 * True when `r` (`12` or `13`) may still hold bits of the caller's heap register on some path: set by its save and by
 * a reload from its save slot, kept by a partial 8-bit `setcc` write (bits 8..63 stay the caller's), cleared by a full
 * 64-bit write (`(141 r)` zext included) and unioned at joins (xav-fpm-merge ORs key 39), so a branch that skips the
 * write still blocks the read after the join.
 */
/** @param {XaiFpMap} fpm @param {bigint} r @returns {boolean} */
function xavAmirNhrRegPartialP(fpm, r) {
  return (
    al_bool((al_len(fpm) > 0n)) &&
    al_bool((!((al_map_get_or(fpm, 39n, 0n) & ((r === 12n) ? 16n : 32n)) === 0n)))
  );
}

/** True when `fpm` declares an `r12` or `r13` no-heap-regs save slot (`fpm` key 38) that has not yet been saved. */
/** @param {XaiFpMap} fpm @returns {boolean} */
function xavAmirNhrUnsavedDeclP(fpm) {
  return (
    al_bool((al_len(fpm) > 0n)) &&
    (
      al_bool(fpm.has(38n)) &&
      (
        (
          al_bool((!(xavAmirNhrExpOff(fpm, 12n) === 0n))) &&
          al_bool((!(al_truthy(xavAmirNhrSavedP(fpm, 12n)))))
        ) ||
        (
          al_bool((!(xavAmirNhrExpOff(fpm, 13n) === 0n))) &&
          al_bool((!(al_truthy(xavAmirNhrSavedP(fpm, 13n)))))
        )
      )
    )
  );
}

/** True when runtime symbol `tgt` is proven non-allocating and free of `r12`/`r13` reads/writes. */
/** @param {string} tgt @param {XaiStrSet} strictNoalloc @returns {boolean} */
function xavAmirRtNhrSafeP(tgt, strictNoalloc) {
  return (
    (al_len(tgt) >= 3n)
      ? (
        al_truthy(stringEqAt(tgt, 0n, "rt_"))
          ? (
            al_bool(strictNoalloc.has(tgt)) &&
            (
              al_bool((!(al_equal(tgt, "rt_rem_slot")))) &&
              (
                al_bool((!(al_equal(tgt, "rt_w1d_in_nursery")))) &&
                (
                  al_bool((!(al_equal(tgt, "rt_w1d_vec_writable")))) &&
                  (
                    al_bool((!(al_equal(tgt, "rt_x64_wr_slow")))) &&
                    (
                      al_bool((!(al_equal(tgt, "rt_w1d_hash_seed")))) &&
                      al_bool((!(al_truthy(stringEqAt(tgt, 0n, "rt_arena_")))))
                    )
                  )
                )
              )
            )
          )
          : null
      )
      : null
  );
}

/** Collect local label definitions `(0 lbl)` of one MIR function into a lookup map. */
// local
/** @param {readonly unknown[]} insts @param {XaiStrSet} m @returns {XaiStrSet} */
function xavAmirNhrLocalLbls(insts, m) {
  if ((insts === null)) {
    return m;
  } else {
    const ins = head(insts);
    return xavAmirNhrLocalLbls(tail(insts), ((pairp(ins) && (head(ins) === 0n)) ? mapPut(m, xavLblKey(nth(1n, ins)), true) : m));
  }
}

/**
 * Explicit audited allow-list of strictly non-returning pure hardware/bounds fatal traps: every routine in this list
 * tailcalls `rt_fatal_str` (`src/xa_air_rt_core.aln` / `src/xa_air_rt_w2_sb_iso.aln`), which unconditionally calls
 * `exit_group(1)` (uncatchable) when `tc.sandbox == 0` and `act_catch == 0` (guaranteed in closed-world `--strict-unpriv`
 * no-TC dumps where `xav-amir-dump-no-tc-p` holds) and never resumes any caller on Tier-A unwinds either. Compact
 * unframed `push r12/r13` callers are gated strictly to closed-world no-TC dumps (`closed-fatal-ok`).
 */
/** @param {string} tgt @returns {boolean} */
function xavAmirIpraNoreturnP(tgt) {
  return (
    al_equal(tgt, "rt_prim_oob") ||
    (
      al_equal(tgt, "rt_prim_oob_val") ||
      (
        al_equal(tgt, "rt_div_zero") ||
        (
          al_equal(tgt, "rt_gc_oom") ||
          (
            al_equal(tgt, "rt_fatal") ||
            (
              al_equal(tgt, "rt_fatal_str") ||
              (
                al_equal(tgt, "rt_err_pair") ||
                (
                  al_equal(tgt, "rt_err_pair_val") ||
                  (
                    al_equal(tgt, "rt_err_not_num") ||
                    (
                      al_equal(tgt, "rt_err_not_num_val") ||
                      (
                        al_equal(tgt, "rt_err_not_str") ||
                        (
                          al_equal(tgt, "rt_err_not_str_val") ||
                          (
                            al_equal(tgt, "rt_err_not_vec") ||
                            (
                              al_equal(tgt, "rt_err_arity") ||
                              (
                                al_equal(tgt, "rt_err_notfn") ||
                                (
                                  al_equal(tgt, "rt_err_type") ||
                                  (
                                    al_equal(tgt, "rt_err_type_val") ||
                                    (
                                      al_equal(tgt, "rt_err_i64raw_ovf") ||
                                      (
                                        al_equal(tgt, "rt_err_not_map") ||
                                        (
                                          al_equal(tgt, "rt_err_not_slice") ||
                                          (
                                            al_equal(tgt, "rt_err_i32_rng") ||
                                            (al_equal(tgt, "rt_err_u8_rng") || al_equal(tgt, "rt_err_depth"))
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
  );
}

/**
 * Explicit audited allow-list of strictly non-returning `rt_fatal_str`-backed traps (which always call
 * `rt_restore_heap_regs` before any unwind or exit; excludes `rt_unwind_return`, `rt_b_error*`, `rt_sb_do_longjmp`,
 * `rt_sb_unwind*`, `rt_err_user`, and returning helpers like `rt_err_i64_msg`).
 */
/** @param {string} tgt @returns {boolean} */
function xavAmirNhrFatalTrapP(tgt) {
  return al_or(
    xavAmirIpraNoreturnP(tgt),
    () => (
      al_equal(tgt, "rt_sb_stack_err") ||
      (
        al_equal(tgt, "rt_sandbox_fuel_err") ||
        (
          al_equal(tgt, "rt_sandbox_stack_err") ||
          (
            al_equal(tgt, "rt_sandbox_mem_err") ||
            (
              al_equal(tgt, "rt_sb_cap_err") ||
              (
                al_equal(tgt, "rt_err_str_big") ||
                (
                  al_equal(tgt, "rt_err_str_big_val") ||
                  (
                    al_equal(tgt, "rt_err_i64_val") ||
                    (
                      al_equal(tgt, "rt_err_expects") ||
                      (
                        al_equal(tgt, "rt_err_arity_clo") ||
                        (
                          al_equal(tgt, "rt_err_len_type") ||
                          (
                            al_equal(tgt, "rt_err_vsz") ||
                            (
                              al_equal(tgt, "rt_err_not_f64") ||
                              (
                                al_equal(tgt, "rt_err_not_i64v") ||
                                (
                                  al_equal(tgt, "rt_err_not_f64v") ||
                                  (
                                    al_equal(tgt, "rt_err_not_f32v") ||
                                    (
                                      al_equal(tgt, "rt_err_not_i32v") ||
                                      (
                                        al_equal(tgt, "rt_err_not_u8v") ||
                                        (
                                          al_equal(tgt, "rt_err_f32add_len") ||
                                          (
                                            al_equal(tgt, "rt_err_i32add_len") ||
                                            (
                                              al_equal(tgt, "rt_err_nul") ||
                                              (
                                                al_equal(tgt, "rt_err_io") ||
                                                (
                                                  al_equal(tgt, "rt_err_f64_int") ||
                                                  (
                                                    al_equal(tgt, "rt_err_arena_depth") ||
                                                    (
                                                      al_equal(tgt, "rt_err_catch_depth") ||
                                                      (
                                                        al_equal(tgt, "rt_bad_ret") ||
                                                        (
                                                          al_equal(tgt, "rt_type_err") ||
                                                          (
                                                            al_equal(tgt, "rt_fx_ovf") ||
                                                            (
                                                              al_equal(tgt, "rt_oob_err") ||
                                                              (
                                                                al_equal(tgt, "rt_cap_err") ||
                                                                (
                                                                  al_equal(tgt, "rt_contract_err") ||
                                                                  (al_equal(tgt, "rt_io_err") || (al_equal(tgt, "rt_oom") || al_equal(tgt, "rt_bytes_notstr")))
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
  );
}

/** True when every target label string in `tgts` is a defined local label in `l2b`. */
// local
/** @returns {boolean} */
function xavAmirJtblTgtsLocalP(tgts, l2b) {
  if ((tgts === null)) {
    return true;
  } else if (((!pairp(tgts)) || (!stringp(head(tgts))) || (!l2b.has(xavLblKey(head(tgts)))))) {
    return null;
  } else {
    return xavAmirJtblTgtsLocalP(tail(tgts), l2b);
  }
}

/**
 * True when jump-table `tlbl` (in this unit's `xjtbl_` namespace) appears in function metadata `jtbls` and every
 * target label in that table is a local label in `l2b`.
 */
/** @returns {boolean} */
function xavAmirJtblMetaLocalP(jtbls, tlbl, l2b) {
  if (((!stringp(tlbl)) || (!(al_truthy(stringEqAt(tlbl, 0n, "xjtbl_")))) || (!pairp(jtbls)))) {
    return null;
  } else if ((pairp(head(jtbls)) && al_equal(head(head(jtbls)), tlbl))) {
    return (pairp(tail(head(jtbls))) ? xavAmirJtblTgtsLocalP(tail(head(jtbls)), l2b) : null);
  } else {
    return xavAmirJtblMetaLocalP(tail(jtbls), tlbl, l2b);
  }
}

/** Exact 2-element instruction predicate `(op a1)` for frame prologue matching. */
// local
/** @param {bigint} op @returns {boolean} */
function xavAmirIns2P(ins, op, a1) {
  return (
    pairp(ins) &&
    (
      al_bool((head(ins) === op)) &&
      (pairp(tail(ins)) && (al_equal(nth(1n, ins), a1) && al_bool((tail(tail(ins)) === null))))
    )
  );
}

/** Exact 3-element instruction predicate `(op a1 a2)` for frame prologue matching. */
// local
/** @param {bigint} op @returns {boolean} */
function xavAmirIns3P(ins, op, a1, a2) {
  return (
    pairp(ins) &&
    (
      al_bool((head(ins) === op)) &&
      (
        pairp(tail(ins)) &&
        (
          pairp(tail(tail(ins))) &&
          (
            al_equal(nth(1n, ins), a1) &&
            (al_equal(nth(2n, ins), a2) && al_bool((tail(tail(tail(ins))) === null)))
          )
        )
      )
    )
  );
}

/**
 * Payload bits (OR of every `(q12<<4)|q13`) of the valid framed `0x5A5A5A__` NHR headers that the frame prologues
 * `push rbp; mov rbp, rsp; push-i imm` of `insts` push, wherever they sit: at entry, behind the entry stack and fuel
 * guards, after a shrink-wrapped prefix of argument checks and early exits (xa-be-x64-shrink-wrap-ex) or on a cold-call
 * bridge (xa-be-x64-cold-call-wrap); 0 when there is none. Each header still binds only its own frame on its own paths:
 * fpm key 38 is set only by a header pushed in prologue position (xav-amir-step-pushi-pro), and the path-sensitive
 * step checks refuse every heap-register use outside such a frame.
 */
// local
/** @param {readonly unknown[]} insts @returns {bigint} */
function xavAmirNhrProHdr(insts) {
  return xavAmirNhrProHdrLoop(insts, 0n);
}

/** Loop of xav-amir-nhr-pro-hdr over every 3-instruction window of `insts`, OR-ing header payloads into `acc`. */
// local
/** @param {readonly unknown[]} insts @param {bigint} acc @returns {bigint} */
function xavAmirNhrProHdrLoop(insts, acc) {
  if ((!(pairp(insts) && pairp(tail(insts)) && pairp(tail(tail(insts)))))) {
    return acc;
  } else {
    const i2 = head(tail(tail(insts)));
    return xavAmirNhrProHdrLoop(tail(insts), (
      (al_truthy(xavAmirIns2P(head(insts), 18n, 5n)) &&
        al_truthy(xavAmirIns3P(head(tail(insts)), 1n, 5n, 4n)) &&
        pairp(i2) &&
        (head(i2) === 20n) &&
        pairp(tail(i2)) &&
        al_truthy(fixnump(nth(1n, i2))) &&
        (tail(tail(i2)) === null))
        ? (acc | xavAmirNhrHdrMeta(nth(1n, i2)))
        : acc
    ));
  }
}

/**
 * Scan unframed `insts` for ordered compact `push -> pop` pairs of `r12`/`r13` (rejecting any function containing
 * `push rbp`). Exact path-sensitive save-before-read/write and restore-before-exit enforcement runs unconditionally
 * in `xav-amir-verify-fn` (`xav-amir-step-regs` / `soffs` / `xav-amir-st-merge`).
 */
// local
/** @param {readonly unknown[]} insts @param {bigint} p12 @param {bigint} p13 @returns {bigint} */
function xavAmirNhrCompactMask(insts, p12, p13) {
  if ((!pairp(insts))) {
    return (((p12 === 3n) ? 4096n : 0n) | ((p13 === 3n) ? 8192n : 0n));
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : -1n);
    const a1 = ((pairp(ins) && pairp(tail(ins))) ? nth(1n, ins) : null);
    if (((op === 18n) && al_equal(a1, 5n))) {
      return 0n;
    } else {
      return xavAmirNhrCompactMask(tail(insts), (((op === 18n) && al_equal(a1, 12n)) ? (p12 | 1n) : (((op === 19n) && al_equal(a1, 12n) && (!((p12 & 1n) === 0n))) ? (p12 | 2n) : p12)), (((op === 18n) && al_equal(a1, 13n)) ? (p13 | 1n) : (((op === 19n) && al_equal(a1, 13n) && (!((p13 & 1n) === 0n))) ? (p13 | 2n) : p13)));
    }
  }
}

/**
 * Determine which heap registers (`r12`=4096, `r13`=8192) a function is eligible to borrow for `mir-nhr`: the
 * framed `0x5A5A5A__` header bits `q12`/`q13` (xav-amir-nhr-pro-hdr), or ordered unframed compact `push`/`pop` pairs.
 */
// local
/** @param {readonly unknown[]} insts @returns {bigint} */
function xavAmirNhrAllowedMask(insts) {
  const hm = xavAmirNhrProHdr(insts);
  if ((hm > 0n)) {
    return (((((hm >> 4n) & 15n) === 0n) ? 0n : 4096n) | (((hm & 15n) === 0n) ? 0n : 8192n));
  } else {
    return xavAmirNhrCompactMask(insts, 0n, 0n);
  }
}

/**
 * True when `insts` opens with the canonical pre-prologue entry stack guard
 * `@0: (0 nm) @1: (70 11 504) @2: (22 4 11) @3: (5 "be" "rt_sb_stack_err")` before any `r12`/`r13` save or write.
 */
// local
/** @param {readonly unknown[]} insts @param {string} nm @returns {boolean} */
function xavAmirNhrEntrySguardP(insts, nm) {
  return (
    pairp(insts)
      ? (
        pairp(tail(insts))
          ? (
            pairp(tail(tail(insts)))
              ? (
                pairp(tail(tail(tail(insts))))
                  ? (
                    al_truthy(xavAmirIns2P(nth(0n, insts), 0n, nm))
                      ? (
                        al_truthy(xavAmirIns3P(nth(1n, insts), 70n, 11n, 504n))
                          ? (
                            al_truthy(xavAmirIns3P(nth(2n, insts), 22n, 4n, 11n))
                              ? xavAmirIns3P(nth(3n, insts), 5n, "be", "rt_sb_stack_err")
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Scan one MIR function's instruction stream for independent MIR-level no-heap-regs eligibility; returns
 * `(values deps trap-kind)` where `deps` is `t` (no user-call deps), a callee-label list, or `nil` if disqualified,
 * and `trap-kind` is `0` (trap-free), `1` (pure IPRA-noreturn fatal traps only), or `2` (framed-NHR fatal traps).
 * Rejects out-of-range/reserved opcodes, syscall/`rep`/indirect-call/FSGSBASE ops, cross-block `op 60` jump tables
 * (`icache` `imap` uses 0-based `insts` indexing and `xav-amir-jtbl-find-mov` aborts on `op 9` or any dst write),
 * and `tk=2` header-dependent traps in functions lacking a framed `0x5A5A5A__` header (`has-framed-hdr`), except
 * the canonical pre-prologue entry stack guard at `@3` (`has-entry-sg`, whose caller-visible `tk=2` is still
 * enforced via `entry-sg-set` and whose post-push reachability is still rejected path-sensitively by `nhr-call-err`).
 */
// local
/** @param {readonly unknown[]} insts @param {bigint} idx @param {bigint} blkStart @param {XaiStrSet} l2b @param {XaiStrSet} strictNoalloc @param {bigint} allowR1213 @param {boolean} hasFramedHdr @param {boolean} hasEntrySg @param {bigint} tk */
function xavAmirNhrScanInsts(insts, idx, blkStart, imap, l2b, strictNoalloc, allowR1213, hasFramedHdr, hasEntrySg, jtbls, deps, tk) {
  if (((deps === null) || (insts === null))) {
    return [deps, tk];
  } else if ((!pairp(head(insts)))) {
    return [null, 0n];
  } else {
    const ins = head(insts);
    const op = head(ins);
    const nextBs = (
      (numberp(op) &&
        ((op === 0n) ||
          (op === 5n) ||
          (op === 6n) ||
          (op === 7n) ||
          (op === 8n) ||
          (op === 21n) ||
          (op === 60n)))
        ? al_wrap((idx + 1n))
        : blkStart
    );
    if (((!numberp(op)) ||
      (op < 0n) ||
      (op > 272n) ||
      (op === 146n) ||
      (op === 147n) ||
      (op === 149n) ||
      (op === 182n))) {
      return [null, 0n];
    } else {
      const [rmask, wmask, _xrm, _xwm] = xavAmirRwMasks(ins);
      const [d1, tk1] = (((op === 53n) ||
  (op === 54n) ||
  (op === 55n) ||
  (op === 243n) ||
  (op === 244n) ||
  (op === 59n) ||
  (op === 177n) ||
  (op === 178n)) ? [null, 0n] : ((op === 60n) ? (() => {
  const tlbl = (
    (pairp(jtbls) && (!(imap === null)))
      ? xavAmirJtblFindMov(imap, blkStart, al_wrap((idx - 1n)), xavI1(ins), 3n)
      : null
  );
  if (((!(tlbl === null)) && al_truthy(xavAmirJtblMetaLocalP(jtbls, tlbl, l2b)))) {
    return [deps, tk];
  } else {
    return [null, 0n];
  }
})() : (((op === 20n) && numberp(nth(1n, ins)) && (nth(1n, ins) > 0n) && (nth(1n, ins) < 65536n)) ? [null, 0n] : ((!((((rmask | wmask) & 12288n) & (allowR1213 ^ 65535n)) === 0n)) ? [null, 0n] : ((((op === 71n) || (op === 150n)) &&
  numberp(nth(1n, ins)) &&
  ((nth(1n, ins) === 208n) || (nth(1n, ins) === 70016n) || (nth(1n, ins) === 70024n))) ? [null, 0n] : (((op === 9n) || (op === 7n) || (op === 8n) || (op === 5n) || (op === 6n)) ? (() => {
  const tgt = (((op === 5n) || (op === 6n)) ? nth(2n, ins) : nth(1n, ins));
  if (((!(op === 9n)) && l2b.has(xavLblKey(tgt)))) {
    return [deps, tk];
  } else if ((!stringp(tgt))) {
    return [null, 0n];
  } else if (al_truthy(xavAmirIpraNoreturnP(tgt))) {
    return [deps, ((tk > 1n) ? tk : 1n)];
  } else if (al_truthy(xavAmirNhrFatalTrapP(tgt))) {
    if ((al_truthy(hasFramedHdr) || (allowR1213 === 0n))) {
      return [deps, 2n];
    } else if ((al_truthy(hasEntrySg) && (idx === 3n) && al_equal(tgt, "rt_sb_stack_err"))) {
      return [deps, tk];
    } else {
      return [null, 0n];
    }
  } else if (((al_len(tgt) >= 3n) && al_truthy(stringEqAt(tgt, 0n, "rt_")))) {
    if (((al_truthy(hasFramedHdr) || (allowR1213 === 0n)) &&
      al_truthy(xavAmirRtNhrSafeP(tgt, strictNoalloc)))) {
      return [deps, 2n];
    } else {
      return [null, 0n];
    }
  } else {
    return [cons(tgt, (al_eq(deps, true) ? null : deps)), tk];
  }
})() : [deps, tk]))))));
      return xavAmirNhrScanInsts(tail(insts), al_wrap((idx + 1n)), nextBs, imap, l2b, strictNoalloc, allowR1213, hasFramedHdr, hasEntrySg, jtbls, d1, tk1);
    }
  }
}

/**
 * Collect optimistic MIR no-heap-regs candidates (`cands`: fn -> body trap-kind `0`/`1`/`2`), user-callee edges,
 * `compact-set` (compact unframed candidates that borrow `r12`/`r13` without a framed `0x5A5A5A__` header), and
 * `entry-sg-set` (compact candidates with a canonical pre-prologue `rt_sb_stack_err` guard, caller-visible `tk=2`).
 */
// local
/** @param {readonly unknown[]} fents @param {XaiStrSet} strictNoalloc @param {ReadonlyMap<unknown, unknown>} icache @param {XaiStrIntMap} cands @param {readonly unknown[]} edges @param {XaiStrSet} compactSet @param {XaiStrSet} entrySgSet @returns {[XaiStrIntMap, readonly unknown[], XaiStrSet, XaiStrSet]} */
function xavAmirNhrInit(fents, strictNoalloc, icache, cands, edges, compactSet, entrySgSet) {
  if ((fents === null)) {
    return [cands, edges, compactSet, entrySgSet];
  } else {
    const fe = head(fents);
    const flen = (pairp(fe) ? xavListLen(fe) : -1n);
    const nm = ((flen >= 5n) ? al_str(nth(0n, fe)) : null);
    const ngc = ((flen >= 5n) ? nth(1n, fe) : 1n);
    const insts = ((flen >= 5n) ? nth(4n, fe) : null);
    const jtbls = ((flen === 6n) ? nth(5n, fe) : null);
    const imap = (
      ((!(nm === null)) && (!(icache === null)) && icache.has(nm))
        ? nth(1n, (icache.get(nm) ?? null))
        : null
    );
    if (((nm === null) || (!(ngc === 0n)))) {
      return xavAmirNhrInit(tail(fents), strictNoalloc, icache, cands, edges, compactSet, entrySgSet);
    } else {
      const hasFramedHdr = al_bool((xavAmirNhrProHdr(insts) > 0n));
      const allowR1213 = xavAmirNhrAllowedMask(insts);
      const isCompact = (al_bool((!al_truthy(hasFramedHdr))) && al_bool((!(allowR1213 === 0n))));
      const hasEntrySg = (al_truthy(isCompact) ? xavAmirNhrEntrySguardP(insts, nm) : null);
      const [deps, tk] = xavAmirNhrScanInsts(insts, 0n, 0n, imap, xavAmirNhrLocalLbls(insts, new Map()), strictNoalloc, allowR1213, hasFramedHdr, hasEntrySg, jtbls, true, 0n);
      return xavAmirNhrInit(tail(fents), strictNoalloc, icache, (al_truthy(deps) ? mapPut(cands, nm, tk) : cands), (pairp(deps) ? cons(cons(nm, deps), edges) : edges), ((al_truthy(deps) && al_truthy(isCompact)) ? mapPut(compactSet, nm, true) : compactSet), ((al_truthy(deps) && al_truthy(hasEntrySg)) ? mapPut(entrySgSet, nm, true) : entrySgSet));
    }
  }
}

/** True when every callee label in `ds` remains in `cands`. */
// local
/** @param {readonly unknown[]} ds @param {XaiStrIntMap} cands @returns {boolean} */
function xavAmirNhrDepsOkP(ds, cands) {
  if ((ds === null)) {
    return true;
  } else if ((!cands.has(head(ds)))) {
    return null;
  } else {
    return xavAmirNhrDepsOkP(tail(ds), cands);
  }
}

/** One GFP pruning sweep over MIR no-heap-regs call-graph edges. */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} cands @param {readonly unknown[]} keep @param {boolean} chg */
function xavAmirNhrPrunePass(edges, cands, keep, chg) {
  if ((edges === null)) {
    return [cands, keep, chg];
  } else {
    const e = head(edges);
    const nm = head(e);
    if ((!cands.has(nm))) {
      return xavAmirNhrPrunePass(tail(edges), cands, keep, chg);
    } else if (al_truthy(xavAmirNhrDepsOkP(tail(e), cands))) {
      return xavAmirNhrPrunePass(tail(edges), cands, cons(e, keep), chg);
    } else {
      return xavAmirNhrPrunePass(tail(edges), mapDel(cands, nm), keep, true);
    }
  }
}

/** Iterate MIR no-heap-regs GFP pruning to convergence, returning `(values surviving-cands surviving-edges)`. */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} cands @returns {[XaiStrIntMap, readonly unknown[]]} */
function xavAmirNhrFix(edges, cands) {
  const pr = xavAmirNhrPrunePass(edges, cands, null, null);
  if (al_truthy(nth(2n, pr))) {
    return xavAmirNhrFix(nth(1n, pr), nth(0n, pr));
  } else {
    return [nth(0n, pr), nth(1n, pr)];
  }
}

/**
 * Maximum caller-visible transitive trap kind (`0` < `1` < `2`) across callee labels `ds` in `cands`; callees
 * carrying a pre-prologue entry stack guard (`entry-sg-set`) expose caller-visible `tk=2`.
 */
// local
/** @param {readonly unknown[]} ds @param {XaiStrIntMap} cands @param {XaiStrSet} entrySgSet @param {bigint} acc @returns {bigint} */
function xavAmirNhrMaxTk(ds, cands, entrySgSet, acc) {
  if ((ds === null)) {
    return acc;
  } else {
    const v = (entrySgSet.has(head(ds)) ? 2n : al_map_get_or(cands, head(ds), 2n));
    return xavAmirNhrMaxTk(tail(ds), cands, entrySgSet, ((v > acc) ? v : acc));
  }
}

/** One LFP pass propagating caller-visible transitive trap kinds (`0`=trap-free, `1`=IPRA-noreturn fatal, `2`=framed-NHR fatal). */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} cands @param {XaiStrSet} entrySgSet @param {boolean} chg @returns {[XaiStrIntMap, boolean]} */
function xavAmirNhrTkPass(edges, cands, entrySgSet, chg) {
  if ((edges === null)) {
    return [cands, chg];
  } else {
    const e = head(edges);
    const nm = head(e);
    const ov = al_map_get_or(cands, nm, 2n);
    const nv = xavAmirNhrMaxTk(tail(e), cands, entrySgSet, ov);
    if ((nv === ov)) {
      return xavAmirNhrTkPass(tail(edges), cands, entrySgSet, chg);
    } else {
      return xavAmirNhrTkPass(tail(edges), mapPut(cands, nm, nv), entrySgSet, true);
    }
  }
}

/** Iterate NHR trap-kind LFP to convergence, failing closed to empty map if step cap expires. */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} cands @param {XaiStrSet} entrySgSet @param {bigint} steps @returns {XaiStrIntMap} */
function xavAmirNhrTkFix(edges, cands, entrySgSet, steps) {
  if ((steps <= 0n)) {
    return new Map();
  } else {
    const [c2, chg] = xavAmirNhrTkPass(edges, cands, entrySgSet, null);
    if (al_truthy(chg)) {
      return xavAmirNhrTkFix(edges, c2, entrySgSet, al_wrap((steps - 1n)));
    } else {
      return c2;
    }
  }
}

/**
 * Prune any compact `r12`/`r13`-borrowing candidate in `ks` whose converged body trap kind reached `2`
 * (header-dependent traps / `rt-nhr-safe`), returning `(values pruned-cands changed-p)`.
 */
// local
/** @param {readonly unknown[]} ks @param {XaiStrIntMap} cands @param {boolean} chg @returns {[XaiStrIntMap, boolean]} */
function xavAmirNhrDropCompactTk2(ks, cands, chg) {
  if ((ks === null)) {
    return [cands, chg];
  } else if ((cands.has(head(ks)) && (al_map_get_or(cands, head(ks), 0n) >= 2n))) {
    return xavAmirNhrDropCompactTk2(tail(ks), mapDel(cands, head(ks)), true);
  } else {
    return xavAmirNhrDropCompactTk2(tail(ks), cands, chg);
  }
}

/**
 * Promote every surviving entry-stack-guard function in `ks` to caller-visible `tk=2` in the final `mir-nhr` map
 * so `xav-amir-nhr-call-err` allows framed NHR callers while rejecting compact unframed `push r12/r13` callers.
 */
// local
/** @param {readonly unknown[]} ks @param {XaiStrIntMap} cands @returns {XaiStrIntMap} */
function xavAmirNhrMarkEntrySgTk2(ks, cands) {
  if ((ks === null)) {
    return cands;
  } else if (cands.has(head(ks))) {
    return xavAmirNhrMarkEntrySgTk2(tail(ks), mapPut(cands, head(ks), 2n));
  } else {
    return xavAmirNhrMarkEntrySgTk2(tail(ks), cands);
  }
}

/**
 * Joint GFP+LFP fixpoint: prune unreachable/disqualified callees, propagate transitive trap kinds, then drop any
 * compact `r12`/`r13` candidate with body `tk == 2` and re-prune cascading callers until convergence (fail closed on cap).
 */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} cands @param {XaiStrSet} compactSet @param {XaiStrSet} entrySgSet @param {bigint} steps @returns {XaiStrIntMap} */
function xavAmirNhrJointFix(edges, cands, compactSet, entrySgSet, steps) {
  if ((steps <= 0n)) {
    return new Map();
  } else {
    const [c1, e1] = xavAmirNhrFix(edges, cands);
    const c2 = (
      (e1 === null)
        ? c1
        : xavAmirNhrTkFix(e1, c1, entrySgSet, al_wrap((2n + al_wrap((4n * al_len(c1))))))
    );
    if ((al_len(compactSet) === 0n)) {
      return c2;
    } else {
      const [c3, chg] = xavAmirNhrDropCompactTk2(mapKeys(compactSet), c2, null);
      if (al_truthy(chg)) {
        return xavAmirNhrJointFix(e1, c3, compactSet, entrySgSet, al_wrap((steps - 1n)));
      } else {
        return c3;
      }
    }
  }
}

/**
 * Independently compute the map of MIR functions in `fents` proven free of allocation, unwinding traps, and unsaved
 * `r12`/`r13` use, mapping each qualifying function name to its caller-visible transitive trap kind (`0`=trap-free,
 * `1`=IPRA-noreturn fatal traps only, `2`=framed-NHR fatal traps or pre-prologue entry stack guard). Compact unframed
 * `r12`/`r13` candidates whose body transitive trap kind reaches `2` (and their cascading callers) are pruned.
 */
/** @param {readonly unknown[]} fents @param {XaiStrSet} strictNoalloc @param {ReadonlyMap<unknown, unknown>} icache @returns {XaiStrIntMap} */
function xavAmirComputeNhrSet(fents, strictNoalloc, icache) {
  const [c0, e0, cmp0, esg0] = xavAmirNhrInit(fents, strictNoalloc, icache, new Map(), null, new Map(), new Map());
  const res = (
    (e0 === null)
      ? (
        (al_len(cmp0) === 0n)
          ? c0
          : (() => {
            const [c1, _chg] = xavAmirNhrDropCompactTk2(mapKeys(cmp0), c0, null);
            return c1;
          })()
      )
      : xavAmirNhrJointFix(e0, c0, cmp0, esg0, al_wrap((2n + al_len(c0))))
  );
  if ((al_len(esg0) === 0n)) {
    return res;
  } else {
    return xavAmirNhrMarkEntrySgTk2(mapKeys(esg0), res);
  }
}

/** True when no instruction in `insts` writes `gs:` (TC/catch/sandbox state) or calls any sandbox/unwind routine. */
// local
/** @param {readonly unknown[]} insts @returns {boolean} */
function xavAmirInstsNoTcP(insts) {
  if ((insts === null)) {
    return true;
  } else if ((!pairp(head(insts)))) {
    return null;
  } else {
    const ins = head(insts);
    const op = head(ins);
    const tgt = (((op === 5n) || (op === 6n)) ? xavI2(ins) : (((op === 7n) || (op === 8n) || (op === 9n)) ? xavI1(ins) : null));
    if (((op === 71n) ||
      (op === 150n) ||
      (stringp(tgt) &&
        (al_equal(tgt, "rt_unwind_return") ||
          al_equal(tgt, "rt_b_error") ||
          al_equal(tgt, "rt_b_error_sb") ||
          al_truthy(stringEqAt(tgt, 0n, "rt_sb_")) ||
          al_truthy(stringEqAt(tgt, 0n, "rt_sandbox_")) ||
          al_truthy(stringEqAt(tgt, 0n, "rt_b_xa_jit_sandbox")))))) {
      return null;
    } else {
      return xavAmirInstsNoTcP(tail(insts));
    }
  }
}

/** True when the entire MIR dump contains zero `gs:` writes and zero sandbox/unwind calls (closed-world `no-tc` dump). */
/** @param {readonly unknown[]} fents @returns {boolean} */
function xavAmirDumpNoTcP(fents) {
  if ((fents === null)) {
    return true;
  } else if ((!(pairp(head(fents)) && (xavListLen(head(fents)) >= 5n)))) {
    return null;
  } else if ((!(al_truthy(xavAmirInstsNoTcP(nth(4n, head(fents))))))) {
    return null;
  } else {
    return xavAmirDumpNoTcP(tail(fents));
  }
}

/** Drop frame-local no-heap-regs metadata on frame teardown while retaining any unrestored `r12`/`r13` dirty bits. */
/** @param {XaiFpMap} fpm @returns {XaiFpMap} */
function xavAmirNhrTeardownFpm(fpm) {
  const f1 = (fpm.has(38n) ? mapDel(fpm, 38n) : fpm);
  const cs = (al_map_get_or(f1, 39n, 0n) & 12n);
  if ((cs === 0n)) {
    if (f1.has(39n)) {
      return mapDel(f1, 39n);
    } else {
      return f1;
    }
  } else {
    return mapPut(f1, 39n, cs);
  }
}

/** AIR GC-slot range: [-8*(nslots+1) .. -16] (slots 0..nslots-1; saved roots occupy first k slots!) */
/** @param {boolean} framed @param {boolean} hasPushi @param {bigint} nslots @param {bigint} off @returns {boolean} */
function xavAmirIsGcSlotP(framed, hasPushi, nslots, off) {
  return (
    al_truthy(framed)
      ? (
        al_truthy(hasPushi)
          ? (
            al_bool((nslots > 0n)) &&
            (al_bool((off <= -16n)) && al_bool((off >= al_wrap((-8n * al_wrap((nslots + 1n)))))))
          )
          : null
      )
      : null
  );
}

/** Taint every 8-byte aligned GC root slot overlapping `[lo, hi)` within `[gc-lo, -8)` as holding raw/unrooted data. */
/** @param {bigint} lo @param {bigint} hi @param {bigint} gcLo @param {XaiRslotsMap} rslots @returns {XaiRslotsMap} */
function xavAmirTaintGcRange(lo, hi, gcLo, rslots) {
  const alo = ((lo > gcLo) ? lo : gcLo);
  const ahi = ((hi < -8n) ? hi : -8n);
  if ((alo >= ahi)) {
    return rslots;
  } else {
    return xavTaintGcLoop(xavAlignDown8(alo), xavAlignDown8(al_wrap((ahi - 1n))), rslots);
  }
}

/**
 * Clip an AIR stack store span [lo, hi) below the frame header (-8) and apply coverage-aware raw tainting at any depth
 * (no floor: a raw spill far below the GC window must not leave a stale clean tag that a later 8-byte reload trusts).
 */
/** @param {bigint} lo @param {bigint} hi @param {XaiRslotsMap} rslots @returns {XaiRslotsMap} */
function xavAmirTaintStoreRange(lo, hi, rslots) {
  const ahi = ((hi < -8n) ? hi : -8n);
  if ((lo >= ahi)) {
    return rslots;
  } else {
    return xavTaintStoreLoop(xavAlignDown8(lo), xavAlignDown8(al_wrap((ahi - 1n))), lo, hi, rslots);
  }
}

/** Check whether any tainted stack offset in overflow map `ov` falls inside the active GC root-slot range. */
/** @param {XaiIntList} ks @param {XaiRslotsOv} ov @param {boolean} framed @param {boolean} hasPushi @param {bigint} nslots @returns {boolean} */
function xavAmirRslotsHasGcLoop(ks, ov, framed, hasPushi, nslots) {
  if ((ks === null)) {
    return null;
  } else if (al_truthy((() => {
    const v = (ov.get(head(ks)) ?? null);
    return (
      (!(al_eq(v, sym("nfx"))))
        ? (
          (!(al_eq(v, sym("nfx-nil"))))
            ? ((!(al_eq(v, sym("fx")))) ? xavAmirIsGcSlotP(framed, hasPushi, nslots, head(ks)) : null)
            : null
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xavAmirRslotsHasGcLoop(tail(ks), ov, framed, hasPushi, nslots);
  }
}

/** Fast-path check for whether any active GC root slot is currently tainted with raw/uninitialized data at a safepoint. */
/** @param {XaiRslotsMap} rslots @param {boolean} framed @param {boolean} hasPushi @param {bigint} nslots @returns {boolean} */
function xavAmirRslotsHasGcP(rslots, framed, hasPushi, nslots) {
  if (((!al_truthy(framed)) || (!al_truthy(hasPushi)) || (nslots <= 0n) || al_eq(rslots, 0n))) {
    return null;
  } else if (numberp(rslots)) {
    return xavRsWordBadP(rslots, 0n, 19n, nslots, nslots);
  } else {
    return al_or(
      xavRsWordBadP(head(rslots), 0n, 19n, nslots, nslots),
      () => al_or(
        ((nslots > 19n) ? xavRsWordBadP(head(tail(rslots)), 19n, 19n, nslots, nslots) : null),
        () => (() => {
          const ov = tail(tail(rslots));
          return ((al_len(ov) > 0n) ? xavAmirRslotsHasGcLoop(mapKeys(ov), ov, framed, hasPushi, nslots) : null);
        })()
      )
    );
  }
}

/** Map a callee-saved register (`3, 12, 13, 14, 15`) to its slot index `0..4` in the compact `soffs` vector, or `-1`. */
// local
/** @param {bigint} r @returns {bigint} */
function xavAmirSoffsIdx(r) {
  switch (r) {
    case 3n:
    {
      return 0n;
    }
    case 12n:
    {
      return 1n;
    }
    case 13n:
    {
      return 2n;
    }
    case 14n:
    {
      return 3n;
    }
    case 15n:
    {
      return 4n;
    }
    default:
    {
      return -1n;
    }
  }
}

/** Return the saved rbp-relative negative offset of callee-saved register `r` in `soffs`, or `0` if unsaved. */
/** @param {bigint} r @returns {bigint} */
function xavAmirSoffsGet(soffs, r) {
  if ((soffs === null)) {
    return 0n;
  } else {
    const si = xavAmirSoffsIdx(r);
    if ((si < 0n)) {
      return 0n;
    } else {
      return al_at(soffs, si);
    }
  }
}

/**
 * Record saved strictly negative offset `off < 0` for callee-saved register `r` in the 5-slot `soffs` vector.
 * Fails closed if a non-negative offset is ever passed (0 is reserved as the absent sentinel).
 */
/** @param {bigint} r @param {bigint} off */
function xavAmirSoffsPut(soffs, r, off) {
  if ((off >= 0n)) {
    throw new Error(("xav-amir-soffs-put: non-negative save offset " + al_str(off)));
  } else {
    const o0 = ((soffs === null) ? 0n : al_at(soffs, 0n));
    const o1 = ((soffs === null) ? 0n : al_at(soffs, 1n));
    const o2 = ((soffs === null) ? 0n : al_at(soffs, 2n));
    const o3 = ((soffs === null) ? 0n : al_at(soffs, 3n));
    const o4 = ((soffs === null) ? 0n : al_at(soffs, 4n));
    switch (r) {
      case 3n:
      {
        return [off, o1, o2, o3, o4];
      }
      case 12n:
      {
        return [o0, off, o2, o3, o4];
      }
      case 13n:
      {
        return [o0, o1, off, o3, o4];
      }
      case 14n:
      {
        return [o0, o1, o2, off, o4];
      }
      case 15n:
      {
        return [o0, o1, o2, o3, off];
      }
      default:
      {
        return soffs;
      }
    }
  }
}

/** Clear saved slot `r` from the 5-slot `soffs` vector, collapsing to `nil` when all five slots are absent. */
/** @param {bigint} r */
function xavAmirSoffsDel(soffs, r) {
  if ((soffs === null)) {
    return null;
  } else {
    const o0 = ((r === 3n) ? 0n : al_at(soffs, 0n));
    const o1 = ((r === 12n) ? 0n : al_at(soffs, 1n));
    const o2 = ((r === 13n) ? 0n : al_at(soffs, 2n));
    const o3 = ((r === 14n) ? 0n : al_at(soffs, 3n));
    const o4 = ((r === 15n) ? 0n : al_at(soffs, 4n));
    if (((o0 === 0n) && (o1 === 0n) && (o2 === 0n) && (o3 === 0n) && (o4 === 0n))) {
      return null;
    } else {
      return [o0, o1, o2, o3, o4];
    }
  }
}

/** Count how many callee-saved registers are recorded in `soffs` (`0..5`). */
/** @returns {bigint} */
function xavAmirSoffsCount(soffs) {
  if ((soffs === null)) {
    return 0n;
  } else {
    return al_wrap((((al_at(soffs, 0n) === 0n) ? 0n : 1n) + al_wrap((((al_at(soffs, 1n) === 0n) ? 0n : 1n) + al_wrap((((al_at(soffs, 2n) === 0n) ? 0n : 1n) + al_wrap((((al_at(soffs, 3n) === 0n) ? 0n : 1n) + ((al_at(soffs, 4n) === 0n) ? 0n : 1n)))))))));
  }
}

/** True when single saved slot `off` (0 = absent) overlaps half-open `[lo, hi)`. */
// local
/** @param {bigint} off @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xavSoffsSlotOvP(off, lo, hi) {
  return (al_bool((!(off === 0n))) && (al_bool((lo < al_wrap((off + 8n)))) && al_bool((hi > off))));
}

/** Check whether a stack write spanning `[lo, hi)` overlaps any 8-byte slot holding a saved callee-saved register. */
/** @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xavAmirSoffsOverlapP(soffs, lo, hi) {
  if ((soffs === null)) {
    return null;
  } else {
    return al_or(
      xavSoffsSlotOvP(al_at(soffs, 0n), lo, hi),
      () => al_or(
        xavSoffsSlotOvP(al_at(soffs, 1n), lo, hi),
        () => al_or(
          xavSoffsSlotOvP(al_at(soffs, 2n), lo, hi),
          () => al_or(
            xavSoffsSlotOvP(al_at(soffs, 3n), lo, hi),
            () => xavSoffsSlotOvP(al_at(soffs, 4n), lo, hi)
          )
        )
      )
    );
  }
}

/** Check whether a stack access spanning `[lo, hi)` overlaps any 8-byte slot holding saved `r12` or `r13`. */
/** @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xavAmirSoffsR1213OverlapP(soffs, lo, hi) {
  if ((soffs === null)) {
    return null;
  } else {
    return al_or(
      xavSoffsSlotOvP(al_at(soffs, 1n), lo, hi),
      () => xavSoffsSlotOvP(al_at(soffs, 2n), lo, hi)
    );
  }
}

/** True if any saved callee-saved slot [rbp+off..off+8) lies below nrsp (i.e. off < nrsp + 8). */
/** @param {bigint} nrspRbp @returns {boolean} */
function xavAmirSoffsPoppedP(soffs, nrspRbp) {
  if ((soffs === null)) {
    return null;
  } else {
    return (
      (al_bool((!(al_at(soffs, 0n) === 0n))) && al_bool((al_at(soffs, 0n) < nrspRbp))) ||
      (
        (al_bool((!(al_at(soffs, 1n) === 0n))) && al_bool((al_at(soffs, 1n) < nrspRbp))) ||
        (
          (al_bool((!(al_at(soffs, 2n) === 0n))) && al_bool((al_at(soffs, 2n) < nrspRbp))) ||
          (
            (al_bool((!(al_at(soffs, 3n) === 0n))) && al_bool((al_at(soffs, 3n) < nrspRbp))) ||
            (al_bool((!(al_at(soffs, 4n) === 0n))) && al_bool((al_at(soffs, 4n) < nrspRbp)))
          )
        )
      )
    );
  }
}

/** Return true when two compact `soffs` representations hold identical saved-register offsets. */
/** @returns {boolean} */
function xavAmirSoffsEqP(a, b) {
  if (al_eq(a, b)) {
    return true;
  } else if (((a === null) || (b === null))) {
    return null;
  } else {
    return (
      al_bool((al_at(a, 0n) === al_at(b, 0n))) &&
      (
        al_bool((al_at(a, 1n) === al_at(b, 1n))) &&
        (
          al_bool((al_at(a, 2n) === al_at(b, 2n))) &&
          (al_bool((al_at(a, 3n) === al_at(b, 3n))) && al_bool((al_at(a, 4n) === al_at(b, 4n))))
        )
      )
    );
  }
}

/** Check structural equality of two 18-slot AIR MIR abstract state vectors to detect worklist fixed-point convergence. */
/** @param {XaiAmirSt} s1 @param {XaiAmirSt} s2 @returns {boolean} */
function xavAmirStEqP(s1, s2) {
  return (
    al_eq(s1, s2)
      ? true
      : (
        (al_at(s1, 0n) === al_at(s2, 0n))
          ? (
            (al_at(s1, 14n) === al_at(s2, 14n))
              ? (
                (al_at(s1, 15n) === al_at(s2, 15n))
                  ? (
                    (al_at(s1, 17n) === al_at(s2, 17n))
                      ? (
                        al_truthy(xavCfmEqP(al_at(s1, 16n), al_at(s2, 16n)))
                          ? (
                            (al_at(s1, 1n) === al_at(s2, 1n))
                              ? (
                                (al_at(s1, 2n) === al_at(s2, 2n))
                                  ? (
                                    (al_at(s1, 3n) === al_at(s2, 3n))
                                      ? (
                                        (al_at(s1, 4n) === al_at(s2, 4n))
                                          ? (
                                            (al_at(s1, 5n) === al_at(s2, 5n))
                                              ? (
                                                (al_at(s1, 8n) === al_at(s2, 8n))
                                                  ? (
                                                    (al_at(s1, 9n) === al_at(s2, 9n))
                                                      ? (
                                                        (al_at(s1, 12n) === al_at(s2, 12n))
                                                          ? (
                                                            (al_at(s1, 13n) === al_at(s2, 13n))
                                                              ? (
                                                                al_truthy(xavAmirSoffsEqP(al_at(s1, 7n), al_at(s2, 7n)))
                                                                  ? (
                                                                    al_truthy(xavRslotsEqP(al_at(s1, 6n), al_at(s2, 6n)))
                                                                      ? (
                                                                        al_truthy(xavFpmEqP(al_at(s1, 10n), al_at(s2, 10n)))
                                                                          ? xavUbndEqP(al_at(s1, 11n), al_at(s1, 12n), al_at(s2, 11n), al_at(s2, 12n))
                                                                          : null
                                                                      )
                                                                      : null
                                                                  )
                                                                  : null
                                                              )
                                                              : null
                                                          )
                                                          : null
                                                      )
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              )
                              : null
                          )
                          : null
                      )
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

/**
 * Merge AIR MIR states at CFG join: rsp, framed(1), has-pushi(2), rbp-saved(4), saved-cs(56), nslots and the catch
 * records this function installed (fpm key 35) MUST match! The dirty bits (448) and the freed-header flag (32768, set
 * by `mov rsp, rbp`) join by union.
 */
/** @param {XaiAmirSt} old @param {XaiAmirSt} new_ @param {string} fnName @param {bigint} blk @returns {[boolean, unknown]} */
function xavAmirStMerge(old, new_, fnName, blk) {
  const rsp1 = al_at(old, 0n);
  const rsp2 = al_at(new_, 0n);
  const ns1 = al_at(old, 1n);
  const ns2 = al_at(new_, 1n);
  const fl1 = al_at(old, 2n);
  const fl2 = al_at(new_, 2n);
  const fpm1 = al_at(old, 10n);
  const fpm2 = al_at(new_, 10n);
  if ((!(rsp1 === rsp2))) {
    return [null, (fnName + " blk#" + al_str(blk) + ": MIR stack depth mismatch at merge (" + al_str(rsp1) + " vs " + al_str(rsp2) + ")")];
  } else if ((!((fl1 & 1087n) === (fl2 & 1087n)))) {
    return [null, (fnName + " blk#" + al_str(blk) + ": MIR frame state mismatch at merge (" + al_str((fl1 & 1087n)) + " vs " + al_str((fl2 & 1087n)) + ")")];
  } else if ((al_truthy(xavFlagPm(fl1, 2n)) && (!(ns1 === ns2)) && (!(al_truthy(xavFlagPm(fl1, 1024n)))))) {
    return [null, (fnName + " blk#" + al_str(blk) + ": MIR nslots mismatch at merge (" + al_str(ns1) + " vs " + al_str(ns2) + ")")];
  } else if ((!(al_truthy(xavAmirSoffsEqP(al_at(old, 7n), al_at(new_, 7n)))))) {
    return [null, (fnName + " blk#" + al_str(blk) + ": MIR saved-root slot offsets mismatch at merge")];
  } else if (((!(al_eq(fpm1, fpm2))) &&
    (!((al_len(fpm1) === 0n) && (al_len(fpm2) === 0n))) &&
    (!(al_equal(al_map_get_or(fpm1, 35n, null), al_map_get_or(fpm2, 35n, null)))))) {
    return [null, (fnName + " blk#" + al_str(blk) + ": MIR catch record nesting mismatch at merge")];
  } else if (((!(al_eq(fpm1, fpm2))) &&
    (!((al_len(fpm1) === 0n) && (al_len(fpm2) === 0n))) &&
    (!(al_map_get_or(fpm1, 38n, 0n) === al_map_get_or(fpm2, 38n, 0n))))) {
    return [null, (fnName + " blk#" + al_str(blk) + ": MIR no-heap-regs frame header mismatch at merge")];
  } else if (((!(al_eq(fpm1, fpm2))) &&
    (!((al_len(fpm1) === 0n) && (al_len(fpm2) === 0n))) &&
    (!((al_map_get_or(fpm1, 39n, 0n) & 3n) === (al_map_get_or(fpm2, 39n, 0n) & 3n))))) {
    return [null, (fnName + " blk#" + al_str(blk) + ": MIR no-heap-regs saved-reg state mismatch at merge")];
  } else {
    const structFl = (fl1 & 1087n);
    const dirtyFl = ((fl1 | fl2) & 33216n);
    const proFl = ((fl1 & fl2) & 31232n);
    const mfl = ((structFl | (dirtyFl | proFl)) | al_wrap((((xavHi(fl1) > xavHi(fl2)) ? xavHi(fl1) : xavHi(fl2)) << 16n)));
    const mns = ((ns2 < ns1) ? ns2 : ns1);
    const mam = (al_at(old, 3n) & al_at(new_, 3n));
    const mb1 = (al_at(old, 4n) & al_at(new_, 4n));
    const mvk = xavVkJoin(al_at(old, 5n), al_at(new_, 5n));
    const mrs = xavRslotsMerge(al_at(old, 6n), al_at(new_, 6n));
    const maux = (al_at(old, 8n) & al_at(new_, 8n));
    const mnfx = xavNfxMerge(al_at(old, 9n), al_at(new_, 9n));
    const mfpm = xavFpmMerge(fpm1, fpm2);
    const mcd = xavCdJoin(al_at(old, 13n), al_at(new_, 13n));
    const [mub, mum] = xavUbndMerge(al_at(old, 11n), al_at(old, 12n), al_at(new_, 11n), al_at(new_, 12n));
    const [mca, mcb, mcm, mce] = xavAmirCfiJoin(old, new_);
    if (((mns === ns1) &&
      (mfl === fl1) &&
      (mam === al_at(old, 3n)) &&
      (mb1 === al_at(old, 4n)) &&
      (mvk === al_at(old, 5n)) &&
      (maux === al_at(old, 8n)) &&
      (mnfx === al_at(old, 9n)) &&
      (mum === al_at(old, 12n)) &&
      (mcd === al_at(old, 13n)) &&
      al_eq(mrs, al_at(old, 6n)) &&
      al_eq(mfpm, fpm1) &&
      al_eq(mub, al_at(old, 11n)) &&
      (mca === al_at(old, 14n)) &&
      (mcb === al_at(old, 15n)) &&
      al_eq(mcm, al_at(old, 16n)) &&
      (mce === al_at(old, 17n)))) {
      return [true, old];
    } else {
      return [true, [
        rsp1,
        mns,
        mfl,
        mam,
        mb1,
        mvk,
        mrs,
        al_at(old, 7n),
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
      ]];
    }
  }
}

/**
 * Running-count AIR frames (xa-be-x64-gcd, flag bit 1024): mark the slots of rbp-offset range [lo, hi) below the
 * active GC window (slots start at -16) and no deeper than -408 as 'uninit, freshly reserved or left unscanned across
 * a GC-capable call; with KEEP-RAW, slots known raw stay raw.
 */
function xavAmirUninitBelowWindow(lo, hi, nslots, rslots, keepRaw) {
  const top = ((nslots > 0n) ? al_wrap((-8n * al_wrap((nslots + 1n)))) : -8n);
  const h = ((hi < top) ? hi : top);
  const l = ((lo > -408n) ? lo : -408n);
  if ((l >= h)) {
    return rslots;
  } else {
    return xavUninitRangeLoop(xavAlignDown8(al_wrap((h - 1n))), (al_wrap((l + 7n)) & -8n), rslots, keepRaw);
  }
}

/**
 * True when the rbp-offset byte range [lo, lo+w) overlaps a GC slot of an n-slot AIR frame (slot i at -16-8i)
 * marked 'uninit: never written since reserved, or left unscanned across a GC-capable call.
 */
function xavAmirUninitGcReadP(rslots, lo, w, n) {
  if (al_eq(rslots, 0n)) {
    return null;
  } else {
    const s = xavAlignDown8(lo);
    if ((s >= al_wrap((lo + w)))) {
      return null;
    } else if (((s <= -16n) &&
      (s >= al_wrap((-8n * al_wrap((n + 1n))))) &&
      al_eq(xavRsGet(rslots, s), sym("uninit")))) {
      return true;
    } else {
      return xavAmirUninitGcReadP(rslots, al_wrap((s + 8n)), al_wrap((w - al_wrap((al_wrap((s + 8n)) - lo)))), n);
    }
  }
}

/** AIR GC-root window check at a GC call on overflow map `ov`. */
/** @param {XaiRslotsOv} ov */
function xavAmirRslotsBadLoop(ks, ov, framed, hasPushi, lo, hi) {
  if ((ks === null)) {
    return null;
  } else if (al_truthy((() => {
    const v = (ov.get(head(ks)) ?? null);
    if ((al_eq(v, sym("nfx")) || al_eq(v, sym("nfx-nil")) || al_eq(v, sym("fx")))) {
      return null;
    } else if (al_eq(v, sym("uninit"))) {
      return xavAmirIsGcSlotP(framed, hasPushi, lo, head(ks));
    } else {
      return xavAmirIsGcSlotP(framed, hasPushi, hi, head(ks));
    }
  })())) {
    return true;
  } else {
    return xavAmirRslotsBadLoop(tail(ks), ov, framed, hasPushi, lo, hi);
  }
}

/** True when an AIR GC call would scan a bad slot (see xav-amir-rslots-bad-loop); HI below LO counts as LO. */
function xavAmirRslotsBadP(rslots, framed, hasPushi, lo, hi) {
  const h = ((hi > lo) ? hi : lo);
  if (((!al_truthy(framed)) || (!al_truthy(hasPushi)) || (h <= 0n) || al_eq(rslots, 0n))) {
    return null;
  } else if (numberp(rslots)) {
    return xavRsWordBadP(rslots, 0n, 19n, lo, h);
  } else {
    return al_or(
      xavRsWordBadP(head(rslots), 0n, 19n, lo, h),
      () => al_or(
        ((h > 19n) ? xavRsWordBadP(head(tail(rslots)), 19n, 19n, lo, h) : null),
        () => (() => {
          const ov = tail(tail(rslots));
          return ((al_len(ov) > 0n) ? xavAmirRslotsBadLoop(mapKeys(ov), ov, framed, hasPushi, lo, h) : null);
        })()
      )
    );
  }
}

/**
 * AIR running GC slot count store (142 rbp -8 c): only in a running-count frame body (bit 1024, prologue done), never
 * below its saved callee roots, within the allocated stack, and never covering a raw/uninit slot (all slots below the
 * new count must hold GC-safe values).
 */
/** @param {XaiAmirSt} st */
function xavAmirCountStore(ins, st, fnName, idx) {
  const c = xavI3(ins);
  const rsp = al_at(st, 0n);
  const flags = al_at(st, 2n);
  const soffs = al_at(st, 7n);
  const framed = xavFlagPm(flags, 1n);
  const hasPushi = xavFlagPm(flags, 2n);
  if ((!(al_truthy(framed) &&
    al_truthy(hasPushi) &&
    al_truthy(xavFlagPm(flags, 1024n)) &&
    (!(al_truthy(xavFlagPm(flags, 512n))))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": GC slot count store outside a running-count frame body")];
  } else if ((c < xavAmirSoffsCount(soffs))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": GC slot count " + al_str(c) + " below the saved callee roots")];
  } else if ((c > 50n)) {
    return [null, st, (fnName + "@" + al_str(idx) + ": GC slot count " + al_str(c) + " above the running-count limit 50")];
  } else if ((rsp > al_wrap((-8n * al_wrap((c + 2n)))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": GC slot count " + al_str(c) + " exceeds allocated stack rsp=" + al_str(rsp))];
  } else if (al_truthy(xavAmirRslotsHasGcP(al_at(st, 6n), framed, hasPushi, c))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": GC slot count " + al_str(c) + " covers a raw/uninit slot")];
  } else {
    return [true, xavAmirMkSt(rsp, c, xavHiSet(flags, c), al_at(st, 3n), al_at(st, 4n), al_at(st, 5n), al_at(st, 6n), soffs, al_at(st, 8n), al_at(st, 9n), al_at(st, 10n), al_at(st, 11n), al_at(st, 12n), al_at(st, 13n)), null];
  }
}

/**
 * Thread-context words that hold Alien values: aligned 8-byte slots in the GC-scanned mv-roots (232..263), root-stash
 * (65480) and JEV/parse cache (69744..69799) regions plus the extra-args buffer (512..8703). Every unaligned offset
 * and every other gs: word (TC base, nursery/old-space bounds, stack limit, catch chain, MV count/marker, JIT root
 * table pointers, sandbox state, counters) is a raw machine word (R2-03).
 */
/** @param {bigint} off @returns {boolean} */
function xavTcValueOffP(off) {
  return (
    al_bool(((off & 7n) === 0n)) &&
    (
      (al_bool((off >= 232n)) && al_bool((off < 264n))) ||
      (
        (al_bool((off >= 512n)) && al_bool((off < 8704n))) ||
        (
          (al_bool((off >= 65480n)) && al_bool((off < 65488n))) ||
          (al_bool((off >= 69744n)) && al_bool((off < 69800n)))
        )
      )
    )
  );
}

/**
 * True when a 64-bit load of `[base+disp]` through TC provenance `p` does not read an aligned Alien-value word
 * (xav-tc-value-off-p through the exact TC base 'tcb): raw TC words (gs:[328] fuel, gs:[216] mv-count, nursery/FFI
 * heap bounds, catch-record fields including `[ctop+24]`), unaligned TC slices and unknown offsets all load raw (2).
 */
// local
/** @returns {boolean} */
function xavTcRawLoadP(p, disp) {
  if ((p === null)) {
    return null;
  } else if ((pairp(p) &&
    al_eq(head(p), sym("tcb")) &&
    numberp(tail(p)) &&
    numberp(disp) &&
    (disp >= -1000000000n) &&
    (disp <= 1000000000n))) {
    return al_bool((!(al_truthy(xavTcValueOffP(al_wrap((tail(p) + disp)))))));
  } else {
    return true;
  }
}

/**
 * True when an AIR MIR load leaves a word that is never an Alien value in its destination, which must then be raw (2)
 * rather than "any" (3), so it can neither enter a GC root nor serve as a header-untag base (R2-03): a frame header or
 * caller-frame word (the [rbp-8] slot count, saved rbp, return address, anything above, an unaligned frame word, or any
 * unframed rbp/rsp/fp-copy stack load), a frame slot still marked 'uninit since `sub rsp` reserved it (`rc-frame` nil:
 * outside running-count frames, where 'uninit only ever means never written; a running-count frame also marks slots
 * left unscanned across a GC call 'uninit, and the compiler legitimately keeps fixnums there), a loaded heap-object
 * header word (`aux1`: provenance after the load), or a thread-context word outside xav-tc-value-off-p (both direct
 * gs: and 'tcb-based loads, unaligned offsets, catch-record words and unknown TC offsets included, plus any SIB load
 * with a frame- or TC-derived base or index). Covers mov-rm (2), mov-rgs (70), SIB loads (44) and lock xadd / xchg /
 * cmpxchg (72..74). A load through any other raw base stays "any": the backend addresses heap fields through raw
 * `lea r, [obj + off - tag]` pointers.
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {boolean} rcFrame @param {bigint} aux1 @returns {boolean} */
function xavAmirRawLoadP(ins, st, rcFrame, aux1) {
  const rsp = al_at(st, 0n);
  const framed = xavFlagPm(al_at(st, 2n), 1n);
  const rslots = al_at(st, 6n);
  const fpm = al_at(st, 10n);
  const cd = al_at(st, 13n);
  switch (head(ins)) {
    case 70n:
    {
      return al_bool((!(al_truthy(xavTcValueOffP(nth(2n, ins))))));
    }
    case 2n:
    {
      const base = nth(2n, ins);
      const off = nth(3n, ins);
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if (al_eq(be, sym("raw"))) {
        return true;
      } else if ((al_truthy(framed) && numberp(be))) {
        const roff = al_wrap((al_wrap((be + off)) + 8n));
        return (
          (!((roff & 7n) === 0n))
            ? true
            : (
              (roff > -16n)
                ? true
                : (
                  al_truthy(((!al_truthy(rcFrame)) ? true : xavCdK57P(cd)))
                    ? al_eq(xavRsGet(rslots, roff), sym("uninit"))
                    : null
                )
            )
        );
      } else if (numberp(be)) {
        return true;
      } else if (al_truthy(xavTcRawLoadP(xavFpmTcProv(fpm, base), off))) {
        return true;
      } else {
        return xavAmirHdrHasP(aux1, nth(1n, ins));
      }
    }
    case 44n:
    case 187n:
    {
      return (
        al_bool((!(xavFpBaseEa(nth(2n, ins), rsp, framed, fpm) === null))) ||
        (
          al_bool((!(xavFpBaseEa(nth(3n, ins), rsp, framed, fpm) === null))) ||
          (
            al_bool((!(xavFpmTcProv(fpm, nth(2n, ins)) === null))) ||
            al_bool((!(xavFpmTcProv(fpm, nth(3n, ins)) === null)))
          )
        )
      );
    }
    case 72n:
    case 73n:
    case 74n:
    {
      return (
        (!(xavFpBaseEa(nth(1n, ins), rsp, framed, fpm) === null))
          ? true
          : xavTcRawLoadP(xavFpmTcProv(fpm, nth(1n, ins)), nth(2n, ins))
      );
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Runtime helpers proven to always return a tagged 61-bit fixnum (low 3 bits == 0, never nil, pointer, or BigInt),
 * so AIR MIR sets `aux.fx` on `rax` after calling them (allowing `imul` by an odd immediate to stay tagged).
 */
/** @returns {boolean} */
function xavRtFxRetP(tgt) {
  if ((!(stringp(tgt) && (al_len(tgt) >= 8n) && al_truthy(stringEqAt(tgt, 0n, "rt_b_"))))) {
    return null;
  } else {
    switch (al_at(tgt, 5n)) {
      case 99n:
      {
        return al_equal(tgt, "rt_b_char_code_at");
      }
      case 102n:
      {
        return (
          al_equal(tgt, "rt_b_f64_vec_len") ||
          (
            al_equal(tgt, "rt_b_f32_vec_len") ||
            (
              al_equal(tgt, "rt_b_fx_add") ||
              (
                al_equal(tgt, "rt_b_fx_sub") ||
                (
                  al_equal(tgt, "rt_b_fx_mul") ||
                  (
                    al_equal(tgt, "rt_b_fx_div") ||
                    (
                      al_equal(tgt, "rt_b_fx_mod") ||
                      (
                        al_equal(tgt, "rt_b_fxand") ||
                        (
                          al_equal(tgt, "rt_b_fxor") ||
                          (al_equal(tgt, "rt_b_fxxor") || (al_equal(tgt, "rt_b_fxshl") || al_equal(tgt, "rt_b_fxshr")))
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        );
      }
      case 105n:
      {
        return (
          al_equal(tgt, "rt_b_i64_vec_len") ||
          (al_equal(tgt, "rt_b_i32_vec_len") || al_equal(tgt, "rt_b_i32_vec_ref"))
        );
      }
      case 108n:
      {
        return (al_equal(tgt, "rt_b_len") || al_equal(tgt, "rt_b_length"));
      }
      case 109n:
      {
        return al_equal(tgt, "rt_b_map_len");
      }
      case 112n:
      {
        return al_equal(tgt, "rt_b_pvec_len");
      }
      case 115n:
      {
        return (
          al_equal(tgt, "rt_b_string_length") ||
          (al_equal(tgt, "rt_b_slice_len") || al_equal(tgt, "rt_b_slice_ref"))
        );
      }
      case 117n:
      {
        return (al_equal(tgt, "rt_b_u8_vec_len") || al_equal(tgt, "rt_b_u8_vec_ref"));
      }
      case 118n:
      {
        return al_equal(tgt, "rt_b_vec_len");
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Destination register of an xav-amir-raw-load-p load: cmpxchg (74) leaves the old value in rax. */
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavAmirLoadDst(ins) {
  switch (head(ins)) {
    case 74n:
    {
      return 0n;
    }
    case 72n:
    case 73n:
    {
      return nth(3n, ins);
    }
    default:
    {
      return nth(1n, ins);
    }
  }
}

/** Update value-kind, raw-slots & nfx for AIR MIR non-call instructions (handles R5 140..150 & l.tag add-ri on alloc-ptr!) */
/** @param {readonly unknown[]} ins @param {bigint} prevVk @param {bigint} prevAux @param {bigint} prevNfx @param {bigint} rsp @param {boolean} framed @param {boolean} hasPushi @param {bigint} nslots @param {bigint} amask @param {bigint} aux @param {bigint} vk @param {XaiRslotsMap} rslots @param {bigint} nfx @param {XaiStrSet} codeLbls @param {XaiFpMap} fpm @param {bigint} cd */
function xavAmirUpdateVkind(ins, prevIns, prevVk, prevAux, prevNfx, rsp, framed, hasPushi, nslots, amask, aux, vk, rslots, nfx, codeLbls, fpm, cd) {
  const op = head(ins);
  switch (op) {
    case 1n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      return [xavVkSet(vk, d, xavVkGet(vk, s)), rslots, xavNfxPut(nfx, d, xavNfxP(nfx, s))];
    }
    case 4n:
    {
      const d = xavI1(ins);
      const imm = xavI2(ins);
      const isNil = al_equal(imm, 7n);
      return [xavVkSet(vk, d, ((al_truthy(isNil) || al_equal(al_mod(imm, 8n), 0n)) ? 1n : 2n)), rslots, xavNfxPut(nfx, d, isNil)];
    }
    case 140n:
    {
      const d = xavI2(ins);
      return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
    }
    case 141n:
    case 143n:
    case 245n:
    {
      const d = xavI1(ins);
      return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
    }
    case 145n:
    {
      const d = xavI2(ins);
      return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
    }
    case 16n:
    {
      const d = xavI1(ins);
      const lbl = xavI2(ins);
      if (al_truthy(xavAmirRripValLblP(lbl, codeLbls))) {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      } else {
        return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
      }
    }
    case 142n:
    {
      const base = xavI1(ins);
      const off = xavI2(ins);
      const imm = xavI3(ins);
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if ((al_truthy(framed) && numberp(be))) {
        const roff = al_wrap((al_wrap((be + off)) + 8n));
        if ((((roff & 7n) === 0n) && (roff <= -16n))) {
          const nv = (al_equal(imm, 7n) ? (al_truthy(xavCdNp60P(cd)) ? sym("nfx-nil") : sym("nfx")) : (al_equal(al_mod(imm, 8n), 0n) ? sym("fx") : true));
          return [vk, xavRsPut(rslots, roff, nv), nfx];
        } else {
          return [vk, xavAmirTaintStoreRange(roff, al_wrap((roff + 8n)), rslots), nfx];
        }
      } else {
        return [vk, rslots, nfx];
      }
    }
    case 148n:
    {
      const dst = xavI1(ins);
      const base = xavI2(ins);
      const idx = xavI3(ins);
      const scale = xavI4(ins);
      const disp = xavI5(ins);
      const bk = xavVkGet(vk, base);
      const sh3 = (al_bool((scale === 3n)) && al_bool((!(al_truthy(xavAmirAdrRegP(idx, amask, aux, fpm, cd))))));
      const ik = (al_truthy(sh3) ? 1n : xavVkGet(vk, idx));
      const infx = (al_truthy(sh3) ? null : xavNfxP(nfx, idx));
      const k = (((bk === 2n) ||
        (ik === 2n) ||
        al_truthy(xavNfxP(nfx, base)) ||
        al_truthy(infx) ||
        (!((disp & 7n) === 0n))) ? 2n : (((bk === 1n) && (ik === 1n)) ? 1n : 3n));
      return [xavVkSet(vk, dst, k), rslots, xavNfxClr(nfx, dst)];
    }
    case 150n:
    {
      return [vk, rslots, nfx];
    }
    case 31n:
    {
      const d = xavI1(ins);
      const imm = xavI2(ins);
      if (((!(al_equal(imm, 0n))) &&
        (al_truthy(xavAmirNfxPtrP(nfx, cd, d)) || al_truthy(xavAmirAdrRegP(d, amask, aux, fpm, cd))))) {
        return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
      } else {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      }
    }
    case 34n:
    {
      const d = xavI1(ins);
      const cnt = (xavI2(ins) & 63n);
      if (((!(cnt === 0n)) && al_truthy(xavAmirAdrRegP(d, amask, aux, fpm, cd)))) {
        return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
      } else {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      }
    }
    case 77n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      const imm = xavI3(ins);
      if (((!(al_equal(imm, 0n))) && al_truthy(xavAmirAdrRegP(s, amask, aux, fpm, cd)))) {
        return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
      } else {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      }
    }
    case 12n:
    {
      const dst = xavI1(ins);
      const imm = xavI2(ins);
      if (((imm === 8n) &&
        (!(prevIns === null)) &&
        (head(prevIns) === 35n) &&
        (xavI1(prevIns) === dst) &&
        (xavI2(prevIns) === 8n) &&
        al_truthy(xavAmirHdrHasP(prevAux, dst)))) {
        return [xavVkSet(vk, dst, 1n), rslots, xavNfxClr(nfx, dst)];
      } else {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      }
    }
    case 26n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      const isBad = al_or(
        xavAmirNfxPtrP(nfx, cd, d),
        () => al_or(
          xavAmirNfxPtrP(nfx, cd, s),
          () => al_or(xavAmirAdrRegP(d, amask, aux, fpm, cd), () => xavAmirAdrRegP(s, amask, aux, fpm, cd))
        )
      );
      const isFxAnd = ((!al_truthy(isBad)) ? al_or(xavAmirFxHasP(aux, d), () => xavAmirFxHasP(aux, s)) : null);
      if (al_truthy(isBad)) {
        return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
      } else if (al_truthy(isFxAnd)) {
        return [xavVkSet(vk, d, 1n), rslots, xavNfxClr(nfx, d)];
      } else {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      }
    }
    case 37n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      const isAdr = al_or(xavAmirAdrRegP(d, amask, aux, fpm, cd), () => xavAmirAdrRegP(s, amask, aux, fpm, cd));
      const isFxProd = (
        (!al_truthy(isAdr))
          ? al_or(
            xavAmirFxHasP(aux, d),
            () => al_or(xavAmirFxHasP(aux, s), () => xavAmirDecProdP(aux, vk, nfx, d, s))
          )
          : null
      );
      if (al_truthy(isAdr)) {
        return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
      } else if (al_truthy(isFxProd)) {
        return [xavVkSet(vk, d, 1n), rslots, xavNfxClr(nfx, d)];
      } else {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      }
    }
    case 11n:
    {
      const dst = xavI1(ins);
      const imm = xavI2(ins);
      if (((!((amask & xavBitm(dst)) === 0n)) && (imm >= 1n) && (imm <= 6n))) {
        return [xavVkSet(vk, dst, 1n), rslots, xavNfxSet(nfx, dst)];
      } else {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      }
    }
    case 14n:
    {
      const dst = xavI1(ins);
      const base = xavI2(ins);
      const disp = xavI3(ins);
      if (((!((amask & xavBitm(base)) === 0n)) && numberp(disp) && (disp >= 1n) && (disp <= 6n))) {
        return [xavVkSet(vk, dst, 1n), rslots, xavNfxSet(nfx, dst)];
      } else if (((disp === -8n) &&
        (!(prevIns === null)) &&
        (head(prevIns) === 35n) &&
        (xavI1(prevIns) === base) &&
        (xavI2(prevIns) === 8n) &&
        al_truthy(xavAmirHdrHasP(prevAux, base)))) {
        return [xavVkSet(vk, dst, 1n), rslots, xavNfxClr(nfx, dst)];
      } else if (((base === 12n) && ((amask & 4096n) === 0n))) {
        return xavAmirVkLeaBorrowedR12(dst, disp, prevIns, vk, rslots, nfx, codeLbls);
      } else {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      }
    }
    case 2n:
    {
      const dst = xavI1(ins);
      const base = xavI2(ins);
      const off = xavI3(ins);
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if (al_eq(be, sym("raw"))) {
        return [xavVkSet(vk, dst, 2n), rslots, xavNfxClr(nfx, dst)];
      } else if ((al_truthy(framed) && numberp(be))) {
        const roff = al_wrap((al_wrap((be + off)) + 8n));
        return [xavVkSet(
          vk,
          dst,
          xavFrameLoadKind(roff, -16n, rslots, xavAmirIsGcSlotP(framed, hasPushi, nslots, roff))
        ), rslots, xavNfxPut(
          nfx,
          dst,
          (
            ((roff & 7n) === 0n)
              ? (() => {
                const rt = xavRsGet(rslots, roff);
                return (al_eq(rt, sym("nfx")) || al_eq(rt, sym("nfx-nil")));
              })()
              : null
          )
        )];
      } else if (numberp(be)) {
        return [xavVkSet(vk, dst, 2n), rslots, xavNfxClr(nfx, dst)];
      } else {
        return [xavVkSet(vk, dst, 3n), rslots, xavNfxClr(nfx, dst)];
      }
    }
    case 3n:
    {
      const b = xavI1(ins);
      if ((al_truthy(xavFpmBareP(fpm)) && (!(b === 4n)) && (!(b === 5n)))) {
        return [vk, rslots, nfx];
      } else {
        return xavAmirVkMovMr(ins, rsp, framed, amask, aux, vk, rslots, nfx, fpm, cd);
      }
    }
    default:
    {
      return xavAmirUpdateVkindB(ins, prevIns, prevVk, prevAux, prevNfx, rsp, framed, hasPushi, nslots, amask, aux, vk, rslots, nfx, codeLbls, fpm, cd);
    }
  }
}

/** Continues xav-amir-update-vkind for partial, lock RMW and float/SIMD stores over AIR slots; others defer to xav-update-vkind. */
// local
/** @param {readonly unknown[]} ins @param {bigint} prevVk @param {bigint} prevAux @param {bigint} prevNfx @param {bigint} rsp @param {boolean} framed @param {boolean} hasPushi @param {bigint} nslots @param {bigint} amask @param {bigint} aux @param {bigint} vk @param {XaiRslotsMap} rslots @param {bigint} nfx @param {XaiStrSet} codeLbls @param {XaiFpMap} fpm @param {bigint} cd */
function xavAmirUpdateVkindB(ins, prevIns, prevVk, prevAux, prevNfx, rsp, framed, hasPushi, nslots, amask, aux, vk, rslots, nfx, codeLbls, fpm, cd) {
  const op = head(ins);
  switch (op) {
    case 39n:
    case 144n:
    case 136n:
    {
      return xavAmirVkPartialMr(
        ins,
        (() => {
          switch (op) {
            case 136n:
            {
              return 4n;
            }
            case 144n:
            {
              return 2n;
            }
            default:
            {
              return 1n;
            }
          }
        })(),
        rsp,
        framed,
        amask,
        aux,
        vk,
        rslots,
        nfx,
        fpm,
        cd
      );
    }
    case 72n:
    case 73n:
    case 74n:
    {
      const base = xavI1(ins);
      const off = xavI2(ins);
      const src = xavI3(ins);
      const d = ((op === 74n) ? 0n : src);
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      const fp = (al_truthy(framed) ? numberp(be) : null);
      const roff = (al_truthy(fp) ? al_wrap((al_wrap((be + off)) + 8n)) : 0n);
      const lk = (al_eq(be, sym("raw")) ? 2n : (al_truthy(fp) ? xavFrameLoadKind(roff, -16n, rslots, xavAmirIsGcSlotP(framed, hasPushi, nslots, roff)) : (numberp(be) ? 2n : 3n)));
      const dk = ((op === 74n) ? xavVkJoin1(lk, xavVkGet(vk, 0n)) : lk);
      const ln = (
        al_truthy(fp)
          ? (
            ((roff & 7n) === 0n)
              ? (() => {
                const rt = xavRsGet(rslots, roff);
                return (al_eq(rt, sym("nfx")) || al_eq(rt, sym("nfx-nil")));
              })()
              : null
          )
          : null
      );
      const dnfx = ((op === 74n) ? (al_truthy(ln) ? ln : xavNfxP(nfx, 0n)) : ln);
      const nrslots = (al_truthy(fp) ? xavAmirRmwRslots(op, roff, src, amask, aux, nfx, rslots, fpm, cd) : rslots);
      return [xavVkSet(vk, d, dk), nrslots, xavNfxPut(nfx, d, dnfx)];
    }
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 151n:
    {
      const base = xavI1(ins);
      const off = xavI2(ins);
      const width = (() => {
        switch (op) {
          case 115n:
          {
            return 4n;
          }
          case 96n:
          {
            return 8n;
          }
          case 98n:
          case 151n:
          {
            return 16n;
          }
          default:
          {
            return 32n;
          }
        }
      })();
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if ((al_truthy(framed) && numberp(be))) {
        const roff = al_wrap((al_wrap((be + off)) + 8n));
        if (((op === 96n) && ((roff & 7n) === 0n) && (roff <= -16n))) {
          return [vk, xavRsPut(rslots, roff, (al_truthy(xavCdK57P(cd)) ? sym("adr") : true)), nfx];
        } else {
          const r1 = xavAmirTaintStoreRange(roff, al_wrap((roff + width)), rslots);
          return [vk, (
            (!al_truthy(xavCdK57P(cd)))
              ? r1
              : xavAmirAdrStoreRange(xavAlignDown8(roff), al_wrap((roff + width)), r1)
          ), nfx];
        }
      } else {
        return [vk, rslots, nfx];
      }
    }
    case 63n:
    case 64n:
    {
      const r = xavI1(ins);
      if ((al_truthy(xavAmirAdrRegP(0n, amask, aux, fpm, cd)) ||
        al_truthy(xavAmirAdrRegP(r, amask, aux, fpm, cd)))) {
        return [xavVkSet(xavVkSet(vk, 0n, 2n), 2n, 2n), rslots, xavNfxClr(xavNfxClr(nfx, 0n), 2n)];
      } else {
        return xavUpdateVkind(
          ins,
          prevIns,
          prevVk,
          prevNfx,
          rsp,
          framed,
          nslots,
          vk,
          rslots,
          null,
          nfx,
          codeLbls,
          fpm
        );
      }
    }
    default:
    {
      return xavUpdateVkind(
        ins,
        prevIns,
        prevVk,
        prevNfx,
        rsp,
        framed,
        nslots,
        vk,
        rslots,
        null,
        nfx,
        codeLbls,
        fpm
      );
    }
  }
}

/**
 * GPR whose value `ins` copies out of the general registers into memory, a push slot or an XMM register, or -1:
 * every GPR store (qword, dword, word and byte, rip-relative, gs:, indexed, xadd/xchg/cmpxchg), push, and the
 * GPR-to-XMM movq/cvtsi2sd (79/92). A frame address copied there would reload with no frame provenance.
 */
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavAmirEscapeSrc(ins) {
  switch (head(ins)) {
    case 3n:
    case 39n:
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    case 72n:
    case 73n:
    case 74n:
    case 136n:
    case 144n:
    {
      return xavI3(ins);
    }
    case 17n:
    case 71n:
    case 79n:
    case 92n:
    case 259n:
    {
      return xavI2(ins);
    }
    case 18n:
    {
      return xavI1(ins);
    }
    case 243n:
    case 244n:
    {
      return 0n;
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * The only frame addresses a GPR may hand out: the canonical prologue `push rbp` (the caller's frame pointer, checked
 * by the push rules), rbp and rsp saved into the free catch record h.catch.enter fills (`[slot+8]` and `[slot+16]`
 * through an exact 'cslot base, see xav-fpm-tc-kind; never a copy, a lea result or another register), and the
 * multi-value marker `gs:[224]` set to the caller's post-return rsp (exactly entry_rsp + 8).
 */
/** @param {readonly unknown[]} ins @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @returns {boolean} */
function xavAmirEscapeAllowedP(ins, rsp, framed, fpm) {
  const op = head(ins);
  if ((op === 18n)) {
    return al_bool((xavI1(ins) === 5n));
  } else if ((op === 3n)) {
    return (
      al_eq(xavFpmTcKind(fpm, xavI1(ins)), sym("cslot")) &&
      (
        (al_equal(xavI2(ins), 8n) && al_bool((xavI3(ins) === 5n))) ||
        (al_equal(xavI2(ins), 16n) && al_bool((xavI3(ins) === 4n)))
      )
    );
  } else if ((op === 71n)) {
    return (al_equal(xavI1(ins), 224n) && al_equal(xavFpBaseEa(xavI2(ins), rsp, framed, fpm), 8n));
  } else {
    return null;
  }
}

/**
 * Frame-escape check: "", or why `ins` copies a frame-derived GPR out of the register file outside
 * xav-amir-escape-allowed-p (its reload, pop or XMM round trip would carry no frame provenance).
 */
/** @param {readonly unknown[]} ins @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @returns {string} */
function xavAmirEscapeErr(ins, rsp, framed, fpm) {
  const src = xavAmirEscapeSrc(ins);
  if ((src < 0n)) {
    return "";
  } else if ((xavFpBaseEa(src, rsp, framed, fpm) === null)) {
    return "";
  } else if (al_truthy(xavAmirEscapeAllowedP(ins, rsp, framed, fpm))) {
    return "";
  } else if ((head(ins) === 18n)) {
    return "frame-derived address escapes through push";
  } else if (((head(ins) === 79n) || (head(ins) === 92n) || (head(ins) === 259n))) {
    return "frame-derived address escapes into an XMM register";
  } else {
    return "frame-derived address escapes through a memory store";
  }
}

/**
 * TC escape check: "" or why `ins` copies a TC-derived GPR (any kind, offset or 'raw) out of the register file,
 * where a reload, pop or XMM round trip would carry no TC provenance. The only exits are the h.catch.enter prev link
 * (an exact 'ctop stored at `[cslot+0]`) and gs:[208] (xav-amir-implicit-mem-err admits only an exact 'cslot or
 * 'cprev there).
 */
/** @param {readonly unknown[]} ins @param {XaiFpMap} fpm @returns {string} */
function xavAmirTcEscapeErr(ins, fpm) {
  if (al_truthy(xavFpmBareP(fpm))) {
    return "";
  } else {
    const src = xavAmirEscapeSrc(ins);
    const op = head(ins);
    if ((src < 0n)) {
      return "";
    } else if ((xavFpmTcProv(fpm, src) === null)) {
      return "";
    } else if (((op === 3n) &&
      al_eq(xavFpmTcKind(fpm, xavI1(ins)), sym("cslot")) &&
      al_equal(xavI2(ins), 0n) &&
      al_eq(xavFpmTcKind(fpm, src), sym("ctop")))) {
      return "";
    } else if (((op === 71n) && al_equal(xavI1(ins), 208n))) {
      return "";
    } else if ((op === 18n)) {
      return "thread-context address escapes through push";
    } else if (((op === 79n) || (op === 92n) || (op === 259n))) {
      return "thread-context address escapes into an XMM register";
    } else {
      return "thread-context address escapes through a memory store";
    }
  }
}

/**
 * True when unprivileged MIR store `ins` (through a 'tcb base, or directly with `gs:` op 71/150) may write the
 * thread-context bytes `[off, off+w)`: mv-count and mv-marker gs:[216..232) (a write there forgets the multi-value
 * proofs, xav-amir-step-inst), mv-roots gs:[232..264), the sandbox fuel gs:[328] only as the direct qword `mov` the
 * fuel tick makes (whose value xav-amir-cfi-sink-err requires to be the current fuel minus a positive immediate, so
 * guest code can never reset or raise its budget), extra-args gs:[512..8704),
 * extra-argc gs:[200] only as an immediate qword count in 0..1024 (every collection scans gs:[512 .. 512 + 8*count) as
 * roots, so a larger count would make it scan the catch records, the arena stack and memory past the TC block), and,
 * as the direct qword stores of exactly r12 / r13 that `call.ext` makes, the FFI heap pointer and limit gs:[70016] /
 * gs:[70024]. Every other byte is runtime state no unprivileged code may write: the TC base, the GC heap words, the
 * sandbox mode, budgets and xa-try / rt_sb_longjmp unwind record gs:[320..512) (saved rbp, rsp, rip, rbx, r14, r15),
 * the capability mask, the stack limits, the actor hook and arena words, both catch-record stacks and the FFI frame
 * chain; gs:[208] has its own catch-record rules.
 */
/** @param {readonly unknown[]} ins @param {bigint} off @param {bigint} w @returns {boolean} */
function xavTcWritableP(ins, off, w) {
  const op = head(ins);
  const end = al_wrap((off + w));
  const imm = ((op === 150n) ? nth(2n, ins) : ((op === 142n) ? nth(3n, ins) : null));
  return (
    (al_bool((off >= 216n)) && al_bool((end <= 264n))) ||
    (
      (al_bool((op === 71n)) && al_bool((off === 328n))) ||
      (
        (al_bool((off >= 512n)) && al_bool((end <= 8704n))) ||
        (
          (
            al_bool((off === 200n)) &&
            (al_bool((w === 8n)) && (numberp(imm) && (al_bool((imm >= 0n)) && al_bool((imm <= 1024n)))))
          ) ||
          (
            (al_bool((op === 71n)) && (al_bool((off === 70016n)) && al_equal(nth(2n, ins), 12n))) ||
            (al_bool((op === 71n)) && (al_bool((off === 70024n)) && al_equal(nth(2n, ins), 13n)))
          )
        )
      )
    )
  );
}

/** True when the `w` thread-context bytes at `off` overlap extra-argc gs:[200], the GC root count of extra-args. */
// local
/** @param {bigint} off @param {bigint} w @returns {boolean} */
function xavTcArgcOverlapP(off, w) {
  return (al_bool((off < 208n)) && al_bool((al_wrap((off + w)) > 200n)));
}

/**
 * Write check for a `w`-byte store at `[base+disp]` through a TC-derived base: "" or why it is refused. An unknown
 * base, offset or displacement fails closed, and so does any write into an active catch record ('ctop, 'cprev);
 * through 'tcb a write may not touch gs:[0], the catch chain gs:[208], either catch-record stack, bytes outside the
 * 128 KiB TC block or any other word outside xav-tc-writable-p; through 'cslot it must fill one field of the free
 * record as h.catch.enter does (xav-amir-cslot-write-err).
 */
/** @param {readonly unknown[]} ins @param {bigint} base @param {bigint} w @param {XaiFpMap} fpm @param {boolean} hlblP @returns {string} */
function xavAmirTcWriteErr(ins, base, disp, w, fpm, hlblP) {
  const p = xavFpmTcProv(fpm, base);
  if ((p === null)) {
    return "";
  } else if (((!pairp(p)) ||
    (!numberp(tail(p))) ||
    (!(numberp(disp) && (disp >= -1000000000n) && (disp <= 1000000000n))))) {
    return "store through thread-context address of unknown offset";
  } else {
    const e = al_wrap((tail(p) + disp));
    const end = al_wrap((e + w));
    if (al_eq(head(p), sym("tcb"))) {
      if (((e < 8n) && (end > 0n))) {
        return "forbidden write to thread-context base gs:[0]";
      } else if (((e < 216n) && (end > 208n))) {
        return "catch chain gs:[208] set to a value that is not a catch record";
      } else if (al_truthy(xavTcCatchStackOverlapP(e, w))) {
        return "forbidden write into the catch-record stack through gs:[0]";
      } else if (((e < 0n) || (end > 131072n))) {
        return "store through thread-context address outside the TC block";
      } else if (al_truthy(xavTcWritableP(ins, e, w))) {
        return "";
      } else if (al_truthy(xavTcArgcOverlapP(e, w))) {
        return "extra-argc gs:[200] set to anything but an immediate count in 0..1024";
      } else {
        return ("forbidden write to private thread-context slot gs:[" + al_str(e) + "] through gs:[0]");
      }
    } else if (al_eq(head(p), sym("cslot"))) {
      return xavAmirCslotWriteErr(ins, e, w, fpm, hlblP);
    } else {
      return "forbidden write into an active catch record";
    }
  }
}

/**
 * Free catch-record write check at record offset `e` (`w` bytes) through 'cslot: only a qword `mov` filling one of the
 * four h.catch.enter fields with its value, the prev link (an exact 'ctop), rbp, rsp or the handler (`hlbl-p`: a local
 * code label materialized by lea-rip earlier in the block, which xav-amir-exec-blk gives a catch edge), so an unwind
 * can neither restore a forged rbp/rsp nor resume at an unverified address on this frame's stack; and only once the
 * free slot is proven inside the catch-record stack (fpm key 34 'cbound: the chain is empty, or the h.catch.enter
 * depth check passed, xav-amir-cbound-blk), so a record never lands on the TC words past the stack's end.
 */
/** @param {readonly unknown[]} ins @param {bigint} e @param {bigint} w @param {XaiFpMap} fpm @param {boolean} hlblP @returns {string} */
function xavAmirCslotWriteErr(ins, e, w, fpm, hlblP) {
  const src = ((head(ins) === 3n) ? nth(3n, ins) : -1n);
  if (((src < 0n) || (!(w === 8n)))) {
    return "malformed write into the free catch record";
  } else if (((e === 0n) && (!(al_eq(xavFpmTcKind(fpm, src), sym("ctop")))))) {
    return "catch record prev link is not the catch chain top";
  } else if (((e === 8n) && (!(src === 5n)))) {
    return "catch record saved rbp is not rbp";
  } else if (((e === 16n) && (!(src === 4n)))) {
    return "catch record saved rsp is not rsp";
  } else if (((e === 24n) && (!al_truthy(hlblP)))) {
    return "catch record handler is not a local code label";
  } else if ((!((e === 0n) || (e === 8n) || (e === 16n) || (e === 24n)))) {
    return "malformed write into the free catch record";
  } else if ((!(al_eq(al_map_get_or(fpm, 34n, null), sym("cbound"))))) {
    return "catch record slot not proven inside the catch-record stack (missing catch depth check)";
  } else {
    return "";
  }
}

/**
 * Install check for gs:[208] := the free 'cslot: "" when all four h.catch.enter fields of this record were written
 * since gs:[208] last changed (fpm key 33, xav-amir-cslot-fill-step) and its saved rsp is the rsp at the lea-rip of
 * its handler; else why not, since an unwind would restore a stale rbp/rsp/handler or an rsp the handler was not
 * materialized for.
 */
/** @param {XaiFpMap} fpm @returns {string} */
function xavAmirCslotInstallErr(fpm) {
  const fs = al_map_get_or(fpm, 33n, null);
  if ((!(pairp(fs) && al_equal(nth(0n, fs), 15n)))) {
    return "catch record installed before its four h.catch.enter fields were written";
  } else if ((!(al_equal(nth(1n, fs), nth(2n, fs))))) {
    return "catch record saved rsp differs from the rsp of its handler's catch edge";
  } else {
    return "";
  }
}

/**
 * Fill state of the free catch record after `ins` (fpm key 33, `(mask saved-rsp handler-rsp handler-label)`), from the
 * state `fpm` before it into `fpm1`: a `mov` through a 'cslot base (already checked by xav-amir-cslot-write-err)
 * records the h.catch.enter field it filled (bit 1 prev link, 2 rbp, 4 rsp, 8 handler), the rsp it saved, and for the
 * handler the rsp at its lea-rip and its local label (the 4th and 3rd elements of the synthetic lea-rip `prev-ins`,
 * xav-amir-lrip-prev), which xav-amir-cstack-step pushes on the catch stack at the install.
 */
/** @param {readonly unknown[]} ins @param {bigint} rsp @param {XaiFpMap} fpm @param {XaiFpMap} fpm1 @returns {XaiFpMap} */
function xavAmirCslotFillStep(ins, prevIns, rsp, fpm, fpm1) {
  const p = ((head(ins) === 3n) ? xavFpmTcProv(fpm, nth(1n, ins)) : null);
  const disp = nth(2n, ins);
  if ((!(pairp(p) &&
    al_eq(head(p), sym("cslot")) &&
    numberp(tail(p)) &&
    numberp(disp) &&
    (disp >= -1000000000n) &&
    (disp <= 1000000000n)))) {
    return fpm1;
  } else {
    const e = al_wrap((tail(p) + disp));
    const old = al_map_get_or(fpm, 33n, null);
    const fs = (pairp(old) ? old : [0n, null, null, null]);
    const mask = nth(0n, fs);
    if ((e === 0n)) {
      return mapPut(fpm1, 33n, [(mask | 1n), nth(1n, fs), nth(2n, fs), nth(3n, fs)]);
    } else if ((e === 8n)) {
      return mapPut(fpm1, 33n, [(mask | 2n), nth(1n, fs), nth(2n, fs), nth(3n, fs)]);
    } else if ((e === 16n)) {
      return mapPut(fpm1, 33n, [(mask | 4n), rsp, nth(2n, fs), nth(3n, fs)]);
    } else if ((e === 24n)) {
      return mapPut(fpm1, 33n, [
        (mask | 8n),
        nth(1n, fs),
        ((pairp(prevIns) && (xavListLen(prevIns) >= 4n)) ? nth(3n, prevIns) : rsp),
        (pairp(prevIns) ? nth(2n, prevIns) : null)
      ]);
    } else {
      return fpm1;
    }
  }
}

/**
 * Catch stack after `ins` (fpm key 35: the records this function installed and has not popped, innermost first, each
 * `(handler-label . saved-rsp)`), from the state `fpm` before it into `fpm1`: gs:[208] := the free 'cslot (its install
 * check passed) pushes the record, gs:[208] := 'cprev pops the innermost one (xav-amir-implicit-mem-err refuses a pop
 * of a record this function did not install). Every verified function returns or tail-jumps with an empty catch stack,
 * so a call leaves gs:[208] as it was and an unwind into a handler of this function comes only from its own throw
 * points (xav-amir-throw-edge).
 */
/** @param {readonly unknown[]} ins @param {XaiFpMap} fpm @param {XaiFpMap} fpm1 @returns {XaiFpMap} */
function xavAmirCstackStep(ins, fpm, fpm1) {
  if ((!((head(ins) === 71n) && al_equal(nth(1n, ins), 208n)))) {
    return fpm1;
  } else {
    const kind = xavFpmTcKind(fpm, nth(2n, ins));
    const cs = al_map_get_or(fpm, 35n, null);
    if (al_eq(kind, sym("cslot"))) {
      const fs = al_map_get_or(fpm, 33n, null);
      return mapPut(fpm1, 35n, cons(cons(nth(3n, fs), nth(1n, fs)), cs));
    } else if ((al_eq(kind, sym("cprev")) && pairp(cs))) {
      if (pairp(tail(cs))) {
        return mapPut(fpm1, 35n, tail(cs));
      } else if (fpm1.has(35n)) {
        return mapDel(fpm1, 35n);
      } else {
        return fpm1;
      }
    } else {
      return fpm1;
    }
  }
}

/**
 * True when mov-mr `ins` stores the register that `prev-ins` (the same-block lea-rip provenance, xav-amir-lrip-prev)
 * just loaded with the address of a non-entry local block label: the only handler a catch record may name (the entry
 * block is entered only by calls and tail transfers, so it gets no handler registration edge, xav-amir-exec-blk).
 */
/** @param {readonly unknown[]} ins @param {XaiStrIntMap} l2b @returns {boolean} */
function xavAmirHlblP(ins, prevIns, l2b) {
  return (
    (head(ins) === 3n)
      ? (
        pairp(prevIns)
          ? (
            al_eq(head(prevIns), 15n)
              ? (
                al_equal(nth(1n, prevIns), nth(3n, ins))
                  ? (
                    (stringp(nth(2n, prevIns)) || numberp(nth(2n, prevIns)))
                      ? (() => {
                        const k = xavLblKey(nth(2n, prevIns));
                        return (al_bool(l2b.has(k)) && al_bool(((l2b.get(k) ?? null) > 0n)));
                      })()
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Direct `gs:` store check (op 71/150) at an offset outside gs:[0..8) and the catch chain gs:[201..216), which
 * xav-amir-implicit-mem-err checks first: "" or why it is refused (either catch-record stack, bytes outside the TC
 * block, or any word outside xav-tc-writable-p).
 */
/** @param {readonly unknown[]} ins @returns {string} */
function xavAmirGsStoreErr(ins) {
  const off = nth(1n, ins);
  if ((!numberp(off))) {
    return "direct gs: write at a non-constant offset";
  } else if (al_truthy(xavTcCatchStackOverlapP(off, 8n))) {
    return "forbidden direct gs: write into the catch-record stack";
  } else if (((off < 0n) || (al_wrap((off + 8n)) > 131072n))) {
    return "direct gs: write outside the 128 KiB thread-context block";
  } else if (al_truthy(xavTcWritableP(ins, off, 8n))) {
    return "";
  } else if (al_truthy(xavTcArgcOverlapP(off, 8n))) {
    return "extra-argc gs:[200] set to anything but an immediate count in 0..1024";
  } else {
    return ("forbidden direct gs: write to private thread-context slot gs:[" + al_str(off) + "]");
  }
}

/**
 * Memory written behind the frame checks' back: a frame or thread-context address, or a local code label or jump-table
 * address (fpm key 36), handed to an instruction that copies or writes through it on its own (`rep movs` via rsi and
 * rdi; `syscall` via the pointer arguments rdi, rsi, rdx, r10, r8 and r9), an exact label address (fpm key 37) as a
 * `rep movs` pointer (the destination rdi or the source rsi) or a `syscall` argument (whose result the kernel may set
 * to it, unmarked), and direct `gs:` stores (op 71/150),
 * checked like stores through 'tcb: never the thread-context self-pointer `gs:[0]`, a catch chain `gs:[208]` written
 * unaligned or set to anything but a catch record ('cprev popping a record this function installed, or a 'cslot
 * record whose four fields are written and consistent, xav-amir-cslot-install-err; never 0, which would drop the
 * callers' records), which would turn the catch-record save of rbp/rsp into a store anywhere, and no other word
 * outside xav-tc-writable-p (xav-amir-gs-store-err). "", or why.
 */
/** @param {readonly unknown[]} ins @param {XaiFpMap} fpm @returns {string} */
function xavAmirImplicitMemErr(ins, fpm) {
  const op = head(ins);
  switch (op) {
    case 54n:
    case 55n:
    {
      if ((!((xavFpMask(fpm) & 192n) === 0n))) {
        return "rep movs through a frame-derived rsi/rdi";
      } else if (al_truthy(xavTcAnyP(fpm, 192n, 0n))) {
        return "rep movs through a thread-context rsi/rdi";
      } else if (((al_len(fpm) > 0n) && (!((al_map_get_or(fpm, 36n, 0n) & 192n) === 0n)))) {
        return "rep movs through a local code label or jump-table rsi/rdi";
      } else if (((al_len(fpm) > 0n) && (!((al_map_get_or(fpm, 37n, 0n) & 128n) === 0n)))) {
        return "rep movs writes through a rip-relative label address in rdi";
      } else if (((al_len(fpm) > 0n) && (!((al_map_get_or(fpm, 37n, 0n) & 64n) === 0n)))) {
        return "rep movs reads through a rip-relative label address in rsi";
      } else {
        return "";
      }
    }
    case 243n:
    case 244n:
    {
      if ((!((xavFpMask(fpm) & 128n) === 0n))) {
        return "rep stos through a frame-derived rdi";
      } else if (al_truthy(xavTcAnyP(fpm, 128n, 0n))) {
        return "rep stos through a thread-context rdi";
      } else if (((al_len(fpm) > 0n) && (!((al_map_get_or(fpm, 36n, 0n) & 128n) === 0n)))) {
        return "rep stos through a local code label or jump-table rdi";
      } else if (((al_len(fpm) > 0n) && (!((al_map_get_or(fpm, 37n, 0n) & 128n) === 0n)))) {
        return "rep stos writes through a rip-relative label address in rdi";
      } else {
        return "";
      }
    }
    case 53n:
    {
      if ((!((xavFpMask(fpm) & 1988n) === 0n))) {
        return "frame-derived address passed to syscall";
      } else if (al_truthy(xavTcAnyP(fpm, 1988n, 0n))) {
        return "thread-context address passed to syscall";
      } else if (((al_len(fpm) > 0n) && (!((al_map_get_or(fpm, 36n, 0n) & 1988n) === 0n)))) {
        return "local code label passed to syscall";
      } else if (((al_len(fpm) > 0n) && (!((al_map_get_or(fpm, 37n, 0n) & 1988n) === 0n)))) {
        return "rip-relative label address passed to syscall";
      } else {
        return "";
      }
    }
    case 71n:
    case 150n:
    {
      const off = xavI1(ins);
      if ((numberp(off) && (off > -8n) && (off < 8n))) {
        return "forbidden write to thread-context base gs:[0]";
      } else if (((op === 71n) &&
        numberp(off) &&
        (off > 200n) &&
        (off < 216n) &&
        ((!(al_equal(off, 208n))) ||
          ((!(al_eq(xavFpmTcKind(fpm, xavI2(ins)), sym("cslot")))) &&
            (!(al_eq(xavFpmTcKind(fpm, xavI2(ins)), sym("cprev")))))))) {
        return "catch chain gs:[208] set to a value that is not a catch record";
      } else if (((op === 150n) && numberp(off) && (off > 200n) && (off < 216n))) {
        return "catch chain gs:[208] cleared or set to a value that is not a catch record";
      } else if (((op === 71n) && al_equal(off, 208n) && al_eq(xavFpmTcKind(fpm, xavI2(ins)), sym("cslot")))) {
        return xavAmirCslotInstallErr(fpm);
      } else if (((op === 71n) && al_equal(off, 208n) && (al_map_get_or(fpm, 35n, null) === null))) {
        return "catch chain gs:[208] popped below the catch records this function installed";
      } else if (al_equal(off, 208n)) {
        return "";
      } else {
        return xavAmirGsStoreErr(ins);
      }
    }
    default:
    {
      return "";
    }
  }
}

/**
 * Running-count frames: return the rbp-relative offset if `ins` computes an address inside an uncounted GC slot
 * `[-8*(meta-ngc+1) .. gc-lo)` in a non-rbp/rsp GPR via `lea` (14), `add` (11), `sub` (12), `mov` (1), or `cmovcc` (76).
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @param {bigint} metaNgc @param {bigint} gcLo @returns {(bigint | null)} */
function xavAmirUncountedGcAddrOff(ins, rsp, framed, fpm, metaNgc, gcLo) {
  const op = head(ins);
  const fea = (() => {
    switch (op) {
      case 14n:
      {
        const d = nth(1n, ins);
        if (((d === 4n) || (d === 5n))) {
          return null;
        } else {
          const be = xavFpBaseEa(nth(2n, ins), rsp, framed, fpm);
          if (numberp(be)) {
            return xavFpmAddOff(be, nth(3n, ins));
          } else {
            return null;
          }
        }
      }
      case 11n:
      {
        const d = nth(1n, ins);
        if (((!(d === 4n)) && (!(d === 5n)) && fpm.has(d))) {
          const be = (fpm.get(d) ?? null);
          if (numberp(be)) {
            return xavFpmAddOff(be, nth(2n, ins));
          } else {
            return null;
          }
        } else {
          return null;
        }
      }
      case 12n:
      {
        const d = nth(1n, ins);
        const imm = nth(2n, ins);
        if (((!(d === 4n)) &&
          (!(d === 5n)) &&
          fpm.has(d) &&
          numberp(imm) &&
          (imm >= -1000000000n) &&
          (imm <= 1000000000n))) {
          const be = (fpm.get(d) ?? null);
          if (numberp(be)) {
            return xavFpmAddOff(be, al_wrap((0n - imm)));
          } else {
            return null;
          }
        } else {
          return null;
        }
      }
      case 1n:
      {
        const d = nth(1n, ins);
        if (((d === 4n) || (d === 5n))) {
          return null;
        } else {
          return xavFpBaseEa(nth(2n, ins), rsp, framed, fpm);
        }
      }
      case 76n:
      {
        const d = nth(2n, ins);
        if (((d === 4n) || (d === 5n))) {
          return null;
        } else {
          return xavFpBaseEa(nth(3n, ins), rsp, framed, fpm);
        }
      }
      default:
      {
        return null;
      }
    }
  })();
  if (numberp(fea)) {
    const loff = al_wrap((fea + 8n));
    if (((loff >= al_wrap((-8n * al_wrap((metaNgc + 1n))))) && (loff < gcLo))) {
      return loff;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Running-count frames: return an error suffix (or `""`) if any GPR in `fpm` points into an uncounted GC slot
 * `[-8*(meta-ngc+1) .. gc-lo)` (address formed at a higher count and kept across a count-lowering store) or if a
 * SysV call-argument register (`rax/rcx/rdx/rsi/rdi/r8/r9`) holds a frame address of unknown offset (`'raw`) while
 * uncounted GC slots exist (`nslots < meta-ngc`), blocking ALU/`lea-sib` bypasses of the uncounted GC-slot check.
 */
// local
/** @param {XaiFpMap} fpm @param {bigint} r @param {bigint} nslots @param {bigint} metaNgc @param {bigint} gcLo @returns {string} */
function xavAmirFpmUncountedGcErr(fpm, r, nslots, metaNgc, gcLo) {
  if (((r >= 16n) || al_truthy(xavFpmBareP(fpm)))) {
    return "";
  } else if (fpm.has(r)) {
    const v = (fpm.get(r) ?? null);
    if (numberp(v)) {
      const loff = al_wrap((v + 8n));
      if (((loff >= al_wrap((-8n * al_wrap((metaNgc + 1n))))) && (loff < gcLo))) {
        return ("address of GC slot [rbp" + al_str(loff) + "] escapes outside the counted window (nslots=" + al_str(nslots) + ")");
      } else {
        return xavAmirFpmUncountedGcErr(fpm, al_wrap((r + 1n)), nslots, metaNgc, gcLo);
      }
    } else if ((al_eq(v, sym("raw")) && (nslots < metaNgc) && (!((967n & xavBit(r)) === 0n)))) {
      return ("frame-derived address of unknown offset in " + xavRegName(r) + " escapes at GC call outside the counted window (nslots=" + al_str(nslots) + ")");
    } else {
      return xavAmirFpmUncountedGcErr(fpm, al_wrap((r + 1n)), nslots, metaNgc, gcLo);
    }
  } else {
    return xavAmirFpmUncountedGcErr(fpm, al_wrap((r + 1n)), nslots, metaNgc, gcLo);
  }
}

/**
 * True when a `w`-byte store at `[base+disp]` goes through a 'tcb base into the multi-value words gs:[208..232)
 * (mv-count gs:[216], mv-marker gs:[224]), whose proofs (flags 4096/8192/16384) assume only a callee's return set
 * them, so the store must forget them like a direct `gs:` store does.
 */
/** @param {XaiFpMap} fpm @param {bigint} base @param {bigint} w @returns {boolean} */
function xavAmirTcbMvWriteP(fpm, base, disp, w) {
  const p = xavFpmTcProv(fpm, base);
  return (
    pairp(p)
      ? (
        al_eq(head(p), sym("tcb"))
          ? (
            numberp(tail(p))
              ? (
                numberp(disp)
                  ? (
                    (disp >= -1000000000n)
                      ? (
                        (disp <= 1000000000n)
                          ? (() => {
                            const e = al_wrap((tail(p) + disp));
                            return (al_bool((e < 232n)) && al_bool((al_wrap((e + w)) > 208n)));
                          })()
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Provenance state in which `ins` is stepped when it completes a pair whose result never depends on the old value of
 * its destination `d`: `setcc d` + `movzx d` (0 or 1), and `bsf`/`bsr d, s` + `cmove d, t` with `s` and `t` both
 * distinct from `d` (a zero source, the only case where bsf/bsr keep `d`, takes `t`). `d` then carries only what the
 * first instruction derived from `s` ('raw of each kind `s` has), so the destination read of xav-amir-rw-masks taints
 * only where the old value can survive; any other instruction is stepped in `fpm` itself.
 */
/** @param {readonly unknown[]} ins @param {XaiFpMap} fpm @returns {XaiFpMap} */
function xavAmirPairFpm(ins, prevIns, fpm) {
  const op = head(ins);
  if (al_truthy(xavAmirBsxNzP(ins, fpm))) {
    const d = nth(1n, ins);
    const s = nth(2n, ins);
    const f0 = xavFpmDelMask(fpm, xavBit(d));
    const f1 = (((xavFpMask(fpm) & xavBit(s)) === 0n) ? f0 : mapPut(f0, d, sym("raw")));
    if (fpm.has(al_wrap((s + 16n)))) {
      return mapPut(f1, al_wrap((d + 16n)), sym("raw"));
    } else {
      return f1;
    }
  } else if ((!pairp(prevIns))) {
    return fpm;
  } else if (((op === 141n) && al_eq(head(prevIns), 140n) && al_equal(nth(2n, prevIns), nth(1n, ins)))) {
    return xavFpmDelMask(fpm, xavBit(nth(1n, ins)));
  } else if (al_truthy(xavAmirBsxCmoveP(ins, prevIns))) {
    const d = nth(2n, ins);
    const s = nth(2n, prevIns);
    const f0 = xavFpmDelMask(fpm, xavBit(d));
    const f1 = (((xavFpMask(fpm) & xavBit(s)) === 0n) ? f0 : mapPut(f0, d, sym("raw")));
    if (fpm.has(al_wrap((s + 16n)))) {
      return mapPut(f1, al_wrap((d + 16n)), sym("raw"));
    } else {
      return f1;
    }
  } else {
    return fpm;
  }
}

/**
 * `fpm` at an unwind for every GPR of `mask` from `r` up (the caller-saved GPRs a runtime call on the unwind path may
 * write): such a register holds either its old value or a runtime one, so one that held a frame or TC pointer becomes
 * a pointer of that kind and unknown offset ('raw) rather than untracked (a handler must not receive an rbp copy or the
 * TC base laundered), and an untracked one stays untracked.
 */
/** @param {XaiFpMap} fpm @param {bigint} mask @param {bigint} r @returns {XaiFpMap} */
function xavFpmCallClobber(fpm, mask, r) {
  if (((r >= 16n) || al_truthy(xavFpmBareP(fpm)))) {
    return fpm;
  } else if (((mask & xavBit(r)) === 0n)) {
    return xavFpmCallClobber(fpm, mask, al_wrap((r + 1n)));
  } else {
    const f1 = (fpm.has(r) ? mapPut(fpm, r, sym("raw")) : fpm);
    const f2 = (f1.has(al_wrap((r + 16n))) ? mapPut(f1, al_wrap((r + 16n)), sym("raw")) : f1);
    return xavFpmCallClobber(f2, mask, al_wrap((r + 1n)));
  }
}

/**
 * True when GPR `r` of state `st` may be handed to a catch handler as a catch-return value: no frame or TC provenance,
 * no local code label or exact label address (fpm keys 36, 37), no defense-in-depth R2-03 extra address mark (`cd.adr`,
 * where all current `cd.adr` producers also leave vk raw: the handler receives it in an unmarked rax, see
 * xav-amir-handler-st), no call-clobbered dead value (`cd.dead`), and a value the handler may root (tagged or any),
 * never a raw or uninitialized word (a forged word stays forged in the handler, xav-amir-handler-dlv-cfi).
 */
/** @param {XaiAmirSt} st @param {bigint} r @returns {boolean} */
function xavAmirDeliverOkP(st, r) {
  const fpm = al_at(st, 10n);
  const cd = al_at(st, 13n);
  const b = xavBitm(r);
  const k = xavVkGet(al_at(st, 5n), r);
  return (
    al_truthy(al_or(
      xavFpmBareP(fpm),
      () => (
        al_bool((!fpm.has(r))) &&
        (
          al_bool((!(fpm.has(al_wrap((r + 16n)))))) &&
          al_bool((((al_map_get_or(fpm, 36n, 0n) | al_map_get_or(fpm, 37n, 0n)) & b) === 0n))
        )
      )
    ))
      ? (
        al_bool((((xavCdDead(cd) | xavCdAdr(cd)) & b) === 0n)) &&
        (al_bool((k === 1n)) || al_bool((k === 3n)))
      )
      : null
  );
}

/**
 * "" or why state `st` may not deliver a `k`-value h.catch-ret: the handler takes rdi (copied into rax) as a tagged
 * value with no provenance or code-label mark and, once its multi-value count check passes, rdx, rcx and r8 as the
 * 2nd..4th values (xav-amir-handler-st), so each delivered register must pass xav-amir-deliver-ok-p (rt_unwind_return
 * delivers rdi alone and clears the multi-value marker).
 */
/** @param {XaiAmirSt} st @param {bigint} k @returns {string} */
function xavAmirDeliverErr(st, k) {
  const r = ((!(al_truthy(xavAmirDeliverOkP(st, 7n)))) ? 7n : (((k >= 2n) && (!(al_truthy(xavAmirDeliverOkP(st, 2n))))) ? 2n : (((k >= 3n) && (!(al_truthy(xavAmirDeliverOkP(st, 1n))))) ? 1n : (((k >= 4n) && (!(al_truthy(xavAmirDeliverOkP(st, 8n))))) ? 8n : -1n))));
  if ((r < 0n)) {
    return "";
  } else if ((!(((al_map_get_or(al_at(st, 10n), 36n, 0n) | al_map_get_or(al_at(st, 10n), 37n, 0n)) & xavBitm(r)) === 0n))) {
    return ("catch-return value " + xavRegName(r) + " is a local code label or label address");
  } else if ((!((xavCdDead(al_at(st, 13n)) & xavBitm(r)) === 0n))) {
    return ("catch-return value " + xavRegName(r) + " is a call-clobbered dead register");
  } else {
    return ("catch-return value " + xavRegName(r) + " is a frame or thread-context pointer or a raw word");
  }
}

/**
 * Clear the GPR bits of `mask` from the local-code-label and exact-label-address register masks (fpm keys 36 and 37),
 * removing a key when it becomes zero.
 */
// local
/** @param {XaiFpMap} fpm @param {bigint} mask @returns {XaiFpMap} */
function xavAmirLlblClr(fpm, mask) {
  if (al_truthy(xavFpmBareP(fpm))) {
    return fpm;
  } else {
    const keep = ((mask ^ 65535n) & 65535n);
    const m0 = al_map_get_or(fpm, 36n, 0n);
    const e0 = al_map_get_or(fpm, 37n, 0n);
    const m1 = (m0 & keep);
    const e1 = (e0 & keep);
    const f1 = ((m0 === m1) ? fpm : ((m1 === 0n) ? mapDel(fpm, 36n) : mapPut(fpm, 36n, m1)));
    if ((e0 === e1)) {
      return f1;
    } else if ((e1 === 0n)) {
      return mapDel(f1, 37n);
    } else {
      return mapPut(f1, 37n, e1);
    }
  }
}

/**
 * True when GPR `r` holds a local code label or a pointer into a jump table or a local label (fpm key 36): such a
 * register may not reach an indirect transfer, be stored, or serve as a load or store address (xav-amir-llbl-step).
 */
// local
/** @param {XaiFpMap} fpm @returns {boolean} */
function xavAmirLlblRegP(fpm, r) {
  return (
    al_bool((al_len(fpm) > 0n)) &&
    (
      numberp(r) &&
      (
        al_bool((r >= 0n)) &&
        (al_bool((r < 16n)) && al_bool((!((al_map_get_or(fpm, 36n, 0n) & xavBitm(r)) === 0n))))
      )
    )
  );
}

/**
 * True when GPR `r` may hold the exact address of a rip-relative label (fpm key 37): user code never reads or writes
 * through one (xav-amir-step-inst; AIR MIR reads a static object only through its tagged pointer), so no runtime
 * `.data`/`.bss` word, static object header or code byte is a user load or store target.
 */
// local
/** @param {XaiFpMap} fpm @returns {boolean} */
function xavAmirElblRegP(fpm, r) {
  return (
    al_bool((al_len(fpm) > 0n)) &&
    (
      numberp(r) &&
      (
        al_bool((r >= 0n)) &&
        (al_bool((r < 16n)) && al_bool((!((al_map_get_or(fpm, 37n, 0n) & xavBitm(r)) === 0n))))
      )
    )
  );
}

/**
 * True when the rip-relative label `lbl` names a non-entry local block label (`l2b[lbl] > 0`, e.g. a catch handler)
 * or a jump table (`xjtbl_*`, bare or behind an XAO object prefix such as `std_xjtbl_1` (xav-amir-user-ns-p), whose
 * words are local block labels of the function that dispatches through it, and the legacy `.Lctbl_*` case tables,
 * which AIR MIR never emits), so its address and every word read through it count as local code labels (fpm key 36).
 */
// local
/** @param {XaiStrIntMap} l2b @returns {boolean} */
function xavAmirCodeRefP(lbl, l2b) {
  if ((!(stringp(lbl) || numberp(lbl)))) {
    return null;
  } else if ((stringp(lbl) &&
    (al_truthy(xavAmirUserNsP(lbl, "xjtbl_")) || al_truthy(xavStrContainsP(lbl, ".Lctbl_"))))) {
    return true;
  } else {
    const k = xavLblKey(lbl);
    return (al_bool(l2b.has(k)) && al_bool(((l2b.get(k) ?? null) > 0n)));
  }
}

/**
 * Runtime trampolines that transfer control to a code address passed in a register (`rt_tail_guard`: r11, the target
 * it jumps or calls after the epilogue; `rt_clone_thread`, `rt_jit_invoke_tramp` and the PAL thread wrappers around
 * rt_clone_thread / pthread_create, `rt_pal_spawn_thread` and every `rt_pal_thread_spawn*` routine
 * (rt_pal_thread_spawn, rt_pal_thread_spawn_tc, rt_pal_thread_spawn_tc_opts, which rt_pal_thread_spawn_tc tail-calls,
 * and rt_pal_thread_spawn_tc_lib, each taking its entry first): rdi, the entry they run; `rt_alloc_clo`: rdi, the code
 * pointer of the closure it returns, which rt_call_clo jumps to and which reloads unmarked from the closure), or -1: a
 * direct call or jump to one is an indirect transfer through that register (xav-amir-step-inst), and none of them may
 * be materialized (xav-amir-forbid-lrip-p).
 */
// local
/** @returns {bigint} */
function xavAmirTrampTargetReg(lbl) {
  if ((!stringp(lbl))) {
    return -1n;
  } else if (al_equal(lbl, "rt_tail_guard")) {
    return 11n;
  } else if ((al_equal(lbl, "rt_clone_thread") ||
    al_equal(lbl, "rt_jit_invoke_tramp") ||
    al_equal(lbl, "rt_pal_spawn_thread") ||
    al_truthy(xavStrStartsWithP(lbl, "rt_pal_thread_spawn")) ||
    al_equal(lbl, "rt_alloc_clo"))) {
    return 7n;
  } else {
    return -1n;
  }
}

/**
 * True when the TC bytes `[off, off+w)` lie inside one word that never holds a code address, so a load of them may
 * leave fpm key 36 clear: the plain-data words (xav-tc-clean-p), the TC self pointer gs:[0], the catch chain
 * gs:[208], the multi-value marker gs:[224] (a stack address) and the stack limit gs:[504]. Every other word may: the
 * xa-try / sandbox unwind rip gs:[360] (rt_try_catch or rt_sb_catch), the actor catch hook gs:[63392]
 * (rt_w2p_actor_catch or rt_acr_actor_catch), the handlers of both catch-record stacks, and any word not audited.
 */
// local
/** @param {bigint} off @param {bigint} w @returns {boolean} */
function xavTcCodeFreeP(off, w) {
  const end = al_wrap((off + w));
  return al_or(
    xavTcCleanP(off, w),
    () => (
      (al_bool((off >= 0n)) && al_bool((end <= 8n))) ||
      (
        (al_bool((off >= 208n)) && al_bool((end <= 216n))) ||
        (
          (al_bool((off >= 224n)) && al_bool((end <= 232n))) ||
          (al_bool((off >= 504n)) && al_bool((end <= 512n)))
        )
      )
    )
  );
}

/**
 * True when loading `w` bytes at `[base+disp]` through TC provenance `p` may read a code address: any byte outside
 * `[0..24)` of a catch record (its handler word `[24..32)`, and the neighbouring records of the contiguous
 * catch-record stack, e.g. `[cslot-8]` is `[ctop+24]` and `[ctop-8]` the previous record's handler), any TC word
 * outside xav-tc-code-free-p through the TC base, and an unknown TC base, kind or offset.
 */
// local
/** @param {bigint} w @returns {boolean} */
function xavTcHandlerLoadP(p, disp, w) {
  if ((p === null)) {
    return null;
  } else if (((!pairp(p)) ||
    (!numberp(tail(p))) ||
    (!(numberp(disp) && (disp >= -1000000000n) && (disp <= 1000000000n))))) {
    return true;
  } else {
    const e = al_wrap((tail(p) + disp));
    if (al_eq(head(p), sym("tcb"))) {
      return al_bool((!(al_truthy(xavTcCodeFreeP(e, w)))));
    } else {
      return (al_bool((e < 0n)) || al_bool((al_wrap((e + w)) > 24n)));
    }
  }
}

/**
 * True when the direct `gs:` load `(70 d off)` may read a code address (fpm key 36): an offset that is not an i32
 * constant or a word outside xav-tc-code-free-p.
 */
// local
/** @returns {boolean} */
function xavTcGsCodeLoadP(off) {
  return al_bool((!(numberp(off) &&
    (off >= -2147483648n) &&
    (off <= 2147483647n) &&
    al_truthy(xavTcCodeFreeP(off, 8n)))));
}

/**
 * Advance the internal-local-label register mask (fpm key 36) across one non-call instruction: a rip-relative `lea` or
 * `mov` (15/16) of a non-entry local block label or a jump table (xav-amir-code-ref-p) or a `lea` of a static data
 * object (xav-amir-static-obj-lbl-p), a load that may read a code address from the thread context (a catch-record
 * handler or neighbouring record, xav-tc-handler-load-p, or a direct `gs:` word outside xav-tc-code-free-p), any GPR
 * load (plain, partial or indexed) whose base or index is itself marked (a word of a jump table, of a local label or
 * of an untagged static object), and arithmetic on an exact label address (fpm key 37, below) set bit `d`;
 * copies/ALU propagate any read bit into `wmask`, constants/clean loads/zeroing idioms clear `wmask`, and the
 * static-object tag right after a static object's `lea` (xav-static-data-tag-p via the synthetic lea-rip `prev-ins`)
 * makes an ordinary value. Key 37 marks a register that may hold the exact address of a rip-relative `lea` label that
 * is not itself marked (a function entry, or rt_b_apply / rt_b_funcall for rt_tail_guard): copies and `cmovcc` keep
 * it, and every other computation from it marks its result with key 36 instead, so `entry + offset` never reaches an
 * indirect transfer. No XMM register ever holds a marked word: xav-amir-step-inst rejects an XMM load of a handler
 * word or through a marked base, and xav-amir-llbl-escape-err a GPR-to-XMM move of a marked GPR.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiFpMap} fpm @param {XaiFpMap} fpm1 @param {XaiStrIntMap} l2b @param {bigint} rmask @param {bigint} wmask @param {XaiStrSet} codeLbls @returns {XaiFpMap} */
function xavAmirLlblStep(ins, prevIns, fpm, fpm1, l2b, rmask, wmask, codeLbls) {
  const op = head(ins);
  const m0 = al_map_get_or(fpm, 36n, 0n);
  const m1 = (((op === 15n) || (op === 16n)) ? (() => {
    const b = xavBit(nth(1n, ins));
    if ((al_truthy(xavAmirCodeRefP(nth(2n, ins), l2b)) ||
      ((op === 15n) && al_truthy(xavAmirStaticObjLblP(nth(2n, ins), codeLbls))))) {
      return (m0 | b);
    } else {
      return (m0 & ((b ^ 65535n) & 65535n));
    }
  })() : ((op === 70n) ? (() => {
    const b = xavBit(nth(1n, ins));
    if (al_truthy(xavTcGsCodeLoadP(nth(2n, ins)))) {
      return (m0 | b);
    } else {
      return (m0 & ((b ^ 65535n) & 65535n));
    }
  })() : (((op === 2n) || (op === 38n) || (op === 135n) || (op === 143n) || (op === 245n)) ? (() => {
    const b = xavBit(nth(1n, ins));
    const w = (() => {
      switch (op) {
        case 38n:
        {
          return 1n;
        }
        case 143n:
        case 245n:
        {
          return 2n;
        }
        case 135n:
        {
          return 4n;
        }
        default:
        {
          return 8n;
        }
      }
    })();
    if ((al_truthy(xavAmirLlblRegP(fpm, nth(2n, ins))) ||
      al_truthy(xavTcHandlerLoadP(xavFpmTcProv(fpm, nth(2n, ins)), nth(3n, ins), w)))) {
      return (m0 | b);
    } else {
      return (m0 & ((b ^ 65535n) & 65535n));
    }
  })() : ((op === 261n) ? (() => {
    const b = xavBit(nth(1n, ins));
    if ((al_truthy(xavAmirLlblRegP(fpm, nth(2n, ins))) || (!(xavFpmTcProv(fpm, nth(2n, ins)) === null)))) {
      return (m0 | b);
    } else {
      return (m0 & ((b ^ 65535n) & 65535n));
    }
  })() : (((op === 40n) ||
    (op === 42n) ||
    (op === 44n) ||
    (op === 187n) ||
    (op === 120n) ||
    (op === 246n) ||
    (op === 247n)) ? (() => {
    const b = xavBit(nth(1n, ins));
    if ((al_truthy(xavAmirLlblRegP(fpm, nth(2n, ins))) ||
      al_truthy(xavAmirLlblRegP(fpm, nth(3n, ins))) ||
      (!(xavFpmTcProv(fpm, nth(2n, ins)) === null)) ||
      (!(xavFpmTcProv(fpm, nth(3n, ins)) === null)))) {
      return (m0 | b);
    } else {
      return (m0 & ((b ^ 65535n) & 65535n));
    }
  })() : ((op === 53n) ? ((m0 & ((2051n ^ 65535n) & 65535n)) | 2n) : (((m0 === 0n) || (wmask === 0n)) ? m0 : (((op === 9n) || (op === 59n)) ? m0 : (((op === 4n) ||
    (op === 80n) ||
    (op === 93n) ||
    (op === 260n) ||
    (op === 271n) ||
    (op === 272n) ||
    al_truthy(xavAmirSetccZextP(ins, prevIns)) ||
    (((op === 24n) || (op === 27n) || (op === 163n)) && al_equal(nth(1n, ins), nth(2n, ins)))) ? (m0 & ((wmask ^ 65535n) & 65535n)) : ((((op === 11n) && al_truthy(xavAmirStaticTagP(prevIns, nth(1n, ins), nth(2n, ins), codeLbls))) ||
    ((op === 14n) && al_truthy(xavAmirStaticTagP(prevIns, nth(2n, ins), nth(3n, ins), codeLbls)))) ? (m0 & ((wmask ^ 65535n) & 65535n)) : ((op === 1n) ? (() => {
    const b = xavBit(nth(1n, ins));
    if (((m0 & xavBit(nth(2n, ins))) === 0n)) {
      return (m0 & ((b ^ 65535n) & 65535n));
    } else {
      return (m0 | b);
    }
  })() : (al_truthy(xavAmirBsxNzP(ins, fpm)) ? (() => {
    const b = xavBit(nth(1n, ins));
    const s = nth(2n, ins);
    if (((m0 & xavBit(s)) === 0n)) {
      return (m0 & ((b ^ 65535n) & 65535n));
    } else {
      return (m0 | b);
    }
  })() : (al_truthy(xavAmirBsxCmoveP(ins, prevIns)) ? (() => {
    const b = xavBit(nth(2n, ins));
    const s = nth(2n, prevIns);
    const treg = nth(3n, ins);
    if (((m0 & (xavBit(s) | xavBit(treg))) === 0n)) {
      return (m0 & ((b ^ 65535n) & 65535n));
    } else {
      return (m0 | b);
    }
  })() : ((op === 76n) ? (() => {
    const d = nth(2n, ins);
    const s = nth(3n, ins);
    if (((!((m0 & xavBit(d)) === 0n)) || (!((m0 & xavBit(s)) === 0n)))) {
      return (m0 | xavBit(d));
    } else {
      return m0;
    }
  })() : ((!((rmask & m0) === 0n)) ? (m0 | wmask) : (m0 & ((wmask ^ 65535n) & 65535n)))))))))))))))));
  const e0 = al_map_get_or(fpm, 37n, 0n);
  const [e1, pm] = xavAmirElblStep(ins, prevIns, e0, rmask, wmask, l2b, codeLbls, xavAmirBsxNzP(ins, fpm));
  const m2 = (m1 | pm);
  const e2 = (e1 & ((m2 ^ 65535n) & 65535n));
  const f1 = ((m2 === 0n) ? (fpm1.has(36n) ? mapDel(fpm1, 36n) : fpm1) : mapPut(fpm1, 36n, m2));
  if ((e2 === 0n)) {
    if (f1.has(37n)) {
      return mapDel(f1, 37n);
    } else {
      return f1;
    }
  } else {
    return mapPut(f1, 37n, e2);
  }
}

/**
 * True when `ins` is `movzx-rb r` (141) right after `setcc cc, r` (140) in the same block: r becomes the flag value
 * 0 or 1 whatever it held before, so no local code label or exact label address mark survives in it.
 */
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavAmirSetccZextP(ins, prevIns) {
  return (
    al_bool((head(ins) === 141n)) &&
    (pairp(prevIns) && (al_eq(head(prevIns), 140n) && al_equal(nth(2n, prevIns), nth(1n, ins))))
  );
}

/**
 * True when `ins` is `cmove d, t` (76 "e") right after `bsf`/`bsr d, s` (78 / 139) `prev-ins` with `s` and `t` both
 * distinct from `d`: a zero source, the only case where bsf/bsr keep `d`, sets ZF and the cmove then takes `t`, so the
 * pair reads `s` and `t` and fully defines `d` (the clz/ctz lowering, any allocatable `d` including r10). `cmovne`,
 * `s == d` (bsf/bsr then read `d` as its source) and `t == d` all let the old `d` survive.
 */
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavAmirBsxCmoveP(ins, prevIns) {
  return (
    al_bool((head(ins) === 76n)) &&
    (
      al_equal(nth(1n, ins), "e") &&
      (
        pairp(prevIns) &&
        (
          (al_eq(head(prevIns), 78n) || al_eq(head(prevIns), 139n)) &&
          (
            al_equal(nth(1n, prevIns), nth(2n, ins)) &&
            (
              al_bool((!(al_equal(nth(2n, prevIns), nth(1n, prevIns))))) &&
              al_bool((!(al_equal(nth(3n, ins), nth(2n, ins)))))
            )
          )
        )
      )
    )
  );
}

/**
 * True when `ins` reads GPRs only as memory addresses or leaves its written GPRs independent of their values (loads
 * of every width, xadd / xchg, which load their register from memory, pop, syscall): such a read of an exact label
 * address (fpm key 37) computes no code address in a register (a load or store through one is rejected outright,
 * xav-amir-step-inst, and a word stored or modified in memory is untracked, docs/internals.md). Never `rep movs`
 * (54/55), which leaves `rsi + n*rcx` and `rdi + n*rcx` in rsi and rdi (the
 * marked address itself with rcx = 0, touching no memory), so a marked rcx, rsi or rdi marks all three key 36, nor
 * `lock cmpxchg` (74), which keeps rax when the memory word equals it (xav-amir-elbl-step keeps rax's own mark).
 */
// local
/** @param {bigint} op @returns {boolean} */
function xavAmirAddrReadOpP(op) {
  return (
    al_bool((op === 2n)) ||
    (
      al_bool((op === 16n)) ||
      (
        al_bool((op === 19n)) ||
        (
          al_bool((op === 38n)) ||
          (
            al_bool((op === 40n)) ||
            (
              al_bool((op === 42n)) ||
              (
                al_bool((op === 44n)) ||
                (
                  al_bool((op === 187n)) ||
                  (
                    al_bool((op === 53n)) ||
                    (
                      al_bool((op === 70n)) ||
                      (
                        al_bool((op === 72n)) ||
                        (
                          al_bool((op === 73n)) ||
                          (
                            al_bool((op === 120n)) ||
                            (
                              al_bool((op === 135n)) ||
                              (
                                al_bool((op === 143n)) ||
                                (
                                  al_bool((op === 245n)) ||
                                  (al_bool((op === 246n)) || (al_bool((op === 247n)) || al_bool((op === 261n))))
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
  );
}

/**
 * True when `prev-ins` (the synthetic same-block lea-rip of xav-amir-lrip-prev) shows register `r` still holding the
 * raw address of a static .rodata object that `tag` tags (xav-static-data-tag-p): the only arithmetic AIR code does on
 * a rip-relative label address, which turns the object's raw address (fpm key 36, xav-amir-static-obj-lbl-p) into a
 * value.
 */
// local
/** @param {bigint} r @param {XaiStrSet} codeLbls @returns {boolean} */
function xavAmirStaticTagP(prevIns, r, tag, codeLbls) {
  return (
    pairp(prevIns)
      ? (
        al_eq(head(prevIns), 15n)
          ? (
            al_equal(nth(1n, prevIns), r)
              ? (
                numberp(tag)
                  ? ((tag >= 1n) ? ((tag <= 7n) ? xavStaticDataTagP(nth(2n, prevIns), tag, codeLbls) : null) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Exact-label-address mask (fpm key 37) after `ins` from `e0`, with the GPRs whose result must be marked a local code
 * label (key 36) instead: (values e1 promoted). A rip-relative `lea` of a label that is neither a local code label nor
 * a static data object (both key 36, xav-amir-llbl-step) sets its register, `mov`, `cmovcc` and `lea r, [s+0]` copy
 * the bit, `lock cmpxchg` keeps rax's own bit (rax is unchanged when the memory word equals it, else that untracked
 * word), every write that does not compute from a marked register clears it, and every other computation from a marked
 * register (add/sub of any immediate, `lea` with a displacement, reg-reg ALU, partial moves, shifts, lea-sib,
 * `rep movs`, ...) promotes its written GPRs to key 36.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} e0 @param {bigint} rmask @param {bigint} wmask @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls @param {boolean} nzBsxP */
function xavAmirElblStep(ins, prevIns, e0, rmask, wmask, l2b, codeLbls, nzBsxP) {
  const op = head(ins);
  const notw = ((wmask ^ 65535n) & 65535n);
  if ((op === 15n)) {
    const b = xavBit(nth(1n, ins));
    if ((al_truthy(xavAmirCodeRefP(nth(2n, ins), l2b)) ||
      al_truthy(xavAmirStaticObjLblP(nth(2n, ins), codeLbls)))) {
      return [(e0 & ((b ^ 65535n) & 65535n)), 0n];
    } else {
      return [((e0 & ((b ^ 65535n) & 65535n)) | b), 0n];
    }
  } else if ((e0 === 0n)) {
    return [0n, 0n];
  } else if ((op === 74n)) {
    return [e0, 0n];
  } else if (al_truthy(xavAmirSetccZextP(ins, prevIns))) {
    return [(e0 & notw), 0n];
  } else if ((op === 1n)) {
    const b = xavBit(nth(1n, ins));
    const e1 = (e0 & notw);
    return [(((e0 & xavBit(nth(2n, ins))) === 0n) ? e1 : (e1 | b)), 0n];
  } else if (al_truthy(nzBsxP)) {
    const b = xavBit(nth(1n, ins));
    const s = nth(2n, ins);
    const e1 = (e0 & notw);
    return [e1, (((e0 & xavBit(s)) === 0n) ? 0n : b)];
  } else if (al_truthy(xavAmirBsxCmoveP(ins, prevIns))) {
    const b = xavBit(nth(2n, ins));
    const s = nth(2n, prevIns);
    const treg = nth(3n, ins);
    const e1 = (e0 & notw);
    const sE = al_bool((!((e0 & xavBit(s)) === 0n)));
    const tE = al_bool((!((e0 & xavBit(treg)) === 0n)));
    return [(al_truthy(tE) ? (e1 | b) : e1), (al_truthy(sE) ? b : 0n)];
  } else if ((op === 76n)) {
    const b = xavBit(nth(2n, ins));
    return [(((e0 & (b | xavBit(nth(3n, ins)))) === 0n) ? e0 : (e0 | b)), 0n];
  } else if (((op === 14n) && (!((e0 & xavBit(nth(2n, ins))) === 0n)))) {
    const b = xavBit(nth(1n, ins));
    const e1 = (e0 & notw);
    if (al_equal(nth(3n, ins), 0n)) {
      return [(e1 | b), 0n];
    } else {
      return [e1, b];
    }
  } else if ((((op === 11n) || (op === 12n)) && (!((e0 & xavBit(nth(1n, ins))) === 0n)))) {
    if (al_equal(nth(2n, ins), 0n)) {
      return [e0, 0n];
    } else {
      return [(e0 & notw), xavBit(nth(1n, ins))];
    }
  } else if (((wmask === 0n) || ((rmask & e0) === 0n) || al_truthy(xavAmirAddrReadOpP(op)))) {
    return [(e0 & notw), 0n];
  } else {
    return [(e0 & notw), wmask];
  }
}

/**
 * Local-code-label escape check: "", or why `ins` copies a local code label (fpm key 36) out of the register file
 * outside the h.catch.enter handler slot `[cslot+24]`, preventing spill-and-reload indirect jumps to local labels.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiFpMap} fpm @param {XaiStrIntMap} l2b @returns {string} */
function xavAmirLlblEscapeErr(ins, prevIns, fpm, l2b) {
  if (al_truthy(xavFpmBareP(fpm))) {
    return "";
  } else {
    const src = xavAmirEscapeSrc(ins);
    const m0 = al_map_get_or(fpm, 36n, 0n);
    if (((src < 0n) || ((m0 & xavBitm(src)) === 0n))) {
      return "";
    } else if (((head(ins) === 3n) &&
      al_eq(xavFpmTcKind(fpm, xavI1(ins)), sym("cslot")) &&
      al_equal(xavI2(ins), 24n) &&
      al_truthy(xavAmirHlblP(ins, prevIns, l2b)))) {
      return "";
    } else {
      return "local code label escapes register file outside h.catch.enter handler slot";
    }
  }
}

/**
 * Exact-label-address escape check: "", or why `ins` copies an exact label address (fpm key 37) where the verifier
 * would lose its mark although it tracks the destination: an XMM register, a frame slot (push, or a store whose base
 * is rbp, rsp or a frame copy, `be` non-nil) or a thread-context word (a direct `gs:` store, or a store through a TC
 * pointer, `tcbp` non-nil: the multi-value words take any value and reload unmarked from the code-free
 * allowlist), from which a reload or round trip could take arithmetic unmarked (MED-1: `entry + offset`), or a global
 * (mov-ripr, whose only target, a profiling counter, mov-rrip reloads raw and unmarked). A store to other memory is
 * allowed (a closure's code pointer) and reloads untracked, like every word read through an untracked pointer
 * (docs/internals.md).
 */
// local
/** @param {readonly unknown[]} ins @param {XaiFpMap} fpm @returns {string} */
function xavAmirElblEscapeErr(ins, be, tcbp, fpm) {
  if (al_truthy(xavFpmBareP(fpm))) {
    return "";
  } else {
    const src = xavAmirEscapeSrc(ins);
    const op = head(ins);
    if (((src < 0n) || ((al_map_get_or(fpm, 37n, 0n) & xavBitm(src)) === 0n))) {
      return "";
    } else if (((op === 79n) || (op === 92n) || (op === 259n))) {
      return "rip-relative label address escapes into an XMM register";
    } else if (((op === 18n) || (!(be === null)))) {
      return "rip-relative label address escapes into a frame slot";
    } else if (((op === 71n) || (!(tcbp === null)))) {
      return "rip-relative label address escapes into the thread context";
    } else if ((op === 17n)) {
      return "rip-relative label address escapes into a global";
    } else {
      return "";
    }
  }
}

/**
 * Entry state of the handler of the catch record `(label . rsp-h)` on top of this function's catch stack for an unwind
 * from throw state `s` (xav-amir-throw-edge): the frame as `s` holds it (slots, GC count, saved roots), rsp and rbp
 * restored from the record (rsp-h), the record popped (catch stack `rest`); rax the delivered value (tagged and
 * unmarked: both unwind paths copy rdi into rax, and every delivery site refuses an rdi with provenance or an fpm key
 * 36/37/56 mark, xav-amir-deliver-err), r9 and r10 the popped record and its prev link (TC pointers of unknown
 * offset), r11 the handler address (both unwind paths enter through `jmp r11`, so r11 is a local code label, fpm key
 * 36, and the handler can never call or jump back into itself in an unchecked state), rbx/r14/r15 what the thrower
 * left (raw, dirty, frame and TC pointers of unknown offset), the other caller-saved GPRs raw with the provenance `s`
 * gives them, rcx/rdx/rsi/r8 dead (state slot 13: the unwinder or a throwing callee may leave anything there; the
 * multi-value receiver's verified count check revives rdx/rcx/r8, xav-amir-make-edges-fx), and the multi-value
 * registers clean for that count check (rt_unwind_return clears the marker; a catch-ret tail checks every value it
 * delivers).
 */
/** @param {XaiAmirSt} s @param {bigint} rspH @param {readonly unknown[]} rest @returns {XaiAmirSt} */
function xavAmirHandlerSt(s, rspH, rest) {
  const fc = xavAmirLlblClr(xavFpmCatchChanged(al_at(s, 10n)), 1537n);
  const f0 = mapPut(fc, 36n, (al_map_get_or(fc, 36n, 0n) | 2048n));
  const f1 = xavFpmTcTaintMask(xavFpmDelMask(f0, 3585n), 1536n, 0n);
  const f2 = xavFpmTcTaintMask(xavFpmTaintMask(f1, 49160n, 0n), 49160n, 0n);
  const f3 = (pairp(rest) ? mapPut(f2, 35n, rest) : (f2.has(35n) ? mapDel(f2, 35n) : f2));
  const scd = al_at(s, 13n);
  const hcd0 = xavCdPack((326n | (xavCdDead(scd) & ((3585n ^ 65535n) & 65535n))), 0n, scd);
  const hcd = xavCdClrPtr60(xavCdClrAdr(hcd0, 1n), 61439n);
  return xavAmirStCfi(
    xavAmirMkSt(rspH, al_at(s, 1n), xavFlagSet(xavFlagSet(xavFlagClr(al_at(s, 2n), 14848n), 16384n), 448n), 4096n, 0n, xavVkSet(xavVkClobberMaskLoop(al_at(s, 5n), 53198n, 0n), 0n, 1n), al_at(s, 6n), al_at(s, 7n), xavAmirPackAux(0n, 0n, 0n), (al_at(s, 9n) & 4096n), f3, new Map(), 0n, hcd),
    4294901758n,
    0n,
    al_at(s, 16n)
  );
}

/**
 * Catch edge of throw point `ins` at index `idx`, stepped from `st` to `nst`: when this function's catch stack (fpm key
 * 35, xav-amir-cstack-step) is non-empty, every call (a callee may execute h.catch-ret) and every call, jump or
 * conditional jump to a trap label (rt_unwind_return unwinds; the others are fatal, counted all the same) may unwind
 * into the handler of the innermost record, which is entered in xav-amir-handler-st of the state after the call (or at
 * the trap), with each caller-saved GPR that held a frame or TC pointer before it tainted (the thrower may leave it as
 * it was, xav-fpm-call-clobber); the inline catch-ret tail passes its own state as `nst` with `tail-p`. The throw
 * point's rsp may not lie above the record's saved rsp, whose frame the call's return address, a callee's frame or
 * rt_unwind_return's saves would overwrite, nor may the record's saved rsp lie above the active GC root window
 * `-8*(nhi+2)` (running-count HI). Returns (values ok edges err).
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {XaiAmirSt} nst @param {boolean} tailP @param {XaiStrIntMap} l2b @param {string} fnName @param {bigint} idx @param {XaiEdgeList} edges */
function xavAmirThrowEdge(ins, st, nst, tailP, l2b, fnName, idx, edges) {
  const fpmSt = al_at(st, 10n);
  if ((al_len(fpmSt) === 0n)) {
    return [true, edges, ""];
  } else {
    const cs = al_map_get_or(fpmSt, 35n, null);
    if ((!pairp(cs))) {
      return [true, edges, ""];
    } else {
      const op = head(ins);
      const tgt = (((op === 9n) || (op === 7n) || (op === 8n)) ? xavI1(ins) : (((op === 5n) || (op === 6n)) ? xavI2(ins) : null));
      const trap = ((!(tgt === null)) ? xavTrapLabelP(tgt) : null);
      const s = (al_truthy(tailP) ? nst : (al_equal(tgt, "rt_x64_wr_slow") ? null : ((al_truthy(trap) || (op === 9n) || (op === 59n)) ? xavAmirStCfiOf(
        xavAmirMkSt(al_at(nst, 0n), al_at(nst, 1n), al_at(nst, 2n), al_at(nst, 3n), al_at(nst, 4n), al_at(nst, 5n), al_at(nst, 6n), al_at(nst, 7n), al_at(nst, 8n), al_at(nst, 9n), xavFpmCallClobber(fpmSt, 4039n, 0n), al_at(nst, 11n), al_at(nst, 12n), al_at(nst, 13n)),
        nst
      ) : null)));
      const top = head(cs);
      const sNs = ((s === null) ? 0n : al_at(s, 1n));
      const sFl = ((s === null) ? 0n : al_at(s, 2n));
      const sNhi = ((xavHi(sFl) > sNs) ? xavHi(sFl) : sNs);
      if ((s === null)) {
        return [true, edges, ""];
      } else if ((al_at(st, 0n) > tail(top))) {
        return [null, edges, (fnName + "@" + al_str(idx) + ": unwind from rsp=" + al_str(al_at(st, 0n)) + " above the saved rsp=" + al_str(tail(top)) + " of the catch record it targets")];
      } else if ((al_truthy(xavFlagPm(sFl, 1n)) &&
        al_truthy(xavFlagPm(sFl, 2n)) &&
        (sNhi > 0n) &&
        (tail(top) > al_wrap((-8n * al_wrap((sNhi + 2n))))))) {
        return [null, edges, (fnName + "@" + al_str(idx) + ": unwind to saved rsp=" + al_str(tail(top)) + " above active GC root slots (nhi=" + al_str(sNhi) + ")")];
      } else if ((fpmSt.has(38n) || (!(al_map_get_or(fpmSt, 39n, 0n) === 0n)))) {
        return [null, edges, (fnName + "@" + al_str(idx) + ": R4 violation: unwind into catch handler while r12/r13 borrowed")];
      } else if (((!(al_truthy(xavFlagPm(sFl, 1n)))) && (!(al_at(st, 7n) === null)))) {
        return [null, edges, (fnName + "@" + al_str(idx) + ": R3 violation: unwind with live compact callee-save slot")];
      } else {
        return [true, cons(
          cons(
            (l2b.get(xavLblKey(head(top))) ?? null),
            xavAmirHandlerDlvCfi(xavAmirHandlerSt(s, tail(top), tail(cs)), (al_truthy(tailP) ? nst : st), tailP, (al_bool((!al_truthy(tailP))) && al_equal(tgt, "rt_unwind_return")))
          ),
          edges
        ), ""];
      }
    }
  }
}

/**
 * Handler entry state `hst` (xav-amir-handler-st) for a delivery from throw state `s` of this function (the state
 * before the transfer: a `call rt_unwind_return` step already clobbers rdi's marks): rax takes the F/S marks of the
 * delivered rdi (an rt_unwind_return transfer `uw-p`, or the inline catch-ret tail `tail-p`, which
 * also delivers rdx, rcx and r8 with their own marks), so a forged word never comes back as a clean value.
 */
/** @param {XaiAmirSt} hst @param {XaiAmirSt} s @param {boolean} tailP @param {boolean} uwP @returns {XaiAmirSt} */
function xavAmirHandlerDlvCfi(hst, s, tailP, uwP) {
  if ((!(al_truthy(tailP) || al_truthy(uwP)))) {
    return hst;
  } else {
    const as = al_at(s, 14n);
    const a1 = xavCfaPut(al_at(hst, 14n), 0n, xavCfiHasP(as, 0n, 7n), xavCfiHasP(as, 16n, 7n), null);
    const a2 = (
      al_truthy(tailP)
        ? xavCfaPut(
          xavCfaPut(
            xavCfaPut(a1, 2n, xavCfiHasP(as, 0n, 2n), xavCfiHasP(as, 16n, 2n), null),
            1n,
            xavCfiHasP(as, 0n, 1n),
            xavCfiHasP(as, 16n, 1n),
            null
          ),
          8n,
          xavCfiHasP(as, 0n, 8n),
          xavCfiHasP(as, 16n, 8n),
          null
        )
        : a1
    );
    return xavAmirStCfi(hst, a2, al_at(hst, 15n), al_at(hst, 16n));
  }
}

/**
 * GC-root check of a store of `w` bytes into the thread context at offset `off` (direct gs: or through the exact TC
 * base) by `ins` in value-kind state `vk`: every collection scans mv-roots gs:[232..264) and extra-args
 * gs:[512 .. 512 + 8*gs:[200]) as roots, and multi-value receivers, catch handlers and callees load them as tagged
 * values, so a store overlapping gs:[232..264) or gs:[512..8704) must be an aligned qword of a value (a GPR of kind
 * tagged or any, an immediate fixnum or nil), never a raw or uninitialized word or a partial, XMM or atomic store.
 * "" or why.
 */
/** @param {readonly unknown[]} ins @param {bigint} w @param {bigint} vk @returns {string} */
function xavAmirRootWordStoreErr(ins, off, w, vk) {
  const rgn = ((!numberp(off)) ? "" : (((off < 264n) && (al_wrap((off + w)) > 232n)) ? "mv-roots gs:[232..264)" : (((off < 8704n) && (al_wrap((off + w)) > 512n)) ? "extra-args gs:[512..8704)" : "")));
  if (al_equal(rgn, "")) {
    return "";
  } else if ((!((w === 8n) && ((off & 7n) === 0n)))) {
    return ("partial or unaligned store into the GC-scanned " + rgn);
  } else {
    const op = head(ins);
    if (((op === 71n) || (op === 3n))) {
      const k = xavVkGet(vk, ((op === 71n) ? nth(2n, ins) : nth(3n, ins)));
      if (((k === 1n) || (k === 3n))) {
        return "";
      } else {
        return ("raw word stored into the GC-scanned " + rgn);
      }
    } else if (((op === 150n) || (op === 142n))) {
      const imm = ((op === 150n) ? nth(2n, ins) : nth(3n, ins));
      if ((al_equal(imm, 7n) || al_equal(al_mod(imm, 8n), 0n))) {
        return "";
      } else {
        return ("raw immediate stored into the GC-scanned " + rgn);
      }
    } else {
      return ("XMM or atomic store into the GC-scanned " + rgn);
    }
  }
}

