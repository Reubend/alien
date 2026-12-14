// [Alien pure view (ts) | 133 fns, 0 structs | 1 effectful]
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Compare internal label prefixes without allocating slices for every audit or branch. */
export function xaAcrPStartsWithP(s: unknown, pfx: unknown): unknown {
  return (stringp(s) ? stringEqAt(s, 0n, pfx) : null);
}

/** Index of the last "/" in nm at or before byte i, or -1 when nm has no module qualifier there. */
// local
function xaAcrPLastSlash(nm: unknown, i: unknown): unknown {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(nm, i) === 47n)) {
    return i;
  } else {
    return xaAcrPLastSlash(nm, al_wrap((i - 1n)));
  }
}

/**
 * Base name of a possibly module-qualified AIR function name: the part after its last "/"
 * (`acr_net/__acr_rt_tcp_listen` -> `__acr_rt_tcp_listen`).
 */
// local
function xaAcrPBaseName(nm: unknown): unknown {
  const i = xaAcrPLastSlash(nm, al_wrap((al_len(nm) - 1n)));
  if ((i < 0n)) {
    return nm;
  } else {
    return al_sub(nm, al_wrap((i + 1n)), al_len(nm));
  }
}

/**
 * Map a hook stub name to its (rt_acr_* routine, capability, exact arity) triple, or nil. Only a base name
 * that is exactly `__acr_rt_<hook>` (optionally module-qualified) is a hook: `my__acr_rt_tcp_close` and the
 * retired raw-i64 `__acr_rt_epoll_wait_fd` stay ordinary functions. The capability is the one the trusted stubs
 * declare (lib/acr_supervisor.aln: !actors, lib/acr_net.aln: !io, or the list ("io" "fs-ro") for the file
 * transfer hook, which opens paths) and the arity is the rt_acr_* routine's. Every routine here takes and
 * returns tagged vals only.
 */
// local
function xaAcrPHookInfo(nm: unknown): unknown {
  if ((!stringp(nm))) {
    return null;
  } else {
    const b = xaAcrPBaseName(nm);
    if (al_equal(b, "__acr_rt_link")) {
      return ["rt_acr_link", "actors", 1n];
    } else if (al_equal(b, "__acr_rt_unlink")) {
      return ["rt_acr_unlink", "actors", 1n];
    } else if (al_equal(b, "__acr_rt_pid_alive")) {
      return ["rt_acr_pid_alive", "actors", 1n];
    } else if (al_equal(b, "__acr_rt_trap_exit")) {
      return ["rt_acr_trap_exit", "actors", 1n];
    } else if (al_equal(b, "__acr_rt_exit_signal")) {
      return ["rt_acr_exit_signal", "actors", 2n];
    } else if (al_equal(b, "__acr_rt_demonitor")) {
      return ["rt_acr_demonitor", "actors", 1n];
    } else if (al_equal(b, "__acr_rt_make_ref")) {
      return ["rt_acr_make_ref", "actors", 0n];
    } else if (al_equal(b, "__acr_rt_monotonic_ns")) {
      return ["rt_acr_monotonic_ns", "io", 1n];
    } else if (al_equal(b, "__acr_rt_tcp_listen")) {
      return ["rt_acr_tcp_listen", "io", 1n];
    } else if (al_equal(b, "__acr_rt_tcp_listen_reuseport")) {
      return ["rt_acr_tcp_listen_reuseport", "io", 1n];
    } else if (al_equal(b, "__acr_rt_tcp_accept")) {
      return ["rt_acr_tcp_accept", "io", 2n];
    } else if (al_equal(b, "__acr_rt_tcp_connect")) {
      return ["rt_acr_tcp_connect", "io", 3n];
    } else if (al_equal(b, "__acr_rt_tcp_read")) {
      return ["rt_acr_tcp_read", "io", 3n];
    } else if (al_equal(b, "__acr_rt_tcp_write")) {
      return ["rt_acr_tcp_write", "io", 3n];
    } else if (al_equal(b, "__acr_rt_tcp_sendfile")) {
      return ["rt_acr_tcp_sendfile", ["io", "fs-ro"], 3n];
    } else if (al_equal(b, "__acr_rt_tcp_close")) {
      return ["rt_acr_tcp_close", "io", 1n];
    } else if (al_equal(b, "__acr_rt_tcp_peer_addr")) {
      return ["rt_acr_tcp_peer_addr", "io", 1n];
    } else if (al_equal(b, "__acr_rt_signal_arm")) {
      return ["rt_acr_signal_arm", "io", 0n];
    } else if (al_equal(b, "__acr_rt_signal_wait")) {
      return ["rt_acr_signal_wait", "io", 1n];
    } else if (al_equal(b, "__acr_rt_tcp_owner_cas")) {
      return ["rt_acr_tcp_owner_cas", "io", 4n];
    } else if (al_equal(b, "__acr_rt_tcp6_listen")) {
      return ["rt_acr_tcp6_listen", "io", 1n];
    } else if (al_equal(b, "__acr_rt_tcp6_listen_reuseport")) {
      return ["rt_acr_tcp6_listen_reuseport", "io", 1n];
    } else if (al_equal(b, "__acr_rt_tcp6_connect")) {
      return ["rt_acr_tcp6_connect", "io", 3n];
    } else if (al_equal(b, "__acr_rt_udp_bind")) {
      return ["rt_acr_udp_bind", "io", 2n];
    } else if (al_equal(b, "__acr_rt_udp_send_to")) {
      return ["rt_acr_udp_send_to", "io", 5n];
    } else if (al_equal(b, "__acr_rt_udp_recv_from")) {
      return ["rt_acr_udp_recv_from", "io", 3n];
    } else if (al_equal(b, "__acr_rt_udp_recv_batch")) {
      return ["rt_acr_udp_recv_batch", "io", 4n];
    } else if (al_equal(b, "__acr_rt_udp_send_batch")) {
      return ["rt_acr_udp_send_batch", "io", 5n];
    } else if (al_equal(b, "__acr_rt_udp_set_gro")) {
      return ["rt_acr_udp_set_gro", "io", 2n];
    } else if (al_equal(b, "__acr_rt_udp_send_gso")) {
      return ["rt_acr_udp_send_gso", "io", 6n];
    } else if (al_equal(b, "__acr_rt_udp_recv_gro")) {
      return ["rt_acr_udp_recv_gro", "io", 3n];
    } else if (al_equal(b, "__acr_rt_udp_close")) {
      return ["rt_acr_udp_close", "io", 1n];
    } else if (al_equal(b, "__acr_rt_recv_i64_vec")) {
      return ["rt_acr_recv_i64_vec", "actors", 1n];
    } else if (al_equal(b, "__acr_rt_recv_f64_vec")) {
      return ["rt_acr_recv_f64_vec", "actors", 1n];
    } else {
      return null;
    }
  }
}

/**
 * Map a direct call/tailcall target to the hook triple of a stub that xa-acr-p-fn-name-set approved, or nil
 * for an ordinary function (user-fns maps ordinary functions to t and approved stubs to their triple).
 */
// local
function xaAcrPRewriteLinkHook(nm: unknown, userFns: unknown): unknown {
  if (stringp(nm)) {
    const v = xaSbGetVal(nm, userFns);
    if (pairp(v)) {
      return v;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Return t iff AIR type ty (a string or symbol) is the tagged `val` representation. */
// local
function xaAcrPValTypeP(ty: unknown): unknown {
  return (al_bool((!(ty === null))) && al_equal(al_str(ty), "val"));
}

/** Return t iff every parameter entry in params is AIR type `val` (no raw i64/f64/ptr representation). */
// local
function xaAcrPAllValParamsP(params: unknown): unknown {
  if ((params === null)) {
    return true;
  } else if ((!pairp(params))) {
    return null;
  } else if (al_truthy(xaAcrPValTypeP(xaAirVParamType(head(params))))) {
    return xaAcrPAllValParamsP(tail(params));
  } else {
    return null;
  }
}

/**
 * Return t iff every call-site operand in ops is a `val` SSA value or a nil/t/symbol/string immediate; raw
 * i64/f64 immediates and imm-data words fail, since a hook's rt_acr_* routine reads tagged words only.
 */
// local
function xaAcrPAllValOpsP(ops: unknown, valtbl: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else if ((!pairp(ops))) {
    return null;
  } else if (((!(al_eq(xaAirVOpTag(head(ops)), sym("imm-data")))) &&
    al_truthy(xaAcrPValTypeP(xaAirVOpType(head(ops), valtbl))))) {
    return xaAcrPAllValOpsP(tail(ops), valtbl);
  } else {
    return null;
  }
}

/**
 * Return t iff an instruction's destination list is empty or one `val`, the only shapes a val-returning
 * rt_acr_* routine can fill.
 */
// local
function xaAcrPValDstsP(dsts: unknown): unknown {
  return (
    (dsts === null)
      ? true
      : (
        pairp(dsts)
          ? ((tail(dsts) === null) ? xaAcrPValTypeP(xaAirVDstType(head(dsts))) : null)
          : null
      )
  );
}

/** Return t iff a function return list rets is exactly one `val`. */
// local
function xaAcrPValRetsP(rets: unknown): unknown {
  return (pairp(rets) ? ((tail(rets) === null) ? xaAcrPValTypeP(head(rets)) : null) : null);
}

/**
 * Runtime capabilities required by hook triple hk under a module `--caps` allowlist: TCP/TCP6/UDP hooks
 * perform socket I/O and require `net` in addition to the stub's declared `!io` / `!fs-ro` capabilities.
 */
// local
function xaAcrPHookModCaps(hk: unknown): unknown {
  const rt = nth(0n, hk);
  const sc = nth(1n, hk);
  if (al_equal(rt, "rt_acr_tcp_sendfile")) {
    return ["io", "net", "fs-ro"];
  } else if ((al_truthy(xaAcrPStartsWithP(rt, "rt_acr_tcp")) ||
    al_truthy(xaAcrPStartsWithP(rt, "rt_acr_udp")))) {
    return ["io", "net"];
  } else if (pairp(sc)) {
    return sc;
  } else {
    return [sc];
  }
}

/** First capability in cs not permitted by `--caps` allowlist allowed, or nil when every capability holds. */
// local
function xaAcrPFirstMissingCap(cs: unknown, allowed: unknown): unknown {
  if ((cs === null)) {
    return null;
  } else if ((xaCapAllowedP(head(cs), allowed) === null)) {
    return head(cs);
  } else {
    return xaAcrPFirstMissingCap(tail(cs), allowed);
  }
}

/**
 * Fail closed unless a direct call/tailcall of hook hk passes the module `--caps` allowlist, passes exactly
 * hk's arity of `val` operands and (for a call) binds at most one `val` (for a tailcall dsts-ok-p says the
 * caller returns one `val`), so the rt_acr_* routine never bypasses `--caps`, reads an unset argument register,
 * or returns into the wrong register class.
 */
// local
function xaAcrPCheckHookSite(hk: unknown, tgt: unknown, ops: unknown, dstsOkP: unknown, valtbl: unknown, fnName: unknown, opstr: unknown): unknown {
  if (pairp(tail(tail(tail(hk))))) {
    throw new Error(("Capability error in " + fnName + ": " + tgt + " requires capability " + nth(3n, hk)));
  } else if ((!(xaListLen(ops) === nth(2n, hk)))) {
    throw new Error(("acr-pass: hook stub " + tgt + " called with " + al_str(xaListLen(ops)) + " argument(s) in " + fnName + " (" + opstr + "), expected " + al_str(nth(2n, hk))));
  } else if ((!(al_truthy(xaAcrPAllValOpsP(ops, valtbl))))) {
    throw new Error(("acr-pass: hook stub " + tgt + " called with a non-val argument in " + fnName + " (" + opstr + ")"));
  } else if ((!al_truthy(dstsOkP))) {
    throw new Error(("acr-pass: hook stub " + tgt + " result is not a single val in " + fnName + " (" + opstr + ")"));
  } else {
    return true;
  }
}

/** Fold the capability bits of hook capability names cs onto acc (tail-recursive). */
// local
function xaAcrPHookCapMaskAcc(cs: unknown, acc: unknown): unknown {
  if (pairp(cs)) {
    return xaAcrPHookCapMaskAcc(tail(cs), (acc | xaAirCapBit(head(cs))));
  } else {
    return acc;
  }
}

/** Capability bitmask of a hook capability field: one capability name, or a list of names that must all hold. */
// local
function xaAcrPHookCapMask(c: unknown): unknown {
  if ((c === null)) {
    return 0n;
  } else if (pairp(c)) {
    return xaAcrPHookCapMaskAcc(c, 0n);
  } else {
    return xaAirCapBit(c);
  }
}

/** Append " !<name>" for every remaining hook capability name in cs onto acc (tail-recursive). */
// local
function xaAcrPHookCapStrAcc(cs: unknown, acc: unknown): unknown {
  if (pairp(cs)) {
    return xaAcrPHookCapStrAcc(tail(cs), xaCat3(acc, " !", head(cs)));
  } else {
    return acc;
  }
}

/** Display form ("io" or "io !fs-ro") of a hook capability field for diagnostics. */
// local
function xaAcrPHookCapStr(c: unknown): unknown {
  if ((c === null)) {
    return "";
  } else if (pairp(c)) {
    return xaAcrPHookCapStrAcc(tail(c), head(c));
  } else {
    return c;
  }
}

/**
 * Prefix the hook capability attribute ((cap <c>), or (caps <mask>) for a multi-capability hook) to a
 * rewritten call.rt/tailcall.rt attribute list, so the final AIR verification still requires the caller to
 * hold every capability the replaced stub call needed.
 */
// local
function xaAcrPHookAttrs(attrs: unknown, hk: unknown): unknown {
  if (pairp(nth(1n, hk))) {
    return cons(["caps", xaAcrPHookCapMask(nth(1n, hk))], attrs);
  } else {
    return cons(["cap", nth(1n, hk)], attrs);
  }
}

/** Strip the internal __xa_b_ builtin-alias prefix when present. */
// local
function xaAcrPStripBPfx(nm: unknown): unknown {
  if ((stringp(nm) && (al_len(nm) >= 7n) && al_equal(al_sub(nm, 0n, 7n), "__xa_b_"))) {
    return al_sub(nm, 7n, al_len(nm));
  } else {
    return nm;
  }
}

/** Return t iff rt-name is a stock runtime routine forbidden under the ACR green-actor runtime. */
// local
function xaAcrPForbiddenRtP(nm: unknown): unknown {
  return (
    al_equal(nm, "rt_b_xa_jit_call") ||
    (
      al_equal(nm, "rt_b_xa_jit_sandbox") ||
      (
        al_equal(nm, "rt_b_xa_jit_sandbox_stats") ||
        (al_equal(nm, "rt_b_xa_jit_sandbox_isolated") || al_equal(nm, "rt_b_mmap_file"))
      )
    )
  );
}

/** Return t iff lbl is a stock builtin-closure label forbidden under the ACR runtime. */
// local
function xaAcrPForbiddenCloP(lbl: unknown): unknown {
  return (
    al_equal(lbl, "rt_clo_xa_jit_call") ||
    (
      al_equal(lbl, "rt_clo_xa_jit_sandbox") ||
      (
        al_equal(lbl, "rt_clo_xa_jit_sandbox_stats") ||
        (al_equal(lbl, "rt_clo_xa_jit_sandbox_isolated") || al_equal(lbl, "rt_clo_mmap_file"))
      )
    )
  );
}

/** Return t iff bare builtin name nm (after stripping __xa_b_) is forbidden under ACR. */
// local
function xaAcrPForbiddenBareP(nm: unknown): unknown {
  return (
    al_equal(nm, "xa-jit-call") ||
    (
      al_equal(nm, "xa-jit-sandbox") ||
      (
        al_equal(nm, "xa-jit-sandbox-stats") ||
        (al_equal(nm, "xa-jit-sandbox-isolated") || al_equal(nm, "mmap-file"))
      )
    )
  );
}

/** Return t iff symbol/label nm is a forbidden rt_b_* or rt_clo_* runtime label. */
// local
function xaAcrPForbiddenSymP(nm: unknown): unknown {
  return (
    al_truthy(xaAcrPStartsWithP(nm, "rt_"))
      ? al_or(xaAcrPForbiddenRtP(nm), () => xaAcrPForbiddenCloP(nm))
      : null
  );
}

/** Map a stock actor, dirty-I/O or clock (vDSO) call.rt/tailcall.rt target to its rt_acr_* replacement, or nil. */
// local
function xaAcrPRewriteActorRt(nm: unknown): unknown {
  if (al_equal(nm, "rt_b_self")) {
    return "rt_acr_self";
  } else if (al_equal(nm, "rt_b_spawn")) {
    return "rt_acr_spawn";
  } else if (al_equal(nm, "rt_b_send")) {
    return "rt_acr_send";
  } else if (al_equal(nm, "rt_b_recv")) {
    return "rt_acr_recv";
  } else if (al_equal(nm, "rt_b_recv_timeout")) {
    return "rt_acr_recv_timeout";
  } else if (al_equal(nm, "rt_b_recv_deadline")) {
    return "rt_acr_recv_deadline";
  } else if (al_equal(nm, "rt_b_recv_mbox_raw")) {
    return "rt_acr_recv_mbox_raw";
  } else if (al_equal(nm, "rt_b_monitor")) {
    return "rt_acr_monitor";
  } else if (al_equal(nm, "rt_b_read_file")) {
    return "rt_acr_io_read_file";
  } else if (al_equal(nm, "rt_b_write_file")) {
    return "rt_acr_io_write_file";
  } else if (al_equal(nm, "rt_b_append_file")) {
    return "rt_acr_io_append_file";
  } else if (al_equal(nm, "rt_b_bytes_write_file")) {
    return "rt_acr_io_bytes_write_file";
  } else if (al_equal(nm, "rt_b_fd_flock")) {
    return "rt_acr_io_fd_flock";
  } else if (al_equal(nm, "rt_b_fd_fdatasync")) {
    return "rt_acr_io_fd_fdatasync";
  } else if (al_equal(nm, "rt_b_fd_fsync_dir")) {
    return "rt_acr_io_fd_fsync_dir";
  } else if (al_equal(nm, "rt_b_sys_stat")) {
    return "rt_acr_io_sys_stat";
  } else if (al_equal(nm, "rt_b_sys_mkdir")) {
    return "rt_acr_io_sys_mkdir";
  } else if (al_equal(nm, "rt_b_sys_rename")) {
    return "rt_acr_io_sys_rename";
  } else if (al_equal(nm, "rt_b_sys_unlink")) {
    return "rt_acr_io_sys_unlink";
  } else if (al_equal(nm, "rt_b_read_line")) {
    return "rt_acr_io_read_line";
  } else if (al_equal(nm, "rt_b_sys_exec")) {
    return "rt_acr_io_sys_exec";
  } else if (al_equal(nm, "rt_b_proc_spawn")) {
    return "rt_acr_io_proc_spawn";
  } else if (al_equal(nm, "rt_b_proc_write")) {
    return "rt_acr_io_proc_write";
  } else if (al_equal(nm, "rt_b_proc_read_line")) {
    return "rt_acr_io_proc_read_line";
  } else if (al_equal(nm, "rt_b_proc_wait")) {
    return "rt_acr_io_proc_wait";
  } else if (al_equal(nm, "rt_b_sys_lstat")) {
    return "rt_acr_io_sys_lstat";
  } else if (al_equal(nm, "rt_b_sys_readlink")) {
    return "rt_acr_io_sys_readlink";
  } else if (al_equal(nm, "rt_b_sys_getcwd")) {
    return "rt_acr_io_sys_getcwd";
  } else if (al_equal(nm, "rt_b_sys_readdir")) {
    return "rt_acr_io_sys_readdir";
  } else if (al_equal(nm, "rt_b_unix_listen")) {
    return "rt_acr_unix_listen";
  } else if (al_equal(nm, "rt_b_unix_connect")) {
    return "rt_acr_unix_connect";
  } else if (al_equal(nm, "rt_b_unix_accept")) {
    return "rt_acr_unix_accept";
  } else if (al_equal(nm, "rt_b_unix_read_line")) {
    return "rt_acr_unix_read_line";
  } else if (al_equal(nm, "rt_b_unix_read_line_bounded")) {
    return "rt_acr_unix_read_line_bounded";
  } else if (al_equal(nm, "rt_b_unix_write")) {
    return "rt_acr_unix_write";
  } else if (al_equal(nm, "rt_b_unix_write_bounded")) {
    return "rt_acr_unix_write_bounded";
  } else if (al_equal(nm, "rt_b_unix_close")) {
    return "rt_acr_unix_close";
  } else if (al_equal(nm, "rt_b_future")) {
    return "rt_acr_future";
  } else if (al_equal(nm, "rt_b_force")) {
    return "rt_acr_force";
  } else if (al_equal(nm, "rt_b_pmap")) {
    return "rt_acr_pmap";
  } else if (al_equal(nm, "rt_b_pmap_vec")) {
    return "rt_acr_pmap_vec";
  } else if (al_equal(nm, "rt_b_pfold")) {
    return "rt_acr_pfold";
  } else if (al_equal(nm, "rt_b_par_run")) {
    return "rt_acr_par_run";
  } else if (al_equal(nm, "rt_b_node_listen")) {
    return "rt_acr_node_listen";
  } else if (al_equal(nm, "rt_b_node_connect")) {
    return "rt_acr_node_connect";
  } else if (al_equal(nm, "rt_b_shm_ring_call")) {
    return "rt_acr_io_shm_ring_call";
  } else if (al_equal(nm, "rt_b_sys_time_ns")) {
    return "rt_acr_sys_time_ns";
  } else if (al_equal(nm, "rt_b_sys_wall_seconds")) {
    return "rt_acr_sys_wall_seconds";
  } else {
    return null;
  }
}

/** Map a stock actor or dirty-I/O h.clo.new target (bare, __xa_b_*, rt_b_*, or rt_clo_*) to __acr_b_*, or nil. */
// local
function xaAcrPRewriteActorClo(nm: unknown): unknown {
  const s = xaAcrPStripBPfx(nm);
  if ((al_equal(s, "self") || al_equal(s, "rt_b_self") || al_equal(s, "rt_clo_self"))) {
    return "__acr_b_self";
  } else if ((al_equal(s, "spawn") || al_equal(s, "rt_b_spawn") || al_equal(s, "rt_clo_spawn"))) {
    return "__acr_b_spawn";
  } else if ((al_equal(s, "send") || al_equal(s, "rt_b_send") || al_equal(s, "rt_clo_send"))) {
    return "__acr_b_send";
  } else if ((al_equal(s, "recv") || al_equal(s, "rt_b_recv") || al_equal(s, "rt_clo_recv"))) {
    return "__acr_b_recv";
  } else if ((al_equal(s, "recv-timeout") ||
    al_equal(s, "recv_timeout") ||
    al_equal(s, "rt_b_recv_timeout") ||
    al_equal(s, "rt_clo_recv_timeout"))) {
    return "__acr_b_recv_timeout";
  } else if ((al_equal(s, "__xa_recv_mbox_raw") ||
    al_equal(s, "recv-mbox-raw") ||
    al_equal(s, "recv_mbox_raw") ||
    al_equal(s, "rt_b_recv_mbox_raw") ||
    al_equal(s, "rt_clo_recv_mbox_raw"))) {
    return "__acr_b_recv_mbox_raw";
  } else if ((al_equal(s, "monitor") || al_equal(s, "rt_b_monitor") || al_equal(s, "rt_clo_monitor"))) {
    return "__acr_b_monitor";
  } else if ((al_equal(s, "read-file") ||
    al_equal(s, "read_file") ||
    al_equal(s, "rt_b_read_file") ||
    al_equal(s, "rt_clo_read_file"))) {
    return "__acr_b_read_file";
  } else if ((al_equal(s, "write-file") ||
    al_equal(s, "write_file") ||
    al_equal(s, "rt_b_write_file") ||
    al_equal(s, "rt_clo_write_file"))) {
    return "__acr_b_write_file";
  } else if ((al_equal(s, "append-file") ||
    al_equal(s, "append_file") ||
    al_equal(s, "rt_b_append_file") ||
    al_equal(s, "rt_clo_append_file"))) {
    return "__acr_b_append_file";
  } else if ((al_equal(s, "bytes-write-file") ||
    al_equal(s, "bytes_write_file") ||
    al_equal(s, "rt_b_bytes_write_file") ||
    al_equal(s, "rt_clo_bytes_write_file"))) {
    return "__acr_b_bytes_write_file";
  } else if ((al_equal(s, "fd-flock") ||
    al_equal(s, "fd_flock") ||
    al_equal(s, "rt_b_fd_flock") ||
    al_equal(s, "rt_clo_fd_flock"))) {
    return "__acr_b_fd_flock";
  } else if ((al_equal(s, "fd-fdatasync") ||
    al_equal(s, "fd_fdatasync") ||
    al_equal(s, "rt_b_fd_fdatasync") ||
    al_equal(s, "rt_clo_fd_fdatasync"))) {
    return "__acr_b_fd_fdatasync";
  } else if ((al_equal(s, "fd-fsync-dir") ||
    al_equal(s, "fd_fsync_dir") ||
    al_equal(s, "rt_b_fd_fsync_dir") ||
    al_equal(s, "rt_clo_fd_fsync_dir"))) {
    return "__acr_b_fd_fsync_dir";
  } else if ((al_equal(s, "sys-stat") ||
    al_equal(s, "sys_stat") ||
    al_equal(s, "rt_b_sys_stat") ||
    al_equal(s, "rt_clo_sys_stat"))) {
    return "__acr_b_sys_stat";
  } else if ((al_equal(s, "sys-mkdir") ||
    al_equal(s, "sys_mkdir") ||
    al_equal(s, "rt_b_sys_mkdir") ||
    al_equal(s, "rt_clo_sys_mkdir"))) {
    return "__acr_b_sys_mkdir";
  } else if ((al_equal(s, "sys-rename") ||
    al_equal(s, "sys_rename") ||
    al_equal(s, "rt_b_sys_rename") ||
    al_equal(s, "rt_clo_sys_rename"))) {
    return "__acr_b_sys_rename";
  } else if ((al_equal(s, "sys-unlink") ||
    al_equal(s, "sys_unlink") ||
    al_equal(s, "rt_b_sys_unlink") ||
    al_equal(s, "rt_clo_sys_unlink"))) {
    return "__acr_b_sys_unlink";
  } else if ((al_equal(s, "read-line") ||
    al_equal(s, "read_line") ||
    al_equal(s, "rt_b_read_line") ||
    al_equal(s, "rt_clo_read_line"))) {
    return "__acr_b_read_line";
  } else if ((al_equal(s, "sys-exec") ||
    al_equal(s, "sys_exec") ||
    al_equal(s, "rt_b_sys_exec") ||
    al_equal(s, "rt_clo_sys_exec"))) {
    return "__acr_b_sys_exec";
  } else if ((al_equal(s, "proc-spawn") ||
    al_equal(s, "proc_spawn") ||
    al_equal(s, "rt_b_proc_spawn") ||
    al_equal(s, "rt_clo_proc_spawn"))) {
    return "__acr_b_proc_spawn";
  } else if ((al_equal(s, "proc-write") ||
    al_equal(s, "proc_write") ||
    al_equal(s, "rt_b_proc_write") ||
    al_equal(s, "rt_clo_proc_write"))) {
    return "__acr_b_proc_write";
  } else if ((al_equal(s, "proc-read-line") ||
    al_equal(s, "proc_read_line") ||
    al_equal(s, "rt_b_proc_read_line") ||
    al_equal(s, "rt_clo_proc_read_line"))) {
    return "__acr_b_proc_read_line";
  } else if ((al_equal(s, "proc-wait") ||
    al_equal(s, "proc_wait") ||
    al_equal(s, "rt_b_proc_wait") ||
    al_equal(s, "rt_clo_proc_wait"))) {
    return "__acr_b_proc_wait";
  } else if ((al_equal(s, "sys-lstat") ||
    al_equal(s, "sys_lstat") ||
    al_equal(s, "rt_b_sys_lstat") ||
    al_equal(s, "rt_clo_sys_lstat"))) {
    return "__acr_b_sys_lstat";
  } else if ((al_equal(s, "sys-readlink") ||
    al_equal(s, "sys_readlink") ||
    al_equal(s, "rt_b_sys_readlink") ||
    al_equal(s, "rt_clo_sys_readlink"))) {
    return "__acr_b_sys_readlink";
  } else if ((al_equal(s, "sys-getcwd") ||
    al_equal(s, "sys_getcwd") ||
    al_equal(s, "rt_b_sys_getcwd") ||
    al_equal(s, "rt_clo_sys_getcwd"))) {
    return "__acr_b_sys_getcwd";
  } else if ((al_equal(s, "sys-readdir") ||
    al_equal(s, "sys_readdir") ||
    al_equal(s, "rt_b_sys_readdir") ||
    al_equal(s, "rt_clo_sys_readdir"))) {
    return "__acr_b_sys_readdir";
  } else if ((al_equal(s, "unix-listen") ||
    al_equal(s, "unix_listen") ||
    al_equal(s, "rt_b_unix_listen") ||
    al_equal(s, "rt_clo_unix_listen"))) {
    return "__acr_b_unix_listen";
  } else if ((al_equal(s, "unix-connect") ||
    al_equal(s, "unix_connect") ||
    al_equal(s, "rt_b_unix_connect") ||
    al_equal(s, "rt_clo_unix_connect"))) {
    return "__acr_b_unix_connect";
  } else if ((al_equal(s, "unix-accept") ||
    al_equal(s, "unix_accept") ||
    al_equal(s, "rt_b_unix_accept") ||
    al_equal(s, "rt_clo_unix_accept"))) {
    return "__acr_b_unix_accept";
  } else if ((al_equal(s, "unix-read-line") ||
    al_equal(s, "unix_read_line") ||
    al_equal(s, "rt_b_unix_read_line") ||
    al_equal(s, "rt_clo_unix_read_line"))) {
    return "__acr_b_unix_read_line";
  } else if ((al_equal(s, "unix-read-line-bounded") ||
    al_equal(s, "unix_read_line_bounded") ||
    al_equal(s, "rt_b_unix_read_line_bounded") ||
    al_equal(s, "rt_clo_unix_read_line_bounded"))) {
    return "__acr_b_unix_read_line_bounded";
  } else if ((al_equal(s, "unix-write") ||
    al_equal(s, "unix_write") ||
    al_equal(s, "rt_b_unix_write") ||
    al_equal(s, "rt_clo_unix_write"))) {
    return "__acr_b_unix_write";
  } else if ((al_equal(s, "unix-write-bounded") ||
    al_equal(s, "unix_write_bounded") ||
    al_equal(s, "rt_b_unix_write_bounded") ||
    al_equal(s, "rt_clo_unix_write_bounded"))) {
    return "__acr_b_unix_write_bounded";
  } else if ((al_equal(s, "unix-close") ||
    al_equal(s, "unix_close") ||
    al_equal(s, "rt_b_unix_close") ||
    al_equal(s, "rt_clo_unix_close"))) {
    return "__acr_b_unix_close";
  } else if ((al_equal(s, "future") ||
    al_equal(s, "__xa_future") ||
    al_equal(s, "rt_b_future") ||
    al_equal(s, "rt_clo_future"))) {
    return "__acr_b_future";
  } else if ((al_equal(s, "force") || al_equal(s, "rt_b_force") || al_equal(s, "rt_clo_force"))) {
    return "__acr_b_force";
  } else if ((al_equal(s, "pmap") || al_equal(s, "rt_b_pmap") || al_equal(s, "rt_clo_pmap"))) {
    return "__acr_b_pmap";
  } else if ((al_equal(s, "pmap-vec") ||
    al_equal(s, "pmap_vec") ||
    al_equal(s, "rt_b_pmap_vec") ||
    al_equal(s, "rt_clo_pmap_vec"))) {
    return "__acr_b_pmap_vec";
  } else if ((al_equal(s, "pfold") || al_equal(s, "rt_b_pfold") || al_equal(s, "rt_clo_pfold"))) {
    return "__acr_b_pfold";
  } else if ((al_equal(s, "par-run") ||
    al_equal(s, "par_run") ||
    al_equal(s, "__xa_par_run") ||
    al_equal(s, "rt_b_par_run") ||
    al_equal(s, "rt_clo_par_run"))) {
    return "__acr_b_par_run";
  } else if ((al_equal(s, "node-listen") ||
    al_equal(s, "node_listen") ||
    al_equal(s, "rt_b_node_listen") ||
    al_equal(s, "rt_clo_node_listen"))) {
    return "__acr_b_node_listen";
  } else if ((al_equal(s, "node-connect") ||
    al_equal(s, "node_connect") ||
    al_equal(s, "rt_b_node_connect") ||
    al_equal(s, "rt_clo_node_connect"))) {
    return "__acr_b_node_connect";
  } else if ((al_equal(s, "shm-ring-call") ||
    al_equal(s, "shm_ring_call") ||
    al_equal(s, "rt_b_shm_ring_call") ||
    al_equal(s, "rt_clo_shm_ring_call"))) {
    return "__acr_b_shm_ring_call";
  } else {
    return null;
  }
}

/** Return t iff lbl is a stock actor or dirty-I/O rt_clo_* label replaced by rt_acr_clo_*. */
export function xaAcrPActorStockCloP(lbl: unknown): unknown {
  return (
    al_equal(lbl, "rt_clo_self") ||
    (
      al_equal(lbl, "rt_clo_spawn") ||
      (
        al_equal(lbl, "rt_clo_send") ||
        (
          al_equal(lbl, "rt_clo_recv") ||
          (
            al_equal(lbl, "rt_clo_recv_timeout") ||
            (
              al_equal(lbl, "rt_clo_recv_mbox_raw") ||
              (
                al_equal(lbl, "rt_clo_monitor") ||
                (
                  al_equal(lbl, "rt_clo_read_file") ||
                  (
                    al_equal(lbl, "rt_clo_write_file") ||
                    (
                      al_equal(lbl, "rt_clo_append_file") ||
                      (
                        al_equal(lbl, "rt_clo_bytes_write_file") ||
                        (
                          al_equal(lbl, "rt_clo_sys_stat") ||
                          (
                            al_equal(lbl, "rt_clo_sys_mkdir") ||
                            (
                              al_equal(lbl, "rt_clo_sys_rename") ||
                              (
                                al_equal(lbl, "rt_clo_sys_unlink") ||
                                (
                                  al_equal(lbl, "rt_clo_read_line") ||
                                  (
                                    al_equal(lbl, "rt_clo_sys_exec") ||
                                    (
                                      al_equal(lbl, "rt_clo_proc_spawn") ||
                                      (
                                        al_equal(lbl, "rt_clo_proc_write") ||
                                        (
                                          al_equal(lbl, "rt_clo_proc_read_line") ||
                                          (
                                            al_equal(lbl, "rt_clo_proc_wait") ||
                                            (
                                              al_equal(lbl, "rt_clo_sys_lstat") ||
                                              (
                                                al_equal(lbl, "rt_clo_sys_readlink") ||
                                                (
                                                  al_equal(lbl, "rt_clo_sys_getcwd") ||
                                                  (
                                                    al_equal(lbl, "rt_clo_sys_readdir") ||
                                                    (
                                                      al_equal(lbl, "rt_clo_unix_listen") ||
                                                      (
                                                        al_equal(lbl, "rt_clo_unix_connect") ||
                                                        (
                                                          al_equal(lbl, "rt_clo_unix_accept") ||
                                                          (
                                                            al_equal(lbl, "rt_clo_unix_read_line") ||
                                                            (
                                                              al_equal(lbl, "rt_clo_unix_read_line_bounded") ||
                                                              (
                                                                al_equal(lbl, "rt_clo_unix_write") ||
                                                                (
                                                                  al_equal(lbl, "rt_clo_unix_write_bounded") ||
                                                                  (
                                                                    al_equal(lbl, "rt_clo_unix_close") ||
                                                                    (
                                                                      al_equal(lbl, "rt_clo_future") ||
                                                                      (
                                                                        al_equal(lbl, "rt_clo_force") ||
                                                                        (
                                                                          al_equal(lbl, "rt_clo_pmap") ||
                                                                          (
                                                                            al_equal(lbl, "rt_clo_pmap_vec") ||
                                                                            (
                                                                              al_equal(lbl, "rt_clo_pfold") ||
                                                                              (
                                                                                al_equal(lbl, "rt_clo_par_run") ||
                                                                                (
                                                                                  al_equal(lbl, "rt_clo_node_listen") ||
                                                                                  (al_equal(lbl, "rt_clo_node_connect") || al_equal(lbl, "rt_clo_shm_ring_call"))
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
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Test whether an h.clo.new target name resolves to a forbidden builtin (respecting user shadowing). */
// local
function xaAcrPForbiddenHcloP(nm: unknown, userFns: unknown): unknown {
  if ((!stringp(nm))) {
    return null;
  } else {
    const prefixedP = xaAcrPStartsWithP(nm, "__xa_b_");
    const shadowedP = ((!al_truthy(prefixedP)) ? xaSbHasP(nm, userFns) : null);
    if (al_truthy(xaAcrPForbiddenSymP(nm))) {
      return true;
    } else if (al_truthy(shadowedP)) {
      return null;
    } else {
      const subnm = xaAcrPStripBPfx(nm);
      const bi = xaBuiltinInfo(subnm);
      return al_or(
        xaAcrPForbiddenBareP(subnm),
        () => (
          (!(bi === null))
            ? al_or(xaAcrPForbiddenRtP(nth(1n, bi)), () => xaAcrPForbiddenCloP(nth(2n, bi)))
            : null
        )
      );
    }
  }
}

/** Push all elements of vector v onto an explicit iterative scan stack. */
// local
function xaAcrPPushVec(v: unknown, i: unknown, n: unknown, stk: unknown): unknown {
  if ((i >= n)) {
    return stk;
  } else {
    return xaAcrPPushVec(v, al_wrap((i + 1n)), n, cons(al_at(v, i), stk));
  }
}

/** Iteratively audit arbitrary S-expression data/quotes for forbidden rt_b_* or rt_clo_* symbols. */
// local
function xaAcrPAuditSexpStk(stk: unknown, where: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if (stringp(x)) {
      if (al_truthy(xaAcrPForbiddenSymP(x))) {
        throw new Error(xaCat4("acr-pass: unsupported runtime reference in ", where, ": ", x));
      } else {
        return xaAcrPAuditSexpStk(rest, where);
      }
    } else if (symbolp(x)) {
      const s = al_str(x);
      if (al_truthy(xaAcrPForbiddenSymP(s))) {
        throw new Error(xaCat4("acr-pass: unsupported runtime reference in ", where, ": ", s));
      } else {
        return xaAcrPAuditSexpStk(rest, where);
      }
    } else if (pairp(x)) {
      return xaAcrPAuditSexpStk(cons(head(x), cons(tail(x), rest)), where);
    } else if (vecp(x)) {
      return xaAcrPAuditSexpStk(xaAcrPPushVec(x, 0n, al_len(x), rest), where);
    } else {
      return xaAcrPAuditSexpStk(rest, where);
    }
  }
}

/** Audit bclo-refs0 for forbidden closures and drop the 7 stock actor rt_clo_* entries. */
// local
function xaAcrPFilterBcloRefs(refs: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return reverse(acc);
  } else {
    const r = head(refs);
    if (al_truthy(xaAcrPForbiddenSymP(r))) {
      throw new Error(("acr-pass: unsupported builtin closure reference: " + r));
    } else if (al_truthy(xaAcrPActorStockCloP(r))) {
      return xaAcrPFilterBcloRefs(tail(refs), acc);
    } else {
      return xaAcrPFilterBcloRefs(tail(refs), cons(r, acc));
    }
  }
}

/**
 * Return t iff AIR function fn declares capability cap, or every capability of a cap list (its caps mask,
 * which lowering takes from the source effect tags of every non-entry function, holds those bits).
 */
// local
function xaAcrPFnDeclaresCapP(fn: unknown, cap: unknown): unknown {
  const c = xaAirFnCaps(fn);
  const b = xaAcrPHookCapMask(cap);
  return (numberp(c) ? ((b > 0n) ? xaAirCapAllowedP(b, c) : null) : null);
}

/** Return t iff a function attribute list attrs carries var-results (the function returns a variable number of values). */
// local
function xaAcrPVarResultsP(attrs: unknown): unknown {
  if ((attrs === null)) {
    return null;
  } else if ((!pairp(attrs))) {
    return null;
  } else if (al_equal(al_str(head(attrs)), "var-results")) {
    return true;
  } else {
    return xaAcrPVarResultsP(tail(attrs));
  }
}

/**
 * Fail closed unless hook stub fn (hook triple hk) declares hk's capability, takes exactly hk's arity of
 * `val` parameters and returns one `val`. The stock effect checker then has required that capability of
 * every direct caller, and a wrong-arity or unboxed f64 stub can no longer hand the rt_acr_* routine an
 * unset or wrong-class argument register (or read its result from the wrong register class).
 */
// local
function xaAcrPCheckHookStub(fn: unknown, hk: unknown): unknown {
  const nm = xaAirFnName(fn);
  const params = xaAirFnParams(fn);
  if ((!(al_truthy(xaAcrPFnDeclaresCapP(fn, nth(1n, hk)))))) {
    throw new Error(xaCat4("acr-pass: hook stub ", nm, " must declare !", xaAcrPHookCapStr(nth(1n, hk))));
  } else if ((!(xaListLen(params) === nth(2n, hk)))) {
    throw new Error(("acr-pass: hook stub " + nm + " takes " + al_str(xaListLen(params)) + " parameter(s), expected " + al_str(nth(2n, hk))));
  } else if ((!al_truthy(xaAcrPAllValParamsP(params)))) {
    throw new Error(xaCat3("acr-pass: hook stub ", nm, " must take only val parameters (no raw i64/f64 representation)"));
  } else if (((!al_truthy(xaAcrPValRetsP(xaAirFnRets(fn)))) ||
    al_truthy(xaAcrPVarResultsP(xaAirFnAttrs(fn))))) {
    throw new Error(xaCat3("acr-pass: hook stub ", nm, " must return a single val (no raw i64/f64 representation)"));
  } else {
    return true;
  }
}

/**
 * Build a membership map of all user-defined AIR-L function names in lmod. A function whose base name is a
 * supervision/TCP/UDP hook stub maps to its (rt_acr_* routine, capability, arity[, denied-cap]) tuple once
 * xa-acr-p-check-hook-stub approves it (a malformed stub fails closed); every other function maps to t.
 */
// local
function xaAcrPFnNameSet(fns: unknown, modCaps: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const hk = xaAcrPHookInfo(nm);
    if ((hk === null)) {
      return xaAcrPFnNameSet(tail(fns), modCaps, xaSbPut(nm, true, acc));
    } else {
      const _ok = xaAcrPCheckHookStub(fn, hk);
      const miss = ((modCaps === null) ? null : xaAcrPFirstMissingCap(xaAcrPHookModCaps(hk), tail(modCaps)));
      const entry = ((miss === null) ? hk : [nth(0n, hk), nth(1n, hk), nth(2n, hk), miss]);
      return xaAcrPFnNameSet(tail(fns), modCaps, xaSbPut(nm, entry, acc));
    }
  }
}

/** Audit every operand in an instruction or terminator for forbidden rt_b_* / rt_clo_* imm-sym refs. */
// local
function xaAcrPAuditOpsStk(stk: unknown, fnName: unknown, opstr: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const a = head(stk);
    const rest = tail(stk);
    const tag = xaAirVOpTag(a);
    if (al_eq(tag, sym("imm-sym"))) {
      const s = al_str(xaAirVOpArg1(a));
      if (al_truthy(xaAcrPForbiddenSymP(s))) {
        throw new Error(xaCat3("acr-pass: unsupported runtime symbol in ", fnName, xaCat4(" (", opstr, "): ", s)));
      } else {
        return xaAcrPAuditOpsStk(rest, fnName, opstr);
      }
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAcrPAuditOpsStk(xaAppendFast(xaAirVOpArg2(a), rest), fnName, opstr);
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bref = xaAirVOpArg2(a);
      return xaAcrPAuditOpsStk((pairp(bref) ? cons(bref, rest) : rest), fnName, opstr);
    } else {
      return xaAcrPAuditOpsStk(rest, fnName, opstr);
    }
  }
}

/**
 * True when a call.rt attribute list carries the lowering's (send-move "i64-vec"|"f64-vec") mark, i.e. its
 * message is a uniquely owned (`!i64-vec` / `!f64-vec`) packed vector the sender can no longer reach.
 */
// local
function xaAcrPSendMoveAttrP(attrs: unknown): unknown {
  if ((!pairp(attrs))) {
    return null;
  } else if ((pairp(head(attrs)) &&
    al_equal(al_str(head(head(attrs))), "send-move") &&
    pairp(tail(head(attrs))) &&
    (al_equal(nth(1n, head(attrs)), "i64-vec") || al_equal(nth(1n, head(attrs)), "f64-vec")))) {
    return true;
  } else {
    return xaAcrPSendMoveAttrP(tail(attrs));
  }
}

/**
 * Audit and rewrite one AIR-L instruction of a function whose SSA value table is valtbl; returns
 * (cons new-inst delta-rewrites).
 */
// local
function xaAcrPRwInst(ins: unknown, fnName: unknown, userFns: unknown, valtbl: unknown): unknown {
  const op = xaAirInstOp(ins);
  const opstr = al_str(op);
  const args = xaAirInstArgs(ins);
  if (al_equal(opstr, "call.rt")) {
    const tgt = xaAirVCalleeName(args);
    if (al_truthy(xaAcrPForbiddenSymP(tgt))) {
      throw new Error(xaCat4("acr-pass: unsupported runtime call in ", fnName, ": ", tgt));
    } else {
      const rw = (
        (al_equal(tgt, "rt_b_send") && al_truthy(xaAcrPSendMoveAttrP(xaAirInstAttrs(ins))))
          ? "rt_acr_send_move"
          : xaAcrPRewriteActorRt(tgt)
      );
      xaAcrPAuditOpsStk((pairp(args) ? tail(args) : null), fnName, opstr);
      if ((rw === null)) {
        return cons(ins, 0n);
      } else {
        return cons(
          xaAirMkInst(
            xaAirInstDsts(ins),
            op,
            cons([sym("imm-sym"), rw], tail(args)),
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          ),
          1n
        );
      }
    }
  } else if ((al_equal(opstr, "call") || al_equal(opstr, "call.u"))) {
    const tgt = xaAirVCalleeName(args);
    xaAcrPAuditOpsStk((pairp(args) ? tail(args) : null), fnName, opstr);
    const hk = xaAcrPRewriteLinkHook(tgt, userFns);
    if ((hk === null)) {
      return cons(ins, 0n);
    } else {
      const _ok = xaAcrPCheckHookSite(hk, tgt, (pairp(args) ? tail(args) : null), xaAcrPValDstsP(xaAirInstDsts(ins)), valtbl, fnName, opstr);
      return cons(
        xaAirMkInst(
          xaAirInstDsts(ins),
          "call.rt",
          cons([sym("imm-sym"), nth(0n, hk)], tail(args)),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAcrPHookAttrs(xaAirInstAttrs(ins), hk)
        ),
        1n
      );
    }
  } else if (al_equal(opstr, "h.clo.new")) {
    const tgt = xaAirVCalleeName(args);
    if (al_truthy(xaAcrPForbiddenHcloP(tgt, userFns))) {
      throw new Error(xaCat4("acr-pass: unsupported closure target in ", fnName, ": ", tgt));
    } else if ((!(xaAcrPRewriteLinkHook(tgt, userFns) === null))) {
      throw new Error(xaCat4("acr-pass: hook stub used as a first-class value in ", fnName, ": ", tgt));
    } else {
      const prefixedP = xaAcrPStartsWithP(tgt, "__xa_b_");
      const shadowedP = ((!al_truthy(prefixedP)) ? xaSbHasP(tgt, userFns) : null);
      const rw = (al_truthy(shadowedP) ? null : xaAcrPRewriteActorClo(tgt));
      xaAcrPAuditOpsStk((pairp(args) ? tail(args) : null), fnName, opstr);
      if ((rw === null)) {
        return cons(ins, 0n);
      } else {
        return cons(
          xaAirMkInst(
            xaAirInstDsts(ins),
            op,
            cons([sym("imm-sym"), rw], tail(args)),
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          ),
          1n
        );
      }
    }
  } else if ((al_equal(opstr, "l.sym.addr") || al_equal(opstr, "l.sym-addr"))) {
    const tgt = (pairp(args) ? al_str(xaAirVOpArg1(head(args))) : "");
    if (al_truthy(xaAcrPForbiddenSymP(tgt))) {
      throw new Error(xaCat4("acr-pass: unsupported l.sym.addr target in ", fnName, ": ", tgt));
    } else if ((!(xaAcrPRewriteLinkHook(tgt, userFns) === null))) {
      throw new Error(xaCat4("acr-pass: hook stub used as a first-class value in ", fnName, ": ", tgt));
    } else {
      xaAcrPAuditOpsStk(args, fnName, opstr);
      return cons(ins, 0n);
    }
  } else {
    xaAcrPAuditOpsStk(args, fnName, opstr);
    return cons(ins, 0n);
  }
}

/**
 * Audit and rewrite one AIR-L terminator of a function with SSA value table valtbl and return list rets;
 * returns (cons new-term delta-rewrites).
 */
// local
function xaAcrPRwTerm(term: unknown, fnName: unknown, userFns: unknown, valtbl: unknown, rets: unknown): unknown {
  if ((term === null)) {
    return cons(null, 0n);
  } else {
    const op = xaAirTermOp(term);
    const opstr = al_str(op);
    const args = xaAirTermArgs(term);
    if (al_equal(opstr, "tailcall.rt")) {
      const tgt = xaAirVCalleeName(args);
      if (al_truthy(xaAcrPForbiddenSymP(tgt))) {
        throw new Error(xaCat4("acr-pass: unsupported runtime tailcall in ", fnName, ": ", tgt));
      } else {
        const rw = xaAcrPRewriteActorRt(tgt);
        xaAcrPAuditOpsStk((pairp(args) ? tail(args) : null), fnName, opstr);
        if ((rw === null)) {
          return cons(term, 0n);
        } else {
          return cons(
            xaAirMkTerm(op, cons([sym("imm-sym"), rw], tail(args)), xaAirTermSrc(term), xaAirTermAttrs(term)),
            1n
          );
        }
      }
    } else if ((al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"))) {
      const tgt = xaAirVCalleeName(args);
      xaAcrPAuditOpsStk((pairp(args) ? tail(args) : null), fnName, opstr);
      const hk = xaAcrPRewriteLinkHook(tgt, userFns);
      if ((hk === null)) {
        return cons(term, 0n);
      } else {
        const _ok = xaAcrPCheckHookSite(hk, tgt, (pairp(args) ? tail(args) : null), xaAcrPValRetsP(rets), valtbl, fnName, opstr);
        return cons(
          xaAirMkTerm(
            "tailcall.rt",
            cons([sym("imm-sym"), nth(0n, hk)], tail(args)),
            xaAirTermSrc(term),
            xaAcrPHookAttrs(xaAirTermAttrs(term), hk)
          ),
          1n
        );
      }
    } else {
      xaAcrPAuditOpsStk(args, fnName, opstr);
      return cons(term, 0n);
    }
  }
}

/** Rewrite all instructions in a block; returns (cons new-insts-list rewrite-count). */
// local
function xaAcrPRwInstsLoop(insts: unknown, i: unknown, n: unknown, fnName: unknown, userFns: unknown, valtbl: unknown, acc: unknown, nRw: unknown): unknown {
  if ((i >= n)) {
    return cons(reverse(acc), nRw);
  } else {
    const r = xaAcrPRwInst(xaAirVInstAt(insts, i), fnName, userFns, valtbl);
    return xaAcrPRwInstsLoop(insts, al_wrap((i + 1n)), n, fnName, userFns, valtbl, cons(head(r), acc), al_wrap((nRw + tail(r))));
  }
}

/** Construct a fresh block-name to block-index map for an AIR-L function. */
// local
function xaAcrPBuildBlkidx(blocks: unknown, i: unknown, nb: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return acc;
  } else {
    return xaAcrPBuildBlkidx(blocks, al_wrap((i + 1n)), nb, xaSbPut(xaAirBlkName(xaAirVBlkAt(blocks, i)), i, acc));
  }
}

/** Extract deduplicated target block IDs from blk-ref and sw-arm operands. */
// local
function xaAcrPCollectSuccArgs(args: unknown, blkidx: unknown, seen: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(seen, acc);
  } else {
    const a = head(args);
    const tag = xaAirVOpTag(a);
    const bname = (al_eq(tag, sym("blk-ref")) ? xaAirVOpArg1(a) : (al_eq(tag, sym("sw-arm")) ? (() => {
      const bref = xaAirVOpArg2(a);
      if (al_eq(xaAirVOpTag(bref), sym("blk-ref"))) {
        return xaAirVOpArg1(bref);
      } else {
        return null;
      }
    })() : null));
    const bhit = ((bname === null) ? null : xaSbGet(bname, blkidx));
    if (((bhit === null) || al_truthy(xaSbHasP(tail(bhit), seen)))) {
      return xaAcrPCollectSuccArgs(tail(args), blkidx, seen, acc);
    } else {
      const bid = tail(bhit);
      return xaAcrPCollectSuccArgs(tail(args), blkidx, xaSbPut(bid, true, seen), cons(bid, acc));
    }
  }
}

/** Scan block instructions for h.catch.enter and h.case outgoing block edges. */
// local
function xaAcrPCollectSuccInsts(insts: unknown, i: unknown, n: unknown, blkidx: unknown, seen: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(seen, acc);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const opstr = al_str(xaAirInstOp(ins));
    if ((al_equal(opstr, "h.catch.enter") || al_equal(opstr, "h.case"))) {
      const r = xaAcrPCollectSuccArgs(xaAirInstArgs(ins), blkidx, seen, acc);
      return xaAcrPCollectSuccInsts(insts, al_wrap((i + 1n)), n, blkidx, head(r), tail(r));
    } else {
      return xaAcrPCollectSuccInsts(insts, al_wrap((i + 1n)), n, blkidx, seen, acc);
    }
  }
}

/** Collect deduplicated successor block IDs for one AIR-L basic block. */
// local
function xaAcrPBlkSuccs(blk: unknown, blkidx: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const r0 = (
    (term === null)
      ? cons(new Map(), null)
      : xaAcrPCollectSuccArgs(xaAirTermArgs(term), blkidx, new Map(), null)
  );
  const insts = xaAirBlkInsts(blk);
  const r1 = xaAcrPCollectSuccInsts(insts, 0n, xaAirVNinsts(insts), blkidx, head(r0), tail(r0));
  return reverse(tail(r1));
}

/** Build a map bid -> successor-bid-list for every block in an AIR-L function. */
// local
function xaAcrPBuildSuccsMap(blocks: unknown, i: unknown, nb: unknown, blkidx: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return acc;
  } else {
    return xaAcrPBuildSuccsMap(blocks, al_wrap((i + 1n)), nb, blkidx, xaSbPut(i, xaAcrPBlkSuccs(xaAirVBlkAt(blocks, i), blkidx), acc));
  }
}

/** Explicit-stack 3-color DFS recording every back-edge target in headers, returning (cons state headers). */
// local
function xaAcrPFindHeadersDfs(stk: unknown, state: unknown, headers: unknown, succsM: unknown): unknown {
  if ((stk === null)) {
    return cons(state, headers);
  } else {
    const top = head(stk);
    const u = head(top);
    const rem = tail(top);
    if ((rem === null)) {
      return xaAcrPFindHeadersDfs(tail(stk), xaSbPut(u, 2n, state), headers, succsM);
    } else {
      const v = head(rem);
      const stk1 = cons(cons(u, tail(rem)), tail(stk));
      const vhit = xaSbGet(v, state);
      if ((vhit === null)) {
        const vs = xaSbGetVal(v, succsM);
        return xaAcrPFindHeadersDfs(cons(cons(v, vs), stk1), xaSbPut(v, 1n, state), headers, succsM);
      } else if ((tail(vhit) === 1n)) {
        return xaAcrPFindHeadersDfs(stk1, state, xaSbPut(v, true, headers), succsM);
      } else {
        return xaAcrPFindHeadersDfs(stk1, state, headers, succsM);
      }
    }
  }
}

/** Run header discovery across every block 0..nb-1 so catch-handler/unlinked regions are also covered. */
// local
function xaAcrPFindAllHeaders(b: unknown, nb: unknown, state: unknown, headers: unknown, succsM: unknown): unknown {
  if ((b >= nb)) {
    return headers;
  } else if (al_truthy(xaSbHasP(b, state))) {
    return xaAcrPFindAllHeaders(al_wrap((b + 1n)), nb, state, headers, succsM);
  } else {
    const sb = xaSbGetVal(b, succsM);
    const r = xaAcrPFindHeadersDfs([cons(b, sb)], xaSbPut(b, 1n, state), headers, succsM);
    return xaAcrPFindAllHeaders(al_wrap((b + 1n)), nb, head(r), tail(r), succsM);
  }
}

/** Fail closed if a cycle-header block carries any raw ptr-typed block parameter. */
// local
function xaAcrPCheckNoPtrParams(params: unknown, fnName: unknown, blkName: unknown): unknown {
  if ((params === null)) {
    return true;
  } else {
    const pty = al_str(xaAirVParamType(head(params)));
    if (al_equal(pty, "ptr")) {
      throw new Error(xaCat4("acr-pass: cycle header has raw ptr block parameter in ", fnName, " block ", blkName));
    } else {
      return xaAcrPCheckNoPtrParams(tail(params), fnName, blkName);
    }
  }
}

/** Construct the canonical AIR-L rt_acr_poll call instruction (0 dsts, GC safepoint). */
// local
function xaAcrPMkPollInst(): unknown {
  return xaAirMkInst(null, "call.rt", [[sym("imm-sym"), "rt_acr_poll"]], null, null, null);
}

/** Insert poll-inst immediately after any leading l.clo.self instructions in entry block 0. */
// local
function xaAcrPInsertAfterCloSelf(insts: unknown, pollInst: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return reverse(cons(pollInst, acc));
  } else {
    const ins = head(insts);
    const opstr = al_str(xaAirInstOp(ins));
    if (al_equal(opstr, "l.clo.self")) {
      return xaAcrPInsertAfterCloSelf(tail(insts), pollInst, cons(ins, acc));
    } else {
      return xaRevPrepend(acc, cons(pollInst, insts));
    }
  }
}

/**
 * Audit, rewrite, and optionally insert preemption polls across all blocks of one AIR-L function (SSA value
 * table valtbl and return list rets feed the hook call-site checks).
 */
// local
function xaAcrPProcBlks(blocks: unknown, i: unknown, nb: unknown, fnName: unknown, userFns: unknown, valtbl: unknown, rets: unknown, preemptP: unknown, headers: unknown, pollInst: unknown, acc: unknown, nRw: unknown, nPolls: unknown): unknown {
  if ((i >= nb)) {
    return [xaAirListToVec(reverse(acc)), nRw, nPolls];
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    const bname = xaAirBlkName(blk);
    const bparams = xaAirBlkParams(blk);
    const insts = xaAirBlkInsts(blk);
    const isHdr = (al_truthy(preemptP) ? xaSbHasP(i, headers) : null);
    const _ = (al_truthy(isHdr) ? xaAcrPCheckNoPtrParams(bparams, fnName, bname) : true);
    const ir = xaAcrPRwInstsLoop(insts, 0n, xaAirVNinsts(insts), fnName, userFns, valtbl, null, 0n);
    const insts1 = head(ir);
    const rwI = tail(ir);
    const tr = xaAcrPRwTerm(xaAirBlkTerm(blk), fnName, userFns, valtbl, rets);
    const term1 = head(tr);
    const rwT = tail(tr);
    const needPoll = (al_truthy(preemptP) ? ((i === 0n) ? true : isHdr) : null);
    const insts2 = ((!al_truthy(needPoll)) ? insts1 : ((i === 0n) ? xaAcrPInsertAfterCloSelf(insts1, pollInst, null) : cons(pollInst, insts1)));
    const nblk = xaAirMkBlk(i, bname, bparams, xaAirListToVec(insts2), term1, xaAirBlkAttrs(blk));
    return xaAcrPProcBlks(blocks, al_wrap((i + 1n)), nb, fnName, userFns, valtbl, rets, preemptP, headers, pollInst, cons(nblk, acc), al_wrap((nRw + al_wrap((rwI + rwT)))), al_wrap((nPolls + (al_truthy(needPoll) ? 1n : 0n))));
  }
}

/** True when an instruction attribute list carries the `(cap ffi)` foreign-pointer marker. */
// local
function xaAcrPRmFfiAttrP(attrs: unknown): unknown {
  if ((!pairp(attrs))) {
    return null;
  } else if (al_equal(head(attrs), ["cap", "ffi"])) {
    return true;
  } else {
    return xaAcrPRmFfiAttrP(tail(attrs));
  }
}

/** The single `ptr` destination name of a `(l.i64.to.ptr x) (cap ffi)` instruction, or nil. */
// local
function xaAcrPRmDefName(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  const d0 = ((pairp(ds) && (tail(ds) === null)) ? head(ds) : null);
  if ((pairp(d0) &&
    al_equal(al_str(nth(1n, d0)), "ptr") &&
    al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.i64.to.ptr") &&
    al_truthy(xaAcrPRmFfiAttrP(xaAirInstAttrs(ins))))) {
    return head(d0);
  } else {
    return null;
  }
}

/** Map from each foreign `ptr` name defined in insts[i..n) of block b to `(b . defining-inst)`. */
// local
function xaAcrPRmDefsInsts(insts: unknown, i: bigint, n: bigint, b: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const nm = xaAcrPRmDefName(ins);
    return xaAcrPRmDefsInsts(insts, al_wrap((i + 1n)), n, b, ((nm === null) ? m : mapPut(m, nm, cons(b, ins))));
  }
}

/** Foreign `ptr` definitions of blocks[b..nb) (see xa-acr-p-rm-defs-insts). */
// local
function xaAcrPRmDefs(blocks: unknown, b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, b));
    return xaAcrPRmDefs(blocks, al_wrap((b + 1n)), nb, xaAcrPRmDefsInsts(insts, 0n, xaAirVNinsts(insts), b, m));
  }
}

/**
 * Walks operand list ops (then the pending lists of stk) and adds each foreign `ptr` defined outside block b to
 * acc `(seen . names-in-first-use-order)`; descends into `blk-ref` edge arguments and `sw-arm` targets.
 */
// local
function xaAcrPRmOps(ops: unknown, stk: unknown, defs: unknown, b: bigint, acc: unknown): unknown {
  if ((!pairp(ops))) {
    if ((stk === null)) {
      return acc;
    } else {
      return xaAcrPRmOps(head(stk), tail(stk), defs, b, acc);
    }
  } else if ((!pairp(head(ops)))) {
    return xaAcrPRmOps(tail(ops), stk, defs, b, acc);
  } else if (al_eq(head(head(ops)), sym("var"))) {
    const nm = nth(1n, head(ops));
    const d = (defs.get(nm) ?? null);
    return xaAcrPRmOps(tail(ops), stk, defs, b, (
      ((d === null) || (head(d) === b) || head(acc).has(nm))
        ? acc
        : cons(mapPut(head(acc), nm, true), cons(nm, tail(acc)))
    ));
  } else if (al_eq(head(head(ops)), sym("blk-ref"))) {
    return xaAcrPRmOps(nth(2n, head(ops)), cons(tail(ops), stk), defs, b, acc);
  } else if (al_eq(head(head(ops)), sym("sw-arm"))) {
    return xaAcrPRmOps([nth(2n, head(ops))], cons(tail(ops), stk), defs, b, acc);
  } else {
    return xaAcrPRmOps(tail(ops), stk, defs, b, acc);
  }
}

/** Foreign pointers used by insts[i..n) of block b but defined elsewhere, accumulated as in xa-acr-p-rm-ops. */
// local
function xaAcrPRmUses(insts: unknown, i: bigint, n: bigint, defs: unknown, b: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAcrPRmUses(insts, al_wrap((i + 1n)), n, defs, b, xaAcrPRmOps(xaAirInstArgs(xaAirVInstAt(insts, i)), null, defs, b, acc));
  }
}

/** The block-local copies of the pointers names (reversed onto acc) plus the substitution old -> copy. */
// local
function xaAcrPRmCopies(names: unknown, defs: unknown, b: bigint, acc: unknown, subst: unknown): unknown {
  if ((names === null)) {
    return cons(acc, subst);
  } else {
    const ins = tail((defs.get(head(names)) ?? null));
    const d0 = head(xaAirInstDsts(ins));
    const nn = (al_str(head(names)) + "_acrm" + al_str(b));
    const cp = xaAirMkInst(
      [cons(nn, tail(d0))],
      xaAirInstOp(ins),
      xaAirInstArgs(ins),
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
    return xaAcrPRmCopies(tail(names), defs, b, cons(cp, acc), mapPut(subst, head(names), [sym("var"), nn]));
  }
}

/** insts[i..n) appended to the reversed list acc, as a vector. */
// local
function xaAcrPRmCat(insts: unknown, i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAcrPRmCat(insts, al_wrap((i + 1n)), n, cons(xaAirVInstAt(insts, i), acc));
  }
}

/** Block b with its cross-block foreign-pointer uses rematerialized at its top, or blk itself when it has none. */
// local
function xaAcrPRmBlk(blk: unknown, b: bigint, defs: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const n = xaAirVNinsts(insts);
  const term = xaAirBlkTerm(blk);
  const u0 = xaAcrPRmUses(insts, 0n, n, defs, b, cons(new Map(), null));
  const u1 = ((term === null) ? u0 : xaAcrPRmOps(xaAirTermArgs(term), null, defs, b, u0));
  if (((b === 0n) || (tail(u1) === null))) {
    return blk;
  } else {
    const cs = xaAcrPRmCopies(reverse(tail(u1)), defs, b, null, new Map());
    const sinsts = xaAirOptSubstInstsIfChanged(xaAcrPRmCat(insts, 0n, n, null), 0n, n, tail(cs));
    return xaAirMkBlk(
      xaAirBlkId(blk),
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      xaAcrPRmCat(sinsts, 0n, n, head(cs)),
      xaAirOptSubstTerm(term, tail(cs)),
      xaAirBlkAttrs(blk)
    );
  }
}

/** blocks[b..nb) through xa-acr-p-rm-blk, as a reversed-then-restored list. */
// local
function xaAcrPRmBlks(blocks: unknown, b: bigint, nb: bigint, defs: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    return xaAcrPRmBlks(blocks, al_wrap((b + 1n)), nb, defs, cons(xaAcrPRmBlk(xaAirVBlkAt(blocks, b), b, defs), acc));
  }
}

/**
 * fn with every foreign `ptr` read outside its defining block rematerialized there (see the section header);
 * fn itself when it defines no foreign pointer.
 */
// local
function xaAcrPRematFfiFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  const defs = xaAcrPRmDefs(blocks, 0n, nb, new Map());
  if ((al_len(defs) === 0n)) {
    return fn;
  } else {
    return xaAirOptRebuildFn(fn, xaAirListToVec(xaAcrPRmBlks(blocks, 0n, nb, defs, null)));
  }
}

/**
 * Process one AIR-L function: audit, rewrite actor ops, insert entry/loop polls, and rebuild via xa-air-opt-rebuild-fn.
 * Preemption first revokes the writable-versioned fast loops (xa-air-opt-loop-unforce-fn) and the loop-carried
 * writable flags (xa-air-pwf-uncarry-fn): a cycle-header poll is a GC safepoint, so no in-place store may rely on an
 * ownership proof made before it, and hoisted foreign pointers are rematerialized (xa-acr-p-remat-ffi-fn).
 */
// local
function xaAcrPProcFn(fn0: unknown, userFns: unknown, preemptP: unknown, pollInst: unknown): unknown {
  const fn = (al_truthy(preemptP) ? xaAcrPRematFfiFn(xaAirPwfUncarryFn(xaAirOptLoopUnforceFn(fn0))) : fn0);
  const fname = xaAirFnName(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  if ((nb <= 0n)) {
    return [fn, 0n, 0n];
  } else {
    const headers = (
      al_truthy(preemptP)
        ? (() => {
          const blkidx = xaAcrPBuildBlkidx(blocks, 0n, nb, new Map());
          const succsM = xaAcrPBuildSuccsMap(blocks, 0n, nb, blkidx, new Map());
          return xaAcrPFindAllHeaders(0n, nb, new Map(), new Map(), succsM);
        })()
        : new Map()
    );
    const br = xaAcrPProcBlks(blocks, 0n, nb, fname, userFns, xaAirFnValtbl(fn), xaAirFnRets(fn), preemptP, headers, pollInst, null, 0n, 0n);
    const nfn = xaAirOptRebuildFn(fn, nth(0n, br));
    return [nfn, nth(1n, br), nth(2n, br)];
  }
}

/** Process every function in lmod, accumulating rebuilt functions and rewrite/poll counts. */
// local
function xaAcrPProcFns(fns: unknown, userFns: unknown, preemptP: unknown, pollInst: unknown, acc: unknown, nFns: unknown, nRw: unknown, nPolls: unknown): unknown {
  if ((fns === null)) {
    return [reverse(acc), nFns, nRw, nPolls];
  } else {
    const r = xaAcrPProcFn(head(fns), userFns, preemptP, pollInst);
    return xaAcrPProcFns(tail(fns), userFns, preemptP, pollInst, cons(nth(0n, r), acc), al_wrap((nFns + 1n)), al_wrap((nRw + nth(1n, r))), al_wrap((nPolls + nth(2n, r))));
  }
}

/** Minimum function count before an ACR phase pays for the worker pool; smaller modules stay sequential. */
export function xaAcrPgMinFns(): unknown {
  return 48n;
}

/**
 * Target number of weight-balanced groups per phase: enough to balance the 8 pool threads while staying
 * below pmap-vec's 126-task direct dispatch limit (a group-split pass yields at most 2x + 1 groups).
 */
export function xaAcrPgNtasks(): unknown {
  return 48n;
}

/** Pair every AIR function with its size weight (2 + instruction count per block) in order: (witems . total). */
export function xaAcrPgWeighFns(fns: unknown, acc: unknown, tot: unknown): unknown {
  if ((fns === null)) {
    return cons(reverse(acc), tot);
  } else {
    const w = xaAirHfnWeight(head(fns));
    return xaAcrPgWeighFns(tail(fns), cons(cons(w, head(fns)), acc), al_wrap((tot + w)));
  }
}

/**
 * Split weighted items into contiguous groups in order: a group closes once it reaches cap, and an item that would
 * push a non-empty group past cap opens a new group, so heavy items run alone. Returns the groups in order.
 */
export function xaAcrPgGroupLoop(witems: unknown, cap: unknown, cur: unknown, curW: unknown, acc: unknown): unknown {
  if ((witems === null)) {
    return reverse(((cur === null) ? acc : cons(reverse(cur), acc)));
  } else {
    const w = head(head(witems));
    const it = tail(head(witems));
    const nw = al_wrap((curW + w));
    if (((!(cur === null)) && (nw > cap))) {
      if ((w >= cap)) {
        return xaAcrPgGroupLoop(tail(witems), cap, null, 0n, cons([it], cons(reverse(cur), acc)));
      } else {
        return xaAcrPgGroupLoop(tail(witems), cap, [it], w, cons(reverse(cur), acc));
      }
    } else if ((nw >= cap)) {
      return xaAcrPgGroupLoop(tail(witems), cap, null, 0n, cons(reverse(cons(it, cur)), acc));
    } else {
      return xaAcrPgGroupLoop(tail(witems), cap, cons(it, cur), nw, acc);
    }
  }
}

/** Group cap for a total weight: total / ntasks, at least 1. */
export function xaAcrPgCap(tot: unknown, ntasks: unknown): unknown {
  const c = al_wrap(al_div(tot, ntasks));
  if ((c < 1n)) {
    return 1n;
  } else {
    return c;
  }
}

/** Partition AIR functions into contiguous weight-balanced groups for ordered pmap-vec dispatch. */
export function xaAcrPgFnGroups(fns: unknown, ntasks: unknown): unknown {
  const wr = xaAcrPgWeighFns(fns, null, 0n);
  return xaAcrPgGroupLoop(head(wr), xaAcrPgCap(tail(wr), ntasks), null, 0n, null);
}

/** True when a function list is large enough for a parallel ACR phase. */
export function xaAcrPgP(fns: unknown): unknown {
  return al_bool((xaListLen(fns) >= xaAcrPgMinFns()));
}

/** pmap-vec worker: audit, rewrite and poll one contiguous group of functions; returns (fns n-fns n-rw n-polls). */
// local
function xaAcrPProcChunk(task: unknown): unknown {
  return xaAcrPProcFns(nth(0n, task), nth(1n, task), nth(2n, task), nth(3n, task), null, 0n, 0n, 0n);
}

/** Build the proc-chunk task vector (group user-fns preempt-p poll-inst), one task per group in order. */
// local
function xaAcrPMkProcTasks(groups: unknown, userFns: unknown, preemptP: unknown, pollInst: unknown, acc: unknown): unknown {
  if ((groups === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAcrPMkProcTasks(tail(groups), userFns, preemptP, pollInst, cons([head(groups), userFns, preemptP, pollInst], acc));
  }
}

/** Concatenate proc-chunk results in group order and sum their function, rewrite and poll counts. */
// local
function xaAcrPMergeProc(resVec: unknown, i: unknown, n: unknown, accRev: unknown, nFns: unknown, nRw: unknown, nPolls: unknown): unknown {
  if ((i >= n)) {
    return [reverse(accRev), nFns, nRw, nPolls];
  } else {
    const r = al_at(resVec, i);
    return xaAcrPMergeProc(resVec, al_wrap((i + 1n)), n, xaRevPrepend(nth(0n, r), accRev), al_wrap((nFns + nth(1n, r))), al_wrap((nRw + nth(2n, r))), al_wrap((nPolls + nth(3n, r))));
  }
}

/** xa-acr-p-proc-fns over contiguous weight-balanced groups in parallel: the same functions, counts and first error. */
// local
function xaAcrPProcFnsPar(fns: unknown, userFns: unknown, preemptP: unknown, pollInst: unknown): unknown {
  if ((!al_truthy(xaAcrPgP(fns)))) {
    return xaAcrPProcFns(fns, userFns, preemptP, pollInst, null, 0n, 0n, 0n);
  } else {
    const tasks = xaAcrPMkProcTasks(xaAcrPgFnGroups(fns, xaAcrPgNtasks()), userFns, preemptP, pollInst, null);
    const resVec = pmapVec(xaAcrPProcChunk, tasks);
    return xaAcrPMergeProc(resVec, 0n, al_len(resVec), null, 0n, 0n, 0n);
  }
}

/**
 * pmap-vec worker: verify one contiguous group of AIR functions against the shared module context, returning
 * the reversed diagnostic accumulator xa-air-v-verify-funcs-loop builds.
 */
// local
function xaAcrVerifyChunk(task: unknown): unknown {
  return xaAirVVerifyFuncsLoop(
    nth(0n, task),
    nth(1n, task),
    nth(2n, task),
    nth(3n, task),
    nth(4n, task),
    null
  );
}

/** Build the verify-chunk task vector (group mod-attrs fn-map data-map allow-priv-p) in group order. */
// local
function xaAcrMkVerifyTasks(groups: unknown, modAttrs: unknown, fnMap: unknown, dataMap: unknown, allowPrivP: unknown, acc: unknown): unknown {
  if ((groups === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAcrMkVerifyTasks(tail(groups), modAttrs, fnMap, dataMap, allowPrivP, cons([head(groups), modAttrs, fnMap, dataMap, allowPrivP], acc));
  }
}

/** Stack the reversed per-group accumulators onto acc in group order, as the sequential loop would. */
// local
function xaAcrVerifyMerge(resVec: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAcrVerifyMerge(resVec, al_wrap((i + 1n)), n, xaAppendFast(al_at(resVec, i), acc));
  }
}

/**
 * Parallel twin of xa-air-verify-mod-opts: the same module-level data, name and entry-alias checks, then every
 * function verified in contiguous parallel groups, returning the identical (ok-p errors) result in order.
 */
export function xaAcrVerifyModPar(mod: unknown, allowPrivP: unknown): unknown {
  const funcs = xaAirModFuncs(mod);
  if ((!al_truthy(xaAcrPgP(funcs)))) {
    return xaAirVerifyModOpts(mod, allowPrivP);
  } else {
    const modAttrs = xaAirModAttrs(mod);
    const ep = (
      ((allowPrivP === null) && al_truthy(xaAirVHasAttrP(modAttrs, "privileged")))
        ? [("[AIR verify] " + (al_str(xaAirModName(mod)) + ": Module declares privileged attr without allow-privileged-p"))]
        : null
    );
    const modPrivP = (al_truthy(allowPrivP) ? xaAirVHasAttrP(modAttrs, "privileged") : null);
    const dmRes = xaAirVBuildDataMapOpts(xaAirModData(mod), new Map(), modPrivP, ep);
    const dataMap = head(dmRes);
    const fmRes = xaAirVBuildFnMap(funcs, new Map(), tail(dmRes));
    const fnMap = xaAirVAttachEffCaps(funcs, head(fmRes), modPrivP);
    const e1b = xaAirVCheckAllEntryAliases(funcs, fnMap, new Map(), tail(fmRes));
    const tasks = xaAcrMkVerifyTasks(xaAcrPgFnGroups(funcs, xaAcrPgNtasks()), modAttrs, fnMap, dataMap, allowPrivP, null);
    const resVec = pmapVec(xaAcrVerifyChunk, tasks);
    const errs = reverse(xaAcrVerifyMerge(resVec, 0n, al_len(resVec), e1b));
    return [al_bool((errs === null)), errs];
  }
}

/**
 * Audit lmod/cmod0b/bclo-refs0 for unsupported features, rewrite actor ops/closures, optionally
 * insert entry and loop-header rt_acr_poll calls, fix effects, and verify via stock AIR verifier.
 * Large modules audit/rewrite and verify in ordered parallel groups (same result and first error).
 */
export function xaAcrAuditAndRewriteMod(lmod: unknown, cmod0b: unknown, bcloRefs0: unknown, preemptP: unknown): unknown {
  const _d0 = xaAcrPAuditSexpStk([xaAirModData(lmod)], "lmod-data");
  const _d1 = ((cmod0b === null) ? true : xaAcrPAuditSexpStk([xaCmodXcmdata(cmod0b)], "cmod-data"));
  const _d2 = ((cmod0b === null) ? true : xaAcrPAuditSexpStk([xaCmodXcmquos(cmod0b)], "cmod-quotes"));
  const bcloNew = xaAcrPFilterBcloRefs(bcloRefs0, null);
  const fns0 = xaAirModFuncs(lmod);
  const modCaps = ((cmod0b === null) ? null : xaCmodCaps(cmod0b));
  const userFns = xaAcrPFnNameSet(fns0, modCaps, new Map());
  const pollInst = xaAcrPMkPollInst();
  const pr = xaAcrPProcFnsPar(fns0, userFns, preemptP, pollInst);
  const fns1 = xaAirLFixEffectsOpts(nth(0n, pr), null);
  const lmodNew = xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), fns1, xaAirModAttrs(lmod));
  const ver = xaAcrVerifyModPar(lmodNew, null);
  if ((nth(0n, ver) === null)) {
    throw new Error(("acr-pass: AIR verification failed: " + xaBeX64JoinErrs(nth(1n, ver))));
  } else {
    return [lmodNew, bcloNew, [nth(1n, pr), nth(2n, pr), nth(3n, pr)]];
  }
}

/**
 * Lower the 8 stage-1 def chunks in order on this thread, as xa-air-m4b-par-vhl-chunk lowers each chunk, raising
 * a chunk's lowering error; returns a list of (hfuncs chunk-data data-kinds) in chunk order.
 */
// local
function xaAcrFrLowerChunks(tasks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const task = al_at(tasks, i);
    const st0 = xaAirLMkSt(nth(2n, task), new Map(), null, nth(0n, task));
    const st0a = xaAirLStSetOpts(st0, nth(4n, task), null, null, nth(3n, task));
    const lr = xaAirLLowerDefsLoop(nth(1n, task), st0a, null);
    if (al_truthy(xaAirErrP(lr))) {
      throw new Error(tail(lr));
    } else {
      const chunkData = tail(tail(lr));
      return xaAcrFrLowerChunks(tasks, al_wrap((i + 1n)), n, cons([head(tail(lr)), chunkData, xaAirH2lBuildDataKinds(chunkData, new Map())], acc));
    }
  }
}

/** Concatenate every chunk's lowered functions in chunk order. */
// local
function xaAcrFrAllHfns(chunks: unknown, accRev: unknown): unknown {
  if ((chunks === null)) {
    return reverse(accRev);
  } else {
    return xaAcrFrAllHfns(tail(chunks), xaRevPrepend(nth(0n, head(chunks)), accRev));
  }
}

/** Concatenate every chunk's AIR data in chunk order (the stage-1 module data). */
// local
function xaAcrFrAllData(chunks: unknown, accRev: unknown): unknown {
  if ((chunks === null)) {
    return reverse(accRev);
  } else {
    return xaAcrFrAllData(tail(chunks), xaRevPrepend(nth(1n, head(chunks)), accRev));
  }
}

/** Total size weight of one function group. */
// local
function xaAcrFrGroupWeight(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    return xaAcrFrGroupWeight(tail(fns), al_wrap((acc + xaAirHfnWeight(head(fns)))));
  }
}

/** Push (weight . (canonical-index . task)) for every group of one chunk; returns (next-index . acc). */
// local
function xaAcrFrPushGroups(groups: unknown, dk: unknown, ctx: unknown, idx: unknown, acc: unknown): unknown {
  if ((groups === null)) {
    return cons(idx, acc);
  } else {
    return xaAcrFrPushGroups(tail(groups), dk, ctx, al_wrap((idx + 1n)), cons(cons(xaAcrFrGroupWeight(head(groups), 0n), cons(idx, cons(head(groups), cons(dk, ctx)))), acc));
  }
}

/** Build the weighted fused-pass tasks of all chunks in canonical (chunk, group) order. */
// local
function xaAcrFrMkTasks(chunks: unknown, cap: unknown, ctx: unknown, idx: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return reverse(acc);
  } else {
    const c = head(chunks);
    const groups = xaAcrPgGroupLoop(head(xaAcrPgWeighFns(nth(0n, c), null, 0n)), cap, null, 0n, null);
    const r = xaAcrFrPushGroups(groups, nth(2n, c), ctx, idx, acc);
    return xaAcrFrMkTasks(tail(chunks), cap, ctx, head(r), tail(r));
  }
}

/**
 * Name set of the fused pass, built before the functions are optimized: every function name maps to t, or to its
 * hook triple when its base name is a hook stub. It equals the xa-acr-p-fn-name-set map of the canonical path
 * whenever every stub passes xa-acr-p-check-hook-stub, which xa-acr-fr-check-stubs applies in the pool.
 */
// local
function xaAcrFrNameSet(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const nm = xaAirFnName(head(fns));
    const hk = xaAcrPHookInfo(nm);
    return xaAcrFrNameSet(tail(fns), xaSbPut(nm, ((hk === null) ? true : hk), acc));
  }
}

/**
 * Apply xa-acr-p-check-hook-stub to every optimized, not yet rewritten function of a group that user-fns maps to a
 * hook triple (the same function form xa-acr-p-fn-name-set checks on the canonical path); raises on a bad stub.
 */
// local
function xaAcrFrCheckStubs(fns: unknown, userFns: unknown): unknown {
  if ((fns === null)) {
    return true;
  } else if (pairp(xaSbGetVal(xaAirFnName(head(fns)), userFns))) {
    const _ok = xaAcrPCheckHookStub(head(fns), xaSbGetVal(xaAirFnName(head(fns)), userFns));
    return xaAcrFrCheckStubs(tail(fns), userFns);
  } else {
    return xaAcrFrCheckStubs(tail(fns), userFns);
  }
}

/**
 * pmap-vec worker of the fused pass over one group (fns data-kinds user-fns preempt-p poll-inst bclo-tbl): stock
 * AIR-H opt -> H2L -> AIR-L opt, the stage-1 JIT/builtin-closure scans of the optimized functions, the hook-stub
 * checks, then the ACR audit/rewrite/poll. Returns (rewritten-fns n-fns n-rw n-polls jit-p bclo-refs-in-first-use-order).
 */
// local
function xaAcrFrChunk(task: unknown): unknown {
  const lfns = xaAirParVhlList(nth(0n, task), nth(1n, task), null, null);
  const jitP = al_or(xaAirRtAnyJitFnP(lfns), () => xaAirRtAnyJitRefP(xaAirRtShakeScanModFns(lfns, null)));
  const br = xaAirRtCollectFnsBclos(lfns, nth(5n, task), new Map(), null);
  const _stubs = xaAcrFrCheckStubs(lfns, nth(2n, task));
  const pr = xaAcrPProcFns(lfns, nth(2n, task), nth(3n, task), nth(4n, task), null, 0n, 0n, 0n);
  return [nth(0n, pr), nth(1n, pr), nth(2n, pr), nth(3n, pr), jitP, reverse(tail(br))];
}

/** Strip weights and canonical indices from LPT-sorted tasks: (task-vec . canonical-index-list). */
// local
function xaAcrFrUnzip(sorted: unknown, tasksRev: unknown, idxsRev: unknown): unknown {
  if ((sorted === null)) {
    return cons(xaAirListToVec(reverse(tasksRev)), reverse(idxsRev));
  } else {
    const it = tail(head(sorted));
    return xaAcrFrUnzip(tail(sorted), cons(tail(it), tasksRev), cons(head(it), idxsRev));
  }
}

/** Index pool results by canonical task index. */
// local
function xaAcrFrIndexRes(resVec: unknown, p: unknown, idxs: unknown, m: unknown): unknown {
  if ((idxs === null)) {
    return m;
  } else {
    return xaAcrFrIndexRes(resVec, al_wrap((p + 1n)), tail(idxs), xaSbPut(head(idxs), al_at(resVec, p), m));
  }
}

/** Add the builtin-closure labels of one group (in first-use order) to the running first-use set. */
// local
function xaAcrFrMergeRefs(refs: unknown, seen: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return cons(seen, acc);
  } else if (al_truthy(xaSbHasP(head(refs), seen))) {
    return xaAcrFrMergeRefs(tail(refs), seen, acc);
  } else {
    return xaAcrFrMergeRefs(tail(refs), xaSbPut(head(refs), true, seen), cons(head(refs), acc));
  }
}

/** Fold group results in canonical order: (rewritten-fns n-fns n-rw n-polls jit-p bclo-seen bclo-acc-rev). */
// local
function xaAcrFrFold(rm: unknown, i: unknown, n: unknown, accRev: unknown, nFns: unknown, nRw: unknown, nPolls: unknown, jitP: unknown, seen: unknown, bacc: unknown): unknown {
  if ((i >= n)) {
    return [reverse(accRev), nFns, nRw, nPolls, jitP, seen, bacc];
  } else {
    const r = xaSbGetVal(i, rm);
    const mr = xaAcrFrMergeRefs(nth(5n, r), seen, bacc);
    return xaAcrFrFold(rm, al_wrap((i + 1n)), n, xaRevPrepend(nth(0n, r), accRev), al_wrap((nFns + nth(1n, r))), al_wrap((nRw + nth(2n, r))), al_wrap((nPolls + nth(3n, r))), (al_truthy(jitP) ? jitP : nth(4n, r)), head(mr), tail(mr));
  }
}

/**
 * Fused parallel front half for a parallel-size stage 1 (see the section comment); raises on any error, which
 * xa-acr-front answers by replaying the canonical front half.
 */
export function xaAcrFrFast(cmod0: unknown, topFn: unknown, fnLblMap0: unknown, preemptP: unknown, jitMsg: unknown): unknown {
  const sr = xaAirLScanCmod(cmod0, topFn, null);
  if (al_truthy(xaAirErrP(sr))) {
    throw new Error(tail(sr));
  } else {
    const defs = nth(1n, tail(sr));
    const nDefs = xaListLen(defs);
    const tasks = xaAirSplitChunksLoop(
      defs,
      0n,
      8n,
      al_div(nDefs, 8n),
      al_mod(nDefs, 8n),
      0n,
      1000000n,
      nth(0n, tail(sr)),
      topFn,
      xaAirLCmodPureCloP(cmod0, true),
      null,
      null,
      null
    );
    const chunks = xaAcrFrLowerChunks(tasks, 0n, al_len(tasks), null);
    const hfns = xaAcrFrAllHfns(chunks, null);
    const modData = xaAcrFrAllData(chunks, null);
    const bcloTbl = xaAirRtBcloTable();
    const ctx = [xaAcrFrNameSet(hfns, new Map()), preemptP, xaAcrPMkPollInst(), bcloTbl];
    const cap = xaAcrPgCap(tail(xaAcrPgWeighFns(hfns, null, 0n)), xaAcrPgNtasks());
    const wtasks = xaAcrFrMkTasks(chunks, cap, ctx, 0n, null);
    const uz = xaAcrFrUnzip(xaAirWsortDesc(wtasks), null, null);
    const resVec = pmapVec(xaAcrFrChunk, head(uz));
    const fr = xaAcrFrFold(xaAcrFrIndexRes(resVec, 0n, tail(uz), new Map()), 0n, al_len(resVec), null, 0n, 0n, 0n, null, new Map(), null);
    const lfns = nth(0n, fr);
    const fnLblMap = xaAirRegLiftedLamsLoop(lfns, fnLblMap0, 0n);
    const cmod0b = xaAirEmitLamClos(lfns, fnLblMap, topFn, cmod0);
    const dataMap = xaAirBuildDataMapLoop(modData, new Map());
    const b1 = xaAirRtScanSexpBclos(modData, bcloTbl, nth(5n, fr), nth(6n, fr));
    if ((al_truthy(nth(4n, fr)) || al_truthy(xaAirRtAnyJitRefP(tail(b1))))) {
      throw new Error(jitMsg);
    } else {
      const b2 = xaAirRtScanSexpBclos(xaCmodXcmdata(cmod0b), bcloTbl, head(b1), tail(b1));
      const b3 = xaAirRtScanSexpBclos(xaCmodXcmquos(cmod0b), bcloTbl, head(b2), tail(b2));
      const _d0 = xaAcrPAuditSexpStk([modData], "lmod-data");
      const _d1 = xaAcrPAuditSexpStk([xaCmodXcmdata(cmod0b)], "cmod-data");
      const _d2 = xaAcrPAuditSexpStk([xaCmodXcmquos(cmod0b)], "cmod-quotes");
      const bcloNew = xaAcrPFilterBcloRefs(reverse(tail(b3)), null);
      const lmod1 = xaAirMkMod("module", modData, xaAirLFixEffectsOpts(lfns, null), ["target-independent"]);
      const ver = xaAcrVerifyModPar(lmod1, null);
      if ((nth(0n, ver) === null)) {
        throw new Error(("acr-pass: AIR verification failed: " + xaBeX64JoinErrs(nth(1n, ver))));
      } else {
        return [topFn, fnLblMap, cmod0b, dataMap, lmod1, bcloNew, [nth(1n, fr), nth(2n, fr), nth(3n, fr)]];
      }
    }
  }
}

/**
 * Canonical front half from a prepared module: the stock stage-1 body after frontend preparation (parallel
 * 8-chunk or sequential lowering exactly as xa-air-m4b-stage1-user), the JIT-host rejection with jit-msg, and
 * xa-acr-audit-and-rewrite-mod. Returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
 */
export function xaAcrFrSeq(cmod0: unknown, topFn: unknown, fnLblMap0: unknown, parP: unknown, preemptP: unknown, jitMsg: unknown): unknown {
  const resPr = (
    al_truthy(parP)
      ? (() => {
        const sr = xaAirLScanCmod(cmod0, topFn, null);
        if (al_truthy(xaAirErrP(sr))) {
          throw new Error(tail(sr));
        } else {
          const fnSigs = nth(0n, tail(sr));
          const defs = nth(1n, tail(sr));
          const pureClo = xaAirLCmodPureCloP(cmod0, true);
          const nDefs = xaListLen(defs);
          const nworkers = 8n;
          const qd = al_div(nDefs, nworkers);
          const rd = al_mod(nDefs, nworkers);
          const tasks = xaAirSplitChunksLoop(
            defs,
            0n,
            nworkers,
            qd,
            rd,
            0n,
            1000000n,
            fnSigs,
            topFn,
            pureClo,
            null,
            null,
            null
          );
          const resVec = pmapVec(xaAirM4bParVhlChunk, tasks);
          const mpr = xaAirMergeLowerChunks(resVec, 0n, null, null);
          const lfuncs = head(mpr);
          const modData = tail(mpr);
          const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
          const cmod0b = xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0);
          const dataMap = xaAirBuildDataMapLoop(modData, new Map());
          const lmod = xaAirMkMod("module", modData, lfuncs, ["target-independent"]);
          return [fnLblMap, cmod0b, dataMap, lmod];
        }
      })()
      : (() => {
        const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["module", true, null]);
        const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
        const modData = xaAirModData(hmod);
        const dataMap = xaAirBuildDataMapLoop(modData, new Map());
        const lmod = xaAirOptCompileHmod(null, hmod);
        const lfuncs = xaAirModFuncs(lmod);
        const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
        const cmod0b = xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0);
        return [fnLblMap, cmod0b, dataMap, lmod];
      })()
  );
  const fnLblMap = nth(0n, resPr);
  const cmod0b = nth(1n, resPr);
  const lmod = nth(3n, resPr);
  if (al_truthy(xaAirRtModUsesJitP(lmod))) {
    throw new Error(jitMsg);
  } else {
    const passRes = xaAcrAuditAndRewriteMod(lmod, cmod0b, xaAirRtCollectBcloRefs(lmod, cmod0b), preemptP);
    return [topFn, fnLblMap, cmod0b, nth(2n, resPr), nth(0n, passRes), nth(1n, passRes), nth(2n, passRes)];
  }
}

/**
 * ACR front half shared by the x86-64 and AArch64 pipelines: prepare the user module once (as stock stage 1 does),
 * then take the fused parallel fast path for parallel-size programs, replaying the canonical front half on any
 * fast-path error; returns (top-fn fn-lbl-map cmod0b data-map lmod1 bclo-refs1 stats).
 */
/** @caps (!jit !io !try) */
export function xaAcrFront(forms: unknown, o2P: unknown, preemptP: unknown, jitMsg: unknown): unknown {
  const cmod00 = xaAirPrepCmodOpts(forms, "all", true, null, true, o2P, null, null, true);
  const cmod0 = (al_truthy(preemptP) ? xaCmodWithAcrPreempt(cmod00) : cmod00);
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const nF0 = al_wrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))));
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const sb = xaCmodSandboxP(cmod0);
  const parP = (
    al_bool((sb === null)) &&
    (
      al_bool((xaCmodCaps(cmod0) === null)) &&
      (al_bool((nF0 >= 160n)) && al_bool((xaAirWproofModuleProposalsP(cmod0) === null)))
    )
  );
  if ((!al_truthy(parP))) {
    return xaAcrFrSeq(cmod0, topFn, fnLblMap0, null, preemptP, jitMsg);
  } else {
    const r = xaTry(
      (() => {
        return xaAcrFrFast(cmod0, topFn, fnLblMap0, preemptP, jitMsg);
      })
    );
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      return al_at(r, 1n);
    } else {
      return xaAcrFrSeq(cmod0, topFn, fnLblMap0, true, preemptP, jitMsg);
    }
  }
}

/** Return t iff external jump target lbl is a known noreturn error trap or unwind/guard exit. */
// local
function xaAcrCfgKnownTrapP(lbl: unknown): unknown {
  return (
    stringp(lbl)
      ? (
        (!(al_equal(lbl, "rt_err_i64_msg")))
          ? al_or(
            xaAcrPStartsWithP(lbl, "rt_err_"),
            () => al_or(
              xaAcrPStartsWithP(lbl, "rt_prim_oob"),
              () => al_or(
                xaAcrPStartsWithP(lbl, "rt_tail_guard"),
                () => (
                  al_equal(lbl, "rt_div_zero") ||
                  (
                    al_equal(lbl, "rt_fatal_str") ||
                    (
                      al_equal(lbl, "rt_gc_oom") ||
                      (
                        al_equal(lbl, "rt_sb_stack_err") ||
                        (
                          al_equal(lbl, "rt_sb_cap_err") ||
                          (
                            al_equal(lbl, "rt_sandbox_fuel_err") ||
                            (al_equal(lbl, "rt_b_error") || al_equal(lbl, "rt_unwind_return"))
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
      )
      : null
  );
}

/**
 * Update jump-table register tracking state across one non-terminating instruction using a strict
 * whitelist matching xa-be-x64-emit-switch-jtbl so no clobber can spoof a jump-table dispatch.
 */
// local
function xaAcrCfgStepJtbl(op: unknown, ins: unknown, jst: unknown, tpfx: unknown): unknown {
  if ((op === 15n)) {
    const r = nth(1n, ins);
    const lbl = nth(2n, ins);
    if ((stringp(lbl) && al_truthy(xaAcrPStartsWithP(lbl, tpfx)))) {
      return [sym("lea"), r, lbl];
    } else {
      return null;
    }
  } else if ((op === 44n)) {
    const dst = nth(1n, ins);
    const base = nth(2n, ins);
    if ((pairp(jst) &&
      al_eq(head(jst), sym("lea")) &&
      (nth(1n, jst) === dst) &&
      (nth(1n, jst) === base))) {
      return [sym("loaded"), dst, nth(2n, jst)];
    } else {
      return null;
    }
  } else if (((op === 1n) ||
    ((op === 2n) && (nth(2n, ins) === 5n)) ||
    (op === 4n) ||
    (((op === 163n) || (op === 27n)) && (nth(1n, ins) === nth(2n, ins))))) {
    if ((pairp(jst) && al_eq(head(jst), sym("loaded")) && (!(nth(1n, jst) === nth(1n, ins))))) {
      return jst;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Exact 10-byte x86-64 GS-mode reduction decrement: sub qword ptr gs:[122880], 1. */
export function xaAcrInlineDecBytesGs(): unknown {
  return bytesConcat([bytesU32(746801253n), bytesByte(37n), bytesU32(122880n), bytesByte(1n)]);
}

/** Exact 8-byte x86-64 tc-r15 reduction decrement: sub qword ptr [r15 + 122880], 1. */
export function xaAcrInlineDecBytesR15(): unknown {
  return bytesConcat([bytesByte(73n), bytesByte(131n), bytesByte(175n), bytesU32(122880n), bytesByte(1n)]);
}

/** Extract the function's entry label string for globally unique inline-poll local labels, falling back to fname. */
// local
function xaAcrFnPollTag(ir: unknown, fname: unknown): unknown {
  if ((pairp(ir) &&
    pairp(head(ir)) &&
    (al_equal(head(head(ir)), 0n) || al_eq(head(head(ir)), sym("lbl"))) &&
    pairp(tail(head(ir))) &&
    stringp(nth(1n, head(ir))))) {
    return nth(1n, head(ir));
  } else {
    return fname;
  }
}

/**
 * Rewrite every (9 "rt_acr_poll") in normalized x86-64 IR into an inline 2-instruction decrement+jcc
 * fast path with a cold (call "rt_acr_poll_slow") stub appended at the function tail.
 */
// local
function xaAcrInlinePollX64Loop(xs: unknown, tag: unknown, decB: unknown, idx: unknown, acc: unknown, stubs: unknown, orig: unknown): unknown {
  if ((xs === null)) {
    if ((stubs === null)) {
      return orig;
    } else {
      return xaAppendFast(reverse(acc), reverse(stubs));
    }
  } else {
    const ins = head(xs);
    if ((pairp(ins) &&
      al_equal(head(ins), 9n) &&
      pairp(tail(ins)) &&
      al_equal(nth(1n, ins), "rt_acr_poll"))) {
      const sfx = (tag + ("_" + al_str(idx)));
      const coldLbl = (".Lacr_p_" + sfx);
      const resLbl = (".Lacr_pr_" + sfx);
      const acc1 = cons([0n, resLbl], cons([5n, "le", coldLbl], cons([48n, decB], acc)));
      const st1 = cons([7n, resLbl], cons([9n, "rt_acr_poll_slow"], cons([0n, coldLbl], stubs)));
      return xaAcrInlinePollX64Loop(tail(xs), tag, decB, al_wrap((idx + 1n)), acc1, st1, orig);
    } else {
      return xaAcrInlinePollX64Loop(tail(xs), tag, decB, idx, cons(ins, acc), stubs, orig);
    }
  }
}

/** Inline preemption fast paths in compiled x86-64 user function IR (GS mode when r15-p is nil, tc-r15 when truthy). */
export function xaAcrInlinePollX64(ir: unknown, fname: unknown, r15P: unknown): unknown {
  return xaAcrInlinePollX64Loop(ir, xaAcrFnPollTag(ir, fname), (al_truthy(r15P) ? xaAcrInlineDecBytesR15() : xaAcrInlineDecBytesGs()), 0n, null, null, ir);
}

/**
 * Rewrite every (bl "rt_acr_poll") in AArch64 user IR into an inline TC+122880 decrement+bcond fast path
 * using IP0/IP1 scratch regs (x16/x17) with a cold (bl "rt_acr_poll_slow") stub appended at the function tail.
 */
// local
function xaAcrInlinePollA64Loop(xs: unknown, tag: unknown, idx: unknown, acc: unknown, stubs: unknown, orig: unknown): unknown {
  if ((xs === null)) {
    if ((stubs === null)) {
      return orig;
    } else {
      return xaAppendFast(reverse(acc), reverse(stubs));
    }
  } else {
    const ins = head(xs);
    if ((pairp(ins) &&
      al_eq(head(ins), sym("bl")) &&
      pairp(tail(ins)) &&
      al_equal(nth(1n, ins), "rt_acr_poll"))) {
      const sfx = (tag + ("_" + al_str(idx)));
      const coldLbl = (".Lacr_p_" + sfx);
      const resLbl = (".Lacr_pr_" + sfx);
      const acc1 = cons(
        [sym("lbl"), resLbl],
        cons(
          [sym("bcond"), "le", coldLbl],
          cons(
            [sym("str-x"), 17n, 16n, 0n],
            cons(
              [sym("subs-i"), 17n, 17n, 1n],
              cons([sym("ldr-x"), 17n, 16n, 0n], cons([sym("add-i12"), 16n, 28n, 30n], acc))
            )
          )
        )
      );
      const st1 = cons([sym("b"), resLbl], cons([sym("bl"), "rt_acr_poll_slow"], cons([sym("lbl"), coldLbl], stubs)));
      return xaAcrInlinePollA64Loop(tail(xs), tag, al_wrap((idx + 1n)), acc1, st1, orig);
    } else {
      return xaAcrInlinePollA64Loop(tail(xs), tag, idx, cons(ins, acc), stubs, orig);
    }
  }
}

/** Inline preemption fast paths in compiled AArch64 user function IR. */
export function xaAcrInlinePollA64(ir: unknown, fname: unknown): unknown {
  return xaAcrInlinePollA64Loop(ir, xaAcrFnPollTag(ir, fname), 0n, null, null, ir);
}

/** True iff normalized x86-64 instruction ins is the exact active-mode reduction decrement byte sequence. */
// local
function xaAcrCfgInlineDecP(ins: unknown, decB: unknown): unknown {
  return (
    pairp(ins) &&
    (
      al_bool((head(ins) === 48n)) &&
      (pairp(tail(ins)) && (stringp(nth(1n, ins)) && al_equal(nth(1n, ins), decB)))
    )
  );
}

/**
 * Pre-scan normalized x86-64 IR for exact cold poll stubs: (0 .L...) (9 "rt_acr_poll_slow") (7|8 resume-lbl).
 * Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
 */
// local
function xaAcrCfgScanColdStubs(xs: unknown, addrRefs: unknown, cm: unknown): unknown {
  if ((xs === null)) {
    return cm;
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    if ((pairp(ins) && (head(ins) === 0n) && pairp(tail(ins)))) {
      const lbl = nth(1n, ins);
      if (al_truthy(xaSbHasP(lbl, cm))) {
        return xaAcrCfgScanColdStubs(rest, addrRefs, xaSbPut(lbl, sym("bad"), cm));
      } else if ((stringp(lbl) &&
        al_truthy(xaAcrPStartsWithP(lbl, ".L")) &&
        (!(al_truthy(xaSbHasP(lbl, addrRefs)))) &&
        pairp(rest) &&
        pairp(tail(rest)) &&
        al_equal(head(rest), [9n, "rt_acr_poll_slow"]) &&
        pairp(head(tail(rest))) &&
        (al_equal(head(head(tail(rest))), 7n) || al_equal(head(head(tail(rest))), 8n)) &&
        pairp(tail(head(tail(rest)))) &&
        al_truthy(xaAcrCfgLocalLblP(nth(1n, head(tail(rest))))))) {
        return xaAcrCfgScanColdStubs(rest, addrRefs, xaSbPut(lbl, cons(sym("ok"), nth(1n, head(tail(rest)))), cm));
      } else {
        return xaAcrCfgScanColdStubs(rest, addrRefs, xaSbPut(lbl, sym("bad"), cm));
      }
    } else {
      return xaAcrCfgScanColdStubs(rest, addrRefs, cm);
    }
  }
}

/**
 * Match a verified x86-64 inline poll fast path: exact dec + (5|6 "le" cold) + (0 resume) with matching cold stub.
 * Returns resume-lbl on exact match, or nil.
 */
// local
function xaAcrCfgMatchInlinePoll(ins: unknown, rest: unknown, coldMap: unknown, decB: unknown): unknown {
  if ((al_truthy(xaAcrCfgInlineDecP(ins, decB)) && pairp(rest) && pairp(tail(rest)))) {
    const jins = head(rest);
    const lins = head(tail(rest));
    if ((pairp(jins) &&
      (al_equal(head(jins), 5n) || al_equal(head(jins), 6n)) &&
      pairp(tail(jins)) &&
      al_equal(nth(1n, jins), "le") &&
      pairp(tail(tail(jins))) &&
      pairp(lins) &&
      al_equal(head(lins), 0n) &&
      pairp(tail(lins)))) {
      const coldLbl = nth(2n, jins);
      const resLbl = nth(1n, lins);
      const st = xaSbGetVal(coldLbl, coldMap);
      if ((pairp(st) && al_eq(head(st), sym("ok")) && al_equal(tail(st), resLbl))) {
        return resLbl;
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Construct a raw machine basic block record before local-label resolution:
 * (list bid icnt poll-p term-kind term-arg fall-p lbls-rev).
 */
// local
function xaAcrCfgMkRaw(bid: unknown, icnt: unknown, pollP: unknown, tkind: unknown, targ: unknown, fallP: unknown, lblsRev: unknown): unknown {
  return [bid, icnt, pollP, tkind, targ, fallP, lblsRev];
}

/**
 * Partition normalized x86-64 IR into machine basic blocks, splitting immediately after every
 * (call "rt_acr_poll") or verified inline decrement+jcc+cold-stub poll so every poll-free path is exact.
 */
// local
function xaAcrCfgSplit(xs: unknown, bid: unknown, icnt: unknown, jst: unknown, lblsRev: unknown, lblMap: unknown, rawAcc: unknown, coldMap: unknown, decB: unknown, tpfx: unknown): unknown {
  if ((xs === null)) {
    if (((icnt > 0n) || (!(lblsRev === null)))) {
      return cons(
        reverse(cons(xaAcrCfgMkRaw(bid, icnt, null, sym("none"), null, null, lblsRev), rawAcc)),
        lblMap
      );
    } else {
      return cons(reverse(rawAcc), lblMap);
    }
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    const inRes = ((op === 48n) ? xaAcrCfgMatchInlinePoll(ins, rest, coldMap, decB) : null);
    if ((!(inRes === null))) {
      const blk = xaAcrCfgMkRaw(bid, al_wrap((icnt + 2n)), true, sym("poll"), null, null, lblsRev);
      const nbid = al_wrap((bid + 1n));
      return xaAcrCfgSplit(tail(tail(rest)), nbid, 0n, null, [inRes], xaSbPut(inRes, nbid, lblMap), cons(blk, rawAcc), coldMap, decB, tpfx);
    } else if ((op === 0n)) {
      const lbl = nth(1n, ins);
      if ((icnt > 0n)) {
        const blk = xaAcrCfgMkRaw(bid, icnt, null, sym("fall"), null, true, lblsRev);
        const nbid = al_wrap((bid + 1n));
        return xaAcrCfgSplit(rest, nbid, 0n, null, [lbl], xaSbPut(lbl, nbid, lblMap), cons(blk, rawAcc), coldMap, decB, tpfx);
      } else {
        return xaAcrCfgSplit(rest, bid, 0n, null, cons(lbl, lblsRev), xaSbPut(lbl, bid, lblMap), rawAcc, coldMap, decB, tpfx);
      }
    } else if (((op === 50n) || (op === 51n) || (op === 191n))) {
      return xaAcrCfgSplit(rest, bid, icnt, jst, lblsRev, lblMap, rawAcc, coldMap, decB, tpfx);
    } else if ((op === 9n)) {
      const tgt = nth(1n, ins);
      const nic = al_wrap((icnt + 1n));
      if (al_equal(tgt, "rt_acr_poll")) {
        const blk = xaAcrCfgMkRaw(bid, nic, true, sym("poll"), null, null, lblsRev);
        return xaAcrCfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), coldMap, decB, tpfx);
      } else if (al_truthy(xaAcrCfgKnownTrapP(tgt))) {
        const hasUd2 = (pairp(rest) && (pairp(head(rest)) && al_bool((head(head(rest)) === 75n))));
        const rest1 = (al_truthy(hasUd2) ? tail(rest) : rest);
        const nic1 = (al_truthy(hasUd2) ? al_wrap((nic + 1n)) : nic);
        const blk = xaAcrCfgMkRaw(bid, nic1, null, sym("trap"), tgt, null, lblsRev);
        return xaAcrCfgSplit(rest1, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), coldMap, decB, tpfx);
      } else {
        return xaAcrCfgSplit(rest, bid, nic, null, lblsRev, lblMap, rawAcc, coldMap, decB, tpfx);
      }
    } else if (((op === 5n) || (op === 6n))) {
      const blk = xaAcrCfgMkRaw(bid, al_wrap((icnt + 1n)), null, sym("jcc"), nth(2n, ins), true, lblsRev);
      return xaAcrCfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), coldMap, decB, tpfx);
    } else if (((op === 7n) || (op === 8n))) {
      const blk = xaAcrCfgMkRaw(bid, al_wrap((icnt + 1n)), null, sym("jmp"), nth(1n, ins), null, lblsRev);
      return xaAcrCfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), coldMap, decB, tpfx);
    } else if ((op === 21n)) {
      const blk = xaAcrCfgMkRaw(bid, al_wrap((icnt + 1n)), null, sym("ret"), null, null, lblsRev);
      return xaAcrCfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), coldMap, decB, tpfx);
    } else if ((op === 60n)) {
      const r = nth(1n, ins);
      const isJtbl = (pairp(jst) && (al_eq(head(jst), sym("loaded")) && al_bool((nth(1n, jst) === r))));
      const blk = xaAcrCfgMkRaw(bid, al_wrap((icnt + 1n)), null, (al_truthy(isJtbl) ? sym("jtbl") : sym("jmp-r")), (al_truthy(isJtbl) ? nth(2n, jst) : r), null, lblsRev);
      return xaAcrCfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), coldMap, decB, tpfx);
    } else {
      return xaAcrCfgSplit(rest, bid, al_wrap((icnt + 1n)), xaAcrCfgStepJtbl(op, ins, jst, tpfx), lblsRev, lblMap, rawAcc, coldMap, decB, tpfx);
    }
  }
}

/** True iff any label in lbls starts with pfx. */
// local
function xaAcrCfgLblsHasPfxP(lbls: unknown, pfx: unknown): unknown {
  if ((lbls === null)) {
    return null;
  } else if (al_truthy(xaAcrPStartsWithP(head(lbls), pfx))) {
    return true;
  } else {
    return xaAcrCfgLblsHasPfxP(tail(lbls), pfx);
  }
}

/**
 * Collect local block IDs for one switch jump table starting immediately after its jmp-r block:
 * contiguous <objpfx>xjta_* trampoline blocks up through the switch's <objpfx>xjtd_* default block.
 */
// local
function xaAcrCfgScanLocalJtbl(rawVec: unknown, i: unknown, nb: unknown, apfx: unknown, dpfx: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const lbls = nth(6n, al_at(rawVec, i));
    if (al_truthy(xaAcrCfgLblsHasPfxP(lbls, apfx))) {
      return xaAcrCfgScanLocalJtbl(rawVec, al_wrap((i + 1n)), nb, apfx, dpfx, cons(i, acc));
    } else if (al_truthy(xaAcrCfgLblsHasPfxP(lbls, dpfx))) {
      return reverse(cons(i, acc));
    } else if (al_truthy(xaAcrCfgLblsHasPfxP(lbls, ".Lswdr_"))) {
      return xaAcrCfgScanLocalJtbl(rawVec, al_wrap((i + 1n)), nb, apfx, dpfx, acc);
    } else {
      return reverse(acc);
    }
  }
}

/** Fallback: collect all block IDs in the function carrying any <objpfx>xjta_* or <objpfx>xjtd_* label. */
// local
function xaAcrCfgAllJtblTargets(rawVec: unknown, i: unknown, nb: unknown, apfx: unknown, dpfx: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const lbls = nth(6n, al_at(rawVec, i));
    if ((al_truthy(xaAcrCfgLblsHasPfxP(lbls, apfx)) || al_truthy(xaAcrCfgLblsHasPfxP(lbls, dpfx)))) {
      return xaAcrCfgAllJtblTargets(rawVec, al_wrap((i + 1n)), nb, apfx, dpfx, cons(i, acc));
    } else {
      return xaAcrCfgAllJtblTargets(rawVec, al_wrap((i + 1n)), nb, apfx, dpfx, acc);
    }
  }
}

/** Append block ID dst to succs if not already present. */
// local
function xaAcrCfgAddSucc(dst: unknown, succs: unknown): unknown {
  if (al_truthy(xaAirVInListP(dst, succs))) {
    return succs;
  } else {
    return cons(dst, succs);
  }
}

/**
 * Walk newly prepended cmod .data entries (from cur down to stop-tail) and map each <tpfx>* label
 * to its list of target label strings for exact post-RA x86-64 jump-table CFG verification.
 */
export function xaAcrExtractJtblsPfx(cur: unknown, stopTail: unknown, tgts: unknown, acc: unknown, tpfx: unknown): unknown {
  if (((cur === null) || al_eq(cur, stopTail))) {
    return acc;
  } else {
    const it = head(cur);
    const op = ((pairp(it) && numberp(head(it))) ? head(it) : -1n);
    if (((op === 47n) && pairp(tail(it)) && stringp(nth(1n, it)))) {
      return xaAcrExtractJtblsPfx(tail(cur), stopTail, cons(nth(1n, it), tgts), acc, tpfx);
    } else if (((op === 0n) &&
      pairp(tail(it)) &&
      stringp(nth(1n, it)) &&
      al_truthy(xaAcrPStartsWithP(nth(1n, it), tpfx)))) {
      return xaAcrExtractJtblsPfx(tail(cur), stopTail, null, xaSbPut(nth(1n, it), tgts, acc), tpfx);
    } else {
      return xaAcrExtractJtblsPfx(tail(cur), stopTail, null, acc, tpfx);
    }
  }
}

/** Whole-program wrapper for `xa-acr-extract-jtbls-pfx` matching unprefixed `xjtbl_*` labels. */
export function xaAcrExtractJtbls(cur: unknown, stopTail: unknown, tgts: unknown, acc: unknown): unknown {
  return xaAcrExtractJtblsPfx(cur, stopTail, tgts, acc, "xjtbl_");
}

/** Resolve a table's target labels to unique blocks, including repeated default slots and aliases. */
// local
function xaAcrCfgResolveJtblTgts(tgts: unknown, lblMap: unknown, fnName: unknown, tlbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((tgts === null)) {
    return reverse(acc);
  } else {
    const bid = xaSbGetVal(head(tgts), lblMap);
    if ((bid === null)) {
      throw new Error(xaCat4("acr-cfg: jump table ", tlbl, " references unknown label in ", fnName));
    } else if (al_truthy(xaSbHasP(bid, seen))) {
      return xaAcrCfgResolveJtblTgts(tail(tgts), lblMap, fnName, tlbl, seen, acc);
    } else {
      return xaAcrCfgResolveJtblTgts(tail(tgts), lblMap, fnName, tlbl, xaSbPut(bid, true, seen), cons(bid, acc));
    }
  }
}

/** Resolve raw machine blocks into (list icnt-vec succs-vec ext-vec) representing the poll-free CFG. */
// local
function xaAcrCfgResolve(rawVec: unknown, i: unknown, nb: unknown, lblMap: unknown, jtblMap: unknown, fnName: unknown, apfx: unknown, dpfx: unknown, icAcc: unknown, scAcc: unknown, exAcc: unknown): unknown {
  if ((i >= nb)) {
    return [xaAirListToVec(reverse(icAcc)), xaAirListToVec(reverse(scAcc)), xaAirListToVec(reverse(exAcc))];
  } else {
    const rb = al_at(rawVec, i);
    const icnt = nth(1n, rb);
    const pollP = nth(2n, rb);
    const tkind = nth(3n, rb);
    const targ = nth(4n, rb);
    const fallP = nth(5n, rb);
    const nextBid = al_wrap((i + 1n));
    const s0 = (((!al_truthy(pollP)) && al_truthy(fallP) && (nextBid < nb)) ? [nextBid] : null);
    const res = (al_truthy(pollP) ? cons(null, null) : ((al_eq(tkind, sym("jmp")) || al_eq(tkind, sym("jcc"))) ? (() => {
      const hit = xaSbGet(targ, lblMap);
      if ((!(hit === null))) {
        return cons(xaAcrCfgAddSucc(tail(hit), s0), null);
      } else if (al_truthy(xaAcrCfgKnownTrapP(targ))) {
        return cons(s0, null);
      } else {
        return cons(s0, targ);
      }
    })() : (al_eq(tkind, sym("jtbl")) ? (() => {
      const jhit = ((jtblMap === null) ? null : xaSbGet(targ, jtblMap));
      if ((!(jhit === null))) {
        const tgts = xaAcrCfgResolveJtblTgts(tail(jhit), lblMap, fnName, al_str(targ), null, null);
        if ((tgts === null)) {
          throw new Error(("acr-cfg: empty jump table " + (al_str(targ) + (" in " + fnName))));
        } else {
          return cons(tgts, null);
        }
      } else if ((!(jtblMap === null))) {
        throw new Error(xaCat4("acr-cfg: jump table ", al_str(targ), " missing from .data metadata in ", fnName));
      } else {
        const loc = xaAcrCfgScanLocalJtbl(rawVec, nextBid, nb, apfx, dpfx, null);
        const tgts = ((!(loc === null)) ? loc : xaAcrCfgAllJtblTargets(rawVec, 0n, nb, apfx, dpfx, null));
        if ((tgts === null)) {
          throw new Error(("acr-cfg: switch jump table has no local xjta_/xjtd_ targets in " + fnName));
        } else {
          return cons(tgts, null);
        }
      }
    })() : (al_eq(tkind, sym("jmp-r")) ? cons(null, ("jmp-r:" + al_str(targ))) : cons(s0, null)))));
    return xaAcrCfgResolve(rawVec, al_wrap((i + 1n)), nb, lblMap, jtblMap, fnName, apfx, dpfx, cons(icnt, icAcc), cons(head(res), scAcc), cons(tail(res), exAcc));
  }
}

/** Mark every target in succs as having at least one incoming CFG edge. */
// local
function xaAcrCfgMarkSuccs(succs: unknown, hasIn: unknown): unknown {
  if ((succs === null)) {
    return hasIn;
  } else {
    return xaAcrCfgMarkSuccs(tail(succs), xaSbPut(head(succs), true, hasIn));
  }
}

/** Build set of blocks with at least one incoming edge (including fallthrough from poll blocks). */
// local
function xaAcrCfgCollectIndeg(rawVec: unknown, succsV: unknown, i: unknown, nb: unknown, hasIn: unknown): unknown {
  if ((i >= nb)) {
    return hasIn;
  } else {
    const rb = al_at(rawVec, i);
    const pollP = nth(2n, rb);
    const has1 = xaAcrCfgMarkSuccs(al_at(succsV, i), hasIn);
    const has2 = ((al_truthy(pollP) && (al_wrap((i + 1n)) < nb)) ? xaSbPut(al_wrap((i + 1n)), true, has1) : has1);
    return xaAcrCfgCollectIndeg(rawVec, succsV, al_wrap((i + 1n)), nb, has2);
  }
}

/**
 * True iff lbl is function-local: a number (the encoder resolves numeric labels only inside their own
 * function) or a ".L" string. Any other string label is global and can be entered from outside.
 */
// local
function xaAcrCfgLocalLblP(lbl: unknown): unknown {
  return (numberp(lbl) ? true : xaAcrPStartsWithP(lbl, ".L"));
}

/**
 * True iff a block's labels include a global entry label other than an <objpfx>xjta_/<objpfx>xjtd_ jump-table target,
 * which is entered only through a jtbl edge (enforced by xa-acr-cfg-check-jtbl-covered).
 */
// local
function xaAcrCfgLblsGlobalP(lbls: unknown, apfx: unknown, dpfx: unknown): unknown {
  if ((lbls === null)) {
    return null;
  } else if (((!al_truthy(xaAcrCfgLocalLblP(head(lbls)))) &&
    (!(al_truthy(xaAcrPStartsWithP(head(lbls), apfx)))) &&
    (!(al_truthy(xaAcrPStartsWithP(head(lbls), dpfx)))))) {
    return true;
  } else {
    return xaAcrCfgLblsGlobalP(tail(lbls), apfx, dpfx);
  }
}

/**
 * Add every string operand of one instruction to refs. A string always names a label; a number in a non-label
 * op is a register or an immediate that the encoder never resolves as a label.
 */
// local
function xaAcrCfgAddStrOperands(ops: unknown, refs: unknown): unknown {
  if ((ops === null)) {
    return refs;
  } else if (stringp(head(ops))) {
    return xaAcrCfgAddStrOperands(tail(ops), xaSbPut(head(ops), true, refs));
  } else {
    return xaAcrCfgAddStrOperands(tail(ops), refs);
  }
}

/**
 * Collect address-taken labels over every instruction, dead blocks included: the label operand of each non-branch
 * label op (call 9, lea/load/store-rip 15-17, quad-label 47) plus any string operand of other non-label ops. A
 * catch frame's handler lea makes its landing pad enterable by runtime unwind. Branch targets (ops 5-8) are CFG
 * edges, not entries, and label definitions (op 0) are not references.
 */
// local
function xaAcrCfgAddrRefs(xs: unknown, refs: unknown): unknown {
  if ((xs === null)) {
    return refs;
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    if (((op <= 0n) || (op === 5n) || (op === 6n) || (op === 7n) || (op === 8n))) {
      return xaAcrCfgAddrRefs(tail(xs), refs);
    } else if (((op === 15n) || (op === 16n))) {
      return xaAcrCfgAddrRefs(tail(xs), xaSbPut(nth(2n, ins), true, refs));
    } else if (((op === 9n) || (op === 17n) || (op === 47n))) {
      return xaAcrCfgAddrRefs(tail(xs), xaSbPut(nth(1n, ins), true, refs));
    } else {
      return xaAcrCfgAddrRefs(tail(xs), xaAcrCfgAddStrOperands(tail(ins), refs));
    }
  }
}

/** True iff any label in lbls is in the address-taken label set refs. */
// local
function xaAcrCfgLblsInRefsP(lbls: unknown, refs: unknown): unknown {
  if ((lbls === null)) {
    return null;
  } else if (al_truthy(xaSbHasP(head(lbls), refs))) {
    return true;
  } else {
    return xaAcrCfgLblsInRefsP(tail(lbls), refs);
  }
}

/**
 * Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
 * address-taken label, regardless of incoming edges. An edge from a dead block or a polled path never shields a
 * landing pad that runtime unwind enters directly. An unreferenced local label (dead code left behind by -O2
 * jump threading) never executes, so its block is not a root.
 */
// local
function xaAcrCfgCollectRoots(rawVec: unknown, i: unknown, nb: unknown, refs: unknown, apfx: unknown, dpfx: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const lbls = nth(6n, al_at(rawVec, i));
    if (((i === 0n) ||
      al_truthy(xaAcrCfgLblsGlobalP(lbls, apfx, dpfx)) ||
      al_truthy(xaAcrCfgLblsInRefsP(lbls, refs)))) {
      return xaAcrCfgCollectRoots(rawVec, al_wrap((i + 1n)), nb, refs, apfx, dpfx, cons(i, acc));
    } else {
      return xaAcrCfgCollectRoots(rawVec, al_wrap((i + 1n)), nb, refs, apfx, dpfx, acc);
    }
  }
}

/** Fail closed if any <objpfx>xjta_/<objpfx>xjtd_ jump-table target block was not claimed by at least one jtbl edge. */
// local
function xaAcrCfgCheckJtblCovered(rawVec: unknown, i: unknown, nb: unknown, hasIn: unknown, fnName: unknown, apfx: unknown, dpfx: unknown): unknown {
  if ((i >= nb)) {
    return true;
  } else {
    const lbls = nth(6n, al_at(rawVec, i));
    if (((al_truthy(xaAcrCfgLblsHasPfxP(lbls, apfx)) || al_truthy(xaAcrCfgLblsHasPfxP(lbls, dpfx))) &&
      (!(al_truthy(xaSbHasP(i, hasIn)))))) {
      throw new Error(xaCat4("acr-cfg: unclaimed jump-table target in ", fnName, " at block ", al_str(i)));
    } else {
      return xaAcrCfgCheckJtblCovered(rawVec, al_wrap((i + 1n)), nb, hasIn, fnName, apfx, dpfx);
    }
  }
}

/** Iterative reachability from root blocks over the poll-free CFG; fail closed on any external tail-jump. */
// local
function xaAcrCfgCheckEntryTail(stk: unknown, seen: unknown, succsV: unknown, extV: unknown, fnName: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const u = head(stk);
    const rest = tail(stk);
    if (al_truthy(xaSbHasP(u, seen))) {
      return xaAcrCfgCheckEntryTail(rest, seen, succsV, extV, fnName);
    } else {
      const ext = al_at(extV, u);
      if ((!(ext === null))) {
        throw new Error(xaCat4("acr-cfg: unpolled external tail-jump in ", fnName, " -> ", ext));
      } else {
        return xaAcrCfgCheckEntryTail(xaAppendFast(al_at(succsV, u), rest), xaSbPut(u, true, seen), succsV, extV, fnName);
      }
    }
  }
}

/**
 * Reject a poll-free cycle and compute longest paths in one DFS. A node absent from state is
 * unvisited, -1 is on the current DFS stack, and a nonnegative entry is its finished path length.
 */
// local
function xaAcrCfgDfsPaths(stk: unknown, state: unknown, mx: unknown, icntV: unknown, succsV: unknown, fnName: unknown, prefix: unknown): unknown {
  if ((stk === null)) {
    return cons(state, mx);
  } else {
    const top = head(stk);
    const u = head(top);
    const best = nth(1n, top);
    const rem = tail(tail(top));
    const rest = tail(stk);
    if ((rem === null)) {
      const du = al_wrap((al_at(icntV, u) + best));
      const parent = ((rest === null) ? null : head(rest));
      const next = (
        ((!(parent === null)) && (du > nth(1n, parent)))
          ? cons(cons(head(parent), cons(du, tail(tail(parent)))), tail(rest))
          : rest
      );
      return xaAcrCfgDfsPaths(next, xaSbPut(u, du, state), ((du > mx) ? du : mx), icntV, succsV, fnName, prefix);
    } else {
      const v = head(rem);
      const dv = xaSbGetVal(v, state);
      if ((dv === null)) {
        return xaAcrCfgDfsPaths(cons(cons(v, cons(0n, al_at(succsV, v))), cons(cons(u, cons(best, tail(rem))), rest)), xaSbPut(v, -1n, state), mx, icntV, succsV, fnName, prefix);
      } else if ((dv === -1n)) {
        throw new Error(xaCat4(prefix, fnName, " at block ", al_str(v)));
      } else {
        return xaAcrCfgDfsPaths(cons(cons(u, cons(((dv > best) ? dv : best), tail(rem))), rest), state, mx, icntV, succsV, fnName, prefix);
      }
    }
  }
}

/** Verify every block, not just entry-reachable blocks, and return the longest poll-free path. */
export function xaAcrCfgAllPaths(b: unknown, nb: unknown, state: unknown, mx: unknown, icntV: unknown, succsV: unknown, fnName: unknown, prefix: unknown): unknown {
  if ((b >= nb)) {
    return mx;
  } else if (al_truthy(xaSbHasP(b, state))) {
    return xaAcrCfgAllPaths(al_wrap((b + 1n)), nb, state, mx, icntV, succsV, fnName, prefix);
  } else {
    const r = xaAcrCfgDfsPaths([cons(b, cons(0n, al_at(succsV, b)))], xaSbPut(b, -1n, state), mx, icntV, succsV, fnName, prefix);
    return xaAcrCfgAllPaths(al_wrap((b + 1n)), nb, head(r), tail(r), icntV, succsV, fnName, prefix);
  }
}

/**
 * Verify post-RA numeric IR from the peepholer with an explicit unit label prefix (`""` for whole-program builds,
 * `objid` for XAO units) so `<objpfx>xjtbl_*` / `<objpfx>xjta_*` / `<objpfx>xjtd_*` switch tables verify fail-closed.
 */
export function xaAcrVerifyPostRaCfgNormPfx(fnName: unknown, insts: unknown, jtblMap: unknown, r15P: unknown, pfx: unknown): unknown {
  const insts_2 = insts;
  if ((insts_2 === null)) {
    throw new Error(("acr-cfg: empty IR for " + fnName));
  } else {
    const tpfx = (pfx + "xjtbl_");
    const apfx = (pfx + "xjta_");
    const dpfx = (pfx + "xjtd_");
    const addrRefs = xaAcrCfgAddrRefs(insts_2, new Map());
    const coldMap = xaAcrCfgScanColdStubs(insts_2, addrRefs, new Map());
    const decB = (al_truthy(r15P) ? xaAcrInlineDecBytesR15() : xaAcrInlineDecBytesGs());
    const sr = xaAcrCfgSplit(insts_2, 0n, 0n, null, null, new Map(), null, coldMap, decB, tpfx);
    const rawBlks = head(sr);
    const lblMap = tail(sr);
    const rawVec = xaAirListToVec(rawBlks);
    const nb = al_len(rawVec);
    if ((nb <= 0n)) {
      throw new Error(("acr-cfg: no machine blocks for " + fnName));
    } else {
      const rr = xaAcrCfgResolve(rawVec, 0n, nb, lblMap, jtblMap, fnName, apfx, dpfx, null, null, null);
      const icntV = nth(0n, rr);
      const succsV = nth(1n, rr);
      const extV = nth(2n, rr);
      const hasIn = xaAcrCfgCollectIndeg(rawVec, succsV, 0n, nb, new Map());
      const _jcov = xaAcrCfgCheckJtblCovered(rawVec, 0n, nb, hasIn, fnName, apfx, dpfx);
      const roots = xaAcrCfgCollectRoots(rawVec, 0n, nb, addrRefs, apfx, dpfx, null);
      const _e = xaAcrCfgCheckEntryTail(roots, new Map(), succsV, extV, fnName);
      const mx = xaAcrCfgAllPaths(0n, nb, null, 0n, icntV, succsV, fnName, "acr-cfg: poll-free cycle detected in ");
      if ((mx > 100000n)) {
        throw new Error(xaCat4("acr-cfg: straight-line non-poll bound exceeded in ", fnName, " max=", al_str(mx)));
      } else {
        return cons(true, mx);
      }
    }
  }
}

/**
 * Verify post-RA numeric IR from the peepholer, which has already normalized every opcode.
 * r15-p selects the sole accepted inline decrement encoding (nil = GS-mode ELF, truthy = tc-r15 Android obj).
 * An exact .data jump-table map, when supplied, still controls all indirect-switch edges.
 */
export function xaAcrVerifyPostRaCfgNorm(fnName: unknown, insts: unknown, jtblMap: unknown, r15P: unknown): unknown {
  return xaAcrVerifyPostRaCfgNormPfx(fnName, insts, jtblMap, r15P, "");
}

/** Normalize symbolic and mixed-opcode fixtures before using the numeric verifier (defaults to GS mode). */
export function xaAcrVerifyPostRaCfgOpts(fnName: unknown, irList: unknown, jtblMap: unknown): unknown {
  return xaAcrVerifyPostRaCfgNorm(fnName, xaNormInsts(irList), jtblMap, null);
}

/** Verify post-RA x86-64 machine CFG of one user function using fallback jump-table target discovery. */
export function xaAcrVerifyPostRaCfg(fnName: unknown, irList: unknown): unknown {
  return xaAcrVerifyPostRaCfgOpts(fnName, irList, null);
}

