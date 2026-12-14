// [Alien pure view (ts) | 86 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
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
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Builtin dispatch `cond` shared by the Go, Erlang and C++20 shards: a row `(helper arity name...)` becomes
 * `((and <hn names> <n arity>) (call-fn pre suf call-args...))`, any other clause passes through unchanged.
 */
// macro
export function xarCgeMCond(hn: unknown, n: unknown, call: unknown, ...clauses: readonly unknown[]): unknown {
  const rowP = ((c) => {
    return (stringp(head(c)) || (pairp(head(c)) && stringp(head(head(c)))));
  });
  const eqs = ((self, ns, acc) => {
    if ((ns === null)) {
      return reverse(acc);
    } else {
      return self(self, tail(ns), cons([sym("equal"), hn, head(ns)], acc));
    }
  });
  const expand = ((c) => {
    if ((!al_truthy(rowP(c)))) {
      return c;
    } else {
      const h = head(c);
      const k = head(tail(c));
      const ts = eqs(eqs, tail(tail(c)), null);
      const nt = ((tail(ts) === null) ? head(ts) : cons(sym("or"), ts));
      const ar = (numberp(k) ? [sym("fx="), n, k] : [sym("fx>="), n, head(tail(k))]);
      const pre = (stringp(h) ? (h + "(") : head(h));
      const suf = (stringp(h) ? ")" : head(tail(h)));
      return [[sym("and"), nt, ar], cons(head(call), cons(pre, cons(suf, tail(call))))];
    }
  });
  const walk = ((self, cs, acc) => {
    if ((cs === null)) {
      return reverse(acc);
    } else {
      return self(self, tail(cs), cons(expand(head(cs)), acc));
    }
  });
  return cons(sym("cond"), walk(walk, clauses, null));
}

/**
 * Define each wrapped form twice, once per Go and C++20 backend: `xar-L-` symbols become `xar-go-` / `xar-cpp-`
 * and `(xar-L-pick go-form cpp-form)` keeps only the backend's own form, so identical helpers live once.
 */
// macro
export function xarCgeMTwin(...forms: readonly unknown[]): unknown {
  const walk = ((self, x, lang, idx) => {
    if ((symbolp(x) && (!(x === null)))) {
      const s = al_str(x);
      if (((al_len(s) > 6n) && al_truthy(stringEqAt(stringDowncase(s), 0n, "xar-l-")))) {
        return stringToSymbol(("xar-" + lang + "-" + al_sub(s, 6n, al_len(s))));
      } else {
        return x;
      }
    } else if (pairp(x)) {
      if (al_eq(head(x), sym("xar-l-pick"))) {
        return self(self, ((idx === 0n) ? head(tail(x)) : head(tail(tail(x)))), lang, idx);
      } else {
        return cons(self(self, head(x), lang, idx), self(self, tail(x), lang, idx));
      }
    } else {
      return x;
    }
  });
  const each = ((self, fs, acc) => {
    if ((fs === null)) {
      return reverse(acc);
    } else {
      return self(self, tail(fs), cons(walk(walk, head(fs), "cpp", 1n), cons(walk(walk, head(fs), "go", 0n), acc)));
    }
  });
  return cons(sym("progn"), each(each, forms, null));
}

/**
 * Selective prelude builder shared by the Go, Erlang and C++20 shards: each `(keys snippet...)` entry emits its
 * concatenated snippet only when the `used` set has one of `keys` (a string or a list of strings).
 */
// macro
export function xarCgeMPrelude(used: unknown, ...entries: readonly unknown[]): unknown {
  const hasAny = ((self, ks, acc) => {
    if ((ks === null)) {
      return reverse(acc);
    } else {
      return self(self, tail(ks), cons([sym("has"), used, head(ks)], acc));
    }
  });
  const entry = ((e) => {
    const ks = (stringp(head(e)) ? [head(e)] : head(e));
    const ts = hasAny(hasAny, ks, null);
    const test = ((tail(ts) === null) ? head(ts) : cons(sym("or"), ts));
    const body = ((tail(tail(e)) === null) ? head(tail(e)) : cons(sym("cat"), tail(e)));
    return [sym("if"), test, body, ""];
  });
  const walk = ((self, es, acc) => {
    if ((es === null)) {
      return reverse(acc);
    } else {
      return self(self, tail(es), cons(entry(head(es)), acc));
    }
  });
  return cons(sym("cat"), walk(walk, entries, null));
}

/** Flush the pending unescaped run `s[seg..i)` onto the reversed escape-loop accumulator (shared by Go, Erlang and C++20). */
// local
function xarCgeFlush(s: unknown, seg: unknown, i: unknown, acc: unknown): unknown {
  if ((i > seg)) {
    return cons(al_sub(s, seg, i), acc);
  } else {
    return acc;
  }
}

/** Build tab indentation strings in 4-tab chunks for Go nesting depths beyond the fast-path cache. */
export function xarGoTabsLoop(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else if ((n >= 4n)) {
    return xarGoTabsLoop(al_wrap((n - 4n)), cons("\t\t\t\t", acc));
  } else {
    return xarGoTabsLoop(al_wrap((n - 1n)), cons("\t", acc));
  }
}

/** Return gofmt-style tab indentation for a Go nesting level, fast-pathing depths 0..6 and capping at 256 tabs. */
export function xarGoIndent(lvl: unknown): unknown {
  const clvl = ((lvl > 256n) ? 256n : lvl);
  switch (clvl) {
    case 0n:
    {
      return "";
    }
    case 1n:
    {
      return "\t";
    }
    case 2n:
    {
      return "\t\t";
    }
    case 3n:
    {
      return "\t\t\t";
    }
    case 4n:
    {
      return "\t\t\t\t";
    }
    case 5n:
    {
      return "\t\t\t\t\t";
    }
    case 6n:
    {
      return "\t\t\t\t\t\t";
    }
    default:
    {
      return xarGoTabsLoop(clvl, null);
    }
  }
}

/** Format a byte as a two-digit Go `\xNN` escape for ASCII control bytes or invalid UTF-8 sequences. */
export function xarGoHexByte(cc: unknown): unknown {
  return ("\\x" + xarHexNibble(((cc >> 4n) & 15n)) + xarHexNibble((cc & 15n)));
}

xarCgeMTwin(def_2(
  xarLEscAscii,
  cc(),
  (() => {
    switch (cc) {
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
      case 34n:
      {
        return "\\\"";
      }
      case 92n:
      {
        return "\\\\";
      }
      default:
      {
        return (xarLPick(xarLHexByte, xarLOctByte))(cc);
      }
    }
  })()
));

/**
 * Go double-quoted string literal: valid UTF-8 passes verbatim, ASCII ctrl/quote/backslash
 * and any non-UTF-8 raw byte are escaped as \n/\r/\t/\"/\\/\xNN (100% lossless in Go).
 */
export function xarGoEscapeStrLoop(s: unknown, i: unknown, n: unknown, seg: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return bytesConcat(cons("\"", reverse(cons("\"", xarCgeFlush(s, seg, i, acc)))));
  } else {
    const cc = al_at(s, i);
    if ((cc < 128n)) {
      if (((cc === 34n) || (cc === 92n) || (cc < 32n) || (cc === 127n))) {
        return xarGoEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xarGoEscAscii(cc), xarCgeFlush(s, seg, i, acc)));
      } else {
        return xarGoEscapeStrLoop(s, al_wrap((i + 1n)), n, seg, acc);
      }
    } else {
      const k = xarUtf8SeqLen(s, i, n);
      if ((k > 0n)) {
        return xarGoEscapeStrLoop(s, al_wrap((i + k)), n, seg, acc);
      } else {
        return xarGoEscapeStrLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xarGoHexByte(cc), xarCgeFlush(s, seg, i, acc)));
      }
    }
  }
}

/** Wrap a byte string in a lossless Go double-quoted literal, preserving valid UTF-8 and escaping raw bytes. */
export function xarGoEscapeStr(s: unknown): unknown {
  return xarGoEscapeStrLoop(s, 0n, al_len(s), 0n, null);
}

/**
 * Ensure final Go source has zero raw NUL bytes and zero invalid UTF-8 bytes anywhere
 * (including comments/docblocks/annotations).
 */
export function xarGoFixUtf8Loop(s: unknown, i: unknown, n: unknown, seg: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return bytesConcat(reverse(((n > seg) ? cons(al_sub(s, seg, n), acc) : acc)));
  } else {
    const cc = al_at(s, i);
    if ((cc === 0n)) {
      return xarGoFixUtf8Loop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons("?", xarCgeFlush(s, seg, i, acc)));
    } else if ((cc < 128n)) {
      return xarGoFixUtf8Loop(s, al_wrap((i + 1n)), n, seg, acc);
    } else {
      const k = xarUtf8SeqLen(s, i, n);
      if ((k > 0n)) {
        return xarGoFixUtf8Loop(s, al_wrap((i + k)), n, seg, acc);
      } else {
        return xarGoFixUtf8Loop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons("?", xarCgeFlush(s, seg, i, acc)));
      }
    }
  }
}

/** Replace NUL and invalid UTF-8 bytes in rendered Go output with `?` so `gofmt` accepts comments and annotations. */
export function xarGoFixUtf8(s: unknown): unknown {
  return xarGoFixUtf8Loop(s, 0n, al_len(s), 0n, null);
}

/** Return the set of Go reserved keywords that mangled identifiers must avoid colliding with. */
export function xarGoKwMap(): ReadonlyMap<unknown, unknown> {
  return xarListToSet(
    [
      "break",
      "case",
      "chan",
      "const",
      "continue",
      "default",
      "defer",
      "else",
      "fallthrough",
      "for",
      "func",
      "go",
      "goto",
      "if",
      "import",
      "interface",
      "map",
      "package",
      "range",
      "return",
      "select",
      "struct",
      "switch",
      "type",
      "var"
    ]
  );
}

/** List all `al*` runtime helper functions that the selective Go prelude can emit on demand. */
export function xarGoHelperNames(): XarStrlist {
  return [
    "alSym",
    "alTruthy",
    "alAnd",
    "alOr",
    "alEq",
    "alEqual",
    "alDiv",
    "alMod",
    "alWrap",
    "alShl",
    "alShr",
    "alAt",
    "alVecRef",
    "alVecGetOr",
    "alVecFromList",
    "alVecSum",
    "alLen",
    "alSub",
    "alInt",
    "alStr",
    "alCat",
    "alCons",
    "alHead",
    "alListHeadOr",
    "alTail",
    "alIsPair",
    "alIsVec",
    "alList",
    "alGet",
    "alMapGetOr",
    "alMapFold",
    "alPut",
    "alHas",
    "alDel",
    "alNarrow",
    "alSliceHeadOpt",
    "alApply",
    "alAssert",
    "alBigInt",
    "alNaN",
    "alInf",
    "alNegZero",
    "alCatchReturn",
    "alReturnVal",
    "alF64Fma",
    "alF32Fma",
    "alF64Floor",
    "alF64Ceil",
    "alF64Trunc",
    "alF16Widen",
    "alF16Narrow",
    "alFuture",
    "alForce",
    "alRecv",
    "alRecvTimeout",
    "alQuasiquote",
    "alUnquote",
    "alUnquoteSplice",
    "alValues"
  ];
}

/** Return Go predeclared types, constants, builtins, and renderer helpers that user definitions must not shadow. */
export function xarGoInternalNames(): XarStrset {
  return xarListToSet(
    xarAppendFast(
      [
        "AlSym",
        "AlPid",
        "AlPair",
        "alMath",
        "any",
        "bool",
        "byte",
        "comparable",
        "complex64",
        "complex128",
        "error",
        "float32",
        "float64",
        "int",
        "int8",
        "int16",
        "int32",
        "int64",
        "rune",
        "string",
        "uint",
        "uint8",
        "uint16",
        "uint32",
        "uint64",
        "uintptr",
        "true",
        "false",
        "iota",
        "nil",
        "append",
        "cap",
        "clear",
        "close",
        "complex",
        "copy",
        "delete",
        "imag",
        "len",
        "make",
        "max",
        "min",
        "new",
        "panic",
        "print",
        "println",
        "real",
        "recover"
      ],
      xarGoHelperNames()
    )
  );
}

/** Map Lisp punctuation (`?`, `!`, `+`, `/`, etc.) to readable camelCase tokens for Go identifiers. */
export function xarGoSanSpecial(cc: unknown): unknown {
  switch (cc) {
    case 63n:
    {
      return "P";
    }
    case 33n:
    {
      return "Bang";
    }
    case 35n:
    {
      return "Hash";
    }
    case 43n:
    {
      return "Plus";
    }
    case 42n:
    {
      return "Star";
    }
    case 47n:
    {
      return "Div";
    }
    case 60n:
    {
      return "Lt";
    }
    case 62n:
    {
      return "Gt";
    }
    case 61n:
    {
      return "Eq";
    }
    case 46n:
    {
      return "Dot";
    }
    case 58n:
    {
      return "_";
    }
    default:
    {
      return "_";
    }
  }
}

/** Convert raw Alien symbol bytes into lowerCamelCase Go identifier chunks, translating `->` to `to`/`To`. */
export function xarGoSanLoop(s: unknown, i: unknown, n: unknown, capNext: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const cc = al_at(s, i);
    if (((cc === 45n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 62n))) {
      const tok = ((acc === null) ? "to" : "To");
      return xarGoSanLoop(s, al_wrap((i + 2n)), n, true, cons(tok, acc));
    } else if ((cc === 45n)) {
      return xarGoSanLoop(s, al_wrap((i + 1n)), n, al_bool((!(acc === null))), ((acc === null) ? cons("_", acc) : acc));
    } else if (al_truthy(xarIsAlnumOrUnder(cc))) {
      const ch = ((al_truthy(capNext) && (cc >= 97n) && (cc <= 122n)) ? xarCapCc(cc) : bytesByte(cc));
      return xarGoSanLoop(s, al_wrap((i + 1n)), n, null, cons(ch, acc));
    } else {
      return xarGoSanLoop(s, al_wrap((i + 1n)), n, null, cons(xarGoSanSpecial(cc), acc));
    }
  }
}

xarCgeMTwin(def_2(
  xarLAllUnderP,
  s(i, n),
  ((i >= n) ? true : ((al_at(s, i) === 95n) ? xarLAllUnderP(s, al_wrap((i + 1n)), n) : null))
));

/** Ensure a Go identifier is non-empty, not underscore-only, does not start with a digit, and appends `_` on keyword collisions. */
export function xarGoFixHead(s: unknown, kw: unknown): unknown {
  const s1 = (((al_len(s) === 0n) || al_truthy(xarGoAllUnderP(s, 0n, al_len(s)))) ? "v_" : s);
  const c0 = al_at(s1, 0n);
  const s2 = (((c0 >= 48n) && (c0 <= 57n)) ? ("_" + s1) : s1);
  if (kw.has(s2)) {
    return (s2 + "_");
  } else {
    return s2;
  }
}

xarCgeMTwin(def_2(
  xarLFmtModSegs,
  segs(kw, acc),
  (
    (segs === null)
      ? reverse(acc)
      : xarLFmtModSegs(tail(segs), kw, cons(xarLSanitizeIdent(head(segs), kw), acc))
  )
));

xarCgeMTwin(def_2(
  xarLFmtModPath,
  modraw(kw),
  (() => {
    const segs = xarSplitDotLoop(modraw, 0n, al_len(modraw), 0n, null);
    const fsegs = xarLFmtModSegs(segs, kw, null);
    return stringJoin(fsegs, xarLPick(".", "::"));
  })()
));

/** Compute the base lowerCamelCase Go identifier for a raw symbol, preserving qualified `mod/member` paths when valid. */
export function xarGoSanitizeIdentBase(raw: unknown, kw: unknown): unknown {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const n = al_len(raw);
    const sl = (
      (al_equal(raw, "/") ||
        al_equal(raw, "fx/") ||
        al_equal(raw, "f64/") ||
        (bytesFindByte(raw, 0n, 47n) < 0n))
        ? -1n
        : xarLastSlashLoop(raw, 0n, n, -1n)
    );
    if (((sl > 0n) &&
      (al_wrap((sl + 1n)) < n) &&
      al_truthy(xarQualPrefixOk(raw, al_sub(raw, 0n, sl), kw)))) {
      const pfx = al_sub(raw, 0n, sl);
      const mem = al_sub(raw, al_wrap((sl + 1n)), n);
      return (xarGoFmtModPath(pfx, kw) + "." + xarGoSanitizeIdent(mem, kw));
    } else {
      return xarGoFixHead(xarGoSanLoop(raw, 0n, n, null, null), kw);
    }
  }
}

xarCgeMTwin(def_2(
  xarLSanitizeIdent,
  raw(kw),
  (
    al_equal(raw, "_")
      ? "_"
      : (() => {
        const sc = (kw.get(sym("scache")) ?? null);
        const hit = ((sc === null) ? null : (sc.get(raw) ?? null));
        if ((!(hit === null))) {
          return hit;
        } else {
          const mg = (kw.get(("mg: " + raw)) ?? null);
          if ((!(mg === null))) {
            return mg;
          } else {
            return xarLSanitizeIdentBase(raw, kw);
          }
        }
      })()
  )
), def_2(
  xarLPascalIdent,
  raw(kw),
  (() => {
    const base = xarPascalLoop(raw, 0n, al_len(raw), true, null);
    return xarLFixHead(base, kw);
  })()
));

/** Uppercase an ASCII leading lowercase letter so Go struct fields are exported. */
export function xarGoUcfirst(s: unknown): unknown {
  if ((al_len(s) === 0n)) {
    return "_";
  } else {
    const c0 = al_at(s, 0n);
    if (((c0 >= 97n) && (c0 <= 122n))) {
      return (bytesByte(al_wrap((c0 - 32n))) + al_sub(s, 1n, al_len(s)));
    } else {
      return s;
    }
  }
}

/** Format an Alien struct or ADT variant field name as an exported PascalCase Go field identifier. */
export function xarGoFieldName(raw: unknown, kw: unknown): unknown {
  const base = xarGoSanitizeIdent(raw, kw);
  if (al_equal(base, "_")) {
    return "_";
  } else {
    return xarGoFixHead(xarGoUcfirst(base), kw);
  }
}

/** Collect user-defined function and macro names across top-level and module forms to guard Go predeclared/helper names. */
export function xarGoUserDefsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const f = head(stk);
    const rest = tail(stk);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarGoUserDefsLoop(rest, acc);
    } else if (((al_eq(head(f), sym("def")) ||
        al_eq(head(f), sym("defun")) ||
        al_eq(head(f), sym("def-")) ||
        al_eq(head(f), sym("defun-local"))) &&
      pairp(tail(f)) &&
      al_truthy(xarFnHdrP(head(tail(f)))))) {
      const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
      return xarGoUserDefsLoop(rest, mapPut(acc, fraw, true));
    } else if ((al_eq(head(f), sym("defmacro")) && pairp(tail(f)) && symbolp(head(tail(f))))) {
      return xarGoUserDefsLoop(rest, mapPut(acc, al_str(head(tail(f))), true));
    } else if ((al_eq(head(f), sym("module")) && pairp(tail(f)))) {
      return xarGoUserDefsLoop(xarAppendFast(tail(tail(f)), rest), acc);
    } else {
      return xarGoUserDefsLoop(rest, acc);
    }
  }
}

xarCgeMTwin(def_2(
  xarLMangleBasesAndMap,
  names(kw, bases, bmap),
  (
    (names === null)
      ? [bases, bmap]
      : (() => {
        const raw = head(names);
        const b = xarLSanitizeIdentBase(raw, kw);
        return xarLMangleBasesAndMap(tail(names), kw, mapPut(bases, b, true), mapPut(bmap, raw, b));
      })()
  )
), def_2(
  xarLMangleAssign2,
  names(kw, bases, bmap, taken, ov, scache, udefs),
  (
    (names === null)
      ? [taken, ov, scache]
      : (() => {
        const raw = head(names);
        const b = (bmap.get(raw) ?? null);
        const ownerOk = (
          al_equal((taken.get(b) ?? null), sym("internal")) &&
          al_bool(((udefs.get(raw) ?? null) === null))
        );
        const cacheable = al_bool((bytesFindByte(raw, 0n, 47n) < 0n));
        if ((al_equal(raw, "_") || (!taken.has(b)) || al_truthy(ownerOk))) {
          return xarLMangleAssign2(
            tail(names),
            kw,
            bases,
            bmap,
            mapPut(taken, b, raw),
            ov,
            (al_truthy(cacheable) ? mapPut(scache, raw, b) : scache),
            udefs
          );
        } else {
          const cand = xarMangleFresh(b, 2n, taken, bases);
          return xarLMangleAssign2(
            tail(names),
            kw,
            bases,
            bmap,
            mapPut(taken, cand, raw),
            mapPut(ov, ("mg: " + raw), cand),
            (al_truthy(cacheable) ? mapPut(scache, raw, cand) : scache),
            udefs
          );
        }
      })()
  )
));

/** Build the per-program Go keyword, `scache`, and injective mangling map preventing symbol, builtin, and helper collisions. */
export function xarGoBuildMangle(forms: unknown, stbl: unknown): unknown {
  const kw00 = mapPut(xarGoKwMap(), "qm-on", true);
  const kw0 = xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, new Map())));
  const names = xarCollectSyms(forms, null, new Map(), null);
  const udefs = xarGoUserDefsLoop(forms, new Map());
  const inames = xarGoInternalNames();
  const res0 = mapPut(xarListToSet(xarGoHelperNames()), "_", true);
  const taken0 = xarMarkInternal(mapKeys(inames), res0);
  const kw1 = xarMangleMarksPfx(mapKeys(inames), "int: ", kw0);
  const [bases, bmap] = xarGoMangleBasesAndMap(names, kw0, new Map(), new Map());
  const [taken, ov, scache] = xarGoMangleAssign2(names, kw0, bases, bmap, taken0, new Map(), new Map(), udefs);
  return mapPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw1, ov)), sym("scache"), scache);
}

xarCgeMTwin(def_2(
  xarLStblKw,
  stbl(),
  (() => {
    const k = ((stbl === null) ? null : (stbl.get(xarLPick("__kw_go", "__kw_cpp")) ?? null));
    if ((k === null)) {
      return xarLKwMap();
    } else {
      return k;
    }
  })()
));

/** Detect when a file consists of a single top-level `(module ...)` form so its name can drive the Go `package` clause. */
export function xarGoDetectSoleMod(forms: unknown): unknown {
  if ((pairp(forms) &&
    (tail(forms) === null) &&
    pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_equal(al_str(head(head(forms))), "module") &&
    pairp(tail(head(forms))) &&
    symbolp(head(tail(head(forms)))))) {
    return stringDowncase(al_str(head(tail(head(forms)))));
  } else {
    return null;
  }
}

/** Return the final segment of a dot-split module name list. */
export function xarGoLastDotSeg(segs: unknown): unknown {
  if ((tail(segs) === null)) {
    return head(segs);
  } else {
    return xarGoLastDotSeg(tail(segs));
  }
}

/** Filter a module segment down to lowercase ASCII letters, digits, and underscores for a valid Go package name. */
export function xarGoPkgCleanLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const cc = al_at(s, i);
    if (((cc >= 97n) && (cc <= 122n))) {
      return xarGoPkgCleanLoop(s, al_wrap((i + 1n)), n, cons(bytesByte(cc), acc));
    } else if (((cc >= 65n) && (cc <= 90n))) {
      return xarGoPkgCleanLoop(s, al_wrap((i + 1n)), n, cons(bytesByte(al_wrap((cc + 32n))), acc));
    } else if (((cc >= 48n) && (cc <= 57n))) {
      return xarGoPkgCleanLoop(s, al_wrap((i + 1n)), n, cons(bytesByte(cc), acc));
    } else if (((cc === 95n) || (cc === 45n))) {
      return xarGoPkgCleanLoop(s, al_wrap((i + 1n)), n, cons("_", acc));
    } else {
      return xarGoPkgCleanLoop(s, al_wrap((i + 1n)), n, acc);
    }
  }
}

/** Derive a valid Go `package` identifier from a sole top-level module, defaulting to `alien` when absent or invalid. */
export function xarGoPkgName(soleMod: unknown, kw: unknown): unknown {
  if ((soleMod === null)) {
    return "alien";
  } else {
    const segs = xarSplitDotLoop(soleMod, 0n, al_len(soleMod), 0n, null);
    const last = xarGoLastDotSeg(segs);
    const clean = xarGoPkgCleanLoop(last, 0n, al_len(last), null);
    if (((al_len(clean) === 0n) ||
      al_equal(clean, "_") ||
      ((al_at(clean, 0n) >= 48n) && (al_at(clean, 0n) <= 57n)) ||
      kw.has(clean))) {
      return "alien";
    } else {
      return clean;
    }
  }
}

/** Check whether a module name is the file's sole top-level module so its declarations omit redundant prefixes. */
export function xarGoSoleModP(mlow: unknown, stbl: unknown): unknown {
  return (
    al_bool((!(mlow === null))) &&
    (al_bool((!(stbl === null))) && al_equal(mlow, (stbl.get("__go_sole_mod") ?? null)))
  );
}

/** Join sanitized dot-separated module segments with `_` for flattened multi-module Go function prefixes. */
export function xarGoModFlatSegs(segs: unknown, kw: unknown, acc: unknown): unknown {
  if ((segs === null)) {
    return stringJoin(reverse(acc), "_");
  } else {
    return xarGoModFlatSegs(tail(segs), kw, cons(xarGoSanitizeIdent(head(segs), kw), acc));
  }
}

/** Compute the flattened lowercase module prefix placed before `__` for Go functions outside a sole module. */
export function xarGoModFlatPfx(mlow: unknown, kw: unknown): unknown {
  return xarGoModFlatSegs(xarSplitDotLoop(mlow, 0n, al_len(mlow), 0n, null), kw, null);
}

/** Concatenate PascalCase segments of a module path for flattened Go type prefixes. */
export function xarGoModPascalSegs(segs: unknown, kw: unknown, acc: unknown): unknown {
  if ((segs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarGoModPascalSegs(tail(segs), kw, cons(xarGoPascalIdent(head(segs), kw), acc));
  }
}

/** Compute the flattened PascalCase module prefix placed before `__` for Go structs and ADTs outside a sole module. */
export function xarGoModPascalPfx(mlow: unknown, kw: unknown): unknown {
  return xarGoModPascalSegs(xarSplitDotLoop(mlow, 0n, al_len(mlow), 0n, null), kw, null);
}

xarCgeMTwin(def_2(xarLEnvEmpty, stbl(), [new Map(), new Map(), xarLStblKw(stbl), null, new Map(), new Map()]));

xarCgeMTwin(def_2(
  xarLEnvAlloc,
  rawSym(env),
  (() => {
    const raw = (symbolp(rawSym) ? al_str(rawSym) : xarLPick("_v", "v_"));
    const kw = xarEnvKw(env);
    const base = xarLSanitizeIdent(raw, kw);
    const rmap = xarEnvRmap(env);
    const used = xarEnvUsed(env);
    const needFresh = (al_bool(used.has(base)) || al_bool(kw.has(("int: " + base))));
    const chosen = (al_truthy(needFresh) ? xarEnvFreshLoop(base, 2n, used, kw) : base);
    const nrmap = mapPut(rmap, raw, chosen);
    const nused = mapPut(used, chosen, true);
    return [chosen, [nrmap, nused, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)]];
  })()
));

xarCgeMTwin(def_2(
  xarLEnvAllocWild,
  rawSym(env),
  (() => {
    const raw = (symbolp(rawSym) ? al_str(rawSym) : "_");
    if (al_equal(raw, "_")) {
      return ["_", env];
    } else {
      return xarLEnvAlloc(rawSym, env);
    }
  })()
));

/** Resolve a type or ADT variant name to its Go PascalCase identifier, applying module prefixes and scanned source casing. */
export function xarGoLookupPascal(raw: unknown, env: unknown, stbl: unknown, kw: unknown): unknown {
  const [tmod, mem] = xarResolveModSym(raw, true, env, stbl);
  if ((!(tmod === null))) {
    const qlow = (tmod + "/" + stringDowncase(mem));
    const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + qlow)) ?? null));
    const mbase = ((hit === null) ? xarPascalLoop(mem, 0n, al_len(mem), true, null) : hit);
    if (al_truthy(xarGoSoleModP(tmod, stbl))) {
      return xarGoFixHead(mbase, kw);
    } else {
      return xarGoFixHead((xarGoModPascalPfx(tmod, kw) + "__" + mbase), kw);
    }
  } else {
    const n = al_len(raw);
    const sl = (
      (al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/"))
        ? -1n
        : xarLastSlashLoop(raw, 0n, n, -1n)
    );
    if (((sl > 0n) &&
      (al_wrap((sl + 1n)) < n) &&
      al_truthy(xarQualPrefixOk(raw, al_sub(raw, 0n, sl), kw)) &&
      (!(al_truthy(xarTopTypeP(raw, stbl)))))) {
      const pfx = al_sub(raw, 0n, sl);
      const mem_2 = al_sub(raw, al_wrap((sl + 1n)), n);
      const low = stringDowncase(raw);
      const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + low)) ?? null));
      const mbase = ((hit === null) ? xarPascalLoop(mem_2, 0n, al_len(mem_2), true, null) : hit);
      return (xarGoFmtModPath(pfx, kw) + "." + xarGoFixHead(mbase, kw));
    } else {
      const low = stringDowncase(raw);
      const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + low)) ?? null));
      const base = ((hit === null) ? xarPascalLoop(raw, 0n, al_len(raw), true, null) : hit);
      return xarGoFixHead(base, kw);
    }
  }
}

/** Resolve a symbol reference in Go by checking local bindings, module-qualified targets, and injective mangling in order. */
export function xarGoEnvLookup(raw: unknown, env: unknown, stbl: unknown): unknown {
  const hit = (xarEnvRmap(env).get(raw) ?? null);
  if (al_truthy(hit)) {
    return hit;
  } else {
    const kw = xarEnvKw(env);
    const [tmod, mem] = xarResolveModSym(raw, null, env, stbl);
    if ((!(tmod === null))) {
      if (al_truthy(xarGoSoleModP(tmod, stbl))) {
        return xarGoSanitizeIdent(mem, kw);
      } else {
        return xarGoFixHead((xarGoModFlatPfx(tmod, kw) + "__" + xarGoSanitizeIdent(mem, kw)), kw);
      }
    } else {
      return xarGoSanitizeIdent(raw, kw);
    }
  }
}

xarCgeMTwin(def_2(
  xarLAddUsedIdents,
  ks(kw, used),
  (
    (ks === null)
      ? used
      : xarLAddUsedIdents(tail(ks), kw, mapPut(used, xarLSanitizeIdent(head(ks), kw), true))
  )
), def_2(
  xarLEnvApplyImport,
  env(f, stbl),
  (
    (!(pairp(tail(f)) && symbolp(head(tail(f)))))
      ? env
      : (() => {
        const tm = stringDowncase(al_str(head(tail(f))));
        const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(tail(f)), null, null, null, null);
        const apfx = (al_truthy(hasAl) ? stringDowncase(al_str(alias)) : tm);
        const al0 = xarEnvAliases(env);
        const al1 = mapPut(((al0 === null) ? new Map() : al0), apfx, tm);
        const uq0 = (() => {
          const m = xarEnvUnqual(env);
          if ((m === null)) {
            return new Map();
          } else {
            return m;
          }
        })();
        const uq1 = ((al_truthy(hasOn) && al_truthy(xarProperListP(onlys))) ? xarEnvAddOnly(uq0, tm, onlys) : (al_truthy(hasAl) ? uq0 : (() => {
          const expAll = ((stbl === null) ? null : (stbl.get(("__mod_exp_all_" + tm)) ?? null));
          const exps = ((stbl === null) ? null : (stbl.get(("__mod_exps_" + tm)) ?? null));
          if (((!al_truthy(expAll)) && (!(exps === null)))) {
            return xarEnvAddKeys(uq0, tm, mapKeys(exps));
          } else {
            const defs = ((stbl === null) ? null : (stbl.get(("__mod_defs_" + tm)) ?? null));
            if ((defs === null)) {
              return uq0;
            } else {
              return xarEnvAddKeys(uq0, tm, mapKeys(defs));
            }
          }
        })()));
        const kw = xarEnvKw(env);
        const u1 = xarLAddUsedIdents(mapKeys(uq1), kw, xarEnvUsed(env));
        const u2 = mapPut(u1, xarLSanitizeIdent(apfx, kw), true);
        return xarEnvWithMod(xarEnvWithUsed(env, u2), xarEnvCurmod(env), al1, uq1);
      })()
  )
));

/** Record flattened Go function names inside a `(module ...)` body as used identifiers so locals never shadow them. */
export function xarGoCollectModFlatDefs(forms: unknown, kw: unknown, mlow: unknown, stbl: unknown, used: unknown): unknown {
  if ((forms === null)) {
    return used;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (xarProperListLen(f) >= 3n) &&
      (((al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("defun-local")) ||
            al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("def-"))) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f))))))) {
      const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
      const baseFn = xarGoSanitizeIdent(fraw, kw);
      const flatFn = (
        al_truthy(xarGoSoleModP(mlow, stbl))
          ? baseFn
          : xarGoFixHead((xarGoModFlatPfx(mlow, kw) + "__" + baseFn), kw)
      );
      return xarGoCollectModFlatDefs(rem, kw, mlow, stbl, mapPut(used, flatFn, true));
    } else {
      return xarGoCollectModFlatDefs(rem, kw, mlow, stbl, used);
    }
  }
}

/** Pre-register top-level and nested module function names in the Go used-identifier set before rendering bodies. */
export function xarGoCollectTopDefs(forms: unknown, kw: unknown, curmod: unknown, stbl: unknown, used: unknown): unknown {
  if ((forms === null)) {
    return used;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarGoCollectTopDefs(rem, kw, curmod, stbl, used);
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      if (((flen >= 3n) &&
        (((al_equal(hn, "defun") ||
              al_equal(hn, "defun-local") ||
              al_equal(hn, "def") ||
              al_equal(hn, "def-")) &&
            al_truthy(xarFnHdrP(head(tail(f))))) ||
          (al_equal(hn, "defmacro") && symbolp(head(tail(f))))))) {
        const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
        const baseFn = xarGoSanitizeIdent(fraw, kw);
        const u1 = mapPut(used, baseFn, true);
        const u2 = (
          ((!(curmod === null)) && (!(al_truthy(xarGoSoleModP(curmod, stbl)))))
            ? mapPut(u1, xarGoFixHead((xarGoModFlatPfx(curmod, kw) + "__" + baseFn), kw), true)
            : u1
        );
        return xarGoCollectTopDefs(rem, kw, curmod, stbl, u2);
      } else if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const mlow = stringDowncase(al_str(head(tail(f))));
        const u1 = xarGoCollectModFlatDefs(tail(tail(f)), kw, mlow, stbl, used);
        return xarGoCollectTopDefs(rem, kw, curmod, stbl, u1);
      } else {
        return xarGoCollectTopDefs(rem, kw, curmod, stbl, used);
      }
    }
  }
}

/** Populate the Go lexical rename map with top-level function and macro bindings for calls within the current scope. */
export function xarGoSeedDefNames(forms: unknown, rmap: unknown, kw: unknown, curmod: unknown, stbl: unknown): unknown {
  if ((forms === null)) {
    return rmap;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (xarProperListLen(f) >= 3n) &&
      (((al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("def-")) ||
            al_eq(head(f), sym("defun-local"))) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f))))))) {
      const [_fsym, raw, _tps] = xarSplitFnHdr(head(tail(f)));
      const base = xarGoSanitizeIdent(raw, kw);
      const nm = (
        ((!(curmod === null)) && (!(al_truthy(xarGoSoleModP(curmod, stbl)))))
          ? xarGoFixHead((xarGoModFlatPfx(curmod, kw) + "__" + base), kw)
          : base
      );
      return xarGoSeedDefNames(tail(forms), mapPut(rmap, raw, nm), kw, curmod, stbl);
    } else {
      return xarGoSeedDefNames(tail(forms), rmap, kw, curmod, stbl);
    }
  }
}

/** Seed a Go scope environment with top-level definition names and used-identifier reservations before rendering. */
export function xarGoEnvSeedTopDefs(forms0: unknown, env: unknown, stbl: unknown): unknown {
  const forms = xarExpandImplFormsIn(forms0, env, stbl, null);
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const u1 = xarGoCollectTopDefs(forms, kw, cm, stbl, xarEnvUsed(env));
  const rm = xarGoSeedDefNames(forms, xarEnvRmap(env), kw, cm, stbl);
  return [rm, u1, kw, cm, xarEnvAliases(env), xarEnvUnqual(env)];
}

xarCgeMTwin(def_2(
  xarLRenderTypeList,
  tys(kw, env, stbl, tpset, acc),
  (
    (!pairp(tys))
      ? reverse(acc)
      : xarLRenderTypeList(
        tail(tys),
        kw,
        env,
        stbl,
        tpset,
        cons(xarLRenderTypeTp(head(tys), kw, env, stbl, tpset), acc)
      )
  )
));

/**
 * Translate an Alien gradual type (primitives, slices, maps, pairs, closed unions, typed actor
 * handles, funcs, generic ADTs) into Go type syntax.
 */
export function xarGoRenderTypeTp(ty0: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): unknown {
  const ty = xarCanonOrNilTy(ty0);
  const effTp = xarEffTpset(tpset, stbl);
  if (al_truthy(xarT12SymLitP(ty))) {
    return xarT12SymUnionAlsym([xarT12SymLitName(ty)]);
  } else if (al_truthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env)))) {
    return xarT12RefineDecorate(
      xarGoRenderTypeTp(xarT12RefineBase(ty), kw, env, stbl, tpset),
      xarT12RefineNote(ty),
      "go"
    );
  } else if (al_truthy(xarT15RecordP(ty))) {
    return xarT15RenderRecord(ty, "go", kw, env, stbl, effTp);
  } else if (al_truthy(xarT18bDynTypeP(ty))) {
    return xarT18bRenderDynType(ty, "go", kw, env, stbl, effTp);
  } else if (al_truthy(xarT15ProjectionTrait(ty, stbl))) {
    return xarT15GoProjType(ty, kw, env, stbl, effTp);
  } else if (symbolp(ty)) {
    const [isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
    const rawSym = (al_truthy(isb) ? al_sub(al_str(ty), 1n, al_len(al_str(ty))) : al_str(ty));
    if (((!(effTp === null)) && effTp.has(nm))) {
      const hit = (effTp.get(nm) ?? null);
      if (stringp(hit)) {
        return hit;
      } else {
        return xarGoPascalIdent(nm, kw);
      }
    } else if (al_truthy(xarStrEq2(nm, "i64", "fixnum"))) {
      return "int64";
    } else if (al_equal(nm, "int")) {
      return xarT11IntName(stbl, "go");
    } else if (al_truthy(xarStrEq2(nm, "num", "number"))) {
      return "any";
    } else if (al_truthy(xarStrEq2(nm, "f64", "float"))) {
      return "float64";
    } else if (al_truthy(xarStrEq2(nm, "bool", "boolean"))) {
      return "bool";
    } else if ((al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) {
      return "string";
    } else if (al_truthy(xarStrEq2(nm, "sym", "symbol"))) {
      return "AlSym";
    } else if (al_equal(nm, "f64-vec")) {
      return "[]float64";
    } else if (al_equal(nm, "i64-vec")) {
      return "[]int64";
    } else if (al_equal(nm, "f32-vec")) {
      return "[]float32";
    } else if (al_equal(nm, "i32-vec")) {
      return "[]int32";
    } else if (al_equal(nm, "u8-vec")) {
      return "[]uint8";
    } else if (al_equal(nm, "pid")) {
      return "AlPid[any]";
    } else if ((al_equal(nm, "any") || al_equal(nm, "val") || al_equal(nm, "t"))) {
      return "any";
    } else if ((al_equal(nm, "list") || al_equal(nm, "vec") || al_equal(nm, "vector") || al_equal(nm, "pvec"))) {
      return "[]any";
    } else if (al_equal(nm, "map")) {
      return "map[any]any";
    } else if (al_equal(nm, "pair")) {
      return "AlPair";
    } else if (al_equal(nm, "tuple")) {
      return "[]any";
    } else if (al_equal(nm, "future")) {
      return "any";
    } else {
      return xarGoLookupPascal(rawSym, env, stbl, kw);
    }
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    const args = xarStripEffTypeArgs(tail(ty), hn, stbl, xarEnvToModCtx(env));
    if (al_equal(hn, "?")) {
      const inner = (pairp(args) ? xarGoRenderTypeTp(head(args), kw, env, stbl, tpset) : "any");
      if ((al_equal(inner, "any") ||
        ((al_len(inner) >= 4n) && al_equal(al_sub(inner, 0n, 4n), "any ")) ||
        ((al_len(inner) > 0n) && (al_at(inner, 0n) === 42n)))) {
        return inner;
      } else {
        return ("*" + inner);
      }
    } else if (al_equal(hn, "tuple")) {
      return "[]any";
    } else if (al_equal(hn, "future")) {
      return "any";
    } else if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec"))) {
      const elem = (pairp(args) ? xarGoRenderTypeTp(head(args), kw, env, stbl, tpset) : "any");
      const vlen = (al_equal(hn, "list") ? -1n : xarVecTailLen(args));
      const slen = xarT12LenIdent((al_equal(hn, "list") ? "" : xarT12VecTailLenSym(args, stbl, effTp)), kw);
      if ((al_len(slen) > 0n)) {
        return ("[]" + elem + xarT12LenCmtS(slen));
      } else if ((vlen < 0n)) {
        return ("[]" + elem);
      } else if (al_truthy(xarStrContainsP(elem, "/* len="))) {
        return ("[]" + xarLenCmt(vlen) + " " + elem);
      } else {
        return ("[]" + elem + xarLenCmt(vlen));
      }
    } else if (al_truthy(xarPrimVecHeadP(hn))) {
      const vlen = xarPrimVecLen(args);
      const slen = xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, effTp), kw);
      if ((al_len(slen) > 0n)) {
        return ("[]" + xarGoPrimVecElem(hn) + xarT12LenCmtS(slen));
      } else if ((vlen < 0n)) {
        return xarGoRenderTypeTp(head(ty), kw, env, stbl, tpset);
      } else {
        return ("[]" + xarGoPrimVecElem(hn) + xarLenCmt(vlen));
      }
    } else if (al_equal(hn, "map")) {
      const kt = (pairp(args) ? xarGoRenderTypeTp(head(args), kw, env, stbl, tpset) : "any");
      const vt = (
        (pairp(args) && pairp(tail(args)))
          ? xarGoRenderTypeTp(head(tail(args)), kw, env, stbl, tpset)
          : "any"
      );
      return ("map[" + kt + "]" + vt);
    } else if (al_equal(hn, "pair")) {
      const at = (pairp(args) ? xarGoRenderTypeTp(head(args), kw, env, stbl, tpset) : "any");
      const bt = (
        (pairp(args) && pairp(tail(args)))
          ? xarGoRenderTypeTp(head(tail(args)), kw, env, stbl, tpset)
          : "any"
      );
      return ("struct{ Head " + at + "; Tail " + bt + " }");
    } else if (al_equal(hn, "values")) {
      if ((pairp(args) && (tail(args) === null))) {
        return xarGoRenderTypeTp(head(args), kw, env, stbl, tpset);
      } else {
        return "[]any";
      }
    } else if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
      const ps = (
        (pairp(args) && al_truthy(xarProperListP(head(args))))
          ? xarGoRenderTypeList(head(args), kw, env, stbl, tpset, null)
          : null
      );
      const rt = (
        (pairp(args) && pairp(tail(args)))
          ? xarGoRenderRetTypeTp(head(tail(args)), kw, env, stbl, tpset)
          : "any"
      );
      if ((al_len(rt) === 0n)) {
        return ("func(" + stringJoin(ps, ", ") + ")");
      } else {
        return ("func(" + stringJoin(ps, ", ") + ") " + rt);
      }
    } else if (al_equal(hn, "struct")) {
      if ((pairp(args) && (tail(args) === null))) {
        return xarGoRenderTypeTp(head(args), kw, env, stbl, tpset);
      } else {
        return "any";
      }
    } else if (al_equal(hn, "or")) {
      const sn = xarT12SymUnionNames(xarFlattenOrArgs(args));
      if ((!(sn === null))) {
        return xarT12SymUnionAlsym(sn);
      } else {
        const ts = xarDedupStrs(xarStripBlkCmtsList(xarGoRenderTypeList(xarFlattenOrArgs(args), kw, env, stbl, tpset, null), null));
        if ((ts === null)) {
          return "any";
        } else if ((tail(ts) === null)) {
          return head(ts);
        } else {
          return ("any /* " + stringJoin(ts, " | ") + " */");
        }
      }
    } else if (al_equal(hn, "pid")) {
      if (pairp(args)) {
        return ("AlPid[" + xarGoRenderTypeTp(head(args), kw, env, stbl, tpset) + "]");
      } else {
        return "AlPid[any]";
      }
    } else {
      const cname = xarGoLookupPascal(al_str(head(ty)), env, stbl, kw);
      const ts = xarGoRenderTypeList(args, kw, env, stbl, effTp, null);
      if ((ts === null)) {
        return cname;
      } else {
        return (cname + "[" + stringJoin(ts, ", ") + "]");
      }
    }
  } else {
    return "any";
  }
}

xarCgeMTwin(def_2(xarLRenderType, ty(kw, env, stbl), xarLRenderTypeTp(ty, kw, env, stbl, null)));

/** Format a Go function return type, mapping `(values ...)` annotations to native Go multi-return tuple syntax. */
export function xarGoRenderRetTypeTp(ty: unknown, kw: unknown, env: unknown, stbl: unknown, tpset: unknown): unknown {
  if ((pairp(ty) && symbolp(head(ty)) && al_equal(stringDowncase(al_str(head(ty))), "values"))) {
    const ts = xarGoRenderTypeList(tail(ty), kw, env, stbl, tpset, null);
    const n = xarProperListLen(ts);
    if ((n === 0n)) {
      return "any";
    } else if ((n === 1n)) {
      return head(ts);
    } else {
      return ("(" + stringJoin(ts, ", ") + ")");
    }
  } else {
    return xarGoRenderTypeTp(ty, kw, env, stbl, tpset);
  }
}

xarCgeMTwin(def_2(xarLRenderRetType, ty(kw, env, stbl), xarLRenderRetTypeTp(ty, kw, env, stbl, null)), def_2(
  xarLMultiRetTyP,
  ty(),
  (
    pairp(ty) &&
    (
      symbolp(head(ty)) &&
      (
        al_equal(stringDowncase(al_str(head(ty))), "values") &&
        al_bool((xarProperListLen(tail(ty)) >= 2n))
      )
    )
  )
));

/** Build a parenthesized Go multi-return tuple type of `any` slots for unannotated multi-value functions. */
export function xarGoAnyTuple(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return ("(" + stringJoin(acc, ", ") + ")");
  } else {
    return xarGoAnyTuple(al_wrap((n - 1n)), cons("any", acc));
  }
}

/** Detect tail (values e1 e2 ...) arity for unannotated functions so Go emits multi-return. */
export function xarGoExprValuesArity(e: unknown): unknown {
  if ((!(pairp(e) && symbolp(head(e))))) {
    return 0n;
  } else {
    const hn = al_str(head(e));
    const args = tail(e);
    if (al_equal(hn, "values")) {
      const k = xarProperListLen(args);
      if ((k >= 2n)) {
        return k;
      } else {
        return 0n;
      }
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      if ((pairp(args) && pairp(tail(args)))) {
        return xarGoBodyValuesArity(tail(args));
      } else {
        return 0n;
      }
    } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
      if ((pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
        return xarGoBodyValuesArity(tail(tail(args)));
      } else {
        return 0n;
      }
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
      return xarGoBodyValuesArity(args);
    } else if ((al_equal(hn, "if") && (xarProperListLen(args) >= 2n))) {
      const a1 = xarGoExprValuesArity(head(tail(args)));
      if ((a1 >= 2n)) {
        return a1;
      } else if (pairp(tail(tail(args)))) {
        return xarGoExprValuesArity(head(tail(tail(args))));
      } else {
        return 0n;
      }
    } else {
      return 0n;
    }
  }
}

xarCgeMTwin(def_2(
  xarLBodyValuesArity,
  body(),
  ((!pairp(body)) ? 0n : ((!pairp(tail(body))) ? xarLExprValuesArity(head(body)) : xarLBodyValuesArity(tail(body))))
));

/** Render an integer literal for Go, wrapping values outside signed 64-bit range in `alBigInt("...")`. */
export function xarGoIntLit(q: unknown): unknown {
  if (((q > 9223372036854775807n) || (q < -9223372036854775808n))) {
    return ("alBigInt(\"" + al_str(q) + "\")");
  } else {
    return al_str(q);
  }
}

xarCgeMTwin(def_2(
  xarLF64Lit,
  x(),
  (() => {
    const t0 = al_str(x);
    if ((!(x === x))) {
      return xarLPick("alNaN()", "al_nan()");
    } else if (al_equal(t0, "inf")) {
      return xarLPick("alInf(1)", "al_inf(1.0)");
    } else if (al_equal(t0, "-inf")) {
      return xarLPick("alInf(-1)", "al_inf(-1.0)");
    } else if (al_equal(t0, "-0.0")) {
      return xarLPick("alNegZero()", t0);
    } else {
      return t0;
    }
  })()
));

/** Dispatch numeric literals to the Go integer or floating-point literal renderer. */
export function xarGoNumLit(x: unknown): unknown {
  if (f64p(x)) {
    return xarGoF64Lit(x);
  } else {
    return xarGoIntLit(x);
  }
}

xarCgeMTwin(def_2(
  xarLFoldCons,
  ritems(tailStr),
  (
    (ritems === null)
      ? tailStr
      : xarLFoldCons(tail(ritems), (xarLPick("alCons(", "al_cons(") + head(ritems) + ", " + tailStr + ")"))
  )
));

/** Render a quoted list as a Go `[]any{...}` slice literal, falling back to `alCons` chains for dotted tails. */
export function xarGoRenderQuoteList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xarFmtDelim("[]any{", "}", reverse(acc), "\t", true, 96n);
  } else if ((pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit")))))) {
    return xarGoRenderQuoteList(tail(xs), cons(xarGoRenderQuote(head(xs)), acc));
  } else {
    return xarGoFoldCons(acc, xarGoRenderQuote(xs));
  }
}

xarCgeMTwin(def_2(
  xarLRenderQuote,
  q(),
  ((q === null) ? xarLPick("nil", "nullptr") : (al_eq(q, true) ? "true" : (numberp(q) ? xarLIntLit(q) : (f64p(q) ? xarLF64Lit(q) : (stringp(q) ? xarLEscapeStr(q) : (symbolp(q) ? (xarLPick("alSym(", "al_sym(") + xarLEscapeStr(al_str(q)) + ")") : (vecp(q) ? xarLRenderQuoteList(xarVecToList(q), null) : (pairp(q) ? (
    (symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit")))
      ? xarLRenderQuoteList(tail(q), null)
      : xarLRenderQuoteList(q, null)
  ) : xarLEscapeStr(formatSexp(q))))))))))
));

/** Render a quasiquoted list via `alList(...)` or `alCons` chains while threading quasiquote nesting depth. */
export function xarGoRenderQqList(xs: unknown, env: unknown, stbl: unknown, depth: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return ("alList(" + stringJoin(reverse(acc), ", ") + ")");
  } else if (pairp(xs)) {
    return xarGoRenderQqList(tail(xs), env, stbl, depth, cons(xarGoRenderQq(head(xs), env, stbl, depth), acc));
  } else {
    return xarGoFoldCons(acc, xarGoRenderQq(xs, env, stbl, depth));
  }
}

xarCgeMTwin(def_2(
  xarLRenderQq,
  q(env, stbl, depth),
  ((q === null) ? xarLPick("nil", "nullptr") : (al_eq(q, true) ? "true" : (numberp(q) ? xarLIntLit(q) : (f64p(q) ? xarLF64Lit(q) : (stringp(q) ? xarLEscapeStr(q) : (symbolp(q) ? (xarLPick("alSym(", "al_sym(") + xarLEscapeStr(al_str(q)) + ")") : (vecp(q) ? xarLRenderQqList(xarVecToList(q), env, stbl, depth, null) : (pairp(q) ? ((symbolp(head(q)) && al_eq(head(q), sym("unquote")) && pairp(tail(q))) ? (
    (depth === 1n)
      ? (xarLPick("alUnquote(", "al_unquote(") + xarLRenderExpr(head(tail(q)), env, stbl) + ")")
      : (xarLPick("alList(alSym(\"unquote\"), ", "sexp(al_sym(\"unquote\"), ") + xarLRenderQq(head(tail(q)), env, stbl, al_wrap((depth - 1n))) + ")")
  ) : ((symbolp(head(q)) && al_eq(head(q), sym("unquote-splicing")) && pairp(tail(q))) ? (
    (depth === 1n)
      ? (xarLPick("alUnquoteSplice(", "al_unquote_splice(") + xarLRenderExpr(head(tail(q)), env, stbl) + ")")
      : (xarLPick("alList(alSym(\"unquote-splicing\"), ", "sexp(al_sym(\"unquote-splicing\"), ") + xarLRenderQq(head(tail(q)), env, stbl, al_wrap((depth - 1n))) + ")")
  ) : ((symbolp(head(q)) && al_eq(head(q), sym("quasiquote")) && pairp(tail(q))) ? (xarLPick("alList(alSym(\"quasiquote\"), ", "sexp(al_sym(\"quasiquote\"), ") + xarLRenderQq(head(tail(q)), env, stbl, al_wrap((depth + 1n))) + ")") : ((symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit"))) ? xarLRenderQqList(tail(q), env, stbl, depth, null) : xarLRenderQqList(q, env, stbl, depth, null))))) : xarLEscapeStr(formatSexp(q))))))))))
));

/** Parenthesize a Go subexpression when needed so unary operators or calls bind safely. */
export function xarGoWrapRecv(s: unknown): unknown {
  const n = al_len(s);
  if ((n === 0n)) {
    return "nil";
  } else {
    const c0 = al_at(s, 0n);
    if (((c0 === 45n) ||
      (al_truthy(xarStrContainsP(s, " ")) &&
        (!(al_truthy(xarBalancedWrapP(s, 40n, 41n)))) &&
        (!(al_truthy(xarBalancedWrapP(s, 91n, 93n))))))) {
      return ("(" + s + ")");
    } else {
      return s;
    }
  }
}

xarCgeMTwin(def_2(
  xarLRenderCondList,
  xs(env, stbl, acc),
  (
    (xs === null)
      ? reverse(acc)
      : xarLRenderCondList(tail(xs), env, stbl, cons(xarLRenderCond(head(xs), env, stbl), acc))
  )
));

/** Render an expression in Go boolean context using native `!`/`&&`/`||` and wrapping non-booleans in `alTruthy(...)`. */
export function xarGoRenderCond(expr: unknown, env: unknown, stbl: unknown): unknown {
  const hn = ((pairp(expr) && symbolp(head(expr))) ? al_str(head(expr)) : "");
  const local = al_bool((!((xarEnvRmap(env).get(hn) ?? null) === null)));
  const args = (pairp(expr) ? tail(expr) : null);
  const n = xarProperListLen(args);
  if (al_truthy(xarT18PredicateP(expr))) {
    return xarT18Expr(expr, env, stbl, "go");
  } else if (((!al_truthy(local)) && al_equal(hn, "not") && (n === 1n))) {
    return ("(!" + xarGoWrapRecv(xarGoRenderCond(head(args), env, stbl)) + ")");
  } else if (((!al_truthy(local)) && al_truthy(xarStrEq2(hn, "and", "or")) && (n >= 2n))) {
    return xarFmtBinChain(
      xarGoRenderCondList(args, env, stbl, null),
      (al_equal(hn, "and") ? "&&" : "||"),
      "\t",
      96n
    );
  } else {
    const s = xarGoRenderExpr(expr, env, stbl);
    if (al_truthy(xarStaticBoolP(expr, env))) {
      return s;
    } else {
      return ("alTruthy(" + s + ")");
    }
  }
}

/** Return capped Go tab indentation (<= 200 tabs) for chained `alAnd`/`alOr` assembly. */
// local
function xarGoAndorPad(depth: bigint): string {
  return xarGoIndent(((depth > 200n) ? 200n : depth));
}

/** Assemble outer multiline Go `alAnd`/`alOr` frames in O(N) with a single `bytes-concat`. */
// local
function xarGoAndorMl(fn: string, frames: unknown, acc: string, depth: bigint, revPfxs: XarStrlist, sfxs: XarStrlist): string {
  if ((frames === null)) {
    const mid = xarIndentCont(acc, xarGoAndorPad(depth));
    return bytesConcat(xarChainRevAppend(revPfxs, cons(mid, sfxs)));
  } else {
    const firstS = head(frames);
    const p0 = xarGoAndorPad(depth);
    const p1 = xarGoAndorPad(al_wrap((depth + 1n)));
    const p2 = xarGoAndorPad(al_wrap((depth + 2n)));
    const pfx = (fn + "(\n" + p1 + xarIndentCont(firstS, p1) + ",\n" + p1 + "func() any {\n" + p2 + "return ");
    const sfx = ("\n" + p1 + "},\n" + p0 + ")");
    return xarGoAndorMl(fn, tail(frames), acc, al_wrap((depth + 2n)), cons(pfx, revPfxs), cons(sfx, sfxs));
  }
}

/** Fold inner Go `alAnd`/`alOr` frames inline while <= 96 chars with no newline, then assemble in O(N). */
// local
function xarGoAndorFold(fn: string, frames: unknown, acc: string): string {
  if ((frames === null)) {
    return acc;
  } else {
    const firstS = head(frames);
    const canIn = (al_bool((al_len(acc) <= 96n)) && al_bool((stringFind(acc, "\n", 0n) < 0n)));
    const inline = (al_truthy(canIn) ? (fn + "(" + firstS + ", func() any { return " + acc + " })") : "");
    if ((al_truthy(canIn) && (al_len(inline) <= 96n) && (stringFind(inline, "\n", 0n) < 0n))) {
      return xarGoAndorFold(fn, tail(frames), inline);
    } else {
      return xarGoAndorMl(fn, reverse(frames), acc, 0n, null, null);
    }
  }
}

/** Tail-recursively collect Go `alAnd`/`alOr` operand frames left-to-right up to any static-bool suffix. */
// local
function xarGoAndorCollect(hn: unknown, fn: string, args: unknown, env: unknown, stbl: unknown, idx: bigint, btStart: bigint, frames: unknown): string {
  if ((!pairp(tail(args)))) {
    return xarGoAndorFold(fn, frames, xarGoRenderExpr(head(args), env, stbl));
  } else if ((idx >= btStart)) {
    const vals = xarGoRenderExprList(args, env, stbl, null);
    const tailS = xarFmtBinChain(vals, (al_equal(hn, "and") ? "&&" : "||"), "\t", 96n);
    return xarGoAndorFold(fn, frames, tailS);
  } else {
    const firstS = xarGoRenderExpr(head(args), env, stbl);
    return xarGoAndorCollect(hn, fn, tail(args), env, stbl, al_wrap((idx + 1n)), btStart, cons(firstS, frames));
  }
}

/** Render value-producing `and`/`or` in Go, using native `&&`/`||` when statically boolean and lazy `alAnd`/`alOr` thunks otherwise. */
export function xarGoRenderAndor(hn: unknown, args: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(args))) {
    if (al_equal(hn, "and")) {
      return "true";
    } else {
      return "nil";
    }
  } else if ((!pairp(tail(args)))) {
    return xarGoRenderExpr(head(args), env, stbl);
  } else {
    return xarGoAndorCollect(hn, (al_equal(hn, "and") ? "alAnd" : "alOr"), args, env, stbl, 0n, xarAndorBoolTailStart(args, env, 0n, -1n), null);
  }
}

/** Map Alien arithmetic, bitwise, and comparison primitives to their corresponding Go infix operator tokens. */
export function xarGoInfixOp(hn: unknown): unknown {
  if ((al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+"))) {
    return "+";
  } else if ((al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-"))) {
    return "-";
  } else if ((al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*"))) {
    return "*";
  } else if (al_equal(hn, "f64/")) {
    return "/";
  } else if (al_equal(hn, "fxand")) {
    return "&";
  } else if (al_equal(hn, "fxor")) {
    return "|";
  } else if (al_equal(hn, "fxxor")) {
    return "^";
  } else if (al_equal(hn, "fxshl")) {
    return "<<";
  } else if (al_equal(hn, "fxshr")) {
    return ">>";
  } else if ((al_equal(hn, "<") || al_equal(hn, "fx<") || al_equal(hn, "f64<"))) {
    return "<";
  } else if ((al_equal(hn, "<=") || al_equal(hn, "fx<=") || al_equal(hn, "f64<="))) {
    return "<=";
  } else if ((al_equal(hn, ">") || al_equal(hn, "fx>") || al_equal(hn, "f64>"))) {
    return ">";
  } else if ((al_equal(hn, ">=") || al_equal(hn, "fx>=") || al_equal(hn, "f64>="))) {
    return ">=";
  } else if ((al_equal(hn, "=") || al_equal(hn, "fx=") || al_equal(hn, "f64="))) {
    return "==";
  } else {
    return null;
  }
}

/** Check whether a Go infix operator is a comparison requiring chained `&&` expansion for 3+ operands. */
export function xarGoCmpOpP(op: unknown): unknown {
  return (
    al_equal(op, "<") ||
    (al_equal(op, "<=") || (al_equal(op, ">") || (al_equal(op, ">=") || al_equal(op, "=="))))
  );
}

xarCgeMTwin(def_2(
  xarLRenderCmpChain,
  op(vals, acc),
  (
    ((vals === null) || (tail(vals) === null))
      ? ("(" + stringJoin(reverse(acc), " && ") + ")")
      : xarLRenderCmpChain(
        op,
        tail(vals),
        cons(("(" + head(vals) + " " + op + " " + head(tail(vals)) + ")"), acc)
      )
  )
));

/** Render an Alien infix call in Go, handling 0-ary identities, unary negation, and variadic comparison chains. */
export function xarGoRenderInfixRaw(hn: unknown, args: unknown, env: unknown, stbl: unknown): unknown {
  const op = xarGoInfixOp(hn);
  const n = xarProperListLen(args);
  if ((n === 0n)) {
    if ((al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+"))) {
      return "0";
    } else if ((al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*"))) {
      return "1";
    } else {
      return (xarGoSanitizeIdent(hn, xarEnvKw(env)) + "()");
    }
  } else if ((n === 1n)) {
    const a0 = xarGoRenderExpr(head(args), env, stbl);
    if ((al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-"))) {
      return ("(-" + xarGoWrapRecv(a0) + ")");
    } else if ((al_equal(hn, "+") ||
      al_equal(hn, "fx+") ||
      al_equal(hn, "f64+") ||
      al_equal(hn, "*") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "f64*"))) {
      return a0;
    } else {
      return (xarGoSanitizeIdent(hn, xarEnvKw(env)) + "(" + a0 + ")");
    }
  } else if ((al_truthy(xarGoCmpOpP(op)) && (n >= 3n))) {
    return xarGoRenderCmpChain(op, xarGoRenderExprList(args, env, stbl, null), null);
  } else if ((al_truthy(xarStrEq2(hn, "fxshl", "fxshr")) && (n === 2n))) {
    const a0 = xarGoRenderExpr(head(args), env, stbl);
    const a1 = xarGoRenderExpr(head(tail(args)), env, stbl);
    const fn = (al_equal(hn, "fxshl") ? "alShl" : "alShr");
    return (fn + "(" + a0 + ", " + a1 + ")");
  } else {
    const vals = xarGoRenderExprList(args, env, stbl, null);
    return ("(" + stringJoin(vals, (" " + op + " ")) + ")");
  }
}

/** Render a Go infix expression, wrapping fixnum arithmetic ops in `alWrap(...)` to preserve 61-bit wrap semantics. */
export function xarGoRenderInfix(hn: unknown, args: unknown, env: unknown, stbl: unknown): unknown {
  const s = xarGoRenderInfixRaw(hn, args, env, stbl);
  if ((al_truthy(xarFxWrapOpP(hn)) && (xarProperListLen(args) >= 1n))) {
    return ("alWrap(" + s + ")");
  } else {
    return s;
  }
}

xarCgeMTwin(def_2(
  xarLRenderExprList,
  xs(env, stbl, acc),
  ((xs === null) ? reverse(acc) : (pairp(xs) ? xarLRenderExprList(tail(xs), env, stbl, cons(xarLRenderExpr(head(xs), env, stbl), acc)) : reverse(cons(xarLRenderExpr(xs, env, stbl), acc))))
));

/** Pair alternating key/value Go expressions into `k: v` entries for a Go map literal. */
export function xarGoRenderMapPairs(vals: XarStrlist, acc: XarStrlist): XarStrlist {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    const k = head(vals);
    const v = al_list_head_or(tail(vals), "nil");
    const rem = (pairp(tail(vals)) ? tail(tail(vals)) : null);
    return xarGoRenderMapPairs(rem, cons((k + ": " + v), acc));
  }
}

/** Render `(map k1 v1 ...)` as a Go `map[any]any{...}` composite literal. */
export function xarGoRenderMapExpr(args: unknown, env: unknown, stbl: unknown): unknown {
  if ((args === null)) {
    return "map[any]any{}";
  } else {
    const vals = xarGoRenderExprList(args, env, stbl, null);
    const pairs = xarGoRenderMapPairs(vals, null);
    return xarFmtDelim("map[any]any{", "}", pairs, "\t", true, 96n);
  }
}

/** Format struct or ADT variant constructor arguments as exported `Field: val` Go composite-literal entries. */
export function xarGoStructLitFields(fnames: unknown, vals: unknown, kw: unknown, acc: unknown): unknown {
  if (((fnames === null) || (vals === null))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const fnm = xarGoFieldName(al_str(head(fnames)), kw);
    return xarGoStructLitFields(tail(fnames), tail(vals), kw, cons((fnm + ": " + head(vals)), acc));
  }
}

xarCgeMTwin(def_2(
  xarLAdtVname,
  hn(env, stbl, kw),
  (() => {
    const [ak, _bk, _m, _tm] = xarResolveAdtVar(hn, env, stbl);
    const ren = (
      ((!(ak === null)) && (!(stbl === null)))
        ? (stbl.get((xarLPick("__go_vrename_", "__cpp_vrename_") + ak)) ?? null)
        : null
    );
    if (stringp(ren)) {
      return ren;
    } else {
      return xarLLookupPascal(hn, env, stbl, kw);
    }
  })()
), def_2(
  xarLExtractTargs,
  tyStr(adtName),
  (
    (stringp(tyStr) &&
      stringp(adtName) &&
      (al_len(tyStr) > al_len(adtName)) &&
      al_truthy(stringEqAt(tyStr, 0n, (adtName + xarLPick("[", "<")))))
      ? al_sub(tyStr, al_len(adtName), al_len(tyStr))
      : ""
  )
));

/**
 * Render an ADT variant constructor call as a Go composite struct literal, applying any multi-variant
 * rename and expected generic type-argument instantiation (e.g. `GBoxVariant[int64]`).
 */
export function xarGoRenderAdtLitTy(hn: unknown, args: unknown, env: unknown, stbl: unknown, expTy: unknown): unknown {
  const [ak, bk, _m, _tm] = xarResolveAdtVar(hn, env, stbl);
  const kw = xarEnvKw(env);
  const vname0 = xarGoAdtVname(hn, env, stbl, kw);
  const adtTname = (((!(ak === null)) && (!(stbl === null))) ? (stbl.get(("__go_vgeneric_" + ak)) ?? null) : null);
  const targs = ((!(adtTname === null)) ? xarGoExtractTargs(expTy, adtTname) : xarGoExtractTargs(expTy, vname0));
  const vname = (vname0 + targs);
  const fnames = ((bk === null) ? null : (stbl.get(bk) ?? null));
  const vals = xarGoRenderExprList(args, env, stbl, null);
  const vn = xarProperListLen(vals);
  const fn = xarProperListLen(fnames);
  if ((vn === 0n)) {
    return (vname + "{}");
  } else if ((vn === fn)) {
    return (vname + "{" + xarGoStructLitFields(fnames, vals, kw, null) + "}");
  } else {
    return (vname + "{" + stringJoin(vals, ", ") + "}");
  }
}

xarCgeMTwin(def_2(xarLRenderAdtLit, hn(args, env, stbl), xarLRenderAdtLitTy(hn, args, env, stbl, null)));

/**
 * Render function call arguments in Go while passing expected parameter types to direct generic ADT
 * constructor calls and bare zero-field ADT constructors so Go structs receive their type instantiation.
 */
export function xarGoRenderCallArgs(xs: unknown, ptys: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    const a = head(xs);
    const et = (pairp(ptys) ? head(ptys) : null);
    const remPt = ((pairp(ptys) && pairp(tail(ptys))) ? tail(ptys) : ptys);
    const s = (((!(et === null)) &&
      pairp(a) &&
      symbolp(head(a)) &&
      al_truthy(xarAdtCtorHeadP(al_str(head(a)), env, stbl))) ? xarGoRenderAdtLitTy(al_str(head(a)), tail(a), env, stbl, xarGoRenderType(et, xarEnvKw(env), env, stbl)) : (((!(et === null)) &&
      symbolp(a) &&
      ((xarEnvRmap(env).get(al_str(a)) ?? null) === null) &&
      al_truthy(xarAdtZeroFieldInP(a, env, stbl))) ? xarGoRenderAdtLitTy(al_str(a), null, env, stbl, xarGoRenderType(et, xarEnvKw(env), env, stbl)) : xarGoRenderExpr(a, env, stbl)));
    return xarGoRenderCallArgs(tail(xs), remPt, env, stbl, cons(s, acc));
  } else {
    return reverse(cons(xarGoRenderExpr(xs, env, stbl), acc));
  }
}

xarCgeMTwin(def_2(
  xarLSpecialHeadP,
  hn(),
  al_or(
    xarSpecialHeadP(hn),
    () => (
      al_equal(hn, "quasiquote") ||
      (
        al_equal(hn, "unquote") ||
        (
          al_equal(hn, "unquote-splicing") ||
          (al_equal(hn, "catch-return") || (al_equal(hn, "return-val") || al_equal(hn, "values")))
        )
      )
    )
  )
), def_2(
  xarLCompoundFormP,
  e(),
  (
    pairp(e)
      ? (
        symbolp(head(e))
          ? (() => {
            const hn = al_str(head(e));
            return (
              al_equal(hn, "let") ||
              (
                al_equal(hn, "par-let") ||
                (
                  al_equal(hn, "let*") ||
                  (
                    al_equal(hn, "mv-let") ||
                    (
                      al_equal(hn, "bind") ||
                      (
                        al_equal(hn, "progn") ||
                        (
                          al_equal(hn, "with-arena") ||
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
                                      al_equal(hn, "error") ||
                                      (
                                        al_equal(hn, "catch-return") ||
                                        (
                                          al_equal(hn, "return-val") ||
                                          (al_equal(hn, "setq") || (al_equal(hn, "while") || al_equal(hn, "->>")))
                                        )
                                      )
                                    )
                                  )
                                )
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
  )
));

/**
 * Wrap a statement-oriented Alien form in an immediately invoked Go `func() any { ... }()` expression,
 * clearing any enclosing concrete return type so nested ADT literals are not mis-instantiated.
 */
export function xarGoRenderIife(expr: unknown, env: unknown, stbl: unknown): unknown {
  const stblAny = ((stbl === null) ? null : mapPut(stbl, "__go_cur_ret_ty", null));
  const bstr = xarGoRenderStmts([expr], "ret", 1n, env, stblAny, null, null);
  return ("func() any {\n" + bstr + "}()");
}

/** Render a `(lambda ((x T) y) [-> RetType] body...)` form as a Go anonymous `func(...) RetType { ... }` literal. */
export function xarGoRenderLambdaExpr(params: unknown, rest: unknown, env: unknown, stbl: unknown): unknown {
  const [hasRet, rawRet, body] = xarSplitDefunBody(rest);
  const [pnames, ptypes, hasRest, _preqs, _uniqs, env2] = xarGoBindParams(params, null, env, stbl);
  const [retTyExpr, _hrp, _rpred] = (
  al_truthy(hasRet)
    ? xarSplitRetRefinementTp(rawRet, stbl, xarEffTpset(null, stbl), xarEnvToModCtx(env))
    : [null, null, null]
);
  const kw = xarEnvKw(env);
  const pstr = xarGoFmtParams(pnames, ptypes, hasRest, null);
  const multiRet = (al_truthy(hasRet) ? xarGoMultiRetTyP(retTyExpr) : null);
  const retAnn = (al_truthy(hasRet) ? xarGoRenderRetTypeTp(retTyExpr, kw, env2, stbl, null) : "any");
  const retMode = ((al_equal(retAnn, "any") || (al_len(retAnn) === 0n)) ? "ret" : "ret-typed");
  const stblBody = ((stbl === null) ? null : ((al_equal(retMode, "ret-typed") && (!al_truthy(multiRet))) ? mapPut(stbl, "__go_cur_ret_ty", retAnn) : mapPut(stbl, "__go_cur_ret_ty", null)));
  const retSp = ((al_len(retAnn) === 0n) ? "" : (" " + retAnn));
  const b1 = ((body === null) ? [null] : body);
  const bstr = xarGoRenderStmts(b1, retMode, 1n, env2, stblBody, multiRet, null);
  return ("func(" + pstr + ")" + retSp + " {\n" + bstr + "}");
}

/**
 * Render a Go expression in tail return position, propagating the enclosing function's concrete
 * return type into direct and zero-field generic ADT constructors when present, and rendering a
 * value-position `and`/`or` in boolean context when the function returns `bool` (the lazy
 * `alAnd`/`alOr` thunks yield `any`, which Go will not return as a `bool`).
 */
export function xarGoRenderRetExpr(expr: unknown, env: unknown, stbl: unknown): unknown {
  const rty = ((stbl === null) ? null : (stbl.get("__go_cur_ret_ty") ?? null));
  if ((stringp(rty) &&
    (al_len(rty) > 0n) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_truthy(xarAdtCtorHeadP(al_str(head(expr)), env, stbl)))) {
    return xarGoRenderAdtLitTy(al_str(head(expr)), tail(expr), env, stbl, rty);
  } else if ((stringp(rty) &&
    (al_len(rty) > 0n) &&
    symbolp(expr) &&
    ((xarEnvRmap(env).get(al_str(expr)) ?? null) === null) &&
    al_truthy(xarAdtZeroFieldInP(expr, env, stbl)))) {
    return xarGoRenderAdtLitTy(al_str(expr), null, env, stbl, rty);
  } else if ((al_equal(rty, "bool") &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    al_truthy(xarStrEq2(al_str(head(expr)), "and", "or")) &&
    ((xarEnvRmap(env).get(al_str(head(expr))) ?? null) === null) &&
    al_truthy(xarProperListP(tail(expr))) &&
    (xarProperListLen(tail(expr)) >= 2n) &&
    (!(al_truthy(xarAllStaticBoolP(tail(expr), env)))))) {
    return xarGoRenderCond(expr, env, stbl);
  } else if ((stringp(rty) && (al_len(rty) > 0n))) {
    const t15Hit = xarT15GoRenderRetHook(expr, rty, env, stbl);
    if ((!(t15Hit === null))) {
      return t15Hit;
    } else {
      return xarGoRenderExpr(expr, env, stbl);
    }
  } else {
    return xarGoRenderExpr(expr, env, stbl);
  }
}

/**
 * Render a user function call in Go, passing any prescanned parameter types so direct generic ADT
 * constructor arguments receive their expected Go type instantiation.
 */
export function xarGoRenderUserCall(hn: unknown, args: unknown, env: unknown, stbl: unknown): unknown {
  const fn = xarGoEnvLookup(hn, env, stbl);
  const cm = xarEnvCurmod(env);
  const low = stringDowncase(hn);
  const ptys = (
    (stbl === null)
      ? null
      : (() => {
        const h1 = ((cm === null) ? null : (stbl.get(("__go_fn_ptys_" + cm + "/" + low)) ?? null));
        if ((!(h1 === null))) {
          return h1;
        } else {
          return (stbl.get(("__go_fn_ptys_" + low)) ?? null);
        }
      })()
  );
  const vals = (
    (ptys === null)
      ? xarGoRenderExprList(args, env, stbl, null)
      : xarGoRenderCallArgs(args, ptys, env, stbl, null)
  );
  return xarFmtDelim((fn + "("), ")", vals, "\t", true, 96n);
}

xarCgeMTwin(def(
  xarLMCall,
  pre(suf, args, env, stbl),
  (pre + stringJoin(xarLRenderExprList(args, env, stbl, null), ", ") + suf)
));

/** Dispatch symbol-headed call expressions to Go special forms, runtime helpers, ADT constructors, or ordinary function calls. */
export function xarGoRenderBuiltinExpr(expr: unknown, env: unknown, stbl: unknown): unknown {
  const hd = head(expr);
  const args = tail(expr);
  const hn = al_str(hd);
  const n = xarProperListLen(args);
  return xarCgeMCond(hn, n, xarGoMCall(args, env, stbl), (al_equal(hn, "__xar_t15_call"))(xarT15GoRenderCall(args, env, stbl)), (al_equal(hn, "__xar_t15_generic"))(xarT15GoRenderGeneric(args, env, stbl)), (al_equal(hn, "__xar_t18b_dyn_pack"))(xarT18bGoDynPack(args, env, stbl)), (al_equal(hn, "__xar_t18b_dyn_call"))(xarT18bGoDynCall(args, env, stbl)), (al_equal(hn, "__xar_t21_vecop"))(xarT21RenderGo(args, env, stbl)), (
    al_bool((!al_truthy(xarGoSpecialHeadP(hn)))) &&
    al_bool((!((xarEnvRmap(env).get(hn) ?? null) === null)))
  )(xarGoRenderUserCall(hn, args, env, stbl)), xarFpxBuiltinP(hn)(xarGoMCall((xarFpxHelper(hn, n, "go") + "("), ")", args, env, stbl)), (al_equal(hn, "quote"))((pairp(args) ? xarGoRenderQuote(head(args)) : "nil")), (al_equal(hn, "quasiquote"))((pairp(args) ? ("alQuasiquote(" + xarGoRenderQq(head(args), env, stbl, 1n) + ")") : "nil")), "alUnquote"(1n, "unquote"), "alUnquoteSplice"(1n, "unquote-splicing"), (al_equal(hn, "->>"))(xarGoRenderExpr(xarDesugarThread(args, env), env, stbl)), (al_equal(hn, "__xa_vec_lit"))(xarFmtDelim("[]any{", "}", xarGoRenderExprList(args, env, stbl, null), "\t", true, 96n)), (xarStrEq2(hn, "and", "or"))(xarGoRenderAndor(hn, args, env, stbl)), "alEq"(2n, "eq"), "alEqual"(2n, "equal"), (al_truthy(xarStrEq2(hn, "/", "fx/")) ? al_bool((n >= 2n)) : null)(
    (() => {
      const vals = xarGoRenderExprList(args, env, stbl, null);
      const folded = xarRenderHelperFold("alDiv", tail(vals), head(vals));
      if (al_equal(hn, "fx/")) {
        return ("alWrap(" + folded + ")");
      } else {
        return folded;
      }
    })()
  ), (al_truthy(xarStrEq2(hn, "mod", "fxmod")) ? al_bool((n >= 2n)) : null)(
    (() => {
      const vals = xarGoRenderExprList(args, env, stbl, null);
      return xarRenderHelperFold("alMod", tail(vals), head(vals));
    })()
  ), xarGoInfixOp(hn)(xarGoRenderInfix(hn, args, env, stbl)), (al_equal(hn, "not") && al_bool((n === 1n)))(xarGoRenderCond(expr, env, stbl)), ("("(" == nil)"))(1n, "null"), (al_equal(hn, "if") && al_bool((n >= 2n)))(
    (() => {
      const c = xarGoRenderCond(head(args), env, stbl);
      const th = xarGoRenderExpr(head(tail(args)), env, stbl);
      const el = ((n >= 3n) ? xarGoRenderExpr(head(tail(tail(args))), env, stbl) : "nil");
      if ((al_truthy(xarStrContainsP(c, "\n")) ||
        al_truthy(xarStrContainsP(th, "\n")) ||
        al_truthy(xarStrContainsP(el, "\n")))) {
        return xarGoRenderIife(expr, env, stbl);
      } else {
        return ("func() any { if " + c + " { return " + th + " }; return " + el + " }()");
      }
    })()
  ), "alAt"(2n, "at", "char-code-at", "byte"), "alVecRef"(2n, "vec-ref", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref"), "alVecFromList"(
    1n,
    "i64-vec-from-list",
    "f64-vec-from-list",
    "f32-vec-from-list",
    "i32-vec-from-list",
    "u8-vec-from-list"
  ), "alVecSum"(1n, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"), (al_truthy(xarStrEq2(hn, "map-get", "get")) ? al_bool((n === 2n)) : null)(xarT15GoRenderMapRead(hn, args, env, stbl)), (al_truthy(xarStrEq2(hn, "map-get-or", "get-or")) ? al_bool((n === 3n)) : null)(xarT15GoRenderMapRead(hn, args, env, stbl)), "alVecGetOr"(3n, "vec-get-or", "pvec-get-or"), "alListHeadOr"(2n, "list-head-or"), "alHas"(2n, "map-has", "has"), "alMapFold"(3n, "map-fold"), "alPut"(3n, "map-put", "put"), "alDel"(2n, "map-del", "del"), "alSub"(3n, "slice", "substring", "sub"), "alLen"(
    1n,
    "string-length",
    "vec-len",
    "map-len",
    "length",
    "slice-len",
    "i64-vec-len",
    "f64-vec-len",
    "f32-vec-len",
    "i32-vec-len",
    "u8-vec-len",
    "len"
  ), (xarStrEq2(hn, "string-append", "cat"))(
    (() => {
      const vals = xarGoRenderExprList(args, env, stbl, null);
      if ((vals === null)) {
        return "\"\"";
      } else if ((tail(vals) === null)) {
        return head(vals);
      } else {
        return ("alCat(" + stringJoin(vals, ", ") + ")");
      }
    })()
  ), "alStr"(1n, "str", "number-to-string", "symbol-to-string", "f64->str"), "alSym"(1n, "string-to-symbol", "sym"), "alInt"(1n, "int", "string-to-number", "f64->int"), "alCons"(2n, "cons"), (al_equal(hn, "car") && al_bool((n === 1n)))(
    (() => {
      const pacc = xarT15GoPairFieldAccess(hn, head(args), env, stbl);
      if ((!(pacc === null))) {
        return pacc;
      } else {
        return ("alHead(" + xarGoRenderExpr(head(args), env, stbl) + ")");
      }
    })()
  ), (al_equal(hn, "cdr") && al_bool((n === 1n)))(
    (() => {
      const pacc = xarT15GoPairFieldAccess(hn, head(args), env, stbl);
      if ((!(pacc === null))) {
        return pacc;
      } else {
        return ("alTail(" + xarGoRenderExpr(head(args), env, stbl) + ")");
      }
    })()
  ), "alHead(alTail("("))")(1n, "cadr"), "alTail(alTail("("))")(1n, "cddr"), (al_equal(hn, "list") && al_bool((n === 0n)))("nil"), (xarStrEq2(hn, "list", "vec"))(
    (() => {
      const de = xarT18bGoDynListElem(args, env, stbl);
      return xarFmtDelim(
        ("[]" + ((de === null) ? "any" : de) + "{"),
        "}",
        xarGoRenderExprList(args, env, stbl, null),
        "\t",
        true,
        96n
      );
    })()
  ), (al_equal(hn, "make-map") && al_bool((n === 0n)))("map[any]any{}"), (al_equal(hn, "map"))(xarGoRenderMapExpr(args, env, stbl)), (al_equal(hn, "funcall") && al_bool((n >= 1n)))(
    (() => {
      const f = xarGoWrapRecv(xarGoRenderExpr(head(args), env, stbl));
      const restVals = xarGoRenderExprList(tail(args), env, stbl, null);
      return (f + "(" + stringJoin(restVals, ", ") + ")");
    })()
  ), "alApply"(2n, "apply"), (al_equal(hn, "future") && al_bool((n >= 1n)))(
    (() => {
      const bstr = xarGoRenderStmts(args, "ret", 1n, env, stbl, null, null);
      return ("alFuture(func() any {\n" + bstr + "})");
    })()
  ), "alForce"(1n, "force"), (al_equal(hn, "values"))(
    (() => {
      const vals = xarGoRenderExprList(args, env, stbl, null);
      if ((vals === null)) {
        return "nil";
      } else if ((tail(vals) === null)) {
        return head(vals);
      } else {
        return ("alValues(" + stringJoin(vals, ", ") + ")");
      }
    })()
  ), (al_equal(hn, "lambda"))(
    (
      pairp(args)
        ? xarGoRenderLambdaExpr(head(args), tail(args), env, stbl)
        : xarGoRenderLambdaExpr(null, null, env, stbl)
    )
  ), (al_equal(hn, "catch-return"))(
    (() => {
      const bstr = xarGoRenderStmts(((args === null) ? [null] : args), "ret", 1n, env, stbl, null, null);
      return ("alCatchReturn(func() any {\n" + bstr + "})");
    })()
  ), (al_equal(hn, "return-val"))(("alReturnVal(" + ((args === null) ? "nil" : xarGoRenderExpr(head(args), env, stbl)) + ")")), (al_equal(hn, "error"))(
    (() => {
      const vals = xarGoRenderExprList(args, env, stbl, null);
      return ("func() any { panic(" + al_list_head_or(vals, "\"error\"") + ") }()");
    })()
  ), (
    al_equal(hn, "let") ||
    (
      al_equal(hn, "par-let") ||
      (
        al_equal(hn, "let*") ||
        (
          al_equal(hn, "mv-let") ||
          (
            al_equal(hn, "bind") ||
            (
              al_equal(hn, "progn") ||
              (
                al_equal(hn, "with-arena") ||
                (
                  al_equal(hn, "cond") ||
                  (
                    al_equal(hn, "case") ||
                    (
                      al_equal(hn, "match") ||
                      (al_equal(hn, "recv-match") || (al_equal(hn, "setq") || al_equal(hn, "while")))
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  )(
    ((al_equal(hn, "setq") && (!((xarProperListLen(args) === 2n) && symbolp(head(args))))) ? "nil" : ((al_truthy(xarStrEq2(hn, "mv-let", "bind")) && (!(pairp(args) && pairp(tail(args))))) ? "nil" : (((al_equal(hn, "let") ||
        al_equal(hn, "par-let") ||
        al_equal(hn, "let*") ||
        al_equal(hn, "case") ||
        al_equal(hn, "match") ||
        al_equal(hn, "recv-match") ||
        al_equal(hn, "while")) &&
      (!pairp(args))) ? "nil" : xarGoRenderIife(expr, env, stbl))))
  ), (xarAdtCtorHeadP(hn, env, stbl))(xarGoRenderAdtLit(hn, args, env, stbl)), (xarT21aCallP(hn, env, stbl))(xarT21aGoCall(hn, args, env, stbl)), t(xarGoRenderUserCall(hn, args, env, stbl)));
}

/** Render any Alien expression in value position to a Go expression string, handling atoms, zero-field ADTs, vectors, and calls. */
export function xarGoRenderExpr(expr: unknown, env: unknown, stbl: unknown): unknown {
  if (al_truthy(xarT18MarkerP(expr))) {
    return xarT18Expr(expr, env, stbl, "go");
  } else if ((expr === null)) {
    return "nil";
  } else if ((al_eq(expr, true) && ((xarEnvRmap(env).get("t") ?? null) === null))) {
    return "true";
  } else if (numberp(expr)) {
    return xarGoIntLit(expr);
  } else if (f64p(expr)) {
    return xarGoF64Lit(expr);
  } else if (stringp(expr)) {
    return xarGoEscapeStr(expr);
  } else if (symbolp(expr)) {
    if ((((xarEnvRmap(env).get(al_str(expr)) ?? null) === null) &&
      al_truthy(xarAdtZeroFieldInP(expr, env, stbl)))) {
      return (xarGoAdtVname(al_str(expr), env, stbl, xarEnvKw(env)) + "{}");
    } else {
      return xarGoEnvLookup(al_str(expr), env, stbl);
    }
  } else if (vecp(expr)) {
    return xarFmtDelim(
      "[]any{",
      "}",
      xarGoRenderExprList(xarVecToList(expr), env, stbl, null),
      "\t",
      true,
      96n
    );
  } else if (pairp(expr)) {
    const hd = head(expr);
    if (symbolp(hd)) {
      return xarGoRenderBuiltinExpr(expr, env, stbl);
    } else {
      const fn = xarGoWrapRecv(xarGoRenderExpr(hd, env, stbl));
      const vals = xarGoRenderExprList(tail(expr), env, stbl, null);
      return xarFmtDelim((fn + "("), ")", vals, "\t", true, 96n);
    }
  } else {
    return "nil";
  }
}

xarCgeMTwin(def_2(
  xarLPatOr,
  pats(scrut, env, stbl, acc),
  (
    (!pairp(pats))
      ? ((acc === null) ? "false" : ("(" + stringJoin(reverse(acc), " || ") + ")"))
      : xarLPatOr(tail(pats), scrut, env, stbl, cons(xarLPatCond(head(pats), scrut, env, stbl), acc))
  )
));

/** Compile a fixed-length `(list ...)` match pattern into nested Go `alIsPair`/`alHead`/`alTail` checks ending in `== nil`. */
export function xarGoPatList(pats: unknown, scrut: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(pats))) {
    return ("(" + scrut + " == nil)");
  } else {
    const c0 = xarGoPatCond(head(pats), ("alHead(" + scrut + ")"), env, stbl);
    const c1 = xarGoPatList(tail(pats), ("alTail(" + scrut + ")"), env, stbl);
    const parts = (
      al_equal(c0, "true")
        ? [("alIsPair(" + scrut + ")"), c1]
        : [("alIsPair(" + scrut + ")"), c0, c1]
    );
    return xarFmtBinChain(parts, "&&", "\t", 96n);
  }
}

/** Compile a `(vec ...)` match pattern into a Go `alIsVec` + length check conjoined with indexed element predicates. */
export function xarGoPatVec(pats: unknown, idx: unknown, n: unknown, scrut: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    const hdr = ("alIsVec(" + scrut + ") && (alLen(" + scrut + ") == " + al_str(n) + ")");
    return ("(" + stringJoin(cons(hdr, reverse(acc)), " && ") + ")");
  } else {
    return xarGoPatVec(tail(pats), al_wrap((idx + 1n)), n, scrut, env, stbl, cons(xarGoPatCond(head(pats), ("alAt(" + scrut + ", " + al_str(idx) + ")"), env, stbl), acc));
  }
}

xarCgeMTwin(def_2(
  xarLScrutIsStructP,
  scrut(sname, stbl),
  (
    (stbl === null)
      ? null
      : (() => {
        const lt = (stbl.get((xarLPick("__go_ltype_", "__cpp_ltype_") + scrut)) ?? null);
        return (
          stringp(lt)
            ? (
              al_equal(lt, sname)
                ? true
                : ((al_len(lt) > al_len(sname)) ? stringEqAt(lt, 0n, (sname + xarLPick("[", "<"))) : null)
            )
            : null
        );
      })()
  )
), def_2(
  xarLSingleAdtP,
  hn(env, stbl),
  (() => {
    const [ak, _bk, _m, _tm] = xarResolveAdtVar(hn, env, stbl);
    return (
      al_bool((!(ak === null))) &&
      (
        al_bool((!(stbl === null))) &&
        al_bool(stbl.has((xarLPick("__go_single_", "__cpp_single_") + ak)))
      )
    );
  })()
));

/**
 * Compile struct or ADT pattern sub-patterns into Go field predicates, using direct field selection
 * when the scrutinee already has the concrete struct type and type assertions otherwise.
 */
export function xarGoPatStructFields(sname: unknown, direct: unknown, wrapAny: unknown, fields: unknown, args: unknown, scrut: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(args)))) {
    return reverse(acc);
  } else {
    const f = xarGoFieldName(al_str(head(fields)), xarGoStblKw(stbl));
    const facc = (al_truthy(direct) ? (scrut + "." + f) : (al_truthy(wrapAny) ? ("any(" + scrut + ").(" + sname + ")." + f) : (scrut + ".(" + sname + ")." + f)));
    const sub = xarGoPatCond(head(args), facc, env, stbl);
    return xarGoPatStructFields(sname, direct, wrapAny, tail(fields), tail(args), scrut, env, stbl, (al_equal(sub, "true") ? acc : cons(sub, acc)));
  }
}

xarCgeMTwin(def_2(
  xarLPatStructName,
  hn(scrut, env, stbl, kw),
  (() => {
    const vname0 = xarLAdtVname(hn, env, stbl, kw);
    const [ak, _bk, _m, _tm] = xarResolveAdtVar(hn, env, stbl);
    const adtTname = (
      ((!(ak === null)) && (!(stbl === null)))
        ? (stbl.get((xarLPick("__go_vgeneric_", "__cpp_vgeneric_") + ak)) ?? null)
        : null
    );
    const lt = ((stbl === null) ? null : (stbl.get((xarLPick("__go_ltype_", "__cpp_ltype_") + scrut)) ?? null));
    const targs = (
      ((!(adtTname === null)) && stringp(lt))
        ? (xarLPick(xarLExtractTargs, xarLExtractTargsAny))(lt, adtTname)
        : ""
    );
    return (vname0 + targs);
  })()
));

/**
 * Compile a struct or ADT variant pattern into a zero-import Go type-assertion check (or direct match
 * when the scrutinee already holds a 1-variant concrete struct) conjoined with field predicates.
 */
export function xarGoPatStruct(hn: unknown, fields: unknown, args: unknown, scrut: unknown, env: unknown, stbl: unknown): unknown {
  const kw = xarGoStblKw(stbl);
  const sname = xarGoPatStructName(hn, scrut, env, stbl, kw);
  const isSingle = xarGoSingleAdtP(hn, env, stbl);
  const direct = (al_truthy(isSingle) ? xarGoScrutIsStructP(scrut, sname, stbl) : null);
  const hdr = (al_truthy(direct) ? "true" : (al_truthy(isSingle) ? ("func() bool { _, ok := any(" + scrut + ").(" + sname + "); return ok }()") : ("func() bool { _, ok := " + scrut + ".(" + sname + "); return ok }()")));
  const subs = xarGoPatStructFields(sname, direct, isSingle, fields, args, scrut, env, stbl, null);
  if ((subs === null)) {
    return hdr;
  } else if (al_truthy(direct)) {
    if ((tail(subs) === null)) {
      return head(subs);
    } else {
      return ("(" + stringJoin(subs, " && ") + ")");
    }
  } else {
    return ("(" + stringJoin(cons(hdr, subs), " && ") + ")");
  }
}

/** Compile a quoted literal pattern into a Go `==` test for scalars/symbols or `alEqual` for compound values. */
export function xarGoPatQuoteEq(q: unknown, scrut: unknown): unknown {
  if ((q === null)) {
    return ("(" + scrut + " == nil)");
  } else if (al_eq(q, true)) {
    return ("(" + scrut + " == true)");
  } else if ((numberp(q) || al_truthy(xarFiniteF64P(q)) || stringp(q) || symbolp(q))) {
    return ("(" + scrut + " == " + xarGoRenderQuote(q) + ")");
  } else {
    return ("alEqual(" + scrut + ", " + xarGoRenderQuote(q) + ")");
  }
}

/** Compile a single Alien `match` pattern into a Go boolean predicate expression over the scrutinee. */
export function xarGoPatCond(pat: unknown, scrut: unknown, env: unknown, stbl: unknown): unknown {
  if ((pat === null)) {
    return ("(" + scrut + " == nil)");
  } else if (al_eq(pat, true)) {
    return ("(" + scrut + " == true)");
  } else if (numberp(pat)) {
    return ("(" + scrut + " == " + xarGoIntLit(pat) + ")");
  } else if (f64p(pat)) {
    if (al_truthy(xarFiniteF64P(pat))) {
      return ("(" + scrut + " == " + xarGoF64Lit(pat) + ")");
    } else {
      return ("alEqual(" + scrut + ", " + xarGoF64Lit(pat) + ")");
    }
  } else if (stringp(pat)) {
    return ("(" + scrut + " == " + xarGoEscapeStr(pat) + ")");
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if (al_equal(nm, "nil")) {
      return ("(" + scrut + " == nil)");
    } else if (al_equal(nm, "t")) {
      return ("(" + scrut + " == true)");
    } else if (al_truthy(xarAdtZeroFieldInP(pat, env, stbl))) {
      return xarGoPatStruct(nm, null, null, scrut, env, stbl);
    } else {
      return "true";
    }
  } else if ((!pairp(pat))) {
    return "true";
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return xarGoPatQuoteEq(head(tail(pat)), scrut);
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("__xa_vec_lit")))) {
    return ("alEqual(" + scrut + ", " + xarGoRenderQuote(pat) + ")");
  } else if (symbolp(head(pat))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if (al_equal(hn, "or")) {
      return xarGoPatOr(args, scrut, env, stbl, null);
    } else if (al_equal(hn, "cons")) {
      if ((xarProperListLen(args) === 2n)) {
        return ("(alIsPair(" + scrut + ") && " + xarGoPatCond(head(args), ("alHead(" + scrut + ")"), env, stbl) + " && " + xarGoPatCond(head(tail(args)), ("alTail(" + scrut + ")"), env, stbl) + ")");
      } else {
        return "false";
      }
    } else if (al_equal(hn, "list")) {
      return xarGoPatList(args, scrut, env, stbl);
    } else if (al_equal(hn, "vec")) {
      return xarGoPatVec(args, 0n, xarProperListLen(args), scrut, env, stbl, null);
    } else if (al_truthy(xarStblHasInP(hn, env, stbl))) {
      return xarGoPatStruct(hn, xarStblGetFieldsIn(hn, env, stbl), args, scrut, env, stbl);
    } else {
      return "false";
    }
  } else {
    return "false";
  }
}

xarCgeMTwin(def_2(
  xarLPatCollectListBinds,
  pats(access, env, stbl, acc),
  (
    (!pairp(pats))
      ? acc
      : xarLPatCollectListBinds(
        tail(pats),
        (xarLPick("alTail(", "al_tail(") + access + ")"),
        env,
        stbl,
        xarLPatCollectBinds(head(pats), (xarLPick("alHead(", "al_head(") + access + ")"), env, stbl, acc)
      )
  )
));

/** Collect pattern variable bindings from a `(vec ...)` pattern using indexed `alAt(scrut, i)` accessors. */
export function xarGoPatCollectVecBinds(pats: unknown, idx: unknown, access: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return acc;
  } else {
    return xarGoPatCollectVecBinds(tail(pats), al_wrap((idx + 1n)), access, env, stbl, xarGoPatCollectBinds(head(pats), ("alAt(" + access + ", " + al_str(idx) + ")"), env, stbl, acc));
  }
}

/** Collect pattern variable bindings from struct or ADT pattern fields via Go field selectors. */
export function xarGoPatCollectStructBinds(sname: unknown, direct: unknown, wrapAny: unknown, fields: unknown, args: unknown, access: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(args)))) {
    return acc;
  } else {
    const f = xarGoFieldName(al_str(head(fields)), xarGoStblKw(stbl));
    const facc = (al_truthy(direct) ? (access + "." + f) : (al_truthy(wrapAny) ? ("any(" + access + ").(" + sname + ")." + f) : (access + ".(" + sname + ")." + f)));
    return xarGoPatCollectStructBinds(sname, direct, wrapAny, tail(fields), tail(args), access, env, stbl, xarGoPatCollectBinds(head(args), facc, env, stbl, acc));
  }
}

/** Walk a `match` pattern and accumulate `(var . access-expr)` pairs for every non-wildcard pattern variable. */
export function xarGoPatCollectBinds(pat: unknown, access: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if ((al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xarAdtZeroFieldInP(pat, env, stbl)))) {
      return acc;
    } else {
      return cons(cons(pat, access), acc);
    }
  } else if ((!pairp(pat))) {
    return acc;
  } else if ((symbolp(head(pat)) &&
    (al_eq(head(pat), sym("quote")) ||
      al_eq(head(pat), sym("__xa_vec_lit")) ||
      al_eq(head(pat), sym("or"))))) {
    return acc;
  } else if (symbolp(head(pat))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if ((al_equal(hn, "cons") && (xarProperListLen(args) === 2n))) {
      return xarGoPatCollectBinds(head(tail(args)), ("alTail(" + access + ")"), env, stbl, xarGoPatCollectBinds(head(args), ("alHead(" + access + ")"), env, stbl, acc));
    } else if (al_equal(hn, "list")) {
      return xarGoPatCollectListBinds(args, access, env, stbl, acc);
    } else if (al_equal(hn, "vec")) {
      return xarGoPatCollectVecBinds(args, 0n, access, env, stbl, acc);
    } else if (al_truthy(xarStblHasInP(hn, env, stbl))) {
      const sname = xarGoPatStructName(hn, access, env, stbl, xarGoStblKw(stbl));
      const isSingle = xarGoSingleAdtP(hn, env, stbl);
      const direct = (al_truthy(isSingle) ? xarGoScrutIsStructP(access, sname, stbl) : null);
      return xarGoPatCollectStructBinds(sname, direct, isSingle, xarStblGetFieldsIn(hn, env, stbl), args, access, env, stbl, acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/** Collect struct sub-field predicates directly from a bound typed variable SV instead of repeating type assertions. */
export function xarGoPatStructFieldsDirect(fields: unknown, args: unknown, sv: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(args)))) {
    return reverse(acc);
  } else {
    const f = xarGoFieldName(al_str(head(fields)), xarGoStblKw(stbl));
    const sub = xarGoPatCond(head(args), (sv + "." + f), env, stbl);
    return xarGoPatStructFieldsDirect(tail(fields), tail(args), sv, env, stbl, (al_equal(sub, "true") ? acc : cons(sub, acc)));
  }
}

/** Collect pattern variable bindings directly from a bound typed variable SV instead of repeating type assertions. */
export function xarGoPatCollectStructBindsDirect(fields: unknown, args: unknown, sv: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(args)))) {
    return acc;
  } else {
    const f = xarGoFieldName(al_str(head(fields)), xarGoStblKw(stbl));
    const facc = (sv + "." + f);
    return xarGoPatCollectStructBindsDirect(tail(fields), tail(args), sv, env, stbl, xarGoPatCollectBinds(head(args), facc, env, stbl, acc));
  }
}

/**
 * Detect whether PAT is a direct struct or ADT variant pattern, returning
 * `(values t sname fields pargs is-single direct)` with generic/multi-variant resolution.
 */
export function xarGoMatchStructPatInfo(pat: unknown, scrut: unknown, env: unknown, stbl: unknown): unknown {
  const kw = xarGoStblKw(stbl);
  if ((symbolp(pat) && al_truthy(xarAdtZeroFieldInP(pat, env, stbl)))) {
    const hn = al_str(pat);
    const sname = xarGoPatStructName(hn, scrut, env, stbl, kw);
    const isSingle = xarGoSingleAdtP(hn, env, stbl);
    const direct = (al_truthy(isSingle) ? xarGoScrutIsStructP(scrut, sname, stbl) : null);
    return [true, sname, null, null, isSingle, direct];
  } else if ((pairp(pat) && symbolp(head(pat)) && al_truthy(xarStblHasInP(al_str(head(pat)), env, stbl)))) {
    const hn = al_str(head(pat));
    const sname = xarGoPatStructName(hn, scrut, env, stbl, kw);
    const isSingle = xarGoSingleAdtP(hn, env, stbl);
    const direct = (al_truthy(isSingle) ? xarGoScrutIsStructP(scrut, sname, stbl) : null);
    return [true, sname, xarStblGetFieldsIn(hn, env, stbl), tail(pat), isSingle, direct];
  } else {
    return [null, null, null, null, null, null];
  }
}

/**
 * Emit Go `:=` (or `_ =`) binding statements for collected pattern variables (with `_ = nm` so unused
 * pattern binders never fail `go vet`) and return the extended lexical scope.
 */
export function xarGoEmitPatBinds(bnds: unknown, lvl: unknown, env: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, bytesConcat(reverse(acc))];
  } else {
    const sym_2 = head(head(bnds));
    const aexpr = tail(head(bnds));
    const pad = xarGoIndent(lvl);
    const a2 = xarIndentCont(aexpr, pad);
    const [nm, env2] = xarGoEnvAllocWild(sym_2, env);
    const line = (
      al_equal(nm, "_")
        ? (pad + "_ = " + a2 + "\n")
        : (pad + nm + " := " + a2 + "\n" + pad + "_ = " + nm + "\n")
    );
    return xarGoEmitPatBinds(tail(bnds), lvl, env2, cons(line, acc));
  }
}

/**
 * Build typed local `:=` binding statements (with `_ = nm` guards against unused-var errors) for
 * a zero-arg Go `:when` guard IIFE so bound pattern fields keep their static Go types.
 */
export function xarGoGuardBindStmts(bnds: unknown, env2: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return stringJoin(reverse(acc), "; ");
  } else {
    const b = head(bnds);
    const nm = xarGoEnvLookup(al_str(head(b)), env2, null);
    const ax = tail(b);
    const stmt = (al_equal(nm, "_") ? ("_ = " + ax) : (nm + " := " + ax + "; _ = " + nm));
    return xarGoGuardBindStmts(tail(bnds), env2, cons(stmt, acc));
  }
}

/**
 * Render a `:when` match guard in Go, wrapping it in a zero-arg `func() bool { ... }()` IIFE when
 * pattern variables are in scope so Go preserves concrete inferred field types.
 */
export function xarGoRenderGuardWithBinds(guard: unknown, bnds: unknown, env2: unknown, stbl: unknown): unknown {
  const gstr = xarGoRenderCond(guard, env2, stbl);
  if ((bnds === null)) {
    return gstr;
  } else {
    return ("func() bool { " + xarGoGuardBindStmts(bnds, env2, null) + "; return " + gstr + " }()");
  }
}

/**
 * Emit a fallback return statement for empty/non-exhaustive Go value paths (`return nil` for `any`,
 * `panic("non-exhaustive")` for concrete typed functions where `nil` is not assignable).
 */
export function xarGoEmitNilFallback(mode: unknown, lvl: unknown, multiRet: unknown): unknown {
  if (al_equal(mode, "void")) {
    return "";
  } else if (al_equal(mode, "ret-typed")) {
    return (xarGoIndent(lvl) + "panic(\"non-exhaustive\")\n");
  } else {
    return xarGoEmitRetStr("nil", mode, lvl, multiRet);
  }
}

/**
 * Render a Go match-arm body at depth `blvl` after the `pre` bindings, nesting it under `if <guard>`
 * when the clause carries a `:when` guard.
 */
// local
function xarGoGuardedBody(pre: unknown, hasG: unknown, guard: unknown, body: unknown, mode: unknown, blvl: unknown, env: unknown, stbl: unknown, multiRet: unknown): unknown {
  if (al_truthy(hasG)) {
    const padk = xarGoIndent(blvl);
    const gstr = xarIndentCont(xarGoRenderCond(guard, env, stbl), padk);
    const bstr = xarGoRenderStmts(body, mode, al_wrap((blvl + 1n)), env, stbl, multiRet, null);
    return (pre + padk + "if " + gstr + " {\n" + bstr + padk + "}\n");
  } else {
    return (pre + xarGoRenderStmts(body, mode, blvl, env, stbl, multiRet, null));
  }
}

/**
 * Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern in return
 * mode, negating prior alternative predicates before falling through to remaining clauses.
 */
export function xarGoRenderRetMatchOrGuarded(scrut: unknown, alts: unknown, guard: unknown, body: unknown, rem: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, first: unknown, isAdt: unknown, multiRet: unknown, prevConds: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    const acc2 = (al_truthy(first) ? acc : cons((xarGoIndent(lvl) + "}\n"), acc));
    return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, acc2);
  } else {
    const pat = head(alts);
    const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
    const condBase = (al_truthy(isWild) ? "true" : xarGoPatCond(pat, scrut, env, stbl));
    const baseTrue = al_equal(condBase, "true");
    const pad = xarGoIndent(lvl);
    const bnds = (al_truthy(isWild) ? null : reverse(xarGoPatCollectBinds(pat, scrut, env, stbl, null)));
    const [env2, bndS] = xarGoEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
    const gstr = xarGoRenderGuardWithBinds(guard, bnds, env2, stbl);
    const c1 = (al_truthy(baseTrue) ? gstr : (condBase + " && " + gstr));
    const condS = xarIndentCont(xarPrependPrevNegs(prevConds, c1, "go"), pad);
    const bstr = xarGoRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl, multiRet, null);
    const hdr = (pad + (al_truthy(first) ? "if " : "} else if ") + condS + " {\n");
    return xarGoRenderRetMatchOrGuarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, null, isAdt, multiRet, cons(condBase, prevConds), cons(bstr, cons(bndS, cons(hdr, acc))));
  }
}

/**
 * Emit sequential return-mode Go `if` blocks for Alien `match` clauses using native `if v, ok := scrut.(T); ok`
 * checks, concrete 1-variant direct struct access, and `(or ...)` binding expansion.
 */
export function xarGoRenderRetMatchClauses(scrut: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isAdt: unknown, multiRet: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    return bytesConcat(reverse(cons(xarGoEmitNilFallback(mode, lvl, multiRet), acc)));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, acc);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const body = ((rawBody === null) ? [null] : rawBody);
      if (al_truthy(xarPatHasOrBindsInP(pat, env, stbl))) {
        const alts = xarPatExpandOrsIn(pat, env, stbl);
        if (al_truthy(hasG)) {
          return xarGoRenderRetMatchOrGuarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, true, isAdt, multiRet, null, acc);
        } else {
          return xarGoRenderRetMatchClauses(scrut, xarOrPlainClauses(alts, body, rem), mode, lvl, env, stbl, isAdt, multiRet, acc);
        }
      } else {
        const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
        const pad = xarGoIndent(lvl);
        const pad1 = xarGoIndent(al_wrap((lvl + 1n)));
        const [isSp, sname, fields, pargs, isSingle, direct] = (
  al_truthy(isWild)
    ? [null, null, null, null, null, null]
    : xarGoMatchStructPatInfo(pat, scrut, env, stbl)
);
        if (al_truthy(isSp)) {
          if (al_truthy(direct)) {
            const subConds = xarGoPatStructFieldsDirect(fields, pargs, scrut, env, stbl, null);
            const bnds = reverse(xarGoPatCollectStructBindsDirect(fields, pargs, scrut, env, stbl, null));
            if (((subConds === null) && (!al_truthy(hasG)))) {
              const [env2, bs0] = xarGoEmitPatBinds(bnds, lvl, env, null);
              const b0 = xarGoRenderStmts(body, mode, lvl, env2, stbl, multiRet, null);
              return bytesConcat(reverse(cons(b0, cons(bs0, acc))));
            } else if ((subConds === null)) {
              const [env2, bndS] = xarGoEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
              const gstr = xarIndentCont(xarGoRenderCond(guard, env2, stbl), pad1);
              const bstr = xarGoRenderStmts(body, mode, al_wrap((lvl + 2n)), env2, stbl, multiRet, null);
              const blk = (pad + "{\n" + bndS + pad1 + "if " + gstr + " {\n" + bstr + pad1 + "}\n" + pad + "}\n");
              return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, cons(blk, acc));
            } else {
              const subC = ((tail(subConds) === null) ? head(subConds) : xarFmtBinChain(subConds, "&&", "\t", 92n));
              const [env2, bndS] = xarGoEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
              const inner = xarGoGuardedBody(bndS, hasG, guard, body, mode, al_wrap((lvl + 1n)), env2, stbl, multiRet);
              const blk = (pad + "if " + xarIndentCont(subC, pad) + " {\n" + inner + pad + "}\n");
              return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, cons(blk, acc));
            }
          } else {
            const assertExpr = (al_truthy(isSingle) ? ("any(" + scrut + ").(" + sname + ")") : (scrut + ".(" + sname + ")"));
            const [sv, envS] = xarGoEnvAlloc(sym("__xar_v"), env);
            const subConds = xarGoPatStructFieldsDirect(fields, pargs, sv, env, stbl, null);
            const bnds = reverse(xarGoPatCollectStructBindsDirect(fields, pargs, sv, env, stbl, null));
            if (((subConds === null) && (bnds === null))) {
              const inner = xarGoGuardedBody("", hasG, guard, body, mode, al_wrap((lvl + 1n)), env, stbl, multiRet);
              const blk = (pad + "if _, ok := " + assertExpr + "; ok {\n" + inner + pad + "}\n");
              return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, cons(blk, acc));
            } else if ((subConds === null)) {
              const [env2, bndS] = xarGoEmitPatBinds(bnds, al_wrap((lvl + 1n)), envS, null);
              const inner = xarGoGuardedBody(bndS, hasG, guard, body, mode, al_wrap((lvl + 1n)), env2, stbl, multiRet);
              const blk = (pad + "if " + sv + ", ok := " + assertExpr + "; ok {\n" + inner + pad + "}\n");
              return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, cons(blk, acc));
            } else {
              const subC = ((tail(subConds) === null) ? head(subConds) : xarFmtBinChain(subConds, "&&", "\t", 92n));
              const svUsed = ((!(bnds === null)) ? true : xarStrContainsP(subC, sv));
              const svLhs = (al_truthy(svUsed) ? sv : "_");
              const pad2 = xarGoIndent(al_wrap((lvl + 2n)));
              const [env2, bndS] = xarGoEmitPatBinds(bnds, al_wrap((lvl + 2n)), envS, null);
              const inner2 = xarGoGuardedBody(bndS, hasG, guard, body, mode, al_wrap((lvl + 2n)), env2, stbl, multiRet);
              const blk = (pad + "if " + svLhs + ", ok := " + assertExpr + "; ok {\n" + pad1 + "if " + xarIndentCont(subC, pad1) + " {\n" + inner2 + pad1 + "}\n" + pad + "}\n");
              return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, cons(blk, acc));
            }
          }
        } else {
          const condBase = (al_truthy(isWild) ? "true" : xarGoPatCond(pat, scrut, env, stbl));
          const baseTrue = al_equal(condBase, "true");
          const isElse = ((!al_truthy(hasG)) ? baseTrue : null);
          const bnds = (al_truthy(isWild) ? null : reverse(xarGoPatCollectBinds(pat, scrut, env, stbl, null)));
          if (al_truthy(isElse)) {
            const [env2, bs0] = xarGoEmitPatBinds(bnds, lvl, env, null);
            const b0 = xarGoRenderStmts(body, mode, lvl, env2, stbl, multiRet, null);
            return bytesConcat(reverse(cons(b0, cons(bs0, acc))));
          } else if ((al_truthy(baseTrue) && al_truthy(hasG))) {
            if ((bnds === null)) {
              const gstr = xarIndentCont(xarGoRenderCond(guard, env, stbl), pad);
              const bstr = xarGoRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, multiRet, null);
              const blk = (pad + "if " + gstr + " {\n" + bstr + pad + "}\n");
              return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, cons(blk, acc));
            } else {
              const [env2, bndS] = xarGoEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
              const gstr = xarIndentCont(xarGoRenderCond(guard, env2, stbl), pad1);
              const bstr = xarGoRenderStmts(body, mode, al_wrap((lvl + 2n)), env2, stbl, multiRet, null);
              const blk = (pad + "{\n" + bndS + pad1 + "if " + gstr + " {\n" + bstr + pad1 + "}\n" + pad + "}\n");
              return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, cons(blk, acc));
            }
          } else {
            const [env2, bndS] = xarGoEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
            const inner = xarGoGuardedBody(bndS, hasG, guard, body, mode, al_wrap((lvl + 1n)), env2, stbl, multiRet);
            const blk = (pad + "if " + xarIndentCont(condBase, pad) + " {\n" + inner + pad + "}\n");
            return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, cons(blk, acc));
          }
        }
      }
    }
  }
}

/**
 * Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern that binds
 * variables in void/if-chain mode, negating prior alternative predicates so the first match owns the guard.
 */
export function xarGoRenderMatchOrGuarded(scrut: unknown, alts: unknown, guard: unknown, body: unknown, rem: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, first: unknown, isAdt: unknown, multiRet: unknown, prevConds: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return xarGoRenderMatchClauses(scrut, rem, mode, lvl, env, stbl, first, isAdt, multiRet, acc);
  } else {
    const pat = head(alts);
    const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
    const condBase = (al_truthy(isWild) ? "true" : xarGoPatCond(pat, scrut, env, stbl));
    const baseTrue = al_equal(condBase, "true");
    const pad = xarGoIndent(lvl);
    const bnds = (al_truthy(isWild) ? null : reverse(xarGoPatCollectBinds(pat, scrut, env, stbl, null)));
    const [env2, bndS] = xarGoEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
    const gstr = xarGoRenderGuardWithBinds(guard, bnds, env2, stbl);
    const c1 = (al_truthy(baseTrue) ? gstr : (condBase + " && " + gstr));
    const condS = xarIndentCont(xarPrependPrevNegs(prevConds, c1, "go"), pad);
    const bstr = xarGoRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl, multiRet, null);
    const hdr = (pad + (al_truthy(first) ? "if " : "} else if ") + condS + " {\n");
    return xarGoRenderMatchOrGuarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, null, isAdt, multiRet, cons(condBase, prevConds), cons(bstr, cons(bndS, cons(hdr, acc))));
  }
}

/**
 * Emit an `if` / `else if` / `else` chain (or sequential `if` blocks in return mode) for Alien `match`
 * clauses with pattern predicates, bindings, `(or ...)` binding expansion, and `:when` guards.
 */
export function xarGoRenderMatchClauses(scrut: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, first: unknown, isAdt: unknown, multiRet: unknown, acc: unknown): unknown {
  if ((al_truthy(first) && (acc === null) && (!(al_equal(mode, "void"))))) {
    return xarGoRenderRetMatchClauses(scrut, clauses, mode, lvl, env, stbl, isAdt, multiRet, null);
  } else if ((!pairp(clauses))) {
    if ((!(al_equal(mode, "void")))) {
      const pad = xarGoIndent(lvl);
      const retNil = (
        al_truthy(first)
          ? xarGoEmitNilFallback(mode, lvl, multiRet)
          : (pad + "} else {\n" + xarGoEmitNilFallback(mode, al_wrap((lvl + 1n)), multiRet) + pad + "}\n")
      );
      return bytesConcat(reverse(cons(retNil, acc)));
    } else {
      const cls = ((!al_truthy(first)) ? cons((xarGoIndent(lvl) + "}\n"), acc) : acc);
      return bytesConcat(reverse(cls));
    }
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarGoRenderMatchClauses(scrut, rem, mode, lvl, env, stbl, first, isAdt, multiRet, acc);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const body = ((rawBody === null) ? [null] : rawBody);
      if (al_truthy(xarPatHasOrBindsInP(pat, env, stbl))) {
        const alts = xarPatExpandOrsIn(pat, env, stbl);
        if (al_truthy(hasG)) {
          return xarGoRenderMatchOrGuarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, first, isAdt, multiRet, null, acc);
        } else {
          return xarGoRenderMatchClauses(scrut, xarOrPlainClauses(alts, body, rem), mode, lvl, env, stbl, first, isAdt, multiRet, acc);
        }
      } else {
        const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
        const condBase = (al_truthy(isWild) ? "true" : xarGoPatCond(pat, scrut, env, stbl));
        const baseTrue = al_equal(condBase, "true");
        const isElse = ((!al_truthy(hasG)) ? baseTrue : null);
        const pad = xarGoIndent(lvl);
        const bnds = (al_truthy(isWild) ? null : reverse(xarGoPatCollectBinds(pat, scrut, env, stbl, null)));
        const [env2, bndS] = xarGoEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, null);
        const gstr = (al_truthy(hasG) ? xarGoRenderGuardWithBinds(guard, bnds, env2, stbl) : null);
        const condS = ((!al_truthy(hasG)) ? condBase : (al_truthy(baseTrue) ? gstr : xarFmtBinChain([condBase, gstr], "&&", "\t", 92n)));
        const condI = xarIndentCont(condS, pad);
        const bstr = xarGoRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl, multiRet, null);
        if ((al_truthy(first) && al_truthy(isElse))) {
          const [_e, bs0] = xarGoEmitPatBinds(bnds, lvl, env, null);
          const b0 = xarGoRenderStmts(body, mode, lvl, env2, stbl, multiRet, null);
          return bytesConcat(reverse(cons(b0, cons(bs0, acc))));
        } else {
          const hdr = (al_truthy(first) ? (pad + "if " + condI + " {\n") : (al_truthy(isElse) ? (pad + "} else {\n") : (pad + "} else if " + condI + " {\n")));
          if (al_truthy(isElse)) {
            return bytesConcat(reverse(cons((pad + "}\n"), cons(bstr, cons(bndS, cons(hdr, acc))))));
          } else {
            return xarGoRenderMatchClauses(scrut, rem, mode, lvl, env, stbl, null, isAdt, multiRet, cons(bstr, cons(bndS, cons(hdr, acc))));
          }
        }
      }
    }
  }
}

/** True when S is a simple call expression safe as a bare void Go statement (no leading parens/ops). */
export function xarGoCallStmtP(s: unknown): unknown {
  const n = al_len(s);
  return (
    (n >= 3n)
      ? (
        (al_at(s, al_wrap((n - 1n))) === 41n)
          ? (
            al_truthy((() => {
              const c0 = al_at(s, 0n);
              return (
                (al_bool((c0 >= 97n)) && al_bool((c0 <= 122n))) ||
                ((al_bool((c0 >= 65n)) && al_bool((c0 <= 90n))) || al_bool((c0 === 95n)))
              );
            })())
              ? (() => {
                const p = stringFind(s, "(", 0n);
                return (al_bool((p > 0n)) && al_bool((!(al_truthy(xarStrContainsP(al_sub(s, 0n, p), " "))))));
              })()
              : null
          )
          : null
      )
      : null
  );
}

