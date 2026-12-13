// [Alien pure view (ts) | 125 fns, 0 structs | 2 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Pack a file index and a 1-based line into a source position. */
export function xaDwsSrc(file: unknown, line: unknown): unknown {
  return al_wrap((al_wrap((file * 16777216n)) + line));
}

/** Raw packed position of a plain fixnum `src` or an inlined `#(inl pos chain)` vector. */
export function xaDwsSrcPos(src: unknown): unknown {
  if (numberp(src)) {
    return src;
  } else if ((vecp(src) && al_eq(al_at(src, 0n), sym("inl")))) {
    return al_at(src, 1n);
  } else {
    return 0n;
  }
}

/** Outermost-to-innermost inline chain `((callee . call-pos) ...)` of `src`, or nil when not inlined. */
export function xaDwsSrcChain(src: unknown): unknown {
  if ((vecp(src) && al_eq(al_at(src, 0n), sym("inl")))) {
    return al_at(src, 2n);
  } else {
    return null;
  }
}

/** File index of a source position. */
export function xaDwsSrcFile(src: unknown): unknown {
  return (xaDwsSrcPos(src) >> 24n);
}

/** Line of a source position. */
export function xaDwsSrcLine(src: unknown): unknown {
  return (xaDwsSrcPos(src) & 16777215n);
}

/**
 * Wrap call-site `call-src` with `callee-name` and per-site `site-id` for AIR-H inlining; skips compiler-internal
 * wrapper names (`__*`) and returns nil when `-g` is off.
 */
export function xaDwsInlCtx(callSrc: unknown, calleeName: unknown, siteId: unknown): unknown {
  if ((callSrc === null)) {
    return null;
  } else if (((!stringp(calleeName)) ||
    al_truthy(xaDwPrefixP(calleeName, "__air_lam_")) ||
    al_truthy(xaDwPrefixP(calleeName, "__")))) {
    return callSrc;
  } else {
    return [sym("inl-site"), calleeName, callSrc, siteId];
  }
}

/** Merge a cloned callee instruction's `inst-src` with `call-src` (nil, plain pos, or `#(inl-site callee orig site)`). */
export function xaDwsInlMerge(instSrc: unknown, callSrc: unknown): unknown {
  if ((callSrc === null)) {
    return instSrc;
  } else if ((vecp(callSrc) && al_eq(al_at(callSrc, 0n), sym("inl-site")))) {
    const callee = al_at(callSrc, 1n);
    const orig = al_at(callSrc, 2n);
    const sid = ((al_len(callSrc) > 3n) ? al_at(callSrc, 3n) : 0n);
    const cpos = xaDwsSrcPos(orig);
    const outer = xaDwsSrcChain(orig);
    const ipos = ((instSrc === null) ? cpos : xaDwsSrcPos(instSrc));
    const __th_1 = ((instSrc === null) ? null : xaDwsSrcChain(instSrc));
    const __th_2 = cons([callee, cpos, sid], __th_1);
    const __th_3 = append(outer, __th_2);
    return [sym("inl"), ipos, __th_3];
  } else {
    if ((instSrc === null)) {
      return callSrc;
    } else {
      return instSrc;
    }
  }
}

/** Number of elements of the proper part of a list. */
export function xaDwsPlen(xs: unknown, n: unknown): unknown {
  if (pairp(xs)) {
    return xaDwsPlen(tail(xs), al_wrap((n + 1n)));
  } else {
    return n;
  }
}

/**
 * Bucket key of a list form: `(head-name length signature)`, head-name "" for a non-symbol head, the signature
 * summarizing its first four arguments (symbols by name, numbers, a marker for anything else), so the structurally
 * equal forms the lookup needs share a key while unrelated forms of one shape (a deep `(fx+ (fx+ ...) v)` chain)
 * mostly do not.
 */
export function xaDwsKey(form: unknown): unknown {
  return [
    (symbolp(head(form)) ? symbolToString(head(form)) : ""),
    xaDwsPlen(form, 0n),
    xaDwsSig(tail(form), 4n, null)
  ];
}

/** Signature string of up to `k` elements of `xs`. */
export function xaDwsSig(xs: unknown, k: unknown, acc: unknown): unknown {
  if (((k <= 0n) || (!pairp(xs)))) {
    return xaDwJoin(reverse(acc));
  } else {
    const x = head(xs);
    return xaDwsSig(tail(xs), al_wrap((k - 1n)), cons(
      (symbolp(x) ? (symbolToString(x) + " ") : (numberp(x) ? (al_str(x) + " ") : (pairp(x) ? "( " : ((x === null) ? "n " : "? ")))),
      acc
    ));
  }
}

/**
 * True when forms `a` and `b` are structurally equal, compared level by level (the atoms of a list before its
 * sublists, so unrelated deep chains differ at once) with an explicit worklist and at most 4096 compared nodes
 * (nil beyond that: such a form keeps the enclosing position). Never recurses on the depth of the forms.
 */
export function xaDwsSameP(a: unknown, b: unknown): unknown {
  return xaDwsSameLoop([cons(a, b)], 4096n);
}

/** Compare the pairs of the worklist `wl` within `budget` nodes. */
export function xaDwsSameLoop(wl: unknown, budget: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else if ((budget <= 0n)) {
    return null;
  } else {
    const x = head(head(wl));
    const y = tail(head(wl));
    if (al_eq(x, y)) {
      return xaDwsSameLoop(tail(wl), al_wrap((budget - 1n)));
    } else if ((pairp(x) && pairp(y))) {
      const r = xaDwsSameLevel(x, y, tail(wl), al_wrap((budget - 1n)));
      if ((r === null)) {
        return null;
      } else {
        return xaDwsSameLoop(head(r), tail(r));
      }
    } else if ((pairp(x) || pairp(y) || vecp(x) || vecp(y))) {
      return null;
    } else if (al_equal(x, y)) {
      return xaDwsSameLoop(tail(wl), al_wrap((budget - 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Match the elements of lists `x` and `y` one level deep: atoms now, sublist pairs queued onto `wl`. Returns
 * `(worklist . budget)`, or nil on a mismatch (different lengths, an atom against a list, unequal atoms).
 */
export function xaDwsSameLevel(x: unknown, y: unknown, wl: unknown, budget: unknown): unknown {
  if ((budget < 0n)) {
    return null;
  } else if ((pairp(x) && pairp(y))) {
    const a = head(x);
    const b = head(y);
    if ((pairp(a) && pairp(b))) {
      return xaDwsSameLevel(tail(x), tail(y), cons(cons(a, b), wl), al_wrap((budget - 1n)));
    } else if ((pairp(a) || pairp(b) || vecp(a) || vecp(b))) {
      if ((vecp(a) && vecp(b) && al_equal(a, b))) {
        return xaDwsSameLevel(tail(x), tail(y), wl, al_wrap((budget - 1n)));
      } else {
        return null;
      }
    } else if ((al_eq(a, b) || al_equal(a, b))) {
      return xaDwsSameLevel(tail(x), tail(y), wl, al_wrap((budget - 1n)));
    } else {
      return null;
    }
  } else if ((pairp(x) || pairp(y))) {
    return null;
  } else if ((al_eq(x, y) || al_equal(x, y))) {
    return cons(wl, budget);
  } else {
    return null;
  }
}

/** Line of offset `to` given that offset `from` is on line `line` (counts the newlines in between). */
export function xaDwsLineAt(s: unknown, from: unknown, to: unknown, line: unknown): unknown {
  const nl = stringFind(s, "\n", from);
  if (((nl < 0n) || (nl >= to))) {
    return line;
  } else {
    return xaDwsLineAt(s, al_wrap((nl + 1n)), to, al_wrap((line + 1n)));
  }
}

/** Lowercased name of a symbol, or nil. */
export function xaDwsSymName(x: unknown): unknown {
  if (symbolp(x)) {
    return stringDowncase(symbolToString(x));
  } else {
    return null;
  }
}

/** The defined name of a `def`-like form: its plain symbol, or the first symbol of a generic header list. */
export function xaDwsDefName(form: unknown): unknown {
  const h = (pairp(tail(form)) ? head(tail(form)) : null);
  if (symbolp(h)) {
    return xaDwsSymName(h);
  } else if (pairp(h)) {
    return xaDwsSymName(head(h));
  } else {
    return null;
  }
}

/**
 * Context for the elements of list form `form` met in context `ctx`: inside a function (a name string) everything
 * stays in it; at top level, or in a module or impl body (`#(mod pfx)` / `#(impl tr ty)`), a definition opens its
 * function, `module` and `impl` forms open their bodies, and anything else records nothing.
 */
export function xaDwsChildCtx(form: unknown, ctx: unknown): unknown {
  const hd = xaDwsSymName(head(form));
  if (stringp(ctx)) {
    return ctx;
  } else if ((hd === null)) {
    return null;
  } else if (al_truthy(xaDwDefHeadP(hd))) {
    const nm = xaDwsDefName(form);
    if ((nm === null)) {
      return null;
    } else if ((ctx === null)) {
      return nm;
    } else if (al_eq(al_at(ctx, 0n), sym("mod"))) {
      return (al_at(ctx, 1n) + nm);
    } else {
      return xaTrImplName(al_at(ctx, 1n), al_at(ctx, 2n), nm);
    }
  } else if ((al_equal(hd, "module") && (ctx === null))) {
    const m = xaDwsDefName(form);
    if ((m === null)) {
      return null;
    } else {
      return [sym("mod"), (m + "/")];
    }
  } else if ((al_equal(hd, "impl") &&
    pairp(tail(form)) &&
    pairp(head(tail(form))) &&
    pairp(tail(head(tail(form)))))) {
    const tr = xaDwsSymName(head(head(tail(form))));
    const ty = xaDwsSymName(head(tail(head(tail(form)))));
    if ((al_truthy(tr) && al_truthy(ty))) {
      return [sym("impl"), tr, ty];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when `form` is the reader's expansion of the quote prefix at `q` (`'x`, backquote, `,x`, `,@x`). */
export function xaDwsQuoteP(form: unknown, c: unknown): unknown {
  const hd = xaDwsSymName(head(form));
  return (
    pairp(tail(form)) &&
    (
      al_bool((tail(tail(form)) === null)) &&
      (
        (al_bool((c === 39n)) && al_equal(hd, "quote")) ||
        (
          (al_bool((c === 96n)) && al_equal(hd, "quasiquote")) ||
          (al_bool((c === 44n)) && (al_equal(hd, "unquote") || al_equal(hd, "unquote-splicing")))
        )
      )
    )
  );
}

/**
 * Visit datum `form` of context `ctx` whose text starts at or after `p` (`stk` the open frames, `lp`/`ln` the last
 * offset whose line is known, `acc` the reversed records `(owner form src)`, a def's own record having form nil).
 * Returns `#(end lp ln acc)` once the frames close, or nil when the text and the forms disagree.
 */
export function xaDwsVisit(form: unknown, ctx: unknown, s: unknown, n: unknown, fi: unknown, p: unknown, stk: unknown, lp: unknown, ln: unknown, acc: unknown): unknown {
  const q = xaDwSkipWs(s, p, n);
  if ((q >= n)) {
    return null;
  } else {
    const c = al_at(s, q);
    if ((!pairp(form))) {
      return xaDwsStep(s, n, fi, xaDwSkipDatum(s, q, n, 0n), stk, lp, ln, acc);
    } else if ((c === 40n)) {
      const ln2 = xaDwsLineAt(s, lp, q, ln);
      const src = xaDwsSrc(fi, ln2);
      const cctx = xaDwsChildCtx(form, ctx);
      const acc1 = (stringp(ctx) ? cons([ctx, form, src], acc) : acc);
      const acc2 = ((stringp(cctx) && (!stringp(ctx))) ? cons([cctx, null, src], acc1) : acc1);
      return xaDwsStep(s, n, fi, al_wrap((q + 1n)), cons([0n, form, cctx], stk), q, ln2, acc2);
    } else if (al_truthy(xaDwsQuoteP(form, c))) {
      const ln2 = xaDwsLineAt(s, lp, q, ln);
      const acc1 = (stringp(ctx) ? cons([ctx, form, xaDwsSrc(fi, ln2)], acc) : acc);
      const w = (((c === 44n) && (al_wrap((q + 1n)) < n) && (al_at(s, al_wrap((q + 1n))) === 64n)) ? 2n : 1n);
      return xaDwsVisit(head(tail(form)), ctx, s, n, fi, al_wrap((q + w)), cons([1n, null, ctx], stk), q, ln2, acc1);
    } else {
      return null;
    }
  }
}

/**
 * Continue the walk after a datum ends at `p`: the next element of the innermost open list, its closing
 * parenthesis, the dotted tail before it, or the end of a quote wrapper. A bare `.` is checked first: the reader
 * folds `(a . nil)` into `(a)`, `(a . (b c))` into `(a b c)` and `(a . ,x)` into `(a unquote x)`, so the datum after
 * the dot is the whole remaining list (or atom), whatever shape it now has.
 */
export function xaDwsStep(s: unknown, n: unknown, fi: unknown, p: unknown, stk: unknown, lp: unknown, ln: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return [p, lp, ln, acc];
  } else {
    const fr = head(stk);
    if ((al_at(fr, 0n) === 1n)) {
      return xaDwsStep(s, n, fi, p, tail(stk), lp, ln, acc);
    } else {
      const rest = al_at(fr, 1n);
      const q = xaDwSkipWs(s, p, n);
      if ((q >= n)) {
        return null;
      } else if (al_truthy(xaDwsBareDotP(s, q, n))) {
        return xaDwsVisit(rest, al_at(fr, 2n), s, n, fi, al_wrap((q + 1n)), cons([0n, null, al_at(fr, 2n)], tail(stk)), lp, ln, acc);
      } else if (pairp(rest)) {
        return xaDwsVisit(head(rest), al_at(fr, 2n), s, n, fi, p, cons([0n, tail(rest), al_at(fr, 2n)], tail(stk)), lp, ln, acc);
      } else if ((rest === null)) {
        if ((al_at(s, q) === 41n)) {
          return xaDwsStep(s, n, fi, al_wrap((q + 1n)), tail(stk), lp, ln, acc);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** True when the token at `q` is a bare `.` (the dotted-pair marker): a dot followed by a delimiter or the end. */
export function xaDwsBareDotP(s: unknown, q: unknown, n: unknown): unknown {
  return (
    (al_at(s, q) === 46n)
      ? (
        (al_wrap((q + 1n)) >= n)
          ? true
          : (() => {
            const c = al_at(s, al_wrap((q + 1n)));
            return (
              al_bool((c <= 32n)) ||
              (
                al_bool((c === 40n)) ||
                (
                  al_bool((c === 41n)) ||
                  (
                    al_bool((c === 34n)) ||
                    (
                      al_bool((c === 59n)) ||
                      (al_bool((c === 39n)) || (al_bool((c === 96n)) || al_bool((c === 44n))))
                    )
                  )
                )
              )
            );
          })()
      )
      : null
  );
}

/**
 * Walk the top-level forms of one source text from offset `p`; the reversed records. A top-level form the walk
 * cannot follow keeps no records of its own and the text is skipped one datum ahead, so the other forms keep theirs.
 */
export function xaDwsWalkTop(forms: unknown, s: unknown, n: unknown, fi: unknown, p: unknown, lp: unknown, ln: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const r = xaDwsVisit(head(forms), null, s, n, fi, p, null, lp, ln, acc);
    if ((r === null)) {
      const q = xaDwSkipWs(s, p, n);
      if ((q >= n)) {
        return acc;
      } else {
        return xaDwsWalkTop(tail(forms), s, n, fi, xaDwSkipDatum(s, q, n, 0n), lp, ln, acc);
      }
    } else {
      return xaDwsWalkTop(tail(forms), s, n, fi, al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n));
    }
  }
}

/** Position records of source text `s` (file index `fi`): reversed `(owner form src)`, nil when unreadable. */
export function xaDwsSourceRecs(s: unknown, fi: unknown): unknown {
  const n = al_len(s);
  const start = (((n >= 2n) && al_truthy(stringEqAt(s, 0n, "#!"))) ? xaStdTokComment(s, 2n, n) : 0n);
  const pr = xaStdParseLispTry(s);
  if ((!(al_eq(al_vec_ref(pr, 0n), sym("ok"))))) {
    return null;
  } else {
    return xaDwsWalkTop(al_vec_ref(pr, 1n), s, n, fi, start, 0n, 1n, null);
  }
}

/**
 * Add the records `recs` (latest first) to the tables `tb`: a def record sets the function's def position (the
 * earliest record wins, i.e. the later definition, as the compiler keeps it), a form record joins its bucket.
 */
export function xaDwsAddRecs(recs: unknown, tb: unknown): unknown {
  if ((recs === null)) {
    return tb;
  } else {
    const r = head(recs);
    const owner = head(r);
    const form = head(tail(r));
    const src = nth(2n, r);
    const cur = (tb.get(owner) ?? null);
    const dsrc = ((cur === null) ? null : al_at(cur, 0n));
    const km = ((cur === null) ? new Map() : al_at(cur, 1n));
    return xaDwsAddRecs(tail(recs), mapPut(tb, owner, (
      (form === null)
        ? [((dsrc === null) ? src : dsrc), km]
        : (() => {
          const k = xaDwsKey(form);
          return [dsrc, mapPut(km, k, cons(cons(form, src), (km.get(k) ?? null)))];
        })()
    )));
  }
}

/** Read every program source of `paths` (file indices from 1) into the function -> `#(def-src keymap)` tables. */
/** @caps (!fs-ro !try) */
export function xaDwsTables(paths: unknown, fi: unknown, tb: unknown): unknown {
  if ((paths === null)) {
    return tb;
  } else {
    const r = xaTry(
      (() => {
        return readFile(head(paths));
      })
    );
    const txt = ((al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n))) ? al_at(r, 1n) : null);
    return xaDwsTables(tail(paths), al_wrap((fi + 1n)), ((txt === null) ? tb : xaDwsAddRecs(xaDwsSourceRecs(txt, fi), tb)));
  }
}

/** The `-g` debug context stored on the compiler module: `#(xa-dwarf tables checkpoints inl-ctx fn-locals)` for `paths`. */
/** @caps (!fs-ro !try) */
export function xaDwsCtx(paths: unknown): unknown {
  return [sym("xa-dwarf"), xaDwsTables(paths, 1n, new Map()), null, [1n, new Map(), new Map()], new Map()];
}

/** Rebuild the 5-slot `:dbg` vector preserving slots 3 (`inl-ctx`) and 4 (`fn-locals`) when present. */
export function xaDwsDbgWithCkpts(d: unknown, ckpts: unknown): unknown {
  return [
    al_at(d, 0n),
    al_at(d, 1n),
    ckpts,
    ((al_len(d) > 3n) ? al_at(d, 3n) : [1n, new Map(), new Map()]),
    ((al_len(d) > 4n) ? al_at(d, 4n) : new Map())
  ];
}

/** Initialize a worker chunk's `:dbg` vector with a disjoint `inl-ctx` id range starting at `base-id + 1`. */
export function xaDwsDbgWorker(d: unknown, baseId: unknown): unknown {
  if ((!vecp(d))) {
    return d;
  } else {
    return [al_at(d, 0n), al_at(d, 1n), null, [al_wrap((baseId + 1n)), new Map(), new Map()], new Map()];
  }
}

/** Copy all key/value pairs from map `src` into map `dst`. */
export function xaDwsMergeMapLoop(ks: unknown, src: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    return xaDwsMergeMapLoop(tail(ks), src, mapPut(dst, head(ks), (src.get(head(ks)) ?? null)));
  }
}

/** Merge map `src` into map `dst` (nil-safe). */
export function xaDwsMergeMap(src: unknown, dst: unknown): unknown {
  if (((!mapp(src)) || (al_len(src) === 0n))) {
    if (mapp(dst)) {
      return dst;
    } else {
      return new Map();
    }
  } else {
    return xaDwsMergeMapLoop(mapKeys(src), src, (mapp(dst) ? dst : new Map()));
  }
}

/** True when `d` is a genuine `'xa-dwarf` `:dbg` metadata vector. */
export function xaDwsDbgVecP(d: unknown): unknown {
  return (vecp(d) && (al_bool((al_len(d) > 0n)) && al_eq(al_at(d, 0n), sym("xa-dwarf"))));
}

/** Merge worker `:dbg` vector `d2` (slots 3 `id->chain` and 4 `fn-locals`) into master `:dbg` vector `d1`. */
export function xaDwsMergeDbg(d1: unknown, d2: unknown): unknown {
  if (((!al_truthy(xaDwsDbgVecP(d1))) || (!al_truthy(xaDwsDbgVecP(d2))))) {
    return d1;
  } else {
    const ic1 = ((al_len(d1) > 3n) ? al_at(d1, 3n) : [1n, new Map(), new Map()]);
    const ic2 = ((al_len(d2) > 3n) ? al_at(d2, 3n) : null);
    const icm = (
      vecp(ic2)
        ? [
          ((al_at(ic2, 0n) > al_at(ic1, 0n)) ? al_at(ic2, 0n) : al_at(ic1, 0n)),
          xaDwsMergeMap(al_at(ic2, 1n), al_at(ic1, 1n)),
          xaDwsMergeMap(al_at(ic2, 2n), al_at(ic1, 2n))
        ]
        : ic1
    );
    const fl1 = ((al_len(d1) > 4n) ? al_at(d1, 4n) : new Map());
    const fl2 = ((al_len(d2) > 4n) ? al_at(d2, 4n) : null);
    return [al_at(d1, 0n), al_at(d1, 1n), al_at(d1, 2n), icm, xaDwsMergeMap(fl2, fl1)];
  }
}

/** Merge worker `cmod`'s `:dbg` into master `mod` (no-op when `-g` is off). */
export function xaDwsMergeDbgCm(mod: unknown, cm: unknown): unknown {
  const d1 = xaCmodXcmdbg(mod);
  const d2 = xaCmodXcmdbg(cm);
  if (((!al_truthy(xaDwsDbgVecP(d1))) || (!al_truthy(xaDwsDbgVecP(d2))))) {
    return mod;
  } else {
    return xaCmodUpd(mod, _dbg, xaDwsMergeDbg(d1, d2));
  }
}

/** Merge element `idx` (worker `:dbg`) of chunk result `cres` into master `mod` (no-op when `-g` is off). */
export function xaDwsMergeDbgCmod(mod: unknown, cres: unknown, idx: unknown): unknown {
  if (((!al_truthy(xaDwsDbgVecP(xaCmodXcmdbg(mod)))) || (xaListLen(cres) <= idx))) {
    return mod;
  } else {
    const d2 = nth(idx, cres);
    if ((!al_truthy(xaDwsDbgVecP(d2)))) {
      return mod;
    } else {
      return xaCmodUpd(mod, _dbg, xaDwsMergeDbg(xaCmodXcmdbg(mod), d2));
    }
  }
}

/** Intern an inline chain `chain` in `inl-ctx` (`#(next-id id->chain chain->id)`), returning `(id . new-inl-ctx)`. */
export function xaDwsInternInl(chain: unknown, inlCtx: unknown): unknown {
  const hit = ((al_at(inlCtx, 2n)).get(chain) ?? null);
  if ((!(hit === null))) {
    return cons(hit, inlCtx);
  } else {
    const id = al_at(inlCtx, 0n);
    return cons(
      id,
      [al_wrap((id + 1n)), mapPut(al_at(inlCtx, 1n), id, chain), mapPut(al_at(inlCtx, 2n), chain, id)]
    );
  }
}

/** True when lexical binding name `nm` is a user-authored local variable (not a compiler-generated temp or gensym). */
export function xaDwsLUserLocalP(nm: unknown): unknown {
  return (
    stringp(nm) &&
    (
      al_bool((al_len(nm) > 0n)) &&
      (
        al_bool((!(al_equal(nm, "_")))) &&
        (
          al_bool((!(al_truthy(xaDwPrefixP(nm, "__"))))) &&
          (
            al_bool((!(al_truthy(xaDwPrefixP(nm, "_xa_"))))) &&
            (
              al_bool((!(al_truthy(xaDwPrefixP(nm, "tcd_"))))) &&
              (al_bool((stringFind(nm, "#", 0n) < 0n)) && al_bool((stringFind(nm, "@", 0n) < 0n)))
            )
          )
        )
      )
    )
  );
}

/**
 * Record a named `let`/`let*`/`mv-let` binding on the lowering state's `-g` debug slot (no-op without `-g`),
 * using the just-finished binding initializer's line when available.
 */
export function xaDwsLRecordLocal(st: unknown, nm: unknown, ssaVar: unknown): unknown {
  const d = xaAirLStDbg(st);
  if (((d === null) || (!stringp(ssaVar)) || (!al_truthy(xaDwsLUserLocalP(nm))))) {
    return st;
  } else {
    const locs = ((al_len(d) > 2n) ? al_at(d, 2n) : null);
    const dsrc = (((al_len(d) > 3n) && numberp(al_at(d, 3n))) ? al_at(d, 3n) : al_at(d, 0n));
    return xaAirLStSetDbg(st, [al_at(d, 0n), al_at(d, 1n), cons([nm, dsrc, ssaVar, "val"], locs), null]);
  }
}

/** Remap `"dbg-locals"` SSA names through H2L's `f64map` so unboxed `f64` locals track their `f64` vreg. */
export function xaDwsH2lRemapLocs(locs: unknown, f64map: unknown, acc: unknown): unknown {
  if ((locs === null)) {
    return reverse(acc);
  } else {
    const it = head(locs);
    const v = al_at(it, 2n);
    const hit = (f64map.get(v) ?? null);
    return xaDwsH2lRemapLocs(tail(locs), f64map, cons((stringp(hit) ? [al_at(it, 0n), al_at(it, 1n), hit, "f64"] : it), acc));
  }
}

/** Update the `"dbg-locals"` attribute in `attrs` using H2L's `f64map` (O(1) no-op when `-g` is off or `f64map` empty). */
export function xaDwsH2lRemapAttrs(attrs: unknown, f64map: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else {
    const a = head(attrs);
    if ((pairp(a) && al_equal(head(a), "dbg-locals") && pairp(tail(a)))) {
      return xaDwsH2lRemapAttrs(tail(attrs), f64map, cons(["dbg-locals", xaDwsH2lRemapLocs(head(tail(a)), f64map, null)], acc));
    } else {
      return xaDwsH2lRemapAttrs(tail(attrs), f64map, cons(a, acc));
    }
  }
}

/** Remap `"dbg-locals"` function attribute entries when `f64map` is non-empty (no-op without `-g`). */
export function xaDwsH2lRemapLocals(attrs: unknown, f64map: unknown): unknown {
  if (((attrs === null) ||
    (!mapp(f64map)) ||
    (al_len(f64map) === 0n) ||
    (xaAirVGetAttr(attrs, "dbg-locals") === null))) {
    return attrs;
  } else {
    return xaDwsH2lRemapAttrs(attrs, f64map, null);
  }
}

/** Deduplicate recorded `(name, ssa-var)` local entries in program order, keeping the first declaration per pair. */
export function xaDwsLDedupLocals(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const it = head(xs);
    const k = cons(al_at(it, 0n), al_at(it, 2n));
    if (seen.has(k)) {
      return xaDwsLDedupLocals(tail(xs), seen, acc);
    } else {
      return xaDwsLDedupLocals(tail(xs), mapPut(seen, k, true), cons(it, acc));
    }
  }
}

/** Attach recorded `-g` local bindings as a `"dbg-locals"` function attribute when present (unchanged without `-g`). */
export function xaDwsLAttachLocals(st: unknown, attrs: unknown): unknown {
  const d = xaAirLStDbg(st);
  if (((d === null) || (al_len(d) <= 2n) || (al_at(d, 2n) === null))) {
    return attrs;
  } else {
    return cons(["dbg-locals", xaDwsLDedupLocals(reverse(al_at(d, 2n)), new Map(), null)], attrs);
  }
}

/**
 * Debug info of definition `fname` under `-g`: its own table, else that of its source owner (lambda owner or generic
 * function of a trait specialization); nil without `-g` or when the function has no table.
 */
export function xaDwsDefInfo(fname: unknown, cmod: unknown): unknown {
  const d = xaCmodXcmdbg(cmod);
  if ((!vecp(d))) {
    return null;
  } else {
    const hit = ((al_at(d, 1n)).get(fname) ?? null);
    if ((hit === null)) {
      return ((al_at(d, 1n)).get(xaDwLineKey(fname)) ?? null);
    } else {
      return hit;
    }
  }
}

/** Definition record `def` with field 13 set to the `-g` debug info of `fname` (unchanged when there is none). */
export function xaDwsDefWithInfo(def: unknown, fname: unknown, cmod: unknown): unknown {
  const info = xaDwsDefInfo(fname, cmod);
  if (((info === null) || (al_at(info, 0n) === null))) {
    return def;
  } else {
    return append(def, [info]);
  }
}

/**
 * Rebuilt definition record `nd` with the debug field 13 of the original record `d` carried over (fields up to 12
 * padded with nil), for the passes that keep only the first fields.
 */
export function xaDwsDefKeep(d: unknown, nd: unknown): unknown {
  if ((xaListLen(d) > 13n)) {
    return xaDwsPad13(nd, 0n, nth(13n, d), null);
  } else {
    return nd;
  }
}

/** The first 13 fields of `xs` (nil-padded) followed by `info`. */
export function xaDwsPad13(xs: unknown, i: unknown, info: unknown, acc: unknown): unknown {
  if ((i >= 13n)) {
    return reverse(cons(info, acc));
  } else {
    return xaDwsPad13((pairp(xs) ? tail(xs) : null), al_wrap((i + 1n)), info, cons((pairp(xs) ? head(xs) : null), acc));
  }
}

/**
 * Best candidate position of `form` among `cs`: the nearest at or after the current position `cur`, else the
 * nearest before it; nil when no candidate is structurally equal.
 */
export function xaDwsPick(cs: unknown, form: unknown, cur: unknown, after: unknown, before: unknown): unknown {
  if ((cs === null)) {
    if ((after === null)) {
      return before;
    } else {
      return after;
    }
  } else {
    const c = head(cs);
    if ((!(al_truthy(xaDwsSameP(head(c), form))))) {
      return xaDwsPick(tail(cs), form, cur, after, before);
    } else {
      const s = tail(c);
      if ((s >= cur)) {
        return xaDwsPick(tail(cs), form, cur, (((after === null) || (s < after)) ? s : after), before);
      } else {
        return xaDwsPick(tail(cs), form, cur, after, (((before === null) || (s > before)) ? s : before));
      }
    }
  }
}

/** Source position of list form `form` for the debug slot `d`, or nil when it has no different known line. */
export function xaDwsLSrc(form: unknown, d: unknown): unknown {
  const cs = ((al_at(d, 1n)).get(xaDwsKey(form)) ?? null);
  const s = ((cs === null) ? null : xaDwsPick(cs, form, al_at(d, 0n), null, null));
  if (((s === null) || (s === al_at(d, 0n)))) {
    return null;
  } else {
    return s;
  }
}

/** `-g` twin of the list arm of `xa-air-l-eval`: lower `expr` at its own line when it has one. */
export function xaDwsLEvalCall(expr: unknown, env: unknown, inTail: unknown, wantMv: unknown, kstk: unknown, st: unknown): unknown {
  const d = xaAirLStDbg(st);
  const s = xaDwsLSrc(expr, d);
  if ((s === null)) {
    return xaAirLEvalCall(expr, env, inTail, wantMv, kstk, st);
  } else {
    return xaAirLEvalCall(
      expr,
      env,
      inTail,
      wantMv,
      cons([sym("dbg-src"), al_at(d, 0n)], kstk),
      xaAirLStSetDbg(st, [s, al_at(d, 1n), ((al_len(d) > 2n) ? al_at(d, 2n) : null), null])
    );
  }
}

/** `-g` twin of `xa-air-l-eval-cond`: lower a branch condition at its own line when it has one. */
export function xaDwsLEvalCond(test: unknown, env: unknown, trueBlk: unknown, falseBlk: unknown, allowT: unknown, allowF: unknown, kstk: unknown, st: unknown): unknown {
  const d = xaAirLStDbg(st);
  const s = (pairp(test) ? xaDwsLSrc(test, d) : null);
  if ((s === null)) {
    return xaAirLEvalCondAt(test, env, trueBlk, falseBlk, allowT, allowF, kstk, st);
  } else {
    return xaAirLEvalCondAt(
      test,
      env,
      trueBlk,
      falseBlk,
      allowT,
      allowF,
      cons([sym("dbg-src"), al_at(d, 0n)], kstk),
      xaAirLStSetDbg(st, [s, al_at(d, 1n), ((al_len(d) > 2n) ? al_at(d, 2n) : null), null])
    );
  }
}

/** Restore the current source position `src` saved by a `dbg-src` frame, remembering the popped child line in slot 3. */
export function xaDwsLRestore(st: unknown, src: unknown): unknown {
  const d = xaAirLStDbg(st);
  if ((d === null)) {
    return st;
  } else {
    return xaAirLStSetDbg(st, [src, al_at(d, 1n), ((al_len(d) > 2n) ? al_at(d, 2n) : null), al_at(d, 0n)]);
  }
}

/** Instruction `ins` stamped with the current position of debug slot `d` when it has no `src` yet. */
export function xaDwsLStamp(ins: unknown, d: unknown): unknown {
  const isInst = (
    vecp(ins)
      ? al_eq(al_vec_ref(ins, 0n), sym("air-inst"))
      : (pairp(ins) && al_eq(head(ins), sym("air-inst")))
  );
  if (((!al_truthy(isInst)) || (al_at(d, 0n) === null) || (!(xaAirInstSrc(ins) === null)))) {
    return ins;
  } else {
    return xaAirMkInst(
      xaAirInstDsts(ins),
      xaAirInstOp(ins),
      xaAirInstArgs(ins),
      xaAirInstFacts(ins),
      al_at(d, 0n),
      xaAirInstAttrs(ins)
    );
  }
}

/** Terminator `term` stamped with the current position of debug slot `d` when it has no `src` yet. */
export function xaDwsLStampTerm(term: unknown, d: unknown): unknown {
  const isTerm = (
    vecp(term)
      ? al_eq(al_vec_ref(term, 0n), sym("air-term"))
      : (pairp(term) && al_eq(head(term), sym("air-term")))
  );
  if (((!al_truthy(isTerm)) || (al_at(d, 0n) === null) || (!(xaAirTermSrc(term) === null)))) {
    return term;
  } else {
    return xaAirMkTerm(xaAirTermOp(term), xaAirTermArgs(term), al_at(d, 0n), xaAirTermAttrs(term));
  }
}

/** Compiler module `cmod` with an empty checkpoint list (unchanged when `-g` is off or the list is empty). */
export function xaDwsX64Reset(cmod: unknown): unknown {
  const d = xaCmodXcmdbg(cmod);
  if (((!vecp(d)) || (al_at(d, 2n) === null))) {
    return cmod;
  } else {
    return xaCmodUpd(cmod, _dbg, xaDwsDbgWithCkpts(d, null));
  }
}

/** Destination vreg names of an AIR-L instruction's `dsts` list. */
export function xaDwsDstNames(dsts: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return reverse(acc);
  } else {
    const nm = xaAirVDstName(head(dsts));
    return xaDwsDstNames(tail(dsts), (stringp(nm) ? cons(nm, acc) : acc));
  }
}

/** Codegen state `st` with a checkpoint for AIR-L instruction `i` of `insts` (unchanged without `-g`). */
export function xaDwsX64CkptAt(insts: unknown, i: unknown, st: unknown): unknown {
  const d = xaCmodXcmdbg(nth(2n, st));
  if ((!vecp(d))) {
    return st;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const src = xaAirInstSrc(ins);
    const dns = xaDwsDstNames(xaAirInstDsts(ins), null);
    if (((src === null) && (dns === null))) {
      return st;
    } else {
      return [
        nth(0n, st),
        nth(1n, st),
        xaCmodUpd(
          nth(2n, st),
          _dbg,
          xaDwsDbgWithCkpts(d, cons([nth(0n, st), nth(1n, st), src, dns], al_at(d, 2n)))
        )
      ];
    }
  }
}

/**
 * Checkpoint at the end of a block's separately lowered instructions: the first instruction fused into the
 * terminator, when there is one.
 */
export function xaDwsX64CkptEnd(insts: unknown, n: unknown, st: unknown): unknown {
  if (((!(vecp(xaCmodXcmdbg(nth(2n, st))))) || (n >= xaAirVNinsts(insts)))) {
    return st;
  } else {
    return xaDwsX64CkptAt(insts, n, st);
  }
}

/**
 * `(instruction . (src . dst-names))` pairs of the reversed IR list `pos`, split by the checkpoints `ks` (latest
 * first) whose list `w` (0 hot, 1 cold) marks where each one began; prepended to `acc` in program order.
 * Cold slow-path stubs (`w = 1`) keep `src` for lines/inlines but drop `dst-names` so they never hijack hot local defs.
 */
export function xaDwsX64Assign(pos: unknown, ks: unknown, w: unknown, acc: unknown): unknown {
  if (((ks === null) || (!pairp(pos)))) {
    return acc;
  } else if (al_eq(pos, nth(w, head(ks)))) {
    return xaDwsX64Assign(pos, tail(ks), w, acc);
  } else {
    return xaDwsX64Assign(tail(pos), ks, w, cons(cons(head(pos), cons(nth(2n, head(ks)), ((w === 0n) ? nth(3n, head(ks)) : null))), acc));
  }
}

/** Bucket the `(instruction . info)` pairs `rev` (reverse program order) by instruction content. */
export function xaDwsX64Bucket(rev: unknown, m: unknown): unknown {
  if ((rev === null)) {
    return m;
  } else {
    const ins = head(head(rev));
    return xaDwsX64Bucket(tail(rev), mapPut(m, ins, cons(head(rev), (m.get(ins) ?? null))));
  }
}

/** The content -> `(object . (src . dst-names))` map of one function's freshly lowered IR `st3`, or nil without `-g`. */
export function xaDwsX64Map(st3: unknown): unknown {
  const d = xaCmodXcmdbg(nth(2n, st3));
  if (((!vecp(d)) || (al_at(d, 2n) === null))) {
    return null;
  } else {
    const hot = xaDwsX64Assign(nth(0n, st3), al_at(d, 2n), 0n, null);
    const cold = xaDwsX64Assign(nth(1n, st3), al_at(d, 2n), 1n, null);
    return xaDwsX64Bucket(reverse(append(hot, cold)), new Map());
  }
}

/** Remove the entry for object `ins` from bucket `es`: `(info . remaining)`, or nil when absent. */
export function xaDwsTakeEq(es: unknown, ins: unknown, pre: unknown): unknown {
  if ((es === null)) {
    return null;
  } else if (al_eq(head(head(es)), ins)) {
    return cons(tail(head(es)), xaRevPrepend(pre, tail(es)));
  } else {
    return xaDwsTakeEq(tail(es), ins, cons(head(es), pre));
  }
}

/** True when GPR id `r` is callee-saved on `a64` (x19..x25, x28) or x86-64 (rbx=3, r14=14, r15=15). */
export function xaDwsCsGprP(r: unknown, a64: unknown): unknown {
  if (al_truthy(a64)) {
    return ((al_bool((r >= 19n)) && al_bool((r <= 25n))) || al_bool((r === 28n)));
  } else {
    return (al_bool((r === 3n)) || (al_bool((r === 14n)) || al_bool((r === 15n))));
  }
}

/** True when final backend IR instruction `ins` does not fall through (jump, branch-reg, return, trap). */
export function xaDwsNofallIrP(ins: unknown, a64: unknown): unknown {
  if ((!pairp(ins))) {
    return null;
  } else {
    const op = head(ins);
    if (al_truthy(a64)) {
      return (
        al_eq(op, sym("b")) ||
        (
          al_eq(op, sym("b-far")) ||
          (
            al_eq(op, sym("br")) ||
            (al_eq(op, sym("ret")) || (al_eq(op, sym("brk")) || al_eq(op, sym("udf"))))
          )
        )
      );
    } else {
      return (
        numberp(op) &&
        (
          al_bool((op === 7n)) ||
          (
            al_bool((op === 8n)) ||
            (al_bool((op === 21n)) || (al_bool((op === 60n)) || al_bool((op === 115n))))
          )
        )
      );
    }
  }
}

/**
 * Scan one AIR-L block's instructions for `f64` boxing (`l.store f64` + `l.tag 5`), `i64` fixnum tagging
 * (`l.shl 3` + `l.fix.word`), and tagged-fixnum `l.fix.word` aliases, recording `boxed-var -> (var ty primary-p)` in `ubm`.
 */
export function xaDwsUnboxScanInsts(insts: unknown, i: unknown, n: unknown, f64p: unknown, shl3: unknown, ubm: unknown): unknown {
  if ((i >= n)) {
    return [f64p, shl3, ubm];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const d0 = (pairp(dsts) ? xaAirVDstName(head(dsts)) : null);
    if ((al_equal(op, "l.store") &&
      (xaListLen(args) === 4n) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, args))), "f64") &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(3n, args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")) &&
      (xaAirVOpArg1(nth(2n, args)) === 8n))) {
      return xaDwsUnboxScanInsts(insts, al_wrap((i + 1n)), n, mapPut(f64p, xaAirVOpArg1(nth(1n, args)), xaAirVOpArg1(nth(3n, args))), shl3, ubm);
    } else if ((al_equal(op, "l.tag") &&
      stringp(d0) &&
      (xaListLen(args) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
      (xaAirVOpArg1(nth(1n, args)) === 5n) &&
      f64p.has(xaAirVOpArg1(nth(0n, args))))) {
      return xaDwsUnboxScanInsts(insts, al_wrap((i + 1n)), n, f64p, shl3, mapPut(ubm, d0, [(f64p.get(xaAirVOpArg1(nth(0n, args))) ?? null), "f64", true]));
    } else if ((al_equal(op, "l.shl") &&
      stringp(d0) &&
      (xaListLen(args) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
      (xaAirVOpArg1(nth(1n, args)) === 3n))) {
      return xaDwsUnboxScanInsts(insts, al_wrap((i + 1n)), n, f64p, mapPut(shl3, d0, xaAirVOpArg1(nth(0n, args))), ubm);
    } else if ((al_equal(op, "l.fix.word") &&
      stringp(d0) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")))) {
      const srcv = xaAirVOpArg1(head(args));
      return xaDwsUnboxScanInsts(insts, al_wrap((i + 1n)), n, f64p, shl3, (
        shl3.has(srcv)
          ? mapPut(ubm, d0, [(shl3.get(srcv) ?? null), "i64", true])
          : mapPut(ubm, d0, [srcv, "val", null])
      ));
    } else {
      return xaDwsUnboxScanInsts(insts, al_wrap((i + 1n)), n, f64p, shl3, ubm);
    }
  }
}

/** Scan all blocks of AIR-L function `fn` to recover unboxed `f64`/`i64` and tagged-fixnum SSA vars for boxed `val` locals. */
export function xaDwsUnboxScanBlks(blocks: unknown, b: unknown, nb: unknown, f64p: unknown, shl3: unknown, ubm: unknown): unknown {
  if ((b >= nb)) {
    return ubm;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, b));
    const r = xaDwsUnboxScanInsts(insts, 0n, xaAirVNinsts(insts), f64p, shl3, ubm);
    return xaDwsUnboxScanBlks(blocks, al_wrap((b + 1n)), nb, al_at(r, 0n), al_at(r, 1n), al_at(r, 2n));
  }
}

/** Build `boxed-vname -> (unboxed-vname ty primary-p)` map for an AIR-L function. */
export function xaDwsUnboxScan(airLFn: unknown): unknown {
  const blocks = xaAirFnBlocks(airLFn);
  return xaDwsUnboxScanBlks(blocks, 0n, xaAirVNblks(blocks), new Map(), new Map(), new Map());
}

/** Remap `"dbg-locals"` entries with pre-DCE `ubm` so dead `l.tag`/`l.fix.word` boxing never drops `-g` local bindings. */
export function xaDwsAirlRemapLocs(locs: unknown, ubm: unknown, acc: unknown, chg: unknown): unknown {
  if ((locs === null)) {
    return cons(reverse(acc), chg);
  } else {
    const it = head(locs);
    const v = al_at(it, 2n);
    const hit = (ubm.get(v) ?? null);
    if ((pairp(hit) && stringp(head(hit)) && (!(al_equal(head(hit), v))))) {
      const u = head(hit);
      const uty = head(tail(hit));
      const pri = nth(2n, hit);
      const nit = (al_truthy(pri) ? [al_at(it, 0n), al_at(it, 1n), u, uty, v, al_at(it, 3n)] : ((al_len(it) > 4n) ? it : [al_at(it, 0n), al_at(it, 1n), v, al_at(it, 3n), u, uty]));
      return xaDwsAirlRemapLocs(tail(locs), ubm, cons(nit, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nit, it))))));
    } else {
      return xaDwsAirlRemapLocs(tail(locs), ubm, cons(it, acc), chg);
    }
  }
}

/** Follow `ret-subst` (`vname -> (var next)`) up to `lim` hops to find the surviving SSA variable name. */
export function xaDwsHSubstOne(v: unknown, retSubst: unknown, lim: unknown): unknown {
  if (((lim <= 0n) || (!stringp(v)))) {
    return v;
  } else {
    const hit = (retSubst.get(v) ?? null);
    if ((pairp(hit) &&
      al_eq(head(hit), sym("var")) &&
      stringp(head(tail(hit))) &&
      (!(al_equal(head(tail(hit)), v))))) {
      return xaDwsHSubstOne(head(tail(hit)), retSubst, al_wrap((lim - 1n)));
    } else {
      return v;
    }
  }
}

/** Remap `"dbg-locals"` SSA names through AIR-H inliner `ret-subst`: `(new-locs . chg-p)`. */
export function xaDwsHSubstLocs(locs: unknown, retSubst: unknown, acc: unknown, chg: unknown): unknown {
  if ((locs === null)) {
    return cons(reverse(acc), chg);
  } else {
    const it = head(locs);
    const v = al_at(it, 2n);
    const nv = xaDwsHSubstOne(v, retSubst, 8n);
    if (al_equal(nv, v)) {
      return xaDwsHSubstLocs(tail(locs), retSubst, cons(it, acc), chg);
    } else {
      return xaDwsHSubstLocs(tail(locs), retSubst, cons([al_at(it, 0n), al_at(it, 1n), nv, al_at(it, 3n)], acc), true);
    }
  }
}

/** Preserve `-g` `"dbg-locals"` bindings across AIR-H single-block inlining `ret-subst` (O(1) no-op without `-g`). */
export function xaDwsHSubstLocals(fn: unknown, retSubst: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  const dl = (
    ((attrs === null) || (!mapp(retSubst)) || (al_len(retSubst) === 0n))
      ? null
      : xaAirVGetAttr(attrs, "dbg-locals")
  );
  if (((dl === null) || (!pairp(tail(dl))))) {
    return fn;
  } else {
    const r = xaDwsHSubstLocs(tail(dl), retSubst, null, null);
    if ((!al_truthy(tail(r)))) {
      return fn;
    } else {
      return xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaAirFnBlocks(fn),
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        xaDwsAirlSetLocs(attrs, head(r), null)
      );
    }
  }
}

/** Replace the `"dbg-locals"` attribute in `attrs` with `nlocs`. */
export function xaDwsAirlSetLocs(attrs: unknown, nlocs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else {
    const a = head(attrs);
    if ((pairp(a) && al_equal(head(a), "dbg-locals"))) {
      return xaDwsAirlSetLocs(tail(attrs), nlocs, cons(["dbg-locals", nlocs], acc));
    } else {
      return xaDwsAirlSetLocs(tail(attrs), nlocs, cons(a, acc));
    }
  }
}

/**
 * Preserve `-g` `"dbg-locals"` bindings across AIR-L DCE by recording unboxed `f64`/`i64` and tagged-fixnum aliases
 * before dead `l.tag`/`l.fix.word` instructions are removed; O(1) no-op when `-g` is off.
 */
export function xaDwsAirlUnboxLocals(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  const dl = ((attrs === null) ? null : xaAirVGetAttr(attrs, "dbg-locals"));
  if (((dl === null) || (!pairp(tail(dl))))) {
    return fn;
  } else {
    const ubm = xaDwsUnboxScan(fn);
    const r = ((al_len(ubm) === 0n) ? cons(null, null) : xaDwsAirlRemapLocs(tail(dl), ubm, null, null));
    if ((!al_truthy(tail(r)))) {
      return fn;
    } else {
      return xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaAirFnBlocks(fn),
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        xaDwsAirlSetLocs(attrs, head(r), null)
      );
    }
  }
}

/** True when AIR type string `ty` is a supported DWARF base type (`val`, `i64`, `f64`, `b1`). */
export function xaDwsDwarfType(ty: unknown): unknown {
  if (al_equal(ty, "i64")) {
    return "i64";
  } else if (al_equal(ty, "f64")) {
    return "f64";
  } else if (al_equal(ty, "b1")) {
    return "b1";
  } else {
    return "val";
  }
}

/** Resolve one SSA variable `vname` of DWARF type `vty` to a backend location `xloc`, or nil when ineligible. */
export function xaDwsResolveOneXloc(vname: unknown, vty: unknown, locMap: unknown, vmap: unknown, fr: unknown, a64: unknown, skipCsP: unknown, skipRawP: unknown): unknown {
  const vid = (mapp(vmap) ? xaAirRaVmapGet(vmap, vname) : null);
  const loc = ((numberp(vid) && mapp(locMap)) ? (locMap.get(vid) ?? null) : null);
  const frameless = (al_truthy(a64) ? xaBeA64FrFramelessP(fr) : xaBeX64FrFramelessP(fr));
  const rawP = (pairp(loc) && al_eq(head(loc), sym("raw-slot")));
  const ok0 = (
    al_bool((!(loc === null))) &&
    (
      al_bool((!(al_truthy(skipRawP) && al_truthy(rawP)))) &&
      al_bool((!(pairp(loc) &&
        (al_eq(head(loc), sym("simd-slot")) ||
          al_eq(head(loc), sym("scratch-slot")) ||
          al_eq(head(loc), sym("fp-tmp")) ||
          al_eq(head(loc), sym("fp-tmp2")) ||
          al_eq(head(loc), sym("simd-tmp")) ||
          al_eq(head(loc), sym("simd-tmp2")) ||
          al_eq(head(loc), sym("ymm-tmp"))))))
    )
  );
  const xloc = (
    al_truthy(ok0)
      ? (al_truthy(a64) ? xaBeA64ResolveLoc(loc, fr) : xaBeX64ResolveLoc(loc, fr))
      : null
  );
  if ((pairp(xloc) &&
    (!(al_eq(head(xloc), sym("mem")) && al_truthy(frameless))) &&
    (!(al_eq(head(xloc), sym("gpr")) && al_truthy(skipCsP) && al_truthy(xaDwsCsGprP(tail(xloc), a64)))) &&
    (!(al_eq(head(xloc), sym("ymm")))) &&
    (al_eq(head(xloc), sym("gpr")) ||
      al_eq(head(xloc), sym("mem")) ||
      (al_equal(vty, "f64") && (al_eq(head(xloc), sym("xmm")) || al_eq(head(xloc), sym("fpr"))))))) {
    return xloc;
  } else {
    return null;
  }
}

/** Pick primary and fallback `(var . ty)` pair for one `"dbg-locals"` item using `ubm` and any pre-DCE slot 4/5 fallback. */
export function xaDwsLocalCands(it: unknown, v0: unknown, vty0: unknown, ubm: unknown): unknown {
  const uh = (mapp(ubm) ? (ubm.get(v0) ?? null) : null);
  const priU = (pairp(uh) ? (al_truthy(nth(2n, uh)) ? al_bool((!(al_equal(head(uh), v0)))) : null) : null);
  const fbU = (pairp(uh) && (al_bool((!(al_truthy(nth(2n, uh))))) && al_bool((!(al_equal(head(uh), v0))))));
  const hasS4 = (
    al_bool((al_len(it) > 5n)) &&
    (stringp(al_at(it, 4n)) && al_bool((!(al_equal(al_at(it, 4n), v0)))))
  );
  if (al_truthy(priU)) {
    return [head(uh), head(tail(uh)), v0, vty0];
  } else if (al_truthy(fbU)) {
    return [v0, vty0, head(uh), head(tail(uh))];
  } else if (al_truthy(hasS4)) {
    return [v0, vty0, al_at(it, 4n), xaDwsDwarfType(al_at(it, 5n))];
  } else {
    return [v0, vty0, null, null];
  }
}

/**
 * Resolve a function's recorded `"dbg-locals"` against RA `loc-map`, `vmap`, and frame `fr`.
 * Returns `(resolved-list . vname->idxs-map)` where each resolved entry is `#(idx nm file line vty xloc ssa-var fb)`.
 */
export function xaDwsResolveLocals(locs: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, ubm: unknown, a64: unknown, skipCsP: unknown, skipRawP: unknown, idx: unknown, acc: unknown, vm: unknown): unknown {
  if ((locs === null)) {
    return cons(reverse(acc), vm);
  } else {
    const it = head(locs);
    const nm = al_at(it, 0n);
    const dsrc = al_at(it, 1n);
    const fi = xaDwsSrcFile(dsrc);
    const ln = xaDwsSrcLine(dsrc);
    const v0 = al_at(it, 2n);
    const vty00 = (mapp(valtbl) ? xaAirVValType(v0, valtbl) : al_at(it, 3n));
    const vty0 = xaDwsDwarfType((stringp(vty00) ? vty00 : al_at(it, 3n)));
    const cs = xaDwsLocalCands(it, v0, vty0, ubm);
    const vp = nth(0n, cs);
    const tp = nth(1n, cs);
    const vf = nth(2n, cs);
    const tf = nth(3n, cs);
    const xp = xaDwsResolveOneXloc(vp, tp, locMap, vmap, fr, a64, skipCsP, skipRawP);
    const xf = (stringp(vf) ? xaDwsResolveOneXloc(vf, tf, locMap, vmap, fr, a64, skipCsP, skipRawP) : null);
    if ((!(xp === null))) {
      const hasFb = al_bool((!(xf === null)));
      const fbIdx = al_wrap((idx + 1n));
      const fb = (al_truthy(hasFb) ? [fbIdx, nm, fi, ln, tf, xf, vf, null] : null);
      const rec = [idx, nm, fi, ln, tp, xp, vp, fb];
      const vm1 = mapPut(vm, vp, cons(idx, (vm.get(vp) ?? null)));
      const vm2 = (al_truthy(hasFb) ? mapPut(vm1, vf, cons(fbIdx, (vm1.get(vf) ?? null))) : vm1);
      return xaDwsResolveLocals(tail(locs), locMap, vmap, fr, valtbl, ubm, a64, skipCsP, skipRawP, (al_truthy(hasFb) ? al_wrap((idx + 2n)) : al_wrap((idx + 1n))), cons(rec, acc), vm2);
    } else if ((!(xf === null))) {
      const rec = [idx, nm, fi, ln, tf, xf, vf, null];
      return xaDwsResolveLocals(tail(locs), locMap, vmap, fr, valtbl, ubm, a64, skipCsP, skipRawP, al_wrap((idx + 1n)), cons(rec, acc), mapPut(vm, vf, cons(idx, (vm.get(vf) ?? null))));
    } else {
      return xaDwsResolveLocals(tail(locs), locMap, vmap, fr, valtbl, ubm, a64, skipCsP, skipRawP, idx, acc, vm);
    }
  }
}

/** Update `last-def` map (`vname -> seq`) for all names in `dnames` that appear in `vm`. */
export function xaDwsMarkDefs(dnames: unknown, vm: unknown, seq: unknown, lastDef: unknown): unknown {
  if ((dnames === null)) {
    return lastDef;
  } else {
    const v = head(dnames);
    return xaDwsMarkDefs(tail(dnames), vm, seq, (vm.has(v) ? mapPut(lastDef, v, seq) : lastDef));
  }
}

/** Match every instruction in `xs` against `dm`, producing `(list matched-list last-def-map rem-dm)` in program order. */
export function xaDwsMatchIrEx(xs: unknown, dm: unknown, vm: unknown, a64: unknown, seq: unknown, acc: unknown, lastDef: unknown): unknown {
  if ((xs === null)) {
    return [reverse(acc), lastDef, dm];
  } else {
    const ins = head(xs);
    if (al_truthy((al_truthy(a64) ? xaDwsA64NonInsP(ins) : (al_bool((!pairp(ins))) || al_eq(head(ins), 0n))))) {
      return xaDwsMatchIrEx(tail(xs), dm, vm, a64, al_wrap((seq + 1n)), cons(cons(ins, null), acc), lastDef);
    } else {
      const hit = xaDwsTakeEq((dm.get(ins) ?? null), ins, null);
      const info = ((hit === null) ? null : head(hit));
      const dm1 = ((hit === null) ? dm : mapPut(dm, ins, tail(hit)));
      const ld1 = (
        (pairp(info) &&
          pairp(tail(info)) &&
          (!(vm === null)) &&
          (!(al_truthy(xaDwsNofallIrP(ins, a64)))))
          ? xaDwsMarkDefs(tail(info), vm, seq, lastDef)
          : lastDef
      );
      return xaDwsMatchIrEx(tail(xs), dm1, vm, a64, al_wrap((seq + 1n)), cons(cons(ins, info), acc), ld1);
    }
  }
}

/** Match every instruction in `xs` against `dm`, producing `(matched-list . last-def-map)` in program order. */
export function xaDwsMatchIr(xs: unknown, dm: unknown, vm: unknown, a64: unknown, seq: unknown, acc: unknown, lastDef: unknown): unknown {
  const r = xaDwsMatchIrEx(xs, dm, vm, a64, seq, acc, lastDef);
  return cons(nth(0n, r), nth(1n, r));
}

/** Return destination register key `(kind . reg)` (`'gpr` or `'fpr`) of an AArch64 IR instruction, or nil. */
export function xaDwsA64DstReg(ins: unknown): unknown {
  if (((!pairp(ins)) || (!pairp(tail(ins))) || (!(numberp(nth(1n, ins)))))) {
    return null;
  } else {
    const op = head(ins);
    const rd = nth(1n, ins);
    if ((al_eq(op, sym("ldur-d")) ||
      al_eq(op, sym("ldr-d")) ||
      al_eq(op, sym("ldr-d-rx")) ||
      al_eq(op, sym("ldr-d-sx")) ||
      al_eq(op, sym("fmov-dd")) ||
      al_eq(op, sym("fmov-dx")) ||
      al_eq(op, sym("fadd-d")) ||
      al_eq(op, sym("fsub-d")) ||
      al_eq(op, sym("fmul-d")) ||
      al_eq(op, sym("fdiv-d")) ||
      al_eq(op, sym("fsqrt-d")) ||
      al_eq(op, sym("fneg-d")) ||
      al_eq(op, sym("fabs-d")) ||
      al_eq(op, sym("fmadd-d")) ||
      al_eq(op, sym("fmsub-d")) ||
      al_eq(op, sym("scvtf-dx")) ||
      al_eq(op, sym("fcsel-d")) ||
      al_eq(op, sym("fcvt-ds")))) {
      return cons(sym("fpr"), rd);
    } else if ((al_eq(op, sym("add-r")) ||
      al_eq(op, sym("sub-r")) ||
      al_eq(op, sym("and-r")) ||
      al_eq(op, sym("orr-r")) ||
      al_eq(op, sym("eor-r")) ||
      al_eq(op, sym("add-i")) ||
      al_eq(op, sym("sub-i")) ||
      al_eq(op, sym("mov-rr")) ||
      al_eq(op, sym("movz")) ||
      al_eq(op, sym("movn")) ||
      al_eq(op, sym("mul")) ||
      al_eq(op, sym("madd")) ||
      al_eq(op, sym("msub")) ||
      al_eq(op, sym("ubfm")) ||
      al_eq(op, sym("sbfm")) ||
      al_eq(op, sym("ldur-x")) ||
      al_eq(op, sym("ldr-x")) ||
      al_eq(op, sym("ldursw")) ||
      al_eq(op, sym("ldrsw-rx")) ||
      al_eq(op, sym("ldr-rx")) ||
      al_eq(op, sym("add-r-lsl")) ||
      al_eq(op, sym("add-r-lsr")) ||
      al_eq(op, sym("add-r-asr")) ||
      al_eq(op, sym("sub-r-lsl")) ||
      al_eq(op, sym("sub-r-lsr")) ||
      al_eq(op, sym("sub-r-asr")) ||
      al_eq(op, sym("and-r-lsl")) ||
      al_eq(op, sym("and-r-lsr")) ||
      al_eq(op, sym("and-r-asr")) ||
      al_eq(op, sym("orr-r-lsl")) ||
      al_eq(op, sym("orr-r-lsr")) ||
      al_eq(op, sym("orr-r-asr")) ||
      al_eq(op, sym("eor-r-lsl")) ||
      al_eq(op, sym("eor-r-lsr")) ||
      al_eq(op, sym("eor-r-asr")))) {
      return cons(sym("gpr"), rd);
    } else {
      return null;
    }
  }
}

/** Return destination location key `(kind . loc)` (`'mem`, `'gpr`, or `'xmm`) of an x86-64 IR instruction, or nil. */
export function xaDwsX64DstLoc(ins: unknown): unknown {
  if (((!pairp(ins)) || (!numberp(head(ins))) || (!pairp(tail(ins))))) {
    return null;
  } else {
    const op = head(ins);
    const a1 = nth(1n, ins);
    if ((((op === 3n) || (op === 96n) || (op === 115n) || (op === 136n) || (op === 142n)) &&
      numberp(a1) &&
      (a1 === 5n) &&
      pairp(tail(tail(ins))) &&
      numberp(nth(2n, ins)))) {
      return cons(sym("mem"), nth(2n, ins));
    } else if (((op === 76n) && pairp(tail(tail(ins))) && numberp(nth(2n, ins)))) {
      return cons(sym("gpr"), nth(2n, ins));
    } else if ((!numberp(a1))) {
      return null;
    } else if (((op === 79n) ||
      (op === 86n) ||
      (op === 87n) ||
      (op === 88n) ||
      (op === 89n) ||
      (op === 90n) ||
      (op === 92n) ||
      (op === 94n) ||
      (op === 95n) ||
      (op === 114n) ||
      (op === 116n) ||
      (op === 117n) ||
      (op === 118n) ||
      (op === 119n) ||
      (op === 152n) ||
      (op === 161n) ||
      (op === 168n) ||
      (op === 184n) ||
      (op === 185n) ||
      (op === 215n))) {
      return cons(sym("xmm"), a1);
    } else if (((op === 1n) ||
      (op === 2n) ||
      (op === 4n) ||
      (op === 11n) ||
      (op === 12n) ||
      (op === 14n) ||
      (op === 15n) ||
      (op === 16n) ||
      (op === 23n) ||
      (op === 24n) ||
      (op === 25n) ||
      (op === 26n) ||
      (op === 27n) ||
      (op === 31n) ||
      (op === 32n) ||
      (op === 33n) ||
      (op === 34n) ||
      (op === 35n) ||
      (op === 36n) ||
      (op === 37n) ||
      (op === 38n) ||
      (op === 56n) ||
      (op === 61n) ||
      (op === 62n) ||
      (op === 77n) ||
      (op === 80n) ||
      (op === 93n) ||
      (op === 120n) ||
      (op === 135n) ||
      (op === 141n) ||
      (op === 145n) ||
      (op === 148n))) {
      return cons(sym("gpr"), a1);
    } else {
      return null;
    }
  }
}

/** Return target-appropriate destination location key for `ins` (`a64` selects AArch64 vs x86-64). */
export function xaDwsDstKey(ins: unknown, a64: unknown): unknown {
  if (al_truthy(a64)) {
    return xaDwsA64DstReg(ins);
  } else {
    return xaDwsX64DstLoc(ins);
  }
}

/**
 * Build `vname -> xloc` map from resolved local records `rlocs` (including slot-7 fallbacks) so fused-def recovery
 * only matches instructions writing a variable's actual resolved home (`(mem . off)` / `(gpr . r)` / `(fpr|xmm . r)`).
 */
export function xaDwsVlocMap(rlocs: unknown, m: unknown): unknown {
  if ((rlocs === null)) {
    return m;
  } else {
    const rec = head(rlocs);
    const m1 = mapPut(m, al_at(rec, 6n), al_at(rec, 5n));
    const fb = ((al_len(rec) > 7n) ? al_at(rec, 7n) : null);
    const m2 = (vecp(fb) ? mapPut(m1, al_at(fb, 6n), al_at(fb, 5n)) : m1);
    return xaDwsVlocMap(tail(rlocs), m2);
  }
}

/** Collect missing `(src . vname)` pairs from `dnames` (in `vm`, absent from `last-def`, matching `rk`) onto `acc`. */
export function xaDwsA64MissDnames(dnames: unknown, src: unknown, vm: unknown, lastDef: unknown, vlocM: unknown, rk: unknown, acc: unknown): unknown {
  if ((dnames === null)) {
    return acc;
  } else {
    const v = head(dnames);
    return xaDwsA64MissDnames(tail(dnames), src, vm, lastDef, vlocM, rk, (
      (vm.has(v) && (!lastDef.has(v)) && ((vlocM === null) || al_equal((vlocM.get(v) ?? null), rk)))
        ? cons(cons(src, v), acc)
        : acc
    ));
  }
}

/** Collect missing `(src . vname)` entries from remaining unmatched `dm` bucket `es` onto `acc`. */
export function xaDwsA64RemBucket(es: unknown, vm: unknown, lastDef: unknown, vlocM: unknown, rk: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const info = tail(head(es));
    const src = (pairp(info) ? head(info) : null);
    const ms = (
      (pairp(info) && pairp(tail(info)))
        ? xaDwsA64MissDnames(tail(info), src, vm, lastDef, vlocM, rk, null)
        : null
    );
    return xaDwsA64RemBucket(tail(es), vm, lastDef, vlocM, rk, append(ms, acc));
  }
}

/** Index remaining unmatched defining instructions in `rem-dm` by destination key `(kind . loc)`. */
export function xaDwsA64RemByReg(ks: unknown, remDm: unknown, vm: unknown, lastDef: unknown, vlocM: unknown, a64: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const ins = head(ks);
    const es = (remDm.get(ins) ?? null);
    const rk = (pairp(es) ? xaDwsDstKey(ins, a64) : null);
    if ((!(rk === null))) {
      const ms = xaDwsA64RemBucket(es, vm, lastDef, vlocM, rk, null);
      return xaDwsA64RemByReg(tail(ks), remDm, vm, lastDef, vlocM, a64, ((ms === null) ? m : mapPut(m, rk, append(ms, (m.get(rk) ?? null)))));
    } else {
      return xaDwsA64RemByReg(tail(ks), remDm, vm, lastDef, vlocM, a64, m);
    }
  }
}

/** Collect variable names from `(src . vname)` list `ms` whose `src` falls in same file and `[lo-ln, hi-ln]` inclusive. */
export function xaDwsA64PickInSpan(ms: unknown, curSrc: unknown, nextSrc: unknown, acc: unknown): unknown {
  if (((ms === null) || (curSrc === null) || (nextSrc === null))) {
    return acc;
  } else {
    const it = head(ms);
    const s = head(it);
    const cf = xaDwsSrcFile(curSrc);
    const nf = xaDwsSrcFile(nextSrc);
    const cl = xaDwsSrcLine(curSrc);
    const nl = xaDwsSrcLine(nextSrc);
    const ok = (
      al_bool((!(s === null))) &&
      (
        al_bool((cf === nf)) &&
        (
          al_bool((xaDwsSrcFile(s) === cf)) &&
          (al_bool((cl <= nl)) && (al_bool((xaDwsSrcLine(s) >= cl)) && al_bool((xaDwsSrcLine(s) <= nl))))
        )
      )
    );
    return xaDwsA64PickInSpan(tail(ms), curSrc, nextSrc, (al_truthy(ok) ? cons(tail(it), acc) : acc));
  }
}

/**
 * Pick a unique matching variable from `(src . vname)` candidates `ms` using surrounding source locations `cur-src`
 * and `next-src`, preferring an exact file+line match, else a unique candidate within `[cur-line, next-line]`.
 */
export function xaDwsA64PickMiss(ms: unknown, curSrc: unknown, nextSrc: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((tail(ms) === null)) {
    return tail(head(ms));
  } else {
    const h1 = xaDwsA64PickBySrc(ms, curSrc, null);
    if ((pairp(h1) && (tail(h1) === null))) {
      return head(h1);
    } else {
      const h2 = xaDwsA64PickBySrc(ms, nextSrc, null);
      if ((pairp(h2) && (tail(h2) === null))) {
        return head(h2);
      } else {
        const h3 = xaDwsA64PickInSpan(ms, curSrc, nextSrc, null);
        if ((pairp(h3) && (tail(h3) === null))) {
          return head(h3);
        } else {
          return null;
        }
      }
    }
  }
}

/** Collect variable names from `(src . vname)` list `ms` whose `src` matches `want` (same file and line). */
export function xaDwsA64PickBySrc(ms: unknown, want: unknown, acc: unknown): unknown {
  if (((ms === null) || (want === null))) {
    return acc;
  } else {
    const it = head(ms);
    const s = head(it);
    const ok = (
      al_bool((!(s === null))) &&
      (
        al_bool((xaDwsSrcFile(s) === xaDwsSrcFile(want))) &&
        al_bool((xaDwsSrcLine(s) === xaDwsSrcLine(want)))
      )
    );
    return xaDwsA64PickBySrc(tail(ms), want, (al_truthy(ok) ? cons(tail(it), acc) : acc));
  }
}

/** Nearest non-nil statement `src` within the next `k` matched pairs. */
export function xaDwsA64NextSrc(pairs: unknown, k: unknown): unknown {
  if (((pairs === null) || (k <= 0n))) {
    return null;
  } else if ((pairp(tail(head(pairs))) && (!(head(tail(head(pairs))) === null)))) {
    return head(tail(head(pairs)));
  } else {
    return xaDwsA64NextSrc(tail(pairs), al_wrap((k - 1n)));
  }
}

/** Walk matched `(ins . info)` pairs to recover `last-def` entries for peephole-rewritten/fused defining ops. */
export function xaDwsA64FusedWalk(pairs: unknown, byReg: unknown, curSrc: unknown, seq: unknown, a64: unknown, lastDef: unknown): unknown {
  if ((pairs === null)) {
    return lastDef;
  } else {
    const p = head(pairs);
    const ins = head(p);
    const info = tail(p);
    const cur1 = ((pairp(info) && (!(head(info) === null))) ? head(info) : curSrc);
    const rk = ((info === null) ? xaDwsDstKey(ins, a64) : null);
    const ms = ((rk === null) ? null : (byReg.get(rk) ?? null));
    const v = ((ms === null) ? null : xaDwsA64PickMiss(ms, cur1, xaDwsA64NextSrc(tail(pairs), 4n)));
    const ld1 = (stringp(v) ? mapPut(lastDef, v, seq) : lastDef);
    return xaDwsA64FusedWalk(tail(pairs), byReg, cur1, al_wrap((seq + 1n)), a64, ld1);
  }
}

/** Recover `last-def` positions for locals whose defining instruction was copy-forwarded or fused by peephole. */
export function xaDwsRecoverFused(pairs: unknown, remDm: unknown, vm: unknown, lastDef: unknown, rlocs: unknown, a64: unknown): unknown {
  if (((vm === null) || (!mapp(remDm)) || (al_len(remDm) === 0n))) {
    return lastDef;
  } else {
    const vlocM = ((rlocs === null) ? null : xaDwsVlocMap(rlocs, new Map()));
    const byReg = xaDwsA64RemByReg(mapKeys(remDm), remDm, vm, lastDef, vlocM, a64, new Map());
    if ((al_len(byReg) === 0n)) {
      return lastDef;
    } else {
      return xaDwsA64FusedWalk(pairs, byReg, null, 0n, a64, lastDef);
    }
  }
}

/** Recover `last-def` positions for AArch64 locals whose defining instruction was copy-forwarded or fused by peephole. */
export function xaDwsA64RecoverFused(pairs: unknown, remDm: unknown, vm: unknown, lastDef: unknown): unknown {
  return xaDwsRecoverFused(pairs, remDm, vm, lastDef, null, true);
}

/** Build `seq -> (list of var-idxs)` map from `last-def` (`vname -> seq`) and `vm` (`vname -> idxs`). */
export function xaDwsSeqVars(vnames: unknown, vm: unknown, lastDef: unknown, m: unknown): unknown {
  if ((vnames === null)) {
    return m;
  } else {
    const v = head(vnames);
    const s = (lastDef.get(v) ?? null);
    return xaDwsSeqVars(tail(vnames), vm, lastDef, ((s === null) ? m : mapPut(m, s, append((vm.get(v) ?? null), (m.get(s) ?? null)))));
  }
}

/** Prepend `xdbg_vs_<fl>_<idx>` label instructions for each index in `idxs` onto reversed `acc`. */
export function xaDwsEmitVsLbls(idxs: unknown, fl: unknown, a64: unknown, acc: unknown): unknown {
  if ((idxs === null)) {
    return acc;
  } else {
    const lbl = xaDwJoin(["xdbg_vs_", fl, "_", numberToString(head(idxs))]);
    return xaDwsEmitVsLbls(tail(idxs), fl, a64, cons((al_truthy(a64) ? [sym("lbl"), lbl] : [0n, lbl]), acc));
  }
}

/** Build a statement or inline-site label name for `src`, updating `inl-ctx`: `(label-name . new-inl-ctx)`. */
export function xaDwsMkStmtLbl(fl: unknown, k: unknown, src: unknown, inlCtx: unknown): unknown {
  const chain = xaDwsSrcChain(src);
  if ((chain === null)) {
    return cons(xaDwJoin(["xdbg_", fl, "_", numberToString(k), "_", numberToString(xaDwsSrcPos(src))]), inlCtx);
  } else {
    const ir = xaDwsInternInl(chain, inlCtx);
    return cons(
      xaDwJoin(
        [
          "xdbg_",
          fl,
          "_",
          numberToString(k),
          "_",
          numberToString(xaDwsSrcPos(src)),
          "_i",
          numberToString(head(ir))
        ]
      ),
      tail(ir)
    );
  }
}

/**
 * Walk matched `(ins . info)` pairs, emitting statement/inline labels before instructions and `xdbg_vs_*` labels
 * after fall-through defining instructions. Resets inline chain when a real AIR-L instruction has `src = nil`
 * or when an unlabeled backend stub (`info = nil`) follows a no-fall-through terminator (`after-nf`).
 */
export function xaDwsEmitLabels(pairs: unknown, fl: unknown, cur: unknown, k: unknown, seq: unknown, svM: unknown, inlCtx: unknown, a64: unknown, afterNf: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return cons(reverse(acc), inlCtx);
  } else {
    const p = head(pairs);
    const ins = head(p);
    const info = tail(p);
    const isNon = (al_truthy(a64) ? xaDwsA64NonInsP(ins) : (al_bool((!pairp(ins))) || al_eq(head(ins), 0n)));
    const src0 = (pairp(info) ? head(info) : null);
    const curCh = xaDwsSrcChain(cur);
    const closeInl = (
      (!al_truthy(isNon))
        ? (
          pairp(curCh)
            ? (
              (pairp(info) && (src0 === null))
                ? true
                : (al_truthy(afterNf) ? al_bool((info === null)) : null)
            )
            : null
        )
        : null
    );
    const src = (al_truthy(closeInl) ? nth(1n, head(curCh)) : src0);
    const skipPre = (al_bool((!al_truthy(a64))) && (pairp(ins) && al_eq(head(ins), 150n)));
    const emitS = (
      al_bool((!al_truthy(skipPre))) &&
      (al_bool((!(src === null))) && al_bool((!(al_equal(src, cur)))))
    );
    const sr = (al_truthy(emitS) ? xaDwsMkStmtLbl(fl, k, src, inlCtx) : null);
    const acc1 = (
      al_truthy(emitS)
        ? cons(ins, cons((al_truthy(a64) ? [sym("lbl"), head(sr)] : [0n, head(sr)]), acc))
        : cons(ins, acc)
    );
    const inl1 = (al_truthy(emitS) ? tail(sr) : inlCtx);
    const cur1 = (al_truthy(emitS) ? src : cur);
    const k1 = (al_truthy(emitS) ? al_wrap((k + 1n)) : k);
    const nfP = ((!al_truthy(isNon)) ? xaDwsNofallIrP(ins, a64) : null);
    const vidxs = (((svM === null) || al_truthy(nfP)) ? null : (svM.get(seq) ?? null));
    const next150 = (
      al_bool((!al_truthy(a64))) &&
      (
        pairp(tail(pairs)) &&
        (pairp(head(head(tail(pairs)))) && al_eq(head(head(head(tail(pairs)))), 150n))
      )
    );
    const acc2 = ((pairp(vidxs) && (!al_truthy(next150))) ? xaDwsEmitVsLbls(vidxs, fl, a64, acc1) : acc1);
    return xaDwsEmitLabels(tail(pairs), fl, cur1, k1, al_wrap((seq + 1n)), svM, inl1, a64, (al_truthy(isNon) ? afterNf : nfP), acc2);
  }
}

/**
 * Final x86-64 IR labeling & `-g` metadata capture for one function: emits statement, inline-site, and local-var
 * start labels, stores resolved locals and interned inline chains in `cmod`'s `:dbg`, and resets checkpoints.
 */
export function xaDwsX64FinishFn(ir: unknown, dm: unknown, fnLbl: unknown, airLFn: unknown, locMap: unknown, vmap: unknown, fr: unknown, skipCsP: unknown, skipRawP: unknown, cmod: unknown): unknown {
  const d = xaCmodXcmdbg(cmod);
  if (((!vecp(d)) || (dm === null) || (!pairp(ir)))) {
    return cons(ir, xaDwsX64Reset(cmod));
  } else {
    const fl = (stringp(fnLbl) ? fnLbl : formatSexp(fnLbl));
    const lattr = xaAirVGetAttr(xaAirFnAttrs(airLFn), "dbg-locals");
    const ubm = ((lattr === null) ? null : xaDwsUnboxScan(airLFn));
    const lr = (
      (lattr === null)
        ? cons(null, null)
        : xaDwsResolveLocals(tail(lattr), locMap, vmap, fr, xaAirFnValtbl(airLFn), ubm, null, skipCsP, skipRawP, 0n, null, new Map())
    );
    const rlocs = head(lr);
    const vm = tail(lr);
    const mr = xaDwsMatchIrEx(tail(ir), dm, vm, null, 0n, null, new Map());
    const ld = xaDwsRecoverFused(nth(0n, mr), nth(2n, mr), vm, nth(1n, mr), rlocs, null);
    const svM = ((vm === null) ? null : xaDwsSeqVars(mapKeys(vm), vm, ld, new Map()));
    const inl0 = ((al_len(d) > 3n) ? al_at(d, 3n) : [1n, new Map(), new Map()]);
    const er = xaDwsEmitLabels(nth(0n, mr), fl, null, 0n, 0n, svM, inl0, null, null, null);
    const flm0 = ((al_len(d) > 4n) ? al_at(d, 4n) : new Map());
    const flm1 = ((rlocs === null) ? flm0 : mapPut(flm0, fl, rlocs));
    const cmod1 = xaCmodUpd(cmod, _dbg, [al_at(d, 0n), al_at(d, 1n), null, tail(er), flm1]);
    return cons(cons(head(ir), cons([0n, xaDwJoin(["xdbg_", fl, "_m"])], head(er))), cmod1);
  }
}

/** Final AArch64 IR labeling & `-g` metadata capture for one function (twin of `xa-dws-x64-finish-fn`). */
export function xaDwsA64FinishFn(ir: unknown, dmCmod: unknown, fnLbl: unknown, airLFn: unknown, locMap: unknown, vmap: unknown, fr: unknown, skipCsP: unknown, skipRawP: unknown, cmod: unknown, evP: unknown): unknown {
  const d0 = xaCmodXcmdbg(dmCmod);
  const dm = ((vecp(d0) && mapp(al_at(d0, 2n))) ? al_at(d0, 2n) : null);
  const d = xaCmodXcmdbg(cmod);
  if ((al_truthy(evP) || (!vecp(d)) || (dm === null) || (!pairp(ir)))) {
    return cons(ir, xaDwsX64Reset(cmod));
  } else {
    const fl = (stringp(fnLbl) ? fnLbl : formatSexp(fnLbl));
    const lattr = xaAirVGetAttr(xaAirFnAttrs(airLFn), "dbg-locals");
    const ubm = ((lattr === null) ? null : xaDwsUnboxScan(airLFn));
    const lr = (
      (lattr === null)
        ? cons(null, null)
        : xaDwsResolveLocals(tail(lattr), locMap, vmap, fr, xaAirFnValtbl(airLFn), ubm, true, skipCsP, skipRawP, 0n, null, new Map())
    );
    const rlocs = head(lr);
    const vm = tail(lr);
    const mr = xaDwsMatchIrEx(tail(ir), dm, vm, true, 0n, null, new Map());
    const ld = xaDwsRecoverFused(nth(0n, mr), nth(2n, mr), vm, nth(1n, mr), rlocs, true);
    const svM = ((vm === null) ? null : xaDwsSeqVars(mapKeys(vm), vm, ld, new Map()));
    const inl0 = ((al_len(d) > 3n) ? al_at(d, 3n) : [1n, new Map(), new Map()]);
    const er = xaDwsEmitLabels(nth(0n, mr), fl, null, 0n, 0n, svM, inl0, true, null, null);
    const flm0 = ((al_len(d) > 4n) ? al_at(d, 4n) : new Map());
    const flm1 = ((rlocs === null) ? flm0 : mapPut(flm0, fl, rlocs));
    const cmod1 = xaCmodUpd(cmod, _dbg, [al_at(d, 0n), al_at(d, 1n), null, tail(er), flm1]);
    return cons(cons(head(ir), head(er)), cmod1);
  }
}

/** True for a `-g` statement or marker label instruction. */
export function xaDwsDbgLabelP(ins: unknown): unknown {
  return (
    pairp(ins)
      ? (
        al_eq(head(ins), 0n)
          ? (
            pairp(tail(ins))
              ? (stringp(head(tail(ins))) ? xaDwPrefixP(head(tail(ins)), "xdbg_") : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * True when function IR `insts` carries `-g` statement labels (the marker label right after its entry label, which
 * may follow an entry align16/align32).
 */
export function xaDwsIrMarkedP(insts: unknown): unknown {
  if ((pairp(insts) &&
    pairp(head(insts)) &&
    (al_equal(head(insts), [51n]) || al_equal(head(insts), [191n])))) {
    return xaDwsIrMarkedP(tail(insts));
  } else {
    return (pairp(insts) ? (pairp(tail(insts)) ? xaDwsDbgLabelP(head(tail(insts))) : null) : null);
  }
}

/** True when the first non-`xdbg_*` item in `xs` is label `(0 lbl)`. */
export function xaDwsNextIsLblP(xs: unknown, lbl: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaDwsDbgLabelP(head(xs)))) {
    return xaDwsNextIsLblP(tail(xs), lbl);
  } else {
    return (
      pairp(head(xs)) &&
      (al_eq(head(head(xs)), 0n) && (pairp(tail(head(xs))) && al_equal(head(tail(head(xs))), lbl)))
    );
  }
}

/**
 * True when `ins` is a fallthrough jump `(7|8 L)` targeting the immediately following label `(0 L)`,
 * which `xa-peephole` / `xa-peephole-o2` elides so `-g` labels must anchor to the post-label instruction instead.
 */
export function xaDwsFallJmpP(ins: unknown, rest: unknown): unknown {
  return (
    pairp(ins)
      ? (
        (al_eq(head(ins), 7n) || al_eq(head(ins), 8n))
          ? (pairp(tail(ins)) ? xaDwsNextIsLblP(rest, head(tail(ins))) : null)
          : null
      )
      : null
  );
}

/**
 * Remove the statement labels of `xs`: `(stripped . anchors)`, anchors mapping instruction content to the
 * `(object . labels)` entries (program order) of the instructions they preceded.
 */
export function xaDwsSplit(xs: unknown, pend: unknown, acc: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), m);
  } else if (al_truthy(xaDwsDbgLabelP(head(xs)))) {
    return xaDwsSplit(tail(xs), cons(head(xs), pend), acc, m);
  } else if (((pend === null) ||
    (!pairp(head(xs))) ||
    al_eq(head(head(xs)), 0n) ||
    al_truthy(xaDwsFallJmpP(head(xs), tail(xs))))) {
    return xaDwsSplit(tail(xs), pend, cons(head(xs), acc), m);
  } else {
    const ins = head(xs);
    return xaDwsSplit(tail(xs), null, cons(ins, acc), mapPut(m, ins, append((m.get(ins) ?? null), [cons(ins, reverse(pend))])));
  }
}

/** Put the anchored labels of `m` back before their instruction objects in the peephole output `xs`. */
export function xaDwsMerge(xs: unknown, m: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if (((!pairp(ins)) || al_eq(head(ins), 0n))) {
      return xaDwsMerge(tail(xs), m, cons(ins, acc));
    } else {
      const hit = xaDwsTakeEq((m.get(ins) ?? null), ins, null);
      if ((hit === null)) {
        return xaDwsMerge(tail(xs), m, cons(ins, acc));
      } else {
        return xaDwsMerge(tail(xs), mapPut(m, ins, tail(hit)), cons(ins, xaRevPrepend(head(hit), acc)));
      }
    }
  }
}

/** Split leading `(51)`/`(191)` alignment ops off `insts`, returning `(rev-lead . rest)`. */
export function xaDwsSplitAlignPrefix(insts: unknown, acc: unknown): unknown {
  if ((pairp(insts) &&
    pairp(head(insts)) &&
    (al_equal(head(insts), [51n]) || al_equal(head(insts), [191n])))) {
    return xaDwsSplitAlignPrefix(tail(insts), cons(head(insts), acc));
  } else {
    return cons(acc, insts);
  }
}

/** The `-O2` (`o2` true) or `-O1` production peephole of marked IR `insts`, statement labels kept in place. */
export function xaDwsPeep(insts: unknown, o2: unknown): unknown {
  const ap = xaDwsSplitAlignPrefix(insts, null);
  const lead = head(ap);
  const body = tail(ap);
  const sp = xaDwsSplit(tail(tail(body)), null, null, new Map());
  const plain = cons(head(body), head(sp));
  const res = (al_truthy(o2) ? xaPeepholeO2(plain) : xaPeephole(plain));
  const out = (
    pairp(res)
      ? cons(head(res), cons(head(tail(body)), xaDwsMerge(tail(res), tail(sp), null)))
      : res
  );
  return xaRevPrepend(lead, out);
}

/**
 * Checkpoint at the end of an AArch64 block's separately lowered instructions: the first instruction fused into the
 * terminator when present, else the terminator's own position.
 */
export function xaDwsA64CkptEnd(insts: unknown, n: unknown, term: unknown, st: unknown): unknown {
  const d = xaCmodXcmdbg(nth(2n, st));
  if ((!vecp(d))) {
    return st;
  } else {
    const inB = al_bool((n < xaAirVNinsts(insts)));
    const ins = (al_truthy(inB) ? xaAirVInstAt(insts, n) : null);
    const src = ((al_truthy(inB) && (!(xaAirInstSrc(ins) === null))) ? xaAirInstSrc(ins) : (((!(term === null)) && (!(xaAirTermSrc(term) === null))) ? xaAirTermSrc(term) : null));
    const dns = (al_truthy(inB) ? xaDwsDstNames(xaAirInstDsts(ins), null) : null);
    if (((src === null) && (dns === null))) {
      return st;
    } else {
      return [
        nth(0n, st),
        nth(1n, st),
        xaCmodUpd(
          nth(2n, st),
          _dbg,
          xaDwsDbgWithCkpts(d, cons([nth(0n, st), nth(1n, st), src, dns], al_at(d, 2n)))
        )
      ];
    }
  }
}

/**
 * Store the freshly lowered AArch64 instruction -> position map `dm` in slot 2 of `cmod`'s `:dbg` vector so the
 * post-peephole pass can attach `xdbg_*` labels without changing `xa-be-a64-emit-fn-body-ex`'s return shape.
 */
export function xaDwsA64SaveMap(cmod: unknown, dm: unknown): unknown {
  const d = xaCmodXcmdbg(cmod);
  if ((!vecp(d))) {
    return cmod;
  } else {
    return xaCmodUpd(cmod, _dbg, xaDwsDbgWithCkpts(d, dm));
  }
}

/** True for an AArch64 IR entry that is a label, alignment directive or inline data word rather than an instruction. */
export function xaDwsA64NonInsP(ins: unknown): unknown {
  return (
    (!pairp(ins))
      ? true
      : (() => {
        const op = head(ins);
        return (
          al_eq(op, sym("lbl")) ||
          (
            al_eq(op, sym("align8")) ||
            (
              al_eq(op, sym("align16")) ||
              (
                al_eq(op, sym("align32")) ||
                (
                  al_eq(op, sym("zeros")) ||
                  (
                    al_eq(op, sym("u64")) ||
                    (al_eq(op, sym("u64-lbl")) || (al_eq(op, sym("bytes")) || al_eq(op, sym("air-mark"))))
                  )
                )
              )
            )
          )
        );
      })()
  );
}

/** Parse `xdbg_<fn>_<k>_<src>` or `xdbg_<fn>_<k>_<src>_i<id>`: `#(k src inl-id)`, or nil for any other label. */
export function xaDwsParseLabel(l: unknown): unknown {
  if (((!(stringp(l) && al_truthy(xaDwPrefixP(l, "xdbg_")))) || al_truthy(xaDwPrefixP(l, "xdbg_vs_")))) {
    return null;
  } else {
    const u2 = xaDwsLastUs(l, al_wrap((al_len(l) - 1n)));
    const hasI = (
      al_bool((u2 > 5n)) &&
      (al_bool((al_wrap((u2 + 2n)) < al_len(l))) && al_bool((al_at(l, al_wrap((u2 + 1n))) === 105n)))
    );
    const inlId = (al_truthy(hasI) ? xaDwDigits(l, al_wrap((u2 + 2n))) : 0n);
    const endS = (al_truthy(hasI) ? u2 : al_len(l));
    const us = (al_truthy(hasI) ? xaDwsLastUs(l, al_wrap((u2 - 1n))) : u2);
    const uk = ((us > 0n) ? xaDwsLastUs(l, al_wrap((us - 1n))) : -1n);
    if (((inlId === null) || (uk < 5n))) {
      return null;
    } else {
      const k = xaDwDigits(al_sub(l, al_wrap((uk + 1n)), us), 0n);
      const src = xaDwDigits(al_sub(l, al_wrap((us + 1n)), endS), 0n);
      if (((k === null) || (src === null))) {
        return null;
      } else {
        return [k, src, inlId];
      }
    }
  }
}

/** Parse `xdbg_vs_<fn>_<idx>`: `(fn . idx)`, or nil for any other label. */
export function xaDwsParseVsLabel(l: unknown): unknown {
  if ((!(stringp(l) && al_truthy(xaDwPrefixP(l, "xdbg_vs_"))))) {
    return null;
  } else {
    const u = xaDwsLastUs(l, al_wrap((al_len(l) - 1n)));
    if ((u <= 8n)) {
      return null;
    } else {
      const idx = xaDwDigits(l, al_wrap((u + 1n)));
      if ((idx === null)) {
        return null;
      } else {
        return cons(al_sub(l, 8n, u), idx);
      }
    }
  }
}

/** Index of the last `_` at or before `i`, or -1. */
export function xaDwsLastUs(s: unknown, i: unknown): unknown {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === 95n)) {
    return i;
  } else {
    return xaDwsLastUs(s, al_wrap((i - 1n)));
  }
}

/**
 * Address -> `#(k src inl-id)` map of the `xdbg_*` statement labels of `lbls` in `[lo, hi)`; at one address the
 * label with the larger k (the later one, which the following bytes belong to) wins.
 */
export function xaDwsLabelMap(lbls: unknown, tbl: unknown, lo: unknown, hi: unknown, m: unknown): unknown {
  if ((lbls === null)) {
    return m;
  } else {
    const l = head(lbls);
    const ks = xaDwsParseLabel(l);
    const a = ((ks === null) ? null : xaDwLblAddr((tbl.get(l) ?? null)));
    const old = (numberp(a) ? (m.get(a) ?? null) : null);
    return xaDwsLabelMap(tail(lbls), tbl, lo, hi, (
      (numberp(a) && (a >= lo) && (a < hi) && ((old === null) || (al_at(ks, 0n) > al_at(old, 0n))))
        ? mapPut(m, a, ks)
        : m
    ));
  }
}

/** Ascending `(addr . src)` statement rows from the final label table `tbl`, code range `[lo, hi)`. */
export function xaDwsLabelRows(tbl: unknown, lo: unknown, hi: unknown): unknown {
  const m = xaDwsLabelMap(mapKeys(tbl), tbl, lo, hi, new Map());
  return xaDwsRowsOf(xaDwcIsort(mapKeys(m)), m, null);
}

/** `(addr . src)` of the ascending addresses `as` from the address -> `#(k src inl-id)` map `m`. */
export function xaDwsRowsOf(as: unknown, m: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else {
    return xaDwsRowsOf(tail(as), m, cons(cons(head(as), al_at((m.get(head(as)) ?? null), 1n)), acc));
  }
}

/** Collect `fn-lbl -> (idx -> addr)` map from `xdbg_vs_<fn>_<idx>` labels in `tbl` within `[lo, hi)`. */
export function xaDwsVarStarts(lbls: unknown, tbl: unknown, lo: unknown, hi: unknown, m: unknown): unknown {
  if ((lbls === null)) {
    return m;
  } else {
    const l = head(lbls);
    const vs = xaDwsParseVsLabel(l);
    const a = ((vs === null) ? null : xaDwLblAddr((tbl.get(l) ?? null)));
    if ((numberp(a) && (a >= lo) && (a < hi))) {
      const fn = head(vs);
      const sub = (m.get(fn) ?? null);
      const sub1 = mapPut((mapp(sub) ? sub : new Map()), tail(vs), a);
      return xaDwsVarStarts(tail(lbls), tbl, lo, hi, mapPut(m, fn, sub1));
    } else {
      return xaDwsVarStarts(tail(lbls), tbl, lo, hi, m);
    }
  }
}

/**
 * Build per-function inline span trees from `tbl` and `id->chain` (`inl-map`): returns `fn-start-addr -> tree-list`.
 * Each tree node is `#(callee call-file call-line low-pc high-pc children)`.
 */
export function xaDwsInlineSpans(tbl: unknown, inlMap: unknown, ufs: unknown, lo: unknown, hi: unknown): unknown {
  if (((inlMap === null) || (al_len(inlMap) === 0n))) {
    return new Map();
  } else {
    const m = xaDwsLabelMap(mapKeys(tbl), tbl, lo, hi, new Map());
    const as = xaDwcIsort(mapKeys(m));
    return xaDwsInlFns(ufs, as, m, inlMap, new Map());
  }
}

/** Build inline span trees for each user function record `fs`, advancing through ascending label addresses `as`. */
export function xaDwsInlFns(fs: unknown, as: unknown, m: unknown, inlMap: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const f = head(fs);
    const flo = al_at(f, 0n);
    const fhi = al_at(f, 1n);
    const as1 = xaDwsSkipBelow(as, flo);
    const segs = xaDwsFnInlSegs(as1, fhi, m, inlMap, null);
    const tree = xaDwsInlBuildLevel(segs, 0n, null);
    return xaDwsInlFns(tail(fs), as1, m, inlMap, ((tree === null) ? acc : mapPut(acc, flo, tree)));
  }
}

/** Skip addresses strictly below `lo`. */
export function xaDwsSkipBelow(as: unknown, lo: unknown): unknown {
  if ((pairp(as) && (head(as) < lo))) {
    return xaDwsSkipBelow(tail(as), lo);
  } else {
    return as;
  }
}

/** Collect `(seg-lo seg-hi chain)` segments inside one function `[flo, fhi)` from ascending label addresses `as`. */
export function xaDwsFnInlSegs(as: unknown, fhi: unknown, m: unknown, inlMap: unknown, acc: unknown): unknown {
  if (((as === null) || (head(as) >= fhi))) {
    return reverse(acc);
  } else {
    const a = head(as);
    const nxt = ((pairp(tail(as)) && (head(tail(as)) < fhi)) ? head(tail(as)) : fhi);
    const id = al_at((m.get(a) ?? null), 2n);
    const ch = ((id > 0n) ? (inlMap.get(id) ?? null) : null);
    return xaDwsFnInlSegs(tail(as), fhi, m, inlMap, ((a < nxt) ? cons([a, nxt, ch], acc) : acc));
  }
}

/** Build nested inline children at `depth` (capped at depth 8 so nesting always terminates cleanly). */
export function xaDwsInlBuildKids(gsegs: unknown, depth: unknown): unknown {
  if ((depth >= 8n)) {
    return null;
  } else {
    return xaDwsInlBuildLevel(gsegs, depth, null);
  }
}

/** Group contiguous segments at inline depth `depth` into `#(callee call-file call-line lo hi children)` nodes. */
export function xaDwsInlBuildLevel(segs: unknown, depth: unknown, acc: unknown): unknown {
  if ((segs === null)) {
    return reverse(acc);
  } else {
    const s = head(segs);
    const ch = al_at(s, 2n);
    const frame = xaDwsNthOrNil(ch, depth);
    if ((frame === null)) {
      return xaDwsInlBuildLevel(tail(segs), depth, acc);
    } else {
      const grp = xaDwsTakeSameFrame(segs, depth, frame, null);
      const gsegs = head(grp);
      const rest = tail(grp);
      const glo = al_at(head(gsegs), 0n);
      const ghi = al_at(xaDwLast(gsegs), 1n);
      const kids = xaDwsInlBuildKids(gsegs, al_wrap((depth + 1n)));
      const cpos = nth(1n, frame);
      return xaDwsInlBuildLevel(rest, depth, (
        (glo < ghi)
          ? cons([head(frame), xaDwsSrcFile(cpos), xaDwsSrcLine(cpos), glo, ghi, kids], acc)
          : acc
      ));
    }
  }
}

/** Element `n` of list `xs`, or nil if out of range. */
export function xaDwsNthOrNil(xs: unknown, n: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((n === 0n)) {
    return head(xs);
  } else {
    return xaDwsNthOrNil(tail(xs), al_wrap((n - 1n)));
  }
}

/** Take leading contiguous segments in `segs` whose frame at `depth` equals `frame`: `(taken . remaining)`. */
export function xaDwsTakeSameFrame(segs: unknown, depth: unknown, frame: unknown, acc: unknown): unknown {
  if ((segs === null)) {
    return cons(reverse(acc), null);
  } else {
    const s = head(segs);
    if ((al_equal(xaDwsNthOrNil(al_at(s, 2n), depth), frame) &&
      ((acc === null) || (al_at(head(acc), 1n) === al_at(s, 0n))))) {
      return xaDwsTakeSameFrame(tail(segs), depth, frame, cons(s, acc));
    } else {
      return cons(reverse(acc), segs);
    }
  }
}

