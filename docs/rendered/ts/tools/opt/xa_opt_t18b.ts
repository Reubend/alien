// [Alien pure view (ts) | 17 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Classify effect arguments without mistaking !vec-style target types for effects. */
export function xaoT18bEffTokenP(x: unknown): boolean {
  return (
    (symbolp(x) && al_equal(stringDowncase(al_str(x)), "!pure"))
      ? true
      : al_or(xaoValidCapSymP(x), () => xaoEparamSymP(x))
  );
}

/** Recognize a non-empty grouped effect specification without treating a type application as an effect. */
export function xaoT18bEffArgP(x: unknown): boolean {
  return al_or(xaoT18bEffTokenP(x), () => (pairp(x) ? xaoProperListAllP(x, xaoT18bEffTokenP) : null));
}

/** Check a trailing effect argument list once type positions have ended. */
export function xaoT18bEffTailP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if (((head(xs) === null) || al_truthy(xaoT18bEffArgP(head(xs))))) {
    return xaoT18bEffTailP(tail(xs));
  } else {
    return null;
  }
}

/** Check the type sequence and optional effect tail of a trait constraint or impl application. */
export function xaoT18bTraitArgsOkP(xs: unknown, validType: unknown, haveType: boolean): boolean {
  if ((xs === null)) {
    return haveType;
  } else if ((!pairp(xs))) {
    return null;
  } else if (((head(xs) === null) || al_truthy(xaoT18bEffArgP(head(xs))))) {
    return (al_truthy(haveType) ? xaoT18bEffTailP(xs) : null);
  } else if (al_truthy(validType(head(xs)))) {
    return xaoT18bTraitArgsOkP(tail(xs), validType, true);
  } else {
    return null;
  }
}

/** Check trait header entries without widening associated-type bounds to accept effect parameters. */
export function xaoT18bTraitParamsOkP(xs: unknown, seen: XaoStrSet, haveType: boolean): boolean {
  if ((xs === null)) {
    return haveType;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const x = head(xs);
    const isType = xaoT15TvarP(x);
    const name = (symbolp(x) ? stringDowncase(al_str(x)) : "");
    return (
      al_truthy((al_truthy(isType) ? isType : xaoEparamSymP(x)))
        ? (
          (!(al_equal(name, "!unique")))
            ? (
              (!seen.has(name))
                ? xaoT18bTraitParamsOkP(tail(xs), mapPut(seen, name, true), (al_truthy(haveType) ? haveType : isType))
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Record whether any top-level trait header entries represent an effect parameter or binding. */
export function xaoT18bHasEffectP(xs: unknown): boolean {
  return (
    pairp(xs)
      ? (
        (head(xs) === null)
          ? true
          : al_or(xaoT18bEffArgP(head(xs)), () => xaoT18bHasEffectP(tail(xs)))
      )
      : null
  );
}

/** Put effect-trait metadata beside operator-shadow information, under a non-user type name. */
// local
function xaoT18bTraitKey(name: unknown): string {
  const low = stringDowncase(al_str(name));
  const base = xaoT15NameTail(low, 0n, 0n);
  return stringToSymbol((al_sub(low, 0n, al_wrap((al_len(low) - al_len(base)))) + " xao:effect-trait:" + base));
}

/** Track local effect traits so impls that omit their pure bindings also pass through untouched. */
export function xaoT18bShadowTrait(f: unknown, acc: XaoUniqShadowSet): XaoUniqShadowSet {
  const hdr = head(tail(f));
  if ((pairp(hdr) && al_truthy(xaoT18bHasEffectP(tail(hdr))))) {
    return mapPut(acc, xaoT18bTraitKey(head(hdr)), sym("type"));
  } else {
    return acc;
  }
}

/** Preserve effect-aware impls as source forms without changing the existing optimizer for T15 impl members. */
export function xaoT18bPreserveImplP(f: unknown, shadow: XaoShadowSet): boolean {
  return (
    pairp(f)
      ? (
        al_eq(head(f), sym("impl"))
          ? (
            pairp(tail(f))
              ? (() => {
                const parameterized = xaoT15PimplShapeP(f);
                const hdr = (al_truthy(parameterized) ? nth(2n, f) : head(tail(f)));
                return (
                  pairp(hdr)
                    ? (
                      shadow.has(xaoT18bTraitKey(head(hdr)))
                        ? true
                        : al_or(
                          xaoT18bHasEffectP(tail(hdr)),
                          () => (
                            al_truthy(parameterized)
                              ? al_or(
                                xaoT18bHasEffectP(xaoT15HdrPre(head(tail(f)))),
                                () => xaoT18bEffectConstraintsP(xaoT15HdrWhere(head(tail(f))))
                              )
                              : null
                          )
                        )
                    )
                    : null
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Detect effect arguments supplied only in a parameterized impl's constraints. */
// local
function xaoT18bEffectConstraintsP(cs: unknown): boolean {
  return (
    pairp(cs)
      ? al_or(
        (
          pairp(head(cs))
            ? ((!(al_eq(head(head(cs)), sym("=")))) ? xaoT18bHasEffectP(tail(head(cs))) : null)
            : null
        ),
        () => xaoT18bEffectConstraintsP(tail(cs))
      )
      : null
  );
}

/** Validate a dyn associated binding and return its type payload for ordinary type validation. */
// local
function xaoT18bDynAssocP(x: unknown): boolean {
  return (
    al_truthy(xaoListLenEq(x, 3n))
      ? (
        al_eq(head(x), sym("="))
          ? (al_truthy(xaoListLenEq(head(tail(x)), 1n)) ? xaoT15CheadP(head(head(tail(x)))) : null)
          : null
      )
      : null
  );
}

/** Collect associated types from a dyn spec, rejecting misplaced effects and malformed bindings. */
// local
function xaoT18bDynPayload(xs: unknown, assocSeen: boolean, acc: readonly unknown[]): unknown {
  if ((xs === null)) {
    return acc;
  } else if ((!pairp(xs))) {
    return sym("bad");
  } else if (al_truthy(xaoT18bDynAssocP(head(xs)))) {
    return xaoT18bDynPayload(tail(xs), true, cons(nth(2n, head(xs)), acc));
  } else if (((!al_truthy(assocSeen)) && ((head(xs) === null) || al_truthy(xaoT18bEffArgP(head(xs)))))) {
    return xaoT18bDynPayload(tail(xs), null, acc);
  } else {
    return sym("bad");
  }
}

/** Validate a dyn type while keeping trait names and erased effects out of ordinary type argument traversal. */
export function xaoT18bDynTypes(args: unknown): unknown {
  if ((!(al_truthy(xaoListLenEq(args, 1n))))) {
    return sym("bad");
  } else {
    const spec = head(args);
    if (al_truthy(xaoT15CheadP(spec))) {
      return null;
    } else if ((pairp(spec) && al_truthy(xaoT15CheadP(head(spec))))) {
      return xaoT18bDynPayload(tail(spec), null, null);
    } else {
      return sym("bad");
    }
  }
}

/** Depth-bounded literal-get rewrite on the value operand of pack-dyn without traversing the static trait spec. */
export function xaoT18bLitgetPackD(e: unknown, shadow: unknown, intVars: unknown, impureFns: unknown, depth: bigint): unknown {
  if (al_truthy(xaoListLenEq(e, 3n))) {
    const out = xaoT15LgExprD(nth(2n, e), shadow, intVars, impureFns, depth);
    if ((tail(out) === 0n)) {
      return cons(e, 0n);
    } else {
      return cons([sym("pack-dyn"), head(tail(e)), head(out)], tail(out));
    }
  } else {
    return cons(e, 0n);
  }
}

/** Rewrite literal map accesses in the receiver without traversing the static trait specification. */
export function xaoT18bLitgetPack(e: unknown, shadow: unknown, intVars: unknown, impureFns: unknown): unknown {
  return xaoT18bLitgetPackD(e, shadow, intVars, impureFns, 0n);
}

/** Depth-bounded rewrite of only the value operand of pack-dyn: its trait spec is data, not an e-graph law node. */
export function xaoT18bOptPackD(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown, depth: bigint): unknown {
  if (al_truthy(xaoListLenEq(expr, 3n))) {
    const [value, _steps, ok, changed, _cert] = xaoOptimizeExprRecD(
  nth(2n, expr),
  laws,
  maxIters,
  nodeCap,
  impureFns,
  shadow,
  intVars,
  hasSetq,
  epset,
  depth
);
    return [(al_truthy(changed) ? [sym("pack-dyn"), head(tail(expr)), value] : expr), null, ok, changed, null];
  } else {
    return [expr, null, true, null, null];
  }
}

/** Rewrite only the value operand of pack-dyn: its trait spec is data, and the pack is not an e-graph law node. */
export function xaoT18bOptPack(expr: unknown, laws: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: unknown, epset: unknown): unknown {
  return xaoT18bOptPackD(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, 0n);
}

