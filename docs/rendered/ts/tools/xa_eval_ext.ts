// [Alien pure view (ts) | 9 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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

/** Format a user-facing CLI flag name for an alien-eval mode symbol. */
// local
function xaeModeFlag(m: unknown): string {
  if (al_eq(m, sym("self-test"))) {
    return "--self-test";
  } else if (al_eq(m, sym("eval-file"))) {
    return "--eval-file";
  } else if (al_eq(m, sym("eval-expr"))) {
    return "--eval";
  } else if (al_eq(m, sym("dist-node2"))) {
    return "--dist-node2";
  } else {
    return "";
  }
}

/** Reject conflicting or repeated mode flags, otherwise continue parsing with `new-mode`. */
// local
function xaeCliSetMode(cur: unknown, newMode: unknown): unknown {
  if ((cur === null)) {
    return null;
  } else {
    return [sym("err"), ("Conflicting mode flags: " + xaeModeFlag(cur) + " and " + xaeModeFlag(newMode))];
  }
}

/** Reject CLI options that the selected mode cannot honor so flags are never silently dropped. */
// local
function xaeCliModeErr(cfg: unknown): unknown {
  const mode = al_at(cfg, 0n);
  const callFn = al_at(cfg, 2n);
  const argsStr = al_at(cfg, 3n);
  const rawFlag = al_at(cfg, 4n);
  const contracts = al_at(cfg, 7n);
  if (((mode === null) || al_eq(mode, sym("err")) || al_eq(mode, sym("help")))) {
    return null;
  } else if (((!(callFn === null)) && (!(al_eq(mode, sym("eval-file")))))) {
    return ("--call cannot be combined with " + xaeModeFlag(mode));
  } else if (((!(argsStr === null)) && (!(al_eq(mode, sym("eval-file")))))) {
    return ("--args cannot be combined with " + xaeModeFlag(mode));
  } else if (((!(argsStr === null)) && (callFn === null))) {
    return "--args requires --call <fn>";
  } else if (((al_eq(mode, sym("self-test")) || al_eq(mode, sym("dist-node2"))) &&
    (al_truthy(rawFlag) || al_truthy(contracts)))) {
    return ((al_truthy(rawFlag) ? "--raw" : "--check-contracts") + " cannot be combined with " + xaeModeFlag(mode));
  } else {
    return null;
  }
}

/** Parse flags once so a path or argument that spells --check-contracts stays data. */
export function xaeCliParse(argv: XaeStrList, mode: unknown, evalFile: unknown, callFn: unknown, argsStr: unknown, rawFlag: boolean, evalExpr: unknown, distArgs: unknown, contracts: boolean): readonly unknown[] {
  if ((argv === null)) {
    const cfg = [mode, evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, contracts];
    const merr = xaeCliModeErr(cfg);
    if ((merr === null)) {
      return cfg;
    } else {
      return [sym("err"), merr];
    }
  } else {
    const a = head(argv);
    const rem = tail(argv);
    if (al_equal(a, "--")) {
      const cfg = [mode, evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, contracts];
      const merr = xaeCliModeErr(cfg);
      if ((merr === null)) {
        return cfg;
      } else {
        return [sym("err"), merr];
      }
    } else if ((al_equal(a, "--gc-size") || al_equal(a, "--gc-thresh"))) {
      if (pairp(rem)) {
        return xaeCliParse(tail(rem), mode, evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, contracts);
      } else {
        return [sym("err"), ("Missing value for " + a)];
      }
    } else if ((al_equal(a, "--gc-stats") || al_equal(a, "--profile"))) {
      return xaeCliParse(rem, mode, evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, contracts);
    } else if (al_equal(a, "--check-contracts")) {
      return xaeCliParse(rem, mode, evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, true);
    } else if ((al_equal(a, "--help") || al_equal(a, "-h"))) {
      return [sym("help")];
    } else if (al_equal(a, "--self-test")) {
      const ce = xaeCliSetMode(mode, sym("self-test"));
      if ((ce === null)) {
        return xaeCliParse(rem, sym("self-test"), evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, contracts);
      } else {
        return ce;
      }
    } else if (al_equal(a, "--raw")) {
      return xaeCliParse(rem, mode, evalFile, callFn, argsStr, true, evalExpr, distArgs, contracts);
    } else if (al_equal(a, "--eval-file")) {
      const ce = xaeCliSetMode(mode, sym("eval-file"));
      if ((!(ce === null))) {
        return ce;
      } else if (pairp(rem)) {
        return xaeCliParse(tail(rem), sym("eval-file"), head(rem), callFn, argsStr, rawFlag, evalExpr, distArgs, contracts);
      } else {
        return [sym("err"), "Missing path for --eval-file"];
      }
    } else if (al_equal(a, "--call")) {
      if (pairp(rem)) {
        return xaeCliParse(tail(rem), mode, evalFile, head(rem), argsStr, rawFlag, evalExpr, distArgs, contracts);
      } else {
        return [sym("err"), "Missing fn for --call"];
      }
    } else if (al_equal(a, "--args")) {
      if (pairp(rem)) {
        return xaeCliParse(tail(rem), mode, evalFile, callFn, head(rem), rawFlag, evalExpr, distArgs, contracts);
      } else {
        return [sym("err"), "Missing sexp for --args"];
      }
    } else if (al_equal(a, "--eval")) {
      const ce = xaeCliSetMode(mode, sym("eval-expr"));
      if ((!(ce === null))) {
        return ce;
      } else if (pairp(rem)) {
        return xaeCliParse(tail(rem), sym("eval-expr"), evalFile, callFn, argsStr, rawFlag, head(rem), distArgs, contracts);
      } else {
        return [sym("err"), "Missing expr for --eval"];
      }
    } else if (al_equal(a, "--dist-node2")) {
      const ce = xaeCliSetMode(mode, sym("dist-node2"));
      if ((!(ce === null))) {
        return ce;
      } else if ((pairp(rem) && pairp(tail(rem)) && pairp(tail(tail(rem))))) {
        return xaeCliParse(tail(tail(tail(rem))), sym("dist-node2"), evalFile, callFn, argsStr, rawFlag, evalExpr, [head(rem), head(tail(rem)), nth(2n, rem)], contracts);
      } else {
        return [sym("err"), "Missing args for --dist-node2"];
      }
    } else {
      return [sym("err"), ("Unknown CLI option: " + a)];
    }
  }
}

/** Prints an evaluation result either raw (for strings under --raw) or formatted via xae-format-sexp. */
/** @caps !io */
export function xaePrintResult(val: unknown, rawFlag: unknown): unknown {
  if ((al_truthy(rawFlag) && stringp(val))) {
    return print(val);
  } else {
    return print(xaeFormatSexp(val));
  }
}

/** Loads and evaluates a regular source file from disk, optionally invoking --call with parsed --args, and returns a process exit code. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeCliEvalFile(path: unknown, callFn: unknown, argsStr: unknown, rawFlag: unknown, contracts: boolean): unknown {
  const stR = xaTry(
    (() => {
      return sysStat(path);
    })
  );
  if ((!(vecp(stR) && al_eq(al_at(stR, 0n), sym("ok"))))) {
    print("Error: cannot read file:", path);
    return 1n;
  } else {
    const st = al_at(stR, 1n);
    if ((st === null)) {
      print("Error: file not found:", path);
      return 1n;
    } else if ((al_truthy(nth(3n, st)) || (!((nth(2n, st) & 61440n) === 32768n)))) {
      print("Error: cannot read file:", path);
      return 1n;
    } else {
      const rd = xaTry(
        (() => {
          return readFile(path);
        })
      );
      if ((!(vecp(rd) && al_eq(al_at(rd, 0n), sym("ok"))))) {
        print("Error: cannot read file:", path);
        return 1n;
      } else {
        const src = al_at(rd, 1n);
        const env = mapPut((al_truthy(contracts) ? xaeMakeEnvCt() : xaeMakeEnv()), 17n, sym("check-maps"));
        const [loadOk, loadVal, env1] = xaeTryRunEx(src, env);
        if ((!al_truthy(loadOk))) {
          print("LispError:", loadVal);
          return 1n;
        } else if ((callFn === null)) {
          xaePrintResult(loadVal, rawFlag);
          return 0n;
        } else if (xaeGenvBindings(env1).has(sym("xa-cli-main"))) {
          const callR = xaeTryCall(env1, "xa-cli-main", null);
          if ((!al_truthy(head(callR)))) {
            print("LispError:", tail(callR));
            return 1n;
          } else {
            const v = tail(callR);
            if (al_truthy(fixnump(v))) {
              return (v & 255n);
            } else {
              return 0n;
            }
          }
        } else {
          const parsedA = ((argsStr === null) ? cons(true, null) : xaeTryParseArgs(argsStr));
          if ((!al_truthy(head(parsedA)))) {
            print("LispError:", tail(parsedA));
            return 1n;
          } else {
            const callR = xaeTryCall(env1, callFn, tail(parsedA));
            if ((!al_truthy(head(callR)))) {
              print("LispError:", tail(callR));
              return 1n;
            } else {
              xaePrintResult(tail(callR), rawFlag);
              return 0n;
            }
          }
        }
      }
    }
  }
}

/** Evaluates an inline --eval expression string (honoring --check-contracts and --raw) and returns a process exit code. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeCliEvalExpr(src: unknown, rawFlag: unknown, contracts: boolean): unknown {
  const env = mapPut((al_truthy(contracts) ? xaeMakeEnvCt() : xaeMakeEnv()), 17n, sym("check-maps"));
  const r = xaeTryRun(src, env);
  if (al_truthy(head(r))) {
    xaePrintResult(tail(r), rawFlag);
    return 0n;
  } else {
    print("LispError:", tail(r));
    return 1n;
  }
}

/** Returns the canonical CLI usage line for alien-eval. */
export function xaeUsageLine(): string {
  return "Usage: alien-eval --self-test | --eval-file <path> [--call <fn>] [--args <sexp>] [--raw] [--check-contracts] | --eval <expr> [--raw] [--check-contracts] | --help";
}

/** Standalone CLI entry point for alien-eval dispatching self-test, file/expr evaluation, distributed test worker, and help. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaCliMain(): unknown {
  const cfg = xaeCliParse(tail(sysArgv()), null, null, null, null, null, null, null, null);
  const mode = al_at(cfg, 0n);
  if (al_eq(mode, sym("self-test"))) {
    return xaeRunSelfTest();
  } else if (al_eq(mode, sym("eval-file"))) {
    return xaeCliEvalFile(al_at(cfg, 1n), al_at(cfg, 2n), al_at(cfg, 3n), al_at(cfg, 4n), al_at(cfg, 7n));
  } else if (al_eq(mode, sym("eval-expr"))) {
    return xaeCliEvalExpr(al_at(cfg, 5n), al_at(cfg, 4n), al_at(cfg, 7n));
  } else if (al_eq(mode, sym("dist-node2"))) {
    const da = al_at(cfg, 6n);
    return xaeRunDistNode2(nth(0n, da), nth(1n, da), nth(2n, da));
  } else if (al_eq(mode, sym("err"))) {
    print("Error:", al_at(cfg, 1n));
    return 1n;
  } else if (al_eq(mode, sym("help"))) {
    print(xaeUsageLine());
    return 0n;
  } else {
    print(xaeUsageLine());
    return 1n;
  }
}

