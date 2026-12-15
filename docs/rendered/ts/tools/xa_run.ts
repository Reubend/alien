// [Alien pure view (ts) | 2 fns, 0 structs | 1 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}

/** Exported standalone alien-run entrypoint: parse options, resolve toolchain, and dispatch run or self-test. */
/** @caps (!io !fs !exec !try) */
export function xaCliMain(): bigint {
  const argv = sysArgv();
  const argv0 = al_list_head_or(argv, "");
  const args = ((argv === null) ? null : tail(argv));
  if ((args === null)) {
    return xarErr("no script given (use --help for usage)", 2n);
  } else {
    return xarLetOkWith(
      e(xarErr(e, 2n)),
      (opts(xarParseArgsLoop(args, xarDefaultOpts())))(),
      (al_truthy(al_map_get_or(opts, "help", null)) ? xarPrintHelp() : (al_truthy(al_map_get_or(opts, "self-test", null)) ? (
        al_truthy(xarSelfTestConflictP(opts))
          ? xarErr("--self-test cannot be combined with a script or execution options", 2n)
          : (() => {
            const selfExe = xarRealSelfExe(argv0);
            const selfDir = (al_truthy(xarAbsPathP(selfExe)) ? xarDirname(selfExe) : "");
            const mnts = xarLoadMountinfo();
            return xarRunSelfTest(opts, selfExe, selfDir, mnts);
          })()
      ) : ((al_truthy(al_map_get_or(opts, "strict-types", null)) &&
        al_truthy(al_map_get_or(opts, "no-typecheck", null))) ? xarErr("--strict-types cannot be combined with --no-typecheck", 2n) : ((al_truthy(al_map_get_or(opts, "build-only", null)) &&
        al_truthy(al_map_get_or(opts, "no-cache", null))) ? xarErr("--build-only cannot be combined with --no-cache", 2n) : ((al_map_get_or(opts, "script", null) === null) ? xarErr("missing <script.aln> (use --help for usage)", 2n) : (() => {
        const scriptPath = al_map_get_or(opts, "script", "");
        if (((al_len(scriptPath) === 0n) || al_truthy(xarHasBadCtrlP(scriptPath)))) {
          return xarErr("invalid script path", 1n);
        } else if ((!al_truthy(xarRegularFileP(scriptPath)))) {
          return xarErr(("script file not found or not a regular file: " + scriptPath), 1n);
        } else {
          const selfDir = xarRealSelfDir(argv0);
          const procEnv = xarLoadProcEnv();
          const procSt = xarLoadProcStatus();
          const mnts = xarLoadMountinfo();
          return xarLetOkWith(
            e(xarErr(e, 1n)),
            (cli(xarResolveTool(al_map_get_or(opts, "cli", null), selfDir, ["alien"], "alien CLI", "--cli", mnts)))(
              compiler(
                xarResolveTool(
                  al_map_get_or(opts, "compiler", null),
                  selfDir,
                  ["alien-compiler", "xa_stage2"],
                  "compiler",
                  "--compiler",
                  mnts
                )
              )
            ),
            (() => {
              const repoRoot = xarDetectRepoRoot(selfDir, cli);
              return xarLetOkWith(
                e(xarErr(e, 1n)),
                (libDir(xarResolveLibDir(al_map_get_or(opts, "lib-dir", null), repoRoot)))(),
                (() => {
                  const envNoCache = al_equal(xarGetenv(procEnv, "ALIEN_SCRIPT_NO_CACHE"), "1");
                  const noCache = al_or(
                    al_map_get_or(opts, "no-cache", null),
                    () => (
                      al_truthy(envNoCache)
                        ? al_bool((!(al_truthy(al_map_get_or(opts, "build-only", null)))))
                        : null
                    )
                  );
                  if (al_truthy(noCache)) {
                    return xarRunNoCache(opts, cli, compiler, libDir);
                  } else {
                    return xarRunCached(opts, cli, compiler, libDir, repoRoot, procEnv, procSt, mnts);
                  }
                })()
              );
            })()
          );
        }
      })())))))
    );
  }
}

/** Return true when `--self-test` is combined with a script path or script-execution flags (only `--cli`, `--compiler`, and `--gc-size`/`--gc-thresh` are allowed). */
// local
function xarSelfTestConflictP(opts: XarOpts): boolean {
  return (
    (!(al_map_get_or(opts, "script", null) === null))
      ? true
      : al_or(
        al_map_get_or(opts, "build-only", null),
        () => al_or(
          al_map_get_or(opts, "no-cache", null),
          () => al_or(
            al_map_get_or(opts, "no-typecheck", null),
            () => al_or(
              al_map_get_or(opts, "strict-types", null),
              () => al_or(
                al_map_get_or(opts, "o2", null),
                () => al_or(
                  al_map_get_or(opts, "check-contracts", null),
                  () => al_or(
                    al_map_get_or(opts, "fast", null),
                    () => al_or(
                      al_map_get_or(opts, "shake", null),
                      () => (
                        al_bool((!(al_map_get_or(opts, "caps", null) === null))) ||
                        (
                          al_bool((!(al_map_get_or(opts, "lib-dir", null) === null))) ||
                          al_bool((!(al_map_get_or(opts, "cache-dir", null) === null)))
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

