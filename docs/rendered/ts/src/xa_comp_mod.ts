// [Alien pure view (ts) | 160 fns, 0 structs | 5 effectful]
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

/** Run AIR's return-arity fixed-point analysis across the module so `--trace` wrappers preserve multi-value returns. */
export function xaTraceRetcounts(mod: unknown): unknown {
  const funs = xaCmodXcmfuns(mod);
  const declarations = xaNthSafe(5n, xaCmodCflags(mod));
  const defs = xaContractRetcntDefs(((funs === null) ? null : mapKeys(funs)), funs, declarations, null);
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
    return xaAirLRetcntCapacity(xaAirLInferFnRetcnt(body, xaBeLeafSpTyList(params, null), counts));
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
  const pbnds = xaAirLApBinds(params, tparams, null);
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

/** True when every symbol name in `symord` fits a 1-byte length prefix (`<= 255` bytes) for O(1)-length startup interning. */
// local
function xaInitSymsLenOkP(symord: unknown): boolean {
  if ((symord === null)) {
    return true;
  } else if ((al_len(tail(head(symord))) <= 255n)) {
    return xaInitSymsLenOkP(tail(symord));
  } else {
    return null;
  }
}

/** True when `symord` uses the compact length-prefixed startup intern loop (`>= 4` symbols, all `<= 255` bytes). */
// local
function xaInitSymsLoopP(symord: unknown): boolean {
  const n = xaListLen(symord);
  return ((n >= 4n) ? ((al_wrap((n * 8n)) <= 2147483640n) ? xaInitSymsLenOkP(symord) : null) : null);
}

/** Emit unrolled startup code interning every module symbol literal directly onto a reverse IR accumulator. */
// local
function xaInitSymsUnrolled(symord: unknown, objpfx: unknown, buf: unknown): unknown {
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
    return xaInitSymsUnrolled(tail(symord), objpfx, b1);
  }
}

/**
 * Emit startup code interning every module symbol literal onto `buf`: uses one compact GC-safe O(1)-length loop
 * over contiguous `xsym_*` slots and 1-byte length-prefixed packed `xsymn_*` C-strings when `xa-init-syms-loop-p`
 * holds (zero strlen loop; `rbx` = slot offset and `r14` = byte offset << 3 stay valid fixnums across `rt_intern_buf`).
 */
export function xaInitSymsBuf(symord: unknown, objpfx: unknown, buf: unknown): unknown {
  if (al_truthy(xaInitSymsLoopP(symord))) {
    const n = xaListLen(symord);
    const id0 = al_str(head(head(symord)));
    const slbl0 = ((al_len(objpfx) === 0n) ? ("xsym_" + id0) : xaCat3(objpfx, "xsym_", id0));
    const nlbl0 = ((al_len(objpfx) === 0n) ? ("xsymn_" + id0) : xaCat3(objpfx, "xsymn_", id0));
    const lLp = (".Lsi_lp_" + objpfx);
    const lDn = (".Lsi_dn_" + objpfx);
    return xaAsm(
      buf,
      movRi(3n, 0n),
      movRi(14n, 0n),
      label(lLp),
      cmpRi(3n, al_wrap((n * 8n))),
      jcc("ae", lDn),
      leaRip(7n, nlbl0),
      movRr(10n, 14n),
      shrRi(10n, 3n),
      addRr(7n, 10n),
      movzxRm8(6n, 7n, -1n),
      leaRm(11n, 6n, 2n),
      shlRi(11n, 3n),
      addRr(14n, 11n),
      call("rt_intern_buf"),
      leaRip(11n, slbl0),
      addRr(11n, 3n),
      movMr(11n, 0n, 0n),
      addRi(3n, 8n),
      jmp(lLp),
      label(lDn),
      movRi(3n, 7n),
      movRi(14n, 7n)
    );
  } else {
    return xaInitSymsUnrolled(symord, objpfx, buf);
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

/** Prepends reversed list `rxs` onto worklist `stk` as `(elem . slot)` entries so elements visit in forward order. */
export function xaInitPreinternPushRev(rxs: unknown, slot: unknown, stk: unknown): unknown {
  if ((rxs === null)) {
    return stk;
  } else {
    return xaInitPreinternPushRev(tail(rxs), slot, cons(cons(head(rxs), slot), stk));
  }
}

/** Explicit-stack pre-interner walking quoted datums in exact emission order without recursing on the compiler stack. */
export function xaInitPreinternLoop(stk: unknown, maxs: unknown, w: unknown, mod: unknown): unknown {
  if ((stk === null)) {
    return [maxs, w, mod];
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const qv = head(it);
    const slot = tail(it);
    if ((qv === null)) {
      return xaInitPreinternLoop(rem, maxs, al_wrap((w + 1n)), mod);
    } else if (numberp(qv)) {
      return xaInitPreinternLoop(rem, maxs, al_wrap((w + 1n)), (al_truthy(xaFixnumFits(qv)) ? mod : tail(xaCmodInternBig(al_str(qv), mod))));
    } else if (stringp(qv)) {
      return xaInitPreinternLoop(rem, maxs, al_wrap((w + 1n)), ((al_len(qv) === 0n) ? mod : tail(xaCmodInternStr(qv, mod))));
    } else if (symbolp(qv)) {
      const low = stringDowncase(al_str(qv));
      return xaInitPreinternLoop(rem, maxs, al_wrap((w + 1n)), (al_equal(low, "t") ? mod : tail(xaCmodInternSym(low, mod))));
    } else if (f64p(qv)) {
      return xaInitPreinternLoop(rem, maxs, al_wrap((w + 2n)), mod);
    } else if ((pairp(qv) === null)) {
      throw new Error(("Unsupported quoted literal value: " + formatSexp(qv)));
    } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_vec_lit"))) {
      const elems = tail(qv);
      if ((xaChkPlen(elems, 0n) < 0n)) {
        throw new Error("Malformed vector literal: improper argument list");
      } else {
        const n = xaListLen(elems);
        if ((n === 0n)) {
          return xaInitPreinternLoop(rem, maxs, al_wrap((w + 3n)), mod);
        } else {
          const slot1 = (al_truthy(xaInitQvecStagedP(slot, n)) ? al_wrap((slot + n)) : al_wrap((slot + 1n)));
          const max1 = ((slot1 > maxs) ? slot1 : maxs);
          return xaInitPreinternLoop(xaInitPreinternPushRev(reverse(elems), slot1, rem), max1, al_wrap((w + 3n)), mod);
        }
      }
    } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_map_lit"))) {
      return xaInitPreinternLoop(cons(cons(tail(qv), slot), rem), maxs, al_wrap((w + 2n)), mod);
    } else {
      const sp = xaBeA64QListSplit(qv, null);
      const revs = head(sp);
      const tail_2 = tail(sp);
      const slot1 = al_wrap((slot + 1n));
      const max1 = ((slot1 > maxs) ? slot1 : maxs);
      const stk1 = cons(cons(tail_2, slot1), xaInitPreinternPushRev(reverse(revs), slot1, rem));
      return xaInitPreinternLoop(stk1, max1, al_wrap((w + 1n)), mod);
    }
  }
}

/** Pre-intern every symbol, string, and bignum inside a quoted datum and return `(maxs weight mod)` without emitting IR. */
export function xaInitPreinternQval(qv: unknown, slot: unknown, maxs: unknown, w: unknown, mod: unknown): unknown {
  return xaInitPreinternLoop([cons(qv, slot)], maxs, w, mod);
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

/** Emit a pre-interned atom (nil, int, str, sym) directly into GPR `dst` onto a reverse IR accumulator. */
export function xaInitEmitQatomDst(qv: unknown, dst: unknown, qenv: unknown, acc: unknown): unknown {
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
  } else {
    const low = stringDowncase(al_str(qv));
    if (al_equal(low, "t")) {
      return cons([16n, dst, "rt_val_t"], acc);
    } else {
      const lbl = xaInitQenvLbl("xsym_", ((al_at(qenv, 0n)).get(low) ?? null), al_at(qenv, 3n));
      return cons([16n, dst, lbl], acc);
    }
  }
}

/** Tail-recursively emit remaining reversed list elements onto the running tail in `rax`, spilling only before compound cars. */
export function xaInitEmitQlistStep(revs: unknown, toff: unknown, slot1: unknown, qenv: unknown, acc: unknown, kstk: unknown): unknown {
  if ((revs === null)) {
    return xaInitEmitQvalCont(kstk, qenv, acc);
  } else {
    const el = head(revs);
    if (al_truthy(xaInitQvalAtomP(el))) {
      const a1 = cons([1n, 6n, 0n], acc);
      const a2 = xaInitEmitQatomDst(el, 7n, qenv, a1);
      const a3 = cons([9n, "rt_b_cons"], a2);
      return xaInitEmitQlistStep(tail(revs), toff, slot1, qenv, a3, kstk);
    } else {
      return xaInitEmitQvalEval(el, 7n, slot1, qenv, cons([3n, 5n, toff, 0n], acc), cons([sym("list-r"), tail(revs), toff, slot1], kstk));
    }
  }
}

/** Continuation dispatcher for `xa-init-emit-qval-eval` keeping deep nested quoted datums in O(1) compiler stack. */
export function xaInitEmitQvalCont(kstk: unknown, qenv: unknown, acc: unknown): unknown {
  if ((kstk === null)) {
    return acc;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const tag = head(fr);
    if (al_eq(tag, sym("dst"))) {
      return xaInitEmitQvalCont(rem, qenv, cons([1n, nth(1n, fr), 0n], acc));
    } else if (al_eq(tag, sym("map"))) {
      return xaInitEmitQvalCont(rem, qenv, cons([9n, "rt_b_map_from_pairs"], acc));
    } else if (al_eq(tag, sym("vec-s"))) {
      const rest = nth(1n, fr);
      const sl = nth(2n, fr);
      const slot1 = nth(3n, fr);
      const n = nth(4n, fr);
      const topsl = nth(5n, fr);
      const a1 = cons([3n, 5n, xaSlotOff(nth(2n, fr)), 0n], acc);
      if ((rest === null)) {
        return xaInitEmitQvalCont(rem, qenv, cons([9n, "rt_b_vec"], cons([14n, 6n, 5n, xaSlotOff(topsl)], cons([4n, 7n, n], a1))));
      } else {
        return xaInitEmitQvalEval(head(rest), 0n, slot1, qenv, a1, cons([sym("vec-s"), tail(rest), al_wrap((sl - 1n)), slot1, n, topsl], rem));
      }
    } else if (al_eq(tag, sym("vec-h"))) {
      const rest = nth(1n, fr);
      const i = nth(2n, fr);
      const voff = nth(3n, fr);
      const slot1 = nth(4n, fr);
      const a1 = cons(
        [9n, "rt_rem_slot"],
        cons([11n, 7n, al_wrap((11n + al_wrap((8n * i))))], cons([2n, 7n, 5n, voff], acc))
      );
      if ((rest === null)) {
        return xaInitEmitQvalCont(rem, qenv, cons([2n, 0n, 5n, voff], a1));
      } else {
        return xaInitEmitQvalEval(head(rest), 6n, slot1, qenv, a1, cons([sym("vec-h"), tail(rest), al_wrap((i + 1n)), voff, slot1], rem));
      }
    } else if (al_eq(tag, sym("list-a"))) {
      const a1 = cons([9n, "rt_b_cons"], xaInitEmitQatomDst(nth(1n, fr), 7n, qenv, acc));
      return xaInitEmitQlistStep(nth(2n, fr), nth(3n, fr), nth(4n, fr), qenv, a1, rem);
    } else if (al_eq(tag, sym("list-c"))) {
      return xaInitEmitQvalEval(nth(1n, fr), 7n, nth(4n, fr), qenv, cons([3n, 5n, nth(3n, fr), 0n], acc), cons([sym("list-r"), nth(2n, fr), nth(3n, fr), nth(4n, fr)], rem));
    } else {
      const a1 = cons([9n, "rt_b_cons"], cons([2n, 6n, 5n, nth(2n, fr)], acc));
      return xaInitEmitQlistStep(nth(1n, fr), nth(2n, fr), nth(3n, fr), qenv, a1, rem);
    }
  }
}

/** Explicit-stack evaluator emitting pre-normalized numeric IR for any quoted datum into GPR `dst`. */
export function xaInitEmitQvalEval(qv: unknown, dst: unknown, slot: unknown, qenv: unknown, acc: unknown, kstk: unknown): unknown {
  if (al_truthy(xaInitQvalAtomP(qv))) {
    return xaInitEmitQvalCont(kstk, qenv, xaInitEmitQatomDst(qv, dst, qenv, acc));
  } else if (f64p(qv)) {
    const a1 = cons([9n, "rt_f64_box"], cons([79n, 0n, 0n], cons([4n, 0n, xaBeA64F64ToBits(qv)], acc)));
    const a2 = ((dst === 0n) ? a1 : cons([1n, dst, 0n], a1));
    return xaInitEmitQvalCont(kstk, qenv, a2);
  } else if ((pairp(qv) === null)) {
    throw new Error(("Unsupported quoted literal value: " + formatSexp(qv)));
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_vec_lit"))) {
    const elems = tail(qv);
    const n = xaListLen(elems);
    const k0 = ((dst === 0n) ? kstk : cons([sym("dst"), dst], kstk));
    if ((n === 0n)) {
      return xaInitEmitQvalCont(k0, qenv, cons([9n, "rt_b_vec"], cons([4n, 6n, 0n], cons([4n, 7n, 0n], acc))));
    } else if (al_truthy(xaInitQvecStagedP(slot, n))) {
      const slot1 = al_wrap((slot + n));
      const topsl = al_wrap((slot1 - 1n));
      return xaInitEmitQvalEval(head(elems), 0n, slot1, qenv, acc, cons([sym("vec-s"), tail(elems), topsl, slot1, n, topsl], k0));
    } else {
      const voff = xaSlotOff(slot);
      const a1 = cons([3n, 5n, voff, 0n], cons([9n, "rt_w2p_alloc_vec_nil"], cons([4n, 7n, n], acc)));
      return xaInitEmitQvalEval(head(elems), 6n, al_wrap((slot + 1n)), qenv, a1, cons([sym("vec-h"), tail(elems), 0n, voff, al_wrap((slot + 1n))], k0));
    }
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_map_lit"))) {
    const k0 = ((dst === 0n) ? kstk : cons([sym("dst"), dst], kstk));
    return xaInitEmitQvalEval(tail(qv), 7n, slot, qenv, acc, cons([sym("map")], k0));
  } else {
    const k0 = ((dst === 0n) ? kstk : cons([sym("dst"), dst], kstk));
    const sp = xaBeA64QListSplit(qv, null);
    const revs = head(sp);
    const tail_2 = tail(sp);
    const toff = xaSlotOff(slot);
    const slot1 = al_wrap((slot + 1n));
    const el0 = head(revs);
    if (al_truthy(xaInitQvalAtomP(el0))) {
      return xaInitEmitQvalEval(tail_2, 6n, slot1, qenv, acc, cons([sym("list-a"), el0, tail(revs), toff, slot1], k0));
    } else {
      return xaInitEmitQvalEval(tail_2, 0n, slot1, qenv, acc, cons([sym("list-c"), el0, tail(revs), toff, slot1], k0));
    }
  }
}

/** Emit pre-normalized numeric IR materializing a pre-interned quoted datum into GPR `dst` (0=rax, 6=rsi, 7=rdi). */
export function xaInitEmitQvalDst(qv: unknown, dst: unknown, slot: unknown, qenv: unknown, acc: unknown): unknown {
  return xaInitEmitQvalEval(qv, dst, slot, qenv, acc, null);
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

/** Build a vector of parallel worker tasks from partitioned chunks and three shared context args. */
export function xaInitMkQtasks(chunks: unknown, slot: unknown, o2p: unknown, qenv: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaInitMkQtasks(tail(chunks), slot, o2p, qenv, cons([head(chunks), slot, o2p, qenv], acc));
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

/** Continuation dispatcher for `xa-init-build-qval-eval` keeping nested quoted datums in O(1) compiler stack. */
export function xaInitBuildQvalCont(ctx: unknown, mod: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return cons(ctx, mod);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const tag = head(fr);
    if (al_eq(tag, sym("qmap"))) {
      const ctx1 = xaCtxRestoreSlot(nth(1n, fr), ctx);
      const m1 = xaEmit(mod, movRr(7n, 0n), call("rt_b_map_from_pairs"));
      return xaInitBuildQvalCont(ctx1, m1, rem);
    } else if (al_eq(tag, sym("qvec-s"))) {
      const savedOut = nth(1n, fr);
      const savedEl = nth(2n, fr);
      const rest = nth(3n, fr);
      const sl = nth(4n, fr);
      const n = nth(5n, fr);
      const topsl = nth(6n, fr);
      const ctx1 = xaCtxRestoreSlot(savedEl, ctx);
      const m1 = xaEmit(mod, movMr(5n, xaSlotOff(sl), 0n));
      if ((rest === null)) {
        return xaInitBuildQvalCont(xaCtxRestoreSlot(savedOut, ctx1), xaEmit(xaEmit(m1, movRi(7n, n)), leaRm(6n, 5n, xaSlotOff(topsl)), call("rt_b_vec")), rem);
      } else {
        return xaInitBuildQvalEval(head(rest), ctx1, m1, cons([sym("qvec-s"), savedOut, savedEl, tail(rest), (sl - 1n), n, topsl], rem));
      }
    } else if (al_eq(tag, sym("qvec-h"))) {
      const savedOut = nth(1n, fr);
      const savedEl = nth(2n, fr);
      const rest = nth(3n, fr);
      const i = nth(4n, fr);
      const voff = nth(5n, fr);
      const ctx1 = xaCtxRestoreSlot(savedEl, ctx);
      const m1 = xaEmit(
        mod,
        movRr(6n, 0n),
        movRm(7n, 5n, voff),
        addRi(7n, al_wrap((11n + al_wrap((8n * i))))),
        call("rt_rem_slot")
      );
      if ((rest === null)) {
        return xaInitBuildQvalCont(xaCtxRestoreSlot(savedOut, ctx1), xaEmit(m1, movRm(0n, 5n, voff)), rem);
      } else {
        return xaInitBuildQvalEval(head(rest), ctx1, m1, cons([sym("qvec-h"), savedOut, savedEl, tail(rest), al_wrap((i + 1n)), voff], rem));
      }
    } else if (al_eq(tag, sym("qlist-t"))) {
      const savedOut = nth(1n, fr);
      const savedEl = nth(2n, fr);
      const stail = nth(3n, fr);
      const revs = nth(4n, fr);
      const ctx1 = xaCtxRestoreSlot(savedEl, ctx);
      const m1 = xaEmit(mod, movMr(5n, xaSlotOff(stail), 0n));
      if ((revs === null)) {
        return xaInitBuildQvalCont(xaCtxRestoreSlot(savedOut, ctx1), m1, rem);
      } else {
        return xaInitBuildQvalEval(head(revs), ctx1, m1, cons([sym("qlist-c"), savedOut, savedEl, stail, tail(revs)], rem));
      }
    } else {
      const savedOut = nth(1n, fr);
      const savedEl = nth(2n, fr);
      const stail = nth(3n, fr);
      const rest = nth(4n, fr);
      const ctx1 = xaCtxRestoreSlot(savedEl, ctx);
      const m1 = xaEmit(mod, movRr(7n, 0n), movRm(6n, 5n, xaSlotOff(stail)), call("rt_b_cons"));
      if ((rest === null)) {
        return xaInitBuildQvalCont(xaCtxRestoreSlot(savedOut, ctx1), m1, rem);
      } else {
        const m2 = xaEmit(m1, movMr(5n, xaSlotOff(stail), 0n));
        return xaInitBuildQvalEval(head(rest), ctx1, m2, cons([sym("qlist-c"), savedOut, savedEl, stail, tail(rest)], rem));
      }
    }
  }
}

/** Explicit-stack startup code emitter materializing any quoted datum (atoms, f64, vectors, maps, and lists) into rax. */
export function xaInitBuildQvalEval(qv: unknown, ctx: unknown, mod: unknown, kstk: unknown): unknown {
  if ((qv === null)) {
    return xaInitBuildQvalCont(ctx, xaEmit(mod, movRi(0n, 7n)), kstk);
  } else if (numberp(qv)) {
    return xaInitBuildQvalCont(ctx, xaCgInt(qv, mod), kstk);
  } else if (stringp(qv)) {
    return xaInitBuildQvalCont(ctx, xaCgStr(qv, mod), kstk);
  } else if (symbolp(qv)) {
    return xaInitBuildQvalCont(ctx, xaCgSymLit(al_str(qv), mod), kstk);
  } else if (f64p(qv)) {
    return xaInitBuildQvalCont(ctx, xaEmit(mod, movRi(0n, xaBeA64F64ToBits(qv)), movqXr(0n, 0n), call("rt_f64_box")), kstk);
  } else if ((pairp(qv) === null)) {
    throw new Error(("Unsupported quoted literal value: " + formatSexp(qv)));
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_vec_lit"))) {
    const elems = tail(qv);
    if ((xaChkPlen(elems, 0n) < 0n)) {
      throw new Error("Malformed vector literal: improper argument list");
    } else {
      const n = xaListLen(elems);
      if (al_equal(n, 0n)) {
        return xaInitBuildQvalCont(ctx, xaEmit(mod, movRi(7n, 0n), movRi(6n, 0n), call("rt_b_vec")), kstk);
      } else if ((!(al_truthy(xaInitQvecStagedP(xaFnctxXfcslot(ctx), n))))) {
        const savedOut = xaFnctxXfcslot(ctx);
        const sp = xaCtxAllocSlot(ctx);
        const voff = xaSlotOff(head(sp));
        const ctx1 = tail(sp);
        const savedEl = xaFnctxXfcslot(ctx1);
        const m1 = xaEmit(mod, movRi(7n, n), call("rt_w2p_alloc_vec_nil"), movMr(5n, voff, 0n));
        return xaInitBuildQvalEval(head(elems), ctx1, m1, cons([sym("qvec-h"), savedOut, savedEl, tail(elems), 0n, voff], kstk));
      } else {
        const savedOut = xaFnctxXfcslot(ctx);
        const sp = xaCtxAllocSlots(n, ctx);
        const base = head(sp);
        const ctx1 = tail(sp);
        const savedEl = xaFnctxXfcslot(ctx1);
        const topsl = ((base + n) - 1n);
        return xaInitBuildQvalEval(head(elems), ctx1, mod, cons([sym("qvec-s"), savedOut, savedEl, tail(elems), topsl, n, topsl], kstk));
      }
    }
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_map_lit"))) {
    return xaInitBuildQvalEval(tail(qv), ctx, mod, cons([sym("qmap"), xaFnctxXfcslot(ctx)], kstk));
  } else {
    const sp = xaBeA64QListSplit(qv, null);
    const revs = head(sp);
    const tail_2 = tail(sp);
    const savedOut = xaFnctxXfcslot(ctx);
    const slp = xaCtxAllocSlot(ctx);
    const stail = head(slp);
    const ctx1 = tail(slp);
    const savedEl = xaFnctxXfcslot(ctx1);
    return xaInitBuildQvalEval(tail_2, ctx1, mod, cons([sym("qlist-t"), savedOut, savedEl, stail, revs], kstk));
  }
}

/**
 * Emit startup initialization code materializing an arbitrary quoted datum (atoms, f64, vectors, maps, and lists) into rax.
 * An f64 is boxed directly from its exact IEEE-754 bits via `rt_f64_box` (avoids pulling the decimal parser/BigInt stack).
 */
export function xaInitBuildQval(qv: unknown, ctx: unknown, mod: unknown): unknown {
  return xaInitBuildQvalEval(qv, ctx, mod, null);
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

/** Emit packed NUL-terminated C-string name buffers (`xsymn_*`) with optional 1-byte length prefix before each label. */
// local
function xaEmitDataSymstrsLoop(symord: unknown, mod: unknown, pfxP: unknown, acc: unknown): unknown {
  if ((symord === null)) {
    return xaAsm(acc, align8());
  } else {
    const ent = head(symord);
    const sid = head(ent);
    const nm = tail(ent);
    const nlbl = xaObjSym("xsymn_", sid, mod);
    const __th_1 = (al_truthy(pfxP) ? xaAsm(acc, ascii(bytesByte(al_len(nm)))) : acc);
    const __th_2 = xaRtDataPackedCstr(nlbl, nm, __th_1);
    return xaEmitDataSymstrsLoop(tail(symord), mod, pfxP, __th_2);
  }
}

/**
 * Emit packed NUL-terminated C-string name buffers (`xsymn_*`) passed to `rt_intern_buf` at startup, ending 8B-aligned.
 * When `xa-init-syms-loop-p` holds, prefixes each `xsymn_*` label with its 1-byte length for zero-strlen O(1) interning.
 */
export function xaEmitDataSymstrs(symord: unknown, mod: unknown, acc: unknown): unknown {
  if ((symord === null)) {
    return acc;
  } else {
    return xaEmitDataSymstrsLoop(symord, mod, xaInitSymsLoopP(symord), acc);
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

/** Emit packed NUL-terminated function name C-strings (`xen_*`) for `names` without per-string 8B padding. */
// local
function xaEmitDataFnnamesPacked(names: unknown, mod: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return xaAsm(acc, align8());
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const elbl = xaObjSym("xen_", head(frec), mod);
    return xaEmitDataFnnamesPacked(tail(names), mod, xaRtDataPackedCstr(elbl, fname, acc));
  }
}

/** Emit 8-byte-aligned static closure objects (`xclo_*`) for `names` when exported in `exp-m` or referenced in `live-m`. */
// local
function xaEmitDataFnbclosSel(names: unknown, mod: unknown, expM: unknown, liveM: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const arity = nth(1n, frec);
    const flbl = xaFnLblOf(fid, fname, mod);
    const clbl = xaCloLblOf(fid, fname, mod);
    const keep = ((liveM === null) ? true : al_or(xaSbHasP(fname, expM), () => xaSbHasP(clbl, liveM)));
    return xaEmitDataFnbclosSel(tail(names), mod, expM, liveM, (al_truthy(keep) ? xaRtDataBclo(clbl, flbl, arity, acc) : acc));
  }
}

/** Emit static top-level function name C-strings (`xen_*`, tightly packed) and selected static closure objects (`xclo_*`). */
// local
function xaEmitDataFnclosSel(names: unknown, mod: unknown, expM: unknown, liveM: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaEmitDataFnbclosSel(names, mod, expM, liveM, xaEmitDataFnnamesPacked(names, mod, acc));
  }
}

/** Emit static top-level function name C-strings (`xen_*`, tightly packed) and static closure objects (`xclo_*`). */
export function xaEmitDataFnclos(names: unknown, mod: unknown, acc: unknown): unknown {
  return xaEmitDataFnclosSel(names, mod, null, null, acc);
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
      ? xaFilterExportNames(xaCmodXcmfunord(mod), xaAirLRccNameSet(exps, null), null)
      : xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), null)
  );
  const tgx = xaTgxMarked(mod);
  if ((tgx === null)) {
    return names;
  } else {
    return xaTgxDropNames(names, xaStrListToAvl(tgx, null), null);
  }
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
    if (((xaModLastSlash(nm, 0n, -1n) >= 0n) && al_truthy(xaUqFnHasUparamP(nm, utbl)))) {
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

/** Emit the 24-byte exports terminator carrying the compact 16B `BTBL2` sentinel (`1112817987`) in its second qword. */
// local
function xaEmitExportsBtbl2TermOnto(acc: unknown): unknown {
  return xaAsm(acc, quadData(0n), quadData(1112817987n), quadData(0n));
}

/** Emit compact 16-byte `(name-ptr, fn-start)` `BTBL2` entries for every function in `names` (no `xclo_*` needed). */
// local
function xaEmitDataBtbl2Body(names: unknown, mod: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const flbl = xaFnLblOf(fid, fname, mod);
    const elbl = xaObjSym("xen_", fid, mod);
    return xaAsm(acc, quadLabel(elbl), quadLabel(flbl), xaEmitDataBtbl2Body(tail(names), mod));
  }
}

/**
 * Emit compact 16-byte `BTBL2` entries for lifted lambdas in forward `xcmdata` (reading `flbl` directly from each
 * `(label clbl) (quad-data 10272) (quad-label flbl)` record), optionally filtered by `xen-set`.
 */
// local
function xaEmitDataLamBtbl2Fwd(xs: unknown, mod: unknown, xenSet: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const it = head(xs);
    const r1 = tail(xs);
    if ((pairp(it) && al_equal(head(it), 0n) && pairp(tail(it)) && stringp(nth(1n, it)))) {
      const clbl = nth(1n, it);
      if (al_equal(clbl, "xa_bt_top_bar_mark")) {
        return xaAsm(acc, quadData(1n), quadLabel("xa_bt_top_bar"), xaEmitDataLamBtbl2Fwd(r1, mod, xenSet));
      } else {
        const fid = xaParseLamBtblFid(clbl, xaCmodXcmobjpfx(mod));
        if (((!(fid === null)) &&
          pairp(r1) &&
          pairp(tail(r1)) &&
          pairp(head(r1)) &&
          al_equal(head(head(r1)), 46n) &&
          al_equal(nth(1n, head(r1)), 10272n) &&
          pairp(head(tail(r1))) &&
          al_equal(head(head(tail(r1))), 47n) &&
          stringp(nth(1n, head(tail(r1)))))) {
          const elbl = xaObjSym("xen_", fid, mod);
          const flbl = nth(1n, head(tail(r1)));
          if (((!(xenSet === null)) && (!(al_truthy(xaSbHasP(elbl, xenSet)))))) {
            return xaEmitDataLamBtbl2Fwd(r1, mod, xenSet, acc);
          } else {
            return xaAsm(acc, quadLabel(elbl), quadLabel(flbl), xaEmitDataLamBtbl2Fwd(r1, mod, xenSet));
          }
        } else {
          return xaEmitDataLamBtbl2Fwd(r1, mod, xenSet, acc);
        }
      }
    } else {
      return xaEmitDataLamBtbl2Fwd(r1, mod, xenSet, acc);
    }
  }
}

/** Emit the 16-byte zero terminator closing a compact `BTBL2` table. */
// local
function xaEmitBtbl2EndOnto(acc: unknown): unknown {
  return xaAsm(acc, quadData(0n), quadData(0n));
}

/** Build string-set map from list of names `xs`. */
// local
function xaStrListToSb(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xaStrListToSb(tail(xs), xaSbPut(head(xs), true, m));
  }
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
          return xaAirPoolRawDataLoop(rest, mapPut(table, key, cons(cons(words, nm), bucket)), aliases, xaX64CompactTcPrefix(body, rest, acc1));
        } else {
          return xaAirPoolRawDataLoop(rest, table, mapPut(aliases, canon, cons(lab, (aliases.get(canon) ?? null))), cons(f, acc));
        }
      } else {
        return xaAirPoolRawDataLoop(rest, table, aliases, xaX64CompactTcPrefix(body, rest, acc1));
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

/**
 * Assemble user data, optionally pooling native constants and appending the native backtrace extension.
 * Build user `.data` with optional constant pooling, compact `BTBL2`, and `live-m` filtering of unreferenced `def-` closures.
 */
export function xaBuildUserDataOptsLive(mod: unknown, poolP: unknown, btblP: unknown, liveM: unknown): unknown {
  const rbigs = reverse(xaCmodXcmbigord(mod));
  const rsyms = reverse(xaCmodXcmsymord(mod));
  const exps = xaHostExportNamesFor(mod);
  const expM = ((liveM === null) ? null : xaStrListToSb(exps, new Map()));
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
  const d9 = xaEmitDataFnclosSel(xaCmodXcmfunord(mod), mod, expM, liveM, d8b);
  const d10 = xaAsm(d9, label("xa_exports_table"));
  const d11 = xaEmitDataExportsBody(exps, mod, d10);
  const d12 = (al_truthy(btblP) ? xaEmitDataBtbl(mod, d11) : xaEmitExportsTermOnto(d11));
  const __th_1 = d12;
  const __th_2 = xaEmitDataProfTable(mod, __th_1);
  return reverse(__th_2);
}

/** Build user `.data` with optional constant pooling and `BTBL2` backtrace table (retains all closures for JIT/legacy). */
export function xaBuildUserDataOpts(mod: unknown, poolP: unknown, btblP: unknown): unknown {
  return xaBuildUserDataOptsLive(mod, poolP, btblP, null);
}

/** Append compact 16-byte `BTBL2` metadata (`1112817987`) symbolizing native return addresses without requiring `xclo_*`. */
export function xaEmitDataBtbl(mod: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaEmitExportsBtbl2TermOnto(__th_1);
  const __th_3 = xaEmitDataBtbl2Body(xaCmodXcmfunord(mod), mod, __th_2);
  const __th_4 = xaEmitDataLamBtbl2Fwd(reverse(xaCmodXcmdata(mod)), mod, null, __th_3);
  return xaEmitBtbl2EndOnto(__th_4);
}

/** Preserve the original data layout for JIT and other emitters not using the portable AOT constant pool. */
export function xaBuildUserData(mod: unknown): unknown {
  return xaBuildUserDataOpts(mod, null, true);
}

/** Emit live packed `xen_*` C-strings for labels present in `live-m`. */
// local
function xaEmitDataFnnamesLive(names: unknown, mod: unknown, liveM: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return xaAsm(acc, align8());
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const elbl = xaObjSym("xen_", head(frec), mod);
    return xaEmitDataFnnamesLive(tail(names), mod, liveM, (al_truthy(xaSbHasP(elbl, liveM)) ? xaRtDataPackedCstr(elbl, fname, acc) : acc));
  }
}

/** Emit live `xclo_*` closure objects for labels present in `live-m`. */
// local
function xaEmitDataFnbclosLive(names: unknown, mod: unknown, liveM: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const arity = nth(1n, frec);
    const flbl = xaFnLblOf(fid, fname, mod);
    const clbl = xaCloLblOf(fid, fname, mod);
    return xaEmitDataFnbclosLive(tail(names), mod, liveM, (al_truthy(xaSbHasP(clbl, liveM)) ? xaRtDataBclo(clbl, flbl, arity, acc) : acc));
  }
}

/** Emit static function name C-strings (`xen_*`, packed) and closures (`xclo_*`) only for labels present in `live-m`. */
// local
function xaEmitDataFnclosLive(names: unknown, mod: unknown, liveM: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaEmitDataFnbclosLive(names, mod, liveM, xaEmitDataFnnamesLive(names, mod, liveM, acc));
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
    const expM = xaStrListToSb(keptExps, new Map());
    const d9 = xaEmitDataFnclosSel(keptOrd, mod2, expM, liveM, d8b);
    const d10 = xaAsm(d9, label("xa_exports_table"));
    const d11 = xaEmitDataExportsBody(keptExps, mod2, d10);
    const d12 = (() => {
      const __th_1 = d11;
      const __th_2 = xaEmitExportsBtbl2TermOnto(__th_1);
      const __th_3 = xaEmitDataBtbl2Body(keptOrd, mod2, __th_2);
      const __th_4 = xaEmitDataLamBtbl2Fwd(reverse(xdat), mod2, xenSet, __th_3);
      return xaEmitBtbl2EndOnto(__th_4);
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

/** Push every element of proper/improper list `xs` individually onto work stack `stk` (never pushing list spines as calls). */
// local
function xaAirM4bPushAll(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaAirM4bPushAll(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/** Push clause body expressions of a `case` form onto `stk`, skipping constant datum key lists `(car c)`. */
// local
function xaAirM4bPushCaseBodies(cls: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const c = head(cls);
    return xaAirM4bPushCaseBodies(tail(cls), ((pairp(c) && pairp(tail(c))) ? xaAirM4bPushAll(tail(c), stk) : stk));
  }
}

/**
 * True when S-expression stack `stk` contains a non-quoted call `(values ...)` or `(ffi-f64-dot-norm-ptr ...)`.
 * Skips `(quote ...)` data and `(case expr ((keys...) body...) ...)` constant datum key lists.
 */
// local
function xaAirM4bSexpHasMvProdP(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (pairp(x)) {
      const hd = head(x);
      const tl = tail(x);
      if (al_eq(hd, sym("quote"))) {
        return xaAirM4bSexpHasMvProdP(rem);
      } else if (al_eq(hd, sym("case"))) {
        return xaAirM4bSexpHasMvProdP((pairp(tl) ? cons(head(tl), xaAirM4bPushCaseBodies(tail(tl), rem)) : rem));
      } else if ((al_eq(hd, sym("values")) || al_eq(hd, sym("ffi-f64-dot-norm-ptr")))) {
        return true;
      } else {
        return xaAirM4bSexpHasMvProdP(cons(hd, xaAirM4bPushAll(tl, rem)));
      }
    } else {
      return xaAirM4bSexpHasMvProdP(rem);
    }
  }
}

/** Collect every scanned def `(fname params retcnt caps body ...)` whose `retcnt > 1` or `body` contains `values`/`ffi-f64-dot-norm-ptr`. */
// local
function xaAirM4bCollectMvDefs(defs: unknown, m: unknown): unknown {
  if ((defs === null)) {
    return m;
  } else {
    const d = head(defs);
    const nm = al_str(nth(0n, d));
    const rc = nth(2n, d);
    const body = nth(4n, d);
    return xaAirM4bCollectMvDefs(tail(defs), (
      ((numberp(rc) && (rc > 1n)) || al_truthy(xaAirM4bSexpHasMvProdP(xaAirM4bPushAll(body, null))))
        ? mapPut(m, nm, true)
        : m
    ));
  }
}

/** True when S-expression stack `stk` calls any symbol whose string name is in `mv-m`. */
// local
function xaAirM4bSexpCallsMvmP(stk: unknown, mvM: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (pairp(x)) {
      const hd = head(x);
      const tl = tail(x);
      if (al_eq(hd, sym("quote"))) {
        return xaAirM4bSexpCallsMvmP(rem, mvM);
      } else if (al_eq(hd, sym("case"))) {
        return xaAirM4bSexpCallsMvmP((pairp(tl) ? cons(head(tl), xaAirM4bPushCaseBodies(tail(tl), rem)) : rem), mvM);
      } else if ((symbolp(hd) && mvM.has(al_str(hd)))) {
        return true;
      } else {
        return xaAirM4bSexpCallsMvmP(cons(hd, xaAirM4bPushAll(tl, rem)), mvM);
      }
    } else {
      return xaAirM4bSexpCallsMvmP(rem, mvM);
    }
  }
}

/** Push every initializer expression from a `let`/`let*`/`letrec` binding list `bs` individually onto `stk`. */
// local
function xaAirM4bPushLetInits(bs: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    return stk;
  } else {
    const b = head(bs);
    return xaAirM4bPushLetInits(tail(bs), ((pairp(b) && pairp(tail(b))) ? xaAirM4bPushAll(tail(b), stk) : stk));
  }
}

/**
 * Push every clause test and body expression of a `cond` form individually onto `stk` (so `(cond (mv-prod) ...)`
 * never misreads a bare symbol clause test as a call head).
 */
// local
function xaAirM4bPushCondExprs(cls: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else {
    const c = head(cls);
    return xaAirM4bPushCondExprs(tail(cls), (pairp(c) ? xaAirM4bPushAll(c, stk) : cons(c, stk)));
  }
}

/**
 * True when any symbol in `m0` escapes in non-call-head position OR any `(lambda ...)` contains an MV producer.
 * Failing closed when an MV producer can escape as a closure guarantees no `funcall`/`apply` can invoke an MV producer.
 */
// local
function xaAirM4bSexpMvEscP(stk: unknown, m0: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (m0.has(al_str(x))) {
        return true;
      } else {
        return xaAirM4bSexpMvEscP(rem, m0);
      }
    } else if (pairp(x)) {
      const hd = head(x);
      const tl = tail(x);
      if (al_eq(hd, sym("quote"))) {
        return xaAirM4bSexpMvEscP(rem, m0);
      } else if (al_eq(hd, sym("cond"))) {
        return xaAirM4bSexpMvEscP(xaAirM4bPushCondExprs(tl, rem), m0);
      } else if ((al_eq(hd, sym("case")) || al_eq(hd, sym("match")))) {
        return xaAirM4bSexpMvEscP((pairp(tl) ? cons(head(tl), xaAirM4bPushCaseBodies(tail(tl), rem)) : rem), m0);
      } else if (al_eq(hd, sym("lambda"))) {
        const lb = (pairp(tl) ? tail(tl) : null);
        if (al_truthy(xaAirM4bSexpHasMvProdP(xaAirM4bPushAll(lb, null)))) {
          return true;
        } else {
          return xaAirM4bSexpMvEscP(xaAirM4bPushAll(lb, rem), m0);
        }
      } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("letrec")))) {
        const s1 = (pairp(tl) ? xaAirM4bPushAll(tail(tl), rem) : rem);
        const bs = (pairp(tl) ? head(tl) : null);
        return xaAirM4bSexpMvEscP(xaAirM4bPushLetInits(bs, s1), m0);
      } else if ((al_eq(hd, sym("bind")) ||
        al_eq(hd, sym("mv-let")) ||
        al_eq(hd, sym("mv-bind")) ||
        al_eq(hd, sym("multiple-value-bind")))) {
        return xaAirM4bSexpMvEscP(((pairp(tl) && pairp(tail(tl))) ? xaAirM4bPushAll(tail(tl), rem) : rem), m0);
      } else if (symbolp(hd)) {
        return xaAirM4bSexpMvEscP(xaAirM4bPushAll(tl, rem), m0);
      } else {
        return xaAirM4bSexpMvEscP(cons(hd, xaAirM4bPushAll(tl, rem)), m0);
      }
    } else {
      return xaAirM4bSexpMvEscP(rem, m0);
    }
  }
}

/** True when any def in `defs` escapes an MV producer from `m0` as a value or contains a multi-value `lambda`. */
// local
function xaAirM4bDefsMvEscP(defs: unknown, m0: unknown): boolean {
  if ((defs === null)) {
    return null;
  } else if (al_truthy(xaAirM4bSexpMvEscP(xaAirM4bPushAll(nth(4n, head(defs)), null), m0))) {
    return true;
  } else {
    return xaAirM4bDefsMvEscP(tail(defs), m0);
  }
}

/** Return the last element of a non-empty list `xs`. */
// local
function xaAirM4bLastExpr(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return head(xs);
  } else {
    return xaAirM4bLastExpr(tail(xs));
  }
}

/** Push tail expressions of `cond`/`case`/`match` clause list `cls` onto `stk` (`cond-p`: 1-elem `(test)` is tail). */
// local
function xaAirM4bPushClauseTails(cls: unknown, condP: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const c = head(cls);
    return xaAirM4bPushClauseTails(tail(cls), condP, ((!pairp(c)) ? stk : (pairp(tail(c)) ? cons(xaAirM4bLastExpr(tail(c)), stk) : (al_truthy(condP) ? cons(head(c), stk) : stk))));
  }
}

/**
 * Collect every direct callee symbol reachable in tail position of expressions on `stk` into `m`.
 * Any indirect/closure tailcall (`funcall`/`apply`/`lambda`/non-symbol) sets `'__indirect__` so BFS fails closed.
 */
// local
function xaAirM4bTailCallees(stk: unknown, m: unknown): unknown {
  if ((stk === null)) {
    return m;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaAirM4bTailCallees(rem, m);
    } else {
      const hd = head(x);
      const tl = tail(x);
      if (al_eq(hd, sym("quote"))) {
        return xaAirM4bTailCallees(rem, m);
      } else if (al_eq(hd, sym("if"))) {
        const s1 = ((pairp(tl) && pairp(tail(tl))) ? cons(nth(1n, tl), rem) : rem);
        const s2 = ((pairp(tl) && pairp(tail(tl)) && pairp(tail(tail(tl)))) ? cons(nth(2n, tl), s1) : s1);
        return xaAirM4bTailCallees(s2, m);
      } else if ((al_eq(hd, sym("progn")) ||
        al_eq(hd, sym("begin")) ||
        al_eq(hd, sym("with-arena")) ||
        al_eq(hd, sym("catch-return")) ||
        al_eq(hd, sym("and")) ||
        al_eq(hd, sym("or")))) {
        return xaAirM4bTailCallees((pairp(tl) ? cons(xaAirM4bLastExpr(tl), rem) : rem), m);
      } else if ((al_eq(hd, sym("let")) ||
        al_eq(hd, sym("let*")) ||
        al_eq(hd, sym("letrec")) ||
        al_eq(hd, sym("when")) ||
        al_eq(hd, sym("unless")) ||
        al_eq(hd, sym("with-caps")))) {
        return xaAirM4bTailCallees(((pairp(tl) && pairp(tail(tl))) ? cons(xaAirM4bLastExpr(tail(tl)), rem) : rem), m);
      } else if ((al_eq(hd, sym("bind")) ||
        al_eq(hd, sym("mv-let")) ||
        al_eq(hd, sym("mv-bind")) ||
        al_eq(hd, sym("multiple-value-bind")))) {
        return xaAirM4bTailCallees((
          (pairp(tl) && pairp(tail(tl)) && pairp(tail(tail(tl))))
            ? cons(xaAirM4bLastExpr(tail(tail(tl))), rem)
            : rem
        ), m);
      } else if (al_eq(hd, sym("cond"))) {
        return xaAirM4bTailCallees(xaAirM4bPushClauseTails(tl, true, rem), m);
      } else if ((al_eq(hd, sym("case")) || al_eq(hd, sym("match")))) {
        return xaAirM4bTailCallees((pairp(tl) ? xaAirM4bPushClauseTails(tail(tl), null, rem) : rem), m);
      } else if (al_eq(hd, sym("values"))) {
        return xaAirM4bTailCallees(rem, m);
      } else if ((al_eq(hd, sym("funcall")) || al_eq(hd, sym("apply")) || al_eq(hd, sym("lambda")))) {
        return xaAirM4bTailCallees(rem, mapPut(m, sym("__indirect__"), true));
      } else if (symbolp(hd)) {
        return xaAirM4bTailCallees(rem, mapPut(m, al_str(hd), true));
      } else {
        return xaAirM4bTailCallees(rem, mapPut(m, sym("__indirect__"), true));
      }
    }
  }
}

/** True when `nm` is a verified non-closure builtin/inline primitive safe in tail position (never an indirect jump). */
// local
function xaAirM4bSafeTailBiP(nm: string, rtM: unknown): boolean {
  const bi = xaAirLRtBuiltin(nm);
  return al_or(
    (
      pairp(bi)
        ? (() => {
          const rtn = nth(2n, bi);
          return al_or(xaBeX64PeepRtSvP(rtn), () => al_bool(rtM.has(rtn)));
        })()
        : null
    ),
    () => (
      al_equal(nm, "cons") ||
      (
        al_equal(nm, "car") ||
        (
          al_equal(nm, "cdr") ||
          (
            al_equal(nm, "list") ||
            (
              al_equal(nm, "vec") ||
              (
                al_equal(nm, "null") ||
                (
                  al_equal(nm, "not") ||
                  (
                    al_equal(nm, "eq") ||
                    (
                      al_equal(nm, "equal") ||
                      (
                        al_equal(nm, "error") ||
                        (
                          al_equal(nm, "+") ||
                          (
                            al_equal(nm, "-") ||
                            (
                              al_equal(nm, "*") ||
                              (
                                al_equal(nm, "/") ||
                                (
                                  al_equal(nm, "mod") ||
                                  (
                                    al_equal(nm, "=") ||
                                    (
                                      al_equal(nm, "<") ||
                                      (
                                        al_equal(nm, ">") ||
                                        (
                                          al_equal(nm, "<=") ||
                                          (
                                            al_equal(nm, ">=") ||
                                            (
                                              al_equal(nm, "fx+") ||
                                              (
                                                al_equal(nm, "fx-") ||
                                                (
                                                  al_equal(nm, "fx*") ||
                                                  (
                                                    al_equal(nm, "fx/") ||
                                                    (
                                                      al_equal(nm, "fxmod") ||
                                                      (
                                                        al_equal(nm, "fx=") ||
                                                        (
                                                          al_equal(nm, "fx<") ||
                                                          (
                                                            al_equal(nm, "fx>") ||
                                                            (
                                                              al_equal(nm, "fx<=") ||
                                                              (
                                                                al_equal(nm, "fx>=") ||
                                                                (
                                                                  al_equal(nm, "f64") ||
                                                                  (
                                                                    al_equal(nm, "f64+") ||
                                                                    (
                                                                      al_equal(nm, "f64-") ||
                                                                      (
                                                                        al_equal(nm, "f64*") ||
                                                                        (
                                                                          al_equal(nm, "f64/") ||
                                                                          (
                                                                            al_equal(nm, "f64=") ||
                                                                            (
                                                                              al_equal(nm, "f64<") ||
                                                                              (
                                                                                al_equal(nm, "f64>") ||
                                                                                (
                                                                                  al_equal(nm, "f64<=") ||
                                                                                  (
                                                                                    al_equal(nm, "f64>=") ||
                                                                                    (
                                                                                      al_equal(nm, "f64p") ||
                                                                                      (
                                                                                        al_equal(nm, "pairp") ||
                                                                                        (
                                                                                          al_equal(nm, "symbolp") ||
                                                                                          (
                                                                                            al_equal(nm, "stringp") ||
                                                                                            (
                                                                                              al_equal(nm, "numberp") ||
                                                                                              (
                                                                                                al_equal(nm, "vecp") ||
                                                                                                (
                                                                                                  al_equal(nm, "int") ||
                                                                                                  (
                                                                                                    al_equal(nm, "str") ||
                                                                                                    (
                                                                                                      al_equal(nm, "sym") ||
                                                                                                      (
                                                                                                        al_equal(nm, "sub") ||
                                                                                                        (
                                                                                                          al_equal(nm, "cat") ||
                                                                                                          (
                                                                                                            al_equal(nm, "len") ||
                                                                                                            (
                                                                                                              al_equal(nm, "at") ||
                                                                                                              (
                                                                                                                al_equal(nm, "put") ||
                                                                                                                (
                                                                                                                  al_equal(nm, "get") ||
                                                                                                                  (
                                                                                                                    al_equal(nm, "has") ||
                                                                                                                    (
                                                                                                                      al_equal(nm, "nth") ||
                                                                                                                      (
                                                                                                                        al_equal(nm, "reverse") ||
                                                                                                                        (
                                                                                                                          al_equal(nm, "string-join") ||
                                                                                                                          (
                                                                                                                            al_equal(nm, "string-append") ||
                                                                                                                            (
                                                                                                                              al_equal(nm, "string-ref") ||
                                                                                                                              (
                                                                                                                                al_equal(nm, "char-code-at") ||
                                                                                                                                (
                                                                                                                                  al_equal(nm, "vec-ref") ||
                                                                                                                                  (
                                                                                                                                    al_equal(nm, "vec-len") ||
                                                                                                                                    (
                                                                                                                                      al_equal(nm, "vec-set") ||
                                                                                                                                      (
                                                                                                                                        al_equal(nm, "i64-vec-ref") ||
                                                                                                                                        (
                                                                                                                                          al_equal(nm, "i32-vec-ref") ||
                                                                                                                                          (al_equal(nm, "u8-vec-ref") || (al_equal(nm, "f64-vec-ref") || al_equal(nm, "f32-vec-ref")))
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

/** Extract a bound variable name string from a parameter/binding entry (`sym` or `(sym type ...)`), else `nil`. */
// local
function xaAirM4bBvarName(b: unknown): unknown {
  if (stringp(b)) {
    return b;
  } else if (symbolp(b)) {
    return al_str(b);
  } else if ((pairp(b) && stringp(head(b)))) {
    return head(b);
  } else if ((pairp(b) && symbolp(head(b)))) {
    return al_str(head(b));
  } else {
    return null;
  }
}

/** Add every variable name in parameter/binding list `xs` into `m`. */
// local
function xaAirM4bAddBvars(xs: unknown, m: unknown): unknown {
  if ((!pairp(xs))) {
    return m;
  } else {
    const vn = xaAirM4bBvarName(head(xs));
    return xaAirM4bAddBvars(tail(xs), ((vn === null) ? m : mapPut(m, vn, true)));
  }
}

/** Conservatively collect every lexically bound variable name across `stk` into `m` so shadowed tail calls fail closed. */
// local
function xaAirM4bCollectBvars(stk: unknown, m: unknown): unknown {
  if ((stk === null)) {
    return m;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaAirM4bCollectBvars(rem, m);
    } else {
      const hd = head(x);
      const tl = tail(x);
      if (al_eq(hd, sym("quote"))) {
        return xaAirM4bCollectBvars(rem, m);
      } else if ((al_eq(hd, sym("let")) ||
        al_eq(hd, sym("let*")) ||
        al_eq(hd, sym("letrec")) ||
        al_eq(hd, sym("bind")) ||
        al_eq(hd, sym("mv-let")) ||
        al_eq(hd, sym("mv-bind")) ||
        al_eq(hd, sym("multiple-value-bind")) ||
        al_eq(hd, sym("lambda")))) {
        const m1 = (pairp(tl) ? xaAirM4bAddBvars(head(tl), m) : m);
        return xaAirM4bCollectBvars(xaAirM4bPushAll(tl, rem), m1);
      } else {
        return xaAirM4bCollectBvars(cons(hd, xaAirM4bPushAll(tl, rem)), m);
      }
    }
  }
}

/** True when every symbol in `ks` is unshadowed by `bvars` and is a known module def in `bmap` or verified builtin. */
// local
function xaAirM4bTcsKnownP(ks: unknown, bmap: unknown, rtM: unknown, bvars: unknown): boolean {
  if ((ks === null)) {
    return true;
  } else if (bvars.has(head(ks))) {
    return null;
  } else if ((bmap.has(head(ks)) || al_truthy(xaAirM4bSafeTailBiP(head(ks), rtM)))) {
    return xaAirM4bTcsKnownP(tail(ks), bmap, rtM, bvars);
  } else {
    return null;
  }
}

/** Build `(name -> (params . body))` lookup map for scanned def list `defs`. */
// local
function xaAirM4bDefBodyMap(defs: unknown, m: unknown): unknown {
  if ((defs === null)) {
    return m;
  } else {
    const d = head(defs);
    return xaAirM4bDefBodyMap(tail(defs), mapPut(m, al_str(nth(0n, d)), cons(nth(1n, d), nth(4n, d))));
  }
}

/** Add every def in `defs` that calls any function in `mv-prod` into `acc` (seed for forward tailcall closure). */
// local
function xaAirM4bSeedMvCallers(defs: unknown, mvProd: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const nm = al_str(nth(0n, d));
    const body = nth(4n, d);
    return xaAirM4bSeedMvCallers(tail(defs), mvProd, (
      (mvProd.has(nm) || al_truthy(xaAirM4bSexpCallsMvmP(xaAirM4bPushAll(body, null), mvProd)))
        ? mapPut(acc, nm, true)
        : acc
    ));
  }
}

/** Forward-only BFS tailcall closure from worklist `wl` over `bmap`: fails closed (`nil`) on indirect/shadowed/unknown calls. */
// local
function xaAirM4bTailBfs(wl: unknown, bmap: unknown, rtM: unknown, excl: unknown): unknown {
  if ((wl === null)) {
    return excl;
  } else {
    const nm = head(wl);
    const rem = tail(wl);
    const ent = (bmap.get(nm) ?? null);
    if ((ent === null)) {
      return xaAirM4bTailBfs(rem, bmap, rtM, excl);
    } else {
      const body = tail(ent);
      const bvars = xaAirM4bCollectBvars(xaAirM4bPushAll(body, null), xaAirM4bAddBvars(head(ent), new Map()));
      const tcs = xaAirM4bTailCallees((pairp(body) ? [xaAirM4bLastExpr(body)] : null), new Map());
      const ks = mapKeys(tcs);
      if ((tcs.has(sym("__indirect__")) || (!(al_truthy(xaAirM4bTcsKnownP(ks, bmap, rtM, bvars)))))) {
        return null;
      } else {
        const r = xaAirM4bTailBfsAdd(ks, bmap, excl, rem);
        return xaAirM4bTailBfs(tail(r), bmap, rtM, head(r));
      }
    }
  }
}

/** Insert unseen module-def tail-callee names `ks` into `(excl . wl)`. */
// local
function xaAirM4bTailBfsAdd(ks: unknown, bmap: unknown, excl: unknown, wl: unknown): unknown {
  if ((ks === null)) {
    return cons(excl, wl);
  } else {
    const k = head(ks);
    if ((excl.has(k) || (!bmap.has(k)))) {
      return xaAirM4bTailBfsAdd(tail(ks), bmap, excl, wl);
    } else {
      return xaAirM4bTailBfsAdd(tail(ks), bmap, mapPut(excl, k, true), cons(k, wl));
    }
  }
}

/**
 * Build `(excl-m . rt-m)` context for closed-world standalone ELF `"sv-clean-x64"` tagging, failing closed (`nil`)
 * whenever any MV producer escapes as a closure, any `lambda` produces MV, or any MV caller reaches an indirect,
 * lexically shadowed, or unknown tailcall.
 */
export function xaAirM4bBuildMvExclMap(defs: unknown, topDefs: unknown): unknown {
  const m0 = xaAirM4bCollectMvDefs(topDefs, xaAirM4bCollectMvDefs(defs, new Map()));
  const rtM = xaAirIpaSvnmX64RtMap();
  if ((al_len(m0) === 0n)) {
    return cons(m0, rtM);
  } else if ((al_truthy(xaAirM4bDefsMvEscP(defs, m0)) || al_truthy(xaAirM4bDefsMvEscP(topDefs, m0)))) {
    return null;
  } else {
    const m1 = xaAirM4bSeedMvCallers(topDefs, m0, xaAirM4bSeedMvCallers(defs, m0, m0));
    const bmap = xaAirM4bDefBodyMap(topDefs, xaAirM4bDefBodyMap(defs, new Map()));
    const closed = xaAirM4bTailBfs(mapKeys(m1), bmap, rtM, m1);
    if ((closed === null)) {
      return null;
    } else {
      return cons(closed, rtM);
    }
  }
}

