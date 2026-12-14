// [Alien pure view (js) | 76 fns, 0 structs | 30 effectful]
// effects: sys-exec=2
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

/** Return true iff source text src contains none of the conservative actor/import/socket needles. */
/** @param {string} src @param {XacStrlist} needles @returns {boolean} */
function xacAcrNoNeedlesP(src, needles) {
  if ((needles === null)) {
    return true;
  } else if ((stringFind(src, head(needles), 0n) >= 0n)) {
    return null;
  } else {
    return xacAcrNoNeedlesP(src, tail(needles));
  }
}

/**
 * Conservatively check whether single-file source path is strictly actor-free for stock delegation under --acr.
 * The reader folds ASCII case in every symbol (`SPAWN`, `|Import|` and `DefMacro` name the lowercase forms), so the
 * lowercase needles are matched against an ASCII-lowercased copy of the source.
 */
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xacAcrSourceActorFreeP(path) {
  const r = xaTry(
    (() => {
      return readFile(path);
    })
  );
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return null;
  } else {
    return xacAcrNoNeedlesP(stringDowncase(al_at(r, 1n)), [
      "import",
      "load",
      "include",
      "require",
      "defmacro",
      "spawn",
      "self",
      "send",
      "recv",
      "receive",
      "monitor",
      "!actors",
      "supervisor",
      "link",
      "unlink",
      "trap-exit",
      "exit-actor",
      "epoll",
      "__acr",
      "acr-",
      "acr_",
      "unix-",
      "node-",
      "future",
      "pmap",
      "pfold",
      "par-run",
      "par-let",
      "proc-",
      "sys-exec",
      "read-line",
      "mmap-file",
      "xa-jit"
    ]);
  }
}

/** Extract canonical manifest-safe file paths from resolved `(path . src)` pairs, returning nil if any path has CR/LF. */
// local
/** @param {readonly XacStrpair[]} pairs @param {XacStrlist} acc @caps (!fs-ro !exec !try) @returns {unknown} */
function xacXaoPairPathsLoop(pairs, acc) {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const raw = head(head(pairs));
    const p = al_or(xacRealpath(raw), () => raw);
    if (((stringFind(p, "\n", 0n) >= 0n) || (stringFind(p, "\r", 0n) >= 0n))) {
      return null;
    } else {
      return xacXaoPairPathsLoop(tail(pairs), cons(p, acc));
    }
  }
}

/** Ordered list of all output-affecting option keys hashed into `--mod-cache` Layer-3 keys. */
// local
/** @returns {XacStrlist} */
function xacMcHashedOptKeys() {
  return [
    "target",
    "o0",
    "o2",
    "opt-size",
    "o1-set",
    "shake",
    "no-shake",
    "caps",
    "pure",
    "strict-types",
    "no-typecheck",
    "strict-c-abi",
    "win64-leaf-tier2",
    "check-contracts",
    "lib",
    "lib-prefix",
    "lib-tc",
    "freestanding",
    "minos",
    "sdk-version",
    "android-api",
    "a64-lse",
    "a64-dotprod",
    "gc-size",
    "gc-max-heap",
    "fp-contract",
    "acr",
    "runtime-set",
    "acr-coop",
    "acr-rt-qos",
    "acr-workers",
    "no-actor-fastpath",
    "acr-fastpath",
    "opt",
    "opt-laws",
    "opt-bin",
    "trace",
    "wasm-no-eh",
    "wasm-no-simd",
    "wasm-no-tail-call",
    "wasm-compact",
    "wasm-strip",
    "wasm-import-memory",
    "wasm-embedded",
    "wasm-min-pages",
    "wasm-max-pages",
    "wasm-stack-size"
  ];
}

/** Driver/routing option keys that do not alter compiled output bytes (safe to ignore in Layer-3 keys). */
// local
/** @returns {XacStrlist} */
function xacMcDriverOptKeys() {
  return [
    "file",
    "bin",
    "out-obj",
    "mod-cache",
    "lib-dir",
    "compiler",
    "json",
    "no-macro-cache",
    "fast",
    "native",
    "orig-file",
    "target-set",
    "_mc-dir",
    "_mc-comp-fp"
  ];
}

/** Deny-by-default check: every active option in `opts` must be explicitly allowlisted for Layer-3 caching. */
// local
/** @param {XacOpts} opts @param {XacStrlist} ks @param {XacStrlist} hashed @param {XacStrlist} driver @returns {boolean} */
function xacMcOptsAllowedLoop(opts, ks, hashed, driver) {
  if ((ks === null)) {
    return true;
  } else {
    const k = head(ks);
    if (((opts.get(k) ?? null) === null)) {
      return xacMcOptsAllowedLoop(opts, tail(ks), hashed, driver);
    } else if ((al_truthy(xacStrListContainsP(hashed, k)) || al_truthy(xacStrListContainsP(driver, k)))) {
      return xacMcOptsAllowedLoop(opts, tail(ks), hashed, driver);
    } else {
      return null;
    }
  }
}

/** True when `opts` is a pure single-output build with only allowlisted keys (fails closed on `--opt-stats`, `--run`, `-g`, etc.). */
// local
/** @param {XacOpts} opts @returns {boolean} */
function xacMcArtEligibleP(opts) {
  const outP = al_or((opts.get("out-obj") ?? null), () => (opts.get("bin") ?? null));
  return (
    stringp(outP)
      ? (
        (al_len(outP) > 0n)
          ? xacMcOptsAllowedLoop(opts, mapKeys(opts), xacMcHashedOptKeys(), xacMcDriverOptKeys())
          : null
      )
      : null
  );
}

/** Canonical string encoding of one option key/value pair for `--mod-cache` key derivation. */
// local
/** @param {XacOpts} opts @param {string} k @returns {string} */
function xacMcOptStr(opts, k) {
  const v = (opts.get(k) ?? null);
  if ((v === null)) {
    return "";
  } else if (al_eq(v, true)) {
    return (k + "=1\n");
  } else if (stringp(v)) {
    return (k + "=" + v + "\n");
  } else {
    return (k + "=" + al_str(v) + "\n");
  }
}

/** Build the canonical frontend/target/codegen flags digest string for `--mod-cache` Layer-3 isolation. */
// local
/** @param {XacOpts} opts @param {XacStrlist} ks @param {XacStrlist} acc @returns {string} */
function xacMcArtFlagsLoop(opts, ks, acc) {
  if ((ks === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xacMcArtFlagsLoop(opts, tail(ks), cons(xacMcOptStr(opts, head(ks)), acc));
  }
}

/** Digest `--opt` external inputs (`alien-opt` binary SHA-256 and `--opt-laws` file content SHA-256); nil fails closed. */
// local
/** @param {XacOpts} opts @param {string} mcDir @param {string} selfDir @caps (!fs !exec !try) @returns {unknown} */
function xacMcOptExtraFp(opts, mcDir, selfDir) {
  if (((opts.get("opt") ?? null) === null)) {
    return "";
  } else {
    const ob = xacResolveOptBin(opts, selfDir);
    if ((head(ob) === null)) {
      return null;
    } else {
      const ofp = xacMcCompFp(mcDir, tail(ob));
      if ((!stringp(ofp))) {
        return null;
      } else {
        const lp = (opts.get("opt-laws") ?? null);
        if ((lp === null)) {
          return ("opt-bin-fp=" + ofp + "\n");
        } else {
          const lr = xaTry(
            (() => {
              return readFile(lp);
            })
          );
          if ((al_eq(al_at(lr, 0n), sym("ok")) && stringp(al_at(lr, 1n)))) {
            return ("opt-bin-fp=" + ofp + "\nopt-laws-sha=" + xacMacroDigest(al_at(lr, 1n)) + "\n");
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Compute the strict SHA-256 Layer-3 cache key (binding CLI self-fp, compiler fp, opt inputs, all flags, and source bytes), or nil. */
// local
/** @param {XacOpts} opts @param {string} mcDir @param {string} selfFp @param {string} compFp @param {string} selfDir @param {string} src @caps (!fs !exec !try) @returns {unknown} */
function xacMcArtKey(opts, mcDir, selfFp, compFp, selfDir, src) {
  const optExtra = xacMcOptExtraFp(opts, mcDir, selfDir);
  if ((optExtra === null)) {
    return null;
  } else {
    const fstr = xacMcArtFlagsLoop(opts, xacMcHashedOptKeys(), [((!((opts.get("out-obj") ?? null) === null)) ? "kind=obj\n" : "kind=elf\n")]);
    return xacMacroDigest(("ALNMC3\n" + selfFp + "\n" + compFp + "\n" + optExtra + fstr + "\n" + al_str(al_len(src)) + "\n" + xacMacroDigest(src)));
  }
}

/** Read and verify a private mode-0600 `ALNMC3` cached binary artifact bound to `key`; returns raw bytes or nil. */
// local
/** @param {string} path @param {string} key @caps (!fs-ro !try) @returns {unknown} */
function xacMcArtRead(path, key) {
  const st = xacTryLstat(path);
  if ((!(al_truthy(st) && (nth(2n, st) === 33152n) && (head(st) <= 134217728n)))) {
    return null;
  } else {
    const r = xaTry(
      (() => {
        return readFile(path);
      })
    );
    if ((!(al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n))))) {
      return null;
    } else {
      const raw = al_at(r, 1n);
      const n = al_len(raw);
      if (((n < 74n) || (!(al_equal(al_sub(raw, 0n, 7n), "ALNMC3\n"))) || (!(al_at(raw, 71n) === 10n)))) {
        return null;
      } else {
        const csum = al_sub(raw, 7n, 71n);
        const nl3 = bytesFindByte(raw, 72n, 10n);
        if (((nl3 < 73n) || (al_wrap((nl3 + 1n)) >= n))) {
          return null;
        } else {
          const dlen = al_sub(raw, 72n, nl3);
          const payload = al_sub(raw, al_wrap((nl3 + 1n)), n);
          const want = xacMacroDigest(("ALNMC3-SUM\n" + key + "\n" + payload));
          if ((al_equal(al_str(al_len(payload)), dlen) && al_equal(want, csum))) {
            return payload;
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Atomically write a key-bound mode-0600 `ALNMC3` artifact via random UUID temp + `sys-rename` + bounded pruning. */
// local
/** @param {string} dir @param {string} path @param {string} key @param {string} payload @caps (!fs !try) @returns {unknown} */
function xacMcArtWrite(dir, path, key, payload) {
  const id = xacReadProcUuid();
  if ((id === null)) {
    return null;
  } else {
    const csum = xacMacroDigest(("ALNMC3-SUM\n" + key + "\n" + payload));
    const hdr = ("ALNMC3\n" + csum + "\n" + al_str(al_len(payload)) + "\n");
    const body = bytesConcat([hdr, payload]);
    const tmp = xacPathJoin(dir, (".tmp." + id + ".mc3"));
    const wr = xaTry(
      (() => {
        return (al_truthy(bytesWriteFile(body, tmp, 384n)) ? sysRename(tmp, path) : null);
      })
    );
    if ((al_eq(al_at(wr, 0n), sym("ok")) && al_truthy(al_at(wr, 1n)))) {
      return xacMcPruneDir(dir, path);
    } else {
      xaTry(
        (() => {
          return sysUnlink(tmp);
        })
      );
      return null;
    }
  }
}

/**
 * Atomically publish a Layer-3 cache hit via zero-fork CSPRNG sibling staging + `sys-rename` when the parent directory
 * is safe (falling back to a private staging dir), never following output symlinks.
 */
// local
/** @param {XacOpts} opts @param {string} artHit @param {unknown} bpair @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacMcPublishHit(opts, artHit, bpair, t0) {
  const isObj = al_bool((!((opts.get("out-obj") ?? null) === null)));
  const outP = (al_truthy(isObj) ? (opts.get("out-obj") ?? null) : (opts.get("bin") ?? null));
  const mode = (al_truthy(isObj) ? 420n : 493n);
  const pdir = xacDirname(outP);
  const uuid = (al_truthy(xacStagingDirSafeForFileP(pdir)) ? xacReadProcUuid() : null);
  const fastTmp = (al_truthy(uuid) ? xacPathJoin(pdir, (".alien-out." + uuid)) : null);
  if ((stringp(fastTmp) && (xacTryLstat(fastTmp) === null))) {
    const wr = xaTry(
      (() => {
        return (al_truthy(bytesWriteFile(artHit, fastTmp, mode)) ? sysRename(fastTmp, outP) : null);
      })
    );
    const ok = (al_eq(al_at(wr, 0n), sym("ok")) ? al_at(wr, 1n) : null);
    const _ul = (
      al_truthy(ok)
        ? null
        : xaTry(
          (() => {
            return sysUnlink(fastTmp);
          })
        )
    );
    const _cb = xacCleanupBundle(bpair);
    if (al_truthy(ok)) {
      xacEmitBuildOkSized(opts, outP, "mod-cache", "", t0, al_len(artHit));
      return 0n;
    } else {
      return xacErrOpts(opts, "compile", ("could not publish output: " + outP), 1n, t0);
    }
  } else {
    return xacLetOkWith(
      e(
        (() => {
          xacCleanupBundle(bpair);
          return xacErrOpts(opts, "compile", e, 1n, t0);
        })()
      ),
      tmpDir(xacBuildStagingDir(outP))(),
      (() => {
        const staged = xacPathJoin(tmpDir, "out.bin");
        const wr = xaTry(
          (() => {
            return (al_truthy(bytesWriteFile(artHit, staged, mode)) ? sysRename(staged, outP) : null);
          })
        );
        const _rm = xacRmTempDir(tmpDir);
        const _cb = xacCleanupBundle(bpair);
        if ((al_eq(al_at(wr, 0n), sym("ok")) && al_truthy(al_at(wr, 1n)))) {
          xacEmitBuildOkSized(opts, outP, "mod-cache", "", t0, al_len(artHit));
          return 0n;
        } else {
          return xacErrOpts(opts, "compile", ("could not publish output: " + outP), 1n, t0);
        }
      })()
    );
  }
}

/**
 * Execute the miss path for `--file`: run optional E-Graph opt / Tier-2 macro pass (reusing `pre-src` when non-nil),
 * compile, and publish Layer-3 artifact.
 */
// local
/** @param {XacOpts} effOpts @param {string} compiler @param {string} selfDir @param {bigint} t0 @param {unknown} mcDir @param {unknown} compFp @param {unknown} artKey @param {unknown} artPath @param {string} effWorkPath @param {unknown} bpair @param {unknown} directStage @param {unknown} preSrc @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacCompileStagedMiss(effOpts, compiler, selfDir, t0, mcDir, compFp, artKey, artPath, effWorkPath, bpair, directStage, preSrc) {
  const optsMc = (
    (stringp(mcDir) && stringp(compFp))
      ? mapPut(mapPut(effOpts, "_mc-dir", mcDir), "_mc-comp-fp", compFp)
      : effOpts
  );
  const optsW = mapPut(mapPut(optsMc, "orig-file", xacOrigLabel(effOpts, "file")), "file", effWorkPath);
  const rc = (
    al_truthy((optsW.get("opt") ?? null))
      ? xacLetTagged(
        e(
          (() => {
            xacCleanupSourceStage(directStage);
            xacCleanupBundle(bpair);
            return xacErrOpts(optsW, "opt", e, 1n, t0);
          })()
        ),
        sym("expanded"),
        macPath,
        mpair,
        xacMacroSourceInputSrc(optsW, cons(null, compiler), effWorkPath, bpair, true, preSrc),
        xacLetOkWith(
          e(
            (() => {
              xacCleanupMac(mpair);
              xacCleanupSourceStage(directStage);
              xacCleanupBundle(bpair);
              return xacErrOpts(optsW, "opt", e, 1n, t0);
            })()
          ),
          (optPair(xacRunEgraphOpt(optsW, selfDir, macPath)))(),
          (() => {
            const r2 = xacDoCompileWith(mapPut(optsW, "file", tail(optPair)), compiler, selfDir, t0);
            xacCleanupOptPair(optPair);
            xacCleanupMac(mpair);
            xacCleanupSourceStage(directStage);
            xacCleanupBundle(bpair);
            return r2;
          })()
        )
      )
      : (() => {
        const mac = xacMacroCompileInputSrc(optsW, cons(null, compiler), effWorkPath, bpair, preSrc);
        const mpair = (al_eq(head(mac), sym("expanded")) ? tail(mac) : null);
        const runOpts = (al_truthy(mpair) ? mapPut(optsW, "file", tail(mpair)) : optsW);
        const r2 = xacDoCompileWith(runOpts, compiler, selfDir, t0);
        xacCleanupMac(mpair);
        xacCleanupSourceStage(directStage);
        xacCleanupBundle(bpair);
        return r2;
      })()
  );
  if (((rc === 0n) && stringp(artPath) && stringp(artKey) && stringp(mcDir))) {
    const outP = al_or((effOpts.get("out-obj") ?? null), () => (effOpts.get("bin") ?? null));
    const rd = xaTry(
      (() => {
        return readFile(outP);
      })
    );
    if ((al_eq(al_at(rd, 0n), sym("ok")) && stringp(al_at(rd, 1n)))) {
      xacMcArtWrite(mcDir, artPath, artKey, al_at(rd, 1n));
    }
  }
  return rc;
}

/** Compile a single --file input via import bundling + optional `--mod-cache` (single batched stat, zero-disk-write Layer-3 hit). */
// local
/** @param {XacOpts} effOpts @param {string} fileP @param {string} compiler @param {string} selfDir @param {bigint} t0 @param {boolean} libOk @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDoCompileBundled(effOpts, fileP, compiler, selfDir, t0, libOk) {
  const mcRes = xacMcResolveDirChecked(effOpts);
  if (al_eq(head(mcRes), sym("err"))) {
    return xacErrOpts(effOpts, "compile", tail(mcRes), 1n, t0);
  } else {
    const mcDir = (al_eq(head(mcRes), sym("ok")) ? tail(mcRes) : null);
    const fps = (stringp(mcDir) ? xacMcDualFps(mcDir, compiler) : null);
    const compRec = (al_truthy(fps) ? al_at(fps, 0n) : null);
    const compFp = (al_truthy(compRec) ? al_at(compRec, 2n) : null);
    const selfFp = (al_truthy(fps) ? al_at(fps, 1n) : null);
    const preMc = (
      (stringp(mcDir) && stringp(selfFp))
        ? cons(sym("ok"), cons(mcDir, selfFp))
        : cons(sym("off"), null)
    );
    const artElig = (stringp(selfFp) ? (stringp(compFp) ? xacMcArtEligibleP(effOpts) : null) : null);
    const bres = xacPrepareBundleSrcOpt(
      effOpts,
      fileP,
      libOk,
      selfDir,
      cons(null, compiler),
      preMc,
      compRec,
      al_bool((!al_truthy(artElig))),
      true
    );
    if (al_eq(head(bres), sym("err"))) {
      return xacErrOpts(effOpts, "compile", tail(bres), 1n, t0);
    } else if ((al_eq(head(bres), sym("raw")) || al_eq(head(bres), sym("direct-src")))) {
      const isDir = al_eq(head(bres), sym("direct-src"));
      const rawSrc = (al_truthy(isDir) ? tail(tail(bres)) : al_at(tail(bres), 2n));
      const artKey = xacMcArtKey(effOpts, mcDir, selfFp, compFp, selfDir, rawSrc);
      const artPath = (stringp(artKey) ? xacPathJoin(mcDir, ("art_" + artKey + ".mc3")) : null);
      const artHit = (stringp(artPath) ? xacMcArtRead(artPath, artKey) : null);
      if (stringp(artHit)) {
        return xacMcPublishHit(effOpts, artHit, null, t0);
      } else {
        const mv = (
          al_truthy(isDir)
            ? null
            : (() => {
              const rv = tail(bres);
              return xacFinishBundleMacros(effOpts, selfDir, cons(null, compiler), compRec, al_at(rv, 0n), al_at(rv, 1n));
            })()
        );
        const workSrc = (al_truthy(isDir) ? rawSrc : al_at(mv, 3n));
        const stRes = (((!al_truthy(isDir)) || stringp(artKey)) ? xacStageSource(workSrc) : cons(true, null));
        if ((!al_truthy(head(stRes)))) {
          return xacErrOpts(effOpts, "compile", tail(stRes), 1n, t0);
        } else {
          const stPair = tail(stRes);
          const bpair = (
            al_truthy(isDir)
              ? null
              : cons([stPair, al_at(mv, 0n), al_at(mv, 1n), al_at(mv, 2n)], tail(stPair))
          );
          const directStage = (al_truthy(isDir) ? stPair : null);
          const effWorkPath = (al_truthy(stPair) ? tail(stPair) : head(tail(bres)));
          return xacCompileStagedMiss(effOpts, compiler, selfDir, t0, mcDir, compFp, artKey, artPath, effWorkPath, bpair, directStage, (al_truthy(isDir) ? rawSrc : workSrc));
        }
      }
    } else if (al_eq(head(bres), sym("direct-fast"))) {
      return xacCompileStagedMiss(effOpts, compiler, selfDir, t0, mcDir, compFp, null, null, head(tail(bres)), null, null, tail(tail(bres)));
    } else {
      const isB = al_eq(head(bres), sym("bundled"));
      const bpair = (al_truthy(isB) ? tail(bres) : null);
      const workPath = (al_truthy(isB) ? tail(bpair) : tail(bres));
      return xacCompileStagedMiss(effOpts, compiler, selfDir, t0, mcDir, compFp, null, null, workPath, bpair, null, null);
    }
  }
}

/** Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes. */
// local
/** @param {XacOpts} opts @param {string} fileP @param {string} compiler @param {string} selfDir @param {bigint} t0 @param {boolean} libOk @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDoCompileFileEx(opts, fileP, compiler, selfDir, t0, libOk) {
  const wantXao = (
    al_bool((!((opts.get("xao-cache") ?? null) === null))) ||
    al_bool((!((opts.get("auto-xao") ?? null) === null)))
  );
  const acrFp = (
    al_truthy((opts.get("acr") ?? null))
      ? (
        (!al_truthy(wantXao))
          ? (
            ((opts.get("acr-coop") ?? null) === null)
              ? (
                ((opts.get("acr-rt-qos") ?? null) === null)
                  ? (
                    ((opts.get("acr-workers") ?? null) === null)
                      ? (
                        ((opts.get("no-actor-fastpath") ?? null) === null)
                          ? (
                            (!al_truthy(xacA64TargetP(opts)))
                              ? ((!al_truthy(xacAppleTargetP(opts))) ? xacAcrSourceActorFreeP(fileP) : null)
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
  const opts0 = (al_truthy(acrFp) ? mapPut(opts, "acr-fastpath", true) : opts);
  const effOpts = (
    (al_truthy((opts0.get("auto-xao") ?? null)) && ((opts0.get("xao-cache") ?? null) === null))
      ? mapPut(opts0, "xao-cache", xacPathJoin(xacDirname(fileP), ".alien_xao_cache"))
      : opts0
  );
  const xaoDir = (effOpts.get("xao-cache") ?? null);
  const useXao = (al_bool((!(xaoDir === null))) && al_bool(((effOpts.get("opt") ?? null) === null)));
  if (al_truthy(useXao)) {
    const secErr = xacUnsupportedXaoFlagsErr(
      effOpts,
      (al_truthy((effOpts.get("auto-xao") ?? null)) ? "--auto-xao" : "--xao-cache")
    );
    if ((!(secErr === null))) {
      return xacErrOpts(effOpts, "compile", secErr, 1n, t0);
    } else {
      const dres = xacResolveEntryDepsEx(effOpts, fileP, libOk);
      if (al_eq(head(dres), sym("err"))) {
        return xacErrOpts(effOpts, "compile", tail(dres), 1n, t0);
      } else if (al_eq(head(dres), sym("direct"))) {
        const absF = al_or(xacRealpath(fileP), () => fileP);
        return xacDoCompileWith(
          mapPut(mapPut(effOpts, "xao-files", [absF]), "xao-nan-fallback", true),
          compiler,
          selfDir,
          t0
        );
      } else {
        const xpaths = xacXaoPairPathsLoop(tail(dres), null);
        if ((!(xpaths === null))) {
          return xacDoCompileWith(
            mapPut(mapPut(mapPut(effOpts, "orig-file", xacOrigLabel(effOpts, "file")), "xao-files", xpaths), "xao-nan-fallback", true),
            compiler,
            selfDir,
            t0
          );
        } else {
          const bsrc = xacConcatPairContentsLoop(tail(dres), null);
          return xacLetOkWith(
            e(xacErrOpts(effOpts, "compile", e, 1n, t0)),
            (cached(xacEnsureBundleCached(xaoDir, bsrc)))(),
            xacDoCompileWith(
              mapPut(mapPut(mapPut(effOpts, "orig-file", xacOrigLabel(effOpts, "file")), "xao-files", [cached]), "xao-nan-fallback", true),
              compiler,
              selfDir,
              t0
            )
          );
        }
      }
    }
  } else {
    return xacDoCompileBundled(effOpts, fileP, compiler, selfDir, t0, libOk);
  }
}

/** Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes. */
/** @param {XacOpts} opts @param {string} fileP @param {string} compiler @param {string} selfDir @param {bigint} t0 @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDoCompileFile(opts, fileP, compiler, selfDir, t0) {
  return xacDoCompileFileEx(opts, fileP, compiler, selfDir, t0, null);
}

/** Compare precomputed stat tuples for output and input, falling back to realpath / test -ef only when size/mtime/mode match. */
// local
/** @param {unknown} output @param {unknown} outSt @param {unknown} input @param {unknown} inSt @caps (!fs-ro !exec !try) @returns {boolean} */
function xacOutputAliasStsP(output, outSt, input, inSt) {
  if (((output === null) || (outSt === null) || (input === null) || (inSt === null))) {
    return null;
  } else if (((!(al_equal(nth(0n, outSt), nth(0n, inSt)))) ||
    (!(al_equal(nth(1n, outSt), nth(1n, inSt)))) ||
    (!(nth(2n, outSt) === nth(2n, inSt))))) {
    return null;
  } else {
    const ro = xacRealpath(output);
    const ri = xacRealpath(input);
    if ((al_truthy(ro) && al_truthy(ri) && al_equal(ro, ri))) {
      return true;
    } else {
      return al_bool((head(sysExec(["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", output, input], "")) === 0n));
    }
  }
}

/** Check whether output (with precomputed sys-stat tuple out-st) aliases input, falling back to shell test -ef only for distinct canonical paths sharing size/mtime/mode (hard links). */
/** @param {unknown} output @param {unknown} outSt @param {unknown} input @caps (!fs-ro !exec !try) @returns {boolean} */
function xacOutputAliasStP(output, outSt, input) {
  if (((output === null) || (outSt === null) || (input === null))) {
    return null;
  } else {
    return xacOutputAliasStsP(output, outSt, input, xacTryStat(input));
  }
}

/** Check whether two existing paths refer to the same file without forking in the common non-hardlink case. */
/** @param {unknown} output @param {unknown} input @caps (!fs-ro !exec !try) @returns {boolean} */
function xacOutputAliasP(output, input) {
  if (((output === null) || (input === null))) {
    return null;
  } else {
    return xacOutputAliasStP(output, xacTryStat(output), input);
  }
}

/** Scan every non-comment manifest entry to ensure a build output path does not alias any manifest input file. */
/** @param {string} text @param {bigint} pos @param {string} output @param {unknown} outSt @param {unknown} manDir @caps (!exec !fs-ro !try) @returns {boolean} */
function xacManifestOutputAliasLoop(text, pos, output, outSt, manDir) {
  if ((pos >= al_len(text))) {
    return null;
  } else {
    const nl = stringFind(text, "\n", pos);
    const end = ((nl < 0n) ? al_len(text) : nl);
    const entry = xacTrim(al_sub(text, pos, end));
    if (((al_len(entry) > 0n) &&
      (!(al_at(entry, 0n) === 35n)) &&
      al_truthy(xacOutputAliasStP(output, outSt, (
        (al_truthy(manDir) && (!al_truthy(xacAbsPathP(entry))) && (!al_truthy(xacRegularFileP(entry))))
          ? xacPathJoin(manDir, entry)
          : entry
      ))))) {
      return true;
    } else {
      return xacManifestOutputAliasLoop(text, al_wrap((end + 1n)), output, outSt, manDir);
    }
  }
}

/** Check whether a proposed build output aliases the compiler, source, manifest, or manifest members, reusing cached stat tuples. */
// local
/** @param {XacOpts} opts @param {unknown} output @param {string} compiler @param {unknown} compSt @param {unknown} fileSt @caps (!exec !fs-ro !try) @returns {boolean} */
function xacBuildOutputAliasWithStP(opts, output, compiler, compSt, fileSt) {
  if ((output === null)) {
    return null;
  } else {
    const outSt = xacTryStat(output);
    if ((outSt === null)) {
      return null;
    } else {
      const manifest = (opts.get("manifest") ?? null);
      const fileP = (opts.get("file") ?? null);
      return al_or(
        (
          (compSt === null)
            ? xacOutputAliasStP(output, outSt, compiler)
            : xacOutputAliasStsP(output, outSt, compiler, compSt)
        ),
        () => al_or(
          ((fileP === null) ? null : ((fileSt === null) ? xacOutputAliasStP(output, outSt, fileP) : xacOutputAliasStsP(output, outSt, fileP, fileSt))),
          () => al_or(
            xacOutputAliasStP(output, outSt, manifest),
            () => (
              al_truthy(manifest)
                ? (() => {
                  const mr = xacTryReadFile(manifest);
                  return (
                    al_truthy(head(mr))
                      ? xacManifestOutputAliasLoop(tail(mr), 0n, output, outSt, (al_truthy((opts.get("xao-cache") ?? null)) ? xacDirname(manifest) : null))
                      : null
                  );
                })()
                : null
            )
          )
        )
      );
    }
  }
}

/** Check whether a proposed build output aliases the compiler binary, source file, manifest, or any manifest member. */
/** @param {XacOpts} opts @param {unknown} output @param {string} compiler @caps (!exec !fs-ro !try) @returns {boolean} */
function xacBuildOutputAliasP(opts, output, compiler) {
  return xacBuildOutputAliasWithStP(opts, output, compiler, null, null);
}

/**
 * Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
 * `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
 * their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
 * `strict` (whole-program build, one flat scope) also rejects private `def-` collisions; XAO builds give every file its
 * own scope for private helpers (a private helper may shadow a public name of another file inside its own unit), so only
 * two PUBLIC definitions of one name in different files are an error there.
 * Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil for other forms.
 */
/** @param {unknown} f @returns {unknown} */
function xacDupDefName(f) {
  if ((pairp(f) &&
    pairp(tail(f)) &&
    symbolp(head(f)) &&
    (al_equal(al_str(head(f)), "def") ||
      al_equal(al_str(head(f)), "defun") ||
      al_equal(al_str(head(f)), "def-") ||
      al_equal(al_str(head(f)), "defun-local")))) {
    const hdr = nth(1n, f);
    const nm = (symbolp(hdr) ? hdr : ((pairp(hdr) && symbolp(head(hdr))) ? head(hdr) : null));
    if (al_truthy(nm)) {
      return cons(al_str(nm), (al_equal(al_str(head(f)), "def") || al_equal(al_str(head(f)), "defun")));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Scan one file's top-level forms for cross-file duplicate definitions under strict or public-only rules. */
/** @param {readonly unknown[]} forms @param {string} path @param {XacDupseenmap} seen @param {boolean} strict @returns {unknown} */
function xacDupScanForms(forms, path, seen, strict) {
  if ((forms === null)) {
    return seen;
  } else {
    const d = xacDupDefName(head(forms));
    const nm = (al_truthy(d) ? head(d) : null);
    const prev = (al_truthy(nm) ? (seen.get(nm) ?? null) : null);
    const pubPath = (al_truthy(prev) ? tail(prev) : null);
    if ((nm === null)) {
      return xacDupScanForms(tail(forms), path, seen, strict);
    } else if ((al_truthy(strict) && al_truthy(prev) && (!(al_equal(head(prev), path))))) {
      return ("Duplicate definition of " + nm + " (in " + head(prev) + " and " + path + ")");
    } else if ((al_truthy(tail(d)) && al_truthy(pubPath) && (!(al_equal(pubPath, path))))) {
      return ("Duplicate definition of " + nm + " (in " + pubPath + " and " + path + ")");
    } else {
      return xacDupScanForms(tail(forms), path, mapPut(seen, nm, cons(
        (al_truthy(prev) ? head(prev) : path),
        (al_truthy(tail(d)) ? (al_truthy(pubPath) ? pubPath : path) : pubPath)
      )), strict);
    }
  }
}

/** Parse and check a list of manifest files for duplicate top-level definitions across files. */
/** @param {XacStrlist} paths @param {XacDupseenmap} seen @param {boolean} strict @caps (!fs-ro !try) @returns {unknown} */
function xacDupScanFiles(paths, seen, strict) {
  if ((paths === null)) {
    return null;
  } else {
    const rd = xacTryReadFile(head(paths));
    if ((head(rd) === null)) {
      return tail(rd);
    } else {
      const pr = xacParseLisp(tail(rd));
      const r = (al_truthy(head(pr)) ? xacDupScanForms(tail(pr), head(paths), seen, strict) : seen);
      if (stringp(r)) {
        return r;
      } else {
        return xacDupScanFiles(tail(paths), r, strict);
      }
    }
  }
}

/** Resolve non-comment regular file paths listed in a manifest for cross-file duplicate checking. */
/** @param {string} text @param {bigint} pos @param {string} manDir @param {XacStrlist} acc @caps (!fs-ro !try) @returns {XacStrlist} */
function xacManifestDupPaths(text, pos, manDir, acc) {
  if ((pos >= al_len(text))) {
    return reverse(acc);
  } else {
    const nl = stringFind(text, "\n", pos);
    const end = ((nl < 0n) ? al_len(text) : nl);
    const entry = xacTrim(al_sub(text, pos, end));
    const p = (
      ((!al_truthy(xacAbsPathP(entry))) && (!al_truthy(xacRegularFileP(entry))))
        ? xacPathJoin(manDir, entry)
        : entry
    );
    return xacManifestDupPaths(text, al_wrap((end + 1n)), manDir, (
      ((al_len(entry) > 0n) && (!(al_at(entry, 0n) === 35n)) && al_truthy(xacRegularFileP(p)))
        ? cons(p, acc)
        : acc
    ));
  }
}

/** Run cross-file duplicate definition validation over all files referenced by a manifest. */
/** @param {string} manifest @param {boolean} strict @caps (!fs-ro !try) @returns {unknown} */
function xacManifestDupErr(manifest, strict) {
  const rd = xacTryReadFile(manifest);
  if ((head(rd) === null)) {
    return tail(rd);
  } else {
    return xacDupScanFiles(xacManifestDupPaths(tail(rd), 0n, xacDirname(manifest), null), new Map(), strict);
  }
}

/** Name defined by a top-level `def`/`defun`/`def-`/`defun-local` form (plain or generic `(name tp ...)` header), or nil. */
/** @param {unknown} f @returns {unknown} */
function xacTopDefName(f) {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    pairp(tail(f)) &&
    al_truthy(xacStrListContainsP(["def", "defun", "def-", "defun-local"], al_str(head(f)))))) {
    const nm = nth(1n, f);
    if (symbolp(nm)) {
      return al_str(nm);
    } else if ((pairp(nm) && symbolp(head(nm)) && pairp(tail(nm)))) {
      return al_str(head(nm));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when a top-level `(export ...)` form's symbol list names `nm`. */
/** @param {unknown} syms @param {string} nm @returns {boolean} */
function xacExportNamesP(syms, nm) {
  if ((!pairp(syms))) {
    return null;
  } else if ((symbolp(head(syms)) && al_equal(al_str(head(syms)), nm))) {
    return true;
  } else {
    return xacExportNamesP(tail(syms), nm);
  }
}

/** Scan top-level forms into `#(cli-main-public fn-defined exports-seen cli-main-listed)` for `xac-run-shadowed-p`. */
/** @param {unknown} forms @param {string} fn @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xacRunShadowScan(forms, fn, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const hd = ((pairp(f) && symbolp(head(f))) ? al_str(head(f)) : "");
    const nm = xacTopDefName(f);
    return xacRunShadowScan(tail(forms), fn, (al_equal(hd, "export") ? [
      al_at(acc, 0n),
      al_at(acc, 1n),
      true,
      al_or(al_at(acc, 3n), () => xacExportNamesP(tail(f), "xa-cli-main"))
    ] : ((nm === null) ? acc : [
      al_or(
        al_at(acc, 0n),
        () => (al_equal(nm, "xa-cli-main") && (al_equal(hd, "def") || al_equal(hd, "defun")))
      ),
      al_or(al_at(acc, 1n), () => al_equal(nm, fn)),
      al_at(acc, 2n),
      al_at(acc, 3n)
    ])));
  }
}

/**
 * A compiled program whose exported `xa-cli-main` owns argv ignores `--call`, so `--run <fn>` naming another
 * top-level function of the entry file would silently run `xa-cli-main` instead (`--jit-aln` calls `fn`).
 */
/** @param {string} path @param {unknown} fn @caps (!fs-ro !try) @returns {boolean} */
function xacRunShadowedP(path, fn) {
  if (((!stringp(fn)) || al_equal(stringDowncase(fn), "xa-cli-main"))) {
    return null;
  } else {
    const r = xaTry(
      (() => {
        return readFile(path);
      })
    );
    const txt = (al_eq(al_at(r, 0n), sym("ok")) ? al_at(r, 1n) : "");
    if ((stringFind(stringDowncase(txt), "xa-cli-main", 0n) < 0n)) {
      return null;
    } else {
      const pr = tryParseLisp(txt);
      if ((!(al_eq(al_at(pr, 0n), sym("ok"))))) {
        return null;
      } else {
        const acc = xacRunShadowScan(al_at(pr, 1n), stringDowncase(fn), [null, null, null, null]);
        return (
          al_truthy(al_at(acc, 0n))
            ? (al_truthy(al_at(acc, 1n)) ? ((!(al_truthy(al_at(acc, 2n)))) ? true : al_at(acc, 3n)) : null)
            : null
        );
      }
    }
  }
}

/** Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files, optionally permitting legal POSIX tab/LF/CR bytes. */
/** @param {XacOpts} opts @param {string} flag @param {unknown} outP @param {string} compiler @param {boolean} allowWsCtrl @caps (!fs-ro !exec !try) @returns {unknown} */
function xacValidateOutPathEx(opts, flag, outP, compiler, allowWsCtrl) {
  if ((outP === null)) {
    return null;
  } else if (((al_len(outP) === 0n) ||
    al_truthy((al_truthy(allowWsCtrl) ? xacHasBadCtrlP(outP) : xacHasBadPathCtrlP(outP))))) {
    return ("invalid " + flag + " path: " + outP);
  } else {
    const shit = xacPathSymlinkHitEx(outP, allowWsCtrl);
    if ((!(shit === null))) {
      return ("Security error: refusing symlinked " + flag + " path: " + shit);
    } else if (al_truthy(xacBuildOutputAliasP(opts, outP, compiler))) {
      return (flag + " aliases a compiler input");
    } else if (al_truthy((() => {
      const st = xacTryStat(outP);
      return (al_truthy(st) ? nth(3n, st) : null);
    })())) {
      return (flag + " path is a directory: " + outP);
    } else if (al_truthy((() => {
      const lst = xacTryLstat(outP);
      return (al_truthy(lst) ? al_bool((!((nth(2n, lst) & 61440n) === 32768n))) : null);
    })())) {
      return ("Security error: refusing non-regular " + flag + " path: " + outP);
    } else {
      return null;
    }
  }
}

/** Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files. */
/** @param {XacOpts} opts @param {string} flag @param {unknown} outP @param {string} compiler @caps (!fs-ro !exec !try) @returns {unknown} */
function xacValidateOutPath(opts, flag, outP, compiler) {
  return xacValidateOutPathEx(opts, flag, outP, compiler, null);
}

/** Validate all active object/link/header output paths and check for output-to-header aliasing. */
/** @param {XacOpts} opts @param {string} compiler @caps (!fs-ro !exec !try) @returns {unknown} */
function xacValidateObjOutputs(opts, compiler) {
  const outObj = (opts.get("out-obj") ?? null);
  const linkExe = (opts.get("link-exe") ?? null);
  const linkShared = (opts.get("link-shared") ?? null);
  const linkStatic = (opts.get("link-staticlib") ?? null);
  const hdr = (opts.get("emit-header") ?? null);
  const primary = (
    al_truthy(outObj)
      ? outObj
      : (al_truthy(linkExe) ? linkExe : (al_truthy(linkShared) ? linkShared : linkStatic))
  );
  const e1 = xacValidateOutPath(opts, "--out-obj", outObj, compiler);
  const e2 = (al_truthy(e1) ? e1 : xacValidateOutPath(opts, "--link-exe", linkExe, compiler));
  const e3 = (al_truthy(e2) ? e2 : xacValidateOutPath(opts, "--link-shared", linkShared, compiler));
  const e4 = (al_truthy(e3) ? e3 : xacValidateOutPath(opts, "--link-staticlib", linkStatic, compiler));
  const mm = (opts.get("emit-modulemap") ?? null);
  const e5 = (al_truthy(e4) ? e4 : xacValidateOutPath(opts, "--emit-header", hdr, compiler));
  const e6 = (al_truthy(e5) ? e5 : xacValidateOutPath(opts, "--emit-modulemap", mm, compiler));
  if ((!(e6 === null))) {
    return e6;
  } else if ((al_truthy(xacWasmFlagsP(opts)) && (!(al_truthy(xacWasmTargetP(opts)) && (!(outObj === null)))))) {
    return "--wasm-* flags require --target wasm32-unknown-unknown or wasm32-wasi with --out-obj <path.wasm>";
  } else if ((al_truthy((opts.get("wasm-import-memory") ?? null)) &&
    (!(al_equal((opts.get("target") ?? null), "wasm32-unknown-unknown"))))) {
    return "--wasm-import-memory requires --target wasm32-web (wasm32-unknown-unknown)";
  } else if ((!(xacSonameErr(opts) === null))) {
    return xacSonameErr(opts);
  } else if (((!(hdr === null)) && (!(primary === null)) && al_truthy(xacFsPathsAliasP(hdr, primary)))) {
    return "--emit-header path aliases the primary build output";
  } else if (((!(mm === null)) && (!(primary === null)) && al_truthy(xacFsPathsAliasP(mm, primary)))) {
    return "--emit-modulemap path aliases the primary build output";
  } else if (((!(mm === null)) && (!(hdr === null)) && al_truthy(xacFsPathsAliasP(mm, hdr)))) {
    return "--emit-modulemap path aliases the --emit-header path";
  } else {
    return null;
  }
}

/** Run opt-in static warnings (`--warn=...`) on `file-p`, emitting stderr/JSON output and failing under `-Werror`. */
// local
/** @param {XacOpts} opts @param {string} fileP @param {bigint} t0 @caps (!io !fs !exec !try) @returns {XacResult<unknown>} */
function xacRunStaticWarnings(opts, fileP, t0) {
  const mask = al_map_get_or(opts, "warn-mask", 0n);
  if ((mask === 0n)) {
    return cons(true, opts);
  } else {
    const rd = xaTry(
      (() => {
        return readFile(fileP);
      })
    );
    const src = ((al_eq(al_at(rd, 0n), sym("ok")) && stringp(al_at(rd, 1n))) ? al_at(rd, 1n) : "");
    const ws = xacWarnAnalyzeSrc(src, mask);
    const wjson = xacWarnJsonArray(fileP, ws, null);
    if ((ws === null)) {
      return cons(true, (al_truthy((opts.get("json") ?? null)) ? mapPut(opts, "warn-json", "[]") : opts));
    } else if (al_truthy((opts.get("warn-error") ?? null))) {
      if (al_truthy((opts.get("json") ?? null))) {
        const ms = xacFormatMs((sysTimeNs() - t0));
        print(("{\"ok\":false,\"stage\":\"compile\",\"error\":\"warnings treated as errors (-Werror)\",\"warnings\":" + wjson + ",\"ms\":" + ms + "}"));
      } else {
        xacWriteStderr(xacWarnFormatText(fileP, src, ws, xacDiagPlainP(opts), null));
        xacWriteStderr("xa_cli: error: warnings treated as errors (-Werror)\n");
      }
      return cons(null, 1n);
    } else {
      if ((!(al_truthy((opts.get("json") ?? null))))) {
        xacWriteStderr(xacWarnFormatText(fileP, src, ws, xacDiagPlainP(opts), null));
      }
      return cons(true, (al_truthy((opts.get("json") ?? null)) ? mapPut(opts, "warn-json", wjson) : opts));
    }
  }
}

/** Top-level compile mode dispatcher with optional precomputed sys-stat tuple for --file. */
// local
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @param {unknown} cachedFileSt @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDoCompileSt(opts, selfDir, t0, cachedFileSt) {
  if (al_truthy(xacFreestandingTargetP(opts))) {
    return xacDispatchFreestanding(opts, selfDir, t0);
  } else {
    const fileP = (opts.get("file") ?? null);
    const manP = (opts.get("manifest") ?? null);
    const fileSt = ((fileP === null) ? null : (al_truthy(cachedFileSt) ? cachedFileSt : xacTryStat(fileP)));
    if ((al_truthy((opts.get("sandbox") ?? null)) || al_truthy((opts.get("safe-jit") ?? null)))) {
      return xacErrOpts(opts, "cli", "--sandbox and --safe-jit require --jit-aln <path>", 1n, t0);
    } else if ((!(xacDebugInfoErr(opts) === null))) {
      return xacErrOpts(opts, "cli", xacDebugInfoErr(opts), 1n, t0);
    } else if ((!(xacO0ConflictErr(opts) === null))) {
      return xacErrOpts(opts, "cli", xacO0ConflictErr(opts), 1n, t0);
    } else if (((!((opts.get("gc-max-heap") ?? null) === null)) && al_truthy(xacWasmTargetP(opts)))) {
      return xacErrOpts(
        opts,
        "cli",
        "--gc-max-heap is not supported on wasm32 targets (use --wasm-max-pages <N>)",
        1n,
        t0
      );
    } else if (((!((opts.get("gc-max-heap") ?? null) === null)) &&
      (al_truthy(xacObjModeP(opts)) || (!al_truthy(xacElfExeTargetP(opts)))))) {
      return xacErrOpts(
        opts,
        "cli",
        "--gc-max-heap applies to native ELF executables (set ALIEN_MAX_HEAP=<bytes> at runtime for libraries)",
        1n,
        t0
      );
    } else if (((fileP === null) && (manP === null))) {
      return xacErrOpts(
        opts,
        "cli",
        "provide --file <path>, --aln-manifest <path>, --jit-aln <path>, --compile-daemon, or --assemble <dir>",
        1n,
        t0
      );
    } else if (((!(fileP === null)) && (!al_truthy(xacStatRegularP(fileSt))))) {
      return xacErrOpts(opts, "cli", ("input file not found: " + fileP), 1n, t0);
    } else if (((!(manP === null)) && (!al_truthy(xacRegularFileP(manP))))) {
      return xacErrOpts(opts, "cli", ("manifest file not found: " + manP), 1n, t0);
    } else if (((!(fileP === null)) && al_truthy(xacRunShadowedP(fileP, (opts.get("run") ?? null))))) {
      return xacErrOpts(
        opts,
        "run",
        ("--run " + (opts.get("run") ?? null) + " would run xa-cli-main instead: the program exports xa-cli-main, which owns argv" + " and ignores --call (pass --run xa-cli-main to run the script entry, or use --jit-aln to call " + (opts.get("run") ?? null) + ")"),
        1n,
        t0
      );
    } else {
      const dupErr = (
        (manP === null)
          ? null
          : xacManifestDupErr(manP, al_bool(((opts.get("xao-cache") ?? null) === null)))
      );
      if (stringp(dupErr)) {
        return xacErrOpts(opts, "compile", dupErr, 1n, t0);
      } else {
        const libErr = xacValidateLibDir(opts);
        if ((!(libErr === null))) {
          return xacErrOpts(opts, "cli", libErr, 1n, t0);
        } else {
          return xacLetOkWith(
            e(xacErrOpts(opts, "compile", e, 1n, t0)),
            (compPair(xacResolveCompilerSt(opts, selfDir)))(),
            (() => {
              const compiler = head(compPair);
              const compSt = tail(compPair);
              const binary = (opts.get("bin") ?? null);
              const objErr = xacValidateObjOutputs(opts, compiler);
              const binErr = ((!(objErr === null)) ? null : (al_truthy(xacBuildOutputAliasWithStP(opts, binary, compiler, compSt, fileSt)) ? "output aliases a compiler input" : xacValidateOutPathEx(opts, "--out-elf", binary, compiler, true)));
              if ((!(objErr === null))) {
                return xacErrOpts(opts, "compile", objErr, 1n, t0);
              } else if ((!(binErr === null))) {
                return xacErrOpts(opts, "compile", binErr, 1n, t0);
              } else if (al_truthy(fileP)) {
                const wr = xacRunStaticWarnings(opts, fileP, t0);
                if (al_truthy(head(wr))) {
                  return xacDoCompileFileEx(tail(wr), fileP, compiler, selfDir, t0, true);
                } else {
                  return tail(wr);
                }
              } else {
                return xacDoCompileWith(opts, compiler, selfDir, t0);
              }
            })()
          );
        }
      }
    }
  }
}

/** Top-level compile mode dispatcher: validate inputs, duplicate definitions, --lib-dir, --run shadowing and output aliasing before building. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDoCompile(opts, selfDir, t0) {
  return xacDoCompileSt(opts, selfDir, t0, null);
}

/** The limits are spliced unquoted into the daemon request: digits only, positive, no bignums. */
/** @param {unknown} s @returns {boolean} */
function xacEvalLimitOkP(s) {
  return (al_truthy(xacPosUintStr(s)) ? al_bool((al_len(s) <= 18n)) : null);
}

/**
 * Resolve and authenticate the local endpoint, then require the daemon to run the selected compiler build before
 * sending the eval request: a daemon left over from a replaced compiler would otherwise evaluate with the stale build
 * (`--fast` builds cold in that case).
 */
// local
/** @param {XacOpts} opts @param {string} compiler @param {string} req @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacEvalRpc(opts, compiler, req) {
  return xacLetOk(
    (endpoint(xacDaemonClientEndpoint(opts, compiler)))(),
    (() => {
      const sock = head(endpoint);
      const idr = xacUxRpc(sock, "(identity)", "7s", "7000");
      if ((head(idr) === null)) {
        return idr;
      } else if (al_truthy(xacDaemonIdentityMatchesP(idr, tail(endpoint)))) {
        return xacUxRpc(sock, req, "7s", "7000");
      } else {
        return cons(
          null,
          "the daemon runs a different compiler build (restart it: --daemon-stop, then --daemon-start)"
        );
      }
    })()
  );
}

/**
 * Handle --eval-fast: validate limits/syntax, check daemon socket trust and compiler identity, and run a sandboxed
 * eval RPC over AF_UNIX.
 */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDoEvalFast(opts, selfDir, t0) {
  const fnName = (opts.get("run") ?? null);
  if ((fnName === null)) {
    return xacErrOpts(opts, "eval-fast", "--eval-fast requires --run <fn>", 1n, t0);
  } else {
    const codeStr = (opts.get("eval-fast") ?? null);
    const argsStr = al_map_get_or(opts, "args", "()");
    const capsStr = al_map_get_or(opts, "caps", "none");
    const maxBytes = al_map_get_or(opts, "max-bytes", "1048576");
    const maxSteps = al_map_get_or(opts, "max-steps", "1000000");
    if ((al_len(codeStr) > 1048576n)) {
      return xacErrOpts(opts, "eval-fast", "eval-fast expression exceeds 1048576 byte limit", 1n, t0);
    } else if ((al_len(argsStr) > 1048576n)) {
      return xacErrOpts(opts, "eval-fast", "eval-fast --args exceeds 1048576 byte limit", 1n, t0);
    } else if ((!(al_truthy(xacEvalLimitOkP(maxBytes)) && al_truthy(xacEvalLimitOkP(maxSteps))))) {
      return xacErrOpts(
        opts,
        "eval-fast",
        "--max-bytes and --max-steps must be positive decimal integers (at most 18 digits)",
        1n,
        t0
      );
    } else if ((al_truthy(xacHasBadCtrlP(codeStr)) ||
      al_truthy(xacHasBadCtrlP(fnName)) ||
      al_truthy(xacHasBadCtrlP(argsStr)) ||
      al_truthy(xacHasBadCtrlP(capsStr)))) {
      return xacErrOpts(opts, "eval-fast", "unsafe control character in eval-fast input", 1n, t0);
    } else {
      return xacLetOkWith(
        e(xacErrOpts(opts, "eval-fast", ("parse error: " + e), 1n, t0)),
        _pchk(xacParseLisp(codeStr))(),
        (() => {
          const noTcPart = (al_truthy((opts.get("no-typecheck") ?? null)) ? " t" : (al_truthy((opts.get("strict-types") ?? null)) ? " strict" : ""));
          const req = bytesConcat(
            [
              "(eval ",
              xacLispStr(codeStr),
              " ",
              xacLispStr(fnName),
              " ",
              xacLispStr(argsStr),
              " ",
              xacLispStr(capsStr),
              " ",
              maxBytes,
              " ",
              maxSteps,
              noTcPart,
              ")"
            ]
          );
          return xacLetOkWith(
            e(
              xacErrOpts(
                opts,
                "eval-fast",
                (
                  al_equal(e, "daemon not running")
                    ? "eval-fast requires a running daemon (run --daemon-start first)"
                    : e
                ),
                1n,
                t0
              )
            ),
            (compiler(xacResolveCompiler(opts, selfDir)))(rep(xacEvalRpc(opts, compiler, req))),
            (al_truthy(xacStartsWithP(rep, "OK ")) ? (() => {
              const valS = al_sub(rep, 3n, al_len(rep));
              const ms = xacFormatMs((sysTimeNs() - t0));
              if (al_truthy((opts.get("json") ?? null))) {
                print(
                  bytesConcat(
                    [
                      "{\"ok\":true,\"stage\":\"eval-fast\",\"fn\":",
                      xacJsonStr(fnName),
                      ",\"result\":",
                      xacJsonStr(valS),
                      ",\"ms\":",
                      ms,
                      "}"
                    ]
                  )
                );
              } else {
                print(valS);
              }
              return 0n;
            })() : (al_truthy(xacStartsWithP(rep, "ERR ")) ? (() => {
              const emsg = al_sub(rep, 4n, al_len(rep));
              if (al_truthy((opts.get("json") ?? null))) {
                return xacEmitJsonErrFn("eval-fast", emsg, fnName, 1n, t0);
              } else {
                xacWriteStderr(("xa_cli: error: " + emsg + "\n"));
                return 1n;
              }
            })() : xacErrOpts(opts, "eval-fast", ("unexpected daemon reply: " + rep), 1n, t0)))
          );
        })()
      );
    }
  }
}

/** Locate a trusted Lean 4 executable in PATH or owner-verified ~/.local/~/.elan directories. */
/** @caps (!fs-ro !exec !try) @returns {unknown} */
function xacProbeLeanExe() {
  const shCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi";
  const ex = sysExec(["/bin/sh", "-c", shCmd], "");
  const out = xacTrim(nth(1n, ex));
  if (((al_len(out) > 0n) && al_truthy(xacExecutableP(out)))) {
    return out;
  } else {
    return null;
  }
}

/** Tail-recursively count occurrences of a single byte value in text using bytes-find-byte. */
/** @param {string} text @param {bigint} b @param {bigint} pos @param {bigint} acc @returns {bigint} */
function xacCountByteLoop(text, b, pos, acc) {
  const hit = bytesFindByte(text, pos, b);
  if ((hit < 0n)) {
    return acc;
  } else {
    return xacCountByteLoop(text, b, al_wrap((hit + 1n)), al_wrap((acc + 1n)));
  }
}

/** Tail-recursively count non-overlapping occurrences of a multi-byte substring. */
/** @param {string} text @param {string} needle @param {bigint} pos @param {bigint} nlen @param {bigint} acc @returns {bigint} */
function xacCountSubstrLoop(text, needle, pos, nlen, acc) {
  const hit = stringFind(text, needle, pos);
  if ((hit < 0n)) {
    return acc;
  } else {
    return xacCountSubstrLoop(text, needle, (hit + nlen), nlen, (acc + 1n));
  }
}

/** Count occurrences of needle in text, dispatching single-byte needles to the fast byte scanner. */
/** @param {unknown} text @param {unknown} needle @returns {bigint} */
function xacCountSubstr(text, needle) {
  if (((text === null) || (needle === null) || (al_len(needle) === 0n))) {
    return 0n;
  } else if ((al_len(needle) === 1n)) {
    return xacCountByteLoop(text, al_at(needle, 0n), 0n, 0n);
  } else {
    return xacCountSubstrLoop(text, needle, 0n, al_len(needle), 0n);
  }
}

/** Count lines in a text buffer for verification summary metrics. */
/** @param {unknown} text @returns {bigint} */
function xacCountLines(text) {
  if (((text === null) || (al_len(text) === 0n))) {
    return 0n;
  } else {
    const nls = xacCountSubstr(text, "\n");
    if ((al_at(text, -1n) === 10n)) {
      return nls;
    } else {
      return (nls + 1n);
    }
  }
}

/** Check whether a byte can start a Lean 4 identifier (ASCII letter or underscore). */
/** @param {bigint} c @returns {boolean} */
function xacLeanIdentStartP(c) {
  return (
    (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
    ((al_bool((c >= 65n)) && al_bool((c <= 90n))) || al_bool((c === 95n)))
  );
}

/** Check whether a byte can continue a Lean 4 identifier (alphanumeric, underscore, or prime). */
/** @param {bigint} c @returns {boolean} */
function xacLeanIdentCharP(c) {
  return (
    (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
    (
      (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
      ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || (al_bool((c === 95n)) || al_bool((c === 39n))))
    )
  );
}

/** Advance past a Lean 4 character literal (including escapes and UTF-8 code points) when scanning Lean source. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacLeanSkipChar(s, i, n) {
  if ((i >= n)) {
    return i;
  } else {
    const c = al_at(s, i);
    if (((c === 39n) || (c === 10n) || (c === 13n))) {
      return i;
    } else if ((c === 92n)) {
      if ((al_wrap((i + 1n)) >= n)) {
        return i;
      } else {
        const e1 = al_at(s, al_wrap((i + 1n)));
        const closePos = ((e1 === 120n) ? al_wrap((i + 4n)) : ((e1 === 117n) ? al_wrap((i + 6n)) : ((e1 === 85n) ? al_wrap((i + 10n)) : al_wrap((i + 2n)))));
        if (((closePos < n) && (al_at(s, closePos) === 39n))) {
          return al_wrap((closePos + 1n));
        } else {
          return i;
        }
      }
    } else {
      const w = ((c < 128n) ? 1n : (((c >= 192n) && (c < 224n)) ? 2n : (((c >= 224n) && (c < 240n)) ? 3n : ((c >= 240n) ? 4n : 1n))));
      const closePos = al_wrap((i + w));
      if (((closePos < n) && (al_at(s, closePos) === 39n))) {
        return al_wrap((closePos + 1n));
      } else {
        return i;
      }
    }
  }
}

/**
 * Identify Lean 4 soundness-bypassing tokens (sorry, admit, sorryAx, axiom, opaque, unsafe, extern, partial, native_decide).
 * Extraction leaves unmodelled results to an explicit AValModel, so no `opaque` constant is ever legitimate output.
 */
/** @param {string} tok @returns {boolean} */
function xacLeanForbiddenTokP(tok) {
  return (
    al_equal(tok, "sorry") ||
    (
      al_equal(tok, "admit") ||
      (
        al_equal(tok, "sorryAx") ||
        (
          al_equal(tok, "axiom") ||
          (
            al_equal(tok, "opaque") ||
            (
              al_equal(tok, "unsafe") ||
              (
                al_equal(tok, "implemented_by") ||
                (al_equal(tok, "extern") || (al_equal(tok, "partial") || al_equal(tok, "native_decide")))
              )
            )
          )
        )
      )
    )
  );
}

/** Scan Lean 4 output lines for any case-insensitive 'warning:' diagnostic. */
/** @param {string} text @param {bigint} i @param {bigint} n @returns {boolean} */
function xacHasLeanWarningLoop(text, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const nl = xacFindNl(text, i, n);
    const line = stringDowncase(al_sub(text, i, nl));
    const nxt = ((nl < n) ? al_wrap((nl + 1n)) : n);
    if (al_truthy(xacStrContainsP(line, "warning:"))) {
      return true;
    } else {
      return xacHasLeanWarningLoop(text, nxt, n);
    }
  }
}

/** Return true if Lean 4 kernel output contains any warning line. */
/** @param {unknown} text @returns {boolean} */
function xacHasLeanWarningP(text) {
  if ((text === null)) {
    return null;
  } else {
    return xacHasLeanWarningLoop(text, 0n, al_len(text));
  }
}

/** Skip from '--' through the end of the current line in Lean 4 source. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacLeanSkipLineComment(s, i, n) {
  if ((i >= n)) {
    return n;
  } else if ((al_at(s, i) === 10n)) {
    return al_wrap((i + 1n));
  } else {
    return xacLeanSkipLineComment(s, al_wrap((i + 1n)), n);
  }
}

/** Skip nested Lean 4 '/- ... -/' block comments while tracking nesting depth. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @returns {bigint} */
function xacLeanSkipBlockComment(s, i, n, depth) {
  if (((i >= n) || (depth <= 0n))) {
    return i;
  } else {
    const c = al_at(s, i);
    if (((c === 47n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 45n))) {
      return xacLeanSkipBlockComment(s, al_wrap((i + 2n)), n, al_wrap((depth + 1n)));
    } else if (((c === 45n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 47n))) {
      return xacLeanSkipBlockComment(s, al_wrap((i + 2n)), n, al_wrap((depth - 1n)));
    } else {
      return xacLeanSkipBlockComment(s, al_wrap((i + 1n)), n, depth);
    }
  }
}

/** Skip a double-quoted Lean 4 string literal, respecting backslash escapes. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacLeanSkipStr(s, i, n) {
  if ((i >= n)) {
    return n;
  } else {
    const c = al_at(s, i);
    if ((c === 34n)) {
      return al_wrap((i + 1n));
    } else if ((c === 92n)) {
      return xacLeanSkipStr(s, al_wrap((i + 2n)), n);
    } else {
      return xacLeanSkipStr(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Scan inside an interpolated Lean 4 s!"..." string until closing quote or an embedded '{' expression. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {[boolean, bigint]} */
function xacLeanSkipInterpStr(s, i, n) {
  if ((i >= n)) {
    return cons(null, n);
  } else {
    const c = al_at(s, i);
    if ((c === 34n)) {
      return cons(null, al_wrap((i + 1n)));
    } else if ((c === 92n)) {
      return xacLeanSkipInterpStr(s, al_wrap((i + 2n)), n);
    } else if ((c === 123n)) {
      return cons(true, al_wrap((i + 1n)));
    } else {
      return xacLeanSkipInterpStr(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Count leading '#' delimiters of a Lean 4 raw string literal r#"..."#. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} cnt @returns {[bigint, bigint]} */
function xacLeanCountHashes(s, i, n, cnt) {
  if (((i < n) && (al_at(s, i) === 35n))) {
    return xacLeanCountHashes(s, al_wrap((i + 1n)), n, al_wrap((cnt + 1n)));
  } else {
    return cons(cnt, i);
  }
}

/** Check whether the exact closing count of '#' characters immediately follows a raw string quote. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} rem @returns {boolean} */
function xacLeanMatchHashesP(s, i, n, rem) {
  if ((rem <= 0n)) {
    return true;
  } else if ((i >= n)) {
    return null;
  } else if ((al_at(s, i) === 35n)) {
    return xacLeanMatchHashesP(s, al_wrap((i + 1n)), n, al_wrap((rem - 1n)));
  } else {
    return null;
  }
}

/** Advance past a Lean 4 raw string literal matching its opening '#' count. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} hashes @returns {bigint} */
function xacLeanSkipRawStr(s, i, n, hashes) {
  if ((i >= n)) {
    return n;
  } else if (((al_at(s, i) === 34n) && al_truthy(xacLeanMatchHashesP(s, al_wrap((i + 1n)), n, hashes)))) {
    return al_wrap((al_wrap((i + 1n)) + hashes));
  } else {
    return xacLeanSkipRawStr(s, al_wrap((i + 1n)), n, hashes);
  }
}

/** Scan to the end of a Lean 4 identifier token starting at index i. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacLeanScanIdentEnd(s, i, n) {
  if (((i < n) && al_truthy(xacLeanIdentCharP(al_at(s, i))))) {
    return xacLeanScanIdentEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/**
 * Source reader: the compiler's own pure try-parse-lisp (authoritative; same grammar every mode compiles with), adapted
 * to the (ok-flag . forms-or-message) convention used here.
 * the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
 */
/** @param {unknown} msg @returns {unknown} */
function xacLcFirst(msg) {
  if ((stringp(msg) && (al_len(msg) > 0n))) {
    return (stringDowncase(al_sub(msg, 0n, 1n)) + al_sub(msg, 1n, al_len(msg)));
  } else {
    return msg;
  }
}

/** Parse Alien source via pure try-parse-lisp, normalizing errors to (nil . msg) without requiring !try. */
/** @param {string} src @returns {XacResult<unknown>} */
function xacParseLisp(src) {
  const r = tryParseLisp(src);
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return cons(true, al_at(r, 1n));
  } else {
    return cons(null, xacLcFirst(al_at(r, 1n)));
  }
}

/** Check whether a byte is Alien Lisp whitespace (space, tab, LF, CR). */
/** @param {bigint} cc @returns {boolean} */
function xacIsWs(cc) {
  return (
    al_bool((cc === 32n)) ||
    (al_bool((cc === 9n)) || (al_bool((cc === 10n)) || al_bool((cc === 13n))))
  );
}

/** Skip whitespace and `;...\n` comments in raw Alien source bytes. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacFsSkipWs(s, i, n) {
  const p = bytesSkipWs(s, i);
  if (((p < n) && (al_at(s, p) === 59n))) {
    const nl = bytesFindByte(s, al_wrap((p + 1n)), 10n);
    if ((nl < 0n)) {
      return n;
    } else {
      return xacFsSkipWs(s, al_wrap((nl + 1n)), n);
    }
  } else {
    return p;
  }
}

/** Skip a `"..."` or `|...|` literal body starting after the opening quote `q`, returning index after closing `q` or -1. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} q @returns {bigint} */
function xacFsSkipLit(s, i, n, q) {
  if ((i >= n)) {
    return -1n;
  } else {
    const c = al_at(s, i);
    if ((c === 92n)) {
      if ((al_wrap((i + 1n)) < n)) {
        return xacFsSkipLit(s, al_wrap((i + 2n)), n, q);
      } else {
        return -1n;
      }
    } else if ((c === q)) {
      return al_wrap((i + 1n));
    } else {
      return xacFsSkipLit(s, al_wrap((i + 1n)), n, q);
    }
  }
}

/** Skip balanced `(...)` bytes starting at `i` with open `depth`, returning index after matching `)` or -1 on syntax/dot edge cases. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @returns {bigint} */
function xacFsSkipBalanced(s, i, n, depth) {
  if ((i >= n)) {
    return -1n;
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 9n) || (c === 10n) || (c === 13n))) {
      return xacFsSkipBalanced(s, bytesSkipWs(s, i), n, depth);
    } else if ((c === 59n)) {
      const nl = bytesFindByte(s, al_wrap((i + 1n)), 10n);
      if ((nl < 0n)) {
        return -1n;
      } else {
        return xacFsSkipBalanced(s, al_wrap((nl + 1n)), n, depth);
      }
    } else if ((c === 34n)) {
      const e = xacFsSkipLit(s, al_wrap((i + 1n)), n, 34n);
      if ((e < 0n)) {
        return -1n;
      } else {
        return xacFsSkipBalanced(s, e, n, depth);
      }
    } else if ((c === 124n)) {
      const e = xacFsSkipLit(s, al_wrap((i + 1n)), n, 124n);
      if ((e < 0n)) {
        return -1n;
      } else {
        return xacFsSkipBalanced(s, e, n, depth);
      }
    } else if ((c === 40n)) {
      return xacFsSkipBalanced(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)));
    } else if ((c === 41n)) {
      if ((depth <= 1n)) {
        return al_wrap((i + 1n));
      } else {
        return xacFsSkipBalanced(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)));
      }
    } else if (((c === 39n) || (c === 96n) || (c === 44n))) {
      const j = (
        ((c === 44n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 64n))
          ? al_wrap((i + 2n))
          : al_wrap((i + 1n))
      );
      const q = xacFsSkipWs(s, j, n);
      if (((q >= n) || (al_at(s, q) === 41n))) {
        return -1n;
      } else {
        return xacFsSkipBalanced(s, j, n, depth);
      }
    } else if ((c === 35n)) {
      if (((al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 40n))) {
        return xacFsSkipBalanced(s, al_wrap((i + 2n)), n, al_wrap((depth + 1n)));
      } else {
        const e = bytesScanAtom(s, i);
        if ((e <= i)) {
          return -1n;
        } else {
          return xacFsSkipBalanced(s, e, n, depth);
        }
      }
    } else {
      const e = bytesScanAtom(s, i);
      if (((al_wrap((e - i)) === 1n) && (c === 46n))) {
        return -1n;
      } else {
        return xacFsSkipBalanced(s, e, n, depth);
      }
    }
  }
}

/** Skip one S-expression datum starting at non-whitespace `i`, returning index after datum or -1 on malformed input. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacFsSkipDatum(s, i, n) {
  const p = xacFsSkipWs(s, i, n);
  if ((p >= n)) {
    return -1n;
  } else {
    const c = al_at(s, p);
    if ((c === 41n)) {
      return -1n;
    } else if ((c === 40n)) {
      return xacFsSkipBalanced(s, al_wrap((p + 1n)), n, 1n);
    } else if ((c === 34n)) {
      return xacFsSkipLit(s, al_wrap((p + 1n)), n, 34n);
    } else if ((c === 124n)) {
      return xacFsSkipLit(s, al_wrap((p + 1n)), n, 124n);
    } else if (((c === 39n) || (c === 96n))) {
      return xacFsSkipDatum(s, al_wrap((p + 1n)), n);
    } else if ((c === 44n)) {
      const nx = (
        ((al_wrap((p + 1n)) < n) && (al_at(s, al_wrap((p + 1n))) === 64n))
          ? al_wrap((p + 2n))
          : al_wrap((p + 1n))
      );
      return xacFsSkipDatum(s, nx, n);
    } else if (((c === 35n) && (al_wrap((p + 1n)) < n) && (al_at(s, al_wrap((p + 1n))) === 40n))) {
      return xacFsSkipBalanced(s, al_wrap((p + 2n)), n, 1n);
    } else {
      const e = bytesScanAtom(s, p);
      if (((e <= p) || ((al_wrap((e - p)) === 1n) && (c === 46n)))) {
        return -1n;
      } else {
        return e;
      }
    }
  }
}

/** Parse a single isolated `(import ...)` slice with `xac-parse-lisp` and validate it via `xac-check-import-form`. */
// local
/** @param {string} slice @param {unknown} curMod @param {XacStrset} seen @param {XacStrlist} impsRev @returns {readonly unknown[]} */
function xacFsParseImport(slice, curMod, seen, impsRev) {
  const pr = xacParseLisp(slice);
  if ((!(al_truthy(head(pr)) && pairp(tail(pr)) && (tail(tail(pr)) === null)))) {
    return [sym("fallback"), null, null];
  } else {
    const ir = xacCheckImportForm(head(tail(pr)), curMod, seen, impsRev);
    if (al_truthy(head(ir))) {
      return [sym("ok"), head(tail(ir)), tail(tail(ir))];
    } else {
      return [sym("err"), tail(ir), null];
    }
  }
}

/** Scan immediate children of `(module <name> ...)` for `(import ...)` forms without constructing a full AST. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {string} curMod @param {XacStrset} seen @param {XacStrlist} impsRev @returns {readonly unknown[]} */
function xacFsModBody(s, i, n, curMod, seen, impsRev) {
  const p = xacFsSkipWs(s, i, n);
  if ((p >= n)) {
    return [sym("fallback"), 0n, null, null];
  } else {
    const c = al_at(s, p);
    if ((c === 41n)) {
      return [sym("ok"), al_wrap((p + 1n)), seen, impsRev];
    } else if ((c === 40n)) {
      const hp = xacFsSkipWs(s, al_wrap((p + 1n)), n);
      if ((hp >= n)) {
        return [sym("fallback"), 0n, null, null];
      } else {
        const hc = al_at(s, hp);
        if ((hc === 124n)) {
          return [sym("fallback"), 0n, null, null];
        } else if (((hc === 41n) ||
          (hc === 40n) ||
          (hc === 34n) ||
          (hc === 39n) ||
          (hc === 96n) ||
          (hc === 44n) ||
          (hc === 35n))) {
          const end = xacFsSkipBalanced(s, al_wrap((p + 1n)), n, 1n);
          if ((end < 0n)) {
            return [sym("fallback"), 0n, null, null];
          } else {
            return xacFsModBody(s, end, n, curMod, seen, impsRev);
          }
        } else {
          const he = bytesScanAtom(s, hp);
          const hlen = al_wrap((he - hp));
          const hd = ((hlen === 6n) ? stringDowncase(al_sub(s, hp, he)) : "");
          if (al_equal(hd, "module")) {
            return [sym("fallback"), 0n, null, null];
          } else if (al_equal(hd, "import")) {
            const end = xacFsSkipBalanced(s, he, n, 1n);
            if ((end < 0n)) {
              return [sym("fallback"), 0n, null, null];
            } else {
              const ir = xacFsParseImport(al_sub(s, p, end), curMod, seen, impsRev);
              if (al_eq(al_at(ir, 0n), sym("ok"))) {
                return xacFsModBody(s, end, n, curMod, al_at(ir, 1n), al_at(ir, 2n));
              } else if (al_eq(al_at(ir, 0n), sym("err"))) {
                return [sym("err"), 0n, al_at(ir, 1n), null];
              } else {
                return [sym("fallback"), 0n, null, null];
              }
            }
          } else {
            const end = xacFsSkipBalanced(s, he, n, 1n);
            if ((end < 0n)) {
              return [sym("fallback"), 0n, null, null];
            } else {
              return xacFsModBody(s, end, n, curMod, seen, impsRev);
            }
          }
        }
      }
    } else {
      const end = xacFsSkipDatum(s, p, n);
      if ((end < 0n)) {
        return [sym("fallback"), 0n, null, null];
      } else {
        return xacFsModBody(s, end, n, curMod, seen, impsRev);
      }
    }
  }
}

/** Scan top-level forms in raw source bytes, extracting inline module names, imports, and single-module flag without full AST allocation. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {XacStrset} inlines @param {XacStrset} seen @param {XacStrlist} impsRev @param {bigint} topCnt @param {boolean} firstMod @returns {readonly unknown[]} */
function xacFsTop(s, i, n, inlines, seen, impsRev, topCnt, firstMod) {
  const p = xacFsSkipWs(s, i, n);
  if ((p >= n)) {
    return [sym("ok"), inlines, reverse(impsRev), ((topCnt === 1n) ? firstMod : null)];
  } else {
    const c = al_at(s, p);
    if ((c === 41n)) {
      return [sym("fallback"), null, null, null];
    } else if ((c === 40n)) {
      const hp = xacFsSkipWs(s, al_wrap((p + 1n)), n);
      if ((hp >= n)) {
        return [sym("fallback"), null, null, null];
      } else {
        const hc = al_at(s, hp);
        if ((hc === 124n)) {
          return [sym("fallback"), null, null, null];
        } else if (((hc === 41n) ||
          (hc === 40n) ||
          (hc === 34n) ||
          (hc === 39n) ||
          (hc === 96n) ||
          (hc === 44n) ||
          (hc === 35n))) {
          const end = xacFsSkipBalanced(s, al_wrap((p + 1n)), n, 1n);
          if ((end < 0n)) {
            return [sym("fallback"), null, null, null];
          } else {
            return xacFsTop(s, end, n, inlines, seen, impsRev, al_wrap((topCnt + 1n)), firstMod);
          }
        } else {
          const he = bytesScanAtom(s, hp);
          const hlen = al_wrap((he - hp));
          const hd = ((hlen === 6n) ? stringDowncase(al_sub(s, hp, he)) : "");
          if (al_equal(hd, "import")) {
            const end = xacFsSkipBalanced(s, he, n, 1n);
            if ((end < 0n)) {
              return [sym("fallback"), null, null, null];
            } else {
              const ir = xacFsParseImport(al_sub(s, p, end), null, seen, impsRev);
              if (al_eq(al_at(ir, 0n), sym("ok"))) {
                return xacFsTop(s, end, n, inlines, al_at(ir, 1n), al_at(ir, 2n), al_wrap((topCnt + 1n)), firstMod);
              } else if (al_eq(al_at(ir, 0n), sym("err"))) {
                return [sym("err"), al_at(ir, 1n), null, null];
              } else {
                return [sym("fallback"), null, null, null];
              }
            }
          } else if (al_equal(hd, "module")) {
            const np = xacFsSkipWs(s, he, n);
            const nc = ((np < n) ? al_at(s, np) : 0n);
            if (((np >= n) ||
              al_truthy(xacIsDelim(nc)) ||
              (nc === 34n) ||
              (nc === 124n) ||
              (nc === 39n) ||
              (nc === 96n) ||
              (nc === 44n))) {
              return [sym("fallback"), null, null, null];
            } else {
              const ne = bytesScanAtom(s, np);
              const npr = xacParseLisp(al_sub(s, np, ne));
              const msym = (
                (al_truthy(head(npr)) &&
                  pairp(tail(npr)) &&
                  (tail(tail(npr)) === null) &&
                  symbolp(head(tail(npr))) &&
                  (!(head(tail(npr)) === null)))
                  ? head(tail(npr))
                  : null
              );
              if ((msym === null)) {
                return [sym("fallback"), null, null, null];
              } else {
                const mnm = al_str(msym);
                const mb = xacFsModBody(s, ne, n, mnm, seen, impsRev);
                if (al_eq(al_at(mb, 0n), sym("ok"))) {
                  return xacFsTop(s, al_at(mb, 1n), n, mapPut(inlines, mnm, true), al_at(mb, 2n), al_at(mb, 3n), al_wrap((topCnt + 1n)), (al_truthy(firstMod) ? firstMod : al_bool((topCnt === 0n))));
                } else if (al_eq(al_at(mb, 0n), sym("err"))) {
                  return [sym("err"), al_at(mb, 2n), null, null];
                } else {
                  return [sym("fallback"), null, null, null];
                }
              }
            }
          } else {
            const end = xacFsSkipBalanced(s, he, n, 1n);
            if ((end < 0n)) {
              return [sym("fallback"), null, null, null];
            } else {
              return xacFsTop(s, end, n, inlines, seen, impsRev, al_wrap((topCnt + 1n)), firstMod);
            }
          }
        }
      }
    } else {
      const end = xacFsSkipDatum(s, p, n);
      if ((end < 0n)) {
        return [sym("fallback"), null, null, null];
      } else {
        return xacFsTop(s, end, n, inlines, seen, impsRev, al_wrap((topCnt + 1n)), firstMod);
      }
    }
  }
}

/** Zero-AST fast import/module header scanner returning `#('ok inlines imps single-p)`, `#('err msg ...)`, or `#('fallback ...)`. */
/** @param {string} txt @returns {readonly unknown[]} */
function xacFastScanImports(txt) {
  const n = al_len(txt);
  const start = xacSkipShebang(txt, n);
  return xacFsTop(txt, start, n, new Map(), new Map(), null, 0n, null);
}

/** Check whether a byte terminates an Alien Lisp symbol token (whitespace, parens, comment, quote, comma, backquote). */
/** @param {bigint} cc @returns {boolean} */
function xacIsDelim(cc) {
  return al_or(
    xacIsWs(cc),
    () => (
      al_bool((cc === 40n)) ||
      (
        al_bool((cc === 41n)) ||
        (
          al_bool((cc === 59n)) ||
          (
            al_bool((cc === 34n)) ||
            (al_bool((cc === 39n)) || (al_bool((cc === 44n)) || al_bool((cc === 96n))))
          )
        )
      )
    )
  );
}

/** Skip an Alien ';' line comment up to the next LF byte or end of buffer. */
/** @param {string} s @param {bigint} idx @param {bigint} n @returns {bigint} */
function xacSkipComment(s, idx, n) {
  const nl = bytesFindByte(s, idx, 10n);
  if ((nl < 0n)) {
    return n;
  } else {
    return nl;
  }
}

/** Skip an Alien double-quoted string literal, honoring backslash escapes. */
/** @param {string} s @param {bigint} idx @param {bigint} n @returns {bigint} */
function xacSkipStrBytes(s, idx, n) {
  if ((idx >= n)) {
    return n;
  } else {
    const cc = al_at(s, idx);
    if ((cc === 34n)) {
      return al_wrap((idx + 1n));
    } else if (((cc === 92n) && (al_wrap((idx + 1n)) < n))) {
      return xacSkipStrBytes(s, al_wrap((idx + 2n)), n);
    } else {
      return xacSkipStrBytes(s, al_wrap((idx + 1n)), n);
    }
  }
}

/**
 * Forward the opt-in wasm32 flags onto a reversed compiler argv; the preset goes first so an explicit
 * --wasm-min-pages after it still overrides its page floor.
 */
/** @param {XacOpts} opts @param {XacStrlist} rev @returns {XacStrlist} */
function xacPushWasmFlags(opts, rev) {
  const r0 = xacPushOptFlag(rev, "--wasm-embedded", (opts.get("wasm-embedded") ?? null));
  const r1 = xacPushOptFlag(r0, "--wasm-no-eh", (opts.get("wasm-no-eh") ?? null));
  const r2 = xacPushOptFlag(r1, "--wasm-no-simd", (opts.get("wasm-no-simd") ?? null));
  const r3 = xacPushOptFlag(r2, "--wasm-no-tail-call", (opts.get("wasm-no-tail-call") ?? null));
  const r4 = xacPushOptFlag(r3, "--wasm-compact", (opts.get("wasm-compact") ?? null));
  const r5 = xacPushOptFlag(r4, "--wasm-strip", (opts.get("wasm-strip") ?? null));
  const r6 = xacPushOptFlag(r5, "--wasm-import-memory", (opts.get("wasm-import-memory") ?? null));
  const r7 = xacPushOptKv(r6, "--wasm-min-pages", (opts.get("wasm-min-pages") ?? null));
  const r8 = xacPushOptKv(r7, "--wasm-max-pages", (opts.get("wasm-max-pages") ?? null));
  return xacPushOptKv(r8, "--wasm-stack-size", (opts.get("wasm-stack-size") ?? null));
}

