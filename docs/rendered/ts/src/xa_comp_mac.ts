// [Alien pure view (ts) | 197 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** List of strings used in compiler-analysis symbol and binding passes. */
export type XaCompAnaStrList = readonly string[];

/** Pair of strings used in compiler-analysis rename and alias maps. */
export type XaCompAnaStrPair = [string, string];

/** Generic list of `(a . b)` pairs for compiler-analysis association tables. */
export type XaCompAnaPairList<A, B> = readonly [A, B][];

/** Constructs the 27-field compiler module state (hot/cold code streams, label counter, and 24-slot metadata vector). */
export function makeXaCmod(xcmcode: unknown, xcmcold: unknown, xcmid: unknown, xcmfuns: unknown, xcmfunord: unknown, xcmglobs: unknown, xcmglobord: unknown, xcmtops: unknown, xcmlams: unknown, xcmsyms: unknown, xcmsymord: unknown, xcmstrs: unknown, xcmstrord: unknown, xcmbigs: unknown, xcmbigord: unknown, xcmquos: unknown, xcmdata: unknown, xcminline: unknown, xcmlocals: unknown, xcmexports: unknown, xcmfixparams: unknown, xcmprof: unknown, xcmobjpfx: unknown, xcmpure: unknown, xcmo2: unknown, xcmqlbls: unknown, xcmdbg: unknown): unknown {
  return cons(
    xcmcode,
    cons(
      xcmcold,
      cons(
        xcmid,
        [
          xcmfuns,
          xcmfunord,
          xcmglobs,
          xcmglobord,
          xcmtops,
          xcmlams,
          xcmsyms,
          xcmsymord,
          xcmstrs,
          xcmstrord,
          xcmbigs,
          xcmbigord,
          xcmquos,
          xcmdata,
          xcminline,
          xcmlocals,
          xcmexports,
          xcmfixparams,
          xcmprof,
          xcmobjpfx,
          xcmpure,
          xcmo2,
          xcmqlbls,
          xcmdbg
        ]
      )
    )
  );
}

/** Functionally replaces the 24-slot metadata vector of an xa-cmod while keeping its hot/cold code lists and id counter. */
export function xaCmodWithV(mod: unknown, nv: unknown): unknown {
  const r1 = tail(mod);
  const r2 = tail(r1);
  return cons(head(mod), cons(head(r1), cons(head(r2), nv)));
}

/** Returns the module's hot IR instruction stream (stored in reverse emission order). */
export function xaCmodXcmcode(item: unknown): unknown {
  return head(item);
}

/** Returns the module's cold IR instruction stream for slow paths and runtime error traps. */
export function xaCmodXcmcold(item: unknown): unknown {
  return head(tail(item));
}

/** Returns the module's next monotonic numeric id for labels, symbols, strings, and quoted data. */
export function xaCmodXcmid(item: unknown): unknown {
  return head(tail(tail(item)));
}

/** Returns the module's compiled function table mapping function names to metadata. */
export function xaCmodXcmfuns(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 0n);
}

/** Returns the deterministic emission order list of compiled functions in the module. */
export function xaCmodXcmfunord(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 1n);
}

/** Returns the module's global variable table. */
export function xaCmodXcmglobs(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 2n);
}

/** Returns the deterministic declaration order list of module globals. */
export function xaCmodXcmglobord(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 3n);
}

/** Returns the list of top-level initialization expressions to emit into the module entry point. */
export function xaCmodXcmtops(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 4n);
}

/** Returns the table of closure-lifted anonymous lambda definitions in the module. */
export function xaCmodXcmlams(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 5n);
}

/** Returns the interned symbol lookup map (lowercased name -> numeric symbol id). */
export function xaCmodXcmsyms(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 6n);
}

/** Returns the deterministic registration order of interned symbols for static data emission. */
export function xaCmodXcmsymord(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 7n);
}

/** Returns the interned string literal map (string -> numeric string id). */
export function xaCmodXcmstrs(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 8n);
}

/** Returns the deterministic registration order of interned string literals. */
export function xaCmodXcmstrord(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 9n);
}

/** Returns the interned bigint literal map (decimal string -> numeric bigint id). */
export function xaCmodXcmbigs(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 10n);
}

/** Returns the deterministic registration order of interned bigint literals. */
export function xaCmodXcmbigord(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 11n);
}

/** Returns the list of registered quoted-datum constants awaiting static/init construction. */
export function xaCmodXcmquos(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 12n);
}

/** Returns the module's static data segment entries. */
export function xaCmodXcmdata(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 13n);
}

/** Returns the inline-candidate table populated for direct function inlining. */
export function xaCmodXcminline(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 14n);
}

/** Returns the set of module-local (`defun-local`/`def-`) function names. */
export function xaCmodXcmlocals(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 15n);
}

/** Returns the module's explicit export list for cross-module visibility and tree shaking. */
export function xaCmodXcmexports(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 16n);
}

/** Returns the fixnum-parameter analysis table recording parameters proven to hold tagged fixnums. */
export function xaCmodXcmfixparams(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 17n);
}

/** Returns whether compiler profiling instrumentation is enabled for the module. */
export function xaCmodXcmprof(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 18n);
}

/** Returns the symbol/label prefix used when compiling separate `.xao` object files. */
export function xaCmodXcmobjpfx(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 19n);
}

/** Returns whether `--pure` immutability semantics are enforced on the module. */
export function xaCmodXcmpure(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 20n);
}

/** Returns the `-O2` flag or extended analysis tuple `(o2-p lintbl typtbl cflags retguard extra)`. */
export function xaCmodXcmo2(item: unknown): unknown {
  return al_at(tail(tail(tail(item))), 21n);
}

/** Reports whether `-O2` optimization mode is enabled, handling both bare boolean, `'size` (`-Os`), and tuple `xcmo2` forms. */
export function xaCmodO2P(mod: unknown): unknown {
  const o2 = xaCmodXcmo2(mod);
  if (pairp(o2)) {
    return head(o2);
  } else {
    return al_bool((!(o2 === null)));
  }
}

/** Reports whether `-Os` size-aware optimization mode (`'size`) is enabled on `mod`. */
export function xaCmodOptSizeP(mod: unknown): unknown {
  const o2 = xaCmodXcmo2(mod);
  return al_eq((pairp(o2) ? head(o2) : o2), sym("size"));
}

/** Extracts the FBIP linear-ownership table from slot 1 of the module's `xcmo2` tuple. */
export function xaCmodLintbl(mod: unknown): unknown {
  const o2 = xaCmodXcmo2(mod);
  if (pairp(o2)) {
    const r1 = tail(o2);
    if (pairp(r1)) {
      return head(r1);
    } else {
      return r1;
    }
  } else {
    return null;
  }
}

/** Extracts the gradual type-checker table `(fntypes . stypes)` from slot 2 of `xcmo2`. */
export function xaCmodTyptbl(mod: unknown): unknown {
  const o2 = xaCmodXcmo2(mod);
  if ((pairp(o2) && pairp(tail(o2)) && pairp(tail(tail(o2))))) {
    return nth(2n, o2);
  } else {
    return null;
  }
}

/** Extracts the compiler-flags tuple `(contracts caps sandbox trace-fn)` from slot 3 of `xcmo2`. */
export function xaCmodCflags(mod: unknown): unknown {
  const o2 = xaCmodXcmo2(mod);
  if ((pairp(o2) && pairp(tail(o2)) && pairp(tail(tail(o2))) && pairp(tail(tail(tail(o2)))))) {
    return nth(3n, o2);
  } else {
    return null;
  }
}

/** Reports whether runtime `requires`/`ensures`/`decreases` contract checking is active. */
export function xaCmodContractsP(mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  if (pairp(cf)) {
    return al_bool((!(head(cf) === null)));
  } else {
    return null;
  }
}

/** Extracts the static `--caps` capability allowlist from the module's compiler flags. */
export function xaCmodCaps(mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  if ((pairp(cf) && pairp(tail(cf)))) {
    return nth(1n, cf);
  } else {
    return null;
  }
}

/** Reports whether sandbox compilation mode is enabled (disallowing JIT and capability escapes). */
export function xaCmodSandboxP(mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  if ((pairp(cf) && pairp(tail(cf)) && pairp(tail(tail(cf))))) {
    return al_bool((!(nth(2n, cf) === null)));
  } else {
    return null;
  }
}

/** Extracts the optional `--trace` target function pattern from the module's compiler flags. */
export function xaCmodTraceFn(mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  if ((pairp(cf) && pairp(tail(cf)) && pairp(tail(tail(cf))) && pairp(tail(tail(tail(cf)))))) {
    return nth(3n, cf);
  } else {
    return null;
  }
}

/**
 * Returns t when `fname` is an internal embedded stdlib helper excluded from `--trace "*"` (preventing recursive
 * tracing when the tracer calls `xa-std-json-str` -> `xa-json-*` escapers, or traced key sorts reach `xa-u32-cmp`).
 */
export function xaTraceStdHelperP(fname: string): boolean {
  const n = al_len(fname);
  return (
    (al_bool((n >= 7n)) && al_equal(al_sub(fname, 0n, 7n), "xa-std-")) ||
    (
      (al_bool((n >= 8n)) && al_equal(al_sub(fname, 0n, 8n), "xa-json-")) ||
      (
        (al_bool((n >= 7n)) && al_equal(al_sub(fname, 0n, 7n), "xa-u32-")) ||
        (
          (al_bool((n >= 8n)) && al_equal(al_sub(fname, 0n, 8n), "xa-kcmp-")) ||
          (al_bool((n >= 8n)) && al_equal(al_sub(fname, 0n, 8n), "xa-pvec-"))
        )
      )
    )
  );
}

/** Tests whether a function name matches the `--trace` filter; wildcard `*` excludes internal stdlib helpers. */
export function xaTraceMatchesP(tfn: unknown, fname: string): boolean {
  if (((tfn === null) || al_equal(al_len(tfn), 0n) || al_equal(al_len(fname), 0n))) {
    return null;
  } else if (al_equal(tfn, "*")) {
    return al_bool((!al_truthy(xaTraceStdHelperP(fname))));
  } else {
    return al_equal(tfn, fname);
  }
}

/** Bounds-safe list indexing helper for reading optional trailing slots of versioned metadata tuples. */
export function xaNthSafe(n: bigint, xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((n === 0n)) {
    return head(xs);
  } else if ((!pairp(tail(xs)))) {
    return null;
  } else if ((n === 1n)) {
    return head(tail(xs));
  } else {
    return xaNthSafe(al_wrap((n - 2n)), tail(tail(xs)));
  }
}

/** Rejects incompatible `--strict-types` and `--no-typecheck` flags when both `cflags` slots 6 and 8 are set. */
export function xaCheckStrictNotcConflict(mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  if (((!(xaNthSafe(6n, cf) === null)) && (!(xaNthSafe(8n, cf) === null)))) {
    throw new Error("CLI error: --strict-types cannot be combined with --no-typecheck");
  } else {
    return true;
  }
}

/** Extracts the return-guard analysis table from slot 4 of the module's `xcmo2` tuple. */
export function xaCmodRetguard(mod: unknown): unknown {
  const o2 = xaCmodXcmo2(mod);
  if (pairp(o2)) {
    return xaNthSafe(4n, o2);
  } else {
    return null;
  }
}

/** Extracts the extended analysis pair `(utbl fncaps)` from slot 5 of `xcmo2`. */
export function xaCmodExtra(mod: unknown): unknown {
  const o2 = xaCmodXcmo2(mod);
  if (pairp(o2)) {
    return xaNthSafe(5n, o2);
  } else {
    return null;
  }
}

/** Functionally replaces slot 21 (`xcmo2`) inside the module's metadata vector. */
export function xaCmodSetO2(mod: unknown, o2val: unknown): unknown {
  return xaCmodWithV(mod, mapPut(tail(tail(tail(mod))), 21n, o2val));
}

/** Updates the FBIP linear-ownership table inside `xcmo2` while preserving all sibling slots. */
export function xaCmodSetLintbl(mod: unknown, lintbl: unknown): unknown {
  return xaCmodSetO2(mod, [
    xaCmodO2P(mod),
    lintbl,
    xaCmodTyptbl(mod),
    xaCmodCflags(mod),
    xaCmodRetguard(mod),
    xaCmodExtra(mod)
  ]);
}

/** Updates the gradual type table inside `xcmo2` while preserving all sibling slots. */
export function xaCmodSetTyptbl(mod: unknown, typtbl: unknown): unknown {
  return xaCmodSetO2(mod, [
    xaCmodO2P(mod),
    xaCmodLintbl(mod),
    typtbl,
    xaCmodCflags(mod),
    xaCmodRetguard(mod),
    xaCmodExtra(mod)
  ]);
}

/** Updates the compiler-flags tuple inside `xcmo2` while preserving all sibling slots. */
export function xaCmodSetCflags(mod: unknown, cflags: unknown): unknown {
  return xaCmodSetO2(mod, [
    xaCmodO2P(mod),
    xaCmodLintbl(mod),
    xaCmodTyptbl(mod),
    cflags,
    xaCmodRetguard(mod),
    xaCmodExtra(mod)
  ]);
}

/** Updates the extended analysis tuple `(utbl fncaps)` in slot 5 of `xcmo2`. */
export function xaCmodSetExtra(mod: unknown, extra: unknown): unknown {
  return xaCmodSetO2(mod, [
    xaCmodO2P(mod),
    xaCmodLintbl(mod),
    xaCmodTyptbl(mod),
    xaCmodCflags(mod),
    xaCmodRetguard(mod),
    extra
  ]);
}

/** Extracts the affine/linear uniqueness (`!T`) ownership table from the module's extra payload. */
export function xaCmodUtbl(mod: unknown): unknown {
  const ex = xaCmodExtra(mod);
  if (pairp(ex)) {
    return head(ex);
  } else {
    return null;
  }
}

/** Updates the uniqueness-ownership table in the module's extra payload while keeping `fncaps` and `ffi`. */
export function xaCmodSetUtbl(mod: unknown, utbl: unknown): unknown {
  return xaCmodSetExtra(mod, [utbl, xaCmodFncaps(mod), xaCmodFfi(mod)]);
}

/** Extracts the per-function capability table from slot 1 of the module's extra payload. */
export function xaCmodFncaps(mod: unknown): unknown {
  const ex = xaCmodExtra(mod);
  if ((pairp(ex) && pairp(tail(ex)))) {
    return head(tail(ex));
  } else {
    return null;
  }
}

/** Updates the per-function capability table in the module's extra payload while keeping `utbl` and `ffi`. */
export function xaCmodSetFncaps(mod: unknown, fncaps: unknown): unknown {
  return xaCmodSetExtra(mod, [xaCmodUtbl(mod), fncaps, xaCmodFfi(mod)]);
}

/** Extracts the FFI declarations pair `(externs . exports)` from slot 2 of the module's extra payload. */
export function xaCmodFfi(mod: unknown): unknown {
  const ex = xaCmodExtra(mod);
  if ((pairp(ex) && pairp(tail(ex)) && pairp(tail(tail(ex))))) {
    return head(tail(tail(ex)));
  } else {
    return null;
  }
}

/** Updates the FFI declarations pair `(externs . exports)` in the module's extra payload while keeping `utbl` and `fncaps`. */
export function xaCmodSetFfi(mod: unknown, ffi: unknown): unknown {
  return xaCmodSetExtra(mod, [xaCmodUtbl(mod), xaCmodFncaps(mod), ffi]);
}

/** Constructs the 14-slot per-function codegen context tracking stack layout, lexical env, TCO/leaf state, and regs. */
export function makeXaFnctx(xfcfn: unknown, xfcbodylbl: unknown, xfcenv: unknown, xfcparlocs: unknown, xfcslot: unknown, xfcmaxslot: unknown, xfcboxed: unknown, xfccapt: unknown, xfcparams: unknown, xfcmut: unknown, xfcleaf: unknown, xfcfreeregs: unknown, xfcinlinedepth: unknown, xfcfix: unknown): unknown {
  return [
    xfcfn,
    xfcbodylbl,
    xfcenv,
    xfcparlocs,
    xfcslot,
    xfcmaxslot,
    xfcboxed,
    xfccapt,
    xfcparams,
    xfcmut,
    xfcleaf,
    xfcfreeregs,
    xfcinlinedepth,
    xfcfix
  ];
}

/** Returns the name of the function currently being compiled. */
export function xaFnctxXfcfn(item: unknown): unknown {
  return al_at(item, 0n);
}

/** Returns the loop-entry label used by self-tail-call optimization (self-TCO). */
export function xaFnctxXfcbodylbl(item: unknown): unknown {
  return al_at(item, 1n);
}

/** Returns the lexical variable-to-location environment for the current function. */
export function xaFnctxXfcenv(item: unknown): unknown {
  return al_at(item, 2n);
}

/** Returns the ordered parameter storage locations used to reload arguments on self-TCO jumps. */
export function xaFnctxXfcparlocs(item: unknown): unknown {
  return al_at(item, 3n);
}

/** Returns the next available stack-frame spill slot index. */
export function xaFnctxXfcslot(item: unknown): unknown {
  return al_at(item, 4n);
}

/** Returns the high-water mark of stack slots allocated in the current function frame. */
export function xaFnctxXfcmaxslot(item: unknown): unknown {
  return al_at(item, 5n);
}

/** Returns the set of mutable captured variables allocated in heap boxes. */
export function xaFnctxXfcboxed(item: unknown): unknown {
  return al_at(item, 6n);
}

/** Returns the closure capture list for the current lambda or function. */
export function xaFnctxXfccapt(item: unknown): unknown {
  return al_at(item, 7n);
}

/** Returns the current function's formal parameter list. */
export function xaFnctxXfcparams(item: unknown): unknown {
  return al_at(item, 8n);
}

/** Returns the set of variables mutated via assignment inside the current function. */
export function xaFnctxXfcmut(item: unknown): unknown {
  return al_at(item, 9n);
}

/** Returns whether the current function is a zero-call leaf eligible for frameless/fast codegen. */
export function xaFnctxXfcleaf(item: unknown): unknown {
  return al_at(item, 10n);
}

/** Returns the list of currently unallocated callee-saved registers available for local bindings. */
export function xaFnctxXfcfreeregs(item: unknown): unknown {
  return al_at(item, 11n);
}

/** Returns the current direct-inlining recursion depth to bound code growth. */
export function xaFnctxXfcinlinedepth(item: unknown): unknown {
  return al_at(item, 12n);
}

/** Returns the set of variables statically known to hold tagged fixnums in the current function. */
export function xaFnctxXfcfix(item: unknown): unknown {
  return al_at(item, 13n);
}

/** Linear string-key alist lookup used by the `xa-cmod-upd` and `xa-fnctx-upd` record-update macros. */
export function xaUpdAssocGet(k: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if (al_equal(k, head(head(al)))) {
    return head(al);
  } else {
    return xaUpdAssocGet(k, tail(al));
  }
}

/** Validates keyword/value pairs for record-update macros, rejecting odd counts, unknown fields, and duplicates. */
export function xaUpdParseKvs(kvs: unknown, fields: unknown, seen: unknown): unknown {
  if ((kvs === null)) {
    return seen;
  } else if ((pairp(tail(kvs)) === null)) {
    throw new Error("xa-upd: odd number of keyword/value arguments");
  } else if ((symbolp(head(kvs)) === null)) {
    throw new Error("xa-upd: expected keyword symbol");
  } else {
    const kn = stringDowncase(al_str(head(kvs)));
    if ((xaUpdAssocGet(kn, fields) === null)) {
      throw new Error(("xa-upd: unknown field " + kn));
    } else if ((!(xaUpdAssocGet(kn, seen) === null))) {
      throw new Error(("xa-upd: duplicate field " + kn));
    } else {
      return xaUpdParseKvs(tail(tail(kvs)), fields, cons(cons(kn, head(tail(kvs))), seen));
    }
  }
}

/** Builds the positional constructor argument list for a record-update macro, keeping unchanged fields via getters. */
export function xaUpdBuildArgs(fields: unknown, mvar: unknown, kvmap: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const f = head(fields);
    const hit = xaUpdAssocGet(head(f), kvmap);
    const expr = ((hit === null) ? [tail(f), mvar] : tail(hit));
    return xaUpdBuildArgs(tail(fields), mvar, kvmap, cons(expr, acc));
  }
}

/** Canonical ordered keyword-to-accessor table for all 27 `xa-cmod` fields, driving `xa-cmod-upd`. */
export function xaCmodFieldsAlist(): unknown {
  return [
    cons(":code", sym("xa-cmod-xcmcode")),
    cons(":cold", sym("xa-cmod-xcmcold")),
    cons(":id", sym("xa-cmod-xcmid")),
    cons(":funs", sym("xa-cmod-xcmfuns")),
    cons(":funord", sym("xa-cmod-xcmfunord")),
    cons(":globs", sym("xa-cmod-xcmglobs")),
    cons(":globord", sym("xa-cmod-xcmglobord")),
    cons(":tops", sym("xa-cmod-xcmtops")),
    cons(":lams", sym("xa-cmod-xcmlams")),
    cons(":syms", sym("xa-cmod-xcmsyms")),
    cons(":symord", sym("xa-cmod-xcmsymord")),
    cons(":strs", sym("xa-cmod-xcmstrs")),
    cons(":strord", sym("xa-cmod-xcmstrord")),
    cons(":bigs", sym("xa-cmod-xcmbigs")),
    cons(":bigord", sym("xa-cmod-xcmbigord")),
    cons(":quos", sym("xa-cmod-xcmquos")),
    cons(":data", sym("xa-cmod-xcmdata")),
    cons(":inline", sym("xa-cmod-xcminline")),
    cons(":locals", sym("xa-cmod-xcmlocals")),
    cons(":exports", sym("xa-cmod-xcmexports")),
    cons(":fixparams", sym("xa-cmod-xcmfixparams")),
    cons(":prof", sym("xa-cmod-xcmprof")),
    cons(":objpfx", sym("xa-cmod-xcmobjpfx")),
    cons(":pure", sym("xa-cmod-xcmpure")),
    cons(":o2", sym("xa-cmod-xcmo2")),
    cons(":qlbls", sym("xa-cmod-xcmqlbls")),
    cons(":dbg", sym("xa-cmod-xcmdbg"))
  ];
}

/** Canonical ordered keyword-to-accessor table for all 14 `xa-fnctx` fields, driving `xa-fnctx-upd`. */
export function xaFnctxFieldsAlist(): unknown {
  return [
    cons(":fn", sym("xa-fnctx-xfcfn")),
    cons(":bodylbl", sym("xa-fnctx-xfcbodylbl")),
    cons(":env", sym("xa-fnctx-xfcenv")),
    cons(":parlocs", sym("xa-fnctx-xfcparlocs")),
    cons(":slot", sym("xa-fnctx-xfcslot")),
    cons(":maxslot", sym("xa-fnctx-xfcmaxslot")),
    cons(":boxed", sym("xa-fnctx-xfcboxed")),
    cons(":capt", sym("xa-fnctx-xfccapt")),
    cons(":params", sym("xa-fnctx-xfcparams")),
    cons(":mut", sym("xa-fnctx-xfcmut")),
    cons(":leaf", sym("xa-fnctx-xfcleaf")),
    cons(":freeregs", sym("xa-fnctx-xfcfreeregs")),
    cons(":inlinedepth", sym("xa-fnctx-xfcinlinedepth")),
    cons(":fix", sym("xa-fnctx-xfcfix"))
  ];
}

/** Functional record-update macro for `xa-cmod`; binds non-symbol targets once to avoid duplicate evaluation. */
// macro
export function xaCmodUpd(mod: unknown, ...kvs: readonly unknown[]): unknown {
  const fields = xaCmodFieldsAlist();
  const kvmap = xaUpdParseKvs(kvs, fields, null);
  if (symbolp(mod)) {
    return cons(sym("make-xa-cmod"), xaUpdBuildArgs(fields, mod, kvmap, null));
  } else {
    const mv = sym("m#");
    return [sym("let"), [[mv, mod]], cons(sym("make-xa-cmod"), xaUpdBuildArgs(fields, mv, kvmap, null))];
  }
}

/** Functional record-update macro for `xa-fnctx`; binds non-symbol targets once to avoid duplicate evaluation. */
// macro
export function xaFnctxUpd(ctx: unknown, ...kvs: readonly unknown[]): unknown {
  const fields = xaFnctxFieldsAlist();
  const kvmap = xaUpdParseKvs(kvs, fields, null);
  if (symbolp(ctx)) {
    return cons(sym("make-xa-fnctx"), xaUpdBuildArgs(fields, ctx, kvmap, null));
  } else {
    const cv = sym("c#");
    return [sym("let"), [[cv, ctx]], cons(sym("make-xa-fnctx"), xaUpdBuildArgs(fields, cv, kvmap, null))];
  }
}

/** Expands a list of string keys into `(equal v ...)` test forms for `xa-str-in` and `xa-str-case`. */
// local
function xaStrEqList(v: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else if ((pairp(ks) && stringp(head(ks)))) {
    return xaStrEqList(v, tail(ks), cons([sym("equal"), v, head(ks)], acc));
  } else {
    throw new Error("xa-str-case: invalid key pattern");
  }
}

/** Lowers `xa-str-case` branches into `cond` clauses, validating string/list keys and requiring `else`/`t` last. */
// local
function xaStrCaseClauses(v: unknown, cls: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (tail(cl) === null))) {
      throw new Error("xa-str-case: malformed clause");
    } else {
      const pat = head(cl);
      const body = tail(cl);
      if ((symbolp(pat) && (al_eq(pat, true) || al_equal(stringDowncase(al_str(pat)), "else")))) {
        if ((!(tail(cls) === null))) {
          throw new Error("xa-str-case: else/t clause must be last");
        } else {
          return xaStrCaseClauses(v, tail(cls), cons(cons(true, body), acc));
        }
      } else if (stringp(pat)) {
        return xaStrCaseClauses(v, tail(cls), cons(cons([sym("equal"), v, pat], body), acc));
      } else if ((pairp(pat) && (tail(pat) === null) && stringp(head(pat)))) {
        return xaStrCaseClauses(v, tail(cls), cons(cons([sym("equal"), v, head(pat)], body), acc));
      } else if (pairp(pat)) {
        return xaStrCaseClauses(v, tail(cls), cons(cons(cons(sym("or"), xaStrEqList(v, pat, null)), body), acc));
      } else {
        throw new Error("xa-str-case: invalid key pattern");
      }
    }
  }
}

/** Stage-0 string membership macro expanding to `equal` tests while evaluating non-atomic scrutinees once. */
// macro
export function xaStrIn(v: unknown, ...ks: readonly unknown[]): unknown {
  if ((ks === null)) {
    if ((symbolp(v) || stringp(v) || numberp(v))) {
      return null;
    } else {
      return [sym("progn"), v, null];
    }
  } else if ((tail(ks) === null)) {
    return [sym("equal"), v, head(ks)];
  } else if ((symbolp(v) && (!(v === null)) && (!(al_eq(v, true))))) {
    return cons(sym("or"), xaStrEqList(v, ks, null));
  } else {
    const sv = sym("v#");
    return [sym("let"), [[sv, v]], cons(sym("or"), xaStrEqList(sv, ks, null))];
  }
}

/** Stage-0 string dispatch macro expanding to `cond` over `equal` tests with single scrutinee evaluation. */
// macro
export function xaStrCase(v: unknown, ...clauses: readonly unknown[]): unknown {
  if ((clauses === null)) {
    if ((symbolp(v) || stringp(v) || numberp(v))) {
      return null;
    } else {
      return [sym("progn"), v, null];
    }
  } else if ((symbolp(v) && (!(v === null)) && (!(al_eq(v, true))))) {
    return cons(sym("cond"), xaStrCaseClauses(v, clauses, null));
  } else {
    const sv = sym("v#");
    return [sym("let"), [[sv, v]], cons(sym("cond"), xaStrCaseClauses(sv, clauses, null))];
  }
}

/** Initializes a fresh empty `xa-cmod` with label counter 1, `--pure` enabled by default, and empty tables. */
export function xaCmodNew(): unknown {
  return makeXaCmod(null, null, 1n, null, null, null, null, null, null, null, null, null, null, null, null, null, null, null, null, null, null, null, "", true, null, null, null);
}

/** Allocates the next monotonic integer id from `xa-cmod` in O(1) without copying the 23-slot metadata vector. */
export function xaCmodNextId(mod: unknown): unknown {
  const r1 = tail(mod);
  const r2 = tail(r1);
  const nid = head(r2);
  const __th_1 = cons(al_wrap((nid + 1n)), tail(r2));
  const __th_2 = cons(head(r1), __th_1);
  const __th_3 = cons(head(mod), __th_2);
  return cons(nid, __th_3);
}

/** Allocates a fresh numeric code label id on the module. */
export function xaCmodLabel(pfx: unknown, mod: unknown): unknown {
  return xaCmodNextId(mod);
}

/** Prepends one IR instruction to the module's hot code stream in O(1). */
export function xaCmodEmit(ins: unknown, mod: unknown): unknown {
  return cons(cons(ins, head(mod)), tail(mod));
}

/** Prepends one static data item to the module's data segment (metadata slot 13). */
export function xaCmodEmitData(ins: unknown, mod: unknown): unknown {
  const v = tail(tail(tail(mod)));
  return xaCmodWithV(mod, mapPut(v, 13n, cons(ins, al_at(v, 13n))));
}

/** Case-insensitively interns a symbol in the module table, assigning a deterministic id and recording emission order. */
export function xaCmodInternSym(sname: unknown, mod: unknown): unknown {
  const low = stringDowncase(sname);
  const hit = xaSbGetVal(low, xaCmodXcmsyms(mod));
  if ((!(hit === null))) {
    return cons(hit, mod);
  } else {
    const pair = xaCmodNextId(mod);
    const sid = head(pair);
    const mod2 = tail(pair);
    const v = tail(tail(tail(mod2)));
    const ntbl = xaSbPut(low, sid, al_at(v, 6n));
    const __th_1 = cons(cons(sid, low), al_at(v, 7n));
    const __th_2 = mapPut(mapPut(v, 6n, ntbl), 7n, __th_1);
    const __th_3 = xaCmodWithV(mod2, __th_2);
    return cons(sid, __th_3);
  }
}

/** Interns a string literal in the module pool, deduplicating static data while preserving emission order. */
export function xaCmodInternStr(sval: unknown, mod: unknown): unknown {
  const hit = xaSbGetVal(sval, xaCmodXcmstrs(mod));
  if ((!(hit === null))) {
    return cons(hit, mod);
  } else {
    const pair = xaCmodNextId(mod);
    const sid = head(pair);
    const mod2 = tail(pair);
    const v = tail(tail(tail(mod2)));
    const ntbl = xaSbPut(sval, sid, al_at(v, 8n));
    const __th_1 = cons(cons(sid, sval), al_at(v, 9n));
    const __th_2 = mapPut(mapPut(v, 8n, ntbl), 9n, __th_1);
    const __th_3 = xaCmodWithV(mod2, __th_2);
    return cons(sid, __th_3);
  }
}

/** Interns a decimal bigint literal string in the module pool for static initialization. */
export function xaCmodInternBig(decstr: unknown, mod: unknown): unknown {
  const hit = xaSbGetVal(decstr, xaCmodXcmbigs(mod));
  if ((!(hit === null))) {
    return cons(hit, mod);
  } else {
    const pair = xaCmodNextId(mod);
    const bid = head(pair);
    const mod2 = tail(pair);
    const v = tail(tail(tail(mod2)));
    const ntbl = xaSbPut(decstr, bid, al_at(v, 10n));
    const __th_1 = cons(cons(bid, decstr), al_at(v, 11n));
    const __th_2 = mapPut(mapPut(v, 10n, ntbl), 11n, __th_1);
    const __th_3 = xaCmodWithV(mod2, __th_2);
    return cons(bid, __th_3);
  }
}

/** Registers a quoted datum in the module's quote table under a fresh id. */
export function xaCmodAddQuote(qval: unknown, mod: unknown): unknown {
  const pair = xaCmodNextId(mod);
  const qid = head(pair);
  const mod2 = tail(pair);
  const v = tail(tail(tail(mod2)));
  const nq = cons(cons(qid, qval), al_at(v, 12n));
  return cons(qid, xaCmodWithV(mod2, mapPut(v, 12n, nq)));
}

/** Checks whether a non-f64 integer fits in Alien's 61-bit signed tagged fixnum range `[-2^60, 2^60 - 1]`. */
export function xaFixnumFits(n: unknown): unknown {
  return (
    al_bool((!f64p(n))) &&
    (al_bool((n >= -1152921504606846976n)) && al_bool((n <= 1152921504606846975n)))
  );
}

/** Builtin table partition (`a*`): maps name to `(arity direct-rt-label closure-rt-label)`. */
export function xaBuiltinInfoA(name: unknown): unknown {
  if (al_equal(name, "at")) {
    return [2n, "rt_b_at", "rt_clo_at"];
  } else if (al_equal(name, "append")) {
    return [-1n, "rt_b_append", "rt_clo_append"];
  } else if (al_equal(name, "append-file")) {
    return [2n, "rt_b_append_file", "rt_clo_append_file"];
  } else if (al_equal(name, "assoc")) {
    return [2n, "rt_b_assoc", "rt_clo_assoc"];
  } else if (al_equal(name, "apply")) {
    return [-1n, "rt_b_apply", "rt_clo_apply"];
  } else if (al_equal(name, "adler32-update")) {
    return [4n, "rt_b_adler32_update", "rt_clo_adler32_update"];
  } else if (al_equal(name, "adler32-combine")) {
    return [3n, "rt_b_adler32_combine", "rt_clo_adler32_combine"];
  } else {
    return xaWordBuiltinInfo(name);
  }
}

/** Builtin table partition (`b*`): byte/bytes primitives mapped to `(arity direct-rt-label closure-rt-label)`. */
export function xaBuiltinInfoB(name: unknown): unknown {
  if (al_equal(name, "byte")) {
    return [2n, "rt_b_char_code_at", "rt_clo_char_code_at"];
  } else if (al_equal(name, "bytes-byte")) {
    return [1n, "rt_b_bytes_byte", "rt_clo_bytes_byte"];
  } else if (al_equal(name, "bytes-u32")) {
    return [1n, "rt_b_bytes_u32", "rt_clo_bytes_u32"];
  } else if (al_equal(name, "bytes-u64")) {
    return [1n, "rt_b_bytes_u64", "rt_clo_bytes_u64"];
  } else if (al_equal(name, "bytes-concat")) {
    return [1n, "rt_b_bytes_concat", "rt_clo_bytes_concat"];
  } else if (al_equal(name, "bytes-patch-u32")) {
    return [3n, "rt_b_bytes_patch_u32", "rt_clo_bytes_patch_u32"];
  } else if (al_equal(name, "bytes-write-file")) {
    return [3n, "rt_b_bytes_write_file", "rt_clo_bytes_write_file"];
  } else if (al_equal(name, "bytes-u32-at")) {
    return [2n, "rt_b_bytes_u32_at", "rt_clo_bytes_u32_at"];
  } else if (al_equal(name, "bytes-u64-at")) {
    return [2n, "rt_b_bytes_u64_at", "rt_clo_bytes_u64_at"];
  } else if (al_equal(name, "bytes-skip-ws")) {
    return [2n, "rt_b_bytes_skip_ws", "rt_clo_bytes_skip_ws"];
  } else if (al_equal(name, "bytes-scan-atom")) {
    return [2n, "rt_b_bytes_scan_atom", "rt_clo_bytes_scan_atom"];
  } else if (al_equal(name, "bytes-find-byte")) {
    return [3n, "rt_b_bytes_find_byte", "rt_clo_bytes_find_byte"];
  } else if (al_equal(name, "bytes-find-non-ascii")) {
    return [2n, "rt_b_bytes_find_non_ascii", "rt_clo_bytes_find_non_ascii"];
  } else if (al_equal(name, "bytes-find-html-special")) {
    return [2n, "rt_b_bytes_find_html_special", "rt_clo_bytes_find_html_special"];
  } else if (al_equal(name, "bytes-find-byte-in")) {
    return [4n, "rt_b_bytes_find_byte_in", "rt_clo_bytes_find_byte_in"];
  } else if (al_equal(name, "bytes-find-json-special")) {
    return [3n, "rt_b_bytes_find_json_special", "rt_clo_bytes_find_json_special"];
  } else if (al_equal(name, "bytes-skip-json-ws")) {
    return [3n, "rt_b_bytes_skip_json_ws", "rt_clo_bytes_skip_json_ws"];
  } else if (al_equal(name, "bytes-span-eq")) {
    return [3n, "rt_b_string_eq_at", "rt_clo_string_eq_at"];
  } else if (al_equal(name, "bytes-crc32c")) {
    return [3n, "rt_b_bytes_crc32c", "rt_clo_bytes_crc32c"];
  } else if (al_equal(name, "bytes-to-i64-vec")) {
    return [3n, "rt_b_bytes_to_i64_vec", "rt_clo_bytes_to_i64_vec"];
  } else if (al_equal(name, "bytes-to-f64-vec")) {
    return [3n, "rt_b_bytes_to_f64_vec", "rt_clo_bytes_to_f64_vec"];
  } else if (al_equal(name, "bytes-to-i32-vec")) {
    return [3n, "rt_b_bytes_to_i32_vec", "rt_clo_bytes_to_i32_vec"];
  } else if (al_equal(name, "bytes-to-f32-vec")) {
    return [3n, "rt_b_bytes_to_f32_vec", "rt_clo_bytes_to_f32_vec"];
  } else if (al_equal(name, "bytes-from-tvec")) {
    return [3n, "rt_b_bytes_from_tvec", "rt_clo_bytes_from_tvec"];
  } else if (al_equal(name, "bytes-i64-at")) {
    return [2n, "rt_b_bytes_i64_at", "rt_clo_bytes_i64_at"];
  } else {
    return xaWordBuiltinInfo(name);
  }
}

/** Builtin table partition (`c*`): cons/list/char/cli primitives mapped to `(arity direct-rt-label closure-rt-label)`. */
export function xaBuiltinInfoC(name: unknown): unknown {
  if (al_equal(name, "cat")) {
    return [-1n, "rt_b_string_append", "rt_clo_string_append"];
  } else if (al_equal(name, "cons")) {
    return [2n, "rt_b_cons", "rt_clo_cons"];
  } else if (al_equal(name, "car")) {
    return [1n, "rt_b_car", "rt_clo_car"];
  } else if (al_equal(name, "cdr")) {
    return [1n, "rt_b_cdr", "rt_clo_cdr"];
  } else if (al_equal(name, "cadr")) {
    return [1n, "rt_b_cadr", "rt_clo_cadr"];
  } else if (al_equal(name, "cddr")) {
    return [1n, "rt_b_cddr", "rt_clo_cddr"];
  } else if (al_equal(name, "caar")) {
    return [1n, "rt_b_caar", "rt_clo_caar"];
  } else if (al_equal(name, "cdar")) {
    return [1n, "rt_b_cdar", "rt_clo_cdar"];
  } else if (al_equal(name, "char-code")) {
    return [1n, "rt_b_char_code", "rt_clo_char_code"];
  } else if (al_equal(name, "char-code-at")) {
    return [2n, "rt_b_char_code_at", "rt_clo_char_code_at"];
  } else if (al_equal(name, "cli-args")) {
    return [0n, "rt_b_cli_args", "rt_clo_cli_args"];
  } else if (al_equal(name, "crc32c-u8-vec")) {
    return [4n, "rt_b_crc32c_u8_vec", "rt_clo_crc32c_u8_vec"];
  } else if (al_equal(name, "crc32c-str")) {
    return [4n, "rt_b_crc32c_str", "rt_clo_crc32c_str"];
  } else if (al_equal(name, "crc32-ieee-u8-vec")) {
    return [4n, "rt_b_crc32_ieee_u8_vec", "rt_clo_crc32_ieee_u8_vec"];
  } else if (al_equal(name, "crc32-ieee-str")) {
    return [4n, "rt_b_crc32_ieee_str", "rt_clo_crc32_ieee_str"];
  } else {
    return xaWordBuiltinInfo(name);
  }
}

/** Builtin table partition (`e*`): equality, element access, and error mapped to runtime labels. */
export function xaBuiltinInfoE(name: unknown): unknown {
  if (al_equal(name, "eq")) {
    return [2n, "rt_b_eq", "rt_clo_eq"];
  } else if (al_equal(name, "equal")) {
    return [2n, "rt_b_equal", "rt_clo_equal"];
  } else if (al_equal(name, "elt")) {
    return [2n, "rt_b_elt", "rt_clo_elt"];
  } else if (al_equal(name, "error")) {
    return [-1n, "rt_b_error", "rt_clo_error"];
  } else if (al_equal(name, "ext-bytes-p")) {
    return [1n, "rt_ext_bytes_p", "rt_clo_ext_bytes_p"];
  } else if (al_equal(name, "ext-bytes-from-str")) {
    return [1n, "rt_ext_bytes_from_str", "rt_clo_ext_bytes_from_str"];
  } else if (al_equal(name, "ext-bytes-len")) {
    return [1n, "rt_ext_bytes_len", "rt_clo_ext_bytes_len"];
  } else if (al_equal(name, "ext-bytes-u8-at")) {
    return [2n, "rt_ext_bytes_u8_at", "rt_clo_ext_bytes_u8_at"];
  } else if (al_equal(name, "ext-bytes-u16-at")) {
    return [2n, "rt_ext_bytes_u16_at", "rt_clo_ext_bytes_u16_at"];
  } else if (al_equal(name, "ext-bytes-u32-at")) {
    return [2n, "rt_ext_bytes_u32_at", "rt_clo_ext_bytes_u32_at"];
  } else if (al_equal(name, "ext-bytes-i64-at")) {
    return [2n, "rt_ext_bytes_i64_at", "rt_clo_ext_bytes_i64_at"];
  } else if (al_equal(name, "ext-bytes-u64-at")) {
    return [2n, "rt_ext_bytes_u64_at", "rt_clo_ext_bytes_u64_at"];
  } else if (al_equal(name, "ext-bytes-slice")) {
    return [3n, "rt_ext_bytes_slice", "rt_clo_ext_bytes_slice"];
  } else if (al_equal(name, "ext-bytes-to-str")) {
    return [3n, "rt_ext_bytes_to_str", "rt_clo_ext_bytes_to_str"];
  } else if (al_equal(name, "ext-bytes-crc32c")) {
    return [4n, "rt_ext_bytes_crc32c", "rt_clo_ext_bytes_crc32c"];
  } else if (al_equal(name, "ext-bytes-eq")) {
    return [2n, "rt_ext_bytes_eq", "rt_clo_ext_bytes_eq"];
  } else if (al_equal(name, "ext-bytes-eq-str-at")) {
    return [3n, "rt_ext_bytes_eq_str_at", "rt_clo_ext_bytes_eq_str_at"];
  } else if (al_equal(name, "ext-bytes-cmp-str-range")) {
    return [4n, "rt_ext_bytes_cmp_str_range", "rt_clo_ext_bytes_cmp_str_range"];
  } else if (al_equal(name, "ext-bytes-f32-dot-at")) {
    return [4n, "rt_ext_bytes_f32_dot_at", "rt_clo_ext_bytes_f32_dot_at"];
  } else if (al_equal(name, "ext-bytes-f32-l2-at")) {
    return [4n, "rt_ext_bytes_f32_l2_at", "rt_clo_ext_bytes_f32_l2_at"];
  } else if (al_equal(name, "ext-bytes-f32-dot-batch")) {
    return [9n, "rt_b_ext_bytes_f32_dot_batch", "rt_clo_ext_bytes_f32_dot_batch"];
  } else if (al_equal(name, "ext-bytes-f32-certify-slab")) {
    return [5n, "rt_b_ext_bytes_f32_certify_slab", "rt_clo_ext_bytes_f32_certify_slab"];
  } else if (al_equal(name, "ext-bytes-f32-beam-search")) {
    return [4n, "rt_b_ext_bytes_f32_beam_search", "rt_clo_ext_bytes_f32_beam_search"];
  } else {
    return null;
  }
}

/** Builtin table partition (`fx*`): tagged fixnum arithmetic, comparisons, and bitwise ops. */
export function xaBuiltinInfoFx(name: unknown): unknown {
  if (al_equal(name, "fx+")) {
    return [2n, "rt_b_fx_add", "rt_clo_fx_add"];
  } else if (al_equal(name, "fx-")) {
    return [-1n, "rt_b_fx_sub_v", "rt_clo_fx_sub"];
  } else if (al_equal(name, "fx*")) {
    return [2n, "rt_b_fx_mul", "rt_clo_fx_mul"];
  } else if (al_equal(name, "fx/")) {
    return [2n, "rt_b_fx_div", "rt_clo_fx_div"];
  } else if (al_equal(name, "fxmod")) {
    return [2n, "rt_b_fx_mod", "rt_clo_fx_mod"];
  } else if (al_equal(name, "fx<")) {
    return [2n, "rt_b_fx_lt", "rt_clo_fx_lt"];
  } else if (al_equal(name, "fx>")) {
    return [2n, "rt_b_fx_gt", "rt_clo_fx_gt"];
  } else if (al_equal(name, "fx<=")) {
    return [2n, "rt_b_fx_le", "rt_clo_fx_le"];
  } else if (al_equal(name, "fx>=")) {
    return [2n, "rt_b_fx_ge", "rt_clo_fx_ge"];
  } else if (al_equal(name, "fx=")) {
    return [2n, "rt_b_fx_eq", "rt_clo_fx_eq"];
  } else if (al_equal(name, "fxand")) {
    return [2n, "rt_b_fxand", "rt_clo_fxand"];
  } else if (al_equal(name, "fxor")) {
    return [2n, "rt_b_fxor", "rt_clo_fxor"];
  } else if (al_equal(name, "fxxor")) {
    return [2n, "rt_b_fxxor", "rt_clo_fxxor"];
  } else if (al_equal(name, "fxshl")) {
    return [2n, "rt_b_fxshl", "rt_clo_fxshl"];
  } else if (al_equal(name, "fxshr")) {
    return [2n, "rt_b_fxshr", "rt_clo_fxshr"];
  } else {
    return xaWordBuiltinInfo(name);
  }
}

/** Builtin table partition (`f64*`): scalar f64 math and unboxed f64-vec SIMD/vector ops. */
export function xaBuiltinInfoF64(name: unknown): unknown {
  if (al_equal(name, "f64-vec-from-list")) {
    return [1n, "rt_b_f64_vec_from_list", "rt_clo_f64_vec_from_list"];
  } else if (al_equal(name, "f64-vec-len")) {
    return [1n, "rt_b_f64_vec_len", "rt_clo_f64_vec_len"];
  } else if (al_equal(name, "f64-vec-ref")) {
    return [2n, "rt_b_f64_vec_ref", "rt_clo_f64_vec_ref"];
  } else if (al_equal(name, "f64-vec-dot")) {
    return [2n, "rt_b_f64_vec_dot", "rt_clo_f64_vec_dot"];
  } else if (al_equal(name, "f64-vec-add")) {
    return [2n, "rt_b_f64_vec_add", "rt_clo_f64_vec_add"];
  } else if (al_equal(name, "f64-vec-mul")) {
    return [2n, "rt_b_f64_vec_mul", "rt_clo_f64_vec_mul"];
  } else if (al_equal(name, "f64-vec-scale")) {
    return [2n, "rt_b_f64_vec_scale", "rt_clo_f64_vec_scale"];
  } else if (al_equal(name, "f64-vec-sum")) {
    return [1n, "rt_b_f64_vec_sum", "rt_clo_f64_vec_sum"];
  } else if (al_equal(name, "f64")) {
    return [1n, "rt_b_f64", "rt_clo_f64"];
  } else if (al_equal(name, "f64->int")) {
    return [1n, "rt_b_f64_to_int", "rt_clo_f64_to_int"];
  } else if (al_equal(name, "f64->str")) {
    return [1n, "rt_b_f64_to_str", "rt_clo_f64_to_str"];
  } else if (al_equal(name, "f64p")) {
    return [1n, "rt_b_f64p", "rt_clo_f64p"];
  } else if (al_equal(name, "f64+")) {
    return [2n, "rt_b_f64_add", "rt_clo_f64_add"];
  } else if (al_equal(name, "f64-")) {
    return [2n, "rt_b_f64_sub", "rt_clo_f64_sub"];
  } else if (al_equal(name, "f64*")) {
    return [2n, "rt_b_f64_mul", "rt_clo_f64_mul"];
  } else if (al_equal(name, "f64/")) {
    return [2n, "rt_b_f64_div", "rt_clo_f64_div"];
  } else if (al_equal(name, "f64sqrt")) {
    return [1n, "rt_b_f64_sqrt", "rt_clo_f64_sqrt"];
  } else if (al_equal(name, "f64-floor")) {
    return [1n, "rt_b_f64_floor", "rt_clo_f64_floor"];
  } else if (al_equal(name, "f64-ceil")) {
    return [1n, "rt_b_f64_ceil", "rt_clo_f64_ceil"];
  } else if (al_equal(name, "f64-trunc")) {
    return [1n, "rt_b_f64_trunc", "rt_clo_f64_trunc"];
  } else if (al_equal(name, "f64-fma")) {
    return [3n, "rt_b_f64_fma", "rt_clo_f64_fma"];
  } else if (al_equal(name, "f64<")) {
    return [2n, "rt_b_f64_lt", "rt_clo_f64_lt"];
  } else if (al_equal(name, "f64>")) {
    return [2n, "rt_b_f64_gt", "rt_clo_f64_gt"];
  } else if (al_equal(name, "f64=")) {
    return [2n, "rt_b_f64_eq", "rt_clo_f64_eq"];
  } else if (al_equal(name, "f64-vec-axpy")) {
    return [3n, "rt_b_f64_vec_axpy", "rt_clo_f64_vec_axpy"];
  } else if (al_equal(name, "f64-vec-set")) {
    return [3n, "rt_b_f64_vec_set", "rt_clo_f64_vec_set"];
  } else if (al_equal(name, "f64-vecp")) {
    return [1n, "rt_b_f64_vecp", "rt_clo_f64_vecp"];
  } else if (al_equal(name, "f64-vec-filter-sel")) {
    return [5n, "rt_b_f64_vec_filter_sel", "rt_clo_f64_vec_filter_sel"];
  } else if (al_equal(name, "f64-vec-scatter-add")) {
    return [5n, "rt_b_f64_vec_scatter_add", "rt_clo_f64_vec_scatter_add"];
  } else if (al_equal(name, "f64-vec-mul-add1")) {
    return [3n, "rt_b_f64_vec_mul_add1", "rt_clo_f64_vec_mul_add1"];
  } else if (al_equal(name, "f64-vec-scatter-add2")) {
    return [6n, "rt_b_f64_vec_scatter_add2", "rt_clo_f64_vec_scatter_add2"];
  } else if (al_equal(name, "f64-vec-dot-sel")) {
    return [3n, "rt_b_f64_vec_dot_sel", "rt_clo_f64_vec_dot_sel"];
  } else if (al_equal(name, "f64-vec-mask-filter")) {
    return [6n, "rt_b_f64_vec_mask_filter", "rt_clo_f64_vec_mask_filter"];
  } else if (al_equal(name, "f64-vec-mask-dot")) {
    return [4n, "rt_b_f64_vec_mask_dot", "rt_clo_f64_vec_mask_dot"];
  } else if (al_equal(name, "f64-beam-reset")) {
    return [4n, "rt_b_f64_beam_reset", "rt_clo_f64_beam_reset"];
  } else if (al_equal(name, "f64-beam-merge")) {
    return [7n, "rt_b_f64_beam_merge", "rt_clo_f64_beam_merge"];
  } else if (al_equal(name, "f64-beam-pop")) {
    return [2n, "rt_b_f64_beam_pop", "rt_clo_f64_beam_pop"];
  } else if (al_equal(name, "f64-beam-sort")) {
    return [3n, "rt_b_f64_beam_sort", "rt_clo_f64_beam_sort"];
  } else {
    return xaWordBuiltinInfo(name);
  }
}

/** Builtin table partition (`f32*`): binary32 arithmetic and unboxed vector operations. */
export function xaBuiltinInfoF32(name: unknown): unknown {
  if (al_equal(name, "f32-fma")) {
    return [3n, "rt_b_f32_fma", "rt_clo_f32_fma"];
  } else if (al_equal(name, "f32-vec-make")) {
    return [2n, "rt_b_f32_vec_make", "rt_clo_f32_vec_make"];
  } else if (al_equal(name, "f32-vec-from-list")) {
    return [1n, "rt_b_f32_vec_from_list", "rt_clo_f32_vec_from_list"];
  } else if (al_equal(name, "f32-vecp")) {
    return [1n, "rt_b_f32_vecp", "rt_clo_f32_vecp"];
  } else if (al_equal(name, "f32-vec-len")) {
    return [1n, "rt_b_f32_vec_len", "rt_clo_f32_vec_len"];
  } else if (al_equal(name, "f32-vec-ref")) {
    return [2n, "rt_b_f32_vec_ref", "rt_clo_f32_vec_ref"];
  } else if (al_equal(name, "f32-vec-set")) {
    return [3n, "rt_b_f32_vec_set", "rt_clo_f32_vec_set"];
  } else if (al_equal(name, "f32-vec-dot")) {
    return [2n, "rt_b_f32_vec_dot", "rt_clo_f32_vec_dot"];
  } else if (al_equal(name, "f32-vec-add")) {
    return [2n, "rt_b_f32_vec_add", "rt_clo_f32_vec_add"];
  } else if (al_equal(name, "f32-vec-scale")) {
    return [2n, "rt_b_f32_vec_scale", "rt_clo_f32_vec_scale"];
  } else if (al_equal(name, "f32-vec-sum")) {
    return [1n, "rt_b_f32_vec_sum", "rt_clo_f32_vec_sum"];
  } else if (al_equal(name, "f32-vec-dot-batch")) {
    return [8n, "rt_b_f32_vec_dot_batch", "rt_clo_f32_vec_dot_batch"];
  } else if (al_equal(name, "f32-vec-dot-rows")) {
    return [7n, "rt_b_f32_vec_dot_rows", "rt_clo_f32_vec_dot_rows"];
  } else if (al_equal(name, "f32-vec-dot-at")) {
    return [5n, "rt_b_f32_vec_dot_at", "rt_clo_f32_vec_dot_at"];
  } else if (al_equal(name, "f32-beam-step")) {
    return [10n, "rt_b_f32_beam_step", "rt_clo_f32_beam_step"];
  } else if (al_equal(name, "f32-beam-search")) {
    return [10n, "rt_b_f32_beam_search", "rt_clo_f32_beam_search"];
  } else if (al_equal(name, "f32-vec-rng-select")) {
    return [10n, "rt_b_f32_vec_rng_select", "rt_clo_f32_vec_rng_select"];
  } else {
    return xaWordBuiltinInfo(name);
  }
}

/** Builtin table partition (`ffi-*`): foreign memory and null-pointer primitives. */
export function xaBuiltinInfoFfi(name: unknown): unknown {
  if (al_equal(name, "ffi-null-ptr")) {
    return [0n, "rt_ffi_null_ptr", "rt_clo_ffi_null_ptr"];
  } else if (al_equal(name, "ffi-ptr-null?")) {
    return [1n, "rt_ffi_ptr_null_p", "rt_clo_ffi_ptr_null_p"];
  } else if (al_equal(name, "ffi-ptr-add")) {
    return [2n, "rt_ffi_ptr_add", "rt_clo_ffi_ptr_add"];
  } else if (al_equal(name, "ffi-read-bytes")) {
    return [2n, "rt_ffi_read_bytes", "rt_clo_ffi_read_bytes"];
  } else if (al_equal(name, "ffi-write-bytes")) {
    return [3n, "rt_ffi_write_bytes", "rt_clo_ffi_write_bytes"];
  } else if (al_equal(name, "ffi-read-str")) {
    return [2n, "rt_ffi_read_str", "rt_clo_ffi_read_str"];
  } else if (al_equal(name, "ffi-read-cstr")) {
    return [2n, "rt_ffi_read_cstr", "rt_clo_ffi_read_cstr"];
  } else if (al_equal(name, "ffi-read-i64")) {
    return [2n, "rt_ffi_read_i64", "rt_clo_ffi_read_i64"];
  } else if (al_equal(name, "ffi-read-i64-fx")) {
    return [2n, "rt_ffi_read_i64_fx", "rt_clo_ffi_read_i64_fx"];
  } else if (al_equal(name, "ffi-write-i64")) {
    return [3n, "rt_ffi_write_i64", "rt_clo_ffi_write_i64"];
  } else if (al_equal(name, "ffi-read-i32")) {
    return [2n, "rt_ffi_read_i32", "rt_clo_ffi_read_i32"];
  } else if (al_equal(name, "ffi-read-u32")) {
    return [2n, "rt_ffi_read_u32", "rt_clo_ffi_read_u32"];
  } else if (al_equal(name, "ffi-write-i32")) {
    return [3n, "rt_ffi_write_i32", "rt_clo_ffi_write_i32"];
  } else if (al_equal(name, "ffi-read-f64")) {
    return [2n, "rt_ffi_read_f64", "rt_clo_ffi_read_f64"];
  } else if (al_equal(name, "ffi-write-f64")) {
    return [3n, "rt_ffi_write_f64", "rt_clo_ffi_write_f64"];
  } else if (al_equal(name, "ffi-read-f32")) {
    return [2n, "rt_ffi_read_f32", "rt_clo_ffi_read_f32"];
  } else if (al_equal(name, "ffi-write-f32")) {
    return [3n, "rt_ffi_write_f32", "rt_clo_ffi_write_f32"];
  } else if (al_equal(name, "ffi-read-u32-be")) {
    return [2n, "rt_ffi_read_u32_be", "rt_clo_ffi_read_u32_be"];
  } else if (al_equal(name, "ffi-write-u32-be")) {
    return [3n, "rt_ffi_write_u32_be", "rt_clo_ffi_write_u32_be"];
  } else if (al_equal(name, "ffi-read-u64-be")) {
    return [2n, "rt_ffi_read_u64_be", "rt_clo_ffi_read_u64_be"];
  } else if (al_equal(name, "ffi-write-u64-be")) {
    return [3n, "rt_ffi_write_u64_be", "rt_clo_ffi_write_u64_be"];
  } else if (al_equal(name, "ffi-alloc-buf")) {
    return [1n, "rt_ffi_alloc_buf", "rt_clo_ffi_alloc_buf"];
  } else if (al_equal(name, "ffi-free-buf")) {
    return [2n, "rt_ffi_free_buf", "rt_clo_ffi_free_buf"];
  } else if (al_equal(name, "ffi-state-get")) {
    return [0n, "rt_ffi_state_get", "rt_clo_ffi_state_get"];
  } else if (al_equal(name, "ffi-state-set")) {
    return [1n, "rt_ffi_state_set", "rt_clo_ffi_state_set"];
  } else if (al_equal(name, "ffi-handle-new")) {
    return [1n, "rt_ffi_handle_new", "rt_clo_ffi_handle_new"];
  } else if (al_equal(name, "ffi-handle-get")) {
    return [1n, "rt_ffi_handle_get", "rt_clo_ffi_handle_get"];
  } else if (al_equal(name, "ffi-handle-set")) {
    return [2n, "rt_ffi_handle_set", "rt_clo_ffi_handle_set"];
  } else if (al_equal(name, "ffi-handle-take")) {
    return [1n, "rt_ffi_handle_take", "rt_clo_ffi_handle_take"];
  } else if (al_equal(name, "ffi-handle-put")) {
    return [2n, "rt_ffi_handle_put", "rt_clo_ffi_handle_put"];
  } else if (al_equal(name, "ffi-handle-poison")) {
    return [1n, "rt_ffi_handle_poison", "rt_clo_ffi_handle_poison"];
  } else if (al_equal(name, "ffi-handle-free")) {
    return [1n, "rt_ffi_handle_free", "rt_clo_ffi_handle_free"];
  } else if (al_equal(name, "ffi-handle-valid-p")) {
    return [1n, "rt_ffi_handle_valid_p", "rt_clo_ffi_handle_valid_p"];
  } else if (al_equal(name, "ffi-ext-bytes-wrap")) {
    return [1n, "rt_ffi_ext_bytes_wrap", "rt_clo_ffi_ext_bytes_wrap"];
  } else if (al_equal(name, "ffi-secret-alloc")) {
    return [1n, "rt_ffi_secret_alloc", "rt_clo_ffi_secret_alloc"];
  } else if (al_equal(name, "ffi-zeroize!")) {
    return [2n, "rt_ffi_zeroize", "rt_clo_ffi_zeroize"];
  } else if (al_equal(name, "ffi-read-u8")) {
    return [2n, "rt_ffi_read_u8", "rt_clo_ffi_read_u8"];
  } else if (al_equal(name, "ffi-write-u8")) {
    return [3n, "rt_ffi_write_u8", "rt_clo_ffi_write_u8"];
  } else if (al_equal(name, "ffi-memcpy")) {
    return [3n, "rt_ffi_memcpy", "rt_clo_ffi_memcpy"];
  } else if (al_equal(name, "ffi-find-json-special")) {
    return [3n, "rt_ffi_find_json_special", "rt_clo_ffi_find_json_special"];
  } else if (al_equal(name, "ffi-skip-json-ws")) {
    return [3n, "rt_ffi_skip_json_ws", "rt_clo_ffi_skip_json_ws"];
  } else if (al_equal(name, "ffi-memset")) {
    return [3n, "rt_ffi_memset", "rt_clo_ffi_memset"];
  } else if (al_equal(name, "ffi-span-eq")) {
    return [3n, "rt_ffi_span_eq", "rt_clo_ffi_span_eq"];
  } else if (al_equal(name, "ffi-copy-at")) {
    return [5n, "rt_ffi_copy_at", "rt_clo_ffi_copy_at"];
  } else if (al_equal(name, "ffi-scan-copy-json-str")) {
    return [6n, "rt_ffi_scan_copy_json_str", "rt_clo_ffi_scan_copy_json_str"];
  } else if (al_equal(name, "ffi-parse-i64-to")) {
    return [5n, "rt_ffi_parse_i64_to", "rt_clo_ffi_parse_i64_to"];
  } else if (al_equal(name, "ffi-parse-f64-to")) {
    return [5n, "rt_ffi_parse_f64_to", "rt_clo_ffi_parse_f64_to"];
  } else if (al_equal(name, "ffi-memeq")) {
    return [5n, "rt_ffi_memeq", "rt_clo_ffi_memeq"];
  } else if (al_equal(name, "ffi-read-leb128-to")) {
    return [5n, "rt_ffi_read_leb128_to", "rt_clo_ffi_read_leb128_to"];
  } else if (al_equal(name, "ffi-read-zigzag-to")) {
    return [5n, "rt_ffi_read_zigzag_to", "rt_clo_ffi_read_zigzag_to"];
  } else if (al_equal(name, "ffi-read-zigzag-array")) {
    return [5n, "rt_ffi_read_zigzag_array", "rt_clo_ffi_read_zigzag_array"];
  } else if (al_equal(name, "ffi-write-leb128")) {
    return [4n, "rt_ffi_write_leb128", "rt_clo_ffi_write_leb128"];
  } else if (al_equal(name, "ffi-write-zigzag")) {
    return [4n, "rt_ffi_write_zigzag", "rt_clo_ffi_write_zigzag"];
  } else if (al_equal(name, "ffi-write-i64-dec")) {
    return [4n, "rt_ffi_write_i64_dec", "rt_clo_ffi_write_i64_dec"];
  } else if (al_equal(name, "ffi-write-zigzag-from")) {
    return [5n, "rt_ffi_write_zigzag_from", "rt_clo_ffi_write_zigzag_from"];
  } else if (al_equal(name, "ffi-write-zigzag-array")) {
    return [5n, "rt_ffi_write_zigzag_array", "rt_clo_ffi_write_zigzag_array"];
  } else if (al_equal(name, "ffi-read-f64-vec")) {
    return [2n, "rt_ffi_read_f64_vec", "rt_clo_ffi_read_f64_vec"];
  } else if (al_equal(name, "ffi-read-f64-vec-into!")) {
    return [3n, "rt_ffi_read_f64_vec_into", "rt_clo_ffi_read_f64_vec_into"];
  } else if (al_equal(name, "ffi-write-f64-vec")) {
    return [3n, "rt_ffi_write_f64_vec", "rt_clo_ffi_write_f64_vec"];
  } else if (al_equal(name, "ffi-read-i64-vec")) {
    return [2n, "rt_ffi_read_i64_vec", "rt_clo_ffi_read_i64_vec"];
  } else if (al_equal(name, "ffi-write-i64-vec")) {
    return [3n, "rt_ffi_write_i64_vec", "rt_clo_ffi_write_i64_vec"];
  } else if (al_equal(name, "ffi-f64-dot-ptr")) {
    return [3n, "rt_ffi_f64_dot_ptr", "rt_clo_ffi_f64_dot_ptr"];
  } else if (al_equal(name, "ffi-f64-dot-norm-ptr")) {
    return [3n, "rt_ffi_f64_dot_norm_ptr", "rt_clo_ffi_f64_dot_norm_ptr"];
  } else {
    return null;
  }
}

/** Second-char dispatcher for `f*` builtins (`fx*`, `f64*`, `f32*`, `ffi-*`, function/future/format/force). */
export function xaBuiltinInfoF(name: unknown): unknown {
  if ((al_len(name) < 2n)) {
    return null;
  } else {
    switch (al_at(name, 1n)) {
      case 102n:
      {
        return xaBuiltinInfoFfi(name);
      }
      case 120n:
      {
        return xaBuiltinInfoFx(name);
      }
      case 54n:
      {
        return xaBuiltinInfoF64(name);
      }
      case 51n:
      {
        return xaBuiltinInfoF32(name);
      }
      case 49n:
      {
        return xaWordBuiltinInfo(name);
      }
      case 117n:
      {
        if (al_equal(name, "functionp")) {
          return [1n, "rt_b_functionp", "rt_clo_functionp"];
        } else if (al_equal(name, "funcall")) {
          return [-1n, "rt_b_funcall", "rt_clo_funcall"];
        } else if (al_equal(name, "futurep")) {
          return [1n, "rt_b_futurep", "rt_clo_futurep"];
        } else {
          return null;
        }
      }
      case 100n:
      {
        return xaBuiltinInfoFd(name);
      }
      case 105n:
      {
        if (al_equal(name, "fixnump")) {
          return [1n, "rt_b_fixnump", "rt_clo_fixnump"];
        } else {
          return null;
        }
      }
      case 111n:
      {
        if (al_equal(name, "format-sexp")) {
          return [1n, "rt_b_format_sexp", "rt_clo_format_sexp"];
        } else if (al_equal(name, "format-program")) {
          return [1n, "rt_b_format_program", "rt_clo_format_program"];
        } else if (al_equal(name, "force")) {
          return [1n, "rt_b_force", "rt_clo_force"];
        } else {
          return null;
        }
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Builtin table partition for `fd-*` file descriptor I/O builtins. */
export function xaBuiltinInfoFd(name: unknown): unknown {
  if (al_equal(name, "fd-open")) {
    return [3n, "rt_b_fd_open", "rt_clo_fd_open"];
  } else if (al_equal(name, "fd-close")) {
    return [1n, "rt_b_fd_close", "rt_clo_fd_close"];
  } else if (al_equal(name, "fd-size")) {
    return [1n, "rt_b_fd_size", "rt_clo_fd_size"];
  } else if (al_equal(name, "fd-pread")) {
    return [3n, "rt_b_fd_pread", "rt_clo_fd_pread"];
  } else if (al_equal(name, "fd-pwrite")) {
    return [3n, "rt_b_fd_pwrite", "rt_clo_fd_pwrite"];
  } else if (al_equal(name, "fd-write-append")) {
    return [2n, "rt_b_fd_write_append", "rt_clo_fd_write_append"];
  } else if (al_equal(name, "fd-pread-u8")) {
    return [3n, "rt_b_fd_pread_u8", "rt_clo_fd_pread_u8"];
  } else if (al_equal(name, "fd-pwrite-u8")) {
    return [5n, "rt_b_fd_pwrite_u8", "rt_clo_fd_pwrite_u8"];
  } else if (al_equal(name, "fd-pwrite-u8-slice")) {
    return [5n, "rt_b_fd_pwrite_u8", "rt_clo_fd_pwrite_u8_slice"];
  } else if (al_equal(name, "fd-fdatasync")) {
    return [1n, "rt_b_fd_fdatasync", "rt_clo_fd_fdatasync"];
  } else if (al_equal(name, "fd-ftruncate")) {
    return [2n, "rt_b_fd_ftruncate", "rt_clo_fd_ftruncate"];
  } else if (al_equal(name, "fd-fallocate")) {
    return [3n, "rt_b_fd_fallocate", "rt_clo_fd_fallocate"];
  } else if (al_equal(name, "fd-fallocate-keep-size")) {
    return [3n, "rt_b_fd_fallocate_keep_size", "rt_clo_fd_fallocate_keep_size"];
  } else if (al_equal(name, "fd-fsync-dir")) {
    return [1n, "rt_b_fd_fsync_dir", "rt_clo_fd_fsync_dir"];
  } else if (al_equal(name, "fd-flock")) {
    return [2n, "rt_b_fd_flock", "rt_clo_fd_flock"];
  } else if (al_equal(name, "fd-mmap-ro")) {
    return [3n, "rt_b_fd_mmap_ro", "rt_clo_fd_mmap_ro"];
  } else if (al_equal(name, "fd-munmap")) {
    return [1n, "rt_b_fd_munmap", "rt_clo_fd_munmap"];
  } else if (al_equal(name, "fd-mmap-len")) {
    return [1n, "rt_b_fd_mmap_len", "rt_clo_fd_mmap_len"];
  } else if (al_equal(name, "fd-mmap-read-u8")) {
    return [3n, "rt_b_fd_mmap_read_u8", "rt_clo_fd_mmap_read_u8"];
  } else if (al_equal(name, "fd-mmap-read-i64")) {
    return [2n, "rt_b_fd_mmap_read_i64", "rt_clo_fd_mmap_read_i64"];
  } else if (al_equal(name, "fd-mmap-read-i64-vec")) {
    return [3n, "rt_b_fd_mmap_read_i64_vec", "rt_clo_fd_mmap_read_i64_vec"];
  } else if (al_equal(name, "fd-mmap-read-f64-vec")) {
    return [3n, "rt_b_fd_mmap_read_f64_vec", "rt_clo_fd_mmap_read_f64_vec"];
  } else if (al_equal(name, "fd-mmap-read-i32-vec")) {
    return [3n, "rt_b_fd_mmap_read_i32_vec", "rt_clo_fd_mmap_read_i32_vec"];
  } else if (al_equal(name, "fd-mmap-read-f32-vec")) {
    return [3n, "rt_b_fd_mmap_read_f32_vec", "rt_clo_fd_mmap_read_f32_vec"];
  } else {
    return null;
  }
}

/** Builtin table partition (`m*`): HAMT map, actor monitor, mmap, and list member ops. */
export function xaBuiltinInfoM(name: unknown): unknown {
  if (al_equal(name, "mod")) {
    return [2n, "rt_mod2", "rt_clo_mod"];
  } else if (al_equal(name, "member")) {
    return [2n, "rt_b_member", "rt_clo_member"];
  } else if (al_equal(name, "make-map")) {
    return [0n, "rt_b_make_map", "rt_clo_make_map"];
  } else if (al_equal(name, "map")) {
    return [-1n, "rt_b_map_new", "rt_clo_map"];
  } else if (al_equal(name, "make-pid")) {
    return [2n, "rt_b_make_pid", "rt_clo_make_pid"];
  } else if (al_equal(name, "map-get")) {
    return [2n, "rt_b_map_get", "rt_clo_map_get"];
  } else if (al_equal(name, "map-put")) {
    return [3n, "rt_b_map_put", "rt_clo_map_put"];
  } else if (al_equal(name, "map-has")) {
    return [2n, "rt_b_map_has", "rt_clo_map_has"];
  } else if (al_equal(name, "map-del")) {
    return [2n, "rt_b_map_del", "rt_clo_map_del"];
  } else if (al_equal(name, "map-len")) {
    return [1n, "rt_b_map_len", "rt_clo_map_len"];
  } else if (al_equal(name, "mut-bytes-p")) {
    return [1n, "rt_mut_bytes_p", "rt_clo_mut_bytes_p"];
  } else if (al_equal(name, "mut-bytes-len")) {
    return [1n, "rt_mut_bytes_len", "rt_clo_mut_bytes_len"];
  } else if (al_equal(name, "mut-bytes-u8-at")) {
    return [2n, "rt_mut_bytes_u8_at", "rt_clo_mut_bytes_u8_at"];
  } else if (al_equal(name, "mut-bytes-u16-at")) {
    return [2n, "rt_mut_bytes_u16_at", "rt_clo_mut_bytes_u16_at"];
  } else if (al_equal(name, "mut-bytes-u32-at")) {
    return [2n, "rt_mut_bytes_u32_at", "rt_clo_mut_bytes_u32_at"];
  } else if (al_equal(name, "mut-bytes-i64-at")) {
    return [2n, "rt_mut_bytes_i64_at", "rt_clo_mut_bytes_i64_at"];
  } else if (al_equal(name, "mut-bytes-set-u8!")) {
    return [3n, "rt_mut_bytes_set_u8", "rt_clo_mut_bytes_set_u8"];
  } else if (al_equal(name, "mut-bytes-set-u16!")) {
    return [3n, "rt_mut_bytes_set_u16", "rt_clo_mut_bytes_set_u16"];
  } else if (al_equal(name, "mut-bytes-set-u32!")) {
    return [3n, "rt_mut_bytes_set_u32", "rt_clo_mut_bytes_set_u32"];
  } else if (al_equal(name, "mut-bytes-set-i64!")) {
    return [3n, "rt_mut_bytes_set_i64", "rt_clo_mut_bytes_set_i64"];
  } else if (al_equal(name, "mut-bytes-fill!")) {
    return [4n, "rt_mut_bytes_fill", "rt_clo_mut_bytes_fill"];
  } else if (al_equal(name, "mut-bytes-copy-from!")) {
    return [5n, "rt_mut_bytes_copy_from", "rt_clo_mut_bytes_copy_from"];
  } else if (al_equal(name, "mut-bytes-swizzle4!")) {
    return [6n, "rt_mut_bytes_swizzle4", "rt_clo_mut_bytes_swizzle4"];
  } else if (al_equal(name, "mut-bytes-color-conv!")) {
    return [9n, "rt_mut_bytes_color_conv", "rt_clo_mut_bytes_color_conv"];
  } else if (al_equal(name, "mut-bytes-png-unfilter-row!")) {
    return [9n, "rt_mut_bytes_png_unfilter", "rt_clo_mut_bytes_png_unfilter"];
  } else if (al_equal(name, "mut-bytes-yuv420-to-rgba!")) {
    return [9n, "rt_mut_bytes_yuv420_to_rgba", "rt_clo_mut_bytes_yuv420_to_rgba"];
  } else if (al_equal(name, "map-keys")) {
    return [1n, "rt_b_map_keys", "rt_clo_map_keys"];
  } else if (al_equal(name, "mapp")) {
    return [1n, "rt_b_mapp", "rt_clo_mapp"];
  } else if (al_equal(name, "map-from-pairs")) {
    return [1n, "rt_b_map_from_pairs", "rt_clo_map_from_pairs"];
  } else if (al_equal(name, "map-merge")) {
    return [2n, "rt_b_map_merge", "rt_clo_map_merge"];
  } else if (al_equal(name, "map-fold")) {
    return [3n, "rt_b_map_fold", "rt_clo_map_fold"];
  } else if (al_equal(name, "monitor")) {
    return [1n, "rt_b_monitor", "rt_clo_monitor"];
  } else if (al_equal(name, "mmap-file")) {
    return [1n, "rt_b_mmap_file", "rt_clo_mmap_file"];
  } else {
    return null;
  }
}

/** Builtin table partition (`n*`): null/not/number predicates, nth, and distributed node ops. */
export function xaBuiltinInfoN(name: unknown): unknown {
  if (al_equal(name, "null")) {
    return [1n, "rt_b_null", "rt_clo_null"];
  } else if (al_equal(name, "not")) {
    return [1n, "rt_b_not", "rt_clo_not"];
  } else if (al_equal(name, "numberp")) {
    return [1n, "rt_b_numberp", "rt_clo_numberp"];
  } else if (al_equal(name, "nth")) {
    return [2n, "rt_b_nth", "rt_clo_nth"];
  } else if (al_equal(name, "number-to-string")) {
    return [1n, "rt_b_number_to_string", "rt_clo_number_to_string"];
  } else if (al_equal(name, "node-listen")) {
    return [2n, "rt_b_node_listen", "rt_clo_node_listen"];
  } else if (al_equal(name, "node-connect")) {
    return [3n, "rt_b_node_connect", "rt_clo_node_connect"];
  } else {
    return null;
  }
}

/** Builtin table partition (`p*`): pair/pid predicates, I/O print, parallel map/fold, and Lisp parser. */
export function xaBuiltinInfoP(name: unknown): unknown {
  if (al_equal(name, "put")) {
    return [3n, "rt_b_put", "rt_clo_put"];
  } else if (al_equal(name, "pairp")) {
    return [1n, "rt_b_pairp", "rt_clo_pairp"];
  } else if (al_equal(name, "print")) {
    return [-1n, "rt_b_print", "rt_clo_print"];
  } else if (al_equal(name, "print-err")) {
    return [-1n, "rt_b_print_err", "rt_clo_print_err"];
  } else if (al_equal(name, "pidp")) {
    return [1n, "rt_b_pidp", "rt_clo_pidp"];
  } else if (al_equal(name, "pmap")) {
    return [2n, "rt_b_pmap", "rt_clo_pmap"];
  } else if (al_equal(name, "pmap-vec")) {
    return [2n, "rt_b_pmap_vec", "rt_clo_pmap_vec"];
  } else if (al_equal(name, "pfold")) {
    return [4n, "rt_b_pfold", "rt_clo_pfold"];
  } else if (al_equal(name, "parse-lisp")) {
    return [1n, "rt_b_parse_lisp", "rt_clo_parse_lisp"];
  } else if (al_equal(name, "proc-spawn")) {
    return [1n, "rt_b_proc_spawn", "rt_clo_proc_spawn"];
  } else if (al_equal(name, "proc-write")) {
    return [2n, "rt_b_proc_write", "rt_clo_proc_write"];
  } else if (al_equal(name, "proc-read-line")) {
    return [1n, "rt_b_proc_read_line", "rt_clo_proc_read_line"];
  } else if (al_equal(name, "proc-wait")) {
    return [1n, "rt_b_proc_wait", "rt_clo_proc_wait"];
  } else {
    return null;
  }
}

/** Builtin table partition (`r*`): list reverse, file/stdin reads, and actor mailbox recv. */
export function xaBuiltinInfoR(name: unknown): unknown {
  if (al_equal(name, "reverse")) {
    return [1n, "rt_b_reverse", "rt_clo_reverse"];
  } else if (al_equal(name, "read-file")) {
    return [1n, "rt_b_read_file", "rt_clo_read_file"];
  } else if (al_equal(name, "read-line")) {
    return [0n, "rt_b_read_line", "rt_clo_read_line"];
  } else if (al_equal(name, "recv")) {
    return [0n, "rt_b_recv", "rt_clo_recv"];
  } else if (al_equal(name, "recv-timeout")) {
    return [1n, "rt_b_recv_timeout", "rt_clo_recv_timeout"];
  } else {
    return null;
  }
}

/** Builtin table partition (`st*`): string inspection, search, join, and conversion primitives. */
export function xaBuiltinInfoSt(name: unknown): unknown {
  if (al_equal(name, "strbuf-new")) {
    return [1n, "rt_b_strbuf_new", "rt_clo_strbuf_new"];
  } else if (al_equal(name, "strbufp")) {
    return [1n, "rt_b_strbufp", "rt_clo_strbufp"];
  } else if (al_equal(name, "strbuf-len")) {
    return [1n, "rt_b_strbuf_len", "rt_clo_strbuf_len"];
  } else if (al_equal(name, "strbuf-push-byte!")) {
    return [2n, "rt_b_strbuf_push_byte", "rt_clo_strbuf_push_byte"];
  } else if (al_equal(name, "strbuf-push-str!")) {
    return [2n, "rt_b_strbuf_push_str", "rt_clo_strbuf_push_str"];
  } else if (al_equal(name, "strbuf-push-slice!")) {
    return [4n, "rt_b_strbuf_push_slice", "rt_clo_strbuf_push_slice"];
  } else if (al_equal(name, "strbuf-push-backref!")) {
    return [3n, "rt_b_strbuf_push_backref", "rt_clo_strbuf_push_backref"];
  } else if (al_equal(name, "strbuf-push-i64!")) {
    return [2n, "rt_b_strbuf_push_i64", "rt_clo_strbuf_push_i64"];
  } else if (al_equal(name, "strbuf-to-str")) {
    return [1n, "rt_b_strbuf_to_str", "rt_clo_strbuf_to_str"];
  } else if (al_equal(name, "strbuf-clear!")) {
    return [1n, "rt_b_strbuf_clear", "rt_clo_strbuf_clear"];
  } else if (al_equal(name, "str")) {
    return [1n, "rt_b_str", "rt_clo_str"];
  } else if (al_equal(name, "stringp")) {
    return [1n, "rt_b_stringp", "rt_clo_stringp"];
  } else if (al_equal(name, "string-length")) {
    return [1n, "rt_b_string_length", "rt_clo_string_length"];
  } else if (al_equal(name, "string-ref")) {
    return [2n, "rt_b_string_ref", "rt_clo_string_ref"];
  } else if (al_equal(name, "string-append")) {
    return [-1n, "rt_b_string_append", "rt_clo_string_append"];
  } else if (al_equal(name, "string-downcase")) {
    return [1n, "rt_b_string_downcase", "rt_clo_string_downcase"];
  } else if (al_equal(name, "string-to-symbol")) {
    return [1n, "rt_b_string_to_symbol", "rt_clo_string_to_symbol"];
  } else if (al_equal(name, "string-to-number")) {
    return [1n, "rt_b_string_to_number", "rt_clo_string_to_number"];
  } else if (al_equal(name, "string-eq-at")) {
    return [3n, "rt_b_string_eq_at", "rt_clo_string_eq_at"];
  } else if (al_equal(name, "string-find")) {
    return [3n, "rt_b_string_find", "rt_clo_string_find"];
  } else if (al_equal(name, "string-join")) {
    return [2n, "rt_b_string_join", "rt_clo_string_join"];
  } else {
    return xaWordBuiltinInfo(name);
  }
}

/** Builtin table partition (`sy*`): symbol conversions and Linux filesystem/process syscalls. */
export function xaBuiltinInfoSy(name: unknown): unknown {
  if (al_equal(name, "sym")) {
    return [1n, "rt_b_sym", "rt_clo_sym"];
  } else if (al_equal(name, "symbolp")) {
    return [1n, "rt_b_symbolp", "rt_clo_symbolp"];
  } else if (al_equal(name, "symbol-to-string")) {
    return [1n, "rt_b_symbol_to_string", "rt_clo_symbol_to_string"];
  } else if (al_equal(name, "sys-argv")) {
    return [0n, "rt_b_sys_argv", "rt_clo_sys_argv"];
  } else if (al_equal(name, "sys-stat")) {
    return [1n, "rt_b_sys_stat", "rt_clo_sys_stat"];
  } else if (al_equal(name, "sys-random-bytes")) {
    return [1n, "rt_b_sys_random_bytes", "rt_clo_sys_random_bytes"];
  } else if (al_equal(name, "sys-lstat")) {
    return [1n, "rt_b_sys_lstat", "rt_clo_sys_lstat"];
  } else if (al_equal(name, "sys-readlink")) {
    return [1n, "rt_b_sys_readlink", "rt_clo_sys_readlink"];
  } else if (al_equal(name, "sys-getcwd")) {
    return [0n, "rt_b_sys_getcwd", "rt_clo_sys_getcwd"];
  } else if (al_equal(name, "sys-mkdir")) {
    return [1n, "rt_b_sys_mkdir", "rt_clo_sys_mkdir"];
  } else if (al_equal(name, "sys-rename")) {
    return [2n, "rt_b_sys_rename", "rt_clo_sys_rename"];
  } else if (al_equal(name, "sys-unlink")) {
    return [1n, "rt_b_sys_unlink", "rt_clo_sys_unlink"];
  } else if (al_equal(name, "sys-time-ns")) {
    return [0n, "rt_b_sys_time_ns", "rt_clo_sys_time_ns"];
  } else if (al_equal(name, "sys-wall-seconds")) {
    return [0n, "rt_b_sys_wall_seconds", "rt_clo_sys_wall_seconds"];
  } else if (al_equal(name, "sys-readdir")) {
    return [1n, "rt_b_sys_readdir", "rt_clo_sys_readdir"];
  } else if (al_equal(name, "sys-exec")) {
    return [2n, "rt_b_sys_exec", "rt_clo_sys_exec"];
  } else if (al_equal(name, "sys-fd-read-ptr")) {
    return [3n, "rt_b_sys_fd_read_ptr", "rt_clo_sys_fd_read_ptr"];
  } else if (al_equal(name, "sys-fd-read-exact-ptr")) {
    return [3n, "rt_b_sys_fd_read_exact_ptr", "rt_clo_sys_fd_read_exact_ptr"];
  } else if (al_equal(name, "sys-fd-write-ptr")) {
    return [3n, "rt_b_sys_fd_write_ptr", "rt_clo_sys_fd_write_ptr"];
  } else if (al_equal(name, "sys-fd-read-bytes")) {
    return [2n, "rt_b_sys_fd_read_bytes", "rt_clo_sys_fd_read_bytes"];
  } else if (al_equal(name, "sys-fd-write-bytes")) {
    return [4n, "rt_b_sys_fd_write_bytes", "rt_clo_sys_fd_write_bytes"];
  } else {
    return null;
  }
}

/** Builtin table partition (`sl*`): zero-copy string slice primitives. */
export function xaBuiltinInfoSl(name: unknown): unknown {
  if (al_equal(name, "slice")) {
    return [3n, "rt_b_slice", "rt_clo_slice"];
  } else if (al_equal(name, "slicep")) {
    return [1n, "rt_b_slicep", "rt_clo_slicep"];
  } else if (al_equal(name, "slice-len")) {
    return [1n, "rt_b_slice_len", "rt_clo_slice_len"];
  } else if (al_equal(name, "slice-ref")) {
    return [2n, "rt_b_slice_ref", "rt_clo_slice_ref"];
  } else if (al_equal(name, "slice-to-string")) {
    return [1n, "rt_b_slice_to_string", "rt_clo_slice_to_string"];
  } else if (al_equal(name, "slice-to-symbol")) {
    return [1n, "rt_b_slice_to_symbol", "rt_clo_slice_to_symbol"];
  } else if (al_equal(name, "slice-eq")) {
    return [2n, "rt_b_slice_eq", "rt_clo_slice_eq"];
  } else {
    return null;
  }
}

/** Second-char dispatcher for `s*` builtins (`st*`, `sy*`, `sl*`, `sha256`, `shm-ring-*`, `sub`, `spawn`, `self`, `send`). */
export function xaBuiltinInfoS(name: unknown): unknown {
  if ((al_len(name) < 2n)) {
    return null;
  } else {
    switch (al_at(name, 1n)) {
      case 116n:
      {
        return xaBuiltinInfoSt(name);
      }
      case 104n:
      {
        if (al_equal(name, "sha256")) {
          return [1n, "rt_b_sha256", "rt_clo_sha256"];
        } else if (al_equal(name, "shm-ring-attach")) {
          return [1n, "rt_b_shm_ring_attach", "rt_clo_shm_ring_attach"];
        } else if (al_equal(name, "shm-ring-call")) {
          return [3n, "rt_b_shm_ring_call", "rt_clo_shm_ring_call"];
        } else if (al_equal(name, "shm-ring-close")) {
          return [1n, "rt_b_shm_ring_close", "rt_clo_shm_ring_close"];
        } else {
          return null;
        }
      }
      case 121n:
      {
        return xaBuiltinInfoSy(name);
      }
      case 108n:
      {
        return xaBuiltinInfoSl(name);
      }
      case 117n:
      {
        if ((al_equal(name, "substring") || al_equal(name, "sub"))) {
          return [3n, "rt_b_substring", "rt_clo_substring"];
        } else {
          return null;
        }
      }
      case 112n:
      {
        if (al_equal(name, "spawn")) {
          return [2n, "rt_b_spawn", "rt_clo_spawn"];
        } else {
          return null;
        }
      }
      case 101n:
      {
        if (al_equal(name, "self")) {
          return [0n, "rt_b_self", "rt_clo_self"];
        } else if (al_equal(name, "send")) {
          return [2n, "rt_b_send", "rt_clo_send"];
        } else {
          return xaWordBuiltinInfo(name);
        }
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Builtin table partition (`v*`): boxed polymorphic vector primitives and family-polymorphic vector ops. */
export function xaBuiltinInfoV(name: unknown): unknown {
  if (al_equal(name, "vec")) {
    return [-1n, "rt_b_vec", "rt_clo_vec"];
  } else if (al_equal(name, "vec-ref")) {
    return [2n, "rt_b_vec_ref", "rt_clo_vec_ref"];
  } else if (al_equal(name, "vec-set")) {
    return [3n, "rt_b_vec_set", "rt_clo_vec_set"];
  } else if (al_equal(name, "vec-len")) {
    return [1n, "rt_b_vec_len", "rt_clo_vec_len"];
  } else if (al_equal(name, "vecp")) {
    return [1n, "rt_b_vecp", "rt_clo_vecp"];
  } else if (al_equal(name, "vec-append")) {
    return [2n, "rt_b_vecx_append", "rt_clo_vecx_append"];
  } else if (al_equal(name, "vec-push")) {
    return [2n, "rt_b_vecx_push", "rt_clo_vecx_push"];
  } else if (al_equal(name, "vec-sub")) {
    return [3n, "rt_b_vecx_sub", "rt_clo_vecx_sub"];
  } else if (al_equal(name, "vec-take")) {
    return [2n, "rt_b_vecx_take", "rt_clo_vecx_take"];
  } else if (al_equal(name, "vec-drop")) {
    return [2n, "rt_b_vecx_drop", "rt_clo_vecx_drop"];
  } else if (al_equal(name, "vec-tail")) {
    return [1n, "rt_b_vecx_tail", "rt_clo_vecx_tail"];
  } else {
    return xaWordBuiltinInfo(name);
  }
}

/** Builtin table partition (`i32*`): unboxed i32-vec constructors, element ops, and reductions. */
export function xaBuiltinInfoI32(name: unknown): unknown {
  if (al_equal(name, "i32-vec-make")) {
    return [2n, "rt_b_i32_vec_make", "rt_clo_i32_vec_make"];
  } else if (al_equal(name, "i32-vec-from-list")) {
    return [1n, "rt_b_i32_vec_from_list", "rt_clo_i32_vec_from_list"];
  } else if (al_equal(name, "i32-vecp")) {
    return [1n, "rt_b_i32_vecp", "rt_clo_i32_vecp"];
  } else if (al_equal(name, "i32-vec-len")) {
    return [1n, "rt_b_i32_vec_len", "rt_clo_i32_vec_len"];
  } else if (al_equal(name, "i32-vec-ref")) {
    return [2n, "rt_b_i32_vec_ref", "rt_clo_i32_vec_ref"];
  } else if (al_equal(name, "i32-vec-set")) {
    return [3n, "rt_b_i32_vec_set", "rt_clo_i32_vec_set"];
  } else if (al_equal(name, "i32-vec-add")) {
    return [2n, "rt_b_i32_vec_add", "rt_clo_i32_vec_add"];
  } else if (al_equal(name, "i32-vec-dot")) {
    return [2n, "rt_b_i32_vec_dot", "rt_clo_i32_vec_dot"];
  } else if (al_equal(name, "i32-vec-sum")) {
    return [1n, "rt_b_i32_vec_sum", "rt_clo_i32_vec_sum"];
  } else if (al_equal(name, "i32-vec-filter-range")) {
    return [5n, "rt_b_i32_vec_filter_range", "rt_clo_i32_vec_filter_range"];
  } else if (al_equal(name, "i32-vec-hist")) {
    return [4n, "rt_b_i32_vec_hist", "rt_clo_i32_vec_hist"];
  } else if (al_equal(name, "i32-vec-pack-cond")) {
    return [7n, "rt_b_i32_vec_pack_cond", "rt_clo_i32_vec_pack_cond"];
  } else if (al_equal(name, "i32-vec-filter-sel")) {
    return [4n, "rt_b_i32_vec_filter_sel", "rt_clo_i32_vec_filter_sel"];
  } else if (al_equal(name, "i32-vec-mask-range")) {
    return [5n, "rt_b_i32_vec_mask_range", "rt_clo_i32_vec_mask_range"];
  } else if (al_equal(name, "i32-vec-argon2-fill-block")) {
    return [7n, "rt_b_i32_vec_argon2_fill_block", "rt_clo_i32_vec_argon2_fill_block"];
  } else if (al_equal(name, "i32-vec-vp8l-xform")) {
    return [6n, "rt_b_i32_vec_vp8l_xform", "rt_clo_i32_vec_vp8l_xform"];
  } else if (al_equal(name, "i32-vec-jpeg-idct8x8")) {
    return [5n, "rt_b_i32_vec_jpeg_idct8x8", "rt_clo_i32_vec_jpeg_idct8x8"];
  } else {
    return null;
  }
}

/** Builtin table partition (`i*`): `int` conversion, the exact-integer predicate, unboxed `i64-vec*`, and fallback to `i32-vec*`. */
export function xaBuiltinInfoI(name: unknown): unknown {
  if (al_equal(name, "int")) {
    return [1n, "rt_b_int", "rt_clo_int"];
  } else if (al_equal(name, "integerp")) {
    return [1n, "rt_b_numberp", "rt_clo_numberp"];
  } else if (al_equal(name, "i64-vec-make")) {
    return [2n, "rt_b_i64_vec_make", "rt_clo_i64_vec_make"];
  } else if (al_equal(name, "i64-vec-from-list")) {
    return [1n, "rt_b_i64_vec_from_list", "rt_clo_i64_vec_from_list"];
  } else if (al_equal(name, "i64-vec-len")) {
    return [1n, "rt_b_i64_vec_len", "rt_clo_i64_vec_len"];
  } else if (al_equal(name, "i64-vec-ref")) {
    return [2n, "rt_b_i64_vec_ref", "rt_clo_i64_vec_ref"];
  } else if (al_equal(name, "i64-vec-set")) {
    return [3n, "rt_b_i64_vec_set", "rt_clo_i64_vec_set"];
  } else if (al_equal(name, "i64-vec-sum")) {
    return [1n, "rt_b_i64_vec_sum", "rt_clo_i64_vec_sum"];
  } else if (al_equal(name, "i64-vecp")) {
    return [1n, "rt_b_i64_vecp", "rt_clo_i64_vecp"];
  } else if (al_equal(name, "i64-vec-radix-part8")) {
    return [4n, "rt_b_i64_vec_radix_part8", "rt_clo_i64_vec_radix_part8"];
  } else if (al_equal(name, "i64-vec-count-distinct-sel")) {
    return [2n, "rt_b_i64_vec_count_distinct_sel", "rt_clo_i64_vec_count_distinct_sel"];
  } else if (al_equal(name, "i64-vec-hash-sum")) {
    return [4n, "rt_b_i64_vec_hash_sum", "rt_clo_i64_vec_hash_sum"];
  } else if (al_equal(name, "i64-vec-ntt")) {
    return [4n, "rt_b_i64_vec_ntt", "rt_clo_i64_vec_ntt"];
  } else if (al_equal(name, "i64-vec-pqmul")) {
    return [4n, "rt_b_i64_vec_pqmul", "rt_clo_i64_vec_pqmul"];
  } else if (al_equal(name, "i64-vec-ecc")) {
    return [4n, "rt_b_i64_vec_ecc", "rt_clo_i64_vec_ecc"];
  } else if (al_equal(name, "i64-vec-jpeg-fdct8x8")) {
    return [7n, "rt_b_i64_vec_jpeg_fdct8x8", "rt_clo_i64_vec_jpeg_fdct8x8"];
  } else if (al_equal(name, "i64-popcnt")) {
    return [1n, "rt_b_i64_popcnt", "rt_clo_i64_popcnt"];
  } else if (al_equal(name, "i64-ctz")) {
    return [1n, "rt_b_i64_ctz", "rt_clo_i64_ctz"];
  } else if (al_equal(name, "i64-clz")) {
    return [1n, "rt_b_i64_clz", "rt_clo_i64_clz"];
  } else {
    return xaBuiltinInfoI32(name);
  }
}

/**
 * Builtin table partition (`u8*`): unboxed byte-vector (`u8-vec`) constructors, indexing, byte and 2D rectangle
 * copies, find, sum, and the compact-code row scans.
 */
export function xaBuiltinInfoU8(name: unknown): unknown {
  if (al_equal(name, "u8-vec-make")) {
    return [2n, "rt_b_u8_vec_make", "rt_clo_u8_vec_make"];
  } else if (al_equal(name, "u8-vec-from-list")) {
    return [1n, "rt_b_u8_vec_from_list", "rt_clo_u8_vec_from_list"];
  } else if (al_equal(name, "u8-vecp")) {
    return [1n, "rt_b_u8_vecp", "rt_clo_u8_vecp"];
  } else if (al_equal(name, "u8-vec-len")) {
    return [1n, "rt_b_u8_vec_len", "rt_clo_u8_vec_len"];
  } else if (al_equal(name, "u8-vec-ref")) {
    return [2n, "rt_b_u8_vec_ref", "rt_clo_u8_vec_ref"];
  } else if (al_equal(name, "u8-vec-set")) {
    return [3n, "rt_b_u8_vec_set", "rt_clo_u8_vec_set"];
  } else if (al_equal(name, "u8-vec-copy-str")) {
    return [3n, "rt_b_u8_vec_copy_str", "rt_clo_u8_vec_copy_str"];
  } else if (al_equal(name, "u8-vec-copy-str-2d")) {
    return [5n, "rt_b_u8_vec_copy_str_2d", "rt_clo_u8_vec_copy_str_2d"];
  } else if (al_equal(name, "u8-vec-blit-2d")) {
    return [8n, "rt_b_u8_vec_blit_2d", "rt_clo_u8_vec_blit_2d"];
  } else if (al_equal(name, "u8-vec-u16-at")) {
    return [2n, "rt_b_u8_vec_u16_at", "rt_clo_u8_vec_u16_at"];
  } else if (al_equal(name, "u8-vec-u32-at")) {
    return [2n, "rt_b_u8_vec_u32_at", "rt_clo_u8_vec_u32_at"];
  } else if (al_equal(name, "u8-vec-u56-at")) {
    return [2n, "rt_b_u8_vec_u56_at", "rt_clo_u8_vec_u56_at"];
  } else if (al_equal(name, "u8-vec-set-u16")) {
    return [3n, "rt_b_u8_vec_set_u16", "rt_clo_u8_vec_set_u16"];
  } else if (al_equal(name, "u8-vec-set-u32")) {
    return [3n, "rt_b_u8_vec_set_u32", "rt_clo_u8_vec_set_u32"];
  } else if (al_equal(name, "u8-vec-set-u56")) {
    return [3n, "rt_b_u8_vec_set_u56", "rt_clo_u8_vec_set_u56"];
  } else if (al_equal(name, "u8-vec-copy")) {
    return [5n, "rt_b_u8_vec_copy", "rt_clo_u8_vec_copy"];
  } else if (al_equal(name, "u8-vec-fill")) {
    return [4n, "rt_b_u8_vec_fill", "rt_clo_u8_vec_fill"];
  } else if (al_equal(name, "u8-vec-eq-range")) {
    return [5n, "rt_b_u8_vec_eq_range", "rt_clo_u8_vec_eq_range"];
  } else if (al_equal(name, "u8-vec-byte-op")) {
    return [8n, "rt_b_u8_vec_byte_op", "rt_clo_u8_vec_byte_op"];
  } else if (al_equal(name, "u8-vec-lut256")) {
    return [6n, "rt_b_u8_vec_lut256", "rt_clo_u8_vec_lut256"];
  } else if (al_equal(name, "u8-vec-swizzle4")) {
    return [6n, "rt_b_u8_vec_swizzle4", "rt_clo_u8_vec_swizzle4"];
  } else if (al_equal(name, "u8-vec-deinterleave")) {
    return [7n, "rt_b_u8_vec_deinterleave", "rt_clo_u8_vec_deinterleave"];
  } else if (al_equal(name, "u8-vec-interleave")) {
    return [7n, "rt_b_u8_vec_interleave", "rt_clo_u8_vec_interleave"];
  } else if (al_equal(name, "u8-vec-macc-u8")) {
    return [8n, "rt_b_u8_vec_macc_u8", "rt_clo_u8_vec_macc_u8"];
  } else if (al_equal(name, "u8-vec-resample-h")) {
    return [8n, "rt_b_u8_vec_resample_h", "rt_clo_u8_vec_resample_h"];
  } else if (al_equal(name, "u8-vec-resample-v16")) {
    return [8n, "rt_b_u8_vec_resample_v16", "rt_clo_u8_vec_resample_v16"];
  } else if (al_equal(name, "u8-vec-png-unfilter-row")) {
    return [9n, "rt_b_u8_vec_png_unfilter_row", "rt_clo_u8_vec_png_unfilter_row"];
  } else if (al_equal(name, "u8-vec-vp8-lpf")) {
    return [6n, "rt_b_u8_vec_vp8_lpf", "rt_clo_u8_vec_vp8_lpf"];
  } else if (al_equal(name, "u8-vec-find")) {
    return [3n, "rt_b_u8_vec_find", "rt_clo_u8_vec_find"];
  } else if (al_equal(name, "u8-vec-sum")) {
    return [1n, "rt_b_u8_vec_sum", "rt_clo_u8_vec_sum"];
  } else if (al_equal(name, "u8-vec-hamming-rows")) {
    return [6n, "rt_b_u8_vec_hamming_rows", "rt_clo_u8_vec_hamming_rows"];
  } else if (al_equal(name, "u8-vec-adc-rows")) {
    return [6n, "rt_b_u8_vec_adc_rows", "rt_clo_u8_vec_adc_rows"];
  } else {
    return xaWordBuiltinInfo(name);
  }
}

/** Builtin table partition (`u*`): Unix-domain socket I/O primitives with fallback to `u8-vec*`. */
export function xaBuiltinInfoU(name: unknown): unknown {
  if (al_equal(name, "unix-listen")) {
    return [1n, "rt_b_unix_listen", "rt_clo_unix_listen"];
  } else if (al_equal(name, "unix-accept")) {
    return [1n, "rt_b_unix_accept", "rt_clo_unix_accept"];
  } else if (al_equal(name, "unix-connect")) {
    return [1n, "rt_b_unix_connect", "rt_clo_unix_connect"];
  } else if (al_equal(name, "unix-read-line")) {
    return [1n, "rt_b_unix_read_line", "rt_clo_unix_read_line"];
  } else if (al_equal(name, "unix-read-line-bounded")) {
    return [3n, "rt_b_unix_read_line_bounded", "rt_clo_unix_read_line_bounded"];
  } else if (al_equal(name, "unix-write")) {
    return [2n, "rt_b_unix_write", "rt_clo_unix_write"];
  } else if (al_equal(name, "unix-write-bounded")) {
    return [3n, "rt_b_unix_write_bounded", "rt_clo_unix_write_bounded"];
  } else if (al_equal(name, "unix-close")) {
    return [1n, "rt_b_unix_close", "rt_clo_unix_close"];
  } else if (al_equal(name, "uring-probe")) {
    return [0n, "rt_b_uring_probe", "rt_clo_uring_probe"];
  } else if (al_equal(name, "uring-batch-pwrite-sync")) {
    return [4n, "rt_b_uring_batch_pwrite_sync", "rt_clo_uring_batch_pwrite_sync"];
  } else if (al_equal(name, "uring-batch-pread-u8")) {
    return [3n, "rt_b_uring_batch_pread_u8", "rt_clo_uring_batch_pread_u8"];
  } else if (al_equal(name, "uring-open")) {
    return [1n, "rt_b_uring_open", "rt_clo_uring_open"];
  } else if (al_equal(name, "uring-close")) {
    return [1n, "rt_b_uring_close", "rt_clo_uring_close"];
  } else if (al_equal(name, "uring-ring-pwrite-sync")) {
    return [5n, "rt_b_uring_ring_pwrite_sync", "rt_clo_uring_ring_pwrite_sync"];
  } else if (al_equal(name, "uring-ring-pread-u8")) {
    return [4n, "rt_b_uring_ring_pread_u8", "rt_clo_uring_ring_pread_u8"];
  } else {
    return xaBuiltinInfoU8(name);
  }
}

/** Builtin table partition (`__*`): internal compiler runtime hooks for `recv-match`, `par-let`, and `future`. */
export function xaBuiltinInfoUnder(name: unknown): unknown {
  if (al_equal(name, "__xa_recv_stash_take")) {
    return [0n, "rt_b_recv_stash_take", "rt_clo_recv_stash_take"];
  } else if (al_equal(name, "__xa_recv_stash_put")) {
    return [1n, "rt_b_recv_stash_put", "rt_clo_recv_stash_put"];
  } else if (al_equal(name, "__xa_recv_deadline")) {
    return [1n, "rt_b_recv_deadline", "rt_clo_recv_deadline"];
  } else if (al_equal(name, "__xa_recv_mbox_raw")) {
    return [1n, "rt_b_recv_mbox_raw", "rt_clo_recv_mbox_raw"];
  } else if (al_equal(name, "__xa_par_run")) {
    return [1n, "rt_b_par_run", "rt_clo_par_run"];
  } else if (al_equal(name, "__xa_par_vec")) {
    return [-1n, "rt_b_vec", "rt_clo_vec"];
  } else if (al_equal(name, "__xa_par_ref")) {
    return [2n, "rt_b_vec_ref", "rt_clo_vec_ref"];
  } else if (al_equal(name, "__xa_future")) {
    return [1n, "rt_b_future", "rt_clo_future"];
  } else {
    return null;
  }
}

/** First-character indexed lookup for the 142+ runtime builtins returning `(arity direct-label closure-label)` or nil. */
export function xaBuiltinInfo(name: unknown): unknown {
  if ((al_len(name) === 0n)) {
    return null;
  } else {
    switch (al_at(name, 0n)) {
      case 42n:
      {
        if (al_equal(name, "*")) {
          return [-1n, "rt_b_mul", "rt_clo_mul"];
        } else {
          return null;
        }
      }
      case 43n:
      {
        if (al_equal(name, "+")) {
          return [-1n, "rt_b_add", "rt_clo_add"];
        } else {
          return null;
        }
      }
      case 45n:
      {
        if (al_equal(name, "-")) {
          return [-1n, "rt_b_sub", "rt_clo_sub"];
        } else {
          return null;
        }
      }
      case 47n:
      {
        if (al_equal(name, "/")) {
          return [2n, "rt_div2", "rt_clo_div"];
        } else {
          return null;
        }
      }
      case 60n:
      {
        if (al_equal(name, "<")) {
          return [2n, "rt_b_lt", "rt_clo_lt"];
        } else if (al_equal(name, "<=")) {
          return [2n, "rt_b_le", "rt_clo_le"];
        } else {
          return null;
        }
      }
      case 61n:
      {
        if (al_equal(name, "=")) {
          return [2n, "rt_b_num_eq", "rt_clo_num_eq"];
        } else {
          return null;
        }
      }
      case 62n:
      {
        if (al_equal(name, ">")) {
          return [2n, "rt_b_gt", "rt_clo_gt"];
        } else if (al_equal(name, ">=")) {
          return [2n, "rt_b_ge", "rt_clo_ge"];
        } else {
          return null;
        }
      }
      case 95n:
      {
        return xaBuiltinInfoUnder(name);
      }
      case 97n:
      {
        return xaBuiltinInfoA(name);
      }
      case 98n:
      {
        return xaBuiltinInfoB(name);
      }
      case 99n:
      {
        return xaBuiltinInfoC(name);
      }
      case 100n:
      {
        if (al_equal(name, "del")) {
          return [2n, "rt_b_map_del", "rt_clo_map_del"];
        } else {
          return null;
        }
      }
      case 101n:
      {
        return xaBuiltinInfoE(name);
      }
      case 102n:
      {
        return xaBuiltinInfoF(name);
      }
      case 103n:
      {
        if (al_equal(name, "get")) {
          return [2n, "rt_b_map_get", "rt_clo_map_get"];
        } else {
          return null;
        }
      }
      case 105n:
      {
        return xaBuiltinInfoI(name);
      }
      case 104n:
      {
        if (al_equal(name, "has")) {
          return [2n, "rt_b_map_has", "rt_clo_map_has"];
        } else if (al_equal(name, "hmac-sha256")) {
          return [2n, "rt_b_hmac_sha256", "rt_clo_hmac_sha256"];
        } else {
          return null;
        }
      }
      case 108n:
      {
        if (al_equal(name, "len")) {
          return [1n, "rt_b_len", "rt_clo_len"];
        } else if (al_equal(name, "list")) {
          return [-1n, "rt_b_list", "rt_clo_list"];
        } else if (al_equal(name, "length")) {
          return [1n, "rt_b_length", "rt_clo_length"];
        } else {
          return null;
        }
      }
      case 109n:
      {
        return xaBuiltinInfoM(name);
      }
      case 110n:
      {
        return xaBuiltinInfoN(name);
      }
      case 112n:
      {
        return xaBuiltinInfoP(name);
      }
      case 114n:
      {
        return xaBuiltinInfoR(name);
      }
      case 115n:
      {
        return xaBuiltinInfoS(name);
      }
      case 117n:
      {
        return xaBuiltinInfoU(name);
      }
      case 118n:
      {
        return xaBuiltinInfoV(name);
      }
      case 119n:
      {
        if (al_equal(name, "write-file")) {
          return [2n, "rt_b_write_file", "rt_clo_write_file"];
        } else if (al_equal(name, "write-stdout")) {
          return [1n, "rt_b_write_stdout", "rt_clo_write_stdout"];
        } else {
          return null;
        }
      }
      case 120n:
      {
        if (al_equal(name, "xa-jit-call")) {
          return [3n, "rt_b_xa_jit_call", "rt_clo_xa_jit_call"];
        } else if (al_equal(name, "xa-jit-sandbox")) {
          return [-1n, "rt_b_xa_jit_sandbox", "rt_clo_xa_jit_sandbox"];
        } else if (al_equal(name, "xa-jit-sandbox-stats")) {
          return [-1n, "rt_b_xa_jit_sandbox_stats", "rt_clo_xa_jit_sandbox_stats"];
        } else if (al_equal(name, "xa-jit-sandbox-isolated")) {
          return [-1n, "rt_b_xa_jit_sandbox_isolated", "rt_clo_xa_jit_sandbox_isolated"];
        } else if (al_equal(name, "xa-write-elf-raw")) {
          return [2n, "rt_b_write_elf_raw", "rt_clo_write_elf_raw"];
        } else if (al_equal(name, "xa-try")) {
          return [1n, "rt_b_xa_try", "rt_clo_xa_try"];
        } else {
          return null;
        }
      }
      default:
      {
        return null;
      }
    }
  }
}

/**
 * Accepted argument-count range (min . max, max -1 = unbounded) of a builtin. Fixed-arity entries accept exactly
 * their table arity; the variadic (-1) entries are listed here from their runtime implementations.
 */
export function xaBuiltinArityRange(name: unknown, arity: unknown): unknown {
  if ((arity >= 0n)) {
    return cons(arity, arity);
  } else if (al_equal(name, "-")) {
    return cons(1n, -1n);
  } else if (al_equal(name, "apply")) {
    return cons(2n, -1n);
  } else if (al_equal(name, "funcall")) {
    return cons(1n, -1n);
  } else if (al_equal(name, "fx-")) {
    return cons(1n, 2n);
  } else if ((al_equal(name, "xa-jit-sandbox") || al_equal(name, "xa-jit-sandbox-stats"))) {
    return cons(6n, 6n);
  } else if (al_equal(name, "xa-jit-sandbox-isolated")) {
    return cons(6n, 7n);
  } else {
    return cons(0n, -1n);
  }
}

/** Formats and raises a compile-time arity mismatch error from an `(min . max)` range and actual count. */
export function xaArityError(name: unknown, rng: unknown, argc: unknown): unknown {
  throw new Error(("Arity mismatch: " + (name + (" expects " + ((al_equal(head(rng), tail(rng)) ? (al_str(head(rng)) + (al_equal(head(rng), 1n) ? " argument" : " arguments")) : ((tail(rng) < 0n) ? ("at least " + (al_str(head(rng)) + (al_equal(head(rng), 1n) ? " argument" : " arguments"))) : (al_str(head(rng)) + (" to " + (al_str(tail(rng)) + " arguments"))))) + (", got " + al_str(argc)))))));
}

/** Verifies an argument count satisfies an `(min . max)` range (negative max = unbounded), failing on mismatch. */
export function xaArityCheck(name: unknown, rng: unknown, argc: unknown): unknown {
  if (((argc >= head(rng)) && ((tail(rng) < 0n) || (argc <= tail(rng))))) {
    return true;
  } else {
    return xaArityError(name, rng, argc);
  }
}

/** Recognizes container base types eligible for `!T` affine uniqueness ownership and FBIP in-place updates. */
export function xaTypeFbipBaseP(s: unknown): unknown {
  return (
    al_equal(s, "strbuf") ||
    (
      al_equal(s, "vec") ||
      (
        al_equal(s, "map") ||
        (
          al_equal(s, "i64-vec") ||
          (
            al_equal(s, "f64-vec") ||
            (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
          )
        )
      )
    )
  );
}

/** Predicate testing whether a type symbol or string carries the `!` uniqueness-ownership prefix. */
export function xaTypeIsUniqueP(typ: unknown): unknown {
  if (al_truthy(xaNtNtuP(typ))) {
    return true;
  } else if ((symbolp(typ) || stringp(typ))) {
    const s = (stringp(typ) ? typ : al_str(typ));
    return (al_bool((al_len(s) > 0n)) && al_equal(al_at(s, 0n), 33n));
  } else if ((pairp(typ) && symbolp(head(typ)))) {
    const s = al_str(head(typ));
    return (al_bool((al_len(s) > 0n)) && al_equal(al_at(s, 0n), 33n));
  } else {
    return null;
  }
}

/** Strips the `!` prefix and enforces that only FBIP-capable container types carry uniqueness annotations. */
export function xaTypeUniqueBase(typ: unknown): unknown {
  if (al_truthy(xaNtNtuP(typ))) {
    return xaTypeUniqueBase(nth(2n, typ));
  } else if ((symbolp(typ) || stringp(typ))) {
    const s = (stringp(typ) ? typ : al_str(typ));
    const base = ((al_len(s) > 1n) ? stringDowncase(al_sub(s, 1n, al_len(s))) : "");
    if (al_truthy(xaTypeFbipBaseP(base))) {
      return base;
    } else {
      throw new Error("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec");
    }
  } else if ((pairp(typ) && symbolp(head(typ)))) {
    if ((xaProperListP(typ) === null)) {
      throw new Error(("Type error: invalid unique parameterized type " + al_str(typ)));
    } else {
      const s = al_str(head(typ));
      const base = ((al_len(s) > 1n) ? stringDowncase(al_sub(s, 1n, al_len(s))) : "");
      const argc = xaListLen(tail(typ));
      if (al_equal(base, "record")) {
        return "map";
      } else if (al_equal(base, "vec")) {
        if (al_equal(argc, 1n)) {
          return "vec";
        } else if ((al_equal(argc, 2n) && (!(xaVecnParse(typ) === null)))) {
          return "vec";
        } else {
          throw new Error(("Type error: Type !vec expects 1 type argument, got " + al_str(argc)));
        }
      } else if (al_equal(base, "map")) {
        if (al_equal(argc, 2n)) {
          return "map";
        } else {
          throw new Error(("Type error: Type !map expects 2 type arguments, got " + al_str(argc)));
        }
      } else if ((al_truthy(xaVecnPackedKindP(base)) && al_equal(argc, 1n) && (!(xaVecnParse(typ) === null)))) {
        return base;
      } else {
        throw new Error(("Uniqueness annotation ! parameterized form only supported on (!vec T), (!vec T N), (!map K V) and (!f64-vec N), got " + s));
      }
    }
  } else {
    throw new Error("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec");
  }
}

/** Recognizes built-in parameterized type constructors (`vec`, `list`, `pvec`, `map`, `pair`, `values`, `fn`, `struct`, `?`, `tuple`, `future`, `pid`, `or`). */
export function xaBuiltinTypeCtorP(s: unknown): unknown {
  return (
    al_equal(s, "vec") ||
    (
      al_equal(s, "list") ||
      (
        al_equal(s, "pvec") ||
        (
          al_equal(s, "map") ||
          (
            al_equal(s, "pair") ||
            (
              al_equal(s, "values") ||
              (
                al_equal(s, "fn") ||
                (
                  al_equal(s, "struct") ||
                  (
                    al_equal(s, "?") ||
                    (al_equal(s, "tuple") || (al_equal(s, "future") || (al_equal(s, "pid") || al_equal(s, "or"))))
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
 * Recognizes the Wave-T11 numeric type names `num` / `number`. They are ordinary built-in types that any
 * declaration may still shadow (a pre-existing `(trait (Num a) ...)` or `(type num i64)` keeps working), so
 * they stay out of the reserved-name list and are recognized as atomic type arguments here instead.
 */
export function xaNumericTypeNameP(s: unknown): unknown {
  return (al_equal(s, "num") || al_equal(s, "number"));
}

/** Recognizes reserved built-in type names so generic declarations reject them as type parameter names. */
export function xaBuiltinTypeNameP(s: unknown): unknown {
  return xaStrIn(s, "any", "t", "nil", "_", "i64", "int", "fixnum", "f64", "float", "bool", "boolean", "str", "string", "sym", "symbol", "slice", "strbuf", "ext-bytes", "mut-bytes", "f64-vec", "i64-vec", "f32-vec", "i32-vec", "u8-vec", "vec", "vector", "pvec", "map", "pid", "pair", "list", "fn", "function", "values", "struct", "data", "type", "module", "import", "?", "tuple", "future", "or", "record", "dyn");
}

/**
 * True for the two Wave-T11 numeric-tower spellings. They name the `num` primitive in every signature, but a
 * user program may still declare a `Num` struct, ADT, alias or trait that shadows them, so they are kept out
 * of `xa-builtin-type-name-p`, which is what guards declaration names.
 */
export function xaNumPrimNameP(s: unknown): unknown {
  return (al_equal(s, "num") || al_equal(s, "number"));
}

/**
 * True for every name a type annotation resolves to a primitive: the builtin type names plus `num` and
 * `number`. This is the predicate a type-parameter name is rejected against, so `(trait (Ord num) ...)`,
 * `(def (pick (num Ord)) ...)` and `(impl ((num Show)) ...)` are refused exactly as `alien-eval` and
 * `alien-verify` refuse them.
 */
export function xaPrimTypeNameP(s: unknown): unknown {
  return al_or(xaBuiltinTypeNameP(s), () => xaNumPrimNameP(s));
}

/**
 * True when the program declares a struct, ADT or type alias named `s`. The normalizer is handed two shapes
 * of declaration table: the `__typ_decl:` map macro expansion builds, and the `struct:` / `data:` /
 * ` ?typmeta:` keys of the struct-type table the later passes carry. Only `num` and `number` ever need this
 * question asked, so both shapes are consulted rather than threading a flag through every caller.
 */
export function xaTdeclAnyP(s: unknown, stbl: unknown): unknown {
  return (
    al_bool((!(stbl === null))) &&
    (
      al_bool((!(xaAvlGet(("__typ_decl:" + s), stbl) === null))) ||
      (
        al_bool((!(xaSbGetVal((" ?typmeta:" + s), stbl) === null))) ||
        (
          al_bool((!(xaSbHasP(("data:" + s), stbl) === null))) ||
          al_bool((!(xaSbHasP(("struct:" + s), stbl) === null)))
        )
      )
    )
  );
}

/**
 * True when `s` names a primitive *here*: as `xa-prim-type-name-p`, except that a `num` or `number` the
 * program declares a struct, ADT or alias for resolves to that declaration instead. Recognition sites ask
 * this one so a user `(struct Num (v i64))` shadows the primitive cleanly.
 */
export function xaPrimTypeNameInP(s: unknown, stbl: unknown, isstypes: unknown): unknown {
  return al_or(
    xaBuiltinTypeNameP(s),
    () => (
      al_truthy(xaNumPrimNameP(s))
        ? (
          al_bool((xaLookupTdeclInfo(s, stbl, isstypes) === null)) &&
          al_bool((xaTdeclAnyP(s, stbl) === null))
        )
        : null
    )
  );
}

/** Tail-recursive scan locating the final `/` in a qualified name to separate module prefix from local name. */
export function xaSplitModPrefixLoop(s: string, i: bigint, last: bigint): XaCompAnaStrPair {
  if ((i >= al_len(s))) {
    if ((last < 0n)) {
      return cons("", s);
    } else {
      return cons(al_sub(s, 0n, (last + 1n)), al_sub(s, (last + 1n), al_len(s)));
    }
  } else {
    return xaSplitModPrefixLoop(s, (i + 1n), (al_equal(al_at(s, i), 47n) ? i : last));
  }
}

/** Splits a qualified name into `(mod-prefix-with-slash . base-name)` so generated helpers preserve module scope. */
export function xaSplitModPrefix(s: string): XaCompAnaStrPair {
  return xaSplitModPrefixLoop(s, 0n, -1n);
}

/** Builds an AVL membership set from a list of strings for O(log n) type-parameter and name lookups. */
export function xaStrListToAvl(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaStrListToAvl(tail(xs), xaAvlPut(head(xs), true, acc));
  }
}

/** Tail-recursively checks that a list is nil-terminated (rejecting improper dotted lists). */
export function xaProperListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return xaProperListP(tail(xs));
  } else {
    return null;
  }
}

/** Validates generic type parameters on `struct`/`data` headers, rejecting non-symbols, `!`, `/`, builtins, and dups. */
export function xaParseTparamsLoop(ps: unknown, nstr: unknown, seen: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    if ((symbolp(p) === null)) {
      throw new Error(("Type error: invalid type parameter " + (al_str(p) + (" in " + nstr))));
    } else {
      const raw = al_str(p);
      const low = stringDowncase(raw);
      if ((al_equal(al_len(raw), 0n) ||
        al_equal(al_at(raw, 0n), 33n) ||
        (stringFind(raw, "/", 0n) >= 0n) ||
        al_truthy(xaPrimTypeNameP(low)))) {
        throw new Error(("Type error: invalid type parameter " + (raw + (" in " + nstr))));
      } else if ((!(xaSbHasP(low, seen) === null))) {
        throw new Error(("Type error: duplicate type parameter " + (low + (" in " + nstr))));
      } else {
        return xaParseTparamsLoop(tail(ps), nstr, xaAvlPut(low, true, seen), cons(low, acc));
      }
    }
  }
}

/**
 * Validates the parameters of a `struct`/`data`/`type` header in declaration order, accepting generic type
 * parameters and `!e` effect parameters (kept with their `!` prefix) while rejecting `/`-qualified names,
 * builtin type names, concrete capabilities such as `!io` as binders, and duplicates in either namespace.
 */
export function xaParseTparamsOrdLoop(ps: unknown, nstr: unknown, seen_tp: unknown, seen_eff: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    if ((symbolp(p) === null)) {
      throw new Error(("Type error: invalid type parameter " + (al_str(p) + (" in " + nstr))));
    } else {
      const raw = al_str(p);
      const low = stringDowncase(raw);
      if ((al_equal(al_len(raw), 0n) || (stringFind(raw, "/", 0n) >= 0n) || al_equal(al_at(raw, 0n), 32n))) {
        throw new Error(("Type error: invalid type parameter " + (raw + (" in " + nstr))));
      } else if (al_equal(al_at(raw, 0n), 58n)) {
        throw new Error(("Type error: keyword " + (raw + " is not a type parameter")));
      } else if (al_equal(al_at(raw, 0n), 33n)) {
        const ename = ((al_len(low) > 1n) ? al_sub(low, 1n, al_len(low)) : "");
        if ((al_equal(al_len(ename), 0n) ||
          al_equal(ename, "pure") ||
          al_equal(ename, "unique") ||
          al_truthy(xaCapNameValidP(ename)) ||
          al_truthy(xaTypeFbipBaseP(ename)))) {
          throw new Error(("Type error: invalid effect parameter " + (raw + (" in " + nstr))));
        } else if ((!(xaSbHasP(ename, seen_eff) === null))) {
          throw new Error(("Type error: duplicate effect parameter " + (raw + (" in " + nstr))));
        } else {
          return xaParseTparamsOrdLoop(tail(ps), nstr, seen_tp, xaAvlPut(ename, true, seen_eff), cons(low, acc));
        }
      } else if (al_truthy(xaPrimTypeNameP(low))) {
        throw new Error(("Type error: invalid type parameter " + (raw + (" in " + nstr))));
      } else if ((!(xaSbHasP(low, seen_tp) === null))) {
        throw new Error(("Type error: duplicate type parameter " + (low + (" in " + nstr))));
      } else {
        return xaParseTparamsOrdLoop(tail(ps), nstr, xaAvlPut(low, true, seen_tp), seen_eff, cons(low, acc));
      }
    }
  }
}

/** Keeps only the generic type parameters of an ordered header parameter list. */
export function xaHdrTparamsOnly(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if (al_equal(al_at(head(ps), 0n), 33n)) {
    return xaHdrTparamsOnly(tail(ps), acc);
  } else {
    return xaHdrTparamsOnly(tail(ps), cons(head(ps), acc));
  }
}

/** Keeps only the effect parameters of an ordered header parameter list, without their `!` prefix. */
export function xaHdrEffparamsOnly(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if (al_equal(al_at(head(ps), 0n), 33n)) {
    return xaHdrEffparamsOnly(tail(ps), cons(al_sub(head(ps), 1n, al_len(head(ps))), acc));
  } else {
    return xaHdrEffparamsOnly(tail(ps), acc);
  }
}

/**
 * Wave-T15 hardening of a declared type, trait or associated type name: a keyword (`:foo`) or a name starting
 * with a space (spellable only as `| x|`) is rejected, so no declaration can collide with a keyword marker or with
 * the reserved space-led encodings of the checker.
 */
export function xaDeclNameBadP(x: unknown): unknown {
  return (
    symbolp(x) &&
    (
      al_bool((!(x === null))) &&
      (
        al_bool((al_len(al_str(x)) > 0n)) &&
        (al_equal(al_at(al_str(x), 0n), 58n) || al_equal(al_at(al_str(x), 0n), 32n))
      )
    )
  );
}

/**
 * Parses a plain or generic `(Name T1 ... !e ...)` type header (a space-led name fails with the reserved-name
 * diagnostic of `xa-rec-chk-decl-name`, a keyword name as an invalid type name) into
 * `(name arity ordered-params effparams)`; `ordered-params` keeps declaration order with effect parameters
 * marked by their `!` prefix, so arity checks and positional type-argument binding stay uniform.
 */
export function xaParseTypeHdr(hdr: unknown, errpfx: unknown): unknown {
  if (al_truthy(xaDeclNameBadP((pairp(hdr) ? head(hdr) : hdr)))) {
    const _sp = xaRecChkDeclName(al_str((pairp(hdr) ? head(hdr) : hdr)));
    throw new Error(("Type error: invalid type name " + al_str((pairp(hdr) ? head(hdr) : hdr))));
  } else if (symbolp(hdr)) {
    return [stringDowncase(al_str(hdr)), 0n, null, null];
  } else if ((pairp(hdr) && al_truthy(xaProperListP(hdr)) && symbolp(head(hdr)))) {
    const nstr = stringDowncase(al_str(head(hdr)));
    if ((pairp(tail(hdr)) === null)) {
      throw new Error(("Type error: generic " + (nstr + " expects at least 1 type parameter")));
    } else {
      const tps = xaParseTparamsOrdLoop(tail(hdr), nstr, null, null, null);
      return [nstr, xaListLen(tps), tps, xaHdrEffparamsOnly(tps, null)];
    }
  } else {
    throw new Error((errpfx + ": expected type name"));
  }
}

/** Tests whether a `(a Trait1 Trait2)` constraint list names only plain trait symbols. */
export function xaTrCnamesOkP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else if ((symbolp(head(xs)) &&
    (al_bool((head(xs) === null)) === null) &&
    (xaSymBangP(head(xs)) === null))) {
    return xaTrCnamesOkP(tail(xs));
  } else {
    return null;
  }
}

/**
 * Unwraps a trait-constrained header parameter `(a Ord)` to its bare type-parameter symbol so every
 * existing header consumer keeps seeing a plain parameter list; plain parameters pass through.
 */
export function xaTrHdrParamSym(p: unknown, nstr: unknown): unknown {
  if ((pairp(p) === null)) {
    return p;
  } else if ((al_truthy(xaProperListP(p)) &&
    symbolp(head(p)) &&
    (al_bool((head(p) === null)) === null) &&
    (xaSymBangP(head(p)) === null) &&
    pairp(tail(p)) &&
    al_truthy(xaTrCnamesOkP(tail(p))))) {
    return head(p);
  } else {
    throw new Error(("Type error: invalid type parameter " + (formatSexp(p) + (" in " + nstr))));
  }
}

/**
 * Wave-T15 keyword hardening of one header element: nil for an ordinary element, `'where` for the `:where` marker
 * that starts a non-empty constraint tail, and an error for an empty `:where` or any other keyword, which is never a
 * type parameter (zero uses in the repository).
 */
export function xaHdrKwClass(ps: unknown): unknown {
  const p = head(ps);
  if (((
    symbolp(p) &&
    (
      al_bool((!(p === null))) &&
      (al_bool((al_len(al_str(p)) > 0n)) && al_equal(al_at(al_str(p), 0n), 58n))
    )
  ) === null)) {
    return null;
  } else if ((al_equal(stringDowncase(al_str(p)), ":where") === null)) {
    throw new Error(("Type error: keyword " + (al_str(p) + " is not a type parameter")));
  } else if ((pairp(tail(ps)) === null)) {
    throw new Error("Type error: :where needs at least one constraint");
  } else {
    return sym("where");
  }
}

/**
 * Validates generic type parameters and `!e` effect parameters on a `def`/`defun` header, separating them into `(tparams effparams)`.
 * A Wave-T15 `:where` tail ends the parameter list; its constraints are read by the trait passes.
 */
export function xaParseFnTparamsLoop(ps: unknown, nstr: unknown, seen_tp: unknown, seen_eff: unknown, tp_acc: unknown, eff_acc: unknown): unknown {
  if (((ps === null) || (pairp(ps) && al_truthy(xaHdrKwClass(ps))))) {
    return [reverse(tp_acc), reverse(eff_acc)];
  } else {
    const p = xaTrHdrParamSym(head(ps), nstr);
    if ((symbolp(p) === null)) {
      throw new Error(("Type error: invalid type parameter " + (al_str(p) + (" in " + nstr))));
    } else {
      const raw = al_str(p);
      const low = stringDowncase(raw);
      if ((al_equal(al_len(raw), 0n) || (stringFind(raw, "/", 0n) >= 0n) || al_equal(al_at(raw, 0n), 32n))) {
        throw new Error(("Type error: invalid type parameter " + (raw + (" in " + nstr))));
      } else if (al_equal(al_at(raw, 0n), 33n)) {
        const ename = ((al_len(low) > 1n) ? al_sub(low, 1n, al_len(low)) : "");
        if ((al_equal(al_len(ename), 0n) ||
          al_equal(ename, "pure") ||
          al_equal(ename, "unique") ||
          al_truthy(xaCapNameValidP(ename)) ||
          al_truthy(xaTypeFbipBaseP(ename)))) {
          throw new Error(("Type error: invalid effect parameter " + (raw + (" in " + nstr))));
        } else if ((!(xaSbHasP(ename, seen_eff) === null))) {
          throw new Error(("Type error: duplicate effect parameter " + (raw + (" in " + nstr))));
        } else {
          return xaParseFnTparamsLoop(tail(ps), nstr, seen_tp, xaAvlPut(ename, true, seen_eff), tp_acc, cons(ename, eff_acc));
        }
      } else if (al_truthy(xaPrimTypeNameP(low))) {
        throw new Error(("Type error: invalid type parameter " + (raw + (" in " + nstr))));
      } else if ((!(xaSbHasP(low, seen_tp) === null))) {
        throw new Error(("Type error: duplicate type parameter " + (low + (" in " + nstr))));
      } else {
        return xaParseFnTparamsLoop(tail(ps), nstr, xaAvlPut(low, true, seen_tp), seen_eff, cons(low, tp_acc), eff_acc);
      }
    }
  }
}

/** Parses a plain or generic `(Name T1 ... !e ...)` function header into `(name ntparams tparams effparams)`. */
export function xaParseFnHdr(hdr: unknown, errpfx: unknown): unknown {
  if (symbolp(hdr)) {
    return [stringDowncase(al_str(hdr)), 0n, null, null];
  } else if ((pairp(hdr) && al_truthy(xaProperListP(hdr)) && symbolp(head(hdr)))) {
    const nstr = stringDowncase(al_str(head(hdr)));
    if ((pairp(tail(hdr)) === null)) {
      throw new Error(("Type error: generic " + (nstr + " expects at least 1 type parameter")));
    } else {
      const res = xaParseFnTparamsLoop(tail(hdr), nstr, null, null, null, null);
      const tps = nth(0n, res);
      const eps = nth(1n, res);
      return [nstr, xaListLen(tps), tps, eps];
    }
  } else {
    throw new Error((errpfx + ": expected function name"));
  }
}

/** Checks whether every element of an effect-spec list `(!c1 !e1 ...)` is a syntactically valid capability or effect var. */
export function xaFnEffListSyntaxP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else if (symbolp(head(xs))) {
    const raw = al_str(head(xs));
    const low = ((al_len(raw) > 1n) ? stringDowncase(al_sub(raw, 1n, al_len(raw))) : "");
    if (((al_len(raw) > 1n) &&
      al_equal(al_at(raw, 0n), 33n) &&
      (stringFind(raw, "/", 0n) < 0n) &&
      (!(al_equal(low, "pure"))) &&
      (al_truthy(xaCapNameValidP(low)) || (xaTypeFbipBaseP(low) === null)))) {
      return xaFnEffListSyntaxP(tail(xs));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Classifies a bare `!x` symbol appearing in type position: `'cap` for a concrete capability or `!pure`,
 * the lowercase variable name for an effect variable, and `nil` for a uniqueness annotation (`!vec`,
 * `!map`, `!f64-vec`, ...) or anything that is not an effect token at all.
 */
export function xaEffTokenName(x: unknown): unknown {
  if ((symbolp(x) === null)) {
    return null;
  } else {
    const raw = al_str(x);
    if (((al_len(raw) < 2n) ||
      (al_equal(al_at(raw, 0n), 33n) === null) ||
      (stringFind(raw, "/", 0n) >= 0n))) {
      return null;
    } else {
      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
      if (al_equal(low, "pure")) {
        return sym("cap");
      } else if (al_truthy(xaCapNameValidP(low))) {
        return sym("cap");
      } else if (al_truthy(xaTypeFbipBaseP(low))) {
        return null;
      } else {
        return low;
      }
    }
  }
}

/** Predicate testing syntactic validity of a `(fn (A ...) R eff)` effect argument (`()`, `!pure`, `!cap`, `!e`, or `(!c ...)`). */
export function xaFnEffSyntaxP(eff: unknown): unknown {
  if ((eff === null)) {
    return true;
  } else if (symbolp(eff)) {
    const raw = al_str(eff);
    const low = ((al_len(raw) > 1n) ? stringDowncase(al_sub(raw, 1n, al_len(raw))) : "");
    return (
      (al_len(raw) > 1n)
        ? (
          al_equal(al_at(raw, 0n), 33n)
            ? (
              (stringFind(raw, "/", 0n) < 0n)
                ? (
                  al_equal(low, "pure")
                    ? true
                    : al_or(xaCapNameValidP(low), () => al_bool((xaTypeFbipBaseP(low) === null)))
                )
                : null
            )
            : null
        )
        : null
    );
  } else if ((pairp(eff) && al_truthy(xaProperListP(eff)))) {
    return xaFnEffListSyntaxP(eff);
  } else {
    return null;
  }
}

/** Parses a non-empty list of `!cap`/`!e` items inside `(fn (A ...) R (!c ...))` into `("eff" mask evars)`. */
export function xaParseFnTypeEffList(xs: unknown, effset: unknown, checkScope: unknown, mask: unknown, seen: unknown, evs: unknown): unknown {
  if ((xs === null)) {
    return ["eff", mask, reverse(evs)];
  } else {
    const it = head(xs);
    if ((symbolp(it) === null)) {
      throw new Error(("Type error: invalid fn effect specifier " + al_str(it)));
    } else {
      const raw = al_str(it);
      if (((al_len(raw) < 2n) || (!(al_equal(al_at(raw, 0n), 33n))) || (stringFind(raw, "/", 0n) >= 0n))) {
        throw new Error(("Type error: invalid fn effect specifier " + raw));
      } else {
        const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
        if (al_equal(low, "pure")) {
          throw new Error("Type error: !pure cannot be combined inside an effect list");
        } else if (al_truthy(xaCapNameValidP(low))) {
          return xaParseFnTypeEffList(tail(xs), effset, checkScope, (mask | xaCapOneMask(low)), seen, evs);
        } else if (al_truthy(xaTypeFbipBaseP(low))) {
          throw new Error(("Type error: invalid fn effect specifier " + raw));
        } else if ((al_truthy(checkScope) && ((effset === null) || (xaSbHasP(low, effset) === null)))) {
          throw new Error(("Capability error: undeclared effect variable " + raw));
        } else if (al_truthy(xaSbHasP(low, seen))) {
          return xaParseFnTypeEffList(tail(xs), effset, checkScope, mask, seen, evs);
        } else {
          return xaParseFnTypeEffList(tail(xs), effset, checkScope, mask, xaAvlPut(low, true, seen), cons(low, evs));
        }
      }
    }
  }
}

/** Parses and validates the optional 3rd effect argument of `(fn (A ...) R eff)` into `("eff" mask evars)`. */
export function xaParseFnTypeEff(eff: unknown, effset: unknown, checkScope: unknown): unknown {
  if ((eff === null)) {
    return ["eff", 0n, null];
  } else if (symbolp(eff)) {
    const raw = al_str(eff);
    if (((al_len(raw) < 2n) || (!(al_equal(al_at(raw, 0n), 33n))) || (stringFind(raw, "/", 0n) >= 0n))) {
      throw new Error(("Type error: invalid fn effect specifier " + raw));
    } else {
      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
      if (al_equal(low, "pure")) {
        return ["eff", 0n, null];
      } else if (al_truthy(xaCapNameValidP(low))) {
        return ["eff", xaCapOneMask(low), null];
      } else if (al_truthy(xaTypeFbipBaseP(low))) {
        throw new Error(("Type error: invalid fn effect specifier " + raw));
      } else if ((al_truthy(checkScope) && ((effset === null) || (xaSbHasP(low, effset) === null)))) {
        throw new Error(("Capability error: undeclared effect variable " + raw));
      } else {
        return ["eff", 0n, [low]];
      }
    }
  } else if ((pairp(eff) && al_truthy(xaProperListP(eff)))) {
    return xaParseFnTypeEffList(eff, effset, checkScope, 0n, null, null);
  } else {
    throw new Error(("Type error: invalid fn effect specifier " + al_str(eff)));
  }
}

/**
 * Trait arity of an associated type name `hs` in macro-expansion `stbl` (before Pass B), or nil.
 * Always nil when `isstypes` is true so post-Pass-B typechecking never defers unnormalized projections.
 */
export function xaMacAssocArity(hs: unknown, stbl: unknown, isstypes: unknown): unknown {
  if ((al_truthy(isstypes) || (stbl === null))) {
    return null;
  } else {
    const at = xaAvlGet("__assoc_types", stbl);
    if ((at === null)) {
      return null;
    } else {
      const h = xaAvlGet(hs, tail(at));
      if ((h === null)) {
        return null;
      } else {
        return tail(h);
      }
    }
  }
}

/** Queries declared type existence and generic arity from either the typechecker's `stypes` or macro AVL table. */
export function xaLookupTdeclInfo(nm: unknown, stbl: unknown, isstypes: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else if (al_truthy(isstypes)) {
    const tm = xaSbGetVal((" ?typmeta:" + nm), stbl);
    if ((!(tm === null))) {
      return [true, head(tm)];
    } else if (al_truthy(xaSbHasP(("data:" + nm), stbl))) {
      return [true, 0n];
    } else if (al_truthy(xaSbHasP(("struct:" + nm), stbl))) {
      return [true, 0n];
    } else {
      return null;
    }
  } else {
    const th = xaAvlGet(("__typ_decl:" + nm), stbl);
    if ((al_bool((th === null)) === null)) {
      return [true, nth(1n, tail(th))];
    } else {
      return null;
    }
  }
}

/**
 * Non-nil members of a closed union's member list, in order. A `nil` member spells nullability, so
 * `(or nil T ...)` is exactly `(? (or T ...))`; only the other members are type arguments.
 */
export function xaOrNonnilArgs(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else if ((head(xs) === null)) {
    return xaOrNonnilArgs(tail(xs), acc);
  } else {
    return xaOrNonnilArgs(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Maps every `nil` member of a closed union's member list to the `"nil"` type the canonicalizer hoists into
 * the surrounding `(? ...)`, so a raw `(or nil T)` infers as `(? T)` instead of being poisoned to `any`.
 */
export function xaOrNilMembersAsType(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else if ((head(xs) === null)) {
    return xaOrNilMembersAsType(tail(xs), cons("nil", acc));
  } else {
    return xaOrNilMembersAsType(tail(xs), cons(head(xs), acc));
  }
}

/** Checks whether a name appears in the module-wide set of declared generic type parameter names. */
export function xaAllTparamsHasP(low: unknown, stbl: unknown, isstypes: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else if (al_truthy(isstypes)) {
    const hit = xaSbGet(" ?all_tparams", stbl);
    if ((hit === null)) {
      return null;
    } else {
      return al_bool((!(xaSbHasP(low, tail(hit)) === null)));
    }
  } else {
    const hit = xaAvlGet("__all_tparams", stbl);
    if ((hit === null)) {
      return null;
    } else {
      return al_bool((!(xaSbHasP(low, tail(hit)) === null)));
    }
  }
}

/**
 * Tests whether a lowercase name is a struct, ADT or newtype the unit declares with no type parameters, so a bare
 * mention of it in a type position is that declared type.
 */
export function xaTparamShadowedP(low: unknown, stbl: unknown, isstypes: unknown): unknown {
  const td = xaLookupTdeclInfo(low, stbl, isstypes);
  return (al_bool((!(td === null))) && al_equal(nth(1n, td), 0n));
}

/**
 * `xa-all-tparams-has-p` for a type-name position: a generic declaration's header parameter is implicitly in scope
 * outside its own header, but never over a declared nullary type of the same name (`(struct Foo ...)` next to
 * `(struct (Box foo) ...)` keeps `Foo` meaning the struct); callers consult the enclosing header's own scope first.
 */
export function xaAllTparamsTypeP(low: unknown, stbl: unknown, isstypes: unknown): unknown {
  return (
    al_truthy(xaAllTparamsHasP(low, stbl, isstypes))
      ? al_bool((xaTparamShadowedP(low, stbl, isstypes) === null))
      : null
  );
}

/** Pushes type arguments onto an explicit validation worklist tagged with `intarg` context. */
export function xaPushTargsTag(xs: unknown, tag: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaPushTargsTag(tail(xs), tag, cons(cons(head(xs), tag), stk));
  }
}

/** Explicit-stack walk checking whether an expression contains an unquoted reference to `result`. */
export function xaRetMentionsResultLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (symbolp(expr)) {
      if (al_equal(stringDowncase(al_str(expr)), "result")) {
        return true;
      } else {
        return xaRetMentionsResultLoop(rem);
      }
    } else if (pairp(expr)) {
      const hd = head(expr);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
        return xaRetMentionsResultLoop(rem);
      } else {
        return xaRetMentionsResultLoop(cons(head(expr), cons(tail(expr), rem)));
      }
    } else {
      return xaRetMentionsResultLoop(rem);
    }
  }
}

/** Detects whether a return-annotation subform mentions `result`, distinguishing refinement predicates from type args. */
export function xaRetMentionsResultP(expr: unknown): unknown {
  return xaRetMentionsResultLoop([expr]);
}

/**
 * Recognizes the list spelling of an effect type argument, `(!io !actors)`, so an effect-parameterized struct,
 * ADT or alias takes several effects where a bare `!io` token supplies one; `(!vec i64)` stays a uniqueness
 * annotation because its head is an FBIP base, not a capability or effect variable.
 */
export function xaEffListTargP(expr: unknown): unknown {
  return (
    pairp(expr)
      ? (
        al_truthy(xaProperListP(expr))
          ? (symbolp(head(expr)) ? xaFnEffListSyntaxP(expr) : null)
          : null
      )
      : null
  );
}

/** Explicit-stack predicate verifying syntactic well-formedness and arity of a gradual/generic type expression. */
export function xaIsTypeExprLoop(stk: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown, strict: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const expr = head(head(stk));
    const intarg = tail(head(stk));
    const rem = tail(stk);
    if (((intarg === null) && (al_truthy(xaNtNtuP(expr)) || al_truthy(xaNtMarkerP(expr))))) {
      return xaIsTypeExprLoop(cons(cons(nth(1n, expr), null), rem), stbl, isstypes, tpset, allow_alltp, strict);
    } else if (((intarg === null) && al_truthy(xaBorTypeP(expr)))) {
      return xaIsTypeExprLoop(cons(cons(xaBorErase(expr), null), rem), stbl, isstypes, tpset, allow_alltp, strict);
    } else if (symbolp(expr)) {
      const s = stringDowncase(al_str(expr));
      if (((al_len(s) > 1n) && al_equal(al_at(s, 0n), 33n))) {
        if ((!(xaEffTokenName(expr) === null))) {
          return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        } else if (((intarg === null) && al_truthy(xaTypeFbipBaseP(al_sub(s, 1n, al_len(s)))))) {
          return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        } else {
          return null;
        }
      } else if (al_truthy(xaPrimTypeNameInP(s, stbl, isstypes))) {
        if ((al_equal(s, "values") ||
          al_equal(s, "struct") ||
          al_equal(s, "data") ||
          al_equal(s, "type") ||
          al_equal(s, "module") ||
          al_equal(s, "import") ||
          al_equal(s, "t") ||
          al_equal(s, "nil") ||
          al_equal(s, "_") ||
          al_equal(s, "?") ||
          al_equal(s, "or") ||
          al_equal(s, "tuple"))) {
          return null;
        } else {
          return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        }
      } else if (((!(tpset === null)) && (!(xaSbHasP(s, tpset) === null)))) {
        return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
      } else if ((al_truthy(allow_alltp) && al_truthy(xaAllTparamsTypeP(s, stbl, isstypes)))) {
        return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
      } else {
        const td = xaLookupTdeclInfo(s, stbl, isstypes);
        if ((td === null)) {
          if ((al_truthy(strict) || al_truthy(intarg))) {
            return null;
          } else {
            return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
          }
        } else if ((nth(1n, td) > 0n)) {
          return null;
        } else {
          return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        }
      }
    } else if ((pairp(expr) && al_truthy(xaProperListP(expr)) && symbolp(head(expr)))) {
      const s = stringDowncase(al_str(head(expr)));
      const args = tail(expr);
      const argc = xaListLen(args);
      const td = xaLookupTdeclInfo(s, stbl, isstypes);
      if (al_truthy(xaRecTypeP(expr))) {
        if (((!(intarg === null)) && al_truthy(xaRecUniqueP(expr)))) {
          return null;
        } else {
          return xaIsTypeExprLoop(xaPushTargsTag(reverse(xaRecRawFieldTypes(expr)), true, rem), stbl, isstypes, tpset, allow_alltp, strict);
        }
      } else if (al_truthy(xaSymTypeQuoteP(expr))) {
        if ((xaSymQuoteExprName(expr) === null)) {
          return null;
        } else {
          return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        }
      } else if (((!(intarg === null)) && al_truthy(xaEffListTargP(expr)))) {
        return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
      } else if (((!(td === null)) && (nth(1n, td) > 0n))) {
        if (al_equal(nth(1n, td), argc)) {
          return xaIsTypeExprLoop(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, strict);
        } else {
          return null;
        }
      } else if ((!(xaVecnParse(expr) === null))) {
        const pr = xaVecnParse(expr);
        if ((xaVecnLenArgOkP(nth(2n, pr), stbl, isstypes, tpset, allow_alltp) === null)) {
          return null;
        } else if ((al_equal(al_at(s, 0n), 33n) && (!(intarg === null)))) {
          return null;
        } else if (al_equal(nth(0n, pr), "vec")) {
          return xaIsTypeExprLoop(cons(cons(nth(1n, pr), true), rem), stbl, isstypes, tpset, allow_alltp, strict);
        } else {
          return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        }
      } else if (al_equal(s, "!vec")) {
        if (((intarg === null) && al_equal(argc, 1n))) {
          return xaIsTypeExprLoop(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, strict);
        } else {
          return null;
        }
      } else if (al_equal(s, "!map")) {
        if (((intarg === null) && al_equal(argc, 2n))) {
          return xaIsTypeExprLoop(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, strict);
        } else {
          return null;
        }
      } else if (al_truthy(xaBuiltinTypeCtorP(s))) {
        if (al_equal(s, "struct")) {
          if ((al_equal(argc, 1n) && symbolp(head(args)))) {
            return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict);
          } else {
            return null;
          }
        } else if ((al_equal(s, "vec") ||
          al_equal(s, "list") ||
          al_equal(s, "pvec") ||
          al_equal(s, "?") ||
          al_equal(s, "future") ||
          al_equal(s, "pid"))) {
          if (al_equal(argc, 1n)) {
            return xaIsTypeExprLoop(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, strict);
          } else {
            return null;
          }
        } else if (al_equal(s, "or")) {
          const nn = xaOrNonnilArgs(args, null);
          if (((argc >= 2n) && pairp(nn))) {
            return xaIsTypeExprLoop(xaPushTargsTag(reverse(nn), true, rem), stbl, isstypes, tpset, allow_alltp, strict);
          } else {
            return null;
          }
        } else if ((al_equal(s, "map") || al_equal(s, "pair"))) {
          if (al_equal(argc, 2n)) {
            return xaIsTypeExprLoop(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, strict);
          } else {
            return null;
          }
        } else if ((al_equal(s, "values") || al_equal(s, "tuple"))) {
          if ((argc >= 1n)) {
            return xaIsTypeExprLoop(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, strict);
          } else {
            return null;
          }
        } else if (((al_equal(argc, 2n) || (al_equal(argc, 3n) && al_truthy(xaFnEffSyntaxP(nth(2n, args))))) &&
          al_truthy(xaProperListP(head(args))))) {
          return xaIsTypeExprLoop(xaPushTargsTag(reverse(head(args)), true, cons(cons(nth(1n, args), true), rem)), stbl, isstypes, tpset, allow_alltp, strict);
        } else {
          return null;
        }
      } else if (al_truthy((() => {
        const aar = xaMacAssocArity(s, stbl, isstypes);
        return (al_truthy(aar) ? al_equal(aar, argc) : null);
      })())) {
        return xaIsTypeExprLoop(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, strict);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Validates a type expression, leaving a field provisional only in isolated XIF discovery. */
export function xaNormTypeValidateLoop(stk: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  return xaNormTypeValidateCore(stk, stbl, isstypes, tpset, allow_alltp, (al_bool((isstypes === null)) && al_bool((!(xaAvlGet("__xif_partial_fields", stbl) === null)))), null);
}

/**
 * Explicit-stack validation; returns nil if a Phase-1 field refers to any unresolved external type argument. A nested
 * `(values ...)` is rejected except in a `(fn (A ...) R)` return slot (tagged `'fnret`); it is only a return type.
 */
export function xaNormTypeValidateCore(stk: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown, partial: unknown, pending: unknown): unknown {
  if ((stk === null)) {
    return al_bool((pending === null));
  } else {
    const expr = head(head(stk));
    const intarg = tail(head(stk));
    const rem = tail(stk);
    if (((expr === null) || al_equal(expr, 0n) || al_equal(expr, 1n))) {
      if (al_truthy(intarg)) {
        throw new Error(("Type error: invalid type argument " + al_str(expr)));
      } else {
        return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (stringp(expr)) {
      if (al_truthy(intarg)) {
        throw new Error(("Type error: invalid type argument " + expr));
      } else {
        return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (symbolp(expr)) {
      const s = stringDowncase(al_str(expr));
      if (al_truthy(xaBorHeadP(s))) {
        const _bb = (al_truthy(intarg) ? (() => { throw new Error(xaBorPosMsg()); })() : xaBorBase(expr));
        return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      } else if (((al_len(s) > 0n) && al_equal(al_at(s, 0n), 33n))) {
        if ((!(xaEffTokenName(expr) === null))) {
          return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        } else if (al_truthy(intarg)) {
          throw new Error("Type error: uniqueness annotation ! is only allowed at top level");
        } else {
          const _ub = xaTypeUniqueBase(s);
          return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        }
      } else if (al_truthy(xaPrimTypeNameInP(s, stbl, isstypes))) {
        if (al_equal(s, "?")) {
          throw new Error("Type error: Type ? expects 1 type argument, got 0");
        } else if (al_equal(s, "or")) {
          throw new Error("Type error: Type or expects at least 2 type arguments, got 0");
        } else if (al_equal(s, "tuple")) {
          throw new Error("Type error: tuple expects at least 1 type argument");
        } else if (((intarg === null) && al_equal(s, "values"))) {
          throw new Error("Type error: invalid type expression values");
        } else if ((al_equal(s, "values") ||
          al_equal(s, "struct") ||
          al_equal(s, "data") ||
          al_equal(s, "type") ||
          al_equal(s, "module") ||
          al_equal(s, "import") ||
          al_equal(s, "_"))) {
          throw new Error(((al_truthy(intarg) ? "Type error: invalid type argument " : "Type error: invalid type ") + s));
        } else if ((al_truthy(intarg) && (al_equal(s, "t") || al_equal(s, "nil")))) {
          throw new Error(("Type error: invalid type argument " + s));
        } else {
          return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        }
      } else if ((((!(tpset === null)) && (!(xaSbHasP(s, tpset) === null))) ||
        (al_truthy(allow_alltp) && al_truthy(xaAllTparamsTypeP(s, stbl, isstypes))))) {
        return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      } else {
        const td = xaLookupTdeclInfo(s, stbl, isstypes);
        if (((!(td === null)) && (nth(1n, td) > 0n))) {
          throw new Error(("Type error: Type " + (s + (" expects " + (al_str(nth(1n, td)) + ((al_equal(nth(1n, td), 1n) ? " type argument" : " type arguments") + ", got 0"))))));
        } else if (((td === null) && al_truthy(intarg) && al_truthy(xaNumericTypeNameP(s)))) {
          return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        } else if (((td === null) && al_truthy(intarg))) {
          if (al_truthy(partial)) {
            return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, true);
          } else {
            throw new Error(("Type error: unknown type argument " + s));
          }
        } else {
          return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        }
      }
    } else if ((pairp(expr) && al_truthy(xaProperListP(expr)) && symbolp(head(expr)))) {
      return xaNormTypeValidateApp(expr, intarg, rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
    } else {
      throw new Error(("Type error: invalid type expression " + al_str(expr)));
    }
  }
}

/**
 * Pair arm of `xa-norm-type-validate-core`: validates one parameterized application `(head args ...)` (records,
 * singleton quotes, length-indexed vectors, unique containers, declared generics and builtin constructors) and
 * continues the worklist. Split out so the core walker stays under the function size cap.
 */
export function xaNormTypeValidateApp(expr: unknown, intarg: unknown, rem: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown, partial: unknown, pending: unknown): unknown {
  const hs = stringDowncase(al_str(head(expr)));
  const args = tail(expr);
  const td = xaLookupTdeclInfo(hs, stbl, isstypes);
  const got = xaListLen(args);
  if (al_equal(hs, "__xa_ntbase")) {
    return xaNormTypeValidateCore(cons(cons(head(args), null), rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
  } else if ((al_truthy(intarg) && al_truthy(xaStrIn(hs, "__xa_ntu", "__xa_ntb")))) {
    throw new Error((
  al_equal(hs, "__xa_ntb")
    ? xaBorPosMsg()
    : "Type error: uniqueness annotation ! is only allowed at top level"
));
  } else if (al_truthy(xaStrIn(hs, "__xa_ntu", "__xa_ntb"))) {
    return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
  } else if (al_truthy(xaBorTypeP(expr))) {
    const _bb = (al_truthy(intarg) ? (() => { throw new Error(xaBorPosMsg()); })() : xaBorBase(expr));
    return xaNormTypeValidateCore(cons(cons(xaBorErase(expr), null), rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
  } else if (al_truthy(xaRecTypeP(expr))) {
    return xaNormTypeValidateRec(expr, intarg, rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
  } else if (al_truthy(xaSymTypeQuoteP(expr))) {
    const _qn = xaSymTypeQuoteName(expr);
    return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
  } else if ((!(xaVecnParse(expr) === null))) {
    const pr = xaVecnParse(expr);
    const _n = xaVecnNormLen(pr, expr, stbl, isstypes, tpset, allow_alltp);
    if ((al_equal(al_at(hs, 0n), 33n) && (!(intarg === null)))) {
      throw new Error("Type error: uniqueness annotation ! is only allowed at top level");
    } else if (al_equal(nth(0n, pr), "vec")) {
      return xaNormTypeValidateCore(cons(cons(nth(1n, pr), true), rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
    } else {
      return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
    }
  } else if (((al_len(hs) > 0n) && al_equal(al_at(hs, 0n), 33n))) {
    if (((!(intarg === null)) && al_truthy(xaEffListTargP(expr)))) {
      return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
    } else if (al_truthy(intarg)) {
      throw new Error("Type error: uniqueness annotation ! is only allowed at top level");
    } else {
      const _ub = xaTypeUniqueBase(expr);
      return xaNormTypeValidateCore(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
    }
  } else if (((!(td === null)) && (nth(1n, td) > 0n))) {
    const want = nth(1n, td);
    if ((!(al_equal(want, got)))) {
      throw new Error(("Type error: Type " + (hs + (" expects " + (al_str(want) + ((al_equal(want, 1n) ? " type argument, got " : " type arguments, got ") + al_str(got)))))));
    } else {
      return xaNormTypeValidateCore(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
    }
  } else if (al_truthy(xaBuiltinTypeCtorP(hs))) {
    if (al_equal(hs, "struct")) {
      if (((!(al_equal(got, 1n))) || (symbolp(head(args)) === null))) {
        throw new Error("Type error: invalid struct type specifier");
      } else {
        return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if ((al_equal(hs, "vec") ||
      al_equal(hs, "list") ||
      al_equal(hs, "pvec") ||
      al_equal(hs, "?") ||
      al_equal(hs, "future") ||
      al_equal(hs, "pid"))) {
      if ((!(al_equal(got, 1n)))) {
        throw new Error(("Type error: Type " + (hs + (" expects 1 type argument, got " + al_str(got)))));
      } else {
        return xaNormTypeValidateCore(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (al_equal(hs, "or")) {
      const nn = xaOrNonnilArgs(args, null);
      if ((got < 2n)) {
        throw new Error(("Type error: Type or expects at least 2 type arguments, got " + al_str(got)));
      } else if ((nn === null)) {
        throw new Error("Type error: union type or cannot contain only nil");
      } else {
        return xaNormTypeValidateCore(xaPushTargsTag(reverse(nn), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if ((al_equal(hs, "map") || al_equal(hs, "pair"))) {
      if ((!(al_equal(got, 2n)))) {
        throw new Error(("Type error: Type " + (hs + (" expects 2 type arguments, got " + al_str(got)))));
      } else {
        return xaNormTypeValidateCore(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (al_equal(hs, "values")) {
      if ((got < 1n)) {
        throw new Error("Type error: Type values expects at least 1 type argument, got 0");
      } else if ((al_truthy(intarg) && (!(al_eq(intarg, sym("fnret")))))) {
        throw new Error(("Type error: (values ...) is only allowed as a return type, got " + formatSexp(expr)));
      } else {
        return xaNormTypeValidateCore(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (al_equal(hs, "tuple")) {
      if ((got < 1n)) {
        throw new Error("Type error: tuple expects at least 1 type argument");
      } else {
        return xaNormTypeValidateCore(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (al_equal(hs, "fn")) {
      if ((((!(al_equal(got, 2n))) && (!(al_equal(got, 3n)))) || (xaProperListP(head(args)) === null))) {
        throw new Error("Type error: invalid fn type specifier");
      } else {
        const _eff = (al_equal(got, 3n) ? xaParseFnTypeEff(nth(2n, args), null, null) : null);
        return xaNormTypeValidateCore(xaPushTargsTag(reverse(head(args)), true, cons(cons(nth(1n, args), sym("fnret")), rem)), stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else {
      throw new Error(("Type error: invalid type expression " + al_str(expr)));
    }
  } else if ((td === null)) {
    const aar = xaMacAssocArity(hs, stbl, isstypes);
    if ((!(aar === null))) {
      if ((!(al_equal(aar, got)))) {
        throw new Error(("Type error: associated type " + (hs + (" expects " + (al_str(aar) + ((al_equal(aar, 1n) ? " type argument, got " : " type arguments, got ") + al_str(got)))))));
      } else {
        return xaNormTypeValidateCore(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (al_truthy(xaPrimTypeNameP(hs))) {
      throw new Error(("Type error: Type " + (hs + (" expects 0 type arguments, got " + al_str(got)))));
    } else if (al_truthy(partial)) {
      return xaNormTypeValidateCore(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, partial, true);
    } else {
      throw new Error(("Type error: unknown parameterized type " + hs));
    }
  } else {
    const want = nth(1n, td);
    if ((!(al_equal(want, got)))) {
      throw new Error(("Type error: Type " + (hs + (" expects " + (al_str(want) + ((al_equal(want, 1n) ? " type argument, got " : " type arguments, got ") + al_str(got)))))));
    } else {
      return xaNormTypeValidateCore(xaPushTargsTag(reverse(args), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
    }
  }
}

/**
 * Record arm of `xa-norm-type-validate-app`: parses the field grammar (keys, duplicates, `&open` placement),
 * rejects `!record` below the top level and an undeclared row variable, and queues every field type as a type
 * argument.
 */
export function xaNormTypeValidateRec(expr: unknown, intarg: unknown, rem: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown, partial: unknown, pending: unknown): unknown {
  const pr = xaRecParse(expr);
  const rv = xaRecPRow(pr);
  const _l = xaVlinCheckRecordFields(xaRecRawFieldTypes(expr));
  if (((!(intarg === null)) && al_truthy(xaRecUniqueP(expr)))) {
    throw new Error("Type error: uniqueness annotation ! is only allowed at top level");
  } else if (((!(rv === null)) &&
    (!(stbl === null)) &&
    (((!(tpset === null)) ? xaSbHasP(rv, tpset) : null) === null) &&
    ((al_truthy(allow_alltp) ? xaAllTparamsHasP(rv, stbl, isstypes) : null) === null))) {
    throw new Error(("Type error: row variable " + (rv + " is not declared in the header")));
  } else {
    return xaNormTypeValidateCore(xaPushTargsTag(reverse(xaRecRawFieldTypes(expr)), true, rem), stbl, isstypes, tpset, allow_alltp, partial, pending);
  }
}

/** Validates a surface type expression against declared types and normalizes it to internal gradual-type form. */
export function xaNormTypeValIn(typ: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  const _v = xaNormTypeValidateLoop([cons(typ, null)], stbl, isstypes, tpset, allow_alltp);
  return xaNormTypeIn(typ, stbl, isstypes, tpset, allow_alltp);
}

/** Peels one or more `(? ...)` nullable wrappers and normalizes the inner type to its runtime guard code. */
export function xaNormOptTypeIn(inner: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  if ((pairp(inner) &&
    symbolp(head(inner)) &&
    al_equal(stringDowncase(al_str(head(inner))), "?") &&
    pairp(tail(inner)))) {
    return xaNormOptTypeIn(nth(1n, inner), stbl, isstypes, tpset, allow_alltp);
  } else {
    const c = xaNormTypeIn(inner, stbl, isstypes, tpset, allow_alltp);
    if ((al_equal(c, 0n) || al_equal(c, "bool") || al_equal(c, "list"))) {
      return c;
    } else if (al_equal(c, 1n)) {
      return "opt:i64";
    } else if ((stringp(c) && (al_len(c) >= 4n) && al_equal(al_sub(c, 0n, 4n), "opt:"))) {
      return c;
    } else if (stringp(c)) {
      return ("opt:" + c);
    } else if ((pairp(c) && al_eq(head(c), sym("opt")))) {
      return c;
    } else if (al_truthy(xaNormOrDescP(c))) {
      return cons(sym("opt"), c);
    } else {
      return 0n;
    }
  }
}

/**
 * Tests whether a normalized runtime type descriptor is the closed-union form `(or m1 m2 ...)`
 * (or the flow-narrowed `(or-inf m1 m2 ...)` variant the mono pass builds on false branches).
 */
export function xaNormOrDescP(c: unknown): unknown {
  return (pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf"))));
}

/**
 * Tests whether a normalized runtime type descriptor carries no runtime information (`any`-like), so a
 * union containing it degrades to the unguarded `0` descriptor.
 */
export function xaNormOrTrivialP(c: unknown): unknown {
  return (al_equal(c, 0n) || (al_equal(c, "any") || al_equal(c, "bool")));
}

/** Tail-recursive membership test deduplicating normalized union members by structural equality. */
export function xaNormDescMemberP(c: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), c)) {
    return true;
  } else {
    return xaNormDescMemberP(c, tail(xs));
  }
}

/**
 * Prepends one normalized member to a union accumulator `(reversed-members . nullable-flag)`, flattening
 * nested `(or ...)` / `(opt ...)` descriptors, hoisting `"opt:<inner>"` nullability, and skipping duplicates.
 */
export function xaNormOrAdd(c: unknown, acc: unknown): unknown {
  if (al_truthy(xaNormOrDescP(c))) {
    return xaNormOrAddList(tail(c), acc);
  } else if ((pairp(c) && al_eq(head(c), sym("opt")))) {
    return xaNormOrAdd(tail(c), cons(head(acc), true));
  } else if ((stringp(c) && al_truthy(xaTypIsOptP(c)))) {
    return xaNormOrAdd(xaTypOptInner(c), cons(head(acc), true));
  } else if (al_truthy(xaNormDescMemberP(c, head(acc)))) {
    return acc;
  } else {
    return cons(cons(c, head(acc)), tail(acc));
  }
}

/** Folds a member list into a deduplicated union accumulator. */
export function xaNormOrAddList(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xaNormOrAddList(tail(ms), xaNormOrAdd(head(ms), acc));
  }
}

/**
 * Finalizes normalized union members into a runtime descriptor, keeping the legacy `"opt:<inner>"` string
 * form for a single nullable member so existing guard emitters stay unchanged.
 */
export function xaNormOrFin(rs: unknown, optp: unknown): unknown {
  if ((rs === null)) {
    return 0n;
  } else if (((tail(rs) === null) && (optp === null))) {
    return head(rs);
  } else if ((tail(rs) === null)) {
    const m = head(rs);
    if (al_equal(m, 1n)) {
      return "opt:i64";
    } else if (stringp(m)) {
      return ("opt:" + m);
    } else {
      return cons(sym("opt"), m);
    }
  } else if (al_truthy(optp)) {
    return cons(sym("opt"), cons(sym("or"), rs));
  } else {
    return cons(sym("or"), rs);
  }
}

/**
 * Normalizes `(or T1 T2 ...)` to its runtime descriptor: `0` when any member is trivial (`any`/`bool`),
 * otherwise the deduplicated, nullability-hoisted `(or ...)` / `(opt or ...)` descriptor (a `nil` member
 * only marks the union nullable).
 */
export function xaNormOrMembers(ms: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return xaNormOrFin(reverse(head(acc)), tail(acc));
  } else if ((head(ms) === null)) {
    return xaNormOrMembers(tail(ms), stbl, isstypes, tpset, allow_alltp, cons(head(acc), true));
  } else {
    const c = xaNormTypeIn(head(ms), stbl, isstypes, tpset, allow_alltp);
    if (al_truthy(xaNormOrTrivialP(c))) {
      return 0n;
    } else {
      return xaNormOrMembers(tail(ms), stbl, isstypes, tpset, allow_alltp, xaNormOrAdd(c, acc));
    }
  }
}

/**
 * Normalizes a closed union type expression's member list to one runtime descriptor, rejecting a repeated
 * singleton symbol member first so an unreachable arm never reaches `case` exhaustiveness.
 */
export function xaNormOrTypeIn(ms: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  const _d = xaSymChkUnionDups(ms);
  return xaNormOrMembers(ms, stbl, isstypes, tpset, allow_alltp, cons(null, null));
}

/**
 * Tests whether a raw type is a bare symbol naming one of the enclosing header's own type parameters, which a
 * same-named newtype must not capture inside that header's scope.
 */
export function xaNormOwnTparamP(typ: unknown, tpset: unknown): unknown {
  return (
    symbolp(typ) &&
    (
      al_bool((!(typ === null))) &&
      (
        al_bool((!(tpset === null))) &&
        al_bool((!(xaSbHasP(stringDowncase(al_str(typ)), tpset) === null)))
      )
    )
  );
}

/** Normalizes a type annotation to internal representation (`0`=any, `1`=i64, or canonical string), erasing type vars. */
export function xaNormTypeIn(typ: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  const resolved = (
    (stbl === null)
      ? true
      : xaNormTypeValidateLoop([cons(typ, null)], stbl, isstypes, tpset, allow_alltp)
  );
  if (((resolved === null) || (typ === null))) {
    return 0n;
  } else if ((al_equal(typ, 0n) || al_equal(typ, 1n))) {
    return typ;
  } else if (al_truthy(xaNtMarkerP(typ))) {
    return xaNormTypeIn(nth(1n, typ), stbl, isstypes, tpset, allow_alltp);
  } else if ((al_truthy(xaNtNtuP(typ)) || al_truthy(xaNtNtbP(typ)))) {
    return xaNormTypeIn(nth(1n, typ), stbl, isstypes, tpset, allow_alltp);
  } else if (((!(xaNtCodeOfRaw(typ, stbl) === null)) && (xaNormOwnTparamP(typ, tpset) === null))) {
    return xaNtNormCode(typ, stbl);
  } else if (al_truthy(xaBorTypeP(typ))) {
    return xaNormTypeIn(xaBorErase(typ), stbl, isstypes, tpset, allow_alltp);
  } else if ((!(xaVecnParse(typ) === null))) {
    const pr = xaVecnParse(typ);
    return xaVecnDesc(nth(0n, pr), xaVecnNormLen(pr, typ, stbl, isstypes, tpset, allow_alltp));
  } else if (al_truthy(xaRecTypeP(typ))) {
    const _l = xaVlinCheckRecordFields(xaRecRawFieldTypes(typ));
    return xaRecCode(typ, [stbl, isstypes, tpset, allow_alltp]);
  } else if (al_truthy(xaTypeIsUniqueP(typ))) {
    return xaTypeUniqueBase(typ);
  } else if (stringp(typ)) {
    if (al_equal(typ, "any")) {
      return 0n;
    } else if ((al_equal(typ, "i64") || al_equal(typ, "fixnum"))) {
      return 1n;
    } else if (al_equal(typ, "int")) {
      return "int";
    } else if ((al_equal(typ, "num") || al_equal(typ, "number"))) {
      return "num";
    } else {
      return typ;
    }
  } else if (symbolp(typ)) {
    const s = stringDowncase(al_str(typ));
    if ((((!(tpset === null)) && (!(xaSbHasP(s, tpset) === null))) ||
      (al_truthy(allow_alltp) && al_truthy(xaAllTparamsTypeP(s, stbl, isstypes))))) {
      return 0n;
    } else if ((al_truthy(xaNumPrimNameP(s)) &&
      ((!(xaLookupTdeclInfo(s, stbl, isstypes) === null)) || al_truthy(xaTdeclAnyP(s, stbl))))) {
      return ("struct:" + s);
    } else {
      return xaNormSymType(s);
    }
  } else if ((pairp(typ) && symbolp(head(typ)))) {
    const hs = stringDowncase(al_str(head(typ)));
    const td = xaLookupTdeclInfo(hs, stbl, isstypes);
    if (al_truthy(xaSymTypeQuoteP(typ))) {
      return xaSymTypeQuoteNorm(typ);
    } else if (((!(td === null)) && (nth(1n, td) > 0n))) {
      return ("struct:" + hs);
    } else if (al_equal(hs, "vec")) {
      return "vec";
    } else if (al_equal(hs, "list")) {
      return "list";
    } else if (al_equal(hs, "pvec")) {
      return "pvec";
    } else if (al_equal(hs, "map")) {
      return "map";
    } else if (al_equal(hs, "pair")) {
      return "pair";
    } else if (al_equal(hs, "values")) {
      return 0n;
    } else if (al_equal(hs, "fn")) {
      return "fn";
    } else if (al_equal(hs, "future")) {
      return "future";
    } else if (al_equal(hs, "pid")) {
      return "pid";
    } else if (al_equal(hs, "or")) {
      return xaNormOrTypeIn(tail(typ), stbl, isstypes, tpset, allow_alltp);
    } else if (al_equal(hs, "tuple")) {
      return ("tup:" + al_str(xaListLen(tail(typ))));
    } else if (al_equal(hs, "?")) {
      return xaNormOptTypeIn(nth(1n, typ), stbl, isstypes, tpset, allow_alltp);
    } else if ((al_equal(hs, "struct") && pairp(tail(typ)) && symbolp(nth(1n, typ)))) {
      return ("struct:" + stringDowncase(al_str(nth(1n, typ))));
    } else {
      return ("struct:" + hs);
    }
  } else {
    return 0n;
  }
}

/** Maps a lowercased atomic type symbol to `0` (`any`), `1` (`i64`), a primitive tag, or `"struct:<name>"`. */
export function xaNormSymType(s: unknown): unknown {
  if ((al_equal(s, "any") || al_equal(s, "t") || al_equal(s, "nil"))) {
    return 0n;
  } else if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
    return 1n;
  } else if (al_equal(s, "int")) {
    return "int";
  } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
    return "num";
  } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
    return "f64";
  } else if ((al_equal(s, "bool") || al_equal(s, "boolean"))) {
    return "bool";
  } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
    return "str";
  } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
    return "sym";
  } else if (al_equal(s, "slice")) {
    return "slice";
  } else if (al_equal(s, "strbuf")) {
    return "strbuf";
  } else if (al_equal(s, "ext-bytes")) {
    return "ext-bytes";
  } else if (al_equal(s, "mut-bytes")) {
    return "mut-bytes";
  } else if ((al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"))) {
    return s;
  } else if ((al_equal(s, "vec") || al_equal(s, "vector"))) {
    return "vec";
  } else if (al_equal(s, "pvec")) {
    return "pvec";
  } else if (al_equal(s, "map")) {
    return "map";
  } else if (al_equal(s, "pid")) {
    return "pid";
  } else if (al_equal(s, "pair")) {
    return "pair";
  } else if (al_equal(s, "list")) {
    return "list";
  } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
    return "fn";
  } else if (al_equal(s, "future")) {
    return "future";
  } else {
    return ("struct:" + s);
  }
}

/** Formats an internal gradual-type tag (`0`, `1`, string, or `(or ...)` / `(opt ...)` descriptor) back into a displayable name for error messages. */
export function xaTypName(typ: unknown): unknown {
  if (al_equal(typ, 0n)) {
    return "any";
  } else if (al_equal(typ, 1n)) {
    return "i64";
  } else if (al_equal(typ, "i64b")) {
    return "int";
  } else if (al_truthy(xaNtCodeP(typ))) {
    return xaNtCodeName(typ);
  } else if (stringp(typ)) {
    if (al_truthy(xaSymLitP(typ))) {
      return xaSymDisp(typ);
    } else {
      return typ;
    }
  } else if (pairp(typ)) {
    return xaTypDescName(typ);
  } else {
    return "any";
  }
}

/** Formats a compound runtime type descriptor (`(or m ...)`, `(or-inf m ...)`, `(opt . inner)`) for diagnostics. */
export function xaTypDescName(typ: unknown): unknown {
  if ((al_eq(head(typ), sym("or")) || al_eq(head(typ), sym("or-inf")))) {
    return ("(or" + (xaTypNameJoin(tail(typ), "") + ")"));
  } else if (al_eq(head(typ), sym("opt"))) {
    return ("(? " + (xaTypName(tail(typ)) + ")"));
  } else {
    return "any";
  }
}

/** Appends space-separated displayable names of every union member onto `acc`. */
export function xaTypNameJoin(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaTypNameJoin(tail(xs), (acc + (" " + xaTypName(head(xs)))));
  }
}

/** Tests whether an internal gradual type represents a user-defined struct or ADT (`"struct:..."`). */
export function xaTypIsStructP(tp: unknown): unknown {
  return (stringp(tp) && (al_bool((al_len(tp) >= 7n)) && al_equal(al_sub(tp, 0n, 7n), "struct:")));
}

/** Tests whether an internal gradual type represents a nullable wrapper (`"opt:..."`). */
export function xaTypIsOptP(tp: unknown): unknown {
  return (stringp(tp) && (al_bool((al_len(tp) >= 4n)) && al_equal(al_sub(tp, 0n, 4n), "opt:")));
}

/** Unwraps an `"opt:..."` internal gradual type to its underlying non-nullable code (`"opt:i64"` -> `1`). */
export function xaTypOptInner(tp: unknown): unknown {
  const s = al_sub(tp, 4n, al_len(tp));
  if (al_equal(s, "i64")) {
    return 1n;
  } else {
    return s;
  }
}

/** Tests whether an internal gradual type represents a fixed-arity tuple (`"tup:..."`). */
export function xaTypIsTupP(tp: unknown): unknown {
  return (stringp(tp) && (al_bool((al_len(tp) >= 4n)) && al_equal(al_sub(tp, 0n, 4n), "tup:")));
}

/**
 * Exact-integer and numeric widening of the mono pass's descriptors: `i64 <: int <: num` and `f64 <: num`
 * hold one way only; signed 62..64-bit integer literals (`"i64b"`) widen to `i64`, `int`, and `num` (matching
 * the `allowbig` codegen path) without matching non-numeric types or nominal newtypes.
 */
export function xaTypNumWidenOkP(t1: unknown, t2: unknown): unknown {
  if (al_equal(t2, "num")) {
    return (
      al_equal(t1, 1n) ||
      (al_equal(t1, "i64b") || (al_equal(t1, "int") || (al_equal(t1, "f64") || al_equal(t1, "num"))))
    );
  } else if (al_equal(t2, "int")) {
    return (al_equal(t1, 1n) || (al_equal(t1, "i64b") || al_equal(t1, "int")));
  } else if (al_equal(t2, 1n)) {
    return al_equal(t1, "i64b");
  } else {
    return null;
  }
}

/** Gradual type compatibility predicate for non-optional base types: `any` matches all, structs/tuples match `vec`, and `list`/`pair` interoperate. */
export function xaTypCompatCoreP(t1: unknown, t2: unknown): unknown {
  if ((al_equal(t1, 0n) || al_equal(t2, 0n))) {
    return true;
  } else if (al_equal(t1, t2)) {
    return true;
  } else if (al_truthy(xaTypNumWidenOkP(t1, t2))) {
    return true;
  } else if (al_truthy(xaSymWidenOkP(t1, t2))) {
    return true;
  } else if ((al_truthy(xaTypRecCodeP(t1)) || al_truthy(xaTypRecCodeP(t2)))) {
    return (al_truthy(xaTypMapLikeP(t1)) ? xaTypMapLikeP(t2) : null);
  } else if ((al_truthy(xaTypIsVecnP(t1)) || al_truthy(xaTypIsVecnP(t2)))) {
    return xaTypVecnCompatP(t1, t2);
  } else if ((al_truthy(xaTypIsStructP(t1)) && al_equal(t2, "vec"))) {
    return true;
  } else if ((al_truthy(xaTypIsTupP(t1)) && al_equal(t2, "vec"))) {
    return true;
  } else if ((al_equal(t1, "vec") && al_truthy(xaTypIsTupP(t2)))) {
    return true;
  } else {
    return (
      (al_equal(t1, "list") && al_equal(t2, "pair")) ||
      (al_equal(t1, "pair") && al_equal(t2, "list"))
    );
  }
}

/**
 * Coarse gradual type compatibility predicate for the legacy mono pass: enforces `"nil"` vs non-nullable
 * types while unwrapping `opt:` so flow-sensitive narrowing is enforced by `xa-gtyp-check-mod-lim`. Closed-union
 * descriptors stay permissive here (one matching member suffices); `xa-gtyp-check-mod-lim` applies the precise rule.
 */
export function xaTypCompatP(t1: unknown, t2: unknown): unknown {
  if ((al_equal(t1, 0n) || al_equal(t2, 0n))) {
    return true;
  } else if ((al_equal(t1, "nil") && al_truthy(xaNormOrDescP(t2)))) {
    return xaTypNilOkSomeP(tail(t2));
  } else if (al_truthy(xaNormOrDescP(t2))) {
    return xaTypCompatIntoSomeP(tail(t2), t1);
  } else if (al_truthy(xaNormOrDescP(t1))) {
    return xaTypCompatSomeP(tail(t1), t2);
  } else if ((pairp(t2) && al_eq(head(t2), sym("opt")))) {
    return (al_equal(t1, "nil") ? true : xaTypCompatP(t1, tail(t2)));
  } else if ((pairp(t1) && al_eq(head(t1), sym("opt")))) {
    return xaTypCompatP(tail(t1), t2);
  } else if (al_equal(t1, "nil")) {
    return (
      al_equal(t2, "nil")
        ? true
        : (al_equal(t2, "bool") ? true : (al_equal(t2, "list") ? true : xaTypIsOptP(t2)))
    );
  } else if (al_equal(t2, "nil")) {
    return null;
  } else if (al_equal(t1, t2)) {
    return true;
  } else if ((al_truthy(xaTypIsOptP(t1)) || al_truthy(xaTypIsOptP(t2)))) {
    return xaTypCompatCoreP((al_truthy(xaTypIsOptP(t1)) ? xaTypOptInner(t1) : t1), (al_truthy(xaTypIsOptP(t2)) ? xaTypOptInner(t2) : t2));
  } else {
    return xaTypCompatCoreP(t1, t2);
  }
}

/** Looks up a struct's `(field-count . field-types)` entry in `stypes`, adding `"struct:"` prefix if bare. */
export function xaTypStructRec(sname: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  if ((tt === null)) {
    return null;
  } else {
    const st = head(tail(tt));
    if ((st === null)) {
      return null;
    } else {
      const hit = xaSbGetVal(sname, st);
      if ((!(hit === null))) {
        return hit;
      } else if (((al_len(sname) >= 7n) && al_equal(al_sub(sname, 0n, 7n), "struct:"))) {
        return null;
      } else {
        return xaSbGetVal(("struct:" + stringDowncase(sname)), st);
      }
    }
  }
}

/** Looks up an ADT's metadata entry in `stypes`, normalizing bare or `"struct:"` keys to `"data:<name>"`. */
export function xaTypDataRec(dname: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  if ((tt === null)) {
    return null;
  } else {
    const st = head(tail(tt));
    if ((st === null)) {
      return null;
    } else {
      const low = stringDowncase(dname);
      const key = (((al_len(low) >= 5n) && al_equal(al_sub(low, 0n, 5n), "data:")) ? low : (((al_len(low) >= 7n) && al_equal(al_sub(low, 0n, 7n), "struct:")) ? ("data:" + al_sub(low, 7n, al_len(low))) : ("data:" + low)));
      return xaSbGetVal(key, st);
    }
  }
}

/** Returns a struct's field count from `stypes`, or nil for unknown or negative-tagged ADT records. */
export function xaTypStructNf(sname: unknown, mod: unknown): unknown {
  const rec = xaTypStructRec(sname, mod);
  if ((rec === null)) {
    return null;
  } else if ((head(rec) < 0n)) {
    return null;
  } else {
    return head(rec);
  }
}

/** Verifies a struct has 1–6 fields and all are `f64`, qualifying it for unboxed raw-f64 layout. */
export function xaTypAllF64FieldsLoop(ftypes: unknown, cnt: unknown): unknown {
  if ((ftypes === null)) {
    return (al_bool((cnt > 0n)) && al_bool((cnt <= 6n)));
  } else if ((al_equal(head(ftypes), "f64") ||
    (al_truthy(xaNtCodeP(head(ftypes))) && al_equal(xaNtCodeCls(head(ftypes)), "f")))) {
    if ((cnt >= 6n)) {
      return null;
    } else {
      return xaTypAllF64FieldsLoop(tail(ftypes), (cnt + 1n));
    }
  } else {
    return null;
  }
}

/** Tests whether a field-type list qualifies for unboxed raw-f64 struct representation (1–6 `f64` fields). */
export function xaTypAllF64FieldsP(ftypes: unknown): unknown {
  return xaTypAllF64FieldsLoop(ftypes, 0n);
}

/** Checks `" ?typmeta:"` in `stypes` to see if a struct/ADT is generic (generic types stay boxed). */
export function xaTypStypesGenericP(sname: unknown, stypes: unknown): unknown {
  if (((stringp(sname) === null) || (stypes === null))) {
    return null;
  } else {
    const base = (
      ((al_len(sname) >= 7n) && al_equal(al_sub(sname, 0n, 7n), "struct:"))
        ? al_sub(sname, 7n, al_len(sname))
        : stringDowncase(sname)
    );
    const hit = xaSbGetVal((" ?typmeta:" + base), stypes);
    return (al_bool((!(hit === null))) && al_bool((head(hit) > 0n)));
  }
}

/** Reports whether a named struct/ADT in the module is parameterized, blocking raw unboxed struct lowering. */
export function xaTypStructGenericP(sname: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  if ((tt === null)) {
    return null;
  } else {
    return xaTypStypesGenericP(sname, head(tail(tt)));
  }
}

/** Reports whether a non-generic struct uses the unboxed raw-f64 struct representation. */
export function xaTypStructAllF64P(st: unknown, mod: unknown): unknown {
  if (((stringp(st) === null) || al_truthy(xaTypStructGenericP(st, mod)))) {
    return null;
  } else {
    const rec = xaTypStructRec(st, mod);
    if ((rec === null)) {
      return null;
    } else if ((head(rec) < 0n)) {
      return null;
    } else {
      return xaTypAllF64FieldsP(tail(rec));
    }
  }
}

/** Verifies a struct has 1–6 fields and all are `i64`, qualifying it for unboxed raw-i64 layout. */
export function xaTypAllI64FieldsLoop(ftypes: unknown, cnt: unknown): unknown {
  if ((ftypes === null)) {
    return (al_bool((cnt > 0n)) && al_bool((cnt <= 6n)));
  } else if ((al_equal(head(ftypes), 1n) ||
    al_equal(head(ftypes), "i64") ||
    (al_truthy(xaNtCodeP(head(ftypes))) && al_equal(xaNtCodeCls(head(ftypes)), "i")))) {
    if ((cnt >= 6n)) {
      return null;
    } else {
      return xaTypAllI64FieldsLoop(tail(ftypes), (cnt + 1n));
    }
  } else {
    return null;
  }
}

/** Tests whether a field-type list qualifies for unboxed raw-i64 struct representation (1–6 `i64` fields). */
export function xaTypAllI64FieldsP(ftypes: unknown): unknown {
  return xaTypAllI64FieldsLoop(ftypes, 0n);
}

/** Reports whether a non-generic struct uses the unboxed raw-i64 struct representation. */
export function xaTypStructAllI64P(st: unknown, mod: unknown): unknown {
  if (((stringp(st) === null) || al_truthy(xaTypStructGenericP(st, mod)))) {
    return null;
  } else {
    const rec = xaTypStructRec(st, mod);
    if ((rec === null)) {
      return null;
    } else if ((head(rec) < 0n)) {
      return null;
    } else {
      return xaTypAllI64FieldsP(tail(rec));
    }
  }
}

/** Builtin gradual-type return table partition for tagged-fixnum (`1`) returning primitives by arity. */
export function xaTypBuiltinRetFix(hname: unknown, argc: unknown): unknown {
  if (al_equal(argc, 0n)) {
    if ((al_equal(hname, "ffi-null-ptr") || al_equal(hname, "sys-wall-seconds"))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (al_equal(argc, 1n)) {
    if (al_truthy(xaStrIn(hname, "fx-", "string-length", "char-code", "length", "vec-len", "len", "map-len", "pvec-len", "slice-len", "f64-vec-len", "i64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "u8-vec-sum", "strbuf-len", "ffi-alloc-buf", "ffi-secret-alloc", "ffi-handle-new", "ffi-handle-poison", "ffi-handle-free", "ffi-handle-valid-p", "ext-bytes-len", "mut-bytes-len", "i64-popcnt", "i64-ctz", "i64-clz"))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (al_equal(argc, 2n)) {
    if ((al_truthy(xaWordPure2P(hname)) ||
      al_truthy(xaStrIn(hname, "fx-", "fx+", "fx*", "fx/", "fxmod", "fxand", "fxor", "fxxor", "fxshl", "fxshr", "char-code-at", "byte", "bytes-skip-ws", "bytes-scan-atom", "bytes-find-html-special", "slice-ref", "i32-vec-ref", "u8-vec-ref", "i64-vec-count-distinct-sel", "ffi-ptr-add", "ffi-read-i64", "ffi-read-i64-fx", "ffi-read-i32", "ffi-read-u32", "ffi-read-u32-be", "ffi-read-u8", "ffi-zeroize!", "ffi-handle-set", "ffi-handle-put", "ext-bytes-u8-at", "ext-bytes-u16-at", "ext-bytes-u32-at", "mut-bytes-u8-at", "mut-bytes-u16-at", "mut-bytes-u32-at")))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (al_equal(argc, 3n)) {
    if (al_truthy(xaStrIn(hname, "string-find", "bytes-find-byte", "bytes-crc32c", "u8-vec-find", "ffi-write-bytes", "adler32-combine", "bytes-find-json-special", "bytes-skip-json-ws", "ffi-find-json-special", "ffi-skip-json-ws", "sys-fd-read-ptr", "sys-fd-read-exact-ptr", "sys-fd-write-ptr", "ffi-memcpy", "ffi-memset", "ffi-write-f64-vec", "ffi-write-i64-vec"))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (al_equal(argc, 4n)) {
    if (al_truthy(xaStrIn(hname, "bytes-find-byte-in", "sys-fd-write-bytes", "crc32c-u8-vec", "crc32c-str", "crc32-ieee-u8-vec", "crc32-ieee-str", "adler32-update", "ffi-write-leb128", "ffi-write-zigzag", "ffi-write-i64-dec", "ext-bytes-crc32c", "ext-bytes-cmp-str-range"))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if ((al_equal(argc, 5n) &&
    al_truthy(xaStrIn(hname, "ffi-copy-at", "ffi-parse-i64-to", "ffi-parse-f64-to", "ffi-read-leb128-to", "ffi-read-zigzag-to", "ffi-read-zigzag-array", "ffi-write-zigzag-from", "ffi-write-zigzag-array")))) {
    return 1n;
  } else if ((al_equal(argc, 6n) && al_equal(hname, "ffi-scan-copy-json-str"))) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Builtin gradual-type return table partition for boolean (`"bool"`) predicates and comparisons by arity. */
export function xaTypBuiltinRetBool(hname: unknown, argc: unknown): unknown {
  if ((al_equal(argc, 3n) &&
    al_truthy(xaStrIn(hname, "bytes-span-eq", "ffi-span-eq", "ext-bytes-eq-str-at")))) {
    return "bool";
  } else if ((al_equal(argc, 5n) && al_truthy(xaStrIn(hname, "ffi-memeq", "ext-bytes-f32-certify-slab")))) {
    return "bool";
  } else if (al_equal(argc, 1n)) {
    if (al_truthy(xaStrIn(hname, "null", "not", "pairp", "numberp", "integerp", "fixnump", "stringp", "symbolp", "vecp", "pvecp", "mapp", "pidp", "slicep", "f64p", "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp", "strbufp", "ext-bytes-p", "mut-bytes-p", "functionp", "futurep", "unix-close", "ffi-ptr-null?", "shm-ring-close", "secret-slot-live-p"))) {
      return "bool";
    } else {
      return 0n;
    }
  } else if (al_equal(argc, 2n)) {
    if (al_truthy(xaStrIn(hname, "eq", "equal", "map-has", "has", "slice-eq", "ext-bytes-eq", "unix-write", "fx<", "fx>", "fx<=", "fx>=", "fx=", "f64<", "f64>", "f64=", "<", ">", "<=", ">=", "="))) {
      return "bool";
    } else {
      return 0n;
    }
  } else if ((al_equal(argc, 5n) && al_equal(hname, "u8-vec-eq-range"))) {
    return "bool";
  } else {
    return 0n;
  }
}

/** Builtin gradual-type return table partition for string (`"str"`) primitives by arity. */
export function xaTypBuiltinRetStr(hname: unknown, argc: unknown): unknown {
  if (al_truthy(xaStrIn(hname, "string-append", "cat"))) {
    return "str";
  } else if (al_equal(argc, 1n)) {
    if (al_truthy(xaStrIn(hname, "string-downcase", "number-to-string", "sha256", "symbol-to-string", "slice-to-string", "f64->str", "bytes-concat", "str", "mmap-file", "strbuf-to-str"))) {
      return "str";
    } else {
      return 0n;
    }
  } else if (al_equal(argc, 2n)) {
    if (al_truthy(xaStrIn(hname, "hmac-sha256", "string-ref", "ffi-read-str"))) {
      return "str";
    } else {
      return 0n;
    }
  } else if (al_equal(argc, 3n)) {
    if (al_truthy(xaStrIn(hname, "substring", "sub", "bytes-from-tvec", "ext-bytes-to-str"))) {
      return "str";
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** Infers the gradual return type of a builtin call at a given arity across scalar, typed-vec, map, slice, and pid ops. */
export function xaTypBuiltinRet(hname: unknown, argc: unknown): unknown {
  const fx_2 = xaTypBuiltinRetFix(hname, argc);
  if ((!(al_equal(fx_2, 0n)))) {
    return fx_2;
  } else {
    const bl = xaTypBuiltinRetBool(hname, argc);
    if ((!(al_equal(bl, 0n)))) {
      return bl;
    } else {
      const sr = xaTypBuiltinRetStr(hname, argc);
      if ((!(al_equal(sr, 0n)))) {
        return sr;
      } else if ((al_equal(argc, 2n) &&
        al_truthy(xaStrIn(hname, "ffi-read-u64-be", "ext-bytes-i64-at", "ext-bytes-u64-at", "mut-bytes-i64-at")))) {
        return "int";
      } else if (((al_equal(argc, 1n) && al_truthy(xaStrIn(hname, "ext-bytes-from-str", "ffi-ext-bytes-wrap"))) ||
        (al_equal(argc, 3n) && al_equal(hname, "ext-bytes-slice")))) {
        return "ext-bytes";
      } else if (((al_equal(argc, 3n) &&
          al_truthy(xaStrIn(hname, "mut-bytes-set-u8!", "mut-bytes-set-u16!", "mut-bytes-set-u32!", "mut-bytes-set-i64!"))) ||
        (al_equal(argc, 4n) && al_equal(hname, "mut-bytes-fill!")) ||
        (al_equal(argc, 5n) && al_equal(hname, "mut-bytes-copy-from!")) ||
        (al_equal(argc, 6n) && al_equal(hname, "mut-bytes-swizzle4!")) ||
        (al_equal(argc, 9n) &&
          al_truthy(xaStrIn(hname, "mut-bytes-color-conv!", "mut-bytes-png-unfilter-row!", "mut-bytes-yuv420-to-rgba!"))))) {
        return "mut-bytes";
      } else if (((al_equal(argc, 1n) && al_truthy(xaStrIn(hname, "strbuf-new", "strbuf-clear!"))) ||
        al_truthy(xaStrbufUpdateP(hname, argc)))) {
        return "strbuf";
      } else if (((al_equal(argc, 1n) &&
          al_truthy(xaStrIn(hname, "f64", "f64sqrt", "f64-floor", "f64-ceil", "f64-trunc", "f64-vec-sum", "f32-vec-sum"))) ||
        (al_equal(argc, 2n) &&
          al_truthy(xaStrIn(hname, "f64+", "f64-", "f64*", "f64/", "f64-vec-ref", "f64-vec-dot", "f32-vec-ref", "f32-vec-dot", "ffi-read-f64", "ffi-read-f32"))) ||
        (al_equal(argc, 3n) && al_truthy(xaStrIn(hname, "ffi-f64-dot-ptr", "f64-vec-dot-sel"))) ||
        (al_equal(argc, 4n) &&
          al_truthy(xaStrIn(hname, "f64-vec-mask-dot", "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at"))) ||
        (al_equal(argc, 5n) && al_equal(hname, "f32-vec-dot-at")))) {
        return "f64";
      } else if (((al_equal(argc, 1n) && al_equal(hname, "f64-vec-from-list")) ||
        (al_equal(argc, 2n) && al_truthy(xaStrIn(hname, "f64-vec-add", "f64-vec-mul", "f64-vec-scale"))) ||
        (al_equal(argc, 2n) && al_equal(hname, "ffi-read-f64-vec")) ||
        (al_equal(argc, 3n) &&
          al_truthy(xaStrIn(hname, "f64-vec-axpy", "f64-vec-set", "f64-vec-mul-add1", "ffi-read-f64-vec-into!", "fd-mmap-read-f64-vec", "bytes-to-f64-vec"))) ||
        (al_equal(argc, 5n) && al_equal(hname, "f64-vec-scatter-add")) ||
        (al_equal(argc, 8n) && al_equal(hname, "f32-vec-dot-batch")) ||
        (al_equal(argc, 9n) && al_equal(hname, "ext-bytes-f32-dot-batch")) ||
        (al_equal(argc, 7n) && al_truthy(xaStrIn(hname, "f32-vec-dot-rows", "f64-beam-merge"))) ||
        (al_equal(argc, 10n) && al_truthy(xaStrIn(hname, "f32-beam-step", "f32-beam-search"))) ||
        (al_equal(argc, 6n) && al_truthy(xaStrIn(hname, "u8-vec-hamming-rows", "u8-vec-adc-rows"))) ||
        (al_equal(argc, 4n) && al_truthy(xaStrIn(hname, "f64-beam-reset", "ext-bytes-f32-beam-search"))) ||
        (al_equal(argc, 2n) && al_equal(hname, "f64-beam-pop")) ||
        (al_equal(argc, 3n) && al_equal(hname, "f64-beam-sort")))) {
        return "f64-vec";
      } else if (((al_equal(argc, 1n) && al_equal(hname, "f32-vec-from-list")) ||
        (al_equal(argc, 2n) &&
          al_truthy(xaStrIn(hname, "f32-vec-make", "f32-vec-add", "f32-vec-scale"))) ||
        (al_equal(argc, 3n) &&
          al_truthy(xaStrIn(hname, "f32-vec-set", "fd-mmap-read-f32-vec", "bytes-to-f32-vec"))))) {
        return "f32-vec";
      } else if (((al_equal(argc, 2n) && al_equal(hname, "i64-vec-make")) ||
        (al_equal(argc, 1n) && al_equal(hname, "i64-vec-from-list")) ||
        (al_equal(argc, 2n) && al_equal(hname, "ffi-read-i64-vec")) ||
        (al_equal(argc, 3n) &&
          al_truthy(xaStrIn(hname, "i64-vec-set", "fd-mmap-read-i64-vec", "bytes-to-i64-vec"))) ||
        (al_equal(argc, 4n) &&
          al_truthy(xaStrIn(hname, "i32-vec-hist", "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc"))) ||
        (al_equal(argc, 7n) && al_equal(hname, "i64-vec-jpeg-fdct8x8")))) {
        return "i64-vec";
      } else if (((al_equal(argc, 1n) && al_equal(hname, "i32-vec-from-list")) ||
        (al_equal(argc, 2n) && al_truthy(xaStrIn(hname, "i32-vec-make", "i32-vec-add"))) ||
        (al_equal(argc, 3n) &&
          al_truthy(xaStrIn(hname, "i32-vec-set", "fd-mmap-read-i32-vec", "bytes-to-i32-vec"))) ||
        (al_equal(argc, 4n) && al_equal(hname, "i32-vec-filter-sel")) ||
        (al_equal(argc, 5n) &&
          al_truthy(xaStrIn(hname, "i32-vec-filter-range", "f64-vec-filter-sel", "i32-vec-jpeg-idct8x8"))) ||
        (al_equal(argc, 6n) && al_equal(hname, "i32-vec-vp8l-xform")) ||
        (al_equal(argc, 7n) &&
          al_truthy(xaStrIn(hname, "i32-vec-pack-cond", "i32-vec-argon2-fill-block"))) ||
        (al_equal(argc, 8n) && al_equal(hname, "u8-vec-resample-h")) ||
        (al_equal(argc, 10n) && al_equal(hname, "f32-vec-rng-select")))) {
        return "i32-vec";
      } else if (((al_equal(argc, 1n) && al_equal(hname, "u8-vec-from-list")) ||
        (al_equal(argc, 2n) &&
          al_truthy(xaStrIn(hname, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes"))) ||
        (al_equal(argc, 3n) &&
          al_truthy(xaStrIn(hname, "u8-vec-set", "u8-vec-set-u16", "u8-vec-set-u32", "u8-vec-set-u56", "fd-mmap-read-u8"))) ||
        (al_equal(argc, 4n) && al_equal(hname, "u8-vec-fill")) ||
        (al_equal(argc, 5n) &&
          al_truthy(xaStrIn(hname, "i32-vec-mask-range", "u8-vec-copy-str-2d", "u8-vec-copy"))) ||
        (al_equal(argc, 6n) &&
          al_truthy(xaStrIn(hname, "f64-vec-mask-filter", "u8-vec-lut256", "u8-vec-swizzle4", "u8-vec-vp8-lpf"))) ||
        (al_equal(argc, 7n) && al_truthy(xaStrIn(hname, "u8-vec-deinterleave", "u8-vec-interleave"))) ||
        (al_equal(argc, 8n) &&
          al_truthy(xaStrIn(hname, "u8-vec-blit-2d", "u8-vec-byte-op", "u8-vec-macc-u8", "u8-vec-resample-v16"))) ||
        (al_equal(argc, 9n) && al_equal(hname, "u8-vec-png-unfilter-row")))) {
        return "u8-vec";
      } else if ((al_equal(argc, 2n) && al_equal(hname, "ffi-read-cstr"))) {
        return "opt:str";
      } else if ((al_equal(argc, 1n) && al_truthy(xaStrIn(hname, "string-to-symbol", "slice-to-symbol", "sym")))) {
        return "sym";
      } else if ((al_equal(argc, 3n) && al_equal(hname, "slice"))) {
        return "slice";
      } else if (((al_equal(argc, 0n) && al_equal(hname, "make-map")) ||
        (al_equal(argc, 1n) && al_equal(hname, "map-from-pairs")) ||
        (al_equal(argc, 2n) && al_truthy(xaStrIn(hname, "map-del", "del", "map-merge"))) ||
        (al_equal(argc, 3n) && al_equal(hname, "map-put")))) {
        return "map";
      } else if (((al_equal(argc, 0n) && al_equal(hname, "pvec-empty")) ||
        (al_equal(argc, 2n) && al_equal(hname, "pvec-push")) ||
        (al_equal(argc, 3n) && al_equal(hname, "pvec-set")))) {
        return "pvec";
      } else if ((al_truthy(xaStrIn(hname, "vec", "__xa_par_vec", "xa-jit-sandbox", "xa-jit-sandbox-stats", "xa-jit-sandbox-isolated")) ||
        (al_equal(argc, 1n) && al_equal(hname, "try-parse-lisp")) ||
        (al_equal(argc, 2n) && al_equal(hname, "pmap-vec")) ||
        (al_equal(argc, 1n) && al_equal(hname, "__xa_par_run")) ||
        (al_equal(argc, 3n) && al_equal(hname, "vec-set")))) {
        return "vec";
      } else if (((al_equal(argc, 0n) && al_equal(hname, "self")) ||
        (al_equal(argc, 2n) && al_truthy(xaStrIn(hname, "spawn", "make-pid"))))) {
        return "pid";
      } else {
        return xaWordRetType(hname, argc);
      }
    }
  }
}

