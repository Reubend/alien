// [Alien pure view (ts) | 67 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Search byte strings with the native scanner rather than walking candidate offsets in Alien. */
export function xaoStrContainsP(hay: string, needle: string): boolean {
  return (al_bool((al_len(needle) === 0n)) || al_bool((stringFind(hay, needle, 0n) >= 0n)));
}

/** Test a literal prefix without slicing or walking its bytes in Alien. */
export function xaoStrStartsWithP(s: string, pfx: string): boolean {
  return stringEqAt(s, 0n, pfx);
}

/** Concatenate certificate fragments with the native separator-aware builder. */
export function xaoJoin(items: XaoStrList, sep: string): string {
  return stringJoin(items, sep);
}

/** Identify Lean 4 reserved keywords and forbidden proof tokens (sorry, axiom, native_decide) for identifier escaping. */
export function xaoLeanKeywordP(s: unknown): unknown {
  return (
    al_equal(s, "def") ||
    (
      al_equal(s, "end") ||
      (
        al_equal(s, "if") ||
        (
          al_equal(s, "then") ||
          (
            al_equal(s, "else") ||
            (
              al_equal(s, "match") ||
              (
                al_equal(s, "with") ||
                (
                  al_equal(s, "let") ||
                  (
                    al_equal(s, "in") ||
                    (
                      al_equal(s, "do") ||
                      (
                        al_equal(s, "fun") ||
                        (
                          al_equal(s, "by") ||
                          (
                            al_equal(s, "where") ||
                            (
                              al_equal(s, "import") ||
                              (
                                al_equal(s, "namespace") ||
                                (
                                  al_equal(s, "theorem") ||
                                  (
                                    al_equal(s, "lemma") ||
                                    (
                                      al_equal(s, "inductive") ||
                                      (
                                        al_equal(s, "structure") ||
                                        (
                                          al_equal(s, "class") ||
                                          (
                                            al_equal(s, "instance") ||
                                            (
                                              al_equal(s, "return") ||
                                              (
                                                al_equal(s, "for") ||
                                                (
                                                  al_equal(s, "partial") ||
                                                  (
                                                    al_equal(s, "mutual") ||
                                                    (
                                                      al_equal(s, "open") ||
                                                      (
                                                        al_equal(s, "variable") ||
                                                        (
                                                          al_equal(s, "section") ||
                                                          (
                                                            al_equal(s, "private") ||
                                                            (
                                                              al_equal(s, "protected") ||
                                                              (
                                                                al_equal(s, "abbrev") ||
                                                                (
                                                                  al_equal(s, "axiom") ||
                                                                  (
                                                                    al_equal(s, "opaque") ||
                                                                    (
                                                                      al_equal(s, "example") ||
                                                                      (
                                                                        al_equal(s, "have") ||
                                                                        (
                                                                          al_equal(s, "show") ||
                                                                          (
                                                                            al_equal(s, "from") ||
                                                                            (
                                                                              al_equal(s, "calc") ||
                                                                              (
                                                                                al_equal(s, "try") ||
                                                                                (
                                                                                  al_equal(s, "deriving") ||
                                                                                  (
                                                                                    al_equal(s, "extends") ||
                                                                                    (
                                                                                      al_equal(s, "true") ||
                                                                                      (
                                                                                        al_equal(s, "false") ||
                                                                                        (
                                                                                          al_equal(s, "type") ||
                                                                                          (
                                                                                            al_equal(s, "prop") ||
                                                                                            (
                                                                                              al_equal(s, "at") ||
                                                                                              (
                                                                                                al_equal(s, "of") ||
                                                                                                (
                                                                                                  al_equal(s, "to") ||
                                                                                                  (
                                                                                                    al_equal(s, "is") ||
                                                                                                    (
                                                                                                      al_equal(s, "as") ||
                                                                                                      (
                                                                                                        al_equal(s, "noncomputable") ||
                                                                                                        (
                                                                                                          al_equal(s, "forall") ||
                                                                                                          (
                                                                                                            al_equal(s, "exists") ||
                                                                                                            (
                                                                                                              al_equal(s, "sorry") ||
                                                                                                              (
                                                                                                                al_equal(s, "admit") ||
                                                                                                                (
                                                                                                                  al_equal(s, "sorryAx") ||
                                                                                                                  (
                                                                                                                    al_equal(s, "unsafe") ||
                                                                                                                    (al_equal(s, "extern") || (al_equal(s, "implemented_by") || al_equal(s, "native_decide")))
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

/** Check whether a byte is valid in an ASCII Lean 4 identifier (letter, digit, or underscore). */
export function xaoLeanIdentCharP(c: unknown): unknown {
  return (
    (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
    (
      (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
      ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 95n)))
    )
  );
}

/** Map non-identifier Alien symbol punctuation to readable, injective Lean 4 identifier suffixes. */
export function xaoLeanSanChar(c: unknown): unknown {
  if ((c === 45n)) {
    return "_";
  } else if ((c === 63n)) {
    return "_p";
  } else if ((c === 33n)) {
    return "_bang";
  } else if ((c === 43n)) {
    return "_plus";
  } else if ((c === 42n)) {
    return "_star";
  } else if ((c === 47n)) {
    return "_slash";
  } else if ((c === 61n)) {
    return "_eq";
  } else if ((c === 60n)) {
    return "_lt";
  } else if ((c === 62n)) {
    return "_gt";
  } else {
    return ("_c" + al_str(c) + "_");
  }
}

/** Sanitize every character of an Alien symbol into valid Lean 4 identifier syntax. */
export function xaoLeanSanLoop(s: unknown, i: unknown, n: unknown, start: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (start === 0n))) {
      return s;
    } else {
      const acc1 = ((start < n) ? cons(al_sub(s, start, n), acc) : acc);
      return bytesConcat(reverse(acc1));
    }
  } else {
    const c = al_at(s, i);
    if (al_truthy(xaoLeanIdentCharP(c))) {
      return xaoLeanSanLoop(s, al_wrap((i + 1n)), n, start, acc);
    } else {
      const acc1 = ((i > start) ? cons(al_sub(s, start, i), acc) : acc);
      return xaoLeanSanLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xaoLeanSanChar(c), acc1));
    }
  }
}

/** Convert an Alien symbol into a hygienic Lean 4 identifier avoiding keywords and internal _lv_/_xa_ prefixes. */
export function xaoLeanIdent(sym_2: unknown): unknown {
  const raw = (symbolp(sym_2) ? al_str(sym_2) : sym_2);
  const san = xaoLeanSanLoop(raw, 0n, al_len(raw), 0n, null);
  const san1 = ((al_len(san) === 0n) ? "v_empty" : san);
  const c0 = al_at(san1, 0n);
  const san2 = (((c0 >= 48n) && (c0 <= 57n)) ? ("v_" + san1) : san1);
  const san3 = (
    (al_truthy(xaoStrStartsWithP(san2, "_lv_")) ||
      al_truthy(xaoStrStartsWithP(san2, "_hlv_")) ||
      al_truthy(xaoStrStartsWithP(san2, "_xa_")))
      ? ("u" + san2)
      : san2
  );
  if (al_truthy(xaoLeanKeywordP(san3))) {
    return (san3 + "_v");
  } else {
    return san3;
  }
}

/** Sanitize a built-in law name to match its theorem name (law_<name>_sound) in alien_opt_rules.lean. */
export function xaoLeanLawIdent(sym_2: unknown): unknown {
  const s = al_str(sym_2);
  return xaoLeanSanLoop(s, 0n, al_len(s), 0n, null);
}

/** Format an integer literal for Lean 4, parenthesizing negative values. */
export function xaoLeanInt(n: unknown): unknown {
  if ((n < 0n)) {
    return ("(" + al_str(n) + ")");
  } else {
    return al_str(n);
  }
}

/** Escape quotes, backslashes, and control characters for Lean 4 string literals. */
export function xaoLeanEscLoop(s: unknown, i: unknown, n: unknown, start: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (start === 0n))) {
      return s;
    } else {
      const acc1 = ((start < n) ? cons(al_sub(s, start, n), acc) : acc);
      return bytesConcat(reverse(acc1));
    }
  } else {
    const c = al_at(s, i);
    const esc = (() => {
      switch (c) {
        case 34n:
        {
          return "\\\"";
        }
        case 92n:
        {
          return "\\\\";
        }
        case 10n:
        {
          return "\\n";
        }
        case 13n:
        {
          return "\\r";
        }
        case 9n:
        {
          return "\\t";
        }
        default:
        {
          return null;
        }
      }
    })();
    if ((esc === null)) {
      return xaoLeanEscLoop(s, al_wrap((i + 1n)), n, start, acc);
    } else {
      const acc1 = ((i > start) ? cons(al_sub(s, start, i), acc) : acc);
      return xaoLeanEscLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(esc, acc1));
    }
  }
}

/** Format a string as a double-quoted Lean 4 literal. */
export function xaoLeanStr(s: unknown): unknown {
  return ("\"" + xaoLeanEscLoop(s, 0n, al_len(s), 0n, null) + "\"");
}

/** Prepend a string to a list only if not already present (preserving manifest uniqueness). */
export function xaoAddUniqStr(s: string, xs: XaoStrList): XaoStrList {
  return xaoAddUniqElem(s, xs);
}

/** Collect distinct law names and step rule names referenced in a rewrite step chain. */
export function xaoCollectStepsRules(steps: unknown, lawsAcc: unknown, stepsAcc: unknown): unknown {
  if ((steps === null)) {
    return [lawsAcc, stepsAcc];
  } else {
    const st = head(steps);
    const rname = nth(2n, st);
    const rs = al_str(rname);
    const sacc1 = xaoAddUniqStr(rs, stepsAcc);
    const lacc1 = (al_eq(rname, sym("const-fold")) ? lawsAcc : xaoAddUniqStr(rs, lawsAcc));
    return xaoCollectStepsRules(tail(steps), lacc1, sacc1);
  }
}

/** Collect used law and step names across a list of structured proof certificates. */
export function xaoPcertListCollectRules(pcs: unknown, lawsAcc: unknown, stepsAcc: unknown): unknown {
  if ((pcs === null)) {
    return [lawsAcc, stepsAcc];
  } else {
    const [l1, s1] = xaoPcertCollectRules(head(pcs), lawsAcc, stepsAcc);
    return xaoPcertListCollectRules(tail(pcs), l1, s1);
  }
}

/** Collect used law and step names from per-binding proof certificates. */
export function xaoBcertsCollectRules(bcerts: unknown, lawsAcc: unknown, stepsAcc: unknown): unknown {
  if ((bcerts === null)) {
    return [lawsAcc, stepsAcc];
  } else {
    const bc = head(bcerts);
    if ((bc === null)) {
      return xaoBcertsCollectRules(tail(bcerts), lawsAcc, stepsAcc);
    } else {
      const [l1, s1] = xaoPcertCollectRules(al_at(bc, 3n), lawsAcc, stepsAcc);
      return xaoBcertsCollectRules(tail(bcerts), l1, s1);
    }
  }
}

/** Recursively traverse a structured proof certificate (steps, let, let*, app, opaque) to list used rules. */
export function xaoPcertCollectRules(pc: unknown, lawsAcc: unknown, stepsAcc: unknown): unknown {
  if ((pc === null)) {
    return [lawsAcc, stepsAcc];
  } else {
    const tag = al_at(pc, 0n);
    if (al_eq(tag, sym("steps"))) {
      return xaoCollectStepsRules(al_at(pc, 1n), lawsAcc, stepsAcc);
    } else if ((al_eq(tag, sym("let*")) || al_eq(tag, sym("let")))) {
      const [l1, s1] = xaoBcertsCollectRules(al_at(pc, 1n), lawsAcc, stepsAcc);
      return xaoPcertCollectRules(al_at(pc, 2n), l1, s1);
    } else if (al_eq(tag, sym("app"))) {
      const [l1, s1] = xaoPcertListCollectRules(al_at(pc, 4n), lawsAcc, stepsAcc);
      return xaoCollectStepsRules(al_at(pc, 5n), l1, s1);
    } else if (al_eq(tag, sym("opaque"))) {
      return xaoPcertListCollectRules(al_at(pc, 1n), lawsAcc, stepsAcc);
    } else {
      return [lawsAcc, stepsAcc];
    }
  }
}

/** Aggregate all law and step names used across every certified defun record for the Lean 4 manifest. */
export function xaoCollectCrecsRules(crecs: unknown, lawsAcc: unknown, stepsAcc: unknown): unknown {
  if ((crecs === null)) {
    return [reverse(lawsAcc), reverse(stepsAcc)];
  } else {
    const rec = head(crecs);
    const [l1, s1] = xaoPcertListCollectRules(al_at(rec, 5n), lawsAcc, stepsAcc);
    return xaoCollectCrecsRules(tail(crecs), l1, s1);
  }
}

/** Insert the declared built-in law names into a linear lookup map. */
export function xaoBuiltinLawNamesMapLoop(names: XaoSymList, m: XaoUniqSymSet): XaoUniqSymSet {
  if ((names === null)) {
    return m;
  } else {
    return xaoBuiltinLawNamesMapLoop(tail(names), mapPut(m, head(names), true));
  }
}

/** Build the membership map of kernel-certified built-in law names without recompiling the law suite. */
export function xaoBuiltinLawNamesMap(): XaoSymSet {
  return xaoBuiltinLawNamesMapLoop(xaoBuiltinLawNames(), new Map());
}

/** Map each Alien operator supported by AlienOptRules to its arity and Lean 4 evaluator function name. */
export function xaoCertOpInfo(op: unknown): unknown {
  switch (op) {
    case sym("+"):
    {
      return cons(2n, "evalAdd");
    }
    case sym("-"):
    {
      return cons(2n, "evalSub");
    }
    case sym("*"):
    {
      return cons(2n, "evalMul");
    }
    case sym("fx+"):
    {
      return cons(2n, "evalFxAdd");
    }
    case sym("fx-"):
    {
      return cons(2n, "evalFxSub");
    }
    case sym("fx*"):
    {
      return cons(2n, "evalFxMul");
    }
    case sym("fxand"):
    {
      return cons(2n, "evalFxAnd");
    }
    case sym("fxor"):
    {
      return cons(2n, "evalFxOr");
    }
    case sym("fxxor"):
    {
      return cons(2n, "evalFxXor");
    }
    case sym("fxshl"):
    {
      return cons(2n, "evalFxShl");
    }
    case sym("fxshr"):
    {
      return cons(2n, "evalFxShr");
    }
    case sym("fx<"):
    {
      return cons(2n, "evalFxLt");
    }
    case sym("fx>"):
    {
      return cons(2n, "evalFxGt");
    }
    case sym("fx<="):
    {
      return cons(2n, "evalFxLe");
    }
    case sym("fx>="):
    {
      return cons(2n, "evalFxGe");
    }
    case sym("fx="):
    {
      return cons(2n, "evalFxEq");
    }
    case sym("<"):
    {
      return cons(2n, "evalLt");
    }
    case sym(">"):
    {
      return cons(2n, "evalGt");
    }
    case sym("<="):
    {
      return cons(2n, "evalLe");
    }
    case sym(">="):
    {
      return cons(2n, "evalGe");
    }
    case sym("="):
    {
      return cons(2n, "evalNumEq");
    }
    case sym("equal"):
    {
      return cons(2n, "evalEqual");
    }
    case sym("not"):
    {
      return cons(1n, "evalNot");
    }
    case sym("null"):
    {
      return cons(1n, "evalNull");
    }
    case sym("pairp"):
    {
      return cons(1n, "evalPairp");
    }
    case sym("numberp"):
    {
      return cons(1n, "evalNumberp");
    }
    case sym("car"):
    {
      return cons(1n, "evalCar");
    }
    case sym("cdr"):
    {
      return cons(1n, "evalCdr");
    }
    case sym("reverse"):
    {
      return cons(1n, "evalReverse");
    }
    case sym("cons"):
    {
      return cons(2n, "evalCons");
    }
    case sym("append"):
    {
      return cons(2n, "evalAppend");
    }
    case sym("and"):
    {
      return cons(2n, "evalAnd");
    }
    case sym("or"):
    {
      return cons(2n, "evalOr");
    }
    case sym("if"):
    {
      return cons(3n, "evalIf");
    }
    default:
    {
      return null;
    }
  }
}

/** Verify that every argument expression lies within the Lean 4 certificateable fragment. */
export function xaoCertExprListOkP(args: unknown, vmap: unknown, shadow: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xaoCertExprOkP(head(args), vmap, shadow))) {
    return xaoCertExprListOkP(tail(args), vmap, shadow);
  } else {
    return null;
  }
}

/** Validate let/let* bindings for Lean 4 certificate emission while updating bound-variable and shadow maps. */
export function xaoCertLetBindsOkP(binds: unknown, vmap: unknown, shadow: unknown, seqP: unknown, vmapOut: unknown, shadowOut: unknown): unknown {
  if ((binds === null)) {
    return [true, vmapOut, shadowOut];
  } else {
    const b = head(binds);
    if ((!(pairp(b) && al_truthy(xaoListLenEq(b, 2n))))) {
      return [null, vmapOut, shadowOut];
    } else {
      const vs = xaoBindVarSym(b);
      if (((vs === null) ||
        al_eq(vs, sym("__xa_nil_sym")) ||
        (!(al_truthy(xaoCertExprOkP(head(tail(b)), vmap, shadow)))))) {
        return [null, vmapOut, shadowOut];
      } else {
        const vm1 = mapPut(vmapOut, vs, true);
        const sh1 = mapPut(shadowOut, vs, true);
        if (al_truthy(seqP)) {
          return xaoCertLetBindsOkP(tail(binds), vm1, sh1, true, vm1, sh1);
        } else {
          return xaoCertLetBindsOkP(tail(binds), vmap, shadow, null, vm1, sh1);
        }
      }
    }
  }
}

/** Check whether an expression can be faithfully translated into AlienOptRules Lean 4 terms. */
export function xaoCertExprOkP(expr: unknown, vmap: unknown, shadow: unknown): unknown {
  if ((expr === null)) {
    return al_bool((!shadow.has(sym("__xa_nil_sym"))));
  } else if (al_eq(expr, true)) {
    return al_bool((!shadow.has(true)));
  } else if (al_truthy(xaoIntLitP(expr))) {
    return true;
  } else if (symbolp(expr)) {
    return al_bool(vmap.has(expr));
  } else if ((!(pairp(expr) && al_truthy(xaoProperListP(expr)) && symbolp(head(expr))))) {
    return null;
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if (((al_eq(hd, sym("let")) || al_eq(hd, sym("let*"))) &&
      al_truthy(xaoListLenEq(expr, 3n)) &&
      al_truthy(xaoProperListP(head(tail(expr)))))) {
      const [ok, vm2, sh2] = xaoCertLetBindsOkP(head(tail(expr)), vmap, shadow, al_eq(hd, sym("let*")), vmap, shadow);
      return (al_truthy(ok) ? xaoCertExprOkP(nth(2n, expr), vm2, sh2) : null);
    } else if (shadow.has(hd)) {
      return null;
    } else if (al_eq(hd, sym("list"))) {
      return xaoCertExprListOkP(args, vmap, shadow);
    } else {
      const info = xaoCertOpInfo(hd);
      return (
        (!(info === null))
          ? (al_truthy(xaoListLenEq(args, head(info))) ? xaoCertExprListOkP(args, vmap, shadow) : null)
          : null
      );
    }
  }
}

/** Check that a single Lean certificate rewrite step replays cleanly at root or via valid single-argument congruence under `tctx`. */
// local
function xaoCertOneStepReplaysP(sfrom: unknown, sto: unknown, srule: unknown, sdir: unknown, vmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, tctx: unknown): boolean {
  const vshadow = xaoShadowAddSyms(mapKeys(vmap), shadow);
  if (al_equal(sfrom, sto)) {
    return true;
  } else if (((!(lawMap === null)) &&
    al_truthy(xaoVerifyRootStepKCtx(sfrom, sto, srule, sdir, lawMap, null, vshadow, intVars, sym("untyped"), tctx)))) {
    return true;
  } else if ((!(pairp(sfrom) &&
    pairp(sto) &&
    symbolp(head(sfrom)) &&
    al_eq(head(sfrom), head(sto)) &&
    al_truthy(xaoProperListP(tail(sfrom))) &&
    al_truthy(xaoProperListP(tail(sto))) &&
    (xaoProperListLen(tail(sfrom)) === xaoProperListLen(tail(sto)))))) {
    return null;
  } else {
    const a1 = tail(sfrom);
    const a2 = tail(sto);
    const sdiff = xaoFindSingleDiffLoop(a1, a2, null);
    if ((sdiff === null)) {
      return null;
    } else {
      const didx = xaoFindDiffIdxLoop(a1, a2, 0n);
      if ((didx < 0n)) {
        return null;
      } else {
        return xaoCertOneStepReplaysP(nth(didx, a1), nth(didx, a2), srule, sdir, vmap, vshadow, intVars, lawMap, tctx);
      }
    }
  }
}

/** Verify that every step in a proof chain uses only built-in/const-fold rules, certificateable terms, and replays under `tctx`. */
// local
function xaoCertStepsOkPCtx(steps: unknown, vmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, bmap: unknown, tctx: unknown): unknown {
  if ((steps === null)) {
    return true;
  } else {
    const st = head(steps);
    const sfrom = nth(0n, st);
    const sto = nth(1n, st);
    const srule = nth(2n, st);
    const sdir = nth(3n, st);
    if (((al_eq(srule, sym("const-fold")) || bmap.has(srule)) &&
      al_truthy(xaoCertExprOkP(sfrom, vmap, shadow)) &&
      al_truthy(xaoCertExprOkP(sto, vmap, shadow)) &&
      ((lawMap === null) ||
        al_truthy(xaoCertOneStepReplaysP(sfrom, sto, srule, sdir, vmap, shadow, intVars, lawMap, tctx))))) {
      return xaoCertStepsOkPCtx(tail(steps), vmap, shadow, intVars, lawMap, bmap, tctx);
    } else {
      return null;
    }
  }
}

/** Verify per-argument proof certificates for a bottom-up optimized operator application under `tctx`. */
// local
function xaoCertArgPcertsOkPCtx(origs: unknown, opts: unknown, pcs: unknown, vmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, bmap: unknown, tctx: unknown): unknown {
  if (((origs === null) && (opts === null) && (pcs === null))) {
    return true;
  } else if (((origs === null) || (opts === null) || (pcs === null))) {
    return null;
  } else {
    if (al_truthy(xaoCertPcertOkPCtx(head(origs), head(opts), head(pcs), vmap, shadow, intVars, lawMap, bmap, tctx))) {
      return xaoCertArgPcertsOkPCtx(tail(origs), tail(opts), tail(pcs), vmap, shadow, intVars, lawMap, bmap, tctx);
    } else {
      return null;
    }
  }
}

/** Verify binding RHS proof certificates for a let or let* form under `tctx`, tracking `int-vars` for step replay. */
// local
function xaoCertBcertsOkPCtx(bcerts: unknown, vmap: unknown, shadow: unknown, evalIv: unknown, seqP: unknown, vmapOut: unknown, shadowOut: unknown, ivOut: unknown, lawMap: unknown, bmap: unknown, tctx: unknown): unknown {
  if ((bcerts === null)) {
    return [true, vmapOut, shadowOut, ivOut];
  } else {
    const bc = head(bcerts);
    if ((bc === null)) {
      return [null, vmapOut, shadowOut, ivOut];
    } else {
      const vs = al_at(bc, 0n);
      const ro = al_at(bc, 1n);
      const rn = al_at(bc, 2n);
      const rp = al_at(bc, 3n);
      if (((vs === null) ||
        al_eq(vs, sym("__xa_nil_sym")) ||
        (!(al_truthy(xaoCertPcertOkPCtx(ro, rn, rp, vmap, shadow, evalIv, lawMap, bmap, tctx)))))) {
        return [null, vmapOut, shadowOut, ivOut];
      } else {
        const vm1 = mapPut(vmapOut, vs, true);
        const sh1 = mapPut(shadowOut, vs, true);
        const blhs = al_vec_get_or(bc, 4n, vs);
        const iv1 = ((evalIv === null) ? ivOut : (al_truthy(seqP) ? xaoBindUpdateIntvarsCtx([blhs, rn], shadow, evalIv, tctx) : xaoBindUpdateIntvarsIntoCtx([blhs, rn], shadow, evalIv, ivOut, tctx)));
        if (al_truthy(seqP)) {
          return xaoCertBcertsOkPCtx(tail(bcerts), vm1, sh1, iv1, true, vm1, sh1, iv1, lawMap, bmap, tctx);
        } else {
          return xaoCertBcertsOkPCtx(tail(bcerts), vmap, shadow, evalIv, null, vm1, sh1, iv1, lawMap, bmap, tctx);
        }
      }
    }
  }
}

/** Decide whether a structured proof certificate can be emitted as a complete sorry-free Lean 4 proof under `tctx`. */
// local
function xaoCertPcertOkPCtx(orig: unknown, opt: unknown, pcert: unknown, vmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, bmap: unknown, tctx: unknown): unknown {
  if ((pcert === null)) {
    return (al_equal(orig, opt) ? xaoCertExprOkP(orig, vmap, shadow) : null);
  } else {
    const tag = al_at(pcert, 0n);
    if (al_eq(tag, sym("steps"))) {
      return (
        al_truthy(xaoCertExprOkP(orig, vmap, shadow))
          ? (
            al_truthy(xaoCertExprOkP(opt, vmap, shadow))
              ? xaoCertStepsOkPCtx(al_at(pcert, 1n), vmap, shadow, intVars, lawMap, bmap, tctx)
              : null
          )
          : null
      );
    } else if ((al_eq(tag, sym("let*")) || al_eq(tag, sym("let")))) {
      return (
        pairp(orig)
          ? (
            pairp(opt)
              ? (
                al_truthy(xaoListLenEq(orig, 3n))
                  ? (
                    al_truthy(xaoListLenEq(opt, 3n))
                      ? (() => {
                        const [ok, vm2, sh2, iv2] = xaoCertBcertsOkPCtx(al_at(pcert, 1n), vmap, shadow, intVars, al_eq(tag, sym("let*")), vmap, shadow, intVars, lawMap, bmap, tctx);
                        return (
                          al_truthy(ok)
                            ? xaoCertPcertOkPCtx(nth(2n, orig), nth(2n, opt), al_at(pcert, 2n), vm2, sh2, iv2, lawMap, bmap, tctx)
                            : null
                        );
                      })()
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    } else if (al_eq(tag, sym("app"))) {
      return (
        al_truthy(xaoCertExprOkP(orig, vmap, shadow))
          ? (
            al_truthy(xaoCertExprOkP(opt, vmap, shadow))
              ? (
                al_truthy(xaoCertArgPcertsOkPCtx(al_at(pcert, 2n), al_at(pcert, 3n), al_at(pcert, 4n), vmap, shadow, intVars, lawMap, bmap, tctx))
                  ? xaoCertStepsOkPCtx(al_at(pcert, 5n), vmap, shadow, intVars, lawMap, bmap, tctx)
                  : null
              )
              : null
          )
          : null
      );
    } else {
      return null;
    }
  }
}

/** Return true if an inferred Lean 4 semantic predicate guarantees trap-free totality. */
export function xaoPredIsTotalP(pk: unknown): unknown {
  return (
    al_eq(pk, sym("tfix")) ||
    (al_eq(pk, sym("tint")) || (al_eq(pk, sym("tlist")) || al_eq(pk, sym("total"))))
  );
}

/** Return true if an inferred Lean 4 semantic predicate guarantees an integer result when ok. */
export function xaoPredIsIntP(pk: unknown): unknown {
  return (
    al_eq(pk, sym("tfix")) ||
    (al_eq(pk, sym("tint")) || (al_eq(pk, sym("fix")) || al_eq(pk, sym("int"))))
  );
}

/** Return true if an inferred Lean 4 semantic predicate guarantees a total integer result. */
export function xaoPredIsTintP(pk: unknown): unknown {
  return (al_eq(pk, sym("tfix")) || al_eq(pk, sym("tint")));
}

/** Return true if an inferred Lean 4 semantic predicate guarantees a 61-bit fixnum result when ok. */
export function xaoPredIsFixP(pk: unknown): unknown {
  return (al_eq(pk, sym("tfix")) || al_eq(pk, sym("fix")));
}

/** Return true if an inferred Lean 4 semantic predicate guarantees a list result when ok. */
export function xaoPredIsListP(pk: unknown): unknown {
  return (al_eq(pk, sym("tlist")) || al_eq(pk, sym("list")));
}

/** Join two branch predicates across an if-expression, preserving totality only when condition and both branches are total. */
export function xaoPredJoin(p1: unknown, p2: unknown, cTotal: unknown): unknown {
  if ((al_truthy(cTotal) && al_eq(p1, sym("tfix")) && al_eq(p2, sym("tfix")))) {
    return sym("tfix");
  } else if ((al_truthy(xaoPredIsFixP(p1)) && al_truthy(xaoPredIsFixP(p2)))) {
    return sym("fix");
  } else if ((al_truthy(cTotal) && al_truthy(xaoPredIsTintP(p1)) && al_truthy(xaoPredIsTintP(p2)))) {
    return sym("tint");
  } else if ((al_truthy(xaoPredIsIntP(p1)) && al_truthy(xaoPredIsIntP(p2)))) {
    return sym("int");
  } else if ((al_truthy(cTotal) && al_eq(p1, sym("tlist")) && al_eq(p2, sym("tlist")))) {
    return sym("tlist");
  } else if ((al_truthy(xaoPredIsListP(p1)) && al_truthy(xaoPredIsListP(p2)))) {
    return sym("list");
  } else if ((al_truthy(cTotal) && al_truthy(xaoPredIsTotalP(p1)) && al_truthy(xaoPredIsTotalP(p2)))) {
    return sym("total");
  } else {
    return null;
  }
}

/** Check that every argument expression infers a total Lean 4 semantic predicate. */
export function xaoCertAllTotalP(args: unknown, pmap: unknown, shadow: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xaoPredIsTotalP(xaoCertInferPred(head(args), pmap, shadow)))) {
    return xaoCertAllTotalP(tail(args), pmap, shadow);
  } else {
    return null;
  }
}

/** Infer the strongest AlienOptRules result predicate (tfix/fix/tint/int/tlist/list/total) for let-binding proof hygiene. */
export function xaoCertInferPred(expr: unknown, pmap: XaoSymAnyMap, shadow: XaoShadowSet): unknown {
  if ((expr === null)) {
    if (shadow.has(sym("__xa_nil_sym"))) {
      return null;
    } else {
      return sym("tlist");
    }
  } else if (al_eq(expr, true)) {
    if (shadow.has(true)) {
      return null;
    } else {
      return sym("total");
    }
  } else if (al_truthy(xaoIntLitP(expr))) {
    if (al_truthy(xaoFixnumFits(expr))) {
      return sym("tfix");
    } else {
      return sym("tint");
    }
  } else if (symbolp(expr)) {
    return al_map_get_or(pmap, expr, null);
  } else if ((!(pairp(expr) && al_truthy(xaoProperListP(expr)) && symbolp(head(expr))))) {
    return null;
  } else {
    const op = head(expr);
    const args = tail(expr);
    if (shadow.has(op)) {
      return null;
    } else if (al_truthy(xaoFixOpP(op))) {
      if (al_truthy(xaoListLenEq(args, 2n))) {
        if ((al_eq(xaoCertInferPred(nth(0n, args), pmap, shadow), sym("tfix")) &&
          al_eq(xaoCertInferPred(nth(1n, args), pmap, shadow), sym("tfix")))) {
          return sym("tfix");
        } else {
          return sym("fix");
        }
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*")))) {
      if (al_truthy(xaoListLenEq(args, 2n))) {
        const p0 = xaoCertInferPred(nth(0n, args), pmap, shadow);
        const p1 = xaoCertInferPred(nth(1n, args), pmap, shadow);
        if ((al_truthy(xaoPredIsTintP(p0)) && al_truthy(xaoPredIsTintP(p1)))) {
          return sym("tint");
        } else if ((al_truthy(xaoPredIsIntP(p0)) && al_truthy(xaoPredIsIntP(p1)))) {
          return sym("int");
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if (al_eq(op, sym("list"))) {
      if (al_truthy(xaoCertAllTotalP(args, pmap, shadow))) {
        return sym("tlist");
      } else {
        return sym("list");
      }
    } else if ((al_eq(op, sym("cons")) && al_truthy(xaoListLenEq(args, 2n)))) {
      const pa = xaoCertInferPred(nth(0n, args), pmap, shadow);
      const pd = xaoCertInferPred(nth(1n, args), pmap, shadow);
      if ((al_truthy(xaoPredIsTotalP(pa)) && al_eq(pd, sym("tlist")))) {
        return sym("tlist");
      } else if (al_truthy(xaoPredIsListP(pd))) {
        return sym("list");
      } else if ((al_truthy(xaoPredIsTotalP(pa)) && al_truthy(xaoPredIsTotalP(pd)))) {
        return sym("total");
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("reverse")) && al_truthy(xaoListLenEq(args, 1n)))) {
      if (al_truthy(xaoPredIsTotalP(xaoCertInferPred(nth(0n, args), pmap, shadow)))) {
        return sym("tlist");
      } else {
        return sym("list");
      }
    } else if ((al_eq(op, sym("append")) && al_truthy(xaoListLenEq(args, 2n)))) {
      const pa = xaoCertInferPred(nth(0n, args), pmap, shadow);
      const pb = xaoCertInferPred(nth(1n, args), pmap, shadow);
      if ((al_truthy(xaoPredIsTotalP(pa)) && al_eq(pb, sym("tlist")))) {
        return sym("tlist");
      } else if (al_truthy(xaoPredIsListP(pb))) {
        return sym("list");
      } else if ((al_truthy(xaoPredIsTotalP(pa)) && al_truthy(xaoPredIsTotalP(pb)))) {
        return sym("total");
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("if")) && al_truthy(xaoListLenEq(args, 3n)))) {
      return xaoPredJoin(xaoCertInferPred(nth(1n, args), pmap, shadow), xaoCertInferPred(nth(2n, args), pmap, shadow), xaoPredIsTotalP(xaoCertInferPred(nth(0n, args), pmap, shadow)));
    } else if (((al_eq(op, sym("not")) ||
        al_eq(op, sym("null")) ||
        al_eq(op, sym("pairp")) ||
        al_eq(op, sym("numberp"))) &&
      al_truthy(xaoListLenEq(args, 1n)))) {
      if (al_truthy(xaoPredIsTotalP(xaoCertInferPred(nth(0n, args), pmap, shadow)))) {
        return sym("total");
      } else {
        return null;
      }
    } else if (((al_eq(op, sym("and")) || al_eq(op, sym("or")) || al_eq(op, sym("equal"))) &&
      al_truthy(xaoListLenEq(args, 2n)))) {
      if ((al_truthy(xaoPredIsTotalP(xaoCertInferPred(nth(0n, args), pmap, shadow))) &&
        al_truthy(xaoPredIsTotalP(xaoCertInferPred(nth(1n, args), pmap, shadow))))) {
        return sym("total");
      } else {
        return null;
      }
    } else if ((al_truthy(xaoTotalCmpFixOpP(op)) && al_truthy(xaoListLenEq(args, 2n)))) {
      if ((al_eq(xaoCertInferPred(nth(0n, args), pmap, shadow), sym("tfix")) &&
        al_eq(xaoCertInferPred(nth(1n, args), pmap, shadow), sym("tfix")))) {
        return sym("total");
      } else {
        return null;
      }
    } else if ((al_truthy(xaoTotalCmpIntOpP(op)) && al_truthy(xaoListLenEq(args, 2n)))) {
      if ((al_truthy(xaoPredIsTintP(xaoCertInferPred(nth(0n, args), pmap, shadow))) &&
        al_truthy(xaoPredIsTintP(xaoCertInferPred(nth(1n, args), pmap, shadow))))) {
        return sym("total");
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Map an internal semantic predicate tag to its Lean 4 predicate name in AlienOptRules. */
export function xaoCertPredLeanName(pk: unknown): unknown {
  switch (pk) {
    case sym("tfix"):
    {
      return "isTotalFixRes";
    }
    case sym("fix"):
    {
      return "isFixRes";
    }
    case sym("tint"):
    {
      return "isTotalIntRes";
    }
    case sym("int"):
    {
      return "isIntRes";
    }
    case sym("tlist"):
    {
      return "isTotalListRes";
    }
    case sym("list"):
    {
      return "isListRes";
    }
    case sym("total"):
    {
      return "isTotalRes";
    }
    default:
    {
      return null;
    }
  }
}

/** Emit Lean 4 AlienOptRules evaluation terms for a list of call arguments. */
export function xaoEmitCertArgs(args: readonly unknown[], vmap: XaoSymStrMap, ctr: bigint, acc: XaoStrList): [XaoStrList, bigint] {
  if ((args === null)) {
    return [reverse(acc), ctr];
  } else {
    const [s, c1] = xaoEmitCertExpr(head(args), vmap, ctr);
    return xaoEmitCertArgs(tail(args), vmap, c1, cons(s, acc));
  }
}

/** Emit nested evalCons / (.ok .nil) Lean 4 terms for a (list ...) expression. */
export function xaoEmitCertListElems(elems: readonly unknown[], vmap: XaoSymStrMap, ctr: bigint): [string, bigint] {
  if ((elems === null)) {
    return ["(.ok .nil)", ctr];
  } else {
    const [sh, c1] = xaoEmitCertExpr(head(elems), vmap, ctr);
    const [st, c2] = xaoEmitCertListElems(tail(elems), vmap, c1);
    return [("(evalCons " + sh + " " + st + ")"), c2];
  }
}

/** Emit nested evalLet Lean 4 terms for sequential let* bindings with fresh _lv_ binders. */
export function xaoEmitCertLetstar(binds: readonly unknown[], body: unknown, vmap: XaoSymStrMap, ctr: bigint): [string, bigint] {
  if ((binds === null)) {
    return xaoEmitCertExpr(body, vmap, ctr);
  } else {
    const b = head(binds);
    const vs = xaoBindVarSym(b);
    const lid = ("_lv_" + al_str(ctr));
    const [rs, c1] = xaoEmitCertExpr(head(tail(b)), vmap, al_wrap((ctr + 1n)));
    const [bs, c2] = xaoEmitCertLetstar(tail(binds), body, mapPut(vmap, vs, ("(.ok " + lid + ")")), c1);
    return [("(evalLet " + rs + " (fun " + lid + " => " + bs + "))"), c2];
  }
}

/** Emit nested evalLet Lean 4 terms for parallel let bindings evaluating all RHSes in the outer env. */
export function xaoEmitCertLet(binds: readonly unknown[], body: unknown, evalVmap: XaoSymStrMap, bodyVmap: XaoSymStrMap, ctr: bigint): [string, bigint] {
  if ((binds === null)) {
    return xaoEmitCertExpr(body, bodyVmap, ctr);
  } else {
    const b = head(binds);
    const vs = xaoBindVarSym(b);
    const lid = ("_lv_" + al_str(ctr));
    const [rs, c1] = xaoEmitCertExpr(head(tail(b)), evalVmap, al_wrap((ctr + 1n)));
    const [bs, c2] = xaoEmitCertLet(tail(binds), body, evalVmap, mapPut(bodyVmap, vs, ("(.ok " + lid + ")")), c1);
    return [("(evalLet " + rs + " (fun " + lid + " => " + bs + "))"), c2];
  }
}

/** Translate a certificateable Alien expression into its AlienOptRules Lean 4 evaluation term. */
export function xaoEmitCertExpr(expr: unknown, vmap: XaoSymStrMap, ctr: bigint): [string, bigint] {
  if ((expr === null)) {
    return ["(.ok .nil)", ctr];
  } else if (al_eq(expr, true)) {
    return ["(.ok .tVal)", ctr];
  } else if (al_truthy(xaoIntLitP(expr))) {
    if (al_truthy(xaoFixnumFits(expr))) {
      return [("(.ok (ofFix " + xaoLeanInt(expr) + "))"), ctr];
    } else {
      return [("(.ok (ofInt " + xaoLeanInt(expr) + "))"), ctr];
    }
  } else if (symbolp(expr)) {
    return [(vmap.get(expr) ?? null), ctr];
  } else if (pairp(expr)) {
    const hd = head(expr);
    const args = tail(expr);
    if (al_eq(hd, sym("let*"))) {
      return xaoEmitCertLetstar(head(args), head(tail(args)), vmap, ctr);
    } else if (al_eq(hd, sym("let"))) {
      return xaoEmitCertLet(head(args), head(tail(args)), vmap, vmap, ctr);
    } else if (al_eq(hd, sym("list"))) {
      return xaoEmitCertListElems(args, vmap, ctr);
    } else {
      const info = xaoCertOpInfo(hd);
      const [astrs, c1] = xaoEmitCertArgs(args, vmap, ctr, null);
      return [("(" + tail(info) + " " + xaoJoin(astrs, " ") + ")"), c1];
    }
  } else {
    return ["(.ok .nil)", ctr];
  }
}

/** Emit the Lean 4 tactic proving one root rewrite step (decide for const-fold, or apply law_*_sound). */
export function xaoEmitCertRootStep(srule: string, sdir: string, lawMap: XaoLawMap): string {
  if (al_eq(srule, sym("const-fold"))) {
    return "decide";
  } else {
    const law = (lawMap.get(srule) ?? null);
    const thm = ("law_" + xaoLeanLawIdent(srule) + "_sound");
    const reqs = (al_eq(sdir, sym("bwd")) ? xaoLawBwdReqs(law) : xaoLawFwdReqs(law));
    const pfx = (al_eq(sdir, sym("bwd")) ? "symm; apply " : "apply ");
    if ((reqs === null)) {
      return (pfx + thm);
    } else {
      return (pfx + thm + " <;> opt_guard");
    }
  }
}

/** Return the 0-based index of the first differing element between two lists, or -1 if identical. */
export function xaoFindDiffIdxLoop<A>(xs: readonly A[], ys: readonly A[], idx: bigint): bigint {
  if (((xs === null) || (ys === null))) {
    return -1n;
  } else if (al_equal(head(xs), head(ys))) {
    return xaoFindDiffIdxLoop(tail(xs), tail(ys), al_wrap((idx + 1n)));
  } else {
    return idx;
  }
}

/** Emit Lean 4 call arguments with a single argument slot replaced by a congruence hole variable. */
export function xaoEmitCertArgsWithHole(args: unknown, idx: unknown, cur: unknown, holeStr: unknown, vmap: unknown, ctr: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return [reverse(acc), ctr];
  } else if ((cur === idx)) {
    return xaoEmitCertArgsWithHole(tail(args), idx, al_wrap((cur + 1n)), holeStr, vmap, ctr, cons(holeStr, acc));
  } else {
    const [s, c1] = xaoEmitCertExpr(head(args), vmap, ctr);
    return xaoEmitCertArgsWithHole(tail(args), idx, al_wrap((cur + 1n)), holeStr, vmap, c1, cons(s, acc));
  }
}

/** Emit nested evalCons Lean 4 terms with one list element replaced by a congruence hole variable. */
export function xaoEmitCertListWithHole(args: unknown, idx: unknown, cur: unknown, holeStr: unknown, vmap: unknown, ctr: unknown): unknown {
  if ((args === null)) {
    return ["(.ok .nil)", ctr];
  } else if ((cur === idx)) {
    const [st, c1] = xaoEmitCertListWithHole(tail(args), idx, al_wrap((cur + 1n)), holeStr, vmap, ctr);
    return [("(evalCons " + holeStr + " " + st + ")"), c1];
  } else {
    const [sh, c1] = xaoEmitCertExpr(head(args), vmap, ctr);
    const [st, c2] = xaoEmitCertListWithHole(tail(args), idx, al_wrap((cur + 1n)), holeStr, vmap, c1);
    return [("(evalCons " + sh + " " + st + ")"), c2];
  }
}

/** Emit the single-hole Lean 4 context lambda body for congrArg congruence lifting. */
export function xaoEmitCertCtxHole(op: unknown, args: unknown, idx: unknown, vmap: unknown, ctr: unknown): unknown {
  if (al_eq(op, sym("list"))) {
    return xaoEmitCertListWithHole(args, idx, 0n, "_xa_hole", vmap, ctr);
  } else {
    const info = xaoCertOpInfo(op);
    const [astrs, c1] = xaoEmitCertArgsWithHole(args, idx, 0n, "_xa_hole", vmap, ctr, null);
    return [("(" + tail(info) + " " + xaoJoin(astrs, " ") + ")"), c1];
  }
}

/** Emit a Lean 4 tactic proof for one equational rewrite step under `tctx`, wrapping single-arg nested edits in congrArg. */
// local
function xaoEmitCertOneStepCtx(sfrom: unknown, sto: unknown, srule: unknown, sdir: unknown, vmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, tctx: unknown, ctr: unknown): unknown {
  const vshadow = xaoShadowAddSyms(mapKeys(vmap), shadow);
  if (al_equal(sfrom, sto)) {
    return ["rfl", ctr];
  } else if (al_truthy(xaoVerifyRootStepKCtx(sfrom, sto, srule, sdir, lawMap, null, vshadow, intVars, sym("untyped"), tctx))) {
    return [xaoEmitCertRootStep(srule, sdir, lawMap), ctr];
  } else if ((!(pairp(sfrom) && pairp(sto) && symbolp(head(sfrom)) && al_eq(head(sfrom), head(sto))))) {
    return ["rfl", ctr];
  } else {
    const op = head(sfrom);
    const a1 = tail(sfrom);
    const a2 = tail(sto);
    const didx = xaoFindDiffIdxLoop(a1, a2, 0n);
    if ((didx < 0n)) {
      return ["rfl", ctr];
    } else {
      const [ctxS, c1] = xaoEmitCertCtxHole(op, a1, didx, vmap, ctr);
      const [subT, c2] = xaoEmitCertOneStepCtx(nth(didx, a1), nth(didx, a2), srule, sdir, vmap, vshadow, intVars, lawMap, tctx, c1);
      return [("exact congrArg (fun _xa_hole => " + ctxS + ") (by " + subT + ")"), c2];
    }
  }
}

/** Accumulate Eq.trans prefixes in order under `tctx`, sharing one closing parenthesis per preceding step. */
// local
function xaoEmitCertStepChainLoopCtx(steps: unknown, vmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, tctx: unknown, ctr: unknown, prefix: XaoStrList, suffix: XaoStrList): unknown {
  const st = head(steps);
  const from = head(st);
  const to_2 = head(tail(st));
  const rule = head(tail(tail(st)));
  const dir = head(tail(tail(tail(st))));
  if ((tail(steps) === null)) {
    const [last, c1] = xaoEmitCertOneStepCtx(from, to_2, rule, dir, vmap, shadow, intVars, lawMap, tctx, ctr);
    return [((prefix === null) ? last : bytesConcat(xaoRevAppend(prefix, cons(last, suffix)))), c1];
  } else {
    const [midS, c1] = xaoEmitCertExpr(to_2, vmap, ctr);
    const [proof, c2] = xaoEmitCertOneStepCtx(from, to_2, rule, dir, vmap, shadow, intVars, lawMap, tctx, c1);
    return xaoEmitCertStepChainLoopCtx(tail(steps), vmap, shadow, intVars, lawMap, tctx, c2, cons(") (by ", cons(proof, cons(") (by ", cons(midS, cons("exact Eq.trans (b := ", prefix))))), cons(")", suffix));
  }
}

/** Chain Lean rewrite steps in one pass under `tctx` without repeatedly copying the remaining proof string. */
// local
function xaoEmitCertStepChainCtx(steps: unknown, vmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, tctx: unknown, ctr: unknown): unknown {
  if ((steps === null)) {
    return ["rfl", ctr];
  } else {
    return xaoEmitCertStepChainLoopCtx(steps, vmap, shadow, intVars, lawMap, tctx, ctr, null, null);
  }
}

/** Replace the nth element of a list (used to step arguments one by one during app congruence proof emission). */
export function xaoReplaceNthLoop<A>(xs: readonly A[], idx: bigint, val: A, cur: bigint, acc: readonly A[]): readonly A[] {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaoReplaceNthLoop(tail(xs), idx, val, al_wrap((cur + 1n)), cons(((cur === idx) ? val : head(xs)), acc));
  }
}

/** Emit sequential congrArg + Eq.trans proofs under `tctx` for optimized call arguments followed by outer e-graph steps. */
// local
function xaoEmitCertAppArgsCtx(op: unknown, curArgs: unknown, argOpts: unknown, argPcs: unknown, idx: unknown, vmap: unknown, pmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, outerSteps: unknown, tctx: unknown, ctr: unknown): unknown {
  if ((argPcs === null)) {
    if ((outerSteps === null)) {
      return ["rfl", ctr];
    } else {
      return xaoEmitCertStepChainCtx(outerSteps, vmap, shadow, intVars, lawMap, tctx, ctr);
    }
  } else {
    const aOld = nth(idx, curArgs);
    const aNew = head(argOpts);
    const apc = head(argPcs);
    if (al_equal(aOld, aNew)) {
      return xaoEmitCertAppArgsCtx(op, curArgs, tail(argOpts), tail(argPcs), al_wrap((idx + 1n)), vmap, pmap, shadow, intVars, lawMap, outerSteps, tctx, ctr);
    } else {
      const nextArgs = xaoReplaceNthLoop(curArgs, idx, aNew, 0n, null);
      const [ctxS, c1] = xaoEmitCertCtxHole(op, curArgs, idx, vmap, ctr);
      const [subT, c2] = xaoEmitCertProofCtx(aOld, aNew, apc, vmap, pmap, shadow, intVars, lawMap, tctx, c1);
      const stepT = ("exact congrArg (fun _xa_hole => " + ctxS + ") (by " + subT + ")");
      const [restT, c3] = xaoEmitCertAppArgsCtx(op, nextArgs, tail(argOpts), tail(argPcs), al_wrap((idx + 1n)), vmap, pmap, shadow, intVars, lawMap, outerSteps, tctx, c2);
      if (al_equal(restT, "rfl")) {
        return [stepT, c3];
      } else {
        const [midS, c4] = xaoEmitCertExpr(cons(op, nextArgs), vmap, c3);
        return [("exact Eq.trans (b := " + midS + ") (by " + stepT + ") (by " + restT + ")"), c4];
      }
    }
  }
}

/** Unconditional AlienOptRules closure lemma for a partial fix (fx ops) or int (generic + - *) predicate, or nil. */
export function xaoCertClosureLemma(pk: unknown, op: unknown): unknown {
  if (al_eq(pk, sym("fix"))) {
    switch (op) {
      case sym("fx+"):
      {
        return "isFixRes_evalFxAdd";
      }
      case sym("fx-"):
      {
        return "isFixRes_evalFxSub";
      }
      case sym("fx*"):
      {
        return "isFixRes_evalFxMul";
      }
      case sym("fxand"):
      {
        return "isFixRes_evalFxAnd";
      }
      case sym("fxor"):
      {
        return "isFixRes_evalFxOr";
      }
      case sym("fxxor"):
      {
        return "isFixRes_evalFxXor";
      }
      case sym("fxshl"):
      {
        return "isFixRes_evalFxShl";
      }
      case sym("fxshr"):
      {
        return "isFixRes_evalFxShr";
      }
      default:
      {
        return null;
      }
    }
  } else if (al_eq(pk, sym("int"))) {
    switch (op) {
      case sym("+"):
      {
        return "isIntRes_evalAdd";
      }
      case sym("-"):
      {
        return "isIntRes_evalSub";
      }
      case sym("*"):
      {
        return "isIntRes_evalMul";
      }
      default:
      {
        return null;
      }
    }
  } else {
    return null;
  }
}

/**
 * Tactic proving a let binding's predicate on its optimized RHS: a partial fix/int predicate of a binary fx or generic
 * op uses its unconditional closure lemma directly (opt_guard's depth-first search can time out there).
 */
export function xaoCertLetGuardTactic(pk: unknown, rn: unknown, shadow: unknown): string {
  const lem = (
    (pairp(rn) && symbolp(head(rn)) && al_truthy(xaoListLenEq(rn, 3n)) && (!shadow.has(head(rn))))
      ? xaoCertClosureLemma(pk, head(rn))
      : null
  );
  if ((lem === null)) {
    return "opt_guard";
  } else {
    return ("exact " + lem + " _ _");
  }
}

/** Promote a binding RHS predicate to its total counterpart inside evalLet_congr_pred once evaluation succeeds. */
export function xaoCertPromoteLetPred(pk: unknown): unknown {
  switch (pk) {
    case sym("tfix"):
    {
      return sym("tfix");
    }
    case sym("fix"):
    {
      return sym("tfix");
    }
    case sym("tint"):
    {
      return sym("tint");
    }
    case sym("int"):
    {
      return sym("tint");
    }
    case sym("tlist"):
    {
      return sym("tlist");
    }
    case sym("list"):
    {
      return sym("tlist");
    }
    default:
    {
      return sym("total");
    }
  }
}

/** Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a sequential let* expression under `tctx`. */
// local
function xaoEmitCertLetstarProofCtx(bcerts: unknown, origBody: unknown, optBody: unknown, bodyPc: unknown, vmap: unknown, pmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, tctx: unknown, ctr: unknown): unknown {
  if ((bcerts === null)) {
    return xaoEmitCertProofCtx(origBody, optBody, bodyPc, vmap, pmap, shadow, intVars, lawMap, tctx, ctr);
  } else {
    const bc = head(bcerts);
    const vs = al_at(bc, 0n);
    const ro = al_at(bc, 1n);
    const rn = al_at(bc, 2n);
    const rp = al_at(bc, 3n);
    const lid = ("_lv_" + al_str(ctr));
    const hid = ("_hlv_" + al_str(ctr));
    const [rhsT, c1] = xaoEmitCertProofCtx(ro, rn, rp, vmap, pmap, shadow, intVars, lawMap, tctx, al_wrap((ctr + 1n)));
    const pk = xaoCertInferPred(rn, pmap, shadow);
    const pname = xaoCertPredLeanName(pk);
    const vm1 = mapPut(vmap, vs, ("(.ok " + lid + ")"));
    const pm1 = mapPut(pmap, vs, xaoCertPromoteLetPred(pk));
    const sh1 = mapPut(shadow, vs, true);
    const blhs = al_vec_get_or(bc, 4n, vs);
    const iv1 = xaoBindUpdateIntvarsCtx([blhs, rn], shadow, intVars, tctx);
    const [restT, c2] = xaoEmitCertLetstarProofCtx(tail(bcerts), origBody, optBody, bodyPc, vm1, pm1, sh1, iv1, lawMap, tctx, c1);
    if ((!(pname === null))) {
      return [("exact evalLet_congr_pred (P := " + pname + ") (by " + rhsT + ") (by " + xaoCertLetGuardTactic(pk, rn, shadow) + ") (fun " + lid + " " + hid + " => by " + restT + ")"), c2];
    } else {
      return [("exact evalLet_congr (by " + rhsT + ") (fun " + lid + " => by " + restT + ")"), c2];
    }
  }
}

/** Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a parallel let expression under `tctx`. */
// local
function xaoEmitCertLetProofCtx(bcerts: unknown, origBody: unknown, optBody: unknown, bodyPc: unknown, evalVm: unknown, evalPm: unknown, evalSh: unknown, evalIv: unknown, bodyVm: unknown, bodyPm: unknown, bodySh: unknown, bodyIv: unknown, lawMap: unknown, tctx: unknown, ctr: unknown): unknown {
  if ((bcerts === null)) {
    return xaoEmitCertProofCtx(origBody, optBody, bodyPc, bodyVm, bodyPm, bodySh, bodyIv, lawMap, tctx, ctr);
  } else {
    const bc = head(bcerts);
    const vs = al_at(bc, 0n);
    const ro = al_at(bc, 1n);
    const rn = al_at(bc, 2n);
    const rp = al_at(bc, 3n);
    const lid = ("_lv_" + al_str(ctr));
    const hid = ("_hlv_" + al_str(ctr));
    const [rhsT, c1] = xaoEmitCertProofCtx(ro, rn, rp, evalVm, evalPm, evalSh, evalIv, lawMap, tctx, al_wrap((ctr + 1n)));
    const pk = xaoCertInferPred(rn, evalPm, evalSh);
    const pname = xaoCertPredLeanName(pk);
    const bvm1 = mapPut(bodyVm, vs, ("(.ok " + lid + ")"));
    const bpm1 = mapPut(bodyPm, vs, xaoCertPromoteLetPred(pk));
    const bsh1 = mapPut(bodySh, vs, true);
    const blhs = al_vec_get_or(bc, 4n, vs);
    const biv1 = xaoBindUpdateIntvarsIntoCtx([blhs, rn], evalSh, evalIv, bodyIv, tctx);
    const [restT, c2] = xaoEmitCertLetProofCtx(tail(bcerts), origBody, optBody, bodyPc, evalVm, evalPm, evalSh, evalIv, bvm1, bpm1, bsh1, biv1, lawMap, tctx, c1);
    if ((!(pname === null))) {
      return [("exact evalLet_congr_pred (P := " + pname + ") (by " + rhsT + ") (by " + xaoCertLetGuardTactic(pk, rn, evalSh) + ") (fun " + lid + " " + hid + " => by " + restT + ")"), c2];
    } else {
      return [("exact evalLet_congr (by " + rhsT + ") (fun " + lid + " => by " + restT + ")"), c2];
    }
  }
}

/** Dispatch Lean 4 tactic proof generation over structured proof certificates under `tctx`. */
// local
function xaoEmitCertProofCtx(orig: unknown, opt: unknown, pcert: unknown, vmap: unknown, pmap: unknown, shadow: unknown, intVars: unknown, lawMap: unknown, tctx: unknown, ctr: unknown): unknown {
  if ((al_equal(orig, opt) || (pcert === null))) {
    return ["rfl", ctr];
  } else {
    const tag = al_at(pcert, 0n);
    if (al_eq(tag, sym("steps"))) {
      return xaoEmitCertStepChainCtx(al_at(pcert, 1n), vmap, shadow, intVars, lawMap, tctx, ctr);
    } else if (al_eq(tag, sym("let*"))) {
      return xaoEmitCertLetstarProofCtx(al_at(pcert, 1n), nth(2n, orig), nth(2n, opt), al_at(pcert, 2n), vmap, pmap, shadow, intVars, lawMap, tctx, ctr);
    } else if (al_eq(tag, sym("let"))) {
      return xaoEmitCertLetProofCtx(al_at(pcert, 1n), nth(2n, orig), nth(2n, opt), al_at(pcert, 2n), vmap, pmap, shadow, intVars, vmap, pmap, shadow, intVars, lawMap, tctx, ctr);
    } else if (al_eq(tag, sym("app"))) {
      return xaoEmitCertAppArgsCtx(al_at(pcert, 1n), al_at(pcert, 2n), al_at(pcert, 3n), al_at(pcert, 4n), 0n, vmap, pmap, shadow, intVars, lawMap, al_at(pcert, 5n), tctx, ctr);
    } else {
      return ["rfl", ctr];
    }
  }
}

/**
 * Build Lean 4 theorem parameter binders, value mappings, and initial semantic predicates for a defun (skipping valid `&rest`).
 * Only an i64/fixnum parameter outside a BigInt-capable scope gets the `BitVec 61` fix61 binder; an exact `int`
 * parameter is modelled as a mathematical `Int`, and a `num` parameter stays an opaque total `OptVal`.
 */
export function xaoBuildParamCertEnvs(params: readonly unknown[], allowBig: boolean, seenLids: XaoStrSet, binders: XaoStrList, vmap: XaoSymStrMap, pmap: XaoSymAnyMap): [boolean, XaoStrList, XaoSymStrMap, XaoSymAnyMap] {
  if ((params === null)) {
    return [true, reverse(binders), vmap, pmap];
  } else {
    const p = head(params);
    if (al_truthy(xaoRestKwP(p))) {
      if ((pairp(tail(params)) &&
        (tail(tail(params)) === null) &&
        (!al_truthy(xaoRestKwP(head(tail(params))))))) {
        return xaoBuildParamCertEnvs(tail(params), allowBig, seenLids, binders, vmap, pmap);
      } else {
        return [null, null, vmap, pmap];
      }
    } else {
      const ps = xaoParamSym(p);
      const pt = xaoParamType(p);
      if (((ps === null) || al_eq(ps, sym("__xa_nil_sym")))) {
        return [null, null, vmap, pmap];
      } else {
        const lid = ("p_" + xaoLeanIdent(ps));
        if ((seenLids.has(lid) || vmap.has(ps))) {
          return [null, null, vmap, pmap];
        } else {
          const isInt = xaoIntTypeP(pt);
          const isFix = (al_truthy(xaoI64TypeP(pt)) ? al_bool((allowBig === null)) : null);
          const bstr = (al_truthy(isFix) ? ("(" + lid + " : BitVec 61)") : (al_truthy(isInt) ? ("(" + lid + " : Int)") : ("(" + lid + " : OptVal)")));
          const vexpr = (al_truthy(isFix) ? ("(.ok (.fix " + lid + "))") : (al_truthy(isInt) ? ("(.ok (ofInt " + lid + "))") : ("(.ok " + lid + ")")));
          const pk = (al_truthy(isFix) ? sym("tfix") : (al_truthy(isInt) ? sym("tint") : sym("total")));
          return xaoBuildParamCertEnvs(tail(params), allowBig, mapPut(seenLids, lid, true), cons(bstr, binders), mapPut(vmap, ps, vexpr), mapPut(pmap, ps, pk));
        }
      }
    }
  }
}

/** Disambiguate colliding Lean 4 theorem names by appending a numeric suffix. */
export function xaoPickUniqueThmNameLoop(base: string, idx: bigint, seen: XaoStrSet): string {
  const cand = ((idx === 0n) ? base : (base + "_" + al_str(idx)));
  if (seen.has(cand)) {
    return xaoPickUniqueThmNameLoop(base, al_wrap((idx + 1n)), seen);
  } else {
    return cand;
  }
}

/** Emit one Lean 4 equivalence theorem and `#print axioms` check inside a scratch arena under `tctx`. */
// local
function xaoEmitDefunCertBodyCtx(tname: string, bstr: string, eOrig: unknown, eOpt: unknown, pc: unknown, vmap: XaoSymStrMap, pmap: XaoSymAnyMap, psh: XaoShadowSet, piv: XaoSymAnyMap, lawMap: XaoLawMap, tctx: unknown): string {
  {
    // with-arena
    const [sOrig, _c1] = xaoEmitCertExpr(eOrig, vmap, 0n);
    const [sOpt, _c2] = xaoEmitCertExpr(eOpt, vmap, 0n);
    const [sProof, _c3] = xaoEmitCertProofCtx(eOrig, eOpt, pc, vmap, pmap, psh, piv, lawMap, tctx, 0n);
    return ("theorem " + tname + bstr + " :\n" + "    " + sOrig + " =\n" + "    " + sOpt + " := by\n" + "  " + sProof + "\n" + "#print axioms " + tname + "\n\n");
  }
}

/** Emit one complete Lean 4 soundness theorem and #print axioms check for a rewritten defun. */
export function xaoEmitDefunCert(rec: readonly unknown[], lawMap: XaoLawMap, bmap: XaoSymSet, seenThms: XaoStrSet): [string, XaoStrSet] {
  const fname = al_at(rec, 0n);
  const params = al_at(rec, 1n);
  const allowBig = al_at(rec, 2n);
  const origBody = al_at(rec, 3n);
  const optBody = al_at(rec, 4n);
  const bodyCerts = al_at(rec, 5n);
  const chg = al_at(rec, 6n);
  const ok = al_at(rec, 7n);
  const psh = al_at(rec, 8n);
  const piv = al_at(rec, 9n);
  const tctx = ((al_len(rec) > 10n) ? al_at(rec, 10n) : null);
  if (((chg === null) ||
    (ok === null) ||
    (!(al_truthy(xaoListLenEqFast(origBody, 1n)))) ||
    (!(al_truthy(xaoListLenEqFast(optBody, 1n)))) ||
    (!(al_truthy(xaoListLenEqFast(bodyCerts, 1n)))))) {
    return ["", seenThms];
  } else {
    const [pok, binders, vmap, pmap] = xaoBuildParamCertEnvs(params, allowBig, new Map(), null, new Map(), new Map());
    if ((pok === null)) {
      return ["", seenThms];
    } else {
      const eOrig = head(origBody);
      const eOpt = head(optBody);
      const pc = head(bodyCerts);
      if ((al_equal(eOrig, eOpt) ||
        (!(al_truthy(xaoCertPcertOkPCtx(eOrig, eOpt, pc, vmap, psh, piv, lawMap, bmap, tctx)))))) {
        return ["", seenThms];
      } else {
        const baseThm = ("opt_" + xaoLeanIdent(fname) + "_sound");
        const tname = xaoPickUniqueThmNameLoop(baseThm, 0n, seenThms);
        const bstr = ((binders === null) ? "" : (" " + xaoJoin(binders, " ")));
        return [xaoEmitDefunCertBodyCtx(tname, bstr, eOrig, eOpt, pc, vmap, pmap, psh, piv, lawMap, tctx), mapPut(seenThms, tname, true)];
      }
    }
  }
}

/** Emit Lean 4 soundness theorems for all certified defun records in a program. */
export function xaoEmitDefunCertsLoop(crecs: readonly (readonly unknown[])[], lawMap: XaoLawMap, bmap: XaoSymSet, seenThms: XaoStrSet, acc: XaoStrList): string {
  if ((crecs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [txt, seen2] = xaoEmitDefunCert(head(crecs), lawMap, bmap, seenThms);
    return xaoEmitDefunCertsLoop(tail(crecs), lawMap, bmap, seen2, ((al_len(txt) === 0n) ? acc : cons(txt, acc)));
  }
}

/** Format a list of strings as a Lean 4 list literal for the usedLaws / usedSteps manifest. */
export function xaoLeanStrList(xs: XaoStrList, acc: XaoStrList): string {
  if ((xs === null)) {
    return ("[" + xaoJoin(reverse(acc), ", ") + "]");
  } else {
    return xaoLeanStrList(tail(xs), cons(xaoLeanStr(head(xs)), acc));
  }
}

/** Assemble the full AlienOptCert Lean 4 certificate file with manifest decide-theorems and per-defun proofs. */
export function xaoEmitLeanProofTextCore(crecs: unknown, laws: unknown): unknown {
  const lawMap = xaoBuildLawMap(laws);
  const bmap = xaoBuiltinLawNamesMap();
  const [usedLaws, usedSteps] = xaoCollectCrecsRules(crecs, null, null);
  const initSeen = mapPut(mapPut(new Map(), "opt_cert_laws_certified", true), "opt_cert_steps_certified", true);
  const thmsTxt = xaoEmitDefunCertsLoop(crecs, lawMap, bmap, initSeen, null);
  return bytesConcat(
    [
      "-- Mechanically generated proof-carrying optimization certificate by alien-opt\n",
      "-- Kernel-checked in Lean 4 against AlienOptRules (complete proof, Init only).\n",
      "import alien_opt_rules\n",
      "open AlienOptRules\n\n",
      "set_option linter.unusedVariables false\n\n",
      "namespace AlienOptCert\n\n",
      "def usedLaws : List String :=\n",
      "  ",
      xaoLeanStrList(usedLaws, null),
      "\n\n",
      "def usedSteps : List String :=\n",
      "  ",
      xaoLeanStrList(usedSteps, null),
      "\n\n",
      "theorem opt_cert_laws_certified : allLawsCertified usedLaws = true := by\n",
      "  decide\n",
      "#print axioms opt_cert_laws_certified\n\n",
      "theorem opt_cert_steps_certified : allStepsCertified usedSteps = true := by\n",
      "  decide\n",
      "#print axioms opt_cert_steps_certified\n\n",
      thmsTxt,
      "end AlienOptCert\n"
    ]
  );
}

/** Generate the complete Lean 4 optimization certificate inside a temporary allocation arena. */
export function xaoEmitLeanProofText(crecs: unknown, laws: unknown): unknown {
  return xaoEmitLeanProofTextCore(crecs, laws);
}

