// [Alien pure view (ts) | 212 fns, 0 structs | 1 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Construct a normalized extern-c declaration record: (extern-c alien-name c-sym params-typed ret-type). */
export function xaFfiMkExtern(alienName: unknown, cSym: unknown, paramsTyped: unknown, retType: unknown): unknown {
  return [sym("extern-c"), alienName, cSym, paramsTyped, retType];
}

/** Construct a normalized export-c declaration record: (export-c c-sym alien-fn params-typed ret-type [on-error]). */
export function xaFfiMkExport(cSym: unknown, alienFn: unknown, paramsTyped: unknown, retType: unknown): unknown {
  return [sym("export-c"), cSym, alienFn, paramsTyped, retType];
}

/** Construct a normalized export-c declaration record with an optional non-zero integer error sentinel at slot 5. */
export function xaFfiMkExportErr(cSym: unknown, alienFn: unknown, paramsTyped: unknown, retType: unknown, onError: unknown): unknown {
  if (((onError === null) || al_equal(onError, 0n))) {
    return [sym("export-c"), cSym, alienFn, paramsTyped, retType];
  } else {
    return [sym("export-c"), cSym, alienFn, paramsTyped, retType, onError];
  }
}

/** Return the Alien-side binding name of an extern-c declaration. */
export function xaFfiExtAlienName(d: unknown): unknown {
  return nth(1n, d);
}

/** Return the logical C linker symbol name of an extern-c declaration. */
export function xaFfiExtCSym(d: unknown): unknown {
  return nth(2n, d);
}

/** Return the typed parameter list ((name . ffi-ty) ...) of an extern-c declaration. */
export function xaFfiExtParams(d: unknown): unknown {
  return nth(3n, d);
}

/** Return the FFI return type string of an extern-c declaration. */
export function xaFfiExtRet(d: unknown): unknown {
  return nth(4n, d);
}

/** Return the logical C linker symbol name of an export-c declaration. */
export function xaFfiExpCSym(d: unknown): unknown {
  return nth(1n, d);
}

/** Return the target Alien function name of an export-c declaration. */
export function xaFfiExpAlienFn(d: unknown): unknown {
  return nth(2n, d);
}

/** Return the typed parameter list ((name . ffi-ty) ...) of an export-c declaration. */
export function xaFfiExpParams(d: unknown): unknown {
  return nth(3n, d);
}

/** Return the FFI return type string of an export-c declaration. */
export function xaFfiExpRet(d: unknown): unknown {
  return nth(4n, d);
}

/** Return the compile-time integer error sentinel of an export-c declaration (default 0). */
export function xaFfiExpOnError(d: unknown): unknown {
  const t5 = tail(tail(tail(tail(tail(d)))));
  if (pairp(t5)) {
    return head(t5);
  } else {
    return 0n;
  }
}

/** Check whether an ASCII byte code is a valid C identifier leading character (`A-Z`, `a-z`, `_`). */
export function xaFfiCIdentStartP(c: unknown): unknown {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    ((al_bool((c >= 97n)) && al_bool((c <= 122n))) || al_bool((c === 95n)))
  );
}

/** Check whether an ASCII byte code is a valid C identifier continuation character (`A-Z`, `a-z`, `0-9`, `_`). */
export function xaFfiCIdentContP(c: unknown): unknown {
  return al_or(xaFfiCIdentStartP(c), () => (al_bool((c >= 48n)) && al_bool((c <= 57n))));
}

/** Tail-recursively verify every character in `s` from index `i` to `n` is a valid C identifier continuation. */
export function xaFfiCIdentLoop(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaFfiCIdentContP(al_at(s, i)))) {
    return xaFfiCIdentLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Return true when `s` is a non-empty string matching `^[A-Za-z_][A-Za-z0-9_]*$`. */
export function xaFfiCIdentP(s: unknown): unknown {
  if (((stringp(s) === null) || (al_len(s) === 0n))) {
    return null;
  } else if (al_truthy(xaFfiCIdentStartP(al_at(s, 0n)))) {
    return xaFfiCIdentLoop(s, 1n, al_len(s));
  } else {
    return null;
  }
}

/** Return the first internal linker namespace matched by a C symbol spelling, or nil. */
export function xaFfiInternalSymPrefix(s: unknown, prefixes: unknown): unknown {
  if ((prefixes === null)) {
    return null;
  } else {
    const p = head(prefixes);
    if (((al_len(s) >= al_len(p)) && al_equal(al_sub(s, 0n, al_len(p)), p))) {
      return p;
    } else {
      return xaFfiInternalSymPrefix(s, tail(prefixes));
    }
  }
}

/**
 * Keep foreign declarations distinct from backend/runtime symbols, including after target mangling; a symbol in the
 * rt_/xa_/acr_ runtime namespaces also names that namespace in the diagnostic.
 */
export function xaFfiCheckCSymbolNamespace(s: unknown): unknown {
  const p = xaFfiInternalSymPrefix(s, [
    "__alien_",
    "__xa_",
    "rt_",
    "xfn_",
    "xclo_",
    "xstr_",
    "xsym_",
    "xsymn_",
    "xbig_",
    "xbign_",
    "xen_",
    "xq_"
  ]);
  const ip = xaFfiInternalPrefix(s);
  if ((p === null)) {
    return true;
  } else if ((ip === null)) {
    throw new Error(("FFI error: C symbol uses reserved internal prefix " + (p + (": " + s))));
  } else {
    throw new Error(("FFI error: C symbol uses reserved internal prefix " + (p + (": " + (s + (" (the internal runtime namespace " + (ip + ")")))))));
  }
}

/** Return true when `--lib-prefix` is empty or a valid C identifier. */
export function xaFfiLibPrefixValidP(pfx: unknown): unknown {
  return (stringp(pfx) ? ((al_len(pfx) === 0n) ? true : xaFfiCIdentP(pfx)) : null);
}

/** Tail-recursively compute the length of a proper list, returning -1 for improper lists. */
export function xaFfiListLenLoop(xs: unknown, n: unknown): unknown {
  if ((xs === null)) {
    return n;
  } else if (pairp(xs)) {
    return xaFfiListLenLoop(tail(xs), al_wrap((n + 1n)));
  } else {
    return -1n;
  }
}

/** Return the length of proper list `xs`, or -1 if `xs` is improper. */
export function xaFfiListLen(xs: unknown): unknown {
  return xaFfiListLenLoop(xs, 0n);
}

/** Test whether string `s` appears in string list `xs`. */
export function xaFfiStrInP(s: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xaFfiStrInP(s, tail(xs));
  }
}

/** Normalize an FFI type token to its ABI spelling, including `int` as an alias for `i64`. */
export function xaFfiTypeTok(x: unknown): unknown {
  const ty = (symbolp(x) ? stringDowncase(al_str(x)) : (stringp(x) ? stringDowncase(x) : null));
  if (al_equal(ty, "int")) {
    return "i64";
  } else {
    return ty;
  }
}

/** Return true when `ty` is in the closed atomic FFI parameter type subset (excludes `void` and `c-fn`). */
export function xaFfiAtomicParamTypeValidP(ty: unknown): unknown {
  return (
    stringp(ty) &&
    (
      al_equal(ty, "i64") ||
      (
        al_equal(ty, "u64") ||
        (
          al_equal(ty, "i32") ||
          (
            al_equal(ty, "u32") ||
            (
              al_equal(ty, "f64") ||
              (
                al_equal(ty, "f32") ||
                (
                  al_equal(ty, "bool") ||
                  (
                    al_equal(ty, "c-ptr") ||
                    (al_equal(ty, "c-str") || (al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes")))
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

/** Return true when `ty` is a valid FFI parameter type (atomic or structured `c-fn` callback). */
export function xaFfiParamTypeValidP(ty: unknown): unknown {
  return al_or(xaFfiAtomicParamTypeValidP(ty), () => xaFfiCFnTyP(ty));
}

/** Return true when `ty` is in the closed FFI return type subset (excludes `c-str` and `c-fn`). */
export function xaFfiRetTypeValidP(ty: unknown): unknown {
  return (
    stringp(ty) &&
    (
      al_equal(ty, "i64") ||
      (
        al_equal(ty, "u64") ||
        (
          al_equal(ty, "i32") ||
          (
            al_equal(ty, "u32") ||
            (
              al_equal(ty, "f64") ||
              (
                al_equal(ty, "f32") ||
                (al_equal(ty, "bool") || (al_equal(ty, "c-ptr") || al_equal(ty, "void")))
              )
            )
          )
        )
      )
    )
  );
}

/** Return the parameter list `((name . ffi-ty) ...)` of a structured `(c-fn ...)` type AST. */
export function xaFfiCFnParams(fty: unknown): unknown {
  return nth(1n, fty);
}

/** Return the return type string of a structured `(c-fn ...)` type AST. */
export function xaFfiCFnRet(fty: unknown): unknown {
  return nth(2n, fty);
}

/** Return true when raw S-expression `x` has head symbol `c-fn` (case-insensitive). */
export function xaFfiRawCFnFormP(x: unknown): unknown {
  return (pairp(x) && (symbolp(head(x)) && al_equal(stringDowncase(al_str(head(x))), "c-fn")));
}

/** Return true when FFI type `ty` is passed/returned in a floating-point register (`f64` or `f32`). */
export function xaFfiTypeIsFprP(ty: unknown): unknown {
  return (stringp(ty) && (al_equal(ty, "f64") || al_equal(ty, "f32")));
}

/**
 * Map an FFI boundary type (atomic string or `c-fn`) to its gradual-type normal form. Only `i32`/`u32` values always
 * fit the 61-bit fixnum `1` (int/i64); `i64`, `u64`, `c-ptr` and `c-fn` words marshal to a BigInt outside
 * [-2^60, 2^60-1], so they normalize to `0` (any) and never get a fixnum guard; else `"f64"`, `"bool"`, `"str"`.
 */
export function xaFfiTypeToAlienNorm(ty: unknown): unknown {
  if (al_truthy(xaFfiCFnTyP(ty))) {
    return 0n;
  } else if ((al_equal(ty, "i32") || al_equal(ty, "u32"))) {
    return 1n;
  } else if ((al_equal(ty, "f64") || al_equal(ty, "f32"))) {
    return "f64";
  } else if (al_equal(ty, "bool")) {
    return "bool";
  } else if ((al_equal(ty, "c-str") || al_equal(ty, "c-bytes"))) {
    return "str";
  } else if (al_equal(ty, "c-mut-bytes")) {
    return "mut-bytes";
  } else {
    return 0n;
  }
}

/** Extract the lowercased atomic raw type symbol string from `raw-ty`, or nil if absent/compound. */
export function xaFfiRawTypeAtom(rawTy: unknown): unknown {
  if ((rawTy === null)) {
    return null;
  } else if (symbolp(rawTy)) {
    return stringDowncase(al_str(rawTy));
  } else if (stringp(rawTy)) {
    return stringDowncase(rawTy);
  } else {
    return null;
  }
}

/**
 * Check exact §3.2 Alien type compatibility between an FFI boundary type and an Alien param/return annotation. `any`,
 * unannotated, and exact `int` (`norm-ty = "int"`) targets carry the full 64-bit range of `i64`/`u64`/`c-ptr` (BigInt
 * outside the fixnum range); `i64` and `fixnum` (`norm-ty = 1`) are the 61-bit checked form, rejected for `u64`/`c-ptr`.
 */
export function xaFfiAlienTypeCompatP(ffiTy: unknown, normTy: unknown, rawTy: unknown, isRetP: unknown): unknown {
  const ratom = xaFfiRawTypeAtom(rawTy);
  if ((al_truthy(isRetP) && al_equal(ffiTy, "void"))) {
    return true;
  } else if ((al_equal(normTy, 0n) && ((ratom === null) || al_equal(ratom, "any")))) {
    return true;
  } else if (al_equal(ffiTy, "i64")) {
    return (
      (al_equal(normTy, 1n) || al_equal(normTy, "int")) &&
      (
        al_bool((ratom === null)) ||
        (al_equal(ratom, "int") || (al_equal(ratom, "i64") || al_equal(ratom, "fixnum")))
      )
    );
  } else if ((al_equal(ffiTy, "u64") || al_equal(ffiTy, "c-ptr"))) {
    return (al_equal(normTy, "int") && (al_bool((ratom === null)) || al_equal(ratom, "int")));
  } else if ((al_equal(ffiTy, "i32") || al_equal(ffiTy, "u32"))) {
    return (
      (al_equal(normTy, 1n) || al_equal(normTy, "int")) &&
      (
        al_bool((ratom === null)) ||
        (al_equal(ratom, "i64") || (al_equal(ratom, "int") || al_equal(ratom, "fixnum")))
      )
    );
  } else if ((al_equal(ffiTy, "f64") || al_equal(ffiTy, "f32"))) {
    return al_equal(normTy, "f64");
  } else if (al_equal(ffiTy, "bool")) {
    return al_equal(normTy, "bool");
  } else if ((al_equal(ffiTy, "c-str") || al_equal(ffiTy, "c-bytes"))) {
    return al_equal(normTy, "str");
  } else if (al_equal(ffiTy, "c-mut-bytes")) {
    return al_equal(normTy, "mut-bytes");
  } else {
    return null;
  }
}

/** Parse and validate a structured `(c-fn ((p0 ty0) ...) -> ret-ty)` callback type (non-nested atomic members only in v2.0). */
export function xaFfiParseCFnType(raw: unknown, ctx: unknown): unknown {
  if (((pairp(raw) === null) || (!(xaFfiListLen(raw) === 4n)))) {
    throw new Error(("FFI error in " + (ctx + ": c-fn type requires (c-fn ((p0 ty0) ...) -> ret-ty)")));
  } else {
    const rawPs = nth(1n, raw);
    const arrow = nth(2n, raw);
    const rawRet = nth(3n, raw);
    if ((xaFfiListLen(rawPs) < 0n)) {
      throw new Error(("FFI error in " + (ctx + ": c-fn parameter list must be a proper list")));
    } else if ((xaFfiListLen(rawPs) > 16n)) {
      throw new Error(("FFI error in " + (ctx + ": c-fn has too many parameters (max 16)")));
    } else if (((symbolp(arrow) === null) || (!(al_equal(al_str(arrow), "->"))))) {
      throw new Error(("FFI error in " + (ctx + ": c-fn expected -> before return type")));
    } else if (al_truthy(xaFfiRawCFnFormP(rawRet))) {
      throw new Error(("FFI error in " + (ctx + ": nested c-fn return types are not supported in v2.0")));
    } else {
      const ps = xaFfiParseParamsLoopOpts(rawPs, null, null, (ctx + " c-fn"), null, true);
      const rty = xaFfiTypeTok(rawRet);
      if ((al_equal(rty, "c-str") || al_equal(rty, "c-bytes") || al_equal(rty, "c-mut-bytes"))) {
        throw new Error(("FFI error in " + (ctx + (": " + (rty + " is param-only and disallowed as c-fn return type")))));
      } else if ((xaFfiRetTypeValidP(rty) === null)) {
        throw new Error(("FFI error in " + (ctx + (": invalid c-fn return type " + al_str(rawRet)))));
      } else {
        return [sym("c-fn"), ps, rty];
      }
    }
  }
}

/** Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)`, optionally allowing `c-fn`. */
export function xaFfiParseParamsLoopOpts(ps: unknown, seen: unknown, acc: unknown, ctx: unknown, allowCfn: unknown, inCfn: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    if (((pairp(p) === null) || (!(xaFfiListLen(p) === 2n)) || (symbolp(head(p)) === null))) {
      throw new Error(("FFI error in " + (ctx + ": parameter must be (name type)")));
    } else {
      const pnm = al_str(head(p));
      const rawTy = nth(1n, p);
      if (al_truthy(xaFfiStrInP(pnm, seen))) {
        throw new Error(("FFI error in " + (ctx + (": duplicate parameter name " + pnm))));
      } else if (al_truthy(xaFfiRawCFnFormP(rawTy))) {
        if (al_truthy(inCfn)) {
          throw new Error(("FFI error in " + (ctx + ": nested c-fn callback types are not supported in v2.0")));
        } else if ((allowCfn === null)) {
          throw new Error(("FFI error in " + (ctx + ": c-fn callback types are only allowed in extern-c parameters in v2.0")));
        } else {
          const cfn = xaFfiParseCFnType(rawTy, ctx);
          return xaFfiParseParamsLoopOpts(tail(ps), cons(pnm, seen), cons(cons(pnm, cfn), acc), ctx, allowCfn, inCfn);
        }
      } else {
        const ty = xaFfiTypeTok(rawTy);
        if (al_equal(ty, "void")) {
          throw new Error(("FFI error in " + (ctx + ": void is only allowed as a return type")));
        } else if (((al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes")) &&
          (al_truthy(allowCfn) || al_truthy(inCfn)))) {
          throw new Error(("FFI error in " + (ctx + (": " + (ty + " is only supported in export-c parameters in v1")))));
        } else if ((xaFfiAtomicParamTypeValidP(ty) === null)) {
          throw new Error(("FFI error in " + (ctx + (": invalid FFI parameter type " + al_str(rawTy)))));
        } else {
          return xaFfiParseParamsLoopOpts(tail(ps), cons(pnm, seen), cons(cons(pnm, ty), acc), ctx, allowCfn, inCfn);
        }
      }
    }
  }
}

/** Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)` (atomic types only). */
export function xaFfiParseParamsLoop(ps: unknown, seen: unknown, acc: unknown, ctx: unknown): unknown {
  return xaFfiParseParamsLoopOpts(ps, seen, acc, ctx, null, null);
}

/**
 * Return true when downcased name `low` is a special form, a definition or reader form, or a reserved keyword (`if`,
 * `let`, `quote`, `lambda`, `setq`, `while`, `def`, `defmacro`, `match`, `fn`, ...): such a form is dispatched before
 * any call, so an extern-c binding of that name could never be called.
 */
export function xaFfiSpecialFormNameP(low: unknown): unknown {
  return xaFfiStrInP(low, [
    "quote",
    "quasiquote",
    "unquote",
    "unquote-splicing",
    "if",
    "cond",
    "case",
    "match",
    "recv-match",
    "let",
    "let*",
    "par-let",
    "mv-let",
    "bind",
    "lambda",
    "fn",
    "progn",
    "and",
    "or",
    "def",
    "def-",
    "defun",
    "defun-local",
    "defmacro",
    "struct",
    "defstruct",
    "data",
    "module",
    "import",
    "export",
    "setq",
    "defvar",
    "while",
    "with-arena",
    "catch-return",
    "return-val",
    "values",
    "future",
    "->>",
    "extern-c",
    "export-c",
    "ffi-callback"
  ]);
}

/** Parse and validate a top-level `(extern-c alien-name "c_sym" ((p0 ty0) ...) -> ret-ty)` form. */
export function xaFfiParseExtern(form: unknown): unknown {
  if (((pairp(form) === null) || (!(xaFfiListLen(form) === 6n)))) {
    throw new Error("FFI error: extern-c requires (extern-c alien-name \"c_sym\" ((p0 ty0) ...) -> ret-ty)");
  } else {
    const anameSym = nth(1n, form);
    const cSym = nth(2n, form);
    const rawPs = nth(3n, form);
    const arrow = nth(4n, form);
    const rawRet = nth(5n, form);
    if (((symbolp(anameSym) === null) || (anameSym === null) || al_eq(anameSym, true))) {
      throw new Error("FFI error: extern-c alien-name must be a non-reserved symbol");
    } else if (al_equal(stringDowncase(al_str(anameSym)), "ffi-callback")) {
      throw new Error("FFI error: extern-c alien-name ffi-callback is a reserved form");
    } else if (al_truthy(xaFfiSpecialFormNameP(stringDowncase(al_str(anameSym))))) {
      throw new Error(("FFI error: extern-c alien-name " + (al_str(anameSym) + " is a special form or reserved keyword (the form would shadow every call)")));
    } else if (al_truthy((() => {
      const low = stringDowncase(al_str(anameSym));
      return (al_bool((al_len(low) >= 5n)) && al_equal(al_sub(low, 0n, 5n), "__xa_"));
    })())) {
      throw new Error(("FFI error: extern-c alien-name cannot start with __xa_: " + al_str(anameSym)));
    } else if ((xaFfiCIdentP(cSym) === null)) {
      throw new Error(("FFI error: extern-c C symbol must be a valid C identifier: " + al_str(cSym)));
    } else if ((xaFfiListLen(rawPs) < 0n)) {
      throw new Error(("FFI error in extern-c " + (al_str(anameSym) + ": parameter list must be a proper list")));
    } else if ((xaFfiListLen(rawPs) > 16n)) {
      throw new Error(("FFI error in extern-c " + (al_str(anameSym) + (": too many parameters (" + (al_str(xaFfiListLen(rawPs)) + ", max 16)")))));
    } else if (((symbolp(arrow) === null) || (!(al_equal(al_str(arrow), "->"))))) {
      throw new Error(("FFI error in extern-c " + (al_str(anameSym) + ": expected -> before return type")));
    } else if (al_truthy(xaFfiRawCFnFormP(rawRet))) {
      throw new Error(("FFI error in extern-c " + (al_str(anameSym) + ": c-fn is not allowed as a return type in v2.0")));
    } else {
      const _ns = xaFfiCheckCSymbolNamespace(cSym);
      const ctx = ("extern-c " + al_str(anameSym));
      const params = xaFfiParseParamsLoopOpts(rawPs, null, null, ctx, true, null);
      const rty = xaFfiTypeTok(rawRet);
      if ((al_equal(rty, "c-str") || al_equal(rty, "c-bytes") || al_equal(rty, "c-mut-bytes"))) {
        throw new Error(("FFI error in " + (ctx + (": " + (rty + " is param-only and disallowed as return type in v1")))));
      } else if ((xaFfiRetTypeValidP(rty) === null)) {
        throw new Error(("FFI error in " + (ctx + (": invalid FFI return type " + al_str(rawRet)))));
      } else {
        return xaFfiMkExtern(al_str(anameSym), cSym, params, rty);
      }
    }
  }
}

/** Return true when FFI return type `rty` supports a custom integer/pointer `:on-error` sentinel. */
export function xaFfiOnErrorRetValidP(rty: unknown): unknown {
  return (
    stringp(rty) &&
    (
      al_equal(rty, "i64") ||
      (
        al_equal(rty, "u64") ||
        (al_equal(rty, "i32") || (al_equal(rty, "u32") || al_equal(rty, "c-ptr")))
      )
    )
  );
}

/** Return true when integer `v` fits in the exact signed or unsigned range of FFI return type `rty`. */
export function xaFfiOnErrorInRangeP(rty: unknown, v: unknown): unknown {
  if (al_equal(rty, "i32")) {
    return (al_bool((v >= -2147483648n)) && al_bool((v <= 2147483647n)));
  } else if (al_equal(rty, "u32")) {
    return (al_bool((v >= 0n)) && al_bool((v <= 4294967295n)));
  } else if (al_equal(rty, "i64")) {
    return (al_bool((v >= -9223372036854775808n)) && al_bool((v <= 9223372036854775807n)));
  } else if ((al_equal(rty, "u64") || al_equal(rty, "c-ptr"))) {
    return (al_bool((v >= 0n)) && al_bool((v <= 18446744073709551615n)));
  } else {
    return null;
  }
}

/** Validate the optional trailing `:on-error <const-int>` clause of an 8-element `export-c` form. */
export function xaFfiParseExportOnError(form: unknown, ctx: unknown, rty: unknown): unknown {
  const kw = nth(6n, form);
  const val = nth(7n, form);
  if (((symbolp(kw) === null) || (!(al_equal(stringDowncase(al_str(kw)), ":on-error"))))) {
    throw new Error(("FFI error in " + (ctx + (": unknown export-c option " + (al_str(kw) + " (expected :on-error <const-int>)")))));
  } else if ((xaFfiOnErrorRetValidP(rty) === null)) {
    throw new Error(("FFI error in " + (ctx + (": :on-error is only allowed on integer/pointer return types (i64, int, u64, i32, u32, c-ptr), not " + rty))));
  } else if (((numberp(val) === null) || f64p(val))) {
    throw new Error(("FFI error in " + (ctx + (": :on-error value must be a compile-time integer literal, got " + al_str(val)))));
  } else if ((xaFfiOnErrorInRangeP(rty, val) === null)) {
    throw new Error(("FFI error in " + (ctx + (": :on-error value " + (al_str(val) + (" is out of range for return type " + rty))))));
  } else {
    return val;
  }
}

/** Parse and validate a top-level `(export-c "c_sym" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])` form. */
export function xaFfiParseExport(form: unknown): unknown {
  const flen = (pairp(form) ? xaFfiListLen(form) : -1n);
  if ((!((flen === 6n) || (flen === 8n)))) {
    throw new Error("FFI error: export-c requires (export-c \"c_sym\" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])");
  } else {
    const cSym = nth(1n, form);
    const afnSym = nth(2n, form);
    const rawPs = nth(3n, form);
    const arrow = nth(4n, form);
    const rawRet = nth(5n, form);
    if ((xaFfiCIdentP(cSym) === null)) {
      throw new Error(("FFI error: export-c C symbol must be a valid C identifier: " + al_str(cSym)));
    } else if (((symbolp(afnSym) === null) || (afnSym === null) || al_eq(afnSym, true))) {
      throw new Error("FFI error: export-c target function must be a non-reserved symbol");
    } else if ((xaFfiListLen(rawPs) < 0n)) {
      throw new Error(("FFI error in export-c " + (cSym + ": parameter list must be a proper list")));
    } else if ((xaFfiListLen(rawPs) > 16n)) {
      throw new Error(("FFI error in export-c " + (cSym + (": too many parameters (" + (al_str(xaFfiListLen(rawPs)) + ", max 16)")))));
    } else if (((symbolp(arrow) === null) || (!(al_equal(al_str(arrow), "->"))))) {
      throw new Error(("FFI error in export-c " + (cSym + ": expected -> before return type")));
    } else if (al_truthy(xaFfiRawCFnFormP(rawRet))) {
      throw new Error(("FFI error in export-c " + (cSym + ": c-fn is not allowed as a return type in v2.0")));
    } else {
      const _ns = xaFfiCheckCSymbolNamespace(cSym);
      const ctx = ("export-c " + cSym);
      const params = xaFfiParseParamsLoopOpts(rawPs, null, null, ctx, null, null);
      const rty = xaFfiTypeTok(rawRet);
      if ((al_equal(rty, "c-str") || al_equal(rty, "c-bytes") || al_equal(rty, "c-mut-bytes"))) {
        throw new Error(("FFI error in " + (ctx + (": " + (rty + " is param-only and disallowed as return type in v1")))));
      } else if ((xaFfiRetTypeValidP(rty) === null)) {
        throw new Error(("FFI error in " + (ctx + (": invalid FFI return type " + al_str(rawRet)))));
      } else {
        const onErr = ((flen === 8n) ? xaFfiParseExportOnError(form, ctx, rty) : 0n);
        return xaFfiMkExportErr(cSym, al_str(afnSym), params, rty, onErr);
      }
    }
  }
}

/** Parse and validate a compile-time `(ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)` expression form. */
export function xaFfiParseCallback(form: unknown): unknown {
  if (((pairp(form) === null) || (!(xaFfiListLen(form) === 5n)))) {
    throw new Error("FFI error: ffi-callback requires (ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)");
  } else {
    const afnSym = nth(1n, form);
    const rawPs = nth(2n, form);
    const arrow = nth(3n, form);
    const rawRet = nth(4n, form);
    if ((pairp(afnSym) &&
      symbolp(head(afnSym)) &&
      al_equal(stringDowncase(al_str(head(afnSym))), "lambda"))) {
      throw new Error("FFI error: ffi-callback target must be a top-level def function (lambdas/closures are not allowed)");
    } else if (((symbolp(afnSym) === null) || (afnSym === null) || al_eq(afnSym, true))) {
      throw new Error("FFI error: ffi-callback target must be a top-level def function symbol");
    } else if ((xaFfiListLen(rawPs) < 0n)) {
      throw new Error(("FFI error in ffi-callback " + (al_str(afnSym) + ": parameter list must be a proper list")));
    } else if ((xaFfiListLen(rawPs) > 16n)) {
      throw new Error(("FFI error in ffi-callback " + (al_str(afnSym) + (": too many parameters (" + (al_str(xaFfiListLen(rawPs)) + ", max 16)")))));
    } else if (((symbolp(arrow) === null) || (!(al_equal(al_str(arrow), "->"))))) {
      throw new Error(("FFI error in ffi-callback " + (al_str(afnSym) + ": expected -> before return type")));
    } else if (al_truthy(xaFfiRawCFnFormP(rawRet))) {
      throw new Error(("FFI error in ffi-callback " + (al_str(afnSym) + ": c-fn is not allowed as a return type in v2.0")));
    } else {
      const ctx = ("ffi-callback " + al_str(afnSym));
      const params = xaFfiParseParamsLoopOpts(rawPs, null, null, ctx, null, true);
      const rty = xaFfiTypeTok(rawRet);
      if ((al_equal(rty, "c-str") || al_equal(rty, "c-bytes") || al_equal(rty, "c-mut-bytes"))) {
        throw new Error(("FFI error in " + (ctx + (": " + (rty + " is param-only and disallowed as return type in v1")))));
      } else if ((xaFfiRetTypeValidP(rty) === null)) {
        throw new Error(("FFI error in " + (ctx + (": invalid FFI return type " + al_str(rawRet)))));
      } else {
        return [sym("ffi-callback"), al_str(afnSym), params, rty];
      }
    }
  }
}

/** Tail-recursively count GPR and FPR arguments in a typed FFI parameter list. */
export function xaFfiCountRegsLoop(params: unknown, gpr: unknown, fpr: unknown): unknown {
  if ((params === null)) {
    return cons(gpr, fpr);
  } else {
    const ty = tail(head(params));
    if (al_truthy(xaFfiTypeIsFprP(ty))) {
      return xaFfiCountRegsLoop(tail(params), gpr, al_wrap((fpr + 1n)));
    } else {
      return xaFfiCountRegsLoop(tail(params), al_wrap((gpr + 1n)), fpr);
    }
  }
}

/** Enforce FFI v2 C ABI parameter limits (0..16 parameters on all targets). */
export function xaFfiCheckAbiRegs(params: unknown, isa: unknown, ctx: unknown): unknown {
  const n = xaFfiListLen(params);
  if ((n > 16n)) {
    throw new Error(("FFI error in " + (ctx + (": too many parameters (" + (al_str(n) + ", max 16)")))));
  } else {
    return true;
  }
}

/** Return the 5 core C lifecycle export names with `--lib-prefix` applied (used on Win64 and Wasm32). */
export function xaFfiLifecycleNamesCore(libPfx: unknown): unknown {
  return [
    (libPfx + "alien_abi_version"),
    (libPfx + "alien_lib_init"),
    (libPfx + "alien_lib_thread_detach"),
    (libPfx + "alien_lib_shutdown"),
    (libPfx + "alien_last_error")
  ];
}

/** Return the 13 R2 ext-bytes runtime routine names rooted by POSIX `--lib` lifecycle wrappers. */
export function xaFfiEbRtRoots(): unknown {
  return [
    "rt_lib_ext_bytes_registry_init",
    "rt_lib_ext_bytes_bind_registry",
    "rt_lib_ext_bytes_disable_host_reg",
    "rt_lib_ext_bytes_set_va_cap",
    "rt_lib_ext_bytes_va_reserve",
    "rt_lib_ext_bytes_va_release",
    "rt_lib_ext_bytes_va_quarantine_raw",
    "rt_lib_ext_bytes_register",
    "rt_lib_ext_bytes_pin",
    "rt_lib_ext_bytes_unpin",
    "rt_lib_ext_bytes_revoke",
    "rt_lib_ext_bytes_force_revoke_tag",
    "rt_lib_ext_bytes_force_revoke_thread"
  ];
}

/** Return true when `tgt-desc` supports the 13 POSIX native R2 ext-bytes host-mapping lifecycle exports. */
export function xaFfiTgtHasEbHostP(tgtDesc: unknown): unknown {
  return (
    al_bool((tgtDesc === null)) ||
    (al_bool((!al_truthy(xaTgtWasmP(tgtDesc)))) && al_bool((!al_truthy(xaTgtWin64AbiP(tgtDesc)))))
  );
}

/** Return the 18 logical C lifecycle export names (5 core + 13 R2 ext-bytes) with `--lib-prefix` applied. */
export function xaFfiLifecycleNames(libPfx: unknown): unknown {
  return xaAppendFast(
    xaFfiLifecycleNamesCore(libPfx),
    [
      (libPfx + "alien_ext_bytes_registry_init"),
      (libPfx + "alien_ext_bytes_bind_registry"),
      (libPfx + "alien_ext_bytes_disable_host_reg"),
      (libPfx + "alien_ext_bytes_set_va_cap"),
      (libPfx + "alien_ext_bytes_va_reserve"),
      (libPfx + "alien_ext_bytes_va_release"),
      (libPfx + "alien_ext_bytes_va_quarantine_raw"),
      (libPfx + "alien_ext_bytes_register"),
      (libPfx + "alien_ext_bytes_pin"),
      (libPfx + "alien_ext_bytes_unpin"),
      (libPfx + "alien_ext_bytes_revoke"),
      (libPfx + "alien_ext_bytes_force_revoke_tag"),
      (libPfx + "alien_ext_bytes_force_revoke_thread")
    ]
  );
}

/** Target-aware lifecycle export list: 18 names on POSIX native targets, 5 core names on Win64 and Wasm32. */
export function xaFfiLifecycleNamesForTgt(libPfx: unknown, tgtDesc: unknown): unknown {
  if (al_truthy(xaFfiTgtHasEbHostP(tgtDesc))) {
    return xaFfiLifecycleNames(libPfx);
  } else {
    return xaFfiLifecycleNamesCore(libPfx);
  }
}

/** Normalize a logical C symbol name to its target linker symbol name by prepending `sym-pfx`. */
export function xaFfiNormSym(symPfx: unknown, cName: unknown): unknown {
  return (symPfx + cName);
}

/** Compare two FFI types (atomic strings or structured `c-fn` ASTs) for structural equality (ignoring param names). */
export function xaFfiTypeEqP(t1: unknown, t2: unknown): unknown {
  if ((al_truthy(xaFfiCFnTyP(t1)) && al_truthy(xaFfiCFnTyP(t2)))) {
    return xaFfiSigsEqualP(xaFfiCFnParams(t1), xaFfiCFnRet(t1), xaFfiCFnParams(t2), xaFfiCFnRet(t2));
  } else {
    return al_equal(t1, t2);
  }
}

/** Compare two FFI parameter lists for structurally identical boundary type sequences. */
export function xaFfiParamTypesEqP(p1: unknown, p2: unknown): unknown {
  if (((p1 === null) && (p2 === null))) {
    return true;
  } else if (((p1 === null) || (p2 === null))) {
    return null;
  } else if (al_truthy(xaFfiTypeEqP(tail(head(p1)), tail(head(p2))))) {
    return xaFfiParamTypesEqP(tail(p1), tail(p2));
  } else {
    return null;
  }
}

/** Return true when two FFI declarations have structurally identical C parameter types and return type. */
export function xaFfiSigsEqualP(p1: unknown, r1: unknown, p2: unknown, r2: unknown): unknown {
  return (al_truthy(xaFfiTypeEqP(r1, r2)) ? xaFfiParamTypesEqP(p1, p2) : null);
}

/**
 * Return the internal runtime namespace prefix ("rt_", "xa_" or "acr_") that C symbol s starts with, or nil:
 * the compiled object defines its runtime routines, trampolines and globals under these prefixes.
 */
export function xaFfiInternalPrefix(s: unknown): unknown {
  if (((al_len(s) >= 3n) && al_equal(al_sub(s, 0n, 3n), "rt_"))) {
    return "rt_";
  } else if (((al_len(s) >= 3n) && al_equal(al_sub(s, 0n, 3n), "xa_"))) {
    return "xa_";
  } else if (((al_len(s) >= 4n) && al_equal(al_sub(s, 0n, 4n), "acr_"))) {
    return "acr_";
  } else {
    return null;
  }
}

/** Test whether s is a core libc/libm/loader symbol that a library export must never interpose process-wide. */
export function xaFfiLibcReservedP(s: unknown): unknown {
  return xaFfiStrInP(s, [
    "malloc",
    "free",
    "calloc",
    "realloc",
    "reallocarray",
    "posix_memalign",
    "aligned_alloc",
    "memalign",
    "valloc",
    "pvalloc",
    "malloc_usable_size",
    "memcpy",
    "memmove",
    "memset",
    "memcmp",
    "memchr",
    "strlen",
    "strnlen",
    "strcmp",
    "strncmp",
    "strcpy",
    "strncpy",
    "strcat",
    "strdup",
    "strndup",
    "strchr",
    "strrchr",
    "strstr",
    "abort",
    "exit",
    "_exit",
    "_Exit",
    "atexit",
    "at_quick_exit",
    "quick_exit",
    "errno",
    "environ",
    "getauxval",
    "dlopen",
    "dlsym",
    "dlclose",
    "dlerror",
    "dladdr",
    "signal",
    "sigaction",
    "sigprocmask",
    "raise",
    "fork",
    "vfork",
    "execve",
    "execvp",
    "system",
    "getpid",
    "gettid",
    "syscall",
    "setjmp",
    "longjmp",
    "sigsetjmp",
    "siglongjmp",
    "printf",
    "fprintf",
    "sprintf",
    "snprintf",
    "puts",
    "fputs",
    "fwrite",
    "fread",
    "fflush",
    "fopen",
    "fclose",
    "stdin",
    "stdout",
    "stderr",
    "_init",
    "_fini"
  ]);
}

/**
 * Explain why an export-c C symbol is reserved (internal runtime namespace, C-reserved identifier, the pthread or
 * runtime-import namespace, or a core libc name whose global definition would interpose the host process), or nil.
 */
export function xaFfiExportReservedWhy(s: unknown, palImports: unknown): unknown {
  const ip = xaFfiInternalPrefix(s);
  if ((!(ip === null))) {
    return ("the internal runtime namespace " + ip);
  } else if (((al_len(s) >= 2n) && al_equal(al_sub(s, 0n, 2n), "__"))) {
    return "a reserved C identifier (leading __)";
  } else if (((al_len(s) >= 2n) && (al_at(s, 0n) === 95n) && (al_at(s, 1n) >= 65n) && (al_at(s, 1n) <= 90n))) {
    return "a reserved C identifier (leading _ and an uppercase letter)";
  } else if (((al_len(s) >= 8n) && al_equal(al_sub(s, 0n, 8n), "pthread_"))) {
    return "the pthread namespace the runtime imports";
  } else if (al_truthy(xaFfiStrInP(s, palImports))) {
    return "a libc/libSystem symbol the Alien runtime imports";
  } else if (al_truthy(xaFfiLibcReservedP(s))) {
    return "a core libc/loader symbol (a global definition would interpose it)";
  } else if (((al_len(s) >= 1n) && (al_at(s, 0n) === 95n) && (!(al_equal(s, "_start"))))) {
    return "a reserved C file-scope identifier (leading _)";
  } else {
    return null;
  }
}

/**
 * Return the first reserved-name explanation (`<symbol> is reserved: <why>`) among the generated lifecycle symbol
 * names, or nil.
 */
export function xaFfiLifecycleReservedLoop(names: unknown): unknown {
  if ((names === null)) {
    return null;
  } else {
    const why = xaFfiExportReservedWhy(head(names), null);
    if ((why === null)) {
      return xaFfiLifecycleReservedLoop(tail(names));
    } else {
      return (head(names) + (" is reserved: " + why));
    }
  }
}

/**
 * Explain why `--lib-prefix` pfx is reserved, or nil: a leading underscore is reserved for C file-scope identifiers
 * (and turns into a double underscore in Apple Mach-O names), and every generated lifecycle symbol (pfx +
 * alien_lib_init, ...) must pass the export-c reserved-name rules (runtime rt_/xa_/acr_ namespaces, __, _[A-Z],
 * pthread_).
 */
export function xaFfiLibPrefixReservedWhy(pfx: unknown): unknown {
  if (((!stringp(pfx)) || (al_len(pfx) === 0n))) {
    return null;
  } else if ((al_at(pfx, 0n) === 95n)) {
    return "a leading underscore is reserved for C file-scope identifiers";
  } else {
    return xaFfiLifecycleReservedLoop(xaFfiLifecycleNames(pfx));
  }
}

/** Seed a symbol collision map with a list of normalized reserved/lifecycle symbol names. */
export function xaFfiSeedSymMap(names: unknown, symPfx: unknown, tag: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    const nsym = xaFfiNormSym(symPfx, head(names));
    const hit = xaSbGetVal(nsym, tbl);
    if ((!(hit === null))) {
      throw new Error(("FFI error: linker symbol collision on " + nsym));
    } else {
      return xaFfiSeedSymMap(tail(names), symPfx, tag, xaSbPut(nsym, cons(tag, head(names)), tbl));
    }
  }
}

/**
 * Validate all `(extern-c ...)` declarations for ABI limits, internal runtime namespaces (an rt_/xa_/acr_ import
 * would bind to the object's own routine with the C ABI), duplicate or function-shadowing Alien bindings, and linker
 * symbol collisions.
 */
export function xaFfiValidateExternsLoop(exts: unknown, isa: unknown, symPfx: unknown, funs: unknown, tbl: unknown): unknown {
  if ((exts === null)) {
    return tbl;
  } else {
    const d = head(exts);
    const anm = xaFfiExtAlienName(d);
    const csym = xaFfiExtCSym(d);
    const ps = xaFfiExtParams(d);
    const rty = xaFfiExtRet(d);
    const nsym = xaFfiNormSym(symPfx, csym);
    const akey = (" ?extern-c-binding:" + stringDowncase(anm));
    const ahit = xaSbGetVal(akey, tbl);
    const ip = xaFfiInternalPrefix(csym);
    const _ns = ((ip === null) ? xaFfiCheckCSymbolNamespace(nsym) : true);
    const _rok = xaFfiCheckAbiRegs(ps, isa, ("extern-c " + anm));
    const hit = xaSbGetVal(nsym, tbl);
    if ((!(ip === null))) {
      throw new Error(("FFI error: extern-c symbol " + (csym + (" uses the internal runtime namespace " + ip))));
    } else if (((!(ahit === null)) &&
      (!(al_equal(head(ahit), csym) &&
        al_truthy(xaFfiSigsEqualP(ps, rty, nth(1n, ahit), nth(2n, ahit))))))) {
      throw new Error(("FFI error: duplicate extern-c binding " + (anm + " with a different C symbol or signature")));
    } else if (((!(funs === null)) && (!(xaSbGetVal(stringDowncase(anm), funs) === null)))) {
      throw new Error(("FFI error: extern-c binding " + (anm + " collides with a defined function")));
    } else if ((hit === null)) {
      return xaFfiValidateExternsLoop(tail(exts), isa, symPfx, funs, xaSbPut(akey, [csym, ps, rty], xaSbPut(nsym, [sym("extern-c"), ps, rty, anm], tbl)));
    } else if (al_eq(head(hit), sym("extern-c"))) {
      if (al_truthy(xaFfiSigsEqualP(ps, rty, nth(1n, hit), nth(2n, hit)))) {
        return xaFfiValidateExternsLoop(tail(exts), isa, symPfx, funs, xaSbPut(akey, [csym, ps, rty], tbl));
      } else {
        throw new Error(("FFI error: conflicting extern-c signatures for C symbol " + csym));
      }
    } else {
      throw new Error(("FFI error: extern-c symbol collides with " + (al_str(head(hit)) + (" symbol " + nsym))));
    }
  }
}

/** Return true when object-CLI flag `a` consumes a following value argument after `--`. */
export function xaFfiCliObjValFlagP(a: unknown): unknown {
  return xaFfiStrInP(a, [
    "--target",
    "--out-obj",
    "--gc-size",
    "--lib-prefix",
    "--emit-header",
    "--emit-modulemap",
    "--minos",
    "--sdk-version",
    "--caps",
    "--file",
    "--aln-manifest",
    "--wasm-min-pages",
    "--wasm-max-pages",
    "--wasm-stack-size",
    "--debug-comp-dir",
    "--debug-src",
    "--debug-rt",
    "--debug-rt-root"
  ]);
}

/** Scan compiler argv after `--` for `--strict-c-abi`, skipping values of value-taking object flags. */
export function xaFfiCliStrictCAbiAfterDdP(argv: unknown, seenDd: unknown): unknown {
  if ((!pairp(argv))) {
    return null;
  } else {
    const a = head(argv);
    const rest = tail(argv);
    if ((!al_truthy(seenDd))) {
      return xaFfiCliStrictCAbiAfterDdP(rest, al_equal(a, "--"));
    } else if (al_equal(a, "--strict-c-abi")) {
      return true;
    } else if (al_truthy(xaFfiCliObjValFlagP(a))) {
      if (pairp(rest)) {
        return xaFfiCliStrictCAbiAfterDdP(tail(rest), true);
      } else {
        return null;
      }
    } else {
      return xaFfiCliStrictCAbiAfterDdP(rest, true);
    }
  }
}

/** Return true when `--strict-c-abi` was passed after `--` in the compiler process argv (nil under Stage-0 VM). */
/** @caps (!io !try) */
export function xaFfiCliStrictCAbiP(): unknown {
  const r = xaTry(
    (() => {
      return sysArgv();
    })
  );
  if ((al_eq(al_vec_ref(r, 0n), sym("ok")) && pairp(al_vec_ref(r, 1n)))) {
    return xaFfiCliStrictCAbiAfterDdP(tail(al_vec_ref(r, 1n)), null);
  } else {
    return null;
  }
}

/** Return true when C FFI parameter type `fty` is `i64` (int64_t) targeting a narrow 61-bit Alien `i64`/`fixnum` param. */
export function xaFfiStrictI64NarrowP(fty: unknown, nty: unknown, rawTy: unknown): unknown {
  return (
    al_equal(fty, "i64")
      ? (
        al_equal(nty, 1n)
          ? true
          : (() => {
            const ratom = xaFfiRawTypeAtom(rawTy);
            return (al_equal(ratom, "i64") || al_equal(ratom, "fixnum"));
          })()
      )
      : null
  );
}

/** Raise an actionable `--strict-c-abi` diagnostic for a narrow 61-bit Alien parameter paired with C `i64`. */
export function xaFfiStrictI64Err(ctx: unknown, idx: unknown, afn: unknown, rawTy: unknown): unknown {
  const ratom = xaFfiRawTypeAtom(rawTy);
  const disp = ((al_equal(ratom, "i64") || al_equal(ratom, "fixnum")) ? ratom : "i64");
  throw new Error(("FFI error in " + (ctx + (": --strict-c-abi rejects narrow 61-bit Alien parameter " + (al_str(idx) + (" (" + (disp + (") of " + (afn + " for C i64 (int64_t); declare the Alien parameter as full 64-bit int (or narrow the C ABI type to i32/u32)")))))))));
}

/**
 * Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types, enforcing
 * `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
 */
export function xaFfiCheckExpParamsLoopOpts(ffiPs: unknown, normPs: unknown, rawPs: unknown, idx: unknown, csym: unknown, afn: unknown, strictP: unknown): unknown {
  if ((ffiPs === null)) {
    return true;
  } else {
    const fty = tail(head(ffiPs));
    const nty = (pairp(normPs) ? head(normPs) : 0n);
    const rty = (pairp(rawPs) ? head(rawPs) : null);
    if ((al_truthy(strictP) && al_truthy(xaFfiStrictI64NarrowP(fty, nty, rty)))) {
      return xaFfiStrictI64Err(("export-c " + csym), idx, afn, rty);
    } else if (al_truthy(xaFfiAlienTypeCompatP(fty, nty, rty, null))) {
      return xaFfiCheckExpParamsLoopOpts(tail(ffiPs), (pairp(normPs) ? tail(normPs) : null), (pairp(rawPs) ? tail(rawPs) : null), al_wrap((idx + 1n)), csym, afn, strictP);
    } else {
      throw new Error(("FFI error in export-c " + (csym + (": parameter " + (al_str(idx) + (" of " + (afn + (" is incompatible with FFI type " + fty))))))));
    }
  }
}

/** Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types. */
export function xaFfiCheckExpParamsLoop(ffiPs: unknown, normPs: unknown, rawPs: unknown, idx: unknown, csym: unknown, afn: unknown): unknown {
  return xaFfiCheckExpParamsLoopOpts(ffiPs, normPs, rawPs, idx, csym, afn, null);
}

/** Detect optional-arity markers even when parsed as ordinary parameter names. */
export function xaFfiOptionalParamP(ps: unknown): unknown {
  return (
    pairp(ps)
      ? (al_equal(stringDowncase(al_str(head(ps))), "&optional") ? true : xaFfiOptionalParamP(tail(ps)))
      : null
  );
}

/** Use scanner metadata to detect variadic functions even after &rest was normalized to a list parameter. */
export function xaFfiFixedTargetP(afn: unknown, frec: unknown, stypes: unknown): unknown {
  return (
    al_bool((xaSbGet((" ?rest:" + afn), stypes) === null)) &&
    al_bool((!(al_truthy(xaFfiOptionalParamP(nth(2n, frec))))))
  );
}

/**
 * Validate all `(export-c ...)` declarations against target functions, ABI limits, reserved names (internal runtime
 * namespaces, C-reserved identifiers, pthread/runtime imports and core libc symbols), and linker symbol uniqueness.
 */
export function xaFfiValidateExportsLoop(exps: unknown, mod: unknown, isa: unknown, symPfx: unknown, funs: unknown, ftypes: unknown, stypes: unknown, utbl: unknown, palImports: unknown, tbl: unknown): unknown {
  if ((exps === null)) {
    return tbl;
  } else {
    const d = head(exps);
    const csym = xaFfiExpCSym(d);
    const afn = xaFfiExpAlienFn(d);
    const ps = xaFfiExpParams(d);
    const rty = xaFfiExpRet(d);
    const onErr = xaFfiExpOnError(d);
    const strictP = xaCmodStrictCAbiP(mod);
    const nsym = xaFfiNormSym(symPfx, csym);
    const _ns = ((xaFfiInternalPrefix(csym) === null) ? xaFfiCheckCSymbolNamespace(nsym) : true);
    const why = xaFfiExportReservedWhy(csym, palImports);
    const _why = (
      (why === null)
        ? true
        : (() => { throw new Error(("FFI error: export-c symbol " + (csym + (" is reserved: " + why)))); })()
    );
    const _rok = xaFfiCheckAbiRegs(ps, isa, ("export-c " + csym));
    const _werr = (
      (al_equal(isa, "wasm32") && al_equal(rty, "c-ptr") && (onErr > 4294967295n))
        ? (() => { throw new Error(("FFI error in export-c " + (csym + ": :on-error value for wasm32 c-ptr must fit in u32 [0, 4294967295]"))); })()
        : true
    );
    const hit = xaSbGetVal(nsym, tbl);
    if ((!(hit === null))) {
      throw new Error(("FFI error: export-c symbol collides with " + (al_str(head(hit)) + (" symbol " + nsym))));
    } else {
      const frec = xaSbGetVal(afn, funs);
      if ((frec === null)) {
        throw new Error(("FFI error in export-c " + (csym + (": undefined target function " + afn))));
      } else if ((!(al_truthy(xaFfiFixedTargetP(afn, frec, stypes))))) {
        throw new Error(("FFI error in export-c " + (csym + (": target must have fixed arity (no &rest or &optional): " + afn))));
      } else if (((!(xaSbGetVal((" ?gfntp:" + afn), stypes) === null)) ||
        (!(xaSbGetVal((" ?gfneff:" + afn), stypes) === null)))) {
        throw new Error(("FFI error in export-c " + (csym + (": target function " + (afn + " cannot be generic")))));
      } else if (al_truthy((() => {
        const rc = xaCmodDeclaredRetcnt(afn, mod);
        return (numberp(rc) && al_bool((!(rc === 1n))));
      })())) {
        throw new Error(("FFI error in export-c " + (csym + (": target function " + (afn + " cannot return multiple values")))));
      } else if ((!(nth(1n, frec) === xaFfiListLen(ps)))) {
        throw new Error(("FFI error in export-c " + (csym + (": arity mismatch for " + (afn + (" (expected " + (al_str(nth(1n, frec)) + (", got " + (al_str(xaFfiListLen(ps)) + ")")))))))));
      } else if ((!(xaSbGetVal(afn, utbl) === null))) {
        throw new Error(("FFI error in export-c " + (csym + (": target function " + (afn + " cannot use affine !T types")))));
      } else {
        const ft = ((ftypes === null) ? null : xaSbGetVal(afn, ftypes));
        const normPs = (pairp(ft) ? head(ft) : null);
        const normRet = (pairp(ft) ? tail(ft) : 0n);
        const rawRec = ((stypes === null) ? null : xaSbGetVal((" ?ffi_raw:" + afn), stypes));
        const rawPs = (pairp(rawRec) ? head(rawRec) : null);
        const rawRet = (pairp(rawRec) ? tail(rawRec) : null);
        const _pok = xaFfiCheckExpParamsLoopOpts(ps, normPs, rawPs, 0n, csym, afn, strictP);
        if ((xaFfiAlienTypeCompatP(rty, normRet, rawRet, true) === null)) {
          throw new Error(("FFI error in export-c " + (csym + (": return type of " + (afn + (" is incompatible with FFI type " + rty))))));
        } else {
          return xaFfiValidateExportsLoop(tail(exps), mod, isa, symPfx, funs, ftypes, stypes, utbl, palImports, xaSbPut(nsym, [sym("export-c"), ps, rty, afn], tbl));
        }
      }
    }
  }
}

/**
 * Reject any function whose declared capabilities intersect deny-mask (the target's denied set, plus ffi on builds
 * that are not --out-obj); sound because functions are pure by default (declared caps cover every inferred use).
 */
export function xaFfiCheckDeniedCapsLoop(names: unknown, fncaps: unknown, denyMask: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const fn = head(names);
    const cs = xaSbGetVal(fn, fncaps);
    const caps = (pairp(cs) ? head(cs) : null);
    const cmask = xaCapsToMask(caps);
    const bad = (cmask & denyMask);
    if ((!(bad === 0n))) {
      throw new Error(("Target error in " + (fn + (": capability not supported on target: " + head(xaMaskToCaps(bad))))));
    } else {
      return xaFfiCheckDeniedCapsLoop(tail(names), fncaps, denyMask);
    }
  }
}

/** Build a canonical structural type key string for an FFI parameter list (ignoring parameter names). */
export function xaFfiParamTypesKeyLoop(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const ty = tail(head(ps));
    const ts = (
      al_truthy(xaFfiCFnTyP(ty))
        ? ("cfn(" + (xaFfiSigTypeKey(xaFfiCFnParams(ty), xaFfiCFnRet(ty)) + ")"))
        : al_str(ty)
    );
    const nacc = ((al_len(acc) === 0n) ? ts : (acc + ("," + ts)));
    return xaFfiParamTypesKeyLoop(tail(ps), nacc);
  }
}

/** Build a canonical structural signature key string for `(params -> ret)` (ignoring parameter names). */
export function xaFfiSigTypeKey(params: unknown, rty: unknown): unknown {
  return (xaFfiParamTypesKeyLoop(params, "") + ("->" + al_str(rty)));
}

/** Build a deterministic deduplication key for a `(ffi-callback afn params -> ret)` descriptor. */
export function xaFfiCbSigKey(afn: unknown, params: unknown, rty: unknown): unknown {
  return (afn + ("|" + xaFfiSigTypeKey(params, rty)));
}

/** Sanitize an Alien function name into a lowercase C/assembler symbol suffix for callback labels. */
export function xaFfiCbSanitizeFn(s: unknown): unknown {
  if ((stringp(s) && (al_len(s) > 0n))) {
    return stringDowncase(xaFfiSanitizeParamLoop(s, 0n, al_len(s), ""));
  } else {
    return "fn";
  }
}

/** Return true when `e` is a pair whose head is the (reader-downcased) symbol `nm`. */
export function xaFfiHeadIsP(e: unknown, nm: unknown): unknown {
  return (pairp(e) && al_eq(head(e), nm));
}

/** Join sanitized C parameter names of `ps` with commas (the canonical `__xa_ffi_cb` name field). */
export function xaFfiCbNamesLoop(ps: unknown, idx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const nm = xaFfiCParamName(head(head(ps)), idx);
    const nacc = ((idx === 0n) ? nm : (acc + ("," + nm)));
    return xaFfiCbNamesLoop(tail(ps), al_wrap((idx + 1n)), nacc);
  }
}

/** Encode a parsed `(ffi-callback afn params rty)` into the opaque canonical `(__xa_ffi_cb "afn" "names" "sig")` form. */
export function xaFfiCbEncode(cb: unknown): unknown {
  return [
    sym("__xa_ffi_cb"),
    nth(1n, cb),
    xaFfiCbNamesLoop(nth(2n, cb), 0n, ""),
    xaFfiSigTypeKey(nth(2n, cb), nth(3n, cb))
  ];
}

/** Return true when `e` is a canonical `(__xa_ffi_cb "afn" "names" "sig")` form with three string operands. */
export function xaFfiCbCanonP(e: unknown): unknown {
  return (
    al_truthy(xaFfiHeadIsP(e, sym("__xa_ffi_cb")))
      ? (
        al_bool((xaFfiListLen(e) === 4n)) &&
        (stringp(nth(1n, e)) && (stringp(nth(2n, e)) && stringp(nth(3n, e))))
      )
      : null
  );
}

/** Split string `s` on byte `sep` from index `i`, collecting the reversed field list into `acc`. */
export function xaFfiSplitLoop(s: unknown, sep: unknown, i: unknown, start: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(cons(al_sub(s, start, n), acc));
  } else if ((al_at(s, i) === sep)) {
    return xaFfiSplitLoop(s, sep, al_wrap((i + 1n)), al_wrap((i + 1n)), n, cons(al_sub(s, start, i), acc));
  } else {
    return xaFfiSplitLoop(s, sep, al_wrap((i + 1n)), start, n, acc);
  }
}

/** Split string `s` on byte `sep`, returning nil for the empty string. */
export function xaFfiSplit(s: unknown, sep: unknown): unknown {
  if ((al_len(s) === 0n)) {
    return null;
  } else {
    return xaFfiSplitLoop(s, sep, 0n, 0n, al_len(s), null);
  }
}

/** Zip callback parameter names and atomic type strings into `((name . ty) ...)`, failing closed on mismatch. */
export function xaFfiCbZipLoop(names: unknown, tys: unknown, acc: unknown): unknown {
  if (((names === null) && (tys === null))) {
    return reverse(acc);
  } else if (((names === null) || (tys === null))) {
    throw new Error("FFI error: malformed internal ffi-callback descriptor");
  } else if ((xaFfiAtomicParamTypeValidP(head(tys)) === null)) {
    throw new Error(("FFI error: invalid ffi-callback parameter type " + head(tys)));
  } else {
    return xaFfiCbZipLoop(tail(names), tail(tys), cons(cons(head(names), head(tys)), acc));
  }
}

/** Decode a canonical `(__xa_ffi_cb ...)` form back into the parsed `(ffi-callback afn params rty)` shape. */
export function xaFfiCbDecode(e: unknown): unknown {
  const afn = nth(1n, e);
  const sig = nth(3n, e);
  const ai = stringFind(sig, "->", 0n);
  if (((ai === null) || (ai < 0n))) {
    throw new Error("FFI error: malformed internal ffi-callback signature");
  } else {
    const tys = xaFfiSplit(al_sub(sig, 0n, ai), 44n);
    const rty = al_sub(sig, al_wrap((ai + 2n)), al_len(sig));
    const ps = xaFfiCbZipLoop(xaFfiSplit(nth(2n, e), 44n), tys, null);
    if ((xaFfiRetTypeValidP(rty) === null)) {
      throw new Error(("FFI error: invalid ffi-callback return type " + rty));
    } else {
      return [sym("ffi-callback"), afn, ps, rty];
    }
  }
}

/** Push elements of proper list `xs` onto worklist `stk` in left-to-right evaluation order. */
export function xaFfiPushListLtr(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaFfiPushListLtr(tail(xs), cons(head(xs), stk));
  }
}

/** Push every element (including an improper dotted tail) of `xs` onto worklist `stk`. */
export function xaFfiPushAny(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaFfiPushAny(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/** Iteratively test whether any raw `(ffi-callback ...)` form occurs outside quoted data in worklist `stk`. */
export function xaFfiCbHasP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      return xaFfiCbHasP(rem);
    } else if ((al_truthy(xaFfiHeadIsP(e, sym("quote"))) || al_truthy(xaFfiHeadIsP(e, sym("__xa_vec_lit"))))) {
      return xaFfiCbHasP(rem);
    } else if (al_truthy(xaFfiHeadIsP(e, sym("ffi-callback")))) {
      return true;
    } else {
      return xaFfiCbHasP(xaFfiPushAny(e, rem));
    }
  }
}

/**
 * Rewrite one expression, replacing raw `(ffi-callback ...)` forms in expression positions by canonical `__xa_ffi_cb`
 * forms (binders, `case` keys and quoted data are never rewritten); returns `(expr . afns)`.
 */
export function xaFfiCbRwExpr(e: unknown, afns: unknown): unknown {
  if ((pairp(e) === null)) {
    return cons(e, afns);
  } else if ((al_truthy(xaFfiHeadIsP(e, sym("quote"))) || al_truthy(xaFfiHeadIsP(e, sym("__xa_vec_lit"))))) {
    return cons(e, afns);
  } else if (al_truthy(xaFfiHeadIsP(e, sym("ffi-callback")))) {
    const cb = xaFfiParseCallback(e);
    return cons(xaFfiCbEncode(cb), cons(nth(1n, cb), afns));
  } else if (((al_truthy(xaFfiHeadIsP(e, sym("let"))) || al_truthy(xaFfiHeadIsP(e, sym("let*")))) &&
    pairp(tail(e)))) {
    const rb = xaFfiCbRwBnds(nth(1n, e), null, afns);
    const rr = xaFfiCbRwList(tail(tail(e)), null, tail(rb));
    return cons(cons(head(e), cons(head(rb), head(rr))), tail(rr));
  } else if (((al_truthy(xaFfiHeadIsP(e, sym("lambda"))) ||
      al_truthy(xaFfiHeadIsP(e, sym("mv-let"))) ||
      al_truthy(xaFfiHeadIsP(e, sym("__xa_setq")))) &&
    pairp(tail(e)))) {
    const rr = xaFfiCbRwList(tail(tail(e)), null, afns);
    return cons(cons(head(e), cons(nth(1n, e), head(rr))), tail(rr));
  } else if ((al_truthy(xaFfiHeadIsP(e, sym("case"))) && pairp(tail(e)))) {
    const rk = xaFfiCbRwList([nth(1n, e)], null, afns);
    const rc = xaFfiCbRwClauses(tail(tail(e)), true, null, tail(rk));
    return cons(cons(head(e), cons(head(head(rk)), head(rc))), tail(rc));
  } else if (al_truthy(xaFfiHeadIsP(e, sym("cond")))) {
    const rc = xaFfiCbRwClauses(tail(e), null, null, afns);
    return cons(cons(head(e), head(rc)), tail(rc));
  } else {
    return xaFfiCbRwList(e, null, afns);
  }
}

/** Rewrite `let`/`let*` bindings: binder names and type annotations are kept, only each binding's RHS is rewritten. */
export function xaFfiCbRwBnds(bnds: unknown, out: unknown, afns: unknown): unknown {
  if ((bnds === null)) {
    return cons(reverse(out), afns);
  } else if ((pairp(bnds) === null)) {
    return cons(xaFfiAppendTail(reverse(out), bnds), afns);
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)) && (xaFfiListLen(b) >= 2n))) {
      const rb = reverse(b);
      const rr = xaFfiCbRwExpr(head(rb), afns);
      return xaFfiCbRwBnds(tail(bnds), cons(reverse(cons(head(rr), tail(rb))), out), tail(rr));
    } else {
      return xaFfiCbRwBnds(tail(bnds), cons(b, out), afns);
    }
  }
}

/** Rewrite `case` (`keep-head` t: clause keys kept) or `cond` (every clause element is an expression) clauses. */
export function xaFfiCbRwClauses(cls: unknown, keepHead: unknown, out: unknown, afns: unknown): unknown {
  if ((cls === null)) {
    return cons(reverse(out), afns);
  } else if ((pairp(cls) === null)) {
    return cons(xaFfiAppendTail(reverse(out), cls), afns);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaFfiCbRwClauses(tail(cls), keepHead, cons(cl, out), afns);
    } else if (al_truthy(keepHead)) {
      const rr = xaFfiCbRwList(tail(cl), null, afns);
      return xaFfiCbRwClauses(tail(cls), keepHead, cons(cons(head(cl), head(rr)), out), tail(rr));
    } else {
      const rr = xaFfiCbRwList(cl, null, afns);
      return xaFfiCbRwClauses(tail(cls), keepHead, cons(head(rr), out), tail(rr));
    }
  }
}

/** Rewrite each element of (possibly improper) list `xs` via `xa-ffi-cb-rw-expr`, accumulating reversed output. */
export function xaFfiCbRwList(xs: unknown, out: unknown, afns: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(out), afns);
  } else if (pairp(xs)) {
    const r = xaFfiCbRwExpr(head(xs), afns);
    return xaFfiCbRwList(tail(xs), cons(head(r), out), tail(r));
  } else {
    const r = xaFfiCbRwExpr(xs, afns);
    return cons(xaFfiAppendTail(reverse(out), head(r)), tail(r));
  }
}

/** Rebuild proper list `xs` with improper dotted tail `tl` (used for dotted forms during callback rewriting). */
export function xaFfiAppendTail(xs: unknown, tl: unknown): unknown {
  if ((xs === null)) {
    return tl;
  } else {
    return xaFfiAppendTailLoop(reverse(xs), tl);
  }
}

/** Tail-recursively cons reversed elements `rxs` onto tail `acc`. */
export function xaFfiAppendTailLoop(rxs: unknown, acc: unknown): unknown {
  if ((rxs === null)) {
    return acc;
  } else {
    return xaFfiAppendTailLoop(tail(rxs), cons(head(rxs), acc));
  }
}

/** Rewrite all raw `(ffi-callback ...)` forms in expression list `body`; returns `(new-body . target-fn-names)`. */
export function xaFfiCbRewriteBody(body: unknown): unknown {
  if ((xaFfiCbHasP(xaFfiPushAny(body, null)) === null)) {
    return cons(body, null);
  } else {
    return xaFfiCbRwList(body, null, null);
  }
}

/** Iteratively walk expression worklist `stk` to collect and deduplicate callback descriptors `(lbl afn ps rty)`. */
export function xaFfiCollectCbsLoop(stk: unknown, seen: unknown, idx: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return cons(reverse(acc), seen);
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      return xaFfiCollectCbsLoop(rem, seen, idx, acc);
    } else if ((al_truthy(xaFfiHeadIsP(e, sym("quote"))) || al_truthy(xaFfiHeadIsP(e, sym("__xa_vec_lit"))))) {
      return xaFfiCollectCbsLoop(rem, seen, idx, acc);
    } else if (al_truthy(xaFfiCbCanonP(e))) {
      const cb = xaFfiCbDecode(e);
      const afn = nth(1n, cb);
      const ps = nth(2n, cb);
      const rty = nth(3n, cb);
      const key = xaFfiCbSigKey(afn, ps, rty);
      if (seen.has(key)) {
        return xaFfiCollectCbsLoop(rem, seen, idx, acc);
      } else {
        const lbl = ("__alien_cb_" + (al_str(idx) + ("_" + xaFfiCbSanitizeFn(afn))));
        const desc = [lbl, afn, ps, rty];
        return xaFfiCollectCbsLoop(rem, mapPut(seen, key, lbl), al_wrap((idx + 1n)), cons(desc, acc));
      }
    } else {
      return xaFfiCollectCbsLoop(xaFfiPushAnyLtr(e, rem), seen, idx, acc);
    }
  }
}

/** Push all elements (and any dotted tail) of `xs` onto `stk` so they pop in left-to-right order. */
export function xaFfiPushAnyLtr(xs: unknown, stk: unknown): unknown {
  return xaFfiPushListLtr(xaFfiPushAny(xs, null), stk);
}

/** Collect expression roots from all compiled functions in `funord` followed by top-level forms `tops`. */
export function xaFfiCmodAllExprsLoop(names: unknown, funs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const hit = xaSbGet(head(names), funs);
    if ((hit === null)) {
      return xaFfiCmodAllExprsLoop(tail(names), funs, acc);
    } else {
      return xaFfiCmodAllExprsLoop(tail(names), funs, xaFfiPushListLtr(nth(3n, tail(hit)), acc));
    }
  }
}

/** Collect `(descs . key-to-label-map)` deterministically across all functions and top-level forms in `cmod`. */
export function xaFfiCollectCallbacksFull(cmod: unknown): unknown {
  if (((cmod === null) || (xaFfiCmodCbUsedP(cmod) === null))) {
    return cons(null, new Map());
  } else {
    const fexprs = xaFfiCmodAllExprsLoop(xaCmodXcmfunord(cmod), xaCmodXcmfuns(cmod), null);
    const allRev = xaFfiPushListLtr(xaCmodXcmtops(cmod), fexprs);
    const stk0 = reverse(allRev);
    return xaFfiCollectCbsLoop(stk0, new Map(), 0n, null);
  }
}

/** Return true when the scanner recorded at least one `ffi-callback` in `cmod` (the `" ?ffi_cb_used"` stypes marker). */
export function xaFfiCmodCbUsedP(cmod: unknown): unknown {
  const tt = xaCmodTyptbl(cmod);
  return (
    pairp(tt) &&
    (pairp(tail(tt)) && al_bool((!(xaSbGetVal(" ?ffi_cb_used", head(tail(tt))) === null))))
  );
}

/** Collect `(descs . key-to-label-map)` deterministically from a raw top-level form list (AIR forms-lowering path). */
export function xaFfiCollectCallbacksForms(forms: unknown): unknown {
  return xaFfiCollectCbsLoop(forms, new Map(), 0n, null);
}

/** Build a map from `(xa-ffi-cb-sig-key afn params rty)` to `"__alien_cb_<N>_<fn>"` for `cmod`. */
export function xaFfiCollectCallbackMap(cmod: unknown): unknown {
  return tail(xaFfiCollectCallbacksFull(cmod));
}

/** Return the callback label for parsed callback `cb` from key map `cb-map`, or nil when unregistered. */
export function xaFfiCbLabelOf(cb: unknown, cbMap: unknown): unknown {
  if ((cbMap === null)) {
    return null;
  } else {
    return (cbMap.get(xaFfiCbSigKey(nth(1n, cb), nth(2n, cb), nth(3n, cb))) ?? null);
  }
}

/** Convert internal `((name . ty) ...)` callback params into the frozen `((name ty) ...)` descriptor format. */
export function xaFfiCbParams2list(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaFfiCbParams2list(tail(ps), cons([head(head(ps)), tail(head(ps))], acc));
  }
}

/** Convert internal callback descriptors into the frozen `(cb-label alien-fn-name ((name ty) ...) ret-ty)` format. */
export function xaFfiCbDescsFrozen(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    return xaFfiCbDescsFrozen(tail(ds), cons([nth(0n, d), nth(1n, d), xaFfiCbParams2list(nth(2n, d), null), nth(3n, d)], acc));
  }
}

/**
 * Check every callback parameter type against the target Alien function's normalized and raw parameter types,
 * enforcing `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
 */
export function xaFfiCheckCbParamsLoopOpts(ffiPs: unknown, normPs: unknown, rawPs: unknown, idx: unknown, afn: unknown, strictP: unknown): unknown {
  if ((ffiPs === null)) {
    return true;
  } else {
    const fty = tail(head(ffiPs));
    const nty = (pairp(normPs) ? head(normPs) : 0n);
    const rty = (pairp(rawPs) ? head(rawPs) : null);
    if ((al_truthy(strictP) && al_truthy(xaFfiStrictI64NarrowP(fty, nty, rty)))) {
      return xaFfiStrictI64Err(("ffi-callback " + afn), idx, afn, rty);
    } else if (al_truthy(xaFfiAlienTypeCompatP(fty, nty, rty, null))) {
      return xaFfiCheckCbParamsLoopOpts(tail(ffiPs), (pairp(normPs) ? tail(normPs) : null), (pairp(rawPs) ? tail(rawPs) : null), al_wrap((idx + 1n)), afn, strictP);
    } else {
      throw new Error(("FFI error in ffi-callback " + (afn + (": parameter " + (al_str(idx) + (" of " + (afn + (" is incompatible with FFI type " + fty))))))));
    }
  }
}

/** Check every callback parameter type against the target Alien function's normalized and raw parameter types. */
export function xaFfiCheckCbParamsLoop(ffiPs: unknown, normPs: unknown, rawPs: unknown, idx: unknown, afn: unknown): unknown {
  return xaFfiCheckCbParamsLoopOpts(ffiPs, normPs, rawPs, idx, afn, null);
}

/** Validate all collected callback descriptors against their target top-level Alien `def` functions. */
export function xaFfiValidateCallbacksLoop(cbs: unknown, mod: unknown, isa: unknown, funs: unknown, ftypes: unknown, stypes: unknown, utbl: unknown): unknown {
  if ((cbs === null)) {
    return true;
  } else {
    const d = head(cbs);
    const afn = nth(1n, d);
    const ps = nth(2n, d);
    const rty = nth(3n, d);
    const _rok = xaFfiCheckAbiRegs(ps, isa, ("ffi-callback " + afn));
    const frec = xaSbGetVal(afn, funs);
    if ((frec === null)) {
      throw new Error(("FFI error in ffi-callback: target must be a defined top-level def function: " + afn));
    } else if ((!(al_truthy(xaFfiFixedTargetP(afn, frec, stypes))))) {
      throw new Error(("FFI error in ffi-callback: target must have fixed arity (no &rest or &optional): " + afn));
    } else if (((!(xaSbGetVal((" ?gfntp:" + afn), stypes) === null)) ||
      (!(xaSbGetVal((" ?gfneff:" + afn), stypes) === null)))) {
      throw new Error(("FFI error in ffi-callback: target function " + (afn + " cannot be generic")));
    } else if (al_truthy((() => {
      const rc = xaCmodDeclaredRetcnt(afn, mod);
      return (numberp(rc) && al_bool((!(rc === 1n))));
    })())) {
      throw new Error(("FFI error in ffi-callback: target function " + (afn + " cannot return multiple values")));
    } else if ((!(nth(1n, frec) === xaFfiListLen(ps)))) {
      throw new Error(("FFI error in ffi-callback: arity mismatch for " + (afn + (" (expected " + (al_str(nth(1n, frec)) + (", got " + (al_str(xaFfiListLen(ps)) + ")")))))));
    } else if ((!(xaSbGetVal(afn, utbl) === null))) {
      throw new Error(("FFI error in ffi-callback: target function " + (afn + " cannot use affine !T types")));
    } else {
      const ft = ((ftypes === null) ? null : xaSbGetVal(afn, ftypes));
      const normPs = (pairp(ft) ? head(ft) : null);
      const normRet = (pairp(ft) ? tail(ft) : 0n);
      const rawRec = ((stypes === null) ? null : xaSbGetVal((" ?ffi_raw:" + afn), stypes));
      const rawPs = (pairp(rawRec) ? head(rawRec) : null);
      const rawRet = (pairp(rawRec) ? tail(rawRec) : null);
      const _pok = xaFfiCheckCbParamsLoopOpts(ps, normPs, rawPs, 0n, afn, xaCmodStrictCAbiP(mod));
      if ((xaFfiAlienTypeCompatP(rty, normRet, rawRet, true) === null)) {
        throw new Error(("FFI error in ffi-callback " + (afn + (": return type of " + (afn + (" is incompatible with FFI type " + rty))))));
      } else {
        return xaFfiValidateCallbacksLoop(tail(cbs), mod, isa, funs, ftypes, stypes, utbl);
      }
    }
  }
}

/** Find callback-typed parameters that require static call-site verification. */
export function xaFfiHasCFnParamP(ps: unknown): unknown {
  return (pairp(ps) ? al_or(xaFfiCFnTyP(tail(head(ps))), () => xaFfiHasCFnParamP(tail(ps))) : null);
}

/**
 * Map every extern-c Alien name to its complete parameter list: the call-site checker verifies c-fn arguments of direct
 * calls and rejects any extern-c binding used as a first-class value.
 */
export function xaFfiExternParamsMapLoop(exts: unknown, tbl: unknown): unknown {
  if ((exts === null)) {
    return tbl;
  } else {
    const d = head(exts);
    return xaFfiExternParamsMapLoop(tail(exts), mapPut(tbl, xaFfiExtAlienName(d), xaFfiExtParams(d)));
  }
}

/**
 * Reject extern-c binding nm used as a value: it names a C symbol with no closure object, so it can only be called
 * directly (a direct call is also what lets the checker verify c-fn callback arguments).
 */
export function xaFfiFirstClassExternErr(nm: unknown, ps: unknown): unknown {
  if (al_truthy(xaFfiHasCFnParamP(ps))) {
    throw new Error(("FFI error: extern-c with c-fn parameters requires a direct call: " + nm));
  } else {
    throw new Error(("FFI error: extern-c " + (nm + " is not a first-class function value; call it directly (wrap the call in a lambda or def to pass it as a function)")));
  }
}

/** Raise the standard callback signature mismatch error for parameter `idx` of extern-c `ext-name`. */
export function xaFfiCbMismatchErr(extName: unknown, idx: unknown, cb: unknown, expPs: unknown, expRty: unknown): unknown {
  throw new Error(("FFI error in call to extern-c " + (extName + (" parameter " + (al_str(idx) + (": ffi-callback signature mismatch (got " + (xaFfiSigTypeKey(nth(2n, cb), nth(3n, cb)) + (", expected " + (xaFfiSigTypeKey(expPs, expRty) + ")")))))))));
}

/** Collect the possible result expressions of a cond with an unshadowed final `t` clause. */
export function xaFfiCbCondResults(cls: unknown, env: unknown, acc: unknown): unknown {
  if (((cls === null) || (!pairp(head(cls))))) {
    return null;
  } else {
    const cl = head(cls);
    const res = xaFfiLastElem(cl);
    const out = cons(res, acc);
    if ((tail(cls) === null)) {
      if ((al_eq(head(cl), true) && (!env.has("t")))) {
        return out;
      } else {
        return null;
      }
    } else {
      return xaFfiCbCondResults(tail(cls), env, out);
    }
  }
}

/** Prove every possible result has one known callback ABI; nil means this flow cannot be checked. */
export function xaFfiCbProveLoop(stk: unknown, env: unknown, proven: unknown): unknown {
  if ((stk === null)) {
    return proven;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    const cb = (al_truthy(xaFfiCbCanonP(e)) ? xaFfiCbDecode(e) : ((symbolp(e) && (!(e === null)) && env.has(al_str(e))) ? (env.get(al_str(e)) ?? null) : null));
    if (pairp(cb)) {
      if (((proven === null) ||
        al_truthy(xaFfiSigsEqualP(nth(2n, cb), nth(3n, cb), nth(2n, proven), nth(3n, proven))))) {
        return xaFfiCbProveLoop(rem, env, cb);
      } else {
        return null;
      }
    } else if ((pairp(e) && al_eq(head(e), sym("if")) && (xaFfiListLen(e) === 4n))) {
      return xaFfiCbProveLoop(cons(nth(2n, e), cons(nth(3n, e), rem)), env, proven);
    } else if ((pairp(e) && al_eq(head(e), sym("cond")))) {
      const rs = xaFfiCbCondResults(tail(e), env, null);
      if (al_truthy(rs)) {
        return xaFfiCbProveLoop(xaRevPrepend(rs, rem), env, proven);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Require a proven callback ABI at each c-fn parameter, not merely an integer address. */
export function xaFfiCheckExtCallArgs(extName: unknown, args: unknown, params: unknown, idx: unknown, cbEnv: unknown): unknown {
  if (((args === null) || (params === null))) {
    return true;
  } else {
    const arg = head(args);
    const fty = tail(head(params));
    if (al_truthy(xaFfiCFnTyP(fty))) {
      const expPs = xaFfiCFnParams(fty);
      const expRty = xaFfiCFnRet(fty);
      const cb = xaFfiCbProveLoop([arg], cbEnv, null);
      if ((al_truthy(xaFfiHeadIsP(arg, sym("lambda"))) || al_truthy(xaFfiHeadIsP(arg, sym("fn"))))) {
        throw new Error(("FFI error in call to extern-c " + (extName + (" parameter " + (al_str(idx) + ": lambda/closure cannot be passed as c-fn callback; use (ffi-callback top-level-fn ...)")))));
      } else if ((cb === null)) {
        throw new Error(("FFI error in call to extern-c " + (extName + (" parameter " + (al_str(idx) + ": ffi-callback passed to c-fn parameter must be statically known on every path")))));
      } else if ((!(al_truthy(xaFfiSigsEqualP(nth(2n, cb), nth(3n, cb), expPs, expRty))))) {
        return xaFfiCbMismatchErr(extName, idx, cb, expPs, expRty);
      } else {
        return xaFfiCheckExtCallArgs(extName, tail(args), tail(params), al_wrap((idx + 1n)), cbEnv);
      }
    } else {
      return xaFfiCheckExtCallArgs(extName, tail(args), tail(params), al_wrap((idx + 1n)), cbEnv);
    }
  }
}

/** Pair each initializer with its actual lexical scope and record proven, immutable callback aliases. */
export function xaFfiCbEnvBindLoop(bnds: unknown, curEnv: unknown, origEnv: unknown, seqP: unknown, stk: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return cons(curEnv, stk);
  } else {
    const b = head(bnds);
    if ((pairp(b) && symbolp(head(b)) && (!(head(b) === null)) && pairp(tail(b)))) {
      const vn = al_str(head(b));
      const rhs = xaFfiLastElem(b);
      const lookupEnv = (al_truthy(seqP) ? curEnv : origEnv);
      const mutated = (curEnv.get(sym("ffi-mutated")) ?? null);
      const cb = (al_truthy(xaAvlGet(vn, mutated)) ? null : xaFfiCbProveLoop([rhs], lookupEnv, null));
      const nenv = mapPut(curEnv, vn, (al_truthy(cb) ? cb : true));
      return xaFfiCbEnvBindLoop(tail(bnds), nenv, origEnv, seqP, cons(cons(rhs, lookupEnv), stk));
    } else if ((symbolp(b) && (!(b === null)))) {
      return xaFfiCbEnvBindLoop(tail(bnds), mapPut(curEnv, al_str(b), true), origEnv, seqP, stk);
    } else {
      return xaFfiCbEnvBindLoop(tail(bnds), curEnv, origEnv, seqP, stk);
    }
  }
}

/** Mark every symbol bound by a lambda/def/mv-let parameter list as a plain (non-callback) local in `env`. */
export function xaFfiCbEnvUnbindParams(ps: unknown, env: unknown): unknown {
  if ((ps === null)) {
    return env;
  } else if (symbolp(ps)) {
    return mapPut(env, al_str(ps), true);
  } else if (pairp(ps)) {
    const p = head(ps);
    const nm = (symbolp(p) ? p : ((pairp(p) && symbolp(head(p))) ? head(p) : null));
    return xaFfiCbEnvUnbindParams(tail(ps), ((nm === null) ? env : mapPut(env, al_str(nm), true)));
  } else {
    return env;
  }
}

/** Push `(expr . cb-env)` items for a list of expressions onto the call-site checker worklist. */
export function xaFfiPushEnvExprs(xs: unknown, cbEnv: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaFfiPushEnvExprs(tail(xs), cbEnv, cons(cons(head(xs), cbEnv), stk));
  } else {
    return cons(cons(xs, cbEnv), stk);
  }
}

/** Reject a callback form whose target name is shadowed by a local binding (closures can never be C callbacks). */
export function xaFfiCheckCbTargetLocal(e: unknown, cbEnv: unknown): unknown {
  const cb = xaFfiCbDecode(e);
  if (cbEnv.has(nth(1n, cb))) {
    throw new Error(("FFI error in ffi-callback: target " + (nth(1n, cb) + " is a local binding (lambdas/closures are not allowed); it must name a top-level def function")));
  } else {
    return true;
  }
}

/**
 * Iteratively verify all call sites in `stk` (the scanner has already expanded `->>` into direct calls): `c-fn`
 * callback signatures at `extern-c` calls, callback targets, and that every extern-c binding is only called directly.
 */
export function xaFfiCheckCbCallsLoop(stk: unknown, extMap: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const item = head(stk);
    const e = head(item);
    const cbEnv = tail(item);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      if ((symbolp(e) && (!(e === null)) && extMap.has(al_str(e)) && (!cbEnv.has(al_str(e))))) {
        return xaFfiFirstClassExternErr(al_str(e), (extMap.get(al_str(e)) ?? null));
      } else {
        return xaFfiCheckCbCallsLoop(rem, extMap);
      }
    } else {
      const hd = head(e);
      const args = tail(e);
      if (((symbolp(hd) === null) || (hd === null))) {
        return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(e, cbEnv, rem), extMap);
      } else {
        const hn = stringDowncase(al_str(hd));
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaFfiCheckCbCallsLoop(rem, extMap);
        } else if (al_truthy(xaFfiCbCanonP(e))) {
          const _ok = xaFfiCheckCbTargetLocal(e, cbEnv);
          return xaFfiCheckCbCallsLoop(rem, extMap);
        } else if ((al_equal(hn, "case") && pairp(args))) {
          return xaFfiCheckCbCallsLoop(cons(cons(head(args), cbEnv), xaFfiPushCaseBodies(tail(args), cbEnv, rem)), extMap);
        } else if (al_equal(hn, "cond")) {
          return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(xaLeafCondPush(args, null), cbEnv, rem), extMap);
        } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
          pairp(args) &&
          al_truthy(xaFfiListLenOkP(head(args))))) {
          const bound = xaFfiCbEnvBindLoop(head(args), cbEnv, cbEnv, al_equal(hn, "let*"), rem);
          return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(tail(args), head(bound), tail(bound)), extMap);
        } else if ((al_equal(hn, "lambda") && pairp(args))) {
          return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(tail(args), xaFfiCbEnvUnbindParams(head(args), cbEnv), rem), extMap);
        } else if ((al_equal(hn, "mv-let") && pairp(args) && pairp(tail(args)))) {
          return xaFfiCheckCbCallsLoop(cons(
            cons(nth(1n, args), cbEnv),
            xaFfiPushEnvExprs(tail(tail(args)), xaFfiCbEnvUnbindParams(head(args), cbEnv), rem)
          ), extMap);
        } else if ((extMap.has(al_str(hd)) && (!cbEnv.has(al_str(hd))))) {
          const _ok = xaFfiCheckExtCallArgs(al_str(hd), args, (extMap.get(al_str(hd)) ?? null), 0n, cbEnv);
          return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(args, cbEnv, rem), extMap);
        } else {
          return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(args, cbEnv, rem), extMap);
        }
      }
    }
  }
}

/** Push the body expressions (never the keys) of every `case` clause onto the checker worklist. */
export function xaFfiPushCaseBodies(cls: unknown, cbEnv: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    return xaFfiPushCaseBodies(tail(cls), cbEnv, (pairp(cl) ? xaFfiPushEnvExprs(tail(cl), cbEnv, stk) : stk));
  }
}

/** Return true when `xs` is a proper (possibly empty) list. */
export function xaFfiListLenOkP(xs: unknown): unknown {
  return al_bool((xaFfiListLen(xs) >= 0n));
}

/** Collect the top-level function bodies of `mod` into checker worklist items paired with an empty callback env. */
export function xaFfiCmodEnvItemsLoop(names: unknown, funs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const hit = xaSbGet(head(names), funs);
    if ((hit === null)) {
      return xaFfiCmodEnvItemsLoop(tail(names), funs, acc);
    } else {
      const frec = tail(hit);
      const body = nth(3n, frec);
      const env0 = xaFfiCbEnvUnbindParams(nth(2n, frec), xaFfiCbBodyEnv(body));
      return xaFfiCmodEnvItemsLoop(tail(names), funs, xaFfiPushEnvExprs(body, env0, acc));
    }
  }
}

/** Conservatively forget aliases of any names assigned within the same function or top-level body. */
export function xaFfiCbBodyEnv(body: unknown): unknown {
  return mapPut(new Map(), sym("ffi-mutated"), xaTypScanMsetLoop(body, null));
}

/** Check all functions and top-level expressions of a module with callbacks or extern-c declarations. */
export function xaFfiCheckCallbackCallSites(mod: unknown, exts: unknown, cbs: unknown): unknown {
  const extMap = xaFfiExternParamsMapLoop(exts, new Map());
  if (((cbs === null) && (al_len(extMap) === 0n))) {
    return true;
  } else {
    const tops = xaCmodXcmtops(mod);
    const fitems = xaFfiCmodEnvItemsLoop(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), null);
    return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(tops, xaFfiCbBodyEnv(tops), fitems), extMap);
  }
}

/** Return the last element of non-empty proper list `xs` (the RHS of a plain or typed `let` binding). */
export function xaFfiLastElem(xs: unknown): unknown {
  if ((pairp(tail(xs)) === null)) {
    return head(xs);
  } else {
    return xaFfiLastElem(tail(xs));
  }
}

/** Reject callbacks outside object mode and check targets and call sites before dead code can be removed. */
export function xaFfiCheckCallbacksEarly(mod: unknown): unknown {
  const cbs = head(xaFfiCollectCallbacksFull(mod));
  const ffi = xaCmodFfi(mod);
  const exts = (pairp(ffi) ? head(ffi) : null);
  if ((cbs === null)) {
    if ((exts === null)) {
      return true;
    } else {
      return xaFfiCheckCallbackCallSites(mod, exts, null);
    }
  } else if ((!al_truthy(xaCmodOutObjP(mod)))) {
    throw new Error("FFI error: ffi-callback requires --out-obj <path.o>");
  } else {
    const td = xaCmodTargetDesc(mod);
    const isa = ((td === null) ? null : xaTgtIsa(td));
    const tt = xaCmodTyptbl(mod);
    const ftypes = ((tt === null) ? null : head(tt));
    const stypes = ((tt === null) ? null : head(tail(tt)));
    const _v = xaFfiValidateCallbacksLoop(cbs, mod, isa, xaCmodXcmfuns(mod), ftypes, stypes, null);
    return xaFfiCheckCallbackCallSites(mod, exts, cbs);
  }
}

/** Run full §2.1, §3.3, and §6 static validation for FFI declarations, callbacks, `--lib-prefix`, target-denied caps, and `--out-elf` gates. */
export function xaFfiValidateMod(mod: unknown): unknown {
  const td = xaCmodTargetDesc(mod);
  const isa = xaTgtIsa(td);
  const symPfx = xaTgtSymPfx(td);
  const outObjP = xaCmodOutObjP(mod);
  const libP = xaCmodLibModeP(mod);
  const libPfx = xaCmodLibPrefix(mod);
  const ffi = xaCmodFfi(mod);
  const exts = (pairp(ffi) ? head(ffi) : null);
  const exps = (pairp(ffi) ? tail(ffi) : null);
  const cbs = head(xaFfiCollectCallbacksFull(mod));
  if ((xaFfiLibPrefixValidP(libPfx) === null)) {
    throw new Error(("FFI error: invalid --lib-prefix identifier: " + al_str(libPfx)));
  } else if ((al_truthy(libP) && (!(xaFfiLibPrefixReservedWhy(libPfx) === null)))) {
    throw new Error(("FFI error: --lib-prefix " + (libPfx + (" is reserved: " + xaFfiLibPrefixReservedWhy(libPfx)))));
  } else if ((al_truthy(libP) && (!al_truthy(outObjP)))) {
    throw new Error("Target error: --lib requires --out-obj <path.o>");
  } else if ((al_truthy(libP) && (!(xaCmodXcmglobord(mod) === null)))) {
    throw new Error("FFI error: --lib mode forbids mutable defvar globals");
  } else if (((!al_truthy(outObjP)) && (!(exts === null)))) {
    throw new Error("FFI error: extern-c requires --out-obj <path.o> (not supported in static --out-elf mode)");
  } else if (((!al_truthy(outObjP)) && (!(exps === null)))) {
    throw new Error("FFI error: export-c requires --out-obj <path.o> (not supported in static --out-elf mode)");
  } else if (((!al_truthy(outObjP)) && (!(cbs === null)))) {
    throw new Error("FFI error: ffi-callback requires --out-obj <path.o> (not supported in static --out-elf mode)");
  } else {
    const effDeny = xaCapsEffDenyMask(mod);
    const _dok = (
      (effDeny === 0n)
        ? true
        : xaFfiCheckDeniedCapsLoop(xaCmodXcmfunord(mod), xaCmodFncaps(mod), effDeny)
    );
    const hasFfi = ((!(exts === null)) ? true : ((!(exps === null)) ? true : ((!(cbs === null)) ? true : libP)));
    if ((hasFfi === null)) {
      return mod;
    } else {
      const t0 = xaFfiSeedSymMap(["main", "_start"], symPfx, sym("reserved"), new Map());
      const t1 = xaFfiSeedSymMap(xaFfiLifecycleNames(libPfx), symPfx, sym("lifecycle"), t0);
      const t2 = xaFfiValidateExternsLoop(exts, isa, symPfx, xaCmodXcmfuns(mod), t1);
      const tt = xaCmodTyptbl(mod);
      const ftypes = ((tt === null) ? null : head(tt));
      const stypes = ((tt === null) ? null : head(tail(tt)));
      const palImports = ((exps === null) ? null : xaAirRtPalImportNames());
      const _t3 = xaFfiValidateExportsLoop(exps, mod, isa, symPfx, xaCmodXcmfuns(mod), ftypes, stypes, xaCmodUtbl(mod), palImports, t2);
      const _t4 = xaFfiValidateCallbacksLoop(cbs, mod, isa, xaCmodXcmfuns(mod), ftypes, stypes, xaCmodUtbl(mod));
      const _t5 = (((exts === null) && (cbs === null)) ? true : xaFfiCheckCallbackCallSites(mod, exts, cbs));
      return mod;
    }
  }
}

/** Tail-recursively collect and parse `(extern-c ...)` and `(export-c ...)` forms from a top-level form list. */
export function xaFfiCollectDeclsLoop(forms: unknown, exts: unknown, exps: unknown): unknown {
  if ((forms === null)) {
    return cons(reverse(exts), reverse(exps));
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "extern-c")) {
        return xaFfiCollectDeclsLoop(rem, cons(xaFfiParseExtern(f), exts), exps);
      } else if (al_equal(hn, "export-c")) {
        return xaFfiCollectDeclsLoop(rem, exts, cons(xaFfiParseExport(f), exps));
      } else {
        return xaFfiCollectDeclsLoop(rem, exts, exps);
      }
    } else {
      return xaFfiCollectDeclsLoop(rem, exts, exps);
    }
  }
}

/** Collect and parse all `(extern-c ...)` and `(export-c ...)` declarations from `forms`, returning `(externs . exports)`. */
export function xaFfiCollectDecls(forms: unknown): unknown {
  return xaFfiCollectDeclsLoop(forms, null, null);
}

/** Convert an ASCII string to uppercase for deterministic C header include guards. */
export function xaFfiUpperAsciiLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    const ch = (
      ((c >= 97n) && (c <= 122n))
        ? al_sub("ABCDEFGHIJKLMNOPQRSTUVWXYZ", al_wrap((c - 97n)), al_wrap((c - 96n)))
        : al_sub(s, i, al_wrap((i + 1n)))
    );
    return xaFfiUpperAsciiLoop(s, al_wrap((i + 1n)), n, (acc + ch));
  }
}

/** Return the uppercase ASCII version of string `s`. */
export function xaFfiUpperAscii(s: unknown): unknown {
  return xaFfiUpperAsciiLoop(s, 0n, al_len(s), "");
}

/** Map an FFI boundary type string to its C99 type spelling for `--emit-header`. */
export function xaFfiTypeToC99(ty: unknown): unknown {
  if (al_equal(ty, "i64")) {
    return "int64_t";
  } else if (al_equal(ty, "u64")) {
    return "uint64_t";
  } else if (al_equal(ty, "i32")) {
    return "int32_t";
  } else if (al_equal(ty, "u32")) {
    return "uint32_t";
  } else if (al_equal(ty, "f64")) {
    return "double";
  } else if (al_equal(ty, "f32")) {
    return "float";
  } else if (al_equal(ty, "bool")) {
    return "bool";
  } else if (al_equal(ty, "c-ptr")) {
    return "void *";
  } else if (al_equal(ty, "c-str")) {
    return "const char *";
  } else if (al_equal(ty, "c-bytes")) {
    return "const uint8_t *";
  } else if (al_equal(ty, "c-mut-bytes")) {
    return "uint8_t *";
  } else if (al_equal(ty, "void")) {
    return "void";
  } else {
    throw new Error(("FFI error: unknown FFI type for C99 header: " + al_str(ty)));
  }
}

/** Recognize C/C++ keywords, predefined tokens and names supplied by the header's standard includes. */
export function xaFfiCKeywordP(s: unknown): unknown {
  return xaFfiStrInP(s, [
    "auto",
    "break",
    "case",
    "char",
    "const",
    "continue",
    "default",
    "do",
    "double",
    "else",
    "enum",
    "extern",
    "float",
    "for",
    "goto",
    "if",
    "inline",
    "int",
    "long",
    "register",
    "restrict",
    "return",
    "short",
    "signed",
    "sizeof",
    "static",
    "struct",
    "switch",
    "typedef",
    "union",
    "unsigned",
    "void",
    "volatile",
    "while",
    "bool",
    "true",
    "false",
    "class",
    "namespace",
    "template",
    "typename",
    "new",
    "delete",
    "operator",
    "private",
    "protected",
    "public",
    "virtual",
    "this",
    "try",
    "catch",
    "throw",
    "using",
    "nullptr",
    "alignas",
    "alignof",
    "and",
    "and_eq",
    "asm",
    "bitand",
    "bitor",
    "char8_t",
    "char16_t",
    "char32_t",
    "compl",
    "concept",
    "consteval",
    "constexpr",
    "constinit",
    "const_cast",
    "co_await",
    "co_return",
    "co_yield",
    "decltype",
    "dynamic_cast",
    "explicit",
    "export",
    "friend",
    "mutable",
    "noexcept",
    "not",
    "not_eq",
    "or",
    "or_eq",
    "reinterpret_cast",
    "requires",
    "static_assert",
    "static_cast",
    "thread_local",
    "typeid",
    "wchar_t",
    "xor",
    "xor_eq",
    "typeof",
    "typeof_unqual",
    "NULL",
    "offsetof",
    "max_align_t",
    "ptrdiff_t",
    "size_t",
    "nullptr_t",
    "intptr_t",
    "uintptr_t",
    "intmax_t",
    "uintmax_t",
    "rsize_t"
  ]);
}

/** Recognize stdint typedef families without blocking unrelated private identifiers ending in `_t`. */
export function xaFfiCStdintNameP(s: unknown): unknown {
  const p = xaFfiInternalSymPrefix(s, ["uint_fast", "int_fast", "uint_least", "int_least", "uint", "int"]);
  return (
    al_truthy(p)
      ? xaFfiStrInP(al_sub(s, al_len(p), al_len(s)), ["8_t", "16_t", "32_t", "64_t"])
      : null
  );
}

/** Reject implementation-reserved names, header typedefs/macros (`ExtBytesRegistry`, `EXT_BYTES_*`), and standard macros. */
export function xaFfiCHeaderReservedP(s: unknown): unknown {
  return (
    (al_at(s, 0n) === 95n)
      ? true
      : (
        al_equal(s, "ExtBytesRegistry")
          ? true
          : al_or(
            xaFfiCKeywordP(s),
            () => al_or(
              xaFfiCStdintNameP(s),
              () => xaFfiInternalSymPrefix(s, [
                "ALIEN_FFI_",
                "ALIEN_EXT_BYTES_",
                "EXT_BYTES_",
                "INT8_",
                "INT16_",
                "INT32_",
                "INT64_",
                "UINT8_",
                "UINT16_",
                "UINT32_",
                "UINT64_",
                "INT_LEAST",
                "UINT_LEAST",
                "INT_FAST",
                "UINT_FAST",
                "INTPTR_",
                "UINTPTR_",
                "INTMAX_",
                "UINTMAX_",
                "PTRDIFF_",
                "SIG_ATOMIC_",
                "SIZE_",
                "RSIZE_",
                "WCHAR_",
                "WINT_"
              ])
            )
          )
      )
  );
}

/** Replace non-C-identifier characters in parameter name `s` with `_` for clean C99/C++ prototypes. */
export function xaFfiSanitizeParamLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    const ch = (al_truthy(xaFfiCIdentContP(c)) ? al_sub(s, i, al_wrap((i + 1n))) : "_");
    return xaFfiSanitizeParamLoop(s, al_wrap((i + 1n)), n, (acc + ch));
  }
}

/** Produce a valid, non-keyword C99/C++ parameter identifier from an Alien parameter name and index. */
export function xaFfiCParamName(raw: unknown, idx: unknown): unknown {
  const s0 = (
    (stringp(raw) && (al_len(raw) > 0n))
      ? xaFfiSanitizeParamLoop(raw, 0n, al_len(raw), "")
      : ("arg" + al_str(idx))
  );
  const s1 = (al_truthy(xaFfiCIdentStartP(al_at(s0, 0n))) ? s0 : ("p_" + s0));
  if (al_truthy(xaFfiCHeaderReservedP(s1))) {
    return ("p_" + s1);
  } else {
    return s1;
  }
}

/** Format a C99 declaration pair (`type` + `name`) without a redundant space after `*`. */
export function xaFfiC99Decl(cty: unknown, name: unknown): unknown {
  const n = al_len(cty);
  if (((n > 0n) && (al_at(cty, al_wrap((n - 1n))) === 42n))) {
    return (cty + name);
  } else {
    return (cty + (" " + name));
  }
}

/** Suffix a colliding C99 parameter candidate with _<k> until unique in seen. */
export function xaFfiC99DedupParamK(cand: unknown, k: unknown, seen: unknown): unknown {
  const nm = (cand + ("_" + al_str(k)));
  if ((!seen.has(nm))) {
    return nm;
  } else {
    return xaFfiC99DedupParamK(cand, al_wrap((k + 1n)), seen);
  }
}

/** Resolve a sanitized C99 parameter name against seen names, appending _<idx> on collision. */
export function xaFfiC99DedupParam(base: unknown, idx: unknown, seen: unknown): unknown {
  if ((!seen.has(base))) {
    return base;
  } else {
    const cand = (base + ("_" + al_str(idx)));
    if ((!seen.has(cand))) {
      return cand;
    } else {
      return xaFfiC99DedupParamK(cand, 1n, seen);
    }
  }
}

/** Map an FFI boundary type (atomic or `c-fn` looked up in `cb-map`) to its C99 type spelling. */
export function xaFfiTypeToC99WithCb(ty: unknown, cbMap: unknown): unknown {
  if (al_truthy(xaFfiCFnTyP(ty))) {
    const key = xaFfiSigTypeKey(xaFfiCFnParams(ty), xaFfiCFnRet(ty));
    if (((!(cbMap === null)) && cbMap.has(key))) {
      return (cbMap.get(key) ?? null);
    } else {
      return "void *";
    }
  } else {
    return xaFfiTypeToC99(ty);
  }
}

/** Collect all callback typedef names recorded in `cb-map` into a set so parameter names never shadow typedefs. */
// local
function xaFfiCbTypedefSetLoop(ks: unknown, cbMap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaFfiCbTypedefSetLoop(tail(ks), cbMap, mapPut(acc, (cbMap.get(head(ks)) ?? null), true));
  }
}

/** Build a lookup set of emitted callback typedef names from `cb-map` (empty map when `cb-map` is nil). */
// local
function xaFfiCbTypedefSet(cbMap: unknown): unknown {
  if ((cbMap === null)) {
    return new Map();
  } else {
    return xaFfiCbTypedefSetLoop(mapKeys(cbMap), cbMap, new Map());
  }
}

/** Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty), resolving `c-fn` via `cb-map`. */
export function xaFfiC99ParamsLoopCb(ps: unknown, idx: unknown, seen: unknown, cbMap: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    if ((idx === 0n)) {
      return "void";
    } else {
      return acc;
    }
  } else {
    const p = head(ps);
    const cbSet = xaFfiCbTypedefSet(cbMap);
    const pnmRaw = xaFfiCParamName(head(p), idx);
    const pnm0 = (cbSet.has(pnmRaw) ? ("p_" + pnmRaw) : pnmRaw);
    const pnm = xaFfiC99DedupParam(pnm0, idx, seen);
    const nseen0 = mapPut(seen, pnm, true);
    const isCb = (al_equal(tail(p), "c-bytes") || al_equal(tail(p), "c-mut-bytes"));
    const lnm0 = (al_truthy(isCb) ? (pnm + "_len") : "");
    const lnm = (
      al_truthy(isCb)
        ? xaFfiC99DedupParam((cbSet.has(lnm0) ? ("p_" + lnm0) : lnm0), idx, nseen0)
        : ""
    );
    const nseen = (al_truthy(isCb) ? mapPut(nseen0, lnm, true) : nseen0);
    const cty = xaFfiTypeToC99WithCb(tail(p), cbMap);
    const decl = (
      al_truthy(isCb)
        ? (xaFfiC99Decl(cty, pnm) + (", " + xaFfiC99Decl("size_t", lnm)))
        : xaFfiC99Decl(cty, pnm)
    );
    const nacc = ((idx === 0n) ? decl : (acc + (", " + decl)));
    return xaFfiC99ParamsLoopCb(tail(ps), al_wrap((idx + 1n)), nseen, cbMap, nacc);
  }
}

/** Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty). */
export function xaFfiC99ParamsLoop(ps: unknown, idx: unknown, seen: unknown, acc: unknown): unknown {
  return xaFfiC99ParamsLoopCb(ps, idx, seen, null, acc);
}

/** Generate a numbered callback typedef identifier, leaving user-exported names available unchanged. */
export function xaFfiNextCbTypedef(pfx: unknown, idx: unknown, exports: unknown): unknown {
  const nm = (pfx + ("cb_" + (al_str(idx) + "_t")));
  if (exports.has(nm)) {
    return xaFfiNextCbTypedef(pfx, al_wrap((idx + 1n)), exports);
  } else {
    return cons(nm, al_wrap((idx + 1n)));
  }
}

/** Collect structurally deduplicated C99 callback `typedef`s from one parameter list into `(cb-map idx lines-rev)`. */
export function xaFfiCollectCbTypedefsParams(ps: unknown, pfx: unknown, cbMap: unknown, idx: unknown, linesRev: unknown, exports: unknown): unknown {
  if ((ps === null)) {
    return [cbMap, idx, linesRev];
  } else {
    const ty = tail(head(ps));
    if (al_truthy(xaFfiCFnTyP(ty))) {
      const cps = xaFfiCFnParams(ty);
      const crty = xaFfiCFnRet(ty);
      const key = xaFfiSigTypeKey(cps, crty);
      if (cbMap.has(key)) {
        return xaFfiCollectCbTypedefsParams(tail(ps), pfx, cbMap, idx, linesRev, exports);
      } else {
        const td = xaFfiNextCbTypedef(pfx, idx, exports);
        const tdName = head(td);
        const cbMap1 = mapPut(cbMap, key, tdName);
        const retC = xaFfiTypeToC99(crty);
        const psC = xaFfiC99ParamsLoopCb(cps, 0n, new Map(), cbMap1, "");
        const sep = (((al_len(retC) > 0n) && (al_at(retC, al_wrap((al_len(retC) - 1n))) === 42n)) ? "" : " ");
        const line = ("typedef " + (retC + (sep + ("(*" + (tdName + (")(" + (psC + ");\n")))))));
        return xaFfiCollectCbTypedefsParams(tail(ps), pfx, cbMap1, tail(td), cons(line, linesRev), exports);
      }
    } else {
      return xaFfiCollectCbTypedefsParams(tail(ps), pfx, cbMap, idx, linesRev, exports);
    }
  }
}

/** Collect structurally deduplicated C99 callback `typedef`s across a list of `extern-c` or `export-c` declarations. */
export function xaFfiCollectCbTypedefsDecls(decls: unknown, pfx: unknown, cbMap: unknown, idx: unknown, linesRev: unknown, exports: unknown): unknown {
  if ((decls === null)) {
    return [cbMap, idx, linesRev];
  } else {
    const d = head(decls);
    const ps = nth(3n, d);
    const res = xaFfiCollectCbTypedefsParams(ps, pfx, cbMap, idx, linesRev, exports);
    return xaFfiCollectCbTypedefsDecls(tail(decls), pfx, nth(0n, res), nth(1n, res), nth(2n, res), exports);
  }
}

/**
 * Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for callback typedefs and
 * annotating non-zero `:on-error` sentinels with `<pfx>alien_last_error()`.
 */
export function xaFfiEmitExportsLoopCbPfx(exps: unknown, cbMap: unknown, pfx: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return acc;
  } else {
    const d = head(exps);
    const csym = xaFfiExpCSym(d);
    const ps = xaFfiExpParams(d);
    const rty = xaFfiExpRet(d);
    const onErr = xaFfiExpOnError(d);
    const retC = xaFfiTypeToC99(rty);
    const psC = xaFfiC99ParamsLoopCb(ps, 0n, new Map(), cbMap, "");
    const note = (
      al_equal(onErr, 0n)
        ? ""
        : (" /* returns " + (al_str(onErr) + (" on runtime/lifecycle error; inspect " + (pfx + "alien_last_error() */"))))
    );
    const line = (xaFfiC99Decl(retC, csym) + ("(" + (psC + (");" + (note + "\n")))));
    return xaFfiEmitExportsLoopCbPfx(tail(exps), cbMap, pfx, (acc + line));
  }
}

/** Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for any callback typedefs. */
export function xaFfiEmitExportsLoopCb(exps: unknown, cbMap: unknown, acc: unknown): unknown {
  return xaFfiEmitExportsLoopCbPfx(exps, cbMap, "", acc);
}

/** Format all `(export-c ...)` entries into C99 function prototype lines. */
export function xaFfiEmitExportsLoop(exps: unknown, acc: unknown): unknown {
  return xaFfiEmitExportsLoopCb(exps, null, acc);
}

/** Concatenate a list of strings in order into a single string. */
export function xaFfiJoinStrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaFfiJoinStrs(tail(xs), (acc + head(xs)));
  }
}

/** Record public C export names and reject names that cannot be spelled unchanged in a portable header. */
export function xaFfiHeaderExportNames(exports: unknown, seen: unknown): unknown {
  if ((exports === null)) {
    return seen;
  } else {
    const nm = xaFfiExpCSym(head(exports));
    if (al_truthy(xaFfiCHeaderReservedP(nm))) {
      throw new Error(("FFI error: cannot emit header for reserved C/C++ export name: " + nm));
    } else {
      return xaFfiHeaderExportNames(tail(exports), mapPut(seen, nm, true));
    }
  }
}

/** Hex-encode ASCII prefix bytes so case-distinct prefixes (e.g. `db_` vs `DB_`) get collision-free header guards. */
// local
function xaFfiHexNibble(n: unknown): unknown {
  return al_sub("0123456789ABCDEF", n, al_wrap((n + 1n)));
}

/** Tail-recursively hex-encode `s` from index `i` to `n`. */
// local
function xaFfiHexEncodeLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaFfiJoinStrs(reverse(acc), "");
  } else {
    const b = al_at(s, i);
    const hi = xaFfiHexNibble(((b >> 4n) & 15n));
    const lo = xaFfiHexNibble((b & 15n));
    return xaFfiHexEncodeLoop(s, al_wrap((i + 1n)), n, cons((hi + lo), acc));
  }
}

/** Emit the shared versioned ExtBytesRegistry v1 typedef and constants wrapped in ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED. */
// local
function xaFfiEmitEbRegistryBlock(): unknown {
  return xaFfiJoinStrs([
    "#ifndef ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED\n",
    "#define ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED 1\n",
    "#define EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
    "#define ALIEN_EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
    "#define EXT_BYTES_REGISTRY_ABI_V1 1U\n",
    "#define EXT_BYTES_UNMAP_NONE 0U\n",
    "#define EXT_BYTES_UNMAP_MUNMAP 1U\n",
    "#define EXT_BYTES_REVOKE_RETRYABLE 0U\n",
    "#define EXT_BYTES_REVOKE_QUARANTINE 1U\n",
    "#define EXT_BYTES_OK 0\n",
    "#define EXT_BYTES_ERR_INVAL (-1)\n",
    "#define EXT_BYTES_ERR_BUSY (-2)\n",
    "#define EXT_BYTES_ERR_NOMEM (-3)\n",
    "#define EXT_BYTES_ERR_VA_CAP (-4)\n",
    "#define EXT_BYTES_ERR_RANGE (-5)\n",
    "#define EXT_BYTES_ERR_ALIGN (-6)\n",
    "#define EXT_BYTES_ERR_OVERLAP (-7)\n",
    "#define EXT_BYTES_ERR_OWNER_EXHAUSTED (-8)\n",
    "#define EXT_BYTES_ERR_GEN_EXHAUSTED (-9)\n",
    "#define EXT_BYTES_ERR_ACTIVE_FRAME (-10)\n",
    "#define EXT_BYTES_ERR_PINNED (-11)\n",
    "#define EXT_BYTES_ERR_INVALID_SLOT (-12)\n",
    "#define EXT_BYTES_ERR_UNMAP_FAILED (-13)\n",
    "#define EXT_BYTES_ERR_TABLE_FULL (-14)\n",
    "typedef struct ExtBytesRegistry {\n",
    "    uint64_t magic;\n",
    "    uint32_t abi_version;\n",
    "    uint32_t reg_size;\n",
    "    uint64_t va_lock;\n",
    "    uint64_t next_owner_id;\n",
    "    uint64_t next_gen;\n",
    "    uint64_t va_cap;\n",
    "    uint64_t va_reserved;\n",
    "    uint64_t r_ptr;\n",
    "    uint64_t r_len;\n",
    "    uint64_t r_cap;\n",
    "    uint64_t next_res_id;\n",
    "    uint64_t f_ptr;\n",
    "    uint64_t f_len;\n",
    "    uint64_t f_cap;\n",
    "    uint64_t reserved0;\n",
    "    uint64_t reserved1;\n",
    "} ExtBytesRegistry;\n",
    "#endif /* ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED */\n\n"
  ], "");
}

/** Target-aware C99/C++-compatible header emitter with explicit ext-bytes lifecycle toggle `has-eb`. */
export function xaFfiEmitHeaderForTgtOpts(exports: unknown, externs: unknown, libPfx: unknown, tgtDesc: unknown, hasEb: unknown): unknown {
  const pfx = ((libPfx === null) ? "" : libPfx);
  if ((xaFfiLibPrefixValidP(pfx) === null)) {
    throw new Error(("FFI error: invalid --lib-prefix identifier: " + al_str(pfx)));
  } else {
    const guard = (
      (al_len(pfx) > 0n)
        ? ("ALIEN_FFI_HDR_" + (xaFfiHexEncodeLoop(pfx, 0n, al_len(pfx), null) + "_H"))
        : "ALIEN_FFI_EXPORTS_H"
    );
    const exportNames = xaFfiHeaderExportNames(exports, new Map());
    const cbR1 = xaFfiCollectCbTypedefsDecls(externs, pfx, new Map(), 0n, null, exportNames);
    const cbR2 = xaFfiCollectCbTypedefsDecls(exports, pfx, nth(0n, cbR1), nth(1n, cbR1), nth(2n, cbR1), exportNames);
    const cbMap = nth(0n, cbR2);
    const cbLines = reverse(nth(2n, cbR2));
    const cbSec = (
      (cbLines === null)
        ? ""
        : ("/* Callback function-pointer typedefs */\n" + (xaFfiJoinStrs(cbLines, "") + "\n"))
    );
    const hdr = xaFfiJoinStrs([
      "/* Auto-generated by Alien (--emit-header). Do not edit by hand.\n",
      " *\n",
      " * Safety and ABI Contract (v1):\n",
      " * - c-str is param-only in v1 (disallowed as return values).\n",
      " * - ",
      pfx,
      "alien_last_error() returns a thread-local NUL-terminated UTF-8\n",
      " *   error string (or NULL) valid until the next Alien call or thread\n",
      " *   detach on the same thread.\n",
      " * - Throwing C++ exceptions, calling longjmp(), or POSIX thread\n",
      " *   cancellation across active Alien frames is Undefined Behavior.\n",
      " * - The host must quiesce all concurrent calls into this library and\n",
      " *   detach or join all worker threads before calling\n",
      " *   ",
      pfx,
      "alien_lib_shutdown() or dlclose().\n",
      " */\n#ifndef ",
      guard,
      "\n#define ",
      guard,
      "\n\n"
    ], "");
    const incs = ("#include <stdint.h>\n#include <stddef.h>\n#include <stdbool.h>\n\n" + "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n");
    const ebReg = (al_truthy(hasEb) ? xaFfiEmitEbRegistryBlock() : "");
    const ebLife = (
      al_truthy(hasEb)
        ? xaFfiJoinStrs([
          "/* Runtime Request R2 ext-bytes host mapping lifecycle exports */\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_registry_init(ExtBytesRegistry *reg, size_t reg_size, uint32_t abi_version);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_bind_registry(ExtBytesRegistry *reg);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_disable_host_reg(void);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_set_va_cap(uint64_t cap_bytes);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_va_reserve(uint64_t byte_len, uint64_t *out_res_id);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_va_release(uint64_t res_id);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_va_quarantine_raw(uint64_t res_id, uint64_t foot_lo, uint64_t foot_hi);\n",
          "int64_t ",
          pfx,
          "alien_ext_bytes_register(const void *base, size_t len, uint64_t owner_tag, uint32_t unmap_mode, uint64_t res_id);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_pin(int64_t slot_tok);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_unpin(int64_t slot_tok);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_revoke(int64_t slot_tok);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_force_revoke_tag(uint64_t owner_tag, uint32_t flags);\n",
          "int32_t ",
          pfx,
          "alien_ext_bytes_force_revoke_thread(uint32_t flags);\n\n"
        ], "")
        : "\n"
    );
    const life = xaFfiJoinStrs([
      "/* Alien library lifecycle and error-reporting exports */\n",
      "uint32_t ",
      pfx,
      "alien_abi_version(void);\n",
      "int32_t ",
      pfx,
      "alien_lib_init(void);\n",
      "int32_t ",
      pfx,
      "alien_lib_thread_detach(void);\n",
      "int32_t ",
      pfx,
      "alien_lib_shutdown(void);\n",
      "const char *",
      pfx,
      "alien_last_error(void);\n",
      ebLife
    ], "");
    const body = (
      (exports === null)
        ? ""
        : ("/* User-exported Alien functions (export-c) */\n" + (xaFfiEmitExportsLoopCbPfx(exports, cbMap, pfx, "") + "\n"))
    );
    const ftr = ("#ifdef __cplusplus\n}\n#endif\n\n#endif /* " + (guard + " */\n"));
    return xaFfiJoinStrs([hdr, incs, ebReg, cbSec, life, body, ftr], "");
  }
}

/** Target-aware C99/C++-compatible header emitter: omits the 13 POSIX R2 host-mapping exports on Win64 and Wasm32. */
export function xaFfiEmitHeaderForTgt(exports: unknown, externs: unknown, libPfx: unknown, tgtDesc: unknown): unknown {
  return xaFfiEmitHeaderForTgtOpts(exports, externs, libPfx, tgtDesc, xaFfiTgtHasEbHostP(tgtDesc));
}

/** Emit a deterministic, C99/C++-compatible header with deduplicated callback typedefs, lifecycle exports, and user exports. */
export function xaFfiEmitHeaderExt(exports: unknown, externs: unknown, libPfx: unknown): unknown {
  return xaFfiEmitHeaderForTgt(exports, externs, libPfx, null);
}

/** Emit a deterministic, C99/C++-compatible header declaring the 5 lifecycle exports and every `(export-c ...)` entry. */
export function xaFfiEmitHeader(exports: unknown, libPfx: unknown): unknown {
  return xaFfiEmitHeaderExt(exports, null, libPfx);
}

/** Report whether an FFI type AST represents a structured `(c-fn ...)` callback type. */
export function xaFfiCFnTyP(fty: unknown): unknown {
  return (pairp(fty) && al_equal(head(fty), sym("c-fn")));
}

/** Extract the FFI type from a parameter entry of the form `(name . ty)`, `(name ty)`, or bare `ty`. */
export function xaFfiParamTyOf(p: unknown): unknown {
  if (al_truthy(xaFfiCFnTyP(p))) {
    return p;
  } else if (stringp(p)) {
    return p;
  } else if (pairp(p)) {
    const d = tail(p);
    const ty = ((pairp(d) && (tail(d) === null) && (xaFfiCFnTyP(d) === null)) ? head(d) : d);
    if (symbolp(ty)) {
      return al_str(ty);
    } else {
      return ty;
    }
  } else {
    return al_str(p);
  }
}

/** Return the natural C ABI scalar byte size for an FFI boundary type (`bool`=1, `i32`/`u32`/`f32`=4, 64-bit/ptr/`c-fn`=8). */
export function xaFfiTypeSize(ty: unknown): unknown {
  if (al_truthy(xaFfiCFnTyP(ty))) {
    return 8n;
  } else if (al_equal(ty, "bool")) {
    return 1n;
  } else if ((al_equal(ty, "i32") || al_equal(ty, "u32") || al_equal(ty, "f32"))) {
    return 4n;
  } else {
    return 8n;
  }
}

/** Round non-negative byte offset `off` up to the next multiple of power-of-two `align`. */
export function xaFfiAlignUp(off: unknown, align: unknown): unknown {
  if ((align <= 1n)) {
    return off;
  } else {
    const rem = (off & al_wrap((align - 1n)));
    if ((rem === 0n)) {
      return off;
    } else {
      return al_wrap((off + al_wrap((align - rem))));
    }
  }
}

/** Classify Win64 x86-64 arguments: single positional slot 0..3 in regs, 4..15 at `[rsp + 32 + (slot - 4)*8]` (`c-bytes` takes 2 slots). */
export function xaFfiClassifyWin64At(ps: unknown, idx: unknown, pos: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const ty = xaFfiParamTyOf(head(ps));
    const sz = xaFfiTypeSize(ty);
    if ((al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes"))) {
      const pCls = ((pos < 4n) ? "gpr" : "stack");
      const pSlot = ((pos < 4n) ? pos : al_wrap((32n + al_wrap((al_wrap((pos - 4n)) * 8n)))));
      const p1 = al_wrap((pos + 1n));
      const lCls = ((p1 < 4n) ? "gpr" : "stack");
      const lSlot = ((p1 < 4n) ? p1 : al_wrap((32n + al_wrap((al_wrap((p1 - 4n)) * 8n)))));
      return xaFfiClassifyWin64At(tail(ps), al_wrap((idx + 1n)), al_wrap((pos + 2n)), cons([idx, "cbytes", cons(pCls, pSlot), cons(lCls, lSlot)], acc));
    } else {
      const cls = ((pos < 4n) ? (al_truthy(xaFfiTypeIsFprP(ty)) ? "fpr" : "gpr") : "stack");
      const slot = ((pos < 4n) ? pos : al_wrap((32n + al_wrap((al_wrap((pos - 4n)) * 8n)))));
      return xaFfiClassifyWin64At(tail(ps), al_wrap((idx + 1n)), al_wrap((pos + 1n)), cons([idx, cls, slot, sz], acc));
    }
  }
}

/** Wrapper for Win64 argument classification starting at positional slot `idx`. */
export function xaFfiClassifyWin64Loop(ps: unknown, idx: unknown, acc: unknown): unknown {
  return xaFfiClassifyWin64At(ps, idx, idx, acc);
}

/** Classify independent-counter 8-byte-stack ABI arguments (SysV x86-64 with max-gpr=6; Linux AAPCS64 with max-gpr=8). */
export function xaFfiClassifyIndep8Loop(ps: unknown, idx: unknown, gpr: unknown, fpr: unknown, stkOff: unknown, maxGpr: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const ty = xaFfiParamTyOf(head(ps));
    const sz = xaFfiTypeSize(ty);
    const isFpr = xaFfiTypeIsFprP(ty);
    if ((al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes"))) {
      const pCls = ((gpr < maxGpr) ? "gpr" : "stack");
      const pSlot = ((gpr < maxGpr) ? gpr : stkOff);
      const g1 = ((gpr < maxGpr) ? al_wrap((gpr + 1n)) : gpr);
      const s1 = ((gpr < maxGpr) ? stkOff : al_wrap((stkOff + 8n)));
      const lCls = ((g1 < maxGpr) ? "gpr" : "stack");
      const lSlot = ((g1 < maxGpr) ? g1 : s1);
      const g2 = ((g1 < maxGpr) ? al_wrap((g1 + 1n)) : g1);
      const s2 = ((g1 < maxGpr) ? s1 : al_wrap((s1 + 8n)));
      return xaFfiClassifyIndep8Loop(tail(ps), al_wrap((idx + 1n)), g2, fpr, s2, maxGpr, cons([idx, "cbytes", cons(pCls, pSlot), cons(lCls, lSlot)], acc));
    } else if ((al_truthy(isFpr) && (fpr < 8n))) {
      return xaFfiClassifyIndep8Loop(tail(ps), al_wrap((idx + 1n)), gpr, al_wrap((fpr + 1n)), stkOff, maxGpr, cons([idx, "fpr", fpr, sz], acc));
    } else if (((isFpr === null) && (gpr < maxGpr))) {
      return xaFfiClassifyIndep8Loop(tail(ps), al_wrap((idx + 1n)), al_wrap((gpr + 1n)), fpr, stkOff, maxGpr, cons([idx, "gpr", gpr, sz], acc));
    } else {
      return xaFfiClassifyIndep8Loop(tail(ps), al_wrap((idx + 1n)), gpr, fpr, al_wrap((stkOff + 8n)), maxGpr, cons([idx, "stack", stkOff, sz], acc));
    }
  }
}

/** Classify Apple arm64 (AAPCS64-Darwin) arguments: packed naturally-aligned fixed stack args, 8-byte variadic stack slots. */
export function xaFfiClassifyAppleA64Loop(ps: unknown, idx: unknown, gpr: unknown, fpr: unknown, stkOff: unknown, nfixed: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const ty = xaFfiParamTyOf(head(ps));
    const sz = xaFfiTypeSize(ty);
    const isFpr = xaFfiTypeIsFprP(ty);
    const isVar = (al_bool((nfixed > 0n)) && al_bool((idx >= nfixed)));
    if ((al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes"))) {
      const pCls = ((gpr < 8n) ? "gpr" : "stack");
      const pOff = ((gpr < 8n) ? gpr : xaFfiAlignUp(stkOff, 8n));
      const g1 = ((gpr < 8n) ? al_wrap((gpr + 1n)) : gpr);
      const s1 = ((gpr < 8n) ? stkOff : al_wrap((pOff + 8n)));
      const lCls = ((g1 < 8n) ? "gpr" : "stack");
      const lOff = ((g1 < 8n) ? g1 : xaFfiAlignUp(s1, 8n));
      const g2 = ((g1 < 8n) ? al_wrap((g1 + 1n)) : g1);
      const s2 = ((g1 < 8n) ? s1 : al_wrap((lOff + 8n)));
      return xaFfiClassifyAppleA64Loop(tail(ps), al_wrap((idx + 1n)), g2, fpr, s2, nfixed, cons([idx, "cbytes", cons(pCls, pOff), cons(lCls, lOff)], acc));
    } else if (al_truthy(isVar)) {
      const off = xaFfiAlignUp(stkOff, 8n);
      return xaFfiClassifyAppleA64Loop(tail(ps), al_wrap((idx + 1n)), gpr, fpr, al_wrap((off + 8n)), nfixed, cons([idx, "stack", off, 8n], acc));
    } else if ((al_truthy(isFpr) && (fpr < 8n))) {
      return xaFfiClassifyAppleA64Loop(tail(ps), al_wrap((idx + 1n)), gpr, al_wrap((fpr + 1n)), stkOff, nfixed, cons([idx, "fpr", fpr, sz], acc));
    } else if (((isFpr === null) && (gpr < 8n))) {
      return xaFfiClassifyAppleA64Loop(tail(ps), al_wrap((idx + 1n)), al_wrap((gpr + 1n)), fpr, stkOff, nfixed, cons([idx, "gpr", gpr, sz], acc));
    } else {
      const off = xaFfiAlignUp(stkOff, sz);
      return xaFfiClassifyAppleA64Loop(tail(ps), al_wrap((idx + 1n)), gpr, fpr, al_wrap((off + sz)), nfixed, cons([idx, "stack", off, sz], acc));
    }
  }
}

/** Classify FFI parameter list into `(list param-index class slot size)` entries for target descriptor `td` and `nfixed`. */
export function xaFfiClassifyArgs(params: unknown, td: unknown, nfixed: unknown): unknown {
  const nf = ((numberp(nfixed) && (nfixed > 0n)) ? nfixed : 0n);
  if (al_truthy(xaTgtWin64AbiP(td))) {
    return xaFfiClassifyWin64Loop(params, 0n, null);
  } else if (al_truthy(xaTgtX64P(td))) {
    return xaFfiClassifyIndep8Loop(params, 0n, 0n, 0n, 0n, 6n, null);
  } else if ((al_truthy(xaTgtA64P(td)) && al_truthy(xaTgtAppleP(td)))) {
    return xaFfiClassifyAppleA64Loop(params, 0n, 0n, 0n, 0n, nf, null);
  } else {
    return xaFfiClassifyIndep8Loop(params, 0n, 0n, 0n, 0n, 8n, null);
  }
}

/** Clang's modulemap lexer retains escapes in header names; reject ambiguous path bytes rather than changing the lookup path. */
export function xaFfiModulemapPathSafeP(path: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(path, i);
    return (
      (c >= 32n)
        ? (
          (!(c === 127n))
            ? (
              (!(c === 34n))
                ? ((!(c === 92n)) ? xaFfiModulemapPathSafeP(path, al_wrap((i + 1n)), n) : null)
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Return true when `mod-name` is a valid C identifier and not a reserved Clang/Swift modulemap directive keyword. */
export function xaFfiModulemapNameValidP(modName: unknown): unknown {
  return (
    al_truthy(xaFfiCIdentP(modName))
      ? al_bool((!(al_truthy(xaFfiStrInP(modName, [
        "module",
        "explicit",
        "framework",
        "extern",
        "export",
        "export_as",
        "use",
        "requires",
        "header",
        "umbrella",
        "textual",
        "private",
        "exclude",
        "link",
        "config_macros",
        "conflict"
      ])))))
      : null
  );
}

/** Emit a validated Clang/Swift `module.modulemap` referencing `hdr-file` for module `mod-name`. */
export function xaFfiEmitModulemap(modName: unknown, hdrFile: unknown): unknown {
  if ((!al_truthy(xaFfiModulemapNameValidP(modName)))) {
    throw new Error(("FFI error: invalid modulemap module name: " + al_str(modName)));
  } else if (((stringp(hdrFile) === null) || (al_len(hdrFile) === 0n))) {
    throw new Error("FFI error: modulemap header path must be a non-empty string");
  } else if ((!(al_truthy(xaFfiModulemapPathSafeP(hdrFile, 0n, al_len(hdrFile)))))) {
    throw new Error("FFI error: modulemap header path cannot contain quotes, backslashes, or control bytes");
  } else {
    return ("module " + (modName + (" {\n  header \"" + (hdrFile + "\"\n  export *\n}\n"))));
  }
}

/** Collect static `ffi-callback` descriptors `(list cb-label alien-fn-name ((name ty) ...) ret-ty)` recorded in `cmod`. */
export function xaFfiCollectCallbacks(cmod: unknown): unknown {
  return xaFfiCbDescsFrozen(head(xaFfiCollectCallbacksFull(cmod)), null);
}

/** Map a whitelisted read-only string runtime builtin to its `no-tc` borrowed-descriptor-aware helper, or nil. */
export function xaFfiCstrRtMap(nm: unknown): unknown {
  if (al_equal(nm, "rt_b_string_find")) {
    return "rt_lib_cstr_find";
  } else if (al_equal(nm, "rt_b_bytes_find_byte")) {
    return "rt_lib_cstr_find_byte";
  } else if (al_equal(nm, "rt_b_bytes_find_byte_in")) {
    return "rt_lib_cstr_find_byte_in";
  } else if (al_equal(nm, "rt_b_string_eq_at")) {
    return "rt_lib_cstr_eq_at";
  } else if (al_equal(nm, "rt_b_bytes_skip_ws")) {
    return "rt_lib_cstr_skip_ws";
  } else if (al_equal(nm, "rt_b_bytes_find_json_special")) {
    return "rt_lib_cstr_find_json_special";
  } else if (al_equal(nm, "rt_b_bytes_find_html_special")) {
    return "rt_lib_cstr_find_html_special";
  } else {
    return null;
  }
}

/** Report whether a whitelisted `rt_b_*` string builtin always returns a tagged fixnum (not a boolean). */
export function xaFfiCstrRtFixP(nm: unknown): unknown {
  return xaBeX64LeafInP(
    nm,
    [
      "rt_b_string_find",
      "rt_b_bytes_find_byte",
      "rt_b_bytes_find_byte_in",
      "rt_b_bytes_skip_ws",
      "rt_b_bytes_find_json_special",
      "rt_b_bytes_find_html_special"
    ]
  );
}

/** Report whether runtime routine `nm` is a cold trap or arithmetic overflow fallback safe to convert into leaf bailout. */
export function xaFfiCstrRtBailP(nm: unknown): unknown {
  return (
    stringp(nm)
      ? al_or(
        ((al_len(nm) >= 7n) ? stringEqAt(nm, 0n, "rt_err_") : null),
        () => al_or(
          ((al_len(nm) >= 11n) ? stringEqAt(nm, 0n, "rt_w1d_err_") : null),
          () => xaBeX64LeafInP(
            nm,
            [
              "rt_prim_oob",
              "rt_prim_oob_val",
              "rt_div_zero",
              "rt_b_error",
              "rt_sb_stack_err",
              "rt_b_char_code_at",
              "rt_b_string_length",
              "rt_add2",
              "rt_sub2",
              "rt_mul2",
              "rt_div2",
              "rt_mod2",
              "rt_b_lt",
              "rt_b_le",
              "rt_b_gt",
              "rt_b_ge",
              "rt_b_num_eq"
            ]
          )
        )
      )
      : null
  );
}

/** Report whether an AIR-L fact list carries `(kind string)`. */
// local
function xaFfiCstrFactsStrP(facts: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else if ((pairp(head(facts)) &&
    al_equal(al_str(head(head(facts))), "kind") &&
    pairp(tail(head(facts))) &&
    al_equal(al_str(nth(1n, head(facts))), "string"))) {
    return true;
  } else {
    return xaFfiCstrFactsStrP(tail(facts));
  }
}

/** Extract SSA variable name from operand `o`, or nil. */
// local
function xaFfiCstrOpVar(o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("var")))) {
    return nth(1n, o);
  } else {
    return null;
  }
}

/** Extract integer immediate value from operand `o`, or nil. */
// local
function xaFfiCstrOpImmi(o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1n, o)))) {
    return nth(1n, o);
  } else {
    return null;
  }
}

/** Extract symbol string from an `imm-sym` operand, or nil. */
// local
function xaFfiCstrOpSym(o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-sym")))) {
    return al_str(nth(1n, o));
  } else {
    return null;
  }
}

/** Report whether an AIR-L opcode is an allowed pure scalar instruction for `c-str` leaf closures. */
// local
function xaFfiCstrAirOpOkP(op: unknown): unknown {
  return al_or(
    xaBeX64LeafAirOpOkP(op),
    () => xaBeX64LeafInP(op, ["l.add.ovf", "l.sub.ovf", "l.mul.ovf"])
  );
}

/** Classify a string `l.load` / `l.loadx` instruction: returns `(cons kind base-op)` or nil if disallowed. */
// local
function xaFfiCstrLoadCheck(op: unknown, args: unknown): unknown {
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const mty = (al_truthy(hasTy) ? al_str(xaAirVOpArg1(head(args))) : "");
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  const nrem = xaListLen(rem);
  if (((al_equal(op, "l.load") || al_equal(op, "l.load.zext")) && (nrem === 2n))) {
    const b = nth(0n, rem);
    const d = xaFfiCstrOpImmi(nth(1n, rem));
    if ((al_equal(op, "l.load") &&
      al_equal(mty, "i64") &&
      al_equal(d, 6n) &&
      (!(xaFfiCstrOpVar(b) === null)))) {
      return cons(sym("len"), b);
    } else if ((al_equal(mty, "i8") && numberp(d) && (d >= 14n) && (!(xaFfiCstrOpVar(b) === null)))) {
      return cons(sym("byte"), b);
    } else {
      return null;
    }
  } else if (((al_equal(op, "l.loadx") || al_equal(op, "l.loadx.zext")) && (nrem === 4n))) {
    const b = nth(0n, rem);
    const sc = xaFfiCstrOpImmi(nth(2n, rem));
    const d = xaFfiCstrOpImmi(nth(3n, rem));
    if ((al_equal(mty, "i8") &&
      al_equal(sc, 1n) &&
      numberp(d) &&
      (d >= 14n) &&
      (!(xaFfiCstrOpVar(b) === null)))) {
      return cons(sym("bytex"), b);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Record fixnum, string, and borrowed-propagation rules for one pure instruction onto `st`.
 * `st` is `(defs fix-rules str-rules bs-rules lit-p load-bases ucalls has-bail)`.
 */
// local
function xaFfiCstrAddInstRules(op: unknown, args: unknown, facts: unknown, d0: unknown, fnLblMap: unknown, idx: unknown, st: unknown): unknown {
  const defs = nth(0n, st);
  const fr = nth(1n, st);
  const sr = nth(2n, st);
  const br = nth(3n, st);
  const lit = nth(4n, st);
  const lbs = nth(5n, st);
  const ucs = nth(6n, st);
  const hb = nth(7n, st);
  const a0 = (pairp(args) ? head(args) : null);
  if (al_equal(op, "h.const")) {
    if ((pairp(a0) &&
      (al_eq(head(a0), sym("imm-i")) ||
        al_eq(head(a0), sym("imm-nil")) ||
        al_eq(head(a0), sym("imm-t"))))) {
      return [defs, xaBeX64LeafInstRule(op, args, d0, fr), sr, br, lit, lbs, ucs, hb];
    } else if ((pairp(a0) &&
      al_eq(head(a0), sym("imm-data")) &&
      al_truthy(xaFfiCstrFactsStrP(facts)) &&
      (!(d0 === null)))) {
      return [defs, fr, cons(cons(d0, null), sr), br, true, lbs, ucs, hb];
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaFfiCstrAirOpOkP(op))) {
    const fr1 = xaBeX64LeafInstRule(op, args, d0, fr);
    const sr1 = ((d0 === null) ? sr : ((al_equal(op, "h.refine") && pairp(a0)) ? cons(cons(d0, [a0]), sr) : ((al_equal(op, "l.select") && (xaListLen(args) === 3n)) ? cons(cons(d0, tail(args)), sr) : sr)));
    const br1 = ((d0 === null) ? br : ((al_equal(op, "h.refine") && pairp(a0)) ? cons(cons(d0, [a0]), br) : ((al_equal(op, "l.select") && (xaListLen(args) === 3n)) ? cons(cons(d0, tail(args)), br) : br)));
    return [defs, fr1, sr1, br1, lit, lbs, ucs, hb];
  } else if ((al_equal(op, "l.load") ||
    al_equal(op, "l.load.zext") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.loadx.zext"))) {
    const lc = xaFfiCstrLoadCheck(op, args);
    if ((lc === null)) {
      return sym("fail");
    } else {
      return [defs, fr, sr, br, lit, cons(tail(lc), lbs), ucs, hb];
    }
  } else if (al_equal(op, "call.rt")) {
    const rt = xaFfiCstrOpSym(a0);
    if ((rt === null)) {
      return sym("fail");
    } else if ((!(xaFfiCstrRtMap(rt) === null))) {
      const fr1 = (((!(d0 === null)) && al_truthy(xaFfiCstrRtFixP(rt))) ? cons(cons(d0, null), fr) : fr);
      return [defs, fr1, sr, br, lit, lbs, ucs, hb];
    } else if (al_truthy(xaFfiCstrRtBailP(rt))) {
      return [defs, fr, sr, br, lit, lbs, ucs, true];
    } else {
      return sym("fail");
    }
  } else if (al_equal(op, "call")) {
    const cnm = xaFfiCstrOpSym(a0);
    const clbl = ((cnm === null) ? null : xaObjResolveFnLbl(cnm, fnLblMap));
    const hit = ((clbl === null) ? null : (idx.get(clbl) ?? null));
    const cargs = (pairp(args) ? tail(args) : null);
    if (((hit === null) || (!(xaListLen(cargs) === xaListLen(xaAirFnParams(head(hit))))))) {
      return sym("fail");
    } else {
      const fr1 = ((d0 === null) ? fr : cons(cons(d0, [[sym("fn-ret"), clbl]]), fr));
      return [defs, fr1, sr, br, lit, lbs, cons([clbl, cargs, d0, null], ucs), hb];
    }
  } else {
    return sym("fail");
  }
}

/** Scan instructions `i..n-1` of one AIR-L block, returning updated block state or `'fail`. */
// local
function xaFfiCstrScanInsts(insts: unknown, i: unknown, n: unknown, fnLblMap: unknown, idx: unknown, st: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(ins);
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const facts = xaAirInstFacts(ins);
    const ndefs = xaBeX64LeafAddDefs(dsts, nth(0n, st));
    if (al_eq(ndefs, sym("fail"))) {
      return sym("fail");
    } else {
      const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
      const st1 = [ndefs, nth(1n, st), nth(2n, st), nth(3n, st), nth(4n, st), nth(5n, st), nth(6n, st), nth(7n, st)];
      const st2 = xaFfiCstrAddInstRules(op, args, facts, d0, fnLblMap, idx, st1);
      if (al_eq(st2, sym("fail"))) {
        return sym("fail");
      } else {
        return xaFfiCstrScanInsts(insts, al_wrap((i + 1n)), n, fnLblMap, idx, st2);
      }
    }
  }
}

/**
 * Scan all blocks of an AIR-L function into a summary record, omitting outgoing edges from unconditional bailout blocks.
 * `acc` is `(defs fr sr br lit lbs ucalls edges rets bpm pns bail-blks)`.
 */
// local
function xaFfiCstrScanBlks(blks: unknown, b: unknown, nb: unknown, entry: unknown, fnLblMap: unknown, idx: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const bname = xaAirBlkName(blk);
    const bpm0 = nth(9n, acc);
    const dup = (al_bool((b > 0n)) && (al_bool(bpm0.has(bname)) || al_equal(bname, entry)));
    const bps = ((b === 0n) ? null : xaAirBlkParams(blk));
    const bnames = xaBeX64LeafNames(bps, null);
    const defs1 = xaBeX64LeafAddDefs(bps, nth(0n, acc));
    const insts = xaAirBlkInsts(blk);
    const bst = (
      (al_truthy(dup) || al_eq(defs1, sym("fail")))
        ? sym("fail")
        : xaFfiCstrScanInsts(insts, 0n, xaAirVNinsts(insts), fnLblMap, idx, [defs1, nth(1n, acc), nth(2n, acc), nth(3n, acc), nth(4n, acc), null, null, null])
    );
    const tm = xaAirBlkTerm(blk);
    const top = xaAirTermOp(tm);
    const targs = xaAirTermArgs(tm);
    if (al_eq(bst, sym("fail"))) {
      return sym("fail");
    } else {
      const hb = nth(7n, bst);
      const isTrap = (al_equal(top, "trap") || al_equal(top, "unreachable"));
      const isBail = (al_truthy(hb) ? hb : isTrap);
      const bpm = ((b === 0n) ? bpm0 : mapPut(bpm0, bname, bnames));
      const pns = xaRevPrepend(bnames, nth(10n, acc));
      const lbs = (al_truthy(isBail) ? nth(5n, acc) : xaRevPrepend(nth(5n, bst), nth(5n, acc)));
      const ucs = xaRevPrepend(nth(6n, bst), nth(6n, acc));
      const bblks = (al_truthy(isBail) ? mapPut(nth(11n, acc), bname, true) : nth(11n, acc));
      const edges = nth(7n, acc);
      const rets = nth(8n, acc);
      if (((b === 0n) && al_truthy(isBail))) {
        return sym("fail");
      } else if (al_truthy(isBail)) {
        return xaFfiCstrScanBlks(blks, al_wrap((b + 1n)), nb, entry, fnLblMap, idx, [
          nth(0n, bst),
          nth(1n, bst),
          nth(2n, bst),
          nth(3n, bst),
          nth(4n, bst),
          lbs,
          ucs,
          edges,
          rets,
          bpm,
          pns,
          bblks
        ]);
      } else if ((al_equal(top, "ret") && (xaListLen(targs) === 1n))) {
        return xaFfiCstrScanBlks(blks, al_wrap((b + 1n)), nb, entry, fnLblMap, idx, [
          nth(0n, bst),
          nth(1n, bst),
          nth(2n, bst),
          nth(3n, bst),
          nth(4n, bst),
          lbs,
          ucs,
          edges,
          cons(head(targs), rets),
          bpm,
          pns,
          bblks
        ]);
      } else if ((al_equal(top, "jump") &&
        (xaListLen(targs) === 1n) &&
        al_truthy(xaBeX64LeafBrefP(head(targs))) &&
        (!(al_equal(nth(1n, head(targs)), entry))))) {
        return xaFfiCstrScanBlks(blks, al_wrap((b + 1n)), nb, entry, fnLblMap, idx, [
          nth(0n, bst),
          nth(1n, bst),
          nth(2n, bst),
          nth(3n, bst),
          nth(4n, bst),
          lbs,
          ucs,
          cons(cons(nth(1n, head(targs)), nth(2n, head(targs))), edges),
          rets,
          bpm,
          pns,
          bblks
        ]);
      } else if ((al_equal(top, "br") &&
        (xaListLen(targs) === 3n) &&
        al_truthy(xaBeX64LeafBrefP(nth(1n, targs))) &&
        al_truthy(xaBeX64LeafBrefP(nth(2n, targs))) &&
        (!(al_equal(nth(1n, nth(1n, targs)), entry))) &&
        (!(al_equal(nth(1n, nth(2n, targs)), entry))))) {
        return xaFfiCstrScanBlks(blks, al_wrap((b + 1n)), nb, entry, fnLblMap, idx, [
          nth(0n, bst),
          nth(1n, bst),
          nth(2n, bst),
          nth(3n, bst),
          nth(4n, bst),
          lbs,
          ucs,
          cons(
            cons(nth(1n, nth(1n, targs)), nth(2n, nth(1n, targs))),
            cons(cons(nth(1n, nth(2n, targs)), nth(2n, nth(2n, targs))), edges)
          ),
          rets,
          bpm,
          pns,
          bblks
        ]);
      } else if ((al_equal(top, "tailcall.rt") && pairp(targs))) {
        const rt = xaFfiCstrOpSym(head(targs));
        if ((rt === null)) {
          return sym("fail");
        } else if ((!(xaFfiCstrRtMap(rt) === null))) {
          const rets1 = (al_truthy(xaFfiCstrRtFixP(rt)) ? rets : cons([sym("non-fix")], rets));
          return xaFfiCstrScanBlks(blks, al_wrap((b + 1n)), nb, entry, fnLblMap, idx, [
            nth(0n, bst),
            nth(1n, bst),
            nth(2n, bst),
            nth(3n, bst),
            nth(4n, bst),
            lbs,
            ucs,
            edges,
            rets1,
            bpm,
            pns,
            bblks
          ]);
        } else if (al_truthy(xaFfiCstrRtBailP(rt))) {
          if ((b === 0n)) {
            return sym("fail");
          } else {
            return xaFfiCstrScanBlks(blks, al_wrap((b + 1n)), nb, entry, fnLblMap, idx, [
              nth(0n, bst),
              nth(1n, bst),
              nth(2n, bst),
              nth(3n, bst),
              nth(4n, bst),
              nth(5n, acc),
              ucs,
              edges,
              rets,
              bpm,
              pns,
              mapPut(nth(11n, acc), bname, true)
            ]);
          }
        } else {
          return sym("fail");
        }
      } else if ((al_equal(top, "tailcall") && pairp(targs))) {
        const cnm = xaFfiCstrOpSym(head(targs));
        const clbl = ((cnm === null) ? null : xaObjResolveFnLbl(cnm, fnLblMap));
        const hit = ((clbl === null) ? null : (idx.get(clbl) ?? null));
        const cargs = tail(targs);
        if (((hit === null) || (!(xaListLen(cargs) === xaListLen(xaAirFnParams(head(hit))))))) {
          return sym("fail");
        } else {
          return xaFfiCstrScanBlks(blks, al_wrap((b + 1n)), nb, entry, fnLblMap, idx, [
            nth(0n, bst),
            nth(1n, bst),
            nth(2n, bst),
            nth(3n, bst),
            nth(4n, bst),
            lbs,
            cons([clbl, cargs, null, true], ucs),
            edges,
            cons([sym("fn-ret"), clbl], rets),
            bpm,
            pns,
            bblks
          ]);
        }
      } else {
        return sym("fail");
      }
    }
  }
}

/** Seed parameter rules for boolean mask `mask` (`t` adds `(param-name)` to `rules`). */
// local
function xaFfiCstrMaskRules(fps: unknown, mask: unknown, rules: unknown): unknown {
  if (((fps === null) || (mask === null))) {
    return rules;
  } else {
    return xaFfiCstrMaskRules(tail(fps), tail(mask), (al_truthy(head(mask)) ? cons(cons(xaAirVParamName(head(fps)), null), rules) : rules));
  }
}

/** Report whether any operand in `os` is a variable marked in map `m`. */
// local
function xaFfiCstrAnyInP(os: unknown, m: unknown): unknown {
  if ((os === null)) {
    return null;
  } else if (al_truthy((() => {
    const v = xaFfiCstrOpVar(head(os));
    return ((!(v === null)) ? (m.get(v) ?? null) : null);
  })())) {
    return true;
  } else {
    return xaFfiCstrAnyInP(tail(os), m);
  }
}

/** One least-fixpoint sweep for borrowed-string membership `bsm` (union across all incoming sources). */
// local
function xaFfiCstrBsSweep(rules: unknown, bsm: unknown, changed: unknown): unknown {
  if ((rules === null)) {
    return cons(bsm, changed);
  } else {
    const r = head(rules);
    if (((!(al_truthy((bsm.get(head(r)) ?? null)))) &&
      ((tail(r) === null) || al_truthy(xaFfiCstrAnyInP(tail(r), bsm))))) {
      return xaFfiCstrBsSweep(tail(rules), mapPut(bsm, head(r), true), true);
    } else {
      return xaFfiCstrBsSweep(tail(rules), bsm, changed);
    }
  }
}

/** Compute least fixpoint of `bsm` (every SSA name that may hold a borrowed `c-str` descriptor), or `'fail`. */
// local
function xaFfiCstrBsFix(rules: unknown, bsm: unknown, fuel: unknown): unknown {
  const r = xaFfiCstrBsSweep(rules, bsm, null);
  if ((!al_truthy(tail(r)))) {
    return head(r);
  } else if ((fuel <= 0n)) {
    return sym("fail");
  } else {
    return xaFfiCstrBsFix(rules, head(r), al_wrap((fuel - 1n)));
  }
}

/** Check whether `(op a b)` is `(op v imm)` or `(op imm v)` with `v` in `m` and immediate equal to `k`. */
// local
function xaFfiCstrBinImmP(args: unknown, m: unknown, k: unknown): unknown {
  if ((!(xaListLen(args) === 2n))) {
    return null;
  } else {
    const v0 = xaFfiCstrOpVar(nth(0n, args));
    const v1 = xaFfiCstrOpVar(nth(1n, args));
    const i0 = xaFfiCstrOpImmi(nth(0n, args));
    const i1 = xaFfiCstrOpImmi(nth(1n, args));
    return al_or(
      ((!(v0 === null)) ? (al_truthy((m.get(v0) ?? null)) ? al_equal(i1, k) : null) : null),
      () => ((!(v1 === null)) ? (al_truthy((m.get(v1) ?? null)) ? al_equal(i0, k) : null) : null)
    );
  }
}

/** Collect `bs-bits` (`l.val.bits` of borrowed `c-str`) and `bs-sub` (`(l.sub bits 2)`) sets across non-bailout blocks. */
// local
function xaFfiCstrCollectBsBits(insts: unknown, i: unknown, n: unknown, bsm: unknown, bb: unknown, bs: unknown): unknown {
  if ((i >= n)) {
    return cons(bb, bs);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(ins);
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    if ((al_equal(op, "l.val.bits") &&
      (!(d0 === null)) &&
      pairp(args) &&
      al_truthy((() => {
        const v = xaFfiCstrOpVar(head(args));
        return ((!(v === null)) ? (bsm.get(v) ?? null) : null);
      })()))) {
      return xaFfiCstrCollectBsBits(insts, al_wrap((i + 1n)), n, bsm, mapPut(bb, d0, true), bs);
    } else if ((al_equal(op, "l.sub") &&
      (!(d0 === null)) &&
      (xaListLen(args) === 2n) &&
      al_truthy((() => {
        const v = xaFfiCstrOpVar(nth(0n, args));
        return ((!(v === null)) ? (bb.get(v) ?? null) : null);
      })()) &&
      al_equal(xaFfiCstrOpImmi(nth(1n, args)), 2n))) {
      return xaFfiCstrCollectBsBits(insts, al_wrap((i + 1n)), n, bsm, bb, mapPut(bs, d0, true));
    } else {
      return xaFfiCstrCollectBsBits(insts, al_wrap((i + 1n)), n, bsm, bb, bs);
    }
  }
}

/** Verify every instruction in a non-bailout block uses `bsm`, `bb`, and `bs` only in non-escaping, pointer-oblivious ops. */
// local
function xaFfiCstrCheckInstUses(insts: unknown, i: unknown, n: unknown, bsm: unknown, bb: unknown, bs: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(ins);
    const args = xaAirInstArgs(ins);
    const usesBsm = xaFfiCstrAnyInP(args, bsm);
    const usesBb = xaFfiCstrAnyInP(args, bb);
    const usesBs = xaFfiCstrAnyInP(args, bs);
    if ((al_truthy(usesBsm) &&
      (!(al_equal(op, "h.refine") ||
        al_equal(op, "l.val.bits") ||
        al_equal(op, "l.select") ||
        al_equal(op, "l.load") ||
        al_equal(op, "l.load.zext") ||
        al_equal(op, "l.loadx") ||
        al_equal(op, "l.loadx.zext") ||
        al_equal(op, "call.rt") ||
        al_equal(op, "call"))))) {
      return null;
    } else if ((al_truthy(usesBsm) &&
      al_equal(op, "l.select") &&
      al_truthy((() => {
        const cv = xaFfiCstrOpVar(head(args));
        return ((!(cv === null)) ? (bsm.get(cv) ?? null) : null);
      })()))) {
      return null;
    } else if ((al_truthy(usesBsm) &&
      (al_equal(op, "l.loadx") || al_equal(op, "l.loadx.zext")) &&
      al_truthy((() => {
        const rem = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? tail(args) : args);
        const iv = xaFfiCstrOpVar(nth(1n, rem));
        return ((!(iv === null)) ? (bsm.get(iv) ?? null) : null);
      })()))) {
      return null;
    } else if ((al_truthy(usesBb) &&
      (!((al_equal(op, "l.and") && al_truthy(xaFfiCstrBinImmP(args, bb, 7n))) ||
        ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) && al_truthy(xaFfiCstrBinImmP(args, bb, 7n))) ||
        (al_equal(op, "l.sub") &&
          (xaListLen(args) === 2n) &&
          al_truthy((() => {
            const v0 = xaFfiCstrOpVar(nth(0n, args));
            return ((!(v0 === null)) ? (bb.get(v0) ?? null) : null);
          })()) &&
          al_equal(xaFfiCstrOpImmi(nth(1n, args)), 2n)))))) {
      return null;
    } else if ((al_truthy(usesBs) && (!(al_equal(op, "l.and") && al_truthy(xaFfiCstrBinImmP(args, bs, 7n)))))) {
      return null;
    } else {
      return xaFfiCstrCheckInstUses(insts, al_wrap((i + 1n)), n, bsm, bb, bs);
    }
  }
}

/** Verify non-escape and pointer-identity obliviousness across all non-bailout blocks of `blks`. */
// local
function xaFfiCstrCheckBlksUses(blks: unknown, b: unknown, nb: unknown, bblks: unknown, bsm: unknown, bb: unknown, bs: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    const tm = xaAirBlkTerm(blk);
    const top = xaAirTermOp(tm);
    const targs = xaAirTermArgs(tm);
    if (al_truthy((bblks.get(bname) ?? null))) {
      return xaFfiCstrCheckBlksUses(blks, al_wrap((b + 1n)), nb, bblks, bsm, bb, bs);
    } else if ((!(al_truthy(xaFfiCstrCheckInstUses(insts, 0n, ni, bsm, bb, bs))))) {
      return null;
    } else if ((al_equal(top, "ret") &&
      (al_truthy(xaFfiCstrAnyInP(targs, bsm)) ||
        al_truthy(xaFfiCstrAnyInP(targs, bb)) ||
        al_truthy(xaFfiCstrAnyInP(targs, bs))))) {
      return null;
    } else if ((al_equal(top, "br") &&
      al_truthy((() => {
        const cv = xaFfiCstrOpVar(head(targs));
        return (
          (!(cv === null))
            ? al_or((bsm.get(cv) ?? null), () => al_or((bb.get(cv) ?? null), () => (bs.get(cv) ?? null)))
            : null
        );
      })()))) {
      return null;
    } else if (((al_equal(top, "jump") || al_equal(top, "br")) &&
      al_truthy((() => {
        const ea = (
          al_equal(top, "jump")
            ? nth(2n, head(targs))
            : xaAppendFast(nth(2n, nth(1n, targs)), nth(2n, nth(2n, targs)))
        );
        return al_or(xaFfiCstrAnyInP(ea, bb), () => xaFfiCstrAnyInP(ea, bs));
      })()))) {
      return null;
    } else if (((al_equal(top, "tailcall") || al_equal(top, "tailcall.rt")) &&
      (al_truthy(xaFfiCstrAnyInP(tail(targs), bb)) || al_truthy(xaFfiCstrAnyInP(tail(targs), bs))))) {
      return null;
    } else {
      return xaFfiCstrCheckBlksUses(blks, al_wrap((b + 1n)), nb, bblks, bsm, bb, bs);
    }
  }
}

/** Collect `bs-bits` and `bs-sub` maps over all non-bailout blocks in two passes (ensuring `bb` is complete before `bs`). */
// local
function xaFfiCstrBlksBsBits(blks: unknown, b: unknown, nb: unknown, bblks: unknown, bsm: unknown, bb: unknown, bs: unknown): unknown {
  if ((b >= nb)) {
    return cons(bb, bs);
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const insts = xaAirBlkInsts(blk);
    const r = (
      al_truthy((bblks.get(xaAirBlkName(blk)) ?? null))
        ? cons(bb, bs)
        : xaFfiCstrCollectBsBits(insts, 0n, xaAirVNinsts(insts), bsm, bb, bs)
    );
    return xaFfiCstrBlksBsBits(blks, al_wrap((b + 1n)), nb, bblks, bsm, head(r), tail(r));
  }
}

/** Build a boolean parameter mask indicating which call arguments are marked in map `m`. */
// local
function xaFfiCstrArgsMask(args: unknown, m: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const v = xaFfiCstrOpVar(head(args));
    return xaFfiCstrArgsMask(tail(args), m, cons((al_bool((!(v === null))) && al_bool((!((m.get(v) ?? null) === null)))), acc));
  }
}

/** Build initial `(list bs-mask str-mask fix-mask)` for root export `params`. */
// local
function xaFfiCstrRootMasks(params: unknown, bacc: unknown, facc: unknown): unknown {
  if ((params === null)) {
    const bm = reverse(bacc);
    return [bm, bm, reverse(facc)];
  } else {
    const fty = xaBeX64ParamFty(head(params));
    return xaFfiCstrRootMasks(tail(params), cons(al_equal(fty, "c-str"), bacc), cons(xaBeX64LeafIntFtyP(fty), facc));
  }
}

/** Merge two boolean masks componentwise: logical OR when `or-p` is true, logical AND otherwise. */
// local
function xaFfiCstrMergeMask(a: unknown, b: unknown, orP: unknown, acc: unknown): unknown {
  if (((a === null) || (b === null))) {
    return reverse(acc);
  } else {
    return xaFfiCstrMergeMask(tail(a), tail(b), orP, cons((al_truthy(orP) ? al_or(head(a), () => head(b)) : (al_truthy(head(a)) ? head(b) : null)), acc));
  }
}

/** Verify one AIR-L function under `(bs-mask str-mask fix-mask)`, returning `(fr rets has-lit ucalls bsm sm fm-loc)` or `'fail`. */
// local
function xaFfiCstrVerifyOne(fn: unknown, bsMask: unknown, strMask: unknown, fixMask: unknown, fnLblMap: unknown, idx: unknown): unknown {
  const fps = xaAirFnParams(fn);
  const rets = xaAirFnRets(fn);
  const blks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blks);
  const b0 = ((nb > 0n) ? xaAirVBlkAt(blks, 0n) : null);
  const defs0 = xaBeX64LeafAddDefs(fps, new Map());
  const st = (
    ((b0 === null) ||
      al_eq(defs0, sym("fail")) ||
      (!al_truthy(xaBeX64LeafAllValP(fps))) ||
      (!(pairp(rets) && (tail(rets) === null) && al_truthy(xaAirVTypeIsP(head(rets), "val")))) ||
      (!(xaListLen(fps) === xaListLen(bsMask))) ||
      (!(al_equal(xaBeX64LeafNames(xaAirBlkParams(b0), null), xaBeX64LeafNames(fps, null)))))
      ? sym("fail")
      : xaFfiCstrScanBlks(blks, 0n, nb, xaAirBlkName(b0), fnLblMap, idx, [
        defs0,
        xaFfiCstrMaskRules(fps, fixMask, null),
        xaFfiCstrMaskRules(fps, strMask, null),
        xaFfiCstrMaskRules(fps, bsMask, null),
        null,
        null,
        null,
        null,
        null,
        new Map(),
        null,
        new Map()
      ])
  );
  const srcs = (
    al_eq(st, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafEdgeSrcs(nth(7n, st), nth(9n, st), new Map())
  );
  const fr = (al_eq(srcs, sym("fail")) ? null : xaBeX64LeafBparamRules(nth(10n, st), srcs, nth(1n, st)));
  const sr = (al_eq(srcs, sym("fail")) ? null : xaBeX64LeafBparamRules(nth(10n, st), srcs, nth(2n, st)));
  const br = (al_eq(srcs, sym("fail")) ? null : xaBeX64LeafBparamRules(nth(10n, st), srcs, nth(3n, st)));
  const sm = (
    al_eq(srcs, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafFmFix(sr, xaBeX64LeafFmInit(sr, new Map()), al_wrap((xaListLen(sr) + 1n)))
  );
  const bsm = (
    al_eq(sm, sym("fail"))
      ? sym("fail")
      : xaFfiCstrBsFix(br, new Map(), al_wrap((xaListLen(br) + 2n)))
  );
  const fmLocal = (
    al_eq(bsm, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafFmFix(fr, xaBeX64LeafFmInit(fr, new Map()), al_wrap((xaListLen(fr) + 1n)))
  );
  if ((al_eq(sm, sym("fail")) ||
    al_eq(bsm, sym("fail")) ||
    al_eq(fmLocal, sym("fail")) ||
    (!(al_truthy(xaBeX64LeafAllFixP(nth(5n, st), sm)))))) {
    return sym("fail");
  } else {
    const bblks = nth(11n, st);
    const p1 = xaFfiCstrBlksBsBits(blks, 0n, nb, bblks, bsm, new Map(), new Map());
    const p2 = xaFfiCstrBlksBsBits(blks, 0n, nb, bblks, bsm, head(p1), tail(p1));
    if ((!(al_truthy(xaFfiCstrCheckBlksUses(blks, 0n, nb, bblks, bsm, head(p2), tail(p2)))))) {
      return sym("fail");
    } else {
      return [fr, nth(8n, st), nth(4n, st), nth(6n, st), bsm, sm, fmLocal];
    }
  }
}

/** Enqueue call-site targets from `ucalls` onto `wl`, merging `(bs-mask str-mask fix-mask)` when a callee is revisited. */
// local
function xaFfiCstrEnqCalls(ucalls: unknown, bsm: unknown, sm: unknown, fmLoc: unknown, masks: unknown, wl: unknown, order: unknown): unknown {
  if ((ucalls === null)) {
    return [masks, wl, order];
  } else {
    const uc = head(ucalls);
    const clbl = nth(0n, uc);
    const cargs = nth(1n, uc);
    const nbm = xaFfiCstrArgsMask(cargs, bsm, null);
    const nsm = xaFfiCstrArgsMask(cargs, sm, null);
    const nfm = xaFfiCstrArgsMask(cargs, fmLoc, null);
    const prev = (masks.get(clbl) ?? null);
    if ((prev === null)) {
      return xaFfiCstrEnqCalls(tail(ucalls), bsm, sm, fmLoc, mapPut(masks, clbl, [nbm, nsm, nfm]), cons(clbl, wl), cons(clbl, order));
    } else {
      const mbm = xaFfiCstrMergeMask(nth(0n, prev), nbm, true, null);
      const msm = xaFfiCstrMergeMask(nth(1n, prev), nsm, null, null);
      const mfm = xaFfiCstrMergeMask(nth(2n, prev), nfm, null, null);
      if ((al_equal(mbm, nth(0n, prev)) && al_equal(msm, nth(1n, prev)) && al_equal(mfm, nth(2n, prev)))) {
        return xaFfiCstrEnqCalls(tail(ucalls), bsm, sm, fmLoc, masks, wl, order);
      } else {
        return xaFfiCstrEnqCalls(tail(ucalls), bsm, sm, fmLoc, mapPut(masks, clbl, [mbm, msm, mfm]), cons(clbl, wl), order);
      }
    }
  }
}

/** Check operand `o` under fixnum map `fm` and closure return-fixnum map `fn-fm`. */
// local
function xaFfiCstrOpFixP(o: unknown, fm: unknown, fnFm: unknown): unknown {
  if (al_truthy(xaBeX64LeafFixOpndP(o, fm))) {
    return true;
  } else if ((pairp(o) && al_eq(head(o), sym("fn-ret")))) {
    return al_bool((!((fnFm.get(nth(1n, o)) ?? null) === null)));
  } else {
    return null;
  }
}

/** Report whether every operand in `os` holds a tagged fixnum under `fm` and `fn-fm`. */
// local
function xaFfiCstrAllOpFixP(os: unknown, fm: unknown, fnFm: unknown): unknown {
  if ((os === null)) {
    return true;
  } else if (al_truthy(xaFfiCstrOpFixP(head(os), fm, fnFm))) {
    return xaFfiCstrAllOpFixP(tail(os), fm, fnFm);
  } else {
    return null;
  }
}

/** One sweep of `xa-ffi-cstr-fm-fix` with `fn-ret` dependencies. */
// local
function xaFfiCstrFmSweep(rules: unknown, fm: unknown, fnFm: unknown, changed: unknown): unknown {
  if ((rules === null)) {
    return cons(fm, changed);
  } else {
    const r = head(rules);
    if ((al_truthy((fm.get(head(r)) ?? null)) && (!(al_truthy(xaFfiCstrAllOpFixP(tail(r), fm, fnFm)))))) {
      return xaFfiCstrFmSweep(tail(rules), mapPut(fm, head(r), null), fnFm, true);
    } else {
      return xaFfiCstrFmSweep(tail(rules), fm, fnFm, changed);
    }
  }
}

/** Greatest fixpoint for one function's fixnum map given closure `fn-fm`. */
// local
function xaFfiCstrFmFix(rules: unknown, fm: unknown, fnFm: unknown, fuel: unknown): unknown {
  const r = xaFfiCstrFmSweep(rules, fm, fnFm, null);
  if ((!al_truthy(tail(r)))) {
    return head(r);
  } else if ((fuel <= 0n)) {
    return sym("fail");
  } else {
    return xaFfiCstrFmFix(rules, head(r), fnFm, al_wrap((fuel - 1n)));
  }
}

/** One greatest-fixpoint sweep across all verified functions in `order` for closure return-fixnum proof. */
// local
function xaFfiCstrFnFixSweep(order: unknown, summaries: unknown, fnFm: unknown, changed: unknown): unknown {
  if ((order === null)) {
    return cons(fnFm, changed);
  } else {
    const lbl = head(order);
    if ((!(al_truthy((fnFm.get(lbl) ?? null))))) {
      return xaFfiCstrFnFixSweep(tail(order), summaries, fnFm, changed);
    } else {
      const sum_2 = (summaries.get(lbl) ?? null);
      const fr = nth(0n, sum_2);
      const rets = nth(1n, sum_2);
      const fm = xaFfiCstrFmFix(fr, xaBeX64LeafFmInit(fr, new Map()), fnFm, al_wrap((xaListLen(fr) + 1n)));
      if (((!(al_eq(fm, sym("fail")))) && al_truthy(xaFfiCstrAllOpFixP(rets, fm, fnFm)))) {
        return xaFfiCstrFnFixSweep(tail(order), summaries, fnFm, changed);
      } else {
        return xaFfiCstrFnFixSweep(tail(order), summaries, mapPut(fnFm, lbl, null), true);
      }
    }
  }
}

/** Run closure return-fixnum greatest fixpoint over `order`. */
// local
function xaFfiCstrFnFixAll(order: unknown, summaries: unknown, fnFm: unknown, fuel: unknown): unknown {
  const r = xaFfiCstrFnFixSweep(order, summaries, fnFm, null);
  if ((!al_truthy(tail(r)))) {
    return head(r);
  } else if ((fuel <= 0n)) {
    return new Map();
  } else {
    return xaFfiCstrFnFixAll(order, summaries, head(r), al_wrap((fuel - 1n)));
  }
}

/** Seed `fn-fm` with `t` for every function label in `order`. */
// local
function xaFfiCstrInitFnFm(order: unknown, m: unknown): unknown {
  if ((order === null)) {
    return m;
  } else {
    return xaFfiCstrInitFnFm(tail(order), mapPut(m, head(order), true));
  }
}

/** Collect direct callee labels from call-site list `ucalls`. */
// local
function xaFfiCstrUcLbls(ucalls: unknown, acc: unknown): unknown {
  if ((ucalls === null)) {
    return acc;
  } else {
    return xaFfiCstrUcLbls(tail(ucalls), cons(nth(0n, head(ucalls)), acc));
  }
}

/** Report whether `target` is reachable from `wl` along call graph `cg` (all tail and non-tail edges). */
// local
function xaFfiCstrCgReachesP(wl: unknown, target: unknown, cg: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else if (al_equal(head(wl), target)) {
    return true;
  } else if (al_truthy((seen.get(head(wl)) ?? null))) {
    return xaFfiCstrCgReachesP(tail(wl), target, cg, seen);
  } else {
    return xaFfiCstrCgReachesP(xaFfiCstrUcLbls((cg.get(head(wl)) ?? null), tail(wl)), target, cg, mapPut(seen, head(wl), true));
  }
}

/** Verify no non-tail call edge of `u` lies on a cycle in `cg` (bounds total stack depth to O(|order|)). */
// local
function xaFfiCstrUAcyclicP(u: unknown, ucalls: unknown, cg: unknown): unknown {
  if ((ucalls === null)) {
    return true;
  } else if (al_truthy(nth(3n, head(ucalls)))) {
    return xaFfiCstrUAcyclicP(u, tail(ucalls), cg);
  } else if (al_truthy(xaFfiCstrCgReachesP([nth(0n, head(ucalls))], u, cg, new Map()))) {
    return null;
  } else {
    return xaFfiCstrUAcyclicP(u, tail(ucalls), cg);
  }
}

/** Verify the closure call graph has no cycle containing any stack-growing non-tail call. */
// local
function xaFfiCstrCgAcyclicP(order: unknown, cg: unknown): unknown {
  if ((order === null)) {
    return true;
  } else if (al_truthy(xaFfiCstrUAcyclicP(head(order), (cg.get(head(order)) ?? null), cg))) {
    return xaFfiCstrCgAcyclicP(tail(order), cg);
  } else {
    return null;
  }
}

/** Verify transitive closure of pure user functions from `flbl`; returns `(order summaries has-lit cg)` or nil. */
// local
function xaFfiCstrVerifyClosureWl(wl: unknown, fnLblMap: unknown, idx: unknown, masks: unknown, summaries: unknown, order: unknown, hasLit: unknown, cg: unknown, fuel: unknown): unknown {
  if ((wl === null)) {
    return [reverse(order), summaries, hasLit, cg];
  } else if (((fuel <= 0n) || (xaListLen(order) > 16n))) {
    return null;
  } else {
    const lbl = head(wl);
    const hit = (idx.get(lbl) ?? null);
    const ms = (masks.get(lbl) ?? null);
    const res = (
      (hit === null)
        ? sym("fail")
        : xaFfiCstrVerifyOne(head(hit), nth(0n, ms), nth(1n, ms), nth(2n, ms), fnLblMap, idx)
    );
    if (al_eq(res, sym("fail"))) {
      return null;
    } else {
      const enq = xaFfiCstrEnqCalls(nth(3n, res), nth(4n, res), nth(5n, res), nth(6n, res), masks, tail(wl), order);
      const lit1 = (al_truthy(hasLit) ? hasLit : nth(2n, res));
      return xaFfiCstrVerifyClosureWl(nth(1n, enq), fnLblMap, idx, nth(0n, enq), mapPut(summaries, lbl, [nth(0n, res), nth(1n, res)]), nth(2n, enq), lit1, mapPut(cg, lbl, nth(3n, res)), al_wrap((fuel - 1n)));
    }
  }
}

/** Run full AIR-L closure verification for export root `(flbl, params, ret-ty)`; returns `(order has-lit root-called)` or nil. */
export function xaFfiCstrAirClosureOk(flbl: unknown, params: unknown, retTy: unknown, fnLblMap: unknown, idx: unknown): unknown {
  const rm = xaFfiCstrRootMasks(params, null, null);
  const r = xaFfiCstrVerifyClosureWl([flbl], fnLblMap, idx, mapPut(new Map(), flbl, rm), new Map(), [flbl], null, new Map(), 64n);
  if ((r === null)) {
    return null;
  } else {
    const order = nth(0n, r);
    const sums = nth(1n, r);
    const hasLit = nth(2n, r);
    const cg = nth(3n, r);
    const rcalled = xaFfiCstrCgReachesP(xaFfiCstrUcLbls((cg.get(flbl) ?? null), null), flbl, cg, new Map());
    if ((!(al_truthy(xaFfiCstrCgAcyclicP(order, cg))))) {
      return null;
    } else if ((!al_truthy(xaFfiCstrRetFixP(retTy)))) {
      return [order, hasLit, rcalled];
    } else {
      const fnFm = xaFfiCstrFnFixAll(order, sums, xaFfiCstrInitFnFm(order, new Map()), al_wrap((xaListLen(order) + 2n)));
      if (al_truthy((fnFm.get(flbl) ?? null))) {
        return [order, hasLit, rcalled];
      } else {
        return null;
      }
    }
  }
}

