// [Alien pure view (ts) | 5 fns, 0 structs | 2 effectful]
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
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}

/** Return the single-line CLI usage string for alien-link. */
export function xalUsageLine(): string {
  return "Usage: alien-link --manifest <file> --out-elf|--out <path> --compiler <path> [--cache-dir <dir>] [--target x86_64-linux|aarch64-linux|aarch64-apple-darwin|aarch64-apple-ios|aarch64-apple-ios-sim|x86_64-pc-windows-msvc] [--workers 0..64] [--bss-size N] [--strict-types|--no-typecheck] [-O2] [--acr|--acr-coop] [--verify-ir] [-g|--debug-info] [--debug-prefix-map OLD=NEW] [--fp-contract=fast|off] [--a64-lse|--no-a64-lse] [--a64-dotprod|--no-a64-dotprod] [--json] | --self-test | --help";
}

/** Check whether the leading CLI argument requests help (--help or -h). */
export function xalHelpArgP(cliArgs: XalStrlist): boolean {
  const arg0 = al_list_head_or(cliArgs, "");
  return (al_equal(arg0, "--help") || al_equal(arg0, "-h"));
}

/** Print full CLI help text covering usage and `-g` / `--debug-prefix-map` target parity. */
// local
/** @caps !io */
function xalPrintHelp(): unknown {
  print(xalUsageLine());
  return print("Debug info (-g/--debug-info, --debug-prefix-map OLD=NEW): supported on x86_64-linux, aarch64-linux (ELF64 with synced PT_LOAD/.bss sh_size, including --acr/--acr-coop), aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim (BSD .a + link plan, or macOS clang + dsymutil <out>.dSYM), and x86_64-pc-windows-msvc (COFF .lib + .win64-link.json); Apple Silicon and Win64 reject --acr/--acr-coop.");
}

/** Reject build-only flags combined with `--self-test` (only `--compiler` is accepted with `--self-test`). */
// local
function xalSelftestExtraFlagErr(opts: readonly unknown[]): string {
  if (al_truthy(al_at(opts, 10n))) {
    return "--verify-ir cannot be combined with --self-test";
  } else if ((!(al_equal(al_at(opts, 0n), "")))) {
    return "--manifest cannot be combined with --self-test";
  } else if ((!(al_equal(al_at(opts, 1n), "")))) {
    return "--out-elf/--out cannot be combined with --self-test";
  } else if ((!(al_equal(al_at(opts, 3n), "")))) {
    return "--cache-dir cannot be combined with --self-test";
  } else if ((!(al_at(opts, 4n) === 0n))) {
    return "--workers cannot be combined with --self-test";
  } else if ((!(al_at(opts, 5n) === 180224n))) {
    return "--bss-size cannot be combined with --self-test";
  } else if (al_truthy(al_at(opts, 6n))) {
    return "--json cannot be combined with --self-test";
  } else if ((!(al_equal(al_at(opts, 8n), "x86_64-linux")))) {
    return "--target cannot be combined with --self-test";
  } else if ((!(al_equal(al_at(opts, 9n), "")))) {
    return "typecheck/debug flags cannot be combined with --self-test";
  } else if ((!(al_equal(al_vec_get_or(opts, 11n, ""), "")))) {
    return "--fp-contract cannot be combined with --self-test";
  } else if (al_truthy(al_vec_get_or(opts, 12n, null))) {
    return "-O2 cannot be combined with --self-test";
  } else if ((!(al_equal(al_vec_get_or(opts, 13n, ""), "")))) {
    return "--acr/--acr-coop cannot be combined with --self-test";
  } else if ((!(al_equal(al_vec_get_or(opts, 14n, ""), "")))) {
    return "--a64-lse/--no-a64-lse cannot be combined with --self-test";
  } else if ((!(al_equal(al_vec_get_or(opts, 15n, ""), "")))) {
    return "--a64-dotprod/--no-a64-dotprod cannot be combined with --self-test";
  } else {
    return "";
  }
}

/** Exported standalone alien-link entrypoint: parse CLI args, run --self-test or incremental manifest build, and print stats. */
/** @caps (!io !fs !exec !actors !try) */
export function xaCliMain(): bigint {
  const argv = sysArgv();
  const cliArgs = ((argv === null) ? null : tail(argv));
  if (al_truthy(xalHelpArgP(cliArgs))) {
    xalPrintHelp();
    return 0n;
  } else {
    const [opts, perr] = xalParseCli(cliArgs, xalDefaultCliOpts());
    if (al_truthy(perr)) {
      print(("ERROR: " + perr));
      return 1n;
    } else if (al_eq(opts, sym("help"))) {
      xalPrintHelp();
      return 0n;
    } else if ((al_truthy(al_at(opts, 7n)) && (!(al_equal(xalSelftestExtraFlagErr(opts), ""))))) {
      print(("ERROR: " + xalSelftestExtraFlagErr(opts)));
      return 1n;
    } else if (al_truthy(al_at(opts, 7n))) {
      const [stats, serr] = xalRunSelfTestAll(al_at(opts, 2n));
      if (al_truthy(serr)) {
        print(("FAIL: " + serr));
        return 1n;
      } else {
        print(
          bytesConcat(
            [
              "[PASS] xa_xao_linker self-test: linked ELF64 (",
              al_str(al_at(stats, 1n)),
              " B, code=",
              al_str(al_at(stats, 2n)),
              " B, data=",
              al_str(al_at(stats, 3n)),
              " B, rel32=",
              al_str(al_at(stats, 7n)),
              ", rel64=",
              al_str(al_at(stats, 8n)),
              ", exports=",
              al_str(al_at(stats, 6n)),
              ") executed with exit code 42!"
            ]
          )
        );
        return 0n;
      }
    } else {
      const man = al_at(opts, 0n);
      const outElf = al_at(opts, 1n);
      const comp = al_at(opts, 2n);
      const cdir0 = al_at(opts, 3n);
      const workers = al_at(opts, 4n);
      const bssSz = al_at(opts, 5n);
      const asJson = al_at(opts, 6n);
      const a64Lse = al_vec_get_or(opts, 14n, "");
      const a64Dp = al_vec_get_or(opts, 15n, "");
      const mode = xalCompilerBuildModeDp(
        xalCompilerBuildModeEx(
          al_at(opts, 9n),
          al_at(opts, 10n),
          al_vec_get_or(opts, 11n, ""),
          al_vec_get_or(opts, 12n, null),
          al_vec_get_or(opts, 13n, ""),
          a64Lse
        ),
        a64Dp
      );
      const target = al_at(opts, 8n);
      if (((!(al_equal(a64Lse, ""))) &&
        (!(al_equal(target, "aarch64-linux") ||
          al_equal(target, "aarch64-apple-darwin") ||
          al_equal(target, "aarch64-apple-ios") ||
          al_equal(target, "aarch64-apple-ios-sim"))))) {
        print(("ERROR: " + (al_equal(a64Lse, "off") ? "--no-a64-lse" : "--a64-lse") + " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"));
        return 1n;
      } else if (((!(al_equal(a64Dp, ""))) &&
        (!(al_equal(target, "aarch64-linux") ||
          al_equal(target, "aarch64-apple-darwin") ||
          al_equal(target, "aarch64-apple-ios") ||
          al_equal(target, "aarch64-apple-ios-sim"))))) {
        print(("ERROR: " + (al_equal(a64Dp, "off") ? "--no-a64-dotprod" : "--a64-dotprod") + " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"));
        return 1n;
      } else if ((al_equal(target, "aarch64-apple-darwin") && (!(al_equal(al_vec_get_or(opts, 13n, ""), ""))))) {
        print("ERROR: --acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link");
        return 1n;
      } else if ((al_equal(man, "") || al_equal(outElf, "") || al_equal(comp, ""))) {
        print("ERROR: --manifest, --out-elf/--out, and --compiler are required unless --self-test is set");
        return 1n;
      } else {
        const cdir = (al_equal(cdir0, "") ? xalPathJoin(xalPathDirname(outElf), ".xao_cache") : cdir0);
        const [st, berr] = xalBuildManifestTargetTc(man, outElf, comp, cdir, cons(workers, bssSz), target, mode);
        if (al_truthy(berr)) {
          print(("ERROR: " + berr));
          return 1n;
        } else {
          if (al_truthy(asJson)) {
            xalPrintBuildJson(st);
          } else {
            xalPrintBuildText(st);
          }
          return 0n;
        }
      }
    }
  }
}

