// [Alien pure view (ts) | 141 fns, 0 structs | 5 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** List of strings used across compiler-driver symbol, export, and path tables. */
export type XaCompStrList = readonly string[];

/** Pair of strings used for compiler-driver name/label mappings. */
export type XaCompStrPair = [string, string];

/** Map from string labels or symbols to 64-bit offsets or indices. */
export type XaCompU64Map = ReadonlyMap<string, bigint>;

/** Generic association list mapping keys of type `k` to values of type `v`. */
export type XaCompAlist<K, V> = readonly [K, V][];

/** String-keyed association list alias for compiler-driver tables. */
export type XaCompStrAlist<V> = readonly [string, V][];

/** Fixnum-keyed association list alias for compiler-driver tables. */
export type XaCompFxAlist<V> = readonly [bigint, V][];

/** Checked unary predicate function type used by compiler-driver filters. */
export type XaCompPred<A> = ((a0: A) => boolean);

/** Escape a string for embedding in a JSON literal (delegating to `xa-std-jx-loop`). */
export function xaJsonEscStr(s: unknown): unknown {
  return xaStdJxLoop(s, 0n, al_len(s), null);
}

/** Generate synthetic `__xa_tr_pN` parameter names so `--trace` instrumentation never collides with user parameter names. */
export function xaTraceFreshParams(params: unknown, idx: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    return xaTraceFreshParams(tail(params), (idx + 1n), cons(stringToSymbol(("__xa_tr_p" + al_str(idx))), acc));
  }
}

/** Build `((orig-param __xa_tr_pN) ...)` `let` bindings restoring user parameter names inside a traced wrapper body. */
export function xaTraceParamBnds(params: unknown, tparams: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    return xaTraceParamBnds(tail(params), tail(tparams), cons([head(params), head(tparams)], acc));
  }
}

/**
 * Reuse AIR's return-arity analysis on the uninstrumented functions. A
 * dynamic tail call reserves all result slots so its caller can still bind
 * any of the values, including the nils supplied for unavailable slots.
 */
export function xaTraceRetcntDefs(names: unknown, funs: unknown, declarations: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const name = head(names);
    const fn = xaSbGetVal(name, funs);
    const body = nth(3n, fn);
    const externP = al_bool((body === null));
    const params = xaParamNamesList(nth(2n, fn), null);
    const scalarP = al_equal(xaSbGetVal(name, declarations), 1n);
    const arity = ((al_truthy(externP) && (!al_truthy(scalarP))) ? -1n : 1n);
    const item = [name, null, arity, 0n, body, null, null, null, (al_truthy(externP) ? externP : scalarP), params];
    return xaTraceRetcntDefs(tail(names), funs, declarations, cons(item, acc));
  }
}

/** Run AIR's return-arity fixed-point analysis across the module so `--trace` wrappers preserve multi-value returns. */
export function xaTraceRetcounts(mod: unknown): unknown {
  const funs = xaCmodXcmfuns(mod);
  const declarations = xaNthSafe(5n, xaCmodCflags(mod));
  const defs = xaTraceRetcntDefs(((funs === null) ? null : mapKeys(funs)), funs, declarations, null);
  const seed = xaAirLFnsigsToRetmapDefs(defs, new Map());
  return xaAirLRetcntFpLoop(defs, seed, al_wrap((xaListLen(defs) + 2n)));
}

/** Test whether a compiler runtime flag consumes the following argv element as its value. */
export function xaCliValFlagP(a: unknown): unknown {
  return xaStrIn(
    a,
    "--call",
    "--args",
    "--arg",
    "--int-arg",
    "--file-arg",
    "--file-arg2",
    "--aln-file-arg",
    "--aln-manifest",
    "--out",
    "--out-elf",
    "--out-elf-hex",
    "--out-elf-raw",
    "--jit-aln",
    "--gc-size",
    "--gc-thresh",
    "-s",
    "--bench",
    "--repl-init",
    "--repl-step",
    "--repl-reply",
    "--turn-sep",
    "--script-file"
  );
}

/** Scan an argv tail (excluding `argv[0]`) before `--` for `--no-typecheck`, skipping values of value-taking flags. */
export function xaCliNoTypecheckLoop(argv: unknown): unknown {
  if ((pairp(argv) === null)) {
    return null;
  } else {
    const a = head(argv);
    if (al_equal(a, "--")) {
      return null;
    } else if (al_equal(a, "--no-typecheck")) {
      return true;
    } else if (al_truthy(xaCliValFlagP(a))) {
      const rest = tail(argv);
      if (pairp(rest)) {
        return xaCliNoTypecheckLoop(tail(rest));
      } else {
        return null;
      }
    } else {
      return xaCliNoTypecheckLoop(tail(argv));
    }
  }
}

/** Check the live compiler process argv (skipping `argv[0]`) for `--no-typecheck` directly (safe inside sandbox compile mode 1). */
/** @caps !io */
export function xaCliNoTypecheckDirectP(): unknown {
  const av = sysArgv();
  if (pairp(av)) {
    return xaCliNoTypecheckLoop(tail(av));
  } else {
    return null;
  }
}

/** Check the compiler process argv (skipping `argv[0]`) for `--no-typecheck`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent. */
/** @caps (!io !try) */
export function xaCliNoTypecheckP(): unknown {
  const r = xaTry(
    (() => {
      return sysArgv();
    })
  );
  if ((al_eq(al_vec_ref(r, 0n), sym("ok")) && pairp(al_vec_ref(r, 1n)))) {
    return xaCliNoTypecheckLoop(tail(al_vec_ref(r, 1n)));
  } else {
    return null;
  }
}

/** Scan an argv tail (excluding `argv[0]`) before `--` for `--strict-types`, skipping values of value-taking flags. */
export function xaCliStrictTypesLoop(argv: unknown): unknown {
  if ((pairp(argv) === null)) {
    return null;
  } else {
    const a = head(argv);
    if (al_equal(a, "--")) {
      return null;
    } else if (al_equal(a, "--strict-types")) {
      return true;
    } else if (al_truthy(xaCliValFlagP(a))) {
      const rest = tail(argv);
      if (pairp(rest)) {
        return xaCliStrictTypesLoop(tail(rest));
      } else {
        return null;
      }
    } else {
      return xaCliStrictTypesLoop(tail(argv));
    }
  }
}

/** Check the live compiler process argv (skipping `argv[0]`) for `--strict-types` directly (safe inside sandbox compile mode 1). */
/** @caps !io */
export function xaCliStrictTypesDirectP(): unknown {
  const av = sysArgv();
  if (pairp(av)) {
    return xaCliStrictTypesLoop(tail(av));
  } else {
    return null;
  }
}

/** Check the compiler process argv (skipping `argv[0]`) for `--strict-types`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent. */
/** @caps (!io !try) */
export function xaCliStrictTypesP(): unknown {
  const r = xaTry(
    (() => {
      return sysArgv();
    })
  );
  if ((al_eq(al_vec_ref(r, 0n), sym("ok")) && pairp(al_vec_ref(r, 1n)))) {
    return xaCliStrictTypesLoop(tail(al_vec_ref(r, 1n)));
  } else {
    return null;
  }
}

/** Return `cflags` with slot 6 (`no-tc`) and slot 8 (`strict-tc`) set, preserving slots 0..5, slot 7 (`pend`), slot 9 (`mt-opts`), slot 10 (`acr-preempt`), and slot 11. */
export function xaCflagsWithTc(cflags: unknown, noTc: unknown, strictTc: unknown): unknown {
  const pend = xaNthSafe(7n, cflags);
  const mt = xaNthSafe(9n, cflags);
  const acr = xaNthSafe(10n, cflags);
  if (((noTc === null) && (strictTc === null))) {
    return cflags;
  } else {
    return xaCflagsKeep11(xaCflagsTcCore(cflags, noTc, strictTc, pend, mt, acr), cflags);
  }
}

/** Slots 0..10 of `cflags` with `no-tc`/`strict-tc` applied (xa-cflags-with-tc re-attaches slot 11 afterwards). */
export function xaCflagsTcCore(cflags: unknown, noTc: unknown, strictTc: unknown, pend: unknown, mt: unknown, acr: unknown): unknown {
  if ((!(acr === null))) {
    return [
      xaNthSafe(0n, cflags),
      xaNthSafe(1n, cflags),
      xaNthSafe(2n, cflags),
      xaNthSafe(3n, cflags),
      xaNthSafe(4n, cflags),
      xaNthSafe(5n, cflags),
      al_bool((!(noTc === null))),
      pend,
      al_bool((!(strictTc === null))),
      mt,
      acr
    ];
  } else if ((!(mt === null))) {
    return [
      xaNthSafe(0n, cflags),
      xaNthSafe(1n, cflags),
      xaNthSafe(2n, cflags),
      xaNthSafe(3n, cflags),
      xaNthSafe(4n, cflags),
      xaNthSafe(5n, cflags),
      al_bool((!(noTc === null))),
      pend,
      al_bool((!(strictTc === null))),
      mt
    ];
  } else if ((strictTc === null)) {
    if ((pend === null)) {
      return [
        xaNthSafe(0n, cflags),
        xaNthSafe(1n, cflags),
        xaNthSafe(2n, cflags),
        xaNthSafe(3n, cflags),
        xaNthSafe(4n, cflags),
        xaNthSafe(5n, cflags),
        true
      ];
    } else {
      return [
        xaNthSafe(0n, cflags),
        xaNthSafe(1n, cflags),
        xaNthSafe(2n, cflags),
        xaNthSafe(3n, cflags),
        xaNthSafe(4n, cflags),
        xaNthSafe(5n, cflags),
        true,
        pend
      ];
    }
  } else {
    return [
      xaNthSafe(0n, cflags),
      xaNthSafe(1n, cflags),
      xaNthSafe(2n, cflags),
      xaNthSafe(3n, cflags),
      xaNthSafe(4n, cflags),
      xaNthSafe(5n, cflags),
      al_bool((!(noTc === null))),
      pend,
      true
    ];
  }
}

/** Re-attach slot 10 (`acr-preempt`) and slot 11 (`fp-contract=fast`) from `cf` onto `ncf`, keeping defaults byte-identical. */
export function xaCflagsKeep11(ncf: unknown, cf: unknown): unknown {
  const a10 = xaNthSafe(10n, cf);
  const ncf1 = (
    ((!(a10 === null)) && (xaNthSafe(10n, ncf) === null))
      ? [
        xaNthSafe(0n, ncf),
        xaNthSafe(1n, ncf),
        xaNthSafe(2n, ncf),
        xaNthSafe(3n, ncf),
        xaNthSafe(4n, ncf),
        xaNthSafe(5n, ncf),
        xaNthSafe(6n, ncf),
        xaNthSafe(7n, ncf),
        xaNthSafe(8n, ncf),
        xaNthSafe(9n, ncf),
        a10
      ]
      : ncf
  );
  const k = xaNthSafe(11n, cf);
  if ((k === null)) {
    return ncf1;
  } else {
    return xaXaoCflagsPut11(ncf1, 0n, k, null);
  }
}

/** Report whether static type checking is disabled on `mod` (`cflags` slot 6 = `no-tc`). */
export function xaCmodNoTypecheckP(mod: unknown): unknown {
  return al_bool((!(xaNthSafe(6n, xaCmodCflags(mod)) === null)));
}

/** Report whether strict static type checking is enabled on `mod` (`cflags` slot 8 = `strict-tc`, unless `no-tc` is set). */
export function xaCmodStrictTypesP(mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  return (al_bool((xaNthSafe(6n, cf) === null)) && al_bool((!(xaNthSafe(8n, cf) === null))));
}

/** Construct a frozen multi-target/object-mode options record stored in `cflags` slot 9. */
export function xaMtOptsMk(tgtDesc: unknown, outObjP: unknown, libModeP: unknown, libPrefix: unknown, minos: unknown, sdkVer: unknown): unknown {
  return [tgtDesc, outObjP, libModeP, libPrefix, minos, sdkVer];
}

/** Return the optional multi-target options record from `mod` (`cflags` slot 9), or nil for stock static ELF64. */
export function xaCmodMtOpts(mod: unknown): unknown {
  return xaNthSafe(9n, xaCmodCflags(mod));
}

/** Return the active target descriptor for `mod` (defaulting to x86-64-linux when unset). */
export function xaCmodTargetDesc(mod: unknown): unknown {
  const mo = xaCmodMtOpts(mod);
  if ((pairp(mo) && (!(nth(0n, mo) === null)))) {
    return nth(0n, mo);
  } else {
    return xaTgtLookup("x86-64-linux");
  }
}

/** Return non-nil when `mod` is compiling to a relocatable object file (--out-obj). */
export function xaCmodOutObjP(mod: unknown): unknown {
  const mo = xaCmodMtOpts(mod);
  return (pairp(mo) && al_bool((!(nth(1n, mo) === null))));
}

/** Return non-nil when `mod` is compiling in C-callable library mode (--lib). */
export function xaCmodLibModeP(mod: unknown): unknown {
  const mo = xaCmodMtOpts(mod);
  return (pairp(mo) && al_bool((!(nth(2n, mo) === null))));
}

/** Return the --lib-prefix identifier string for `mod` (default ""). */
export function xaCmodLibPrefix(mod: unknown): unknown {
  const mo = xaCmodMtOpts(mod);
  if ((pairp(mo) && stringp(nth(3n, mo)))) {
    return nth(3n, mo);
  } else {
    return "";
  }
}

/** Return `mt-opts` with slot 7 (`strict-c-abi`) set when `strict-p` is non-nil, preserving slots 0..6; else `mo` unchanged. */
export function xaMtOptsWithStrictCAbi(mo: unknown, strictP: unknown): unknown {
  if ((strictP === null)) {
    return mo;
  } else {
    return [
      (pairp(mo) ? xaNthSafe(0n, mo) : null),
      (pairp(mo) ? xaNthSafe(1n, mo) : null),
      (pairp(mo) ? xaNthSafe(2n, mo) : null),
      (pairp(mo) ? xaNthSafe(3n, mo) : ""),
      (pairp(mo) ? xaNthSafe(4n, mo) : 0n),
      (pairp(mo) ? xaNthSafe(5n, mo) : 0n),
      (pairp(mo) ? xaNthSafe(6n, mo) : null),
      true
    ];
  }
}

/** Construct `mt-opts` with optional AArch64 LSE/dotprod overrides and CLI `--strict-c-abi` flag attached. */
/** @caps (!io !try) */
export function xaMtOptsMkCli(tgtDesc: unknown, outObjP: unknown, libModeP: unknown, libPrefix: unknown, minos: unknown, sdkVer: unknown, lseMode: unknown): unknown {
  return xaBeA64MtOptsWithDotprod(
    xaMtOptsWithStrictCAbi(xaBeA64MtOptsWithLse(xaMtOptsMk(tgtDesc, outObjP, libModeP, libPrefix, minos, sdkVer), lseMode), xaFfiCliStrictCAbiP()),
    xaBeA64CliDotprodP()
  );
}

/** Return non-nil when `--strict-c-abi` is active on `mod` (`mt-opts` slot 7). */
export function xaCmodStrictCAbiP(mod: unknown): unknown {
  const mo = xaCmodMtOpts(mod);
  return (pairp(mo) && al_bool((!(xaNthSafe(7n, mo) === null))));
}

/** Return `cflags` with slot 9 (`mt-opts`) attached while preserving slots 0..8, slot 10 (`acr-preempt`) and slot 11. */
export function xaCflagsWithMt(cflags: unknown, mtOpts: unknown): unknown {
  if ((mtOpts === null)) {
    return cflags;
  } else {
    const acr = xaNthSafe(10n, cflags);
    return xaCflagsKeep11((
      (!(acr === null))
        ? [
          xaNthSafe(0n, cflags),
          xaNthSafe(1n, cflags),
          xaNthSafe(2n, cflags),
          xaNthSafe(3n, cflags),
          xaNthSafe(4n, cflags),
          xaNthSafe(5n, cflags),
          xaNthSafe(6n, cflags),
          xaNthSafe(7n, cflags),
          xaNthSafe(8n, cflags),
          mtOpts,
          acr
        ]
        : [
          xaNthSafe(0n, cflags),
          xaNthSafe(1n, cflags),
          xaNthSafe(2n, cflags),
          xaNthSafe(3n, cflags),
          xaNthSafe(4n, cflags),
          xaNthSafe(5n, cflags),
          xaNthSafe(6n, cflags),
          xaNthSafe(7n, cflags),
          xaNthSafe(8n, cflags),
          mtOpts
        ]
    ), cflags);
  }
}

/** Report whether ACR preemption is active on `mod` (`cflags` slot 10). */
export function xaCmodAcrPreemptP(mod: unknown): unknown {
  return al_bool((!(xaNthSafe(10n, xaCmodCflags(mod)) === null)));
}

/** Return `mod` with `cflags` slot 10 (`acr-preempt`) set while preserving slots 0..9 and slot 11. */
export function xaCmodWithAcrPreempt(mod: unknown): unknown {
  const cf = xaCmodCflags(mod);
  return xaCmodSetCflags(
    mod,
    xaCflagsKeep11([
      xaNthSafe(0n, cf),
      xaNthSafe(1n, cf),
      xaNthSafe(2n, cf),
      xaNthSafe(3n, cf),
      xaNthSafe(4n, cf),
      xaNthSafe(5n, cf),
      xaNthSafe(6n, cf),
      xaNthSafe(7n, cf),
      xaNthSafe(8n, cf),
      xaNthSafe(9n, cf),
      true
    ], cf)
  );
}

/** Compute and cache per-function return-value counts in `cflags` once when `--trace` is active. */
export function xaTraceCacheRetcounts(mod: unknown): unknown {
  if ((xaCmodTraceFn(mod) === null)) {
    return mod;
  } else {
    const cf = xaCmodCflags(mod);
    return xaCmodSetCflags(
      mod,
      xaCflagsKeep11(xaCflagsWithTc([
        nth(0n, cf),
        nth(1n, cf),
        nth(2n, cf),
        nth(3n, cf),
        xaTraceRetcounts(mod),
        xaNthSafe(5n, cf),
        null,
        xaNthSafe(7n, cf)
      ], xaNthSafe(6n, cf), xaNthSafe(8n, cf)), cf)
    );
  }
}

/** Query the number of return value lanes a traced function can produce (1 for scalar, or inferred MV capacity). */
export function xaTraceRetcnt(name: unknown, params: unknown, body: unknown, mod: unknown): unknown {
  if (al_equal(xaCmodDeclaredRetcnt(name, mod), 1n)) {
    return 1n;
  } else {
    const cached = xaNthSafe(4n, xaCmodCflags(mod));
    const counts = ((cached === null) ? xaTraceRetcounts(mod) : cached);
    return xaAirLRetcntCapacity(xaAirLInferFnRetcnt(body, xaParamNamesList(params, null), counts));
  }
}

/** Generate synthetic `__xa_tr_rN` local variable names to capture all return lanes of a traced function. */
export function xaTraceResultNames(n: unknown, idx: unknown, acc: unknown): unknown {
  if ((idx >= n)) {
    return reverse(acc);
  } else {
    return xaTraceResultNames(n, al_wrap((idx + 1n)), cons(stringToSymbol(("__xa_tr_r" + al_str(idx))), acc));
  }
}

/** Rewrite a function body into a `--trace` wrapper that times execution and logs JSON `TRACE {...}` to stderr while preserving MV returns. */
export function xaWrapTraceBody(fname: unknown, params: unknown, tparams: unknown, body: unknown, retcnt: unknown): unknown {
  const pbnds = xaTraceParamBnds(params, tparams, null);
  const bodyExpr = ((pbnds === null) ? ((body === null) ? null : ((tail(body) === null) ? head(body) : cons(sym("let"), cons(null, body)))) : ((body === null) ? [sym("let"), pbnds, null] : cons(sym("let"), cons(pbnds, body))));
  const efn = xaJsonEscStr(fname);
  const results = xaTraceResultNames(retcnt, 0n, null);
  const primary = head(results);
  const emit = [
    sym("print-err"),
    [
      sym("cat"),
      ("TRACE {\"fn\":\"" + (efn + "\",\"args\":")),
      [
        sym("cat"),
        sym("__xa_tr_args"),
        [
          sym("cat"),
          ",\"ret\":",
          [
            sym("cat"),
            [sym("xa-std-json-str"), [sym("format-sexp"), primary]],
            [
              sym("cat"),
              ",\"ns\":",
              [sym("cat"), [sym("str"), [sym("-"), [sym("sys-time-ns")], sym("__xa_tr_t0")]], "}"]
            ]
          ]
        ]
      ]
    ]
  ];
  const resultExpr = (
    (retcnt === 1n)
      ? [sym("let"), [[primary, bodyExpr]], emit, primary]
      : [sym("mv-let"), results, bodyExpr, emit, cons(sym("values"), results)]
  );
  return [
    [
      sym("let"),
      [[sym("__xa_tr_args"), [sym("xa-std-json-str"), [sym("format-sexp"), cons(sym("list"), tparams)]]]],
      [sym("let"), [[sym("__xa_tr_t0"), [sym("sys-time-ns")]]], resultExpr]
    ]
  ];
}

/** Wrap a function's parameters and body with `--trace` logging if its name matches the active trace filter. */
export function xaMaybeTraceFn(fname: unknown, params: unknown, body: unknown, mod: unknown): unknown {
  if (al_truthy(xaTraceMatchesP(xaCmodTraceFn(mod), fname))) {
    const tparams = xaTraceFreshParams(params, 0n, null);
    const retcnt = xaTraceRetcnt(fname, params, body, mod);
    return cons(tparams, xaWrapTraceBody(fname, params, tparams, body, retcnt));
  } else {
    return cons(params, body);
  }
}

/** Build a module-scoped or XAO-prefixed internal symbol label for literals, strings, symbols, or quotes. */
export function xaObjSym(pfx: unknown, id: unknown, mod: unknown): unknown {
  const op = xaCmodXcmobjpfx(mod);
  if (al_equal(al_len(op), 0n)) {
    return (pfx + al_str(id));
  } else {
    return xaCat3(op, pfx, al_str(id));
  }
}

/** Check whether a function name is module-private (`defun-local`/`def-`) in the current compilation unit. */
export function xaIsLocalFnP(fname: unknown, mod: unknown): unknown {
  const hit = xaSbGet(fname, xaCmodXcmlocals(mod));
  if ((hit === null)) {
    return null;
  } else {
    return tail(hit);
  }
}

/** Resolve the assembly/link label for a function entry point in standalone or XAO object-module mode. */
export function xaFnLblOf(fid: unknown, fname: unknown, mod: unknown): unknown {
  const op = xaCmodXcmobjpfx(mod);
  if (al_equal(al_len(op), 0n)) {
    return ("xfn_" + al_str(fid));
  } else if (al_truthy(xaIsLocalFnP(fname, mod))) {
    return xaCat3(op, "xfn:", fname);
  } else {
    return ("xfn:" + fname);
  }
}

/** Resolve the static closure-object label for a top-level function in standalone or XAO object-module mode. */
export function xaCloLblOf(fid: unknown, fname: unknown, mod: unknown): unknown {
  const op = xaCmodXcmobjpfx(mod);
  if (al_equal(al_len(op), 0n)) {
    return ("xclo_" + al_str(fid));
  } else if (al_truthy(xaIsLocalFnP(fname, mod))) {
    return xaCat3(op, "xclo:", fname);
  } else {
    return ("xclo:" + fname);
  }
}

/** Reserve one stack spill slot in the function context and advance the high-water max-slot watermark. */
export function xaCtxAllocSlot(ctx: unknown): unknown {
  const s = xaFnctxXfcslot(ctx);
  const ns = (s + 1n);
  const mx = xaMax2(xaFnctxXfcmaxslot(ctx), ns);
  const nctx = xaFnctxUpd(ctx, _slot, ns, _maxslot, mx);
  return cons(s, nctx);
}

/** Reserve a contiguous run of stack spill slots in the function context and update the max-slot watermark. */
export function xaCtxAllocSlots(cnt: unknown, ctx: unknown): unknown {
  const s = xaFnctxXfcslot(ctx);
  const ns = (s + cnt);
  const mx = xaMax2(xaFnctxXfcmaxslot(ctx), ns);
  const nctx = xaFnctxUpd(ctx, _slot, ns, _maxslot, mx);
  return cons(s, nctx);
}

/** Rewind the active stack-slot cursor after a scoped subexpression while preserving the max-slot watermark. */
export function xaCtxRestoreSlot(saved: unknown, ctx: unknown): unknown {
  return xaFnctxUpd(ctx, _slot, saved);
}

/** Materialize an integer literal into a target register, using a tagged fixnum immediate or an interned bignum load. */
export function xaCgIntInto(n: unknown, reg: unknown, mod: unknown): unknown {
  if (al_truthy(xaFixnumFits(n))) {
    return xaCgIntFixInto(n, reg, mod);
  } else {
    const pair = xaCmodInternBig(al_str(n), mod);
    const bid = head(pair);
    const mod2 = tail(pair);
    const lbl = xaObjSym("xbig_", bid, mod2);
    return xaEmit(mod2, movRrip(reg, lbl));
  }
}

/** Load a small integer literal as a shifted tagged fixnum (n * 8) directly into a register. */
export function xaCgIntFixInto(n: unknown, reg: unknown, mod: unknown): unknown {
  const n8 = (n * 8n);
  return xaEmit(mod, movRi(reg, n8));
}

/** Materialize an integer literal into the primary result register rax. */
export function xaCgInt(n: unknown, mod: unknown): unknown {
  return xaCgIntInto(n, 0n, mod);
}

/** Materialize a string literal into a register, loading the static empty-string singleton or an interned tagged string pointer. */
export function xaCgStrInto(s: unknown, reg: unknown, mod: unknown): unknown {
  if (al_equal(al_len(s), 0n)) {
    return xaEmit(mod, movRrip(reg, "rt_val_empty_str"));
  } else {
    const pair = xaCmodInternStr(s, mod);
    const sid = head(pair);
    const mod2 = tail(pair);
    const lbl = xaObjSym("xstr_", sid, mod2);
    const mod3 = xaEmit(mod2, leaRip(reg, lbl));
    return xaEmit(mod3, addRi(reg, 2n));
  }
}

/** Materialize a string literal into rax. */
export function xaCgStr(s: unknown, mod: unknown): unknown {
  return xaCgStrInto(s, 0n, mod);
}

/** Materialize a case-folded symbol literal into a register from the interned symbol table or rt_val_t. */
export function xaCgSymLitInto(sname: unknown, reg: unknown, mod: unknown): unknown {
  const low = stringDowncase(sname);
  if (al_equal(low, "t")) {
    return xaEmit(mod, movRrip(reg, "rt_val_t"));
  } else {
    const pair = xaCmodInternSym(low, mod);
    const sid = head(pair);
    const mod2 = tail(pair);
    const lbl = xaObjSym("xsym_", sid, mod2);
    return xaEmit(mod2, movRrip(reg, lbl));
  }
}

/** Materialize a symbol literal into rax. */
export function xaCgSymLit(sname: unknown, mod: unknown): unknown {
  return xaCgSymLitInto(sname, 0n, mod);
}

/** Emit startup code interning every module symbol literal directly onto a reverse IR accumulator without copying `mod`. */
export function xaInitSymsBuf(symord: unknown, objpfx: unknown, buf: unknown): unknown {
  if ((symord === null)) {
    return buf;
  } else {
    const ent = head(symord);
    const sid = head(ent);
    const nm = tail(ent);
    const idstr = al_str(sid);
    const slbl = ((al_len(objpfx) === 0n) ? ("xsym_" + idstr) : xaCat3(objpfx, "xsym_", idstr));
    const nlbl = ((al_len(objpfx) === 0n) ? ("xsymn_" + idstr) : xaCat3(objpfx, "xsymn_", idstr));
    const b1 = xaAsm(buf, leaRip(7n, nlbl), movRi(6n, al_len(nm)), call("rt_intern_buf"), movRipr(slbl, 0n));
    return xaInitSymsBuf(tail(symord), objpfx, b1);
  }
}

/** Emit startup code parsing every module bignum literal directly onto a reverse IR accumulator without copying `mod`. */
export function xaInitBigsBuf(bigord: unknown, objpfx: unknown, buf: unknown): unknown {
  if ((bigord === null)) {
    return buf;
  } else {
    const ent = head(bigord);
    const bid = head(ent);
    const dec = tail(ent);
    const idstr = al_str(bid);
    const blbl = ((al_len(objpfx) === 0n) ? ("xbig_" + idstr) : xaCat3(objpfx, "xbig_", idstr));
    const nlbl = ((al_len(objpfx) === 0n) ? ("xbign_" + idstr) : xaCat3(objpfx, "xbign_", idstr));
    const b1 = xaAsm(buf, leaRip(7n, nlbl), movRi(6n, al_len(dec)), call("rt_cstr_to_num"), movRipr(blbl, 0n));
    return xaInitBigsBuf(tail(bigord), objpfx, b1);
  }
}

/** Format a quote/literal data label from prefix, numeric id, and optional XAO object prefix. */
export function xaInitQenvLbl(pfx: unknown, id: unknown, objpfx: unknown): unknown {
  if ((al_len(objpfx) === 0n)) {
    return (pfx + al_str(id));
  } else {
    return xaCat3(objpfx, pfx, al_str(id));
  }
}

/** Pre-intern literals inside elements of a quoted list or vector while tracking max spill slot and node weight. */
export function xaInitPreinternQelems(xs: unknown, slot: unknown, maxs: unknown, w: unknown, mod: unknown): unknown {
  if ((xs === null)) {
    return [maxs, w, mod];
  } else {
    const r = xaInitPreinternQval(head(xs), slot, maxs, w, mod);
    return xaInitPreinternQelems(tail(xs), slot, nth(0n, r), nth(1n, r), nth(2n, r));
  }
}

/** Pre-intern a quoted map literal's key-value pair list in exact `xa-init-build-qmap` order. */
export function xaInitPreinternQmap(pairs: unknown, slot: unknown, maxs: unknown, w: unknown, mod: unknown): unknown {
  return xaInitPreinternQval(pairs, slot, maxs, al_wrap((w + 2n)), mod);
}

/**
 * Pre-intern a quoted vector literal's elements and compute exact stack-slot watermark: a staged literal
 * (`xa-init-qvec-staged-p`) holds its `n` elements in slots `slot..slot+n-1`, an in-place one only its heap vector in
 * `slot`, and its elements build above those slots.
 */
export function xaInitPreinternQvec(elems: unknown, slot: unknown, maxs: unknown, w: unknown, mod: unknown): unknown {
  if ((xaChkPlen(elems, 0n) < 0n)) {
    throw new Error("Malformed vector literal: improper argument list");
  } else {
    const n = xaListLen(elems);
    if ((n === 0n)) {
      return [maxs, al_wrap((w + 3n)), mod];
    } else {
      const slot1 = (al_truthy(xaInitQvecStagedP(slot, n)) ? al_wrap((slot + n)) : al_wrap((slot + 1n)));
      const max1 = ((slot1 > maxs) ? slot1 : maxs);
      return xaInitPreinternQelems(elems, slot1, max1, al_wrap((w + 3n)), mod);
    }
  }
}

/** Pre-intern a quoted list spine (tail first, then elements right-to-left) matching `xa-init-build-qlist-spine` exactly. */
export function xaInitPreinternQlist(qv: unknown, slot: unknown, maxs: unknown, w: unknown, mod: unknown): unknown {
  const sp = xaQpairSplit(qv, null);
  const revs = head(sp);
  const tail_2 = tail(sp);
  const slot1 = al_wrap((slot + 1n));
  const max1 = ((slot1 > maxs) ? slot1 : maxs);
  const rt = xaInitPreinternQval(tail_2, slot1, max1, al_wrap((w + 1n)), mod);
  return xaInitPreinternQelems(revs, slot1, nth(0n, rt), nth(1n, rt), nth(2n, rt));
}

/** Pre-intern every symbol, string, and bignum inside a quoted datum and return `(maxs weight mod)` without emitting IR. */
export function xaInitPreinternQval(qv: unknown, slot: unknown, maxs: unknown, w: unknown, mod: unknown): unknown {
  if ((qv === null)) {
    return [maxs, al_wrap((w + 1n)), mod];
  } else if (numberp(qv)) {
    return [
      maxs,
      al_wrap((w + 1n)),
      (al_truthy(xaFixnumFits(qv)) ? mod : tail(xaCmodInternBig(al_str(qv), mod)))
    ];
  } else if (stringp(qv)) {
    return [maxs, al_wrap((w + 1n)), ((al_len(qv) === 0n) ? mod : tail(xaCmodInternStr(qv, mod)))];
  } else if (symbolp(qv)) {
    const low = stringDowncase(al_str(qv));
    return [maxs, al_wrap((w + 1n)), (al_equal(low, "t") ? mod : tail(xaCmodInternSym(low, mod)))];
  } else if (f64p(qv)) {
    return [maxs, al_wrap((w + 2n)), mod];
  } else if ((pairp(qv) === null)) {
    throw new Error(("Unsupported quoted literal value: " + formatSexp(qv)));
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_vec_lit"))) {
    return xaInitPreinternQvec(tail(qv), slot, maxs, w, mod);
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_map_lit"))) {
    return xaInitPreinternQmap(tail(qv), slot, maxs, w, mod);
  } else {
    return xaInitPreinternQlist(qv, slot, maxs, w, mod);
  }
}

/** Pre-intern all module quotes in emission order, returning `(maxs total-weight weighted-quos mod)`. */
export function xaInitPreinternQuotes(quos: unknown, slot: unknown, maxs: unknown, totw: unknown, wacc: unknown, mod: unknown): unknown {
  if ((quos === null)) {
    return [maxs, totw, reverse(wacc), mod];
  } else {
    const ent = head(quos);
    const r = xaInitPreinternQval(tail(ent), slot, maxs, 0n, mod);
    const nmax = nth(0n, r);
    const qw = nth(1n, r);
    const nmod = nth(2n, r);
    return xaInitPreinternQuotes(tail(quos), slot, nmax, al_wrap((totw + qw)), cons(cons(qw, ent), wacc), nmod);
  }
}

/** Emit a pre-interned string literal load into register `reg` as pre-normalized numeric IR onto a reverse accumulator. */
export function xaInitEmitStrBuf(s: unknown, reg: unknown, qenv: unknown, acc: unknown): unknown {
  if ((al_len(s) === 0n)) {
    return cons([16n, reg, "rt_val_empty_str"], acc);
  } else {
    const lbl = xaInitQenvLbl("xstr_", ((al_at(qenv, 1n)).get(s) ?? null), al_at(qenv, 3n));
    return cons([11n, reg, 2n], cons([15n, reg, lbl], acc));
  }
}

/** Test whether a quoted datum can load directly into any GPR without runtime calls, GC, or clobbering rax/rsi. */
export function xaInitQvalAtomP(qv: unknown): unknown {
  return (
    al_bool((qv === null)) ||
    ((numberp(qv) && al_bool((!f64p(qv)))) || (stringp(qv) || symbolp(qv)))
  );
}

/** Emit a quoted map literal into rax as pre-normalized numeric IR onto a reverse accumulator. */
export function xaInitEmitQmapBuf(pairs: unknown, slot: unknown, qenv: unknown, acc: unknown): unknown {
  const a1 = xaInitEmitQvalDst(pairs, 7n, slot, qenv, acc);
  return cons([9n, "rt_b_map_from_pairs"], a1);
}

/** Emit quoted vector elements into descending stack slots as pre-normalized numeric IR onto a reverse accumulator. */
export function xaInitEmitQvecLoopBuf(elems: unknown, sl: unknown, slot1: unknown, qenv: unknown, acc: unknown): unknown {
  if ((elems === null)) {
    return acc;
  } else {
    const __th_1 = acc;
    const __th_2 = xaInitEmitQvalDst(head(elems), 0n, slot1, qenv, __th_1);
    const __th_3 = cons([3n, 5n, xaSlotOff(sl), 0n], __th_2);
    return xaInitEmitQvecLoopBuf(tail(elems), al_wrap((sl - 1n)), slot1, qenv, __th_3);
  }
}

/**
 * Emit a quoted vector literal `#(...)` into rax as pre-normalized numeric IR onto a reverse accumulator. A literal too
 * wide for init-frame staging (`xa-init-qvec-staged-p`) is built in place by `xa-init-emit-qvec-heap-buf`.
 */
export function xaInitEmitQvecBuf(elems: unknown, slot: unknown, qenv: unknown, acc: unknown): unknown {
  const n = xaListLen(elems);
  if ((n === 0n)) {
    return cons([9n, "rt_b_vec"], cons([4n, 6n, 0n], cons([4n, 7n, 0n], acc)));
  } else if (al_truthy(xaInitQvecStagedP(slot, n))) {
    const slot1 = al_wrap((slot + n));
    const topsl = al_wrap((slot1 - 1n));
    const a1 = xaInitEmitQvecLoopBuf(elems, topsl, slot1, qenv, acc);
    return cons([9n, "rt_b_vec"], cons([14n, 6n, 5n, xaSlotOff(topsl)], cons([4n, 7n, n], a1)));
  } else {
    return xaInitEmitQvecHeapBuf(elems, n, slot, qenv, acc);
  }
}

/**
 * Emit an in-place quoted vector build as pre-normalized numeric IR: `rt_w2p_alloc_vec_nil` allocates the nil-filled
 * `n`-element vector (from the old generation when it outgrows the nursery) into GC slot `slot`, then every element,
 * built above that slot, is stored through the `rt_rem_slot` write barrier at the vector's current address, reloaded
 * from the slot after each build since a collection may move it. Leaves the vector in rax.
 */
export function xaInitEmitQvecHeapBuf(elems: unknown, n: unknown, slot: unknown, qenv: unknown, acc: unknown): unknown {
  const voff = xaSlotOff(slot);
  const __th_1 = acc;
  const __th_2 = cons([4n, 7n, n], __th_1);
  const __th_3 = cons([9n, "rt_w2p_alloc_vec_nil"], __th_2);
  const __th_4 = cons([3n, 5n, voff, 0n], __th_3);
  const __th_5 = xaInitEmitQvecHeapLoopBuf(elems, 0n, voff, al_wrap((slot + 1n)), qenv, __th_4);
  return cons([2n, 0n, 5n, voff], __th_5);
}

/**
 * Store quoted vector elements `i..` into the heap vector rooted at `[rbp+voff]`: build the element into rsi (nested
 * data uses slots from `slot1`), load the vector, point rdi at its element `i` (tagged address + 16 - 5 + 8i) and
 * call `rt_rem_slot`, which stores and records the slot when an old-generation vector receives a nursery object.
 */
export function xaInitEmitQvecHeapLoopBuf(elems: unknown, i: unknown, voff: unknown, slot1: unknown, qenv: unknown, acc: unknown): unknown {
  if ((elems === null)) {
    return acc;
  } else {
    const __th_1 = acc;
    const __th_2 = xaInitEmitQvalDst(head(elems), 6n, slot1, qenv, __th_1);
    const __th_3 = cons([2n, 7n, 5n, voff], __th_2);
    const __th_4 = cons([11n, 7n, al_wrap((11n + al_wrap((8n * i))))], __th_3);
    const __th_5 = cons([9n, "rt_rem_slot"], __th_4);
    return xaInitEmitQvecHeapLoopBuf(tail(elems), al_wrap((i + 1n)), voff, slot1, qenv, __th_5);
  }
}

/**
 * Emit a quoted list's right-to-left `rt_b_cons` loop directly as pre-normalized numeric IR, keeping atom-car
 * steps in registers (`mov rsi, rax`) and spilling to GC-rooted `[rbp+toff]` only before compound-car calls.
 */
export function xaInitEmitQlistConsBuf(revs: unknown, toff: unknown, slot1: unknown, qenv: unknown, acc: unknown): unknown {
  if ((revs === null)) {
    return acc;
  } else {
    const el = head(revs);
    if (al_truthy(xaInitQvalAtomP(el))) {
      const __th_1 = acc;
      const __th_2 = cons([1n, 6n, 0n], __th_1);
      const __th_3 = xaInitEmitQvalDst(el, 7n, slot1, qenv, __th_2);
      const __th_4 = cons([9n, "rt_b_cons"], __th_3);
      return xaInitEmitQlistConsBuf(tail(revs), toff, slot1, qenv, __th_4);
    } else {
      const a1 = cons([3n, 5n, toff, 0n], acc);
      const a2 = xaInitEmitQvalDst(el, 7n, slot1, qenv, a1);
      const a3 = cons([9n, "rt_b_cons"], cons([2n, 6n, 5n, toff], a2));
      return xaInitEmitQlistConsBuf(tail(revs), toff, slot1, qenv, a3);
    }
  }
}

/** Emit a quoted list spine into rax as pre-normalized numeric IR without `xa-cmod` or `xa-fnctx` allocations. */
export function xaInitEmitQlistBuf(qv: unknown, slot: unknown, qenv: unknown, acc: unknown): unknown {
  const sp = xaQpairSplit(qv, null);
  const revs = head(sp);
  const tail_2 = tail(sp);
  const toff = xaSlotOff(slot);
  const slot1 = al_wrap((slot + 1n));
  const el0 = head(revs);
  if (al_truthy(xaInitQvalAtomP(el0))) {
    const __th_1 = acc;
    const __th_2 = xaInitEmitQvalDst(tail_2, 6n, slot1, qenv, __th_1);
    const __th_3 = xaInitEmitQvalDst(el0, 7n, slot1, qenv, __th_2);
    const __th_4 = cons([9n, "rt_b_cons"], __th_3);
    return xaInitEmitQlistConsBuf(tail(revs), toff, slot1, qenv, __th_4);
  } else {
    const a1 = xaInitEmitQvalDst(tail_2, 0n, slot1, qenv, acc);
    const a2 = cons([3n, 5n, toff, 0n], a1);
    const a3 = xaInitEmitQvalDst(el0, 7n, slot1, qenv, a2);
    const a4 = cons([9n, "rt_b_cons"], cons([2n, 6n, 5n, toff], a3));
    return xaInitEmitQlistConsBuf(tail(revs), toff, slot1, qenv, a4);
  }
}

/** Emit pre-normalized numeric IR materializing a pre-interned quoted datum into GPR `dst` (0=rax, 6=rsi, 7=rdi). */
export function xaInitEmitQvalDst(qv: unknown, dst: unknown, slot: unknown, qenv: unknown, acc: unknown): unknown {
  if ((qv === null)) {
    return cons([4n, dst, 7n], acc);
  } else if ((numberp(qv) && (!f64p(qv)))) {
    if (al_truthy(xaFixnumFits(qv))) {
      return cons([4n, dst, (qv * 8n)], acc);
    } else {
      const lbl = xaInitQenvLbl("xbig_", ((al_at(qenv, 2n)).get(al_str(qv)) ?? null), al_at(qenv, 3n));
      return cons([16n, dst, lbl], acc);
    }
  } else if (stringp(qv)) {
    return xaInitEmitStrBuf(qv, dst, qenv, acc);
  } else if (symbolp(qv)) {
    const low = stringDowncase(al_str(qv));
    if (al_equal(low, "t")) {
      return cons([16n, dst, "rt_val_t"], acc);
    } else {
      const lbl = xaInitQenvLbl("xsym_", ((al_at(qenv, 0n)).get(low) ?? null), al_at(qenv, 3n));
      return cons([16n, dst, lbl], acc);
    }
  } else if (f64p(qv)) {
    const a1 = cons([9n, "rt_f64_box"], cons([79n, 0n, 0n], cons([4n, 0n, xaBeA64F64ToBits(qv)], acc)));
    if ((dst === 0n)) {
      return a1;
    } else {
      return cons([1n, dst, 0n], a1);
    }
  } else if ((pairp(qv) === null)) {
    throw new Error(("Unsupported quoted literal value: " + formatSexp(qv)));
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_vec_lit"))) {
    const a1 = xaInitEmitQvecBuf(tail(qv), slot, qenv, acc);
    if ((dst === 0n)) {
      return a1;
    } else {
      return cons([1n, dst, 0n], a1);
    }
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_map_lit"))) {
    const a1 = xaInitEmitQmapBuf(tail(qv), slot, qenv, acc);
    if ((dst === 0n)) {
      return a1;
    } else {
      return cons([1n, dst, 0n], a1);
    }
  } else {
    const a1 = xaInitEmitQlistBuf(qv, slot, qenv, acc);
    if ((dst === 0n)) {
      return a1;
    } else {
      return cons([1n, dst, 0n], a1);
    }
  }
}

/** Emit IR materializing a pre-interned quoted datum into `rax` directly onto a reverse IR accumulator. */
export function xaInitEmitQvalBuf(qv: unknown, slot: unknown, qenv: unknown, acc: unknown): unknown {
  return xaInitEmitQvalDst(qv, 0n, slot, qenv, acc);
}

/** Stream-compile a slice of quotes one quote at a time directly from pre-normalized label-free IR into `csst`. */
export function xaInitParQuotesLoop(quos: unknown, slot: unknown, o2p: unknown, qenv: unknown, csst: unknown): unknown {
  if ((quos === null)) {
    return csst;
  } else {
    const ent = head(quos);
    const qid = head(ent);
    const qv = tail(ent);
    const qlbl = xaInitQenvLbl("xq_", qid, al_at(qenv, 3n));
    const a1 = xaInitEmitQvalDst(qv, 0n, slot, qenv, null);
    const a2 = cons([17n, qlbl, 0n], a1);
    const ir = reverse(a2);
    const nsst = xaStreamAddFnIrNorm(ir, head(csst), 0n, nth(1n, csst), nth(2n, csst));
    return xaInitParQuotesLoop(tail(quos), slot, o2p, qenv, nsst);
  }
}

/** `pmap-vec` worker compiling one contiguous weight-balanced quote chunk into packed `(cpos plen pvec rels)` bytes. */
export function xaInitParQuoteChunk(task: unknown): unknown {
  const quos = nth(0n, task);
  const slot = nth(1n, task);
  const o2p = nth(2n, task);
  const qenv = nth(3n, task);
  const csst = xaInitParQuotesLoop(quos, slot, o2p, qenv, xaStreamNew(0n, null));
  const cpos = head(csst);
  const packed = xaParPackCacc(nth(2n, csst), 0n, null, null);
  return [cpos, nth(0n, packed), nth(1n, packed), nth(2n, packed)];
}

/** Partition weighted quotes into up to `remk` contiguous order-preserving chunks balanced by node weight. */
export function xaInitSplitWquos(wquos: unknown, remk: unknown, target: unknown, cur: unknown, curw: unknown, acc: unknown): unknown {
  if ((wquos === null)) {
    return reverse(((cur === null) ? acc : cons(reverse(cur), acc)));
  } else if ((remk <= 1n)) {
    return xaInitSplitWquos(tail(wquos), 1n, target, cons(tail(head(wquos)), cur), curw, acc);
  } else {
    const it = head(wquos);
    const w = head(it);
    const ent = tail(it);
    const nw = al_wrap((curw + w));
    if (((!(cur === null)) && (nw >= target))) {
      return xaInitSplitWquos(tail(wquos), al_wrap((remk - 1n)), target, [ent], w, cons(reverse(cur), acc));
    } else {
      return xaInitSplitWquos(tail(wquos), remk, target, cons(ent, cur), nw, acc);
    }
  }
}

/** Build a vector of parallel quote-worker tasks from partitioned quote chunks. */
export function xaInitMkQtasks(chunks: unknown, slot: unknown, o2p: unknown, qenv: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaInitMkQtasks(tail(chunks), slot, o2p, qenv, cons([head(chunks), slot, o2p, qenv], acc));
  }
}

/** Append packed quote chunks onto streaming assembler state `sst` in exact order without unpacking into cons cells. */
export function xaInitMergeQchunks(resVec: unknown, idx: unknown, n: unknown, vbase: unknown, pos: unknown, gtbl: unknown, acc: unknown): unknown {
  if ((idx >= n)) {
    return [pos, gtbl, acc];
  } else {
    const ch = al_at(resVec, idx);
    const cpos = nth(0n, ch);
    const plen = nth(1n, ch);
    const pvec = nth(2n, ch);
    const rels = nth(3n, ch);
    const cvbase = al_wrap((vbase + pos));
    const nacc = ((plen === 0n) ? acc : cons([pvec, plen, rels, cvbase], acc));
    return xaInitMergeQchunks(resVec, al_wrap((idx + 1n)), n, vbase, al_wrap((pos + cpos)), gtbl, nacc);
  }
}

/** Stream pre-interned quotes sequentially on the main thread when total quote weight is small (avoids a pmap-vec barrier). */
export function xaInitStreamSeqQuotes(quos: unknown, slot: unknown, qenv: unknown, vbase: unknown, sst: unknown): unknown {
  if ((quos === null)) {
    return sst;
  } else {
    const ent = head(quos);
    const qlbl = xaInitQenvLbl("xq_", head(ent), al_at(qenv, 3n));
    const a1 = xaInitEmitQvalDst(tail(ent), 0n, slot, qenv, null);
    const ir = reverse(cons([17n, qlbl, 0n], a1));
    const nsst = xaStreamAddFnIrNorm(ir, head(sst), vbase, nth(1n, sst), nth(2n, sst));
    return xaInitStreamSeqQuotes(tail(quos), slot, qenv, vbase, nsst);
  }
}

/** Compile pre-interned weighted quotes in parallel chunks when total weight justifies thread-pool dispatch, else sequentially. */
export function xaInitStreamParQuotes(wquos: unknown, rquos: unknown, totw: unknown, slot: unknown, o2p: unknown, mod: unknown, vbase: unknown, sst: unknown): unknown {
  const qenv = [xaCmodXcmsyms(mod), xaCmodXcmstrs(mod), xaCmodXcmbigs(mod), xaCmodXcmobjpfx(mod)];
  if ((totw < 800n)) {
    return xaInitStreamSeqQuotes(rquos, slot, qenv, vbase, sst);
  } else {
    const nw = ((totw >= 4000n) ? 8n : 4n);
    const target = (() => {
      const t0 = al_wrap(al_div(al_wrap((totw + al_wrap((nw - 1n)))), nw));
      if ((t0 < 1n)) {
        return 1n;
      } else {
        return t0;
      }
    })();
    const chunks = xaInitSplitWquos(wquos, nw, target, null, 0n, null);
    const tasks = xaInitMkQtasks(chunks, slot, o2p, qenv, null);
    const resVec = pmapVec(xaInitParQuoteChunk, tasks);
    return xaInitMergeQchunks(resVec, 0n, al_len(resVec), vbase, head(sst), nth(1n, sst), nth(2n, sst));
  }
}

/**
 * Emit startup initialization code materializing an arbitrary quoted datum (atoms, f64, vectors, maps, and lists) into rax.
 * An f64 is boxed directly from its exact IEEE-754 bits via `rt_f64_box` (avoids pulling the decimal parser/BigInt stack).
 */
export function xaInitBuildQval(qv: unknown, ctx: unknown, mod: unknown): unknown {
  if ((qv === null)) {
    return cons(ctx, xaEmit(mod, movRi(0n, 7n)));
  } else if (numberp(qv)) {
    return cons(ctx, xaCgInt(qv, mod));
  } else if (stringp(qv)) {
    return cons(ctx, xaCgStr(qv, mod));
  } else if (symbolp(qv)) {
    return cons(ctx, xaCgSymLit(al_str(qv), mod));
  } else if (f64p(qv)) {
    return cons(ctx, xaEmit(mod, movRi(0n, xaBeA64F64ToBits(qv)), movqXr(0n, 0n), call("rt_f64_box")));
  } else if ((pairp(qv) === null)) {
    throw new Error(("Unsupported quoted literal value: " + formatSexp(qv)));
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_vec_lit"))) {
    return xaInitBuildQvec(tail(qv), ctx, mod);
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_map_lit"))) {
    return xaInitBuildQmap(tail(qv), ctx, mod);
  } else {
    return xaInitBuildQlistSpine(qv, ctx, mod);
  }
}

/** Emit startup code constructing a quoted map literal by building its key-value pair list and calling `rt_b_map_from_pairs`. */
export function xaInitBuildQmap(pairs: unknown, ctx: unknown, mod: unknown): unknown {
  const saved = xaFnctxXfcslot(ctx);
  const rr = xaInitBuildQval(pairs, ctx, mod);
  const ctx1 = xaCtxRestoreSlot(saved, head(rr));
  const m1 = xaEmit(tail(rr), movRr(7n, 0n), call("rt_b_map_from_pairs"));
  return cons(ctx1, m1);
}

/** Emit startup code evaluating quoted vector elements into descending stack slots for `rt_b_vec`. */
export function xaInitBuildQvecLoop(elems: unknown, sl: unknown, ctx: unknown, mod: unknown): unknown {
  if ((elems === null)) {
    return cons(ctx, mod);
  } else {
    const saved = xaFnctxXfcslot(ctx);
    const rr = xaInitBuildQval(head(elems), ctx, mod);
    const ctx1 = xaCtxRestoreSlot(saved, head(rr));
    const m1 = xaEmit(tail(rr), movMr(5n, xaSlotOff(sl), 0n));
    return xaInitBuildQvecLoop(tail(elems), (sl - 1n), ctx1, m1);
  }
}

/**
 * Emit startup code constructing a quoted `#(...)` vector literal via `rt_b_vec`, or in place
 * (`xa-init-build-qvec-heap`) when its elements would overrun the init-frame staging budget.
 */
export function xaInitBuildQvec(elems: unknown, ctx: unknown, mod: unknown): unknown {
  if ((xaChkPlen(elems, 0n) < 0n)) {
    throw new Error("Malformed vector literal: improper argument list");
  } else {
    const n = xaListLen(elems);
    if (al_equal(n, 0n)) {
      return xaInitBuildQvec0In(ctx, mod);
    } else if ((!(al_truthy(xaInitQvecStagedP(xaFnctxXfcslot(ctx), n))))) {
      return xaInitBuildQvecHeap(elems, n, ctx, mod);
    } else {
      const saved = xaFnctxXfcslot(ctx);
      const sp = xaCtxAllocSlots(n, ctx);
      const base = head(sp);
      const ctx1 = tail(sp);
      const topsl = ((base + n) - 1n);
      const ev = xaInitBuildQvecLoop(elems, topsl, ctx1, mod);
      const ctx2 = xaCtxRestoreSlot(saved, head(ev));
      return cons(
        ctx2,
        xaEmit(xaEmit(tail(ev), movRi(7n, n)), leaRm(6n, 5n, xaSlotOff(topsl)), call("rt_b_vec"))
      );
    }
  }
}

/**
 * Emit startup code building a quoted vector literal too wide for init-frame staging (`xa-init-qvec-staged-p`) in
 * place: `rt_w2p_alloc_vec_nil` allocates it nil-filled into one reserved GC slot, then each element, built above that
 * slot, is stored through the `rt_rem_slot` barrier at the vector's current (reloaded) address. Leaves it in rax.
 */
export function xaInitBuildQvecHeap(elems: unknown, n: unknown, ctx: unknown, mod: unknown): unknown {
  const saved = xaFnctxXfcslot(ctx);
  const sp = xaCtxAllocSlot(ctx);
  const voff = xaSlotOff(head(sp));
  const m1 = xaEmit(mod, movRi(7n, n), call("rt_w2p_alloc_vec_nil"), movMr(5n, voff, 0n));
  const ev = xaInitBuildQvecHeapLoop(elems, 0n, voff, tail(sp), m1);
  const ctx2 = xaCtxRestoreSlot(saved, head(ev));
  return cons(ctx2, xaEmit(tail(ev), movRm(0n, 5n, voff)));
}

/**
 * Emit startup code storing quoted vector elements `i..` into the heap vector rooted at `[rbp+voff]`: build the
 * element into rax, move it to rsi, point rdi at element `i` of the reloaded vector (tagged address + 16 - 5 + 8i)
 * and call `rt_rem_slot`, which stores it and records the slot when an old-generation vector gets a nursery object.
 */
export function xaInitBuildQvecHeapLoop(elems: unknown, i: unknown, voff: unknown, ctx: unknown, mod: unknown): unknown {
  if ((elems === null)) {
    return cons(ctx, mod);
  } else {
    const saved = xaFnctxXfcslot(ctx);
    const rr = xaInitBuildQval(head(elems), ctx, mod);
    const ctx1 = xaCtxRestoreSlot(saved, head(rr));
    const m1 = xaEmit(
      tail(rr),
      movRr(6n, 0n),
      movRm(7n, 5n, voff),
      addRi(7n, al_wrap((11n + al_wrap((8n * i))))),
      call("rt_rem_slot")
    );
    return xaInitBuildQvecHeapLoop(tail(elems), al_wrap((i + 1n)), voff, ctx1, m1);
  }
}

/** Fast path emitting startup construction of an empty quoted vector `#()`. */
export function xaInitBuildQvec0In(ctx: unknown, mod: unknown): unknown {
  return cons(ctx, xaEmit(mod, movRi(7n, 0n), movRi(6n, 0n), call("rt_b_vec")));
}

/** Iteratively split a quoted list spine into reversed elements and final tail, stopping before embedded `__xa_vec_lit`/`__xa_map_lit`. */
export function xaQpairSplit(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return cons(acc, xs);
  } else if ((symbolp(head(xs)) &&
    (al_equal(al_str(head(xs)), "__xa_vec_lit") || al_equal(al_str(head(xs)), "__xa_map_lit")))) {
    return cons(acc, xs);
  } else {
    return xaQpairSplit(tail(xs), cons(head(xs), acc));
  }
}

/** Build a quoted list spine right-to-left from reversed elements using `rt_b_cons` against a spilled tail slot. */
export function xaInitQlistConsLoop(revs: unknown, stail: unknown, ctx: unknown, mod: unknown): unknown {
  if ((revs === null)) {
    return cons(ctx, mod);
  } else {
    const saved = xaFnctxXfcslot(ctx);
    const r1 = xaInitBuildQval(head(revs), ctx, mod);
    const ctx1 = xaCtxRestoreSlot(saved, head(r1));
    const m1 = xaEmit(tail(r1), movRr(7n, 0n));
    const m2 = xaEmit(m1, movRm(6n, 5n, xaSlotOff(stail)));
    const m3 = xaEmit(m2, call("rt_b_cons"));
    if ((tail(revs) === null)) {
      return cons(ctx1, m3);
    } else {
      const m4 = xaEmit(m3, movMr(5n, xaSlotOff(stail), 0n));
      return xaInitQlistConsLoop(tail(revs), stail, ctx1, m4);
    }
  }
}

/** Emit iterative startup code constructing a quoted proper or dotted list without deep recursion. */
export function xaInitBuildQlistSpine(qv: unknown, ctx: unknown, mod: unknown): unknown {
  const sp = xaQpairSplit(qv, null);
  const revs = head(sp);
  const tail_2 = tail(sp);
  const saved = xaFnctxXfcslot(ctx);
  const slp = xaCtxAllocSlot(ctx);
  const stail = head(slp);
  const ctx1 = tail(slp);
  const rt = xaInitBuildQval(tail_2, ctx1, mod);
  const ctx2 = xaCtxRestoreSlot(xaFnctxXfcslot(ctx1), head(rt));
  const m1 = xaEmit(tail(rt), movMr(5n, xaSlotOff(stail), 0n));
  const rl = xaInitQlistConsLoop(revs, stail, ctx2, m1);
  return cons(xaCtxRestoreSlot(saved, head(rl)), tail(rl));
}

/** Emit startup code populating every `xq_*` quoted-aggregate global slot in the module. */
export function xaInitQuotesLoop(quos: unknown, ctx: unknown, mod: unknown): unknown {
  if ((quos === null)) {
    return cons(ctx, mod);
  } else {
    const ent = head(quos);
    const qid = head(ent);
    const qv = tail(ent);
    const saved = xaFnctxXfcslot(ctx);
    const rr = xaInitBuildQval(qv, ctx, mod);
    const ctx1 = xaCtxRestoreSlot(saved, head(rr));
    const qlbl = xaObjSym("xq_", qid, tail(rr));
    const m1 = xaEmit(tail(rr), movRipr(qlbl, 0n));
    return xaInitQuotesLoop(tail(quos), ctx1, m1);
  }
}

/** Append top-level expression code to the init function, skipping it in sandbox-worker child processes when `rt_opt_sbworker != 0`. */
export function xaEmitInitTopcode(topcode: unknown, allowskip: unknown, mod: unknown, buf: unknown): unknown {
  if ((topcode === null)) {
    return cons(buf, mod);
  } else if ((allowskip === null)) {
    return cons(xaRevPrepend(topcode, buf), mod);
  } else {
    const lp = xaCmodLabel(".Lst", mod);
    const skiplbl = head(lp);
    const mod2 = tail(lp);
    const b1 = cons([16n, 0n, "rt_opt_sbworker"], buf);
    const b2 = cons([10n, 0n, 0n], b1);
    const b3 = cons([5n, "ne", skiplbl], b2);
    const b4 = xaRevPrepend(topcode, b3);
    return cons(cons([0n, skiplbl], b4), mod2);
  }
}

/** Reject any mutable top-level globals at data-emission time under Alien's strict purity guarantee. */
export function xaEmitDataGlobs(globord: unknown, mod: unknown, acc: unknown): unknown {
  if ((globord === null)) {
    return acc;
  } else {
    throw new Error(("Pure error: mutable globals are not supported: " + tail(head(globord))));
  }
}

/** Emit zero-initialized 8-byte data slots (`xbig_*`) for interned bignum literals. */
export function xaEmitDataBigslots(bigord: unknown, mod: unknown, acc: unknown): unknown {
  if ((bigord === null)) {
    return acc;
  } else {
    const bid = head(head(bigord));
    const lbl = xaObjSym("xbig_", bid, mod);
    return xaAsm(acc, label(lbl), quadData(0n), xaEmitDataBigslots(tail(bigord), mod));
  }
}

/** Emit nil-initialized (7) 8-byte data slots (`xq_*`) for startup-built quoted aggregates. */
export function xaEmitDataQuoslots(quos: unknown, mod: unknown, acc: unknown): unknown {
  if ((quos === null)) {
    return acc;
  } else {
    const qid = head(head(quos));
    const lbl = xaObjSym("xq_", qid, mod);
    return xaAsm(acc, label(lbl), quadData(7n), xaEmitDataQuoslots(tail(quos), mod));
  }
}

/** Emit nil-initialized (7) 8-byte data slots (`xsym_*`) for interned module symbols. */
export function xaEmitDataSymslots(symord: unknown, mod: unknown, acc: unknown): unknown {
  if ((symord === null)) {
    return acc;
  } else {
    const ent = head(symord);
    const sid = head(ent);
    const slbl = xaObjSym("xsym_", sid, mod);
    return xaAsm(acc, label(slbl), quadData(7n), xaEmitDataSymslots(tail(symord), mod));
  }
}

/** Emit NUL-terminated C-string name buffers (`xsymn_*`) passed to `rt_intern_buf` at startup. */
export function xaEmitDataSymstrs(symord: unknown, mod: unknown, acc: unknown): unknown {
  if ((symord === null)) {
    return acc;
  } else {
    const ent = head(symord);
    const sid = head(ent);
    const nm = tail(ent);
    const nlbl = xaObjSym("xsymn_", sid, mod);
    const buf = xaRtDataCstr(nlbl, nm, acc);
    return xaEmitDataSymstrs(tail(symord), mod, buf);
  }
}

/** Emit NUL-terminated decimal C-string buffers (`xbign_*`) passed to `rt_cstr_to_num` at startup. */
export function xaEmitDataBigstrs(bigord: unknown, mod: unknown, acc: unknown): unknown {
  if ((bigord === null)) {
    return acc;
  } else {
    const ent = head(bigord);
    const bid = head(ent);
    const dec = tail(ent);
    const nlbl = xaObjSym("xbign_", bid, mod);
    const buf = xaRtDataCstr(nlbl, dec, acc);
    return xaEmitDataBigstrs(tail(bigord), mod, buf);
  }
}

/** Emit 8-byte-aligned tagged static heap string objects (`xstr_*`, header tag 16) directly in `.data`. */
export function xaEmitDataStrs(strord: unknown, mod: unknown, acc: unknown): unknown {
  if ((strord === null)) {
    return acc;
  } else {
    const ent = head(strord);
    const sid = head(ent);
    const sval = tail(ent);
    const slen = al_len(sval);
    const rawlen = (17n + slen);
    const pad8 = xaAlign8Pad(rawlen);
    const aligned = (rawlen + pad8);
    const hshift = (aligned * 256n);
    const hdr = (hshift + 16n);
    const zpad = (1n + pad8);
    const lbl = xaObjSym("xstr_", sid, mod);
    return xaAsm(
      acc,
      label(lbl),
      quadData(hdr),
      quadData(slen),
      ascii(sval),
      zeroBytes(zpad),
      xaEmitDataStrs(tail(strord), mod)
    );
  }
}

/** Emit static top-level function name C-strings (`xen_*`) and static closure objects (`xclo_*`) for all module functions. */
export function xaEmitDataFnclos(names: unknown, mod: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const arity = nth(1n, frec);
    const flbl = xaFnLblOf(fid, fname, mod);
    const clbl = xaCloLblOf(fid, fname, mod);
    const elbl = xaObjSym("xen_", fid, mod);
    const __th_1 = acc;
    const __th_2 = xaRtDataCstr(elbl, fname, __th_1);
    const __th_3 = xaRtDataBclo(clbl, flbl, arity, __th_2);
    return xaEmitDataFnclos(tail(names), mod, __th_3);
  }
}

/** Convert a list of exported function names into an AVL string set for O(log n) filtering. */
export function xaBuildNameSet(names: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    return xaBuildNameSet(tail(names), xaSbPut(head(names), true, tbl));
  }
}

/** Filter the module's function order down to names present in the explicit `(export ...)` set. */
export function xaFilterExportNames(names: unknown, eset: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    if ((al_bool((xaSbGet(nm, eset) === null)) === null)) {
      return xaFilterExportNames(tail(names), eset, cons(nm, acc));
    } else {
      return xaFilterExportNames(tail(names), eset, acc);
    }
  }
}

/**
 * Determine the list of externally visible exported function names (explicit exports, or all non-private functions),
 * leaving out the Wave-T14 linked private functions (`xa-tgx-marked`): they are linkable symbols for a sibling's
 * template instances, never names a host or sandbox may resolve.
 */
export function xaExportNamesFor(mod: unknown): unknown {
  const exps = xaCmodXcmexports(mod);
  const names = (
    (al_bool((exps === null)) === null)
      ? xaFilterExportNames(xaCmodXcmfunord(mod), xaBuildNameSet(exps, null), null)
      : xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), null)
  );
  const tgx = xaTgxMarked(mod);
  if ((tgx === null)) {
    return names;
  } else {
    return xaTgxDropNames(names, xaTgxUnion(tgx, null), null);
  }
}

/** True when exported function `nm` declares a unique (`!`) parameter in the module's uniqueness table `utbl`. */
export function xaExportUniqP(nm: unknown, utbl: unknown): unknown {
  const uhit = xaUqUtblGet(nm, utbl);
  return (
    (!(uhit === null))
      ? ((!(tail(uhit) === null)) ? xaUqAnyNonnullP(head(tail(uhit))) : null)
      : null
  );
}

/**
 * Drop imported-module functions (qualified `mod/name`) that take unique parameters: they are library kit
 * internals (for example `crypto_mlkem_ntt/ntt-at`) that other modules call, never host entry points, so the
 * host-resolvable export table leaves them out instead of rejecting the whole program.
 */
export function xaHostExportFilter(names: unknown, utbl: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    if (((xaModLastSlash(nm, 0n, -1n) >= 0n) && al_truthy(xaExportUniqP(nm, utbl)))) {
      return xaHostExportFilter(tail(names), utbl, acc);
    } else {
      return xaHostExportFilter(tail(names), utbl, cons(nm, acc));
    }
  }
}

/**
 * Names a host (`xa_exports_table`, JIT and sandbox calls by name) may resolve: xa-export-names-for without the
 * unique-parameter functions of imported modules.
 */
export function xaHostExportNamesFor(mod: unknown): unknown {
  return xaHostExportFilter(xaExportNamesFor(mod), xaCmodUtbl(mod), null);
}

/** Reject any JIT/sandbox host-callable exported function that declares a unique (`!`) parameter. */
export function xaJitExportUniqLoop(names: unknown, utbl: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const uhit = xaUqUtblGet(head(names), utbl);
    if (((!(uhit === null)) && (!(tail(uhit) === null)) && al_truthy(xaUqAnyNonnullP(head(tail(uhit)))))) {
      throw new Error(("Uniqueness error: function callable by name from the host cannot declare unique (!) parameters: " + (head(names) + " (host-provided arguments are shared; use def- for helpers that take unique parameters)")));
    } else {
      return xaJitExportUniqLoop(tail(names), utbl);
    }
  }
}

/**
 * JIT / sandbox units are entered by NAME (xa-jit-call, xa-jit-sandbox*), which bypasses the first-class-use
 * check of the uniqueness checker. Entry functions receive host-owned (shared) arguments, so FBIP in-place
 * updates on a "!" entry parameter would write into host objects. The resolvable names are exactly
 * xa-host-export-names-for (the (export ...) set, else every non-def- function, minus imported-module functions with
 * unique params, which the host cannot resolve), so reject unique params on the remaining names.
 */
export function xaCheckJitExportUniq(mod: unknown): unknown {
  const _ok = xaJitExportUniqLoop(xaHostExportNamesFor(mod), xaCmodUtbl(mod));
  return mod;
}

/** Emit `(name-ptr, closure-ptr, arity)` triples for `xa_exports_table` without a trailing terminator. */
export function xaEmitDataExportsBody(names: unknown, mod: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const arity = nth(1n, frec);
    const clbl = xaCloLblOf(fid, fname, mod);
    const elbl = xaObjSym("xen_", fid, mod);
    return xaAsm(
      acc,
      quadLabel(elbl),
      quadLabel(clbl),
      quadData(arity),
      xaEmitDataExportsBody(tail(names), mod)
    );
  }
}

/** Emit the three-qword zero terminator closing an exports or profiling table. */
export function xaEmitExportsTermOnto(acc: unknown): unknown {
  return xaAsm(acc, quadData(0n), quadData(0n), quadData(0n));
}

/** Emit the 24-byte exports terminator carrying the in-bounds `BTBL` sentinel (`1112817986`) in its second qword. */
export function xaEmitExportsBtblTermOnto(acc: unknown): unknown {
  return xaAsm(acc, quadData(0n), quadData(1112817986n), quadData(0n));
}

/** Parse an unsigned decimal integer from `s` starting at `i` until delimiter byte `end-ch`, returning `nil` on mismatch. */
export function xaParseUintUntil(s: unknown, i: unknown, n: unknown, endCh: unknown, acc: unknown, gotP: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if (al_equal(c, endCh)) {
      if (al_truthy(gotP)) {
        return acc;
      } else {
        return null;
      }
    } else if (((c >= 48n) && (c <= 57n))) {
      return xaParseUintUntil(s, al_wrap((i + 1n)), n, endCh, al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))), true);
    } else {
      return null;
    }
  }
}

/** Advance `i` past contiguous ASCII decimal digits in `s` up to `n`. */
export function xaSkipDigits(s: unknown, i: unknown, n: unknown): unknown {
  if (((i < n) &&
    al_truthy((() => {
      const c = al_at(s, i);
      return (al_bool((c >= 48n)) && al_bool((c <= 57n)));
    })()))) {
    return xaSkipDigits(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Skip an optional parallel-chunk prefix `_c<digits>_` starting at `pos` in `lbl`, returning the index after it. */
export function xaSkipChunkPfx(lbl: unknown, pos: unknown, n: unknown): unknown {
  if (((al_wrap((n - pos)) >= 4n) && al_truthy(stringEqAt(lbl, pos, "_c")))) {
    const p = xaSkipDigits(lbl, al_wrap((pos + 2n)), n);
    if (((p > al_wrap((pos + 2n))) && (p < n) && (al_at(lbl, p) === 95n))) {
      return al_wrap((p + 1n));
    } else {
      return pos;
    }
  } else {
    return pos;
  }
}

/** Extract the owning function id encoded in a lifted-lambda closure label (`<objpfx>[_c<k>_]xclo_lam_f<fid>_*`), or `nil`. */
export function xaParseLamBtblFid(lbl: unknown, objpfx: unknown): unknown {
  const pl = al_len(objpfx);
  const n = al_len(lbl);
  if (((n >= al_wrap((pl + 12n))) && ((pl === 0n) || al_truthy(stringEqAt(lbl, 0n, objpfx))))) {
    const p = xaSkipChunkPfx(lbl, pl, n);
    if (((al_wrap((n - p)) >= 12n) && al_truthy(stringEqAt(lbl, p, "xclo_lam_f")))) {
      return xaParseUintUntil(lbl, al_wrap((p + 10n)), n, 95n, 0n, null);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Emit `BTBL` entries mapping lifted-lambda closure labels to their owning function's name symbol,
 * plus a `name = 0` barrier entry before trailing top-level lambdas in non-XAO builds.
 */
export function xaEmitDataLamBtblLoop(items: unknown, mod: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    if ((pairp(it) && al_equal(head(it), 0n) && pairp(tail(it)) && stringp(nth(1n, it)))) {
      const clbl = nth(1n, it);
      if (al_equal(clbl, "xa_bt_top_bar_mark")) {
        return xaAsm(
          acc,
          quadData(1n),
          quadData(0n),
          quadLabel("xa_bt_top_bar"),
          xaEmitDataLamBtblLoop(tail(items), mod)
        );
      } else {
        const fid = xaParseLamBtblFid(clbl, xaCmodXcmobjpfx(mod));
        if ((fid === null)) {
          return xaEmitDataLamBtblLoop(tail(items), mod, acc);
        } else {
          const elbl = xaObjSym("xen_", fid, mod);
          return xaAsm(acc, quadLabel(elbl), quadLabel(clbl), quadData(0n), xaEmitDataLamBtblLoop(tail(items), mod));
        }
      }
    } else {
      return xaEmitDataLamBtblLoop(tail(items), mod, acc);
    }
  }
}

/** Emit `(name-ptr, call-count, cycle-total)` profiling table entries (`xpc_*_c`/`xpc_*_t`) for every module function. */
export function xaEmitDataProfLoop(names: unknown, mod: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return xaEmitExportsTermOnto(acc);
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const elbl = xaObjSym("xen_", fid, mod);
    const clbl = xaCat3("xpc_", al_str(fid), "_c");
    const tlbl = xaCat3("xpc_", al_str(fid), "_t");
    return xaAsm(
      acc,
      quadLabel(elbl),
      label(clbl),
      quadData(0n),
      label(tlbl),
      quadData(0n),
      xaEmitDataProfLoop(tail(names), mod)
    );
  }
}

/** Emit the aligned `xa_prof_table` symbol (empty single-zero word when `--profile` is disabled). */
export function xaEmitDataProfTable(mod: unknown, acc: unknown): unknown {
  const b0 = xaAsm(acc, align8());
  const b1 = xaAsm(b0, label("xa_prof_table"));
  if ((xaCmodXcmprof(mod) === null)) {
    return xaAsm(b1, quadData(0n));
  } else {
    return xaEmitDataProfLoop(xaCmodXcmfunord(mod), mod, b1);
  }
}

/** Read whole literal qword records; a relocation or any other directive ends the run. */
export function xaAirPoolQwords(xs: unknown, words: unknown): unknown {
  if ((pairp(xs) && al_eq(caar(xs), 46n) && numberp(head(tail(head(xs)))))) {
    return xaAirPoolQwords(tail(xs), cons(head(tail(head(xs))), words));
  } else {
    return cons(words, xs);
  }
}

/** Compare full payloads after the first-word lookup: distinct tables can share the same first word. */
export function xaAirPoolQwordsFind(words: unknown, bucket: unknown): unknown {
  if ((bucket === null)) {
    return null;
  } else if (al_equal(words, caar(bucket))) {
    return cdar(bucket);
  } else {
    return xaAirPoolQwordsFind(words, tail(bucket));
  }
}

/** Move one already-validated literal run onto the reversed output. */
export function xaAirPoolQwordsCopy(xs: unknown, end: unknown, acc: unknown): unknown {
  if (al_eq(xs, end)) {
    return acc;
  } else {
    return xaAirPoolQwordsCopy(tail(xs), end, cons(head(xs), acc));
  }
}

/**
 * Pool large backend-generated numeric constants, leaving addresses, strings, boxed data and mutable globals alone.
 * Both native backends emit an align8/xb*_dr_ label/qword run for an address of an immutable raw data literal.
 */
export function xaAirPoolRawDataLoop(xs: unknown, table: unknown, aliases: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(aliases, acc);
  } else {
    const f = head(xs);
    const lab = head(tail(xs));
    const nm = (al_eq(head(lab), 0n) ? head(tail(lab)) : null);
    const body = tail(tail(xs));
    if ((al_eq(head(f), 50n) &&
      stringp(nm) &&
      (al_truthy(stringEqAt(nm, 0n, "xbx_dr_")) || al_truthy(stringEqAt(nm, 0n, "xba_dr_"))) &&
      al_eq(caar(body), 46n))) {
      const run = xaAirPoolQwords(body, null);
      const words = head(run);
      const rest = tail(run);
      const acc1 = cons(lab, cons(f, acc));
      if (((xaListLen(words) >= 16n) &&
        ((rest === null) || al_eq(caar(rest), 50n) || al_eq(caar(rest), 0n)))) {
        const key = head(tail(head(body)));
        const bucket = (table.get(key) ?? null);
        const canon = xaAirPoolQwordsFind(words, bucket);
        if ((canon === null)) {
          return xaAirPoolRawDataLoop(rest, mapPut(table, key, cons(cons(words, nm), bucket)), aliases, xaAirPoolQwordsCopy(body, rest, acc1));
        } else {
          return xaAirPoolRawDataLoop(rest, table, mapPut(aliases, canon, cons(lab, (aliases.get(canon) ?? null))), cons(f, acc));
        }
      } else {
        return xaAirPoolRawDataLoop(rest, table, aliases, xaAirPoolQwordsCopy(body, rest, acc1));
      }
    } else {
      return xaAirPoolRawDataLoop(tail(xs), table, aliases, cons(f, acc));
    }
  }
}

/**
 * Bind every original relocation target at its canonical payload. Put aliases before the canonical label so the
 * canonical symbol still spans the full record in object symbol tables.
 */
export function xaAirPoolRawDataAliases(xs: unknown, aliases: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const f = head(xs);
    const more = (al_eq(head(f), 0n) ? (aliases.get(head(tail(f))) ?? null) : null);
    return xaAirPoolRawDataAliases(tail(xs), aliases, xaRevPrepend(more, cons(f, acc)));
  }
}

/** Convert reversed data IR to forward order, sharing raw runtime constants without changing code or relocations. */
export function xaAirPoolRawData(xs: unknown): unknown {
  const fwd = reverse(xs);
  const r = xaAirPoolRawDataLoop(fwd, new Map(), new Map(), null);
  const aliases = head(r);
  if ((al_len(aliases) === 0n)) {
    return fwd;
  } else {
    return xaAirPoolRawDataAliases(tail(r), aliases, null);
  }
}

/** Assemble user data, optionally pooling native constants and appending the native backtrace extension. */
export function xaBuildUserDataOpts(mod: unknown, poolP: unknown, btblP: unknown): unknown {
  const rbigs = reverse(xaCmodXcmbigord(mod));
  const rsyms = reverse(xaCmodXcmsymord(mod));
  const d0 = xaAsm(null, label("xa_user_globals_start"));
  const d1 = xaAsm(d0, label("xa_const_globals_start"));
  const d2 = xaEmitDataBigslots(rbigs, mod, d1);
  const d3 = xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod)), mod, d2);
  const d4 = xaEmitDataSymslots(rsyms, mod, d3);
  const d4b = xaAsm(d4, label("xa_const_globals_end"));
  const d4c = xaAsm(d4b, label("xa_mut_globals_start"));
  const d4d = xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod)), mod, d4c);
  const d4e = xaAsm(d4d, label("xa_mut_globals_end"));
  const d5 = xaAsm(d4e, label("xa_user_globals_end"));
  const d6 = xaEmitDataSymstrs(rsyms, mod, d5);
  const d7 = xaEmitDataBigstrs(rbigs, mod, d6);
  const d8 = xaEmitDataStrs(reverse(xaCmodXcmstrord(mod)), mod, d7);
  const d8b = xaRevPrepend(
    (al_truthy(poolP) ? xaAirPoolRawData(xaCmodXcmdata(mod)) : reverse(xaCmodXcmdata(mod))),
    d8
  );
  const d9 = xaEmitDataFnclos(xaCmodXcmfunord(mod), mod, d8b);
  const d10 = xaAsm(d9, label("xa_exports_table"));
  const d11 = xaEmitDataExportsBody(xaHostExportNamesFor(mod), mod, d10);
  const d12 = (al_truthy(btblP) ? xaEmitDataBtbl(mod, d11) : d11);
  const __th_1 = d12;
  const __th_2 = xaEmitExportsTermOnto(__th_1);
  const __th_3 = xaEmitDataProfTable(mod, __th_2);
  return reverse(__th_3);
}

/** Append the metadata used to symbolize native return addresses, after the public export entries. */
export function xaEmitDataBtbl(mod: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaEmitExportsBtblTermOnto(__th_1);
  const __th_3 = xaEmitDataExportsBody(xaCmodXcmfunord(mod), mod, __th_2);
  return xaEmitDataLamBtblLoop(xaCmodXcmdata(mod), mod, __th_3);
}

/** Preserve the original data layout for JIT and other emitters not using the portable AOT constant pool. */
export function xaBuildUserData(mod: unknown): unknown {
  return xaBuildUserDataOpts(mod, null, true);
}

/** Emit static function name C-strings (`xen_*`) and closures (`xclo_*`) only for labels present in `live-m`. */
// local
function xaEmitDataFnclosLive(names: unknown, mod: unknown, liveM: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const arity = nth(1n, frec);
    const flbl = xaFnLblOf(fid, fname, mod);
    const clbl = xaCloLblOf(fid, fname, mod);
    const elbl = xaObjSym("xen_", fid, mod);
    const a1 = (al_truthy(xaSbHasP(elbl, liveM)) ? xaRtDataCstr(elbl, fname, acc) : acc);
    const a2 = (al_truthy(xaSbHasP(clbl, liveM)) ? xaRtDataBclo(clbl, flbl, arity, a1) : a1);
    return xaEmitDataFnclosLive(tail(names), mod, liveM, a2);
  }
}

/** Select pooling only for native AOT finalization; code and labels have all been collected at this point. */
export function xaBuildUserDataPooled(mod: unknown): unknown {
  return xaBuildUserDataOpts(mod, true, true);
}

/** Filter a list of function names to those present in `kept-fns`, preserving order. */
// local
function xaFilterKeptFnames(names: unknown, keptFns: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    return xaFilterKeptFnames(tail(names), keptFns, (((keptFns.get(nm) ?? null) === null) ? acc : cons(nm, acc)));
  }
}

/** Build a map of emitted `xen_<fid>` labels for all function names in `names`. */
// local
function xaBuildXenSet(names: unknown, mod: unknown, m: unknown): unknown {
  if ((names === null)) {
    return m;
  } else {
    const frec = tail(xaSbGet(head(names), xaCmodXcmfuns(mod)));
    const elbl = xaObjSym("xen_", head(frec), mod);
    return xaBuildXenSet(tail(names), mod, xaSbPut(elbl, true, m));
  }
}

/** Emit lifted-lambda `BTBL` entries strictly when their owning `xen_<fid>` symbol exists in `xen-set`. */
// local
function xaEmitDataLamBtblLive(items: unknown, mod: unknown, xenSet: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    if ((pairp(it) && al_equal(head(it), 0n) && pairp(tail(it)) && stringp(nth(1n, it)))) {
      const clbl = nth(1n, it);
      if (al_equal(clbl, "xa_bt_top_bar_mark")) {
        return xaAsm(
          acc,
          quadData(1n),
          quadData(0n),
          quadLabel("xa_bt_top_bar"),
          xaEmitDataLamBtblLive(tail(items), mod, xenSet)
        );
      } else {
        const fid = xaParseLamBtblFid(clbl, xaCmodXcmobjpfx(mod));
        if ((fid === null)) {
          return xaEmitDataLamBtblLive(tail(items), mod, xenSet, acc);
        } else {
          const elbl = xaObjSym("xen_", fid, mod);
          if ((!(al_truthy(xaSbHasP(elbl, xenSet))))) {
            return xaEmitDataLamBtblLive(tail(items), mod, xenSet, acc);
          } else {
            return xaAsm(
              acc,
              quadLabel(elbl),
              quadLabel(clbl),
              quadData(0n),
              xaEmitDataLamBtblLive(tail(items), mod, xenSet)
            );
          }
        }
      }
    } else {
      return xaEmitDataLamBtblLive(tail(items), mod, xenSet, acc);
    }
  }
}

/**
 * Drop dead 7-item `xa-rt-data-bclo` static closure records (`align8, label, qdata 10272, qlabel flbl, ...`)
 * from forward `xcmdata` whose `flbl` was shaken out of `kept-flbls`.
 */
// local
function xaFilterXcmdataBcloFwd(xs: unknown, keptFlbls: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const e0 = head(xs);
    const r1 = tail(xs);
    const r2 = (pairp(r1) ? tail(r1) : null);
    const r3 = (pairp(r2) ? tail(r2) : null);
    const r4 = (pairp(r3) ? tail(r3) : null);
    const r5 = (pairp(r4) ? tail(r4) : null);
    const r6 = (pairp(r5) ? tail(r5) : null);
    const dropP = (
      pairp(r6) &&
      (
        pairp(e0) &&
        (
          al_equal(head(e0), 50n) &&
          (
            pairp(head(r1)) &&
            (
              al_equal(head(head(r1)), 0n) &&
              (
                pairp(head(r2)) &&
                (
                  al_equal(head(head(r2)), 46n) &&
                  (
                    al_equal(nth(1n, head(r2)), 10272n) &&
                    (
                      pairp(head(r3)) &&
                      (
                        al_equal(head(head(r3)), 47n) &&
                        (stringp(nth(1n, head(r3))) && al_bool((!(al_truthy(xaSbHasP(nth(1n, head(r3)), keptFlbls))))))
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
    if (al_truthy(dropP)) {
      return xaFilterXcmdataBcloFwd(tail(r6), keptFlbls, acc);
    } else {
      return xaFilterXcmdataBcloFwd(r1, keptFlbls, cons(e0, acc));
    }
  }
}

/** Filter reversed `xcmdata` to drop dead lambda closure records whose target `flbl` is absent from `kept-flbls`. */
export function xaFilterXcmdataLive(xcmdata: unknown, keptFlbls: unknown): unknown {
  if ((keptFlbls === null)) {
    return xcmdata;
  } else {
    return xaFilterXcmdataBcloFwd(reverse(xcmdata), keptFlbls, null);
  }
}

/**
 * Pooled user data shaking dead functions (`kept-fns`) out of `xen_*`, `xclo_*`, `xa_exports_table`, and `BTBL`,
 * while keeping complete backtrace symbolization for every live function when `xa_exports_table` is referenced.
 */
export function xaBuildUserDataShakenFns(mod: unknown, liveM: unknown, keptFns: unknown, keptFlbls: unknown): unknown {
  const xdat = xaFilterXcmdataLive(xaCmodXcmdata(mod), keptFlbls);
  const mod2 = ((keptFlbls === null) ? mod : xaCmodUpd(mod, _data, xdat));
  if (((liveM === null) || (!(al_truthy(xaSbHasP("xa_exports_table", liveM)))))) {
    return xaBuildUserDataShaken(mod2, liveM);
  } else if ((keptFns === null)) {
    return xaBuildUserDataOpts(mod2, true, true);
  } else {
    const keptOrd = xaFilterKeptFnames(xaCmodXcmfunord(mod2), keptFns, null);
    const keptExps = xaFilterKeptFnames(xaHostExportNamesFor(mod2), keptFns, null);
    const xenSet = xaBuildXenSet(keptOrd, mod2, new Map());
    const rbigs = reverse(xaCmodXcmbigord(mod2));
    const rsyms = reverse(xaCmodXcmsymord(mod2));
    const d0 = xaAsm(null, label("xa_user_globals_start"));
    const d1 = xaAsm(d0, label("xa_const_globals_start"));
    const d2 = xaEmitDataBigslots(rbigs, mod2, d1);
    const d3 = xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod2)), mod2, d2);
    const d4 = xaEmitDataSymslots(rsyms, mod2, d3);
    const d4b = xaAsm(d4, label("xa_const_globals_end"));
    const d4c = xaAsm(d4b, label("xa_mut_globals_start"));
    const d4d = xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod2)), mod2, d4c);
    const d4e = xaAsm(d4d, label("xa_mut_globals_end"));
    const d5 = xaAsm(d4e, label("xa_user_globals_end"));
    const d6 = xaEmitDataSymstrs(rsyms, mod2, d5);
    const d7 = xaEmitDataBigstrs(rbigs, mod2, d6);
    const d8 = xaEmitDataStrs(reverse(xaCmodXcmstrord(mod2)), mod2, d7);
    const d8b = xaRevPrepend(xaAirPoolRawData(xdat), d8);
    const d9 = xaEmitDataFnclos(keptOrd, mod2, d8b);
    const d10 = xaAsm(d9, label("xa_exports_table"));
    const d11 = xaEmitDataExportsBody(keptExps, mod2, d10);
    const d12 = (() => {
      const __th_1 = d11;
      const __th_2 = xaEmitExportsBtblTermOnto(__th_1);
      const __th_3 = xaEmitDataExportsBody(keptOrd, mod2, __th_2);
      const __th_4 = xaEmitDataLamBtblLive(xdat, mod2, xenSet, __th_3);
      return xaEmitExportsTermOnto(__th_4);
    })();
    const d13 = (al_truthy(xaSbHasP("xa_prof_table", liveM)) ? xaEmitDataProfTable(mod2, d12) : d12);
    return reverse(d13);
  }
}

/** Pooled user data shaking dead `xa_exports_table`, `btbl`, `xen_*`, `xclo_*`, and `xa_prof_table` when unreferenced. */
export function xaBuildUserDataShaken(mod: unknown, liveM: unknown): unknown {
  if (((liveM === null) || al_truthy(xaSbHasP("xa_exports_table", liveM)))) {
    return xaBuildUserDataOpts(mod, true, true);
  } else {
    const rbigs = reverse(xaCmodXcmbigord(mod));
    const rsyms = reverse(xaCmodXcmsymord(mod));
    const d0 = xaAsm(null, label("xa_user_globals_start"));
    const d1 = xaAsm(d0, label("xa_const_globals_start"));
    const d2 = xaEmitDataBigslots(rbigs, mod, d1);
    const d3 = xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod)), mod, d2);
    const d4 = xaEmitDataSymslots(rsyms, mod, d3);
    const d4b = xaAsm(d4, label("xa_const_globals_end"));
    const d4c = xaAsm(d4b, label("xa_mut_globals_start"));
    const d4d = xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod)), mod, d4c);
    const d4e = xaAsm(d4d, label("xa_mut_globals_end"));
    const d5 = xaAsm(d4e, label("xa_user_globals_end"));
    const d6 = xaEmitDataSymstrs(rsyms, mod, d5);
    const d7 = xaEmitDataBigstrs(rbigs, mod, d6);
    const d8 = xaEmitDataStrs(reverse(xaCmodXcmstrord(mod)), mod, d7);
    const d8b = xaRevPrepend(xaAirPoolRawData(xaCmodXcmdata(mod)), d8);
    const d9 = xaEmitDataFnclosLive(xaCmodXcmfunord(mod), mod, liveM, d8b);
    const d10 = (al_truthy(xaSbHasP("xa_prof_table", liveM)) ? xaEmitDataProfTable(mod, d9) : d9);
    return reverse(d10);
  }
}

/** Run either `-O2` or standard `-O1` IR peephole optimization on a function's instruction list. */
export function xaPeepholeForMod(insts: unknown, mod: unknown): unknown {
  if (al_truthy(xaCmodO2P(mod))) {
    return xaPeepholeO2(insts);
  } else {
    return xaPeephole(insts);
  }
}

/** Split a list into its first `k` elements and remaining tail for parallel chunk partitioning. */
export function xaTakeDrop(xs: unknown, k: unknown, acc: unknown): unknown {
  if (((k <= 0n) || (xs === null))) {
    return cons(reverse(acc), xs);
  } else {
    return xaTakeDrop(tail(xs), (k - 1n), cons(head(xs), acc));
  }
}

/** Fast-clear the module's code buffer (`car`) without rebuilding the outer `cmod` tuple during parallel chunk compilation. */
export function xaParResetCode(mod: unknown): unknown {
  return cons(null, tail(mod));
}

/** Extract string-named label definitions and chunk-relative offsets from a compiled instruction sequence. */
export function xaParCollectStrDefs(insts: unknown, tbl: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    if ((head(ins) === 0n)) {
      const lbl = nth(1n, ins);
      if (stringp(lbl)) {
        const addr = xaSbGetVal(lbl, tbl);
        if ((addr === null)) {
          return xaParCollectStrDefs(tail(insts), tbl, acc);
        } else {
          return xaParCollectStrDefs(tail(insts), tbl, cons(cons(lbl, addr), acc));
        }
      } else {
        return xaParCollectStrDefs(tail(insts), tbl, acc);
      }
    } else {
      return xaParCollectStrDefs(tail(insts), tbl, acc);
    }
  }
}

/** Stream one numeric worker function and collect named definitions from its layout events, not a third IR walk. */
export function xaParStreamFn(insts0: unknown, sst: unknown, sdefs: unknown): unknown {
  const insts = xaX64CompactTcStores(insts0);
  const pos = head(sst);
  const gtbl = nth(1n, sst);
  const acc = nth(2n, sst);
  const p1 = xaStreamPass1AlignFn(insts, pos, 0n, null, 0n);
  if ((p1 === null)) {
    const out = xaStreamAddFnIr(insts, 0n, sst);
    return cons(out, xaParCollectStrDefs(insts, nth(1n, out), sdefs));
  } else {
    const nlbls = nth(3n, p1);
    if ((nlbls === 0n)) {
      return cons([head(p1), gtbl, xaStreamFnPass2Loop(insts, pos, gtbl, null, null, acc)], sdefs);
    } else {
      const evts = reverse(nth(2n, p1));
      const usemap = al_bool((nlbls > 8n));
      const ltbl = (al_truthy(usemap) ? new Map() : null);
      const lay = (
        al_truthy(nth(4n, p1))
          ? (() => {
            const tbla = (al_truthy(usemap) ? xaBuildTblaMap(evts, new Map()) : xaBuildTblaAlist(evts, null));
            const rel = xaRelaxFnEvents(evts, pos, 0n, tbla, usemap, gtbl, ltbl, null);
            return cons(al_wrap((head(rel) + nth(1n, p1))), tail(rel));
          })()
          : (() => {
            const tp = xaApplyEvtsNobr(evts, 0n, usemap, gtbl, ltbl);
            return [head(p1), head(tp), tail(tp), null];
          })()
      );
      const g1 = nth(1n, lay);
      const a1 = xaStreamFnPass2Loop(insts, pos, g1, nth(2n, lay), nth(3n, lay), acc);
      return cons([head(lay), g1, a1], xaParAddEventDefs(evts, g1, sdefs));
    }
  }
}

/** Export only named labels, in reverse definition order matching the worker's original IR walk. */
export function xaParAddEventDefs(evts: unknown, tbl: unknown, acc: unknown): unknown {
  if ((evts === null)) {
    return acc;
  } else {
    const ev = head(evts);
    if ((pairp(ev) && ((head(ev) & 63n) === 0n))) {
      const lbl = tail(tail(ev));
      if (stringp(lbl)) {
        return xaParAddEventDefs(tail(evts), tbl, cons(cons(lbl, (tbl.get(lbl) ?? null)), acc));
      } else {
        return xaParAddEventDefs(tail(evts), tbl, acc);
      }
    } else {
      return xaParAddEventDefs(tail(evts), tbl, acc);
    }
  }
}

/** Pack bytes `[lo, hi)` (`1 <= hi - lo <= 6`) of `s` little-endian into a fixnum code chunk (`len` in bits 56..63). */
// local
function xaParPackStrWord(s: unknown, lo: unknown, hi: unknown, shift: unknown, acc: unknown): unknown {
  if ((lo >= hi)) {
    return acc;
  } else {
    return xaParPackStrWord(s, al_wrap((lo + 1n)), hi, al_wrap((shift + 8n)), (acc | al_wrap((al_at(s, lo) << (shift & 63n)))));
  }
}

/** Count total packed `i64-vec` words in reversed code accumulator `cacc` with zero allocations. */
// local
function xaParCountCacc(cacc: unknown, acc: bigint): bigint {
  if ((cacc === null)) {
    return acc;
  } else {
    const el = head(cacc);
    return xaParCountCacc(tail(cacc), al_wrap((acc + (stringp(el) ? al_wrap(al_div(al_wrap((al_len(el) + 5n)), 6n)) : 1n))));
  }
}

/** Fill `!i64-vec` `out` in reverse from `dst` downward for string bytes `[0, pos)` of `s`, then resume `xa-par-fill-cacc`. */
// local
/** @unique out: !i64-vec */
function xaParFillStr(s: unknown, pos: bigint, cacc: unknown, revIdx: bigint, dst: bigint, out: bigint[], relsFwd: unknown): unknown {
  if ((pos <= 0n)) {
    return xaParFillCacc(cacc, revIdx, dst, out, relsFwd);
  } else {
    const k = ((pos >= 6n) ? 6n : pos);
    const lo = al_wrap((pos - k));
    const w = xaParPackStrWord(s, lo, pos, 0n, al_wrap((k << 56n)));
    return xaParFillStr(s, lo, cacc, al_wrap((revIdx + 1n)), al_wrap((dst - 1n)), i64VecSet(out, dst, w), relsFwd);
  }
}

/** Fill `!i64-vec` `out` in place from `dst` downward while collecting indexed relocations in `rels-fwd`. */
// local
/** @unique out: !i64-vec */
function xaParFillCacc(cacc: unknown, revIdx: bigint, dst: bigint, out: bigint[], relsFwd: unknown): unknown {
  if ((cacc === null)) {
    return [revIdx, out, relsFwd];
  } else {
    const el = head(cacc);
    if (pairp(el)) {
      return xaParFillCacc(tail(cacc), al_wrap((revIdx + 1n)), al_wrap((dst - 1n)), out, cons(cons(revIdx, el), relsFwd));
    } else if (stringp(el)) {
      return xaParFillStr(el, al_len(el), tail(cacc), revIdx, dst, out, relsFwd);
    } else {
      return xaParFillCacc(tail(cacc), al_wrap((revIdx + 1n)), al_wrap((dst - 1n)), i64VecSet(out, dst, el), relsFwd);
    }
  }
}

