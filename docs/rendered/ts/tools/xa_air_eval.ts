// [Alien pure view (ts) | 7 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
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

/** Prints `alien-air-eval` CLI usage and supported flags to stdout and returns exit code 0. */
/** @caps !io */
export function xairePrintHelp(): bigint {
  print("Usage: alien-air-eval [OPTIONS]");
  print("  --self-test           Run built-in AIR-H + AIR-L + fact-check self-test suite");
  print("  --file <path>         Load AIR module from file");
  print("  --eval '<air-mod>'    Load AIR module from string");
  print("  --call <fn>           Entry function (default: xa_main or main)");
  print("  --args '(<arg> ...)'  Optional ALIEN literal args");
  print("  --check-facts         Assert dynamic facts (§4.2) at defs, h.refine & params");
  print("  --fuel <N>            Execution fuel limit (default: 10000000)");
  print("  --expect-trap <KIND>  Exit 0 when execution traps with KIND");
  print("  --help, -h            Show this help message");
  return 0n;
}

/** Constructs the default CLI option map (including the default 10,000,000 fuel limit). */
export function xaireDefaultCfg(): XaaeStrMap {
  const m = new Map();
  const m_2 = mapPut(m, "self-test", null);
  const m_3 = mapPut(m_2, "file", null);
  const m_4 = mapPut(m_3, "eval", null);
  const m_5 = mapPut(m_4, "call", null);
  const m_6 = mapPut(m_5, "args", null);
  const m_7 = mapPut(m_6, "check-facts", null);
  const m_8 = mapPut(m_7, "fuel", 10000000n);
  const m_9 = mapPut(m_8, "expect-trap", null);
  const m_10 = mapPut(m_9, "help", null);
  return m_10;
}

/**
 * Tail-recursively parses CLI flags (`--self-test`, `--file`, `--eval`, `--call`, `--args`,
 * `--check-facts`, `--fuel`, `--expect-trap`, `--help`).
 */
export function xaireParseCli(args: XaaeStrList, cfg: XaaeStrMap): XaaeParseRes {
  if ((args === null)) {
    return cons(true, cfg);
  } else {
    const a = head(args);
    const rem = tail(args);
    if ((al_equal(a, "--help") || al_equal(a, "-h"))) {
      return xaireParseCli(rem, mapPut(cfg, "help", true));
    } else if (al_equal(a, "--self-test")) {
      return xaireParseCli(rem, mapPut(cfg, "self-test", true));
    } else if (al_equal(a, "--check-facts")) {
      return xaireParseCli(rem, mapPut(cfg, "check-facts", true));
    } else if (al_equal(a, "--file")) {
      if ((rem === null)) {
        return cons(null, "missing value for --file");
      } else {
        return xaireParseCli(tail(rem), mapPut(cfg, "file", head(rem)));
      }
    } else if (al_equal(a, "--eval")) {
      if ((rem === null)) {
        return cons(null, "missing value for --eval");
      } else {
        return xaireParseCli(tail(rem), mapPut(cfg, "eval", head(rem)));
      }
    } else if (al_equal(a, "--call")) {
      if ((rem === null)) {
        return cons(null, "missing value for --call");
      } else {
        return xaireParseCli(tail(rem), mapPut(cfg, "call", head(rem)));
      }
    } else if (al_equal(a, "--args")) {
      if ((rem === null)) {
        return cons(null, "missing value for --args");
      } else {
        return xaireParseCli(tail(rem), mapPut(cfg, "args", head(rem)));
      }
    } else if (al_equal(a, "--fuel")) {
      if ((rem === null)) {
        return cons(null, "missing value for --fuel");
      } else {
        const fs = head(rem);
        const fv = (
          ((al_len(fs) === 0n) || (al_len(fs) > 19n) || (al_at(fs, 0n) === 45n))
            ? null
            : xaireParseIntStr(fs)
        );
        if (((fv === null) || (!al_truthy(fixnump(fv))) || (fv < 0n))) {
          return cons(null, ("invalid --fuel value: " + fs));
        } else {
          return xaireParseCli(tail(rem), mapPut(mapPut(cfg, "fuel", fv), "fuel-set", true));
        }
      }
    } else if (al_equal(a, "--expect-trap")) {
      if ((rem === null)) {
        return cons(null, "missing value for --expect-trap");
      } else {
        return xaireParseCli(tail(rem), mapPut(cfg, "expect-trap", head(rem)));
      }
    } else {
      return cons(null, ("unknown option: " + a));
    }
  }
}

/** Parses the `--args` S-expression string into a proper list of entry arguments, rejecting malformed or dotted lists. */
export function xaireParseCliArgsStr(s: string | null): XaaeParseRes {
  if ((s === null)) {
    return xaireOk(null);
  } else {
    const pr = xaireSafeParseLisp(s);
    if (al_truthy(xaireErrP(pr))) {
      return pr;
    } else {
      const fs = tail(pr);
      if ((fs === null)) {
        return xaireOk(null);
      } else if (((tail(fs) === null) && al_truthy(xaireProperListP(head(fs))))) {
        return xaireOk(head(fs));
      } else {
        return xaireErr("invalid --args: expected exactly one proper list");
      }
    }
  }
}

/** Prints a CLI usage error to stderr and returns exit code 2. */
/** @caps !io */
export function xaireUsageErr(msg: string): bigint {
  printErr(("alien-air-eval: error: " + msg));
  return 2n;
}

/** Read an AIR module from a regular file, mapping stat/read failures to a CLI diagnostic. */
/** @caps (!fs-ro !try) */
export function xaireReadCliFile(fp: string): XaaeParseRes {
  const r = xaTry(
    (() => {
      const st = sysStat(fp);
      if ((st === null)) {
        return xaireErr(("file not found: " + fp));
      } else if ((!((nth(2n, st) & 61440n) === 32768n))) {
        return xaireErr(("not a regular file: " + fp));
      } else {
        return xaireOk(readFile(fp));
      }
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return xaireErr(("could not read file: " + fp + ": " + al_str(al_at(r, 1n))));
  }
}

/** Exported CLI entrypoint dispatching --help, --self-test, or a module run with --expect-trap. */
/** @caps (!io !fs-ro !try) */
export function xaCliMain(): bigint {
  const pres = xaireParseCli(tail(sysArgv()), xaireDefaultCfg());
  if ((head(pres) === null)) {
    return xaireUsageErr(tail(pres));
  } else {
    const cfg = tail(pres);
    if (al_truthy((cfg.get("help") ?? null))) {
      return xairePrintHelp();
    } else if (al_truthy((cfg.get("self-test") ?? null))) {
      if ((al_truthy((cfg.get("file") ?? null)) ||
        al_truthy((cfg.get("eval") ?? null)) ||
        al_truthy((cfg.get("call") ?? null)) ||
        al_truthy((cfg.get("args") ?? null)) ||
        al_truthy((cfg.get("check-facts") ?? null)) ||
        al_truthy((cfg.get("expect-trap") ?? null)) ||
        al_truthy((cfg.get("fuel-set") ?? null)))) {
        return xaireUsageErr("--self-test cannot be combined with execution options");
      } else {
        return xaireReportSelfTests(xaireRunAllSelfTests(), 0n, 0n);
      }
    } else if ((((cfg.get("file") ?? null) === null) && ((cfg.get("eval") ?? null) === null))) {
      return xaireUsageErr("must specify --self-test, --file <path>, or --eval '<air-module>'");
    } else if (((!((cfg.get("file") ?? null) === null)) && (!((cfg.get("eval") ?? null) === null)))) {
      return xaireUsageErr("cannot specify both --file and --eval");
    } else {
      const srcRes = (
        (!((cfg.get("eval") ?? null) === null))
          ? xaireOk((cfg.get("eval") ?? null))
          : xaireReadCliFile((cfg.get("file") ?? null))
      );
      if (al_truthy(xaireErrP(srcRes))) {
        printErr(("alien-air-eval: error: " + tail(srcRes)));
        return 1n;
      } else {
        const ar = xaireParseCliArgsStr((cfg.get("args") ?? null));
        if (al_truthy(xaireErrP(ar))) {
          return xaireUsageErr(tail(ar));
        } else {
          const res = xaireRunSrc(
            tail(srcRes),
            (cfg.get("call") ?? null),
            tail(ar),
            (cfg.get("fuel") ?? null),
            (cfg.get("check-facts") ?? null)
          );
          const out = xaireResOkStr(res);
          const expTrap = (cfg.get("expect-trap") ?? null);
          print(out);
          if (al_eq(head(res), sym("done"))) {
            if ((expTrap === null)) {
              return 0n;
            } else {
              return 1n;
            }
          } else if (al_eq(head(res), sym("trap"))) {
            if (((!(expTrap === null)) && al_equal(nth(1n, res), expTrap))) {
              return 0n;
            } else {
              return 1n;
            }
          } else if (al_eq(head(res), sym("fact-fail"))) {
            if (((!(expTrap === null)) && al_equal(expTrap, "fact-fail"))) {
              return 0n;
            } else {
              return 1n;
            }
          } else {
            return 1n;
          }
        }
      }
    }
  }
}

