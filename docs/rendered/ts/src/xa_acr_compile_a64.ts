// [Alien pure view (ts) | 70 fns, 0 structs | 14 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Compare AArch64 labels in place, as on x86-64. */
// local
function xaAcrA64StartsWithP(s: unknown, pfx: unknown): unknown {
  return (stringp(s) ? stringEqAt(s, 0n, pfx) : null);
}

/** Verify lowered SSA argument types match the exact expected native ABI parameter types. */
// local
function xaAcrA64AsmArgsMatch(args: unknown, types: unknown, table: unknown): unknown {
  if ((args === null)) {
    return al_bool((types === null));
  } else if ((types === null)) {
    return null;
  } else if (al_equal(xaAirVOpType(head(args), table), head(types))) {
    return xaAcrA64AsmArgsMatch(tail(args), tail(types), table);
  } else {
    return null;
  }
}

/** Check a lowered call or tailcall against the indexed handwritten ASM root signature map. */
// local
function xaAcrA64AsmSigOk(args: unknown, rets: unknown, table: unknown, rootsM: unknown): unknown {
  const root = xaSbGetVal(xaAirVCalleeName(args), rootsM);
  return (
    (root === null)
      ? true
      : (al_equal(nth(2n, root), rets) ? xaAcrA64AsmArgsMatch(tail(args), nth(1n, root), table) : null)
  );
}

/** Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch. */
// local
function xaAcrA64CheckAsmInsts(is: unknown, i: unknown, n: unknown, table: unknown, rootsM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = xaAirVInstAt(is, i);
    const op = xaAirInstOp(ins);
    if ((al_truthy(xaAirVAnyCallOpP(op)) &&
      (!(al_truthy(xaAcrA64AsmSigOk(xaAirInstArgs(ins), xaAcrParamTypes(xaAirInstDsts(ins), null), table, rootsM)))))) {
      throw new Error(("acr-compile-a64: ASM call signature mismatch: " + xaAirVCalleeName(xaAirInstArgs(ins))));
    } else {
      return xaAcrA64CheckAsmInsts(is, al_wrap((i + 1n)), n, table, rootsM);
    }
  }
}

/** Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures. */
// local
function xaAcrA64CheckAsmBlocks(bs: unknown, i: unknown, n: unknown, table: unknown, rets: unknown, rootsM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const b = xaAirVBlkAt(bs, i);
    const is = xaAirBlkInsts(b);
    const term = xaAirBlkTerm(b);
    const op = xaAirTermOp(term);
    xaAcrA64CheckAsmInsts(is, 0n, xaAirVNinsts(is), table, rootsM);
    if (((al_equal(op, "tailcall.rt") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) &&
      (!(al_truthy(xaAcrA64AsmSigOk(xaAirTermArgs(term), rets, table, rootsM)))))) {
      throw new Error(("acr-compile-a64: ASM tailcall signature mismatch: " + xaAirVCalleeName(xaAirTermArgs(term))));
    } else {
      return xaAcrA64CheckAsmBlocks(bs, al_wrap((i + 1n)), n, table, rets, rootsM);
    }
  }
}

/** Walk every lowered optional runtime routine against the indexed handwritten ASM root map. */
// local
function xaAcrA64CheckAsmCallsM(fs: unknown, rootsM: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else {
    const f = head(fs);
    const bs = xaAirFnBlocks(f);
    xaAcrA64CheckAsmBlocks(bs, 0n, xaAirVNblks(bs), xaAirFnValtbl(f), xaAirFnRets(f), rootsM);
    return xaAcrA64CheckAsmCallsM(tail(fs), rootsM);
  }
}

/** Check every lowered optional runtime routine against declared handwritten ASM root signatures. */
// local
function xaAcrA64CheckAsmCalls(fs: unknown, roots: unknown): unknown {
  return xaAcrA64CheckAsmCallsM(fs, xaAcrIndexAsmRoots(roots, new Map()));
}

/**
 * Scan an AArch64 IR instruction list for all (lbl name) definitions, failing closed on duplicates
 * and returning normalized label-only placeholders ((label name) ...) for xa-acr-validate-manifest.
 */
// local
function xaAcrA64ScanAsmLbls(insts: unknown, seen: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return xaAcrOk(reverse(acc));
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_eq(op, sym("lbl"))) {
      const nm = nth(1n, ins);
      if ((!stringp(nm))) {
        return xaAcrErr("acr-compile-a64: non-string label in AArch64 ASM IR");
      } else if ((!(xaSbGet(nm, seen) === null))) {
        return xaAcrErr(("acr-compile-a64: duplicate AArch64 ASM label: " + nm));
      } else {
        return xaAcrA64ScanAsmLbls(tail(insts), xaSbPut(nm, true, seen), cons([0n, nm], acc));
      }
    } else {
      return xaAcrA64ScanAsmLbls(tail(insts), seen, acc);
    }
  }
}

/** Rewrite Linux svc 0 traps/stubs in xa-acr-a64-switch-runtime-ir to public libSystem calls for Apple targets (zero svc). */
// local
function xaAcrA64StripSvcApple(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if (al_equal(head(ir), [sym("lbl"), "rt_acr_madvise"])) {
    return xaAcrA64StripSvcApple(xaAcrA64SkipToRet(tail(ir)), xaRevPrepend(
      [
        [sym("lbl"), "rt_acr_madvise"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("movz"), 2n, 5n, 0n],
        [sym("bl"), "madvise"],
        [sym("sbfm"), 0n, 0n, 0n, 31n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ],
      acc
    ));
  } else if (al_equal(head(ir), [sym("lbl"), "rt_acr_sys_mremap"])) {
    return xaAcrA64StripSvcApple(xaAcrA64SkipToRet(tail(ir)), cons([sym("ret")], cons([sym("movn"), 0n, 21n, 0n], cons([sym("lbl"), "rt_acr_sys_mremap"], acc))));
  } else if ((al_equal(head(ir), [sym("movz"), 8n, 94n, 0n]) &&
    pairp(tail(ir)) &&
    al_equal(head(tail(ir)), [sym("svc"), 0n]))) {
    return xaAcrA64StripSvcApple(tail(tail(ir)), cons([sym("bl"), "_exit"], acc));
  } else {
    return xaAcrA64StripSvcApple(tail(ir), cons(head(ir), acc));
  }
}

/** Skip instructions up to and including the next (ret) instruction. */
// local
function xaAcrA64SkipToRet(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_equal(head(ir), [sym("ret")])) {
    return tail(ir);
  } else {
    return xaAcrA64SkipToRet(tail(ir));
  }
}

/**
 * Drop every `msr TPIDR_EL0` from AArch64 ACR ASM IR for Android: Bionic owns TPIDR_EL0 (its TLS, errno and
 * pthread_self), and the green-context switch only needs x28 to name the incoming TC.
 */
// local
function xaAcrA64StripTpidr(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if ((pairp(head(ir)) && al_eq(head(head(ir)), sym("msr-tpidr")))) {
    return xaAcrA64StripTpidr(tail(ir), acc);
  } else {
    return xaAcrA64StripTpidr(tail(ir), cons(head(ir), acc));
  }
}

/**
 * Build the combined AArch64 ACR runtime + dirty-I/O + optional Linux epoll reactor handwritten ASM IR.
 * Emits the raw Linux svc reactor stubs ONLY when td is nil or a Linux-kernel target (zero svc on Apple); Android keeps
 * the Linux epoll stubs (io_uring / epoll_pwait2 stubbed to -ENOSYS) but never writes TPIDR_EL0.
 */
// local
function xaAcrA64FullAsmIrFor(td: unknown): unknown {
  if (((!(td === null)) && al_truthy(xaTgtAndroidP(td)))) {
    return xaAcrA64StripTpidr(xaAppendFast(xaAcrA64SwitchRuntimeIr(), xaAcrReactorA64AsmIrAndroid()), null);
  } else if (((td === null) || al_truthy(xaTgtLinuxKernelP(td)))) {
    return xaAppendFast(xaAcrA64SwitchRuntimeIr(), xaAcrReactorA64AsmIr());
  } else {
    return xaAcrA64StripSvcApple(xaAcrA64SwitchRuntimeIr(), null);
  }
}

/** Build the default Linux AArch64 ACR handwritten ASM IR (context switch + Linux epoll svc stubs). */
// local
function xaAcrA64FullAsmIr(): unknown {
  return xaAcrA64FullAsmIrFor(null);
}

/** Build the validated AArch64 ACR runtime + dirty-I/O + reactor manifest for target descriptor td (nil = Linux). */
export function xaAcrA64ManifestFor(a64AsmIr: unknown, td: unknown): unknown {
  const chk = xaBeA64CheckIrOpts(a64AsmIr, null, 0n, true);
  if ((head(chk) === null)) {
    throw new Error(("acr-compile-a64: AArch64 ASM IR check failed: " + xaBeA64JoinErrs(tail(chk))));
  } else {
    const lsr = xaAcrA64ScanAsmLbls(a64AsmIr, new Map(), null);
    if ((!al_truthy(xaAcrOkP(lsr)))) {
      throw new Error(tail(lsr));
    } else {
      const linuxK = ((td === null) ? true : xaTgtLinuxKernelP(td));
      const asmRoots = (
        al_truthy(linuxK)
          ? xaAppendFast(xaAcrRtAsmRoots(), xaAcrReactorAsmRoots(null))
          : xaAcrRtAsmRoots()
      );
      return xaAcrMkManifest(
        "xa_acr_runtime_dio_reactor_par_a64",
        xaAppendFast(
          xaAcrRtForms(),
          xaAppendFast(
            xaAcrDioForms(),
            xaAppendFast(
              xaAcrReactorForms(),
              xaAppendFast(xaAcrReactorAppleFormsFor(td), xaAppendFast(xaAcrParForms(), xaAcrLibForms()))
            )
          )
        ),
        xaAppendFast(
          xaAcrRtExpectedSigs(),
          xaAppendFast(
            xaAcrDioExpectedSigs(),
            xaAppendFast(
              xaAcrReactorExpectedSigs(),
              xaAppendFast(
                xaAcrReactorAppleSigsFor(td),
                xaAppendFast(xaAcrParExpectedSigs(), xaAcrLibExpectedSigs())
              )
            )
          )
        ),
        null,
        tail(lsr),
        asmRoots,
        xaAppendFast(
          xaAcrRtDataIr(),
          xaAppendFast(
            xaAcrDioDataIr(),
            xaAppendFast(xaAcrReactorDataIr(), xaAppendFast(xaAcrParDataIr(), xaAcrUringDataIr()))
          )
        ),
        xaAppendFast(
          xaAcrRtDataLabels(),
          xaAppendFast(
            xaAcrDioDataLabels(),
            xaAppendFast(xaAcrReactorDataLabels(), xaAppendFast(xaAcrParDataLabels(), xaAcrUringDataLabels()))
          )
        ),
        xaAppendFast(
          xaAcrRtRelocTargets(),
          xaAppendFast(
            xaAcrDioRelocTargets(),
            xaAppendFast(xaAcrReactorRelocTargets(), xaAcrParRelocTargets())
          )
        )
      );
    }
  }
}

/** Build the validated AArch64 ACR runtime + dirty-I/O + epoll reactor manifest record for Linux AArch64. */
export function xaAcrA64Manifest(a64AsmIr: unknown): unknown {
  return xaAcrA64ManifestFor(a64AsmIr, null);
}

/** Return t iff external target label lbl is a known noreturn error trap or unwind/guard exit. */
// local
function xaAcrA64KnownTrapP(lbl: unknown): unknown {
  return (
    stringp(lbl)
      ? (
        (!(al_equal(lbl, "rt_err_i64_msg")))
          ? al_or(
            xaAcrA64StartsWithP(lbl, "rt_err_"),
            () => al_or(
              xaAcrA64StartsWithP(lbl, "rt_prim_oob"),
              () => al_or(
                xaAcrA64StartsWithP(lbl, "rt_tail_guard"),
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
 * Update jump-table register tracking state across one non-terminating AArch64 instruction,
 * matching xa-be-a64-emit-switch-jtbl (`adr-lbl r xjtbl_*` -> `ldr-rx r r idx 1` -> `br r`).
 */
// local
function xaAcrA64StepJtbl(op: unknown, ins: unknown, jst: unknown): unknown {
  if (al_eq(op, sym("adr-lbl"))) {
    const rd = nth(1n, ins);
    const lbl = nth(2n, ins);
    if ((stringp(lbl) && al_truthy(xaAcrA64StartsWithP(lbl, "xjtbl_")))) {
      return [sym("base"), rd, lbl];
    } else {
      return null;
    }
  } else if (al_eq(op, sym("ldr-rx"))) {
    const rd = nth(1n, ins);
    const rn = nth(2n, ins);
    if ((pairp(jst) && al_eq(nth(0n, jst), sym("base")) && (rn === nth(1n, jst)))) {
      return [sym("loaded"), rd, nth(2n, jst)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Construct a raw AArch64 machine basic block record:
 * (list bid icnt poll-p tkind targ fall-p lbls-rev).
 */
// local
function xaAcrA64MkRaw(bid: unknown, icnt: unknown, pollP: unknown, tkind: unknown, targ: unknown, fallP: unknown, lblsRev: unknown): unknown {
  return [bid, icnt, pollP, tkind, targ, fallP, lblsRev];
}

/** Record any address-taken label operand from one non-terminating AArch64 instruction into refs. */
// local
function xaAcrA64AddAddrRef(op: unknown, ins: unknown, refs: unknown): unknown {
  if ((al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add")) || al_eq(op, sym("adr-ldr-x")))) {
    return xaSbPut(nth(2n, ins), true, refs);
  } else if (al_eq(op, sym("adr-str-x"))) {
    return xaSbPut(nth(3n, ins), true, refs);
  } else if ((al_eq(op, sym("u64-lbl")) || al_eq(op, sym("addr")))) {
    return xaSbPut(nth(1n, ins), true, refs);
  } else {
    return refs;
  }
}

/**
 * Pre-scan AArch64 IR for exact cold poll stubs: (lbl .L...) (bl "rt_acr_poll_slow") (b|b-far resume-lbl).
 * Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
 */
// local
function xaAcrA64ScanColdStubs(xs: unknown, cm: unknown): unknown {
  if ((xs === null)) {
    return cm;
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    if ((pairp(ins) && al_eq(head(ins), sym("lbl")) && pairp(tail(ins)))) {
      const lbl = nth(1n, ins);
      if (al_truthy(xaSbHasP(lbl, cm))) {
        return xaAcrA64ScanColdStubs(rest, xaSbPut(lbl, sym("bad"), cm));
      } else if ((stringp(lbl) &&
        al_truthy(xaAcrA64StartsWithP(lbl, ".L")) &&
        pairp(rest) &&
        pairp(tail(rest)) &&
        al_equal(head(rest), [sym("bl"), "rt_acr_poll_slow"]) &&
        pairp(head(tail(rest))) &&
        (al_eq(head(head(tail(rest))), sym("b")) || al_eq(head(head(tail(rest))), sym("b-far"))) &&
        pairp(tail(head(tail(rest)))) &&
        al_truthy(xaAcrA64LocalLblP(nth(1n, head(tail(rest))))))) {
        return xaAcrA64ScanColdStubs(rest, xaSbPut(lbl, cons(sym("ok"), nth(1n, head(tail(rest)))), cm));
      } else {
        return xaAcrA64ScanColdStubs(rest, xaSbPut(lbl, sym("bad"), cm));
      }
    } else {
      return xaAcrA64ScanColdStubs(rest, cm);
    }
  }
}

/** Collect address-taken AArch64 label refs in one pre-pass so cold poll stubs cannot be address-taken. */
// local
function xaAcrA64ScanAddrRefs(xs: unknown, refs: unknown): unknown {
  if ((xs === null)) {
    return refs;
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    return xaAcrA64ScanAddrRefs(tail(xs), (al_eq(op, sym("bl")) ? xaSbPut(nth(1n, ins), true, refs) : xaAcrA64AddAddrRef(op, ins, refs)));
  }
}

/**
 * Match an exact verified AArch64 inline poll sequence starting at ins/rest:
 * (add-i12 16 28 30) (ldr-x 17 16 0) (subs-i 17 17 1) (str-x 17 16 0) (bcond|bcond-far "le" cold) (lbl resume)
 * where cold is not address-taken and resolves in cold-map to (ok . resume). Returns (cons resume tail) or nil.
 */
// local
function xaAcrA64MatchInlinePoll(ins: unknown, rest: unknown, coldMap: unknown, addrRefs: unknown): unknown {
  if ((al_equal(ins, [sym("add-i12"), 16n, 28n, 30n]) &&
    pairp(rest) &&
    al_equal(head(rest), [sym("ldr-x"), 17n, 16n, 0n]))) {
    const r1 = tail(rest);
    if ((pairp(r1) &&
      al_equal(head(r1), [sym("subs-i"), 17n, 17n, 1n]) &&
      pairp(tail(r1)) &&
      al_equal(head(tail(r1)), [sym("str-x"), 17n, 16n, 0n]))) {
      const r2 = tail(tail(r1));
      if ((pairp(r2) && pairp(tail(r2)))) {
        const bi = head(r2);
        const li = head(tail(r2));
        if ((pairp(bi) &&
          (al_eq(head(bi), sym("bcond")) || al_eq(head(bi), sym("bcond-far"))) &&
          pairp(tail(bi)) &&
          al_equal(nth(1n, bi), "le") &&
          pairp(tail(tail(bi))) &&
          pairp(li) &&
          al_eq(head(li), sym("lbl")) &&
          pairp(tail(li)))) {
          const coldLbl = nth(2n, bi);
          const resLbl = nth(1n, li);
          const st = xaSbGetVal(coldLbl, coldMap);
          if (((!(al_truthy(xaSbHasP(coldLbl, addrRefs)))) &&
            pairp(st) &&
            al_eq(head(st), sym("ok")) &&
            al_equal(tail(st), resLbl))) {
            return cons(resLbl, tail(tail(r2)));
          } else {
            return null;
          }
        } else {
          return null;
        }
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
 * Partition compiled AArch64 IR into machine basic blocks while simultaneously collecting address-taken
 * label refs in one pass, splitting immediately after every `(bl "rt_acr_poll")` or verified inline poll.
 */
// local
function xaAcrA64CfgSplit(xs: unknown, bid: unknown, icnt: unknown, jst: unknown, lblsRev: unknown, lblMap: unknown, rawAcc: unknown, refs: unknown, coldMap: unknown, addrRefs: unknown): unknown {
  if ((xs === null)) {
    if (((icnt > 0n) || (!(lblsRev === null)))) {
      return [
        reverse(cons(xaAcrA64MkRaw(bid, icnt, null, sym("none"), null, null, lblsRev), rawAcc)),
        lblMap,
        refs
      ];
    } else {
      return [reverse(rawAcc), lblMap, refs];
    }
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = (pairp(ins) ? head(ins) : null);
    const inHit = (al_eq(op, sym("add-i12")) ? xaAcrA64MatchInlinePoll(ins, rest, coldMap, addrRefs) : null);
    if ((!(inHit === null))) {
      const blk = xaAcrA64MkRaw(bid, al_wrap((icnt + 5n)), true, sym("poll"), null, null, lblsRev);
      const nbid = al_wrap((bid + 1n));
      const resLbl = head(inHit);
      return xaAcrA64CfgSplit(tail(inHit), nbid, 0n, null, [resLbl], xaSbPut(resLbl, nbid, lblMap), cons(blk, rawAcc), refs, coldMap, addrRefs);
    } else if (al_eq(op, sym("lbl"))) {
      const lbl = nth(1n, ins);
      if ((icnt > 0n)) {
        const blk = xaAcrA64MkRaw(bid, icnt, null, sym("fall"), null, true, lblsRev);
        const nbid = al_wrap((bid + 1n));
        return xaAcrA64CfgSplit(rest, nbid, 0n, null, [lbl], xaSbPut(lbl, nbid, lblMap), cons(blk, rawAcc), refs, coldMap, addrRefs);
      } else {
        return xaAcrA64CfgSplit(rest, bid, 0n, null, cons(lbl, lblsRev), xaSbPut(lbl, bid, lblMap), rawAcc, refs, coldMap, addrRefs);
      }
    } else if (al_eq(op, sym("bl"))) {
      const tgt = nth(1n, ins);
      const nic = al_wrap((icnt + 1n));
      const refs1 = xaSbPut(nth(1n, ins), true, refs);
      if (al_equal(tgt, "rt_acr_poll")) {
        const blk = xaAcrA64MkRaw(bid, nic, true, sym("poll"), null, null, lblsRev);
        return xaAcrA64CfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), refs1, coldMap, addrRefs);
      } else if (al_truthy(xaAcrA64KnownTrapP(tgt))) {
        const hasBrk = (pairp(rest) && (pairp(head(rest)) && al_eq(head(head(rest)), sym("brk"))));
        const rest1 = (al_truthy(hasBrk) ? tail(rest) : rest);
        const nic1 = (al_truthy(hasBrk) ? al_wrap((nic + 1n)) : nic);
        const blk = xaAcrA64MkRaw(bid, nic1, null, sym("trap"), tgt, null, lblsRev);
        return xaAcrA64CfgSplit(rest1, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), refs1, coldMap, addrRefs);
      } else {
        return xaAcrA64CfgSplit(rest, bid, nic, null, lblsRev, lblMap, rawAcc, refs1, coldMap, addrRefs);
      }
    } else if ((al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")))) {
      const blk = xaAcrA64MkRaw(bid, al_wrap((icnt + 1n)), null, sym("jcc"), nth(2n, ins), true, lblsRev);
      return xaAcrA64CfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), refs, coldMap, addrRefs);
    } else if ((al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")))) {
      const blk = xaAcrA64MkRaw(bid, al_wrap((icnt + 1n)), null, sym("jcc"), nth(3n, ins), true, lblsRev);
      return xaAcrA64CfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), refs, coldMap, addrRefs);
    } else if ((al_eq(op, sym("b")) || al_eq(op, sym("b-far")))) {
      const blk = xaAcrA64MkRaw(bid, al_wrap((icnt + 1n)), null, sym("jmp"), nth(1n, ins), null, lblsRev);
      return xaAcrA64CfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), refs, coldMap, addrRefs);
    } else if (al_eq(op, sym("ret"))) {
      const blk = xaAcrA64MkRaw(bid, al_wrap((icnt + 1n)), null, sym("ret"), null, null, lblsRev);
      return xaAcrA64CfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), refs, coldMap, addrRefs);
    } else if (al_eq(op, sym("brk"))) {
      const blk = xaAcrA64MkRaw(bid, al_wrap((icnt + 1n)), null, sym("trap"), "brk", null, lblsRev);
      return xaAcrA64CfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), refs, coldMap, addrRefs);
    } else if (al_eq(op, sym("br"))) {
      const r = nth(1n, ins);
      const isJtbl = (pairp(jst) && (al_eq(nth(0n, jst), sym("loaded")) && al_bool((nth(1n, jst) === r))));
      const blk = xaAcrA64MkRaw(bid, al_wrap((icnt + 1n)), null, (al_truthy(isJtbl) ? sym("jtbl") : sym("br-ind")), (al_truthy(isJtbl) ? nth(2n, jst) : r), null, lblsRev);
      return xaAcrA64CfgSplit(rest, al_wrap((bid + 1n)), 0n, null, null, lblMap, cons(blk, rawAcc), refs, coldMap, addrRefs);
    } else {
      return xaAcrA64CfgSplit(rest, bid, al_wrap((icnt + 1n)), xaAcrA64StepJtbl(op, ins, jst), lblsRev, lblMap, rawAcc, xaAcrA64AddAddrRef(op, ins, refs), coldMap, addrRefs);
    }
  }
}

/** True iff any label in lbls starts with prefix pfx. */
// local
function xaAcrA64LblsHasPfxP(lbls: unknown, pfx: unknown): unknown {
  if ((lbls === null)) {
    return null;
  } else if (al_truthy(xaAcrA64StartsWithP(head(lbls), pfx))) {
    return true;
  } else {
    return xaAcrA64LblsHasPfxP(tail(lbls), pfx);
  }
}

/** Fallback scanner for jump-table trampoline blocks (xjta_* .. xjtd_*) immediately after a br block. */
// local
function xaAcrA64ScanLocalJtbl(rawVec: unknown, i: unknown, nb: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const lbls = nth(6n, al_at(rawVec, i));
    if (al_truthy(xaAcrA64LblsHasPfxP(lbls, "xjta_"))) {
      return xaAcrA64ScanLocalJtbl(rawVec, al_wrap((i + 1n)), nb, cons(i, acc));
    } else if (al_truthy(xaAcrA64LblsHasPfxP(lbls, "xjtd_"))) {
      return reverse(cons(i, acc));
    } else {
      return reverse(acc);
    }
  }
}

/** Fallback scanner collecting all block IDs carrying any xjta_* or xjtd_* label in the function. */
// local
function xaAcrA64AllJtblTargets(rawVec: unknown, i: unknown, nb: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const lbls = nth(6n, al_at(rawVec, i));
    if ((al_truthy(xaAcrA64LblsHasPfxP(lbls, "xjta_")) || al_truthy(xaAcrA64LblsHasPfxP(lbls, "xjtd_")))) {
      return xaAcrA64AllJtblTargets(rawVec, al_wrap((i + 1n)), nb, cons(i, acc));
    } else {
      return xaAcrA64AllJtblTargets(rawVec, al_wrap((i + 1n)), nb, acc);
    }
  }
}

/** Append block ID dst to succs if not already present. */
// local
function xaAcrA64AddSucc(dst: unknown, succs: unknown): unknown {
  if (al_truthy(xaAirVInListP(dst, succs))) {
    return succs;
  } else {
    return cons(dst, succs);
  }
}

/** Resolve local jump-table targets with one membership lookup per slot, keeping AArch64's edge order. */
// local
function xaAcrA64ResolveJtblLbls(lbls: unknown, lblMap: unknown, fnName: unknown, seen: unknown, acc: unknown): unknown {
  if ((lbls === null)) {
    return acc;
  } else {
    const l = head(lbls);
    const bid = xaSbGetVal(l, lblMap);
    if ((bid === null)) {
      throw new Error(xaCat4("acr-cfg-a64: jump table target not local in ", fnName, ": ", al_str(l)));
    } else if (al_truthy(xaSbHasP(bid, seen))) {
      return xaAcrA64ResolveJtblLbls(tail(lbls), lblMap, fnName, seen, acc);
    } else {
      return xaAcrA64ResolveJtblLbls(tail(lbls), lblMap, fnName, xaSbPut(bid, true, seen), cons(bid, acc));
    }
  }
}

/** Resolve raw AArch64 machine blocks into (list icnt-vec succs-vec ext-vec) for the poll-free CFG. */
// local
function xaAcrA64CfgResolve(rawVec: unknown, i: unknown, nb: unknown, lblMap: unknown, jtblMap: unknown, fnName: unknown, icAcc: unknown, scAcc: unknown, exAcc: unknown): unknown {
  if ((i >= nb)) {
    return [xaAirListToVec(reverse(icAcc)), xaAirListToVec(reverse(scAcc)), xaAirListToVec(reverse(exAcc))];
  } else {
    const rb = al_at(rawVec, i);
    const icnt = nth(1n, rb);
    const pollP = nth(2n, rb);
    const tkind = nth(3n, rb);
    const targ = nth(4n, rb);
    const fallP = nth(5n, rb);
    const succs0 = ((al_truthy(fallP) && (al_wrap((i + 1n)) < nb)) ? [al_wrap((i + 1n))] : null);
    const res = (al_truthy(pollP) ? cons(null, null) : ((al_eq(tkind, sym("ret")) || al_eq(tkind, sym("trap")) || al_eq(tkind, sym("none"))) ? cons(null, null) : (al_eq(tkind, sym("fall")) ? cons(succs0, null) : (al_eq(tkind, sym("jcc")) ? (() => {
      const hit = xaSbGet(targ, lblMap);
      if ((!(hit === null))) {
        return cons(xaAcrA64AddSucc(tail(hit), succs0), null);
      } else if (al_truthy(xaAcrA64KnownTrapP(targ))) {
        return cons(succs0, null);
      } else {
        throw new Error(xaCat4("acr-cfg-a64: unresolved cond branch in ", fnName, " -> ", al_str(targ)));
      }
    })() : (al_eq(tkind, sym("jmp")) ? (() => {
      const hit = xaSbGet(targ, lblMap);
      if ((!(hit === null))) {
        return cons([tail(hit)], null);
      } else if (al_truthy(xaAcrA64KnownTrapP(targ))) {
        return cons(null, null);
      } else {
        return cons(null, targ);
      }
    })() : (al_eq(tkind, sym("jtbl")) ? (() => {
      const jhit = ((jtblMap === null) ? null : xaSbGet(targ, jtblMap));
      if ((!(jhit === null))) {
        const ts = xaAcrA64ResolveJtblLbls(tail(jhit), lblMap, fnName, null, null);
        if ((ts === null)) {
          throw new Error(("acr-cfg-a64: empty jump table in " + fnName));
        } else {
          return cons(ts, null);
        }
      } else if ((!(jtblMap === null))) {
        throw new Error(xaCat4("acr-cfg-a64: jump table ", al_str(targ), " missing from .data metadata in ", fnName));
      } else {
        const t1 = xaAcrA64ScanLocalJtbl(rawVec, al_wrap((i + 1n)), nb, null);
        const ts = ((t1 === null) ? xaAcrA64AllJtblTargets(rawVec, 0n, nb, null) : t1);
        if ((ts === null)) {
          throw new Error(("acr-cfg-a64: unresolved jump table in " + fnName));
        } else {
          return cons(ts, null);
        }
      }
    })() : (al_eq(tkind, sym("br-ind")) ? cons(null, "indirect:br") : (() => { throw new Error(("acr-cfg-a64: unexpected terminator in " + fnName)); })())))))));
    return xaAcrA64CfgResolve(rawVec, al_wrap((i + 1n)), nb, lblMap, jtblMap, fnName, cons(icnt, icAcc), cons(head(res), scAcc), cons(tail(res), exAcc));
  }
}

/**
 * True iff an AArch64 label is function-local: a number or a ".L" string (as xa-be-a64-peep-local-lbl-p);
 * any other string label is global and can be entered from outside the function.
 */
// local
function xaAcrA64LocalLblP(lbl: unknown): unknown {
  return (numberp(lbl) ? true : xaAcrA64StartsWithP(lbl, ".L"));
}

/**
 * True iff a block's labels include a global entry label other than a jump-table target (xjta_/xjtd_ trampolines and
 * xjtb_ direct targets), which is entered only through a jtbl edge.
 */
// local
function xaAcrA64LblsGlobalP(lbls: unknown): unknown {
  if ((lbls === null)) {
    return null;
  } else if (((!al_truthy(xaAcrA64LocalLblP(head(lbls)))) &&
    (!(al_truthy(xaAcrA64StartsWithP(head(lbls), "xjta_")))) &&
    (!(al_truthy(xaAcrA64StartsWithP(head(lbls), "xjtd_")))) &&
    (!(al_truthy(xaAcrA64StartsWithP(head(lbls), "xjtb_")))))) {
    return true;
  } else {
    return xaAcrA64LblsGlobalP(tail(lbls));
  }
}

/** True iff any label in lbls is in the address-taken label set refs. */
// local
function xaAcrA64LblsInRefsP(lbls: unknown, refs: unknown): unknown {
  if ((lbls === null)) {
    return null;
  } else if (al_truthy(xaSbHasP(head(lbls), refs))) {
    return true;
  } else {
    return xaAcrA64LblsInRefsP(tail(lbls), refs);
  }
}

/**
 * Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
 * address-taken label, regardless of incoming edges (an edge from a dead block or a polled path never shields a
 * landing pad that runtime unwind enters directly). An unreferenced local label never executes: not a root.
 */
// local
function xaAcrA64CollectRoots(rawVec: unknown, i: unknown, nb: unknown, refs: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const lbls = nth(6n, al_at(rawVec, i));
    if (((i === 0n) ||
      al_truthy(xaAcrA64LblsGlobalP(lbls)) ||
      al_truthy(xaAcrA64LblsInRefsP(lbls, refs)))) {
      return xaAcrA64CollectRoots(rawVec, al_wrap((i + 1n)), nb, refs, cons(i, acc));
    } else {
      return xaAcrA64CollectRoots(rawVec, al_wrap((i + 1n)), nb, refs, acc);
    }
  }
}

/** Reject any path from an entry root to an external tail-jump without an intervening rt_acr_poll. */
// local
function xaAcrA64CheckEntryTail(stk: unknown, seen: unknown, succsV: unknown, extV: unknown, fnName: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const u = head(stk);
    const rest = tail(stk);
    if (al_truthy(xaSbHasP(u, seen))) {
      return xaAcrA64CheckEntryTail(rest, seen, succsV, extV, fnName);
    } else {
      const ext = al_at(extV, u);
      if ((!(ext === null))) {
        throw new Error(xaCat4("acr-cfg-a64: unpolled external tail-jump in ", fnName, " -> ", al_str(ext)));
      } else {
        return xaAcrA64CheckEntryTail(xaAppendFast(al_at(succsV, u), rest), xaSbPut(u, true, seen), succsV, extV, fnName);
      }
    }
  }
}

/**
 * Verify post-RA AArch64 machine CFG of one user function using optional jump-table map jtbl-map:
 * reject any poll-free cycle or unpolled external tail-jump, returning (cons t max-nonpoll-insts).
 */
export function xaAcrVerifyPostRaCfgA64Opts(fnName: unknown, irList: unknown, jtblMap: unknown): unknown {
  if ((irList === null)) {
    throw new Error(("acr-cfg-a64: empty IR for " + fnName));
  } else {
    const coldMap = xaAcrA64ScanColdStubs(irList, new Map());
    const addrRefs0 = xaAcrA64ScanAddrRefs(irList, new Map());
    const sr = xaAcrA64CfgSplit(irList, 0n, 0n, null, null, new Map(), null, new Map(), coldMap, addrRefs0);
    const rawBlks = nth(0n, sr);
    const lblMap = nth(1n, sr);
    const addrRefs = nth(2n, sr);
    const rawVec = xaAirListToVec(rawBlks);
    const nb = al_len(rawVec);
    if ((nb <= 0n)) {
      throw new Error(("acr-cfg-a64: no machine blocks for " + fnName));
    } else {
      const rr = xaAcrA64CfgResolve(rawVec, 0n, nb, lblMap, jtblMap, fnName, null, null, null);
      const icntV = nth(0n, rr);
      const succsV = nth(1n, rr);
      const extV = nth(2n, rr);
      const roots = xaAcrA64CollectRoots(rawVec, 0n, nb, addrRefs, null);
      const _e = xaAcrA64CheckEntryTail(roots, new Map(), succsV, extV, fnName);
      const mx = xaAcrCfgAllPaths(
        0n,
        nb,
        null,
        0n,
        icntV,
        succsV,
        fnName,
        "acr-cfg-a64: poll-free cycle detected in "
      );
      if ((mx > 100000n)) {
        throw new Error(xaCat4("acr-cfg-a64: straight-line non-poll bound exceeded in ", fnName, " max=", al_str(mx)));
      } else {
        return cons(true, mx);
      }
    }
  }
}

/** Verify post-RA AArch64 machine CFG of one user function without an external jump-table map. */
export function xaAcrVerifyPostRaCfgA64(fnName: unknown, irList: unknown): unknown {
  return xaAcrVerifyPostRaCfgA64Opts(fnName, irList, null);
}

/** Returns t when v is an exact integer (not an f64 float, NaN, or non-number). */
// local
function xaAcrA64IntP(v: unknown): unknown {
  return (numberp(v) && al_bool((!f64p(v))));
}

/**
 * Conservative upper bound on the stack bytes one compiled AArch64 function claims below its entry sp:
 * stp-pre to sp, sub-i/sub-i12 from sp. Fails closed on unresolvable SP decrements (sub-ext/sub-r/subs-*)
 * or malformed/non-integer/out-of-range immediates or >1 GiB frame accumulation so no entry can bypass the guard page.
 */
// local
function xaAcrA64UserFrameBytes(irList: unknown, acc: unknown): unknown {
  if ((irList === null)) {
    return acc;
  } else {
    const ins = head(irList);
    const op = (pairp(ins) ? head(ins) : null);
    const add = ((al_eq(op, sym("stp-pre")) && al_equal(nth(3n, ins), 31n)) ? (() => {
      const imm = nth(4n, ins);
      if (((!al_truthy(xaAcrA64IntP(imm))) || (imm < -64n) || (imm > 63n))) {
        throw new Error("acr-compile-a64: malformed stp-pre sp immediate");
      } else if ((imm < 0n)) {
        return ((0n - imm) * 8n);
      } else {
        return 0n;
      }
    })() : ((al_eq(op, sym("sub-i")) && al_equal(nth(1n, ins), 31n)) ? (() => {
      const imm = nth(3n, ins);
      if (((!(al_equal(nth(2n, ins), 31n))) ||
        (!al_truthy(xaAcrA64IntP(imm))) ||
        (imm < 0n) ||
        (imm > 4095n))) {
        throw new Error("acr-compile-a64: malformed sub-i sp immediate");
      } else {
        return imm;
      }
    })() : ((al_eq(op, sym("sub-i12")) && al_equal(nth(1n, ins), 31n)) ? (() => {
      const pg = nth(3n, ins);
      if (((!(al_equal(nth(2n, ins), 31n))) ||
        (!al_truthy(xaAcrA64IntP(pg))) ||
        (pg < 0n) ||
        (pg > 4095n))) {
        throw new Error("acr-compile-a64: malformed sub-i12 sp immediate");
      } else {
        return (pg * 4096n);
      }
    })() : (((al_eq(op, sym("sub-ext")) ||
        al_eq(op, sym("add-ext")) ||
        al_eq(op, sym("sub-r")) ||
        al_eq(op, sym("subs-i")) ||
        al_eq(op, sym("subs-i12"))) &&
      al_equal(nth(1n, ins), 31n)) ? (() => { throw new Error(("acr-compile-a64: unresolvable dynamic sp update: " + al_str(op))); })() : 0n))));
    const next = (acc + add);
    if ((next > 1073741824n)) {
      throw new Error("acr-compile-a64: frame stack claim exceeds 1 GiB limit");
    } else {
      return xaAcrA64UserFrameBytes(tail(irList), next);
    }
  }
}

/** Larger of the running maximum frame claim mf and the claim of one compiled AArch64 function IR. */
// local
function xaAcrA64MaxFrame(mf: unknown, irList: unknown): unknown {
  const fb = xaAcrA64UserFrameBytes(irList, 16n);
  if ((fb > mf)) {
    return fb;
  } else {
    return mf;
  }
}

/**
 * Rewrite normalized ACR .data so the quad after (label "acr_max_frame") holds mf; fails closed
 * when the label or its quad is missing (the runtime would otherwise size the guard for a 0 frame).
 */
// local
function xaAcrA64PatchMaxFrame(xs: unknown, mf: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    throw new Error("acr-compile-a64: acr_max_frame missing from the ACR runtime .data");
  } else if ((pairp(head(xs)) &&
    al_equal(head(head(xs)), 0n) &&
    al_equal(nth(1n, head(xs)), "acr_max_frame"))) {
    if ((pairp(tail(xs)) && pairp(head(tail(xs))) && al_equal(head(head(tail(xs))), 46n))) {
      return xaAppendFast(reverse(acc), cons(head(xs), cons([46n, mf], tail(tail(xs)))));
    } else {
      throw new Error("acr-compile-a64: acr_max_frame is not followed by a quad");
    }
  } else {
    return xaAcrA64PatchMaxFrame(tail(xs), mf, cons(head(xs), acc));
  }
}

/**
 * Walk newly prepended cmod data entries (from cur down to stop-tail) and map each xjtbl_* label
 * to its list of target label strings for exact post-RA AArch64 jump-table CFG verification.
 */
// local
function xaAcrA64ExtractJtbls(cur: unknown, stopTail: unknown, tgts: unknown, acc: unknown): unknown {
  if (((cur === null) || al_eq(cur, stopTail))) {
    return acc;
  } else {
    const it = head(cur);
    const op = (pairp(it) ? head(it) : -1n);
    if ((op === 47n)) {
      return xaAcrA64ExtractJtbls(tail(cur), stopTail, cons(nth(1n, it), tgts), acc);
    } else if (((op === 0n) && stringp(nth(1n, it)) && al_truthy(xaAcrA64StartsWithP(nth(1n, it), "xjtbl_")))) {
      return xaAcrA64ExtractJtbls(tail(cur), stopTail, null, xaSbPut(nth(1n, it), tgts, acc));
    } else {
      return xaAcrA64ExtractJtbls(tail(cur), stopTail, null, acc);
    }
  }
}

/** Run post-RA AArch64 preemption CFG verification on one compiled user function when preempt-p is truthy. */
// local
function xaAcrA64VerifyUserIr(fname: unknown, irList: unknown, jtblMap: unknown, preemptP: unknown): unknown {
  if ((preemptP === null)) {
    return true;
  } else {
    const vr = xaAcrVerifyPostRaCfgA64Opts(fname, irList, jtblMap);
    if ((pairp(vr) && al_truthy(head(vr)))) {
      return true;
    } else {
      throw new Error(("acr-compile-a64: post-RA AArch64 CFG verification failed in " + fname));
    }
  }
}

/**
 * Compile a list of user AIR-L functions to AArch64 IR via stock xa-be-a64-compile-fn-with-tgt-sv,
 * verify post-RA CFG when preempt-p is truthy, track the max frame size, and stream into one chunk.
 */
// local
function xaAcrA64CompileUserLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, preemptP: unknown, target: unknown, sst: unknown, mf: unknown, svM: unknown): unknown {
  if ((funcs === null)) {
    return [xaBeA64StreamFinishChunk(sst), cmod, mf];
  } else {
    const afn = head(funcs);
    const fname = xaAirFnName(afn);
    const oldData = xaCmodXcmdata(cmod);
    const res = xaBeA64CompileFnWithTgtSv(afn, fnLblMap, dataMap, cmod, null, null, target, svM);
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList0 = nth(0n, payload);
      const irList = (al_truthy(preemptP) ? xaAcrInlinePollA64(irList0, fname) : irList0);
      const newCmod = nth(1n, payload);
      const jtblMap = (
        al_truthy(preemptP)
          ? xaAcrA64ExtractJtbls(xaCmodXcmdata(newCmod), oldData, null, new Map())
          : null
      );
      xaAcrA64VerifyUserIr(fname, irList, jtblMap, preemptP);
      return xaAcrA64CompileUserLoop(tail(funcs), fnLblMap, dataMap, xaBeA64CmodResetCode(newCmod), preemptP, target, xaBeA64StreamAddFnIr(xaBeA64QsGuardFnIr(irList, newCmod, cmod), 0n, sst), xaAcrA64MaxFrame(mf, irList), svM);
    }
  }
}

/** Parallel AArch64 ACR user codegen worker: compiles, post-RA verifies, tracks max frame, and packs one chunk. */
export function xaAcrA64ParCompileUserChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const chunkFuncs = nth(1n, task);
  const cmod = nth(2n, task);
  const fnLblMap = nth(3n, task);
  const dataMap = nth(4n, task);
  const preemptP = nth(5n, task);
  const svM = nth(6n, task);
  const m0 = xaBeA64CmodChunkInit(cmod, baseId);
  const r = xaAcrA64CompileUserLoop(chunkFuncs, fnLblMap, dataMap, m0, preemptP, xaAirRaTargetA64(), xaBeA64StreamNew(0n, null), 0n, svM);
  return xaAirOk(r);
}

/** Fold the maximum frame byte claim across all parallel AArch64 worker chunk results. */
// local
function xaAcrA64FoldChunkMf(resVec: unknown, i: unknown, n: unknown, mf: unknown): unknown {
  if ((i >= n)) {
    return mf;
  } else {
    const cr = al_at(resVec, i);
    if (al_truthy(xaAirErrP(cr))) {
      throw new Error(tail(cr));
    } else {
      const cmf = nth(2n, tail(cr));
      return xaAcrA64FoldChunkMf(resVec, al_wrap((i + 1n)), n, ((cmf > mf) ? cmf : mf));
    }
  }
}

/**
 * Compile a possibly empty list of user AIR-L functions into (list chunks cmod max-frame-bytes),
 * parallelizing across pmap-vec workers when >= 16 functions exist.
 */
// local
function xaAcrA64CompileUserChunks(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, preemptP: unknown, target: unknown, mf: unknown, svM: unknown): unknown {
  if ((funcs === null)) {
    return [null, cmod, mf];
  } else {
    const nfuncs = xaListLen(funcs);
    if (((nfuncs >= 16n) && (xaCmodSandboxP(cmod) === null))) {
      const nworkers = ((nfuncs >= 24n) ? 8n : 4n);
      const cmodw = xaAirStripCmodWorker(cmod, xaCmodXcmprof(cmod));
      const id0 = xaCmodXcmid(cmod);
      const idStep = 10000000n;
      const tasks = xaAirSplitChunksRr(funcs, nworkers, id0, idStep, cmodw, fnLblMap, dataMap, preemptP, svM);
      const resVec = pmapVec(xaAcrA64ParCompileUserChunk, tasks);
      const mf1 = xaAcrA64FoldChunkMf(resVec, 0n, nworkers, mf);
      const newId = (id0 + ((nworkers + 1n) * idStep));
      const mres = xaBeA64ParMergePackedRes(
        resVec,
        0n,
        nworkers,
        cmod,
        newId,
        null,
        xaCmodXcmsyms(cmod),
        xaCmodXcmsymord(cmod),
        xaCmodXcmstrs(cmod),
        xaCmodXcmstrord(cmod),
        xaCmodXcmbigs(cmod),
        xaCmodXcmbigord(cmod),
        xaCmodXcmquos(cmod),
        xaCmodXcmdata(cmod)
      );
      if (al_truthy(xaAirErrP(mres))) {
        throw new Error(tail(mres));
      } else {
        const pl = tail(mres);
        return [nth(0n, pl), nth(1n, pl), mf1];
      }
    } else {
      const r = xaAcrA64CompileUserLoop(funcs, fnLblMap, dataMap, cmod, preemptP, target, xaBeA64StreamNew(0n, null), mf, svM);
      return [[nth(0n, r)], nth(1n, r), nth(2n, r)];
    }
  }
}

/** Route AArch64 rt_gc_entry's bl from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing). */
// local
function xaAcrA64GcRunGate(ir: unknown, seen: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    if (al_truthy(seen)) {
      return reverse(acc);
    } else {
      throw new Error("acr-compile-a64: rt_gc_entry bl to rt_gc_run missing");
    }
  } else if (al_equal(head(ir), [sym("bl"), "rt_gc_run"])) {
    return xaAcrA64GcRunGate(tail(ir), true, cons([sym("bl"), "rt_acr_gc_run"], acc));
  } else {
    return xaAcrA64GcRunGate(tail(ir), seen, cons(head(ir), acc));
  }
}

/**
 * Compile user Alien forms with the bundled ACR green-actor runtime into a packed Linux AArch64
 * static ELF64 binary. Runs the shared ACR front half (stage 1 + audit/rewrite/preempt pass), validates
 * the AArch64 ACR manifest + ASM IR, live-lowers only reachable optional Alien-S v2 routines for "aarch64",
 * verifies AIR + ASM call signatures + post-RA AArch64 CFG, tree-shakes stock AArch64 RT, and links packed ELF64.
 * caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-a64-link` capture.
 */
/** @caps (!jit !io !try) */
export function xaAcrCompileUserFormsA64(forms: unknown, o2P: unknown, preemptP: unknown, capsStr: unknown, contracts: unknown, dbg: unknown): unknown {
  const fr = xaAcrFrontOpts(
    forms,
    o2P,
    preemptP,
    "acr-compile-a64: JIT-host compilation is not supported by the ACR runtime",
    capsStr,
    contracts,
    dbg
  );
  const topFn = nth(0n, fr);
  const fnLblMap0 = nth(1n, fr);
  const cmod0b = nth(2n, fr);
  const dataMap = nth(3n, fr);
  const lmod1 = nth(4n, fr);
  const bcloRefs1 = nth(5n, fr);
  const fnLblMap = xaAcrParBcloFnLbls(xaAcrReactorBcloFnLbls(xaAcrDioBcloFnLbls(xaAcrRtBcloFnLbls(fnLblMap0))));
  const a64AsmIr = xaAcrA64FullAsmIr();
  const man = xaAcrA64Manifest(a64AsmIr);
  const manifest = xaAcrPrepareManifest(man);
  const stockRaw = tail(manifest);
  const vr = head(manifest);
  if ((!al_truthy(xaAcrOkP(vr)))) {
    throw new Error(tail(vr));
  } else if ((!(xaAcrManBridgeMap(man) === null))) {
    throw new Error("acr-compile-a64: unexpected bridge-map in bundled AArch64 ACR runtime manifest");
  } else {
    const vv = tail(vr);
    const optData = nth(0n, vv);
    const optRforms0 = nth(1n, vv);
    const optSigs = nth(2n, vv);
    const optLbls = nth(3n, vv);
    const dataNorm0 = nth(5n, vv);
    const userLfuncs = xaAirModFuncs(lmod1);
    const uRefs0 = xaAirRtShakeScanModFns(userLfuncs, null);
    const hasStPut = xaAcrRefsHasP("rt_b_recv_stash_put", uRefs0);
    const hasStTake = xaAcrRefsHasP("rt_b_recv_stash_take", uRefs0);
    const optUserRefs0 = xaAcrAddStashOptRefs(uRefs0, ((bcloRefs1 === null) ? uRefs0 : xaRevPrepend(bcloRefs1, uRefs0)));
    const optUserRefs1 = cons("rt_acr_gc_run", optUserRefs0);
    const optUserRefs = (al_truthy(preemptP) ? cons("rt_acr_poll_slow", optUserRefs1) : optUserRefs1);
    const asmOptRefs = xaAcrScanA64AsmRefs(a64AsmIr, null);
    const shaken = xaAcrShakeOptBundle(optRforms0, dataNorm0, asmOptRefs, optUserRefs, fnLblMap, "aarch64");
    const optRforms = nth(0n, shaken);
    const dataNorm = nth(1n, shaken);
    const mergedSigs = xaAcrMergeMap(optSigs, nth(2n, stockRaw));
    const mergedLbls = xaAcrMergeMap(optLbls, nth(3n, stockRaw));
    const optFns0 = xaAirRtLowerRoutines(optRforms, nth(3n, shaken), mergedSigs);
    const optFns = xaAirLFixEffectsOpts(optFns0, true);
    const _asmOk = xaAcrA64CheckAsmCalls(optFns, xaAcrManAsmRoots(man));
    const optLmod = xaAirMkMod(xaAcrManName(man), optData, optFns, ["privileged"]);
    const ver = xaAcrVerifyModPar(optLmod, true);
    if ((nth(0n, ver) === null)) {
      throw new Error(("acr-compile-a64: optional AIR verification failed: " + xaBeA64JoinErrs(nth(1n, ver))));
    } else {
      const cmod0p = xaBeA64CmodWithDotprod(
        xaBeA64CmodWithLse(xaAirPreinternDataLoop(xaAirModData(lmod1), cmod0b), xaBeA64CliLseP()),
        xaBeA64CliDotprodP()
      );
      const fSp = xaAirSplitTopFn(userLfuncs, topFn, xaCmodXcmfuns(cmod0p), null, null);
      const raTgt = xaAirRaTargetA64();
      const svM = xaBeA64ComputeSvLbls(userLfuncs, fnLblMap);
      const uPr = xaAcrA64CompileUserChunks(head(fSp), fnLblMap, dataMap, cmod0p, preemptP, raTgt, 0n, svM);
      const uChunks = nth(0n, uPr);
      const cmod0c1 = nth(1n, uPr);
      const tPr = xaAcrA64CompileUserChunks(tail(fSp), fnLblMap, dataMap, cmod0c1, preemptP, raTgt, nth(2n, uPr), svM);
      const topChunks = nth(0n, tPr);
      const cmod0c = nth(1n, tPr);
      const mf = nth(2n, tPr);
      const bcloTbl = xaAirRtBcloTable();
      const bcloRefs2 = xaBeA64MergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(optLmod, cmod0c));
      const bcloFlbls = xaBeA64CollectBcloFlbls(bcloRefs2, bcloTbl, null);
      const uRefs1 = xaAcrDropStashRefs(xaAirRtShakeScanModFns(optFns, uRefs0), null);
      const asmRefs = xaAcrRtStockAsmRefs();
      const uRefs = ((asmRefs === null) ? uRefs1 : xaAppendFast(asmRefs, uRefs1));
      const extraRoots = xaAppendFast(uRefs, xaBeA64ExtraRoots(cmod0c, bcloFlbls, null));
      const rtPr = xaAirRtShakenModAndLblMapOpts("aarch64", null, extraRoots, null);
      const rtMod = head(rtPr);
      const rtFnLblMap = tail(rtPr);
      const bcloRefs3 = xaBeA64MergeBclos(bcloRefs2, xaAirRtCollectBcloRefs(rtMod, cmod0c));
      const rtModData = xaAirModData(rtMod);
      const rtDm = xaBeA64BuildDataMapLoop(rtModData, new Map());
      const cmod0r = xaAirPreinternDataLoop(rtModData, cmod0c);
      const rtRes = xaBeA64CompileModPackedPar(xaAirModFuncs(rtMod), rtFnLblMap, rtDm, cmod0r, null, null);
      const rtPl = (al_truthy(xaAirErrP(rtRes)) ? (() => { throw new Error(tail(rtRes)); })() : tail(rtRes));
      const rtChunks = nth(0n, rtPl);
      const cmod1 = xaBeA64CmodResetCode(nth(1n, rtPl));
      const optDm = xaBeA64BuildDataMapLoop(optData, new Map());
      const cmod1p = xaAirPreinternDataLoop(optData, cmod1);
      const optRes = xaBeA64CompileModPackedPar(optFns, mergedLbls, optDm, cmod1p, null, null);
      const optPl = (al_truthy(xaAirErrP(optRes)) ? (() => { throw new Error(tail(optRes)); })() : tail(optRes));
      const optChunks = nth(0n, optPl);
      const cmod2 = xaBeA64CmodResetCode(nth(1n, optPl));
      const stA640 = (
        al_truthy(hasStPut)
          ? [[sym("lbl"), "rt_b_recv_stash_put"], [sym("b"), "rt_acr_recv_stash_put"]]
          : null
      );
      const stA64 = (
        al_truthy(hasStTake)
          ? xaAppendFast(stA640, [[sym("lbl"), "rt_b_recv_stash_take"], [sym("b"), "rt_acr_recv_stash_take"]])
          : stA640
      );
      const asmChunk = xaBeA64StreamFinishChunk(
        xaBeA64StreamAddFnIr(
          xaAppendFast(stA64, xaAcrShakeAsm(a64AsmIr, sym("lbl"), shaken)),
          0n,
          xaBeA64StreamNew(0n, null)
        )
      );
      const ipr = xaBeA64InitProgramIr(cmod2, topFn, fnLblMap);
      const modf = head(ipr);
      const initIr = tail(ipr);
      const bcloRefsF = xaBeA64MergeBclos(bcloRefs3, xaAirRtCollectBcloRefs(null, modf));
      const jitStubs = xaBeA64UnusedJitCliStubs(rtMod);
      const pfxIr = xaAppendFast(xaAcrA64GcRunGate(xaBeA64TrampolineIr(), null, null), jitStubs);
      const pfxChunk = xaBeA64StreamFinishChunk(xaBeA64StreamAddFnIr(pfxIr, 0n, xaBeA64StreamNew(0n, null)));
      const initChunk = xaBeA64StreamFinishChunk(xaBeA64StreamAddFnIr(initIr, 0n, xaBeA64StreamNew(0n, null)));
      const codeChunks = cons(
        pfxChunk,
        xaAppendFast(
          rtChunks,
          xaAppendFast(optChunks, cons(asmChunk, xaAppendFast(uChunks, cons(initChunk, topChunks))))
        )
      );
      const rtData = xaBeA64RtDataForOpts(bcloRefsF, null);
      const dataSplit = xaAcrUringSplitData(dataNorm);
      const acrData = cons(
        [sym("align8")],
        xaBeA64X86dataToA64Loop(xaAcrA64PatchMaxFrame(head(dataSplit), mf, null), null)
      );
      const udata = xaBeA64X86dataToA64Loop(xaAppendFast(xaBuildUserData(modf), tail(dataSplit)), null);
      return xaDwarfA64Link(modf, codeChunks, rtData, xaAppendFast(acrData, udata), null);
    }
  }
}

/** Compile user Alien forms with the preemptive AArch64 ACR runtime at -O1 into a packed ELF64. */
/** @caps (!jit !io !try) */
export function xaAcrCompileA64ElfPacked(forms: unknown): unknown {
  return xaAcrCompileUserFormsA64(forms, null, true, "all", null, null);
}

/** Compile user Alien forms with the preemptive AArch64 ACR runtime at -O2 into a packed ELF64. */
/** @caps (!jit !io !try) */
export function xaAcrCompileA64ElfO2Packed(forms: unknown): unknown {
  return xaAcrCompileUserFormsA64(forms, true, true, "all", null, null);
}

/** Compile user Alien forms with the cooperative (no-preempt ablation) AArch64 ACR runtime at -O1. */
/** @caps (!jit !io !try) */
export function xaAcrCompileA64ElfCoopPacked(forms: unknown): unknown {
  return xaAcrCompileUserFormsA64(forms, null, null, "all", null, null);
}

/**
 * Options entry of the AArch64 ACR ELF build, with the arguments of `xa-acr-compile-elf-opts`; `-g` flags the module
 * `:dbg` as the stock AArch64 `-g` build does and returns the ELF bytes with DWARF 4, AArch64 CFI and `.symtab`.
 */
/** @caps (!jit !io !fs-ro !try) */
export function xaAcrCompileA64ElfOpts(forms: unknown, o2P: unknown, preemptP: unknown, rtQosP: unknown, capsStr: unknown, contracts: unknown, dbg: unknown): unknown {
  const r = xaAcrCompileUserFormsA64((al_truthy(rtQosP) ? xaAcrRtQosStampForms(forms) : forms), o2P, preemptP, (stringp(capsStr) ? capsStr : "all"), contracts, al_bool((!(dbg === null))));
  if ((dbg === null)) {
    return r;
  } else if ((vecp(r) && al_eq(al_at(r, 0n), sym("xa-dwarf-capture")))) {
    return xaDwarfElfFromCapture(r, dbg, true);
  } else {
    throw new Error("-g: internal error: the ACR AArch64 pipeline dropped the debug-info request");
  }
}

/** Assert that xa-acr-verify-post-ra-cfg-a64 rejects a mutant AArch64 IR list fail-closed. */
// local
/** @caps !try */
function xaAcrA64StExpectCfgErr(label: unknown, fnName: unknown, ir: unknown): unknown {
  const r = xaTry(
    (() => {
      return xaAcrVerifyPostRaCfgA64(fnName, ir);
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    throw new Error(("acr-a64-selftest: expected CFG reject for " + label + ", but passed"));
  } else {
    return true;
  }
}

/**
 * Like xa-acr-a64-st-expect-cfg-err, verifying with the exact jump-table map jm and requiring an acr-cfg-a64 reject
 * whose message contains needle.
 */
// local
/** @caps !try */
function xaAcrA64StExpectCfgErrJt(label: unknown, fnName: unknown, ir: unknown, jm: unknown, needle: unknown): unknown {
  const r = xaTry(
    (() => {
      return xaAcrVerifyPostRaCfgA64Opts(fnName, ir, jm);
    })
  );
  if ((al_eq(al_at(r, 0n), sym("err")) &&
    al_truthy(xaAcrA64StartsWithP(al_at(r, 1n), "acr-cfg-a64:")) &&
    (stringFind(al_at(r, 1n), needle, 0n) >= 0n))) {
    return true;
  } else {
    throw new Error(("acr-a64-selftest: expected CFG reject containing \"" + needle + "\" for " + label + ": " + formatSexp(r)));
  }
}

/** Lower optional ACR routines for target td and verify AIR together with PAL routines when td uses PAL syscall bridges. */
// local
function xaAcrA64LowerAndVerifyOpt(man: unknown, optData: unknown, optRforms: unknown, mergedSigs: unknown, td: unknown): unknown {
  const optFns0 = xaAirRtLowerRoutines(optRforms, td, mergedSigs);
  const palFns = (
    al_truthy(xaAirRtTargetPalSysP(td))
      ? xaAirRtLowerRoutines(xaAirRtPalRoutines(), td, mergedSigs)
      : null
  );
  const allFns = xaAirLFixEffectsOpts(xaAppendFast(optFns0, palFns), true);
  const optFns = xaAcrA64TakeN(allFns, xaListLen(optFns0), null);
  const _asmOk = xaAcrA64CheckAsmCalls(optFns, xaAcrManAsmRoots(man));
  const vdata = (
    al_truthy(xaAirRtTargetPalSysP(td))
      ? xaAppendFast(
        optData,
        head(xaAirRtSplitModItems(
          xaAppendFast(xaAirRtPalData(), xaAppendFast(xaAirRtW1sData(), xaAirRtW2sData())),
          null,
          null
        ))
      )
      : optData
  );
  const vmod = xaAirMkMod(xaAcrManName(man), vdata, allFns, ["privileged"]);
  const ver = xaAirVerifyModOpts(vmod, true);
  if ((nth(0n, ver) === null)) {
    throw new Error(("acr-compile-a64: optional AIR verification failed: " + xaBeA64JoinErrs(nth(1n, ver))));
  } else {
    return cons(optFns, xaAirMkMod(xaAcrManName(man), optData, optFns, ["privileged"]));
  }
}

/** Return the first n elements of xs tail-recursively. */
// local
function xaAcrA64TakeN(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((n <= 0n) || (xs === null))) {
    return reverse(acc);
  } else {
    return xaAcrA64TakeN(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/**
 * Compile user AIR-L functions to AArch64 IR lists for an ACR object, verifying the post-RA preemption CFG
 * when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
 */
// local
function xaAcrA64ObjCompileUser(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, preemptP: unknown, raTgt: unknown, svM: unknown, irs: unknown, mf: unknown): unknown {
  if ((funcs === null)) {
    return [cmod, irs, mf];
  } else {
    const afn = head(funcs);
    const fname = xaAirFnName(afn);
    const oldData = xaCmodXcmdata(cmod);
    const res = xaBeA64CompileFnWithTgtSv(afn, fnLblMap, dataMap, cmod, null, null, raTgt, svM);
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const irList0 = nth(0n, payload);
      const irList = (al_truthy(preemptP) ? xaAcrInlinePollA64(irList0, fname) : irList0);
      const newCmod = nth(1n, payload);
      const jtblMap = (
        al_truthy(preemptP)
          ? xaAcrA64ExtractJtbls(xaCmodXcmdata(newCmod), oldData, null, new Map())
          : null
      );
      xaAcrA64VerifyUserIr(fname, irList, jtblMap, preemptP);
      return xaAcrA64ObjCompileUser(tail(funcs), fnLblMap, dataMap, xaBeA64CmodResetCode(newCmod), preemptP, raTgt, svM, cons(irList, irs), xaAcrA64MaxFrame(mf, irList));
    }
  }
}

/**
 * Point the AArch64 `<pfx>alien_lib_shutdown` lifecycle wrapper at rt_acr_lib_shutdown when gate-p (every ACR library),
 * which stops and joins every ACR thread before the stock teardown (or fails closed with -1).
 */
export function xaAcrLibShutdownGateA64(gateP: unknown, ir: unknown, acc: unknown): unknown {
  if ((!al_truthy(gateP))) {
    return ir;
  } else if ((ir === null)) {
    return reverse(acc);
  } else if (al_equal(head(ir), [sym("b"), "rt_lib_shutdown"])) {
    return xaAcrLibShutdownGateA64(gateP, tail(ir), cons([sym("b"), "rt_acr_lib_shutdown"], acc));
  } else {
    return xaAcrLibShutdownGateA64(gateP, tail(ir), cons(head(ir), acc));
  }
}

/** Validate and resolve a target descriptor for AArch64 ACR .o emission, rejecting unknown and non-AArch64 targets. */
export function xaAcrA64CheckObjTarget(td: unknown): unknown {
  const td1 = (stringp(td) ? xaTgtLookup(td) : td);
  if ((td1 === null)) {
    throw new Error(("acr-compile-a64-obj: unknown target: " + al_str(td)));
  } else if ((!(al_equal(xaTgtIsa(td1), "aarch64")))) {
    throw new Error(("acr-compile-a64-obj: not an AArch64 target: " + al_str(td)));
  } else if ((!(al_truthy(xaTgtAppleP(td1)) || al_truthy(xaTgtLinuxP(td1)) || al_truthy(xaTgtAndroidP(td1))))) {
    throw new Error(("acr-compile-a64-obj: ACR is not supported on target " + xaTgtName(td1) + " (supported AArch64 ACR targets: aarch64-linux, aarch64-linux-android, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"));
  } else {
    return td1;
  }
}

/**
 * Compile user Alien forms with the AArch64 ACR runtime into a relocatable .o (Mach-O on Apple with the kqueue
 * reactor, pthread trampoline and zero svc; ELF64 on Linux; ELF64 on Android with the Linux epoll reactor, Bionic
 * pthread_create threads and zero TPIDR_EL0 writes). Mirrors xa-acr-compile-user-forms-a64 (optional
 * routine shaking, post-RA CFG checks, acr_max_frame patch) and xa-obj-finish-a64 (object layout, .bss split);
 * nursery-bytes (--gc-size, xa-obj-main-nursery-bytes-td) sizes the main TC nursery of a non-library entry point.
 */
/** @caps (!jit !io !try) */
export function xaAcrCompileA64ObjTd(forms: unknown, td: unknown, o2P: unknown, preemptP: unknown, libP: unknown, libPfx: unknown, nurseryBytes: unknown): unknown {
  return xaAcrCompileA64ObjTdFpc(forms, td, o2P, preemptP, libP, libPfx, nurseryBytes, null);
}

/** `xa-acr-compile-a64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback). */
/** @caps (!jit !io !try) */
export function xaAcrCompileA64ObjTdFpc(forms: unknown, td: unknown, o2P: unknown, preemptP: unknown, libP: unknown, libPfx: unknown, nurseryBytes: unknown, fpContract: unknown): unknown {
  const td0 = xaAcrA64CheckObjTarget(td);
  const td1 = xaAcrLibTd(td0, (al_truthy(libP) ? libP : xaTgtIosP(td0)));
  const appleP = xaTgtAppleP(td1);
  const androidP = xaTgtAndroidP(td1);
  const pthreadP = (al_truthy(appleP) ? appleP : androidP);
  const libP1 = (al_truthy(libP) ? libP : xaTgtIosP(td1));
  const pfx = (stringp(libPfx) ? libPfx : "");
  const s1 = xaAirM4bStage1UserMtFpc(
    forms,
    "all",
    true,
    true,
    o2P,
    xaMtOptsMkCli(td1, true, libP1, pfx, null, null, xaBeA64CliLseP()),
    preemptP,
    fpContract
  );
  const topFn = nth(0n, s1);
  const fnLblMap0 = nth(1n, s1);
  const cmod0b = nth(2n, s1);
  const dataMap = nth(3n, s1);
  const lmod0 = nth(4n, s1);
  const usesJitP = nth(5n, s1);
  const bcloRefs0 = nth(6n, s1);
  if (al_truthy(usesJitP)) {
    throw new Error("acr-compile-a64-obj: JIT-host compilation is not supported by the ACR runtime");
  } else {
    const passRes = xaAcrAuditAndRewriteMod(lmod0, cmod0b, bcloRefs0, preemptP);
    const lmod1 = nth(0n, passRes);
    const bcloRefs1 = nth(1n, passRes);
    const fnLblMap = xaAcrAllBcloFnLbls(fnLblMap0);
    const a64AsmIr = xaAcrA64FullAsmIrFor(td1);
    const man = xaAcrA64ManifestFor(a64AsmIr, td1);
    const manifest = xaAcrPrepareManifest(man);
    const stockRaw = tail(manifest);
    const vr = head(manifest);
    if ((!al_truthy(xaAcrOkP(vr)))) {
      throw new Error(tail(vr));
    } else if ((!(xaAcrManBridgeMap(man) === null))) {
      throw new Error("acr-compile-a64-obj: unexpected bridge-map in bundled AArch64 ACR runtime manifest");
    } else {
      const vv = tail(vr);
      const optData = nth(0n, vv);
      const optRforms0 = nth(1n, vv);
      const optSigs = nth(2n, vv);
      const optLbls = nth(3n, vv);
      const dataNorm0 = nth(5n, vv);
      const userLfuncs = xaAirModFuncs(lmod1);
      const uRefs0 = xaAirRtShakeScanModFns(userLfuncs, null);
      const optUserRefs = xaAcrLibUserRefs(
        libP1,
        xaAcrAddCoreOptRoots(preemptP, ((bcloRefs1 === null) ? uRefs0 : xaRevPrepend(bcloRefs1, uRefs0)))
      );
      const asmOptRefs = xaAcrScanA64AsmRefs(a64AsmIr, null);
      const shaken = xaAcrShakeOptBundle(optRforms0, dataNorm0, asmOptRefs, optUserRefs, fnLblMap, td1);
      const optRforms = nth(0n, shaken);
      const dataNorm = nth(1n, shaken);
      const mergedSigs = xaAcrMergeMap(optSigs, nth(2n, stockRaw));
      const mergedLbls = xaAcrLibLbls(libP1, xaAcrMergeMap(optLbls, nth(3n, stockRaw)));
      const lvPr = xaAcrA64LowerAndVerifyOpt(man, optData, optRforms, mergedSigs, td1);
      const optFns = head(lvPr);
      const optLmod = tail(lvPr);
      const cmod0p = xaAirPreinternDataLoop(xaAirModData(lmod1), cmod0b);
      const raTgt = xaAirRaTargetA64();
      const svM = xaBeA64ComputeSvLbls(userLfuncs, fnLblMap);
      const ur = xaAcrA64ObjCompileUser(userLfuncs, fnLblMap, dataMap, cmod0p, preemptP, raTgt, svM, null, 0n);
      const cmod0c = nth(0n, ur);
      const uIrs = reverse(nth(1n, ur));
      const mf = nth(2n, ur);
      const bcloTbl = xaAirRtBcloTable();
      const bcloRefs2 = xaBeA64MergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(optLmod, cmod0c));
      const bcloFlbls = xaBeA64CollectBcloFlbls(bcloRefs2, bcloTbl, null);
      const uRefs1 = xaAirRtShakeScanModFns(optFns, uRefs0);
      const asmRefs = xaAcrRtStockAsmRefs();
      const uRefs = ((asmRefs === null) ? uRefs1 : xaAppendFast(asmRefs, uRefs1));
      const ffi = xaCmodFfi(cmod0b);
      const exts = (pairp(ffi) ? head(ffi) : null);
      const exps = (pairp(ffi) ? tail(ffi) : null);
      const cbs = xaFfiCollectCallbacks(cmod0b);
      const hasFfi = (al_bool((!(exps === null))) || (al_bool((!(exts === null))) || al_bool((!(cbs === null)))));
      const ebRoots = (al_truthy(libP1) ? xaFfiEbRtRoots() : null);
      const extraRoots = xaObjA64DarwinMainRoots(
        appleP,
        libP1,
        xaAppendFast(ebRoots, xaAppendFast(uRefs, xaObjRtRootsFor(cmod0c, libP1, hasFfi, bcloFlbls)))
      );
      const rtPr = xaAirRtShakenModAndLblMapOpts(td1, null, extraRoots, null);
      const rtMod = head(rtPr);
      const rtFnLblMap = xaAcrLibRtLbls(libP1, mergedLbls, tail(rtPr));
      const bcloRefs3 = xaBeA64MergeBclos(bcloRefs2, xaAirRtCollectBcloRefs(rtMod, cmod0c));
      const rtModData = xaAirModData(rtMod);
      const rtDm = xaBeA64BuildDataMapLoop(rtModData, new Map());
      const cmod0r = xaAirPreinternDataLoop(rtModData, cmod0c);
      const pswap = xaObjA64ApplePthreadSwap(pthreadP, xaAirModFuncs(rtMod));
      const rtFns = head(pswap);
      const rr = xaObjA64CompileFns(rtFns, rtFnLblMap, rtDm, cmod0r, raTgt, null);
      const cmod1 = head(rr);
      const rtIrs = tail(rr);
      const optDm = xaBeA64BuildDataMapLoop(optData, new Map());
      const cmod1p = xaAirPreinternDataLoop(optData, cmod1);
      const or1 = xaObjA64CompileFns(optFns, mergedLbls, optDm, cmod1p, raTgt, null);
      const cmod2 = head(or1);
      const optIrs = tail(or1);
      const ipr = xaBeA64InitProgramIr(cmod2, topFn, fnLblMap);
      const modf = head(ipr);
      const initIr = tail(ipr);
      const bcloRefsF = xaBeA64MergeBclos(bcloRefs3, xaAirRtCollectBcloRefs(null, modf));
      const trampIr = xaAppendFast(
        xaAcrA64GcRunGate(xaObjA64RtTramps(pthreadP, (al_truthy(libP1) ? libP1 : hasFfi)), null, null),
        tail(pswap)
      );
      const expIr = xaObjA64EmitTrampsIndexed(exps, pfx, td1, fnLblMap, libP1, null, xaBeA64UseLseP(cmod0b), null);
      const cbIr = xaBeA64EmitCallbackTrampsLse(cbs, libP1, td1, fnLblMap, xaBeA64UseLseP(cmod0b));
      const saP = xaObjSaAnchorP(libP1, exps, cbs);
      const mainIr0 = (al_truthy(libP1) ? null : (al_truthy(appleP) ? xaBeA64EmitDarwinMainSized(xaObjPickEntryLbl(fnLblMap), td1, nurseryBytes) : xaBeA64EmitLinuxCMain(xaObjPickEntryLbl(fnLblMap), nurseryBytes)));
      const entryIr = (al_truthy(libP1) ? xaAcrLibShutdownGateA64(true, xaBeA64EmitLibLifecycleWrappers(pfx), null) : (al_truthy(saP) ? xaObjA64SaAnchorMain(mainIr0) : mainIr0));
      const codeAll = xaObjFlattenIrsRev(
        [
          entryIr,
          expIr,
          cbIr,
          trampIr,
          (al_truthy(appleP) ? null : xaBeA64EmitPthreadStartTramp()),
          a64AsmIr,
          xaObjFlattenIrsRev(rtIrs, null),
          xaObjFlattenIrsRev(optIrs, null),
          xaObjFlattenIrsRev(uIrs, null),
          initIr
        ],
        null
      );
      const rtSplit = xaRtBssSplit(
        xaAppendFast(xaBeA64RtDataForOptsTgt(bcloRefsF, null, td1, null), xaBeA64RtDataPal(appleP)),
        sym("lbl"),
        sym("zeros")
      );
      const dataSplit = xaAcrUringSplitData(dataNorm);
      const acrData = cons(
        [sym("align8")],
        xaBeA64X86dataToA64Loop(
          xaAcrA64PatchMaxFrame(head(dataSplit), ((mf > 4096n) ? mf : 4096n), null),
          null
        )
      );
      const udata0 = xaBeA64X86dataToA64Loop(xaBuildUserData(modf), null);
      const udata = xaAppendFast(
        (al_truthy(saP) ? xaAppendFast(udata0, xaObjA64SaAnchorData()) : udata0),
        xaBeA64X86dataToA64Loop(tail(dataSplit), null)
      );
      const dataAll = xaAppendFast(head(rtSplit), xaAppendFast(acrData, udata));
      const expCsyms = xaObjExportCSyms(exps, null);
      const gdefs = (
        al_truthy(libP1)
          ? xaAppendFast(xaFfiLifecycleNamesForTgt(pfx, td1), expCsyms)
          : cons("main", expCsyms)
      );
      const opts = [
        cons(sym("lib-p"), libP1),
        cons(sym("lib-pfx"), pfx),
        cons(sym("minos"), null),
        cons(sym("sdk"), null),
        cons(sym("bss-lbls"), tail(tail(rtSplit)))
      ];
      const bundle = xaBeA64EmitObjBundle(codeAll, dataAll, head(tail(rtSplit)), gdefs, null, td1, opts);
      const acrExts = xaAirRtPalExtNamesLoop(optRforms0, ["madvise", "_exit"]);
      const _xchk = xaObjCheckExts(xaObjBExts(bundle), xaObjStrSetLoop(acrExts, xaObjAllowedExtsTd(exts, td1)));
      return cons((al_truthy(appleP) ? xaObjMachoEmit(bundle) : xaObjElfEmit(bundle)), ffi);
    }
  }
}

/**
 * CLI entrypoint compiling an AArch64 ACR source file to a relocatable .o (e.g. Apple Mach-O with kqueue reactor);
 * --gc-size sets the entry point's main nursery (16 KiB aligned on Apple).
 */
/** @caps (!io !fs !try !jit) */
export function xaAcrCompileA64ObjCli(): unknown {
  const av = xaObjCliAfterDd(sysArgv());
  const defaults = mapPut(mapPut(new Map(), "target", "aarch64-apple-darwin"), "lib-prefix", "");
  const opts = xaObjCliParse(av, defaults);
  const tgt = (opts.get("target") ?? null);
  const outObj = (opts.get("out-obj") ?? null);
  const filePath = (opts.get("file") ?? null);
  const libP = al_bool((!((opts.get("lib") ?? null) === null)));
  const libPfx = (opts.get("lib-prefix") ?? null);
  const o2 = (opts.get("o2") ?? null);
  const _chk1 = (
    (stringp(outObj) && (al_len(outObj) > 0n))
      ? true
      : (() => { throw new Error("xa-acr-compile-a64-obj-cli: missing --out-obj <path.o>"); })()
  );
  const _chk2 = (
    (stringp(filePath) && (al_len(filePath) > 0n))
      ? true
      : (() => { throw new Error("xa-acr-compile-a64-obj-cli: missing --file <path.aln>"); })()
  );
  const _chkLtc = (
    (!((opts.get("lib-tc") ?? null) === null))
      ? (() => { throw new Error(("Target error: --acr cannot be combined with --lib-tc=" + (opts.get("lib-tc") ?? null))); })()
      : true
  );
  const _chkW64 = (
    al_truthy((opts.get("win64-leaf-tier2") ?? null))
      ? (() => { throw new Error("Target error: --acr cannot be combined with --win64-leaf-tier2"); })()
      : true
  );
  const _chk3 = xaAcrA64CheckObjTarget(tgt);
  const forms = xaObjReadFormsLoop([filePath], null);
  return xaAcrObjWriteOutputs(
    opts,
    outObj,
    xaAcrCompileA64ObjTdFpc(forms, _chk3, o2, true, libP, libPfx, xaObjMainNurseryBytesTd((opts.get("gc-size") ?? null), _chk3), (opts.get("fp-contract") ?? null))
  );
}

/** Check that an AArch64 ASM IR list contains zero raw svc instructions. */
// local
function xaAcrA64IrHasSvcP(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && al_eq(head(head(ir)), sym("svc")))) {
    return true;
  } else {
    return xaAcrA64IrHasSvcP(tail(ir));
  }
}

/** True when AArch64 ASM IR contains an `msr TPIDR_EL0` or an svc preceded by `movz x8, #n` for n in nums. */
// local
function xaAcrA64IrBadAndroidP(ir: unknown, nums: unknown, prev: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && al_eq(head(head(ir)), sym("msr-tpidr")))) {
    return true;
  } else if ((pairp(head(ir)) &&
    al_eq(head(head(ir)), sym("svc")) &&
    pairp(prev) &&
    al_eq(head(prev), sym("movz")) &&
    al_equal(nth(1n, prev), 8n) &&
    (!(member(nth(2n, prev), nums) === null)))) {
    return true;
  } else {
    return xaAcrA64IrBadAndroidP(tail(ir), nums, head(ir));
  }
}

/** Check that Android uses permitted instructions and passes manifest and AIR verification. */
// local
function xaAcrA64StAndroid(): unknown {
  const andTd = xaTgtLookup("aarch64-linux-android");
  const andAsmIr = xaAcrA64FullAsmIrFor(andTd);
  const _andIr = (
    al_truthy(xaAcrA64IrBadAndroidP(andAsmIr, [220n, 435n, 425n, 426n, 427n, 441n], null))
      ? (() => { throw new Error("acr-a64-selftest: Android ACR ASM IR writes TPIDR_EL0 or issues a seccomp-blocked svc"); })()
      : true
  );
  const andMan = xaAcrA64ManifestFor(andAsmIr, andTd);
  const andVr = xaAcrValidateManifest(andMan);
  const _andOk = (
    (!al_truthy(xaAcrOkP(andVr)))
      ? (() => { throw new Error(("acr-a64-selftest: Android manifest failed: " + tail(andVr))); })()
      : (() => {
        const avv = tail(andVr);
        const araw = xaAirRtFullRawAndLblMap();
        const asigs = xaAcrMergeMap(nth(2n, avv), nth(2n, araw));
        const _alv = xaAcrA64LowerAndVerifyOpt(andMan, nth(0n, avv), nth(1n, avv), asigs, andTd);
        return true;
      })()
  );
  return _andOk;
}

/** Check that Darwin uses no svc instructions and passes manifest and AIR verification. */
// local
function xaAcrA64StDarwin(): unknown {
  const darwinTd = xaTgtLookup("aarch64-apple-darwin");
  const darwinAsmIr = xaAcrA64FullAsmIrFor(darwinTd);
  const _noSvc = (
    al_truthy(xaAcrA64IrHasSvcP(darwinAsmIr))
      ? (() => { throw new Error("acr-a64-selftest: Apple ACR ASM IR must contain zero svc instructions"); })()
      : true
  );
  const darwinMan = xaAcrA64ManifestFor(darwinAsmIr, darwinTd);
  const darwinVr = xaAcrValidateManifest(darwinMan);
  const _dOk = (
    (!al_truthy(xaAcrOkP(darwinVr)))
      ? (() => { throw new Error(("acr-a64-selftest: Darwin manifest failed: " + tail(darwinVr))); })()
      : (() => {
        const dvv = tail(darwinVr);
        const stockRaw = xaAirRtFullRawAndLblMap();
        const dsigs = xaAcrMergeMap(nth(2n, dvv), nth(2n, stockRaw));
        const _dlv = xaAcrA64LowerAndVerifyOpt(darwinMan, nth(0n, dvv), nth(1n, dvv), dsigs, darwinTd);
        return true;
      })()
  );
  return _dOk;
}

/** Check that polled CFGs verify and that poll bypasses fail closed. */
// local
/** @caps !try */
function xaAcrA64StCfgCases(): unknown {
  const posIr = [
    [sym("lbl"), "f_pos"],
    [sym("bl"), "rt_acr_poll"],
    [sym("lbl"), ".Lloop"],
    [sym("bl"), "rt_acr_poll"],
    [sym("subs-i"), 0n, 0n, 1n],
    [sym("bcond"), "gt", ".Lloop"],
    [sym("ret")]
  ];
  const pOk = xaAcrVerifyPostRaCfgA64("f_pos", posIr);
  const _m1 = xaAcrA64StExpectCfgErr("poll-free-loop", "f_bad_loop", [
    [sym("lbl"), "f_bad_loop"],
    [sym("bl"), "rt_acr_poll"],
    [sym("lbl"), ".Lloop"],
    [sym("subs-i"), 0n, 0n, 1n],
    [sym("bcond"), "gt", ".Lloop"],
    [sym("ret")]
  ]);
  const _m2 = xaAcrA64StExpectCfgErr("unpolled-tail", "f_bad_tail", [[sym("lbl"), "f_bad_tail"], [sym("b"), "other_fn"]]);
  const _m3 = xaAcrA64StExpectCfgErr("shield-bypass-dead-edge-into-pad", "f_shield", [
    [sym("lbl"), "f_shield"],
    [sym("adr-lbl"), 0n, 90000002n],
    [sym("bl"), "rt_acr_poll"],
    [sym("ret")],
    [sym("lbl"), 90000001n],
    [sym("b"), 90000002n],
    [sym("lbl"), 90000002n],
    [sym("b"), "other_fn"]
  ]);
  const _m4 = xaAcrA64StExpectCfgErr("polled-edge-into-pad", "f_polled_pad", [
    [sym("lbl"), "f_polled_pad"],
    [sym("adr-lbl"), 0n, 90000002n],
    [sym("bl"), "rt_acr_poll"],
    [sym("b"), 90000002n],
    [sym("lbl"), 90000002n],
    [sym("b"), "other_fn"]
  ]);
  const m5Ir = [
    [sym("lbl"), "f_jt_missing"],
    [sym("bl"), "rt_acr_poll"],
    [sym("lbl"), ".Ldisp"],
    [sym("adr-lbl"), 16n, "xjtbl_9"],
    [sym("ldr-rx"), 16n, 16n, 0n, 1n],
    [sym("br"), 16n],
    [sym("lbl"), "xjta_1"],
    [sym("ret")],
    [sym("lbl"), "xjtb_2"],
    [sym("b"), ".Ldisp"]
  ];
  const _m5 = xaAcrA64StExpectCfgErrJt("jtbl-missing-table", "f_jt_missing", m5Ir, xaSbPut("xjtbl_1", ["xjtb_2"], new Map()), "missing from .data metadata");
  const _m5e = xaAcrA64StExpectCfgErrJt("jtbl-missing-table-empty-map", "f_jt_missing", m5Ir, new Map(), "missing from .data metadata");
  const dtOk = xaAcrVerifyPostRaCfgA64("f_dead_tramp", [
    [sym("lbl"), "f_dead_tramp"],
    [sym("bl"), "rt_acr_poll"],
    [sym("subs-i"), 0n, 0n, 7n],
    [sym("bcond"), "ne", 90000040n],
    [sym("b"), 90000042n],
    [sym("lbl"), 90000039n],
    [sym("b"), 90000040n],
    [sym("lbl"), 90000042n],
    [sym("b"), "other_fn"],
    [sym("lbl"), 90000040n],
    [sym("bl"), "rt_b_map_get_raw"],
    [sym("b"), 90000042n]
  ]);
  const jtOk = xaAcrVerifyPostRaCfgA64Opts("f_jt", [
    [sym("lbl"), "f_jt"],
    [sym("bl"), "rt_acr_poll"],
    [sym("adr-lbl"), 16n, "xjtbl_1"],
    [sym("ldr-rx"), 16n, 16n, 0n, 1n],
    [sym("br"), 16n],
    [sym("lbl"), "xjtb_2"],
    [sym("b"), "other_fn"],
    [sym("lbl"), "xjtb_3"],
    [sym("ret")]
  ], xaSbPut("xjtbl_1", ["xjtb_2", "xjtb_3"], new Map()));
  if ((!(pairp(pOk) &&
    al_truthy(head(pOk)) &&
    pairp(dtOk) &&
    al_truthy(head(dtOk)) &&
    pairp(jtOk) &&
    al_truthy(head(jtOk))))) {
    throw new Error("acr-a64-selftest: positive CFG check failed");
  } else {
    return true;
  }
}

/** Check frame-byte accounting, max-frame patching, and object target acceptance. */
// local
/** @caps !try */
function xaAcrA64StFrameGuard(): unknown {
  const fgIr = [
    [sym("lbl"), "xfn_fg"],
    [sym("ldr-x"), 16n, 28n, 504n],
    [sym("cmp-sp"), 31n, 16n],
    [sym("bcond"), "ls", "rt_sb_stack_err"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("sub-i"), 31n, 31n, 4095n],
    [sym("sub-i12"), 31n, 31n, 2n],
    [sym("bl"), "rt_acr_poll"],
    [sym("ret")]
  ];
  const fb = xaAcrA64UserFrameBytes(fgIr, 16n);
  const expectedFb = (16n + (16n + (4095n + 8192n)));
  const mf = xaAcrA64MaxFrame(xaAcrA64MaxFrame(0n, fgIr), [[sym("ret")]]);
  const dn = xaNormInsts(xaAcrRtDataIr());
  const pd = xaAcrA64PatchMaxFrame(dn, 54321n, null);
  const miss = xaTry(
    (() => {
      return xaAcrA64PatchMaxFrame([[0n, "acr_other"], [46n, 0n]], 1n, null);
    })
  );
  const missNil = xaTry(
    (() => {
      return xaAcrA64PatchMaxFrame(null, 1n, null);
    })
  );
  const badQ = xaTry(
    (() => {
      return xaAcrA64PatchMaxFrame([[0n, "acr_max_frame"], [0n, "other"]], 1n, null);
    })
  );
  const badExt = xaTry(
    (() => {
      return xaAcrA64UserFrameBytes([[sym("sub-ext"), 31n, 31n, 16n]], 16n);
    })
  );
  const badAext = xaTry(
    (() => {
      return xaAcrA64UserFrameBytes([[sym("add-ext"), 31n, 31n, 16n]], 16n);
    })
  );
  const badSubr = xaTry(
    (() => {
      return xaAcrA64UserFrameBytes([[sym("sub-r"), 31n, 31n, 16n]], 16n);
    })
  );
  const badSubsi = xaTry(
    (() => {
      return xaAcrA64UserFrameBytes([[sym("subs-i"), 31n, 31n, 16n]], 16n);
    })
  );
  const badSubsi12 = xaTry(
    (() => {
      return xaAcrA64UserFrameBytes([[sym("subs-i12"), 31n, 31n, 1n]], 16n);
    })
  );
  const badFlt = xaTry(
    (() => {
      return xaAcrA64UserFrameBytes([[sym("sub-i"), 31n, 31n, 0.5]], 16n);
    })
  );
  const badNeg = xaTry(
    (() => {
      return xaAcrA64UserFrameBytes([[sym("sub-i"), 31n, 31n, -16n]], 16n);
    })
  );
  const badOvf = xaTry(
    (() => {
      return xaAcrA64UserFrameBytes([[sym("sub-i12"), 31n, 31n, 1n]], 1073741824n);
    })
  );
  const okAnd = xaTry(
    (() => {
      return xaAcrA64CheckObjTarget("aarch64-linux-android");
    })
  );
  const okAnd2 = xaTry(
    (() => {
      return xaAcrA64CheckObjTarget("arm64-android");
    })
  );
  const badX64 = xaTry(
    (() => {
      return xaAcrA64CheckObjTarget("x86-64-linux");
    })
  );
  const badWasm = xaTry(
    (() => {
      return xaAcrA64CheckObjTarget("wasm32-wasi");
    })
  );
  if ((!(vecp(okAnd) &&
    al_eq(al_at(okAnd, 0n), sym("ok")) &&
    al_truthy(xaTgtAndroidP(al_at(okAnd, 1n)))))) {
    throw new Error("acr-a64-selftest: aarch64-linux-android rejected by xa-acr-a64-check-obj-target");
  } else if ((!(vecp(okAnd2) &&
    al_eq(al_at(okAnd2, 0n), sym("ok")) &&
    al_truthy(xaTgtAndroidP(al_at(okAnd2, 1n)))))) {
    throw new Error("acr-a64-selftest: arm64-android alias rejected by xa-acr-a64-check-obj-target");
  } else if ((vecp(badX64) && al_eq(al_at(badX64, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: x86-64-linux accepted by xa-acr-a64-check-obj-target");
  } else if ((vecp(badWasm) && al_eq(al_at(badWasm, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: wasm32-wasi accepted by xa-acr-a64-check-obj-target");
  } else if ((!(al_equal(fb, expectedFb)))) {
    throw new Error(("acr-a64-selftest: frame bytes " + (al_str(fb) + (" != " + al_str(expectedFb)))));
  } else if ((!(al_equal(mf, expectedFb)))) {
    throw new Error(("acr-a64-selftest: max frame " + (al_str(mf) + (" != " + al_str(expectedFb)))));
  } else if ((!(al_truthy(xaAcrCQuadAfterP(pd, "acr_max_frame", 54321n))))) {
    throw new Error("acr-a64-selftest: acr_max_frame was not patched");
  } else if ((vecp(miss) && al_eq(al_at(miss, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: missing acr_max_frame label accepted");
  } else if ((vecp(missNil) && al_eq(al_at(missNil, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: nil .data accepted");
  } else if ((vecp(badQ) && al_eq(al_at(badQ, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: non-quad successor accepted");
  } else if ((vecp(badExt) && al_eq(al_at(badExt, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: dynamic sub-ext sp update accepted");
  } else if ((vecp(badAext) && al_eq(al_at(badAext, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: dynamic add-ext sp update accepted");
  } else if ((vecp(badSubr) && al_eq(al_at(badSubr, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: dynamic sub-r sp update accepted");
  } else if ((vecp(badSubsi) && al_eq(al_at(badSubsi, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: dynamic subs-i sp update accepted");
  } else if ((vecp(badSubsi12) && al_eq(al_at(badSubsi12, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: dynamic subs-i12 sp update accepted");
  } else if ((vecp(badFlt) && al_eq(al_at(badFlt, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: fractional f64 immediate accepted");
  } else if ((vecp(badNeg) && al_eq(al_at(badNeg, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: negative sub-i immediate accepted");
  } else if ((vecp(badOvf) && al_eq(al_at(badOvf, 0n), sym("ok")))) {
    throw new Error("acr-a64-selftest: >1GiB frame overflow accepted");
  } else {
    return true;
  }
}

/** Verify AArch64 inline preemption fast-path acceptance and fail-closed mutation rejection. */
// local
/** @caps !try */
function xaAcrA64StInlinePoll(): unknown {
  const loopSrc = [
    [sym("lbl"), "xfn_a64_ip"],
    [sym("bl"), "rt_acr_poll"],
    [sym("lbl"), ".Lhdr"],
    [sym("bl"), "rt_acr_poll"],
    [sym("subs-i"), 0n, 0n, 1n],
    [sym("bcond"), "ne", ".Lhdr"],
    [sym("ret")]
  ];
  const inIr = xaAcrInlinePollA64(loopSrc, "a64_ip");
  const ok = xaAcrVerifyPostRaCfgA64("a64_ip", inIr);
  if ((!(pairp(ok) && al_eq(head(ok), true)))) {
    throw new Error("acr-a64-selftest: valid AArch64 inline poll loop rejected");
  }
  xaAcrA64StExpectCfgErr("a64-inline-wrong-off", "a64_ip_off", [
    [sym("lbl"), "xfn_a64_bo"],
    [sym("add-i12"), 16n, 28n, 31n],
    [sym("ldr-x"), 17n, 16n, 0n],
    [sym("subs-i"), 17n, 17n, 1n],
    [sym("str-x"), 17n, 16n, 0n],
    [sym("bcond"), "le", ".Lacr_p_0"],
    [sym("lbl"), ".Lacr_pr_0"],
    [sym("b"), "xfn_other"],
    [sym("lbl"), ".Lacr_p_0"],
    [sym("bl"), "rt_acr_poll_slow"],
    [sym("b"), ".Lacr_pr_0"]
  ]);
  xaAcrA64StExpectCfgErr("a64-inline-wrong-cc", "a64_ip_cc", [
    [sym("lbl"), "xfn_a64_cc"],
    [sym("add-i12"), 16n, 28n, 30n],
    [sym("ldr-x"), 17n, 16n, 0n],
    [sym("subs-i"), 17n, 17n, 1n],
    [sym("str-x"), 17n, 16n, 0n],
    [sym("bcond"), "lt", ".Lacr_p_0"],
    [sym("lbl"), ".Lacr_pr_0"],
    [sym("b"), "xfn_other"],
    [sym("lbl"), ".Lacr_p_0"],
    [sym("bl"), "rt_acr_poll_slow"],
    [sym("b"), ".Lacr_pr_0"]
  ]);
  xaAcrA64StExpectCfgErr("a64-inline-wrong-callee", "a64_ip_cal", [
    [sym("lbl"), "xfn_a64_cal"],
    [sym("add-i12"), 16n, 28n, 30n],
    [sym("ldr-x"), 17n, 16n, 0n],
    [sym("subs-i"), 17n, 17n, 1n],
    [sym("str-x"), 17n, 16n, 0n],
    [sym("bcond"), "le", ".Lacr_p_0"],
    [sym("lbl"), ".Lacr_pr_0"],
    [sym("b"), "xfn_other"],
    [sym("lbl"), ".Lacr_p_0"],
    [sym("bl"), "rt_acr_self"],
    [sym("b"), ".Lacr_pr_0"]
  ]);
  xaAcrA64StExpectCfgErr("a64-inline-missing-str", "a64_ip_str", [
    [sym("lbl"), "xfn_a64_str"],
    [sym("add-i12"), 16n, 28n, 30n],
    [sym("ldr-x"), 17n, 16n, 0n],
    [sym("subs-i"), 17n, 17n, 1n],
    [sym("bcond"), "le", ".Lacr_p_0"],
    [sym("lbl"), ".Lacr_pr_0"],
    [sym("b"), "xfn_other"],
    [sym("lbl"), ".Lacr_p_0"],
    [sym("bl"), "rt_acr_poll_slow"],
    [sym("b"), ".Lacr_pr_0"]
  ]);
  xaAcrA64StExpectCfgErr("a64-inline-wrong-res", "a64_ip_res", [
    [sym("lbl"), "xfn_a64_res"],
    [sym("add-i12"), 16n, 28n, 30n],
    [sym("ldr-x"), 17n, 16n, 0n],
    [sym("subs-i"), 17n, 17n, 1n],
    [sym("str-x"), 17n, 16n, 0n],
    [sym("bcond"), "le", ".Lacr_p_0"],
    [sym("lbl"), ".Lacr_pr_0"],
    [sym("b"), "xfn_other"],
    [sym("lbl"), ".Lacr_p_0"],
    [sym("bl"), "rt_acr_poll_slow"],
    [sym("b"), ".Lother"],
    [sym("lbl"), ".Lother"],
    [sym("ret")]
  ]);
  return true;
}

/** Verify AArch64 ACR manifests and runtime lowering, then check CFG and frame guards. */
/** @caps (!jit !io !try) */
export function xaAcrSelftestA64(): unknown {
  xaAcrA64StAndroid();
  xaAcrA64StDarwin();
  const a64AsmIr = xaAcrA64FullAsmIr();
  const man = xaAcrA64Manifest(a64AsmIr);
  const vr = xaAcrValidateManifest(man);
  if ((!al_truthy(xaAcrOkP(vr)))) {
    throw new Error(("acr-a64-selftest: manifest validation failed: " + tail(vr)));
  } else {
    const vv = tail(vr);
    const optData = nth(0n, vv);
    const optRforms = nth(1n, vv);
    const optSigs = nth(2n, vv);
    const stockRaw = xaAirRtFullRawAndLblMap();
    const mergedSigs = xaAcrMergeMap(optSigs, nth(2n, stockRaw));
    const optFns0 = xaAirRtLowerRoutines(optRforms, "aarch64", mergedSigs);
    const optFns = xaAirLFixEffectsOpts(optFns0, true);
    const _asmOk = xaAcrA64CheckAsmCalls(optFns, xaAcrManAsmRoots(man));
    const optLmod = xaAirMkMod(xaAcrManName(man), optData, optFns, ["privileged"]);
    const ver = xaAirVerifyModOpts(optLmod, true);
    if ((nth(0n, ver) === null)) {
      throw new Error(("acr-a64-selftest: AIR verify failed: " + xaBeA64JoinErrs(nth(1n, ver))));
    } else {
      const _cfg = xaAcrA64StCfgCases();
      const _ip = xaAcrA64StInlinePoll();
      const _frame = xaAcrA64StFrameGuard();
      return ("acr-a64-selftest ok (" + al_str(xaListLen(optFns)) + " aarch64 routines, " + al_str(xaListLen(xaAcrManAsmRoots(man))) + " asm roots, CFG + frame-guard verified)");
    }
  }
}

