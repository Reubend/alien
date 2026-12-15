// [Alien pure view (ts) | 5 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}

/**
 * Execute all 29 built-in self-test suites (kernel forgeries, contracts, ADTs, modules, gaps, hardening, equiv, reader, CG,
 * or-hygiene, W2 aliases/poly containers, types-audit soundness, else/or patterns, T7 types/effects, R6, typed lets, W8
 * fixes, T9A unions/pid/&rest, trap model, contract guards, R29 contract-mode exploits, R32 and R34 contract/trap-model gaps,
 * T9B effects & length vecs, T9C traits/impls/constrained generics, T11 exact int/num, module traits & traits v2,
 * T12 singleton symbol unions & exhaustive case, polymorphic length-indexed vectors, refinement aliases,
 * T15 multi-parameter traits, associated types and typed structural records,
 * T18D container-element refinements and open records, T18A record/type patterns), plus the Wave-T18 `&` borrow erasure suite
 * and the Wave-T21 closed-world dyn and inline-refinement suite.
 */
/** @caps (!io !fs-ro !try) */
export function xanRunSelfTest(): unknown {
  const t0 = sysTimeNs();
  const p1 = xanStKernelForgeries();
  const p2 = xanStContracts();
  const p3 = xanStRecAdt();
  const p4 = xanStModulesLawsParity();
  const p5 = xanStIntGaps();
  const p6 = xanStHardening();
  const p7 = xanStOptEquiv();
  const p8 = xanStReader();
  const p9 = xanStCallGraph();
  const p10 = xanStR5OrHygiene();
  const p11 = xanStW2AliasesPolyContainers();
  const p12 = xanStTypesAuditSoundness();
  const p13 = xanStElseOrPatterns();
  const p14 = xanStT7Types();
  const p15 = xanStR6SoundnessAndRegressions();
  const p16 = xanStTypedLets();
  const p17 = xanStW8BugFixes();
  const p18 = xanStT9aUnionsPidRest();
  const p19 = xanStEquivTrapModel();
  const p20 = xanStContractGuards();
  const p21 = xanStR29ContractMode();
  const p22 = xanStR32ContractEquiv();
  const p23 = xanStR34ContractEquiv();
  const p24 = xanStT9bEffDataAndLenVecs();
  const p25 = xanStT9cTraitsConstrainedGenerics();
  const p26 = xanStT11IntNumModtraitsV2();
  const p27 = xanStT12SymPolyvecRefine();
  const p28 = xanStT15TraitsRecords();
  const p29 = xanStT18ContainerRefOpenRec();
  const p30 = xanStT18aPatterns();
  const pt18c = xanStT18cBorrows();
  const pt21 = xanStT21DynRefines();
  const pt21a = xanStT21aNewtypes();
  const pdeep = xanStDeepVcScaling();
  const pfs = (
    al_bool((!al_truthy(xanRegularFileP("/dev/null")))) &&
    al_bool((!al_truthy(xanRegularFileP("/nonexistent_xan_reg_probe"))))
  );
  const ok = (
    al_truthy(p1)
      ? (
        al_truthy(p2)
          ? (
            al_truthy(p3)
              ? (
                al_truthy(p4)
                  ? (
                    al_truthy(p5)
                      ? (
                        al_truthy(p6)
                          ? (
                            al_truthy(p7)
                              ? (
                                al_truthy(p8)
                                  ? (
                                    al_truthy(p9)
                                      ? (
                                        al_truthy(p10)
                                          ? (
                                            al_truthy(p11)
                                              ? (
                                                al_truthy(p12)
                                                  ? (
                                                    al_truthy(p13)
                                                      ? (
                                                        al_truthy(p14)
                                                          ? (
                                                            al_truthy(p15)
                                                              ? (
                                                                al_truthy(p16)
                                                                  ? (
                                                                    al_truthy(p17)
                                                                      ? (
                                                                        al_truthy(p18)
                                                                          ? (
                                                                            al_truthy(p19)
                                                                              ? (
                                                                                al_truthy(p20)
                                                                                  ? (
                                                                                    al_truthy(p21)
                                                                                      ? (
                                                                                        al_truthy(p22)
                                                                                          ? (
                                                                                            al_truthy(p23)
                                                                                              ? (
                                                                                                al_truthy(p24)
                                                                                                  ? (
                                                                                                    al_truthy(p25)
                                                                                                      ? (
                                                                                                        al_truthy(p26)
                                                                                                          ? (
                                                                                                            al_truthy(p27)
                                                                                                              ? (
                                                                                                                al_truthy(p28)
                                                                                                                  ? (
                                                                                                                    al_truthy(p29)
                                                                                                                      ? (
                                                                                                                        al_truthy(p30)
                                                                                                                          ? (
                                                                                                                            al_truthy(pt18c)
                                                                                                                              ? (al_truthy(pt21) ? (al_truthy(pt21a) ? (al_truthy(pdeep) ? pfs : null) : null) : null)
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
  );
  const ms = xanFormatMs((sysTimeNs() - t0));
  print(((al_truthy(ok) ? "SELF-TEST ALL PASSED in " : "SELF-TEST FAILED in ") + ms + " ms"));
  if (al_truthy(ok)) {
    return 0n;
  } else {
    return 1n;
  }
}

/**
 * CLI Argument Parsing & Exported Entrypoint
 * Print CLI usage and summary for alien-verify.
 */
/** @caps !io */
export function xanPrintHelp(): unknown {
  print("Usage: alien-verify --file <path> [--equiv-orig <orig.aln>] [--json] [--stats] | --self-test | --help");
  print("  Pure-Alien certifying formal verifier (0 Lean, 0 Python, 0 libc).");
  print("  Checks purity, caps, types, match exhaustiveness, contracts, termination, laws &");
  print("  optimizer equivalence via an untrusted LIA/CC/poly solver gated by an independent kernel.");
  return 0n;
}

/** Parse CLI flags (--file, --equiv-orig, --json, --stats, --self-test, --help) into an options map. */
export function xanParseArgs(args: XanStrlist, opts: ReadonlyMap<string, unknown>): XanRespair {
  if ((args === null)) {
    return cons(true, opts);
  } else {
    const a = head(args);
    const rest = tail(args);
    if ((al_equal(a, "--help") || al_equal(a, "-h"))) {
      return xanParseArgs(rest, mapPut(opts, "help", true));
    } else if (al_equal(a, "--self-test")) {
      return xanParseArgs(rest, mapPut(opts, "self-test", true));
    } else if (al_equal(a, "--json")) {
      return xanParseArgs(rest, mapPut(opts, "json", true));
    } else if (al_equal(a, "--stats")) {
      return xanParseArgs(rest, mapPut(opts, "stats", true));
    } else if (al_equal(a, "--file")) {
      if ((rest === null)) {
        return cons(null, "--file requires a path");
      } else if ((!(al_map_get_or(opts, "file", null) === null))) {
        return cons(null, "duplicate --file option");
      } else {
        return xanParseArgs(tail(rest), mapPut(opts, "file", head(rest)));
      }
    } else if (al_equal(a, "--equiv-orig")) {
      if ((rest === null)) {
        return cons(null, "--equiv-orig requires a path");
      } else if ((!(al_map_get_or(opts, "equiv-orig", null) === null))) {
        return cons(null, "duplicate --equiv-orig option");
      } else {
        return xanParseArgs(tail(rest), mapPut(opts, "equiv-orig", head(rest)));
      }
    } else {
      return xanErrCat("unknown argument: ", a);
    }
  }
}

/** Read a regular file under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`. */
// local
/** @caps (!fs-ro !try) */
function xanSafeReadFile(fp: string): XanRespair {
  const rd = xaTry(
    (() => {
      return readFile(fp);
    })
  );
  if ((vecp(rd) && al_eq(al_at(rd, 0n), sym("ok")))) {
    return cons(true, al_at(rd, 1n));
  } else {
    return cons(null, ("cannot read input file: " + fp));
  }
}

/** Exported CLI entrypoint dispatching help, self-test, single-file verification, and --equiv-orig equivalence modes. */
/** @caps (!io !fs-ro !try) */
export function xaCliMain(): unknown {
  const t0 = sysTimeNs();
  const argv = sysArgv();
  const args = ((argv === null) ? null : tail(argv));
  if ((args === null)) {
    return xanPrintHelp();
  } else {
    const pr = xanParseArgs(args, new Map());
    if ((head(pr) === null)) {
      return xanErr(tail(pr));
    } else {
      const opts = tail(pr);
      if (al_truthy(al_map_get_or(opts, "help", null))) {
        return xanPrintHelp();
      } else if (al_truthy(al_map_get_or(opts, "self-test", null))) {
        if ((al_truthy(al_map_get_or(opts, "file", null)) ||
          al_truthy(al_map_get_or(opts, "equiv-orig", null)) ||
          al_truthy(al_map_get_or(opts, "json", null)) ||
          al_truthy(al_map_get_or(opts, "stats", null)))) {
          return xanErr("--self-test cannot be combined with --file, --equiv-orig, --json, or --stats");
        } else {
          return xanRunSelfTest();
        }
      } else {
        const fp = al_map_get_or(opts, "file", null);
        const origFp = al_map_get_or(opts, "equiv-orig", null);
        if ((fp === null)) {
          return xanErr("missing --file <path> (or --self-test)");
        } else if ((!al_truthy(xanRegularFileP(fp)))) {
          return xanErr(("input file not found: " + fp));
        } else if (((!(origFp === null)) && (!al_truthy(xanRegularFileP(origFp))))) {
          return xanErr(("original file not found: " + origFp));
        } else if ((!(origFp === null))) {
          const rdOrig = xanSafeReadFile(origFp);
          const rdOpt = (al_truthy(head(rdOrig)) ? xanSafeReadFile(fp) : rdOrig);
          const er = (al_truthy(head(rdOpt)) ? xanVerifyOptEquiv(tail(rdOrig), tail(rdOpt)) : rdOpt);
          const ms = xanFormatMs((sysTimeNs() - t0));
          if ((head(er) === null)) {
            if (al_truthy((opts.get("json") ?? null))) {
              print(("{\"ok\":false,\"stage\":\"verify-native-equiv\",\"orig\":" + xanJsonStr(origFp) + ",\"file\":" + xanJsonStr(fp) + ",\"error\":" + xanJsonStr(tail(er)) + ",\"ms\":" + ms + "}"));
              return 1n;
            } else {
              return xanErr(tail(er));
            }
          } else {
            const v = tail(er);
            const dcnt = al_at(v, 0n);
            const rwcnt = al_at(v, 1n);
            const vcnt = al_at(v, 2n);
            const ccnt = al_at(v, 3n);
            if (al_truthy((opts.get("json") ?? null))) {
              print(("{\"ok\":true,\"stage\":\"verify-native-equiv\",\"orig\":" + xanJsonStr(origFp) + ",\"file\":" + xanJsonStr(fp) + ",\"defuns\":" + al_str(dcnt) + ",\"rewritten\":" + al_str(rwcnt) + ",\"vcs\":" + al_str(vcnt) + ",\"kernel_certs\":" + al_str(ccnt) + ",\"ms\":" + ms + "}"));
            } else {
              print(("VERIFY-NATIVE-EQUIV OK defuns=" + al_str(dcnt) + " rewritten=" + al_str(rwcnt) + " vcs=" + al_str(vcnt) + " kernel_certs=" + al_str(ccnt) + " ms=" + ms));
            }
            return 0n;
          }
        } else {
          const rd = xanSafeReadFile(fp);
          const vr = (al_truthy(head(rd)) ? xanVerifySource(tail(rd)) : rd);
          const ms = xanFormatMs((sysTimeNs() - t0));
          if ((head(vr) === null)) {
            if (al_truthy((opts.get("json") ?? null))) {
              print(("{\"ok\":false,\"stage\":\"verify-native\",\"file\":" + xanJsonStr(fp) + ",\"error\":" + xanJsonStr(tail(vr)) + ",\"ms\":" + ms + "}"));
              return 1n;
            } else {
              return xanErr(tail(vr));
            }
          } else {
            const v = tail(vr);
            const dcnt = al_at(v, 0n);
            const scnt = al_at(v, 1n);
            const lcnt = al_at(v, 2n);
            const vcnt = al_at(v, 3n);
            const ccnt = al_at(v, 4n);
            if (al_truthy((opts.get("json") ?? null))) {
              print(("{\"ok\":true,\"stage\":\"verify-native\",\"file\":" + xanJsonStr(fp) + ",\"backend\":\"native\",\"defuns\":" + al_str(dcnt) + ",\"specs\":" + al_str(scnt) + ",\"laws\":" + al_str(lcnt) + ",\"vcs\":" + al_str(vcnt) + ",\"kernel_certs\":" + al_str(ccnt) + ",\"ms\":" + ms + "}"));
            } else {
              print(("VERIFY-NATIVE OK defuns=" + al_str(dcnt) + " specs=" + al_str(scnt) + " laws=" + al_str(lcnt) + " vcs=" + al_str(vcnt) + " kernel_certs=" + al_str(ccnt) + " ms=" + ms));
            }
            return 0n;
          }
        }
      }
    }
  }
}

