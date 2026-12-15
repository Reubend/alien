// [Alien pure view (js) | 20 fns, 0 structs | 12 effectful]
// effects: sys-exec=1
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Fail-closed result: every form kept verbatim, defuns counted, rewritten=0 verified=0, no Lean certificate records. */
/** @param {readonly unknown[]} forms */
function xaoGuardKeepAll(forms) {
  const n = xaoProgAstSize(forms);
  return [forms, [xaoCountDefuns(forms, 0n), 0n, 0n, n, n, 0n], null];
}

/** Guarded optimizer over a precomputed resolution with the literal-get law on outside the certifying modes. */
/** @param {readonly unknown[]} forms @param {bigint} maxIters @param {bigint} nodeCap @param {boolean} requireLeanCert @param {readonly unknown[]} res */
function xaoOptimizeProgramGuardedRes(forms, laws, maxIters, nodeCap, requireLeanCert, res) {
  return xaoOptimizeProgramGuardedResLg(forms, laws, maxIters, nodeCap, requireLeanCert, res, al_bool((!al_truthy(requireLeanCert))));
}

/**
 * Guarded optimizer over a precomputed resolution. Fails closed (nothing rewritten) on an unresolved import, on a
 * trait or impl it cannot read or a reserved space-led declaration (Wave-T15), or when a top-level macro call or
 * macro-generating macro (here or in an imported file) may define, or shadow, any built-in; otherwise defs that call
 * known macros are kept verbatim and restored by position. `litget` switches the literal-get law.
 */
/** @param {readonly unknown[]} forms @param {bigint} maxIters @param {bigint} nodeCap @param {boolean} requireLeanCert @param {readonly unknown[]} res @param {boolean} litget */
function xaoOptimizeProgramGuardedResLg(forms, laws, maxIters, nodeCap, requireLeanCert, res, litget) {
  if ((al_truthy(al_at(res, 1n)) ||
    al_truthy(al_at(res, 4n)) ||
    al_truthy(xaoModDepthExceededP(forms)) ||
    al_truthy(xaoT15UnsafeFormsP(forms)))) {
    return xaoGuardKeepAll(forms);
  } else {
    const sc = xaoMgScanToplevel(forms, null, al_at(res, 0n));
    const macros = tail(sc);
    if (al_truthy(head(sc))) {
      return xaoGuardKeepAll(forms);
    } else {
      const modExps1 = xaoCollectModExportsWithImps(forms, al_at(res, 2n));
      const modTdecls = ((al_len(res) > 5n) ? al_at(res, 5n) : new Map());
      const shadow = xaoShadowMerge(al_at(res, 3n), xaoCollectTopShadow(forms, new Map()));
      if ((al_len(macros) === 0n)) {
        return xaoOptimizeProgramCertWithShadowExTl(
          forms,
          laws,
          maxIters,
          nodeCap,
          requireLeanCert,
          shadow,
          modExps1,
          modTdecls,
          litget
        );
      } else {
        const [pforms, n] = xaoMgProtectLoop(forms, macros, null, 0n);
        if ((n === 0n)) {
          return xaoOptimizeProgramCertWithShadowExTl(
            forms,
            laws,
            maxIters,
            nodeCap,
            requireLeanCert,
            shadow,
            modExps1,
            modTdecls,
            litget
          );
        } else {
          const [oforms, sv, crecs] = xaoOptimizeProgramCertWithShadowExTl(
  pforms,
  laws,
  maxIters,
  nodeCap,
  requireLeanCert,
  shadow,
  modExps1,
  modTdecls,
  litget
);
          const rr = xaoMgRestoreLoop(forms, oforms, macros, null);
          if ((head(rr) === null)) {
            return xaoGuardKeepAll(forms);
          } else {
            const rforms = tail(rr);
            const onodes = xaoProgAstSize(forms);
            const nnodes = ((al_at(sv, 1n) === 0n) ? onodes : xaoProgAstSize(rforms));
            return [rforms, [al_at(sv, 0n), al_at(sv, 1n), al_at(sv, 2n), onodes, nnodes, al_at(sv, 5n)], crecs];
          }
        }
      }
    }
  }
}

/** Guarded optimizer resolving imports across dir and repeatable lib-dirs, failing closed on any unresolved or malformed import. */
/** @param {readonly unknown[]} forms @param {bigint} maxIters @param {bigint} nodeCap @param {boolean} requireLeanCert @param {string} dir @param {XaoStrList} libDirs @caps (!fs-ro !try) */
function xaoOptimizeProgramGuardedEx(forms, laws, maxIters, nodeCap, requireLeanCert, dir, libDirs) {
  return xaoOptimizeProgramGuardedRes(forms, laws, maxIters, nodeCap, requireLeanCert, xaoMgResolve(forms, dir, libDirs));
}

/** Protect, optimize, and restore using entry directory dir with no additional --lib-dir search roots. */
/** @param {readonly unknown[]} forms @param {bigint} maxIters @param {bigint} nodeCap @param {boolean} requireLeanCert @param {string} dir @caps (!fs-ro !try) */
function xaoOptimizeProgramGuarded(forms, laws, maxIters, nodeCap, requireLeanCert, dir) {
  return xaoOptimizeProgramGuardedEx(forms, laws, maxIters, nodeCap, requireLeanCert, dir, null);
}

/** one stderr note per custom law (not a built-in) that the differential check cannot evaluate */
/** @param {readonly (readonly unknown[])[]} laws @param {XaoSymSet} bmap @caps (!io !fs) */
function xaoLawNotesLoop(laws, bmap) {
  if ((laws === null)) {
    return null;
  } else {
    if (bmap.has(xaoLawName(head(laws)))) {
      null;
    } else {
      xaoLawUncheckedNote(head(laws));
    }
    return xaoLawNotesLoop(tail(laws), bmap);
  }
}

/** Format the single-line OPT summary showing defun, rewrite, verified, custom, AST-node, and timing stats. */
/** @param {bigint} dcnt @param {bigint} rcnt @param {bigint} vcnt @param {bigint} ucnt @param {boolean} custom @param {bigint} onodes @param {bigint} nnodes @param {bigint} ms @returns {string} */
function xaoFormatStats(dcnt, rcnt, vcnt, ucnt, custom, onodes, nnodes, ms) {
  return ("OPT defuns=" + al_str(dcnt) + " rewritten=" + al_str(rcnt) + " verified=" + al_str(vcnt) + (al_truthy(custom) ? (" unverified_custom=" + al_str(ucnt)) : "") + " orig_nodes=" + al_str(onodes) + " opt_nodes=" + al_str(nnodes) + " ms=" + al_str(ms));
}

/**
 * CLI reader: parse a file, resolve its imports once, then reject dotted code and malformed ->> outside known
 * macro-call arguments (precise unless the guard keeps the program verbatim); returns (t . #(forms res)) or (nil . msg).
 */
/** @param {string} inPath @param {XaoStrList} libDirs @caps (!fs-ro !try) @returns {[boolean, unknown]} */
function xaoParseProgramFile(inPath, libDirs) {
  const rd = xaTry(
    (() => {
      return readFile(inPath);
    })
  );
  if ((!(al_eq(al_at(rd, 0n), sym("ok"))))) {
    return cons(null, ("cannot read file: " + inPath));
  } else {
    const src = al_at(rd, 1n);
    const r = xaoParseProgramRaw(src);
    if ((head(r) === null)) {
      return cons(null, ("parse error in " + inPath + ": " + tail(r)));
    } else {
      const forms = tail(r);
      const res = xaoMgResolve(forms, xaoDirname(inPath), libDirs);
      const err = xaoCheckRes(forms, src, res);
      if ((err === null)) {
        return cons(true, [forms, res]);
      } else {
        return cons(null, ("parse error in " + inPath + ": " + err));
      }
    }
  }
}

/** Return true when `p` contains ASCII control bytes unsafe in file paths. */
// local
/** @param {string} p @param {bigint} i @param {bigint} n @returns {boolean} */
function xaoPathBadCtrlP(p, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const c = al_at(p, i);
    return (al_bool((c < 32n)) || al_bool((c === 127n)));
  })())) {
    return true;
  } else {
    return xaoPathBadCtrlP(p, al_wrap((i + 1n)), n);
  }
}

/** Strip trailing slashes from a path while preserving `"/"`. */
// local
/** @param {string} p @param {bigint} n @returns {string} */
function xaoStripSlashes(p, n) {
  if (((n > 1n) && (al_at(p, al_wrap((n - 1n))) === 47n))) {
    return xaoStripSlashes(p, al_wrap((n - 1n)));
  } else {
    return al_sub(p, 0n, n);
  }
}

/** Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil. */
// local
/** @param {string} p @param {bigint} i @param {bigint} n @caps (!fs-ro !try) */
function xaoOutSymlinkHitLoop(p, i, n) {
  if ((i > n)) {
    return null;
  } else if (((i < n) && (!(al_at(p, i) === 47n)))) {
    return xaoOutSymlinkHitLoop(p, al_wrap((i + 1n)), n);
  } else {
    const pfx = al_sub(p, 0n, i);
    if (((al_len(pfx) === 0n) || al_equal(pfx, ".") || al_equal(pfx, ".."))) {
      return xaoOutSymlinkHitLoop(p, al_wrap((i + 1n)), n);
    } else {
      const lr = xaTry(
        (() => {
          return sysLstat(pfx);
        })
      );
      const st = ((vecp(lr) && al_eq(al_at(lr, 0n), sym("ok"))) ? al_at(lr, 1n) : null);
      if (((!(st === null)) && ((nth(2n, st) & 61440n) === 40960n))) {
        return pfx;
      } else {
        return xaoOutSymlinkHitLoop(p, al_wrap((i + 1n)), n);
      }
    }
  }
}

/** Validate an output path (`--out` or `--emit-lean-proof`) against control bytes, symlinks, directories, and non-regular files (e.g. FIFOs). */
// local
/** @param {string} flag @caps (!fs-ro !try) */
function xaoValidateOutPath(flag, outPath) {
  if ((outPath === null)) {
    return null;
  } else if (((al_len(outPath) === 0n) || al_truthy(xaoPathBadCtrlP(outPath, 0n, al_len(outPath))))) {
    return ("invalid " + flag + " path: " + outPath);
  } else {
    const p = xaoStripSlashes(outPath, al_len(outPath));
    const shit = xaoOutSymlinkHitLoop(p, (((al_len(p) > 0n) && (al_at(p, 0n) === 47n)) ? 1n : 0n), al_len(p));
    if ((!(shit === null))) {
      return ("Security error: refusing symlinked " + flag + " path: " + shit);
    } else {
      const sr = xaTry(
        (() => {
          return sysStat(outPath);
        })
      );
      const st = ((vecp(sr) && al_eq(al_at(sr, 0n), sym("ok"))) ? al_at(sr, 1n) : null);
      if ((st === null)) {
        return null;
      } else if (al_truthy(nth(3n, st))) {
        return (flag + " path is a directory: " + outPath);
      } else if (((!((nth(2n, st) & 61440n) === 32768n)) && (!(al_equal(outPath, "/dev/null"))))) {
        return (flag + " path is not a regular file: " + outPath);
      } else {
        return null;
      }
    }
  }
}

/** Lexically normalize path `p`, collapsing repeated `/`, `.`, and `..` segments for non-existent path alias detection. */
// local
/** @param {string} p @param {bigint} i @param {bigint} n @param {bigint} segStart @param {boolean} absP @param {readonly string[]} acc @returns {readonly string[]} */
function xaoNormPathLoop(p, i, n, segStart, absP, acc) {
  if ((i > n)) {
    return reverse(acc);
  } else if (((i < n) && (!(al_at(p, i) === 47n)))) {
    return xaoNormPathLoop(p, al_wrap((i + 1n)), n, segStart, absP, acc);
  } else {
    const seg = al_sub(p, segStart, i);
    return xaoNormPathLoop(p, al_wrap((i + 1n)), n, al_wrap((i + 1n)), absP, (((al_len(seg) === 0n) || al_equal(seg, ".")) ? acc : (al_equal(seg, "..") ? ((pairp(acc) && (!(al_equal(head(acc), "..")))) ? tail(acc) : (al_truthy(absP) ? acc : cons("..", acc))) : cons(seg, acc))));
  }
}

/** Return a canonically formatted lexical path (anchored at CWD when relative) for comparing output paths before either exists. */
// local
/** @param {string} p @caps (!fs-ro !try) @returns {string} */
function xaoNormPath(p) {
  const rawAbs = (al_bool((al_len(p) > 0n)) && al_bool((al_at(p, 0n) === 47n)));
  const cr = (
    al_truthy(rawAbs)
      ? null
      : xaTry(
        (() => {
          return sysGetcwd();
        })
      )
  );
  const cwd = (
    (vecp(cr) &&
      al_eq(al_at(cr, 0n), sym("ok")) &&
      stringp(al_at(cr, 1n)) &&
      (al_len(al_at(cr, 1n)) > 0n) &&
      (al_at(al_at(cr, 1n), 0n) === 47n))
      ? al_at(cr, 1n)
      : null
  );
  const full = (((!al_truthy(rawAbs)) && (!(cwd === null))) ? (cwd + "/" + p) : p);
  const absP = (al_truthy(rawAbs) ? rawAbs : al_bool((!(cwd === null))));
  const segs = xaoNormPathLoop(full, 0n, al_len(full), 0n, absP, null);
  const joined = stringJoin(segs, "/");
  if (al_truthy(absP)) {
    return ("/" + joined);
  } else if ((al_len(joined) === 0n)) {
    return ".";
  } else {
    return joined;
  }
}

/** Return true when two paths alias each other (lexically after normalization, or same existing inode via `-ef`). */
// local
/** @param {string} a @param {string} b @caps (!fs-ro !exec !try) @returns {boolean} */
function xaoSameFileP(a, b) {
  if (al_equal(xaoNormPath(a), xaoNormPath(b))) {
    return true;
  } else {
    const ra = xaTry(
      (() => {
        return sysStat(a);
      })
    );
    const rb = xaTry(
      (() => {
        return sysStat(b);
      })
    );
    const sa = ((vecp(ra) && al_eq(al_at(ra, 0n), sym("ok"))) ? al_at(ra, 1n) : null);
    const sb = ((vecp(rb) && al_eq(al_at(rb, 0n), sym("ok"))) ? al_at(rb, 1n) : null);
    if (((sa === null) || (sb === null))) {
      return null;
    } else if (((!(al_equal(nth(0n, sa), nth(0n, sb)))) ||
      (!(al_equal(nth(1n, sa), nth(1n, sb)))) ||
      (!(nth(2n, sa) === nth(2n, sb))))) {
      return null;
    } else {
      return al_bool((head(sysExec(["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b], "")) === 0n));
    }
  }
}

/** Refuse output paths that alias the input file, the custom laws file, or each other. */
// local
/** @caps (!fs-ro !exec !try) */
function xaoValidateOutAliases(outPath, leanProofPath, inPath, lawsPath) {
  if (((!(outPath === null)) && (!(inPath === null)) && al_truthy(xaoSameFileP(outPath, inPath)))) {
    return ("refusing to overwrite input file: " + outPath);
  } else if (((!(leanProofPath === null)) &&
    (!(inPath === null)) &&
    al_truthy(xaoSameFileP(leanProofPath, inPath)))) {
    return ("refusing to overwrite input file: " + leanProofPath);
  } else if (((!(outPath === null)) && (!(lawsPath === null)) && al_truthy(xaoSameFileP(outPath, lawsPath)))) {
    return ("refusing to overwrite laws file: " + outPath);
  } else if (((!(leanProofPath === null)) &&
    (!(lawsPath === null)) &&
    al_truthy(xaoSameFileP(leanProofPath, lawsPath)))) {
    return ("refusing to overwrite laws file: " + leanProofPath);
  } else if (((!(outPath === null)) &&
    (!(leanProofPath === null)) &&
    al_truthy(xaoSameFileP(outPath, leanProofPath)))) {
    return ("--out and --emit-lean-proof must not refer to the same file: " + outPath);
  } else {
    return null;
  }
}

/** Safely write `text` to `out-path` under `xa-try`, returning nil on success or an error message string. */
// local
/** @param {string} outPath @param {string} text @caps (!fs !try) */
function xaoSafeWriteFile(outPath, text) {
  const wr = xaTry(
    (() => {
      return writeFile(outPath, text);
    })
  );
  if ((vecp(wr) && al_eq(al_at(wr, 0n), sym("ok")))) {
    return null;
  } else {
    return ("cannot write output file: " + outPath);
  }
}

/** Driver for --file mode: load laws, parse program, run guarded optimization, emit Lean cert, write output and stats. */
/** @param {XaoOptsMap} opts @caps (!io !fs !exec !try) @returns {bigint} */
function xaoRunOptimizeFile(opts) {
  const inPath = (opts.get("file") ?? null);
  const lawsPath = (opts.get("laws") ?? null);
  const leanProofPath = (opts.get("emit-lean-proof") ?? null);
  const outPath = (opts.get("out") ?? null);
  const libDirs = reverse((opts.get("lib-dirs") ?? null));
  const libErr = xaoValidateLibDirs(libDirs);
  const outErr = al_or(
    xaoValidateOutPath("--out", outPath),
    () => al_or(
      xaoValidateOutPath("--emit-lean-proof", leanProofPath),
      () => xaoValidateOutAliases(outPath, leanProofPath, inPath, lawsPath)
    )
  );
  if ((inPath === null)) {
    return xaoErr("missing --file <in.aln> (or pass --self-test / --list-builtin-laws / --help)");
  } else if ((!(libErr === null))) {
    return xaoErr(libErr);
  } else if ((!(outErr === null))) {
    return xaoErr(outErr);
  } else if (((!(lawsPath === null)) && (!(leanProofPath === null)))) {
    return xaoErr("--laws cannot be combined with --emit-lean-proof: custom uncertified laws cannot be emitted into a Lean 4 certificate");
  } else if ((!al_truthy(xaoModFileP(inPath)))) {
    return xaoErr(("input file not found: " + inPath));
  } else {
    const t0 = sysTimeNs();
    const baseLaws = xaoBuiltinLaws();
    return xaoLetOkOr(
      xaoErr,
      (laws(
        (
          (lawsPath === null)
            ? cons(true, baseLaws)
            : xaoLetOk(claws(xaoLoadLawsFile(lawsPath))(), cons(true, xaoAppendFast(baseLaws, claws)))
        )
      ))(pf(xaoParseProgramFile(inPath, libDirs))),
      (() => {
        const iters = (opts.get("iters") ?? null);
        const ncap = (opts.get("node-cap") ?? null);
        const wantStats = (opts.get("stats") ?? null);
        const [oforms, sv, crecs] = xaoOptimizeProgramGuardedResLg(al_at(pf, 0n), laws, iters, ncap, al_bool((!(leanProofPath === null))), al_at(pf, 1n), (al_bool((leanProofPath === null)) && al_bool((!(al_truthy((opts.get("equiv-orig") ?? null)))))));
        const dcnt = al_at(sv, 0n);
        const rcnt = al_at(sv, 1n);
        const vcnt = al_at(sv, 2n);
        const onodes = al_at(sv, 3n);
        const nnodes = al_at(sv, 4n);
        const outTxt = xaoFormatOut(oforms);
        const ms = xaoMsSince(t0);
        const stLine = xaoFormatStats(dcnt, rcnt, vcnt, al_at(sv, 5n), al_bool((!(lawsPath === null))), onodes, nnodes, ms);
        if ((!(lawsPath === null))) {
          xaoLawNotesLoop(laws, xaoBuiltinLawNamesMap());
        }
        if ((!(lawsPath === null))) {
          xaoWriteStderr(("alien-opt: warning: custom laws from " + lawsPath + " are TRUSTED, not proven (only a randomised integer sanity check ran); rewrites that use them are reported as unverified_custom=" + al_str(al_at(sv, 5n)) + ", not verified\n"));
        }
        const lerr = (
          (!(leanProofPath === null))
            ? xaoSafeWriteFile(leanProofPath, xaoEmitLeanProofText(crecs, laws))
            : null
        );
        if ((!(lerr === null))) {
          return xaoErr(lerr);
        } else if ((!(outPath === null))) {
          const werr = xaoSafeWriteFile(outPath, outTxt);
          if ((!(werr === null))) {
            return xaoErr(werr);
          } else {
            if (al_truthy(wantStats)) {
              print(stLine);
            }
            return 0n;
          }
        } else {
          xaoWriteStdout(outTxt);
          if (al_truthy(wantStats)) {
            xaoWriteStderr((stLine + "\n"));
          }
          return 0n;
        }
      })()
    );
  }
}

/** Return an error message when `--self-test` is combined with optimization or law-listing options. */
// local
/** @param {XaoOptsMap} opts @returns {boolean} */
function xaoSelfTestConflictP(opts) {
  return (
    (!((opts.get("file") ?? null) === null))
      ? true
      : (
        (!((opts.get("out") ?? null) === null))
          ? true
          : (
            (!((opts.get("laws") ?? null) === null))
              ? true
              : (
                (!((opts.get("emit-lean-proof") ?? null) === null))
                  ? true
                  : (
                    (!((opts.get("lib-dirs") ?? null) === null))
                      ? true
                      : al_or(
                        (opts.get("stats") ?? null),
                        () => al_or(
                          (opts.get("equiv-orig") ?? null),
                          () => (
                            (!((opts.get("self-test-in") ?? null) === null))
                              ? true
                              : al_or(
                                (opts.get("list-builtin-laws") ?? null),
                                () => (opts.get("list-builtin-law-definitions") ?? null)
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

/** Exported CLI entrypoint dispatching help, built-in law listing, self-test, and file optimization modes. */
/** @caps (!io !fs !exec !actors !try) */
function xaCliMain() {
  const argv = sysArgv();
  const args = ((argv === null) ? null : tail(argv));
  if ((args === null)) {
    return xaoErr("no arguments given (use --help for usage)");
  } else {
    return xaoLetOkOr(
      xaoErr,
      (opts(xaoParseArgsLoop(args, xaoDefaultOpts())))(),
      (al_truthy((opts.get("help") ?? null)) ? xaoPrintHelp() : (al_truthy((opts.get("self-test") ?? null)) ? (
        al_truthy(xaoSelfTestConflictP(opts))
          ? xaoErr("--self-test cannot be combined with optimization or law-listing options")
          : xaoRunSelfTest()
      ) : (al_truthy((opts.get("list-builtin-law-definitions") ?? null)) ? xaoListBuiltinLaws(true) : (al_truthy((opts.get("list-builtin-laws") ?? null)) ? xaoListBuiltinLaws(null) : (al_truthy((opts.get("self-test-in") ?? null)) ? xaoRunSelfTestInGuarded((opts.get("self-test-in") ?? null)) : xaoRunOptimizeFile(opts))))))
    );
  }
}

