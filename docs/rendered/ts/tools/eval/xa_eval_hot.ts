// [Alien pure view (ts) | 91 fns, 0 structs | 43 effectful]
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** The monomorphization chain cap, shared with xa-tr-depth-cap in src/xa_comp_traits.aln. */
export function xaeXatDepthCap(): unknown {
  return 16n;
}

/** Adds the still unseen constrained generics one instance calls to the next breadth-first frontier. */
export function xaeXatExpandOne(calls: unknown, seen: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(calls))) {
    return [acc, seen];
  } else {
    const nm = head(calls);
    if ((seen.has(nm) || ((smap.get(stringToSymbol(("__xat_gcons:" + nm))) ?? null) === null))) {
      return xaeXatExpandOne(tail(calls), seen, smap, acc);
    } else {
      return xaeXatExpandOne(tail(calls), mapPut(seen, nm, true), smap, cons(nm, acc));
    }
  }
}

/** Expands a whole frontier into the instances it newly requires. */
export function xaeXatExpand(frontier: unknown, seen: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(frontier))) {
    return [acc, seen];
  } else {
    const [a2, s2] = xaeXatExpandOne((smap.get(stringToSymbol(("__xat_gcalls:" + head(frontier)))) ?? null), seen, smap, acc);
    return xaeXatExpand(tail(frontier), s2, smap, a2);
  }
}

/**
 * Walks the specialization chain breadth first, failing closed past the depth cap exactly as the compiler's
 * instantiation worklist does (an instance already queued is memoized and never deepens the chain).
 */
export function xaeXatBfs(frontier: unknown, d: bigint, seen: unknown, smap: unknown): unknown {
  if ((!pairp(frontier))) {
    return true;
  } else if ((d > xaeXatDepthCap())) {
    return xaeRaise(("Type error: trait specialization depth exceeded while instantiating " + head(frontier)));
  } else {
    const [nf, ns] = xaeXatExpand(frontier, seen, smap, null);
    return xaeXatBfs(nf, al_wrap((d + 1n)), ns, smap);
  }
}

/** Seeds the chain walk with the instances one def requests directly, each at depth 1. */
export function xaeXatRoots(calls: unknown, seen: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(calls))) {
    return xaeXatBfs(acc, 1n, seen, smap);
  } else {
    const nm = head(calls);
    if ((seen.has(nm) || ((smap.get(stringToSymbol(("__xat_gcons:" + nm))) ?? null) === null))) {
      return xaeXatRoots(tail(calls), seen, smap, acc);
    } else {
      return xaeXatRoots(tail(calls), mapPut(seen, nm, true), smap, cons(nm, acc));
    }
  }
}

/** Stores one `__xat_` registry entry in the type metadata map. */
export function xaeXatPut(smap: unknown, k: string, v: unknown): unknown {
  return mapPut(smap, stringToSymbol(k), v);
}

/** Recognizes top-level declaration and progn forms that are audited by their own handlers rather than as bare expressions. */
export function xaeXatDeclHeadP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (() => {
            const hn = stringDowncase(al_str(head(f)));
            return (
              al_equal(hn, "defun") ||
              (
                al_equal(hn, "defun-local") ||
                (
                  al_equal(hn, "def") ||
                  (
                    al_equal(hn, "def-") ||
                    (
                      al_equal(hn, "struct") ||
                      (
                        al_equal(hn, "defstruct") ||
                        (
                          al_equal(hn, "data") ||
                          (
                            al_equal(hn, "type") ||
                            (
                              al_equal(hn, "trait") ||
                              (
                                al_equal(hn, "impl") ||
                                (
                                  al_equal(hn, "export") ||
                                  (
                                    al_equal(hn, "extern-c") ||
                                    (
                                      al_equal(hn, "export-c") ||
                                      (
                                        al_equal(hn, "defmacro") ||
                                        (
                                          al_equal(hn, "progn") ||
                                          (al_equal(hn, "__xa_mod_priv_meta") || al_equal(hn, "__xa_type_meta"))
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
          })()
          : null
      )
      : null
  );
}

/** Collects optional refinement predicates from a parameter list so load-time trait audits check them too. */
export function xaeXatParamPreds(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaeXatParamPreds(tail(ps), ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) ? cons(nth(2n, p), acc) : acc));
  }
}

/** Collects type-parameter names from a raw `(name a (b Trait) !e ...)` def header into a lowercase set. */
export function xaeXatHdrTpsetLoop(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else {
    const x = head(xs);
    return xaeXatHdrTpsetLoop(tail(xs), ((symbolp(x) && (!(x === null)) && (!al_truthy(xaeSymBangP(x)))) ? mapPut(acc, stringDowncase(al_str(x)), true) : ((pairp(x) && symbolp(head(x)) && (!(head(x) === null)) && (!al_truthy(xaeSymBangP(head(x))))) ? mapPut(acc, stringDowncase(al_str(head(x))), true) : acc)));
  }
}

/**
 * Prescans one top-level `def`/`def-`/`defun`/`defun-local` signature into `smap` before evaluation,
 * recording every user-defined function under `__xat_fn:<name>` (and `__xat_noret:<name>` when untyped)
 * so user defs shadowing builtins (including forward defs) never fall back to builtin return types.
 */
export function xaeXatPrescanDef(f: unknown, smap: unknown): unknown {
  if (((!pairp(tail(f))) || (!pairp(tail(tail(f)))) || (!pairp(tail(tail(tail(f))))))) {
    return smap;
  } else {
    const hdr = head(tail(f));
    const fname = ((symbolp(hdr) && (!(hdr === null))) ? hdr : ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null))) ? head(hdr) : null));
    if ((fname === null)) {
      return smap;
    } else {
      const low = stringDowncase(al_str(fname));
      const tpset = (pairp(hdr) ? xaeXatHdrTpsetLoop(tail(hdr), new Map()) : xaeImplicitTpset(smap));
      const after = tail(tail(tail(f)));
      const hasRet = (
        pairp(after) &&
        (
          symbolp(head(after)) &&
          (
            al_equal(stringDowncase(al_str(head(after))), "->") &&
            (pairp(tail(after)) && pairp(tail(tail(after))))
          )
        )
      );
      const rty = (
        (al_truthy(hasRet) &&
          (symbolp(head(tail(after))) || al_truthy(xaeProperListP(head(tail(after))))))
          ? (() => {
            const rpair = xaeSplitRetRefinement(head(tail(after)), smap, tpset);
            return xaeXatDeclTyname(head(rpair), tpset, smap);
          })()
          : ""
      );
      const s0 = xaeXatPut(smap, ("__xat_fn:" + low), rty);
      if (al_truthy(hasRet)) {
        return s0;
      } else {
        return xaeXatPut(s0, ("__xat_noret:" + low), true);
      }
    }
  }
}

/**
 * Prescans all top-level user definitions (unwrapping `progn` and `__xa_mod_top`) before evaluation,
 * matching the compiler's `xa-tr-collect-sigs` pre-pass.
 */
export function xaeXatPrescanDefs(forms: unknown, smap: unknown): unknown {
  if ((!pairp(forms))) {
    return smap;
  } else {
    const f = head(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xaeXatPrescanDefs(tail(forms), smap);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-"))) {
        return xaeXatPrescanDefs(tail(forms), xaeXatPrescanDef(f, smap));
      } else if ((al_equal(hn, "extern-c") &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)))) {
        return xaeXatPrescanDefs(tail(forms), xaeXatPut(smap, ("__xat_fn:" + stringDowncase(al_str(head(tail(f))))), ""));
      } else if ((al_equal(hn, "progn") && al_truthy(xaeProperListP(f)))) {
        return xaeXatPrescanDefs(tail(forms), xaeXatPrescanDefs(tail(f), smap));
      } else if ((al_equal(hn, "__xa_mod_top") && pairp(tail(f)) && pairp(tail(tail(f))))) {
        return xaeXatPrescanDefs(tail(forms), xaeXatPrescanDefs([nth(2n, f)], smap));
      } else {
        return xaeXatPrescanDefs(tail(forms), smap);
      }
    }
  }
}

/**
 * Records the metadata both audits read (which defs are untyped, concrete return types, and the constraints,
 * parameters and call edges of each constrained generic) and runs static trait/generic audits over the def just added.
 */
export function xaeXatRegisterDef(fname: string, cns: unknown, params: unknown, tpset: unknown, hasRet: boolean, rawret: unknown, reqs: unknown, ens: unknown, decs: unknown, body: unknown, genv: unknown): unknown {
  const low = stringDowncase(al_str(fname));
  const smap = xaeGenvStructs(genv);
  const gen = al_bool((!(cns === null)));
  const anyGen = al_bool((!((smap.get(sym("__xat_any_gen")) ?? null) === null)));
  const anyTr = al_bool((!((smap.get(sym("__xat_any_trait")) ?? null) === null)));
  const need = (al_truthy(gen) ? gen : anyGen);
  const rty = (al_truthy(hasRet) ? xaeXatDeclTyname(rawret, tpset, smap) : "");
  const heads = (al_truthy(need) ? xaeXatHeadsAll(body) : null);
  const _au = (
    (al_truthy(anyGen) || al_truthy(anyTr))
      ? xaeXatAuditDefParts(
        body,
        reqs,
        ens,
        decs,
        xaeXatShadowParams(params, new Map(), tpset, smap),
        rty,
        smap,
        null
      )
      : true
  );
  const _dc = (al_truthy(need) ? xaeXatRoots(heads, new Map(), smap, null) : true);
  const s0 = xaeXatPut(smap, ("__xat_fn:" + low), rty);
  const s1 = (
    al_truthy(hasRet)
      ? mapDel(s0, stringToSymbol(("__xat_noret:" + low)))
      : xaeXatPut(s0, ("__xat_noret:" + low), true)
  );
  const s2 = (
    (!al_truthy(gen))
      ? s1
      : xaeXatPut(xaeXatPut(xaeXatPut(mapPut(s1, sym("__xat_any_gen"), true), ("__xat_gcons:" + low), cns), ("__xat_gparams:" + low), params), ("__xat_gcalls:" + low), heads)
  );
  if (al_eq(s2, smap)) {
    return genv;
  } else {
    return xaeGenvWithStructs(genv, s2);
  }
}

/** Audits one top-level `def`/`defun`/`def-`/`defun-local` form during the post-load whole-program pass. */
export function xaeXatAuditTopDef(f: unknown, smap: unknown): unknown {
  if (((!pairp(tail(f))) || (!pairp(tail(tail(f)))) || (!pairp(tail(tail(tail(f))))))) {
    return true;
  } else {
    const args = tail(f);
    const hinfo = xaeParseFnHdr(head(args));
    const tpset = (pairp(head(args)) ? al_at(hinfo, 2n) : xaeImplicitTpset(smap));
    const effset = al_at(hinfo, 4n);
    const params = head(tail(args));
    const after = tail(tail(args));
    const hasRet = (
      pairp(after) &&
      (
        symbolp(head(after)) &&
        (
          al_equal(stringDowncase(al_str(head(after))), "->") &&
          (pairp(tail(after)) && pairp(tail(tail(after))))
        )
      )
    );
    const rpair = (al_truthy(hasRet) ? xaeSplitRetRefinement(head(tail(after)), smap, tpset) : cons(null, null));
    const rty = (al_truthy(hasRet) ? xaeXatDeclTyname(head(rpair), tpset, smap) : "");
    const rpred = tail(rpair);
    const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
    const rem = xaeSplitDefunCap(after1, effset);
    const cinfo = xaeSplitContractsLoop(rem, null, null, null);
    const reqs = append(xaeXatParamPreds(params, null), al_at(cinfo, 0n));
    const ens0 = al_at(cinfo, 1n);
    const ens = ((rpred === null) ? ens0 : cons(rpred, ens0));
    const decs = al_at(cinfo, 2n);
    const body = al_at(cinfo, 3n);
    const sh0 = xaeXatShadowParams(params, new Map(), tpset, smap);
    if ((al_vec_get_or(hinfo, 6n, null) === null)) {
      xaeTcallChkBody(body, params, tpset, al_at(hinfo, 5n), smap);
    } else {
      true;
    }
    xaeXatAuditDefParts(body, reqs, ens, decs, sh0, rty, smap, true);
    if ((!((smap.get(sym("__xat_any_gen")) ?? null) === null))) {
      return xaeXatRoots(xaeXatHeadsAll(body), new Map(), smap, null);
    } else {
      return true;
    }
  }
}

/** Audits the method bodies of one top-level `impl` form during the post-load whole-program pass. */
export function xaeXatAuditTopImpl(dfs: unknown, smap: unknown): unknown {
  if ((!pairp(dfs))) {
    return true;
  } else {
    {
      const d = head(dfs);
      if ((pairp(d) && al_truthy(xaeImplDefHeadP(head(d))))) {
        xaeXatAuditTopDef(d, smap);
      } else {
        true;
      }
    }
    return xaeXatAuditTopImpl(tail(dfs), smap);
  }
}

/** Audits one top-level expanded form after all traits, impls, and constrained generics are registered. */
export function xaeXatAuditTopForm(f: unknown, smap: unknown): unknown {
  if ((!(pairp(f) && symbolp(head(f))))) {
    xaeXatAuditForm(f, new Map(), smap, true);
    return true;
  } else {
    const hn = stringDowncase(al_str(head(f)));
    if ((al_equal(hn, "defun") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-"))) {
      return xaeXatAuditTopDef(f, smap);
    } else if (al_equal(hn, "impl")) {
      return xaeT18bAuditTopImpl(tail(f), smap);
    } else if (al_equal(hn, "progn")) {
      return xaeXatAuditProgram(tail(f), smap);
    } else if (al_equal(hn, "__xa_mod_top")) {
      if ((pairp(tail(f)) && pairp(tail(tail(f))))) {
        return xaeXatAuditTopForm(nth(2n, f), smap);
      } else {
        return true;
      }
    } else if ((al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "trait") ||
      al_equal(hn, "export") ||
      al_equal(hn, "extern-c") ||
      al_equal(hn, "export-c") ||
      al_equal(hn, "defmacro") ||
      al_equal(hn, "__xa_mod_priv_meta") ||
      al_equal(hn, "__xa_type_meta"))) {
      return true;
    } else {
      xaeXatAuditForm(f, new Map(), smap, true);
      return true;
    }
  }
}

/** Post-load static trait/generic audit over all top-level forms once every trait, impl, and generic is registered. */
export function xaeXatAuditProgram(forms: unknown, smap: unknown): unknown {
  if ((!pairp(forms))) {
    return true;
  } else {
    xaeXatAuditTopForm(head(forms), smap);
    return xaeXatAuditProgram(tail(forms), smap);
  }
}

/** Prepends the constraint check to a constrained generic's body so every call verifies its traits first. */
export function xaeTconWrapBody(body: unknown, tspec: unknown): unknown {
  if ((tspec === null)) {
    return body;
  } else {
    return cons([sym("__xae_b_tcon_chk"), [sym("quote"), tspec]], body);
  }
}

/** Parses recv-match clauses and optional trailing ((:after ms) body...) timeout arm. */
export function xaeParseRecvClausesLoop(clauses: unknown, seenAfter: unknown, pcls: unknown, afterSpec: unknown): unknown {
  if ((clauses === null)) {
    if (((pcls === null) && (seenAfter === null))) {
      return xaeRaise("recv-match: expected at least one clause");
    } else {
      return [reverse(pcls), seenAfter, afterSpec];
    }
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xaeRaise("recv-match: invalid clause");
    } else if (al_truthy(seenAfter)) {
      return xaeRaise("recv-match: :after clause must be last");
    } else {
      const c0 = head(cl);
      if ((symbolp(c0) && al_equal(stringDowncase(al_str(c0)), ":after"))) {
        return xaeRaise("recv-match: :after clause must be ((:after timeout-ms) body...)");
      } else if ((pairp(c0) && symbolp(head(c0)) && al_equal(stringDowncase(al_str(head(c0))), ":after"))) {
        if (((!pairp(tail(c0))) || (!(tail(tail(c0)) === null)))) {
          return xaeRaise("recv-match: :after expects 1 timeout expression");
        } else {
          return xaeParseRecvClausesLoop(tail(clauses), true, pcls, cons(head(tail(c0)), tail(cl)));
        }
      } else {
        const sc = xaeSplitMatchClause(cl);
        return xaeParseRecvClausesLoop(tail(clauses), null, cons(sc, pcls), afterSpec);
      }
    }
  }
}

/** Detects whether any recv-match arm mentions an ADT variant to apply ADT pattern rules. */
export function xaeRecvMatchAdtP(pcls: unknown, smap: unknown): unknown {
  if ((pcls === null)) {
    return null;
  } else {
    const pat = al_at(head(pcls), 0n);
    if (al_truthy(xaeIsAdtMatchP([[pat]], smap))) {
      return true;
    } else {
      return xaeRecvMatchAdtP(tail(pcls), smap);
    }
  }
}

/** Checks all parsed recv-match clauses up front for duplicate pattern binders and asymmetric or-patterns. */
export function xaeRecvCheckPcls(pcls: unknown, genv: unknown, isAdt: unknown): unknown {
  if ((pcls === null)) {
    return true;
  } else {
    const npat = xaeNormTopPat(al_at(head(pcls), 0n), isAdt);
    xaePatCheckDups(npat, genv, new Map());
    xaePatCheckOrs(npat, genv);
    return xaeRecvCheckPcls(tail(pcls), genv, isAdt);
  }
}

/**
 * Walks the post-guard stash `cur` against the pre-guard FIFO envelopes `sf` (which end at the peeked envelope
 * `menv`) by envelope identity, returning `(sk-rev tail stolen)`: survivors of the skipped prefix stay tested.
 */
export function xaeRecvReconcilePrefix(sf: unknown, cur: unknown, menv: unknown, nsk: unknown): unknown {
  if ((pairp(cur) && (!(al_eq(head(sf), menv))))) {
    if (al_eq(head(cur), head(sf))) {
      return xaeRecvReconcilePrefix(tail(sf), tail(cur), menv, cons(head(cur), nsk));
    } else {
      return xaeRecvReconcilePrefix(tail(sf), cur, menv, nsk);
    }
  } else if ((pairp(cur) && al_eq(head(cur), menv))) {
    return [nsk, tail(cur), null];
  } else {
    return [nsk, cur, true];
  }
}

/**
 * Reconciles the post-guard host stash against the installed `saved` envelope list (O(1) when untouched), so
 * duplicate `eq`/`equal` messages are never confused across nested receives, rebuilds or unwinds.
 */
export function xaeRecvReconcile(post: unknown, saved: unknown, menv: unknown, skRev: unknown, q: unknown): unknown {
  if (al_eq(post, saved)) {
    return [skRev, q, null];
  } else {
    return xaeRecvReconcilePrefix(saved, post, menv, null);
  }
}

/**
 * Tries recv-match arms and their :when guards against one message (envelope `menv`) using unboxed depth `d`,
 * preserving the host TLS[65480] FIFO envelope stash across guard unwinds and threading genv updates.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeRecvMatchFirstArmD(pcls: unknown, msg: unknown, menv: unknown, lenv: unknown, genv: unknown, isAdt: unknown, skRev: unknown, q: unknown, q0ok: unknown, d: bigint): unknown {
  if ((pcls === null)) {
    return [null, genv, skRev, q, null, q0ok];
  } else {
    const sc = head(pcls);
    const pat = al_at(sc, 0n);
    const hasg = al_at(sc, 1n);
    const guard = al_at(sc, 2n);
    const body = al_at(sc, 3n);
    const res = xaeMatchPat(xaeNormTopPat(pat, isAdt), msg, lenv, genv);
    if ((res === null)) {
      return xaeRecvMatchFirstArmD(tail(pcls), msg, menv, lenv, genv, isAdt, skRev, q, q0ok, d);
    } else {
      const [alenv, ng0] = xaeT18FinishArmD(tail(res), lenv, genv, d);
      const mg = (
        ((xaeGenvHotRedef(ng0) === 0n) && al_truthy(xaeLenvHasHotBiP(alenv, lenv)))
          ? mapPut(ng0, 16n, 1n)
          : ng0
      );
      if ((!al_truthy(hasg))) {
        return [cons(alenv, body), mg, skRev, q, null, q0ok];
      } else {
        const saved = xaeRevAppend(skRev, cons(menv, q));
        __xa_recv_stash_put(saved);
        const [gv, ng] = xaeEvalNtD(guard, alenv, mg, d);
        const post = __xa_recv_stash_take();
        const nq0ok = (al_eq(post, saved) ? q0ok : null);
        const [nsk, nq, stolen] = xaeRecvReconcile(post, saved, menv, skRev, q);
        if (al_truthy(gv)) {
          return [cons(alenv, body), ng, nsk, nq, stolen, nq0ok];
        } else if (al_truthy(stolen)) {
          return [null, ng, nsk, nq, true, nq0ok];
        } else {
          return xaeRecvMatchFirstArmD(tail(pcls), msg, menv, lenv, ng, isAdt, nsk, nq, nq0ok, d);
        }
      }
    }
  }
}

/**
 * Scans host TLS[65480] stashed envelopes, then newly arriving mailbox messages (enveloped on arrival), with depth
 * `d`, reusing the untouched incoming stash list on MPSC matches and keeping FIFO order across guard unwinds.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeRecvMatchLoopD(pcls: unknown, isAdt: unknown, deadline: unknown, q: unknown, skRev: unknown, q0st: unknown, hasAfter: unknown, abody: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const q0 = head(q0st);
  const q0ok = tail(q0st);
  if (pairp(q)) {
    const menv = head(q);
    const msg = head(menv);
    const nq = tail(q);
    const [hit, ng, nsk, nq2, stolen, nq0ok] = xaeRecvMatchFirstArmD(pcls, msg, menv, lenv, genv, isAdt, skRev, nq, q0ok, d);
    if (al_truthy(hit)) {
      __xa_recv_stash_put(xaeRevAppend(nsk, nq2));
      if ((tail(hit) === null)) {
        return [null, ng];
      } else {
        return xaeEvalSeqD(tail(hit), head(hit), ng, d);
      }
    } else {
      const nq0st = (al_eq(nq0ok, q0ok) ? q0st : cons(q0, nq0ok));
      return xaeRecvMatchLoopD(pcls, isAdt, deadline, nq2, (al_truthy(stolen) ? nsk : cons(menv, nsk)), nq0st, hasAfter, abody, lenv, ng, d);
    }
  } else {
    const [got, ng1] = xaeRecvMboxUntil(deadline, genv);
    if ((got === null)) {
      __xa_recv_stash_put((al_truthy(q0ok) ? q0 : ((skRev === null) ? null : reverse(skRev))));
      if ((abody === null)) {
        return [null, ng1];
      } else {
        return xaeEvalSeqD(abody, lenv, ng1, d);
      }
    } else {
      const msg = tail(got);
      const menv = cons(msg, null);
      const [hit, ng2, nsk, nq2, stolen, nq0ok] = xaeRecvMatchFirstArmD(pcls, msg, menv, lenv, ng1, isAdt, skRev, null, q0ok, d);
      if (al_truthy(hit)) {
        __xa_recv_stash_put((al_truthy(nq0ok) ? q0 : xaeRevAppend(nsk, nq2)));
        if ((tail(hit) === null)) {
          return [null, ng2];
        } else {
          return xaeEvalSeqD(tail(hit), head(hit), ng2, d);
        }
      } else {
        const nq0st = ((q0ok === null) ? q0st : cons(q0, null));
        return xaeRecvMatchLoopD(pcls, isAdt, deadline, nq2, (al_truthy(stolen) ? nsk : cons(menv, nsk)), nq0st, hasAfter, abody, lenv, ng2, d);
      }
    }
  }
}

/**
 * Evaluates selective actor receive (recv-match ...) with explicit depth `d`, host TLS[65480] stash
 * preservation across unwinds, fixnum :after timeout parity, and TCO for arm bodies.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalRecvMatchD(clauses: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const parsed = xaeParseRecvClausesLoop(clauses, null, null, null);
  const pcls = al_at(parsed, 0n);
  const hasAfter = al_at(parsed, 1n);
  const aspec = al_at(parsed, 2n);
  const isAdt = xaeRecvMatchAdtP(pcls, xaeGenvStructs(genv));
  xaeRecvCheckPcls(pcls, genv, isAdt);
  const [ams, ng1] = (
  al_truthy(hasAfter)
    ? (() => {
      const [av, ng0] = xaeEvalNtD(head(aspec), lenv, genv, d);
      const iv = xaeExpectInt(av, "recv-match :after");
      if (al_truthy(xaeFix61p(iv))) {
        return [iv, ng0];
      } else {
        return xaeRaise("Expected integer");
      }
    })()
    : [-1n, genv]
);
  const deadline = ((!al_truthy(hasAfter)) ? -1n : ((ams <= 0n) ? 0n : (() => {
    const cms = ((ams > 1000000000n) ? 1000000000n : ams);
    return (sysTimeNs() + (cms * 1000000n));
  })()));
  const abody = (al_truthy(hasAfter) ? tail(aspec) : null);
  const q = __xa_recv_stash_take();
  return xaeRecvMatchLoopD(pcls, isAdt, deadline, q, null, cons(q, true), hasAfter, abody, lenv, ng1, d);
}

/** Recognizes unshadowable control/effectful builtins that module macro templates shield via __xa_b_* aliases. */
export function xaeMtpShieldedBiP(nm: string): boolean {
  return (
    al_bool((stringFind(nm, "|", 0n) < 0n)) &&
    al_bool((stringFind(
      "|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|",
      ("|" + (nm + "|")),
      0n
    ) >= 0n))
  );
}

/** Extracts the canonical builtin name from a shielded __xa_b_* alias string, or nil when not a shielded alias. */
export function xaeShieldedBiAliasName(s: string): unknown {
  if (((al_len(s) > 7n) && (al_at(s, 0n) === 95n) && (al_at(s, 1n) === 95n))) {
    const low = stringDowncase(s);
    if (al_equal(al_sub(low, 0n, 7n), "__xa_b_")) {
      const bn = al_sub(low, 7n, al_len(low));
      if (al_truthy(xaeMtpShieldedBiP(bn))) {
        return bn;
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

/** Standard symbol-head function call path (used when a hot builtin is shadowed, redefined, or called with non-fast arity). */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalCallSlow(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const s = al_str(hd);
  const bn = (
    ((al_len(s) > 7n) && (al_at(s, 0n) === 95n) && (al_at(s, 1n) === 95n))
      ? xaeShieldedBiAliasName(s)
      : null
  );
  if (al_truthy(bn)) {
    if (((!(al_equal(bn, "error"))) && al_truthy(xaeGenvPureP(genv)))) {
      return xaeRaise(("Undefined variable: " + s));
    } else {
      const [argVals, ng1] = xaeEvalArgsD(args, lenv, genv, d);
      return xaeDispatchBuiltinD(stringToSymbol(bn), argVals, ng1, d);
    }
  } else {
    return xaeCallFnDirectD(xaeEnvLookup(hd, lenv, genv), args, lenv, genv, d);
  }
}

/** Inline check that no hot builtin has been globally redefined or lexically shadowed (slot 16 == 0). */
// macro
export function xaeHotUnshadowedP(genv: unknown): unknown {
  return [sym("fx="), [sym("at"), genv, 16n], 0n];
}

/** Evaluates a single hot operand once, using the caller's binder only inside the fast expression. */
// macro
export function xaeHotUnary(ctx: unknown, arg: unknown, expr: unknown): unknown {
  const args = nth(1n, ctx);
  const lenv = nth(2n, ctx);
  const genv = nth(3n, ctx);
  const depth = nth(4n, ctx);
  return [sym("if"), [sym("and"), [sym("pairp"), args], [sym("null"), [sym("cdr"), args]], [sym("fx="), [sym("at"), genv, 16n], 0n]], [sym("bind"), [arg, sym("ng#")], [sym("xae-eval-nt-d"), [sym("car"), args], lenv, genv, depth], [sym("values"), expr, sym("ng#")]], [sym("xae-eval-call-slow"), ...ctx]];
}

/** Binds two operands after shape validation, preserving operand order and the resulting environment. */
// macro
export function xaeBindEvaluatedPair(ctx: unknown, names: unknown, body: unknown): unknown {
  const args = nth(1n, ctx);
  const lenv = nth(2n, ctx);
  const genv = nth(3n, ctx);
  const depth = nth(4n, ctx);
  return [sym("bind"), [head(names), sym("ng#")], [sym("xae-eval-nt-d"), [sym("car"), args], lenv, genv, depth], [sym("bind"), [head(tail(names)), nth(2n, names)], [sym("xae-eval-nt-d"), [sym("cadr"), args], lenv, sym("ng#"), depth], body]];
}

/** Chooses direct evaluation only for an unshadowed builtin with exactly two operands. */
// macro
export function xaeHotBinary(ctx: unknown, names: unknown, body: unknown): unknown {
  const args = nth(1n, ctx);
  const genv = nth(3n, ctx);
  return [sym("if"), [sym("and"), [sym("pairp"), args], [sym("pairp"), [sym("cdr"), args]], [sym("null"), [sym("cddr"), args]], [sym("fx="), [sym("at"), genv, 16n], 0n]], [sym("xae-bind-evaluated-pair"), ctx, names, body], [sym("xae-eval-call-slow"), ...ctx]];
}

/** Keeps native numeric fast paths specialized and falls back to the original handler for type errors. */
// macro
export function xaeHotBinop(ctx: unknown, op: unknown, kind: unknown, fallback: unknown): unknown {
  const a = sym("lhs#");
  const b = sym("rhs#");
  const g = sym("ng#");
  const guard = (() => {
    switch (kind) {
      case sym("int"):
      {
        return [sym("and"), [sym("numberp"), a], [sym("numberp"), b]];
      }
      case sym("float"):
      {
        return [sym("and"), [sym("f64p"), a], [sym("f64p"), b]];
      }
      case sym("fix"):
      {
        return [sym("and"), [sym("fixnump"), a], [sym("fixnump"), b]];
      }
      default:
      {
        throw new Error("xae-hot-binop: unknown operand kind");
      }
    }
  })();
  return [sym("xae-hot-binary"), ctx, [a, b, g], [sym("if"), guard, [sym("values"), [op, a, b], g], [sym("values"), [fallback, [sym("list"), a, b], g], g]]];
}

/** Recognizes an explicit return annotation without consuming or normalizing its syntax. */
// local
function xaeReturnArrowP(forms: unknown): boolean {
  return (pairp(forms) && (symbolp(head(forms)) && al_equal(stringDowncase(al_str(head(forms))), "->")));
}

/** Reads the type after an arrow while preserving the caller's missing-body diagnostic. */
// local
function xaeReturnTypeWithBody(forms: unknown, who: string): unknown {
  if ((pairp(tail(forms)) && pairp(tail(tail(forms))))) {
    return head(tail(forms));
  } else {
    return xaeRaise((who + " -> requires return type and body"));
  }
}

/** Builds a closure from a lambda, validating its parameter and return annotations in the lexical type scope. */
// local
function xaeEvalLambdaForm(args: unknown, lenv: unknown, genv: unknown): unknown {
  if (((!pairp(args)) || (!pairp(tail(args))))) {
    return xaeRaise("lambda requires params and body");
  } else {
    const smap = xaeGenvStructs(genv);
    const tsent = xaeLenvFind(sym("__xa_tscope"), lenv);
    const tpset = ((tsent === null) ? new Map() : head(tail(tsent)));
    const effset = ((tsent === null) ? new Map() : tail(tail(tsent)));
    const pinfo = xaeParseLambdaParamsRest(head(args), "lambda", smap, tpset, effset);
    const params = head(pinfo);
    const restIdx = tail(pinfo);
    const after = tail(args);
    const hasRet = xaeReturnArrowP(after);
    const rawret = (al_truthy(hasRet) ? xaeReturnTypeWithBody(after, "lambda") : null);
    const rr = (al_truthy(hasRet) ? xaeT12eSplitLamRet(rawret, smap, tpset) : cons(null, null));
    const _rchk = (al_truthy(hasRet) ? xaeValidateRetTypeNobang(head(rr), smap, tpset, effset) : true);
    const _mvchk = (al_truthy(hasRet) ? xaeCheckRetValuesArity(head(rr), smap, tpset) : true);
    const body0 = (al_truthy(hasRet) ? tail(tail(after)) : after);
    const body = xaeT12eWrapLamBody(head(args), tail(rr), body0, smap, tpset);
    const ptypes = xaeOptPts(xaeParamsPtypes(head(args), tpset, smap));
    const rt = (al_truthy(hasRet) ? xaeLamRetMarker(head(rr), tpset, smap) : null);
    return [xaeMakeLamClo(params, body, lenv, genv, ptypes, rt, restIdx), genv];
  }
}

/** Defines a global function with its validated signature, contracts, and trait constraints. */
// local
function xaeEvalDefForm(args: unknown, lenv: unknown, genv: unknown): unknown {
  if (((!pairp(args)) || (!pairp(tail(args))) || (!pairp(tail(tail(args)))))) {
    return xaeRaise("defun requires name, params, and body");
  } else {
    const hinfo = xaeParseFnHdr(head(args));
    const fname = al_at(hinfo, 0n);
    const _reserved = xaeChkReservedName(fname);
    const smap = xaeGenvStructs(genv);
    const _trm = xaeChkNotTraitMethod(fname, smap);
    const cns = al_at(hinfo, 5n);
    const wcons = al_vec_get_or(hinfo, 6n, null);
    const _sh = xaeT18bChkHdrShorthand(head(args), al_str(fname), smap);
    const _cns = xaeValidateConstraints(cns, al_str(fname), smap);
    const _wcns = xaeT18bValidateWhereCons(wcons, al_str(fname), al_at(hinfo, 2n), al_at(hinfo, 4n), smap);
    const tpset = (pairp(head(args)) ? al_at(hinfo, 2n) : xaeImplicitTpset(smap));
    const effset = al_at(hinfo, 4n);
    const pinfo = xaeParseParamsWithReqs(head(tail(args)), "defun", smap, tpset, effset);
    const params = al_at(pinfo, 0n);
    const preqs = al_at(pinfo, 1n);
    const restIdx = al_at(pinfo, 2n);
    const after = tail(tail(args));
    const hasRet = xaeReturnArrowP(after);
    const rawret = (al_truthy(hasRet) ? xaeReturnTypeWithBody(after, "defun") : null);
    const rpair = (al_truthy(hasRet) ? xaeSplitRetRefinement(rawret, smap, tpset) : cons(null, null));
    const _retchk = (al_truthy(hasRet) ? xaeValidateAndExpandRetType(head(rpair), smap, tpset, effset) : true);
    const rpred = tail(rpair);
    const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
    const rem = xaeSplitDefunCap(after1, effset);
    const cinfo = xaeSplitContractsLoop(rem, null, null, null);
    const reqs = append(preqs, al_at(cinfo, 0n));
    const ens0 = al_at(cinfo, 1n);
    const ens = ((rpred === null) ? ens0 : cons(rpred, ens0));
    const decs = al_at(cinfo, 2n);
    const body = al_at(cinfo, 3n);
    const _bchk = xaeValidateExprsTypes(body, smap, tpset, effset);
    const _qchk = xaeValidateExprsTypes(reqs, smap, tpset, effset);
    const _echk = xaeValidateExprsTypes(ens, smap, tpset, effset);
    const _dchk = xaeValidateExprsTypes(decs, smap, tpset, effset);
    const _tcall = (
      (wcons === null)
        ? xaeTcallChkBody(body, head(tail(args)), tpset, cns, smap)
        : xaeT15ChkDefHdrAndBody(
          al_str(fname),
          al_at(hinfo, 1n),
          cns,
          wcons,
          head(tail(args)),
          hasRet,
          head(rpair),
          body,
          smap
        )
    );
    const cbody = xaeTconWrapBody(body, xaeTconSpec(cns, head(tail(args)), null));
    const clenv = (
      ((!(al_len(tpset) === 0n)) || (!(al_len(effset) === 0n)))
        ? cons(cons(sym("__xa_tscope"), cons(tpset, effset)), lenv)
        : lenv
    );
    const ptypes = xaeOptPts(xaeParamsPtypes(head(tail(args)), tpset, smap));
    const rt = (al_truthy(hasRet) ? xaeRetMarker(head(rpair), tpset, smap) : null);
    const _vlinchk = xaeT21ChkSigAnchors(ptypes, rt);
    const clo = xaeMakeCloTrc(
      params,
      cbody,
      clenv,
      genv,
      al_str(fname),
      reqs,
      ens,
      decs,
      ptypes,
      rt,
      restIdx,
      xaeCapsOfDef(
        after1,
        effset,
        al_at(hinfo, 3n),
        (al_truthy(hasRet) ? hasRet : xaeCapsTypedParamsP(head(tail(args)))),
        head(tail(args)),
        wcons
      )
    );
    const ng0 = xaeEnvDefineGlobal(fname, clo, genv);
    const ng = xaeXatRegisterDef(fname, cns, head(tail(args)), tpset, hasRet, head(rpair), reqs, ens, decs, body, ng0);
    return [fname, ng];
  }
}

/** Recognizes a plain untyped let binding with exactly one initializer. */
// macro
export function xaeSimpleLetBindingP(binding: unknown): unknown {
  return [sym("let"), [[sym("b#"), binding]], [sym("and"), [sym("pairp"), sym("b#")], [sym("symbolp"), [sym("car"), sym("b#")]], [sym("pairp"), [sym("cdr"), sym("b#")]], [sym("null"), [sym("cddr"), sym("b#")]]]];
}

/** Read a string byte directly when eligible; otherwise keep the builtin diagnostics. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalHotByteD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  return xaeHotBinary(hd(args, lenv, genv, d), a(b, ng), (
    (stringp(a) && numberp(b) && (b >= 0n) && (b < al_len(a)))
      ? [al_at(a, b), ng]
      : [xaeBByte([a, b], ng), ng]
  ));
}

/** Evaluate only the selected if branch, preserving its tail position. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalIfD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if (((!pairp(args)) ||
    (!pairp(tail(args))) ||
    (pairp(tail(tail(args))) && (!(tail(tail(tail(args))) === null))))) {
    return xaeRaise("Malformed if");
  } else {
    const [cv, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
    if (al_truthy(cv)) {
      return xaeEvalRawD(head(tail(args)), lenv, ng1, d);
    } else {
      const rest2 = tail(tail(args));
      if (pairp(rest2)) {
        return xaeEvalRawD(head(rest2), lenv, ng1, d);
      } else {
        return [null, ng1];
      }
    }
  }
}

/** Fast-path unshadowed two- and three-argument addition in evaluation order. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalHotAddD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((pairp(args) && pairp(tail(args)) && al_truthy(xaeHotUnshadowedP(genv)))) {
    const r2 = tail(tail(args));
    if ((r2 === null)) {
      return xaeBindEvaluatedPair(hd(args, lenv, genv, d), a(b, ng), ((numberp(a) && numberp(b)) ? [(a + b), ng] : [xaeBAdd([a, b], ng), ng]));
    } else if ((pairp(r2) && (tail(r2) === null))) {
      return xaeBindEvaluatedPair(hd(args, lenv, genv, d), a(b, ng), (() => {
        const [c, ng3] = xaeEvalNtD(head(r2), lenv, ng, d);
        if ((numberp(a) && numberp(b) && numberp(c))) {
          return [((a + b) + c), ng3];
        } else {
          return [xaeBAdd([a, b, c], ng3), ng3];
        }
      })());
    } else {
      return xaeEvalCallSlow(hd, args, lenv, genv, d);
    }
  } else {
    return xaeEvalCallSlow(hd, args, lenv, genv, d);
  }
}

/** Fast-path numeric modulo without bypassing type or zero-divisor errors. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalHotModD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  return xaeHotBinary(hd(args, lenv, genv, d), a(b, ng), ((numberp(a) && numberp(b) && (!(b === 0n))) ? [al_mod(a, b), ng] : [xaeBMod([a, b], ng), ng]));
}

/** Walk a list directly for eligible fixnum indices, retaining the general fallback. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalHotNthD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  return xaeHotBinary(hd(args, lenv, genv, d), idx(lst, ng), (
    (numberp(idx) && al_truthy(xaeFix61p(idx)))
      ? [((idx < 0n) ? null : xaeNthWalk(idx, lst)), ng]
      : [xaeBNth([idx, lst], ng), ng]
  ));
}

/** Compare common scalar values directly and respect the current map representation. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalHotEqualD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  return xaeHotBinary(hd(args, lenv, genv, d), a(b, ng), ((numberp(a) && numberp(b)) ? [al_bool((a === b)), ng] : ((al_eq(a, b) && ((a === null) || symbolp(a) || stringp(a))) ? [true, ng] : [xaeEqualMode(a, b, xaeGenvPlainMapsP(ng)), ng])));
}

/** Use the plain-map lookup fast path only for eligible maps and environments. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalHotMapGetD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  return xaeHotBinary(hd(args, lenv, genv, d), m(k, ng), (
    (mapp(m) && (!al_truthy(xaeNanMapP(m))) && al_truthy(xaeGenvPlainMapsP(ng)))
      ? [al_map_get_or(m, k, null), ng]
      : [xaeMapGetMode(m, k, ng), ng]
  ));
}

/** Use the plain-map update fast path without changing operand order or fallback. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalHotMapPutD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    (tail(tail(tail(args))) === null) &&
    al_truthy(xaeHotUnshadowedP(genv)))) {
    const [m, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
    const [k, ng2] = xaeEvalNtD(head(tail(args)), lenv, ng1, d);
    const [v, ng3] = xaeEvalNtD(head(tail(tail(args))), lenv, ng2, d);
    if ((mapp(m) &&
      (!al_truthy(xaeNanMapP(m))) &&
      al_truthy(xaeGenvPlainMapsP(ng3)) &&
      (stringp(k) || symbolp(k) || numberp(k)) &&
      (numberp(v) || stringp(v) || symbolp(v) || (v === null)))) {
      return [mapPut(m, k, v), ng3];
    } else {
      return [xaeBMapPut([m, k, v], ng3), ng3];
    }
  } else {
    return xaeEvalCallSlow(hd, args, lenv, genv, d);
  }
}

/** Tail-call an evaluated callable directly when funcall is unshadowed. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalHotFuncallD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((pairp(args) && al_truthy(xaeHotUnshadowedP(genv)))) {
    const [fn, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
    return xaeCallFnDirectD(fn, tail(args), lenv, ng1, d);
  } else {
    return xaeEvalCallSlow(hd, args, lenv, genv, d);
  }
}

/** Tail-apply a callable after validating and flattening the evaluated arguments. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalHotApplyD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((pairp(args) && pairp(tail(args)) && al_truthy(xaeHotUnshadowedP(genv)))) {
    const [fn, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
    if ((tail(tail(args)) === null)) {
      const [lastL, ng2] = xaeEvalNtD(head(tail(args)), lenv, ng1, d);
      const _tot = xaeWalkApplyTail(lastL, 0n, fn);
      return xaeApplyTailD(fn, lastL, ng2, d);
    } else {
      const [restVals, ng2] = xaeEvalArgsD(tail(args), lenv, ng1, d);
      return xaeApplyTailD(fn, xaeFlattenApplyArgs(fn, restVals, null, 0n), ng2, d);
    }
  } else {
    return xaeEvalCallSlow(hd, args, lenv, genv, d);
  }
}

/** Reject execution of opaque static C callbacks in the interpreter. */
// local
function xaeEvalFfiCallback(args: unknown): unknown {
  return xaeRaise(("FFI error: cannot execute ffi-callback '" + ((pairp(args) && symbolp(head(args))) ? al_str(head(args)) : "?") + "' in alien-eval interpreter (static C callbacks are an opaque !ffi effect; compile with --out-obj)"));
}

/** Fast-path one or two simple parallel bindings, keeping the body in tail position. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalLetD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if (((!pairp(args)) || (!pairp(tail(args))))) {
    return xaeRaise("Malformed let");
  } else {
    const bnds = head(args);
    if ((pairp(bnds) && (tail(bnds) === null) && al_truthy(xaeSimpleLetBindingP(head(bnds))))) {
      const b = head(bnds);
      const v1 = head(b);
      const [val1, ng1] = xaeEvalNtD(head(tail(b)), lenv, genv, d);
      return xaeEvalSeqD(tail(args), cons(cons(v1, val1), lenv), xaeGenvMarkHotIf(v1, ng1), d);
    } else if ((pairp(bnds) &&
      pairp(tail(bnds)) &&
      (tail(tail(bnds)) === null) &&
      al_truthy(xaeSimpleLetBindingP(head(bnds))) &&
      al_truthy(xaeSimpleLetBindingP(head(tail(bnds)))) &&
      (!(al_eq(head(head(bnds)), head(head(tail(bnds)))))) &&
      (!(al_equal(stringDowncase(al_str(head(head(bnds)))), stringDowncase(al_str(head(head(tail(bnds)))))))))) {
      const b1 = head(bnds);
      const v1 = head(b1);
      const b2 = head(tail(bnds));
      const v2 = head(b2);
      const [val1, ng1] = xaeEvalNtD(head(tail(b1)), lenv, genv, d);
      const [val2, ng2] = xaeEvalNtD(head(tail(b2)), lenv, ng1, d);
      const ng3 = xaeGenvMarkHotIf(v2, xaeGenvMarkHotIf(v1, ng2));
      return xaeEvalSeqD(tail(args), cons(cons(v2, val2), cons(cons(v1, val1), lenv)), ng3, d);
    } else {
      const [bodyEnv, ng1] = xaeEvalLetBndsD(bnds, lenv, genv, d, lenv, null, "let");
      return xaeEvalSeqD(tail(args), bodyEnv, ng1, d);
    }
  }
}

/** Evaluate the parallel bindings before running their body in tail position. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalParLetD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if (((!pairp(args)) || (!pairp(tail(args))))) {
    return xaeRaise("Malformed par-let");
  } else {
    const [bodyEnv, ng1] = xaeEvalParLetBndsD(head(args), lenv, genv, d);
    return xaeEvalSeqD(tail(args), bodyEnv, ng1, d);
  }
}

/** Package evaluated arguments as zero, one, or multiple values. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalValuesD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const [vals, ng1] = xaeEvalArgsD(args, lenv, genv, d);
  if ((vals === null)) {
    return [null, ng1];
  } else if ((tail(vals) === null)) {
    return [head(vals), ng1];
  } else {
    return [cons(xaeMvSentinel, vals), ng1];
  }
}

/** Unpack the producer values and tail-evaluate the body with typed bindings in scope. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalBindD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if (((!pairp(args)) || (!pairp(tail(args))) || (!pairp(tail(tail(args)))))) {
    return xaeRaise("mv-let requires vars, producer, and body");
  } else {
    const smap = xaeGenvStructs(genv);
    const tsent = xaeLenvFind(sym("__xa_tscope"), lenv);
    const tpset = ((tsent === null) ? new Map() : head(tail(tsent)));
    const effset = ((tsent === null) ? new Map() : tail(tail(tsent)));
    const vars = xaeParseLambdaBindParams(head(args), stringDowncase(al_str(hd)), smap, tpset, effset);
    const prodE = head(tail(args));
    const body = tail(tail(args));
    const [prod, ng1] = xaeEvalNtRawD(prodE, lenv, genv, d);
    const mvals = (al_truthy(xaeMvp(prod)) ? tail(prod) : [prod]);
    const nlenv = xaeBindMvVars(vars, mvals, lenv);
    const ng2 = (((xaeGenvHotRedef(ng1) === 0n) && al_truthy(xaeAnyHotBiP(vars))) ? mapPut(ng1, 16n, 1n) : ng1);
    const [_ok, ng3] = xaeT12CheckBindList(head(args), nlenv, ng2, stringDowncase(al_str(hd)));
    return xaeEvalSeqD(body, nlenv, ng3, d);
  }
}

/** Evaluate the key once, then dispatch to a matching clause in tail position. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalCaseD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((!pairp(args))) {
    return xaeRaise("case requires a key expression");
  } else {
    const [kv, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
    return xaeEvalCaseClausesD(kv, tail(args), lenv, ng1, d);
  }
}

/** Extend the environment sequentially before tail-evaluating the body. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalLetstarD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if (((!pairp(args)) || (!pairp(tail(args))))) {
    return xaeRaise("let* requires bindings and body");
  } else {
    const [nlenv, ng1] = xaeEvalLetstarBndsD(head(args), lenv, genv, d);
    return xaeEvalSeqD(tail(args), nlenv, ng1, d);
  }
}

/** Allocate an evaluator cache identity and capture the deferred expression. */
// local
function xaeEvalFutureForm(args: unknown, lenv: unknown, genv: unknown): unknown {
  if ((pairp(args) && (tail(args) === null))) {
    const fc = xaeGenvFcache(genv);
    const fid = head(fc);
    const ng = xaeGenvWithFcache(genv, cons(al_wrap((fid + 1n)), tail(fc)));
    return [xaeMakeFutureId(fid, xaeMakeClo(null, [head(args)], lenv, genv, "<future>")), ng];
  } else {
    return xaeRaise("future expects 1 arg");
  }
}

/** Expand quasiquote with synchronized depth and restore the threaded depth afterwards. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalQuasiquoteD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((pairp(args) && (tail(args) === null))) {
    const gSync = xaeSyncDepth(genv, d);
    const [v, ng1] = xaeEvalQq(head(args), 0n, lenv, gSync);
    return [v, xaeUnsyncDepth(genv, gSync, ng1)];
  } else {
    return xaeRaise("quasiquote expects 1 arg");
  }
}

/** Validate pipeline steps before evaluation and keep the final step in tail position. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalThreadD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if (((!pairp(args)) || (!al_truthy(xaeProperListP(args))))) {
    return xaeRaise("Syntax error: ->> requires at least 1 argument");
  } else if ((tail(args) === null)) {
    return xaeEvalRawD(head(args), lenv, genv, d);
  } else {
    const _chk = xaeThreadValidateSteps(tail(args));
    const [v0, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
    return xaeEvalThreadStepsD(tail(args), v0, lenv, ng1, d);
  }
}

/**
 * Run the evaluator catch boundary with synchronized depth and restore it on return, together with the capability
 * context (a `return-val` may unwind out of a callee that narrowed it).
 */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalCatchReturnD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const gSync = xaeSyncDepth(genv, d);
  const [v, ng1] = xaeEvalCatch(args, lenv, gSync);
  return [v, xaeGenvWithCaps(xaeUnsyncDepth(genv, gSync, ng1), xaeGenvCaps(genv))];
}

/**
 * Declare an extern-c binding whose body reports unsupported foreign execution. Every declaration of one binding must
 * name the same C symbol and parameter and return types (the compiler's `xa-ffi-validate-externs-loop` rule), recorded
 * under `__xae_ffi:<name>`, and may not take a generated newtype helper's name.
 */
// local
function xaeEvalExternC(args: unknown, genv: unknown): unknown {
  if ((!(pairp(args) && symbolp(head(args)) && pairp(tail(args)) && stringp(head(tail(args)))))) {
    return xaeRaise("FFI error: malformed extern-c form; expected (extern-c alien-name \"c_sym\" ((p ty) ...) -> ret)");
  } else {
    const aname = head(args);
    const csym = head(tail(args));
    const _rsv = xaeChkReservedName(aname);
    const _trm = xaeChkNotTraitMethod(aname, xaeGenvStructs(genv));
    const key = ("__xae_ffi:" + stringDowncase(al_str(aname)));
    const tl = tail(tail(args));
    const sig = [
      csym,
      ((pairp(tl) && pairp(tail(tl)) && pairp(tail(tail(tl)))) ? nth(2n, tl) : null),
      xaeFfiParamTypes((pairp(tl) ? head(tl) : null), null)
    ];
    const prev = al_map_get_or(xaeGenvStructs(genv), stringToSymbol(key), null);
    const _dup = (
      ((prev === null) || al_equal(prev, sig))
        ? true
        : xaeRaise(("FFI error: duplicate extern-c binding " + al_str(aname) + " with a different C symbol or signature"))
    );
    const _nth = xaeT21aChkExternName(aname, xaeGenvStructs(genv));
    const msg = ("FFI error: cannot execute extern-c function '" + al_str(aname) + "' (\"" + csym + "\") in alien-eval interpreter (compile with --out-obj)");
    const clo = xaeMakeCloTr(
      [sym("_ffi_args")],
      [[sym("error"), msg]],
      null,
      genv,
      al_str(aname),
      null,
      null,
      null,
      null,
      null,
      0n
    );
    const ng = xaeEnvDefineGlobal(aname, clo, genv);
    return [aname, xaeGenvWithStructs(ng, xaeXatPut(xaeGenvStructs(ng), key, sig))];
  }
}

/** The types of an extern-c parameter list `((p ty) ...)`, in order (names do not take part in a signature). */
export function xaeFfiParamTypes(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    return xaeFfiParamTypes(tail(ps), cons(((pairp(head(ps)) && pairp(tail(head(ps)))) ? head(tail(head(ps))) : head(ps)), acc));
  }
}

/** Validate the export-c shape without executing any foreign code. */
// local
function xaeEvalExportC(args: unknown, genv: unknown): unknown {
  if ((!(pairp(args) && stringp(head(args)) && pairp(tail(args)) && symbolp(head(tail(args)))))) {
    return xaeRaise("FFI error: malformed export-c form; expected (export-c \"c_sym\" alien-fn ((p ty) ...) -> ret)");
  } else {
    return [null, genv];
  }
}

/** Validate the constrained-generic check against the current environment. */
// local
function xaeEvalTraitCheckForm(args: unknown, lenv: unknown, genv: unknown): unknown {
  xaeTconCheck(
    ((pairp(args) && pairp(head(args)) && pairp(tail(head(args)))) ? head(tail(head(args))) : null),
    lenv,
    genv
  );
  return [true, genv];
}

/** Validate match clauses after evaluating the scrutinee and tail-dispatch to the selected arm. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalMatchD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((!pairp(args))) {
    return xaeRaise("match requires a scrutinee expression");
  } else {
    const [scrut, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
    const cls = tail(args);
    const smap = xaeGenvStructs(ng1);
    const mode = (al_truthy(xaeT18TypedMatchP(cls, smap)) ? sym("typed") : xaeIsAdtMatchP(cls, smap));
    xaeValidateMatchClauses(cls, ng1, mode, xaeT18LenvTpset(lenv));
    return xaeEvalMatchClausesD(scrut, cls, lenv, ng1, mode, d);
  }
}

/** Dispatch internal builtin names after evaluating operands in order. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalInternalBuiltinD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const [argVals, ng1] = xaeEvalArgsD(args, lenv, genv, d);
  const s = al_str(hd);
  return xaeDispatchBuiltinD(stringToSymbol(al_sub(s, 8n, al_len(s))), argVals, ng1, d);
}

/** True iff `hd` is neither lexically shadowed in `lenv` nor globally redefined away from its builtin descriptor. */
// local
function xaeUnshadowedBuiltinP(hd: string, lenv: unknown, genv: unknown): boolean {
  return (
    (xaeLenvFind(hd, lenv) === null)
      ? (() => {
        const g = al_map_get_or(xaeGenvBindings(genv), hd, null);
        return (
          al_truthy(functionp(g))
            ? (() => {
              const desc = g();
              return (
                vecp(desc) &&
                (
                  al_bool((al_len(desc) >= 2n)) &&
                  (al_eq(al_at(desc, 0n), sym("xae-builtin")) && al_eq(al_at(desc, 1n), hd))
                )
              );
            })()
            : null
        );
      })()
      : null
  );
}

/** Mask a literal BigInt shift count only when `hd` still resolves to the unshadowed builtin. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalLiteralShiftD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((pairp(args) &&
    pairp(tail(args)) &&
    (tail(tail(args)) === null) &&
    numberp(head(tail(args))) &&
    (!al_truthy(xaeFix61p(head(tail(args))))) &&
    al_truthy(xaeUnshadowedBuiltinP(hd, lenv, genv)))) {
    return xaeEvalRawD([hd, head(args), al_mod(head(tail(args)), 64n)], lenv, genv, d);
  } else {
    return xaeEvalCallSlow(hd, args, lenv, genv, d);
  }
}

/** Dense integer jump-table dispatch (codes 1..65 from `genv` slot 19) for all secondary hot builtins and special forms. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalSpecialCodeD(code: bigint, hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  switch (code) {
    case 1n:
    {
      return xaeEvalHotByteD(hd, args, lenv, genv, d);
    }
    case 2n:
    {
      return xaeEvalHotModD(hd, args, lenv, genv, d);
    }
    case 3n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), Star, int, xaeBMul);
    }
    case 4n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), Lt, int, xaeBLt);
    }
    case 5n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), Gt, int, xaeBGt);
    }
    case 6n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), LtEq, int, xaeBLe);
    }
    case 7n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), GtEq, int, xaeBGe);
    }
    case 8n:
    {
      return xaeHotUnary(hd(args, lenv, genv, d), a, xaeSafeCar(xaeSafeCdr(a, "cadr"), "cadr"));
    }
    case 9n:
    {
      return xaeHotUnary(hd(args, lenv, genv, d), a, xaeSafeCdr(xaeSafeCdr(a, "cddr"), "cddr"));
    }
    case 10n:
    {
      return xaeEvalHotNthD(hd, args, lenv, genv, d);
    }
    case 11n:
    {
      return xaeHotUnary(hd(args, lenv, genv, d), a, numberp(a));
    }
    case 12n:
    {
      return xaeHotUnary(hd(args, lenv, genv, d), a, symbolp(a));
    }
    case 13n:
    {
      return xaeHotUnary(hd(args, lenv, genv, d), a, pairp(a));
    }
    case 14n:
    {
      return xaeHotUnary(hd(args, lenv, genv, d), a, stringp(a));
    }
    case 15n:
    {
      return xaeEvalHotEqualD(hd, args, lenv, genv, d);
    }
    case 16n:
    {
      return xaeEvalHotMapGetD(hd, args, lenv, genv, d);
    }
    case 17n:
    {
      return xaeEvalHotMapPutD(hd, args, lenv, genv, d);
    }
    case 18n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), fxStar, fix, xaeBFxMul);
    }
    case 19n:
    {
      if (al_truthy(xaeHotUnshadowedP(genv))) {
        return xaeEvalArgsD(args, lenv, genv, d);
      } else {
        return xaeEvalCallSlow(hd, args, lenv, genv, d);
      }
    }
    case 20n:
    {
      return xaeHotUnary(hd(args, lenv, genv, d), a, al_bool((a === null)));
    }
    case 21n:
    {
      return xaeHotBinary(hd(args, lenv, genv, d), a(b, ng2), [al_eq(a, b), ng2]);
    }
    case 22n:
    {
      return xaeEvalHotFuncallD(hd, args, lenv, genv, d);
    }
    case 23n:
    {
      return xaeEvalHotApplyD(hd, args, lenv, genv, d);
    }
    case 24n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), f64Plus, float, xaeBF64Add);
    }
    case 25n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), f64, float, xaeBF64Sub);
    }
    case 26n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), fxGt, fix, xaeBFxGt);
    }
    case 27n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), fxLtEq, fix, xaeBFxLe);
    }
    case 28n:
    {
      return xaeHotBinop(hd(args, lenv, genv, d), fxGtEq, fix, xaeBFxGe);
    }
    case 29n:
    {
      if ((pairp(args) && (tail(args) === null))) {
        return [head(args), genv];
      } else {
        return xaeRaise("quote expects 1 arg");
      }
    }
    case 30n:
    {
      return xaeEvalFfiCallback(args);
    }
    case 31n:
    {
      return xaeEvalParLetD(args, lenv, genv, d);
    }
    case 32n:
    {
      return xaeEvalValuesD(args, lenv, genv, d);
    }
    case 33n:
    {
      return xaeEvalBindD(hd, args, lenv, genv, d);
    }
    case 34n:
    {
      return xaeEvalSeqD(args, lenv, genv, d);
    }
    case 35n:
    {
      return xaeEvalWithArenaD(args, lenv, genv, d);
    }
    case 36n:
    {
      return xaeEvalAndD(args, lenv, genv, d);
    }
    case 37n:
    {
      return xaeEvalOrD(args, lenv, genv, d);
    }
    case 38n:
    {
      return xaeEvalCondClausesD(args, lenv, genv, d);
    }
    case 39n:
    {
      return xaeEvalCaseD(args, lenv, genv, d);
    }
    case 40n:
    {
      return xaeEvalLambdaForm(args, lenv, genv);
    }
    case 41n:
    {
      return xaeEvalLetstarD(args, lenv, genv, d);
    }
    case 42n:
    {
      return xaeEvalFutureForm(args, lenv, genv);
    }
    case 43n:
    {
      return xaeEvalQuasiquoteD(args, lenv, genv, d);
    }
    case 44n:
    {
      return xaeRaise("unquote (,) outside quasiquote");
    }
    case 45n:
    {
      return xaeRaise("unquote-splicing (,@) outside quasiquote");
    }
    case 46n:
    {
      return xaeEvalThreadD(args, lenv, genv, d);
    }
    case 47n:
    {
      return xaeRaise(("Pure error: Alien is strictly pure; " + al_str(hd) + " is not supported"));
    }
    case 48n:
    {
      return xaeEvalCatchReturnD(args, lenv, genv, d);
    }
    case 49n:
    {
      const gSync = xaeSyncDepth(genv, d);
      const [v, ng1] = (pairp(args) ? xaeEvalRaw(head(args), lenv, gSync) : [null, gSync]);
      if (al_truthy(xaeGenvBarrier(ng1))) {
        return xaeRaise("return-val outside catch-return");
      } else {
        throw [xaeRetSentinel, v, ng1];
      }
    }
    case 50n:
    {
      xaeCheckSymList(args, "export");
      return [null, genv];
    }
    case 51n:
    {
      return xaeEvalNontopDeclD(hd, args, lenv, genv, d);
    }
    case 52n:
    {
      return xaeT18bEvalPackDynD(args, lenv, genv, d);
    }
    case 53n:
    {
      return xaeEvalTraitCheckForm(args, lenv, genv);
    }
    case 54n:
    {
      return xaeT12eEvalRefAllD(args, lenv, genv, d);
    }
    case 55n:
    {
      return xaeT21aEvalNtOkP(args, lenv, genv, d);
    }
    case 56n:
    {
      if ((al_truthy(xaeLenvFind(hd, lenv)) || (al_at(genv, 0n)).has(hd))) {
        return xaeEvalCallSlow(hd, args, lenv, genv, d);
      } else if ((pairp(args) && pairp(tail(args)))) {
        return xaeRaise("newtype: a newtype declaration is only allowed at top level or directly inside a module");
      } else {
        return xaeEvalNontopDeclD(hd, args, lenv, genv, d);
      }
    }
    case 57n:
    {
      return xaeEvalMatchD(args, lenv, genv, d);
    }
    case 58n:
    {
      return xaeEvalRecvMatchD(args, lenv, (al_eq(al_at(genv, 17n), sym("plain-maps")) ? mapPut(genv, 17n, null) : genv), d);
    }
    case 59n:
    {
      return xaeT18EvalSomeD(stringDowncase(al_str(hd)), args, lenv, genv, d);
    }
    case 60n:
    {
      return xaeT18EvalIfmatchD(stringDowncase(al_str(hd)), args, lenv, genv, d);
    }
    case 61n:
    {
      return xaeRaise("Module error: module must be at top level");
    }
    case 62n:
    {
      return xaeRaise("Module error: (import ...) is only allowed at top level or inside (module ...)");
    }
    case 63n:
    {
      return [vec(...args), genv];
    }
    case 64n:
    {
      return xaeEvalInternalBuiltinD(hd, args, lenv, genv, d);
    }
    case 65n:
    {
      return xaeEvalLiteralShiftD(hd, args, lenv, genv, d);
    }
    default:
    {
      return xaeEvalCallSlow(hd, args, lenv, genv, d);
    }
  }
}

/** Dispatches the top 12 hottest forms inline and routes all other symbols in O(1) via `genv` slot 19 jump table. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalSpecialD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  switch (hd) {
    case sym("if"):
    {
      return xaeEvalIfD(args, lenv, genv, d);
    }
    case sym("="):
    {
      return xaeHotBinop(hd(args, lenv, genv, d), Eq, int, xaeBNumEq);
    }
    case sym("-"):
    {
      return xaeHotBinop(hd(args, lenv, genv, d), _, int, xaeBSub);
    }
    case sym("+"):
    {
      return xaeEvalHotAddD(hd, args, lenv, genv, d);
    }
    case sym("let"):
    {
      return xaeEvalLetD(args, lenv, genv, d);
    }
    case sym("fx+"):
    {
      return xaeHotBinop(hd(args, lenv, genv, d), fxPlus, fix, xaeBFxAdd);
    }
    case sym("fx-"):
    {
      return xaeHotBinop(hd(args, lenv, genv, d), fx, fix, xaeBFxSub);
    }
    case sym("fx="):
    {
      return xaeHotBinop(hd(args, lenv, genv, d), fxEq, fix, xaeBFxEq);
    }
    case sym("fx<"):
    {
      return xaeHotBinop(hd(args, lenv, genv, d), fxLt, fix, xaeBFxLt);
    }
    case sym("fx<="):
    {
      return xaeHotBinop(hd(args, lenv, genv, d), fxLtEq, fix, xaeBFxLe);
    }
    case sym("cons"):
    {
      return xaeHotBinary(hd(args, lenv, genv, d), a(b, ng2), [cons(a, b), ng2]);
    }
    case sym("car"):
    {
      return xaeHotUnary(hd(args, lenv, genv, d), a, xaeSafeCar(a, "car"));
    }
    case sym("cdr"):
    {
      return xaeHotUnary(hd(args, lenv, genv, d), a, xaeSafeCdr(a, "cdr"));
    }
    default:
    {
      const code = al_map_get_or(al_at(genv, 19n), hd, 0n);
      if ((code === 0n)) {
        return xaeEvalCallSlow(hd, args, lenv, genv, d);
      } else {
        return xaeEvalSpecialCodeD(code, hd, args, lenv, genv, d);
      }
    }
  }
}

/** Short-circuiting logical conjunction threading unboxed depth `d` and preserving tail position on the final form. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalAndD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((args === null)) {
    return [true, genv];
  } else if ((tail(args) === null)) {
    return xaeEvalRawD(head(args), lenv, genv, d);
  } else {
    const [v, ng] = xaeEvalNtD(head(args), lenv, genv, d);
    if ((v === null)) {
      return [null, ng];
    } else {
      return xaeEvalAndD(tail(args), lenv, ng, d);
    }
  }
}

/** Short-circuiting logical disjunction threading unboxed depth `d` and preserving tail position on the final form. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalOrD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((args === null)) {
    return [null, genv];
  } else if ((tail(args) === null)) {
    return xaeEvalRawD(head(args), lenv, genv, d);
  } else {
    const [v, ng] = xaeEvalNtD(head(args), lenv, genv, d);
    if (al_truthy(v)) {
      return [v, ng];
    } else {
      return xaeEvalOrD(tail(args), lenv, ng, d);
    }
  }
}

/** Evaluates cond clauses sequentially with explicit unboxed depth `d` and tail-position body evaluation. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalCondClausesD(cls: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((cls === null)) {
    return [null, genv];
  } else if (pairp(cls)) {
    const cl = head(cls);
    if ((!pairp(cl))) {
      return xaeRaise("Empty cond clause");
    } else {
      const tst = head(cl);
      const body = tail(cl);
      if ((symbolp(tst) && al_truthy(xaeCondDefaultP(tst, lenv, genv)))) {
        if ((body === null)) {
          return [true, genv];
        } else {
          return xaeEvalSeqD(body, lenv, genv, d);
        }
      } else {
        const [cv, ng] = xaeEvalNtD(tst, lenv, genv, d);
        if (al_truthy(cv)) {
          if ((body === null)) {
            return [cv, ng];
          } else {
            return xaeEvalSeqD(body, lenv, ng, d);
          }
        } else {
          return xaeEvalCondClausesD(tail(cls), lenv, ng, d);
        }
      }
    }
  } else {
    return xaeRaise("Malformed cond clauses");
  }
}

/** Converts a parsed vector literal #(e0 ...) into a proper list of elements for AOT-parity case datum lists. */
export function xaeVecToList(v: readonly unknown[], i: bigint, n: bigint, acc: readonly unknown[]): readonly unknown[] {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaeVecToList(v, al_wrap((i + 1n)), n, cons(al_at(v, i), acc));
  }
}

/** Dispatches case clauses in order with explicit unboxed depth `d` and tail-position body evaluation. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalCaseClausesD(key: unknown, cls: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((cls === null)) {
    return [null, genv];
  } else if (pairp(cls)) {
    const cl = head(cls);
    if ((!pairp(cl))) {
      return xaeRaise("Empty or malformed case clause");
    } else {
      const chd0 = head(cl);
      const chd = (
        al_truthy(xaeVecp(chd0))
          ? cons(sym("__xa_vec_lit"), xaeVecToList(chd0, 0n, al_len(chd0), null))
          : chd0
      );
      const cbody = tail(cl);
      const hit = ((al_eq(chd, sym("else")) || al_eq(chd, true)) ? true : (al_truthy(xaeCaseFloatKeyP(chd)) ? xaeRaise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)") : (pairp(chd) ? xaeCaseMatchList(key, xaeCaseCheckDatums(chd)) : ((chd === null) ? null : xaeEqual(key, chd)))));
      if (al_truthy(hit)) {
        if ((cbody === null)) {
          return [null, genv];
        } else {
          return xaeEvalSeqD(cbody, lenv, genv, d);
        }
      } else {
        return xaeEvalCaseClausesD(key, tail(cls), lenv, genv, d);
      }
    }
  } else {
    return xaeRaise("Malformed case clauses");
  }
}

/** Evaluates quasiquoted vector elements at nesting depth, handling ,@ splicing at depth 0. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalQqVecLoop(v: unknown, i: unknown, n: unknown, depth: unknown, lenv: unknown, genv: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [vec(...reverse(acc)), genv];
  } else {
    const el = al_at(v, i);
    if (((depth === 0n) && pairp(el) && al_eq(head(el), sym("unquote-splicing")))) {
      if ((!(pairp(tail(el)) && (tail(tail(el)) === null)))) {
        return xaeRaise("Malformed unquote-splicing: expects 1 argument");
      } else {
        const [sp, ng1] = xaeEvalNt(head(tail(el)), lenv, genv);
        xaeCheckProperList(sp, "unquote-splicing");
        return xaeEvalQqVecLoop(v, al_wrap((i + 1n)), n, depth, lenv, ng1, append(reverse(sp), acc));
      }
    } else {
      const [ev, ng1] = xaeEvalQq(el, depth, lenv, genv);
      return xaeEvalQqVecLoop(v, al_wrap((i + 1n)), n, depth, lenv, ng1, cons(ev, acc));
    }
  }
}

/** Evaluates quasiquoted __xa_vec_lit element list at nesting depth, handling ,@ splicing at depth 0. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalQqVeclitLoop(xs: unknown, depth: unknown, lenv: unknown, genv: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [vec(...reverse(acc)), genv];
  } else if ((!pairp(xs))) {
    return xaeRaise("Malformed vector literal");
  } else {
    const el = head(xs);
    const rest = tail(xs);
    if (((depth === 0n) && pairp(el) && al_eq(head(el), sym("unquote-splicing")))) {
      if ((!(pairp(tail(el)) && (tail(tail(el)) === null)))) {
        return xaeRaise("Malformed unquote-splicing: expects 1 argument");
      } else {
        const [sp, ng1] = xaeEvalNt(head(tail(el)), lenv, genv);
        xaeCheckProperList(sp, "unquote-splicing");
        return xaeEvalQqVeclitLoop(rest, depth, lenv, ng1, append(reverse(sp), acc));
      }
    } else {
      const [ev, ng1] = xaeEvalQq(el, depth, lenv, genv);
      return xaeEvalQqVeclitLoop(rest, depth, lenv, ng1, cons(ev, acc));
    }
  }
}

/** Evaluates quasiquote templates tracking nesting depth for nested `, ,, and ,@ forms and vector literals. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalQq(form: unknown, depth: unknown, lenv: unknown, genv: unknown): unknown {
  if (vecp(form)) {
    return xaeEvalQqVecLoop(form, 0n, al_len(form), depth, lenv, genv, null);
  } else if ((!pairp(form))) {
    return [form, genv];
  } else {
    const hd = head(form);
    const tl = tail(form);
    if (al_eq(hd, sym("__xa_vec_lit"))) {
      return xaeEvalQqVeclitLoop(tl, depth, lenv, genv, null);
    } else if (al_eq(hd, sym("unquote"))) {
      if ((!(pairp(tl) && (tail(tl) === null)))) {
        return xaeRaise("Malformed unquote: expects 1 argument");
      } else if ((depth === 0n)) {
        return xaeEvalNt(head(tl), lenv, genv);
      } else {
        const [v, ng] = xaeEvalQq(head(tl), al_wrap((depth - 1n)), lenv, genv);
        return [[sym("unquote"), v], ng];
      }
    } else if (al_eq(hd, sym("unquote-splicing"))) {
      if ((!(pairp(tl) && (tail(tl) === null)))) {
        return xaeRaise("Malformed unquote-splicing: expects 1 argument");
      } else if ((depth === 0n)) {
        return xaeRaise("unquote-splicing (,@) only valid inside list quasiquote");
      } else {
        const [v, ng] = xaeEvalQq(head(tl), al_wrap((depth - 1n)), lenv, genv);
        return [[sym("unquote-splicing"), v], ng];
      }
    } else if (al_eq(hd, sym("quasiquote"))) {
      if ((!(pairp(tl) && (tail(tl) === null)))) {
        return xaeRaise("Malformed quasiquote: expects 1 argument");
      } else {
        const [v, ng] = xaeEvalQq(head(tl), al_wrap((depth + 1n)), lenv, genv);
        return [[sym("quasiquote"), v], ng];
      }
    } else if (((depth === 0n) && pairp(hd) && al_eq(head(hd), sym("unquote-splicing")))) {
      if ((!(pairp(tail(hd)) && (tail(tail(hd)) === null)))) {
        return xaeRaise("Malformed unquote-splicing: expects 1 argument");
      } else {
        const [sp, ng1] = xaeEvalNt(head(tail(hd)), lenv, genv);
        xaeCheckProperList(sp, "unquote-splicing");
        const [rest, ng2] = xaeEvalQq(tl, 0n, lenv, ng1);
        return [append(sp, rest), ng2];
      }
    } else {
      const [a, ng1] = xaeEvalQq(hd, depth, lenv, genv);
      const [d, ng2] = xaeEvalQq(tl, depth, lenv, ng1);
      return [cons(a, d), ng2];
    }
  }
}

/** Returns true iff a value is nil or a nil-terminated pair chain. */
export function xaeProperListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return xaeProperListP(tail(xs));
  } else {
    return null;
  }
}

/** Rejects special forms and reserved keywords as ->> thread-last step heads for compiler parity. */
export function xaeThreadBadHeadP(hn: unknown): unknown {
  return (
    al_equal(hn, "quote") ||
    (
      al_equal(hn, "quasiquote") ||
      (
        al_equal(hn, "unquote") ||
        (
          al_equal(hn, "unquote-splicing") ||
          (
            al_equal(hn, "defmacro") ||
            (
              al_equal(hn, "__xa_vec_lit") ||
              (
                al_equal(hn, "if") ||
                (
                  al_equal(hn, "cond") ||
                  (
                    al_equal(hn, "case") ||
                    (
                      al_equal(hn, "match") ||
                      (
                        al_equal(hn, "recv-match") ||
                        (
                          al_equal(hn, "if-some") ||
                          (
                            al_equal(hn, "when-some") ||
                            (
                              al_equal(hn, "if-match") ||
                              (
                                al_equal(hn, "when-match") ||
                                (
                                  al_equal(hn, "let") ||
                                  (
                                    al_equal(hn, "let*") ||
                                    (
                                      al_equal(hn, "par-let") ||
                                      (
                                        al_equal(hn, "mv-let") ||
                                        (
                                          al_equal(hn, "bind") ||
                                          (
                                            al_equal(hn, "lambda") ||
                                            (
                                              al_equal(hn, "progn") ||
                                              (
                                                al_equal(hn, "and") ||
                                                (
                                                  al_equal(hn, "or") ||
                                                  (
                                                    al_equal(hn, "def") ||
                                                    (
                                                      al_equal(hn, "defun") ||
                                                      (
                                                        al_equal(hn, "def-") ||
                                                        (
                                                          al_equal(hn, "defun-local") ||
                                                          (
                                                            al_equal(hn, "struct") ||
                                                            (
                                                              al_equal(hn, "defstruct") ||
                                                              (
                                                                al_equal(hn, "data") ||
                                                                (
                                                                  al_equal(hn, "newtype") ||
                                                                  (
                                                                    al_equal(hn, "module") ||
                                                                    (
                                                                      al_equal(hn, "trait") ||
                                                                      (
                                                                        al_equal(hn, "impl") ||
                                                                        (
                                                                          al_equal(hn, "pack-dyn") ||
                                                                          (
                                                                            al_equal(hn, "import") ||
                                                                            (
                                                                              al_equal(hn, "export") ||
                                                                              (
                                                                                al_equal(hn, "setq") ||
                                                                                (
                                                                                  al_equal(hn, "defvar") ||
                                                                                  (
                                                                                    al_equal(hn, "while") ||
                                                                                    (
                                                                                      al_equal(hn, "with-arena") ||
                                                                                      (
                                                                                        al_equal(hn, "catch-return") ||
                                                                                        (
                                                                                          al_equal(hn, "return-val") ||
                                                                                          (
                                                                                            al_equal(hn, "values") ||
                                                                                            (al_equal(hn, "future") || (al_equal(hn, "map") || al_equal(hn, "->>")))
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
            )
          )
        )
      )
    )
  );
}

/** Validates that a single ->> pipeline step is a callable symbol or proper list with an allowed head. */
export function xaeThreadValidateStep(step: unknown): unknown {
  if (symbolp(step)) {
    if (((step === null) || al_truthy(xaeThreadBadHeadP(stringDowncase(al_str(step)))))) {
      return xaeRaise(("Invalid ->> step: " + xaeFormatSexp(step)));
    } else {
      return true;
    }
  } else if ((pairp(step) && al_truthy(xaeProperListP(step)))) {
    const shd = head(step);
    if ((pairp(shd) ||
      (symbolp(shd) &&
        (!(shd === null)) &&
        (!al_truthy(xaeThreadBadHeadP(stringDowncase(al_str(shd)))))))) {
      return true;
    } else {
      return xaeRaise(("Invalid ->> step: " + xaeFormatSexp(step)));
    }
  } else {
    return xaeRaise(("Invalid ->> step: " + xaeFormatSexp(step)));
  }
}

/** Validates every step in a ->> pipeline before evaluating its seed expression. */
export function xaeThreadValidateSteps(steps: unknown): unknown {
  if ((steps === null)) {
    return true;
  } else {
    xaeThreadValidateStep(head(steps));
    return xaeThreadValidateSteps(tail(steps));
  }
}

/** Rewrites one ->> step by appending the quoted prior result as its final argument. */
export function xaeThreadBuildStep(step: unknown, val: unknown): unknown {
  const _chk = xaeThreadValidateStep(step);
  const qval = [sym("quote"), val];
  if (symbolp(step)) {
    return [step, qval];
  } else {
    return append(step, [qval]);
  }
}

/** Evaluates a ->> pipeline step-by-step with explicit unboxed depth `d`, preserving tail position on the final step. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalThreadStepsD(steps: unknown, val: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((tail(steps) === null)) {
    return xaeEvalRawD(xaeThreadBuildStep(head(steps), val), lenv, genv, d);
  } else {
    const [nv, ng1] = xaeEvalNtD(xaeThreadBuildStep(head(steps), val), lenv, genv, d);
    return xaeEvalThreadStepsD(tail(steps), nv, lenv, ng1, d);
  }
}

/** Core tail-position expression evaluator threading unboxed depth `d` with inline 2-frame lexical hit fast path. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalRawD(expr: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if (symbolp(expr)) {
    if ((pairp(lenv) && al_eq(head(head(lenv)), expr))) {
      return [tail(head(lenv)), genv];
    } else if ((pairp(lenv) && pairp(tail(lenv)) && al_eq(head(head(tail(lenv))), expr))) {
      return [tail(head(tail(lenv))), genv];
    } else {
      const v = xaeEnvLookup(expr, lenv, genv);
      return [(al_truthy(functionp(v)) ? xaeChkNotTraitValue(expr, v) : v), genv];
    }
  } else if ((!pairp(expr))) {
    return [expr, genv];
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if (symbolp(hd)) {
      return xaeEvalSpecialD(hd, args, lenv, genv, d);
    } else {
      const [fn, ng1] = xaeEvalNtD(hd, lenv, genv, d);
      const [argVals, ng2] = xaeEvalArgsD(args, lenv, ng1, d);
      return xaeApplyTailD(fn, argVals, ng2, d);
    }
  }
}

/** Core tail-position expression evaluator returning raw values (including multi-value envelopes) and updated genv. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalRaw(expr: unknown, lenv: unknown, genv: unknown): unknown {
  return xaeEvalRawD(expr, lenv, genv, xaeGenvDepth(genv));
}

/** Evaluates a top-level progn body sequentially, dispatching nested top-level type declarations via xae-eval. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalTopProgn(forms: unknown, genv: unknown, last: unknown): unknown {
  if ((forms === null)) {
    return [last, genv];
  } else {
    const [v, ng] = xaeEval(head(forms), genv);
    return xaeEvalTopProgn(tail(forms), ng, v);
  }
}

/** Whether `hd` heads a definition, struct, data, trait, impl or FFI declaration, which only top level declares. */
export function xaeTopDeclHeadP(hd: unknown): boolean {
  switch (hd) {
    case sym("defun"):
    case sym("defun-local"):
    case sym("def"):
    case sym("def-"):
    case sym("extern-c"):
    case sym("export-c"):
    case sym("defstruct"):
    case sym("struct"):
    case sym("data"):
    case sym("trait"):
    case sym("impl"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Runs a top-level declaration (`xae-top-decl-head-p`) with its handler. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalTopDecl(hd: unknown, args: unknown, genv: unknown): unknown {
  switch (hd) {
    case sym("defun"):
    case sym("defun-local"):
    case sym("def"):
    case sym("def-"):
    {
      return xaeEvalDefForm(args, null, genv);
    }
    case sym("extern-c"):
    {
      return xaeEvalExternC(args, genv);
    }
    case sym("export-c"):
    {
      return xaeEvalExportC(args, genv);
    }
    case sym("defstruct"):
    case sym("struct"):
    {
      return xaeEvalDefstruct(args, genv);
    }
    case sym("data"):
    {
      return xaeEvalData(args, genv);
    }
    case sym("trait"):
    {
      return xaeEvalTrait(args, genv);
    }
    default:
    {
      return xaeEvalImpl(args, genv);
    }
  }
}

/**
 * A declaration head below top level declares nothing: the compiler reads the form as a call, so a local or global
 * function of that name is called and an unbound head raises the compiler's own diagnostic.
 */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalNontopDeclD(hd: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((al_truthy(xaeLenvFind(hd, lenv)) || xaeGenvBindings(genv).has(hd))) {
    return xaeEvalCallSlow(hd, args, lenv, genv, d);
  } else {
    return xaeRaise(("Unbound variable: " + al_str(hd)));
  }
}

/** Top-level single-value expression evaluator in an empty lexical environment, dispatching top-level declarations. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEval(expr: unknown, genv: unknown): unknown {
  if ((pairp(expr) && symbolp(head(expr)) && al_eq(head(expr), sym("type")))) {
    return xaeEvalType(tail(expr), genv);
  } else if ((pairp(expr) &&
    symbolp(head(expr)) &&
    al_eq(head(expr), sym("progn")) &&
    al_truthy(xaeProperListP(expr)))) {
    return xaeEvalTopProgn(tail(expr), genv, null);
  } else if ((pairp(expr) && symbolp(head(expr)) && al_truthy(xaeTopDeclHeadP(head(expr))))) {
    return xaeEvalTopDecl(head(expr), tail(expr), genv);
  } else {
    const smap = xaeGenvStructs(genv);
    if (((!al_truthy(xaeXatDeclHeadP(expr))) &&
      ((!((smap.get(sym("__xat_any_gen")) ?? null) === null)) ||
        (!((smap.get(sym("__xat_any_trait")) ?? null) === null))))) {
      xaeXatAuditForm(expr, new Map(), smap, null);
    } else {
      "";
    }
    return xaeEvalNt(expr, null, genv);
  }
}

/** True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows. */
export function xaeT18cBorHeadP(s: string): boolean {
  return (
    al_equal(s, "&vec") ||
    (
      al_equal(s, "&map") ||
      (
        al_equal(s, "&record") ||
        (
          al_equal(s, "&strbuf") ||
          (
            al_equal(s, "&i64-vec") ||
            (
              al_equal(s, "&f64-vec") ||
              (al_equal(s, "&f32-vec") || (al_equal(s, "&i32-vec") || al_equal(s, "&u8-vec")))
            )
          )
        )
      )
    )
  );
}

/** The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged. */
export function xaeT18cEraseType(ty: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && al_truthy(xaeT18cBorHeadP(stringDowncase(al_str(ty)))))) {
    return stringToSymbol(al_sub(al_str(ty), 1n, al_len(al_str(ty))));
  } else if ((pairp(ty) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    al_truthy(xaeT18cBorHeadP(stringDowncase(al_str(head(ty))))))) {
    return cons(stringToSymbol(al_sub(al_str(head(ty)), 1n, al_len(al_str(head(ty))))), tail(ty));
  } else {
    return ty;
  }
}

/** A parameter list with the top-level type of every `(name Type ...)` parameter erased. */
export function xaeT18cEraseParams(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return xaeRevAppendTail(acc, ps);
  } else {
    const p = head(ps);
    return xaeT18cEraseParams(tail(ps), cons(
      (
        (pairp(p) && pairp(tail(p)))
          ? cons(head(p), cons(xaeT18cEraseType(head(tail(p))), tail(tail(p))))
          : p
      ),
      acc
    ));
  }
}

/** Reverses `acc` in front of an (improper) tail. */
export function xaeRevAppendTail(acc: unknown, tail_2: unknown): unknown {
  if ((acc === null)) {
    return tail_2;
  } else {
    return xaeRevAppendTail(tail(acc), cons(head(acc), tail_2));
  }
}

/**
 * One top-level form with borrow parameter types erased: a `def` / `def-` (or long-form alias) has its parameter list
 * rewritten, a `(module ...)` has its body rewritten, anything else is unchanged.
 */
export function xaeT18cEraseForm(f: unknown): unknown {
  if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && pairp(tail(f))))) {
    return f;
  } else {
    const h = stringDowncase(al_str(head(f)));
    if (((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local")) &&
      pairp(tail(tail(f))))) {
      return cons(
        head(f),
        cons(head(tail(f)), cons(xaeT18cEraseParams(head(tail(tail(f))), null), tail(tail(tail(f)))))
      );
    } else if (al_equal(h, "module")) {
      return cons(head(f), cons(head(tail(f)), xaeT18cEraseForms(tail(tail(f)), null)));
    } else {
      return f;
    }
  }
}

/** Every top-level form with borrow parameter types erased (`xae-eval-program` runs it first). */
export function xaeT18cEraseForms(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return xaeRevAppendTail(acc, forms);
  } else {
    return xaeT18cEraseForms(tail(forms), cons(xaeT18cEraseForm(head(forms)), acc));
  }
}

/**
 * Wave-T18 evaluator suite ("t18c"): `&` borrow parameters (top level, `def-`, inside a module, `&record`) are
 * validated, erased and evaluated with value semantics, including a lent value read after an update of its owner.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeTestT18c(): unknown {
  return xaeAssertRun(
    "t18c-borrow-params",
    "(def rd ((v (&vec i64)) (s &strbuf) (m (&map str i64)) (p &i64-vec)) -> i64\n         (+ (len v) (+ (strbuf-len s) (+ (map-get-or m \"k\" 0) (i64-vec-ref p 0)))))\n       (def- two ((a (&vec i64)) (b (&vec i64))) -> i64 (+ (len a) (len b)))\n       (module mb (export run) (def run ((r (&record (:a i64)))) -> i64 (get r ':a)))\n       (import mb :as m)\n       (let* ((v (vec 1 2 3)) (n (rd v (strbuf-push-str! (strbuf-new 4) \"ab\") (map \"k\" 5) (i64-vec-make 2 7)))\n              (w (vec-set v 0 9)))\n         (list n (two v w) (at v 0) (at w 0) (m/run (map ':a 4))))",
    [17n, 6n, 1n, 9n, 4n],
    xaeMakeEnv()
  );
}

