// [Alien pure view (js) | 42 fns, 0 structs | 8 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Print CLI usage and option descriptions for alien-opt. */
/** @caps !io */
function xaoPrintHelp() {
  print("Alien Proof-Carrying E-Graph AST Optimizer");
  print("");
  print("Usage: alien-opt [options]");
  print("  --file <in.aln>                 Input Alien source file to optimize");
  print("  --out <out.aln>                 Output optimized Alien path (default: stdout)");
  print("  --lib-dir <dir>                 Module search root for (import ...) (repeatable)");
  print("  --emit-lean-proof <out.lean>    Emit kernel-checkable Lean 4 optimization certificate");
  print("  --laws <laws.aln>              Optional custom (law ...) / (bidi-law ...) file");
  print("  --iters <N>                     Max e-graph saturation iterations (default: 4)");
  print("  --node-cap <N>                  Max e-nodes per expression (default: 250)");
  print("  --stats                         Print OPT stats line");
  print("  --equiv-orig                    Output will be checked by alien-verify --equiv-orig: defer laws it does not model (literal map get)");
  print("  --list-builtin-laws             List built-in rewrite law names (one per line)");
  print("  --list-builtin-law-definitions  List exact built-in law definitions");
  print("  --self-test                     Run built-in verification & parity test suite");
  print("  --help, -h                      Show this help message");
  return 0n;
}

/** Serialize a compiled built-in law's patterns and guards for --list-builtin-law-definitions. */
function xaoLawDefinition(law) {
  return [
    xaoLawName(law),
    xaoLawBidi(law),
    xaoLawVars(law),
    xaoLawLhs(law),
    xaoLawRhs(law),
    xaoLawFwdPure(law),
    xaoLawBwdPure(law),
    xaoLawFwdReqs(law),
    xaoLawBwdReqs(law)
  ];
}

/** Print each built-in rewrite law's name or full compiled definition. */
/** @caps !io */
function xaoPrintBuiltinLawsLoop(laws, definitions) {
  if ((laws === null)) {
    return 0n;
  } else {
    const law = head(laws);
    print((al_truthy(definitions) ? formatSexp(xaoLawDefinition(law)) : al_str(xaoLawName(law))));
    return xaoPrintBuiltinLawsLoop(tail(laws), definitions);
  }
}

/** Entrypoint for --list-builtin-laws and --list-builtin-law-definitions. */
/** @caps !io */
function xaoListBuiltinLaws(definitions) {
  return xaoPrintBuiltinLawsLoop(xaoBuiltinLaws(), definitions);
}

/** Construct the default CLI options map (iters=4, node-cap=250, lib-dirs=nil). */
/** @returns {XaoOptsMap} */
function xaoDefaultOpts() {
  return mapPut(mapPut(mapPut(new Map(), "iters", 4n), "node-cap", 250n), "lib-dirs", null);
}

/** Consume a required string option value during CLI argument parsing. */
/** @param {string} flag @param {XaoStrList} rest @param {XaoOptsMap} opts @param {string} key @returns {[boolean, unknown]} */
function xaoTakeStr(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag));
  } else {
    return xaoParseArgsLoop(tail(rest), mapPut(opts, key, head(rest)));
  }
}

/** Consume a repeatable --lib-dir option value, preserving CLI order after reversing on use. */
/** @param {string} flag @param {XaoStrList} rest @param {XaoOptsMap} opts @returns {[boolean, unknown]} */
function xaoTakeLibDir(flag, rest, opts) {
  if ((rest === null)) {
    return cons(null, ("missing value for " + flag));
  } else {
    const prev = (opts.get("lib-dirs") ?? null);
    return xaoParseArgsLoop(tail(rest), mapPut(opts, "lib-dirs", cons(head(rest), prev)));
  }
}

/** Consume, parse, and range-check a required non-negative integer option value (0..1000000) during CLI argument parsing. */
/** @param {string} flag @param {XaoStrList} rest @param {XaoOptsMap} opts @param {string} key @returns {[boolean, unknown]} */
function xaoTakeUint(flag, rest, opts, key) {
  if ((rest === null)) {
    return cons(null, ("missing integer value for " + flag));
  } else {
    const val = xaoParseUint(head(rest));
    if (((val === null) || (val > 1000000n))) {
      return cons(null, ("invalid non-negative integer for " + flag + " (expected 0..1000000): " + head(rest)));
    } else {
      return xaoParseArgsLoop(tail(rest), mapPut(opts, key, val));
    }
  }
}

/** Parse alien-opt CLI flags and option arguments into an options map. */
/** @param {XaoStrList} args @param {XaoOptsMap} opts @returns {[boolean, unknown]} */
function xaoParseArgsLoop(args, opts) {
  if ((args === null)) {
    return cons(true, opts);
  } else {
    const a = head(args);
    const rest = tail(args);
    if ((al_equal(a, "--help") || al_equal(a, "-h"))) {
      return xaoParseArgsLoop(rest, mapPut(opts, "help", true));
    } else if (al_equal(a, "--file")) {
      return xaoTakeStr(a, rest, opts, "file");
    } else if (al_equal(a, "--out")) {
      return xaoTakeStr(a, rest, opts, "out");
    } else if (al_equal(a, "--lib-dir")) {
      return xaoTakeLibDir(a, rest, opts);
    } else if (al_equal(a, "--emit-lean-proof")) {
      return xaoTakeStr(a, rest, opts, "emit-lean-proof");
    } else if (al_equal(a, "--laws")) {
      return xaoTakeStr(a, rest, opts, "laws");
    } else if (al_equal(a, "--iters")) {
      return xaoTakeUint(a, rest, opts, "iters");
    } else if (al_equal(a, "--node-cap")) {
      return xaoTakeUint(a, rest, opts, "node-cap");
    } else if (al_equal(a, "--stats")) {
      return xaoParseArgsLoop(rest, mapPut(opts, "stats", true));
    } else if (al_equal(a, "--equiv-orig")) {
      return xaoParseArgsLoop(rest, mapPut(opts, "equiv-orig", true));
    } else if (al_equal(a, "--list-builtin-laws")) {
      return xaoParseArgsLoop(rest, mapPut(opts, "list-builtin-laws", true));
    } else if (al_equal(a, "--list-builtin-law-definitions")) {
      return xaoParseArgsLoop(rest, mapPut(opts, "list-builtin-law-definitions", true));
    } else if (al_equal(a, "--self-test-in")) {
      return xaoTakeStr(a, rest, opts, "self-test-in");
    } else if (al_equal(a, "--self-test")) {
      return xaoParseArgsLoop(rest, mapPut(opts, "self-test", true));
    } else if (al_equal(a, "--")) {
      if ((rest === null)) {
        return cons(true, opts);
      } else {
        return cons(null, ("unexpected argument after --: " + head(rest)));
      }
    } else {
      return cons(null, ("unknown argument: " + a));
    }
  }
}

/** Record a macro name in unqualified, module-qualified, and alias-qualified forms for the macro-call guard. */
/** @param {string} name @param {XaoSymSet} m @returns {XaoSymSet} */
function xaoMgAddMacro(name, mname, alias, m) {
  const m1 = mapPut(m, name, true);
  const m2 = ((mname === null) ? m1 : mapPut(m1, stringToSymbol((mname + "/" + al_str(name))), true));
  if ((alias === null)) {
    return m2;
  } else {
    return mapPut(m2, stringToSymbol((alias + "/" + al_str(name))), true);
  }
}

/** Collect all defmacro names defined directly or inside nested (module ...) forms. */
/** @param {readonly unknown[]} forms @param {XaoSymSet} m @returns {XaoSymSet} */
function xaoMgCollect(forms, mname, alias, m) {
  if ((forms === null)) {
    return m;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("defmacro")) && pairp(tail(f)) && symbolp(head(tail(f))))) {
      return xaoMgCollect(tail(forms), mname, alias, xaoMgAddMacro(head(tail(f)), mname, alias, m));
    } else if ((pairp(f) && al_eq(head(f), sym("module")) && al_truthy(xaoProperListP(f)))) {
      const subm = ((pairp(tail(f)) && symbolp(head(tail(f)))) ? stringDowncase(al_str(head(tail(f)))) : mname);
      const subAl = (((!(mname === null)) && al_equal(subm, mname)) ? alias : null);
      return xaoMgCollect(tail(forms), mname, alias, xaoMgCollect(tail(tail(f)), subm, subAl, m));
    } else {
      return xaoMgCollect(tail(forms), mname, alias, m);
    }
  }
}

/** Collect defmacro names from an in-file `(module <target-mname> ...)` definition under both module and `:as` alias prefixes. */
/** @param {readonly unknown[]} forms @param {string} targetMname @param {XaoSymSet} m @returns {XaoSymSet} */
function xaoMgCollectInFileMod(forms, targetMname, alias, m) {
  if ((forms === null)) {
    return m;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      al_truthy(xaoProperListP(f)) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))))) {
      const subm = stringDowncase(al_str(head(tail(f))));
      const m1 = (
        al_equal(subm, targetMname)
          ? xaoMgCollect(tail(tail(f)), targetMname, alias, m)
          : xaoMgCollectInFileMod(tail(tail(f)), targetMname, alias, m)
      );
      return xaoMgCollectInFileMod(tail(forms), targetMname, alias, m1);
    } else {
      return xaoMgCollectInFileMod(tail(forms), targetMname, alias, m);
    }
  }
}

/** all (import ...) forms, recursing into (module ...) bodies */
/** @param {readonly unknown[]} forms @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaoMgImports(forms, acc) {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("import")))) {
      return xaoMgImports(tail(forms), cons(f, acc));
    } else if ((pairp(f) && al_eq(head(f), sym("module")) && al_truthy(xaoProperListP(f)))) {
      return xaoMgImports(tail(forms), xaoMgImports(tail(tail(f)), acc));
    } else {
      return xaoMgImports(tail(forms), acc);
    }
  }
}

/** Check whether an imported module name is already defined inside the current source file. */
/** @param {readonly unknown[]} forms @param {string} mname @returns {boolean} */
function xaoMgInFileModuleP(forms, mname) {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      al_truthy(xaoProperListP(f)) &&
      symbolp(head(tail(f))))) {
      return (
        al_equal(stringDowncase(al_str(head(tail(f)))), mname)
          ? true
          : al_or(xaoMgInFileModuleP(tail(tail(f)), mname), () => xaoMgInFileModuleP(tail(forms), mname))
      );
    } else {
      return xaoMgInFileModuleP(tail(forms), mname);
    }
  }
}

/** Return true if a string contains a '/' separator byte. */
/** @param {string} s @returns {boolean} */
function xaoStrHasSlash(s) {
  return xaoStrHasSlashLoop(s, 0n);
}

/** Byte-scan loop testing whether a string contains '/'. */
/** @param {string} s @param {bigint} i @returns {boolean} */
function xaoStrHasSlashLoop(s, i) {
  if ((i >= al_len(s))) {
    return null;
  } else if ((al_at(s, i) === 47n)) {
    return true;
  } else {
    return xaoStrHasSlashLoop(s, al_wrap((i + 1n)));
  }
}

/** Probe candidate search roots in order for a validated module relative path, failing closed on stat I/O errors. */
/** @param {XaoStrList} roots @param {string} rel1 @caps (!fs-ro !try) */
function xaoMgFindModInRoots(roots, rel1, rel2) {
  if ((roots === null)) {
    return null;
  } else {
    const root = head(roots);
    const p1 = xaoPathJoin(root, rel1);
    const r1 = xaoModFileProbe(p1);
    if (al_eq(r1, sym("err"))) {
      return sym("err");
    } else if (al_eq(r1, true)) {
      return p1;
    } else if ((!(rel2 === null))) {
      const p2 = xaoPathJoin(root, rel2);
      const r2 = xaoModFileProbe(p2);
      if (al_eq(r2, sym("err"))) {
        return sym("err");
      } else if (al_eq(r2, true)) {
        return p2;
      } else {
        return xaoMgFindModInRoots(tail(roots), rel1, rel2);
      }
    } else {
      return xaoMgFindModInRoots(tail(roots), rel1, rel2);
    }
  }
}

/** Locate an external module file across entry-dir and --lib-dir roots using dotted-to-path mapping. */
/** @param {XaoStrList} roots @param {string} rawName @param {string} mname @caps (!fs-ro !try) */
function xaoMgFindModFile(roots, rawName, mname) {
  const rel1 = xaoModNameToRelpath(rawName);
  const rel2 = (al_equal(rawName, mname) ? null : xaoModNameToRelpath(mname));
  return xaoMgFindModInRoots(roots, rel1, rel2);
}

/** Collect exported type declarations from an external imported module file (wrapped or bare) into `mod-tdecls`, returning `(ok-p . updated-mod-tdecls)`. */
// local
/** @param {readonly unknown[]} extForms @param {string} mname */
function xaoCollectExtModTdecls(extForms, mname, modTdecls) {
  const ar = xaoCollectAndValidateAliasesWith(extForms, new Map(), modTdecls);
  if ((al_at(ar, 0n) === null)) {
    return cons(null, modTdecls);
  } else {
    const al = al_at(ar, 1n);
    const mt1 = al_at(ar, 2n);
    const seen = al_at(ar, 3n);
    if (al_truthy(xaoHasTopModuleP(extForms, mname))) {
      return cons(true, mt1);
    } else {
      const er = xaoCollectModBodyExps(extForms, new Map(), null);
      const exptm = xaoProjectExportedTdeclsLoop(mapKeys(seen), al, head(er), tail(er), new Map());
      return cons(true, mapPut(mt1, mname, exptm));
    }
  }
}

/**
 * Read and parse one imported module file, reusing a parse already made in this resolution (the same path is
 * imported by many modules and the result depends only on the file): returns (vec ok-p forms pcache).
 */
// local
/** @param {string} path @caps (!fs-ro !try) @returns {readonly unknown[]} */
function xaoMgReadModule(path, pcache) {
  const hit = al_map_get_or(pcache, path, null);
  if ((!(hit === null))) {
    return [true, hit, pcache];
  } else {
    const rd = xaTry(
      (() => {
        return readFile(path);
      })
    );
    if ((!(al_eq(al_at(rd, 0n), sym("ok"))))) {
      return [null, null, pcache];
    } else {
      const pr = xaoParseProgramRaw(al_at(rd, 1n));
      if ((head(pr) === null)) {
        return [null, null, pcache];
      } else {
        return [true, tail(pr), mapPut(pcache, path, tail(pr))];
      }
    }
  }
}

/** Resolve (import ...) declarations recursively across entry-dir and --lib-dir roots, returning macros, unresolved flag, exports, leaked top shadows, external strict flag, visited paths, exported module type declarations, and the module parse cache. */
// local
/** @param {readonly unknown[]} imps @param {readonly unknown[]} forms @param {XaoStrList} searchRoots @param {XaoSymSet} m @param {boolean} unres @param {XaoModExports} modExps @param {XaoShadowSet} extTop @param {boolean} extStrict @param {XaoStrSet} visited @caps (!fs-ro !try) @returns {[XaoSymSet, boolean, XaoModExports, XaoShadowSet, boolean, XaoStrSet, unknown, unknown]} */
function xaoMgImportLoopT(imps, forms, searchRoots, m, unres, modExps, extTop, extStrict, visited, modTdecls, pc) {
  if ((imps === null)) {
    return [m, unres, modExps, extTop, extStrict, visited, modTdecls, pc];
  } else {
    const imp = head(imps);
    const rawName = ((pairp(tail(imp)) && symbolp(head(tail(imp)))) ? al_str(head(tail(imp))) : null);
    const mname = ((rawName === null) ? null : stringDowncase(rawName));
    const opts = (
      ((!(rawName === null)) && al_truthy(xaoProperListP(imp)))
        ? xaoParseImportOptsStrict(tail(tail(imp)), null, null, null)
        : [null, null, null, null]
    );
    const optsOk = al_at(opts, 0n);
    const alias = al_at(opts, 1n);
    if (((rawName === null) || (optsOk === null) || (!al_truthy(xaoValidModNameP(rawName))))) {
      return xaoMgImportLoopT(tail(imps), forms, searchRoots, m, true, modExps, extTop, extStrict, visited, modTdecls, pc);
    } else if (al_truthy(xaoMgInFileModuleP(forms, mname))) {
      const m1 = xaoMgCollectInFileMod(forms, mname, alias, m);
      return xaoMgImportLoopT(tail(imps), forms, searchRoots, m1, unres, modExps, extTop, extStrict, visited, modTdecls, pc);
    } else {
      const path = xaoMgFindModFile(searchRoots, rawName, mname);
      if (((path === null) || al_eq(path, sym("err")))) {
        return xaoMgImportLoopT(tail(imps), forms, searchRoots, m, true, modExps, extTop, extStrict, visited, modTdecls, pc);
      } else {
        const rm = xaoMgReadModule(path, pc);
        const pc1 = al_at(rm, 2n);
        if ((al_at(rm, 0n) === null)) {
          return xaoMgImportLoopT(tail(imps), forms, searchRoots, m, true, modExps, extTop, extStrict, visited, modTdecls, pc1);
        } else {
          const extForms = al_at(rm, 1n);
          const m1 = xaoMgCollect(extForms, mname, alias, m);
          if (visited.has(path)) {
            return xaoMgImportLoopT(tail(imps), forms, searchRoots, m1, unres, modExps, extTop, extStrict, visited, modTdecls, pc1);
          } else if ((al_len(visited) >= 256n)) {
            return xaoMgImportLoopT(tail(imps), forms, searchRoots, m1, true, modExps, extTop, extStrict, visited, modTdecls, pc1);
          } else {
            const vis1 = mapPut(visited, path, true);
            const subImps = xaoMgImports(extForms, null);
            const [m2, unres2, me2, et2, es2, vis2, mt2, pc2] = xaoMgImportLoopT(subImps, extForms, searchRoots, m1, unres, modExps, extTop, extStrict, vis1, modTdecls, pc1);
            const me3 = xaoCollectExtModExports(extForms, mname, me2);
            const scExt = xaoMgScanToplevel(extForms, es2, m2);
            const mtr = xaoCollectExtModTdecls(extForms, mname, mt2);
            const es3 = al_or(head(scExt), () => al_bool((head(mtr) === null)));
            const m3 = tail(scExt);
            const etLocal = xaoApplyImportsInBody(extForms, me3, xaoCollectTopShadow(extForms, new Map()));
            const et3 = xaoShadowMergeOpOnly(et2, etLocal);
            return xaoMgImportLoopT(tail(imps), forms, searchRoots, m3, unres2, me3, et3, es3, vis2, tail(mtr), pc2);
          }
        }
      }
    }
  }
}

/**
 * Stack-walk an expression to detect any list headed by a known macro name. Quoted data is walked too: `(quote ...)`
 * is also a case/cond/match clause or a binding named quote, and over-approximating only keeps more defs verbatim.
 */
/** @param {readonly unknown[]} stk @param {unknown} macros @returns {boolean} */
function xaoMgWalk(stk, macros) {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    if ((!pairp(e))) {
      return xaoMgWalk(tail(stk), macros);
    } else if ((al_eq(head(e), sym("pack-dyn")) && pairp(tail(e)))) {
      return xaoMgWalk(xaoMgPushElems(tail(tail(e)), tail(stk)), macros);
    } else if ((symbolp(head(e)) && macros.has(head(e)))) {
      return true;
    } else {
      return xaoMgWalk(xaoMgPushElems(e, tail(stk)), macros);
    }
  }
}

/** Push proper list elements onto the macro-guard traversal stack. */
/** @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaoMgPushElems(l, stk) {
  if (pairp(l)) {
    return xaoMgPushElems(tail(l), cons(head(l), stk));
  } else {
    return stk;
  }
}

/** Module form shape the optimizer recurses into (shared by the optimizer, the protect pass and the restore pass). */
/** @returns {boolean} */
function xaoOptModuleFormP(f) {
  return (
    pairp(f) &&
    (
      al_eq(head(f), sym("module")) &&
      (al_bool((xaoProperListLen(f) >= 2n)) && symbolp(head(tail(f))))
    )
  );
}

/**
 * Trait declaration shape `(trait (TraitName tyvar ...) member-spec ...)` (Wave-T9C, and the Wave-T15 N-ary and
 * associated-type forms): recognized only so the form is kept verbatim and its method names shadow same-named
 * builtins. Any other `trait` form makes the guarded entry keep the whole program verbatim.
 */
/** @returns {boolean} */
function xaoOptTraitFormP(f) {
  return xaoT15TraitFormP(f);
}

/**
 * Concrete impl shape `(impl (TraitName T1 ... Tn) member ...)` the optimizer recurses into (shared by the optimizer,
 * defun counting, the protect pass and the restore pass); each implemented type may be any type name, builtins
 * included, or a container application such as `(list i64)`. The Wave-T15 shared rule keeps it apart from the
 * parameterized shape.
 */
/** @returns {boolean} */
function xaoOptImplFormP(f) {
  return xaoT15CimplFormP(f);
}

/**
 * Recognize an implemented type in an impl header: a plain type name or a container application such as
 * `(list i64)` or `(pair a b)`, never an empty or non-symbol-headed form.
 */
/** @returns {boolean} */
function xaoImplTypeExprOkP(ty) {
  return al_or(
    xaoNonNilSymP(ty),
    () => (
      pairp(ty)
        ? (al_truthy(xaoProperListP(ty)) ? (pairp(tail(ty)) ? xaoNonNilSymP(head(ty)) : null) : null)
        : null
    )
  );
}

/**
 * Parameterized impl shape `(impl (a (b Trait ...) ...) (TraitName P1 ... Pn) member ...)`: the variable list (bare
 * or trait-bounded) precedes the applied head. Recognized so its members optimize like a plain impl's while the
 * variable list and head are reprinted verbatim; the Wave-T15 shared rule keeps it apart from the concrete shape.
 */
/** @returns {boolean} */
function xaoOptParamImplFormP(f) {
  return xaoT15PimplFormP(f);
}

/**
 * Member forms of a recognized impl block: a parameterized impl carries its constraint list and applied head type
 * before the members, a plain Wave-T9C impl only its `(Trait Type)` header.
 */
function xaoImplMemberForms(f) {
  if (al_truthy(xaoOptParamImplFormP(f))) {
    return tail(tail(tail(f)));
  } else {
    return tail(tail(f));
  }
}

/** Defun form shape the per-defun optimizer accepts, shared by the top-level branch, impl members and defun counting. */
/** @returns {boolean} */
function xaoOptDefunFormP(f) {
  return (
    pairp(f)
      ? (
        al_truthy(xaoDefunHeadP(head(f)))
          ? (
            (xaoProperListLen(f) >= 4n)
              ? (al_truthy(xaoFnHdrValidP(head(tail(f)))) ? xaoProperListP(nth(2n, f)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Def form the optimizer would rewrite whose tail mentions a known macro call, so it must be kept verbatim. */
/** @param {unknown} macros @returns {boolean} */
function xaoMgGuardedDefP(f, macros) {
  return (
    pairp(f)
      ? (
        al_truthy(xaoDefunHeadP(head(f)))
          ? (
            (xaoProperListLen(f) >= 4n)
              ? (
                al_truthy(xaoFnHdrValidP(head(tail(f))))
                  ? (al_truthy(xaoProperListP(nth(2n, f))) ? xaoMgWalk(tail(tail(tail(f))), macros) : null)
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
 * Swap each guarded def for a same-header placeholder with an atom body (never rewritten, still shadows its name);
 * returns (values forms count). Nothing in-band marks it: the restore pass matches forms by position.
 */
/** @param {readonly unknown[]} forms @param {unknown} macros @param {readonly unknown[]} acc @param {bigint} n @returns {[readonly unknown[], bigint]} */
function xaoMgProtectLoop(forms, macros, acc, n) {
  if ((forms === null)) {
    return [reverse(acc), n];
  } else {
    const f = head(forms);
    if (al_truthy(xaoOptModuleFormP(f))) {
      const [sub, n2] = xaoMgProtectLoop(tail(tail(f)), macros, null, n);
      return xaoMgProtectLoop(tail(forms), macros, cons(cons(sym("module"), cons(head(tail(f)), sub)), acc), n2);
    } else if (al_truthy(xaoOptImplFormP(f))) {
      const [sub, n2] = xaoMgProtectLoop(tail(tail(f)), macros, null, n);
      return xaoMgProtectLoop(tail(forms), macros, cons(cons(sym("impl"), cons(head(tail(f)), sub)), acc), n2);
    } else if (al_truthy(xaoOptParamImplFormP(f))) {
      const [sub, n2] = xaoMgProtectLoop(tail(tail(tail(f))), macros, null, n);
      return xaoMgProtectLoop(tail(forms), macros, cons(cons(sym("impl"), cons(head(tail(f)), cons(nth(2n, f), sub))), acc), n2);
    } else if (al_truthy(xaoMgGuardedDefP(f, macros))) {
      return xaoMgProtectLoop(tail(forms), macros, cons([head(f), head(tail(f)), nth(2n, f), null], acc), al_wrap((n + 1n)));
    } else {
      return xaoMgProtectLoop(tail(forms), macros, cons(f, acc), n);
    }
  }
}

/**
 * Walk original and optimized forms in lockstep (the optimizer keeps form count and order), putting every guarded
 * def back verbatim; returns (ok . forms), ok = nil on any shape mismatch so the caller can fail closed.
 */
/** @param {readonly unknown[]} forms @param {readonly unknown[]} oforms @param {unknown} macros @param {readonly unknown[]} acc @returns {[boolean, unknown]} */
function xaoMgRestoreLoop(forms, oforms, macros, acc) {
  if ((forms === null)) {
    if ((oforms === null)) {
      return cons(true, reverse(acc));
    } else {
      return cons(null, null);
    }
  } else if ((!pairp(oforms))) {
    return cons(null, null);
  } else {
    const f = head(forms);
    const of_ = head(oforms);
    if (al_truthy(xaoOptModuleFormP(f))) {
      if ((pairp(of_) &&
        al_eq(head(of_), sym("module")) &&
        pairp(tail(of_)) &&
        al_equal(head(tail(of_)), head(tail(f))))) {
        const sub = xaoMgRestoreLoop(tail(tail(f)), tail(tail(of_)), macros, null);
        if (al_truthy(head(sub))) {
          return xaoMgRestoreLoop(tail(forms), tail(oforms), macros, cons(cons(sym("module"), cons(head(tail(f)), tail(sub))), acc));
        } else {
          return sub;
        }
      } else {
        return cons(null, null);
      }
    } else if (al_truthy(xaoOptImplFormP(f))) {
      if ((pairp(of_) &&
        al_eq(head(of_), sym("impl")) &&
        pairp(tail(of_)) &&
        al_equal(head(tail(of_)), head(tail(f))))) {
        const sub = xaoMgRestoreLoop(tail(tail(f)), tail(tail(of_)), macros, null);
        if (al_truthy(head(sub))) {
          return xaoMgRestoreLoop(tail(forms), tail(oforms), macros, cons(cons(sym("impl"), cons(head(tail(f)), tail(sub))), acc));
        } else {
          return sub;
        }
      } else {
        return cons(null, null);
      }
    } else if (al_truthy(xaoOptParamImplFormP(f))) {
      if ((pairp(of_) &&
        al_eq(head(of_), sym("impl")) &&
        (xaoProperListLen(of_) >= 3n) &&
        al_equal(head(tail(of_)), head(tail(f))) &&
        al_equal(nth(2n, of_), nth(2n, f)))) {
        const sub = xaoMgRestoreLoop(tail(tail(tail(f))), tail(tail(tail(of_))), macros, null);
        if (al_truthy(head(sub))) {
          return xaoMgRestoreLoop(tail(forms), tail(oforms), macros, cons(cons(sym("impl"), cons(head(tail(f)), cons(nth(2n, f), tail(sub)))), acc));
        } else {
          return sub;
        }
      } else {
        return cons(null, null);
      }
    } else if (al_truthy(xaoMgGuardedDefP(f, macros))) {
      return xaoMgRestoreLoop(tail(forms), tail(oforms), macros, cons(f, acc));
    } else {
      return xaoMgRestoreLoop(tail(forms), tail(oforms), macros, cons(of_, acc));
    }
  }
}

/**
 * Top-level forms that can only define/declare something by themselves.  ANY other top-level form is a
 * macro call (or unknown form) that may itself generate defmacro/def forms alien-opt cannot see, so the whole file
 * then falls back to strict mode (every call head must be a core form/builtin or defined by a literal def here).
 */
/** @param {string} hd @returns {boolean} */
function xaoMgDeclHeadP(hd) {
  return al_or(
    xaoDefunHeadP(hd),
    () => (
      al_eq(hd, sym("defmacro")) ||
      (
        al_eq(hd, sym("defstruct")) ||
        (
          al_eq(hd, sym("struct")) ||
          (
            al_eq(hd, sym("data")) ||
            (
              al_eq(hd, sym("newtype")) ||
              (
                al_eq(hd, sym("type")) ||
                (
                  al_eq(hd, sym("module")) ||
                  (
                    al_eq(hd, sym("import")) ||
                    (al_eq(hd, sym("export")) || (al_eq(hd, sym("trait")) || al_eq(hd, sym("impl"))))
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
 * Test whether a form mentions a given symbol anywhere in its tree, vectors included (used to spot macro-generating
 * macros).
 */
/** @param {readonly unknown[]} stk @param {string} sym_2 @returns {boolean} */
function xaoMgMentionsP(stk, sym_2) {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    if (pairp(e)) {
      return xaoMgMentionsP(cons(head(e), cons(tail(e), tail(stk))), sym_2);
    } else if (vecp(e)) {
      return xaoMgMentionsP(xaoPushVecElems(e, al_wrap((al_len(e) - 1n)), tail(stk)), sym_2);
    } else if (al_eq(e, sym_2)) {
      return true;
    } else {
      return xaoMgMentionsP(tail(stk), sym_2);
    }
  }
}

/**
 * Every symbol atom under the forms, vectors included (an unquote inside a quasiquoted #(...) is code), is a possible
 * generated macro name.
 */
/** @param {readonly unknown[]} stk @param {XaoSymSet} m @returns {XaoSymSet} */
function xaoMgAddAtoms(stk, m) {
  if ((stk === null)) {
    return m;
  } else {
    const e = head(stk);
    if (pairp(e)) {
      return xaoMgAddAtoms(cons(head(e), cons(tail(e), tail(stk))), m);
    } else if (vecp(e)) {
      return xaoMgAddAtoms(xaoPushVecElems(e, al_wrap((al_len(e) - 1n)), tail(stk)), m);
    } else if ((symbolp(e) && (!(e === null)))) {
      return xaoMgAddAtoms(tail(stk), mapPut(m, e, true));
    } else {
      return xaoMgAddAtoms(tail(stk), m);
    }
  }
}

/**
 * Returns (cons strict-p macro-map). A form headed by a known macro is a macro call even when its name is a declaration
 * keyword the compiler does not reserve for macros (`type`), so it makes the file strict.
 */
/** @param {readonly unknown[]} forms @param {boolean} strict @param {XaoSymSet} m @returns {[boolean, XaoSymSet]} */
function xaoMgScanToplevel(forms, strict, m) {
  if ((forms === null)) {
    return cons(strict, m);
  } else {
    const f = head(forms);
    if ((!pairp(f))) {
      return xaoMgScanToplevel(tail(forms), strict, m);
    } else if ((symbolp(head(f)) && al_eq(head(f), sym("module")) && al_truthy(xaoProperListP(f)))) {
      const r = xaoMgScanToplevel(tail(tail(f)), strict, m);
      return xaoMgScanToplevel(tail(forms), head(r), tail(r));
    } else if ((symbolp(head(f)) &&
      al_eq(head(f), sym("impl")) &&
      (!m.has(head(f))) &&
      al_truthy(xaoProperListP(f)))) {
      const r = xaoMgScanToplevel(xaoT15DropAssocBindings(xaoImplMemberForms(f)), strict, m);
      return xaoMgScanToplevel(tail(forms), head(r), tail(r));
    } else if ((symbolp(head(f)) && al_truthy(xaoMgDeclHeadP(head(f))) && (!m.has(head(f))))) {
      return xaoMgScanToplevel(tail(forms), (
        al_truthy(strict)
          ? strict
          : (al_eq(head(f), sym("defmacro")) ? xaoMgMentionsP([tail(f)], sym("defmacro")) : null)
      ), m);
    } else {
      return xaoMgScanToplevel(tail(forms), true, xaoMgAddAtoms([f], m));
    }
  }
}

/** Iterative O(1)-stack check whether `(module ...)` nesting exceeds max-depth (fail-closed guard against O(D^3) nested-module DoS). */
// local
/** @param {readonly [readonly unknown[], bigint][]} stk @param {bigint} maxD @returns {boolean} */
function xaoModDepthWork(stk, maxD) {
  if ((stk === null)) {
    return null;
  } else {
    const it = head(stk);
    const forms = head(it);
    const d = tail(it);
    const rest = tail(stk);
    if ((!pairp(forms))) {
      return xaoModDepthWork(rest, maxD);
    } else {
      const f = head(forms);
      const tail_2 = tail(forms);
      if ((pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f)) && al_truthy(xaoProperListP(f)))) {
        if ((d >= maxD)) {
          return true;
        } else {
          return xaoModDepthWork(cons(cons(tail(tail(f)), al_wrap((d + 1n))), (pairp(tail_2) ? cons(cons(tail_2, d), rest) : rest)), maxD);
        }
      } else {
        return xaoModDepthWork((pairp(tail_2) ? cons(cons(tail_2, d), rest) : rest), maxD);
      }
    }
  }
}

/** True when any `(module ...)` chain in `forms` nests deeper than 16 levels. */
/** @param {readonly unknown[]} forms @returns {boolean} */
function xaoModDepthExceededP(forms) {
  return xaoModDepthWork([cons(forms, 0n)], 16n);
}

/** Iterative O(1)-stack defun counter across top-level, module, and impl forms (avoids stack overflow on deep nesting). */
// local
/** @param {readonly (readonly unknown[])[]} stk @param {bigint} acc @returns {bigint} */
function xaoCountDefunsWork(stk, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const forms = head(stk);
    const rest = tail(stk);
    if ((!pairp(forms))) {
      return xaoCountDefunsWork(rest, acc);
    } else {
      const f = head(forms);
      const tail_2 = tail(forms);
      const r1 = (pairp(tail_2) ? cons(tail_2, rest) : rest);
      if ((pairp(f) &&
        al_eq(head(f), sym("module")) &&
        (xaoProperListLen(f) >= 2n) &&
        symbolp(head(tail(f))))) {
        return xaoCountDefunsWork(cons(tail(tail(f)), r1), acc);
      } else if (al_truthy(xaoOptImplFormP(f))) {
        return xaoCountDefunsWork(cons(tail(tail(f)), r1), acc);
      } else if (al_truthy(xaoOptParamImplFormP(f))) {
        return xaoCountDefunsWork(cons(tail(tail(tail(f))), r1), acc);
      } else if (al_truthy(xaoOptDefunFormP(f))) {
        return xaoCountDefunsWork(r1, al_wrap((acc + 1n)));
      } else {
        return xaoCountDefunsWork(r1, acc);
      }
    }
  }
}

/**
 * Count valid defun forms at top level and inside modules and impls, parameterized impls included (for fail-closed
 * stats when imports are unresolved).
 */
/** @param {readonly unknown[]} forms @param {bigint} acc @returns {bigint} */
function xaoCountDefuns(forms, acc) {
  return xaoCountDefunsWork([forms], acc);
}

/**
 * Resolve imports across dir and repeatable lib-dirs once for the guard and the ->> check:
 * #(macros unresolved-p mod-exports ext-top-shadow ext-strict-p mod-tdecls).
 * Fails closed in O(N) time and O(1) stack if `(module ...)` nesting exceeds 16 levels.
 */
/** @param {readonly unknown[]} forms @param {string} dir @param {XaoStrList} libDirs @caps (!fs-ro !try) @returns {readonly unknown[]} */
function xaoMgResolve(forms, dir, libDirs) {
  if (al_truthy(xaoModDepthExceededP(forms))) {
    return [new Map(), true, new Map(), new Map(), true, new Map()];
  } else {
    const m0 = xaoMgCollect(forms, null, null, new Map());
    const me0 = xaoCollectModExportsWithImps(forms, xaoCollectModExports(forms, new Map()));
    const [m1, unres, modExps, extTop, extStrict, _vis, modTdecls, _pc] = xaoMgImportLoopT(xaoMgImports(forms, null), forms, cons(dir, libDirs), m0, null, me0, new Map(), null, new Map(), new Map(), new Map());
    return [m1, unres, modExps, extTop, extStrict, modTdecls];
  }
}

