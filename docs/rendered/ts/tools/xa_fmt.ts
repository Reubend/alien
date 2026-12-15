// [Alien pure view (ts) | 21 fns, 0 structs | 11 effectful]
// effects: sys-exec=22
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Write formatted source bytes directly to stdout (fd 1) without appending an extraneous trailing newline. */
/** @caps !io */
export function xafWriteStdout(s: string): unknown {
  if ((al_len(s) === 0n)) {
    return null;
  } else {
    return writeStdout(s);
  }
}

/** POSIX shell helper checking that no ancestor directory or leaf of `$1` is a symlink (allowing macOS /tmp and /var via os_lnk). */
// local
function xafShChkPfx(): string {
  return "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ";
}

/** Check via shell test whether a path is a symlink, traverses a symlinked ancestor, or is a non-regular file so `-i` refuses to clobber it. */
/** @caps !exec */
export function xafNotRegularP(path: string): boolean {
  const ex = sysExec(
    [
      "/bin/sh",
      "-c",
      ("PATH=/usr/bin:/bin; " + xafShPortableFns() + xafShChkPfx() + "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then exit 0; else exit 1; fi"),
      "_",
      path
    ],
    ""
  );
  return al_bool((nth(0n, ex) === 0n));
}

/**
 * POSIX shell prelude shared with alien/alien-run (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
 * runs GNU `stat -c FMT` or the BSD `stat -f` translation, `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`),
 * and `cp_mode` copies a mode (`chmod --reference`); the other helpers are unused here.
 */
export function xafShPortableFns(): string {
  return "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; ";
}

/** Return the POSIX shell script that safely writes via temp-file + chmod + atomic rename with symlink/ancestor/hardlink/RO guards. */
export function xafAtomicScript(): string {
  return ("PATH=/usr/bin:/bin; " + xafShPortableFns() + xafShChkPfx() + "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then echo \"alien-fmt: refusing to overwrite symlink or non-regular file: $1\" >&2; exit 1; fi; if [ \"$(st %h -- \"$1\")\" != 1 ]; then echo \"alien-fmt: refusing to rewrite a file with multiple hard links (rename would break the link): $1\" >&2; exit 1; fi; case \"$(st %A -- \"$1\")\" in ??w*) ;; *) echo \"alien-fmt: refusing to overwrite a read-only file: $1\" >&2; exit 1;; esac; d=$(dirname -- \"$1\"); b=$(basename -- \"$1\"); t=$(mktemp -- \"$d/.${b}.fmt.XXXXXX\") || exit 1; cat > \"$t\" && cp_mode \"$1\" \"$t\" && mv_t \"$t\" \"$1\" || { rm -f -- \"$t\"; exit 1; }");
}

/** Print a runtime diagnostic to stderr without a Lisp backtrace and return exit code 1. */
// local
/** @caps !io */
function xafFail(msg: string): bigint {
  printErr(msg);
  return 1n;
}

/** Atomically replace a regular file in place with formatted output via `xaf-atomic-script`, returning (values ok err). */
/** @caps (!fs !exec) */
export function xafWriteAtomic(path: string, out: string): unknown {
  const ex = sysExec(["/bin/sh", "-c", xafAtomicScript(), "_", path], out);
  const rc = nth(0n, ex);
  if ((rc === 0n)) {
    return [true, null];
  } else {
    return [null, ("alien-fmt write error for " + path + ": " + xafTrimRight(nth(2n, ex)))];
  }
}

/** Safely read a regular file under `xa-try`, rejecting stat errors, directories, FIFOs, and non-regular files. */
/** @caps (!fs-ro !try) */
export function xafReadSourceSafe(path: string): unknown {
  const stR = xaTry(
    (() => {
      return sysStat(path);
    })
  );
  if ((!(vecp(stR) && al_eq(al_at(stR, 0n), sym("ok"))))) {
    return [null, ("cannot stat " + path + ": " + al_str((vecp(stR) ? al_at(stR, 1n) : stR)))];
  } else {
    const st = al_at(stR, 1n);
    if ((st === null)) {
      return [null, ("cannot read " + path + ": file not found")];
    } else if (al_truthy(nth(3n, st))) {
      return [null, ("cannot read " + path + ": is a directory")];
    } else if ((!((nth(2n, st) & 61440n) === 32768n))) {
      return [null, ("cannot read " + path + ": not a regular file")];
    } else {
      const rd = xaTry(
        (() => {
          return readFile(path);
        })
      );
      if ((vecp(rd) && al_eq(al_at(rd, 0n), sym("ok")))) {
        return [true, al_at(rd, 1n)];
      } else {
        return [null, ("cannot read " + path + ": " + al_str((vecp(rd) ? al_at(rd, 1n) : rd)))];
      }
    }
  }
}

/** Format, check, or atomically rewrite each CLI input file while enforcing comment preservation. */
/** @caps (!io !fs !exec !try) */
export function xafProcessFiles(files: XafStrlist, inPlace: unknown, checkOnly: unknown, flags: readonly unknown[], changedCnt: bigint): bigint {
  if ((files === null)) {
    if ((al_truthy(checkOnly) && (changedCnt > 0n))) {
      return xafFail(("alien-fmt --check: " + al_str(changedCnt) + " file(s) need formatting"));
    } else {
      return 0n;
    }
  } else {
    const path = head(files);
    if ((al_truthy(inPlace) && al_truthy(xafNotRegularP(path)))) {
      return xafFail(("alien-fmt: refusing to format symlink or non-regular file in place: " + path));
    } else {
      const [rok, src] = xafReadSourceSafe(path);
      if ((rok === null)) {
        return xafFail(("alien-fmt: " + src));
      } else {
        const [ok, chg, out] = xafFormatSource(src, flags);
        if ((ok === null)) {
          return xafFail(("alien-fmt parse error in " + path + ": " + chg));
        } else if (((!(al_eq(src, out))) && (!(al_truthy(xafCheckCommentsPreserved(src, out)))))) {
          return xafFail(("alien-fmt internal error: comment drift in " + path));
        } else if (al_truthy(checkOnly)) {
          if (al_truthy(chg)) {
            print(("[DIFF] " + path));
            return xafProcessFiles(tail(files), inPlace, checkOnly, flags, al_wrap((changedCnt + 1n)));
          } else {
            return xafProcessFiles(tail(files), inPlace, checkOnly, flags, changedCnt);
          }
        } else if (al_truthy(inPlace)) {
          if (al_truthy(chg)) {
            const [wok, werr] = xafWriteAtomic(path, out);
            if ((wok === null)) {
              return xafFail(werr);
            } else {
              print(("[FMT] " + path + " (" + al_str(al_len(src)) + " -> " + al_str(al_len(out)) + " B)"));
              return xafProcessFiles(tail(files), inPlace, checkOnly, flags, al_wrap((changedCnt + 1n)));
            }
          } else {
            return xafProcessFiles(tail(files), inPlace, checkOnly, flags, changedCnt);
          }
        } else {
          const hasMore = al_bool((!(tail(files) === null)));
          if ((al_truthy(hasMore) && (al_len(out) > 0n) && (!(al_at(out, -1n) === 10n)))) {
            xafWriteStdout((out + "\n"));
          } else {
            xafWriteStdout(out);
          }
          return xafProcessFiles(tail(files), inPlace, checkOnly, flags, changedCnt);
        }
      }
    }
  }
}

/** Collect all remaining arguments after `--` as literal file paths. */
export function xafParseCliFiles(args: XafStrlist, files: XafStrlist): XafStrlist {
  if ((args === null)) {
    return reverse(files);
  } else {
    return xafParseCliFiles(tail(args), cons(head(args), files));
  }
}

/** Treat a following option as a missing discovery value, not as a prefix or number. */
export function xafDiscValueMissingP(args: unknown): unknown {
  if ((tail(args) === null)) {
    return true;
  } else {
    const next = head(tail(args));
    return (
      al_equal(next, "-i") ||
      (
        al_equal(next, "-h") ||
        (
          al_bool((al_len(next) >= 2n)) &&
          (al_bool((al_at(next, 0n) === 45n)) && al_bool((al_at(next, 1n) === 45n)))
        )
      )
    );
  }
}

/**
 * Parse CLI flags (`-i`, `--check`, `--self-test`, `--no-*`, `--fold-*`, `--discover-*`) and file arguments.
 * Slot 6 of dcfg records explicit tuning (slots 4/5 track higher-order vs standard discovery), independently of the tuning values or the discovery mode.
 */
export function xafParseCli(args: unknown, inPlace: unknown, checkOnly: unknown, selfTest: unknown, flags: unknown, dcfg: unknown, files: unknown): unknown {
  if ((args === null)) {
    return [inPlace, checkOnly, selfTest, flags, reverse(files), dcfg];
  } else {
    const a = head(args);
    if (al_equal(a, "--")) {
      return [inPlace, checkOnly, selfTest, flags, xafParseCliFiles(tail(args), files), dcfg];
    } else if ((al_equal(a, "-h") || al_equal(a, "--help"))) {
      return [sym("help"), null, null, flags, null, dcfg];
    } else if ((al_equal(a, "-i") || al_equal(a, "--in-place"))) {
      return xafParseCli(tail(args), true, checkOnly, selfTest, flags, dcfg, files);
    } else if (al_equal(a, "--check")) {
      return xafParseCli(tail(args), inPlace, true, selfTest, flags, dcfg, files);
    } else if (al_equal(a, "--self-test")) {
      return xafParseCli(tail(args), inPlace, checkOnly, true, flags, dcfg, files);
    } else if (al_equal(a, "--no-letstar")) {
      return xafParseCli(tail(args), inPlace, checkOnly, selfTest, mapPut(flags, 0n, null), dcfg, files);
    } else if (al_equal(a, "--no-thread")) {
      return xafParseCli(tail(args), inPlace, checkOnly, selfTest, mapPut(flags, 1n, null), dcfg, files);
    } else if (al_equal(a, "--no-cond")) {
      return xafParseCli(tail(args), inPlace, checkOnly, selfTest, mapPut(flags, 2n, null), dcfg, files);
    } else if (al_equal(a, "--no-and")) {
      return xafParseCli(tail(args), inPlace, checkOnly, selfTest, mapPut(flags, 3n, null), dcfg, files);
    } else if (al_equal(a, "--fold-macros")) {
      return xafParseCli(tail(args), inPlace, checkOnly, selfTest, mapPut(flags, 4n, true), dcfg, files);
    } else if (al_equal(a, "--fold-discovered")) {
      return xafParseCli(tail(args), inPlace, checkOnly, selfTest, mapPut(flags, 5n, true), dcfg, files);
    } else if (al_equal(a, "--discover-macros")) {
      return xafParseCli(tail(args), inPlace, checkOnly, selfTest, flags, mapPut(mapPut(dcfg, 0n, true), 5n, true), files);
    } else if (al_equal(a, "--discover-higher-order")) {
      return xafParseCli(tail(args), inPlace, checkOnly, selfTest, flags, mapPut(mapPut(dcfg, 0n, true), 4n, true), files);
    } else if (al_equal(a, "--discover-prefix")) {
      if (al_truthy(xafDiscValueMissingP(args))) {
        return [sym("usage-error"), "--discover-prefix requires an argument", null, flags, null, dcfg];
      } else {
        const pfx = head(tail(args));
        if ((!al_truthy(xafDiscValidPrefixP(pfx)))) {
          return [sym("usage-error"), ("invalid --discover-prefix: " + pfx), null, flags, null, dcfg];
        } else {
          return xafParseCli(tail(tail(args)), inPlace, checkOnly, selfTest, flags, mapPut(mapPut(dcfg, 1n, pfx), 6n, true), files);
        }
      }
    } else if ((al_equal(a, "--discover-min-gain") || al_equal(a, "--discover-max"))) {
      if (al_truthy(xafDiscValueMissingP(args))) {
        return [sym("usage-error"), (a + " requires an argument"), null, flags, null, dcfg];
      } else {
        const [ok, v] = xafDiscParseNonnegInt(head(tail(args)));
        if ((ok === null)) {
          return [sym("usage-error"), ("invalid " + a + ": " + head(tail(args))), null, flags, null, dcfg];
        } else {
          const slot = (al_equal(a, "--discover-min-gain") ? 2n : 3n);
          return xafParseCli(tail(tail(args)), inPlace, checkOnly, selfTest, flags, mapPut(mapPut(dcfg, slot, v), 6n, true), files);
        }
      }
    } else if (((al_len(a) > 1n) && (al_at(a, 0n) === 45n))) {
      return [sym("usage-error"), ("unknown option: " + a), null, flags, null, dcfg];
    } else {
      return xafParseCli(tail(args), inPlace, checkOnly, selfTest, flags, dcfg, cons(a, files));
    }
  }
}

/** Return the one-line CLI usage summary for `alien-fmt`. */
export function xafUsageLine(): string {
  return "Usage: alien-fmt [--self-test | -i | --check | --discover-macros | --discover-higher-order] [--no-letstar] [--no-thread] [--no-cond] [--no-and] [--fold-macros | --fold-discovered] [--discover-prefix <pfx>] [--discover-min-gain <n>] [--discover-max <n>] [--] <file.aln ...>";
}

/** Print full CLI help text describing formatting, folding, and discovery options. */
/** @caps !io */
export function xafPrintHelp(): bigint {
  print(xafUsageLine());
  print("  -i, --in-place   Rewrite files in place (atomic rename; refuses symlinks, non-regular files,");
  print("                   read-only files and files with more than one hard link)");
  print("  --check          Report files that need formatting; exit 1 if any");
  print("  --self-test      Run the built-in self-test");
  print("  --fold-macros    Fold repeated shapes into lib/macros.aln (Tier 1) and in-file macros (Tier 2) calls");
  print("  --fold-discovered  Fold the macros defined at the top of the input (see --discover-macros) back into the code");
  print("  --discover-macros / --discover-higher-order  Choose one; cannot combine with -i, --check, or formatting flags");
  print("  --discover-prefix <pfx>, --discover-min-gain <n>, --discover-max <n>  Tune macro discovery");
  print("  --help, -h       Show this help message");
  return 0n;
}

/** Reports CLI usage errors without a Lisp backtrace. */
/** @caps !io */
export function xafCliError(msg: string): bigint {
  printErr(("alien-fmt: " + msg + " (try --help)"));
  return 2n;
}

/** Parse argv using shared CLI defaults; discovery tracks explicit mode/tuning even when values equal defaults. */
export function xafCliConfig(args: unknown): unknown {
  return xafParseCli(args, null, null, null, [true, true, true, true, null, null], [null, "auto-mac-", 25n, 15n, null, null, null], null);
}

/** Reject combinations that would silently ignore a requested CLI action or setting. */
export function xafCliModeError(inPlace: unknown, checkOnly: unknown, selfTest: unknown, flags: unknown, dcfg: unknown, files: unknown): unknown {
  const formatting = (
    (!(al_truthy(al_at(flags, 0n))))
      ? true
      : (
        (!(al_truthy(al_at(flags, 1n))))
          ? true
          : (
            (!(al_truthy(al_at(flags, 2n))))
              ? true
              : ((!(al_truthy(al_at(flags, 3n)))) ? true : al_or(al_at(flags, 4n), () => al_at(flags, 5n)))
          )
      )
  );
  const noPass = (
    al_bool((!(al_truthy(al_at(flags, 0n))))) ||
    (
      al_bool((!(al_truthy(al_at(flags, 1n))))) ||
      (al_bool((!(al_truthy(al_at(flags, 2n))))) || al_bool((!(al_truthy(al_at(flags, 3n))))))
    )
  );
  const discovery = al_at(dcfg, 0n);
  const tuning = al_at(dcfg, 6n);
  if ((al_truthy(selfTest) &&
    (al_truthy(inPlace) ||
      al_truthy(checkOnly) ||
      al_truthy(discovery) ||
      al_truthy(tuning) ||
      al_truthy(formatting) ||
      (!(files === null))))) {
    return "--self-test cannot be combined with formatting, discovery, or file arguments";
  } else if ((al_truthy(inPlace) && al_truthy(checkOnly))) {
    return "-i/--in-place and --check are mutually exclusive";
  } else if ((al_truthy(al_at(flags, 4n)) && al_truthy(al_at(flags, 5n)))) {
    return "--fold-macros and --fold-discovered are mutually exclusive";
  } else if ((al_truthy(al_at(flags, 5n)) && al_truthy(noPass))) {
    return "--fold-discovered cannot be combined with --no-* formatting flags";
  } else if ((al_truthy(al_at(dcfg, 4n)) && al_truthy(al_at(dcfg, 5n)))) {
    return "--discover-macros and --discover-higher-order are mutually exclusive";
  } else if ((al_truthy(tuning) && (!al_truthy(discovery)))) {
    return "discovery tuning requires --discover-macros or --discover-higher-order";
  } else if ((al_truthy(discovery) && (al_truthy(inPlace) || al_truthy(checkOnly) || al_truthy(formatting)))) {
    return "macro discovery cannot be combined with -i/--in-place, --check, or formatting flags";
  } else if (((files === null) &&
    (al_truthy(inPlace) || al_truthy(checkOnly) || al_truthy(discovery) || al_truthy(formatting)))) {
    return "at least one input file is required";
  } else {
    return null;
  }
}

/** Check self-test conflicts at the parser boundary to avoid recursively invoking the self-test on failure. */
export function xafStSelfTestConflictP(args: unknown): unknown {
  const cfg = xafCliConfig(cons("--self-test", args));
  return al_equal(xafCliModeError(al_at(cfg, 0n), al_at(cfg, 1n), al_at(cfg, 2n), al_at(cfg, 3n), al_at(cfg, 5n), al_at(cfg, 4n)), "--self-test cannot be combined with formatting, discovery, or file arguments");
}

/** Checks that parse errors, --check diffs, and discovery parse errors exit 1 cleanly without a Lisp backtrace. */
// local
/** @caps (!io !fs !exec !try) */
function xafStCliCleanErrors(self: string): boolean {
  const mk = sysExec(["mktemp", "-d", "/tmp/alien_fmt_ce_XXXXXX"], "");
  const rawTd = ((nth(0n, mk) === 0n) ? nth(1n, mk) : "");
  const td = (() => {
    const n = al_len(rawTd);
    if (((n > 0n) && (al_at(rawTd, al_wrap((n - 1n))) === 10n))) {
      return al_sub(rawTd, 0n, al_wrap((n - 1n)));
    } else {
      return rawTd;
    }
  })();
  if ((al_len(td) === 0n)) {
    return null;
  } else {
    const badF = (td + "/bad.aln");
    const dirtyF = (td + "/dirty.aln");
    const symF = (td + "/sym.aln");
    const realD = (td + "/reald");
    const symD = (td + "/symd");
    const ancF = (realD + "/a.aln");
    const symAncF = (symD + "/a.aln");
    const _md = sysMkdir(realD);
    const _w1 = writeFile(badF, "(def f (x)\n");
    const _w2 = writeFile(dirtyF, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n");
    const _w3 = writeFile(ancF, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n");
    const _ln = sysExec(["/bin/ln", "-s", dirtyF, symF], "");
    const _ln2 = sysExec(["/bin/ln", "-s", realD, symD], "");
    const rBad = sysExec([self, badF], "");
    const rChk = sysExec([self, "--check", dirtyF], "");
    const rSym = sysExec([self, "-i", symF], "");
    const rAnc = sysExec([self, "-i", symAncF], "");
    const ancUntouched = al_equal(readFile(ancF), "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n");
    const rDsc = sysExec([self, "--discover-macros", badF], "");
    const _rm = sysExec(["rm", "-rf", "--", td], "");
    const noBt = ((r: unknown): boolean => {
      return (
        al_bool((nth(0n, r) === 1n)) &&
        (
          al_bool((stringFind(nth(2n, r), "LispError", 0n) < 0n)) &&
          al_bool((stringFind(nth(2n, r), "Backtrace:", 0n) < 0n))
        )
      );
    });
    const ok = (
      al_truthy(noBt(rBad))
        ? (
          (stringFind(nth(2n, rBad), "parse error", 0n) >= 0n)
            ? (
              al_truthy(noBt(rChk))
                ? (
                  (stringFind(nth(1n, rChk), "[DIFF]", 0n) >= 0n)
                    ? (
                      al_truthy(noBt(rSym))
                        ? (
                          (stringFind(nth(2n, rSym), "symlink", 0n) >= 0n)
                            ? (
                              al_truthy(noBt(rAnc))
                                ? (
                                  (stringFind(nth(2n, rAnc), "symlink", 0n) >= 0n)
                                    ? (al_truthy(ancUntouched) ? noBt(rDsc) : null)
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
    print(((al_truthy(ok) ? "  [PASS] " : "[FAIL] ") + "cli-clean-exit-1-no-backtrace"));
    return ok;
  }
}

/** Checks that discovery cannot mask a conflicting check, rewrite, fold, or self-test request. */
/** @caps (!io !fs !exec !try) */
export function xafStCliDiscoveryModes(): unknown {
  const self = sysReadlink("/proc/self/exe");
  const rCheck = sysExec([self, "--check", "--discover-macros", "unused.aln"], "");
  const rWrite = sysExec([self, "-i", "--discover-higher-order", "unused.aln"], "");
  const rFold = sysExec([self, "--fold-discovered", "--discover-macros", "unused.aln"], "");
  const rBoth = sysExec([self, "--discover-macros", "--discover-higher-order", "unused.aln"], "");
  const rReversed = sysExec([self, "--discover-higher-order", "--discover-macros", "unused.aln"], "");
  const rTuning = sysExec([self, "--discover-prefix", "foo", "unused.aln"], "");
  const rEmpty = sysExec([self, "--check"], "");
  const rFmix1 = sysExec([self, "--fold-macros", "--fold-discovered", "unused.aln"], "");
  const rFmix2 = sysExec([self, "--fold-discovered", "--fold-macros", "unused.aln"], "");
  const rFno1 = sysExec([self, "--fold-discovered", "--no-letstar", "unused.aln"], "");
  const rFno2 = sysExec([self, "--no-letstar", "--fold-discovered", "unused.aln"], "");
  const ok = (
    (nth(0n, rCheck) === 2n)
      ? (
        (stringFind(nth(2n, rCheck), "macro discovery cannot be combined", 0n) >= 0n)
          ? (
            (nth(0n, rWrite) === 2n)
              ? (
                (stringFind(nth(2n, rWrite), "macro discovery cannot be combined", 0n) >= 0n)
                  ? (
                    (nth(0n, rFold) === 2n)
                      ? (
                        (stringFind(nth(2n, rFold), "macro discovery cannot be combined", 0n) >= 0n)
                          ? (
                            (nth(0n, rBoth) === 2n)
                              ? (
                                (stringFind(nth(2n, rBoth), "mutually exclusive", 0n) >= 0n)
                                  ? (
                                    (nth(0n, rReversed) === 2n)
                                      ? (
                                        al_equal(nth(2n, rReversed), nth(2n, rBoth))
                                          ? (
                                            (nth(0n, rTuning) === 2n)
                                              ? (
                                                (stringFind(nth(2n, rTuning), "discovery tuning requires", 0n) >= 0n)
                                                  ? (
                                                    (nth(0n, rFmix1) === 2n)
                                                      ? (
                                                        (stringFind(nth(2n, rFmix1), "mutually exclusive", 0n) >= 0n)
                                                          ? (
                                                            (nth(0n, rFmix2) === 2n)
                                                              ? (
                                                                al_equal(nth(2n, rFmix2), nth(2n, rFmix1))
                                                                  ? (
                                                                    (nth(0n, rFno1) === 2n)
                                                                      ? (
                                                                        (stringFind(nth(2n, rFno1), "cannot be combined", 0n) >= 0n)
                                                                          ? (
                                                                            (nth(0n, rFno2) === 2n)
                                                                              ? (
                                                                                al_equal(nth(2n, rFno2), nth(2n, rFno1))
                                                                                  ? (
                                                                                    al_truthy(xafStSelfTestConflictP(["--discover-macros"]))
                                                                                      ? (
                                                                                        al_truthy(xafStSelfTestConflictP(["--no-letstar"]))
                                                                                          ? (
                                                                                            al_truthy(xafStSelfTestConflictP(["--discover-prefix", "foo"]))
                                                                                              ? (
                                                                                                al_truthy(xafStSelfTestConflictP(["--discover-min-gain", "25"]))
                                                                                                  ? (
                                                                                                    al_bool((nth(0n, rEmpty) === 2n)) &&
                                                                                                    al_bool((stringFind(nth(2n, rEmpty), "at least one input file is required", 0n) >= 0n))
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
              )
              : null
          )
          : null
      )
      : null
  );
  print(((al_truthy(ok) ? "  [PASS] " : "[FAIL] ") + "cli-discovery-modes-and-empty-check"));
  return (al_truthy(ok) ? xafStCliCleanErrors(self) : null);
}

/** Top-level `alien-fmt` CLI entrypoint dispatching help, self-test, macro discovery, and file formatting. */
/** @caps (!io !fs !exec !try) */
export function xaCliMain(): bigint {
  const argv = sysArgv();
  const args = ((argv === null) ? null : tail(argv));
  const cfg = xafCliConfig(args);
  const inPlace = al_at(cfg, 0n);
  const checkOnly = al_at(cfg, 1n);
  const selfTest = al_at(cfg, 2n);
  const flags = al_at(cfg, 3n);
  const files = al_at(cfg, 4n);
  const dcfg = al_at(cfg, 5n);
  if (al_eq(inPlace, sym("help"))) {
    return xafPrintHelp();
  } else if (al_eq(inPlace, sym("usage-error"))) {
    return xafCliError(checkOnly);
  } else {
    const err = xafCliModeError(inPlace, checkOnly, selfTest, flags, dcfg, files);
    if (al_truthy(err)) {
      return xafCliError(err);
    } else if (al_truthy(selfTest)) {
      return xafRunSelfTest();
    } else if ((files === null)) {
      print(xafUsageLine());
      return 0n;
    } else if (al_truthy(al_at(dcfg, 0n))) {
      return xafDiscoverFiles(files, dcfg);
    } else {
      return xafProcessFiles(files, inPlace, checkOnly, (al_truthy(al_at(flags, 5n)) ? [null, null, null, null, true, true] : flags), 0n);
    }
  }
}

