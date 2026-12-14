// [Alien pure view (ts) | 218 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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

/**
 * Walk every form for an `int`, `num` or `number` symbol outside call-head and quoted positions,
 * returning `(values uses-int uses-num)` straight from the AST (comments and strings never count).
 */
export function xarNumTypeUses(forms: unknown): unknown {
  return xarNumUsesLoop(forms, null, null);
}

/** Worklist walk of `xar-num-type-uses`. */
// local
function xarNumUsesLoop(todo: unknown, ui: unknown, un: unknown): unknown {
  if ((todo === null)) {
    return [ui, un];
  } else if ((!pairp(todo))) {
    return [ui, un];
  } else {
    const x = head(todo);
    if (symbolp(x)) {
      const k = xarNumKindOfType(x);
      return xarNumUsesLoop(tail(todo), (al_truthy(ui) ? ui : al_eq(k, sym("int"))), (al_truthy(un) ? un : al_eq(k, sym("num"))));
    } else if ((pairp(x) && symbolp(head(x)) && al_truthy(xarStrEq2(al_str(head(x)), "quote", "quasiquote")))) {
      return xarNumUsesLoop(tail(todo), ui, un);
    } else if ((pairp(x) && symbolp(head(x)))) {
      return xarNumUsesLoop(xarAppendFast(xarStripNonlist0(tail(x)), tail(todo)), ui, un);
    } else if (pairp(x)) {
      return xarNumUsesLoop(xarAppendFast(xarStripNonlist0(x), tail(todo)), ui, un);
    } else {
      return xarNumUsesLoop(tail(todo), ui, un);
    }
  }
}

/** Proper-list prefix of a possibly dotted list. */
// local
function xarStripNonlist0(xs: unknown): unknown {
  if (pairp(xs)) {
    return cons(head(xs), xarStripNonlist0(tail(xs)));
  } else {
    return null;
  }
}

/** Header name of a definition form, lowercased, or `""`. */
// local
function xarNpDefName(f: unknown): string {
  const h = head(tail(f));
  if (symbolp(h)) {
    return stringDowncase(al_str(h));
  } else if ((pairp(h) && symbolp(head(h)))) {
    return stringDowncase(al_str(head(h)));
  } else {
    return "";
  }
}

/** True for a `def`/`def-`/`defun`/`defun-local` form with a parameter list. */
// local
function xarNpDefP(f: unknown): boolean {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            al_truthy(al_or(
              xarStrEq2(al_str(head(f)), "def", "def-"),
              () => xarStrEq2(al_str(head(f)), "defun", "defun-local")
            ))
              ? (pairp(tail(f)) && pairp(tail(tail(f))))
              : null
          )
          : null
      )
      : null
  );
}

/** Return kind and per-parameter kinds of a definition, the call-site facts the pass needs. */
// local
function xarNpSig(f: unknown): unknown {
  const params = head(tail(tail(f)));
  const rest = tail(tail(tail(f)));
  const rk = (
    (pairp(rest) &&
      symbolp(head(rest)) &&
      al_truthy(xarStrEq2(al_str(head(rest)), "->", "|->|")) &&
      pairp(tail(rest)))
      ? xarNumKindOfType(head(tail(rest)))
      : null
  );
  return [rk, xarNpParamKinds(params, null)];
}

/** Kinds of a parameter list (stopping at `&rest`, whose collected list is never numeric). */
// local
function xarNpParamKinds(params: unknown, acc: unknown): unknown {
  if ((!pairp(params))) {
    return reverse(acc);
  } else if ((symbolp(head(params)) && al_equal(stringDowncase(al_str(head(params))), "&rest"))) {
    return reverse(acc);
  } else if ((pairp(head(params)) && pairp(tail(head(params))))) {
    return xarNpParamKinds(tail(params), cons(xarNumKindOfType(head(tail(head(params)))), acc));
  } else {
    return xarNpParamKinds(tail(params), cons(null, acc));
  }
}

/** Collect `fn-low -> #(ret-kind param-kinds)` for every definition (top level and in modules). */
// local
function xarNpFtbl(forms: unknown, tbl: unknown): unknown {
  if ((!pairp(forms))) {
    return tbl;
  } else if (al_truthy(xarNpDefP(head(forms)))) {
    return xarNpFtbl(tail(forms), mapPut(tbl, xarNpDefName(head(forms)), xarNpSig(head(forms))));
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(al_str(head(head(forms))), "module"))) {
    return xarNpFtbl(tail(forms), xarNpFtbl(tail(tail(head(forms))), tbl));
  } else {
    return xarNpFtbl(tail(forms), tbl);
  }
}

/** Bind typed parameters to their numeric kinds and shadow untyped ones. */
// local
function xarNpBindParams(params: unknown, env: unknown): unknown {
  if ((!pairp(params))) {
    return env;
  } else if (symbolp(head(params))) {
    return xarNpBindParams(tail(params), mapDel(env, stringDowncase(al_str(head(params)))));
  } else if ((pairp(head(params)) && symbolp(head(head(params))) && pairp(tail(head(params))))) {
    const k = xarNumKindOfType(head(tail(head(params))));
    const nm = stringDowncase(al_str(head(head(params))));
    return xarNpBindParams(tail(params), ((k === null) ? mapDel(env, nm) : mapPut(env, nm, k)));
  } else {
    return xarNpBindParams(tail(params), env);
  }
}

/** Helper symbol for one checked operation (`al-int-add`, `al-num-mul`, ...). */
// local
function xarNpOpSym(kind: string, op: string): unknown {
  return stringToSymbol(("al-" + kind + "-" + xarNpOpName(op)));
}

/** Name of an arithmetic operator inside a helper symbol. */
// local
function xarNpOpName(op: string): string {
  if (al_equal(op, "+")) {
    return "add";
  } else if (al_equal(op, "-")) {
    return "sub";
  } else {
    return "mul";
  }
}

/** Fold operands left-associatively into nested binary helper calls. */
// local
function xarNpFold(hs: unknown, args: unknown): unknown {
  if ((tail(args) === null)) {
    return head(args);
  } else {
    return xarNpFold(hs, cons([hs, head(args), head(tail(args))], tail(tail(args))));
  }
}

/** Wrap a Rust value bound for a `num` slot in `al-num-from` unless it is already a `num`. */
// local
function xarNpNumArg(e: unknown, k: unknown, lang: string): unknown {
  if ((al_equal(lang, "rust") && (!(al_eq(k, sym("num")))))) {
    return [stringToSymbol("al-num-from"), e];
  } else {
    return e;
  }
}

/** Rewrite a list of expressions, returning `(values exprs kinds)`. */
// local
function xarNpList(xs: unknown, env: unknown, ftbl: unknown, lang: string, accE: unknown, accK: unknown): unknown {
  if ((!pairp(xs))) {
    return [reverse(accE), reverse(accK)];
  } else {
    const [e, k] = xarNpExpr(head(xs), env, ftbl, lang);
    return xarNpList(tail(xs), env, ftbl, lang, cons(e, accE), cons(k, accK));
  }
}

/** Rewrite call arguments for a callee whose parameters have numeric kinds (Rust `num` slots). */
// local
function xarNpCallArgs(es: unknown, ks: unknown, pks: unknown, lang: string, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xarNpCallArgs(tail(es), tail(ks), (pairp(pks) ? tail(pks) : null), lang, cons(
      (
        (pairp(pks) && al_eq(head(pks), sym("num")))
          ? xarNpNumArg(head(es), head(ks), lang)
          : head(es)
      ),
      acc
    ));
  }
}

/** Rewrite `let`/`let*`/`par-let` bindings, threading numeric kinds into the body environment. */
// local
function xarNpBindings(bs: unknown, env0: unknown, env: unknown, ftbl: unknown, lang: string, seq: boolean, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return [reverse(acc), env];
  } else {
    const b = head(bs);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xarNpBindings(tail(bs), env0, env, ftbl, lang, seq, cons(b, acc));
    } else {
      const lhs = head(b);
      const typed = (pairp(lhs) && (symbolp(head(lhs)) && pairp(tail(lhs))));
      const nm = (al_truthy(typed) ? stringDowncase(al_str(head(lhs))) : (symbolp(lhs) ? stringDowncase(al_str(lhs)) : ""));
      const dk = (al_truthy(typed) ? xarNumKindOfType(head(tail(lhs))) : null);
      const [ie, ik] = xarNpExpr(head(tail(b)), (al_truthy(seq) ? env : env0), ftbl, lang);
      const k = (al_truthy(typed) ? dk : ik);
      const ie2 = (al_eq(dk, sym("num")) ? xarNpNumArg(ie, ik, lang) : ie);
      const env2 = (al_equal(nm, "") ? env : ((k === null) ? mapDel(env, nm) : mapPut(env, nm, k)));
      return xarNpBindings(tail(bs), env0, env2, ftbl, lang, seq, cons(cons(lhs, cons(ie2, tail(tail(b)))), acc));
    }
  }
}

/**
 * Rewrite one expression, returning `(values expr kind)`: arithmetic touching a `num` operand calls
 * the checked `al-num-*` helpers in every non-JS target, arithmetic touching an `int` operand calls the
 * checked `al-int-*` helpers in the fixed-width targets (Rust, Go, C++20), and Rust `num` slots get
 * explicit conversions. JavaScript and TypeScript need none: BigInt and Number already behave so.
 */
export function xarNpExpr(e: unknown, env: unknown, ftbl: unknown, lang: string): unknown {
  if ((symbolp(e) && (!(e === null)) && (!(al_eq(e, true))))) {
    return [e, al_map_get_or(env, stringDowncase(al_str(e)), null)];
  } else if ((!pairp(e))) {
    return [e, null];
  } else if ((!symbolp(head(e)))) {
    const [es, _ks] = xarNpList(e, env, ftbl, lang, null, null);
    return [es, null];
  } else {
    const hn = stringDowncase(al_str(head(e)));
    if (al_truthy(xarStrEq2(hn, "quote", "quasiquote"))) {
      return [e, null];
    } else if (((al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*")) &&
      pairp(tail(e)) &&
      al_truthy(xarProperListP(e)))) {
      const [es, ks] = xarNpList(tail(e), env, ftbl, lang, null, null);
      const hasNum = xarStrInListP(
        "num",
        xarMapList(
          ks,
          ((k) => {
            if ((k === null)) {
              return "";
            } else {
              return al_str(k);
            }
          })
        )
      );
      const hasInt = xarStrInListP(
        "int",
        xarMapList(
          ks,
          ((k) => {
            if ((k === null)) {
              return "";
            } else {
              return al_str(k);
            }
          })
        )
      );
      const fixed = xarStrEq2(lang, "rust", "go");
      const intOk = (al_truthy(fixed) ? fixed : al_equal(lang, "cpp"));
      const args = ((al_equal(hn, "-") && (tail(es) === null)) ? cons(0n, es) : es);
      if (al_truthy(hasNum)) {
        return [xarNpFold(xarNpOpSym("num", hn), args), sym("num")];
      } else if ((al_truthy(hasInt) && al_truthy(intOk))) {
        return [xarNpFold(xarNpOpSym("int", hn), args), sym("int")];
      } else if (al_truthy(hasInt)) {
        return [cons(head(e), es), sym("int")];
      } else {
        return [cons(head(e), es), null];
      }
    } else if ((al_equal(lang, "go") &&
      (al_truthy(xarStrEq2(hn, "<", ">")) || al_truthy(xarStrEq2(hn, "<=", ">="))) &&
      pairp(tail(e)) &&
      pairp(tail(tail(e))) &&
      (tail(tail(tail(e))) === null))) {
      const [es, ks] = xarNpList(tail(e), env, ftbl, lang, null, null);
      if ((al_eq(head(ks), sym("num")) || al_eq(head(tail(ks)), sym("num")))) {
        return [cons(
          stringToSymbol(("al-num-" + (al_equal(hn, "<") ? "lt" : (al_equal(hn, ">") ? "gt" : (al_equal(hn, "<=") ? "le" : "ge"))))),
          es
        ), null];
      } else {
        return [cons(head(e), es), null];
      }
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      pairp(tail(e)) &&
      al_truthy(xarProperListP(head(tail(e)))))) {
      const [bs, env2] = xarNpBindings(head(tail(e)), env, env, ftbl, lang, al_equal(hn, "let*"), null);
      const [body, ks] = xarNpList(tail(tail(e)), env2, ftbl, lang, null, null);
      return [cons(head(e), cons(bs, body)), ((ks === null) ? null : xarListLast(ks))];
    } else if ((al_equal(hn, "lambda") && pairp(tail(e)))) {
      const [body, _ks] = xarNpList(tail(tail(e)), xarNpBindParams(head(tail(e)), env), ftbl, lang, null, null);
      return [cons(head(e), cons(head(tail(e)), body)), null];
    } else if (al_truthy(xarNpDefP(e))) {
      return [xarNpDef(e, env, ftbl, lang), null];
    } else if ((al_equal(hn, "if") && pairp(tail(e)))) {
      const [es, ks] = xarNpList(tail(e), env, ftbl, lang, null, null);
      return [cons(head(e), es), (
        pairp(tail(ks))
          ? al_or(head(tail(ks)), () => (pairp(tail(tail(ks))) ? head(tail(tail(ks))) : null))
          : null
      )];
    } else if (al_equal(hn, "progn")) {
      const [es, ks] = xarNpList(tail(e), env, ftbl, lang, null, null);
      return [cons(head(e), es), ((ks === null) ? null : xarListLast(ks))];
    } else if (ftbl.has(hn)) {
      const [es, ks] = xarNpList(tail(e), env, ftbl, lang, null, null);
      const sig = (ftbl.get(hn) ?? null);
      return [cons(head(e), xarNpCallArgs(es, ks, al_at(sig, 1n), lang, null)), al_at(sig, 0n)];
    } else if (al_truthy(xarProperListP(e))) {
      const [es, _ks] = xarNpList(tail(e), env, ftbl, lang, null, null);
      return [cons(head(e), es), null];
    } else {
      return [e, null];
    }
  }
}

/**
 * Rewrite one definition's body under its typed parameters, converting a Rust `num` function's
 * non-`num` tail value with `al-num-from`.
 */
export function xarNpDef(f: unknown, env: unknown, ftbl: unknown, lang: string): unknown {
  const params = head(tail(tail(f)));
  const rest = tail(tail(tail(f)));
  const hasRet = (
    pairp(rest)
      ? (
        symbolp(head(rest))
          ? (al_truthy(xarStrEq2(al_str(head(rest)), "->", "|->|")) ? pairp(tail(rest)) : null)
          : null
      )
      : null
  );
  const rk = (al_truthy(hasRet) ? xarNumKindOfType(head(tail(rest))) : null);
  const pre = (al_truthy(hasRet) ? [head(rest), head(tail(rest))] : null);
  const tail_2 = (al_truthy(hasRet) ? tail(tail(rest)) : rest);
  const env2 = xarNpBindParams(params, env);
  const [es, ks] = xarNpList(tail_2, env2, ftbl, lang, null, null);
  const es2 = (
    (al_eq(rk, sym("num")) &&
      al_equal(lang, "rust") &&
      pairp(es) &&
      (!(al_eq(xarListLast(ks), sym("num")))))
      ? xarAppendFast(xarNpButlast(es, null), [[stringToSymbol("al-num-from"), xarListLast(es)]])
      : es
  );
  return cons(head(f), cons(head(tail(f)), cons(params, xarAppendFast(pre, es2))));
}

/** All elements of a proper list except its last. */
// local
function xarNpButlast(xs: unknown, acc: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return reverse(acc);
  } else {
    return xarNpButlast(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Rewrite the definitions of one scope: top-level and module definitions, impl members and trait
 * default bodies.
 */
// local
function xarNpForms(forms: unknown, ftbl: unknown, lang: string): unknown {
  return xarMapList(
    forms,
    ((f) => {
      if (al_truthy(xarNpDefP(f))) {
        return xarNpDef(f, new Map(), ftbl, lang);
      } else if ((pairp(f) &&
        symbolp(head(f)) &&
        al_truthy(xarStrEq2(al_str(head(f)), "impl", "trait")) &&
        pairp(tail(f)) &&
        al_truthy(xarProperListP(tail(tail(f)))))) {
        return cons(
          head(f),
          cons(
            head(tail(f)),
            xarMapList(
              tail(tail(f)),
              ((d) => {
                if (al_truthy(xarNpDefP(d))) {
                  return xarNpDef(d, new Map(), ftbl, lang);
                } else {
                  return d;
                }
              })
            )
          )
        );
      } else if ((pairp(f) &&
        symbolp(head(f)) &&
        al_equal(al_str(head(f)), "module") &&
        pairp(tail(f)) &&
        al_truthy(xarProperListP(tail(tail(f)))))) {
        return cons(head(f), cons(head(tail(f)), xarNpForms(tail(tail(f)), ftbl, lang)));
      } else {
        return f;
      }
    })
  );
}

/**
 * Wave-T11 numeric pass: route arithmetic on `int` / `num` values through checked helpers so no
 * target silently wraps or mixes an exact integer with an f64 (only when the program uses them).
 */
export function xarT11NumPass(forms: unknown, lang: string): unknown {
  if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return forms;
  } else {
    const [ui, un] = xarNumTypeUses(forms);
    if ((!(al_truthy(ui) || al_truthy(un)))) {
      return forms;
    } else {
      return xarNpForms(forms, xarNpFtbl(forms, new Map()), lang);
    }
  }
}

/**
 * Stable reorder moving dispatch entries whose head label (read by `label-of`) is `num`/`number`
 * after all others, so the any-number impl never shadows an `int`, `i64` or `f64` impl.
 */
export function xarNumImplsLast(xs: unknown, labelOf: unknown): unknown {
  return xarAppendFast(
    xarFilter(
      xs,
      ((x) => {
        return al_bool((!(al_truthy(xarStrEq2(labelOf(x), "num", "number")))));
      })
    ),
    xarFilter(
      xs,
      ((x) => {
        return xarStrEq2(labelOf(x), "num", "number");
      })
    )
  );
}

/**
 * Prepare a program for one target: desugar default methods, route `int`/`num` arithmetic through
 * checked helpers, and return `(values forms info)`, where `info` maps `norms` (user names), `ui` /
 * `un` (whether `int` / `num` types appear) and `helpers` (checked helpers called) read off the AST.
 */
export function xarT11Prepare(forms: unknown, lang: string): unknown {
  const norms = xarUserNorms(forms);
  const pre = xarT18bPreparePre(forms, lang);
  const [ui, un] = xarNumTypeUses(pre);
  const out = xarT21PrepareVecops(
    xarT15Prepare(xarT18bPrepareDyn(xarT11NumPass(xarT11Desugar(pre, lang), lang), lang), lang),
    lang
  );
  return [out, mapPut(mapPut(mapPut(mapPut(new Map(), "norms", norms), "ui", ui), "un", un), "helpers", xarT11HelperUses(out, new Map()))];
}

/**
 * Set of checked-helper stems (`int_add`, `num_from`, ...) called anywhere in the prepared forms,
 * read from call heads only, so a string or comment naming a helper never emits it.
 */
// local
function xarT11HelperUses(todo: unknown, acc: unknown): unknown {
  if ((!pairp(todo))) {
    return acc;
  } else if ((!pairp(head(todo)))) {
    return xarT11HelperUses(tail(todo), acc);
  } else {
    const x = head(todo);
    const hd = head(x);
    const acc2 = (
      (symbolp(hd) && (!(xarT11HelperOp(al_str(hd)) === null)))
        ? mapPut(acc, xarT11HelperStem(al_str(hd)), true)
        : acc
    );
    if ((symbolp(hd) && al_truthy(xarStrEq2(al_str(hd), "quote", "quasiquote")))) {
      return xarT11HelperUses(tail(todo), acc2);
    } else {
      return xarT11HelperUses(xarAppendFast(xarStripNonlist0(x), tail(todo)), acc2);
    }
  }
}

/** Helper stem of a checked helper symbol (`al-int-add` -> `int_add`). */
// local
function xarT11HelperStem(nm: string): string {
  const rest = al_sub(nm, 3n, al_len(nm));
  const d = stringFind(rest, "-", 0n);
  return (al_sub(rest, 0n, d) + "_" + al_sub(rest, al_wrap((d + 1n)), al_len(rest)));
}

/** Record the user-name set, the AST facts and the collision-free numeric type names of one target. */
export function xarT11Stbl(stbl: unknown, info: unknown, lang: string): unknown {
  const norms = (info.get("norms") ?? null);
  const s0 = mapPut(mapPut(mapPut(mapPut(((stbl === null) ? new Map() : stbl), "__user_norms", norms), "__t11_uses_int", (info.get("ui") ?? null)), "__t11_uses_num", (info.get("un") ?? null)), "__t11_helpers", (info.get("helpers") ?? null));
  const intBase = (al_equal(lang, "rust") ? "AlienInt" : "AlInt");
  return mapPut(mapPut(s0, "__t11_int_name", xarFreshName(intBase, norms)), "__t11_num_name", xarFreshName("AlienNum", norms));
}

/** Collision-free spelling of a synthesized top-level name in the target (`OrdDefaults`, `Ord_i64`). */
export function xarT11Fresh(base: string, stbl: unknown): string {
  return xarFreshName(base, ((stbl === null) ? null : (stbl.get("__user_norms") ?? null)));
}

/** Rendered name of the exact-integer type alias in Rust, Go and C++20. */
export function xarT11IntName(stbl: unknown, lang: string): string {
  return al_map_get_or(((stbl === null) ? new Map() : stbl), "__t11_int_name", (al_equal(lang, "rust") ? "AlienInt" : "AlInt"));
}

/** Rendered name of the Rust any-number type. */
export function xarT11NumName(stbl: unknown): string {
  return al_map_get_or(((stbl === null) ? new Map() : stbl), "__t11_num_name", "AlienNum");
}

/**
 * Exact-numeric preamble of one target: the `int`/`num` type aliases the program's types use and the
 * checked helpers the prepared AST calls, each stating the target's limit so no answer is silently wrong.
 */
export function xarT11NumPrelude(lang: string, stbl: unknown): string {
  const used = al_map_get_or(((stbl === null) ? new Map() : stbl), "__t11_helpers", new Map());
  const anyNum = (
    al_bool(used.has("num_add")) ||
    (
      al_bool(used.has("num_sub")) ||
      (
        al_bool(used.has("num_mul")) ||
        (
          al_bool(used.has("num_from")) ||
          (
            al_bool(used.has("num_lt")) ||
            (al_bool(used.has("num_gt")) || (al_bool(used.has("num_le")) || al_bool(used.has("num_ge"))))
          )
        )
      )
    )
  );
  const anyInt = (al_bool(used.has("int_add")) || (al_bool(used.has("int_sub")) || al_bool(used.has("int_mul"))));
  const ui = (
    al_truthy(anyInt)
      ? anyInt
      : (
        al_truthy(anyNum)
          ? anyNum
          : ((!(stbl === null)) ? (stbl.get("__t11_uses_int") ?? null) : null)
      )
  );
  const un = (
    al_truthy(anyNum)
      ? anyNum
      : ((!(stbl === null)) ? (stbl.get("__t11_uses_num") ?? null) : null)
  );
  if (al_equal(lang, "rust")) {
    return xarT11RustPrelude(stbl, ui, un, anyInt, anyNum);
  } else if (al_equal(lang, "cpp")) {
    return xarT11CppPrelude(stbl, ui, anyInt, anyNum);
  } else if (al_equal(lang, "go")) {
    return xarT11GoPrelude(stbl, ui, anyInt, anyNum, used);
  } else if (al_equal(lang, "py")) {
    if (al_truthy(anyNum)) {
      return xarT11PyNumHelpers();
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/** Rust `int`/`num` aliases and checked helpers: `int` is `i128`, `num` an enum of exact integer or f64. */
// local
function xarT11RustPrelude(stbl: unknown, ui: unknown, un: unknown, anyInt: unknown, anyNum: unknown): string {
  const iname = xarT11IntName(stbl, "rust");
  const nname = xarT11NumName(stbl);
  return ((
    (al_truthy(ui) || al_truthy(un))
      ? ("// Alien `int` is an exact integer; this Rust view spells it i128 (" + iname + "): int arithmetic is checked and\n" + "// panics past the i128 range, and an integer literal outside it is a compile error.\n" + "pub type " + iname + " = i128;\n")
      : ""
  ) + (
    (al_truthy(anyInt) || al_truthy(anyNum) || al_truthy(un))
      ? (xarT11RustIntFn("add", "checked_add", iname) + xarT11RustIntFn("sub", "checked_sub", iname) + xarT11RustIntFn("mul", "checked_mul", iname))
      : ""
  ) + (
    al_truthy(un)
      ? ("// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,\n" + "// as Alien raises a type error.\n" + "#[derive(Debug, Clone, Copy, PartialEq)]\n" + "pub enum " + nname + " {\n    Int(" + iname + "),\n    F64(f64),\n}\n" + xarT11RustFrom(nname, "i32", ("Int(x as " + iname + ")")) + xarT11RustFrom(nname, "i64", ("Int(x as " + iname + ")")) + xarT11RustFrom(nname, "i128", "Int(x)") + xarT11RustFrom(nname, "f64", "F64(x)") + "impl PartialOrd for " + nname + " {\n" + "    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {\n" + "        match (self, o) {\n" + "            (" + nname + "::Int(a), " + nname + "::Int(b)) => a.partial_cmp(b),\n" + "            (" + nname + "::F64(a), " + nname + "::F64(b)) => a.partial_cmp(b),\n" + "            _ => panic!(\"Alien num comparison: cannot mix int and f64\"),\n" + "        }\n    }\n}\n" + "impl std::fmt::Display for " + nname + " {\n" + "    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {\n" + "        match self {\n            " + nname + "::Int(v) => write!(f, \"{}\", v),\n            " + nname + "::F64(v) => write!(f, \"{:?}\", v),\n        }\n    }\n}\n" + "pub fn al_num_from<T: Into<" + nname + ">>(x: T) -> " + nname + " {\n    x.into()\n}\n" + "pub fn al_num_arith(a: " + nname + ", b: " + nname + ", op: char) -> " + nname + " {\n" + "    match (a, b) {\n" + "        (" + nname + "::Int(x), " + nname + "::Int(y)) => " + nname + "::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),\n" + "        (" + nname + "::F64(x), " + nname + "::F64(y)) => " + nname + "::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),\n" + "        _ => panic!(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\"),\n" + "    }\n}\n" + xarT11RustNumFn("add", "+", "Add", nname) + xarT11RustNumFn("sub", "-", "Sub", nname) + xarT11RustNumFn("mul", "*", "Mul", nname))
      : ""
  ) + ((al_truthy(ui) || al_truthy(un)) ? "\n" : ""));
}

/** One checked Rust `int` helper. */
// local
function xarT11RustIntFn(op: string, chk: string, iname: string): string {
  return ("pub fn al_int_" + op + "(a: impl Into<" + iname + ">, b: impl Into<" + iname + ">) -> " + iname + " {\n" + "    a.into()." + chk + "(b.into()).expect(\"Alien int overflow: exceeds the Rust view's i128 range\")\n}\n");
}

/** One `From` conversion into the Rust `num` enum. */
// local
function xarT11RustFrom(nname: string, src: string, a: string): string {
  return ("impl From<" + src + "> for " + nname + " {\n    fn from(x: " + src + ") -> Self {\n        " + nname + "::" + a + "\n    }\n}\n");
}

/** One Rust `num` helper plus its operator impl. */
// local
function xarT11RustNumFn(op: string, symOp: string, tr: string, nname: string): string {
  return ("pub fn al_num_" + op + "(a: impl Into<" + nname + ">, b: impl Into<" + nname + ">) -> " + nname + " {\n" + "    al_num_arith(a.into(), b.into(), '" + symOp + "')\n}\n" + "impl std::ops::" + tr + " for " + nname + " {\n    type Output = " + nname + ";\n" + "    fn " + op + "(self, o: " + nname + ") -> " + nname + " {\n        al_num_arith(self, o, '" + symOp + "')\n    }\n}\n");
}

/** C++20 `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `AlVal`. */
// local
function xarT11CppPrelude(stbl: unknown, ui: unknown, anyInt: unknown, anyNum: unknown): string {
  const iname = xarT11IntName(stbl, "cpp");
  return ((
    al_truthy(ui)
      ? ("// Alien `int` is an exact integer; this C++20 view spells it as 64-bit " + iname + ": int arithmetic is checked and\n" + "// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.\n" + "using " + iname + " = int64_t;\n")
      : ""
  ) + (
    (al_truthy(anyInt) || al_truthy(anyNum))
      ? (xarT11CppIntFn("add", iname) + xarT11CppIntFn("sub", iname) + xarT11CppIntFn("mul", iname))
      : ""
  ) + (
    al_truthy(anyNum)
      ? ("// Alien `num` (any number) is an AlVal holding an int64_t or a double; mixing the two in arithmetic\n" + "// throws std::domain_error, as Alien raises a type error.\n" + "[[nodiscard]] inline AlVal al_num_arith(const AlVal& a, const AlVal& b, char op) {\n" + "  if (a.is_int() && b.is_int()) return AlVal(op == '+' ? al_int_add(a.iv, b.iv) : op == '-' ? al_int_sub(a.iv, b.iv) : al_int_mul(a.iv, b.iv));\n" + "  if (a.is_f64() && b.is_f64()) return AlVal(op == '+' ? a.fv + b.fv : op == '-' ? a.fv - b.fv : a.fv * b.fv);\n" + "  throw std::domain_error(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n" + "}\n" + "[[nodiscard]] inline AlVal al_num_add(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '+'); }\n" + "[[nodiscard]] inline AlVal al_num_sub(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '-'); }\n" + "[[nodiscard]] inline AlVal al_num_mul(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '*'); }\n")
      : ""
  ) + (al_truthy(ui) ? "\n" : ""));
}

/** One checked C++20 `int` helper. */
// local
function xarT11CppIntFn(op: string, iname: string): string {
  return ("[[nodiscard]] inline " + iname + " al_int_" + op + "(" + iname + " a, " + iname + " b) {\n" + "  " + iname + " r;\n" + "  if (__builtin_" + op + "_overflow(a, b, &r)) throw std::overflow_error(\"Alien int overflow: exceeds the C++20 view's 64-bit range\");\n" + "  return r;\n}\n");
}

/** Go `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `any`. */
// local
function xarT11GoPrelude(stbl: unknown, ui: unknown, anyInt: unknown, anyNum: unknown, used: unknown): string {
  const iname = xarT11IntName(stbl, "go");
  return ((
    al_truthy(ui)
      ? ("// Alien `int` is an exact integer; this Go view spells it as 64-bit " + iname + ": int arithmetic is checked and\n" + "// panics past the int64 range, and an integer literal beyond it is a compile error.\n" + "type " + iname + " = int64\n\n")
      : ""
  ) + (
    (al_truthy(anyInt) || al_truthy(anyNum))
      ? ("func alIntAdd(a, b " + iname + ") " + iname + " {\n\tr := a + b\n\tif (b > 0 && r < a) || (b < 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n" + "func alIntSub(a, b " + iname + ") " + iname + " {\n\tr := a - b\n\tif (b < 0 && r < a) || (b > 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n" + "func alIntMul(a, b " + iname + ") " + iname + " {\n\tif a == 0 || b == 0 {\n\t\treturn 0\n\t}\n\tr := a * b\n" + "\tif r/b != a || (a == -1 && b == -1<<63) || (b == -1 && a == -1<<63) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n")
      : ""
  ) + (
    al_truthy(anyNum)
      ? ("// Alien `num` (any number) is an any holding an int64 or a float64; mixing the two panics, as Alien raises a type error.\n" + "func alNumInt(x any) (" + iname + ", bool) {\n\tswitch v := x.(type) {\n\tcase int64:\n\t\treturn v, true\n\tcase int:\n\t\treturn " + iname + "(v), true\n\t}\n\treturn 0, false\n}\n\n" + "func alNumArith(a, b any, op byte) any {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn alIntAdd(ai, bi)\n\t\tcase '-':\n\t\t\treturn alIntSub(ai, bi)\n\t\t}\n\t\treturn alIntMul(ai, bi)\n\t}\n" + "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn af + bf\n\t\tcase '-':\n\t\t\treturn af - bf\n\t\t}\n\t\treturn af * bf\n\t}\n" + "\tpanic(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\")\n}\n\n" + "func alNumAdd(a, b any) any { return alNumArith(a, b, '+') }\n\n" + "func alNumSub(a, b any) any { return alNumArith(a, b, '-') }\n\n" + "func alNumMul(a, b any) any { return alNumArith(a, b, '*') }\n\n")
      : ""
  ) + (
    (used.has("num_lt") || used.has("num_gt") || used.has("num_le") || used.has("num_ge"))
      ? ("func alNumCmp(a, b any) int {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tif ai < bi {\n\t\t\treturn -1\n\t\t} else if ai > bi {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n" + "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tif af < bf {\n\t\t\treturn -1\n\t\t} else if af > bf {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n" + "\tpanic(\"Alien num comparison: cannot mix int and f64\")\n}\n\n" + "func alNumLt(a, b any) bool { return alNumCmp(a, b) < 0 }\n\n" + "func alNumGt(a, b any) bool { return alNumCmp(a, b) > 0 }\n\n" + "func alNumLe(a, b any) bool { return alNumCmp(a, b) <= 0 }\n\n" + "func alNumGe(a, b any) bool { return alNumCmp(a, b) >= 0 }\n\n")
      : ""
  ));
}

/** Python checked `num` helpers: mixing an int with a float raises TypeError, as Alien does. */
// local
function xarT11PyNumHelpers(): string {
  return ("def _al_num_chk(a, b):  # Alien `num`: an exact int or a float; mixing the two is a type error as in Alien\n" + "    if isinstance(a, bool) or isinstance(b, bool) or (type(a) is float) != (type(b) is float):\n" + "        raise TypeError(\"Alien num arithmetic: cannot mix int and f64\")\n" + "def al_num_add(a, b): _al_num_chk(a, b); return a + b\n" + "def al_num_sub(a, b): _al_num_chk(a, b); return a - b\n" + "def al_num_mul(a, b): _al_num_chk(a, b); return a * b\n");
}

/** Erlang checked `num` helpers appended after the module's functions when the prepared AST calls them. */
export function xarT11ErlNumHelpers(info: unknown): string {
  if ((!(al_truthy((() => {
    const h = (info.get("helpers") ?? null);
    return (al_bool(h.has("num_add")) || (al_bool(h.has("num_sub")) || al_bool(h.has("num_mul"))));
  })())))) {
    return "";
  } else {
    return ("%% Alien `num`: an exact integer or a float; mixing the two is a type error as in Alien\n" + "al_num_add(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A + B;\n" + "al_num_add(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n" + "al_num_sub(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A - B;\n" + "al_num_sub(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n" + "al_num_mul(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A * B;\n" + "al_num_mul(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n");
  }
}

/**
 * Parameter list, return marker and return type of a definition, the pieces a generated forwarder or
 * interface method reuses verbatim.
 */
export function xarDefSigParts(d: unknown): unknown {
  const params = xarStripRestMarker(head(tail(tail(d))), null);
  const rest = tail(tail(tail(d)));
  const [hasRet, rawRet, _hc, _cs, _rq, _en, _dc, _body] = xarSplitDefunPartsEv(rest, null);
  return [params, hasRet, rawRet];
}

/**
 * Recognize a `!`-prefixed symbol in a type-argument position (a static capability `!io`, a declared
 * `!e` effect variable, or a `!Type` uniqueness sigil), which is the only shape an effect argument takes.
 */
export function xarBangSymP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n)));
      })()
      : null
  );
}

/** Lowercased name of a `!`-prefixed symbol with the sigil removed (`!fs-ro` -> `fs-ro`). */
export function xarBangSymName(x: unknown): string {
  const s = al_str(x);
  return stringDowncase(al_sub(s, 1n, al_len(s)));
}

/** Recognize a static capability argument (`!io`, `!fs-ro`, ...) applied to an effect-parameterized type. */
export function xarCapTypeArgP(x: unknown): boolean {
  return (al_truthy(xarBangSymP(x)) ? xarCapNameValidP(xarBangSymName(x)) : null);
}

/**
 * Recognize an effect argument filling a slot the applied header does not resolve: when the type constructor is
 * imported or otherwise unknown, a `!`-symbol naming one of the enclosing function's declared effect variables is
 * an effect argument, never a value type (a `!Node` uniqueness sigil names no effect variable and stays a value).
 */
export function xarEvsetEffArgP(a: unknown, tp: unknown, evset: unknown): boolean {
  return (
    al_equal(tp, "")
      ? (
        (!(evset === null))
          ? (al_truthy(xarBangSymP(a)) ? al_bool(evset.has(stringDowncase(al_str(a)))) : null)
          : null
      )
      : null
  );
}

/** Recognize built-in Alien type constructors whose arguments must never be stripped as user effect arguments. */
export function xarBuiltinTypeCtorP(hn: string): boolean {
  return (
    al_equal(hn, "?")
      ? true
      : (
        al_equal(hn, "or")
          ? true
          : (
            al_equal(hn, "tuple")
              ? true
              : (
                al_equal(hn, "values")
                  ? true
                  : (
                    al_equal(hn, "future")
                      ? true
                      : (
                        al_equal(hn, "pid")
                          ? true
                          : (
                            al_equal(hn, "list")
                              ? true
                              : (
                                al_equal(hn, "vec")
                                  ? true
                                  : (
                                    al_equal(hn, "pvec")
                                      ? true
                                      : (
                                        al_equal(hn, "map")
                                          ? true
                                          : (
                                            al_equal(hn, "pair")
                                              ? true
                                              : (
                                                al_equal(hn, "fn")
                                                  ? true
                                                  : (al_equal(hn, "function") ? true : (al_equal(hn, "struct") ? true : xarPrimVecHeadP(hn)))
                                              )
                                          )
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
 * Recognize one erased effect argument of a type application: a capability (`!io`), a capability set
 * (`(!io !fs)`), the pure spec `()` (on declared effect slots or unresolved constructors), any `!`-symbol
 * filling a declared `!e` slot of the applied header, or a declared effect variable applied to an unresolved constructor.
 */
export function xarEffTypeArgP(a: unknown, tp: unknown, evset: unknown): boolean {
  const tpEff = (stringp(tp) ? xarEffVarStrP(tp) : null);
  if (al_truthy(xarBangSymP(a))) {
    return al_or(xarCapTypeArgP(a), () => (al_truthy(tpEff) ? tpEff : xarEvsetEffArgP(a, tp, evset)));
  } else if ((a === null)) {
    return (al_truthy(tpEff) ? tpEff : al_equal(tp, ""));
  } else if ((pairp(a) && al_truthy(xarProperListP(a)) && al_truthy(xarAllP(a, xarEffSymValidP)))) {
    return true;
  } else {
    return null;
  }
}

/**
 * Walk a type application's arguments against the applied declaration's header parameters in
 * lockstep, dropping every argument that fills an `!e` effect slot (or names a capability directly).
 */
export function xarStripEffArgsLoop(args: unknown, tps: unknown, evset: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const tp = (pairp(tps) ? head(tps) : "");
    const remTps = (pairp(tps) ? tail(tps) : null);
    if (al_truthy(xarEffTypeArgP(a, tp, evset))) {
      return xarStripEffArgsLoop(tail(args), remTps, evset, acc);
    } else {
      return xarStripEffArgsLoop(tail(args), remTps, evset, cons(a, acc));
    }
  }
}

/**
 * Cheap guard: could any argument be an effect spec at all (so the applied header is resolved only
 * for the rare effect-parameterized application)?
 */
export function xarAnyEffShapedArgP(args: unknown): boolean {
  if ((!pairp(args))) {
    return null;
  } else if (((head(args) === null) ||
    al_truthy(xarBangSymP(head(args))) ||
    (pairp(head(args)) &&
      al_truthy(xarProperListP(head(args))) &&
      al_truthy(xarAllP(head(args), xarEffSymValidP))))) {
    return true;
  } else {
    return xarAnyEffShapedArgP(tail(args));
  }
}

/**
 * Erase effect arguments from `(Router !io)` / `(Route str i64 !io)` / `(Router ())` so every target's
 * type parameter list carries value types only; built-in constructors, uniqueness sigils (`!vec`, `!Node`),
 * and the `compact` view are untouched.
 */
export function xarStripEffTypeArgs(args: unknown, hn: unknown, stbl: unknown, modCtx: unknown): unknown {
  if ((al_truthy(xarBuiltinTypeCtorP(hn)) || (!al_truthy(xarAnyEffShapedArgP(args))))) {
    return args;
  } else {
    return xarStripEffArgsLoop(args, xarResolveTypeTparams(hn, stbl, modCtx), xarCurEvset(stbl), null);
  }
}

/**
 * Literal natural-number length of a length-indexed vector annotation, or -1 when the argument is
 * missing, is not an integer literal, is negative, or exceeds i64 (`(vec T n)` with a symbolic `n`
 * stays unindexed).
 */
export function xarVecLenLit(x: unknown): bigint {
  if ((numberp(x) && (!f64p(x)) && (x >= 0n) && (x <= 9223372036854775807n))) {
    return x;
  } else {
    return -1n;
  }
}

/** Declared length of `(vec T N)` / `(pvec T N)`, or -1 for a plain one-argument vector annotation. */
export function xarVecTailLen(args: unknown): bigint {
  if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    return xarVecLenLit(head(tail(args)));
  } else {
    return -1n;
  }
}

/** Declared length of a primitive `(f64-vec N)`-style annotation, or -1 when it carries no literal length. */
export function xarPrimVecLen(args: unknown): bigint {
  if ((pairp(args) && (tail(args) === null))) {
    return xarVecLenLit(head(args));
  } else {
    return -1n;
  }
}

/** Recognize the five length-indexable primitive vector heads (`f64-vec`, `i64-vec`, `f32-vec`, `i32-vec`, `u8-vec`). */
export function xarPrimVecHeadP(nm: string): boolean {
  return (
    al_equal(nm, "f64-vec") ||
    (
      al_equal(nm, "i64-vec") ||
      (al_equal(nm, "f32-vec") || (al_equal(nm, "i32-vec") || al_equal(nm, "u8-vec")))
    )
  );
}

/** `/ * len=N * /` provenance comment appended to targets whose type system cannot carry the length itself. */
export function xarLenCmt(n: bigint): string {
  return (" /* len=" + al_str(n) + " */");
}

/** Element type of a primitive length-indexed vector in Python, JS/TS, or Rust (Rust uses it to build `[T; N]`). */
export function xarPrimVecElem(nm: string, lang: string): string {
  if (al_equal(nm, "f64-vec")) {
    return xarLangCase(lang, "float", "number", "f64");
  } else if (al_equal(nm, "f32-vec")) {
    return xarLangCase(lang, "float", "number", "f32");
  } else if (al_equal(nm, "i64-vec")) {
    return xarLangCase(lang, "int", "bigint", "i64");
  } else if (al_equal(nm, "i32-vec")) {
    return xarLangCase(lang, "int", "number", "i32");
  } else {
    return xarLangCase(lang, "int", "number", "u8");
  }
}

/** Go element type of a primitive length-indexed vector, used to build `[]T / * len=N * /`. */
export function xarGoPrimVecElem(nm: string): string {
  if (al_equal(nm, "f64-vec")) {
    return "float64";
  } else if (al_equal(nm, "f32-vec")) {
    return "float32";
  } else if (al_equal(nm, "i64-vec")) {
    return "int64";
  } else if (al_equal(nm, "i32-vec")) {
    return "int32";
  } else {
    return "uint8";
  }
}

/** C++20 element type of a primitive length-indexed vector, used to build `std::vector<T> / * len=N * /`. */
export function xarCppPrimVecElem(nm: string): string {
  if (al_equal(nm, "f64-vec")) {
    return "double";
  } else if (al_equal(nm, "f32-vec")) {
    return "float";
  } else if (al_equal(nm, "i64-vec")) {
    return "int64_t";
  } else if (al_equal(nm, "i32-vec")) {
    return "int32_t";
  } else {
    return "uint8_t";
  }
}

/**
 * Erlang element type of a primitive length-indexed vector: Erlang lists carry no length, so
 * `(f64-vec N)` is the same `list(float())` its unindexed spelling renders as.
 */
export function xarErlPrimVecElem(nm: string): string {
  if ((al_equal(nm, "f64-vec") || al_equal(nm, "f32-vec"))) {
    return "float()";
  } else {
    return "integer()";
  }
}

/** Convert a declaration's generic type parameters (excluding `!`-prefixed effect variables) into collision-free target identifiers and a scoped lookup map. */
export function xarDisambigTparams(tps: unknown, kw: unknown, isGo: unknown): unknown {
  const [vtps, _evs] = xarPartitionTparams(tps);
  if ((vtps === null)) {
    return [null, null];
  } else {
    return xarDisambigTparamsLoop(vtps, kw, isGo, new Map(), null, new Map());
  }
}

/**
 * Recognize Alien's built-in primitive and container type names (ignoring any leading `!` uniqueness
 * sigil).
 */
export function xarKnownPrimTypeP(nm0: unknown): unknown {
  const [_ub, nm] = xarStripBang(nm0);
  return (
    al_equal(nm, "i64") ||
    (
      al_equal(nm, "int") ||
      (
        al_equal(nm, "fixnum") ||
        (
          al_equal(nm, "num") ||
          (
            al_equal(nm, "number") ||
            (
              al_equal(nm, "f64") ||
              (
                al_equal(nm, "float") ||
                (
                  al_equal(nm, "bool") ||
                  (
                    al_equal(nm, "boolean") ||
                    (
                      al_equal(nm, "str") ||
                      (
                        al_equal(nm, "string") ||
                        (
                          al_equal(nm, "sym") ||
                          (
                            al_equal(nm, "symbol") ||
                            (
                              al_equal(nm, "slice") ||
                              (
                                al_equal(nm, "f64-vec") ||
                                (
                                  al_equal(nm, "i64-vec") ||
                                  (
                                    al_equal(nm, "f32-vec") ||
                                    (
                                      al_equal(nm, "i32-vec") ||
                                      (
                                        al_equal(nm, "u8-vec") ||
                                        (
                                          al_equal(nm, "vec") ||
                                          (
                                            al_equal(nm, "vector") ||
                                            (
                                              al_equal(nm, "pvec") ||
                                              (
                                                al_equal(nm, "map") ||
                                                (
                                                  al_equal(nm, "pid") ||
                                                  (
                                                    al_equal(nm, "any") ||
                                                    (
                                                      al_equal(nm, "val") ||
                                                      (
                                                        al_equal(nm, "list") ||
                                                        (
                                                          al_equal(nm, "pair") ||
                                                          (
                                                            al_equal(nm, "tuple") ||
                                                            (
                                                              al_equal(nm, "future") ||
                                                              (
                                                                al_equal(nm, "fn") ||
                                                                (al_equal(nm, "function") || (al_equal(nm, "values") || al_equal(nm, "struct")))
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Check whether a lowercased symbol was declared as a generic type parameter anywhere in the file. */
export function xarAllTparamsHasP(nm: unknown, stbl: unknown): unknown {
  return (
    (!(stbl === null))
      ? (() => {
        const atp = (stbl.get("__all_tparams") ?? null);
        return (al_bool((!(atp === null))) && al_bool(atp.has(nm)));
      })()
      : null
  );
}

/**
 * Look up the declared type-parameter list for a generic type across qualified, module-local,
 * imported, and top-level scopes.
 */
export function xarResolveTypeTparams(hn: unknown, stbl: unknown, modCtx: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    const sl = xarLastSlashLoop(hn, 0n, al_len(hn), -1n);
    if (((sl > 0n) && (al_wrap((sl + 1n)) < al_len(hn)))) {
      const pfx = al_sub(hn, 0n, sl);
      const mem = al_sub(hn, al_wrap((sl + 1n)), al_len(hn));
      const al = ((modCtx === null) ? null : (modCtx.get(("__al_" + pfx)) ?? null));
      const tm = ((al === null) ? pfx : al);
      return (stbl.get(("__type_tparams_" + tm + "/" + mem)) ?? null);
    } else {
      const hitCm = (
        (modCtx === null)
          ? null
          : (() => {
            const cm = (modCtx.get("__curmod") ?? null);
            if ((cm === null)) {
              return null;
            } else {
              return (stbl.get(("__type_tparams_" + cm + "/" + hn)) ?? null);
            }
          })()
      );
      if ((!(hitCm === null))) {
        return hitCm;
      } else {
        const uq = ((modCtx === null) ? null : (modCtx.get(("__uq_" + hn)) ?? null));
        const hitUq = ((uq === null) ? null : (stbl.get(("__type_tparams_" + uq + "/" + hn)) ?? null));
        if ((!(hitUq === null))) {
          return hitUq;
        } else {
          return (stbl.get(("__type_tparams_" + hn)) ?? null);
        }
      }
    }
  }
}

/**
 * Check whether a type name resolves to a known non-generic (0-arity) struct or ADT in the current
 * module context.
 */
export function xarHasZeroTypeInCtxP(nm: unknown, stbl: unknown, modCtx: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    const sl = xarLastSlashLoop(nm, 0n, al_len(nm), -1n);
    if (((sl > 0n) && (al_wrap((sl + 1n)) < al_len(nm)))) {
      const pfx = al_sub(nm, 0n, sl);
      const mem = al_sub(nm, al_wrap((sl + 1n)), al_len(nm));
      const al = ((modCtx === null) ? null : (modCtx.get(("__al_" + pfx)) ?? null));
      const tm = ((al === null) ? pfx : al);
      return (
        al_bool(stbl.has(("__type_" + tm + "/" + mem))) &&
        al_bool(((stbl.get(("__type_tparams_" + tm + "/" + mem)) ?? null) === null))
      );
    } else {
      const hitCm = (
        (modCtx === null)
          ? null
          : (() => {
            const cm = (modCtx.get("__curmod") ?? null);
            return (
              al_bool((!(cm === null))) &&
              (
                al_bool(stbl.has(("__type_" + cm + "/" + nm))) &&
                al_bool(((stbl.get(("__type_tparams_" + cm + "/" + nm)) ?? null) === null))
              )
            );
          })()
      );
      if (al_truthy(hitCm)) {
        return true;
      } else {
        const uq = ((modCtx === null) ? null : (modCtx.get(("__uq_" + nm)) ?? null));
        if (((!(uq === null)) &&
          stbl.has(("__type_" + uq + "/" + nm)) &&
          ((stbl.get(("__type_tparams_" + uq + "/" + nm)) ?? null) === null))) {
          return true;
        } else {
          return (
            (al_bool(stbl.has(nm)) || al_bool(stbl.has(("__type_" + nm)))) &&
            al_bool(((stbl.get(("__type_tparams_" + nm)) ?? null) === null))
          );
        }
      }
    }
  }
}

/**
 * Return true when every element of a list is a valid Alien type expression in the current module
 * context.
 */
export function xarIsTypeExprListCtxP(xs: unknown, stbl: unknown, tpset: unknown, modCtx: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xarIsTypeExprCtxP(head(xs), stbl, tpset, modCtx)))) {
    return xarIsTypeExprListCtxP(tail(xs), stbl, tpset, modCtx);
  } else {
    return null;
  }
}

/**
 * Validate whether an S-expression is a well-formed Alien type annotation (primitive, generic param,
 * compound, or user type).
 */
export function xarIsTypeExprCtxP(ty: unknown, stbl: unknown, tpset: unknown, modCtx: unknown): unknown {
  if ((al_truthy(xarT15RecordP(ty)) ||
    al_truthy(xarT15ProjectionTrait(ty, stbl)) ||
    al_truthy(xarT18bDynTypeP(ty)))) {
    return true;
  } else if (al_truthy(xarT12SymLitP(ty))) {
    return true;
  } else if (al_truthy(xarT12RefineP(ty, stbl, modCtx))) {
    return true;
  } else if (symbolp(ty)) {
    const [isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
    if (al_truthy(isb)) {
      return al_or(
        xarKnownPrimTypeP(nm),
        () => (((!(tpset === null)) && tpset.has(nm)) ? true : xarAllTparamsHasP(nm, stbl))
      );
    } else {
      return al_or(
        xarKnownPrimTypeP(nm),
        () => (
          ((!(tpset === null)) && tpset.has(nm))
            ? true
            : al_or(xarAllTparamsHasP(nm, stbl), () => xarHasZeroTypeInCtxP(nm, stbl, modCtx))
        )
      );
    }
  } else if ((pairp(ty) &&
    al_truthy(xarProperListP(ty)) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    (!(al_eq(head(ty), true))))) {
    const [isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    const args = tail(ty);
    const n = xarProperListLen(args);
    if ((al_truthy(isb) && al_equal(hn, "vec"))) {
      return (
        al_truthy((
          (n === 1n)
            ? true
            : (
              (n === 2n)
                ? (
                  (xarVecTailLen(args) >= 0n)
                    ? true
                    : al_or(
                      xarT12LenVarP(head(tail(args)), stbl, tpset),
                      () => xarT21CompoundLenP(head(tail(args)), stbl, tpset)
                    )
                )
                : null
            )
        ))
          ? xarIsTypeExprCtxP(head(args), stbl, tpset, modCtx)
          : null
      );
    } else if ((al_truthy(isb) && al_equal(hn, "map"))) {
      return ((n === 2n) ? xarIsTypeExprListCtxP(args, stbl, tpset, modCtx) : null);
    } else if (al_truthy(xarPrimVecHeadP(hn))) {
      return (
        (n === 1n)
          ? (
            (xarPrimVecLen(args) >= 0n)
              ? true
              : al_or(xarT12LenVarP(head(args), stbl, tpset), () => xarT21CompoundLenP(head(args), stbl, tpset))
          )
          : null
      );
    } else if (al_truthy(isb)) {
      return null;
    } else if ((al_equal(hn, "vec") || al_equal(hn, "pvec"))) {
      return (
        al_truthy((
          (n === 1n)
            ? true
            : (
              (n === 2n)
                ? (
                  (xarVecTailLen(args) >= 0n)
                    ? true
                    : al_or(
                      xarT12LenVarP(head(tail(args)), stbl, tpset),
                      () => xarT21CompoundLenP(head(tail(args)), stbl, tpset)
                    )
                )
                : null
            )
        ))
          ? xarIsTypeExprCtxP(head(args), stbl, tpset, modCtx)
          : null
      );
    } else if ((al_equal(hn, "list") || al_equal(hn, "?") || al_equal(hn, "future"))) {
      return ((n === 1n) ? xarIsTypeExprCtxP(head(args), stbl, tpset, modCtx) : null);
    } else if (al_truthy(xarStrEq2(hn, "map", "pair"))) {
      return ((n === 2n) ? xarIsTypeExprListCtxP(args, stbl, tpset, modCtx) : null);
    } else if (al_truthy(xarStrEq2(hn, "values", "tuple"))) {
      return xarIsTypeExprListCtxP(args, stbl, tpset, modCtx);
    } else if (al_equal(hn, "struct")) {
      return ((n === 1n) ? xarIsTypeExprCtxP(head(args), stbl, tpset, modCtx) : null);
    } else if (al_equal(hn, "or")) {
      return ((n >= 2n) ? xarIsTypeExprListCtxP(args, stbl, tpset, modCtx) : null);
    } else if (al_equal(hn, "pid")) {
      return ((n === 1n) ? xarIsTypeExprCtxP(head(args), stbl, tpset, modCtx) : null);
    } else if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
      return (
        al_truthy(((n === 2n) ? true : ((n === 3n) ? xarEffSpecValidP(head(tail(tail(args)))) : null)))
          ? (
            al_truthy(xarProperListP(head(args)))
              ? (
                al_truthy(xarIsTypeExprListCtxP(head(args), stbl, tpset, modCtx))
                  ? xarIsTypeExprCtxP(head(tail(args)), stbl, tpset, modCtx)
                  : null
              )
              : null
          )
          : null
      );
    } else {
      const lowhd = stringDowncase(al_str(head(ty)));
      const tps = xarResolveTypeTparams(lowhd, stbl, modCtx);
      const vargs = xarStripEffTypeArgs(args, lowhd, stbl, modCtx);
      return (
        (!(tps === null))
          ? (
            (xarProperListLen(vargs) === xarProperListLen(xarValueTparams(tps)))
              ? xarIsTypeExprListCtxP(vargs, stbl, tpset, modCtx)
              : null
          )
          : null
      );
    }
  } else {
    return null;
  }
}

/** Convenience wrapper validating a type expression with local type parameters and no module context. */
export function xarIsTypeExprInP(ty: unknown, stbl: unknown, tpset: unknown): unknown {
  return xarIsTypeExprCtxP(ty, stbl, tpset, null);
}

/** Convenience wrapper validating a type expression against the top-level symbol table. */
export function xarIsTypeExprP(ty: unknown, stbl: unknown): unknown {
  return xarIsTypeExprCtxP(ty, stbl, null, null);
}

/**
 * Destructure a parameter or field item into `(values sym has-ty ty has-pred pred)` supporting `(x
 * T)` and `(x T pred)` refinements.
 */
export function xarSplitTypedParam(item: unknown): unknown {
  if ((pairp(item) && symbolp(head(item)) && pairp(tail(item)))) {
    if ((tail(tail(item)) === null)) {
      return [head(item), true, head(tail(item)), null, null];
    } else if ((pairp(tail(tail(item))) && (tail(tail(tail(item))) === null))) {
      return [head(item), true, head(tail(item)), true, head(tail(tail(item)))];
    } else {
      return [sym("_"), null, null, null, null];
    }
  } else if (symbolp(item)) {
    return [item, null, null, null, null];
  } else {
    return [sym("_"), null, null, null, null];
  }
}

/** Destructure a possibly typed field/parameter `(name Type)` into `(values sym has-ty ty)`. */
export function xarSplitTypedItem(item: unknown): unknown {
  const [sym_2, hasTy, ty, _hp, _p] = xarSplitTypedParam(item);
  return [sym_2, hasTy, ty];
}

/**
 * Split a `let` binder into `(values lhs has-ty ty)` when written with a gradual type annotation `(x
 * Type)`.
 */
export function xarSplitLetLhs(lhs: unknown): unknown {
  if ((pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && (tail(tail(lhs)) === null))) {
    return [head(lhs), true, head(tail(lhs))];
  } else {
    return [lhs, null, null];
  }
}

/** Find the index closing the parenthesis opened at index 0, or -1 when it is never closed. */
export function xarParenCloseIdx(s: unknown, i: unknown, n: unknown, depth: unknown): unknown {
  if ((i >= n)) {
    return -1n;
  } else if ((al_at(s, i) === 40n)) {
    return xarParenCloseIdx(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)));
  } else if ((al_at(s, i) === 41n)) {
    if ((depth <= 1n)) {
      return i;
    } else {
      return xarParenCloseIdx(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)));
    }
  } else {
    return xarParenCloseIdx(s, al_wrap((i + 1n)), n, depth);
  }
}

/**
 * True only when a rendered type string is wrapped in ONE outer parenthesis pair, so a union of two
 * parenthesized function types is still parenthesized before `[]` or `| null` is appended.
 */
export function xarParenWrappedP(s: unknown): unknown {
  const n = al_len(s);
  return (
    al_bool((n >= 2n)) &&
    (
      al_bool((al_at(s, 0n) === 40n)) &&
      al_bool((xarParenCloseIdx(s, 0n, n, 0n) === al_wrap((n - 1n))))
    )
  );
}

/**
 * Splice a nested closed union's members into its parent so `(or i64 (or str bool))` renders as one
 * flat set of alternatives on every target (unions are associative, and Go block comments cannot
 * nest).
 */
export function xarFlattenOrArgsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(head(xs)) &&
    symbolp(head(head(xs))) &&
    al_truthy(xarProperListP(head(xs))) &&
    al_equal(stringDowncase(al_str(head(head(xs)))), "or"))) {
    return xarFlattenOrArgsLoop(tail(xs), xarRevAppend(xarFlattenOrArgs(tail(head(xs))), acc));
  } else {
    return xarFlattenOrArgsLoop(tail(xs), cons(head(xs), acc));
  }
}

/** Flatten the member list of a closed union, recursively splicing nested `(or ...)` members. */
export function xarFlattenOrArgs(xs: unknown): unknown {
  if (al_truthy(xarProperListP(xs))) {
    return xarFlattenOrArgsLoop(xs, null);
  } else {
    return xs;
  }
}

/**
 * Recognize the `nil` member of a closed union, written either as the empty list or as the bare
 * symbol `nil`, so `(or T nil)` can be hoisted into the nullable wrapper every target spells itself.
 */
export function xarTyNilMemberP(x: unknown): unknown {
  return (al_bool((x === null)) || (symbolp(x) && al_equal(stringDowncase(al_str(x)), "nil")));
}

/** Partition a flattened union member list into "saw a nil member" plus the surviving members. */
export function xarOrSplitNilLoop(xs: unknown, has: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return [has, reverse(acc)];
  } else if (al_truthy(xarTyNilMemberP(head(xs)))) {
    return xarOrSplitNilLoop(tail(xs), true, acc);
  } else {
    return xarOrSplitNilLoop(tail(xs), has, cons(head(xs), acc));
  }
}

/** Recognize the nullable wrapper `(? T)` so a canonicalized union never nests two of them. */
export function xarTyOptP(ty: unknown): unknown {
  return (
    pairp(ty) &&
    (
      symbolp(head(ty)) &&
      (al_bool((!(head(ty) === null))) && (al_equal(al_str(head(ty)), "?") && pairp(tail(ty))))
    )
  );
}

/**
 * Canonicalize a closed union that lists `nil` among its members into the nullable wrapper `(? T)`,
 * so every target emits its own idiomatic nullable spelling instead of falling back to the dynamic
 * `Any`/`unknown`/`AlienVal`/`any` type that a literal `nil` alternative would otherwise force.
 */
export function xarCanonOrNilTy(ty: unknown): unknown {
  if ((!(pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)) && al_truthy(xarProperListP(ty))))) {
    return ty;
  } else {
    const hn = stringDowncase(al_str(head(ty)));
    if (al_equal(hn, "or")) {
      const [hasNil, mems] = xarOrSplitNilLoop(xarFlattenOrArgs(tail(ty)), null, null);
      if ((!al_truthy(hasNil))) {
        return ty;
      } else {
        const base = ((mems === null) ? null : ((tail(mems) === null) ? head(mems) : cons(sym("or"), mems)));
        if ((base === null)) {
          return null;
        } else {
          return [sym("?"), xarCanonOrNilTy(base)];
        }
      }
    } else if ((al_equal(hn, "?") && pairp(tail(ty)))) {
      const inner = xarCanonOrNilTy(head(tail(ty)));
      if (al_truthy(xarTyOptP(inner))) {
        return inner;
      } else if (al_eq(inner, head(tail(ty)))) {
        return ty;
      } else {
        return [sym("?"), inner];
      }
    } else {
      return ty;
    }
  }
}

/**
 * Resolve a bare, non-generic type-alias name to the type expression it was declared with, honoring
 * module-qualified names, the enclosing module, and unqualified imports; nil when it names no alias.
 */
export function xarTypeAliasTarget(ty: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (ty === null) || (!symbolp(ty)))) {
    return null;
  } else {
    const raw = al_str(ty);
    const n = al_len(raw);
    const sl = xarLastSlashLoop(raw, 0n, n, -1n);
    if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
      const pfx = stringDowncase(al_sub(raw, 0n, sl));
      const meml = stringDowncase(al_sub(raw, al_wrap((sl + 1n)), n));
      const al = ((env === null) ? null : xarEnvAliases(env));
      const tm = ((al === null) ? pfx : al_map_get_or(al, pfx, pfx));
      return (stbl.get(("__type_target_" + tm + "/" + meml)) ?? null);
    } else {
      const low = stringDowncase(raw);
      const cm = ((env === null) ? null : xarEnvCurmod(env));
      const hitCm = ((cm === null) ? null : (stbl.get(("__type_target_" + cm + "/" + low)) ?? null));
      if ((!(hitCm === null))) {
        return hitCm;
      } else {
        const uq = ((env === null) ? null : xarEnvUnqual(env));
        const tm = ((uq === null) ? null : (uq.get(low) ?? null));
        const hitUq = ((tm === null) ? null : (stbl.get(("__type_target_" + tm + "/" + low)) ?? null));
        if ((!(hitUq === null))) {
          return hitUq;
        } else {
          return (stbl.get(("__type_target_" + low)) ?? null);
        }
      }
    }
  }
}

/**
 * Follow a chain of bare type aliases to the underlying type expression, bounded so a cyclic
 * declaration can never spin, and returning the original expression when nothing resolves.
 */
export function xarExpandTyAlias(ty: unknown, env: unknown, stbl: unknown, depth: unknown): unknown {
  if ((depth <= 0n)) {
    return ty;
  } else {
    const tgt = xarTypeAliasTarget(ty, env, stbl);
    if ((tgt === null)) {
      return ty;
    } else {
      return xarExpandTyAlias(tgt, env, stbl, al_wrap((depth - 1n)));
    }
  }
}

/**
 * Drop duplicate rendered union alternatives, preserving first-occurrence order, so targets that
 * collapse several Alien types onto one spelling (`sym` and `str` both become `str` in Python) do
 * not print that spelling twice.
 */
export function xarDedupStrsLoop(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (seen.has(head(xs))) {
    return xarDedupStrsLoop(tail(xs), seen, acc);
  } else {
    return xarDedupStrsLoop(tail(xs), mapPut(seen, head(xs), true), cons(head(xs), acc));
  }
}

/** Deduplicate a list of rendered type strings in declaration order. */
export function xarDedupStrs(xs: unknown): unknown {
  return xarDedupStrsLoop(xs, new Map(), null);
}

/** Skip ASCII spaces and tabs forward from `i` inside `s[0..end)` for O(N) block-comment stripping. */
// local
function xarStripWsFwd(s: string, i: bigint, end: bigint): bigint {
  if (((i < end) &&
    al_truthy((() => {
      const c = al_at(s, i);
      return (
        al_bool((c === 32n)) ||
        (al_bool((c === 9n)) || (al_bool((c === 10n)) || al_bool((c === 13n))))
      );
    })()))) {
    return xarStripWsFwd(s, al_wrap((i + 1n)), end);
  } else {
    return i;
  }
}

/** Skip ASCII spaces and tabs backward from `end` inside `s[lo..end)` for O(N) block-comment stripping. */
// local
function xarStripWsBwd(s: string, lo: bigint, end: bigint): bigint {
  if (((end > lo) &&
    al_truthy((() => {
      const c = al_at(s, al_wrap((end - 1n)));
      return (
        al_bool((c === 32n)) ||
        (al_bool((c === 9n)) || (al_bool((c === 10n)) || al_bool((c === 13n))))
      );
    })()))) {
    return xarStripWsBwd(s, lo, al_wrap((end - 1n)));
  } else {
    return end;
  }
}

/** Single-pass O(N) scanner stripping every closed `/ * ... * /` span while matching iterative prefix trimming. */
// local
function xarStripBlkCmtsLoop(s: string, pos: bigint, n: bigint, haveText: boolean, acc: unknown): string {
  const i = stringFind(s, "/*", pos);
  if ((i < 0n)) {
    if (((acc === null) && (pos === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(((pos < n) ? cons(al_sub(s, pos, n), acc) : acc)));
    }
  } else {
    const e = stringFind(s, "*/", al_wrap((i + 2n)));
    if ((e < 0n)) {
      if (((acc === null) && (pos === 0n))) {
        return s;
      } else {
        return bytesConcat(reverse(((pos < n) ? cons(al_sub(s, pos, n), acc) : acc)));
      }
    } else {
      const lo = (al_truthy(haveText) ? pos : xarStripWsFwd(s, pos, i));
      const hi = xarStripWsBwd(s, lo, i);
      const acc1 = ((lo < hi) ? cons(al_sub(s, lo, hi), acc) : acc);
      return xarStripBlkCmtsLoop(s, al_wrap((e + 2n)), n, (al_truthy(haveText) ? haveText : al_bool((lo < hi))), acc1);
    }
  }
}

/**
 * Remove `/ * ... * /` spans from a rendered type string so a nested union comment never lands inside
 * an enclosing union comment (block comments nest in neither Go nor C++).
 */
export function xarStripBlkCmts(s: unknown): unknown {
  return xarStripBlkCmtsLoop(s, 0n, al_len(s), null, null);
}

/** Strip embedded block comments from every rendered union alternative in order. */
export function xarStripBlkCmtsList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xarStripBlkCmtsList(tail(xs), cons(xarStripBlkCmts(head(xs)), acc));
  }
}

/** Render a list of Alien type expressions into target-language type strings in order. */
export function xarRenderTypeListIn(tys: unknown, lang: unknown, kw: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(tys))) {
    return reverse(acc);
  } else {
    return xarRenderTypeListIn(tail(tys), lang, kw, env, stbl, cons(xarRenderTypeIn(head(tys), lang, kw, env, stbl), acc));
  }
}

/** Render a list of Alien type expressions without a lexical/module scope environment. */
export function xarRenderTypeList(tys: unknown, lang: unknown, kw: unknown, stbl: unknown, acc: unknown): unknown {
  return xarRenderTypeListIn(tys, lang, kw, null, stbl, acc);
}

/** Synthesize positional TypeScript function-type parameter lists (`a0: T0, a1: T1`). */
export function xarTsFnArgsLoop(tys: unknown, idx: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarTsFnArgsLoop(tail(tys), al_wrap((idx + 1n)), cons(("a" + al_str(idx) + ": " + head(tys)), acc));
  }
}

/** Render atomic types, resolving type parameters before primitive and scoped names. */
// local
function xarRenderTypeSymbol(ty: unknown, lang: string, kw: unknown, env: unknown, stbl: unknown): string {
  const isJs = xarStrEq2(lang, "js", "ts");
  const [isb, nm0] = xarStripBang(stringDowncase(al_str(ty)));
  const nm = nm0;
  const rawSym = (al_truthy(isb) ? al_sub(al_str(ty), 1n, al_len(al_str(ty))) : al_str(ty));
  const effTp = xarEffTpset(null, stbl);
  if (((!(effTp === null)) && effTp.has(nm))) {
    const hit = (effTp.get(nm) ?? null);
    if (stringp(hit)) {
      return hit;
    } else {
      return xarPascalIdent(nm, kw);
    }
  } else if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
    return xarLangCase(lang, "int", "bigint", "i64");
  } else if (al_equal(nm, "int")) {
    return xarLangCase(lang, "int", "bigint", xarT11IntName(stbl, "rust"));
  } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
    return xarLangCase(lang, "int | float", "(bigint | number)", xarT11NumName(stbl));
  } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
    return xarLangCase(lang, "float", "number", "f64");
  } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
    if (al_truthy(isJs)) {
      return "boolean";
    } else {
      return "bool";
    }
  } else if (al_truthy(xarStrEq2(nm, "str", "string"))) {
    return xarLangCase(lang, "str", "string", "String");
  } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
    return xarLangCase(lang, "str", "string", "Symbol");
  } else if (al_equal(nm, "slice")) {
    return xarLangCase(lang, "str", "string", "&str");
  } else if (al_equal(nm, "f64-vec")) {
    return xarLangCase(lang, "list[float]", "Float64Array", "Vec<f64>");
  } else if (al_equal(nm, "i64-vec")) {
    return xarLangCase(lang, "list[int]", "bigint[]", "Vec<i64>");
  } else if (al_equal(nm, "f32-vec")) {
    return xarLangCase(lang, "list[float]", "Float32Array", "Vec<f32>");
  } else if (al_equal(nm, "i32-vec")) {
    return xarLangCase(lang, "list[int]", "Int32Array", "Vec<i32>");
  } else if (al_equal(nm, "u8-vec")) {
    return xarLangCase(lang, "list[int]", "Uint8Array", "Vec<u8>");
  } else if (al_equal(nm, "pid")) {
    return "Pid";
  } else if ((al_equal(nm, "any") || al_equal(nm, "val") || al_equal(nm, "t"))) {
    return xarLangCase(lang, "Any", "unknown", "Val");
  } else if ((al_equal(nm, "list") || al_equal(nm, "vec") || al_equal(nm, "vector") || al_equal(nm, "pvec"))) {
    return xarLangCase(lang, "list[Any]", "readonly unknown[]", "Vec<Val>");
  } else if (al_equal(nm, "map")) {
    return xarLangCase(lang, "dict[Any, Any]", "ReadonlyMap<unknown, unknown>", "HashMap<Val, Val>");
  } else if (al_equal(nm, "pair")) {
    return xarLangCase(lang, "tuple[Any, Any]", "[unknown, unknown]", "(Val, Val)");
  } else if (al_equal(nm, "future")) {
    return xarLangCase(lang, "Future[Any]", "Promise<any>", "Future<Value>");
  } else if (al_equal(nm, "tuple")) {
    return xarLangCase(lang, "tuple[Any, ...]", "readonly unknown[]", "Vec<Val>");
  } else if ((env === null)) {
    return xarLookupPascal(rawSym, stbl, kw);
  } else {
    return xarLookupPascalIn(rawSym, env, stbl, kw, lang);
  }
}

/** Render a normalized type application with effect arguments erased. */
// local
function xarRenderTypeApplication(ty: unknown, lang: string, kw: unknown, env: unknown, stbl: unknown): string {
  const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
  const args = xarStripEffTypeArgs(tail(ty), hn, stbl, xarEnvToModCtx(env));
  const stblSub = xarStblRustDyn(stbl, lang);
  if (al_equal(hn, "?")) {
    const inner = (
      pairp(args)
        ? xarRenderTypeIn(head(args), lang, kw, env, stblSub)
        : xarRenderTypeIn(sym("any"), lang, kw, env, stblSub)
    );
    if (al_equal(lang, "py")) {
      return (inner + " | None");
    } else if (al_equal(lang, "js")) {
      return ("(" + inner + " | null)");
    } else if (al_equal(lang, "ts")) {
      if ((al_truthy(xarStrContainsP(inner, "=>")) && (!al_truthy(xarParenWrappedP(inner))))) {
        return ("(" + inner + ") | null");
      } else {
        return (inner + " | null");
      }
    } else {
      return ("Option<" + inner + ">");
    }
  } else if (al_equal(hn, "tuple")) {
    const ts = xarRenderTypeListIn(args, lang, kw, env, stblSub, null);
    return xarLangCase(
      lang,
      ((ts === null) ? "tuple[()]" : ("tuple[" + stringJoin(ts, ", ") + "]")),
      ("[" + stringJoin(ts, ", ") + "]"),
      ((ts === null) ? "()" : ((tail(ts) === null) ? ("(" + head(ts) + ",)") : ("(" + stringJoin(ts, ", ") + ")")))
    );
  } else if (al_equal(hn, "future")) {
    const elem = (
      pairp(args)
        ? xarRenderTypeIn(head(args), lang, kw, env, stblSub)
        : xarLangCase(lang, "Any", "any", "Value")
    );
    return xarLangCase(lang, ("Future[" + elem + "]"), ("Promise<" + elem + ">"), ("Future<" + elem + ">"));
  } else if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec"))) {
    const elem = (
      pairp(args)
        ? xarRenderTypeIn(head(args), lang, kw, env, stblSub)
        : xarRenderTypeIn(sym("any"), lang, kw, env, stblSub)
    );
    const vlen = (al_equal(hn, "list") ? -1n : xarVecTailLen(args));
    const slen = xarT12LenIdent(
      (al_equal(hn, "list") ? "" : xarT12VecTailLenSym(args, stbl, xarEffTpset(null, stbl))),
      kw
    );
    const tsArr = (
      ((al_truthy(xarStrContainsP(elem, "=>")) ||
          al_truthy(xarStrContainsP(elem, " | ")) ||
          al_truthy(xarStrContainsP(elem, "/*")) ||
          ((al_len(elem) >= 9n) && al_equal(al_sub(elem, 0n, 9n), "readonly "))) &&
        (!al_truthy(xarParenWrappedP(elem))))
        ? ("readonly (" + elem + ")[]")
        : ("readonly " + elem + "[]")
    );
    if ((al_len(slen) > 0n)) {
      return xarT12SymLenStr("", elem, tsArr, slen, lang, null);
    } else if ((vlen < 0n)) {
      return xarLangCase(lang, ("list[" + elem + "]"), tsArr, ("Vec<" + elem + ">"));
    } else if (al_equal(lang, "py")) {
      return ("Annotated[list[" + elem + "], " + al_str(vlen) + "]");
    } else if (al_equal(lang, "js")) {
      return ("Array<" + elem + ">");
    } else if (al_equal(lang, "ts")) {
      return (tsArr + xarLenCmt(vlen));
    } else {
      return ("[" + elem + "; " + al_str(vlen) + "]");
    }
  } else if (al_truthy(xarPrimVecHeadP(hn))) {
    const vlen = xarPrimVecLen(args);
    const slen = xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, xarEffTpset(null, stbl)), kw);
    const base = xarRenderTypeIn(head(ty), lang, kw, env, stbl);
    if ((al_len(slen) > 0n)) {
      return xarT12SymLenStr(base, "", "", slen, lang, true);
    } else if ((vlen < 0n)) {
      return base;
    } else if (al_equal(lang, "py")) {
      return ("Annotated[" + base + ", " + al_str(vlen) + "]");
    } else if (al_equal(lang, "js")) {
      return base;
    } else if (al_equal(lang, "ts")) {
      return (base + xarLenCmt(vlen));
    } else {
      return ("[" + xarPrimVecElem(hn, lang) + "; " + al_str(vlen) + "]");
    }
  } else if (al_equal(hn, "map")) {
    const kt = (
      pairp(args)
        ? xarRenderTypeIn(head(args), lang, kw, env, stblSub)
        : xarRenderTypeIn(sym("any"), lang, kw, env, stblSub)
    );
    const vt = (
      (pairp(args) && pairp(tail(args)))
        ? xarRenderTypeIn(head(tail(args)), lang, kw, env, stblSub)
        : xarRenderTypeIn(sym("any"), lang, kw, env, stblSub)
    );
    return xarLangCase(
      lang,
      ("dict[" + kt + ", " + vt + "]"),
      ("ReadonlyMap<" + kt + ", " + vt + ">"),
      ("HashMap<" + kt + ", " + vt + ">")
    );
  } else if (al_equal(hn, "pair")) {
    const at = (
      pairp(args)
        ? xarRenderTypeIn(head(args), lang, kw, env, stblSub)
        : xarRenderTypeIn(sym("any"), lang, kw, env, stblSub)
    );
    const bt = (
      (pairp(args) && pairp(tail(args)))
        ? xarRenderTypeIn(head(tail(args)), lang, kw, env, stblSub)
        : xarRenderTypeIn(sym("any"), lang, kw, env, stblSub)
    );
    return xarLangCase(
      lang,
      ("tuple[" + at + ", " + bt + "]"),
      ("[" + at + ", " + bt + "]"),
      ("(" + at + ", " + bt + ")")
    );
  } else if (al_equal(hn, "values")) {
    const ts = xarRenderTypeListIn(args, lang, kw, env, stblSub, null);
    return xarLangCase(
      lang,
      ((ts === null) ? "tuple[()]" : ((tail(ts) === null) ? head(ts) : ("tuple[" + stringJoin(ts, ", ") + "]"))),
      ((pairp(ts) && (tail(ts) === null)) ? head(ts) : ("[" + stringJoin(ts, ", ") + "]")),
      ((ts === null) ? "()" : ((tail(ts) === null) ? head(ts) : ("(" + stringJoin(ts, ", ") + ")")))
    );
  } else if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
    const ps = (
      (pairp(args) && al_truthy(xarProperListP(head(args))))
        ? xarRenderTypeListIn(head(args), lang, kw, env, stblSub, null)
        : null
    );
    const rt = (
      (pairp(args) && pairp(tail(args)))
        ? xarRenderTypeIn(head(tail(args)), lang, kw, env, stblSub)
        : xarRenderTypeIn(sym("any"), lang, kw, env, stblSub)
    );
    const rsDyn = (al_equal(lang, "rust") && (al_bool((!(stbl === null))) && al_bool(stbl.has("__rust_dyn_fn"))));
    return xarLangCase(
      lang,
      ("Callable[[" + stringJoin(ps, ", ") + "], " + rt + "]"),
      ("((" + xarTsFnArgsLoop(ps, 0n, null) + ") => " + rt + ")"),
      (
        al_truthy(rsDyn)
          ? ("Box<dyn Fn(" + stringJoin(ps, ", ") + ") -> " + rt + ">")
          : ("impl Fn(" + stringJoin(ps, ", ") + ") -> " + rt)
      )
    );
  } else if (al_equal(hn, "struct")) {
    if ((pairp(args) && (tail(args) === null))) {
      return xarRenderTypeIn(head(args), lang, kw, env, stbl);
    } else {
      return xarRenderTypeIn(sym("any"), lang, kw, env, stbl);
    }
  } else if (al_equal(hn, "or")) {
    return xarT12OrStr(args, lang, kw, env, stblSub);
  } else if (al_equal(hn, "pid")) {
    if (pairp(args)) {
      const m = xarRenderTypeIn(head(args), lang, kw, env, stblSub);
      if (al_equal(lang, "py")) {
        return ("Pid[" + m + "]");
      } else {
        return ("Pid<" + m + ">");
      }
    } else {
      return "Pid";
    }
  } else {
    const cname = (
      (env === null)
        ? xarLookupPascal(al_str(head(ty)), stbl, kw)
        : xarLookupPascalIn(al_str(head(ty)), env, stbl, kw, lang)
    );
    const ts = xarRenderTypeListIn(args, lang, kw, env, stblSub, null);
    if ((ts === null)) {
      return cname;
    } else if (al_equal(lang, "py")) {
      return (cname + "[" + stringJoin(ts, ", ") + "]");
    } else {
      return (cname + "<" + stringJoin(ts, ", ") + ">");
    }
  }
}

/** Normalize Alien type syntax and select the shared target's atomic or applied type renderer. */
export function xarRenderTypeIn(ty0: unknown, lang: unknown, kw: unknown, env: unknown, stbl: unknown): unknown {
  const ty = xarCanonOrNilTy(ty0);
  if (al_truthy(xarT15RecordP(ty))) {
    return xarT15RenderRecord(ty, lang, kw, env, stbl, null);
  } else if (al_truthy(xarT18bDynTypeP(ty))) {
    return xarT18bRenderDynType(ty, lang, kw, env, stbl, null);
  } else if (al_truthy(xarT15ProjectionTrait(ty, stbl))) {
    return xarT15RenderProjection(ty, lang, kw, env, stbl);
  } else if (al_truthy(xarT12SymLitP(ty))) {
    return xarT12SymUnionStr([xarT12SymLitName(ty)], lang);
  } else if (al_truthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env)))) {
    return xarT12RefineDecorate(
      xarRenderTypeIn(xarT12RefineBase(ty), lang, kw, env, stbl),
      xarT12RefineNote(ty),
      lang
    );
  } else if (symbolp(ty)) {
    return xarRenderTypeSymbol(ty, lang, kw, env, stbl);
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    return xarRenderTypeApplication(ty, lang, kw, env, stbl);
  } else {
    return xarRenderTypeIn(sym("any"), lang, kw, env, stbl);
  }
}

/** Translate an Alien type expression into target syntax without an active module scope. */
export function xarRenderType(ty: unknown, lang: unknown, kw: unknown, stbl: unknown): unknown {
  return xarRenderTypeIn(ty, lang, kw, null, stbl);
}

/** Insert a list of generic type-parameter names into a lookup set. */
export function xarTparamStrsToSet(tps: XarStrlist, m: XarStrset): XarStrset {
  if ((tps === null)) {
    return m;
  } else {
    return xarTparamStrsToSet(tail(tps), mapPut(m, head(tps), true));
  }
}

/**
 * Check whether a compound type application carries a module-qualified constructor or an effect-shaped argument
 * (e.g. `(ExtRouter !e)`, `(ExtRouter !io)`, `(ExtRouter ())`, `(m/ExtBox i64)`) so single-field structs using
 * imported/external parameterized types are never split into two untyped fields.
 */
export function xarExtTypeAppP(ty: unknown, evset: unknown): boolean {
  return (
    pairp(ty)
      ? (
        symbolp(head(ty))
          ? (
            (!(head(ty) === null))
              ? (
                (!(al_eq(head(ty), true)))
                  ? (
                    al_truthy(xarProperListP(ty))
                      ? (
                        pairp(tail(ty))
                          ? (() => {
                            const hs = al_str(head(ty));
                            return ((stringFind(hs, "/", 0n) >= 0n) ? true : xarAnyEffArgForEvsetP(tail(ty), evset));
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

/** True when any argument of a type application is a concrete capability, `()`, capability list, or active `!e`. */
export function xarAnyEffArgForEvsetP(args: unknown, evset: unknown): boolean {
  if ((!pairp(args))) {
    return null;
  } else if (al_truthy((() => {
    const a = head(args);
    return (
      (a === null)
        ? true
        : al_or(
          xarCapTypeArgP(a),
          () => al_or(
            xarEvsetEffArgP(a, "", evset),
            () => (pairp(a) ? (al_truthy(xarProperListP(a)) ? xarAllP(a, xarEffSymValidP) : null) : null)
          )
        )
    );
  })())) {
    return true;
  } else {
    return xarAnyEffArgForEvsetP(tail(args), evset);
  }
}

/**
 * Stats vec: (vec defuns structs eff-fns sys-exec jit spawn pmap stbl io)
 * Normalize both `(struct S f1 f2)` and `(struct S (f1 f2))` field syntax, distinguishing a single
 * typed field `(x i64)` (including imported effect-parameterized types) from a field list.
 */
export function xarStructFieldsCtx(form: unknown, stbl: unknown, tpset: unknown, modCtx: unknown): unknown {
  const r2 = tail(tail(form));
  if ((r2 === null)) {
    return null;
  } else if (pairp(tail(r2))) {
    return r2;
  } else {
    const f0 = head(r2);
    if ((f0 === null)) {
      return null;
    } else if (symbolp(f0)) {
      return r2;
    } else if (pairp(f0)) {
      if ((symbolp(head(f0)) &&
        pairp(tail(f0)) &&
        (tail(tail(f0)) === null) &&
        (al_truthy(xarIsTypeExprCtxP(head(tail(f0)), stbl, tpset, modCtx)) ||
          al_truthy(xarExtTypeAppP(head(tail(f0)), xarCurEvset(stbl)))))) {
        return r2;
      } else {
        return f0;
      }
    } else {
      return r2;
    }
  }
}

/** Extract normalized struct field specs using a local type-parameter set and no module context. */
export function xarStructFieldsWith(form: unknown, stbl: unknown, tpset: unknown): unknown {
  return xarStructFieldsCtx(form, stbl, tpset, null);
}

/** Extract normalized struct field specs by deriving the type- and effect-parameter sets from the struct header. */
export function xarStructFields(form: unknown, stbl: unknown): unknown {
  const [_sym, _raw, tps] = xarSplitTypeHdr(head(tail(form)));
  const tpset = xarTparamStrsToSet(xarValueTparams(tps), new Map());
  const stblTp = xarStblWithHdrParams(stbl, tpset, tps);
  return xarStructFieldsWith(form, stblTp, tpset);
}

/** Strip optional type annotations from struct/variant field specs, returning bare field name symbols. */
export function xarFieldNamesLoop(fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    const [fnm, _has, _ty] = xarSplitTypedItem(head(fields));
    return xarFieldNamesLoop(tail(fields), cons(fnm, acc));
  }
}

/** Extract raw field type expressions (`nil` for untyped or type-parameterized fields) from struct/variant specs. */
export function xarFieldTysLoop(fields: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    const [_fnm, hasTy, ty] = xarSplitTypedItem(head(fields));
    const keep = (
      al_truthy(hasTy)
        ? (
          (!symbolp(ty))
            ? true
            : (
              (tpset === null)
                ? true
                : (() => {
                  const [_isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
                  return al_bool((!tpset.has(nm)));
                })()
            )
        )
        : null
    );
    return xarFieldTysLoop(tail(fields), tpset, cons((al_truthy(keep) ? ty : null), acc));
  }
}

/**
 * Peel leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` contract clauses off a
 * function body.
 */
export function xarSplitContractsLoop(forms: unknown, reqsRev: unknown, ensRev: unknown, decsRev: unknown): unknown {
  if ((pairp(forms) &&
    pairp(tail(forms)) &&
    pairp(head(forms)) &&
    al_truthy(xarProperListP(head(forms))) &&
    symbolp(head(head(forms))))) {
    const hn = stringDowncase(al_str(head(head(forms))));
    if (al_equal(hn, "requires")) {
      return xarSplitContractsLoop(tail(forms), xarRevAppend(tail(head(forms)), reqsRev), ensRev, decsRev);
    } else if (al_equal(hn, "ensures")) {
      return xarSplitContractsLoop(tail(forms), reqsRev, xarRevAppend(tail(head(forms)), ensRev), decsRev);
    } else if (al_equal(hn, "decreases")) {
      return xarSplitContractsLoop(tail(forms), reqsRev, ensRev, xarRevAppend(tail(head(forms)), decsRev));
    } else {
      return [reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms];
    }
  } else {
    return [reverse(reqsRev), reverse(ensRev), reverse(decsRev), ((forms === null) ? [null] : forms)];
  }
}

/**
 * Recognize the twelve static capability/effect names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`,
 * `actors`, `jit`, `try`, `dyn`, `ffi`, `pure`).
 */
export function xarCapNameValidP(low: unknown): unknown {
  return (
    al_equal(low, "io") ||
    (
      al_equal(low, "fs-ro") ||
      (
        al_equal(low, "fs-rw") ||
        (
          al_equal(low, "fs") ||
          (
            al_equal(low, "net") ||
            (
              al_equal(low, "exec") ||
              (
                al_equal(low, "actors") ||
                (
                  al_equal(low, "jit") ||
                  (
                    al_equal(low, "try") ||
                    (al_equal(low, "dyn") || (al_equal(low, "ffi") || al_equal(low, "pure")))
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

/** Validate a single static `!cap` capability annotation symbol. */
export function xarCapSymValidP(x: unknown): unknown {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (
          (al_len(s) > 1n)
            ? ((al_at(s, 0n) === 33n) ? xarCapNameValidP(stringDowncase(al_sub(s, 1n, al_len(s)))) : null)
            : null
        );
      })()
      : null
  );
}

/** Validate a single `!`-prefixed capability or declared effect-variable symbol in a `def` header. */
export function xarCapSymValidEvP(x: unknown, evset: unknown): unknown {
  return al_or(
    xarCapSymValidP(x),
    () => (al_bool((!(evset === null))) && (symbolp(x) && al_bool(evset.has(stringDowncase(al_str(x))))))
  );
}

/** Validate that every element of a capability list `(!io !fs ...)` is a valid static capability symbol. */
export function xarCapListValidP(xs: unknown): boolean {
  return (al_truthy(xarProperListP(xs)) ? xarAllP(xs, xarCapSymValidP) : null);
}

/** Validate that every element of a capability/effect list is a static capability or declared effect variable. */
export function xarCapListValidEvP(xs: unknown, evset: unknown): boolean {
  return (
    al_truthy(xarProperListP(xs))
      ? xarAllP(
        xs,
        ((x) => {
          return xarCapSymValidEvP(x, evset);
        })
      )
      : null
  );
}

/** Check whether a form is a valid static capability spec (`!cap` or non-empty proper list `(!cap ...)`). */
export function xarCapSpecValidP(c0: unknown): unknown {
  return al_or(
    xarCapSymValidP(c0),
    () => (pairp(c0) ? (al_truthy(xarProperListP(c0)) ? xarCapListValidP(c0) : null) : null)
  );
}

/** Check whether a form is a valid `def` capability/effect spec under the function's declared effect-variable set. */
export function xarCapSpecValidEvP(c0: unknown, evset: unknown): unknown {
  return al_or(
    xarCapSymValidEvP(c0, evset),
    () => (pairp(c0) ? (al_truthy(xarProperListP(c0)) ? xarCapListValidEvP(c0, evset) : null) : null)
  );
}

/** Validate a single `!`-prefixed effect/capability symbol in `(fn (A ...) R eff)` type position. */
export function xarEffSymValidP(x: unknown): unknown {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n)));
      })()
      : null
  );
}

/** Check whether a form is a valid 3rd-argument `(fn ...)` effect spec (`()`, `!pure`, `!cap`, `!e`, or `(!cap !e ...)`). */
export function xarEffSpecValidP(c0: unknown): unknown {
  return (
    (c0 === null)
      ? true
      : al_or(
        xarEffSymValidP(c0),
        () => (pairp(c0) ? (al_truthy(xarProperListP(c0)) ? xarAllP(c0, xarEffSymValidP) : null) : null)
      )
  );
}

/** Return true if a capability spec denotes pure-only (`!pure` or `(!pure ...)`). */
export function xarCapSpecPureP(c0: unknown): unknown {
  if (symbolp(c0)) {
    return al_equal(stringDowncase(al_str(c0)), "!pure");
  } else if ((pairp(c0) && al_truthy(xarProperListP(c0)))) {
    return xarAllP(
      c0,
      ((x) => {
        return (symbolp(x) && al_equal(stringDowncase(al_str(x)), "!pure"));
      })
    );
  } else {
    return null;
  }
}

/** Peel an optional static capability or declared effect-variable spec from a function header when followed by a body. */
export function xarSplitDefunCapEv(rest: unknown, evset: unknown): unknown {
  if ((pairp(rest) && pairp(tail(rest)))) {
    const c0 = head(rest);
    if (al_truthy(xarCapSpecValidEvP(c0, evset))) {
      return [true, c0, tail(rest)];
    } else {
      return [null, null, rest];
    }
  } else {
    return [null, null, rest];
  }
}

/**
 * Peel an optional static capability annotation (`!io` or `(!io !fs)`) from a function's header when
 * followed by a body.
 */
export function xarSplitDefunCap(rest: unknown): unknown {
  return xarSplitDefunCapEv(rest, null);
}

/** Format a multi-capability spec list back into `(!a !b)` text for rendered doc comments. */
export function xarFmtCapSpecList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return ("(" + stringJoin(reverse(acc), " ") + ")");
  } else {
    return xarFmtCapSpecList(tail(xs), cons(al_str(head(xs)), acc));
  }
}

/** Render a single or list capability spec as readable Alien text for header comments. */
export function xarFmtCapSpec(c0: unknown): unknown {
  if (symbolp(c0)) {
    return al_str(c0);
  } else if (pairp(c0)) {
    return xarFmtCapSpecList(c0, null);
  } else {
    return "";
  }
}

/** Split a refined return type `(T pred)` from a compound type expression while honoring local type parameters. */
export function xarSplitRetRefinementTp(rawret: unknown, stbl: unknown, tpset: unknown, modCtx: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xarProperListP(rawret)) &&
    pairp(tail(rawret)) &&
    (tail(tail(rawret)) === null))) {
    const t0 = head(rawret);
    const p0 = head(tail(rawret));
    if (al_eq(p0, sym("result"))) {
      return [t0, true, p0];
    } else if (((!pairp(p0)) || al_truthy(xarIsTypeExprCtxP(rawret, stbl, tpset, modCtx)))) {
      return [rawret, null, null];
    } else {
      return [t0, true, p0];
    }
  } else {
    return [rawret, null, null];
  }
}

/**
 * Split a refined return type `(T pred)` from a compound type expression (such as `(list i64)`) in
 * function signatures.
 */
export function xarSplitRetRefinementCtx(rawret: unknown, stbl: unknown, modCtx: unknown): unknown {
  return xarSplitRetRefinementTp(rawret, stbl, null, modCtx);
}

/** Top-level wrapper splitting a refined return type `(T pred)` without a module context. */
export function xarSplitRetRefinement(rawret: unknown, stbl: unknown): unknown {
  return xarSplitRetRefinementCtx(rawret, stbl, null);
}

/** Peel an optional `-> RetType` annotation off the start of a function's body forms. */
export function xarSplitDefunBody(rest: unknown): unknown {
  if ((pairp(rest) &&
    symbolp(head(rest)) &&
    al_eq(head(rest), sym("->")) &&
    pairp(tail(rest)) &&
    pairp(tail(tail(rest))))) {
    return [true, head(tail(rest)), tail(tail(rest))];
  } else {
    return [null, null, ((rest === null) ? [null] : rest)];
  }
}

/** Parse a function header's optional return type, capability/effect spec (honoring declared `evset`), contract clauses, and body. */
export function xarSplitDefunPartsEv(rest: unknown, evset: unknown): unknown {
  const [hasRet, retTy, afterRet] = xarSplitDefunBody(rest);
  const [hasCap, capSpec, rem] = xarSplitDefunCapEv(afterRet, evset);
  const [reqs, ens, decs, body] = xarSplitContractsLoop(rem, null, null, null);
  return [hasRet, retTy, hasCap, capSpec, reqs, ens, decs, body];
}

/**
 * Parse a function header's optional return type, static capability spec, contract clauses
 * (`requires`/`ensures`/`decreases`), and body.
 */
export function xarSplitDefunPartsEx(rest: unknown): unknown {
  return xarSplitDefunPartsEv(rest, null);
}

/** Parse a function's return type, contracts, and body while ignoring its capability annotation. */
export function xarSplitDefunParts(rest: unknown): unknown {
  const [hasRet, retTy, _hc, _cs, reqs, ens, decs, body] = xarSplitDefunPartsEx(rest);
  return [hasRet, retTy, reqs, ens, decs, body];
}

/**
 * Push elements of a (possibly dotted) S-expression onto an explicit worklist stack for
 * tail-recursive traversal.
 */
export function xarPushListRev(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xarPushListRev(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/**
 * Test whether a callee name is an mmap, Unix-socket, or streaming subprocess pipe I/O primitive
 * counted in the render summary banner.
 */
export function xarIsIoBuiltinP(hn: unknown): unknown {
  return (
    al_equal(hn, "mmap-file") ||
    (
      al_equal(hn, "unix-listen") ||
      (
        al_equal(hn, "unix-accept") ||
        (
          al_equal(hn, "unix-connect") ||
          (
            al_equal(hn, "unix-read-line") ||
            (
              al_equal(hn, "unix-write") ||
              (
                al_equal(hn, "unix-close") ||
                (
                  al_equal(hn, "proc-spawn") ||
                  (al_equal(hn, "proc-write") || (al_equal(hn, "proc-read-line") || al_equal(hn, "proc-wait")))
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
 * Tail-recursive AST walk counting effectful primitives (`sys-exec`, JIT, `spawn`, `pmap`,
 * mmap/socket I/O) outside quotes.
 */
export function xarPrescanExprLoop(stk: unknown, sx: unknown, jt: unknown, sp: unknown, pm: unknown, io: unknown): unknown {
  if ((stk === null)) {
    return [sx, jt, sp, pm, io];
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((!pairp(e))) {
      return xarPrescanExprLoop(rem, sx, jt, sp, pm, io);
    } else {
      const hd = head(e);
      if ((!symbolp(hd))) {
        return xarPrescanExprLoop(xarPushListRev(e, rem), sx, jt, sp, pm, io);
      } else {
        const hn = al_str(hd);
        if (al_truthy(xarStrEq2(hn, "quote", "__xa_vec_lit"))) {
          return xarPrescanExprLoop(rem, sx, jt, sp, pm, io);
        } else {
          const nsx = (al_equal(hn, "sys-exec") ? al_wrap((sx + 1n)) : sx);
          const njt = (
            (al_equal(hn, "xa-jit-call") ||
              al_equal(hn, "xa-jit-sandbox") ||
              al_equal(hn, "xa-jit-sandbox-stats") ||
              al_equal(hn, "xa-jit-sandbox-isolated"))
              ? al_wrap((jt + 1n))
              : jt
          );
          const nsp = (al_equal(hn, "spawn") ? al_wrap((sp + 1n)) : sp);
          const npm = (al_equal(hn, "pmap") ? al_wrap((pm + 1n)) : pm);
          const nio = (al_truthy(xarIsIoBuiltinP(hn)) ? al_wrap((io + 1n)) : io);
          return xarPrescanExprLoop(xarPushListRev(tail(e), rem), nsx, njt, nsp, npm, nio);
        }
      }
    }
  }
}

/**
 * Check whether any field of a `data` variant sanitizes to a candidate JS/TS discriminant property
 * name.
 */
export function xarDataFieldsHaveNameP(fields: unknown, target: unknown, kw: unknown): unknown {
  if ((!pairp(fields))) {
    return null;
  } else {
    const [fsym, _has, _ty] = xarSplitTypedItem(head(fields));
    const fnm = xarSanitizeIdent(al_str(fsym), "js", kw);
    if (al_equal(fnm, target)) {
      return true;
    } else {
      return xarDataFieldsHaveNameP(tail(fields), target, kw);
    }
  }
}

/** Check whether any variant of an ADT already uses a candidate discriminant property name. */
export function xarDataVariantsHaveFieldP(variants: unknown, target: unknown, kw: unknown): unknown {
  if ((!pairp(variants))) {
    return null;
  } else {
    const v = head(variants);
    if ((pairp(v) && al_truthy(xarDataFieldsHaveNameP(tail(v), target, kw)))) {
      return true;
    } else {
      return xarDataVariantsHaveFieldP(tail(variants), target, kw);
    }
  }
}

/**
 * Prepend `_` to the JS/TS ADT discriminant tag (`tag`, `_tag`, ...) until it avoids every variant
 * field name.
 */
export function xarDataPickDtagLoop(variants: unknown, cand: unknown, kw: unknown): unknown {
  if (al_truthy(xarDataVariantsHaveFieldP(variants, cand, kw))) {
    return xarDataPickDtagLoop(variants, ("_" + cand), kw);
  } else {
    return cand;
  }
}

/** Choose a collision-free discriminant property name (`tag` by default) for a JS/TS tagged-union ADT. */
export function xarDataPickDtag(variants: unknown): unknown {
  return xarDataPickDtagLoop(variants, "tag", xarKwJs());
}

/**
 * Mark which variant fields recursively reference the enclosing ADT so Rust rendering wraps them in
 * `Box<T>`.
 */
export function xarDataSelfFlags(fields: unknown, tlow: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    const [_fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const isSelf = (
      al_truthy(hasTy)
        ? (
          (symbolp(ty) && al_equal(stringDowncase(al_str(ty)), tlow)) ||
          (pairp(ty) && (symbolp(head(ty)) && al_equal(stringDowncase(al_str(head(ty))), tlow)))
        )
        : null
    );
    return xarDataSelfFlags(tail(fields), tlow, cons(isSelf, acc));
  }
}

/** Record the original spelling only for tokens that contribute to the casing map. */
// local
function xarDeclCasePut(src: string, start: bigint, end: bigint, cases: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  const tok = al_sub(src, start, end);
  return mapPut(cases, stringDowncase(tok), tok);
}

/**
 * Single-pass raw-source scanner capturing original declaration casing of `data`, `struct`, and
 * variant names before reader case-folding.
 */
// local
function xarScanDeclCasesLoop(src: string, idx: bigint, n: bigint, depth: bigint, kind: bigint, inmod: boolean, quoted: boolean, cases: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  const p = xarSkipWs(src, idx, n);
  if ((p >= n)) {
    return cases;
  } else {
    const cc = al_at(src, p);
    const dTop = (al_truthy(inmod) ? 2n : 1n);
    const dHdr = (al_truthy(inmod) ? 3n : 2n);
    if ((cc === 39n)) {
      return xarScanDeclCasesLoop(src, al_wrap((p + 1n)), n, depth, kind, inmod, ((depth === 0n) ? true : quoted), cases);
    } else if ((cc === 34n)) {
      const end = xarCsSkipStr(src, al_wrap((p + 1n)), n);
      const nkind = (((depth === dTop) && ((kind === 1n) || (kind === 2n) || (kind === 3n))) ? 0n : kind);
      return xarScanDeclCasesLoop(src, end, n, depth, nkind, inmod, null, cases);
    } else if (((cc === 35n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 40n))) {
      if ((depth === 0n)) {
        return xarScanDeclCasesLoop(src, xarFastSkipSexpr(src, al_wrap((p + 2n)), n, 1n), n, 0n, 0n, null, null, cases);
      } else {
        const nkind = (((depth === dTop) && (kind === 4n)) ? 6n : (((depth === dTop) && ((kind === 1n) || (kind === 2n) || (kind === 3n))) ? 0n : kind));
        return xarScanDeclCasesLoop(src, al_wrap((p + 2n)), n, al_wrap((depth + 1n)), nkind, inmod, null, cases);
      }
    } else if ((cc === 40n)) {
      if (((depth === 0n) && al_truthy(quoted))) {
        return xarScanDeclCasesLoop(src, xarFastSkipSexpr(src, al_wrap((p + 1n)), n, 1n), n, 0n, 0n, null, null, cases);
      } else {
        const nkind = ((depth === 0n) ? 1n : (((depth === 1n) && (kind === 11n)) ? 1n : (((depth === dTop) && (kind === 2n)) ? 7n : (((depth === dTop) && (kind === 3n)) ? 8n : (((depth === dTop) && (kind === 4n)) ? 5n : (((depth === dTop) && ((kind === 1n) || (kind === 2n) || (kind === 3n))) ? 0n : (((depth === dHdr) && (kind === 5n)) ? 6n : kind)))))));
        return xarScanDeclCasesLoop(src, al_wrap((p + 1n)), n, al_wrap((depth + 1n)), nkind, inmod, null, cases);
      }
    } else if ((cc === 41n)) {
      if ((depth <= 0n)) {
        return xarScanDeclCasesLoop(src, al_wrap((p + 1n)), n, 0n, 0n, null, null, cases);
      } else {
        const nd = al_wrap((depth - 1n));
        const ninmod = ((nd === 0n) ? null : inmod);
        const ndTop = (al_truthy(ninmod) ? 2n : 1n);
        const nkind = ((nd === 0n) ? 0n : ((al_truthy(ninmod) && (nd === 1n)) ? 11n : (((nd === ndTop) && ((kind === 5n) || (kind === 6n) || (kind === 7n) || (kind === 9n))) ? 4n : kind)));
        return xarScanDeclCasesLoop(src, al_wrap((p + 1n)), n, nd, nkind, ninmod, null, cases);
      }
    } else {
      const end0 = xarAtomEnd(src, p, n, p);
      const end = ((end0 <= p) ? al_wrap((p + 1n)) : end0);
      if (((depth === dTop) && (kind === 1n))) {
        const low = stringDowncase(al_sub(src, p, end));
        const nk = (al_equal(low, "data") ? 2n : ((al_equal(low, "struct") ||
          al_equal(low, "defstruct") ||
          al_equal(low, "type") ||
          al_equal(low, "newtype") ||
          al_equal(low, "trait")) ? 3n : (((depth === 1n) && al_equal(low, "module")) ? 10n : 0n)));
        if ((nk === 0n)) {
          return xarScanDeclCasesLoop(src, xarFastSkipSexpr(src, end, n, 1n), n, (al_truthy(inmod) ? 1n : 0n), (al_truthy(inmod) ? 11n : 0n), inmod, null, cases);
        } else {
          return xarScanDeclCasesLoop(src, end, n, depth, nk, inmod, null, cases);
        }
      } else if (((depth === 1n) && (kind === 10n))) {
        return xarScanDeclCasesLoop(src, end, n, depth, 11n, true, null, cases);
      } else if (((depth === dTop) && (kind === 2n))) {
        return xarScanDeclCasesLoop(src, end, n, depth, 4n, inmod, null, xarDeclCasePut(src, p, end, cases));
      } else if (((depth === dTop) && (kind === 3n))) {
        return xarScanDeclCasesLoop(src, xarFastSkipSexpr(src, end, n, 1n), n, (al_truthy(inmod) ? 1n : 0n), (al_truthy(inmod) ? 11n : 0n), inmod, null, xarDeclCasePut(src, p, end, cases));
      } else if (((depth === dHdr) && (kind === 7n))) {
        return xarScanDeclCasesLoop(src, end, n, depth, 9n, inmod, null, xarDeclCasePut(src, p, end, cases));
      } else if (((depth === dHdr) && (kind === 8n))) {
        return xarScanDeclCasesLoop(src, xarFastSkipSexpr(src, end, n, 2n), n, (al_truthy(inmod) ? 1n : 0n), (al_truthy(inmod) ? 11n : 0n), inmod, null, xarDeclCasePut(src, p, end, cases));
      } else if (((depth === dTop) && (kind === 4n))) {
        return xarScanDeclCasesLoop(src, end, n, depth, 4n, inmod, null, xarDeclCasePut(src, p, end, cases));
      } else if (((depth === dHdr) && (kind === 5n))) {
        return xarScanDeclCasesLoop(src, end, n, depth, 6n, inmod, null, xarDeclCasePut(src, p, end, cases));
      } else {
        return xarScanDeclCasesLoop(src, end, n, depth, kind, inmod, null, cases);
      }
    }
  }
}

/**
 * Build a lowercased-to-original-case map for type and variant declarations from raw Alien source
 * text.
 */
export function xarScanDeclCases(src: unknown): unknown {
  if (((src === null) || (!stringp(src)))) {
    return new Map();
  } else {
    const n = al_len(src);
    return xarScanDeclCasesLoop(src, xarSkipShebang(src, n), n, 0n, 0n, null, null, new Map());
  }
}

/** Advance past leading `;` comment delimiters so extracted docblock text begins at the comment body. */
export function xarDocStripSemi(s: unknown, i: unknown, end: unknown): unknown {
  if (((i < end) && (al_at(s, i) === 59n))) {
    return xarDocStripSemi(s, al_wrap((i + 1n)), end);
  } else {
    return i;
  }
}

/** Trim trailing CR bytes from CRLF comment lines so scanned docblocks stay LF-normalized. */
export function xarDocStripCr(s: unknown, i: unknown, end: unknown): unknown {
  if (((end > i) && (al_at(s, al_wrap((end - 1n))) === 13n))) {
    return xarDocStripCr(s, i, al_wrap((end - 1n)));
  } else {
    return end;
  }
}

/** Detect decorative divider lines (`===`, `---`, `***`, etc.) so section rules never attach as docblocks. */
export function xarDocDividerLoop(s: unknown, i: unknown, n: unknown, cnt: unknown): unknown {
  if ((i >= n)) {
    return al_bool((cnt >= 3n));
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 9n))) {
      return xarDocDividerLoop(s, al_wrap((i + 1n)), n, cnt);
    } else if (((c === 61n) || (c === 45n) || (c === 95n) || (c === 42n) || (c === 126n) || (c === 35n))) {
      return xarDocDividerLoop(s, al_wrap((i + 1n)), n, al_wrap((cnt + 1n)));
    } else {
      return null;
    }
  }
}

/** Strip comment delimiters and one optional space from a comment line, resetting pending lines on divider banners. */
export function xarDocAddCommentLine(src: unknown, i: unknown, end: unknown, pending: unknown): unknown {
  const e = xarDocStripCr(src, i, end);
  const s0 = xarDocStripSemi(src, i, e);
  const s1 = (((s0 < e) && (al_at(src, s0) === 32n)) ? al_wrap((s0 + 1n)) : s0);
  const line = al_sub(src, s1, e);
  if (al_truthy(xarDocDividerLoop(line, 0n, al_len(line), 0n))) {
    return null;
  } else {
    return cons(line, pending);
  }
}

/** Tail-recursively check whether a slice contains only spaces, tabs, or CR bytes for docblock trimming. */
export function xarDocBlankLoop(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 9n) || (c === 13n))) {
      return xarDocBlankLoop(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Check whether a scanned docblock line is whitespace-only so outer blank lines can be stripped. */
export function xarDocBlankLineP(s: unknown): unknown {
  return xarDocBlankLoop(s, 0n, al_len(s));
}

/** Drop leading blank lines from an accumulated docblock line list before finalizing it. */
export function xarDocTrimHead(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xarDocBlankLineP(head(xs)))) {
    return xarDocTrimHead(tail(xs));
  } else {
    return xs;
  }
}

/** Trim outer blank lines and restore top-to-bottom order for a collected docblock, returning nil if empty. */
export function xarDocFinalize(pending: unknown): unknown {
  const t1 = xarDocTrimHead(pending);
  if ((t1 === null)) {
    return null;
  } else {
    return xarDocTrimHead(reverse(t1));
  }
}

/** Finalize pending docblock lines and store them under a form's positional key when non-empty. */
export function xarDocPut(docmap: unknown, key: unknown, pending: unknown): unknown {
  const lines = xarDocFinalize(pending);
  if ((lines === null)) {
    return docmap;
  } else {
    return mapPut(docmap, key, lines);
  }
}

/** Advance past whitespace and comments at docblock-eligible depths, collecting contiguous comment lines and resetting on blank lines. */
export function xarDocSkipWs(src: unknown, i: unknown, n: unknown, atBol: unknown, pending: unknown): unknown {
  if ((i >= n)) {
    return [n, pending];
  } else {
    const cc = al_at(src, i);
    if (((cc === 32n) || (cc === 9n) || (cc === 13n) || (cc === 11n) || (cc === 12n))) {
      return xarDocSkipWs(src, al_wrap((i + 1n)), n, atBol, pending);
    } else if ((cc === 10n)) {
      return xarDocSkipWs(src, al_wrap((i + 1n)), n, true, (al_truthy(atBol) ? null : pending));
    } else if ((cc === 59n)) {
      const nl = bytesFindByte(src, al_wrap((i + 1n)), 10n);
      const end = ((nl < 0n) ? n : nl);
      const nxt = ((nl < 0n) ? n : al_wrap((nl + 1n)));
      const npend = (al_truthy(atBol) ? xarDocAddCommentLine(src, i, end, pending) : pending);
      return xarDocSkipWs(src, nxt, n, true, npend);
    } else {
      return [i, pending];
    }
  }
}

/**
 * Walk raw Alien source tracking paren depth and top-level `(module ...)` state to index contiguous docblocks
 * under `t:<idx>` (top-level) and `m:<mod>:<subidx>` (module-level) positional keys.
 */
export function xarScanDocblocksLoop(src: unknown, idx: unknown, n: unknown, depth: unknown, modSt: unknown, topIdx: unknown, subIdx: unknown, quoted: unknown, atBol: unknown, pending: unknown, docmap: unknown): unknown {
  const collectP = (
    al_bool((!al_truthy(quoted))) &&
    (al_bool((depth === 0n)) || (al_bool((depth === 1n)) && al_bool((modSt === 3n))))
  );
  const [p, pend] = (
  al_truthy(collectP)
    ? xarDocSkipWs(src, idx, n, atBol, pending)
    : [xarSkipWs(src, idx, n), null]
);
  if ((p >= n)) {
    return docmap;
  } else {
    const cc = al_at(src, p);
    if (((cc === 39n) || (cc === 96n) || (cc === 44n))) {
      const step = (((cc === 44n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 64n)) ? 2n : 1n);
      const nmod = (((depth === 1n) && ((modSt === 1n) || (modSt === 2n))) ? 0n : modSt);
      const nq = (((depth === 0n) || ((depth === 1n) && (modSt === 3n))) ? true : quoted);
      return xarScanDocblocksLoop(src, al_wrap((p + step)), n, depth, nmod, topIdx, subIdx, nq, null, null, docmap);
    } else if ((cc === 34n)) {
      const nxt = xarCsSkipStr(src, al_wrap((p + 1n)), n);
      const nmod = (((depth === 1n) && ((modSt === 1n) || (modSt === 2n))) ? 0n : modSt);
      const ntop = ((depth === 0n) ? al_wrap((topIdx + 1n)) : topIdx);
      const nsub = (((depth === 1n) && (modSt === 3n)) ? al_wrap((subIdx + 1n)) : subIdx);
      return xarScanDocblocksLoop(src, nxt, n, depth, nmod, ntop, nsub, null, null, null, docmap);
    } else if (((cc === 35n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 40n))) {
      if ((depth === 0n)) {
        return xarScanDocblocksLoop(src, xarFastSkipSexpr(src, al_wrap((p + 2n)), n, 1n), n, 0n, 0n, al_wrap((topIdx + 1n)), 0n, null, null, null, docmap);
      } else if (((depth === 1n) && (modSt === 3n))) {
        return xarScanDocblocksLoop(src, xarFastSkipSexpr(src, al_wrap((p + 2n)), n, 1n), n, 1n, 3n, topIdx, al_wrap((subIdx + 1n)), null, null, null, docmap);
      } else {
        const nmod = (((depth === 1n) && ((modSt === 1n) || (modSt === 2n))) ? 0n : modSt);
        return xarScanDocblocksLoop(src, al_wrap((p + 2n)), n, al_wrap((depth + 1n)), nmod, topIdx, subIdx, null, null, null, docmap);
      }
    } else if ((cc === 40n)) {
      if ((depth === 0n)) {
        if (al_truthy(quoted)) {
          return xarScanDocblocksLoop(src, xarFastSkipSexpr(src, al_wrap((p + 1n)), n, 1n), n, 0n, 0n, al_wrap((topIdx + 1n)), 0n, null, null, null, docmap);
        } else {
          const dm2 = xarDocPut(docmap, ("t:" + al_str(topIdx)), pend);
          return xarScanDocblocksLoop(src, al_wrap((p + 1n)), n, 1n, 1n, topIdx, 0n, null, null, null, dm2);
        }
      } else if (((depth === 1n) && (modSt === 3n))) {
        const dm2 = (
          al_truthy(quoted)
            ? docmap
            : xarDocPut(docmap, ("m:" + al_str(topIdx) + ":" + al_str(subIdx)), pend)
        );
        return xarScanDocblocksLoop(src, xarFastSkipSexpr(src, al_wrap((p + 1n)), n, 1n), n, 1n, 3n, topIdx, al_wrap((subIdx + 1n)), null, null, null, dm2);
      } else {
        const nmod = (((depth === 1n) && ((modSt === 1n) || (modSt === 2n))) ? 0n : modSt);
        return xarScanDocblocksLoop(src, al_wrap((p + 1n)), n, al_wrap((depth + 1n)), nmod, topIdx, subIdx, null, null, null, docmap);
      }
    } else if ((cc === 41n)) {
      if ((depth <= 0n)) {
        return xarScanDocblocksLoop(src, al_wrap((p + 1n)), n, 0n, 0n, topIdx, 0n, null, null, null, docmap);
      } else if ((depth === 1n)) {
        return xarScanDocblocksLoop(src, al_wrap((p + 1n)), n, 0n, 0n, al_wrap((topIdx + 1n)), 0n, null, null, null, docmap);
      } else if (((depth === 2n) && (modSt === 3n))) {
        return xarScanDocblocksLoop(src, al_wrap((p + 1n)), n, 1n, 3n, topIdx, al_wrap((subIdx + 1n)), null, null, null, docmap);
      } else {
        return xarScanDocblocksLoop(src, al_wrap((p + 1n)), n, al_wrap((depth - 1n)), modSt, topIdx, subIdx, null, null, null, docmap);
      }
    } else {
      const end0 = xarAtomEnd(src, p, n, p);
      const end = ((end0 <= p) ? al_wrap((p + 1n)) : end0);
      if ((depth === 0n)) {
        return xarScanDocblocksLoop(src, end, n, 0n, 0n, al_wrap((topIdx + 1n)), 0n, null, null, null, docmap);
      } else if (((depth === 1n) && (modSt === 1n))) {
        const tok = al_sub(src, p, end);
        const low = stringDowncase(tok);
        if ((al_equal(low, "module") || al_equal(tok, "|module|"))) {
          return xarScanDocblocksLoop(src, end, n, 1n, 2n, topIdx, 0n, null, null, null, docmap);
        } else {
          return xarScanDocblocksLoop(src, xarFastSkipSexpr(src, end, n, 1n), n, 0n, 0n, al_wrap((topIdx + 1n)), 0n, null, null, null, docmap);
        }
      } else if (((depth === 1n) && (modSt === 2n))) {
        return xarScanDocblocksLoop(src, end, n, 1n, 3n, topIdx, 0n, null, null, null, docmap);
      } else if (((depth === 1n) && (modSt === 3n))) {
        return xarScanDocblocksLoop(src, end, n, 1n, 3n, topIdx, al_wrap((subIdx + 1n)), null, null, null, docmap);
      } else {
        return xarScanDocblocksLoop(src, end, n, depth, modSt, topIdx, subIdx, null, null, null, docmap);
      }
    }
  }
}

/** Build a positional docblock map from raw Alien source text, returning an empty map for non-string or nil input. */
export function xarScanDocblocks(src: unknown): unknown {
  if (((src === null) || (!stringp(src)))) {
    return new Map();
  } else {
    const n = al_len(src);
    return xarScanDocblocksLoop(src, xarSkipShebang(src, n), n, 0n, 0n, 0n, 0n, null, true, null, new Map());
  }
}

/**
 * Compute the base PascalCase identifier for a type or variant, honoring original source casing when
 * scanned.
 */
export function xarPascalBaseFor(raw: unknown, cases: unknown): unknown {
  const low = stringDowncase(raw);
  const orig = (() => {
    const c = ((cases === null) ? null : (cases.get(low) ?? null));
    if ((c === null)) {
      return raw;
    } else {
      return c;
    }
  })();
  return xarPascalLoop(orig, 0n, al_len(orig), true, null);
}

/** Record declared generic value type parameters (excluding `!e` effect vars) and their Python TypeVar names in the symbol table. */
export function xarAddTparamsMap(tps: unknown, stbl: unknown): unknown {
  const [vtps, _evs] = xarPartitionTparams(tps);
  if ((vtps === null)) {
    return stbl;
  } else {
    const [tvars, _tpm] = xarDisambigTparams(vtps, xarKwPy(), null);
    const old = (stbl.get("__all_tparams") ?? null);
    const m0 = ((old === null) ? new Map() : old);
    const m1 = xarTparamStrsToSet(vtps, m0);
    const oldv = (stbl.get("__all_tvar_names") ?? null);
    const v0 = ((oldv === null) ? new Map() : oldv);
    const v1 = xarTparamStrsToSet(tvars, v0);
    return mapPut(mapPut(mapPut(stbl, "__all_tparams", m1), "__all_tvar_names", v1), "__has_generics", true);
  }
}

/**
 * Register generated `<struct>-<field>` getters and `<struct>-with-<field>` updaters in an inline
 * module's definition set.
 */
export function xarModAddStructDefNames(mdefs: unknown, slow: unknown, fnames: unknown): unknown {
  if ((fnames === null)) {
    return mdefs;
  } else {
    const fn = stringDowncase(al_str(head(fnames)));
    const d1 = mapPut(mapPut(mdefs, (slow + "-" + fn), true), (slow + "-with-" + fn), true);
    return xarModAddStructDefNames(d1, slow, tail(fnames));
  }
}

/**
 * Register ADT variant constructors, `-p` predicates, and `<variant>-<field>` accessors in an inline
 * module's definition set.
 */
export function xarModAddDataVarDefs(mdefs: unknown, variants: unknown): unknown {
  if ((!pairp(variants))) {
    return mdefs;
  } else {
    const v = head(variants);
    if (symbolp(v)) {
      const vlow = stringDowncase(al_str(v));
      return xarModAddDataVarDefs(mapPut(mapPut(mdefs, vlow, true), (vlow + "-p"), true), tail(variants));
    } else if ((pairp(v) && symbolp(head(v)))) {
      const vlow = stringDowncase(al_str(head(v)));
      const fnames = xarFieldNamesLoop(tail(v), null);
      const d0 = mapPut(mapPut(mdefs, vlow, true), (vlow + "-p"), true);
      const d1 = xarModAddVariantFieldDefs(d0, vlow, fnames);
      return xarModAddDataVarDefs(d1, tail(variants));
    } else {
      return xarModAddDataVarDefs(mdefs, tail(variants));
    }
  }
}

/**
 * Register `<variant>-<field>` accessor names for one ADT variant in an inline module's definition
 * set.
 */
export function xarModAddVariantFieldDefs(mdefs: unknown, vlow: unknown, fnames: unknown): unknown {
  if ((fnames === null)) {
    return mdefs;
  } else {
    const fn = stringDowncase(al_str(head(fnames)));
    return xarModAddVariantFieldDefs(mapPut(mdefs, (vlow + "-" + fn), true), vlow, tail(fnames));
  }
}

/**
 * Record an inline module's `(export ...)` symbols (or `*`/`:all` wildcard export) in the symbol
 * table.
 */
export function xarPrescanModExps(args: unknown, stbl: unknown, mlow: unknown): unknown {
  if ((args === null)) {
    return stbl;
  } else {
    const a = head(args);
    if (symbolp(a)) {
      const low = stringDowncase(al_str(a));
      if (al_truthy(xarStrEq2(low, "*", ":all"))) {
        return xarPrescanModExps(tail(args), mapPut(stbl, ("__mod_exp_all_" + mlow), true), mlow);
      } else {
        const cur = (stbl.get(("__mod_exps_" + mlow)) ?? null);
        const m1 = mapPut(((cur === null) ? new Map() : cur), low, true);
        return xarPrescanModExps(tail(args), mapPut(stbl, ("__mod_exps_" + mlow), m1), mlow);
      }
    } else {
      return xarPrescanModExps(tail(args), stbl, mlow);
    }
  }
}

/**
 * Add a lowercased value/function name to an inline module's `__mod_defs_<mod>` registry when inside
 * a module.
 */
export function xarModPutDef(stbl: unknown, modPfx: unknown, symLow: unknown): unknown {
  if ((modPfx === null)) {
    return stbl;
  } else {
    const cur = (stbl.get(("__mod_defs_" + modPfx)) ?? null);
    return mapPut(stbl, ("__mod_defs_" + modPfx), mapPut(((cur === null) ? new Map() : cur), symLow, true));
  }
}

/**
 * Collect raw variant names of a `(data ...)` declaration in source order so renderers can emit
 * tag/class runtime dispatch checks across multi-impl trait forwarders.
 */
export function xarDataVarRaws(vs: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return reverse(acc);
  } else {
    const v = head(vs);
    return xarDataVarRaws(tail(vs), (symbolp(v) ? cons(al_str(v), acc) : ((pairp(v) && symbolp(head(v))) ? cons(al_str(head(v)), acc) : acc)));
  }
}

/**
 * Register every variant of a `data` ADT in the symbol table with its fields, owning ADT, recursion
 * flags, and PascalCase base.
 */
export function xarPrescanDataVariants(tlow: unknown, variants: unknown, stbl: unknown, cases: unknown, modPfx: unknown): unknown {
  if ((!pairp(variants))) {
    return stbl;
  } else {
    const v = head(variants);
    if (symbolp(v)) {
      const vraw = al_str(v);
      const vlow = stringDowncase(vraw);
      const pbase = xarPascalBaseFor(vraw, cases);
      const key = ((modPfx === null) ? vlow : (modPfx + "/" + vlow));
      const st00 = mapPut(mapPut(mapPut(mapPut(stbl, key, null), ("__adt_" + key), tlow), ("__adt_self_" + key), null), ("__pascal_" + key), pbase);
      const st0 = mapPut(st00, (((modPfx === null) ? "__top_type_" : "__mod_type_") + key), true);
      return xarPrescanDataVariants(tlow, tail(variants), st0, cases, modPfx);
    } else if ((pairp(v) && symbolp(head(v)))) {
      const vraw = al_str(head(v));
      const vlow = stringDowncase(vraw);
      const pbase = xarPascalBaseFor(vraw, cases);
      const fnames = xarFieldNamesLoop(tail(v), null);
      const tkey = ((modPfx === null) ? tlow : (modPfx + "/" + tlow));
      const ttps = (stbl.get(("__type_tparams_" + tkey)) ?? null);
      const ttpset = ((ttps === null) ? null : xarTparamStrsToSet(ttps, new Map()));
      const ftys = xarFieldTysLoop(tail(v), ttpset, null);
      const sflags = xarDataSelfFlags(tail(v), tlow, null);
      const key = ((modPfx === null) ? vlow : (modPfx + "/" + vlow));
      const st00 = mapPut(mapPut(mapPut(mapPut(mapPut(stbl, key, fnames), ("__ftys_" + key), ftys), ("__adt_" + key), tlow), ("__adt_self_" + key), sflags), ("__pascal_" + key), pbase);
      const st0 = mapPut(st00, (((modPfx === null) ? "__top_type_" : "__mod_type_") + key), true);
      return xarPrescanDataVariants(tlow, tail(variants), st0, cases, modPfx);
    } else {
      return xarPrescanDataVariants(tlow, tail(variants), stbl, cases, modPfx);
    }
  }
}

/** Extract the `(impl ...)` form from a prescanned impl record vector `#(form impl-mod aliases unqual)`. */
export function xarImplRecForm(r: unknown): unknown {
  if (vecp(r)) {
    return al_at(r, 0n);
  } else {
    return r;
  }
}

/** Extract the enclosing inline module name (or `nil`) from a prescanned impl record. */
export function xarImplRecMod(r: unknown): unknown {
  if (vecp(r)) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/** Extract the import-alias map from a prescanned impl record. */
export function xarImplRecAl(r: unknown): unknown {
  if (vecp(r)) {
    return al_at(r, 2n);
  } else {
    return new Map();
  }
}

/** Extract the unqualified-import map from a prescanned impl record. */
export function xarImplRecUq(r: unknown): unknown {
  if (vecp(r)) {
    return al_at(r, 3n);
  } else {
    return new Map();
  }
}

/** Rebuild a scope env matching the module and import scope where impl record `r` was written. */
export function xarImplRecEnv(r: unknown, env: unknown): unknown {
  return [new Map(), new Map(), xarEnvKw(env), xarImplRecMod(r), xarImplRecAl(r), xarImplRecUq(r)];
}

/** Extract alias (`__al_*`) or unqualified-import (`__uq_*`) submaps from a prescan `mod-ctx` map. */
export function xarCtxExtractPfxLoop(ks: unknown, modCtx: unknown, pfx: string, plen: bigint, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xarCtxExtractPfxLoop(tail(ks), modCtx, pfx, plen, (
      ((al_len(k) > plen) && al_equal(al_sub(k, 0n, plen), pfx))
        ? mapPut(acc, al_sub(k, plen, al_len(k)), (modCtx.get(k) ?? null))
        : acc
    ));
  }
}

/** Extract the alias map (`alias -> mod`) from a prescan `mod-ctx`. */
export function xarCtxAliases(modCtx: unknown): unknown {
  if ((modCtx === null)) {
    return new Map();
  } else {
    return xarCtxExtractPfxLoop(mapKeys(modCtx), modCtx, "__al_", 5n, new Map());
  }
}

/** Extract the unqualified-import map (`sym -> mod`) from a prescan `mod-ctx`. */
export function xarCtxUnqual(modCtx: unknown): unknown {
  if ((modCtx === null)) {
    return new Map();
  } else {
    return xarCtxExtractPfxLoop(mapKeys(modCtx), modCtx, "__uq_", 5n, new Map());
  }
}

/** Resolve a surface trait name (`Ord`, `m/Ord`, `o/Ord`, or a bare slash-containing trait `|S/a|`) to its canonical key. */
export function xarResolveTraitKeyRaw(traw: string, curmod: unknown, aliases: unknown, unqual: unknown, stbl: unknown): string {
  const low = stringDowncase(traw);
  const uqM = ((unqual === null) ? null : (unqual.get(low) ?? null));
  if (((!(curmod === null)) && (!(stbl === null)) && stbl.has(("__trait_" + curmod + "/" + low)))) {
    return (curmod + "/" + low);
  } else if (((!(uqM === null)) && (!(stbl === null)) && stbl.has(("__trait_" + uqM + "/" + low)))) {
    return (uqM + "/" + low);
  } else if (((!(stbl === null)) && stbl.has(("__trait_" + low)))) {
    return low;
  } else {
    const n = al_len(traw);
    const fsl = bytesFindByte(traw, 0n, 47n);
    const sl = xarLastSlashLoop(traw, 0n, n, -1n);
    if (((fsl > 0n) &&
      (al_wrap((fsl + 1n)) < n) &&
      (!(stbl === null)) &&
      al_truthy((() => {
        const pfx0 = stringDowncase(al_sub(traw, 0n, fsl));
        const mem0 = stringDowncase(al_sub(traw, al_wrap((fsl + 1n)), n));
        const tm0 = ((aliases === null) ? pfx0 : al_map_get_or(aliases, pfx0, pfx0));
        return al_bool(stbl.has(("__trait_" + tm0 + "/" + mem0)));
      })()))) {
      const pfx0 = stringDowncase(al_sub(traw, 0n, fsl));
      const mem0 = stringDowncase(al_sub(traw, al_wrap((fsl + 1n)), n));
      const tm0 = ((aliases === null) ? pfx0 : al_map_get_or(aliases, pfx0, pfx0));
      return (tm0 + "/" + mem0);
    } else if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
      const pfx = stringDowncase(al_sub(traw, 0n, sl));
      const mem = stringDowncase(al_sub(traw, al_wrap((sl + 1n)), n));
      const tm = ((aliases === null) ? pfx : al_map_get_or(aliases, pfx, pfx));
      return (tm + "/" + mem);
    } else if (((!(uqM === null)) && (!(stbl === null)) && al_truthy(xarInlineModP(uqM, stbl)))) {
      return (uqM + "/" + low);
    } else {
      return low;
    }
  }
}

/** Resolve a surface trait name in a rendering scope `env` to its canonical trait key. */
export function xarResolveTraitKeyEnv(traw: string, env: unknown, stbl: unknown): string {
  if ((env === null)) {
    return xarResolveTraitKeyRaw(traw, null, null, null, stbl);
  } else {
    return xarResolveTraitKeyRaw(traw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env), stbl);
  }
}

/** Resolve a surface trait name in a prescan `mod-ctx` to its canonical trait key. */
export function xarResolveTraitKeyCtx(traw: string, modCtx: unknown, stbl: unknown): string {
  if ((modCtx === null)) {
    return xarResolveTraitKeyRaw(traw, null, null, null, stbl);
  } else {
    const low = stringDowncase(traw);
    const cm = (modCtx.get("__curmod") ?? null);
    const uqM = (modCtx.get(("__uq_" + low)) ?? null);
    if (((!(cm === null)) && (!(stbl === null)) && stbl.has(("__trait_" + cm + "/" + low)))) {
      return (cm + "/" + low);
    } else if (((!(uqM === null)) && (!(stbl === null)) && stbl.has(("__trait_" + uqM + "/" + low)))) {
      return (uqM + "/" + low);
    } else if (((!(stbl === null)) && stbl.has(("__trait_" + low)))) {
      return low;
    } else {
      const n = al_len(traw);
      const fsl = bytesFindByte(traw, 0n, 47n);
      const sl = xarLastSlashLoop(traw, 0n, n, -1n);
      if (((fsl > 0n) &&
        (al_wrap((fsl + 1n)) < n) &&
        (!(stbl === null)) &&
        al_truthy((() => {
          const pfx0 = stringDowncase(al_sub(traw, 0n, fsl));
          const mem0 = stringDowncase(al_sub(traw, al_wrap((fsl + 1n)), n));
          const tm0 = al_map_get_or(modCtx, ("__al_" + pfx0), pfx0);
          return al_bool(stbl.has(("__trait_" + tm0 + "/" + mem0)));
        })()))) {
        const pfx0 = stringDowncase(al_sub(traw, 0n, fsl));
        const mem0 = stringDowncase(al_sub(traw, al_wrap((fsl + 1n)), n));
        const tm0 = al_map_get_or(modCtx, ("__al_" + pfx0), pfx0);
        return (tm0 + "/" + mem0);
      } else if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
        const pfx = stringDowncase(al_sub(traw, 0n, sl));
        const mem = stringDowncase(al_sub(traw, al_wrap((sl + 1n)), n));
        const tm = al_map_get_or(modCtx, ("__al_" + pfx), pfx);
        return (tm + "/" + mem);
      } else if (((!(uqM === null)) && (!(stbl === null)) && al_truthy(xarInlineModP(uqM, stbl)))) {
        return (uqM + "/" + low);
      } else {
        return low;
      }
    }
  }
}

/** Resolve a surface method call head (`cmp`, `m/cmp`, `o/cmp`, or a bare slash method) to `(values canonical-trait-key bare-method-low)`. */
export function xarMethodTraitIn(raw: string, env: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return [null, stringDowncase(raw)];
  } else {
    const low = stringDowncase(raw);
    const cm = ((env === null) ? null : xarEnvCurmod(env));
    const uq = ((env === null) ? null : xarEnvUnqual(env));
    const tmUq = ((uq === null) ? null : (uq.get(low) ?? null));
    const hitCm = ((cm === null) ? null : (stbl.get(("__trait_of_" + cm + "/" + low)) ?? null));
    const hitUq = ((tmUq === null) ? null : (stbl.get(("__trait_of_" + tmUq + "/" + low)) ?? null));
    const hitTop = (stbl.get(("__trait_of_" + low)) ?? null);
    if ((!(hitCm === null))) {
      return [hitCm, low];
    } else if ((!(hitUq === null))) {
      return [hitUq, low];
    } else if ((!(hitTop === null))) {
      return [hitTop, low];
    } else {
      const n = al_len(raw);
      const fsl = (
        (al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/"))
          ? -1n
          : bytesFindByte(raw, 0n, 47n)
      );
      const sl = (
        (al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/"))
          ? -1n
          : xarLastSlashLoop(raw, 0n, n, -1n)
      );
      const al = ((env === null) ? null : xarEnvAliases(env));
      if (((fsl > 0n) &&
        (al_wrap((fsl + 1n)) < n) &&
        al_truthy((() => {
          const pfx0 = stringDowncase(al_sub(raw, 0n, fsl));
          const mem0 = stringDowncase(al_sub(raw, al_wrap((fsl + 1n)), n));
          const tm0 = ((al === null) ? pfx0 : al_map_get_or(al, pfx0, pfx0));
          return al_bool((!((stbl.get(("__trait_of_" + tm0 + "/" + mem0)) ?? null) === null)));
        })()))) {
        const pfx0 = stringDowncase(al_sub(raw, 0n, fsl));
        const mem0 = stringDowncase(al_sub(raw, al_wrap((fsl + 1n)), n));
        const tm0 = ((al === null) ? pfx0 : al_map_get_or(al, pfx0, pfx0));
        return [(stbl.get(("__trait_of_" + tm0 + "/" + mem0)) ?? null), mem0];
      } else if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
        const pfx = stringDowncase(al_sub(raw, 0n, sl));
        const mem = stringDowncase(al_sub(raw, al_wrap((sl + 1n)), n));
        const tm = ((al === null) ? pfx : al_map_get_or(al, pfx, pfx));
        return [(stbl.get(("__trait_of_" + tm + "/" + mem)) ?? null), mem];
      } else {
        return [null, low];
      }
    }
  }
}

/** Record each trait method's owning canonical trait key, module def entry, and lowercased name list. */
export function xarPrescanTraitMethods(tkey: string, modPfx: unknown, ms: unknown, stbl: unknown, macc: unknown): unknown {
  if ((ms === null)) {
    return mapPut(stbl, ("__trait_methods_" + tkey), reverse(macc));
  } else {
    const mlow = stringDowncase(al_str(head(head(ms))));
    const mkey = ((modPfx === null) ? mlow : (modPfx + "/" + mlow));
    const k = ("__trait_of_" + mkey);
    const s1 = (stbl.has(k) ? stbl : mapPut(stbl, k, tkey));
    const s2 = xarModPutDef(s1, modPfx, mlow);
    return xarPrescanTraitMethods(tkey, modPfx, tail(ms), s2, cons(mlow, macc));
  }
}

/**
 * Register a Wave-T9C `trait` declaration under its canonical key (`ord` or `m/ord`), its PascalCase
 * base, its method index, and its enclosing module's definition table.
 */
export function xarPrescanTrait(f: unknown, stbl: unknown, cases: unknown, modPfx: unknown): unknown {
  const [traw, _tv] = xarTraitHdr(f);
  const tlow = stringDowncase(traw);
  const tkey = ((modPfx === null) ? tlow : (modPfx + "/" + tlow));
  const s0 = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(xarModPutDef(stbl, modPfx, tlow), ("__trait_" + tkey), f), ("__trait_pascal_" + tkey), xarPascalBaseFor(traw, cases)), ("__trait_mod_" + tkey), ((modPfx === null) ? "" : modPfx)), ("__trait_base_" + tkey), tlow), "__has_traits", true), "__has_trait_decl", true);
  const syn = xarTraitSynthNames(f);
  const s1 = (
    (syn === null)
      ? s0
      : mapPut(s0, "__synth_defs", xarRevSetAdd(syn, al_map_get_or(s0, "__synth_defs", new Map())))
  );
  return xarPrescanTraitMethods(tkey, modPfx, xarTraitMethods(f), xarT15RegisterProjections(f, tkey, s1), null);
}

/** Add every string of a list to a set map, the shape `__synth_defs` keeps its names in. */
// local
function xarRevSetAdd(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xarRevSetAdd(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Add a list of lowercased method names into an inline module's export map `exps`. */
export function xarPutExpList(ms: unknown, exps: unknown): unknown {
  if ((ms === null)) {
    return exps;
  } else {
    return xarPutExpList(tail(ms), mapPut(exps, head(ms), true));
  }
}

/**
 * Extend `__mod_exps_<mpfx>` with the methods of every exported trait declared in `mpfx`, matching
 * the compiler rule that `(export Ord)` exports `Ord`'s methods with it.
 */
export function xarPrescanExpandTraitExpsLoop(ks: unknown, mpfx: string, stbl: unknown, exps: unknown): unknown {
  if ((ks === null)) {
    return exps;
  } else {
    const ms = (stbl.get(("__trait_methods_" + mpfx + "/" + head(ks))) ?? null);
    return xarPrescanExpandTraitExpsLoop(tail(ks), mpfx, stbl, ((ms === null) ? exps : xarPutExpList(ms, exps)));
  }
}

/** Apply trait-method export expansion to `__mod_exps_<mpfx>` after a module body finishes Pass 1. */
export function xarPrescanExpandTraitExps(stbl: unknown, mpfx: string): unknown {
  const exps = (stbl.get(("__mod_exps_" + mpfx)) ?? null);
  if ((exps === null)) {
    return stbl;
  } else {
    return mapPut(stbl, ("__mod_exps_" + mpfx), xarPrescanExpandTraitExpsLoop(mapKeys(exps), mpfx, stbl, exps));
  }
}

/**
 * Register the per-impl function names an impl expands into, so module-scope resolution and name
 * mangling treat them exactly like hand-written top-level definitions.
 */
export function xarPrescanImplNames(ds: unknown, stbl: unknown, modPfx: unknown): unknown {
  if ((ds === null)) {
    return stbl;
  } else {
    const [_fs, fraw, _tps] = xarSplitFnHdr(head(tail(head(ds))));
    return xarPrescanImplNames(tail(ds), xarModPutDef(stbl, modPfx, stringDowncase(fraw)), modPfx);
  }
}

/**
 * Append one `impl` record (carrying its source module and import context) to its canonical trait's
 * implementation list, mark the synthesized default stubs it inherits, and register its expanded
 * member names in `mod-pfx`.
 */
export function xarPrescanImplCtx(f: unknown, stbl: unknown, modCtx: unknown, modPfx: unknown): unknown {
  const [traw, ty] = xarImplHdr(f);
  const tkey = xarResolveTraitKeyCtx(traw, modCtx, stbl);
  const k = ("__impls_" + tkey);
  const prev = al_map_get_or(stbl, k, null);
  const rec = [f, modPfx, xarCtxAliases(modCtx), xarCtxUnqual(modCtx)];
  const s0 = mapPut(mapPut(stbl, k, xarAppendFast(prev, [rec])), "__has_traits", true);
  const s1 = xarMarkStubDefs(xarImplDefaultStubLows(f), xarImplBaseRawIn(tkey, modPfx, ty), s0);
  return xarPrescanImplNames(xarImplRenamedMembersIn(f, tkey, modPfx), s1, modPfx);
}

/**
 * Record the expanded names of an impl's synthesized default stubs (`ord-i64-le`) under
 * `__stub_def_<name>`, so annotations can leave them out.
 */
// local
function xarMarkStubDefs(lows: unknown, base: string, stbl: unknown): unknown {
  if ((lows === null)) {
    return stbl;
  } else {
    return xarMarkStubDefs(tail(lows), base, mapPut(stbl, ("__stub_def_" + base + "-" + head(lows)), true));
  }
}

/** Trait declaration form registered under a canonical trait key (`"ord"` or `"m/ord"`), or `nil`. */
export function xarTraitFormOf(tkey: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    return (stbl.get(("__trait_" + tkey)) ?? null);
  }
}

/** Impl records `#(form impl-mod aliases unqual)` registered for a canonical trait key, in source order. */
export function xarTraitImplRecs(tkey: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    return al_map_get_or(stbl, ("__impls_" + tkey), null);
  }
}

/** Impl AST forms registered for a canonical trait key, in source order. */
export function xarTraitImpls(tkey: unknown, stbl: unknown): unknown {
  return xarMapList(
    xarTraitImplRecs(tkey, stbl),
    ((r) => {
      return xarImplRecForm(r);
    })
  );
}

/** True when `(f, impl-mod)` is the last registered impl record in `recs`. */
export function xarImplIsLastRecP(f: unknown, implMod: unknown, recs: unknown): boolean {
  if ((recs === null)) {
    return true;
  } else if ((tail(recs) === null)) {
    return (al_equal(f, xarImplRecForm(head(recs))) && al_equal(implMod, xarImplRecMod(head(recs))));
  } else {
    return xarImplIsLastRecP(f, implMod, tail(recs));
  }
}

/** Accept a `struct`/`type`/`data` header that is a bare name symbol or a `(Name tparam ...)` list. */
// local
function xarCoreMTypeHdrP(hdr: unknown): boolean {
  return (symbolp(hdr) || (pairp(hdr) && symbolp(head(hdr))));
}

/** True when `(f, impl-mod)` is the last impl record in `recs` that belongs to module `want-mod`. */
export function xarImplIsLastInModP(f: unknown, implMod: unknown, wantMod: unknown, recs: unknown): boolean {
  const inMod = xarFilter(
    recs,
    ((r) => {
      return al_equal(xarImplRecMod(r), wantMod);
    })
  );
  return ((!(inMod === null)) ? xarImplIsLastRecP(f, implMod, inMod) : null);
}

/** True when `recs` contains at least one impl record written inside `want-mod`. */
export function xarTraitHasImplInModP(wantMod: unknown, recs: unknown): boolean {
  return al_bool((!(xarFilter(
    recs,
    ((r) => {
      return al_equal(xarImplRecMod(r), wantMod);
    })
  ) === null)));
}

/** Lowercased canonical trait key declaring a method key (`"cmp"` or `"m/cmp"`), or `nil`. */
export function xarMethodTrait(mkey: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    return (stbl.get(("__trait_of_" + mkey)) ?? null);
  }
}

/** Enclosing inline module of canonical trait key `tkey` (nil for top-level traits, even when the trait name contains `/`). */
export function xarTraitKeyMod(tkey: string, stbl: unknown): unknown {
  if (((!(stbl === null)) && stbl.has(("__trait_mod_" + tkey)))) {
    const m = (stbl.get(("__trait_mod_" + tkey)) ?? null);
    if (al_equal(m, "")) {
      return null;
    } else {
      return m;
    }
  } else {
    return xarKeyMod(tkey);
  }
}

/** Unqualified base name of canonical trait key `tkey`, preserving literal `/` inside a declared trait name. */
export function xarTraitKeyBase(tkey: string, stbl: unknown): string {
  if (((!(stbl === null)) && stbl.has(("__trait_base_" + tkey)))) {
    return (stbl.get(("__trait_base_" + tkey)) ?? null);
  } else {
    return xarKeyBase(tkey);
  }
}

/**
 * True when a trait `tkey` may own the monomorphic forwarder of method `mlow` in its declaring module:
 * that module must not define `mlow` as an ordinary function, and no earlier trait in that module
 * may declare the same method.
 */
export function xarTraitOwnsMethodP(tkey: string, mlow: string, stbl: unknown): boolean {
  const tmod = xarTraitKeyMod(tkey, stbl);
  const mkey = ((tmod === null) ? mlow : (tmod + "/" + mlow));
  return (
    (!(stbl.has(("__def_name_" + mkey))))
      ? (() => {
        const owner = xarMethodTrait(mkey, stbl);
        return (al_bool((owner === null)) || al_equal(owner, tkey));
      })()
      : null
  );
}

/**
 * Rendered trait name for a target identifier namespace, honoring module qualification in Py/JS
 * (`M__Ord`), TS (`Ord` / `m.Ord`), and Rust (`Ord` / `crate::m::Ord` / `crate::Ord`).
 */
export function xarTraitPascalIn(traw: string, env: unknown, stbl: unknown, kw: unknown, lang: string): string {
  const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
  const tmod = xarTraitKeyMod(tkey, stbl);
  const tbase = xarTraitKeyBase(tkey, stbl);
  const hit = ((stbl === null) ? null : (stbl.get(("__trait_pascal_" + tkey)) ?? null));
  const pbase = xarFixIdentHead(((hit === null) ? xarPascalLoop(tbase, 0n, al_len(tbase), true, null) : hit), kw);
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  if (((tmod === null) && al_equal(lang, "rust") && (!(cm === null)))) {
    return ("crate::" + pbase);
  } else if ((tmod === null)) {
    return pbase;
  } else if (al_truthy(xarStrEq2(lang, "py", "js"))) {
    return xarFixIdentHead((xarModPascalPfx(tmod, kw) + "__" + pbase), kw);
  } else if (al_equal(lang, "ts")) {
    if (al_equal(cm, tmod)) {
      return pbase;
    } else {
      return (xarFmtModPath(tmod, "ts", kw) + "." + pbase);
    }
  } else if (al_equal(lang, "rust")) {
    if (al_equal(cm, tmod)) {
      return pbase;
    } else {
      return ("crate::" + xarFmtModPath(tmod, "rust", kw) + "::" + pbase);
    }
  } else {
    return pbase;
  }
}

/** Rendered trait name without module scope (falls back to raw spelling for external traits). */
export function xarTraitPascal(traw: unknown, stbl: unknown, kw: unknown): string {
  const tlow = stringDowncase(traw);
  const hit = ((stbl === null) ? null : (stbl.get(("__trait_pascal_" + tlow)) ?? null));
  return xarFixIdentHead(((hit === null) ? xarPascalLoop(traw, 0n, al_len(traw), true, null) : hit), kw);
}

/**
 * First pre-scan pass registering inline modules, exports, defs, `struct`/`data` headers, type
 * parameters, and ADT variants.
 */
export function xarPrescanTypeHdrsLoop(forms: unknown, stbl: unknown, cases: unknown, modPfx: unknown): unknown {
  if ((!pairp(forms))) {
    return stbl;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarPrescanTypeHdrsLoop(rem, stbl, cases, modPfx);
    } else {
      const hn = al_str(head(f));
      if ((al_equal(hn, "module") && pairp(tail(f)) && symbolp(head(tail(f))))) {
        const mpfx = stringDowncase(al_str(head(tail(f))));
        const mroot = head(xarSplitDotLoop(mpfx, 0n, al_len(mpfx), 0n, null));
        const s0 = mapPut(mapPut(stbl, ("__inline_mod_" + mpfx), true), ("__inline_mod_root_" + mroot), true);
        const s1 = xarPrescanTypeHdrsLoop(tail(tail(f)), s0, cases, mpfx);
        const s2 = xarPrescanExpandTraitExps(s1, mpfx);
        return xarPrescanTypeHdrsLoop(rem, s2, cases, modPfx);
      } else if ((al_equal(hn, "export") && (!(modPfx === null)))) {
        return xarPrescanTypeHdrsLoop(rem, xarPrescanModExps(tail(f), stbl, modPfx), cases, modPfx);
      } else if (al_truthy(xarTraitFormP(f))) {
        return xarPrescanTypeHdrsLoop(rem, xarPrescanTrait(f, stbl, cases, modPfx), cases, modPfx);
      } else if (al_truthy(xarImplFormP(f))) {
        return xarPrescanTypeHdrsLoop(rem, mapPut(stbl, "__has_traits", true), cases, modPfx);
      } else if (((al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-")) &&
        pairp(tail(f)) &&
        al_truthy(xarFnHdrP(head(tail(f)))))) {
        const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
        const low = stringDowncase(fraw);
        const dkey = ((modPfx === null) ? low : (modPfx + "/" + low));
        return xarPrescanTypeHdrsLoop(rem, mapPut(xarModPutDef(stbl, modPfx, low), ("__def_name_" + dkey), true), cases, modPfx);
      } else if ((al_equal(hn, "type") &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        al_truthy(xarCoreMTypeHdrP(head(tail(f)))))) {
        const [_tsym, traw, tps] = xarSplitTypeHdr(head(tail(f)));
        const tlow = stringDowncase(traw);
        const tpbase = xarPascalBaseFor(traw, cases);
        const key = ((modPfx === null) ? tlow : (modPfx + "/" + tlow));
        const st00 = mapPut(mapPut(mapPut(stbl, ("__type_" + key), true), ("__pascal_" + key), tpbase), "__has_type_alias", true);
        const st0a = mapPut(st00, (((modPfx === null) ? "__top_type_" : "__mod_type_") + key), true);
        const st0 = ((tps === null) ? mapPut(st0a, ("__type_target_" + key), head(tail(tail(f)))) : st0a);
        const st1 = ((tps === null) ? st0 : mapPut(st0, ("__type_tparams_" + key), tps));
        const st2 = xarModPutDef(st1, modPfx, tlow);
        return xarPrescanTypeHdrsLoop(rem, st2, cases, modPfx);
      } else if (al_truthy(xarT21aNewtypeFormP(f))) {
        return xarPrescanTypeHdrsLoop(rem, xarT21aPrescanNewtype(f, stbl, cases, modPfx), cases, modPfx);
      } else if ((al_truthy(xarStrEq2(hn, "defstruct", "struct")) &&
        pairp(tail(f)) &&
        al_truthy(xarCoreMTypeHdrP(head(tail(f)))))) {
        const [_ssym, sname, tps] = xarSplitTypeHdr(head(tail(f)));
        const slow = stringDowncase(sname);
        const pbase = xarPascalBaseFor(sname, cases);
        const key = ((modPfx === null) ? slow : (modPfx + "/" + slow));
        const st00 = mapPut(mapPut(mapPut(stbl, ("__type_" + key), true), ("__is_struct_" + key), true), ("__pascal_" + key), pbase);
        const st0 = mapPut(st00, (((modPfx === null) ? "__top_type_" : "__mod_type_") + key), true);
        const st1 = ((tps === null) ? st0 : xarAddTparamsMap(tps, mapPut(st0, ("__type_tparams_" + key), tps)));
        const st2 = xarModPutDef(xarModPutDef(xarModPutDef(st1, modPfx, slow), modPfx, ("make-" + slow)), modPfx, (slow + "-p"));
        return xarPrescanTypeHdrsLoop(rem, st2, cases, modPfx);
      } else if ((al_equal(hn, "data") && pairp(tail(f)) && al_truthy(xarCoreMTypeHdrP(head(tail(f)))))) {
        const [_tsym, traw, tps] = xarSplitTypeHdr(head(tail(f)));
        const tlow = stringDowncase(traw);
        const tpbase = xarPascalBaseFor(traw, cases);
        const dtag = xarDataPickDtag(tail(tail(f)));
        const vraws = xarDataVarRaws(tail(tail(f)), null);
        const key = ((modPfx === null) ? tlow : (modPfx + "/" + tlow));
        const st00 = mapPut(mapPut(mapPut(mapPut(stbl, ("__type_" + key), true), ("__adt_dtag_" + key), dtag), ("__adt_vraws_" + key), vraws), ("__pascal_" + key), tpbase);
        const st0 = mapPut(st00, (((modPfx === null) ? "__top_type_" : "__mod_type_") + key), true);
        const st1 = ((tps === null) ? st0 : xarAddTparamsMap(tps, mapPut(st0, ("__type_tparams_" + key), tps)));
        const st2 = xarModPutDef(xarModPutDef(st1, modPfx, tlow), modPfx, (tlow + "-p"));
        const md0 = ((modPfx === null) ? new Map() : al_map_get_or(st2, ("__mod_defs_" + modPfx), new Map()));
        const md1 = xarModAddDataVarDefs(md0, tail(tail(f)));
        const st3 = ((modPfx === null) ? st2 : mapPut(st2, ("__mod_defs_" + modPfx), md1));
        const st4 = xarPrescanDataVariants(tlow, tail(tail(f)), st3, cases, modPfx);
        return xarPrescanTypeHdrsLoop(rem, mapPut(st4, "__has_adt", true), cases, modPfx);
      } else {
        return xarPrescanTypeHdrsLoop(rem, stbl, cases, modPfx);
      }
    }
  }
}

/** Create a module-resolution context map seeded with the current inline module name (if any). */
export function xarModCtxEmpty(curmod: unknown): unknown {
  if ((curmod === null)) {
    return new Map();
  } else {
    return mapPut(new Map(), "__curmod", curmod);
  }
}

/**
 * Bind explicitly listed `:only` imported symbols to their source module in a pre-scan module
 * context.
 */
export function xarModCtxAddOnly(ctx: unknown, tm: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return ctx;
  } else if (pairp(xs)) {
    return xarModCtxAddOnly(mapPut(ctx, ("__uq_" + stringDowncase(al_str(head(xs)))), tm), tm, tail(xs));
  } else {
    return ctx;
  }
}

/** Bind all exported or defined symbols of an imported inline module into a pre-scan module context. */
export function xarModCtxAddAllMod(ctx: unknown, tm: unknown, mdefs: unknown): unknown {
  if ((mdefs === null)) {
    return ctx;
  } else {
    return xarModCtxAddOnlyKeys(ctx, tm, mapKeys(mdefs));
  }
}

/**
 * Tail-recursively register a list of lowercased member keys as unqualified imports from a target
 * module.
 */
export function xarModCtxAddOnlyKeys(ctx: unknown, tm: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ctx;
  } else {
    return xarModCtxAddOnlyKeys(mapPut(ctx, ("__uq_" + head(ks)), tm), tm, tail(ks));
  }
}

/**
 * Update a pre-scan module context with an `(import ...)` form's alias (`:as`), `:only` filter, or
 * whole-module exports.
 */
export function xarModCtxApplyImport(ctx: unknown, f: unknown, stbl: unknown): unknown {
  if ((!(pairp(tail(f)) && symbolp(head(tail(f)))))) {
    return ctx;
  } else {
    const tm = stringDowncase(al_str(head(tail(f))));
    const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(tail(f)), null, null, null, null);
    const apfx = (al_truthy(hasAl) ? stringDowncase(al_str(alias)) : tm);
    const c1 = mapPut(ctx, ("__al_" + apfx), tm);
    if (al_truthy(hasAl)) {
      return c1;
    } else if ((al_truthy(hasOn) && al_truthy(xarProperListP(onlys)))) {
      return xarModCtxAddOnly(c1, tm, onlys);
    } else {
      const exps = ((stbl === null) ? null : (stbl.get(("__mod_exps_" + tm)) ?? null));
      if ((!(exps === null))) {
        return xarModCtxAddAllMod(c1, tm, exps);
      } else {
        return xarModCtxAddAllMod(c1, tm, ((stbl === null) ? null : (stbl.get(("__mod_defs_" + tm)) ?? null)));
      }
    }
  }
}

/**
 * Second pre-scan pass resolving `struct` field lists (now that all type headers are known) and
 * registering struct accessors.
 */
export function xarPrescanTypeFieldsLoop(forms: unknown, stbl: unknown, modCtx: unknown, modPfx: unknown): unknown {
  if ((!pairp(forms))) {
    return stbl;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarPrescanTypeFieldsLoop(rem, stbl, modCtx, modPfx);
    } else {
      const hn = al_str(head(f));
      if ((al_equal(hn, "module") && pairp(tail(f)) && symbolp(head(tail(f))))) {
        const mpfx = stringDowncase(al_str(head(tail(f))));
        const s1 = xarPrescanTypeFieldsLoop(tail(tail(f)), stbl, xarModCtxEmpty(mpfx), mpfx);
        return xarPrescanTypeFieldsLoop(rem, s1, modCtx, modPfx);
      } else if (al_equal(hn, "import")) {
        return xarPrescanTypeFieldsLoop(rem, stbl, xarModCtxApplyImport(modCtx, f, stbl), modPfx);
      } else if (al_truthy(xarImplFormP(f))) {
        return xarPrescanTypeFieldsLoop(rem, xarPrescanImplCtx(f, stbl, modCtx, modPfx), modCtx, modPfx);
      } else if ((al_truthy(xarStrEq2(hn, "defstruct", "struct")) &&
        pairp(tail(f)) &&
        al_truthy(xarCoreMTypeHdrP(head(tail(f)))))) {
        const [_ssym, sname, tps] = xarSplitTypeHdr(head(tail(f)));
        const slow = stringDowncase(sname);
        const tpset = xarTparamStrsToSet(xarValueTparams(tps), new Map());
        const stblTp = xarStblWithHdrParams(stbl, tpset, tps);
        const fields = xarStructFieldsCtx(f, stblTp, tpset, modCtx);
        const fnames = xarFieldNamesLoop(fields, null);
        const ftys = xarFieldTysLoop(fields, tpset, null);
        const st0 = (
          (modPfx === null)
            ? mapPut(mapPut(mapPut(stbl, sname, fnames), slow, fnames), ("__ftys_" + slow), ftys)
            : (() => {
              const qlow = (modPfx + "/" + slow);
              const md0 = al_map_get_or(stbl, ("__mod_defs_" + modPfx), new Map());
              return mapPut(mapPut(mapPut(mapPut(stbl, (modPfx + "/" + sname), fnames), qlow, fnames), ("__ftys_" + qlow), ftys), ("__mod_defs_" + modPfx), xarModAddStructDefNames(md0, slow, fnames));
            })()
        );
        return xarPrescanTypeFieldsLoop(rem, st0, modCtx, modPfx);
      } else {
        return xarPrescanTypeFieldsLoop(rem, stbl, modCtx, modPfx);
      }
    }
  }
}

/**
 * Extract refinement predicate expressions from typed function parameters so effect pre-scanning
 * inspects them too.
 */
export function xarPrescanParamPreds(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if (pairp(ps)) {
    const [_sym, _ht, _ty, hp, pred] = xarSplitTypedParam(head(ps));
    return xarPrescanParamPreds(tail(ps), (al_truthy(hp) ? cons(pred, acc) : acc));
  } else {
    return reverse(acc);
  }
}

/**
 * Third pre-scan pass counting functions, types, effectful definitions, and effectful primitives
 * across top-level and module bodies.
 */
export function xarPrescanTopLoopMod(forms: unknown, df: unknown, st: unknown, ef: unknown, sx: unknown, jt: unknown, sp: unknown, pm: unknown, io: unknown, stbl: unknown, cases: unknown, modCtx: unknown, modPfx: unknown): unknown {
  if ((!pairp(forms))) {
    return [df, st, ef, sx, jt, sp, pm, stbl, io];
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!pairp(f))) {
      return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx);
    } else {
      const hd = head(f);
      if ((!symbolp(hd))) {
        const [nsx, njt, nsp, npm, nio] = xarPrescanExprLoop([f], sx, jt, sp, pm, io);
        return xarPrescanTopLoopMod(rem, df, st, ef, nsx, njt, nsp, npm, nio, stbl, cases, modCtx, modPfx);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "module") && pairp(tail(f)) && symbolp(head(tail(f))))) {
          const mpfx = stringDowncase(al_str(head(tail(f))));
          const mres = xarPrescanTopLoopMod(tail(tail(f)), df, st, ef, sx, jt, sp, pm, io, stbl, cases, xarModCtxEmpty(mpfx), mpfx);
          return xarCoreMPrescanResume(rem, mres, cases, modCtx, modPfx);
        } else if (al_equal(hn, "import")) {
          return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, xarModCtxApplyImport(modCtx, f, stbl), modPfx);
        } else if (al_equal(hn, "export")) {
          return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx);
        } else if (al_truthy(xarTraitFormP(f))) {
          return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx);
        } else if (al_truthy(xarImplFormP(f))) {
          const [traw, _ty] = xarImplHdr(f);
          const tkey = xarResolveTraitKeyCtx(traw, modCtx, stbl);
          const mres = xarPrescanTopLoopMod(xarImplRenamedMembersIn(f, tkey, modPfx), df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx);
          return xarCoreMPrescanResume(rem, mres, cases, modCtx, modPfx);
        } else if ((al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-"))) {
          const tps0 = (
            (pairp(tail(f)) && al_truthy(xarFnHdrP(head(tail(f)))))
              ? (() => {
                const [_fs, _fr, ts] = xarSplitFnHdr(head(tail(f)));
                return ts;
              })()
              : null
          );
          const [tps, evars] = xarPartitionTparams(tps0);
          const tpset = ((tps === null) ? null : xarTparamStrsToSet(tps, new Map()));
          const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
          const rest = ((pairp(tail(f)) && pairp(tail(tail(f)))) ? tail(tail(tail(f))) : null);
          const ppreds = (
            (pairp(tail(f)) && pairp(tail(tail(f))))
              ? xarPrescanParamPreds(head(tail(tail(f))), null)
              : null
          );
          const [hr, rty, hc, cs, reqs, ens, decs, body] = xarSplitDefunPartsEv(rest, evset);
          const [_rbase, hrp, rpred] = (al_truthy(hr) ? xarSplitRetRefinementTp(rty, stbl, tpset, modCtx) : [null, null, null]);
          const e0 = xarPushListRev(ppreds, xarPushListRev(reqs, xarPushListRev(ens, xarPushListRev(decs, xarPushListRev(body, null)))));
          const allE = (al_truthy(hrp) ? cons(rpred, e0) : e0);
          const isEff = (al_truthy(hc) ? al_bool((!al_truthy(xarCapSpecPureP(cs)))) : null);
          const [nsx, njt, nsp, npm, nio] = xarPrescanExprLoop(allE, sx, jt, sp, pm, io);
          return xarPrescanTopLoopMod(rem, al_wrap((df + 1n)), st, (al_truthy(isEff) ? al_wrap((ef + 1n)) : ef), nsx, njt, nsp, npm, nio, xarT15RegisterRecordReturn(f, rty, stbl), cases, modCtx, modPfx);
        } else if ((al_equal(hn, "type") && pairp(tail(f)) && pairp(tail(tail(f))))) {
          return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx);
        } else if ((al_equal(hn, "defstruct") || al_equal(hn, "struct") || al_equal(hn, "data"))) {
          if ((pairp(tail(f)) && al_truthy(xarCoreMTypeHdrP(head(tail(f)))))) {
            return xarPrescanTopLoopMod(rem, df, al_wrap((st + 1n)), ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx);
          } else {
            return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx);
          }
        } else {
          const [nsx, njt, nsp, npm, nio] = xarPrescanExprLoop([f], sx, jt, sp, pm, io);
          return xarPrescanTopLoopMod(rem, df, st, ef, nsx, njt, nsp, npm, nio, stbl, cases, modCtx, modPfx);
        }
      }
    }
  }
}

/**
 * Continue the top-level pre-scan over REM from the counters and symbol table a nested module or
 * impl-body pre-scan returned as #(df st ef sx jt sp pm stbl io).
 */
// local
function xarCoreMPrescanResume(rem: unknown, mres: unknown, cases: unknown, modCtx: unknown, modPfx: unknown): unknown {
  return xarPrescanTopLoopMod(rem, al_at(mres, 0n), al_at(mres, 1n), al_at(mres, 2n), al_at(mres, 3n), al_at(mres, 4n), al_at(mres, 5n), al_at(mres, 6n), al_at(mres, 8n), al_at(mres, 7n), cases, modCtx, modPfx);
}

/**
 * Record every variadic `&rest` function as `__varfn_<key>` -> fixed leading parameter count, so a
 * target without variadics (Rust) can pack a call's trailing arguments into the single tail argument
 * its rendered parameter list declares.
 */
export function xarPrescanVarfnsLoop(forms: unknown, stbl: unknown, modPfx: unknown): unknown {
  if ((!pairp(forms))) {
    return stbl;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarPrescanVarfnsLoop(rem, stbl, modPfx);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      const flen = xarProperListLen(f);
      if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        return xarPrescanVarfnsLoop(rem, xarPrescanVarfnsLoop(tail(tail(f)), stbl, stringDowncase(al_str(head(tail(f))))), modPfx);
      } else if (((flen >= 3n) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xarFnHdrP(head(tail(f)))))) {
        const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
        const k = xarFnFixedArity(head(tail(tail(f))), null, 0n);
        const low = stringDowncase(fraw);
        const key = ((modPfx === null) ? low : (modPfx + "/" + low));
        return xarPrescanVarfnsLoop(rem, ((k >= 0n) ? mapPut(stbl, ("__varfn_" + key), k) : stbl), modPfx);
      } else {
        return xarPrescanVarfnsLoop(rem, stbl, modPfx);
      }
    }
  }
}

/**
 * Fixed leading parameter count of a `(lambda (... &rest tail) ...)` form, or -1 when the
 * expression is not a variadic lambda, so a target without variadic closures can pack its tail.
 */
export function xarLambdaRestK(e: unknown): unknown {
  if ((pairp(e) &&
    symbolp(head(e)) &&
    (!(head(e) === null)) &&
    al_equal(stringDowncase(al_str(head(e))), "lambda") &&
    pairp(tail(e)) &&
    pairp(head(tail(e))))) {
    return xarFnFixedArity(head(tail(e)), null, 0n);
  } else {
    return -1n;
  }
}

/**
 * Record one local binder in the `__lamvar_` table, poisoning the entry to -1 as soon as the same
 * name is bound twice with different shapes so no call site is ever packed on a guess.
 */
export function xarPrescanLamvarsPut(stbl: unknown, nm: unknown, k: unknown): unknown {
  const key = ("__lamvar_" + stringDowncase(nm));
  const prev = (stbl.get(key) ?? null);
  if ((prev === null)) {
    return mapPut(stbl, key, k);
  } else if ((prev === k)) {
    return stbl;
  } else {
    return mapPut(stbl, key, -1n);
  }
}

/**
 * Record every `let`/`let*`/`bind` binder, mapping a name bound to a variadic `&rest` lambda to its
 * fixed arity and poisoning every other binder of that name.
 */
export function xarPrescanLamvarsBinds(bs: unknown, stbl: unknown): unknown {
  if ((!pairp(bs))) {
    return stbl;
  } else {
    const b = head(bs);
    const s1 = ((pairp(b) && symbolp(head(b)) && (!(head(b) === null)) && pairp(tail(b))) ? xarPrescanLamvarsPut(stbl, al_str(head(b)), xarLambdaRestK(head(tail(b)))) : ((symbolp(b) && (!(b === null))) ? xarPrescanLamvarsPut(stbl, al_str(b), -1n) : stbl));
    return xarPrescanLamvarsBinds(tail(bs), s1);
  }
}

/**
 * Poison every function or lambda parameter name, since a parameter holding a closure carries no
 * statically known rest arity.
 */
export function xarPrescanLamvarsParams(ps: unknown, stbl: unknown): unknown {
  if ((!pairp(ps))) {
    if ((symbolp(ps) && (!(ps === null)))) {
      return xarPrescanLamvarsPut(stbl, al_str(ps), -1n);
    } else {
      return stbl;
    }
  } else {
    const p = head(ps);
    const nm = ((symbolp(p) && (!(p === null))) ? al_str(p) : ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? al_str(head(p)) : null));
    const s1 = ((nm === null) ? stbl : xarPrescanLamvarsPut(stbl, nm, -1n));
    return xarPrescanLamvarsParams(tail(ps), s1);
  }
}

/**
 * Push a form's children onto the pre-scan work list, skipping the improper lists the typed
 * append rejects (quoted dotted pairs reach this walk as ordinary data).
 */
export function xarPrescanLamvarsPush(xs: unknown, rem: unknown): unknown {
  if (al_truthy(xarProperListP(xs))) {
    return xarAppendFast(xs, rem);
  } else {
    return rem;
  }
}

/**
 * Walk every form recording which local names always hold a variadic `&rest` lambda, so Rust, C++20
 * and Erlang can pack the trailing arguments of a `funcall` on such a name into the single list or
 * vector parameter their rendered closure signature declares.
 */
export function xarPrescanLamvarsLoop(stk: unknown, stbl: unknown): unknown {
  if ((!pairp(stk))) {
    return stbl;
  } else {
    const f = head(stk);
    const rem = tail(stk);
    if ((!pairp(f))) {
      return xarPrescanLamvarsLoop(rem, stbl);
    } else if ((!(symbolp(head(f)) && (!(head(f) === null))))) {
      return xarPrescanLamvarsLoop(xarPrescanLamvarsPush(f, rem), stbl);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if ((pairp(tail(f)) &&
        (al_equal(hn, "let") ||
          al_equal(hn, "let*") ||
          al_equal(hn, "par-let") ||
          al_equal(hn, "bind") ||
          al_equal(hn, "mv-let")))) {
        return xarPrescanLamvarsLoop(xarPrescanLamvarsPush(tail(tail(f)), rem), xarPrescanLamvarsBinds(head(tail(f)), stbl));
      } else if ((al_equal(hn, "lambda") && pairp(tail(f)))) {
        return xarPrescanLamvarsLoop(xarPrescanLamvarsPush(tail(tail(f)), rem), xarPrescanLamvarsParams(head(tail(f)), stbl));
      } else if ((pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defmacro")))) {
        return xarPrescanLamvarsLoop(xarPrescanLamvarsPush(tail(tail(tail(f))), rem), xarPrescanLamvarsParams(head(tail(tail(f))), stbl));
      } else if (al_truthy(xarStrEq2(hn, "quote", "quasiquote"))) {
        return xarPrescanLamvarsLoop(rem, stbl);
      } else {
        return xarPrescanLamvarsLoop(xarPrescanLamvarsPush(tail(f), rem), stbl);
      }
    }
  }
}

/**
 * Fixed leading parameter count of the variadic `&rest` lambda a `funcall` targets, whether written
 * inline or named by a local binding the pre-scan proved always holds one; -1 when neither applies.
 */
export function xarLamvarCallK(callee: unknown, stbl: unknown): unknown {
  const k = xarLambdaRestK(callee);
  if ((k >= 0n)) {
    return k;
  } else if (((stbl === null) || (callee === null) || (!symbolp(callee)))) {
    return -1n;
  } else {
    const hit = (stbl.get(("__lamvar_" + stringDowncase(al_str(callee)))) ?? null);
    if ((hit === null)) {
      return -1n;
    } else {
      return hit;
    }
  }
}

/** Push every element of a form onto the length-indexed-vector scan worklist paired with its active type-param set. */
export function xarSizedVecPush(f: unknown, tpset: unknown, stk: unknown): unknown {
  if ((!pairp(f))) {
    return stk;
  } else {
    return xarSizedVecPush(tail(f), tpset, cons(cons(head(f), tpset), stk));
  }
}

/**
 * Extract the enclosing declaration's value type-parameter set when a form introduces a generic header,
 * so `(vec a 4)` inside `(def (f a) ...)` / `(struct (S a) ...)` / `(data (D a) ...)` / `(type (T a) ...)`
 * is recognized as a length-indexed vector and emits Python's `from typing import Annotated`.
 */
export function xarSizedVecChildTpset(f: unknown, curTpset: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
    const hn = stringDowncase(al_str(head(f)));
    if ((al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local"))) {
      if (al_truthy(xarFnHdrP(head(tail(f))))) {
        const [_fs, _fr, tps] = xarSplitFnHdr(head(tail(f)));
        const vtps = xarValueTparams(tps);
        if ((vtps === null)) {
          return curTpset;
        } else {
          return xarTparamStrsToSet(vtps, ((curTpset === null) ? new Map() : curTpset));
        }
      } else {
        return curTpset;
      }
    } else if ((al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type"))) {
      if (pairp(head(tail(f)))) {
        const [_ts, _tr, tps] = xarSplitTypeHdr(head(tail(f)));
        const vtps = xarValueTparams(tps);
        if ((vtps === null)) {
          return curTpset;
        } else {
          return xarTparamStrsToSet(vtps, ((curTpset === null) ? new Map() : curTpset));
        }
      } else {
        return curTpset;
      }
    } else {
      return curTpset;
    }
  } else {
    return curTpset;
  }
}

/**
 * Recognize a length-indexed vector annotation (`(vec T N)`, `(pvec T N)`, `(f64-vec N)`, ...), using
 * the element type (under the active generic `tpset`) to reject value forms such as `(vec 1 2)`.
 */
export function xarSizedVecFormP(f: unknown, stbl: unknown, tpset: unknown): unknown {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            (!(head(f) === null))
              ? (
                (!(al_eq(head(f), true)))
                  ? (
                    al_truthy(xarProperListP(f))
                      ? (() => {
                        const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(f))));
                        const args = tail(f);
                        if (al_truthy(xarPrimVecHeadP(hn))) {
                          return (
                            al_bool((xarPrimVecLen(args) >= 0n)) ||
                            al_bool((al_len(xarT12PrimVecLenSym(args, stbl, tpset)) > 0n))
                          );
                        } else if ((al_equal(hn, "vec") || al_equal(hn, "pvec"))) {
                          return (
                            ((xarVecTailLen(args) >= 0n) || (al_len(xarT12VecTailLenSym(args, stbl, tpset)) > 0n))
                              ? xarIsTypeExprCtxP(head(args), stbl, ((tpset === null) ? new Map() : tpset), null)
                              : null
                          );
                        } else {
                          return null;
                        }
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
 * Flag programs that annotate a length-indexed vector anywhere, so the Python view imports
 * `Annotated` exactly when its `Annotated[list[T], N]` annotations need the name.
 */
export function xarPrescanSizedVecLoop(stk: unknown, stbl: unknown): unknown {
  if ((!pairp(stk))) {
    return stbl;
  } else {
    const it = head(stk);
    const f = head(it);
    const tpset = tail(it);
    const rem = tail(stk);
    if ((!pairp(f))) {
      return xarPrescanSizedVecLoop(rem, stbl);
    } else if (al_truthy(xarSizedVecFormP(f, stbl, tpset))) {
      return mapPut(stbl, "__has_sized_vec", true);
    } else {
      return xarPrescanSizedVecLoop(xarSizedVecPush(f, xarSizedVecChildTpset(f, tpset), rem), stbl);
    }
  }
}

/**
 * Run the four-phase pre-scan (type headers, struct fields, variadic functions, effect/def counts)
 * and return the summary stats vector.
 */
export function xarPrescanTopLoop(forms: unknown, df: unknown, st: unknown, ef: unknown, sx: unknown, jt: unknown, sp: unknown, pm: unknown, io: unknown, stbl: unknown, cases: unknown): unknown {
  const s1 = xarPrescanTypeHdrsLoop(forms, stbl, cases, null);
  const s1b = (s1.has("__has_adt") ? s1 : mapPut(s1, "__no_adt", true));
  const s2 = xarPrescanTypeFieldsLoop(forms, s1b, new Map(), null);
  const s3 = xarPrescanVarfnsLoop(forms, s2, null);
  const s4 = xarPrescanLamvarsLoop(forms, s3);
  const s5 = xarPrescanSizedVecLoop([cons(forms, null)], s4);
  const s6 = xarT12PrescanFlags(forms, s5);
  return xarPrescanTopLoopMod(forms, df, st, ef, sx, jt, sp, pm, io, s6, cases, new Map(), null);
}

/** Pre-scan parsed forms using a pre-extracted raw-source declaration casing table. */
export function xarPrescanWithCases(forms: unknown, cases: unknown): unknown {
  return xarPrescanTopLoop(forms, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, new Map(), cases);
}

/** Pre-scan parsed forms with an empty casing table when original source text is unavailable. */
export function xarPrescan(forms: unknown): unknown {
  return xarPrescanWithCases(forms, new Map());
}

/**
 * Format non-zero effect counts (`sys-exec`, `xa-jit-call`, `spawn`, `pmap`, `io`) into a
 * comma-separated banner summary.
 */
export function xarFormatEffects(stats: readonly unknown[]): unknown {
  const sx = al_at(stats, 3n);
  const jt = al_at(stats, 4n);
  const sp = al_at(stats, 5n);
  const pm = al_at(stats, 6n);
  const io = al_vec_get_or(stats, 8n, 0n);
  const p5 = ((io > 0n) ? [("io=" + al_str(io))] : null);
  const p4 = ((pm > 0n) ? cons(("pmap=" + al_str(pm)), p5) : p5);
  const p3 = ((sp > 0n) ? cons(("spawn=" + al_str(sp)), p4) : p4);
  const p2 = ((jt > 0n) ? cons(("xa-jit-call=" + al_str(jt)), p3) : p3);
  const p1 = ((sx > 0n) ? cons(("sys-exec=" + al_str(sx)), p2) : p2);
  if ((p1 === null)) {
    return null;
  } else {
    return stringJoin(p1, ", ");
  }
}

/** Emit deduplicated `T = TypeVar("T")` declarations for all generic TypeVar names used in a Python rendering. */
export function xarRenderPyTvarNames(vs: XarStrlist, acc: XarStrlist): string {
  if ((vs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const tv = head(vs);
    return xarRenderPyTvarNames(tail(vs), cons((tv + " = TypeVar(\"" + tv + "\")\n"), acc));
  }
}

/**
 * Emit the target-language file header banner (summary stats, effects, JS BigInt note, and Python
 * dataclass/typing imports).
 */
export function xarRenderBanner(stats: unknown, lang: unknown): unknown {
  const df = al_at(stats, 0n);
  const st = al_at(stats, 1n);
  const ef = al_at(stats, 2n);
  const stbl = al_at(stats, 7n);
  const hasGen = (al_bool((!(stbl === null))) && al_bool(stbl.has("__has_generics")));
  const cmt = (al_equal(lang, "py") ? "# " : "// ");
  const lname = (al_equal(lang, "py") ? "python" : lang);
  const head_2 = (cmt + "[Alien pure view (" + lname + ") | " + al_str(df) + " fns, " + al_str(st) + " structs | " + al_str(ef) + " effectful]\n");
  const eff = xarFormatEffects(stats);
  const effLine = ((eff === null) ? "" : (cmt + "effects: " + eff + "\n"));
  const intLine = (
    (al_equal(lang, "js") || al_equal(lang, "ts"))
      ? (cmt + "integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;\n" + cmt + "mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.\n")
      : ""
  );
  const pyDc = (
    (al_equal(lang, "py") && (st > 0n))
      ? "from __future__ import annotations\nfrom dataclasses import dataclass\n"
      : ""
  );
  const pyGen = (
    (al_equal(lang, "py") && al_truthy(hasGen))
      ? (() => {
        const atv = (stbl.get("__all_tvar_names") ?? null);
        const vs = ((atv === null) ? null : mapKeys(atv));
        return (((st > 0n) ? "" : "from __future__ import annotations\n") + "from typing import Generic, TypeVar\n" + xarRenderPyTvarNames(vs, null));
      })()
      : ""
  );
  const pyAnn = (
    (al_equal(lang, "py") &&
      (!(stbl === null)) &&
      (stbl.has("__has_sized_vec") || stbl.has("__has_refine")))
      ? ((((st > 0n) || al_truthy(hasGen)) ? "" : "from __future__ import annotations\n") + "from typing import Annotated\n")
      : ""
  );
  const pyLit = (
    (al_equal(lang, "py") && (!(stbl === null)) && stbl.has("__has_sym_lit"))
      ? ((
        ((st > 0n) || al_truthy(hasGen) || (al_len(pyAnn) > 0n))
          ? ""
          : "from __future__ import annotations\n"
      ) + "from typing import Literal\n")
      : ""
  );
  const pyTr = (
    (al_equal(lang, "py") && (!(stbl === null)) && stbl.has("__has_trait_decl"))
      ? ((
        ((st > 0n) || al_truthy(hasGen) || (al_len(pyAnn) > 0n) || (al_len(pyLit) > 0n))
          ? ""
          : "from __future__ import annotations\n"
      ) + "from typing import Protocol\n")
      : ""
  );
  const pyNt = (
    (al_equal(lang, "py") && (!(stbl === null)) && stbl.has("__has_newtype"))
      ? ((
        ((st > 0n) ||
          al_truthy(hasGen) ||
          (al_len(pyAnn) > 0n) ||
          (al_len(pyLit) > 0n) ||
          (al_len(pyTr) > 0n))
          ? ""
          : "from __future__ import annotations\n"
      ) + "from typing import Any, NewType\n")
      : ""
  );
  return (head_2 + effLine + intLine + pyDc + pyGen + pyAnn + pyLit + pyTr + pyNt);
}

