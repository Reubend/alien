// [Alien pure view (js) | 148 fns, 0 structs | 60 effectful]
// effects: sys-exec=13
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
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Build the compiler CLI input flags for either --aln-manifest or --aln-file-arg. */
/** @param {XacOpts} opts @returns {XacStrlist} */
function xacInputFlags(opts) {
  const man = (opts.get("manifest") ?? null);
  if ((!(man === null))) {
    return ["--aln-manifest", man];
  } else {
    return ["--aln-file-arg", (opts.get("file") ?? null)];
  }
}

/** Print the human-readable build summary line using a precomputed byte size when >= 0 to avoid re-statting output. */
// local
/** @param {XacOpts} opts @param {string} binPath @param {string} backend @param {bigint} t0 @param {bigint} knownSz @caps (!io !fs-ro !try) */
function xacBuildSummarySized(opts, binPath, backend, t0, knownSz) {
  const t1 = sysTimeNs();
  const sz = ((knownSz >= 0n) ? knownSz : xacFileSize(binPath));
  const ms = xacFormatMs((t1 - t0));
  const desc = (
    al_truthy(xacNonX64TargetP(opts))
      ? ("target=" + (opts.get("target") ?? null))
      : ("backend=" + backend)
  );
  return print(("Built " + binPath + " (" + al_str(sz) + " B, " + desc + ") in " + ms + " ms"));
}

/** Print the human-readable build summary line with output size, backend/target, and elapsed ms. */
/** @param {XacOpts} opts @param {string} binPath @param {string} backend @param {bigint} t0 @caps (!io !fs-ro !try) */
function xacBuildSummary(opts, binPath, backend, t0) {
  return xacBuildSummarySized(opts, binPath, backend, t0, -1n);
}

/** Emit compile-stage success output as single-line JSON or stderr diagnostics plus build summary, reusing known-sz when >= 0. */
// local
/** @param {XacOpts} opts @param {string} binPath @param {string} backend @param {string} err @param {bigint} t0 @param {bigint} knownSz @caps (!io !fs !try) */
function xacEmitBuildOkSized(opts, binPath, backend, err, t0, knownSz) {
  if (al_truthy((opts.get("json") ?? null))) {
    const t1 = sysTimeNs();
    const sz = ((knownSz >= 0n) ? knownSz : xacFileSize(binPath));
    const ms = xacFormatMs((t1 - t0));
    const tgtJson = (
      al_truthy(xacNonX64TargetP(opts))
        ? (",\"target\":" + xacJsonStr((opts.get("target") ?? null)))
        : ""
    );
    const wjson = (opts.get("warn-json") ?? null);
    const warnFld = (stringp(wjson) ? (",\"warnings\":" + wjson) : "");
    return print(
      bytesConcat(
        [
          "{\"ok\":true,\"stage\":\"compile\",\"bin\":",
          xacJsonStr(binPath),
          ",\"bytes\":",
          al_str(sz),
          ",\"backend\":",
          xacJsonStr(backend),
          tgtJson,
          warnFld,
          ",\"ms\":",
          ms,
          "}"
        ]
      )
    );
  } else {
    xacWriteStderr(err);
    return xacBuildSummarySized(opts, binPath, backend, t0, knownSz);
  }
}

/** Emit compile-stage success output as single-line JSON or stderr diagnostics plus a build summary. */
/** @param {XacOpts} opts @param {string} binPath @param {string} backend @param {string} err @param {bigint} t0 @caps (!io !fs !try) */
function xacEmitBuildOk(opts, binPath, backend, err, t0) {
  return xacEmitBuildOkSized(opts, binPath, backend, err, t0, -1n);
}

/** Build next to the destination so publication is a same-filesystem rename. */
/** @param {unknown} destination @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacBuildStagingDir(destination) {
  if ((destination === null)) {
    return xacMktempDir("xa_cli_bin");
  } else {
    const template = xacPathJoin(xacDirname(destination), ".alien-build.XXXXXX");
    const ex = sysExec(["mktemp", "-d", "--", template], "");
    const out = head(tail(ex));
    if (((head(ex) === 0n) && (al_len(out) > 1n))) {
      return cons(true, al_sub(out, 0n, al_wrap((al_len(out) - 1n))));
    } else {
      return cons(null, "failed to create private staging directory next to output");
    }
  }
}

/** Atomically rename a staged binary into the requested --bin destination and emit build success output with known byte size. */
// local
/** @param {XacOpts} opts @param {string} staged @param {string} backend @param {string} err @param {bigint} t0 @param {boolean} emitOk @param {bigint} knownSz @caps (!io !fs !try) @returns {bigint} */
function xacFinishBuildSized(opts, staged, backend, err, t0, emitOk, knownSz) {
  const destination = (opts.get("bin") ?? null);
  if ((al_truthy(destination) && (!(al_truthy(sysRename(staged, destination)))))) {
    return xacErrOpts(opts, "compile", ("could not publish output: " + destination), 1n, t0);
  } else {
    if (al_truthy(emitOk)) {
      xacEmitBuildOkSized(opts, (al_truthy(destination) ? destination : staged), backend, err, t0, knownSz);
    }
    return 0n;
  }
}

/** Atomically rename a staged binary into the requested --bin destination and emit build success output. */
/** @param {XacOpts} opts @param {string} staged @param {string} backend @param {string} err @param {bigint} t0 @param {boolean} emitOk @caps (!io !fs !try) @returns {bigint} */
function xacFinishBuild(opts, staged, backend, err, t0, emitOk) {
  return xacFinishBuildSized(opts, staged, backend, err, t0, emitOk, -1n);
}

/** True when rich diagnostic snippets/carets are disabled via `--diag-format=plain` or `ALIEN_DIAG_PLAIN=1`. */
// local
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {boolean} */
function xacDiagPlainP(opts) {
  return (
    al_equal((opts.get("diag-format") ?? null), "plain") ||
    al_equal(xacGetenv("ALIEN_DIAG_PLAIN"), "1")
  );
}

/** Tail-recursive helper repeating single-char string `ch` `n` times. */
// local
/** @param {string} ch @param {bigint} n @param {XacStrlist} acc @returns {string} */
function xacDiagRepLoop(ch, n, acc) {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else {
    return xacDiagRepLoop(ch, al_wrap((n - 1n)), cons(ch, acc));
  }
}

/** Repeat a single-char string `ch` `n` times (clamped to `0..256`). */
// local
/** @param {string} ch @param {bigint} n @returns {string} */
function xacDiagRep(ch, n) {
  const c = ((n < 0n) ? 0n : ((n > 256n) ? 256n : n));
  return xacDiagRepLoop(ch, c, null);
}

/** True for ASCII bytes that belong to a Lisp symbol token. */
// local
/** @param {bigint} c @returns {boolean} */
function xacDiagSymChP(c) {
  return (
    al_bool((c > 32n)) &&
    (
      al_bool((c < 127n)) &&
      (
        al_bool((!(c === 40n))) &&
        (
          al_bool((!(c === 41n))) &&
          (
            al_bool((!(c === 91n))) &&
            (
              al_bool((!(c === 93n))) &&
              (
                al_bool((!(c === 34n))) &&
                (
                  al_bool((!(c === 39n))) &&
                  (al_bool((!(c === 59n))) && (al_bool((!(c === 44n))) && al_bool((!(c === 96n)))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Extract 1-based line `target` from `text` (stripping trailing `\r`), or nil when out of range. */
// local
/** @param {string} text @param {bigint} i @param {bigint} n @param {bigint} cur @param {bigint} target @returns {unknown} */
function xacDiagLineLoop(text, i, n, cur, target) {
  if ((i > n)) {
    return null;
  } else {
    const nl = stringFind(text, "\n", i);
    const end = ((nl < 0n) ? n : nl);
    if ((cur === target)) {
      const e2 = (((end > i) && (al_at(text, al_wrap((end - 1n))) === 13n)) ? al_wrap((end - 1n)) : end);
      return al_sub(text, i, e2);
    } else if ((nl < 0n)) {
      return null;
    } else {
      return xacDiagLineLoop(text, al_wrap((nl + 1n)), n, al_wrap((cur + 1n)), target);
    }
  }
}

/** First non-space/tab byte offset in `s` (or `len(s)` if blank). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacDiagFirstNonws(s, i, n) {
  if (((i >= n) || ((!(al_at(s, i) === 32n)) && (!(al_at(s, i) === 9n))))) {
    return i;
  } else {
    return xacDiagFirstNonws(s, al_wrap((i + 1n)), n);
  }
}

/** Format a source-line snippet and caret underline block for `<file>:<lineno>[:<col>]`. */
// local
/** @param {string} file @param {bigint} lineno @param {bigint} col @param {bigint} tlen @param {string} lineText @returns {string} */
function xacDiagRenderSpan(file, lineno, col, tlen, lineText) {
  const lnum = al_str(lineno);
  const pad = xacDiagRep(" ", al_len(lnum));
  const ln = al_len(lineText);
  const c0 = ((col > 0n) ? al_wrap((col - 1n)) : xacDiagFirstNonws(lineText, 0n, ln));
  const c1 = ((c0 > ln) ? ln : c0);
  const w0 = ((tlen > 0n) ? tlen : al_wrap((ln - c1)));
  const w = ((w0 < 1n) ? 1n : ((w0 > 64n) ? 64n : w0));
  const loc = ((col > 0n) ? (file + ":" + lnum + ":" + al_str(col)) : (file + ":" + lnum));
  return ("  --> " + loc + "\n" + "  " + lnum + " | " + lineText + "\n" + "  " + pad + " | " + xacDiagRep(" ", c1) + xacDiagRep("^", w) + "\n");
}

/** Walk backwards from `i` to find the start of a file path token in an error message. */
// local
/** @param {string} s @param {bigint} i @returns {bigint} */
function xacDiagPathStart(s, i) {
  if ((i <= 0n)) {
    return 0n;
  } else {
    const c = al_at(s, al_wrap((i - 1n)));
    if (((c <= 32n) || (c === 34n) || (c === 39n) || (c === 40n) || (c === 41n) || (c === 91n))) {
      return i;
    } else {
      return xacDiagPathStart(s, al_wrap((i - 1n)));
    }
  }
}

/** Scan decimal digits starting at `i` in `s`, returning `(cons value next-idx)` or `nil`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @param {bigint} cnt @returns {unknown} */
function xacDiagScanDigits(s, i, n, acc, cnt) {
  if (((i < n) && (al_at(s, i) >= 48n) && (al_at(s, i) <= 57n) && (cnt < 9n))) {
    return xacDiagScanDigits(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + al_wrap((al_at(s, i) - 48n)))), al_wrap((cnt + 1n)));
  } else if ((cnt > 0n)) {
    return cons(acc, i);
  } else {
    return null;
  }
}

/** Parse the first `<path>.aln:<line>[:<col>]` span from `err`, returning `(vec path line col)` or `nil`. */
// local
/** @param {string} err @param {bigint} from @returns {unknown} */
function xacDiagParseSpan(err, from) {
  const hit = stringFind(err, ".aln:", from);
  if ((hit < 0n)) {
    return null;
  } else {
    const n = al_len(err);
    const d1 = xacDiagScanDigits(err, al_wrap((hit + 5n)), n, 0n, 0n);
    if ((d1 === null)) {
      return xacDiagParseSpan(err, al_wrap((hit + 5n)));
    } else {
      const ps = xacDiagPathStart(err, hit);
      const path = al_sub(err, ps, al_wrap((hit + 4n)));
      const line = head(d1);
      const p2 = tail(d1);
      const d2 = (
        ((p2 < n) && (al_at(err, p2) === 58n))
          ? xacDiagScanDigits(err, al_wrap((p2 + 1n)), n, 0n, 0n)
          : null
      );
      const col = ((d2 === null) ? 0n : head(d2));
      if ((line > 0n)) {
        return [path, line, col];
      } else {
        return xacDiagParseSpan(err, al_wrap((hit + 5n)));
      }
    }
  }
}

/** Skip a string literal starting at `i` (just after opening `"`) and return `(cons next-i next-line)`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} ln @returns {unknown} */
function xacDiagSkipStr(s, i, n, ln) {
  if ((i >= n)) {
    return cons(i, ln);
  } else if ((al_at(s, i) === 92n)) {
    const nl = (((al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 10n)) ? al_wrap((ln + 1n)) : ln);
    return xacDiagSkipStr(s, al_wrap((i + 2n)), n, nl);
  } else if ((al_at(s, i) === 34n)) {
    return cons(al_wrap((i + 1n)), ln);
  } else if ((al_at(s, i) === 10n)) {
    return xacDiagSkipStr(s, al_wrap((i + 1n)), n, al_wrap((ln + 1n)));
  } else {
    return xacDiagSkipStr(s, al_wrap((i + 1n)), n, ln);
  }
}

/** Find the end of a symbol token starting at `i` in `s`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacDiagSymEnd(s, i, n) {
  if (((i < n) && al_truthy(xacDiagSymChP(al_at(s, i))))) {
    return xacDiagSymEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Find the first occurrence of standalone symbol `sym` in `text` (skipping comments/strings; optionally only after `(`). */
// local
/** @param {string} text @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} lstart @param {string} sym_2 @param {boolean} callOnly @param {boolean} prevLp @returns {unknown} */
function xacDiagFindTok(text, i, n, ln, lstart, sym_2, callOnly, prevLp) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(text, i);
    if ((c === 10n)) {
      return xacDiagFindTok(text, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)), sym_2, callOnly, null);
    } else if ((c === 59n)) {
      const nl = stringFind(text, "\n", i);
      if ((nl < 0n)) {
        return null;
      } else {
        return xacDiagFindTok(text, al_wrap((nl + 1n)), n, al_wrap((ln + 1n)), al_wrap((nl + 1n)), sym_2, callOnly, null);
      }
    } else if ((c === 34n)) {
      const sr = xacDiagSkipStr(text, al_wrap((i + 1n)), n, ln);
      return xacDiagFindTok(text, head(sr), n, tail(sr), ((tail(sr) === ln) ? lstart : head(sr)), sym_2, callOnly, null);
    } else if ((c === 40n)) {
      return xacDiagFindTok(text, al_wrap((i + 1n)), n, ln, lstart, sym_2, callOnly, true);
    } else if (al_truthy(xacDiagSymChP(c))) {
      const e = xacDiagSymEnd(text, i, n);
      const tok = al_sub(text, i, e);
      if ((al_equal(tok, sym_2) && ((!al_truthy(callOnly)) || al_truthy(prevLp)))) {
        return [ln, al_wrap((al_wrap((i - lstart)) + 1n)), al_len(sym_2)];
      } else {
        return xacDiagFindTok(text, e, n, ln, lstart, sym_2, callOnly, null);
      }
    } else if (((c === 32n) || (c === 9n) || (c === 13n))) {
      return xacDiagFindTok(text, al_wrap((i + 1n)), n, ln, lstart, sym_2, callOnly, prevLp);
    } else {
      return xacDiagFindTok(text, al_wrap((i + 1n)), n, ln, lstart, sym_2, callOnly, null);
    }
  }
}

/** Advance `(i, j)` past matching bytes of `a` and `b` for CLI bounded edit distance. */
// local
/** @param {string} a @param {bigint} i @param {bigint} na @param {string} b @param {bigint} j @param {bigint} nb @returns {unknown} */
function xacDiagSkipEq(a, i, na, b, j, nb) {
  if (((i < na) && (j < nb) && (al_at(a, i) === al_at(b, j)))) {
    return xacDiagSkipEq(a, al_wrap((i + 1n)), na, b, al_wrap((j + 1n)), nb);
  } else {
    return cons(i, j);
  }
}

/** Tail-recursive bounded Damerau-Levenshtein distance (`<= lim`, `lim <= 2`) for CLI typo hints. */
// local
/** @param {string} a @param {bigint} na @param {string} b @param {bigint} nb @param {bigint} lim @param {bigint} best @returns {bigint} */
function xacDiagEd2Loop(stk, a, na, b, nb, lim, best) {
  if (((stk === null) || (best === 0n))) {
    return best;
  } else {
    const it = head(stk);
    const rest = tail(stk);
    const used = al_at(it, 2n);
    if ((used >= best)) {
      return xacDiagEd2Loop(rest, a, na, b, nb, lim, best);
    } else {
      const ij = xacDiagSkipEq(a, al_at(it, 0n), na, b, al_at(it, 1n), nb);
      const i = head(ij);
      const j = tail(ij);
      if (((i === na) && (j === nb))) {
        return xacDiagEd2Loop(rest, a, na, b, nb, lim, ((used < best) ? used : best));
      } else if ((al_wrap((used + 1n)) >= best)) {
        return xacDiagEd2Loop(rest, a, na, b, nb, lim, best);
      } else {
        const u1 = al_wrap((used + 1n));
        const s1 = (((i < na) && (j < nb)) ? cons([al_wrap((i + 1n)), al_wrap((j + 1n)), u1], rest) : rest);
        const s2 = ((i < na) ? cons([al_wrap((i + 1n)), j, u1], s1) : s1);
        const s3 = ((j < nb) ? cons([i, al_wrap((j + 1n)), u1], s2) : s2);
        const s4 = (
          ((al_wrap((i + 1n)) < na) &&
            (al_wrap((j + 1n)) < nb) &&
            (al_at(a, i) === al_at(b, al_wrap((j + 1n)))) &&
            (al_at(a, al_wrap((i + 1n))) === al_at(b, j)))
            ? cons([al_wrap((i + 2n)), al_wrap((j + 2n)), u1], s3)
            : s3
        );
        return xacDiagEd2Loop(s4, a, na, b, nb, lim, best);
      }
    }
  }
}

/** Lexicographical byte comparison `a < b` for deterministic CLI suggestion tie-breaking. */
// local
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} na @param {bigint} nb @returns {boolean} */
function xacDiagStrLt(a, b, i, na, nb) {
  if (((i >= na) && (i >= nb))) {
    return null;
  } else if ((i >= na)) {
    return true;
  } else if ((i >= nb)) {
    return null;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xacDiagStrLt(a, b, al_wrap((i + 1n)), na, nb);
  }
}

/** True when `s` is an internal compiler-generated symbol that should never be suggested. */
// local
/** @param {string} s @returns {boolean} */
function xacDiagInternalSymP(s) {
  return (
    (al_len(s) === 0n)
      ? true
      : al_or(
        ((al_len(s) >= 5n) ? stringEqAt(s, 0n, "__xa_") : null),
        () => al_or(
          ((al_len(s) >= 6n) ? stringEqAt(s, 0n, "__xam_") : null),
          () => ((al_len(s) >= 5n) ? stringEqAt(s, 0n, "__mg_") : null)
        )
      )
  );
}

/** Scan `text` for the closest distinct symbol to `sym` within edit distance `<= lim`, returning `(cons best-d best-s)`. */
// local
/** @param {string} text @param {bigint} i @param {bigint} n @param {string} sym_2 @param {bigint} lim @param {bigint} bestD @param {unknown} bestS @returns {unknown} */
function xacDiagSuggestInSrc(text, i, n, sym_2, lim, bestD, bestS) {
  if ((i >= n)) {
    return cons(bestD, bestS);
  } else {
    const c = al_at(text, i);
    if ((c === 59n)) {
      const nl = stringFind(text, "\n", i);
      if ((nl < 0n)) {
        return cons(bestD, bestS);
      } else {
        return xacDiagSuggestInSrc(text, al_wrap((nl + 1n)), n, sym_2, lim, bestD, bestS);
      }
    } else if ((c === 34n)) {
      const sr = xacDiagSkipStr(text, al_wrap((i + 1n)), n, 1n);
      return xacDiagSuggestInSrc(text, head(sr), n, sym_2, lim, bestD, bestS);
    } else if (al_truthy(xacDiagSymChP(c))) {
      const e = xacDiagSymEnd(text, i, n);
      const tok = al_sub(text, i, e);
      const na = al_len(sym_2);
      const nb = al_len(tok);
      const df = ((na >= nb) ? al_wrap((na - nb)) : al_wrap((nb - na)));
      if ((al_equal(tok, sym_2) ||
        (df > lim) ||
        al_truthy(xacDiagInternalSymP(tok)) ||
        ((nb >= 1n) && (al_at(tok, 0n) >= 48n) && (al_at(tok, 0n) <= 57n)))) {
        return xacDiagSuggestInSrc(text, e, n, sym_2, lim, bestD, bestS);
      } else {
        const d = xacDiagEd2Loop([[0n, 0n, 0n]], sym_2, na, tok, nb, lim, al_wrap((lim + 1n)));
        if (((d <= lim) &&
          ((d < bestD) ||
            ((d === bestD) &&
              ((bestS === null) || al_truthy(xacDiagStrLt(tok, bestS, 0n, nb, al_len(bestS)))))))) {
          return xacDiagSuggestInSrc(text, e, n, sym_2, lim, d, tok);
        } else {
          return xacDiagSuggestInSrc(text, e, n, sym_2, lim, bestD, bestS);
        }
      }
    } else {
      return xacDiagSuggestInSrc(text, al_wrap((i + 1n)), n, sym_2, lim, bestD, bestS);
    }
  }
}

/** Scan a candidate list for the closest distinct symbol to `sym` within edit distance `<= lim`. */
// local
/** @param {string} sym_2 @param {XacStrlist} cands @param {bigint} lim @param {bigint} bestD @param {unknown} bestS @returns {unknown} */
function xacDiagBestInList(sym_2, cands, lim, bestD, bestS) {
  if ((cands === null)) {
    return cons(bestD, bestS);
  } else {
    const c = head(cands);
    const na = al_len(sym_2);
    const nb = al_len(c);
    const df = ((na >= nb) ? al_wrap((na - nb)) : al_wrap((nb - na)));
    if ((al_equal(c, sym_2) || (df > lim) || al_truthy(xacDiagInternalSymP(c)))) {
      return xacDiagBestInList(sym_2, tail(cands), lim, bestD, bestS);
    } else {
      const d = xacDiagEd2Loop([[0n, 0n, 0n]], sym_2, na, c, nb, lim, al_wrap((lim + 1n)));
      if (((d <= lim) &&
        ((d < bestD) ||
          ((d === bestD) &&
            ((bestS === null) || al_truthy(xacDiagStrLt(c, bestS, 0n, nb, al_len(bestS)))))))) {
        return xacDiagBestInList(sym_2, tail(cands), lim, d, c);
      } else {
        return xacDiagBestInList(sym_2, tail(cands), lim, bestD, bestS);
      }
    }
  }
}

/** Collect `<sname>-<field>` accessor names from a `struct`/`defstruct` field list. */
// local
/** @param {string} sname @param {unknown} fields @param {XacStrlist} acc @returns {XacStrlist} */
function xacDiagStructFields(sname, fields, acc) {
  if ((!pairp(fields))) {
    return acc;
  } else {
    const f = head(fields);
    const fn = ((symbolp(f) && (!(f === null))) ? stringDowncase(al_str(f)) : ((pairp(f) && symbolp(head(f)) && (!(head(f) === null))) ? stringDowncase(al_str(head(f))) : null));
    return xacDiagStructFields(sname, tail(fields), (al_truthy(fn) ? cons((sname + "-" + fn), acc) : acc));
  }
}

/** Collect generated `make-<S>`, `<S>?`, and `<S>-<field>` names from top-level `struct`/`defstruct` forms. */
// local
/** @param {unknown} forms @param {XacStrlist} acc @returns {XacStrlist} */
function xacDiagStructCandsLoop(forms, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const h = ((pairp(f) && symbolp(head(f)) && (!(head(f) === null))) ? stringDowncase(al_str(head(f))) : "");
    if (((al_equal(h, "struct") || al_equal(h, "defstruct")) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      (!(head(tail(f)) === null)))) {
      const sn = stringDowncase(al_str(head(tail(f))));
      const __th_1 = cons(("make-" + sn), cons((sn + "?"), acc));
      const __th_2 = xacDiagStructFields(sn, tail(tail(f)), __th_1);
      return xacDiagStructCandsLoop(tail(forms), __th_2);
    } else {
      return xacDiagStructCandsLoop(tail(forms), acc);
    }
  }
}

/** Best-effort parse of `src` to collect generated struct accessor candidates (returns nil on parse errors). */
// local
/** @param {string} src @caps !try @returns {XacStrlist} */
function xacDiagStructCands(src) {
  const tr = xaTry(
    (() => {
      return parseLisp(src);
    })
  );
  if (al_eq(al_at(tr, 0n), sym("ok"))) {
    return xacDiagStructCandsLoop(al_at(tr, 1n), null);
  } else {
    return null;
  }
}

/**
 * Choose the closest "did you mean" candidate for `sym`: prefer user-defined / in-file symbols and struct
 * accessors over builtins, require edit distance `<= 1` for length `<= 3`, and skip short builtin false positives.
 */
// local
/** @param {string} src @param {string} sym_2 @caps !try @returns {unknown} */
function xacDiagSuggest(src, sym_2) {
  const n = al_len(sym_2);
  const lim = ((n <= 3n) ? 1n : 2n);
  const r1 = xacDiagSuggestInSrc(src, 0n, al_len(src), sym_2, lim, 3n, null);
  const r2 = xacDiagBestInList(sym_2, xacDiagStructCands(src), lim, head(r1), tail(r1));
  if ((!(tail(r2) === null))) {
    return tail(r2);
  } else if ((n < 3n)) {
    return null;
  } else {
    return tail(xacDiagBestInList(sym_2, [
      "let",
      "let*",
      "cond",
      "case",
      "progn",
      "lambda",
      "list",
      "vec",
      "map",
      "cat",
      "str",
      "len",
      "put",
      "get",
      "has",
      "del",
      "sub",
      "car",
      "cdr",
      "cons",
      "null",
      "not",
      "and",
      "equal",
      "print",
      "println",
      "error",
      "append",
      "reverse",
      "nth",
      "vec-len",
      "vec-ref",
      "map-get",
      "map-put",
      "string-append",
      "string-find"
    ], lim, 3n, null));
  }
}

/** Extract the symbol token immediately following `needle` in `err`, or nil when absent. */
// local
/** @param {string} err @param {string} needle @returns {unknown} */
function xacDiagIdentAfter(err, needle) {
  const p = stringFind(err, needle, 0n);
  if ((p < 0n)) {
    return null;
  } else {
    const s0 = al_wrap((p + al_len(needle)));
    const e = xacDiagSymEnd(err, s0, al_len(err));
    if ((e > s0)) {
      return al_sub(err, s0, e);
    } else {
      return null;
    }
  }
}

/** Stat first and safely read a small regular source file (<= 2 MiB) for diagnostic snippet rendering, or nil. */
// local
/** @param {unknown} path @caps (!fs-ro !try) @returns {unknown} */
function xacDiagReadSrc(path) {
  if (((path === null) || (!stringp(path)))) {
    return null;
  } else {
    const st = xacTryStat(path);
    if (((st === null) ||
      al_truthy(nth(3n, st)) ||
      (!((nth(2n, st) & 61440n) === 32768n)) ||
      (head(st) < 0n) ||
      (head(st) > 2097152n))) {
      return null;
    } else {
      const tr = xaTry(
        (() => {
          return readFile(path);
        })
      );
      if ((al_eq(al_at(tr, 0n), sym("ok")) &&
        stringp(al_at(tr, 1n)) &&
        (al_len(al_at(tr, 1n)) <= 2097152n))) {
        return al_at(tr, 1n);
      } else {
        return null;
      }
    }
  }
}

/** True when `p` looks like an internal CLI temp/staged/bundled/macro-expanded source file. */
// local
/** @param {string} p @returns {boolean} */
function xacDiagTempPathP(p) {
  return (
    al_bool((stringFind(p, "/.alien-build.", 0n) >= 0n)) ||
    (
      al_bool((stringFind(p, "/xa_mac_", 0n) >= 0n)) ||
      (
        al_bool((stringFind(p, "/xa_bundle_", 0n) >= 0n)) ||
        al_bool((stringFind(p, "/xa_src_", 0n) >= 0n))
      )
    )
  );
}

/** True when span path `sp-path` refers to the user's original source file (never a synthetic temp file). */
// local
/** @param {string} spPath @param {unknown} userFp @caps (!fs-ro !exec !try) @returns {boolean} */
function xacDiagSpanUserP(spPath, userFp) {
  if (al_truthy(xacDiagTempPathP(spPath))) {
    return null;
  } else if (((userFp === null) || (!stringp(userFp)))) {
    return true;
  } else if (al_equal(spPath, userFp)) {
    return true;
  } else {
    const r1 = xacRealpath(spPath);
    const r2 = xacRealpath(userFp);
    return (stringp(r1) && (stringp(r2) && al_equal(r1, r2)));
  }
}

/** Render caret snippet and optional "did you mean" hint by searching the user's original source file `fp`. */
// local
/** @param {unknown} fp @param {string} base @param {string} err @caps (!fs-ro !try) @returns {string} */
function xacEnrichDiagFromUser(fp, base, err) {
  const src = xacDiagReadSrc(fp);
  if (((src === null) || (!stringp(fp)) || al_truthy(xacDiagTempPathP(fp)))) {
    return err;
  } else {
    const ub = xacDiagIdentAfter(err, "Unbound variable: ");
    const ar = (al_truthy(ub) ? null : xacDiagIdentAfter(err, "Arity mismatch: "));
    const te = ((al_truthy(ub) || al_truthy(ar)) ? null : xacDiagIdentAfter(err, "Type error in "));
    const te2 = (
      (al_truthy(te) && (al_len(te) > 0n) && (al_at(te, al_wrap((al_len(te) - 1n))) === 58n))
        ? al_sub(te, 0n, al_wrap((al_len(te) - 1n)))
        : te
    );
    const tok = (al_truthy(ub) ? ub : (al_truthy(ar) ? ar : te2));
    const loc = (
      al_truthy(tok)
        ? xacDiagFindTok(src, 0n, al_len(src), 1n, 0n, tok, al_bool((!(ar === null))), null)
        : null
    );
    const ltxt = (al_truthy(loc) ? xacDiagLineLoop(src, 0n, al_len(src), 1n, al_at(loc, 0n)) : null);
    const snip = (
      al_truthy(ltxt)
        ? xacDiagRenderSpan(fp, al_at(loc, 0n), al_at(loc, 1n), al_at(loc, 2n), ltxt)
        : ""
    );
    const cand = ((al_truthy(ub) && (stringFind(err, "did you mean", 0n) < 0n)) ? xacDiagSuggest(src, ub) : null);
    const hint = (al_truthy(cand) ? ("  hint: did you mean '" + cand + "'?\n") : "");
    if (((al_len(snip) === 0n) && (al_len(hint) === 0n))) {
      return err;
    } else {
      return (base + snip + hint);
    }
  }
}

/**
 * Append a source-line caret snippet and optional "did you mean" hint to `err` while preserving `err` intact.
 * Always uses the original user `--file` path (`orig-file`) and never renders internal temp/expanded files.
 */
// local
/** @param {XacOpts} opts @param {string} err @caps (!fs-ro !exec !try) @returns {string} */
function xacEnrichDiag(opts, err) {
  if ((al_truthy(xacDiagPlainP(opts)) || (al_len(err) === 0n))) {
    return err;
  } else {
    const base = ((al_at(err, al_wrap((al_len(err) - 1n))) === 10n) ? err : (err + "\n"));
    const userFp = xacOrigLabel(opts, "file");
    const sp = xacDiagParseSpan(err, 0n);
    if (((!(sp === null)) && al_truthy(xacDiagSpanUserP(al_at(sp, 0n), userFp)))) {
      const disp = ((stringp(userFp) && (!al_truthy(xacDiagTempPathP(userFp)))) ? userFp : al_at(sp, 0n));
      const src = xacDiagReadSrc(disp);
      const ltxt = (al_truthy(src) ? xacDiagLineLoop(src, 0n, al_len(src), 1n, al_at(sp, 1n)) : null);
      if (al_truthy(ltxt)) {
        return (base + xacDiagRenderSpan(disp, al_at(sp, 1n), al_at(sp, 2n), 0n, ltxt));
      } else {
        return err;
      }
    } else {
      return xacEnrichDiagFromUser(userFp, base, err);
    }
  }
}

/** Report a compile-stage failure via structured JSON or forwarded child stdout/stderr (with rich carets/hints). */
/** @param {XacOpts} opts @param {string} out @param {string} err @param {bigint} rc @param {string} fallback @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacEmitBuildFail(opts, out, err, rc, fallback, t0) {
  const nrc = xacNormRc(rc);
  if (al_truthy((opts.get("json") ?? null))) {
    return xacEmitJsonErr("compile", xacPickErrMsg(out, err, fallback), nrc, t0);
  } else {
    xacForwardIo(out, xacEnrichDiag(opts, err));
    return nrc;
  }
}

/** Push repeatable `--debug-prefix-map <val>` flags onto a reversed argv list. */
// local
/** @param {XacStrlist} maps @param {XacStrlist} rev @returns {XacStrlist} */
function xacPushDebugPrefixMaps(maps, rev) {
  if ((maps === null)) {
    return rev;
  } else {
    return xacPushDebugPrefixMaps(tail(maps), cons(head(maps), cons("--debug-prefix-map", rev)));
  }
}

/** Compile and link via the incremental XAO linker (alien-link), generating a temp manifest for single/bundled files. */
/** @param {XacOpts} opts @param {string} compiler @param {string} selfDir @param {string} binPath @param {bigint} t0 @param {boolean} emitOk @caps (!io !fs !exec !try) @returns {bigint} */
function xacBuildXao(opts, compiler, selfDir, binPath, t0, emitOk) {
  const secErr = xacUnsupportedXaoFlagsErr(opts, "--xao-cache");
  const xaoDir = (opts.get("xao-cache") ?? null);
  const badXao = ((!(xaoDir === null)) ? ((al_len(xaoDir) === 0n) ? true : xacHasBadPathCtrlP(xaoDir)) : null);
  const xaoHit = (
    ((!(secErr === null)) || (xaoDir === null) || al_truthy(badXao))
      ? null
      : xacPathSymlinkHit(xaoDir)
  );
  if ((!(secErr === null))) {
    return xacErrOpts(opts, "compile", secErr, 1n, t0);
  } else if (al_truthy(badXao)) {
    return xacErrOpts(opts, "compile", "invalid --xao-cache path", 1n, t0);
  } else if ((!(xaoHit === null))) {
    return xacErrOpts(
      opts,
      "compile",
      ("Security error: refusing symlinked --xao-cache path: " + xaoHit),
      1n,
      t0
    );
  } else {
    return xacLetOkWith(
      e(xacErrOpts(opts, "compile", e, 1n, t0)),
      (linker(xacResolveXaoLinker(opts, selfDir)))(),
      (
        al_truthy(xacOutputAliasP(binPath, linker))
          ? xacErrOpts(opts, "compile", "output aliases the XAO linker", 1n, t0)
          : (() => {
            const manOpt = (opts.get("manifest") ?? null);
            const mtxt = (
              (manOpt === null)
                ? (() => {
                  const xfiles = (opts.get("xao-files") ?? null);
                  if ((xfiles === null)) {
                    return ((opts.get("file") ?? null) + "\n");
                  } else {
                    return (stringJoin(xfiles, "\n") + "\n");
                  }
                })()
                : null
            );
            return xacLetOkWith(
              e(xacErrOpts(opts, "compile", e, 1n, t0)),
              (manStage(((manOpt === null) ? xacStageSource(mtxt) : cons(true, null))))(),
              (() => {
                const manPath = ((manOpt === null) ? tail(manStage) : manOpt);
                const workersS = (opts.get("workers") ?? null);
                const r0 = reverse([linker, "--manifest", manPath, "--out-elf", binPath, "--compiler", compiler, "--cache-dir", xaoDir]);
                const r1 = (al_truthy(xacPosUintStr(workersS)) ? xacPushOptKv(r0, "--workers", workersS) : r0);
                const xtgt = xacXaoLinkTarget(opts);
                const r2 = (
                  (stringp(xtgt) && (!(al_equal(xtgt, "x86_64-linux"))))
                    ? xacPushOptKv(r1, "--target", xtgt)
                    : r1
                );
                const r3 = xacPushOptFlag(r2, "--verify-ir", (opts.get("verify-ir") ?? null));
                const r4 = xacPushOptFlag(r3, "--strict-types", (opts.get("strict-types") ?? null));
                const r5 = xacPushOptFlag(r4, "--no-typecheck", (opts.get("no-typecheck") ?? null));
                const r6 = xacPushOptFlag(r5, "-O2", (opts.get("o2") ?? null));
                const r7 = (al_truthy((opts.get("acr-coop") ?? null)) ? cons("--acr-coop", r6) : (al_truthy((opts.get("acr") ?? null)) ? cons("--acr", r6) : r6));
                const fpc = (opts.get("fp-contract") ?? null);
                const r8 = ((fpc === null) ? r7 : cons(("--fp-contract=" + fpc), r7));
                const lseF = (al_truthy(xacAnyA64TargetP(opts)) ? xacA64LseFlag(opts) : null);
                const dpF = (al_truthy(xacAnyA64TargetP(opts)) ? xacA64DotprodFlag(opts) : null);
                const r9 = ((lseF === null) ? r8 : cons(lseF, r8));
                const r9b = ((dpF === null) ? r9 : cons(dpF, r9));
                const r10 = xacPushOptFlag(r9b, "-g", (opts.get("debug-info") ?? null));
                const r11 = xacPushDebugPrefixMaps(reverse((opts.get("debug-prefix-map-rev") ?? null)), r10);
                const cmd = reverse(r11);
                const ex = sysExec(cmd, "");
                const rc = nth(0n, ex);
                const out = nth(1n, ex);
                const err = nth(2n, ex);
                xacCleanupSourceStage(manStage);
                if (((!(rc === 0n)) &&
                  al_truthy(xacElfExeTargetP(opts)) &&
                  al_truthy((opts.get("xao-nan-fallback") ?? null)) &&
                  (manOpt === null) &&
                  al_truthy((() => {
                    const comb = (out + err);
                    return (
                      al_bool((stringFind(comb, "Cannot serialize f64 NaN as Alien source", 0n) >= 0n)) ||
                      al_bool((stringFind(comb, "defined in a separately compiled unit", 0n) >= 0n))
                    );
                  })()))) {
                  return -2n;
                } else if ((!(rc === 0n))) {
                  return xacEmitBuildFail(opts, out, err, rc, "xao linker failed", t0);
                } else if ((!al_truthy(xacRegularFileP(binPath)))) {
                  if (al_truthy((opts.get("json") ?? null))) {
                    return xacEmitJsonErr(
                      "compile",
                      xacPickErrMsg(out, err, ("xao linker produced no output: " + binPath)),
                      1n,
                      t0
                    );
                  } else {
                    xacForwardIo(out, err);
                    return xacErr(("xao linker produced no output: " + binPath));
                  }
                } else {
                  const gcszS = (opts.get("gc-size") ?? null);
                  const gcmhS = (opts.get("gc-max-heap") ?? null);
                  const pr0 = (
                    (al_truthy(xacElfExeTargetP(opts)) && al_truthy(xacPosUintStr(gcszS)))
                      ? xacPatchElfGcSize(binPath, gcszS)
                      : cons(true, "")
                  );
                  const pr = (
                    (al_truthy(head(pr0)) && al_truthy(xacElfExeTargetP(opts)) && al_truthy(xacPosUintStr(gcmhS)))
                      ? xacPatchElfMaxHeap(binPath, gcmhS)
                      : pr0
                  );
                  if ((head(pr) === null)) {
                    return xacErrOpts(opts, "compile", tail(pr), 1n, t0);
                  } else {
                    if (al_truthy(emitOk)) {
                      xacEmitBuildOk(opts, binPath, "xao", err, t0);
                    }
                    return 0n;
                  }
                }
              })()
            );
          })()
      )
    );
  }
}

/** Return the effective optimization flag (`-O0`, `-O1`, `-O2`, or `-Os`) from CLI options `opts`. */
// local
/** @param {XacOpts} opts @returns {string} */
function xacOptFlag(opts) {
  if (al_truthy((opts.get("o0") ?? null))) {
    return "-O0";
  } else if (al_truthy((opts.get("opt-size") ?? null))) {
    return "-Os";
  } else if (al_truthy((opts.get("o2") ?? null))) {
    return "-O2";
  } else {
    return "-O1";
  }
}

/** Return the S-expression encoding of the optimization level (`size`, `t`, or `nil`) for compiler `--args`. */
// local
/** @param {XacOpts} opts @returns {string} */
function xacO2Sexp(opts) {
  if (al_truthy((opts.get("opt-size") ?? null))) {
    return "size";
  } else if (al_truthy((opts.get("o2") ?? null))) {
    return "t";
  } else {
    return "nil";
  }
}

/**
 * Build the argument S-expression for the x86-64 and AArch64 `*-full-prof` entrypoints: caps, shake unless
 * `--no-shake` (matching their packed defaults), profile, packed, O2, contract checks, trace target.
 */
/** @param {XacOpts} opts @returns {string} */
function xacAirFullProfArgs(opts) {
  const traceRaw = (opts.get("trace") ?? null);
  const traceEnc = ((traceRaw === null) ? "nil" : xacLispStr(traceRaw));
  return ("(" + xacLispStr(al_map_get_or(opts, "caps", "all")) + " " + (al_truthy((opts.get("no-shake") ?? null)) ? "nil " : "t ") + (al_truthy((opts.get("profile") ?? null)) ? "t " : "nil ") + "t " + xacO2Sexp(opts) + " " + (al_truthy((opts.get("check-contracts") ?? null)) ? "t " : "nil ") + traceEnc + ")");
}

/** Return `"--a64-lse"`, `"--no-a64-lse"`, or `nil` for the effective AArch64 LSE override in `opts`. */
// local
/** @param {XacOpts} opts @returns {unknown} */
function xacA64LseFlag(opts) {
  const v = (opts.get("a64-lse") ?? null);
  if (al_equal(v, "on")) {
    return "--a64-lse";
  } else if (al_equal(v, "off")) {
    return "--no-a64-lse";
  } else {
    return null;
  }
}

/** Return `"--a64-dotprod"`, `"--no-a64-dotprod"`, or `nil` for the effective AArch64 dotprod override in `opts`. */
// local
/** @param {XacOpts} opts @returns {unknown} */
function xacA64DotprodFlag(opts) {
  const v = (opts.get("a64-dotprod") ?? null);
  if (al_equal(v, "on")) {
    return "--a64-dotprod";
  } else if (al_equal(v, "off")) {
    return "--no-a64-dotprod";
  } else {
    return null;
  }
}

/**
 * Argument S-expression of `xa-compile-air-m4b-elf-dbg` (`-g`): the `*-full-prof` arguments followed by the
 * `xac-debug-spec` source description.
 */
/** @param {XacOpts} opts @param {string} spec @returns {string} */
function xacAirDbgArgs(opts, spec) {
  const full = xacAirFullProfArgs(opts);
  return (al_sub(full, 0n, al_wrap((al_len(full) - 1n))) + " " + spec + ")");
}

/** True when `-g` is linking a Mach-O executable or shared library on an Apple target (needs `dsymutil` before `.o` removal). */
// local
/** @param {XacOpts} opts @returns {boolean} */
function xacAppleDebugLinkP(opts) {
  return (
    (!((opts.get("debug-info") ?? null) === null))
      ? (
        al_truthy(xacAppleTargetP(opts))
          ? (
            al_bool((!((opts.get("link-exe") ?? null) === null))) ||
            (
              al_bool((!((opts.get("link-shared") ?? null) === null))) ||
              al_bool((!((opts.get("darwin-tmp-link") ?? null) === null)))
            )
          )
          : null
      )
      : null
  );
}

/**
 * True when Apple Mach-O linking can run on this host (native macOS, or explicit `ALIEN_APPLE_DSYM_TEST=1`
 * test hook with both `$CC` and `$DSYMUTIL` set). Arbitrary `CC=gcc` on Linux is NOT treated as an Apple host.
 */
// local
/** @caps (!fs-ro !exec !try) @returns {boolean} */
function xacAppleLinkHostOkP() {
  return al_or(
    xacHostDarwinP(),
    () => (
      al_equal(xacGetenv("ALIEN_APPLE_DSYM_TEST"), "1")
        ? (() => {
          const cc = xacGetenv("CC");
          const ds = xacGetenv("DSYMUTIL");
          return (stringp(cc) && (al_bool((al_len(cc) > 0n)) && (stringp(ds) && al_bool((al_len(ds) > 0n)))));
        })()
        : null
    )
  );
}

/**
 * Why `-g` cannot serve these build options (x86-64/AArch64 Linux static ELF/objects, Apple Silicon Mach-O
 * objects/archives/linked binaries on macOS, and Windows x64 COFF `--out-obj` / `--link-staticlib`), or nil when it
 * can or was not given. A `--debug-prefix-map` needs `-g` and the form OLD=NEW with a non-empty OLD.
 */
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {unknown} */
function xacDebugInfoErr(opts) {
  const badMap = xacDebugBadMap((opts.get("debug-prefix-map-rev") ?? null));
  if (((!((opts.get("debug-prefix-map-rev") ?? null) === null)) &&
    ((opts.get("debug-info") ?? null) === null))) {
    return "--debug-prefix-map requires -g";
  } else if ((!(badMap === null))) {
    return ("--debug-prefix-map expects OLD=NEW with a non-empty OLD, got: " + badMap);
  } else if (((opts.get("debug-info") ?? null) === null)) {
    return null;
  } else if ((al_truthy(xacNonX64TargetP(opts)) &&
    (!al_truthy(xacA64TargetP(opts))) &&
    (!al_truthy(xacAppleTargetP(opts))) &&
    (!al_truthy(xacAndroidTargetP(opts))) &&
    (!al_truthy(xacWindowsTargetP(opts))) &&
    (!al_truthy(xacWasmTargetP(opts))))) {
    return ("-g is not supported for --target " + (opts.get("target") ?? null) + " yet (x86-64/AArch64 Linux & Android, Apple Silicon Mach-O, Windows x64 COFF, and wasm32 only, see docs/DEBUG-INFO.md)");
  } else if ((al_truthy(xacAppleDebugLinkP(opts)) && (!al_truthy(xacAppleLinkHostOkP())))) {
    return ("-g with " + ((!((opts.get("link-shared") ?? null) === null)) ? "--link-shared" : ((!((opts.get("link-exe") ?? null) === null)) ? "--link-exe" : "temporary linking")) + " on Apple targets requires a macOS host with Apple clang and dsymutil (on Linux cross-compilation, use --out-obj <path.o> -g or --link-staticlib <path.a> -g)");
  } else if ((al_truthy(xacWindowsTargetP(opts)) &&
    ((!((opts.get("link-exe") ?? null) === null)) ||
      (!((opts.get("link-shared") ?? null) === null))))) {
    return ("-g is not supported with " + ((!((opts.get("link-shared") ?? null) === null)) ? "--link-shared" : "--link-exe") + " on Windows targets (use --out-obj <path.obj> -g and link with lld-link /debug:dwarf, or --link-staticlib <path.lib> -g)");
  } else if (((al_truthy((opts.get("xao-cache") ?? null)) || al_truthy((opts.get("auto-xao") ?? null))) &&
    (!al_truthy(xacXaoTargetP(opts))))) {
    return "-g with --xao-cache or --auto-xao is supported on Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets";
  } else {
    return null;
  }
}

/** The first `--debug-prefix-map` value without an `=` after a non-empty OLD, or nil. */
/** @param {unknown} vals @returns {unknown} */
function xacDebugBadMap(vals) {
  if ((vals === null)) {
    return null;
  } else if ((stringFind(head(vals), "=", 0n) <= 0n)) {
    return head(vals);
  } else {
    return xacDebugBadMap(tail(vals));
  }
}

/** Reject `-O0` combinations that would otherwise silently fall back to `-O1` or `-O2`. */
/** @param {XacOpts} opts @returns {unknown} */
function xacO0ConflictErr(opts) {
  if (((opts.get("o0") ?? null) === null)) {
    return null;
  } else {
    const bad = (al_truthy((opts.get("acr") ?? null)) ? "--acr" : (al_truthy((opts.get("verify-ir") ?? null)) ? "--verify-ir" : (al_truthy((opts.get("debug-info") ?? null)) ? "-g" : ((!((opts.get("debug-prefix-map-rev") ?? null) === null)) ? "--debug-prefix-map" : (al_truthy((opts.get("xao-cache") ?? null)) ? "--xao-cache" : (al_truthy((opts.get("auto-xao") ?? null)) ? "--auto-xao" : (al_truthy((opts.get("fast") ?? null)) ? "--fast" : (al_truthy((opts.get("profile") ?? null)) ? "--profile" : ((!((opts.get("trace") ?? null) === null)) ? "--trace" : ((!((opts.get("check-contracts") ?? null) === null)) ? "--check-contracts" : ((!((opts.get("caps") ?? null) === null)) ? "--caps" : (al_truthy((opts.get("no-shake") ?? null)) ? "--no-shake" : (al_truthy((opts.get("freestanding") ?? null)) ? "--freestanding" : (al_truthy(xacFreestandingTargetP(opts)) ? "--target freestanding" : null))))))))))))));
    if ((bad === null)) {
      return null;
    } else {
      return ("-O0 cannot be combined with " + bad + " (use -O1 or -O2)");
    }
  }
}

/**
 * Reject `-O0` when paired with a non-compile CLI mode (eval, JIT, verify, fmt, render, lean, daemons)
 * or any unsupported `-O0` build flag.
 */
/** @param {XacOpts} opts @returns {unknown} */
function xacO0ModeErr(opts) {
  if (((opts.get("o0") ?? null) === null)) {
    return null;
  } else {
    const nc = xacActiveNonCompileFlag(opts);
    const ce = xacO0ConflictErr(opts);
    if ((!(nc === null))) {
      return cons("cli", ("-O0 cannot be combined with " + nc + " (-O0 applies only to AOT builds)"));
    } else if ((!(ce === null))) {
      return cons("cli", ce);
    } else {
      return null;
    }
  }
}

/**
 * `(mode . message)` when `-g` or `--debug-prefix-map` reaches a mode that builds no binary or object (render, lean,
 * verify, the JIT, the daemons, fmt, emit-air ...), which would otherwise drop it silently; nil when none applies.
 */
/** @param {XacOpts} opts @returns {unknown} */
function xacDebugInfoModeErr(opts) {
  const nc = xacActiveNonCompileFlag(opts);
  if (((!(nc === null)) &&
    (al_truthy((opts.get("debug-info") ?? null)) ||
      (!((opts.get("debug-prefix-map-rev") ?? null) === null))))) {
    return cons(
      "cli",
      ((al_truthy((opts.get("debug-info") ?? null)) ? "-g" : "--debug-prefix-map") + " cannot be combined with " + nc + " (debug info is only produced by builds)")
    );
  } else {
    return null;
  }
}

/**
 * `(old . new)` pairs of the `--debug-prefix-map OLD=NEW` values in command-line order, OLD kept as given: the
 * compiler resolves it against the compilation directory, while an OLD made absolute here could gain an `=` from
 * that directory and match nothing once the object path re-splits `--debug-map OLD=NEW` at its first `=`.
 */
/** @param {unknown} rev @param {unknown} acc @returns {unknown} */
function xacDebugMaps(rev, acc) {
  if ((rev === null)) {
    return acc;
  } else {
    const v = head(rev);
    const e = stringFind(v, "=", 0n);
    return xacDebugMaps(tail(rev), cons(cons(al_sub(v, 0n, e), al_sub(v, al_wrap((e + 1n)), al_len(v))), acc));
  }
}

/** Absolute forms of `paths` against `cwd`. */
/** @param {string} cwd @param {XacStrlist} paths @param {XacStrlist} acc @returns {XacStrlist} */
function xacAbsPaths(cwd, paths, acc) {
  if ((paths === null)) {
    return reverse(acc);
  } else {
    return xacAbsPaths(cwd, tail(paths), cons(xacCallerPath(cwd, head(paths)), acc));
  }
}

/** Paths of the modules an entry file imports (after the entry itself, without duplicates), or nil when it has none. */
/** @param {XacOpts} opts @param {string} cwd @param {string} entry @caps (!fs !exec !try) @returns {XacStrlist} */
function xacDebugImportPaths(opts, cwd, entry) {
  const r = xaTry(
    (() => {
      return xacResolveEntryDepsEx(opts, entry, true);
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) &&
    pairp(al_at(r, 1n)) &&
    al_eq(head(al_at(r, 1n)), sym("mods")))) {
    return xacDebugPairPaths(cwd, tail(al_at(r, 1n)), entry, null);
  } else {
    return null;
  }
}

/** Absolute paths of `(path . source)` pairs, skipping `entry`. */
/** @param {string} cwd @param {unknown} pairs @param {string} entry @param {XacStrlist} acc @returns {XacStrlist} */
function xacDebugPairPaths(cwd, pairs, entry, acc) {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const p = xacCallerPath(cwd, head(head(pairs)));
    return xacDebugPairPaths(cwd, tail(pairs), entry, (al_equal(p, entry) ? acc : cons(p, acc)));
  }
}

/** Insert string `s` into the ascending list `xs`. */
/** @param {string} s @param {XacStrlist} xs @returns {XacStrlist} */
function xacStrInsert(s, xs) {
  if ((xs === null)) {
    return [s];
  } else if (al_truthy(xacStrLtP(s, head(xs), 0n))) {
    return cons(s, xs);
  } else {
    return cons(head(xs), xacStrInsert(s, tail(xs)));
  }
}

/** Byte-wise lexicographic `a < b` from index `i`. */
/** @param {string} a @param {string} b @param {bigint} i @returns {boolean} */
function xacStrLtP(a, b, i) {
  if ((i >= al_len(b))) {
    return null;
  } else if ((i >= al_len(a))) {
    return true;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xacStrLtP(a, b, al_wrap((i + 1n)));
  }
}

/**
 * Runtime source files among directory entries `names` (sorted): `xa_air_rt*.aln` except the generated template
 * shards, plus `xa_comp_mod.aln`, its `xa_comp_mod_*.aln` shards (trampolines, init program, runtime data labels),
 * and `xa_stdlib_embed.aln` (the embedded standard library functions); with `acr-p` (`--acr`) also the ACR runtime
 * sources `xa_acr_*.aln` except the routine-free `xa_acr_pass.aln`.
 */
/** @param {unknown} names @param {boolean} acrP @param {XacStrlist} acc @returns {XacStrlist} */
function xacDebugRtNames(names, acrP, acc) {
  if ((names === null)) {
    return acc;
  } else {
    const n = head(names);
    return xacDebugRtNames(tail(names), acrP, (
      (stringp(n) &&
        al_truthy(xacStrEndsWithP(n, ".aln")) &&
        (al_equal(n, "xa_comp_mod.aln") ||
          al_truthy(xacStartsWithP(n, "xa_comp_mod_")) ||
          al_equal(n, "xa_stdlib_embed.aln") ||
          (al_truthy(acrP) &&
            al_truthy(xacStartsWithP(n, "xa_acr_")) &&
            (!(al_equal(n, "xa_acr_pass.aln")))) ||
          (al_truthy(xacStartsWithP(n, "xa_air_rt")) && (stringFind(n, "_tmpl", 0n) < 0n))))
        ? xacStrInsert(n, acc)
        : acc
    ));
  }
}

/**
 * Runtime sources for `-g` line info as `(checkout-root . paths)`: those of `<checkout>/src` when the compiler is
 * `<checkout>/build/...`, else `(nil)` (runtime routines are then lined to a pseudo file).
 */
/** @param {string} cwd @param {string} compiler @param {boolean} acrP @caps (!fs-ro !try) @returns {unknown} */
function xacDebugRtSources(cwd, compiler, acrP) {
  const root = xacDirname(xacDirname(xacCallerPath(cwd, compiler)));
  const src = xacPathJoin(root, "src");
  const r = xaTry(
    (() => {
      return sysReaddir(src);
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))) {
    return cons(root, xacAbsPaths(src, xacDebugRtNames(al_at(r, 1n), acrP, null), null));
  } else {
    return [null];
  }
}

/** Alien list literal of strings. */
/** @param {XacStrlist} xs @param {XacStrlist} acc @returns {string} */
function xacLispStrList(xs, acc) {
  if ((xs === null)) {
    return ("(" + bytesConcat(reverse(acc)) + ")");
  } else {
    return xacLispStrList(tail(xs), cons((((acc === null) ? "" : " ") + xacLispStr(head(xs))), acc));
  }
}

/**
 * `-g` source description `(comp-dir program-sources runtime-sources prefix-maps runtime-root)`: the original entry
 * file (not its bundle or macro-expanded copy) and its imports, or the manifest's files, then the runtime sources,
 * the `--debug-prefix-map` pairs and the checkout root the runtime sources are named relative to.
 */
/** @param {XacOpts} opts @param {string} compiler @caps (!fs !exec !try) @returns {readonly unknown[]} */
function xacDebugParts(opts, compiler) {
  const cwd = al_or(xacCurrentDir(), () => "/");
  const man = (opts.get("manifest") ?? null);
  const entry = xacCallerPath(cwd, al_or(xacOrigLabel(opts, "file"), () => (al_truthy(man) ? man : "")));
  const prog = (
    al_truthy(man)
      ? (() => {
        const mr = xacTryReadFile(man);
        if (al_truthy(head(mr))) {
          return xacAbsPaths(cwd, xacManifestDupPaths(tail(mr), 0n, xacDirname(man), null), null);
        } else {
          return null;
        }
      })()
      : cons(entry, xacDebugImportPaths(opts, cwd, entry))
  );
  const rt = xacDebugRtSources(cwd, compiler, al_bool((!((opts.get("acr") ?? null) === null))));
  return [cwd, prog, tail(rt), xacDebugMaps((opts.get("debug-prefix-map-rev") ?? null), null), head(rt)];
}

/** Alien list literal of `(old . new)` string pairs. */
/** @param {unknown} ps @param {XacStrlist} acc @returns {string} */
function xacLispPairList(ps, acc) {
  if ((ps === null)) {
    return ("(" + bytesConcat(reverse(acc)) + ")");
  } else {
    return xacLispPairList(tail(ps), cons(
      (((acc === null) ? "" : " ") + "(" + xacLispStr(head(head(ps))) + " . " + xacLispStr(tail(head(ps))) + ")"),
      acc
    ));
  }
}

/** The `-g` source description as the Alien source text `xa-compile-air-m4b-elf-dbg` takes. */
/** @param {XacOpts} opts @param {string} compiler @caps (!fs !exec !try) @returns {string} */
function xacDebugSpec(opts, compiler) {
  const p = xacDebugParts(opts, compiler);
  return ("(" + xacLispStr(nth(0n, p)) + " " + xacLispStrList(nth(1n, p), null) + " " + xacLispStrList(nth(2n, p), null) + " " + xacLispPairList(nth(3n, p), null) + " " + ((nth(4n, p) === null) ? "nil" : xacLispStr(nth(4n, p))) + ")");
}

/**
 * Push the `-g` source description as `xa-compile-air-obj-cli` flags onto the reversed argv `acc` (unchanged for
 * nil): `--debug-comp-dir`, `--debug-src`, `--debug-rt` and `--debug-map` per entry, and `--debug-rt-root`.
 */
/** @param {unknown} parts @param {XacStrlist} acc @returns {XacStrlist} */
function xacDebugObjFlags(parts, acc) {
  if ((parts === null)) {
    return acc;
  } else {
    const a1 = xacDebugPushEach("--debug-rt", nth(2n, parts), xacDebugPushEach("--debug-src", nth(1n, parts), cons(nth(0n, parts), cons("--debug-comp-dir", acc))));
    return xacPushOptKv(
      xacDebugPushEach("--debug-map", xacDebugMapStrs(nth(3n, parts), null), a1),
      "--debug-rt-root",
      nth(4n, parts)
    );
  }
}

/** `OLD=NEW` strings of `(old . new)` pairs, in order. */
/** @param {unknown} ps @param {XacStrlist} acc @returns {XacStrlist} */
function xacDebugMapStrs(ps, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xacDebugMapStrs(tail(ps), cons((head(head(ps)) + "=" + tail(head(ps))), acc));
  }
}

/** Push `flag path` for every path onto the reversed argv `acc`. */
/** @param {string} flag @param {XacStrlist} paths @param {XacStrlist} acc @returns {XacStrlist} */
function xacDebugPushEach(flag, paths, acc) {
  if ((paths === null)) {
    return acc;
  } else {
    return xacDebugPushEach(flag, tail(paths), cons(head(paths), cons(flag, acc)));
  }
}

/**
 * True when an `--acr` ELF build needs the ACR options entry (`xa-acr-compile-elf-opts` / `-a64-elf-opts`): a `--caps`
 * other than `all`, `--check-contracts`, or `-g`; any other build keeps its byte-identical packed ACR entry.
 */
/** @param {XacOpts} opts @returns {boolean} */
function xacAcrOptsEntryP(opts) {
  const caps = (opts.get("caps") ?? null);
  return (
    (al_bool((!(caps === null))) && al_bool((!(al_equal(caps, "all"))))) ||
    (
      al_bool((!((opts.get("check-contracts") ?? null) === null))) ||
      (
        al_bool((!((opts.get("debug-spec") ?? null) === null))) ||
        al_bool((!((opts.get("opt-size") ?? null) === null)))
      )
    )
  );
}

/**
 * Argument S-expression of the ACR options entry: `(o2 preempt rt-qos caps contracts dbg)`, dbg being the
 * `xac-debug-spec` source description or nil.
 */
/** @param {XacOpts} opts @returns {string} */
function xacAcrOptsArgs(opts) {
  const spec = (opts.get("debug-spec") ?? null);
  return ("(" + xacO2Sexp(opts) + " " + (al_truthy((opts.get("acr-coop") ?? null)) ? "nil " : "t ") + (al_truthy((opts.get("acr-rt-qos") ?? null)) ? "t " : "nil ") + xacLispStr(al_map_get_or(opts, "caps", "all")) + " " + (al_truthy((opts.get("check-contracts") ?? null)) ? "t " : "nil ") + ((spec === null) ? "nil" : spec) + ")");
}

/** Add the ISA and optional DWARF spec to the arguments of the verified-only ELF entry. */
// local
/** @param {XacOpts} opts @param {boolean} isA64 @returns {string} */
function xacAirVerifiedArgs(opts, isA64) {
  const full = xacAirFullProfArgs(opts);
  return (al_sub(full, 0n, al_wrap((al_len(full) - 1n))) + (al_truthy(isA64) ? " t " : " nil ") + al_or((opts.get("debug-spec") ?? null), () => "nil") + ")");
}

/** Dispatch ELF compilation to the native backend, requiring a verified-only entry for --verify-ir. */
/** @param {XacOpts} opts @param {string} compiler @param {string} binPath @caps !exec @returns {readonly unknown[]} */
function xacRunElfCompile(opts, compiler, binPath) {
  if ((al_truthy(xacHasBadCtrlP((opts.get("caps") ?? null))) ||
    al_truthy(xacHasBadCtrlP((opts.get("trace") ?? null))))) {
    return [1n, "", "unsafe control character in compiler option"];
  } else {
    const isA64 = xacA64TargetP(opts);
    const useFull = al_or(
      (opts.get("profile") ?? null),
      () => (
        (!((opts.get("caps") ?? null) === null))
          ? true
          : (
            (!((opts.get("check-contracts") ?? null) === null))
              ? true
              : (
                (!((opts.get("trace") ?? null) === null))
                  ? true
                  : ((!((opts.get("opt-size") ?? null) === null)) ? true : (opts.get("no-shake") ?? null))
              )
          )
      )
    );
    const inFlags = xacInputFlags(opts);
    const tail0 = ["--out-elf", binPath];
    const tail1 = (al_truthy((opts.get("no-typecheck") ?? null)) ? append(tail0, ["--no-typecheck"]) : (al_truthy((opts.get("strict-types") ?? null)) ? append(tail0, ["--strict-types"]) : tail0));
    const lseF = (al_truthy(isA64) ? xacA64LseFlag(opts) : null);
    const dpF = (al_truthy(isA64) ? xacA64DotprodFlag(opts) : null);
    const verifyIr = (opts.get("verify-ir") ?? null);
    const fpc = (opts.get("fp-contract") ?? null);
    const extra = append(
      (al_truthy(verifyIr) ? ["--verify-ir"] : null),
      (al_truthy(lseF) ? [lseF] : null),
      (al_truthy(dpF) ? [dpF] : null),
      ((fpc === null) ? null : [("--fp-contract=" + fpc)])
    );
    const tail_2 = (al_truthy(extra) ? append(tail1, cons("--", extra)) : tail1);
    const cmd = ((al_truthy((opts.get("acr") ?? null)) && ((opts.get("acr-fastpath") ?? null) === null)) ? (() => {
      const coop = (opts.get("acr-coop") ?? null);
      const o2 = (opts.get("o2") ?? null);
      const base = ((al_truthy(isA64) && al_truthy(coop)) ? "xa-acr-compile-a64-elf-coop-packed" : ((al_truthy(isA64) && al_truthy(o2)) ? "xa-acr-compile-a64-elf-o2-packed" : (al_truthy(isA64) ? "xa-acr-compile-a64-elf-packed" : (al_truthy(coop) ? "xa-acr-compile-elf-coop-packed" : (al_truthy(o2) ? "xa-acr-compile-elf-o2-packed" : "xa-acr-compile-elf-packed")))));
      const entry = (al_truthy((opts.get("acr-rt-qos") ?? null)) ? xacAcrRtQosEntry(base) : base);
      if (al_truthy(xacAcrOptsEntryP(opts))) {
        return append(
          [compiler, "--call", (al_truthy(isA64) ? "xa-acr-compile-a64-elf-opts" : "xa-acr-compile-elf-opts")],
          inFlags,
          ["--args", xacAcrOptsArgs(opts)],
          tail_2
        );
      } else {
        return append([compiler, "--call", entry], inFlags, tail_2);
      }
    })() : (al_truthy(verifyIr) ? append(
      [compiler, "--call", "xa-compile-air-elf-verified"],
      inFlags,
      ["--args", xacAirVerifiedArgs(opts, isA64)],
      tail_2
    ) : (al_truthy((opts.get("debug-spec") ?? null)) ? append(
      [
        compiler,
        "--call",
        (al_truthy(isA64) ? "xa-compile-air-a64-elf-dbg" : "xa-compile-air-m4b-elf-dbg")
      ],
      inFlags,
      ["--args", xacAirDbgArgs(opts, (opts.get("debug-spec") ?? null))],
      tail_2
    ) : (al_truthy(useFull) ? append(
      [
        compiler,
        "--call",
        (al_truthy(isA64) ? "xa-compile-air-a64-to-elf-full-prof" : "xa-compile-air-m4b-elf-full-prof")
      ],
      inFlags,
      ["--args", xacAirFullProfArgs(opts)],
      tail_2
    ) : (al_truthy((opts.get("o0") ?? null)) ? append(
      [
        compiler,
        "--call",
        (al_truthy(isA64) ? "xa-compile-air-a64-to-elf-o0" : "xa-compile-air-m4b-elf-o0")
      ],
      inFlags,
      tail_2
    ) : (al_truthy((opts.get("o2") ?? null)) ? append(
      [
        compiler,
        "--call",
        (al_truthy(isA64) ? "xa-compile-air-a64-to-elf-o2" : "xa-compile-air-m4b-elf-o2")
      ],
      inFlags,
      tail_2
    ) : append(
      [
        compiler,
        "--call",
        (al_truthy(isA64) ? "xa-compile-air-a64-to-elf-packed" : "xa-compile-air-m4b-elf-packed")
      ],
      inFlags,
      tail_2
    )))))));
    return sysExec(cmd, "");
  }
}

/** Read a little-endian unsigned 16-bit integer from byte string `s` at `off`. */
// local
/** @param {string} s @param {bigint} off @returns {bigint} */
function xacElfU16(s, off) {
  return (al_at(s, off) | al_wrap((al_at(s, al_wrap((off + 1n))) << 8n)));
}

/** Read a little-endian unsigned 32-bit integer from byte string `s` at `off`. */
// local
/** @param {string} s @param {bigint} off @returns {bigint} */
function xacElfU32(s, off) {
  return ((al_at(s, off) | al_wrap((al_at(s, al_wrap((off + 1n))) << 8n))) | (al_wrap((al_at(s, al_wrap((off + 2n))) << 16n)) | al_wrap((al_at(s, al_wrap((off + 3n))) << 24n))));
}

/** Read a little-endian 64-bit integer from byte string `s` at `off` (valid for file offsets, sizes, and user vaddrs). */
// local
/** @param {string} s @param {bigint} off @returns {bigint} */
function xacElfU64Lo(s, off) {
  return (xacElfU32(s, off) + (xacElfU32(s, al_wrap((off + 4n))) * 4294967296n));
}

/** Return true when `rem` consecutive bytes of `s` starting at `off` are all zero. */
// local
/** @param {string} s @param {bigint} off @param {bigint} rem @returns {boolean} */
function xacElfZerosP(s, off, rem) {
  if ((rem <= 0n)) {
    return true;
  } else if ((!(al_at(s, off) === 0n))) {
    return null;
  } else {
    return xacElfZerosP(s, al_wrap((off + 1n)), al_wrap((rem - 1n)));
  }
}

/**
 * Match the 416-byte runtime global scalar layout around `rt_semi_size` (`33554432`) in RW PT_LOAD: 80 zero bytes, the
 * slot, zero `rt_multicore_active`/`rt_weak_swept`/`rt_node_id`, `rt_next_local_id` = 2, then 296 zero bytes (the
 * split-`.bss` scalars of a direct link, or the inline `rt_actor_buckets` zeros of an XAO link).
 */
// local
/** @param {string} seg @param {bigint} pos @returns {boolean} */
function xacElfSemiMatchP(seg, pos) {
  return (
    (pos >= 80n)
      ? (
        (al_wrap((pos + 336n)) <= al_len(seg))
          ? (
            (xacElfU32(seg, pos) === 33554432n)
              ? (
                (xacElfU32(seg, al_wrap((pos + 4n))) === 0n)
                  ? (
                    (xacElfU32(seg, al_wrap((pos + 32n))) === 2n)
                      ? (
                        (xacElfU32(seg, al_wrap((pos + 36n))) === 0n)
                          ? (
                            al_truthy(xacElfZerosP(seg, al_wrap((pos - 80n)), 80n))
                              ? (
                                al_truthy(xacElfZerosP(seg, al_wrap((pos + 8n)), 24n))
                                  ? xacElfZerosP(seg, al_wrap((pos + 40n)), 296n)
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
          )
          : null
      )
      : null
  );
}

/** Scan 8-byte aligned offsets in RW PT_LOAD for a unique `rt_semi_size` structural match; returns offset or -1. */
// local
/** @param {string} seg @param {bigint} pos @param {bigint} lim @param {bigint} found @returns {bigint} */
function xacElfFindSemiLoop(seg, pos, lim, found) {
  if ((pos > lim)) {
    return found;
  } else if (al_truthy(xacElfSemiMatchP(seg, pos))) {
    if ((found >= 0n)) {
      return -1n;
    } else {
      return xacElfFindSemiLoop(seg, al_wrap((pos + 8n)), lim, pos);
    }
  } else {
    return xacElfFindSemiLoop(seg, al_wrap((pos + 8n)), lim, found);
  }
}

/** Locate `rt_semi_size` in RW PT_LOAD bytes `seg` (fast path at the canonical direct-link offset, else unique scan). */
// local
/** @param {string} seg @param {boolean} isA64 @returns {bigint} */
function xacElfFindSemi(seg, isA64) {
  const fast = (al_truthy(isA64) ? 1040n : 456n);
  if (al_truthy(xacElfSemiMatchP(seg, fast))) {
    return fast;
  } else {
    return xacElfFindSemiLoop(seg, 80n, al_wrap((al_len(seg) - 336n)), -1n);
  }
}

/**
 * Read the RW PT_LOAD bytes to search: the first page when the canonical slot matches there, else the whole
 * file-backed segment (XAO links place about 68 KiB of unit data ahead of the x86-64 runtime globals), up to 256 MiB.
 */
// local
/** @param {bigint} fd @param {bigint} rwOff @param {bigint} rwSz @param {boolean} isA64 @caps !fs @returns {string} */
function xacElfSemiSeg(fd, rwOff, rwSz, isA64) {
  const head_2 = fdPread(fd, ((rwSz > 4096n) ? 4096n : rwSz), rwOff);
  if (((rwSz <= 4096n) || al_truthy(xacElfSemiMatchP(head_2, (al_truthy(isA64) ? 1040n : 456n))))) {
    return head_2;
  } else {
    return fdPread(fd, ((rwSz > 268435456n) ? 268435456n : rwSz), rwOff);
  }
}

/** Locate AArch64 `_start`'s default `movz x21, #64, lsl #16` (0xd2a00815) followed by x23=0, x22=1, cmp x22, x19. */
// local
/** @param {string} chunk @param {bigint} pos @returns {bigint} */
function xacElfFindA64Movz(chunk, pos) {
  if ((al_wrap((pos + 16n)) > al_len(chunk))) {
    return -1n;
  } else if (((xacElfU32(chunk, pos) === 3533703189n) &&
    (xacElfU32(chunk, al_wrap((pos + 4n))) === 3531603991n) &&
    (xacElfU32(chunk, al_wrap((pos + 8n))) === 3531604022n) &&
    (xacElfU32(chunk, al_wrap((pos + 12n))) === 3943891679n))) {
    return pos;
  } else {
    return xacElfFindA64Movz(chunk, al_wrap((pos + 4n)));
  }
}

/** Scan ELF64 program headers to find the RX PT_LOAD `(p_offset . p_vaddr)` and RW PT_LOAD `(p_offset . p_filesz)`. */
// local
/** @param {string} ph @param {bigint} idx @param {bigint} phnum @param {bigint} phent @param {unknown} rx @param {unknown} rw @returns {[unknown, unknown]} */
function xacElfScanPhdrs(ph, idx, phnum, phent, rx, rw) {
  if ((idx >= phnum)) {
    return cons(rx, rw);
  } else {
    const off = al_wrap((idx * phent));
    const ptype = xacElfU32(ph, off);
    const pflags = xacElfU32(ph, al_wrap((off + 4n)));
    const poff = xacElfU64Lo(ph, al_wrap((off + 8n)));
    const pvaddr = xacElfU64Lo(ph, al_wrap((off + 16n)));
    const pfsz = xacElfU64Lo(ph, al_wrap((off + 32n)));
    const rx1 = (((rx === null) && (ptype === 1n) && (!((pflags & 1n) === 0n))) ? cons(poff, pvaddr) : rx);
    const rw1 = (((rw === null) && (ptype === 1n) && (!((pflags & 2n) === 0n))) ? cons(poff, pfsz) : rw);
    return xacElfScanPhdrs(ph, al_wrap((idx + 1n)), phnum, phent, rx1, rw1);
  }
}

/** Clamp and align compile-time `--gc-size` into `[65536, 1073741824]` (4 KiB on x86-64, 64 KiB on AArch64). */
// local
/** @param {string} raw @param {boolean} isA64 @returns {bigint} */
function xacClampElfGcSize(raw, isA64) {
  const v0 = xacParseUint(raw);
  const v1 = ((v0 === null) ? 65536n : ((v0 < 65536n) ? 65536n : ((v0 > 1073741824n) ? 1073741824n : v0)));
  const v2 = (al_truthy(isA64) ? (al_wrap((v1 + 65535n)) & -65536n) : (al_wrap((v1 + 4095n)) & -4096n));
  if ((v2 > 1073741824n)) {
    return 1073741824n;
  } else {
    return v2;
  }
}

/** Patch an open ELF64 executable fd in place with compile-time `--gc-size` (x86-64 `rt_semi_size`, AArch64 `rt_semi_size` + `_start` x21). */
// local
/** @param {bigint} fd @param {string} gcszS @caps !fs @returns {XacResult<string>} */
function xacPatchElfGcSizeFd(fd, gcszS) {
  const hdr = fdPread(fd, 64n, 0n);
  if (((al_len(hdr) < 64n) ||
    (!(al_at(hdr, 0n) === 127n)) ||
    (!(al_at(hdr, 1n) === 69n)) ||
    (!(al_at(hdr, 2n) === 76n)) ||
    (!(al_at(hdr, 3n) === 70n)) ||
    (!(al_at(hdr, 4n) === 2n)))) {
    return cons(null, "cannot apply --gc-size: output is not an ELF64 executable");
  } else {
    const mach = xacElfU16(hdr, 18n);
    const isA64 = al_bool((mach === 183n));
    const eEntry = xacElfU64Lo(hdr, 24n);
    const phoff = xacElfU64Lo(hdr, 32n);
    const phent = xacElfU16(hdr, 54n);
    const phnum = xacElfU16(hdr, 56n);
    if ((((!(mach === 62n)) && (!al_truthy(isA64))) || (phent < 56n) || (phnum <= 0n) || (phnum > 64n))) {
      return cons(null, "cannot apply --gc-size: unsupported ELF64 header layout");
    } else {
      const ph = fdPread(fd, al_wrap((phent * phnum)), phoff);
      const segs = (
        (al_len(ph) < al_wrap((phent * phnum)))
          ? cons(null, null)
          : xacElfScanPhdrs(ph, 0n, phnum, phent, null, null)
      );
      const rx = head(segs);
      const rw = tail(segs);
      if (((rx === null) || (rw === null))) {
        return cons(null, "cannot apply --gc-size: missing ELF64 PT_LOAD segments");
      } else {
        const rwOff = head(rw);
        const rwSz = tail(rw);
        const semiRel = xacElfFindSemi(xacElfSemiSeg(fd, rwOff, rwSz, isA64), isA64);
        if ((semiRel < 0n)) {
          return cons(null, "cannot apply --gc-size: rt_semi_size slot not found in ELF64 image");
        } else {
          const sz = xacClampElfGcSize(gcszS, isA64);
          const szBytes = bytesConcat([bytesU32((sz & 4294967295n)), bytesU32(0n)]);
          const w1 = fdPwrite(fd, szBytes, al_wrap((rwOff + semiRel)));
          if ((!(w1 === 8n))) {
            return cons(null, "cannot apply --gc-size: failed writing rt_semi_size");
          } else if ((!al_truthy(isA64))) {
            return cons(true, "");
          } else {
            const entryOff = al_wrap((head(rx) + al_wrap((eEntry - tail(rx)))));
            const chunk = fdPread(fd, 256n, entryOff);
            const mrel = ((xacElfFindA64Movz(chunk, 56n) === 56n) ? 56n : xacElfFindA64Movz(chunk, 0n));
            if ((mrel < 0n)) {
              return cons(null, "cannot apply --gc-size: AArch64 _start nursery immediate not found");
            } else {
              const k = (sz >> 16n);
              const insn = (3533701141n | al_wrap(((k & 65535n) << 5n)));
              const w2 = fdPwrite(fd, bytesU32(insn), al_wrap((entryOff + mrel)));
              if ((w2 === 4n)) {
                return cons(true, "");
              } else {
                return cons(null, "cannot apply --gc-size: failed writing AArch64 _start nursery immediate");
              }
            }
          }
        }
      }
    }
  }
}

/**
 * Propagate compile-time `--gc-size` into a staged ELF64 executable without altering file permissions.
 * Uses portable `fd-open` flags 66 = O_RDWR (2) | O_NOFOLLOW (64) (`O_CREAT` is bit 4 in `rt_w1f_flags`).
 */
/** @param {string} binPath @param {string} gcszS @caps (!fs !try) @returns {XacResult<string>} */
function xacPatchElfGcSize(binPath, gcszS) {
  const fd = fdOpen(binPath, 66n, 0n);
  if ((fd < 0n)) {
    return cons(null, ("cannot open staged ELF for --gc-size propagation: " + binPath));
  } else {
    const tr = xaTry(
      (() => {
        return xacPatchElfGcSizeFd(fd, gcszS);
      })
    );
    const _cl = fdClose(fd);
    if (al_eq(al_at(tr, 0n), sym("ok"))) {
      return al_at(tr, 1n);
    } else {
      return cons(null, ("failed applying --gc-size to ELF64 output: " + al_str(al_at(tr, 1n))));
    }
  }
}

/** Clamp and align compile-time `--gc-max-heap` into `[65536, 4294967296]` and return 4 KiB units `16..1048576`. */
// local
/** @param {string} raw @param {boolean} isA64 @returns {bigint} */
function xacClampElfMaxHeap4k(raw, isA64) {
  const v0 = xacParseUint(raw);
  const v1 = ((v0 === null) ? 65536n : ((v0 < 65536n) ? 65536n : ((v0 > 4294967296n) ? 4294967296n : v0)));
  const v2 = (al_truthy(isA64) ? (al_wrap((v1 + 16383n)) & -16384n) : (al_wrap((v1 + 4095n)) & -4096n));
  const v3 = ((v2 > 4294967296n) ? 4294967296n : v2);
  return (v3 >> 12n);
}

/** Scan ELF64 program headers for the first executable PT_LOAD segment `(p_offset . p_filesz)`, or nil. */
// local
/** @param {string} ph @param {bigint} idx @param {bigint} phnum @param {bigint} phent @returns {unknown} */
function xacElfFindRxSpan(ph, idx, phnum, phent) {
  if ((idx >= phnum)) {
    return null;
  } else {
    const off = al_wrap((idx * phent));
    const ptype = xacElfU32(ph, off);
    const pflags = xacElfU32(ph, al_wrap((off + 4n)));
    if (((ptype === 1n) && (!((pflags & 1n) === 0n)))) {
      return cons(xacElfU64Lo(ph, al_wrap((off + 8n))), xacElfU64Lo(ph, al_wrap((off + 32n))));
    } else {
      return xacElfFindRxSpan(ph, al_wrap((idx + 1n)), phnum, phent);
    }
  }
}

/**
 * Find a unique paired `rt_w1s_baked_max_heap` constant pair (`n1` followed by `n2` within `[min-gap, max-gap]`) in `seg`.
 * Returns offset (>= 0), -1 if dead-stripped (zero matches), or -2 if ambiguous (multiple matches).
 */
// local
/** @param {string} seg @param {string} n1 @param {string} n2 @param {bigint} minGap @param {bigint} maxGap @param {boolean} align4 @param {bigint} pos @param {bigint} found @returns {bigint} */
function xacElfFindMhLoop(seg, n1, n2, minGap, maxGap, align4, pos, found) {
  const p = stringFind(seg, n1, pos);
  if ((p < 0n)) {
    return found;
  } else {
    const hi = al_wrap((p + maxGap));
    const hiC = ((hi > al_len(seg)) ? al_len(seg) : hi);
    const lo = al_wrap((p + minGap));
    const ok = (
      (al_bool((!al_truthy(align4))) || al_bool(((p & 3n) === 0n))) &&
      (
        al_bool((lo < hiC)) &&
        (
          al_bool((stringFind(seg, n2, lo) >= lo)) &&
          al_bool((stringFind(seg, n2, lo) <= al_wrap((hiC - al_len(n2)))))
        )
      )
    );
    if ((al_truthy(ok) && (found >= 0n))) {
      return -2n;
    } else if (al_truthy(ok)) {
      return xacElfFindMhLoop(seg, n1, n2, minGap, maxGap, align4, al_wrap((p + 1n)), p);
    } else {
      return xacElfFindMhLoop(seg, n1, n2, minGap, maxGap, align4, al_wrap((p + 1n)), found);
    }
  }
}

/** Patch an open ELF64 executable fd in place with compile-time `--gc-max-heap` in `rt_w1s_baked_max_heap`. */
// local
/** @param {bigint} fd @param {string} gcmhS @caps !fs @returns {XacResult<string>} */
function xacPatchElfMaxHeapFd(fd, gcmhS) {
  const hdr = fdPread(fd, 64n, 0n);
  if (((al_len(hdr) < 64n) ||
    (!(al_at(hdr, 0n) === 127n)) ||
    (!(al_at(hdr, 1n) === 69n)) ||
    (!(al_at(hdr, 2n) === 76n)) ||
    (!(al_at(hdr, 3n) === 70n)) ||
    (!(al_at(hdr, 4n) === 2n)))) {
    return cons(null, "cannot apply --gc-max-heap: output is not an ELF64 executable");
  } else {
    const mach = xacElfU16(hdr, 18n);
    const isA64 = al_bool((mach === 183n));
    const phoff = xacElfU64Lo(hdr, 32n);
    const phent = xacElfU16(hdr, 54n);
    const phnum = xacElfU16(hdr, 56n);
    if ((((!(mach === 62n)) && (!al_truthy(isA64))) || (phent < 56n) || (phnum <= 0n) || (phnum > 64n))) {
      return cons(null, "cannot apply --gc-max-heap: unsupported ELF64 header layout");
    } else {
      const ph = fdPread(fd, al_wrap((phent * phnum)), phoff);
      const rx = ((al_len(ph) < al_wrap((phent * phnum))) ? null : xacElfFindRxSpan(ph, 0n, phnum, phent));
      if ((rx === null)) {
        return cons(null, "cannot apply --gc-max-heap: missing executable PT_LOAD segment");
      } else {
        const rxOff = head(rx);
        const rxSz = ((tail(rx) > 134217728n) ? 134217728n : tail(rx));
        const seg = fdPread(fd, rxSz, rxOff);
        const raw4k = xacClampElfMaxHeap4k(gcmhS, isA64);
        const n1 = (
          al_truthy(isA64)
            ? bytesConcat([bytesU32(3531604000n), bytesU32(4071271072n), bytesU32(4073302272n), bytesU32(4074850912n)])
            : bytesConcat([bytesByte(72n), bytesByte(184n), bytesU32(1431633921n), bytesU32(173231432n)])
        );
        const n2 = (
          al_truthy(isA64)
            ? bytesConcat([bytesU32(3531604032n), bytesU32(4071271072n), bytesU32(4073302272n), bytesU32(4074850912n)])
            : bytesConcat([bytesByte(72n), bytesByte(184n), bytesU32(1431633922n), bytesU32(173231432n)])
        );
        const pos = xacElfFindMhLoop(seg, n1, n2, (al_truthy(isA64) ? 16n : 10n), (al_truthy(isA64) ? 44n : 36n), isA64, 0n, -1n);
        if ((pos === -1n)) {
          return cons(true, "");
        } else if ((pos < 0n)) {
          return cons(null, "cannot apply --gc-max-heap: ambiguous rt_w1s_baked_max_heap site");
        } else if (al_truthy(isA64)) {
          const i0 = (3531603968n | al_wrap(((raw4k & 65535n) << 5n)));
          const i1 = (4070572032n | al_wrap((((raw4k >> 16n) & 65535n) << 5n)));
          const w = fdPwrite(fd, bytesConcat([bytesU32(i0), bytesU32(i1)]), al_wrap((rxOff + pos)));
          if ((w === 8n)) {
            return cons(true, "");
          } else {
            return cons(null, "cannot apply --gc-max-heap: failed patching AArch64 cap");
          }
        } else {
          const w = fdPwrite(fd, bytesU32(raw4k), al_wrap((rxOff + al_wrap((pos + 2n)))));
          if ((w === 4n)) {
            return cons(true, "");
          } else {
            return cons(null, "cannot apply --gc-max-heap: failed patching x86-64 cap");
          }
        }
      }
    }
  }
}

/** Propagate compile-time `--gc-max-heap` into a staged ELF64 executable without altering file permissions. */
/** @param {string} binPath @param {string} gcmhS @caps (!fs !try) @returns {XacResult<string>} */
function xacPatchElfMaxHeap(binPath, gcmhS) {
  const fd = fdOpen(binPath, 66n, 0n);
  if ((fd < 0n)) {
    return cons(null, ("cannot open staged ELF for --gc-max-heap propagation: " + binPath));
  } else {
    const tr = xaTry(
      (() => {
        return xacPatchElfMaxHeapFd(fd, gcmhS);
      })
    );
    const _cl = fdClose(fd);
    if (al_eq(al_at(tr, 0n), sym("ok"))) {
      return al_at(tr, 1n);
    } else {
      return cons(null, ("failed applying --gc-max-heap to ELF64 output: " + al_str(al_at(tr, 1n))));
    }
  }
}

/** Invoke ELF compilation, verify the non-empty staged regular output file via lstat, and publish it with known byte size. */
/** @param {XacOpts} opts @param {string} compiler @param {string} binPath @param {string} bname @param {bigint} t0 @param {boolean} emitOk @caps (!io !fs !exec !try) @returns {bigint} */
function xacBuildElfAs(opts, compiler, binPath, bname, t0, emitOk) {
  const ex = xacRunElfCompile((
    al_truthy((opts.get("debug-info") ?? null))
      ? mapPut(opts, "debug-spec", xacDebugSpec(opts, compiler))
      : opts
  ), compiler, binPath);
  const rc = nth(0n, ex);
  const out = nth(1n, ex);
  const err = nth(2n, ex);
  if ((!(rc === 0n))) {
    return xacEmitBuildFail(opts, out, err, rc, "compiler failed", t0);
  } else {
    const st = xacTryLstat(binPath);
    if (((st === null) ||
      al_truthy(nth(3n, st)) ||
      (!((nth(2n, st) & 61440n) === 32768n)) ||
      (nth(0n, st) <= 0n))) {
      if (al_truthy((opts.get("json") ?? null))) {
        return xacEmitJsonErr("compile", xacPickErrMsg(out, err, "compiler produced no output"), 1n, t0);
      } else {
        xacForwardIo(out, err);
        return xacErr("compiler produced no output");
      }
    } else {
      const gcszS = (opts.get("gc-size") ?? null);
      const gcmhS = (opts.get("gc-max-heap") ?? null);
      const pr0 = (al_truthy(xacPosUintStr(gcszS)) ? xacPatchElfGcSize(binPath, gcszS) : cons(true, ""));
      const pr = (
        (al_truthy(head(pr0)) && al_truthy(xacPosUintStr(gcmhS)))
          ? xacPatchElfMaxHeap(binPath, gcmhS)
          : pr0
      );
      if ((head(pr) === null)) {
        return xacErrOpts(opts, "compile", tail(pr), 1n, t0);
      } else {
        return xacFinishBuildSized(opts, binPath, bname, err, t0, emitOk, nth(0n, st));
      }
    }
  }
}

/** Compile an Alien source or manifest to an x86-64 ELF64 binary under the `x86-64` backend label. */
/** @param {XacOpts} opts @param {string} compiler @param {string} binPath @param {bigint} t0 @param {boolean} emitOk @caps (!io !fs !exec !try) @returns {bigint} */
function xacBuildElf(opts, compiler, binPath, t0, emitOk) {
  return xacBuildElfAs(opts, compiler, binPath, "x86-64", t0, emitOk);
}

/**
 * Check whether the requested build options are eligible for the warm AF_UNIX background compile daemon
 * (x86-64-linux ELF, without --out-obj/--link-*, XAO, `--gc-size`, `--gc-max-heap`, or profiling).
 */
/** @param {XacOpts} opts @returns {boolean} */
function xacFastEligibleP(opts) {
  return (
    al_bool((!((opts.get("fast") ?? null) === null))) &&
    (
      al_bool((!al_truthy(xacNonX64TargetP(opts)))) &&
      (
        al_bool((!al_truthy(xacObjModeP(opts)))) &&
        (
          al_bool(((opts.get("emit-air") ?? null) === null)) &&
          (
            al_bool(((opts.get("emit-air-l") ?? null) === null)) &&
            (
              al_bool(((opts.get("xao-cache") ?? null) === null)) &&
              (
                al_bool(((opts.get("gc-size") ?? null) === null)) &&
                (
                  al_bool(((opts.get("gc-max-heap") ?? null) === null)) &&
                  (
                    al_bool(((opts.get("verify-ir") ?? null) === null)) &&
                    (
                      al_bool(((opts.get("opt-size") ?? null) === null)) &&
                      (
                        al_bool((!(al_equal((opts.get("fp-contract") ?? null), "fast")))) &&
                        (
                          al_bool(((opts.get("profile") ?? null) === null)) &&
                          al_bool(((opts.get("debug-info") ?? null) === null))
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

/** Resolve the caller's physical working directory via getcwd(2) under xa-try, returning nil on failure. */
/** @caps (!fs-ro !try) @returns {unknown} */
function xacCurrentDir() {
  const r = xaTry(
    (() => {
      return sysGetcwd();
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) && al_truthy(xacAbsPathP(al_at(r, 1n))))) {
    return al_at(r, 1n);
  } else {
    return null;
  }
}

/** Absolutize a relative path against the caller's working directory for daemon IPC requests. */
/** @param {unknown} cwd @param {string} path @returns {string} */
function xacCallerPath(cwd, path) {
  if (al_truthy(xacAbsPathP(path))) {
    return path;
  } else {
    return xacPathJoin(cwd, path);
  }
}

/**
 * Attempt a warm AF_UNIX compile-v2 RPC against a fingerprint-verified daemon, returning nil to fall back to cold compile.
 * Requests carry the explicit `--no-typecheck` slot (14 elements) and shake unless `--no-shake`, mirroring the cold
 * `xa-compile-air-m4b-*` entries.
 */
/** @param {XacOpts} opts @param {string} compiler @param {string} binPath @caps (!fs !exec !try) @returns {boolean} */
function xacTryBuildFast(opts, compiler, binPath) {
  const man = (opts.get("manifest") ?? null);
  const src = (al_truthy(man) ? man : (opts.get("file") ?? null));
  const cwd = xacCurrentDir();
  const caps = al_map_get_or(opts, "caps", "all");
  const trace = (opts.get("trace") ?? null);
  if (((cwd === null) ||
    al_truthy(xacHasBadCtrlP(src)) ||
    al_truthy(xacHasBadCtrlP(cwd)) ||
    al_truthy(xacHasBadCtrlP(binPath)) ||
    al_truthy(xacHasBadCtrlP(caps)) ||
    al_truthy(xacHasBadCtrlP(trace)))) {
    return null;
  } else {
    const endpoint = xacDaemonClientEndpoint(opts, compiler);
    if ((head(endpoint) === null)) {
      return null;
    } else {
      const sock = head(tail(endpoint));
      const fingerprint = tail(tail(endpoint));
      if ((!(al_truthy(xacDaemonMatchesP(sock, fingerprint))))) {
        return null;
      } else {
        const noTcPart = (al_truthy((opts.get("no-typecheck") ?? null)) ? " t" : (al_truthy((opts.get("strict-types") ?? null)) ? " strict" : " nil"));
        const shk = al_bool(((opts.get("no-shake") ?? null) === null));
        const req = bytesConcat(
          [
            "(compile-v2 ",
            xacLispStr(xacCallerPath(cwd, src)),
            " ",
            xacLispStr(xacCallerPath(cwd, binPath)),
            " ",
            xacLispStr(caps),
            " ",
            (al_truthy(shk) ? "t" : "nil"),
            " t ",
            (al_truthy((opts.get("o2") ?? null)) ? "t" : "nil"),
            " ",
            (al_truthy((opts.get("check-contracts") ?? null)) ? "t" : "nil"),
            " ",
            (al_truthy(trace) ? xacLispStr(trace) : "nil"),
            " ",
            (al_truthy(man) ? "t" : "nil"),
            " nil ",
            xacLispStr(fingerprint),
            " ",
            xacLispStr(cwd),
            noTcPart,
            ")"
          ]
        );
        const res = xacUxRpc(sock, req, "30s", "30000");
        return (
          al_truthy(head(res))
            ? (al_truthy(xacStartsWithP(tail(res), "OK ")) ? xacRegularFileP(binPath) : null)
            : null
        );
      }
    }
  }
}

/**
 * Locate an external host tool (qemu) in standard system bin dirs or an owner-, mode- and ancestor-verified
 * ~/.local/bin (`xac-sh-trust-fns`); the bare name when neither has it.
 */
/** @param {string} name @caps !exec @returns {string} */
function xacResolveExtBin(name) {
  const shCmd = (xacShTrustFns() + "; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; for d in /usr/bin /bin /usr/local/bin; do p=\"$d/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; exit 0; fi; done; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\" && chk_hit \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac");
  const ex = sysExec(["/bin/sh", "-c", shCmd, "_", name], "");
  const p = ((head(ex) === 0n) ? head(tail(ex)) : "");
  if ((al_len(p) > 0n)) {
    return p;
  } else {
    return name;
  }
}

/**
 * Execute the built binary's --run/--call entrypoint (or direct standalone execution for --acr without --bin),
 * applying optional ALIEN_ACR_WORKERS and qemu-aarch64 emulation, and cleaning up temporary executables afterward.
 */
/** @param {XacOpts} opts @param {string} binPath @param {boolean} tmpBin @param {string} usedBackend @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacRunBuilt(opts, binPath, tmpBin, usedBackend, t0) {
  const runFn = (opts.get("run") ?? null);
  const acrAutoRun = (
    al_truthy((opts.get("acr") ?? null))
      ? (al_truthy(tmpBin) ? al_bool((runFn === null)) : null)
      : null
  );
  if (((runFn === null) && (!al_truthy(acrAutoRun)))) {
    if (al_truthy(tmpBin)) {
      xacSafeUnlink(binPath);
    }
    return 0n;
  } else {
    const needQemu = (
      al_truthy((opts.get("acr") ?? null))
        ? (al_truthy(xacA64TargetP(opts)) ? al_bool((!al_truthy(xacJitHostA64P()))) : null)
        : null
    );
    const qbin = (al_truthy(needQemu) ? xacJitFindQemu() : null);
    if ((al_truthy(needQemu) && (qbin === null))) {
      if (al_truthy(tmpBin)) {
        xacSafeUnlink(binPath);
      }
      return xacErrOpts(
        opts,
        "run",
        "--acr --target aarch64-linux execution requires qemu-aarch64 (not found)",
        1n,
        t0
      );
    } else {
      const exePath = (al_truthy(needQemu) ? xacJitAbsComp(binPath) : xacExplicitPath(binPath));
      const baseCmd = ((runFn === null) ? [exePath] : [exePath, "--call", runFn]);
      const cmd0 = xacAppendRunFlags(baseCmd, opts);
      const cmd1 = (al_truthy(needQemu) ? cons(qbin, cmd0) : cmd0);
      const acrW = (opts.get("acr-workers") ?? null);
      const cmd = (
        (!(acrW === null))
          ? cons(
            "/bin/sh",
            cons(
              "-c",
              cons(
                "ALIEN_ACR_WORKERS=\"$1\"; shift; export ALIEN_ACR_WORKERS; exec \"$@\"",
                cons("alien-acr", cons(acrW, cmd1))
              )
            )
          )
          : cmd1
      );
      const ex = sysExec(cmd, "");
      const rc = nth(0n, ex);
      const out = nth(1n, ex);
      const err = nth(2n, ex);
      const nrc = xacNormRc(rc);
      if (al_truthy((opts.get("json") ?? null))) {
        if ((rc === 0n)) {
          print(
            bytesConcat(
              [
                "{\"ok\":true,\"stage\":\"run\",\"bin\":",
                xacJsonStr((al_truthy(tmpBin) ? "" : binPath)),
                ",\"backend\":",
                xacJsonStr(usedBackend),
                ",\"stdout\":",
                xacJsonStr(out),
                ",\"stderr\":",
                xacJsonStr(err),
                ",\"rc\":0,\"ms\":",
                xacFormatMs((sysTimeNs() - t0)),
                "}"
              ]
            )
          );
        } else {
          xacEmitJsonErr("run", xacPickErrMsg(out, err, "program exited with non-zero status"), nrc, t0);
        }
      } else {
        xacForwardIo(out, err);
      }
      if (al_truthy(tmpBin)) {
        xacSafeUnlink(binPath);
      }
      return nrc;
    }
  }
}

/** Check whether --acr builds an object: Apple Mach-O, Android ELF64, or an x86-64-linux / aarch64-linux ELF64 object. */
/** @param {XacOpts} opts @returns {boolean} */
function xacAcrObjTargetP(opts) {
  return al_or(
    xacAppleTargetP(opts),
    () => al_or(
      xacAndroidTargetP(opts),
      () => (
        al_truthy(al_or(xacEffectiveLibP(opts), () => xacObjModeP(opts)))
          ? (al_equal(xacTargetName(opts), "x86-64-linux") ? true : xacA64TargetP(opts))
          : null
      )
    )
  );
}

/** Object format named in --acr object diagnostics ("a Mach-O" on Apple, "an ELF64" on Android). */
/** @param {XacOpts} opts @returns {string} */
function xacAcrObjKind(opts) {
  if (al_truthy(xacAppleTargetP(opts))) {
    return "a Mach-O";
  } else {
    return "an ELF64";
  }
}

/**
 * Compiler argv for an Apple or Android --acr object: the AArch64 ACR object compiler (Mach-O with the kqueue reactor on
 * Apple, ELF64 with the Linux epoll reactor and Bionic pthreads on aarch64-linux-android) or the tc-r15 x86-64 ACR
 * object compiler (x86-64-linux-android). iOS targets always build a library, like the stock object path.
 */
/** @param {XacOpts} opts @param {string} compiler @param {string} objPath @returns {XacStrlist} */
function xacAppleAcrObjArgv(opts, compiler, objPath) {
  const entry = (
    (al_equal(xacTargetName(opts), "x86-64-linux-android") ||
      al_equal(xacTargetName(opts), "x86-64-linux"))
      ? "xa-acr-compile-x64-obj-cli"
      : "xa-acr-compile-a64-obj-cli"
  );
  const rBase = reverse([compiler, "--call", entry]);
  const rTc = xacPushOptFlag(rBase, "--strict-types", (opts.get("strict-types") ?? null));
  const r0 = append([objPath, "--out-obj", xacTargetName(opts), "--target", "--"], rTc);
  const r1 = xacPushOptFlag(r0, "--lib", xacEffectiveLibP(opts));
  const r1f = xacPushOptFlag(r1, "--freestanding", (opts.get("freestanding") ?? null));
  const r2 = xacPushOptKv(r1f, "--lib-prefix", (opts.get("lib-prefix") ?? null));
  const r2a = xacPushOptKv(r2, "--gc-size", (opts.get("gc-size") ?? null));
  const r2b = xacPushOptKv(r2a, "--emit-header", (opts.get("emit-header") ?? null));
  const r2c = xacPushOptKv(r2b, "--emit-modulemap", (opts.get("emit-modulemap") ?? null));
  const r2s = xacPushOptFlag(r2c, "--strict-c-abi", (opts.get("strict-c-abi") ?? null));
  const lseF = (al_truthy(xacAnyA64TargetP(opts)) ? xacA64LseFlag(opts) : null);
  const dpF = (al_truthy(xacAnyA64TargetP(opts)) ? xacA64DotprodFlag(opts) : null);
  const r2d0 = ((!(lseF === null)) ? cons(lseF, r2s) : r2s);
  const r2d = ((!(dpF === null)) ? cons(dpF, r2d0) : r2d0);
  const fpc = (opts.get("fp-contract") ?? null);
  const r2e = ((fpc === null) ? r2d : cons(("--fp-contract=" + fpc), r2d));
  const r3 = cons(xacOptFlag(opts), r2e);
  const r4 = xacPushOptKv(r3, "--file", (opts.get("file") ?? null));
  return reverse(r4);
}

/** Build deterministic compiler argv for --out-obj compilation (and --link-* temp object emission). */
/** @param {XacOpts} opts @param {string} compiler @param {string} objPath @returns {XacStrlist} */
function xacObjCompileArgv(opts, compiler, objPath) {
  if ((al_truthy((opts.get("acr") ?? null)) && al_truthy(xacAcrObjTargetP(opts)))) {
    return xacAppleAcrObjArgv(opts, compiler, objPath);
  } else {
    return xacStockObjCompileArgv(opts, compiler, objPath);
  }
}

/** Build the stock-runtime compiler argv for --out-obj compilation. */
/** @param {XacOpts} opts @param {string} compiler @param {string} objPath @returns {XacStrlist} */
function xacStockObjCompileArgv(opts, compiler, objPath) {
  const r0 = reverse(
    [
      compiler,
      "--call",
      "xa-compile-air-obj-cli",
      "--",
      "--target",
      xacTargetName(opts),
      "--out-obj",
      objPath
    ]
  );
  const r1 = xacPushOptFlag(r0, "--lib", xacEffectiveLibP(opts));
  const r1f = xacPushOptFlag(r1, "--freestanding", (opts.get("freestanding") ?? null));
  const r1t = xacPushOptKv(r1f, "--lib-tc", (opts.get("lib-tc") ?? null));
  const r2 = xacPushOptKv(r1t, "--lib-prefix", (opts.get("lib-prefix") ?? null));
  const r3a = xacPushOptKv(r2, "--emit-header", (opts.get("emit-header") ?? null));
  const r3 = xacPushOptKv(r3a, "--emit-modulemap", (opts.get("emit-modulemap") ?? null));
  const r4 = xacPushOptKv(r3, "--minos", (opts.get("minos") ?? null));
  const r5 = xacPushOptKv(r4, "--sdk-version", (opts.get("sdk-version") ?? null));
  const r5a = xacPushOptKv(r5, "--gc-size", (opts.get("gc-size") ?? null));
  const r6 = cons(xacOptFlag(opts), r5a);
  const r7 = xacPushOptKv(r6, "--caps", (opts.get("caps") ?? null));
  const r8 = (al_truthy((opts.get("no-typecheck") ?? null)) ? cons("--no-typecheck", r7) : (al_truthy((opts.get("strict-types") ?? null)) ? cons("--strict-types", r7) : r7));
  const r9 = cons((al_truthy((opts.get("no-shake") ?? null)) ? "--no-shake" : "--shake"), r8);
  const r10 = xacPushOptFlag(
    xacPushOptFlag(
      xacPushOptFlag(
        xacPushOptFlag(r9, "--strict-c-abi", (opts.get("strict-c-abi") ?? null)),
        "--win64-leaf-tier2",
        (opts.get("win64-leaf-tier2") ?? null)
      ),
      "--check-contracts",
      (opts.get("check-contracts") ?? null)
    ),
    "--verify-ir",
    (opts.get("verify-ir") ?? null)
  );
  const lseF = xacA64LseFlag(opts);
  const dpF = xacA64DotprodFlag(opts);
  const r10l = ((!(lseF === null)) ? cons(lseF, r10) : r10);
  const r10a = xacPushWasmFlags(opts, ((!(dpF === null)) ? cons(dpF, r10l) : r10l));
  const fpc = (opts.get("fp-contract") ?? null);
  const r10b = ((fpc === null) ? r10a : cons(("--fp-contract=" + fpc), r10a));
  const man = (opts.get("manifest") ?? null);
  const r10c = xacPushOptKv(
    xacPushOptKv(r10b, "--mod-cache", (opts.get("_mc-dir") ?? null)),
    "--mod-cache-comp-fp",
    (opts.get("_mc-comp-fp") ?? null)
  );
  const r11 = (
    (!(man === null))
      ? xacPushOptKv(r10c, "--aln-manifest", man)
      : xacPushOptKv(r10c, "--file", (opts.get("file") ?? null))
  );
  return reverse(xacDebugObjFlags((opts.get("debug-parts") ?? null), r11));
}

/** Prefix each item in a reversed list with pfx in original CLI order (e.g. "-L" or "-l"). */
/** @param {XacStrlist} items @param {string} pfx @param {XacStrlist} acc @returns {XacStrlist} */
function xacPrefixLinkArgsLoop(items, pfx, acc) {
  if ((items === null)) {
    return acc;
  } else {
    return xacPrefixLinkArgsLoop(tail(items), pfx, cons((pfx + head(items)), acc));
  }
}

/** Locate a host linking tool (cc or ar) in vetted system/user directories, returning its path or nil. */
/** @param {string} name @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFindHostBin(name) {
  return xacJitFindQemuOne(name);
}

/** Return the Android NDK clang driver name for the selected target and --android-api (e.g. aarch64-linux-android26-clang). */
/** @param {XacOpts} opts @returns {string} */
function xacAndroidClangName(opts) {
  const arch = (al_equal((opts.get("target") ?? null), "x86-64-linux-android") ? "x86_64" : "aarch64");
  return (arch + "-linux-android" + xacAndroidApi(opts) + "-clang");
}

/** Probe one NDK root env var for toolchains/llvm/prebuilt/linux-x86_64/bin/<name>, returning a vetted path or nil. */
/** @param {string} var_ @param {string} name @caps (!fs-ro !exec !try) @returns {unknown} */
function xacNdkEnvProbe(var_, name) {
  const root = xacGetenv(var_);
  if (((root === null) || (al_len(root) === 0n) || (!al_truthy(xacAbsPathP(root))))) {
    return null;
  } else {
    const p = xacPathJoin(root, ("toolchains/llvm/prebuilt/linux-x86_64/bin/" + name));
    if ((al_truthy(xacRegularFileP(p)) && al_truthy(xacExecutableP(p)))) {
      return p;
    } else {
      return null;
    }
  }
}

/** Locate the Android NDK clang driver via ANDROID_NDK_HOME/ANDROID_NDK_ROOT/ANDROID_NDK or vetted PATH dirs. */
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFindAndroidClang(opts) {
  const name = xacAndroidClangName(opts);
  const p1 = xacNdkEnvProbe("ANDROID_NDK_HOME", name);
  const p2 = ((p1 === null) ? xacNdkEnvProbe("ANDROID_NDK_ROOT", name) : p1);
  const p3 = ((p2 === null) ? xacNdkEnvProbe("ANDROID_NDK", name) : p2);
  if ((p3 === null)) {
    return xacFindHostBin(name);
  } else {
    return p3;
  }
}

/** Locate a Windows COFF linker (lld-link preferred, then link.exe), returning its path or nil. */
/** @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFindWinLinker() {
  const l1 = xacFindHostBin("lld-link");
  if ((l1 === null)) {
    return xacFindHostBin("link.exe");
  } else {
    return l1;
  }
}

/** Return t when an archiver path names llvm-ar (so Apple archives get `--format=darwin` and a symbol table). */
/** @param {string} p @returns {boolean} */
function xacLlvmArPathP(p) {
  return al_bool((stringFind(p, "llvm-ar", 0n) >= 0n));
}

/**
 * Locate an archiver that writes a Darwin-format symbol table for Apple --link-staticlib: $LLVM_AR (absolute llvm-ar),
 * llvm-ar in vetted dirs, else the host BSD ar only on a macOS host; nil when none qualifies (GNU ar cannot index Mach-O).
 */
/** @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFindAppleAr() {
  const ev = xacGetenv("LLVM_AR");
  const p1 = (
    (stringp(ev) &&
      al_truthy(xacAbsPathP(ev)) &&
      al_truthy(xacLlvmArPathP(ev)) &&
      al_truthy(xacRegularFileP(ev)) &&
      al_truthy(xacExecutableP(ev)))
      ? ev
      : null
  );
  const p2 = ((p1 === null) ? xacFindHostBin("llvm-ar") : p1);
  if (((p2 === null) && al_truthy(xacHostDarwinP()))) {
    return xacFindHostBin("ar");
  } else {
    return p2;
  }
}

/** Return the active link mode label (link-staticlib, link-shared, link-exe) or nil. */
/** @param {XacOpts} opts @returns {unknown} */
function xacLinkMode(opts) {
  if ((!((opts.get("link-staticlib") ?? null) === null))) {
    return "link-staticlib";
  } else if ((!((opts.get("link-shared") ?? null) === null))) {
    return "link-shared";
  } else if ((!((opts.get("link-exe") ?? null) === null))) {
    return "link-exe";
  } else {
    return null;
  }
}

/** Shell-quote each argv entry in order for a copy-pasteable diagnostic command line. */
/** @param {XacStrlist} argv @param {XacStrlist} acc @returns {XacStrlist} */
function xacArgvQuoteLoop(argv, acc) {
  if ((argv === null)) {
    return reverse(acc);
  } else {
    return xacArgvQuoteLoop(tail(argv), cons(xacShQuote(head(argv)), acc));
  }
}

/** Render an argv list as a single shell-quoted command line for diagnostics. */
/** @param {XacStrlist} argv @returns {string} */
function xacArgvToCmdline(argv) {
  return stringJoin(xacArgvQuoteLoop(argv, null), " ");
}

/**
 * Check that the host or cross linker/archiver required by --link-exe/--link-shared/--link-staticlib exists.
 * Android needs the NDK clang driver and Windows needs lld-link/link.exe; missing tools fail with the exact command.
 */
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {XacResult<unknown>} */
function xacPreflightLinkTool(opts) {
  const mode = xacLinkMode(opts);
  const tgt = xacTargetName(opts);
  const dest = al_or(
    (opts.get("link-exe") ?? null),
    () => al_or((opts.get("link-shared") ?? null), () => (opts.get("link-staticlib") ?? null))
  );
  if ((mode === null)) {
    return cons(true, null);
  } else if ((al_equal(mode, "link-staticlib") && al_truthy(xacAppleTargetP(opts)))) {
    const ar = xacFindAppleAr();
    if ((ar === null)) {
      return cons(
        null,
        ("--link-staticlib for " + tgt + " requires llvm-ar (Darwin-format archive symbol table; GNU ar cannot index Mach-O):" + " set LLVM_AR=/abs/path/llvm-ar or install llvm-ar on PATH; exact command: " + xacArgvToCmdline(xacBuildHostLinkArgv(opts, "llvm-ar", "<staged>/out.o", dest)))
      );
    } else {
      return cons(true, ar);
    }
  } else if (al_equal(mode, "link-staticlib")) {
    const ar = xacFindHostBin("ar");
    if ((ar === null)) {
      return cons(null, "--link-staticlib requires host archiver 'ar' (not found on PATH)");
    } else {
      return cons(true, ar);
    }
  } else if (al_truthy(xacAndroidTargetP(opts))) {
    const name = xacAndroidClangName(opts);
    const cl = xacFindAndroidClang(opts);
    if ((cl === null)) {
      return cons(
        null,
        ("--" + mode + " for " + tgt + " requires Android NDK clang '" + name + "' (not found on PATH or under $ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin);" + " exact command: " + xacArgvToCmdline(xacBuildHostLinkArgv(opts, name, "<staged>/out.o", dest)))
      );
    } else {
      return cons(true, cl);
    }
  } else if (al_truthy(xacWindowsTargetP(opts))) {
    const ln = xacFindWinLinker();
    if ((ln === null)) {
      return cons(
        null,
        ("--" + mode + " for " + tgt + " requires lld-link or link.exe (not found on PATH);" + " exact command: " + xacArgvToCmdline(xacBuildHostLinkArgv(opts, "lld-link", "<staged>/out.obj", dest)))
      );
    } else {
      return cons(true, ln);
    }
  } else {
    const cc = (al_truthy(xacAppleTargetP(opts)) ? xacFindAppleCc() : xacFindHostBin("cc"));
    if ((cc === null)) {
      return cons(null, ("--" + mode + " requires host C compiler 'cc' (not found on PATH)"));
    } else {
      return cons(true, cc);
    }
  }
}

/**
 * Host C driver for Apple links: $CC when it names a vetted absolute executable or a bare tool name found by
 * `xac-find-host-bin` (as `cc` is), else `cc` (Apple clang on macOS; SDKROOT reaches it through the environment).
 */
// local
/** @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFindAppleCc() {
  const ev = xacGetenv("CC");
  const hit = (((ev === null) || (al_len(ev) === 0n) || al_truthy(xacHasBadPathCtrlP(ev))) ? null : (al_truthy(xacAbsPathP(ev)) ? (al_truthy(xacJitSafeExecP(ev)) ? ev : null) : ((stringFind(ev, "/", 0n) >= 0n) ? null : xacFindHostBin(ev))));
  if ((hit === null)) {
    return xacFindHostBin("cc");
  } else {
    return hit;
  }
}

/** Prefix each item in a reversed list with pfx and append sfx in original CLI order (Windows /libpath: and .lib). */
/** @param {XacStrlist} items @param {string} pfx @param {string} sfx @param {XacStrlist} acc @returns {XacStrlist} */
function xacWrapLinkArgsLoop(items, pfx, sfx, acc) {
  if ((items === null)) {
    return acc;
  } else {
    return xacWrapLinkArgsLoop(tail(items), pfx, sfx, cons((pfx + head(items) + sfx), acc));
  }
}

/** Build Windows lld-link/link.exe argv for a DLL (/dll /noentry) or console EXE against the staged COFF object. */
/** @param {XacOpts} opts @param {string} tool @param {string} objPath @param {string} outPath @returns {XacStrlist} */
function xacBuildWinLinkArgv(opts, tool, objPath, outPath) {
  const dirArgs = xacWrapLinkArgsLoop(al_map_get_or(opts, "link-dirs-rev", null), "/libpath:", "", null);
  const libArgs = xacWrapLinkArgsLoop(al_map_get_or(opts, "link-libs-rev", null), "", ".lib", null);
  const sysLibs = ["kernel32.lib", "ws2_32.lib", "bcrypt.lib"];
  const head_2 = (
    (!((opts.get("link-shared") ?? null) === null))
      ? [tool, "/nologo", "/dll", "/noentry", ("/out:" + outPath), objPath]
      : [tool, "/nologo", "/subsystem:console", ("/out:" + outPath), objPath]
  );
  return append(
    head_2,
    dirArgs,
    libArgs,
    sysLibs,
    ((!((opts.get("link-shared") ?? null) === null)) ? null : ["libcmt.lib"])
  );
}

/**
 * Build linker argv for --link-exe, --link-shared, or --link-staticlib against a staged object file
 * (host cc on Linux/Apple, NDK clang on Android, lld-link/link.exe on Windows, ar for static archives).
 */
/** @param {XacOpts} opts @param {string} tool @param {string} objPath @param {string} outPath @returns {XacStrlist} */
function xacBuildHostLinkArgv(opts, tool, objPath, outPath) {
  const dirArgs = xacPrefixLinkArgsLoop(al_map_get_or(opts, "link-dirs-rev", null), "-L", null);
  const libArgs = xacPrefixLinkArgsLoop(al_map_get_or(opts, "link-libs-rev", null), "-l", null);
  const apple = xacAppleTargetP(opts);
  const android = xacAndroidTargetP(opts);
  if (((!((opts.get("link-staticlib") ?? null) === null)) &&
    al_truthy(apple) &&
    al_truthy(xacLlvmArPathP(tool)))) {
    return [tool, "rcsD", "--format=darwin", outPath, objPath];
  } else if ((!((opts.get("link-staticlib") ?? null) === null))) {
    return [tool, "rcs", outPath, objPath];
  } else if (al_truthy(xacWindowsTargetP(opts))) {
    return xacBuildWinLinkArgv(opts, tool, objPath, outPath);
  } else if ((!((opts.get("link-shared") ?? null) === null))) {
    const head_2 = (al_truthy(apple) ? append([tool, "-dynamiclib"], xacDarwinLinkArchArgs(opts), [objPath]) : (al_truthy(android) ? append([tool, "-shared", objPath], xacAndroidSharedArgs(opts)) : append([tool, "-shared", objPath, "-pthread"], xacSonameArgs(opts))));
    return append(head_2, dirArgs, libArgs, (al_truthy(android) ? ["-llog", "-o", outPath] : ["-o", outPath]));
  } else {
    const head_2 = (al_truthy(apple) ? append([tool], xacDarwinLinkArchArgs(opts), [objPath]) : (al_truthy(android) ? [tool, objPath] : [tool, objPath, "-pthread"]));
    return append(
      head_2,
      dirArgs,
      libArgs,
      ["-o", outPath],
      (al_truthy(xacDarwinTargetP(opts)) ? ["-lpthread", "-lm"] : null)
    );
  }
}

/** Return the final path component of a POSIX path (the whole path when it has no slash). */
// local
/** @param {string} path @returns {string} */
function xacPathBasename(path) {
  return al_sub(path, al_wrap((xacLastSlash(path, al_wrap((al_len(path) - 1n))) + 1n)), al_len(path));
}

/** Return t when every byte from i on is in the portable DT_SONAME set [A-Za-z0-9._+-] (no '/', ',', blanks or controls). */
// local
/** @param {string} s @param {bigint} i @returns {boolean} */
function xacSonameCharsOkP(s, i) {
  if ((i >= al_len(s))) {
    return true;
  } else {
    const c = al_at(s, i);
    if ((((c >= 48n) && (c <= 57n)) ||
      ((c >= 65n) && (c <= 90n)) ||
      ((c >= 97n) && (c <= 122n)) ||
      (c === 46n) ||
      (c === 95n) ||
      (c === 43n) ||
      (c === 45n))) {
      return xacSonameCharsOkP(s, al_wrap((i + 1n)));
    } else {
      return null;
    }
  }
}

/**
 * DT_SONAME of an ELF --link-shared output: --soname when given, else the --link-shared basename on Android
 * (Bionic's loader and Gradle jniLibs resolve libraries by soname); nil when the link sets no soname.
 */
/** @param {XacOpts} opts @returns {unknown} */
function xacLinkSoname(opts) {
  const explicit = (opts.get("soname") ?? null);
  const dest = (opts.get("link-shared") ?? null);
  if ((!(explicit === null))) {
    return explicit;
  } else if (((!(dest === null)) && al_truthy(xacAndroidTargetP(opts)))) {
    return xacPathBasename(dest);
  } else {
    return null;
  }
}

/**
 * Diagnostic for an unusable --soname (or derived Android soname), or nil: it needs an ELF --link-shared output
 * and 1..255 portable bytes other than "." and "..".
 */
/** @param {XacOpts} opts @returns {unknown} */
function xacSonameErr(opts) {
  const so = xacLinkSoname(opts);
  const explicit = al_bool((!((opts.get("soname") ?? null) === null)));
  if ((al_truthy(explicit) && ((opts.get("link-shared") ?? null) === null))) {
    return "--soname requires --link-shared";
  } else if ((al_truthy(explicit) &&
    (al_truthy(xacAppleTargetP(opts)) ||
      al_truthy(xacWindowsTargetP(opts)) ||
      al_truthy(xacWasmTargetP(opts))))) {
    return "--soname applies only to ELF (Linux / Android) --link-shared outputs";
  } else if ((so === null)) {
    return null;
  } else if (((al_len(so) === 0n) ||
    (al_len(so) > 255n) ||
    al_equal(so, ".") ||
    al_equal(so, "..") ||
    (!(al_truthy(xacSonameCharsOkP(so, 0n)))))) {
    return ("invalid " + (al_truthy(explicit) ? "--soname" : "Android soname derived from the --link-shared file name") + " value: '" + so + "' (expected 1..255 bytes of [A-Za-z0-9._+-]" + (al_truthy(explicit) ? ")" : "; pass --soname <name>)"));
  } else {
    return null;
  }
}

/** `-Xlinker -soname -Xlinker <name>` (the -Wl, form would split a name on commas), or nil without a soname. */
// local
/** @param {XacOpts} opts @returns {XacStrlist} */
function xacSonameArgs(opts) {
  const so = xacLinkSoname(opts);
  if ((so === null)) {
    return null;
  } else {
    return ["-Xlinker", "-soname", "-Xlinker", so];
  }
}

/**
 * Android .so hardening flags: DT_SONAME, a non-executable PT_GNU_STACK and a hard link error on any text
 * relocation (DF_TEXTREL), which Android 6.0+ refuses to load for 64-bit libraries.
 */
// local
/** @param {XacOpts} opts @returns {XacStrlist} */
function xacAndroidSharedArgs(opts) {
  return append(xacSonameArgs(opts), ["-Wl,-z,noexecstack", "-Wl,-z,text"]);
}

/**
 * clang driver flags pinning a macOS link to arm64 and to the object's LC_BUILD_VERSION minos (--minos, else 14.0), so
 * ld64 never warns that the object targets a newer macOS than the link; iOS links keep the toolchain defaults.
 */
// local
/** @param {XacOpts} opts @returns {XacStrlist} */
function xacDarwinLinkArchArgs(opts) {
  if (al_truthy(xacDarwinTargetP(opts))) {
    return ["-arch", "arm64", ("-mmacosx-version-min=" + al_map_get_or(opts, "minos", "14.0"))];
  } else {
    return null;
  }
}

/** Return the staged object filename matching the target's object format (out.o, out.obj, or out.wasm). */
/** @param {XacOpts} opts @returns {string} */
function xacStagedObjName(opts) {
  if (al_truthy(xacWindowsTargetP(opts))) {
    return "out.obj";
  } else if (al_truthy(xacWasmTargetP(opts))) {
    return "out.wasm";
  } else {
    return "out.o";
  }
}

/** Print the exact Android NDK / Windows cross-link command line to stderr before running it (skipped under --json). */
/** @param {XacOpts} opts @param {XacStrlist} argv @caps (!io !fs) @returns {unknown} */
function xacEchoCrossLinkCmd(opts, argv) {
  if ((((opts.get("json") ?? null) === null) &&
    ((opts.get("link-staticlib") ?? null) === null) &&
    (al_truthy(xacAndroidTargetP(opts)) || al_truthy(xacWindowsTargetP(opts))))) {
    return xacWriteStderr(("xa_cli: link: " + xacArgvToCmdline(argv) + "\n"));
  } else {
    return null;
  }
}

/**
 * Compile to a staged .o file and either publish --out-obj or invoke host cc/ar for --link-exe/--link-shared/--link-staticlib.
 * A native macOS `darwin-tmp-link` build links into a private temporary directory that is removed afterwards.
 */
/** @param {XacOpts} opts @param {string} compiler @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoCompileObj(opts, compiler, t0) {
  if (al_truthy((opts.get("darwin-tmp-link") ?? null))) {
    return xacLetOkWith(
      e(xacErrOpts(opts, "compile", e, 1n, t0)),
      dir(xacMktempDir("xa_cli_bin"))(),
      (() => {
        const rc = xacDoCompileObjAt(mapPut(opts, "link-exe", xacPathJoin(dir, "a.out")), compiler, t0);
        xacRmTempDir(dir);
        return rc;
      })()
    );
  } else {
    return xacDoCompileObjAt(opts, compiler, t0);
  }
}

/** Host dsymutil tool for Apple `-g` links: `$DSYMUTIL` when vetted, else `dsymutil` on PATH. */
// local
/** @caps (!fs-ro !exec !try) @returns {unknown} */
function xacFindAppleDsymutil() {
  const ev = xacGetenv("DSYMUTIL");
  const hit = (((ev === null) || (al_len(ev) === 0n) || al_truthy(xacHasBadPathCtrlP(ev))) ? null : (al_truthy(xacAbsPathP(ev)) ? (al_truthy(xacJitSafeExecP(ev)) ? ev : null) : ((stringFind(ev, "/", 0n) >= 0n) ? null : xacFindHostBin(ev))));
  if ((hit === null)) {
    return xacFindHostBin("dsymutil");
  } else {
    return hit;
  }
}

/** Preflight `dsymutil` when Apple `-g` linking needs `.dSYM` bundle generation before deleting the temp `.o`. */
// local
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {XacResult<unknown>} */
function xacPreflightAppleDsymutil(opts) {
  if ((!al_truthy(xacAppleDebugLinkP(opts)))) {
    return cons(true, null);
  } else {
    const ds = xacFindAppleDsymutil();
    if ((ds === null)) {
      return cons(
        null,
        ("-g with --" + al_or(xacLinkMode(opts), () => "link-exe") + " on Apple targets requires 'dsymutil' to generate <out>.dSYM" + " (not found on PATH; install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)")
      );
    } else {
      return cons(true, ds);
    }
  }
}

/** True when `path` exists as a symbolic link (via `lstat`, S_IFLNK = 0120000 = 40960). */
// local
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xacAppleSymlinkP(path) {
  const lst = xacTryLstat(path);
  return (al_bool((!(lst === null))) && al_bool(((nth(2n, lst) & 61440n) === 40960n)));
}

/** Run `dsymutil` into private `tmp-dir` while `staged-obj` exists, guard leading-`-` paths and symlinks, and publish atomically. */
// local
/** @param {XacOpts} opts @param {string} dsymutil @param {string} dest @param {string} stagedObj @param {string} tmpDir @param {boolean} emitOk @param {boolean} willRun @param {boolean} tmpLink @param {string} bname @param {string} lerr @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacFinishAppleDsym(opts, dsymutil, dest, stagedObj, tmpDir, emitOk, willRun, tmpLink, bname, lerr, t0) {
  const dsymOut = (dest + ".dSYM");
  const stagedDsym = xacPathJoin(tmpDir, "out.dSYM");
  const destArg = (((al_len(dest) > 0n) && (al_at(dest, 0n) === 45n)) ? ("./" + dest) : dest);
  if (al_truthy(xacAppleSymlinkP(dsymOut))) {
    xacSafeUnlink(stagedObj);
    xacRmTempDir(tmpDir);
    xacSafeUnlink(dest);
    return xacErrOpts(opts, "compile", ("refusing symlinked dSYM output: " + dsymOut), 1n, t0);
  } else {
    const dex = sysExec([dsymutil, destArg, "-o", stagedDsym], "");
    const drc = nth(0n, dex);
    const dout = nth(1n, dex);
    const derr = nth(2n, dex);
    xacSafeUnlink(stagedObj);
    if ((!(drc === 0n))) {
      xacRmTempDir(tmpDir);
      xacSafeUnlink(dest);
      return xacEmitBuildFail(opts, dout, derr, drc, "dsymutil failed", t0);
    } else if ((xacTryStat(stagedDsym) === null)) {
      xacRmTempDir(tmpDir);
      xacSafeUnlink(dest);
      return xacErrOpts(opts, "compile", ("dsymutil did not produce expected bundle: " + dsymOut), 1n, t0);
    } else if (al_truthy(xacAppleSymlinkP(dsymOut))) {
      xacRmTempDir(tmpDir);
      xacSafeUnlink(dest);
      return xacErrOpts(opts, "compile", ("refusing symlinked dSYM output: " + dsymOut), 1n, t0);
    } else {
      if ((!(xacTryLstat(dsymOut) === null))) {
        xacRmTempDir(dsymOut);
      }
      const pubOk = sysRename(stagedDsym, dsymOut);
      xacRmTempDir(tmpDir);
      if ((!al_truthy(pubOk))) {
        xacSafeUnlink(dest);
        return xacErrOpts(opts, "compile", ("could not publish dSYM bundle: " + dsymOut), 1n, t0);
      } else {
        if (al_truthy(emitOk)) {
          xacEmitBuildOk(opts, dest, bname, lerr, t0);
        }
        if (al_truthy(willRun)) {
          return xacRunBuilt(opts, dest, tmpLink, bname, t0);
        } else {
          return 0n;
        }
      }
    }
  }
}

/**
 * `xac-do-compile-obj` for a resolved destination: a temporary macOS link runs only under --run or --acr (like the
 * Linux temporary ELF), prints no build line, and its executable is unlinked after the run.
 */
// local
/** @param {XacOpts} opts @param {string} compiler @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoCompileObjAt(opts, compiler, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "compile", e, 1n, t0)),
    linkTool(xacPreflightLinkTool(opts))(dsymutilTool(xacPreflightAppleDsymutil(opts))),
    (() => {
      const outObj = (opts.get("out-obj") ?? null);
      const linkExe = (opts.get("link-exe") ?? null);
      const linkShared = (opts.get("link-shared") ?? null);
      const linkStatic = (opts.get("link-staticlib") ?? null);
      const dest = (
        al_truthy(outObj)
          ? outObj
          : (al_truthy(linkExe) ? linkExe : (al_truthy(linkShared) ? linkShared : linkStatic))
      );
      const tmpLink = al_bool((!((opts.get("darwin-tmp-link") ?? null) === null)));
      const willRun = (
        (!(linkExe === null))
          ? (
            (!((opts.get("run") ?? null) === null))
              ? true
              : (al_truthy(tmpLink) ? al_bool((!((opts.get("acr") ?? null) === null))) : null)
          )
          : null
      );
      const emitOk = (al_truthy((opts.get("json") ?? null)) ? al_bool((!al_truthy(willRun))) : (al_truthy(tmpLink) ? null : true));
      return xacLetOkWith(
        e(xacErrOpts(opts, "compile", e, 1n, t0)),
        tmpDir(xacBuildStagingDir(dest))(),
        (() => {
          const stagedObj = xacPathJoin(tmpDir, xacStagedObjName(opts));
          const cmd = xacObjCompileArgv((
            al_truthy((opts.get("debug-info") ?? null))
              ? mapPut(opts, "debug-parts", xacDebugParts(opts, compiler))
              : opts
          ), compiler, stagedObj);
          const ex = sysExec(cmd, "");
          const rc = nth(0n, ex);
          const out = nth(1n, ex);
          const err = nth(2n, ex);
          if ((!(rc === 0n))) {
            xacRmTempDir(tmpDir);
            return xacEmitBuildFail(opts, out, err, rc, "compiler failed", t0);
          } else if ((!al_truthy(xacRegularFileP(stagedObj)))) {
            xacRmTempDir(tmpDir);
            if (al_truthy((opts.get("json") ?? null))) {
              return xacEmitJsonErr("compile", xacPickErrMsg(out, err, "compiler produced no object output"), 1n, t0);
            } else {
              xacForwardIo(out, err);
              return xacErr("compiler produced no object output");
            }
          } else if ((!(outObj === null))) {
            const pubOk = sysRename(stagedObj, outObj);
            xacRmTempDir(tmpDir);
            if ((!al_truthy(pubOk))) {
              return xacErrOpts(opts, "compile", ("could not publish output: " + outObj), 1n, t0);
            } else {
              if (al_truthy(emitOk)) {
                xacEmitBuildOk(opts, outObj, "obj", err, t0);
              }
              return 0n;
            }
          } else {
            const stagedLink = xacPathJoin(tmpDir, "out_linked");
            const lcmd = xacBuildHostLinkArgv(opts, linkTool, stagedObj, stagedLink);
            const _echo = xacEchoCrossLinkCmd(opts, lcmd);
            const lex = sysExec(lcmd, "");
            const lrc = nth(0n, lex);
            const lout = nth(1n, lex);
            const lerr = nth(2n, lex);
            const bname = ((!(linkStatic === null)) ? "link-staticlib" : ((!(linkShared === null)) ? "link-shared" : "link-exe"));
            const needDsym = al_bool((!(dsymutilTool === null)));
            if ((!al_truthy(needDsym))) {
              xacSafeUnlink(stagedObj);
            }
            if ((!(lrc === 0n))) {
              if (al_truthy(needDsym)) {
                xacSafeUnlink(stagedObj);
              }
              xacRmTempDir(tmpDir);
              return xacEmitBuildFail(opts, lout, lerr, lrc, (bname + " failed"), t0);
            } else if ((!al_truthy(xacRegularFileP(stagedLink)))) {
              if (al_truthy(needDsym)) {
                xacSafeUnlink(stagedObj);
              }
              xacRmTempDir(tmpDir);
              if (al_truthy((opts.get("json") ?? null))) {
                return xacEmitJsonErr("compile", xacPickErrMsg(lout, lerr, (bname + " produced no output")), 1n, t0);
              } else {
                xacForwardIo(lout, lerr);
                return xacErr((bname + " produced no output"));
              }
            } else if ((!(al_truthy(sysRename(stagedLink, dest))))) {
              if (al_truthy(needDsym)) {
                xacSafeUnlink(stagedObj);
              }
              xacRmTempDir(tmpDir);
              return xacErrOpts(opts, "compile", ("could not publish output: " + dest), 1n, t0);
            } else if (al_truthy(needDsym)) {
              return xacFinishAppleDsym(opts, dsymutilTool, dest, stagedObj, tmpDir, emitOk, willRun, tmpLink, bname, lerr, t0);
            } else {
              xacRmTempDir(tmpDir);
              if (al_truthy(emitOk)) {
                xacEmitBuildOk(opts, dest, bname, lerr, t0);
              }
              if (al_truthy(willRun)) {
                return xacRunBuilt(opts, dest, tmpLink, bname, t0);
              } else {
                return 0n;
              }
            }
          }
        })()
      );
    })()
  );
}

/** Allocate staging for a build: returns (cons t (vec tmp-dir staged-file)) or (cons nil err). */
// local
/** @param {XacOpts} opts @param {unknown} destination @param {unknown} xaoDestination @caps (!fs !exec !try) @returns {XacResult<unknown>} */
function xacAllocBuildStage(opts, destination, xaoDestination) {
  if (al_truthy(xaoDestination)) {
    return cons(true, [null, null]);
  } else if (((!(destination === null)) &&
    ((opts.get("xao-cache") ?? null) === null) &&
    (!al_truthy(xacFastEligibleP(opts))))) {
    const stageDir = xacDirname(destination);
    const sf = xacAllocStagingFile(stageDir, "");
    if ((pairp(sf) && al_eq(head(sf), sym("file")))) {
      return cons(true, [null, tail(sf)]);
    } else {
      const dr = xacBuildStagingDir(destination);
      if (al_truthy(head(dr))) {
        return cons(true, [tail(dr), null]);
      } else {
        return dr;
      }
    }
  } else {
    const dr = xacBuildStagingDir(destination);
    if (al_truthy(head(dr))) {
      return cons(true, [tail(dr), null]);
    } else {
      return dr;
    }
  }
}

/** Stage and execute the selected build (freestanding, object/link, ACR, XAO, AArch64, fast daemon, or cold x86-64) and optionally run it. */
/** @param {XacOpts} opts @param {string} compiler @param {string} selfDir @param {bigint} t0 @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDoCompileWith(opts, compiler, selfDir, t0) {
  if (al_truthy(xacFreestandingTargetP(opts))) {
    return xacDispatchFreestanding(opts, selfDir, t0);
  } else if (al_truthy(xacObjModeP(opts))) {
    return xacDoCompileObj(opts, compiler, t0);
  } else {
    const destination = (opts.get("bin") ?? null);
    const xaoDestination = (al_truthy((opts.get("xao-cache") ?? null)) ? destination : null);
    return xacLetOkWith(
      e(xacErrOpts(opts, "compile", e, 1n, t0)),
      (stage(xacAllocBuildStage(opts, destination, xaoDestination)))(),
      (() => {
        const tmpDir = al_at(stage, 0n);
        const stagedFile = al_at(stage, 1n);
        const staged = (
          al_truthy(xaoDestination)
            ? xaoDestination
            : (al_truthy(stagedFile) ? stagedFile : xacPathJoin(tmpDir, "out_bin"))
        );
        const fastStaged = (al_truthy(tmpDir) ? xacPathJoin(tmpDir, "out_fast") : null);
        const willRun = (
          (!((opts.get("run") ?? null) === null))
            ? true
            : (al_truthy((opts.get("acr") ?? null)) ? al_bool((destination === null)) : null)
        );
        const emitOk = (al_truthy((opts.get("check-only") ?? null)) ? null : (al_truthy((opts.get("json") ?? null)) ? al_bool((!al_truthy(willRun))) : ((al_truthy((opts.get("acr") ?? null)) && (destination === null)) ? null : true)));
        const res = (al_truthy((opts.get("xao-cache") ?? null)) ? cons(xacBuildXao(opts, compiler, selfDir, staged, t0, emitOk), "xao") : ((al_truthy((opts.get("acr") ?? null)) && ((opts.get("acr-fastpath") ?? null) === null)) ? (() => {
          const bname = (al_truthy(xacA64TargetP(opts)) ? "acr-a64" : "acr");
          return cons(xacBuildElfAs(opts, compiler, staged, bname, t0, emitOk), bname);
        })() : (al_truthy(xacA64TargetP(opts)) ? cons(xacBuildElfAs(opts, compiler, staged, "aarch64", t0, emitOk), "aarch64") : ((al_truthy(xacFastEligibleP(opts)) && al_truthy(xacTryBuildFast(opts, compiler, fastStaged))) ? cons(xacFinishBuild(opts, fastStaged, "daemon", "", t0, emitOk), "daemon") : cons(xacBuildElf(opts, compiler, staged, t0, emitOk), "x86-64")))));
        const brc = head(res);
        const usedBackend = tail(res);
        if ((brc === -2n)) {
          const xfiles = (opts.get("xao-files") ?? null);
          const multiX = (pairp(xfiles) && pairp(tail(xfiles)));
          const fbFile = ((pairp(xfiles) && (!al_truthy(multiX))) ? head(xfiles) : (opts.get("file") ?? null));
          const fbOpts = mapPut(mapDel(mapDel(mapDel(mapDel(opts, "xao-cache"), "auto-xao"), "xao-files"), "xao-nan-fallback"), "file", fbFile);
          if ((!(tmpDir === null))) {
            xacRmTempDir(tmpDir);
          } else if ((!(stagedFile === null))) {
            const _ = xaTry(
              (() => {
                return sysUnlink(stagedFile);
              })
            );
            null;
          } else {
            null;
          }
          if (al_truthy(multiX)) {
            return xacDoCompileFile(fbOpts, fbFile, compiler, selfDir, t0);
          } else {
            return xacDoCompileWith(fbOpts, compiler, selfDir, t0);
          }
        } else {
          const runPath = (al_truthy(destination) ? destination : (al_equal(usedBackend, "daemon") ? fastStaged : staged));
          const rc = (
            (brc === 0n)
              ? xacRunBuilt(opts, runPath, al_bool((destination === null)), usedBackend, t0)
              : brc
          );
          if ((!(tmpDir === null))) {
            xacRmTempDir(tmpDir);
          } else if (((!(stagedFile === null)) && (!(brc === 0n)))) {
            const _ = xaTry(
              (() => {
                return sysUnlink(stagedFile);
              })
            );
            null;
          } else {
            null;
          }
          if (((rc === 0n) && al_truthy((opts.get("check-only") ?? null)))) {
            return xacEmitCheckOk(opts, t0);
          } else {
            return rc;
          }
        }
      })()
    );
  }
}

/** Report a successful --check-only compile (every front-end and back-end check passed; no artifact kept). */
// local
/** @param {XacOpts} opts @param {bigint} t0 @caps !io @returns {bigint} */
function xacEmitCheckOk(opts, t0) {
  const src = al_or(
    (opts.get("orig-file") ?? null),
    () => al_or((opts.get("file") ?? null), () => al_or((opts.get("manifest") ?? null), () => ""))
  );
  const ms = xacFormatMs((sysTimeNs() - t0));
  if (al_truthy((opts.get("json") ?? null))) {
    print(("{\"ok\":true,\"stage\":\"check\",\"file\":" + xacJsonStr(src) + ",\"ms\":" + ms + "}"));
  } else {
    print(("Checked " + src + " (no errors, no artifact) in " + ms + " ms"));
  }
  return 0n;
}

/** Remove the temporary optimized source file and temp directory produced by alien-opt. */
/** @param {unknown} optPair @caps (!fs !exec !try) */
function xacCleanupOptPair(optPair) {
  if ((!(optPair === null))) {
    xacSafeUnlink(tail(optPair));
    return xacRmTempDir(head(optPair));
  } else {
    return null;
  }
}

/** Run the proof-carrying E-Graph optimizer (alien-opt) into a private temp file before compilation or extraction. */
/** @param {XacOpts} opts @param {string} selfDir @param {string} srcPath @caps (!io !fs !exec !try) @returns {XacResult<unknown>} */
function xacRunEgraphOpt(opts, selfDir, srcPath) {
  return xacLetOk(
    (optBin(xacResolveOptBin(opts, selfDir)))(tmpDir(xacMktempDir("xa_cli_opt"))),
    (() => {
      const tmpOpt = xacPathJoin(tmpDir, "opt.aln");
      const lawsP = (opts.get("opt-laws") ?? null);
      const wantStats = (opts.get("opt-stats") ?? null);
      const r0 = reverse([optBin, "--file", srcPath, "--out", tmpOpt]);
      const r1 = ((wantStats === null) ? r0 : xacPushOptFlag(r0, "--stats", true));
      const r2 = ((lawsP === null) ? r1 : xacPushOptKv(r1, "--laws", lawsP));
      const cmd = reverse(r2);
      const ex = sysExec(cmd, "");
      const rc = nth(0n, ex);
      const out = nth(1n, ex);
      const err = nth(2n, ex);
      if ((!(rc === 0n))) {
        xacRmTempDir(tmpDir);
        if (((opts.get("json") ?? null) === null)) {
          xacForwardIo(out, err);
        }
        return cons(
          null,
          (
            al_truthy((opts.get("json") ?? null))
              ? xacPickErrMsg(out, err, "alien-opt failed")
              : "alien-opt failed"
          )
        );
      } else {
        if (((opts.get("json") ?? null) === null)) {
          if (al_truthy(wantStats)) {
            xacWriteStdout(out);
          }
          xacWriteStderr(err);
        }
        return cons(true, cons(tmpDir, tmpOpt));
      }
    })()
  );
}

/** Invoke alien-lean on a prepared source file with optional --out, --module, and --stats flags. */
/** @param {XacOpts} opts @param {string} selfDir @param {string} srcPath @param {string} origPath @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacRunLeanOn(opts, selfDir, srcPath, origPath, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "lean", e, 1n, t0)),
    (leanBin(xacResolveLeanBin(opts, selfDir)))(),
    (() => {
      const outP = (opts.get("lean-out") ?? null);
      const modP = (opts.get("lean-module") ?? null);
      const statsP = (opts.get("stats") ?? null);
      const r0 = reverse([leanBin, "--file", srcPath]);
      const r1 = ((outP === null) ? r0 : xacPushOptKv(r0, "--out", outP));
      const r2 = ((modP === null) ? r1 : xacPushOptKv(r1, "--module", modP));
      const r3 = ((statsP === null) ? r2 : xacPushOptFlag(r2, "--stats", true));
      const cmd = reverse(r3);
      const ex = sysExec(cmd, "");
      const rc = nth(0n, ex);
      const out = nth(1n, ex);
      const err = nth(2n, ex);
      const nrc = xacNormRc(rc);
      if (al_truthy((opts.get("json") ?? null))) {
        if ((rc === 0n)) {
          print(
            bytesConcat(
              [
                "{\"ok\":true,\"stage\":\"lean\",\"file\":",
                xacJsonStr(origPath),
                ",\"stdout\":",
                xacJsonStr(out),
                ",\"stderr\":",
                xacJsonStr(err),
                ",\"rc\":0,\"ms\":",
                xacFormatMs((sysTimeNs() - t0)),
                "}"
              ]
            )
          );
          return 0n;
        } else {
          return xacEmitJsonErr("lean", xacPickErrMsg(out, err, "alien-lean failed"), nrc, t0);
        }
      } else {
        xacForwardIo(out, err);
        return nrc;
      }
    })()
  );
}

/** Handle --lean mode: bypass hosted bundling under --alien-s, or bundle imports, expand macros, opt, and extract to Lean 4. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoLean(opts, selfDir, t0) {
  const fileP = (opts.get("file") ?? null);
  if (al_truthy((opts.get("alien-s") ?? null))) {
    return xacDoLeanAlienS(opts, selfDir, t0);
  } else if (al_truthy((opts.get("no-typecheck") ?? null))) {
    return xacErrOpts(
      opts,
      "lean",
      "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)",
      1n,
      t0
    );
  } else if (al_truthy(xacNonX64TargetP(opts))) {
    return xacErrOpts(
      opts,
      "lean",
      ("--lean does not support --target " + (opts.get("target") ?? null)),
      1n,
      t0
    );
  } else if ((fileP === null)) {
    return xacErrOpts(opts, "lean", "--lean requires --file <path>", 1n, t0);
  } else if ((!al_truthy(xacRegularFileP(fileP)))) {
    return xacErrOpts(opts, "lean", ("input file not found: " + fileP), 1n, t0);
  } else if ((!(xacValidateExpandOut(opts, (opts.get("lean-out") ?? null), "") === null))) {
    return xacErrOpts(opts, "lean", xacValidateExpandOut(opts, (opts.get("lean-out") ?? null), ""), 1n, t0);
  } else {
    return xacLetTagged(
      e(xacErrOpts(opts, "lean", e, 1n, t0)),
      sym("bundled"),
      workPath0,
      bpair,
      xacPrepareBundledFile(opts, fileP, selfDir),
      xacLetTagged(
        e(
          (() => {
            xacCleanupBundle(bpair);
            return xacErrOpts(opts, "lean", e, 1n, t0);
          })()
        ),
        sym("expanded"),
        workPath,
        mpair,
        xacMaybeExpandMacros(opts, selfDir, workPath0, bpair),
        (
          al_truthy((opts.get("opt") ?? null))
            ? xacLetOkWith(
              e(
                (() => {
                  xacCleanupMac(mpair);
                  xacCleanupBundle(bpair);
                  return xacErrOpts(opts, "opt", e, 1n, t0);
                })()
              ),
              (optPair(xacRunEgraphOpt(opts, selfDir, workPath)))(),
              (() => {
                const rc = xacRunLeanOn(opts, selfDir, tail(optPair), fileP, t0);
                xacCleanupOptPair(optPair);
                xacCleanupMac(mpair);
                xacCleanupBundle(bpair);
                return rc;
              })()
            )
            : (() => {
              const rc = xacRunLeanOn(opts, selfDir, workPath, fileP, t0);
              xacCleanupMac(mpair);
              xacCleanupBundle(bpair);
              return rc;
            })()
        )
      )
    );
  }
}

/** Invoke alien-render on a prepared source file to translate Alien into py, js, ts, rust, go, erl, cpp, or compact syntax. */
/** @param {XacOpts} opts @param {string} selfDir @param {string} srcPath @param {string} origPath @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacRunRenderOn(opts, selfDir, srcPath, origPath, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "render", e, 1n, t0)),
    (renderBin(xacResolveRenderBin(opts, selfDir)))(),
    (() => {
      const langP = (opts.get("render") ?? null);
      const outP = (opts.get("lean-out") ?? null);
      const annP = (opts.get("annotate") ?? null);
      const statsP = (opts.get("stats") ?? null);
      const r0 = reverse([renderBin, "--file", srcPath, "--lang", langP]);
      const r1 = ((outP === null) ? r0 : xacPushOptKv(r0, "--out", outP));
      const r2 = ((annP === null) ? r1 : xacPushOptFlag(r1, "--annotate", true));
      const r3 = ((statsP === null) ? r2 : xacPushOptFlag(r2, "--stats", true));
      const cmd = reverse(r3);
      const ex = sysExec(cmd, "");
      const rc = nth(0n, ex);
      const out = nth(1n, ex);
      const err = nth(2n, ex);
      const nrc = xacNormRc(rc);
      if (al_truthy((opts.get("json") ?? null))) {
        if ((rc === 0n)) {
          print(
            bytesConcat(
              [
                "{\"ok\":true,\"stage\":\"render\",\"file\":",
                xacJsonStr(origPath),
                ",\"lang\":",
                xacJsonStr(langP),
                ",\"stdout\":",
                xacJsonStr(out),
                ",\"stderr\":",
                xacJsonStr(err),
                ",\"rc\":0,\"ms\":",
                xacFormatMs((sysTimeNs() - t0)),
                "}"
              ]
            )
          );
          return 0n;
        } else {
          return xacEmitJsonErr("render", xacPickErrMsg(out, err, "alien-render failed"), nrc, t0);
        }
      } else {
        xacForwardIo(out, err);
        return nrc;
      }
    })()
  );
}

/** Handle --render mode: bundle imports, expand macros, optionally run alien-opt, and render to the target syntax. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoRender(opts, selfDir, t0) {
  const fileP = (opts.get("file") ?? null);
  if (al_truthy(xacNonX64TargetP(opts))) {
    return xacErrOpts(
      opts,
      "render",
      ("--render does not support --target " + (opts.get("target") ?? null)),
      1n,
      t0
    );
  } else if ((fileP === null)) {
    return xacErrOpts(opts, "render", "--render requires --file <path>", 1n, t0);
  } else if ((!al_truthy(xacRegularFileP(fileP)))) {
    return xacErrOpts(opts, "render", ("input file not found: " + fileP), 1n, t0);
  } else if ((!(xacValidateExpandOut(opts, (opts.get("lean-out") ?? null), "") === null))) {
    return xacErrOpts(opts, "render", xacValidateExpandOut(opts, (opts.get("lean-out") ?? null), ""), 1n, t0);
  } else {
    return xacLetTagged(
      e(xacErrOpts(opts, "render", e, 1n, t0)),
      sym("bundled"),
      workPath0,
      bpair,
      xacPrepareBundledFile(opts, fileP, selfDir),
      xacLetTagged(
        e(
          (() => {
            xacCleanupBundle(bpair);
            return xacErrOpts(opts, "render", e, 1n, t0);
          })()
        ),
        sym("expanded"),
        workPath,
        mpair,
        xacMaybeExpandMacros(opts, selfDir, workPath0, bpair),
        (
          al_truthy((opts.get("opt") ?? null))
            ? xacLetOkWith(
              e(
                (() => {
                  xacCleanupMac(mpair);
                  xacCleanupBundle(bpair);
                  return xacErrOpts(opts, "opt", e, 1n, t0);
                })()
              ),
              (optPair(xacRunEgraphOpt(opts, selfDir, workPath)))(),
              (() => {
                const rc = xacRunRenderOn(opts, selfDir, tail(optPair), fileP, t0);
                xacCleanupOptPair(optPair);
                xacCleanupMac(mpair);
                xacCleanupBundle(bpair);
                return rc;
              })()
            )
            : (() => {
              const rc = xacRunRenderOn(opts, selfDir, workPath, fileP, t0);
              xacCleanupMac(mpair);
              xacCleanupBundle(bpair);
              return rc;
            })()
        )
      )
    );
  }
}

/** Return true if a path is a symlink or not a regular file via sys-lstat (guards --fmt-in-place without forking). */
/** @param {unknown} path @caps (!fs-ro !try) @returns {boolean} */
function xacPathNotRegularP(path) {
  return (
    (path === null)
      ? true
      : (
        (al_len(path) === 0n)
          ? true
          : al_or(xacHasBadCtrlP(path), () => al_bool((!al_truthy(xacLstatRegularP(path)))))
      )
  );
}

/** Tail-recursively replace every occurrence of needle in text with repl. */
/** @param {string} text @param {string} needle @param {string} repl @param {bigint} pos @param {XacStrlist} acc @returns {string} */
function xacReplaceAllLoop(text, needle, repl, pos, acc) {
  const hit = stringFind(text, needle, pos);
  if ((hit < 0n)) {
    return bytesConcat(reverse(cons(al_sub(text, pos, al_len(text)), acc)));
  } else {
    return xacReplaceAllLoop(text, needle, repl, al_wrap((hit + al_len(needle))), cons(repl, cons(al_sub(text, pos, hit), acc)));
  }
}

/** Rewrite temporary snapshot paths back to the user's original filename in formatter diagnostics. */
/** @param {string} text @param {string} needle @param {string} repl @returns {string} */
function xacReplaceAll(text, needle, repl) {
  if (((al_len(needle) === 0n) || al_equal(needle, repl))) {
    return text;
  } else {
    return xacReplaceAllLoop(text, needle, repl, 0n, null);
  }
}

/** Handle --fmt / --fmt-in-place / --fmt-check: validate safety constraints and invoke alien-fmt with requested pass toggles. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoFmt(opts, selfDir, t0) {
  const fileP = (opts.get("file") ?? null);
  const origP = xacOrigLabel(opts, "file");
  const inPlace = (opts.get("fmt-in-place") ?? null);
  const checkOnly = (opts.get("fmt-check") ?? null);
  if ((fileP === null)) {
    return xacErrOpts(opts, "fmt", "--fmt requires --file <path>", 1n, t0);
  } else if ((al_truthy(inPlace) && al_truthy(checkOnly))) {
    return xacErrOpts(opts, "fmt", "--fmt-in-place and --fmt-check are mutually exclusive", 1n, t0);
  } else if ((al_truthy(inPlace) && (!((opts.get("orig-file") ?? null) === null)))) {
    return xacErrOpts(
      opts,
      "fmt",
      "--fmt-in-place requires a regular file path (not a pipe/fd stream)",
      1n,
      t0
    );
  } else if ((al_truthy(inPlace) && al_truthy(xacPathNotRegularP(fileP)))) {
    return xacErrOpts(
      opts,
      "fmt",
      ("--fmt-in-place refuses to overwrite symlink or non-regular file: " + origP),
      1n,
      t0
    );
  } else if ((!al_truthy(xacRegularFileP(fileP)))) {
    return xacErrOpts(opts, "fmt", ("input file not found: " + origP), 1n, t0);
  } else {
    const fres = xacResolveFmtBin(opts, selfDir);
    if ((head(fres) === null)) {
      return xacErrOpts(opts, "fmt", tail(fres), 1n, t0);
    } else {
      const fmtBin = tail(fres);
      const r0 = [fmtBin];
      const r1 = (al_truthy(inPlace) ? cons("-i", r0) : r0);
      const r2 = (al_truthy(checkOnly) ? cons("--check", r1) : r1);
      const r3 = (al_truthy((opts.get("no-letstar") ?? null)) ? cons("--no-letstar", r2) : r2);
      const r4 = (al_truthy((opts.get("no-thread") ?? null)) ? cons("--no-thread", r3) : r3);
      const r5 = (al_truthy((opts.get("no-cond") ?? null)) ? cons("--no-cond", r4) : r4);
      const r6 = (al_truthy((opts.get("no-and") ?? null)) ? cons("--no-and", r5) : r5);
      const cmd = reverse(cons(fileP, cons("--", r6)));
      const ex = sysExec(cmd, "");
      const rc = nth(0n, ex);
      const out = xacReplaceAll(nth(1n, ex), fileP, origP);
      const err = xacReplaceAll(nth(2n, ex), fileP, origP);
      const nrc = xacNormRc(rc);
      if (al_truthy((opts.get("json") ?? null))) {
        if ((rc === 0n)) {
          print(
            bytesConcat(
              [
                "{\"ok\":true,\"stage\":\"fmt\",\"file\":",
                xacJsonStr(origP),
                ",\"in_place\":",
                (al_truthy(inPlace) ? "true" : "false"),
                ",\"check\":",
                (al_truthy(checkOnly) ? "true" : "false"),
                ",\"stdout\":",
                xacJsonStr(out),
                ",\"stderr\":",
                xacJsonStr(err),
                ",\"rc\":0,\"ms\":",
                xacFormatMs((sysTimeNs() - t0)),
                "}"
              ]
            )
          );
          return 0n;
        } else {
          return xacEmitJsonErr("fmt", xacPickErrMsg(out, err, "alien-fmt failed"), nrc, t0);
        }
      } else {
        xacForwardIo(out, err);
        return nrc;
      }
    }
  }
}

/** Validate ownership/permissions along --xao-cache ancestors and atomically cache a SHA-256-keyed multi-file bundle; pgdecide/pgsafe stay byte-identical to the linker's self-contained xal-pgsafe-defs-script (Phase 22 runs them without the st prelude; no /usr/bin/getent, e.g. macOS, rejects). */
/** @param {unknown} xaoDir @param {string} bundleSrc @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacEnsureBundleCached(xaoDir, bundleSrc) {
  if (((xaoDir === null) || (al_len(xaoDir) === 0n) || al_truthy(xacHasBadPathCtrlP(xaoDir)))) {
    return cons(null, "invalid --xao-cache path");
  } else {
    const shit = xacPathSymlinkHit(xaoDir);
    if ((!(shit === null))) {
      return cons(null, ("Security error: refusing symlinked --xao-cache path: " + shit));
    } else {
      const script = ("set -eu; PATH=/usr/bin:/bin; umask 077; " + xacShPortableFns() + "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; " + "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; " + "cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; " + "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; " + "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; " + "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; " + "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$2; case $directory in /*) ;; *) exit 1;; esac; chk_pfx \"$directory\"; me=$(id -u); " + "pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; " + "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; " + "parent=$directory; while :; do " + "if [ -e \"$parent\" ]; then " + "owner=$(st %u -- \"$parent\"); [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; " + "mode=$(st %a -- \"$parent\"); " + "[ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pgsafe \"$parent\" \"$mode\"; fi; " + "[ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; " + "mkdir -p -- \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; _ua=$(st %u:%a -- \"$directory\"); { [ \"$_ua\" = \"$me:700\" ] || [ \"$_ua\" = \"$me:2700\" ]; }; " + "t=$(mktemp -- \"$directory/.bundle.XXXXXXXX\"); trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; " + "digest=$(sha256_ < \"$t\"); f=$directory/_bundle_${digest%% *}.aln; " + "if [ ! -L \"$f\" ] && [ -f \"$f\" ] && [ \"$(st %u:%a:%h -- \"$f\")\" = \"$me:600:1\" ] && cmp -s -- \"$t\" \"$f\"; then :; " + "else mv_t \"$t\" \"$f\"; fi; printf %s \"$f\"");
      const phys = xacRealpathMissing(xaoDir);
      const ex = (
        stringp(phys)
          ? sysExec(["/bin/sh", "-c", script, "_", xaoDir, phys], bundleSrc)
          : [1n, "", ""]
      );
      if ((head(ex) === 0n)) {
        return cons(true, head(tail(ex)));
      } else {
        return cons(null, ("Cannot prepare source bundle in private XAO cache: " + xaoDir));
      }
    }
  }
}

