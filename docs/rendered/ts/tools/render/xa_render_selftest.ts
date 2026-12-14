// [Alien pure view (ts) | 93 fns, 0 structs | 70 effectful]
// effects: sys-exec=20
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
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
function al_int(x: any): any { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)
function al_f64_floor(x: number): number { return Math.floor(x); }
function al_f64_ceil(x: number): number { return Math.ceil(x); }
function al_f64_trunc(x: number): number { return Math.trunc(x); }

/** Assert that none of `needles` appear in pre-bound haystack `h`. */
// macro
export function xarStMHasNoneIn(h: unknown, ...needles: readonly unknown[]): unknown {
  if ((needles === null)) {
    return [sym("not"), null];
  } else if ((tail(needles) === null)) {
    return [sym("not"), [sym("xar-str-contains-p"), h, head(needles)]];
  } else {
    return [sym("and"), [sym("not"), [sym("xar-str-contains-p"), h, head(needles)]], [sym("xar-st-m-has-none-in"), h, ...tail(needles)]];
  }
}

/** Evaluate `hay` once and assert that none of the listed substrings appear in it. */
// macro
export function xarStMHasNone(hay: unknown, ...needles: readonly unknown[]): unknown {
  if ((needles === null)) {
    return [sym("progn"), hay, [sym("not"), null]];
  } else {
    return [sym("let"), [[sym("h#"), hay]], [sym("xar-st-m-has-none-in"), sym("h#"), ...needles]];
  }
}

/** Evaluate `hay` once and check `(:has s1 ...)` and `(:no s1 ...)` substring assertions. */
// macro
export function xarStMChk(hay: unknown, ...clauses: readonly unknown[]): unknown {
  const go = ((self, h, cls, acc) => {
    if ((cls === null)) {
      return reverse(acc);
    } else {
      const cl = head(cls);
      const chk = (
        al_eq(head(cl), sym(":no"))
          ? [sym("xar-st-m-has-none-in"), h, ...tail(cl)]
          : [sym("xar-has-all-in"), h, ...tail(cl)]
      );
      return self(self, h, tail(cls), cons(chk, acc));
    }
  });
  if ((clauses === null)) {
    return [sym("progn"), hay, [sym("not"), null]];
  } else {
    return [sym("let"), [[sym("h#"), hay]], [sym("and"), ...(go(go, sym("h#"), clauses, null))]];
  }
}

/** Render `forms` to one or more targets `(var lang [ann])`, binding each output string in a flat `let`. */
// macro
export function xarStMRender(forms: unknown, specs: unknown, ...body: readonly unknown[]): unknown {
  const bforms = ((body === null) ? [null] : body);
  const go = ((self, f, sp, acc) => {
    if ((sp === null)) {
      return reverse(acc);
    } else {
      const it = head(sp);
      const v = head(it);
      const lg = head(tail(it));
      const an = ((tail(tail(it)) === null) ? null : head(tail(tail(it))));
      return self(self, f, tail(sp), cons([v, [sym("xar-st-m-r"), f, lg, an]], acc));
    }
  });
  return [sym("let"), [[sym("fs#"), forms]], [sym("let"), go(go, sym("fs#"), specs, null), ...bforms]];
}

/** Render `forms` with original `src` to one or more targets, binding each output string in a flat `let`. */
// macro
export function xarStMRenderSrc(src: unknown, forms: unknown, specs: unknown, ...body: readonly unknown[]): unknown {
  const bforms = ((body === null) ? [null] : body);
  const go = ((self, s, f, sp, acc) => {
    if ((sp === null)) {
      return reverse(acc);
    } else {
      const it = head(sp);
      const v = head(it);
      const lg = head(tail(it));
      const an = ((tail(tail(it)) === null) ? null : head(tail(tail(it))));
      const rhs = (al_eq(lg, sym(":go")) ? [sym("xar-st-m-rgo"), s, f, an] : (al_eq(lg, sym(":cmp-src")) ? [sym("xar-st-m-rcmp-src"), s, f, ((an === null) ? [sym("map")] : an)] : (al_eq(lg, sym(":cmp")) ? [sym("xar-st-m-rcmp"), f, ((an === null) ? "" : an), [sym("map")]] : [sym("xar-st-m-rs"), s, f, lg, an])));
      return self(self, s, f, tail(sp), cons([v, rhs], acc));
    }
  });
  return [sym("let"), [[sym("src#"), src], [sym("fs#"), forms]], [sym("let"), go(go, sym("src#"), sym("fs#"), specs, null), ...bforms]];
}

/** Validate one or more `(ok-var err-var fname content kind)` specs in `td` with automatic unlink. */
// macro
export function xarStMWithVal(td: unknown, specs: unknown, ...body: readonly unknown[]): unknown {
  const bforms = ((body === null) ? [null] : body);
  const go = ((self, tdv, sp) => {
    if ((sp === null)) {
      return [sym("progn"), ...bforms];
    } else {
      const it = head(sp);
      const okv = head(it);
      const errv = head(tail(it));
      const fn = head(tail(tail(it)));
      const cnt = head(tail(tail(tail(it))));
      const knd = head(tail(tail(tail(tail(it)))));
      return [sym("bind"), [okv, errv], [sym("xar-st-m-val"), tdv, fn, cnt, knd], self(self, tdv, tail(sp))];
    }
  });
  return [sym("let"), [[sym("td#"), td]], go(go, sym("td#"), specs)];
}

/** Format boolean diagnostic flags `((label expr) ...)` into `" k1=<t|nil> k2=<t|nil>..."`. */
// macro
export function xarStMFlags(...pairs: readonly unknown[]): unknown {
  const go = ((self, ps, acc) => {
    if ((ps === null)) {
      return reverse(acc);
    } else {
      const p = head(ps);
      return self(self, tail(ps), cons([sym("xar-st-m-tf"), head(tail(p))], cons((" " + head(p) + "="), acc)));
    }
  });
  return [sym("cat"), ...(go(go, pairs, null))];
}

/** Format validator result triples `((label ok err) ...)` using `xar-okstr`. */
// macro
export function xarStMOkstrs(...triples: readonly unknown[]): unknown {
  const go = ((self, ts, first, acc) => {
    if ((ts === null)) {
      return reverse(acc);
    } else {
      const it = head(ts);
      const lbl = (al_truthy(first) ? (head(it) + "=") : (" " + head(it) + "="));
      return self(self, tail(ts), null, cons([sym("xar-okstr"), head(tail(it)), head(tail(tail(it)))], cons(lbl, acc)));
    }
  });
  return [sym("cat"), ...(go(go, triples, true, null))];
}

/** Return `"t"` for truthy and `"nil"` for nil in self-test diagnostic strings. */
// local
function xarStMTf(b: unknown): unknown {
  if (al_truthy(b)) {
    return "t";
  } else {
    return "nil";
  }
}

/** Render `forms` to `lang` and return only the rendered output string. */
// local
function xarStMR(forms: unknown, lang: unknown, ann: unknown): unknown {
  const [out, _d, _s, _i, _l] = xarRenderProgram(forms, lang, ann);
  return out;
}

/** Render `forms` with original `src` to `lang` and return only the rendered output string. */
// local
function xarStMRs(src: unknown, forms: unknown, lang: unknown, ann: unknown): unknown {
  const [out, _d, _s, _i, _l] = xarRenderProgramSrc(src, forms, lang, ann);
  return out;
}

/** Render `forms` with original `src` to Go and return only the rendered output string. */
// local
function xarStMRgo(src: unknown, forms: unknown, ann: unknown): unknown {
  const [out, _d, _s, _i, _l] = xarRenderGoProgramSrc(src, forms, ann);
  return out;
}

/** Render `forms` with original `src` to Compact Alien and return only the rendered output string. */
// local
function xarStMRcmpSrc(src: unknown, forms: unknown, docmap: unknown): unknown {
  const [out, _d, _s, _i, _l] = xarRenderCompactSrc(src, forms, docmap);
  return out;
}

/** Render `forms` from AST to Compact Alien and return only the rendered output string. */
// local
function xarStMRcmp(forms: unknown, pfx: unknown, docmap: unknown): unknown {
  const [out, _d, _s, _i, _l] = xarRenderCompact(forms, pfx, docmap);
  return out;
}

/** Write `content` to `td/fname`, validate with `kind`, unlink temp files, and return `(values ok err)`. */
// local
/** @caps (!io !fs !exec) */
function xarStMVal(td: unknown, fname: unknown, content: unknown, kind: unknown): unknown {
  const p = xarPathJoin(td, fname);
  writeFile(p, content);
  const [ok, err] = (al_equal(kind, "py") ? xarValidatePy(p) : (al_equal(kind, "js") ? xarValidateJs(p) : (al_equal(kind, "ts") ? xarValidateTs(p) : (al_equal(kind, "rust") ? xarValidateRust(p, td) : (al_equal(kind, "go") ? xarValidateGo(p) : (al_equal(kind, "erl") ? xarValidateErl(p, td) : xarValidateCpp(p)))))));
  xarSafeUnlink(p);
  if ((al_equal(kind, "erl") && (al_len(fname) > 4n))) {
    xarSafeUnlink(xarPathJoin(td, (al_sub(fname, 0n, al_wrap((al_len(fname) - 4n))) + ".beam")));
  }
  return [ok, err];
}

/**
 * Print a `[PASS]` or `[FAIL]` self-test status line with optional detail text and return the boolean
 * outcome.
 */
/** @caps !io */
export function xarStReport(name: unknown, ok: unknown, detail: unknown): unknown {
  print(((al_truthy(ok) ? "[PASS] " : "[FAIL] ") + name + ((al_len(detail) === 0n) ? "" : (" -- " + detail))));
  return ok;
}

/**
 * ---- Optional-tool preflight (python3/node are OPTIONAL; missing => explicit [SKIP]) ----
 * sys-exec resolves bare names only in /usr/bin:/bin:/usr/local/bin: probe those dirs in that
 * exact order (preferring Python >= 3.10 for PEP 634 match/case checks) plus validated
 * $HOME/.local/bin and exec by absolute path. Skips are appended to <td>/skips.log.
 */
/** @caps !fs-ro */
export function xarExecFileP(p: unknown): unknown {
  const st = sysStat(p);
  return (
    al_bool((!(st === null))) &&
    (al_bool((!(al_truthy(nth(3n, st))))) && al_bool((!((nth(2n, st) & 73n) === 0n))))
  );
}

/**
 * Check that a system directory/binary (e.g. /usr/local/bin/python3) is not world-writable and
 * (if group-writable) is owned by root or current user's group.
 */
/** @caps !exec */
export function xarTrustedSysPathP(p: unknown): unknown {
  const shCmd = "chk() { m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; [ \"$4\" = root ] || [ -O \"$1\" ] || return 1;; esac; return 0; }; d=$(dirname -- \"$1\"); [ -f \"$1\" ] && [ -x \"$1\" ] && chk \"$d\" && chk \"$1\"";
  const ex = sysExec(["/bin/sh", "-c", shCmd, "_", p], "");
  return al_bool((head(ex) === 0n));
}

/**
 * Probe a list of standard binary directories for an executable regular file matching the requested
 * tool name.
 */
/** @caps !fs-ro */
export function xarWhichLoop(name: unknown, dirs: unknown): unknown {
  if ((dirs === null)) {
    return "";
  } else {
    const p = (head(dirs) + "/" + name);
    if (al_truthy(xarExecFileP(p))) {
      return p;
    } else {
      return xarWhichLoop(name, tail(dirs));
    }
  }
}

/**
 * Safely locate an executable in `$HOME/.local/bin` only if both directory and binary pass ownership
 * and non-world-writable checks.
 */
/** @caps !exec */
export function xarWhichLocal(name: unknown): unknown {
  const shCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac";
  const ex = sysExec(["/bin/sh", "-c", shCmd, "_", name], "");
  if ((head(ex) === 0n)) {
    return head(tail(ex));
  } else {
    return "";
  }
}

/** Probe a candidate Python binary to ensure its version is >= 3.10 as required by rendered Python code. */
/** @caps !exec */
export function xarPy310OkP(p: unknown): unknown {
  const ex = sysExec([p, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 10) else 1)"], "");
  return al_bool((head(ex) === 0n));
}

/** Scan candidate Python paths with executable and optional `/usr/local/` trust checks, preferring the first >= 3.10 interpreter while keeping an older fallback. */
/** @caps (!fs-ro !exec) */
export function xarWhichPyLoop(cands: unknown, firstAny: unknown, checkTrust: unknown): unknown {
  if ((cands === null)) {
    return [null, firstAny];
  } else {
    const p = head(cands);
    if (((al_len(p) > 0n) &&
      al_truthy(xarExecFileP(p)) &&
      ((!al_truthy(checkTrust)) ||
        (!(al_truthy(stringEqAt(p, 0n, "/usr/local/")))) ||
        al_truthy(xarTrustedSysPathP(p))))) {
      if (al_truthy(xarPy310OkP(p))) {
        return [true, p];
      } else {
        return xarWhichPyLoop(tail(cands), (al_equal(firstAny, "") ? p : firstAny), checkTrust);
      }
    } else {
      return xarWhichPyLoop(tail(cands), firstAny, checkTrust);
    }
  }
}

/** Resolve the best available `python3` binary across trusted system paths first, then user-owned `~/.local/bin` versioned candidates. */
/** @caps (!fs-ro !exec) */
export function xarWhichPy(): unknown {
  const [ok0, p0] = xarWhichPyLoop(["/usr/bin/python3", "/bin/python3", "/usr/local/bin/python3"], "", true);
  if (al_truthy(ok0)) {
    return p0;
  } else {
    const locCands = [
      xarWhichLocal("python3"),
      xarWhichLocal("python3.12"),
      xarWhichLocal("python3.11"),
      xarWhichLocal("python3.10")
    ];
    const [_ok1, p1] = xarWhichPyLoop(locCands, p0, null);
    return p1;
  }
}

/**
 * Resolve an optional host tool (`python3`/`node`) to its absolute path across standard bin dirs and
 * validated `$HOME/.local/bin`.
 */
/** @caps (!fs-ro !exec) */
export function xarWhich(name: unknown): unknown {
  if (al_equal(name, "python3")) {
    return xarWhichPy();
  } else {
    const p = xarWhichLoop(name, ["/usr/bin", "/bin", "/usr/local/bin"]);
    if (al_equal(p, "")) {
      return xarWhichLocal(name);
    } else {
      return p;
    }
  }
}

/** Verify that a cached tool path from the self-test temp directory still points to a trusted system or owned `~/.local/bin` executable. */
/** @caps (!fs-ro !exec) */
export function xarTrustedCachedToolP(name: unknown, p: unknown): unknown {
  if (al_equal(p, "")) {
    return true;
  } else if ((al_equal(p, ("/usr/bin/" + name)) || al_equal(p, ("/bin/" + name)))) {
    return xarExecFileP(p);
  } else if (al_equal(p, ("/usr/local/bin/" + name))) {
    return (al_truthy(xarExecFileP(p)) ? xarTrustedSysPathP(p) : null);
  } else if (al_equal(name, "python3")) {
    return (
      al_equal(p, xarWhichLocal("python3")) ||
      (
        al_equal(p, xarWhichLocal("python3.12")) ||
        (al_equal(p, xarWhichLocal("python3.11")) || al_equal(p, xarWhichLocal("python3.10")))
      )
    );
  } else {
    return al_equal(p, xarWhichLocal(name));
  }
}

/** Confirm that a self-test cache directory is a non-symlink, user-owned `0700` directory before trusting cached tool paths inside it. */
/** @caps !exec */
export function xarCacheDirSafeP(td: unknown): unknown {
  const shCmd = "[ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -O \"$1\" ] && [ \"$(stat -c '%a' -- \"$1\" 2>/dev/null)\" = 700 ]";
  const ex = sysExec(["/bin/sh", "-c", shCmd, "_", td], "");
  return al_bool((head(ex) === 0n));
}

/** Atomically write a resolved tool path (`chmod 600` + rename) into `td` so parallel self-test workers skip redundant tool discovery. */
/** @caps !exec */
export function xarWriteToolCache(td: unknown, name: unknown, p: unknown): unknown {
  const shCmd = "t=$(mktemp \"$1/.tmp.tool.XXXXXX\") || exit 1; printf '%s' \"$3\" > \"$t\" && chmod 600 -- \"$t\" && mv -f -- \"$t\" \"$1/tool_$2.path\" || { rm -f -- \"$t\"; exit 1; }";
  return sysExec(["/bin/sh", "-c", shCmd, "_", td, name, p], "");
}

/**
 * Read-only cached lookup inside self-test temp dir (written atomically by xar-preflight-td before
 * spawning workers). Strictly validates both td ownership/mode and the cached executable against
 * the trusted system/$HOME/.local/bin allowlist; refuses any untrusted path.
 */
/** @caps (!fs !exec) */
export function xarWhichCached(name: unknown, refPath: unknown): unknown {
  const td = xarTdOf(refPath);
  const cf = (al_equal(td, "") ? "" : (td + "/tool_" + name + ".path"));
  if (((al_len(cf) > 0n) && (!(sysStat(cf) === null)) && al_truthy(xarCacheDirSafeP(td)))) {
    const p = readFile(cf);
    if (al_truthy(xarTrustedCachedToolP(name, p))) {
      return p;
    } else {
      return xarWhich(name);
    }
  } else {
    return xarWhich(name);
  }
}

/**
 * Extract the `xa_render_st_*` self-test temporary directory prefix from a test file path for skip
 * logging.
 */
export function xarTdOf(path: unknown): unknown {
  const pos = stringFind(path, "xa_render_st_", 0n);
  if ((pos < 0n)) {
    return "";
  } else {
    const sl = stringFind(path, "/", pos);
    if ((sl < 0n)) {
      return path;
    } else {
      return al_sub(path, 0n, sl);
    }
  }
}

/** Extract the enclosing self-test temp directory (including per-case `c_<idx>` subdirectories) from a path so `[SKIP]` notices log to the right `skips.log`. */
export function xarSkipTdOf(path: unknown): unknown {
  const pos = stringFind(path, "xa_render_st_", 0n);
  if ((pos < 0n)) {
    return "";
  } else {
    const sl = stringFind(path, "/", pos);
    if ((sl < 0n)) {
      return path;
    } else {
      const nxt = al_wrap((sl + 1n));
      if (al_truthy(stringEqAt(path, nxt, "c_"))) {
        const sl2 = stringFind(path, "/", nxt);
        if ((sl2 < 0n)) {
          return path;
        } else {
          return al_sub(path, 0n, sl2);
        }
      } else {
        return al_sub(path, 0n, sl);
      }
    }
  }
}

/**
 * Emit an explicit `[SKIP]` line for a missing optional tool and record it in the self-test
 * `skips.log`.
 */
/** @caps (!io !fs) */
export function xarSkip(tool: unknown, label: unknown, refPath: unknown): unknown {
  const td = xarSkipTdOf(refPath);
  print(("[SKIP] " + label + ": " + tool + " not found"));
  if (al_equal(td, "")) {
    null;
  } else {
    const lp = (td + "/skips.log");
    const old = ((sysStat(lp) === null) ? "" : readFile(lp));
    writeFile(lp, (old + tool + "|" + label + "\n"));
  }
  return null;
}

/** Count newline characters in a string (used to tally recorded `[SKIP]` entries in `skips.log`). */
export function xarCountNl(s: unknown, idx: unknown, acc: unknown): unknown {
  if ((idx >= al_len(s))) {
    return acc;
  } else {
    return xarCountNl(s, al_wrap((idx + 1n)), ((al_at(s, idx) === 10n) ? al_wrap((acc + 1n)) : acc));
  }
}

/**
 * Read `skips.log` from the self-test temp directory and return the total number of skipped
 * optional-tool checks.
 */
/** @caps !fs */
export function xarSkipCount(td: unknown): unknown {
  const lp = (td + "/skips.log");
  if ((sysStat(lp) === null)) {
    return 0n;
  } else {
    return xarCountNl(readFile(lp), 0n, 0n);
  }
}

/** "t" / "nil" / "skip" for report details */
export function xarOkstr(ok: unknown, err: unknown): unknown {
  if (al_equal(err, "SKIPPED")) {
    return "skip";
  } else if (al_truthy(ok)) {
    return "t";
  } else {
    return "nil";
  }
}

/**
 * Run an optional tool and compare trimmed stdout against `want`, returning (values ok-p detail-str).
 * When `tool-path` is empty, logs `[SKIP]` and returns `(values t "SKIPPED")` without substituting expected stdout.
 */
/** @caps (!io !fs !exec) */
export function xarExecExpect(toolName: unknown, toolPath: unknown, argv: unknown, stdinS: unknown, want: unknown, label: unknown, refPath: unknown): unknown {
  if (al_equal(toolPath, "")) {
    xarSkip(toolName, label, refPath);
    return [true, "SKIPPED"];
  } else {
    const res = sysExec(argv, stdinS);
    const rc = head(res);
    const got = xarTrim(head(tail(res)));
    const err = xarTrim(nth(2n, res));
    if (((rc === 0n) && al_equal(got, want))) {
      return [true, got];
    } else {
      return [null, ("rc=" + al_str(rc) + " got=" + got + " err=" + err)];
    }
  }
}

/**
 * Boolean form of `xar-exec-expect` for `let*` bindings: true when the live run matched `want` or the
 * optional tool is absent (an explicit `[SKIP]` is logged; expected stdout is never substituted).
 */
/** @caps (!io !fs !exec) */
export function xarExecExpectOk(toolName: unknown, toolPath: unknown, argv: unknown, stdinS: unknown, want: unknown, label: unknown, refPath: unknown): unknown {
  const [ok, _det] = xarExecExpect(toolName, toolPath, argv, stdinS, want, label, refPath);
  return ok;
}

/** Return a parenthetical note when either optional live-execution detail is "SKIPPED", or "" when both ran. */
export function xarLiveSkipNote(d1: unknown, d2: unknown): unknown {
  if ((al_equal(d1, "SKIPPED") || al_equal(d2, "SKIPPED"))) {
    return " (optional live exec SKIPPED)";
  } else {
    return "";
  }
}

/** Run dependency preflight for optional external validator tools, print availability, and cache resolved paths in `td` for parallel workers. */
/** @caps (!io !fs !exec) */
export function xarPreflightTd(td: unknown): unknown {
  print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/rustc/g++/go/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---");
  {
    const py = xarWhich("python3");
    const nd = xarWhich("node");
    const tsc = xarWhich("tsc");
    const gf = xarWhich("gofmt");
    const el = xarWhich("erlc");
    const erl = xarWhich("erl");
    const rs = xarWhich("rustc");
    const gp = xarWhich("g++");
    const go = xarWhich("go");
    const sw = xarWhich("swiftc");
    const kt = xarWhich("kotlinc");
    xarWriteToolCache(td, "go", go);
    xarWriteToolCache(td, "python3", py);
    xarWriteToolCache(td, "node", nd);
    xarWriteToolCache(td, "tsc", tsc);
    xarWriteToolCache(td, "gofmt", gf);
    xarWriteToolCache(td, "erlc", el);
    xarWriteToolCache(td, "erl", erl);
    xarWriteToolCache(td, "rustc", rs);
    xarWriteToolCache(td, "g++", gp);
    xarWriteToolCache(td, "swiftc", sw);
    xarWriteToolCache(td, "kotlinc", kt);
    print(("  python3: " + (al_equal(py, "") ? "MISSING" : py)));
    print(("  node: " + (al_equal(nd, "") ? "MISSING" : nd)));
    print(("  tsc: " + (al_equal(tsc, "") ? "MISSING" : tsc)));
    print(("  gofmt: " + (al_equal(gf, "") ? "MISSING" : gf)));
    print(("  erlc: " + (al_equal(el, "") ? "MISSING" : el)));
    print(("  erl: " + (al_equal(erl, "") ? "MISSING" : erl)));
    print(("  rustc: " + (al_equal(rs, "") ? "MISSING" : rs)));
    print(("  g++: " + (al_equal(gp, "") ? "MISSING" : gp)));
    print(("  go: " + (al_equal(go, "") ? "MISSING" : go)));
    print(("  swiftc: " + (al_equal(sw, "") ? "MISSING" : sw)));
    print(("  kotlinc: " + (al_equal(kt, "") ? "MISSING" : kt)));
  }
  return print("--- end preflight ---");
}

/**
 * Print the startup dependency preflight banner reporting whether optional host validator tools
 * were found.
 */
/** @caps (!io !fs-ro !exec) */
export function xarPreflight(): unknown {
  print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/g++/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---");
  {
    const py = xarWhich("python3");
    const nd = xarWhich("node");
    const tsc = xarWhich("tsc");
    const gf = xarWhich("gofmt");
    const el = xarWhich("erlc");
    const erl = xarWhich("erl");
    const gp = xarWhich("g++");
    const sw = xarWhich("swiftc");
    const kt = xarWhich("kotlinc");
    print(("  python3: " + (al_equal(py, "") ? "MISSING" : py)));
    print(("  node: " + (al_equal(nd, "") ? "MISSING" : nd)));
    print(("  tsc: " + (al_equal(tsc, "") ? "MISSING" : tsc)));
    print(("  gofmt: " + (al_equal(gf, "") ? "MISSING" : gf)));
    print(("  erlc: " + (al_equal(el, "") ? "MISSING" : el)));
    print(("  erl: " + (al_equal(erl, "") ? "MISSING" : erl)));
    print(("  g++: " + (al_equal(gp, "") ? "MISSING" : gp)));
    print(("  swiftc: " + (al_equal(sw, "") ? "MISSING" : sw)));
    print(("  kotlinc: " + (al_equal(kt, "") ? "MISSING" : kt)));
  }
  return print("--- end preflight ---");
}

/**
 * Syntax-check a rendered Python file via `python3 -c 'import ast...'`, returning `(values t
 * "SKIPPED")` if `python3` is absent.
 */
/** @caps (!io !fs !exec) */
export function xarValidatePy(path: unknown): unknown {
  const py = xarWhichCached("python3", path);
  if (al_equal(py, "")) {
    xarSkip("python3", ("python syntax check " + path), path);
    return [true, "SKIPPED"];
  } else {
    const res = sysExec([py, "-c", "import ast, sys; ast.parse(open(sys.argv[1]).read())", path], "");
    return [al_bool((head(res) === 0n)), nth(2n, res)];
  }
}

/**
 * Syntax-check a rendered JS file via `node --check`, returning `(values t "SKIPPED")` if `node` is
 * absent.
 */
/** @caps (!io !fs !exec) */
export function xarValidateJs(path: unknown): unknown {
  const node = xarWhichCached("node", path);
  if (al_equal(node, "")) {
    xarSkip("node", ("javascript syntax check " + path), path);
    return [true, "SKIPPED"];
  } else {
    const res = sysExec([node, "--check", path], "");
    return [al_bool((head(res) === 0n)), nth(2n, res)];
  }
}

/**
 * Validate rendered TypeScript via Node `stripTypeScriptTypes` plus ESM `--check`, returning
 * `(values t "SKIPPED")` if `node` or `stripTypeScriptTypes` is unavailable.
 */
/** @caps (!io !fs !exec) */
export function xarValidateTs(path: unknown): unknown {
  const node = xarWhichCached("node", path);
  if (al_equal(node, "")) {
    xarSkip("node", ("typescript syntax check " + path), path);
    return [true, "SKIPPED"];
  } else {
    const jsCmd = ("const fs=require('fs'), m=require('module'), cp=require('child_process');" + "if(typeof m.stripTypeScriptTypes!=='function'){process.stdout.write('NO_STRIP_TS');process.exit(0);}" + "const out=m.stripTypeScriptTypes(fs.readFileSync(process.argv[1],'utf8'),{mode:'transform'});" + "const r=cp.spawnSync(process.execPath,['--input-type=module','--check'],{input:out,encoding:'utf8'});" + "if(r.status!==0){process.stderr.write(r.stderr||'esm check failed');process.exit(r.status||1);}");
    const res = sysExec([node, "-e", jsCmd, path], "");
    if (((head(res) === 0n) && al_equal(nth(1n, res), "NO_STRIP_TS"))) {
      xarSkip("node(stripTypeScriptTypes)", ("typescript syntax check " + path), path);
      return [true, "SKIPPED"];
    } else {
      return [al_bool((head(res) === 0n)), nth(2n, res)];
    }
  }
}

/**
 * Validate self-contained rendered Rust via `rustc --edition=2021 --crate-type=lib --emit=metadata`,
 * returning `(values t "SKIPPED")` if `rustc` is absent.
 */
/** @caps (!io !fs !exec) */
export function xarValidateRust(path: unknown, td: unknown): unknown {
  const rs = xarWhichCached("rustc", path);
  if (al_equal(rs, "")) {
    xarSkip("rustc", ("rust syntax check " + path), path);
    return [true, "SKIPPED"];
  } else {
    const rmeta = xarPathJoin(td, "check.rmeta");
    const res = sysExec([rs, "--edition=2021", "--crate-type=lib", "--emit=metadata", "-o", rmeta, path], "");
    xarSafeUnlink(rmeta);
    return [al_bool((head(res) === 0n)), nth(2n, res)];
  }
}

/** Validate rendered Go output syntax via `gofmt -e`, reporting an explicit `[SKIP]` when `gofmt` is absent. */
/** @caps (!io !fs !exec) */
export function xarValidateGo(path: unknown): unknown {
  const gf = xarWhichCached("gofmt", path);
  if (al_equal(gf, "")) {
    xarSkip("gofmt", "go syntax check", path);
    return [true, "SKIPPED"];
  } else {
    const res = sysExec([gf, "-e", path], "");
    return [al_bool((head(res) === 0n)), nth(2n, res)];
  }
}

/** Validate rendered Erlang output by compiling with `erlc` into a temp directory, reporting an explicit `[SKIP]` when `erlc` is absent. */
/** @caps (!io !fs !exec) */
export function xarValidateErl(path: unknown, td: unknown): unknown {
  const erlc = xarWhichCached("erlc", path);
  if (al_equal(erlc, "")) {
    xarSkip("erlc", "erlang erlc check", path);
    return [true, "SKIPPED"];
  } else {
    const res = sysExec([erlc, "-o", td, path], "");
    return [al_bool((head(res) === 0n)), (nth(1n, res) + nth(2n, res))];
  }
}

/** Validate rendered C++20 output via `g++ -std=c++20 -Wall -Wextra -Werror -fsyntax-only`, reporting an explicit `[SKIP]` when `g++` is absent. */
/** @caps (!io !fs !exec) */
export function xarValidateCpp(path: unknown): unknown {
  const gpp = xarWhichCached("g++", path);
  if (al_equal(gpp, "")) {
    xarSkip("g++", "c++20 syntax check", path);
    return [true, "SKIPPED"];
  } else {
    const res = sysExec([gpp, "-std=c++20", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", path], "");
    return [al_bool((head(res) === 0n)), nth(2n, res)];
  }
}

/** Compile a rendered C++20 program with `tool` (`g++` or `clang++`) under `-std=c++20 -Wall -Wextra -Werror` and execute it, expecting exit 0 and `want-out`. */
/** @caps (!io !fs !exec) */
export function xarCompileRunCpp(tool: unknown, path: unknown, td: unknown, wantOut: unknown): unknown {
  const bin = xarWhichCached(tool, path);
  if (al_equal(bin, "")) {
    xarSkip(tool, ("c++20 compile+run (" + tool + ")"), path);
    return [true, "SKIPPED"];
  } else {
    const exe = xarPathJoin(td, ("run_" + tool));
    const cres = sysExec([bin, "-std=c++20", "-Wall", "-Wextra", "-Werror", path, "-o", exe], "");
    if ((!(head(cres) === 0n))) {
      xarSafeUnlink(exe);
      return [null, (tool + " compile: " + nth(2n, cres))];
    } else {
      const rres = sysExec([exe], "");
      xarSafeUnlink(exe);
      if (((head(rres) === 0n) && al_equal(nth(1n, rres), wantOut))) {
        return [true, ""];
      } else {
        return [null, (tool + " run rc=" + al_str(head(rres)) + " out=" + nth(1n, rres) + " err=" + nth(2n, rres))];
      }
    }
  }
}

/**
 * Synthetic Alien program exercising exports, structs, shadowing `let*`, `mv-let`, `case`, `cond`,
 * `match`, f64, vectors, and quotes.
 */
export function xarStSyntheticSrc(): unknown {
  return ("(export calc-pt)\n" + "(defstruct pt x y)\n" + "(defstruct box tag inner)\n" + "(defun-local helper-inc (x)\n" + "  (let* ((x (fx+ x 1))\n" + "         (y (fx* x 2))\n" + "         (x (fx+ y 3)))\n" + "    x))\n" + "(defun match-stmt-demo (bx)\n" + "  (match bx\n" + "    ((box 'ok (pt px py)) (fx+ px py))\n" + "    (_ 0)))\n" + "(defun calc-pt (a b s m v)\n" + "  (let ((pt1 (make-pt a b))\n" + "        (a (fx+ a 10)))\n" + "    (mv-let (q r) (values (fx+ a b) (mod a 3))\n" + "      (let* ((fn (lambda (k) (fx+ k q)))\n" + "             (sub (slice s 0 2))\n" + "             (ch (char-code-at sub 0))\n" + "             (mv1 (map-put (make-map) 'k r))\n" + "             (has (map-has mv1 'k))\n" + "             (got (map-get mv1 'k))\n" + "             (v0 (vec-ref v 0))\n" + "             (fv (f64+ (f64 1) (f64 \"2.5\")))\n" + "             (c1 (case got ((0 1) 'low) (2 'two) (else 'other)))\n" + "             (c2 (cond ((null has) (error \"missing\")) ((fx> ch 0) (funcall fn r)) (t 0)))\n" + "             (m1 (match (make-box 'ok pt1)\n" + "                   ((box 'ok (pt px py)) (fx+ px py))\n" + "                   (_ (error \"bad box\")))))\n" + "        (let ((e1 (+ 1 (let ((z 2)) (if (fx= z 2) (fx+ m1 c2) (error \"never\"))))))\n" + "          (values e1 v0 fv c1 (helper-inc 4) #(1 2 3) '(a 1 \"x\")))))))\n");
}

/** Strip trailing ASCII whitespace and newlines from a string. */
export function xarTrimWsEnd(s: unknown, i: unknown): unknown {
  if ((i <= 0n)) {
    return "";
  } else {
    const cc = al_at(s, al_wrap((i - 1n)));
    if (((cc === 10n) || (cc === 13n) || (cc === 32n) || (cc === 9n))) {
      return xarTrimWsEnd(s, al_wrap((i - 1n)));
    } else {
      return al_sub(s, 0n, i);
    }
  }
}

/** Convenience wrapper trimming trailing whitespace from a string (e.g. `sys-exec` stdout). */
export function xarTrim(s: unknown): unknown {
  return xarTrimWsEnd(s, al_len(s));
}

/**
 * Create a scratch `/tmp/xa_render_st_XXXXXX` directory via `mktemp -d` for self-test syntax and
 * execution checks.
 */
/** @caps !exec */
export function xarMakeTempDir(): unknown {
  const res = sysExec(["mktemp", "-d", "/tmp/xa_render_st_XXXXXX"], "");
  if ((head(res) === 0n)) {
    const raw = nth(1n, res);
    const td = xarTrimWsEnd(raw, al_len(raw));
    if ((al_len(td) > 0n)) {
      return td;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Remove `skips.log` and the self-test temporary directory once all checks complete. */
/** @caps (!fs-rw !exec) */
export function xarRmTempDir(td: unknown): unknown {
  if ((!(td === null))) {
    return sysExec(["/bin/rm", "-rf", "--", td], "");
  } else {
    return null;
  }
}

/**
 * Self-test rendering the synthetic all-features program to py/js/ts/rust and validating Python/JS
 * syntax and idioms.
 */
/** @caps (!io !fs !exec) */
export function xarStSynthetic(td: unknown): unknown {
  return xarWithParsed(
    "synthetic-all-features",
    forms,
    xarStSyntheticSrc(),
    xarStMRender(forms, (pyOut("py", true))(jsOut("js", true), tsOut("ts"), rsOut("rust")), xarWithPyJsCheck(
      td,
      "syn",
      pyOut,
      jsOut,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      (() => {
        const hasPure = (
          al_truthy(xarHasAll(pyOut, "pure view (python)", "0 effectful"))
            ? xarHasAll(jsOut, "pure view (js)", "0 effectful")
            : null
        );
        const hasIdioms = (
          al_truthy(xarHasAll(pyOut, "@dataclass(frozen=True)", "match "))
            ? (
              al_truthy(xarStrContainsP(jsOut, "function "))
                ? (
                  al_truthy(xarStrContainsP(tsOut, "export interface "))
                    ? xarStrContainsP(rsOut, "pub struct ")
                    : null
                )
                : null
            )
            : null
        );
        const ok = (al_truthy(pyOk) ? (al_truthy(jsOk) ? (al_truthy(hasPure) ? hasIdioms : null) : null) : null);
        return xarStReport("synthetic-all-features", ok, (
          al_truthy(ok)
            ? "py ast.parse=0, js node--check=0, ts/rust idioms ok"
            : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + xarStMFlags("pure"(hasPure), "idioms"(hasIdioms)) + " py_err=" + pyErr + " js_err=" + jsErr)
        ));
      })()
    ))
  );
}

/**
 * Self-test verifying pure-by-default banners, static capability comments/tags (`!io`, `!fs-ro`,
 * `!dyn`, `!exec`), and absence of legacy `!pure`/`!IMPURE` markers.
 */
/** @caps (!io !fs !exec) */
export function xarStEffectsPureByDefault(td: unknown): unknown {
  const src = ("(def pure-add ((x i64) (y i64)) -> i64 (+ x y))\n" + "(def log-msg ((s str)) -> i64 !io (print s) 0)\n" + "(def read-and-log ((p str)) -> i64 (!io !fs-ro) (print (read-file p)) 0)\n" + "(def apply-dyn ((f (fn (i64) i64)) (x i64)) -> i64 !dyn (funcall f x))\n" + "(def run-cmd ((cmd str)) -> i64 !exec (car (sys-exec (list cmd) \"\")))\n");
  return xarWithParsed(
    "effects-pure-by-default",
    forms,
    src,
    (() => {
      const [pyOut, _d1, _s1, ef1, _l1] = xarRenderProgram(forms, "py", null);
      return xarStMRender(forms, jsOut("js")(tsOut("ts"), rsOut("rust")), (() => {
        const [cmpOut, _d5, _s5, ef5, _l5] = xarRenderProgram(forms, "compact", null);
        return xarWithPyJsCheck(
          td,
          "eff",
          pyOut,
          jsOut,
          pyOk,
          pyErr,
          jsOk,
          jsErr,
          (() => {
            const reCmp = xarParseLisp(cmpOut);
            const noLegacy = (
              al_bool((!(al_truthy(xarStrContainsP(pyOut, "!IMPURE"))))) &&
              (
                al_bool((!(al_truthy(xarStrContainsP(jsOut, "!IMPURE"))))) &&
                (
                  al_bool((!(al_truthy(xarStrContainsP(pyOut, "!pure"))))) &&
                  al_bool((!(al_truthy(xarStrContainsP(jsOut, "@pure")))))
                )
              )
            );
            const hasBanner = (
              (ef1 === 4n)
                ? (
                  (ef5 === 4n)
                    ? (
                      al_truthy(xarHasAll(
                        pyOut,
                        "[Alien pure view (python) | 5 fns, 0 structs | 4 effectful]",
                        "effects: sys-exec=1"
                      ))
                        ? xarStrContainsP(jsOut, "[Alien pure view (js) | 5 fns, 0 structs | 4 effectful]")
                        : null
                    )
                    : null
                )
                : null
            );
            const hasCaps = (
              al_truthy(xarHasAll(pyOut, "# !caps: !io\n", "# !caps: (!io !fs-ro)\n", "# !caps: !dyn\n", "# !caps: !exec\n"))
                ? (
                  al_truthy(xarHasAll(jsOut, "@caps !io", "@caps (!io !fs-ro)", "@caps !dyn"))
                    ? (
                      al_truthy(xarStrContainsP(tsOut, "@caps !dyn"))
                        ? (
                          al_truthy(xarHasAll(rsOut, "// !caps: !dyn\n", "// !caps: (!io !fs-ro)\n"))
                            ? (
                              (!(head(reCmp) === null))
                                ? xarHasAll(cmpOut, "-> i64 !io", "-> i64 (!io !fs-ro)", "-> i64 !dyn")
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
            const ok = (
              al_truthy(pyOk)
                ? (
                  al_truthy(jsOk)
                    ? (al_truthy(noLegacy) ? (al_truthy(hasBanner) ? hasCaps : null) : null)
                    : null
                )
                : null
            );
            return xarStReport("effects-pure-by-default", ok, (
              al_truthy(ok)
                ? "py ast.parse=0, js node--check=0, pure-by-default & !io/!fs-ro/!dyn/!exec ok"
                : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + xarStMFlags("leg"(noLegacy), "bnr"(hasBanner), "caps"(hasCaps)) + " py_err=" + pyErr + " js_err=" + jsErr)
            ));
          })()
        );
      })());
    })()
  );
}

/**
 * Stress self-test rendering `bench/mini_alien.aln` (when present) to Python and JS and
 * syntax-checking both.
 */
/** @caps (!io !fs !exec) */
export function xarStMiniAlien(td: unknown): unknown {
  if ((!al_truthy(xarRegularFileP("bench/mini_alien.aln")))) {
    xarSkip("bench/mini_alien.aln", "stress-mini-alien", (td + "/x"));
    return true;
  } else {
    const t0 = sysTimeNs();
    return xarWithParsed(
      "stress-mini-alien",
      forms,
      readFile("bench/mini_alien.aln"),
      (() => {
        const [pyOut, df, _st, _imp, pyl] = xarRenderProgram(forms, "py", null);
        const [jsOut, _df2, _st2, _imp2, jsl] = xarRenderProgram(forms, "js", null);
        const dtMs = xarFormatMs((sysTimeNs() - t0));
        return xarWithPyJsCheck(
          td,
          "mini",
          pyOut,
          jsOut,
          pyOk,
          pyErr,
          jsOk,
          jsErr,
          (() => {
            const ok = (al_truthy(pyOk) ? jsOk : null);
            return xarStReport("stress-mini-alien", ok, (
              al_truthy(ok)
                ? ("defuns=" + al_str(df) + " py_lines=" + al_str(pyl) + " js_lines=" + al_str(jsl) + " render_ms=" + dtMs)
                : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + " py_err=" + pyErr + " js_err=" + jsErr)
            ));
          })()
        );
      })()
    );
  }
}

/**
 * Self-test checking gradual type hints, PEP 484 / JSDoc / TS / Rust signatures, typed containers,
 * and short alias ops across all 4 target languages.
 */
/** @caps (!io !fs !exec) */
export function xarStTypedHints(td: unknown): unknown {
  const src = ("(defstruct point (x i64) (y i64))\n" + "(defstruct box (val f64))\n" + "(defstruct legacy-pt (x y))\n" + "(defstruct node (tag sym) val (next any))\n" + "(struct pair-box (a i64) (b str))\n" + "(defun add-pts ((a point) (b point)) -> point\n" + "  (let (((x i64) (fx+ (point-x a) (point-x b)))\n" + "        ((y i64) (fx+ (point-y a) (point-y b))))\n" + "    (make-point x y)))\n" + "(defun-local stats-fn ((xs (list i64)) (m (map str i64)) (fv f64-vec) n (f (fn (i64) i64))) -> (values i64 str)\n" + "  (let* (((k i64) (funcall f (vec-ref xs 0)))\n" + "         (v (f64-vec-ref fv 0)))\n" + "    (values (fx+ k (map-get m \"a\")) (number-to-string n))))\n" + "(def short-ops ((s str) (xs (list i64)) (v f64)) -> (values i64 str)\n" + "  (bind (k c) (values (len xs) (byte s 0))\n" + "    (let* ((m0 (map))\n" + "           (m1 (map \"a\" k \"b\" c))\n" + "           (m2 (put m1 \"c\" (int v)))\n" + "           (m3 (del m2 \"b\"))\n" + "           (ok (has m3 \"a\"))\n" + "           (g (get m3 \"a\"))\n" + "           (s1 (cat (sub s 0 1) (str g)))\n" + "           (x0 (at xs 0))\n" + "           (sy (sym s1)))\n" + "      (values (if ok (+ x0 g) 0) (str sy)))))\n" + "(def- local-inc ((x i64)) -> i64 (+ x 1))\n");
  return xarWithParsed(
    "typed-hints-all-langs",
    forms,
    src,
    xarStMRender(forms, pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")), xarWithPyJsCheck(
      td,
      "ty",
      pyOut,
      jsOut,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      (() => {
        const pyChk = xarHasAll(
          pyOut,
          "def add_pts(a: Point, b: Point) -> Point:",
          "x: int",
          "val: float",
          "list[int]",
          "dict[str, int]",
          "list[float]",
          "tuple[int, str]",
          "y: object",
          "class PairBox:",
          "def short_ops(s: str, xs: list[int], v: float) -> tuple[int, str]:",
          "al_at(s, 0)",
          "al_int(v)",
          "map_del(m2, \"b\")",
          "def local_inc(x: int) -> int:"
        );
        const jsChk = xarHasAll(
          jsOut,
          "@param {Point}",
          "@returns {Point}",
          "new Map([[\"a\", k], [\"b\", c]])",
          "al_at(s, 0n)",
          "al_int(v)"
        );
        const tsChk = xarHasAll(
          tsOut,
          "export function addPts(a: Point, b: Point): Point",
          "readonly x: bigint;",
          "readonly val: number;",
          "ReadonlyMap<string, bigint>",
          "Float64Array",
          "export interface PairBox",
          "export function shortOps(s: string, xs: readonly bigint[], v: number): [bigint, string]",
          "new Map()",
          "al_len(xs)"
        );
        const rsChk = xarHasAll(
          rsOut,
          "pub fn add_pts(a: Point, b: Point) -> Point",
          "pub x: i64,",
          "pub val: f64,",
          "HashMap<String, i64>",
          "Vec<f64>",
          "pub struct PairBox",
          "pub fn short_ops(s: String, xs: Vec<i64>, v: f64) -> (i64, String)",
          "HashMap::new()",
          "HashMap::from([(\"a\", k), (\"b\", c)])",
          "al_at(s, 0)",
          "(v as i64)",
          "g.to_string()"
        );
        const ok = (
          al_truthy(pyOk)
            ? (
              al_truthy(jsOk)
                ? (al_truthy(pyChk) ? (al_truthy(jsChk) ? (al_truthy(tsChk) ? rsChk : null) : null) : null)
                : null
            )
            : null
        );
        return xarStReport("typed-hints-all-langs", ok, (
          al_truthy(ok)
            ? "py ast.parse=0 + PEP484, js node--check=0 + JSDoc, ts/rust typed ok"
            : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk)) + " py_err=" + pyErr + " js_err=" + jsErr)
        ));
      })()
    ))
  );
}

/**
 * Self-test verifying source-preserving compact rewriting: canonical renames, preserved
 * comments/quotes, shadowing safety, size shrink, and re-parse parity.
 */
/** @caps !io */
export function xarStCompact(): unknown {
  const src = ("; keep-this-comment!\n" + "(defstruct pt (x i64) (y i64))\n" + "(defun-local helper ((n i64)) -> i64 (fx+ n 1))\n" + "(defun process ((s str) (i i64) (v vec) (fv f64-vec)) -> i64\n" + "  (mv-let (a b) (values (string-length s) (vec-ref v 0))\n" + "    (let* ((m0 (make-map))\n" + "           (m1 (map-put m0 \"k\" (number-to-string a)))\n" + "           (g (map-get m1 \"k\"))\n" + "           (c (char-code-at s i))\n" + "           (msg (string-append g \"\\n\\\"ok\\\"\"))\n" + "           (q '(defun string-append map-get))\n" + "           (fv-ok (fx+ (f64-vec-len fv) (f64->int (f64-vec-ref fv 0))))\n" + "           (sh1 (let ((str \"x\")) (number-to-string 5)))\n" + "           (sh2 (let ((sub (lambda (x) x))) (sub 1)))\n" + "           (sh3 (let ((string-length (lambda (x) x)) (sub 1))\n" + "                  (fx+ (string-length sub) (len msg)))))\n" + "      (fx+ (helper b) (fx+ c (fx+ (string-length (car q)) (fx+ fv-ok (fx+ (string-length sh1) (fx+ sh2 sh3)))))))))\n");
  return xarWithParsed(
    "compact-rerender-roundtrip",
    forms,
    src,
    (() => {
      const cmpOut = xarStMRcmpSrc(src, forms, new Map());
      const hasRenames = xarHasAll(
        cmpOut,
        "(def ",
        "(def- ",
        "(struct ",
        "(bind ",
        "(map)",
        "(cat ",
        "(get ",
        "(number-to-string a)",
        "(vec-ref v 0)",
        "(char-code-at s i)"
      );
      const hasComment = xarStrContainsP(cmpOut, "; keep-this-comment!");
      const hasQuote = xarStrContainsP(cmpOut, "'(defun string-append map-get)");
      const hasF64vec = xarHasAll(cmpOut, "(f64-vec-len fv)", "(f64-vec-ref fv 0)");
      const hasShadow = xarHasAll(cmpOut, "(number-to-string 5)", "(sub 1)", "(string-length sub)");
      const hasTypes = xarStrContainsP(cmpOut, "((s str) (i i64) (v vec) (fv f64-vec)) -> i64");
      const shrankOk = (
        al_bool((al_len(cmpOut) < al_len(src))) &&
        al_bool((xarCountLines(cmpOut) === xarCountLines(src)))
      );
      const reparsedStd = xaStdParseLisp(cmpOut);
      const reparsedFast = xarParseLisp(cmpOut);
      const parseOk = (
        al_bool((!(head(reparsedFast) === null))) &&
        (
          al_bool((xarProperListLen(reparsedStd) === 3n)) &&
          al_bool((xarProperListLen(tail(reparsedFast)) === 3n))
        )
      );
      const ok = (
        al_truthy(hasRenames)
          ? (
            al_truthy(hasComment)
              ? (
                al_truthy(hasQuote)
                  ? (
                    al_truthy(hasF64vec)
                      ? (
                        al_truthy(hasShadow)
                          ? (al_truthy(hasTypes) ? (al_truthy(shrankOk) ? parseOk : null) : null)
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
      return xarStReport("compact-rerender-roundtrip", ok, (
        al_truthy(ok)
          ? "renames, comments, f64-vec, quote-safety, shadowing, shrink, and parse-lisp ok"
          : ("renames=" + xarStMTf(hasRenames) + xarStMFlags("comment"(hasComment), "quote"(hasQuote), "f64vec"(hasF64vec), "shadow"(hasShadow), "types"(hasTypes), "shrink"(shrankOk), "parse"(parseOk)))
      ));
    })()
  );
}

/**
 * Self-test checking `(requires ...)` / `(ensures ...)` contract emission plus `i64-vec`, `f64-vec`,
 * and `xa-jit-sandbox` rendering across all 5 targets.
 */
/** @caps (!io !fs !exec) */
export function xarStContracts(td: unknown): unknown {
  const src = ("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n" + "  (requires (<= lo hi))\n" + "  (ensures (and (>= result lo) (<= result hi)))\n" + "  (if (< x lo) lo (if (> x hi) hi x)))\n" + "(def vec-op-demo ((xs i64-vec) (fv f64-vec) (g f64-vec)) -> i64\n" + "  (requires (> (vec-len xs) 0))\n" + "  (ensures (>= result 0))\n" + "  (let* ((v1 (i64-vec-make 3 1))\n" + "         (v2 (i64-vec-from-list '(1 2 3)))\n" + "         (v3 (i64-vec-set v1 0 9))\n" + "         (s1 (i64-vec-sum v3))\n" + "         (fv2 (f64-vec-set fv 0 (f64 1)))\n" + "         (fsum (f64-vec-sum (f64-vec-scale (f64-vec-mul (f64-vec-add fv2 g) fv) (f64 2))))\n" + "         (jb (xa-jit-sandbox '((def id (z) z)) \"id\" '(1))))\n" + "    (if (and (i64-vecp v2) (f64-vecp fv)) (+ (i64-vec-len xs) (+ (i64-vec-ref v2 0) (+ s1 (int fsum)))) jb)))\n");
  return xarWithParsed(
    "contracts-and-wave1",
    forms,
    src,
    xarStMRender(forms, pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")), (() => {
      const cmpOut = xarStMRcmpSrc(src, forms, new Map());
      return xarWithPyJsCheck(
        td,
        "ctr",
        pyOut,
        jsOut,
        pyOk,
        pyErr,
        jsOk,
        jsErr,
        (() => {
          const pyChk = xarHasAll(
            pyOut,
            "assert (lo <= hi), \"requires\"",
            "assert ((result >= lo) and (result <= hi)), \"ensures\"",
            "return result",
            "xs: list[int]",
            "f64_vec_set(",
            "isinstance(fv, list)",
            "sum("
          );
          const jsChk = xarHasAll(
            jsOut,
            "@requires (lo <= hi)",
            "@ensures ((result >= lo) && (result <= hi))",
            "f64VecSet(",
            "(fv instanceof Float64Array)",
            "@param {bigint[]} xs"
          );
          const tsChk = xarHasAll(
            tsOut,
            "@requires (lo <= hi)",
            "@ensures ((result >= lo) && (result <= hi))",
            "f64VecSet(",
            "xs: bigint[]"
          );
          const rsChk = xarHasAll(
            rsOut,
            "debug_assert!((lo <= hi));",
            "debug_assert!(((result >= lo) && (result <= hi)));",
            "xs: Vec<i64>",
            "f64_vec_set(",
            "let result ="
          );
          const cmpChk = xarHasAll(
            cmpOut,
            "(requires (<= lo hi))",
            "(requires (> (vec-len xs) 0))",
            "(f64-vec-set ",
            "(f64-vecp fv)",
            "(ensures (>= result 0))"
          );
          const ok = (
            al_truthy(pyOk)
              ? (
                al_truthy(jsOk)
                  ? (
                    al_truthy(pyChk)
                      ? (al_truthy(jsChk) ? (al_truthy(tsChk) ? (al_truthy(rsChk) ? cmpChk : null) : null) : null)
                      : null
                  )
                  : null
              )
              : null
          );
          return xarStReport("contracts-and-wave1", ok, (
            al_truthy(ok)
              ? "py/js/ts/rust/compact contracts + i64-vec/f64-vec/sandbox ok"
              : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk), "cmp_chk"(cmpChk)) + " py_err=" + pyErr + " js_err=" + jsErr)
          ));
        })()
      );
    })())
  );
}

/**
 * Self-test checking `(data ...)` ADTs, recursive Rust `Box<T>`, `t`/`else` match defaults,
 * `(decreases ...)` comments, and mmap/Unix-socket I/O accounting.
 */
/** @caps (!io !fs !exec) */
export function xarStAdtAndDecreases(td: unknown): unknown {
  const src = ("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n" + "(def eval-expr ((e Expr)) -> i64\n" + "  (match e\n" + "    ((Lit n) n)\n" + "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n" + "(def sample-expr () -> Expr\n" + "  (Add (Lit 2) (Lit 3)))\n" + "(def is-lit ((e Expr)) -> i64\n" + "  (match e\n" + "    ((Lit _) 1)\n" + "    (t 0)))\n" + "(def is-lit-expr ((e Expr)) -> i64\n" + "  (+ 0 (match e\n" + "         ((Lit _) 1)\n" + "         (t 0))))\n" + "(def is-add ((e Expr)) -> i64\n" + "  (match e\n" + "    ((Add _ _) 1)\n" + "    (else 0)))\n" + "(def bool-t ((b bool)) -> i64\n" + "  (match b\n" + "    (t 1)\n" + "    (else 0)))\n" + "(def sum-to ((n i64)) -> i64\n" + "  (requires (>= n 0))\n" + "  (decreases n)\n" + "  (ensures (>= result 0))\n" + "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n" + "(def wave1-demo ((p str) (a f64) (x f64-vec) (y f64-vec)) -> i64\n" + "  (let* ((raw (mmap-file p))\n" + "         (ax (f64-vec-axpy a x y))\n" + "         (st (xa-jit-sandbox-stats))\n" + "         (srv (unix-listen \"/tmp/s\"))\n" + "         (cli (unix-connect \"/tmp/s\"))\n" + "         (acc (unix-accept srv))\n" + "         (ln (unix-read-line acc))\n" + "         (wr (unix-write cli \"ok\")))\n" + "    (unix-close acc)\n" + "    (unix-close cli)\n" + "    (unix-close srv)\n" + "    (+ (len raw) (+ (f64-vec-len ax) (+ (len st) (+ (len ln) wr))))))\n");
  return xarWithParsed(
    "adt-and-decreases",
    forms,
    src,
    xarStMRender(forms, pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")), (() => {
      const cmpOut = xarStMRcmpSrc(src, forms, new Map());
      return xarWithPyJsCheck(
        td,
        "adt",
        pyOut,
        jsOut,
        pyOk,
        pyErr,
        jsOk,
        jsErr,
        (() => {
          const pyChk = xarHasAll(
            pyOut,
            "@dataclass(frozen=True)",
            "class Lit:",
            "class Add:",
            "Expr = Lit | Add",
            "case _:",
            "case True:",
            "(1 if isinstance(",
            "# decreases: n",
            "assert (n >= 0), \"requires\"",
            "assert (result >= 0), \"ensures\"",
            "mmap_file(",
            "f64_vec_axpy(",
            "xa_jit_sandbox_stats(",
            "unix_listen(",
            "effects: xa-jit-call=1, io=9"
          );
          const jsChk = xarHasAll(
            jsOut,
            "@typedef",
            "function Lit(n)",
            "function Add(a, b)",
            "} else {",
            "(__xar_m === true)",
            "// decreases: n",
            "mmapFile(",
            "f64VecAxpy("
          );
          const tsChk = xarHasAll(
            tsOut,
            "export type Expr = ",
            "export function Lit(",
            "export function Add(",
            "} else {",
            "(__xar_m === true)",
            "// decreases: n"
          );
          const rsChk = xarHasAll(
            rsOut,
            "#[derive(Debug, Clone, PartialEq)]",
            "pub enum Expr",
            "Lit(i64),",
            "Add(Box<Expr>, Box<Expr>),",
            "Expr::Add(Box::new(Expr::Lit(2)), Box::new(Expr::Lit(3)))",
            "_ => {",
            "true => {",
            "// decreases: n"
          );
          const cmpFast = xarParseLisp(cmpOut);
          const cmpChk = (
            (!(head(cmpFast) === null))
              ? xarHasAll(cmpOut, "(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))", "(decreases n)")
              : null
          );
          const ok = (
            al_truthy(pyOk)
              ? (
                al_truthy(jsOk)
                  ? (
                    al_truthy(pyChk)
                      ? (al_truthy(jsChk) ? (al_truthy(tsChk) ? (al_truthy(rsChk) ? cmpChk : null) : null) : null)
                      : null
                  )
                  : null
              )
              : null
          );
          return xarStReport("adt-and-decreases", ok, (
            al_truthy(ok)
              ? "py ast.parse=0, js node--check=0, ts/rust/compact data + decreases + wave1 ok"
              : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk), "cmp_chk"(cmpChk)) + " py_err=" + pyErr + " js_err=" + jsErr)
          ));
        })()
      );
    })())
  );
}

/**
 * Self-test checking 0-field ADT constructors, original-case PascalCase preservation, collision-free
 * JS/TS `_tag`, comment `* /`/newline sanitization, and `_xa_m0` hygiene.
 */
/** @caps (!io !fs !exec) */
export function xarStSecurityFixes(td: unknown): unknown {
  const src = ("(data Opt (None) (Some (val i64)))\n" + "(data TagNode (Leaf (tag sym)) (EmptyVal))\n" + "(def opt-or ((o Opt) (d i64)) -> i64\n" + "  (match o (None d) ((Some v) v)))\n" + "(def mk-none () -> Opt None)\n" + "(def mk-empty-tag () -> TagNode EmptyVal)\n" + "(def match-tag ((n TagNode)) -> sym\n" + "  (match n (EmptyVal 'empty) ((Leaf v) v)))\n" + "(def cmt-safe ((s str) (n i64)) -> i64\n" + "  (requires (equal s \"*/ alert(1) /*\"))\n" + "  (decreases \"a\\nb\")\n" + "  n)\n" + "(def py-sym-match ((_g0 i64) (x any)) -> i64\n" + "  (match x ('ok _g0) (_ 0)))\n");
  return xarWithParsed(
    "security-fixes",
    forms,
    src,
    xarStMRenderSrc(src, forms, pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")), xarWithPyJsCheck(
      td,
      "sec",
      pyOut,
      jsOut,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      (() => {
        const sanNl = al_equal(xarSanitizeComment("a\nb*/c", true), "a b* /c");
        const pyChk = (
          al_truthy(sanNl)
            ? xarHasAll(
              pyOut,
              "return None_()",
              "case None_():",
              "class EmptyVal:",
              "TagNode = Leaf | EmptyVal",
              "return EmptyVal()",
              "case EmptyVal():",
              "_xa_m0",
              "# decreases: \"a\\nb\""
            )
            : null
        );
        const jsChk = xarStMChk(jsOut, _has(
          "return None();",
          "=== \"None\"",
          "_tag: \"Leaf\", tag",
          "return EmptyVal();",
          "_tag === \"EmptyVal\"",
          "// decreases: \"a\\nb\"",
          "* / alert(1)"
        ), _no("*/ alert(1)"));
        const tsChk = xarStMChk(tsOut, _has(
          "return None();",
          "export type TagNode =",
          "return EmptyVal();",
          "{ _tag: \"Leaf\"; tag:",
          "_tag === \"EmptyVal\"",
          "// decreases: \"a\\nb\"",
          "* / alert(1)"
        ), _no("*/ alert(1)"));
        const rsChk = xarHasAll(rsOut, "Opt::None", "pub enum TagNode", "TagNode::EmptyVal =>", "// decreases: \"a\\nb\"");
        const ok = (
          al_truthy(pyOk)
            ? (
              al_truthy(jsOk)
                ? (al_truthy(pyChk) ? (al_truthy(jsChk) ? (al_truthy(tsChk) ? rsChk : null) : null) : null)
                : null
            )
            : null
        );
        return xarStReport("security-fixes", ok, (
          al_truthy(ok)
            ? "0-field ADT, CamelCase TagNode/EmptyVal, JS/TS _tag, comment sanitize, py _xa_m0 ok"
            : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk)) + " py_err=" + pyErr + " js_err=" + jsErr)
        ));
      })()
    ))
  );
}

/**
 * Self-test covering generic ADTs/structs, parameter/return refinements, `:when` guards,
 * `with-arena`, `par-let`, `recv-match`, typed arrays, and `(module ...)`.
 */
/** @caps (!io !fs !exec) */
export function xarStSprint234(td: unknown): unknown {
  const src = ("(data (Option a) (None) (Some (val a)))\n" + "(data (Result a e) (Ok (val a)) (Err (err e)))\n" + "(struct (Box a) (val a))\n" + "(data Msg (Ping (n i64)))\n" + "(def mk-opt ((x i64 (> x 0))) -> (Option i64)\n" + "  (Some x))\n" + "(def unwrap-pos ((o (Option i64))) -> (i64 (>= result 0)) (!io !fs-ro)\n" + "  (match o\n" + "    ((Some v) :when (> v 0) v)\n" + "    ((Some v) 0)\n" + "    (None 0)))\n" + "(def dyn-apply ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n" + "  (funcall f x))\n" + "(def vec-work ((a !f32-vec) (b i32-vec) (c u8-vec)) -> f64\n" + "  (with-arena\n" + "    (let (((tmp !f32-vec) (f32-vec-make 4 (f64 \"1.0\"))))\n" + "      (let ((d (f32-vec-dot a tmp))\n" + "            (s1 (i32-vec-sum b))\n" + "            (idx (u8-vec-find c 65 0)))\n" + "        (if (>= idx 0) (+ d (f64 s1)) d)))))\n" + "(def check-res ((r (Result i64 str))) -> i64\n" + "  (match r\n" + "    ((Ok v) :when (> v 10) v)\n" + "    ((Ok v) (unwrap-pos (Some v)))\n" + "    ((Err _) -1)))\n" + "(def guard-fall ((x i64)) -> i64\n" + "  (match x\n" + "    (n :when (> n 5) n)\n" + "    (_ 0)))\n" + "(def wait-msg () -> i64\n" + "  (recv-match\n" + "    ((Ping v) :when (> v 0) v)\n" + "    ((:after 50) 0)))\n" + "(def par-demo ((xs (list i64)) (f (fn (i64) i64))) -> i64\n" + "  (par-let (((a i64) (force (future 10)))\n" + "            (b (if (futurep (future 1)) 1 0)))\n" + "    (let ((ys (pmap-vec f xs)))\n" + "      (+ (+ a b) (pfold (lambda (x) x) (lambda (acc v) (+ acc v)) 0 ys)))))\n" + "(module Geo\n" + "  (export norm2)\n" + "  (import Extra :only (helper) :as ex)\n" + "  (def norm2 ((x i64)) -> i64\n" + "    (+ (ex/helper x) 1)))\n");
  return xarWithParsed(
    "sprint234",
    forms,
    src,
    xarStMRenderSrc(src, forms, pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust"), cmpSrc(_cmpSrc, null)), (() => {
      const cmpAst = xarStMR(forms, "compact", null);
      return xarWithPyJsCheck(
        td,
        "sp234",
        pyOut,
        jsOut,
        pyOk,
        pyErr,
        jsOk,
        jsErr,
        (() => {
          const reSrc = xarParseLisp(cmpSrc);
          const reAst = xarParseLisp(cmpAst);
          const pyChk = xarStMChk(pyOut, _has(
            "Generic[A]",
            "Option[int]",
            "Result[int, str]",
            "f32_vec_dot",
            "if (v > 0):",
            "if (n > 5):",
            "# with-arena",
            "# par-let",
            "pmap_vec",
            "pfold",
            "futurep",
            "force(future(10))",
            "# recv-match",
            "pure view (python)",
            "2 effectful",
            "# !caps: (!io !fs-ro)",
            "# !caps: !dyn",
            "ex.helper",
            "!unique"
          ), _no("!pure"));
          const jsChk = xarStMChk(jsOut, _has(
            "f32VecDot",
            "@caps (!io !fs-ro)",
            "@caps !dyn",
            "with-arena",
            "// par-let",
            "pmapVec",
            "pfold",
            "recv-match",
            "ex.helper",
            "&&"
          ), _no("@pure"));
          const tsChk = xarHasAll(
            tsOut,
            "type Option<A> =",
            "type Result<A, E> =",
            "interface Box<A>",
            "Option<bigint>",
            "Result<bigint, string>",
            "@caps !dyn",
            "namespace geo",
            "ex.helper",
            "// par-let",
            "pmapVec",
            "Float32Array"
          );
          const rsChk = xarHasAll(
            rsOut,
            "pub enum Option<A>",
            "pub struct Box<A>",
            "Option<i64>",
            "Result<i64, String>",
            "// !caps: !dyn",
            "if (v > 0) =>",
            "pub mod geo",
            "ex::helper",
            "// par-let",
            "pmap_vec",
            "Vec<f32>"
          );
          const cmpChk = (
            (!(head(reSrc) === null))
              ? (
                (!(head(reAst) === null))
                  ? (
                    al_truthy(xarHasAll(
                      cmpSrc,
                      "(Option a)",
                      "!f32-vec",
                      "(!io !fs-ro)",
                      "-> i64 !dyn",
                      "(x i64 (> x 0))",
                      "-> (i64 (>= result 0))",
                      ":when",
                      "(with-arena",
                      "(par-let",
                      "(recv-match",
                      "(module Geo"
                    ))
                      ? xarHasAll(
                        cmpAst,
                        "!f32-vec",
                        "(!io !fs-ro)",
                        "-> i64 !dyn",
                        ":when",
                        "(with-arena",
                        "(par-let",
                        "(pmap-vec",
                        "(pfold",
                        "(recv-match",
                        "(module geo"
                      )
                      : null
                  )
                  : null
              )
              : null
          );
          const ok = (
            al_truthy(pyOk)
              ? (
                al_truthy(jsOk)
                  ? (
                    al_truthy(pyChk)
                      ? (al_truthy(jsChk) ? (al_truthy(tsChk) ? (al_truthy(rsChk) ? cmpChk : null) : null) : null)
                      : null
                  )
                  : null
              )
              : null
          );
          return xarStReport("sprint234", ok, (
            al_truthy(ok)
              ? "py ast.parse=0, js node--check=0, generics/caps/refinements/vecs/when/arena/recv/module ok"
              : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk), "cmp_chk"(cmpChk)) + " py_err=" + pyErr + " js_err=" + jsErr)
          ));
        })()
      );
    })())
  );
}

/**
 * Alien fixture program exercising injective mangling, floored `/`/`mod`, parallel `let`, Alien
 * truthiness, `eq`/`equal`, negative `at`, `fx` wrap, and BigInt literals.
 */
export function xarStFidSrc(): unknown {
  return ("(def foo-bar (x) (+ x 1))\n" + "(def foo_bar (x) (+ x 1000))\n" + "(def a? (x) x)\n" + "(def a-p (x) x)\n" + "(def class (x) x)\n" + "(def class_ (x) x)\n" + "(def calls () (list (foo-bar 1) (foo_bar 1) (a? 1) (a-p 1) (class 1) (class_ 1)))\n" + "(def divs (a b) (list (/ a b) (mod a b) (fx/ a b) (fxmod a b)))\n" + "(def lets () (let ((x 1) (y 2)) (let ((x y) (y x)) (list x y))))\n" + "(def lets2 () (let ((x 1)) (let* ((f (lambda () x)) (x 2)) (list (f) x))))\n" + "(def truthy (x) (if x 'yes 'no))\n" + "(def andor (a b) (list (and a b) (or a b) (not a) (or (f a) 0) (and (= a 1) 42) (if (and (< a 1) (g b)) 1 2)))\n" + "(def idx (v) (list (at v -1) (at v 0) (vec-ref v -2) (vec-ref v 1)))\n" + "(def fxs (a) (list (fx+ a 1) (fx* a a) (fxshl a 3) (fx- a)))\n" + "(def eqs (a b) (list (equal a b) (eq a b) (= a b)))\n" + "(def big () 100000000000000000000)\n");
}

/**
 * Self-test verifying semantics-preserving rendering of injective mangling, floored division/modulo,
 * parallel `let`, truthiness, equality, indexing, 61-bit wrap, and BigInts.
 */
/** @caps (!io !fs !exec) */
export function xarStFidelity(td: unknown): unknown {
  return xarWithParsed(
    "render-fidelity",
    forms,
    xarStFidSrc(),
    xarStMRender(forms, py("py")(js("js"), ts("ts"), rs("rust")), xarWithPyJsCheck(
      td,
      "fid",
      py,
      js,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      (() => {
        const mPy = xarHasAll(
          py,
          "def foo_bar(x)",
          "def foo_bar_2(x)",
          "foo_bar_2(1)",
          "def a_p_2(x)",
          "def class__2(x)"
        );
        const mJs = xarHasAll(js, "function fooBar(x)", "function foo_bar(x)", "function aP(x)", "function aP_2(x)");
        const mRs = xarHasAll(rs, "fn foo_bar(x", "fn foo_bar_2(x", "fn a_p_2(x");
        const dPy = xarHasAll(py, "al_div(a, b)", "def al_div(a, b):", "(a % b)", "al_wrap((a // b))");
        const dJs = xarStMChk(js, _has("al_div(a, b)", "al_mod(a, b)", "function al_div(a, b)", "function al_mod(a, b)"), _no("(a / b)", "(a % b)"));
        const dTs = xarHasAll(ts, "al_div(a, b)", "function al_mod(a: any, b: any)");
        const dRs = xarStMChk(rs, _has(
          "al_div(a, b)",
          "al_mod(a, b)",
          "fn al_div(a: i64, b: i64)",
          "(if (a == 1) { 42 } else { None })"
        ), _no("(a / b)"));
        const lRs = xarHasAll(rs, "let x_2 = y;", "let y_2 = x;");
        const lPy = xarHasAll(py, "x_2 = y", "y_2 = x", "x_2 = 2");
        const tPy = xarStMChk(py, _has(
          "if al_truthy(x):",
          "def al_truthy(x)",
          "al_truthy(a)",
          "al_or(",
          "((a < 1) and al_truthy(g(b)))"
        ), _no("if x:"));
        const tJs = xarStMChk(js, _has("if (al_truthy(x))", "const al_truthy ="), _no("if (x)"));
        const tTs = xarStrContainsP(ts, "al_truthy(x)");
        const eJs = xarHasAll(js, "al_equal(a, b)", "al_eq(a, b)", "function al_equal(a, b)");
        const ePy = xarHasAll(py, "al_eq(a, b)", "def al_eq(a, b)");
        const iAll = (
          al_truthy(xarStrContainsP(py, "al_at(v, -1)"))
            ? (
              al_truthy(xarStrContainsP(js, "al_at(v, -1n)"))
                ? (
                  al_truthy(xarStrContainsP(rs, "al_vec_ref(v, -2)"))
                    ? (al_truthy(xarStrContainsP(js, "al_vec_ref(v, 1n)")) ? xarStrContainsP(py, "v[1]") : null)
                    : null
                )
                : null
            )
            : null
        );
        const wAll = (
          al_truthy(xarHasAll(py, "al_wrap((a + 1))", "def al_wrap(x)"))
            ? (
              al_truthy(xarStrContainsP(js, "al_wrap((a * a))"))
                ? (
                  al_truthy(xarStrContainsP(rs, "al_wrap((a << 3))"))
                    ? xarStrContainsP(ts, "al_wrap((-a))")
                    : null
                )
                : null
            )
            : null
        );
        const bAll = (
          al_truthy(xarStrContainsP(js, "100000000000000000000n"))
            ? (
              al_truthy(xarStrContainsP(py, "return 100000000000000000000"))
                ? xarStrContainsP(rs, "100000000000000000000i128")
                : null
            )
            : null
        );
        const ok = (
          al_truthy(pyOk)
            ? (
              al_truthy(jsOk)
                ? (
                  al_truthy(mPy)
                    ? (
                      al_truthy(mJs)
                        ? (
                          al_truthy(mRs)
                            ? (
                              al_truthy(dPy)
                                ? (
                                  al_truthy(dJs)
                                    ? (
                                      al_truthy(dTs)
                                        ? (
                                          al_truthy(dRs)
                                            ? (
                                              al_truthy(lRs)
                                                ? (
                                                  al_truthy(lPy)
                                                    ? (
                                                      al_truthy(tPy)
                                                        ? (
                                                          al_truthy(tJs)
                                                            ? (
                                                              al_truthy(tTs)
                                                                ? (
                                                                  al_truthy(eJs)
                                                                    ? (al_truthy(ePy) ? (al_truthy(iAll) ? (al_truthy(wAll) ? bAll : null) : null) : null)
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
        return xarStReport("render-fidelity", ok, (
          al_truthy(ok)
            ? "injective names, floored div/mod, parallel let, truthiness, equality, negative at, fx wrap, bigint ok"
            : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + " mangle=" + xarStMTf(mPy) + xarStMTf(mJs) + xarStMTf(mRs) + " div=" + xarStMTf(dPy) + xarStMTf(dJs) + xarStMTf(dTs) + xarStMTf(dRs) + " let=" + xarStMTf(lRs) + xarStMTf(lPy) + " truthy=" + xarStMTf(tPy) + xarStMTf(tJs) + xarStMTf(tTs) + " eq=" + xarStMTf(eJs) + xarStMTf(ePy) + xarStMFlags("at"(iAll), "wrap"(wAll), "big"(bAll)) + " py_err=" + pyErr + " js_err=" + jsErr)
        ));
      })()
    ))
  );
}

/**
 * Assert that typed builtins (`string-length`, `vec-ref`, `number-to-string`, etc.) are never
 * rewritten to non-equivalent polymorphic aliases.
 */
export function xarStCfKept(o: unknown): unknown {
  return xarHasAll(
    o,
    "(number-to-string a)",
    "(symbol-to-string a)",
    "(string-length s)",
    "(vec-ref a 0)",
    "(char-code-at s 0)",
    "(map-put a b 1)",
    "(vec-set a 0 1)",
    "(string-to-number s)",
    "(f64->str a)",
    "(f64->int a)",
    "(string-to-symbol s)",
    "(map-len a)",
    "(vec-len a)"
  );
}

/**
 * Assert that provably identical aliases (`string-append`->`cat`, `substring`->`sub`,
 * `map-get`/`has`/`del`) still canonicalize.
 */
export function xarStCfSafe(o: unknown): unknown {
  return xarHasAll(o, "(cat s s)", "(sub s 0 1)", "(get a b)", "(has a b)", "(del a b)");
}

/**
 * Self-test confirming both source and AST compact rewriters preserve typed builtins, canonicalize
 * exact aliases, and respect pattern-bound shadowing.
 */
/** @caps !io */
export function xarStCompactFidelity(): unknown {
  const src = ("(def f (a b s)\n" + "  (list (number-to-string a) (symbol-to-string a) (string-length s) (vec-ref a 0)\n" + "        (char-code-at s 0) (map-put a b 1) (vec-set a 0 1) (string-to-number s)\n" + "        (f64->str a) (f64->int a) (string-to-symbol s) (map-len a) (vec-len a)\n" + "        (string-append s s) (substring s 0 1) (map-get a b) (map-has a b) (map-del a b)))\n" + "(def g (e) (match e ((or (Some sub) (Other sub)) (substring \"ab\" 0 1))))\n");
  return xarWithParsed(
    "compact-fidelity",
    forms,
    src,
    xarStMRenderSrc(src, forms, out(_cmpSrc)(out2(_cmp)), (() => {
      const ok = (
        al_truthy(xarStCfKept(out))
          ? (
            al_truthy(xarStCfKept(out2))
              ? (
                al_truthy(xarStCfSafe(out))
                  ? (
                    al_truthy(xarStCfSafe(out2))
                      ? (
                        al_truthy(xarStrContainsP(out, "(substring \"ab\" 0 1)"))
                          ? xarStrContainsP(out2, "(substring \"ab\" 0 1)")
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
      return xarStReport("compact-fidelity", ok, (
        al_truthy(ok)
          ? "typed builtins are never rewritten to polymorphic ops; provably identical aliases still canonicalize"
          : ("src-rewriter=" + out + " ast-rewriter=" + out2)
      ));
    })())
  );
}

/**
 * Self-test verifying inline module flattening/scoping in Py/JS, TS namespaces, Rust `pub mod`, and
 * generic-arity vs refinement return-type disambiguation.
 */
/** @caps (!io !fs !exec) */
export function xarStModScopeAndRefinements(td: unknown): unknown {
  const src = ("(struct Point (x i64) (y i64))\n" + "(struct (Box a) (val a))\n" + "(data (Option a) (None) (Some (val a)))\n" + "(def use-list-ref ((xs (list i64))) -> (list (not (null result))) xs)\n" + "(def use-point-ref ((x i64)) -> (Point (> (point-x result) 0)) (make-point x 1))\n" + "(def use-box-opt ((x i64)) -> (Box (Option i64)) (make-box (Some x)))\n" + "(def use-box-ref ((x i64)) -> ((Box i64) (> (box-val result) 0)) (make-box x))\n" + "(module Alpha\n" + "  (export helper Tag MakeTag EmptyTag)\n" + "  (struct Tag (v i64))\n" + "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n" + "  (def helper ((x i64)) -> i64 (+ x 1))\n" + "  (def use-tag ((tv TagAdt)) -> (Tag (> (tag-v result) 0))\n" + "    (match tv ((MakeTag n) (make-tag n)) (EmptyTag (make-tag 1)))))\n" + "(module Beta\n" + "  (export helper Tag MakeTag EmptyTag)\n" + "  (struct Tag (v i64))\n" + "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n" + "  (def helper ((x i64)) -> i64 (+ x 10))\n" + "  (def use-beta ((x i64)) -> i64 (helper x)))\n" + "(module foo-bar (export k) (def k () -> i64 1))\n" + "(module foo_bar (export k) (def k () -> i64 2))\n" + "(import Alpha :as al)\n" + "(import Beta :only (helper))\n" + "(import ExtMod :only (extfn))\n" + "(def test-mods () -> i64 (+ (+ (al/helper 5) (helper 5)) (extfn 1)))\n");
  return xarWithParsed(
    "mod-scope-and-refinements",
    forms,
    src,
    xarStMRenderSrc(src, forms, pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")), (() => {
      const cmpAst = xarStMR(forms, "compact", null);
      return xarWithPyJsCheck(
        td,
        "r3m2h1",
        pyOut,
        jsOut,
        pyOk,
        pyErr,
        jsOk,
        jsErr,
        (() => {
          const pyChk = xarStMChk(pyOut, _has(
            "def use_box_opt(x: int) -> Box[Option[int]]:",
            "def use_box_ref(x: int) -> Box[int]:",
            "def use_point_ref(x: int) -> Point:",
            "assert (point_x(result) > 0), \"ensures\"",
            "assert (not (result is None)), \"ensures\"",
            "assert (box_val(result) > 0), \"ensures\"",
            "def alpha__helper(",
            "def beta__helper(",
            "class Alpha__Tag:",
            "class Beta__Tag:",
            "class Alpha__MakeTag:",
            "class Beta__MakeTag:",
            "alpha__helper(5)",
            "beta__helper(5)",
            "return beta__helper(x)",
            "from extmod import extfn"
          ), _no("import alpha", "from beta import"));
          const jsChk = xarStMChk(jsOut, _has(
            "@returns {Box<Option<bigint>>}",
            "@ensures (pointX(result) > 0n)",
            "@ensures (!(result === null))",
            "function alpha__helper(",
            "function beta__helper(",
            "class Alpha__Tag",
            "class Beta__Tag",
            "alpha__helper(5n)",
            "beta__helper(5n)",
            "// import extmod (extfn)"
          ), _no("// import alpha", "// import beta"));
          const tsRsCmpChk = (
            al_truthy(xarHasAll(tsOut, "Box<Option<bigint>>", "@ensures (pointX(result) > 0n)", "import al = alpha;"))
              ? (
                al_truthy(xarHasAll(
                  rsOut,
                  "Box<Option<i64>>",
                  "pub mod foo_bar",
                  "pub mod foo_bar_2",
                  "use crate::alpha as al;",
                  "debug_assert!((point_x(result) > 0));"
                ))
                  ? xarHasAll(
                    cmpAst,
                    "-> (box (option i64))",
                    "-> (point (> (point-x result) 0))",
                    "-> (list (not (null result)))"
                  )
                  : null
              )
              : null
          );
          const ok = (
            al_truthy(pyOk)
              ? (al_truthy(jsOk) ? (al_truthy(pyChk) ? (al_truthy(jsChk) ? tsRsCmpChk : null) : null) : null)
              : null
          );
          return xarStReport("mod-scope-and-refinements", ok, (
            al_truthy(ok)
              ? "inline module scoping (py/js) & generic-arity refinements ok"
              : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "trc"(tsRsCmpChk)) + " py_err=" + pyErr + " js_err=" + jsErr)
          ));
        })()
      );
    })())
  );
}

/**
 * Review fix: byte-string semantics for len/at/byte/sub and `case` with a nil key.
 * Alien fixture program exercising finite/subnormal/signed-zero f64 literals, quoted floats, float
 * match patterns, and non-literal symbol tokens.
 */
export function xarStFloatSrc(): unknown {
  return ("(def area ((r f64)) -> f64 (f64* 3.14159 (f64* r r)))\n" + "(def lits () (list 1.5 -0.0 1e22 5e-324 0.1 100000.0 '(2.5 a) #(1.5 2)))\n" + "(def odd () (list 'a.b '1e 'e5 '1. '.5 '1.2.3 '1/2 '0x1f))\n" + "(def pick ((x f64)) (match x (1.5 'half) (_ 'other)))\n" + "(def plain () (list 1.5 1e22 5e-324 0.1 100000.0 0.25))\n");
}

/**
 * f64 literals render as host float literals in every language, quoted floats stay floats, tokens that are not
 * literals (a.b 1e e5 1. .5 1.2.3 1/2 0x1f) stay symbols; python3 / node execution checks SKIP when the tool is missing.
 */
/** @caps (!io !fs !exec) */
export function xarStFloatLiterals(td: unknown): unknown {
  return xarWithParsed(
    "float-literals",
    forms,
    xarStFloatSrc(),
    xarStMRender(forms, py("py")(js("js"), ts("ts"), rs("rust")), (() => {
      const litsOk = xarStFloatCheck(td, py, js, ts, rs);
      const builtinsOk = xarStFpxCheck(td);
      return (al_truthy(litsOk) ? builtinsOk : null);
    })())
  );
}

/**
 * Syntax-check and optionally execute rendered Python and JS float-literal output, asserting exact
 * literal rendering and non-literal symbol preservation.
 */
/** @caps (!io !fs !exec) */
export function xarStFloatCheck(td: unknown, py: unknown, js: unknown, ts: unknown, rs: unknown): unknown {
  const pyp = xarPathJoin(td, "fl.py");
  const jsp = xarPathJoin(td, "fl.js");
  writeFile(pyp, py);
  writeFile(jsp, js);
  const [pyOk, pyErr] = xarValidatePy(pyp);
  const [jsOk, jsErr] = xarValidateJs(jsp);
  const pyb = xarWhichCached("python3", td);
  const nodeb = xarWhichCached("node", td);
  const [pyRun, pyDet] = xarExecExpect("python3", pyb, [pyb, "-"], (py + "\nprint(plain())\n"), "[1.5, 1e+22, 5e-324, 0.1, 100000.0, 0.25]", "float-literals python execution", pyp);
  const [jsRun, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(plain().join(\",\"));\n"), "1.5,1e+22,5e-324,0.1,100000,0.25", "float-literals node execution", jsp);
  const txtOk = (
    al_truthy(xarHasAll(
      py,
      "(3.14159 * (r * r))",
      "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0, [2.5, sym(\"a\")], [1.5, 2]]",
      "al_equal(__xar_m, 1.5)",
      "sym(\"a.b\"), sym(\"1e\"), sym(\"e5\"), sym(\"1.\"), sym(\".5\"), sym(\"1.2.3\"), sym(\"1/2\"), sym(\"0x1f\")"
    ))
      ? (
        al_truthy(xarHasAll(
          js,
          "(3.14159 * (r * r))",
          "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
          "(__xar_m === 1.5)"
        ))
          ? (
            al_truthy(xarHasAll(ts, "(3.14159 * (r * r))", "-0.0"))
              ? xarHasAll(rs, "(3.14159 * (r * r))", "vec![1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,", "1.5 =>")
              : null
          )
          : null
      )
      : null
  );
  const runOk = (al_truthy(pyRun) ? jsRun : null);
  const ok = (al_truthy(pyOk) ? (al_truthy(jsOk) ? (al_truthy(txtOk) ? runOk : null) : null) : null);
  xarSafeUnlink(pyp);
  xarSafeUnlink(jsp);
  return xarStReport("float-literals", ok, (
    al_truthy(ok)
      ? ("f64 literals render as py/js/ts/rust float literals (quoted + match patterns too); non-literal tokens stay symbols" + xarLiveSkipNote(pyDet, jsDet))
      : ("txt=" + xarStMTf(txtOk) + " run=" + xarStMTf(runOk) + " py_err=" + pyErr + " js_err=" + jsErr + " py=" + pyDet + " js=" + jsDet + "\n" + py)
  ));
}

/** Exercise each float builtin in every supported renderer, and run the double-rounding traps on Node and Python. */
// local
/** @caps (!io !fs !exec) */
function xarStFpxCheck(td: unknown): unknown {
  return xarWithParsed(
    "float-builtins",
    forms,
    ("(def dfma ((a f64) (b f64) (c f64)) -> f64 (f64-fma a b c))\n" + "(def sfma ((a f64) (b f64) (c f64)) -> f64 (f32-fma a b c))\n" + "(def rfl ((x f64)) -> f64 (f64-floor x))\n" + "(def rcl ((x f64)) -> f64 (f64-ceil x))\n" + "(def rtr ((x f64)) -> f64 (f64-trunc x))\n" + "(def widen-half ((h i64)) -> f64 (f16-bits->f32 h))\n" + "(def narrow-half ((x f64)) -> i64 (f32->f16-bits x))\n" + "(def negative-zero-bits () -> i64 (f32->f16-bits -0.0))\n"),
    xarStMRender(forms, py("py")(
      ts("ts"),
      js("js"),
      rs("rust"),
      cpp("cpp"),
      go("go"),
      sw("swift"),
      kt("kotlin"),
      erl("erl")
    ), (() => {
      const txtOk = (
        al_truthy(xarHasAll(
          py,
          "from math import fma",
          "return al_round_f32(s)",
          "struct.pack('>e', x)",
          "def al_f64_floor(x):",
          "def al_f64_ceil(x):",
          "def al_f64_trunc(x):"
        ))
          ? (
            al_truthy(xarHasAll(
              ts,
              "function al_soft_fma(a: number",
              "Math.fround",
              "h: bigint",
              "return 0x7e00n",
              "Math.floor(x)",
              "Math.ceil(x)",
              "Math.trunc(x)"
            ))
              ? (
                al_truthy(xarHasAll(
                  rs,
                  "f64::mul_add",
                  "f32::mul_add",
                  "f64::from_bits",
                  "(x as f32).to_bits()",
                  "f64::floor(x)",
                  "f64::ceil(x)",
                  "f64::trunc(x)"
                ))
                  ? (
                    al_truthy(xarHasAll(
                      cpp,
                      "#include <bit>",
                      "#include <cmath>",
                      "std::fma(static_cast<float>(a)",
                      "std::floor(x)",
                      "std::ceil(x)",
                      "std::trunc(x)"
                    ))
                      ? (
                        al_truthy(xarHasAll(
                          go,
                          "import alMath \"math\"",
                          "alMath.FMA",
                          "alMath.Nextafter",
                          "alMath.Float32bits",
                          "alF16Narrow(alNegZero())",
                          "alMath.Floor(x)",
                          "alMath.Ceil(x)",
                          "alMath.Trunc(x)"
                        ))
                          ? (
                            al_truthy(xarHasAll(sw, "x.rounded(.down)", "x.rounded(.up)", "x.rounded(.towardZero)"))
                              ? (
                                al_truthy(xarHasAll(kt, "kotlin.math.floor(x)", "kotlin.math.ceil(x)", "kotlin.math.truncate(x)"))
                                  ? xarHasAll(erl, "math:floor(X)", "math:ceil(X)", "al_f64_trunc(X)")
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
      const nodeb = xarWhichCached("node", td);
      const pyb = xarWhichCached("python3", td);
      const [jsOk, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(dfma(1 + 2**-27, 1 - 2**-27, -1) === -(2**-54)\n" + "  && sfma(1 + 2**-12, 1 + 2**-12, 2**-80) === 1 + 2**-11 + 2**-23\n" + "  && Object.is(widenHalf(0x18000n), -0) && narrowHalf(NaN) === 0x7e00n\n" + "  && narrowHalf(1 + 2**-11 + 2**-30) === 0x3c00n);\n"), "true", "float-builtins node execution", xarPathJoin(td, "fpx.js"));
      const [pyOk, pyDet] = xarExecExpect("python3", pyb, [pyb, "-"], (py + "\nimport math\nassert sfma(1 + 2**-12, 1 + 2**-12, 2**-80) == 1 + 2**-11 + 2**-23\n" + "assert math.copysign(1, widen_half(0x18000)) == -1\n" + "assert narrow_half(math.nan) == 0x7e00 and narrow_half(1 + 2**-11 + 2**-30) == 0x3c00\n" + "print('ok')\n"), "ok", "float-builtins python execution", xarPathJoin(td, "fpx.py"));
      const pyFma = (
        al_equal(pyb, "")
          ? ""
          : (() => {
            const probe = sysExec([pyb, "-c", "from math import fma"], "");
            if ((head(probe) === 0n)) {
              return pyb;
            } else {
              return "";
            }
          })()
      );
      const dfmaOk = xarExecExpectOk("Python 3.13+ with math.fma", pyFma, [pyFma, "-"], (py + "\nassert dfma(1 + 2**-27, 1 - 2**-27, -1) == -2**-54\nprint('ok')\n"), "ok", "float-builtins Python f64-fma execution", xarPathJoin(td, "fpx-f64.py"));
      return xarStReport("float-builtins", (al_truthy(txtOk) ? (al_truthy(jsOk) ? (al_truthy(pyOk) ? dfmaOk : null) : null) : null), ("mappings=" + xarStMTf(txtOk) + "; Python=" + pyDet + "; Node=" + jsDet));
    })())
  );
}

/**
 * JS/TS integers are BigInt: exact beyond 2^53, floored `/` and `mod` on negatives, 61-bit fx wrap,
 * and mixing an integer with an f64 is an error as in Alien.  Executes the rendered JS with node (SKIP when absent).
 */
/** @caps (!io !fs !exec) */
export function xarStJsInts(td: unknown): unknown {
  const src = ("(def fact (n) (if (<= n 1) 1 (* n (fact (- n 1)))))\n" + "(def main () (list (fact 25) (+ 9007199254740993 1) (/ -7 2) (mod -7 2) (/ 7 -2) (mod 7 -2)" + " (vec-ref #(10 20 30) (- 3 2)) (at \"abc\" (+ 1 0)) (len \"héllo\") (+ 9007199254740993 1 -5)" + " (int \"12abc\") (int 3.7) (fx+ 1152921504606846975 1) (fxshl 1 62)" + " (if (= 9007199254740993 (+ 9007199254740992 1)) 1 0) (str (* 99999999999 99999999999))" + " (int \" 5\") (int \"\\t5\") (int \"\\n5\") (int \" +5x\") (int \"- 5\") (int \"1e3\")" + " (case 7 (1 \"one\") (2 \"two\") (t \"other\")) (case 2 (1 \"one\") (2 \"two\") (t \"other\"))))\n" + "(def bad () (+ 1 1.5))\n" + "(def idx ((i i64)) (vec-ref #(10 20 30) i))\n");
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return xarStReport("js-integers", null, tail(pres));
  } else {
    const forms = tail(pres);
    return xarStMRender(forms, js("js")(ts("ts")), (() => {
      const nodeb = xarWhichCached("node", td);
      const want = "15511210043330985984000000,9007199254740994,-4,1,-4,-1,20,98,6,9007199254740989,12,3,-1152921504606846976,0,1,9999999999800000000001,5,5,5,5,0,1,other,two TypeError 30";
      const [jsRun, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], (js + "\nlet e = \"none\"; try { bad(); } catch (x) { e = x.constructor.name; }\n" + "console.log(main().map(String).join(\",\"), e, String(idx(2n)));\n"), want, "js-integers execution", (td + "/x"));
      const ok = (
        al_truthy(jsRun)
          ? (
            al_truthy(xarHasAll(js, "9007199254740993n", "integer model: every Alien integer is a BigInt"))
              ? xarStrContainsP(ts, "bigint")
              : null
          )
          : null
      );
      return xarStReport("js-integers", ok, (
        al_truthy(ok)
          ? ("js/ts integers are exact BigInt (fact 25, 2^53+1, floored negative div/mod, index use, fx wrap); int+f64 throws" + xarLiveSkipNote(jsDet, ""))
          : ("js=" + jsDet)
      ));
    })());
  }
}

/**
 * Self-test verifying UTF-8 byte-string semantics for `len`/`at`/`byte`/`sub` under Python/Node and
 * confirming a `nil` `case` key never matches.
 */
/** @caps (!io !fs !exec) */
export function xarStBytesCase(td: unknown): unknown {
  const src = ("(def main () (let ((s \"héllo\")) (list (len s) (at s 1) (byte s 1) (len (sub s 0 3)))))\n" + "(def cs (x) (case x ((1 2) 1) (nil 0) (else 9)))\n" + "(def cm (x) (case x (nil 0) (else 3)))\n");
  return xarWithParsed(
    "bytes-and-nil-case",
    forms,
    src,
    xarStMRender(forms, py("py")(js("js"), rs("rust")), (() => {
      const pyb = xarWhichCached("python3", td);
      const nodeb = xarWhichCached("node", td);
      const [pyRun, pyDet] = xarExecExpect("python3", pyb, [pyb, "-"], (py + "\nprint(main(), cs(None), cm(None), cs(1), cs(2), cs(5))\n"), "[6, 195, 195, 3] 9 3 1 1 9", "bytes-and-nil-case python execution", (td + "/x"));
      const [jsRun, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(main().join(\",\"), String(cs(null)), String(cm(null)), String(cs(1n)), String(cs(2n)), String(cs(5n)));\n"), "6,195,195,3 9 3 1 1 9", "bytes-and-nil-case javascript execution", (td + "/x"));
      const ok = (
        al_truthy(pyRun)
          ? (
            al_truthy(jsRun)
              ? (
                (!(al_truthy(xarStrContainsP(py, "case None"))))
                  ? (
                    (!(al_truthy(xarStrContainsP(js, "case null"))))
                      ? xarStMChk(rs, _has("approximate: byte-string sub"), _no("None =>"))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      return xarStReport("bytes-and-nil-case", ok, (
        al_truthy(ok)
          ? ("py/js len/at/byte/sub use UTF-8 byte semantics; rust marks sub approximate; nil case key never matches" + xarLiveSkipNote(pyDet, jsDet))
          : ("py=" + pyDet + " js=" + jsDet)
      ));
    })())
  );
}

/**
 * Self-test verifying that `let`/`par-let` bindings never capture outer top-level or imported module
 * defs and deduplicate across all 4 targets.
 */
/** @caps (!io !fs !exec) */
export function xarStShadowing(td: unknown): unknown {
  const src = ("(def g () 10)\n" + "(def- h () 5)\n" + "(def f () (par-let ((g 20) (y (+ (g) 1))) (+ g y)))\n" + "(def f1 () (let ((x (h))) (let ((h 20)) (+ x h))))\n" + "(def f2 (x) (let ((x 20) (y (+ x 1))) y))\n" + "(def f3 (g) (+ g 1))\n" + "(def f4 (par-let) (+ 1 (par-let ((x 2)) x)))\n" + "(module ShMod\n" + "  (export mg mf)\n" + "  (def mg () 10)\n" + "  (def mf () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y))))\n" + "(import ShMod)\n" + "(def mf-imp () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y)))\n");
  return xarWithParsed(
    "shadowing-dedup",
    forms,
    src,
    xarStMRenderSrc(src, forms, pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")), xarWithPyJsCheck(
      td,
      "shad",
      pyOut,
      jsOut,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      (() => {
        const pyChk = xarStMChk(pyOut, _has(
          "g_2 = 20",
          "y = (g() + 1)",
          "return (g_2 + y)",
          "h_2 = 20",
          "x_2 = 20",
          "def f3(g):",
          "def mf_imp():",
          "mg_2 = 20"
        ), _no("par_let(x("));
        const jsChk = xarStMChk(jsOut, _has(
          "const g_2 = 20n;",
          "const y = (g() + 1n);",
          "return (g_2 + y);",
          "const h_2 = 20n;",
          "const x_2 = 20n;",
          "function f3(g)",
          "const mg_2 = 20n;"
        ), _no("parLet(x("));
        const tsChk = xarStMChk(tsOut, _has(
          "const g_2 = 20n;",
          "const y = (g() + 1n);",
          "const h_2 = 20n;",
          "const x_2 = 20n;",
          "function f3(g: unknown)",
          "const mg_2 = 20n;"
        ), _no("parLet(x(", "const mg = 20n;"));
        const rsChk = xarStMChk(rsOut, _has(
          "let g_2 = 20;",
          "let y = (g() + 1);",
          "(g_2 + y)",
          "let h_2 = 20;",
          "let x_2 = 20;",
          "let y = (x + 1);",
          "pub fn f3(g: Val)",
          "let mg_2 = 20;"
        ), _no("par_let(x(", "let mg = 20;"));
        const ok = (
          al_truthy(pyOk)
            ? (
              al_truthy(jsOk)
                ? (al_truthy(pyChk) ? (al_truthy(jsChk) ? (al_truthy(tsChk) ? rsChk : null) : null) : null)
                : null
            )
            : null
        );
        return xarStReport("shadowing-dedup", ok, (
          al_truthy(ok)
            ? "top-level/module def shadowing & Rust let dedup ok"
            : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk)) + " py_err=" + pyErr + " js_err=" + jsErr)
        ));
      })()
    ))
  );
}

/**
 * Self-test checking `->>` thread-last desugaring order in Python execution, hygienic `__th_1` temps
 * in JS/Rust, compact preservation, and bad-step rejection.
 */
/** @caps (!io !fs !exec) */
export function xarStThreadLast(td: unknown): unknown {
  const src = ("(def inc (x) (+ x 1))\n" + "(def g (a b) (+ a b))\n" + "(def h (a b) (- a b))\n" + "(def demo () (->> 5 inc (- 20) inc))\n" + "(def ord () !io (->> (progn (print 1) 10) (g (progn (print 2) 5)) (h (progn (print 3) 100))))\n" + "(print (demo))\n" + "(print (ord))\n");
  return xarWithParsed(
    "thread-last-render",
    forms,
    src,
    xarStMRenderSrc(src, forms, pyOut("py")(jsOut("js"), rsOut("rust")), (() => {
      const cmpOut = xarCompactSrcRewrite(src, forms);
      const pyP = xarPathJoin(td, "th.py");
      const _w = writeFile(pyP, pyOut);
      const pyb = xarWhichCached("python3", td);
      const [pyOk, pyDet] = xarExecExpect("python3", pyb, [pyb, pyP], "", "15\n1\n2\n3\n85", "thread-last-render python execution", (td + "/x"));
      const _u = xarSafeUnlink(pyP);
      const jsChk = xarHasAll(jsOut, "__th_1", "inc(");
      const rsChk = xarHasAll(rsOut, "__th_1", "inc(");
      const cmpChk = xarStrContainsP(cmpOut, "(->> 5 inc (- 20) inc)");
      const badChk = (
        al_bool((!al_truthy(xarThreadStepOkP(42n)))) &&
        (
          al_bool((!al_truthy(xarThreadStepOkP(true)))) &&
          (
            al_bool((!(al_truthy(xarThreadStepOkP([true, 1n]))))) &&
            (
              al_bool((!(al_truthy(xarThreadStepOkP([null, 2n]))))) &&
              (
                al_bool((!(al_truthy(xarThreadStepOkP([42n, 2n]))))) &&
                al_bool((!(al_truthy(xarThreadStepOkP([sym("let"), [[sym("x"), 1n]], sym("x")])))))
              )
            )
          )
        )
      );
      const ok = (
        al_truthy(pyOk)
          ? (al_truthy(jsChk) ? (al_truthy(rsChk) ? (al_truthy(cmpChk) ? badChk : null) : null) : null)
          : null
      );
      return xarStReport("thread-last-render", ok, (
        al_truthy(ok)
          ? ("py=15,1,2,3,85 js/rs/compact/bad-step ok" + xarLiveSkipNote(pyDet, ""))
          : ("py=" + pyDet + xarStMFlags("js"(jsChk), "rs"(rsChk), "cmp"(cmpChk), "bad"(badChk)))
      ));
    })())
  );
}

/**
 * ---- Reader parity: the renderer reads source with the compiler's own reader (vector literals only re-shaped to the
 * renderer's (__xa_vec_lit ...) convention) and keeps its raw-text scanners (decl-case scan, compact rewrite) in step
 * with |...| tokens. tests/reader_corpus.aln is rendered to every target and syntax-checked where python3/node exist.
 * Corpus of tricky reader edge cases (`|...|` escaped symbols, dotted pairs, floats, strings,
 * comments, and malformed inputs) for reader-parity testing.
 */
export function xarRcSnippets(): unknown {
  return [
    "(def f (x) (+ x 1) '|;| (+ x 1000))",
    "(def zz () '|nil)|) (def y () 1)",
    "(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
    "(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
    "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
    "(a",
    "\"abc",
    "(a |b)",
    ")",
    "#(a . b)",
    "'",
    "(a '(",
    "|"
  ];
}

/** Check that two parsed ASTs are structurally equal and format identically via `format-program`. */
export function xarRcSame(a: unknown, b: unknown): unknown {
  return (al_equal(a, b) && al_equal(formatProgram(a), formatProgram(b)));
}

/**
 * Verify that `xar-parse-lisp` accepts/rejects an input identically to builtin `parse-lisp` and
 * yields the exact adapted AST.
 */
/** @caps !try */
export function xarRcCheck(txt: unknown): unknown {
  const b = xaTry(
    (() => {
      return parseLisp(txt);
    })
  );
  const m = xarParseLisp(txt);
  if (al_eq(al_at(b, 0n), sym("ok"))) {
    if ((head(m) === null)) {
      return "tool rejects input the compiler accepts";
    } else if (al_truthy(xarRcSame(xarVl(al_at(b, 1n)), tail(m)))) {
      return null;
    } else {
      return "AST differs from the compiler's reader";
    }
  } else if (al_truthy(head(m))) {
    return "tool accepts input the compiler rejects";
  } else {
    return null;
  }
}

/**
 * Run `xar-rc-check` across every snippet in the reader-parity test list, returning the first
 * mismatch or nil.
 */
/** @caps !try */
export function xarRcCheckAll(items: unknown, i: unknown): unknown {
  if ((items === null)) {
    return null;
  } else {
    const e = xarRcCheck(head(items));
    if ((e === null)) {
      return xarRcCheckAll(tail(items), al_wrap((i + 1n)));
    } else {
      return ("snippet " + al_str(i) + ": " + e);
    }
  }
}

/** Locate `tests/reader_corpus.aln` relative to either the repo root or a subdirectory. */
/** @caps !fs-ro */
export function xarRcCorpusPath(): unknown {
  if ((!(sysStat("tests/reader_corpus.aln") === null))) {
    return "tests/reader_corpus.aln";
  } else if ((!(sysStat("../tests/reader_corpus.aln") === null))) {
    return "../tests/reader_corpus.aln";
  } else {
    return null;
  }
}

/** names defined by "def NAME(" lines of a python rendering */
export function xarRcPyDefNames(py: string, i: bigint, n: bigint, acc: XarStrlist): XarStrlist {
  const p = stringFind(py, "\ndef ", i);
  if ((p < 0n)) {
    return reverse(acc);
  } else {
    const q = stringFind(py, "(", al_wrap((p + 5n)));
    if ((q < 0n)) {
      return reverse(acc);
    } else {
      return xarRcPyDefNames(py, q, n, cons(al_sub(py, al_wrap((p + 5n)), q), acc));
    }
  }
}

/** Return true when all rendered Python `def` names in a list are pairwise distinct. */
export function xarRcDistinctP(names: XarStrlist, seen: XarStrset): boolean {
  if ((names === null)) {
    return true;
  } else if (seen.has(head(names))) {
    return null;
  } else {
    return xarRcDistinctP(tail(names), mapPut(seen, head(names), true));
  }
}

/**
 * Self-test checking reader parity on snippets and `tests/reader_corpus.aln`, distinct mangling of
 * `|a b|`/`a_b`/`|a-b|`/`|a;b|`, and compact AST roundtrip.
 */
/** @caps (!io !fs !exec !try) */
export function xarStReaderParity(td: unknown): unknown {
  const e1 = xarRcCheckAll(xarRcSnippets(), 0n);
  const cp = xarRcCorpusPath();
  const src = ((cp === null) ? null : readFile(cp));
  const e2 = ((src === null) ? null : xarRcCheck(src));
  const pres = ((src === null) ? cons(true, null) : xarParseLisp(src));
  const forms = tail(pres);
  const clashSrc = "(def |a b| (x) x)\n(def a_b (x) (|a b| x))\n(def |a-b| (x) (a_b x))\n(def |a;b| (x) x)\n(def main () (list (|a b| 1) (a_b 2) (|a-b| 3) (|a;b| 4)))\n";
  const cres = xarParseLisp(clashSrc);
  if ((cp === null)) {
    xarSkip("tests/reader_corpus.aln", "reader-corpus", (td + "/x"));
  } else {
    print((((e2 === null) ? "[PASS] " : "[FAIL] ") + "reader-corpus " + cp + ((e2 === null) ? "" : (": " + e2))));
  }
  const ok1 = al_bool((e1 === null));
  const ok2 = al_bool((e2 === null));
  print(((al_truthy(ok1) ? "[PASS] " : "[FAIL] ") + "reader-snippets" + (al_truthy(ok1) ? "" : (": " + e1))));
  const cpy = xarStMR(tail(cres), "py", null);
  const names = xarRcPyDefNames(("\n" + cpy), 0n, al_len(cpy), null);
  const ok3 = ((al_len(names) === 5n) ? xarRcDistinctP(names, new Map()) : null);
  print(((al_truthy(ok3) ? "[PASS] " : "[FAIL] ") + "mangled-names-distinct (|a b| a_b |a-b| |a;b|): " + formatSexp(names)));
  if ((src === null)) {
    return (al_truthy(ok1) ? ok3 : null);
  } else {
    return xarStMRender(forms, py("py")(js("js"), ts("ts"), rs("rust")), (() => {
      const cmp = xarCompactSrcRewrite(src, forms);
      const cmpAst = xarParseLisp(cmp);
      const ok4 = (al_truthy(head(cmpAst)) ? xarRcSame(tail(cmpAst), forms) : null);
      const pyp = xarPathJoin(td, "rc.py");
      const jsp = xarPathJoin(td, "rc.js");
      writeFile(pyp, py);
      writeFile(jsp, js);
      const [pyOk, pyErr] = xarValidatePy(pyp);
      const [jsOk, jsErr] = xarValidateJs(jsp);
      const all = (
        al_truthy(ok1)
          ? (
            al_truthy(ok2)
              ? (
                al_truthy(ok3)
                  ? (
                    al_truthy(ok4)
                      ? (
                        al_truthy(pyOk)
                          ? (
                            al_truthy(jsOk)
                              ? (
                                al_truthy(xarHasAll(py, "sym(\";\")", "sym(\"a b\")", "(x + 1000)"))
                                  ? (
                                    al_truthy(xarStrContainsP(js, "(x + 1000n)"))
                                      ? (al_truthy(xarStrContainsP(rs, "(x + 1000)")) ? xarStrContainsP(ts, "(x + 1000n)") : null)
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
      xarSafeUnlink(pyp);
      xarSafeUnlink(jsp);
      return xarStReport("reader-render-corpus", all, (
        al_truthy(all)
          ? "corpus rendered to py/js/ts/rust, compact rewrite re-reads to the same AST, code after |;| |\"| kept"
          : ("compact=" + xarStMTf(ok4) + " py_err=" + pyErr + " js_err=" + jsErr + "\n" + py)
      ));
    })());
  }
}

/**
 * Fix round 3: `/` in binder names, user defs shadowing builtins/helpers, +-inf literals, non-UTF-8 string bytes.
 * Helper rendering an Alien snippet to Python, JS, and Rust for the round-3 regression checks.
 */
/** @caps !io */
export function xarStRenderPy(src: string): unknown {
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return cons(null, tail(pres));
  } else {
    return xarStMRender(tail(pres), py("py")(js("js"), rs("rust")), cons(true, [py, js, rs]));
  }
}

/**
 * Execute rendered Python code plus a driver tail under `python3` (skipping cleanly when absent) and
 * compare stdout against expected output.
 */
/** @caps (!io !fs !exec) */
export function xarStRunPy(td: unknown, label: unknown, py: unknown, tail_2: unknown, want: unknown): unknown {
  const pyb = xarWhichCached("python3", td);
  if (al_equal(pyb, "")) {
    xarSkip("python3", label, (td + "/x"));
    return true;
  } else {
    const r = sysExec([pyb, "-"], (py + "\n" + tail_2 + "\n"));
    return (al_bool((head(r) === 0n)) && al_equal(xarTrim(head(tail(r))), want));
  }
}

/**
 * Self-test verifying `/` inside binder names, user defs shadowing builtins/helpers, `+-inf`
 * literals, and non-UTF-8 byte escaping across Py/JS/Rust.
 */
/** @caps (!io !fs !exec) */
export function xarStFix3(td: unknown): unknown {
  const r1 = xarStRenderPy(("(def a/b (x) (+ x 1))\n(def a_div_b (x) 100)\n" + "(def main () (let ((c/d 5)) (list (a/b c/d) ((lambda (e/f) (+ e/f 1)) 2) (a_div_b 3))))\n"));
  const r2 = xarStRenderPy(("(def sym (x) 42)\n(def len (x) 7)\n(def list (x) 8)\n(def max (a b) 9)\n(def cons (a b) 10)\n" + "(def q () 'a)\n" + "(def main () (+ (sym 1) (+ (len 2) (+ (max 1 2) (+ (list 3) (let ((head 3) (tail 4)) (+ head tail)))))))\n"));
  const r3 = xarStRenderPy("(def main () (+ 1e999 (+ -1e999 '(1e999)))) (def two () (list 1e999 -1e999 '(1e999 2.5))) (def minf (x) (match x (1e999 1) (-1e999 -1) (_ 0)))\n");
  const r4 = xarStRenderPy(("(def main () (len \"a" + bytesByte(255n) + "b" + bytesByte(128n) + "\"))\n(def u () \"caf" + bytesByte(195n) + bytesByte(169n) + "\")\n"));
  const ok1 = (
    al_truthy(head(r1))
      ? (
        (!(al_truthy(xarStrContainsP(head(tail(r1)), "a.b"))))
          ? (
            (!(al_truthy(xarStrContainsP(head(tail(r1)), "c.d"))))
              ? (
                (!(al_truthy(xarStrContainsP(nth(2n, r1), "a.b"))))
                  ? (
                    (!(al_truthy(xarStrContainsP(nth(3n, r1), "a::b"))))
                      ? xarStRunPy(td, "slash-binders python execution", head(tail(r1)), "print(main())", "[6, 3, 100]")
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
  const ok2 = (
    al_truthy(head(r2))
      ? (
        al_truthy(xarStrContainsP(head(tail(r2)), "sym_2(1)"))
          ? (
            (!(al_truthy(xarStrContainsP(head(tail(r2)), "string_to_symbol"))))
              ? (
                al_truthy(xarStrContainsP(head(tail(r2)), "return sym(\"a\")"))
                  ? (
                    al_truthy(xarStrContainsP(nth(2n, r2), "len_2(2n)"))
                      ? (
                        al_truthy(xarStrContainsP(nth(3n, r2), "len_2(2)"))
                          ? (
                            (!(al_truthy(xarStrContainsP(head(tail(r2)), "al_len"))))
                              ? xarStRunPy(td, "shadowed-builtins python execution", head(tail(r2)), "sym = lambda s: s\nprint(main())", "73")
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
  const ok3 = (
    al_truthy(head(r3))
      ? (
        al_truthy(xarStrContainsP(head(tail(r3)), "float('inf')"))
          ? (
            al_truthy(xarStrContainsP(nth(2n, r3), "Infinity"))
              ? (
                al_truthy(xarStrContainsP(nth(3n, r3), "f64::INFINITY"))
                  ? (
                    al_truthy(xarStrContainsP(nth(3n, r3), "f64::NEG_INFINITY"))
                      ? (
                        (!(al_truthy(xarStrContainsP(head(tail(r3)), "case inf:"))))
                          ? (
                            (!(al_truthy(xarStrContainsP(nth(3n, r3), "inf =>"))))
                              ? xarStRunPy(td, "inf-literals python execution", head(tail(r3)), "print(two(), [minf(float('inf')), minf(-float('inf')), minf(42)])", "[inf, -inf, [inf, 2.5]] [1, -1, 0]")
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
  const ok4 = (
    al_truthy(head(r4))
      ? (
        al_truthy(xarStrContainsP(head(tail(r4)), "\\udcff"))
          ? (
            al_truthy(xarStrContainsP(head(tail(r4)), "\\udc80"))
              ? (
                al_truthy(xarStrContainsP(head(tail(r4)), ("caf" + bytesByte(195n) + bytesByte(169n))))
                  ? (
                    al_truthy(xarStrContainsP(nth(2n, r4), "\\udcff"))
                      ? (
                        al_truthy(xarStrContainsP(nth(3n, r4), "\\u{FFFD}"))
                          ? xarStRunPy(td, "non-utf8-bytes python execution", head(tail(r4)), "print(main())", "4")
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
  const ok = (al_truthy(ok1) ? (al_truthy(ok2) ? (al_truthy(ok3) ? ok4 : null) : null) : null);
  return xarStReport("fix3-slash-shadow-inf-bytes", ok, (
    al_truthy(ok)
      ? "slash binders, builtin shadowing, inf literals, non-UTF-8 bytes"
      : ("slash=" + xarStMTf(ok1) + xarStMFlags("shadow"(ok2), "inf"(ok3), "bytes"(ok4)))
  ));
}

/**
 * Symbol `case` keys, a `t`/`else` default that is not the last clause, and the JS `int` helper on VT / FF / NUL.
 * The rendered code is executed under python3 / node and compared with what Alien itself returns.
 */
/** @caps (!io !fs !exec) */
export function xarStSymCase(td: unknown): unknown {
  const src = ("(def c9 (x) (case x (t \"all\") (1 \"one\")))\n" + "(def c8 (x) (case x (else \"all\") (1 \"one\")))\n" + "(def c7 (x) (case x (1 \"one\") (else \"dflt\") (2 \"two\")))\n" + "(def cs (x) (case x (a 1) (b 2) (else 3)))\n" + "(def cl (x) (case x ((a b) 1) ((c) 2) (otherwise 4) (else 3)))\n" + "(def main () (list (c9 1) (c9 5) (c8 1) (c7 1) (c7 2) (cs 'b) (cs 'z) (cl 'b) (cl 'c) (cl 'otherwise) (cl 'q) (cs 'a) (cl 'a)))\n" + "(def ints () (list (int \"" + bytesByte(11n) + "12\") (int \"" + bytesByte(12n) + "12\") (int \"" + bytesByte(0n) + "12\") " + "(int \"12" + bytesByte(0n) + "5\") (int \" " + bytesByte(11n) + "-3\") (int \" \t-7x\") (int \"+5\") (int \"\")))\n");
  const want = "all,all,all,one,dflt,2,3,1,2,4,3,1,1";
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return xarStReport("symbol-case-keys", null, tail(pres));
  } else {
    const forms = tail(pres);
    return xarStMRender(forms, py("py")(js("js"), ts("ts"), rs("rust")), (() => {
      const pyb = xarWhichCached("python3", td);
      const nodeb = xarWhichCached("node", td);
      const [pyRun, pyDet] = xarExecExpect("python3", pyb, [pyb, "-"], (py + "\nprint(\",\".join(map(str, main())))\n"), want, "symbol-case-keys python execution", (td + "/x"));
      const [jsRun, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(main().map(String).join(\",\"), ints().map(String).join(\",\"));\n"), (want + " 0,0,0,12,0,-7,5,0"), "symbol-case-keys javascript execution", (td + "/x"));
      const ok = (
        al_truthy(pyRun)
          ? (
            al_truthy(jsRun)
              ? (
                al_truthy(xarHasAll(ts, "const sym = (s: string): symbol => Symbol.for(s)", "case sym(\"a\"):"))
                  ? xarStMChk(rs, _has("== sym(\"a\")"), _no("const sym"))
                  : null
              )
              : null
          )
          : null
      );
      return xarStReport("symbol-case-keys", ok, (
        al_truthy(ok)
          ? ("symbol case keys (single and list) and a non-last t/else default behave as in Alien under python3/node; js int skips only space/tab/CR/LF (VT, FF, leading NUL give 0; embedded NUL stops the number)" + xarLiveSkipNote(pyDet, jsDet))
          : ("py=" + pyDet + " js=" + jsDet)
      ));
    })());
  }
}

/** Self-test verifying `;;` docblock preservation, escaping, indentation, `--annotate` interplay, and banner/header filtering across py/js/ts/rust. */
/** @caps (!io !fs !exec) */
export function xarStDocblocks(td: unknown): unknown {
  const src = (";;; FILE-HEADER-MUST-NOT-ATTACH\n" + ";;; Second file header line\n" + "\n" + ";;; ========\n" + ";; --------\n" + ";; Core math module.\r\n" + "(module doc.math\n" + "  (export Box make-box Val ok-p add-safe)\n" + "  ;; Tagged value ADT.\n" + "  (data Val (Empty) (Num (v i64))) ;; TRAILING-MUST-NOT-ATTACH\n" + "  (struct Box (x i64))\n" + "\n" + "  ;; Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n" + "  ;;\n" + "  ;;   - preserves extra leading space\n" + "  (def add-safe ((x i64) (y i64)) -> i64\n" + "    (+ x y)))\n" + "\n" + "(import doc.math :as dm)\n" + "\n" + ";; Private helper after elided inline import.\n" + "(def- helper-double ((n i64)) -> i64\n" + "  (dm/add-safe n n))\n" + "\n" + ";;; ========\n" + ";;; SECTION-BANNER-MUST-NOT-ATTACH\n" + ";;; ========\n" + "(def no-doc-after-divider ((n i64)) -> i64 n)\n" + "\n" + ";; Pipe-escaped function docblock.\n" + "(def |pipe-fn| ((x i64)) -> i64 x)\n" + "\n" + ";; Macro docblock.\n" + "(defmacro id-mac (x) x)\n");
  return xarWithParsed(
    "docblocks",
    forms,
    src,
    xarStMRenderSrc(src, forms, pyOut("py")(
      jsOut("js"),
      tsOut("ts"),
      rsOut("rust"),
      goOut("go"),
      erlOut("erl"),
      pyAnn("py", true),
      jsAnn("js", true),
      rsAnn("rust", true)
    ), xarWithPyJsCheck(
      td,
      "doc",
      pyOut,
      jsOut,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      xarWithPyJsCheck(
        td,
        "docann",
        pyAnn,
        jsAnn,
        pyaOk,
        pyaErr,
        jsaOk,
        jsaErr,
        (() => {
          const pyChk = (
            al_truthy(xarHasAll(
              pyOut,
              "# Core math module.\n# module doc.math",
              "# Tagged value ADT.\n",
              "# Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n#\n#   - preserves extra leading space\n",
              "# Private helper after elided inline import.\n# local\ndef helper_double",
              "# Pipe-escaped function docblock.\n",
              "# Macro docblock.\n"
            ))
              ? (
                al_truthy(xarHasAll(pyAnn, "# Alien: ", "# Private helper after elided inline import."))
                  ? xarStMHasNone(pyOut, "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========", "--------", "\r")
                  : null
              )
              : null
          );
          const jsChk = (
            al_truthy(xarHasAll(
              jsOut,
              "/** Core math module. */\n// module doc.math",
              "/** Tagged value ADT. */\n",
              "/**\n * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n *\n *   - preserves extra leading space\n */\n",
              "/** Private helper after elided inline import. */\n// local\n",
              "/** Macro docblock. */\n"
            ))
              ? (
                al_truthy(xarHasAll(jsAnn, "// Alien: ", "/** Private helper after elided inline import. */"))
                  ? xarStMHasNone(jsOut, "*/ alert(1)", "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========")
                  : null
              )
              : null
          );
          const tsChk = xarStMChk(tsOut, _has(
            "/** Core math module. */\nexport namespace doc.math",
            "  /** Tagged value ADT. */\n",
            "  /**\n   * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n   *\n   *   - preserves extra leading space\n   */\n",
            "/** Private helper after elided inline import. */\n"
          ), _no(
            "*/ alert(1)",
            "FILE-HEADER-MUST-NOT-ATTACH",
            "SECTION-BANNER-MUST-NOT-ATTACH",
            "TRAILING-MUST-NOT-ATTACH"
          ));
          const rsChk = (
            al_truthy(xarHasAll(
              rsOut,
              "/// Core math module.\npub mod doc {",
              "        /// Tagged value ADT.\n",
              "        /// Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n        ///\n        ///   - preserves extra leading space\n        pub fn add_safe",
              "/// Private helper after elided inline import.\n// local\nfn helper_double",
              "/// Macro docblock.\n"
            ))
              ? (
                al_truthy(xarHasAll(rsAnn, "// Alien: ", "/// Private helper after elided inline import."))
                  ? xarStMHasNone(rsOut, "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========")
                  : null
              )
              : null
          );
          const goChk = xarStMChk(goOut, _has(
            "// Core math module.\n// module doc.math",
            "// Pipe-escaped function docblock.\nfunc pipeFn",
            "// Private helper after elided inline import.\n// local\nfunc helperDouble"
          ), _no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH"));
          const erlChk = xarStMChk(erlOut, _has(
            "%% Core math module.\n% module doc.math",
            "%% Pipe-escaped function docblock.\n% -spec pipe_fn(",
            "%% Private helper after elided inline import.\n% local\n"
          ), _no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH"));
          const ok = (
            al_truthy(pyOk)
              ? (
                al_truthy(jsOk)
                  ? (
                    al_truthy(pyaOk)
                      ? (
                        al_truthy(jsaOk)
                          ? (
                            al_truthy(pyChk)
                              ? (
                                al_truthy(jsChk)
                                  ? (al_truthy(tsChk) ? (al_truthy(rsChk) ? (al_truthy(goChk) ? erlChk : null) : null) : null)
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
          return xarStReport("docblocks", ok, (
            al_truthy(ok)
              ? "docblocks preserved in py/js/ts/rust/go/erl (nested module indent, */ escape, |pipe-fn|, --annotate, banners/dividers/trailing skipped)"
              : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr), "pya_ok"(pyaOk, pyaErr), "jsa_ok"(jsaOk, jsaErr)) + xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk), "go_chk"(goChk), "erl_chk"(erlChk)) + " py_err=" + pyErr + " js_err=" + jsErr)
          ));
        })()
      )
    ))
  );
}

/** Write one rendered Go test program to a temporary `.go` file, syntax-check it via `gofmt`, and unlink it. */
/** @caps (!io !fs !exec) */
export function xarStGoCheckOne(td: unknown, stem: unknown, srcGo: unknown): unknown {
  return xarStMWithVal(td, (ok(err, (stem + ".go"), srcGo, "go"))(), [ok, err]);
}

/** Self-test verifying the Go renderer across `go`/`golang` aliases, ADTs, generics, injective mangling, docblocks, actors, contracts, and `gofmt`. */
/** @caps (!io !fs !exec) */
export function xarStGo(td: unknown): unknown {
  const normOk = (
    al_equal(xarNormLang("go"), "go") &&
    (al_equal(xarNormLang("golang"), "go") && al_equal(xarNormLang("GoLang"), "go"))
  );
  const richSrc = (";;; ============================================================================\n" + ";;; Section 1: Should NOT attach as docblock\n" + ";;; ============================================================================\n" + "(def no-banner-doc ((x i64)) -> i64 x)\n\n" + ";; Detached comment before blank line.\n\n" + "(def detached-doc ((x i64)) -> i64 x)\n\n" + ";; Core ADT module.\n" + "(module adt.core\n" + "  ;; Generic option sum type.\n" + "  (data (Option a) (None) (Some (val a)))\n" + "  (data (Result ok err) (Ok (val ok)) (Err (msg err)))\n" + "  ;; Boxed value struct.\n" + "  (struct (Box a) (val a))\n" + "  ;; Unwraps positive option values.\n" + "  ;; Falls back when None or non-positive.\n" + "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n" + "    (decreases fb)\n" + "    (match opt\n" + "      (None fb)\n" + "      ((Some v) :when (> v 0) v)\n" + "      ((Some _) fb)))\n" + "  ;; Pure macro inside module.\n" + "  (defmacro when-ok (c &rest body)\n" + "    `(if ,c (progn ,@body) nil)))\n\n" + "(import adt.core :as adt)\n\n" + ";; Injective mangling + Go keywords + literals + actors.\n" + "(def foo-bar ((type i64) (func i64) (range i64) (select i64)) -> i64\n" + "  (+ type func range select))\n" + "(def foo_bar ((chan i64) (defer i64) (go i64) (map map)) -> any !actors\n" + "  (let* ((big 1000000000000000000000000000000)\n" + "         (inf 1e999)\n" + "         (ninf -1e999)\n" + "         (nan (f64/ (f64 0) (f64 0)))\n" + "         (raw \"a\\nb\\t\\\"" + bytesByte(255n) + bytesByte(128n) + "caf" + bytesByte(195n) + bytesByte(169n) + "\")\n" + "         (opt (adt/Some (adt/box-val (adt/make-box 42))))\n" + "         (res (adt/unwrap-pos opt 0))\n" + "         (fut (par-let ((a (force (future 10))) (b 20)) (+ a b)))\n" + "         (rm (recv-match\n" + "               ((or 'ping 'pong) 1)\n" + "               ((:after 100) 0))))\n" + "    (with-arena\n" + "      (catch-return\n" + "        (if (> res 0)\n" + "          (return-val (list big inf ninf nan raw fut rm chan defer go (get map 'k)))\n" + "          (foo-bar 1 2 3 4))))))\n" + "(def punct-arg (|-|) (+ |-| 1))\n");
  const pres1 = xarParseLisp(xarStSyntheticSrc());
  const pres2 = xarParseLisp(richSrc);
  if (((head(pres1) === null) || (head(pres2) === null))) {
    return xarStReport("go-renderer", null, "failed to parse go self-test sources");
  } else {
    const goSyn = xarStMR(tail(pres1), "go", true);
    return xarStMRenderSrc(richSrc, tail(pres2), goRich("go")(goRichAnn("go", true)), (() => {
      const [ok1, err1] = xarStGoCheckOne(td, "go_syn", goSyn);
      const [ok2, err2] = xarStGoCheckOne(td, "go_rich", goRich);
      const [ok3, err3] = xarStGoCheckOne(td, "go_rich_ann", goRichAnn);
      const synChk = xarHasAll(
        goSyn,
        "// [Alien pure view (go)",
        "package alien",
        "// Alien: ",
        "type Pt struct",
        "func makePt(",
        "switch ",
        "alSym(",
        "alWrap("
      );
      const richChk = xarStMChk(goRich, _has(
        "type AdtCore__Option[A any] interface",
        "type AdtCore__None[A any] struct{}",
        "type AdtCore__Some[A any] struct",
        "type AdtCore__Result[Ok any, Err any] interface",
        "\tVal Ok\n",
        "\tMsg Err\n",
        "type AdtCore__Box[A any] struct",
        "func adt_core__whenOk(c any, body ...any)",
        "func fooBar(",
        "func foo_bar(",
        "type_ int64",
        "func_ int64",
        "range_ int64",
        "select_ int64",
        "alBigInt(\"1000000000000000000000000000000\")",
        "alInf(1)",
        "alInf(-1)",
        "\\xff\\x80",
        "alAssert(",
        "// decreases: ",
        "// !caps: !actors",
        "alFuture(",
        "alRecvTimeout(",
        "alCatchReturn(",
        "alQuasiquote(",
        "_, ok := __xar_m.(AdtCore__None[int64])",
        "_, ok := __xar_m.(AdtCore__Some[int64])",
        "if r := recover(); r != nil"
      ), _no("alIsStruct", "func punctArg(_ ", "import \""));
      const docChk = (
        al_truthy(xarStMChk(goRich, _has(
          "// Core ADT module.\n// module adt.core\n",
          "// Generic option sum type.\ntype AdtCore__Option",
          "// Boxed value struct.\ntype AdtCore__Box",
          "// Unwraps positive option values.\n// Falls back when None or non-positive.\nfunc adt_core__unwrapPos",
          "// Pure macro inside module.\n// macro\nfunc adt_core__whenOk",
          "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
        ), _no("Should NOT attach", "Detached comment")))
          ? xarHasAll(
            goRichAnn,
            "// Alien: ",
            "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
          )
          : null
      );
      const ok = (
        al_truthy(normOk)
          ? (
            al_truthy(ok1)
              ? (
                al_truthy(ok2)
                  ? (al_truthy(ok3) ? (al_truthy(synChk) ? (al_truthy(richChk) ? docChk : null) : null) : null)
                  : null
              )
              : null
          )
          : null
      );
      return xarStReport("go-renderer", ok, (
        al_truthy(ok)
          ? ("gofmt=" + xarOkstr(ok1, err1) + "/" + xarOkstr(ok2, err2) + "/" + xarOkstr(ok3, err3) + ", go/golang norm, ADT/generics, injective mangling, docblocks & --annotate ok")
          : ("norm=" + xarStMTf(normOk) + " ok1=" + xarOkstr(ok1, err1) + " ok2=" + xarOkstr(ok2, err2) + " ok3=" + xarOkstr(ok3, err3) + xarStMFlags("syn"(synChk), "rich"(richChk), "doc"(docChk)) + " e1=" + err1 + " e2=" + err2 + " e3=" + err3)
      ));
    })());
  }
}

/** Self-test verifying the Erlang renderer across `-module`/`-export`, records, ADTs, shadowing, actors, injective mangling, docblocks, and `erlc`. */
/** @caps (!io !fs !exec) */
export function xarStErl(td: unknown): unknown {
  const src = (";;; ============================================================================\n" + ";;; Section 1: Erlang self-test\n" + ";;; ============================================================================\n" + "\n" + ";; Detached comment followed by blank line must NOT attach.\n" + "\n" + ";; Option ADT for testing tagged tuples.\n" + "(data (Option a) (None) (Some (val a)))\n" + ";; Point record.\n" + "(defstruct pt x y)\n" + ";; Helper with shadowed let* bindings.\n" + "(def- helper-inc ((x i64))\n" + "  (let* ((x (fx+ x 1))\n" + "         (y (fx* x 2))\n" + "         (x (fx+ y 3)))\n" + "    x))\n" + ";; Actor demo with spawn, send, recv-match, and timeout.\n" + "(def actor-demo ((opt (Option i64))) !actors\n" + "  (let* ((me (self))\n" + "         (_p (spawn helper-inc (list 5)))\n" + "         (_s (send me (Some 42)))\n" + "         (v (match opt\n" + "              (None 0)\n" + "              ((Some n) :when (> n 0) n)\n" + "              ((Some _) 0)))\n" + "         (r (recv-match\n" + "              ((Some m) :when (> m 0) m)\n" + "              ((:after 100) nil))))\n" + "    (if (and r (> v 0))\n" + "      (+ r v 1000000000000000000000000000000)\n" + "      (list (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") #(1 2) (map 'k 1)))))\n" + "(def foo-bar (x) x)\n" + "(def foo_bar (x) (+ x 1))\n" + "(def case (after) (if after 1 2))\n" + "(def guard-truthy (v) (match v (x :when x 1) (x :when (and x (> x 0)) 2) (_ 0)))\n" + "(def under-arg (__) (+ __ 1))\n");
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return xarStReport("erlang-renderer", null, tail(pres));
  } else {
    const forms = tail(pres);
    const [out, df, st, ef, _lines] = xarRenderProgramSrc(src, forms, "erl", null);
    const outAnn = xarStMRs(src, forms, "erl", true);
    const outNodoc = xarStMR(forms, "erl", null);
    const ep = xarPathJoin(td, "alien_mod.erl");
    writeFile(ep, out);
    const [erlcOk, erlcErr] = xarValidateErl(ep, td);
    xarSafeUnlink(ep);
    xarSafeUnlink(xarPathJoin(td, "alien_mod.beam"));
    const okHdr = xarHasAll(
      out,
      "% [Alien pure view (erlang) | 7 fns, 2 structs | 1 effectful]",
      "-module(alien_mod).",
      "-export([actor_demo/1, foo_bar/1, foo_bar_2/1, case_/1, guard_truthy/1, under_arg/1])."
    );
    const okNoPriv = al_bool((!(al_truthy(xarStrContainsP(out, "helper_inc/1")))));
    const okStructs = xarHasAll(
      out,
      "-record(pt, {x, y}).",
      "%% -type option(A) :: {none} | {some, A}.",
      "make_pt(X, Y) -> #pt{x = X, y = Y}."
    );
    const okShadow = xarHasAll(out, "X_1 = al_wrap((X + 1))", "X_2 = al_wrap((Y + 3))");
    const okActors = xarHasAll(
      out,
      "self()",
      "spawn(fun() -> helper_inc(5) end)",
      "(Me ! {some, 42})",
      "receive",
      "{some, M} when (M > 0) -> M",
      "after 100 ->"
    );
    const okExprs = xarStMChk(out, _has(
      "case ",
      "true -> ",
      "false -> ",
      "1000000000000000000000000000000",
      "al_vec([1, 2])",
      "#{k => 1}",
      "al_wrap(",
      "al_truthy(",
      "case_(After) ->",
      "when ((X =/= nil) andalso (X =/= false)) -> 1",
      "when (((X_1 =/= nil) andalso (X_1 =/= false)) andalso (X_1 > 0)) -> 2",
      "under_arg(_V) ->"
    ), _no("when al_truthy(", "when (al_truthy(", "under_arg(_)"));
    const okNoUnusedHelpers = al_bool((!(al_truthy(xarStrContainsP(out, "al_div(")))));
    const okDocs = (
      al_truthy(xarStMChk(out, _has(
        "%% Option ADT for testing tagged tuples.\n%% -type option(A)",
        "%% Point record.\n-record(pt, {x, y}).",
        "%% Helper with shadowed let* bindings.\n% local\n",
        "%% Actor demo with spawn, send, recv-match, and timeout.\n% !caps: !actors"
      ), _no("Detached comment", "Section 1: Erlang self-test")))
        ? (
          al_truthy(xarHasAll(outAnn, "% Alien: (def actor-demo", "%% Actor demo with spawn"))
            ? xarStMChk(outNodoc, _has("-module(alien_mod)."), _no("%% Actor demo with spawn"))
            : null
        )
        : null
    );
    const okCounts = (al_bool((df === 7n)) && (al_bool((st === 2n)) && al_bool((ef === 1n))));
    const ok = (
      al_truthy(erlcOk)
        ? (
          al_truthy(okHdr)
            ? (
              al_truthy(okNoPriv)
                ? (
                  al_truthy(okStructs)
                    ? (
                      al_truthy(okShadow)
                        ? (
                          al_truthy(okActors)
                            ? (
                              al_truthy(okExprs)
                                ? (al_truthy(okNoUnusedHelpers) ? (al_truthy(okDocs) ? okCounts : null) : null)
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
    return xarStReport("erlang-renderer", ok, (
      al_truthy(ok)
        ? ("erlc=" + xarOkstr(erlcOk, erlcErr) + " header/export/records/ADTs/shadowing/actors/mangling/docblocks+annotate ok")
        : ("erlc=" + xarOkstr(erlcOk, erlcErr) + " err=" + xarTrim(erlcErr) + " hdr=" + al_str(okHdr) + " nopriv=" + al_str(okNoPriv) + " structs=" + al_str(okStructs) + " shadow=" + al_str(okShadow) + " actors=" + al_str(okActors) + " exprs=" + al_str(okExprs) + " unused=" + al_str(okNoUnusedHelpers) + " docs=" + al_str(okDocs) + " counts=" + al_str(okCounts))
    ));
  }
}

/** Verify that both AST-level and source-preserving compact renderers keep `map-get-or` un-renamed when `get-or` is shadowed. */
export function xarStCompactShadowKeptP(src: string): boolean {
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return null;
  } else {
    const forms = tail(pres);
    const [cmp, _a, _b, _c, _d] = xarRenderCompact(forms, "", null);
    const cs = xarStMRcmpSrc(src, forms, null);
    return (al_truthy(xarStrContainsP(cmp, "(map-get-or m")) ? xarStrContainsP(cs, "(map-get-or m") : null);
  }
}

/**
 * Self-test verifying parameterized containers (`pvec`/`!vec`/`!map`/`pair`), `@unique` annotations,
 * container/index guards for `map-get-or`/`get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or`/`try-parse-lisp`,
 * compact shadow protection across 7 targets, and the Wave-T15 renderer self-test suite.
 */
/** @caps (!io !fs !exec !try) */
export function xarStContainersAndHelpers(td: unknown): unknown {
  const src = ("(struct Bag (pv (pvec i64)) (uv (!vec str)) (um (!map str i64)) (pr (pair str i64)) (nested (pvec (vec i64))))\n" + "(def lookup ((m (!map str i64)) (v (!vec i64)) (p (pvec i64)) (xs (list i64))) -> (pair str i64)\n" + "  (let* (((u (!vec i64)) v)\n" + "         (a (map-get-or m \"a\" 99))\n" + "         (b (get-or m \"nilk\" 99))\n" + "         (c (map-get-or m \"missing\" 7))\n" + "         (d (vec-get-or u -1 -1))\n" + "         (e (vec-get-or u 9 -5))\n" + "         (f (pvec-get-or p 0 -2))\n" + "         (g (pvec-get-or p -9 -3))\n" + "         (h (list-head-or xs 11))\n" + "         (k (list-head-or nil 13)))\n" + "    (list a b c d e f g h k)))\n" + "(def parse-demo ((s str)) (try-parse-lisp s))\n" + "(def run-demo ()\n" + "  (lookup (map \"a\" 1 \"nilk\" nil) #(10 20) #(30 40) '(5 6)))\n");
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return xarStReport("containers-and-helpers", null, tail(pres));
  } else {
    const forms = tail(pres);
    return xarStMRender(forms, py("py")(js("js"), ts("ts"), rs("rust"), goOut("go"), erlOut("erl")), (() => {
      const [cmp, _a7, _b7, _c7, _d7] = xarRenderCompact(forms, "", null);
      return xarStMWithVal(td, (goFmtOk(goFmtErr, "ct_helpers.go", goOut, "go"))(erlcOk(erlcErr, "alien_mod.erl", erlOut, "erl")), (() => {
        const pyb = xarWhichCached("python3", td);
        const nodeb = xarWhichCached("node", td);
        const pyWant = "1,None,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok";
        const jsWant = "1,null,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok";
        const pyDrv = (py + "\ndef _chk(fn):\n" + "    try:\n" + "        fn()\n" + "        return 'bad'\n" + "    except TypeError:\n" + "        return 'ok'\n" + "print(\",\".join(map(str, run_demo()))" + " + '|' + _chk(lambda: al_vec_get_or([10,20], 5.5, -1))" + " + '|' + _chk(lambda: al_vec_get_or([10,20], True, -1))" + " + '|' + _chk(lambda: al_vec_get_or('hello', 0, -1))" + " + '|' + _chk(lambda: al_map_get_or([0, 20], 0, 99))" + " + '|' + _chk(lambda: al_list_head_or('abc', -1))" + " + '|' + _chk(lambda: al_list_head_or(42, -1)))\n");
        const jsDrv = (js + "\nfunction _chk(fn) { try { fn(); return 'bad'; } catch (e) { return e instanceof TypeError ? 'ok' : 'bad:' + e; } }\n" + "console.log(runDemo().map(String).join(',')" + " + '|' + _chk(() => al_vec_get_or([10n, 20n], 5.5, -1n))" + " + '|' + _chk(() => al_vec_get_or([10n, 20n], true, -1n))" + " + '|' + _chk(() => al_vec_get_or('hello', 0n, -1n))" + " + '|' + _chk(() => al_map_get_or([0n, 20n], 0n, 99n))" + " + '|' + _chk(() => al_list_head_or('abc', -1n))" + " + '|' + _chk(() => al_list_head_or(42n, -1n)));\n");
        const [pyRun, pyDet] = xarExecExpect("python3", pyb, [pyb, "-"], pyDrv, pyWant, "containers-and-helpers python", (td + "/x"));
        const [jsRun, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], jsDrv, jsWant, "containers-and-helpers node", (td + "/x"));
        const pyOk = (
          al_truthy(pyRun)
            ? xarHasAll(
              py,
              "pv: list[int]",
              "uv: list[str]",
              "um: dict[str, int]",
              "pr: tuple[str, int]",
              "u: list[int] = v  # !unique",
              "try_parse_lisp(s)"
            )
            : null
        );
        const jsOk = (al_truthy(jsRun) ? xarStrContainsP(js, "tryParseLisp(s)") : null);
        const tsOk = xarHasAll(
          ts,
          "pv: readonly bigint[]",
          "uv: readonly string[]",
          "um: ReadonlyMap<string, bigint>",
          "pr: [string, bigint]",
          "nested: readonly (readonly bigint[])[]",
          "const u: readonly bigint[] = v; // !unique",
          "al_map_get_or",
          "al_vec_get_or",
          "al_list_head_or"
        );
        const rsOk = xarHasAll(
          rs,
          "pv: Vec<i64>",
          "uv: Vec<String>",
          "um: HashMap<String, i64>",
          "pr: (String, i64)",
          "let u: Vec<i64> = v; // !unique",
          "try_parse_lisp(s)"
        );
        const goOk = (
          al_truthy(goFmtOk)
            ? xarHasAll(
              goOut,
              "Pv []int64",
              "Uv []string",
              "Um map[string]int64",
              "Nested [][]int64",
              "alMapGetOr(",
              "alVecGetOr(",
              "alListHeadOr(",
              "tryParseLisp(s)"
            )
            : null
        );
        const erlOk = (
          al_truthy(erlcOk)
            ? xarHasAll(
              erlOut,
              "list(integer())",
              "#{string() => integer()}",
              "al_map_get_or(",
              "al_vec_get_or(",
              "al_list_head_or(",
              "al_try_parse_lisp(S)"
            )
            : null
        );
        const cmpRe = xarParseLisp(cmp);
        const shOk = (
          al_truthy(xarStCompactShadowKeptP("(defmacro get-or (m k d) 0)\n(def f (m) (map-get-or m \"a\" 1))\n"))
            ? (
              al_truthy(xarStCompactShadowKeptP("(data D (get-or (x i64)))\n(def f (m) (map-get-or m \"a\" 1))\n"))
                ? (
                  al_truthy(xarStCompactShadowKeptP("(struct get (or i64))\n(def f (m) (map-get-or m \"a\" 1))\n"))
                    ? xarStCompactShadowKeptP("(import ext :only (get-or))\n(def f (m) (map-get-or m \"a\" 1))\n")
                    : null
                )
                : null
            )
            : null
        );
        const cmpOk = (
          (!(head(cmpRe) === null))
            ? (
              al_truthy(xarHasAll(
                cmp,
                "(pvec i64)",
                "(!vec i64)",
                "(!map str i64)",
                "(get-or m",
                "(vec-get-or u",
                "(pvec-get-or p",
                "(list-head-or xs",
                "(try-parse-lisp s)"
              ))
                ? shOk
                : null
            )
            : null
        );
        const ok = (
          al_truthy(pyOk)
            ? (
              al_truthy(jsOk)
                ? (
                  al_truthy(tsOk)
                    ? (al_truthy(rsOk) ? (al_truthy(goOk) ? (al_truthy(erlOk) ? cmpOk : null) : null) : null)
                    : null
                )
                : null
            )
            : null
        );
        const okOrig = xarStReport("containers-and-helpers", ok, (
          al_truthy(ok)
            ? ("pvec/!vec/!map types, @unique comments, py/js/go/erl container+index guards, gofmt+erlc, compact shadow guards ok" + xarLiveSkipNote(pyDet, jsDet))
            : ("py=" + al_str(pyOk) + ":" + pyDet + " js=" + al_str(jsOk) + ":" + jsDet + " ts=" + al_str(tsOk) + " rs=" + al_str(rsOk) + " go=" + al_str(goOk) + ":" + goFmtErr + " erl=" + al_str(erlOk) + ":" + erlcErr + " cmp=" + al_str(cmpOk) + " sh=" + al_str(shOk))
        ));
        const okT15 = xarT15TestRun(td);
        const okT18b = xarT18bTestRun(td);
        const okT21a = xarT21aTestRun(td);
        return (al_truthy(okOrig) ? (al_truthy(okT15) ? (al_truthy(okT18b) ? okT21a : null) : null) : null);
      })());
    })());
  }
}

/** R4-10: match or-patterns with bindings (py/js/ts/rust + expr + guarded), nested cons-patterns, Rust non-ADT fallback. */
/** @caps (!io !fs !exec) */
export function xarStR410Match(td: unknown): unknown {
  const src = ("(data E (A (x i64) (y i64)) (B (y i64) (x i64)))\n" + "(def f ((e E)) -> i64 (match e ((or (A x y) (B y x)) (- x y))))\n" + "(def fg ((e E)) -> i64 (match e ((or (A x y) (B y x)) :when (> x y) (- x y)) (_ 0)))\n" + "(def fexpr ((e E)) -> i64 (+ 1 (match e ((or (A x y) (B y x)) (- x y)))))\n" + "(def g (xs) (match xs ((cons a (cons b rest)) (list a b rest)) ((cons a nil) (list a)) (nil 'empty) (_ 'other)))\n" + "(def g2 (xs) (match xs ((cons a (list b c)) (list a b c)) (_ 'nope)))\n");
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return xarStReport("r4-10-match-or-cons-rust", null, tail(pres));
  } else {
    const forms = tail(pres);
    return xarStMRender(forms, py("py")(js("js"), ts("ts"), rs("rust")), xarWithPyJsCheck(
      td,
      "r410",
      py,
      js,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      (() => {
        const pyb = xarWhichCached("python3", td);
        const nodeb = xarWhichCached("node", td);
        const pyWant = "7 7 7 0 8 8 [1, 2, [3, 4]] [9] empty other [10, 20, 30] nope";
        const jsWant = "7,7,7,0,8,8";
        const [pyRun, pyDet] = xarExecExpect("python3", pyb, [pyb, "-"], (py + "\nprint(f(A(10, 3)), f(B(3, 10)), fg(A(10, 3)), fg(B(10, 3)), " + "fexpr(A(10, 3)), fexpr(B(3, 10)), " + "g([1, 2, 3, 4]), g([9]), g(None), g(42), g2([10, 20, 30]), g2([10]))\n"), pyWant, "r4-10 python execution", (td + "/x"));
        const [jsRun, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log([f(A(10n, 3n)), f(B(3n, 10n)), fg(A(10n, 3n)), fg(B(10n, 3n)), " + "fexpr(A(10n, 3n)), fexpr(B(3n, 10n))].map(String).join(\",\"));\n"), jsWant, "r4-10 node execution", (td + "/x"));
        const rsOk = xarStMChk(rs, _has("E::A(x, y) | E::B(y, x) =>", "is_pair(__xar_m)", ".is_none()"), _no("y_2", "x_2", "===", "null"));
        const tsOk = xarHasAll(ts, "const x = __xar_m.x;", "const y = __xar_m.y;");
        const pyTxt = xarStMChk(py, _has("case A(x, y) | B(y, x):", "case [a, b, *rest]:"), _no("*["));
        const ok = (
          al_truthy(pyOk)
            ? (
              al_truthy(jsOk)
                ? (
                  al_truthy(pyRun)
                    ? (al_truthy(jsRun) ? (al_truthy(rsOk) ? (al_truthy(tsOk) ? pyTxt : null) : null) : null)
                    : null
                )
                : null
            )
            : null
        );
        return xarStReport("r4-10-match-or-cons-rust", ok, (
          al_truthy(ok)
            ? ("or-pattern bindings (py/js/ts/rust + guarded + expr), flattened cons patterns, Rust non-ADT fallback ok" + xarLiveSkipNote(pyDet, jsDet))
            : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + " py_run=" + pyDet + " js_run=" + jsDet + xarStMFlags("rs"(rsOk), "ts"(tsOk), "py_txt"(pyTxt)))
        ));
      })()
    ));
  }
}

/** Tests whether rendering a parsed program in `lang` fails closed (raises) instead of producing output. */
/** @caps !try */
export function xarStRenderRaisesP(forms: unknown, lang: unknown): unknown {
  const r = xaTry(
    (() => {
      const out = xarStMR(forms, lang, null);
      return out;
    })
  );
  return al_bool((!(al_eq(al_at(r, 0n), sym("ok")))));
}

/** Tests whether rendering fails closed for every language in a list. */
/** @caps !try */
export function xarStRenderRaisesAllP(forms: unknown, langs: unknown): unknown {
  if ((langs === null)) {
    return true;
  } else if (al_truthy(xarStRenderRaisesP(forms, head(langs)))) {
    return xarStRenderRaisesAllP(forms, tail(langs));
  } else {
    return null;
  }
}

/**
 * Neon-audit #5: nested `else` binds and a top-level `else` head stays the catch-all (live py/node values match the
 * compiler); asymmetric or-patterns and binding ors a target cannot express faithfully fail closed.
 */
/** @caps (!io !fs !exec !try) */
export function xarStElseOrPatterns(td: unknown): unknown {
  const src = ("(data Wrapper (WrapElse (item any)))\n" + "(data Pair2 (P2 (a any) (b any)))\n" + "(def f ()\n" + "  (let ((else 1))\n" + "    (list (match (WrapElse 99) ((WrapElse else) else))\n" + "          (match (P2 3 4) ((P2 _ else) else))\n" + "          (match 7 (else else))\n" + "          (match (P2 5 6) ((or (P2 else 0) (P2 else 6)) else) (_ 0))\n" + "          (match (WrapElse 8) ((WrapElse else) :when (> else 5) else) (_ 0)))))\n" + "(def g (a b) (match (P2 a b) ((or (P2 x _) (P2 _ x)) :when (>= x 1) x) (_ 0)))\n");
  const nogoSrc = ("(data Wrapper (WrapElse (item any)))\n" + "(def f () (let ((else 1)) (list (match (WrapElse 99) ((WrapElse else) else)) (match 7 (else else)))))\n");
  const asymSrc = "(data Color Red Blue)\n(def f () (let ((else 1)) (match (Blue) ((or Red else) else))))\n";
  const pres = xarParseLisp(src);
  const gres = xarParseLisp(nogoSrc);
  const ares = xarParseLisp(asymSrc);
  if (((head(pres) === null) || (head(gres) === null) || (head(ares) === null))) {
    return xarStReport("else-or-pattern-semantics", null, "self-test source parse error");
  } else {
    const forms = tail(pres);
    const gforms = tail(gres);
    const aforms = tail(ares);
    return xarStMRender(forms, py("py")(js("js")), xarStMRender(gforms, rs("rust")(er("erl"), go("go")), xarWithPyJsCheck(
      td,
      "elsepat",
      py,
      js,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      (() => {
        const pyb = xarWhichCached("python3", td);
        const nodeb = xarWhichCached("node", td);
        const pyWant = "[99, 4, 1, 5, 8] 0 3 0";
        const jsWant = "99,4,1,5,8 0 3 0";
        const [pyRun, pyDet] = xarExecExpect("python3", pyb, [pyb, "-"], (py + "\nprint(f(), g(0, 5), g(3, 0), g(0, 0))\n"), pyWant, "else-pattern python execution", (td + "/x"));
        const [jsRun, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log([f().map(String).join(\",\"), g(0n, 5n), g(3n, 0n), g(0n, 0n)].map(String).join(\" \"));\n"), jsWant, "else-pattern node execution", (td + "/x"));
        const rsOk = al_bool((!(al_truthy(xarStrContainsP(rs, "WrapElse(_)")))));
        const erOk = al_bool((!(al_truthy(xarStrContainsP(er, "{wrapelse, _} -> Else")))));
        const goOk = xarHasAll(go, "if __xar_v, ok := __xar_m.(", "else__2 := __xar_v.Item", "return else__2");
        const rejAsym = xarStRenderRaisesAllP(aforms, ["py", "js", "ts", "rust", "go", "erl"]);
        const rejGuard = xarStRenderRaisesAllP(forms, ["rust", "erl"]);
        const ok = (
          al_truthy(pyOk)
            ? (
              al_truthy(jsOk)
                ? (
                  al_truthy(pyRun)
                    ? (
                      al_truthy(jsRun)
                        ? (
                          al_truthy(rsOk)
                            ? (al_truthy(erOk) ? (al_truthy(goOk) ? (al_truthy(rejAsym) ? rejGuard : null) : null) : null)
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
        return xarStReport("else-or-pattern-semantics", ok, (
          al_truthy(ok)
            ? ("nested else binds and top-level else stays the catch-all (py/js live, rust/erl/go text); asymmetric or and unfaithful guarded rust/erl binding ors fail closed" + xarLiveSkipNote(pyDet, jsDet))
            : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + " py_run=" + pyDet + " js_run=" + jsDet + xarStMFlags("rs"(rsOk), "erl"(erOk), "go"(goOk), "rej_asym"(rejAsym), "rej_guard"(rejGuard)))
        ));
      })()
    )));
  }
}

/** R4-11: live py + node execution parity for nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63. */
/** @caps (!io !fs !exec) */
export function xarStR411Sem(td: unknown): unknown {
  const src = ("(def f ()\n" + "  (list (eq t 1) (equal 1 1.0)\n" + "        (null (= 1 2)) (eq (= 1 2) nil) (eq (= 1 2) 0)\n" + "        (/ 5.0 2.0) (/ -5.0 2.0) (/ -7 2)\n" + "        (fxshl 1 64) (fxshl 1 -1) (fxshr -8 64) (fxshr 8 -1)\n" + "        (+ (+) 1) (* (*) 5)\n" + "        (not t) (not nil)\n" + "        (int \"12abc\") (int \"abc\") (int -3.7)\n" + "        (equal (list 1 2) (list 1.0 2.0)) (equal (list (= 1 2)) (list nil))\n" + "        (case (= 1 2) ((nil) 1) (0 3) (else 9))\n" + "        (case (= 1 1) (1 10) (else 20))\n" + "        (case 1.0 (1 10) (else 30))))\n" + "(def cstmt (x) (case x ((nil) 1) (0 3) (1 10) (else 9)))\n");
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return xarStReport("r4-11-sem-parity", null, tail(pres));
  } else {
    const forms = tail(pres);
    return xarStMRender(forms, py("py")(js("js"), ts("ts")), xarWithPyJsCheck(
      td,
      "r411",
      py,
      js,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      (() => {
        const pyb = xarWhichCached("python3", td);
        const nodeb = xarWhichCached("node", td);
        const pyWant = "[None, None, True, True, None, 2.5, -2.5, -4, 1, 0, -8, 0, 1, 5, None, True, 12, 0, -3, None, True, 1, 20, 30] [1, 3, 9, 9]";
        const jsWant = "null,null,true,true,null,2.5,-2.5,-4,1,0,-8,0,1,5,null,true,12,0,-3,null,true,1,20,30 1,3,9,9";
        const [pyRun, pyDet] = xarExecExpect("python3", pyb, [pyb, "-"], (py + "\nprint(f(), [cstmt(None), cstmt(0), cstmt(True), cstmt(1.0)])\n"), pyWant, "r4-11 python execution", (td + "/x"));
        const [jsRun, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(f().map(String).join(\",\"), [cstmt(null), cstmt(0n), cstmt(true), cstmt(1.0)].map(String).join(\",\"));\n"), jsWant, "r4-11 node execution", (td + "/x"));
        const tsOk = xarHasAll(ts, "0n", "1n", "al_bool", "al_eq", "al_equal", "& 63n");
        const ok = (
          al_truthy(pyOk)
            ? (al_truthy(jsOk) ? (al_truthy(pyRun) ? (al_truthy(jsRun) ? tsOk : null) : null) : null)
            : null
        );
        return xarStReport("r4-11-sem-parity", ok, (
          al_truthy(ok)
            ? ("py/js/ts nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63 match Alien" + xarLiveSkipNote(pyDet, jsDet))
            : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + " py=" + pyDet + " js=" + jsDet + " ts=" + xarStMTf(tsOk))
        ));
      })()
    ));
  }
}

/**
 * Rev-FixR5R4Tools H5, M1, M3, M4, L1, L2: live Python + Node parity for numeric match patterns,
 * dict-key al_equal, shadowed-builtin expr-mode :when guards, IEEE 754 f64 div-by-zero, *rest -> None, and strict `=`.
 */
/** @caps (!io !fs !exec) */
export function xarStRevParity(td: unknown): unknown {
  const src = ("(data E (A (x any) (y any)) (B (y any) (x any)))\n" + "(def mnum (x) (match x (1 'one) (0 'zero) (1.0 'fone) ('1 'qone) (_ 'other)))\n" + "(def mcons (xs)\n" + "  (match xs\n" + "    ((cons a (cons b rest)) :when (null rest) (list 'two a b))\n" + "    ((cons a (cons b rest)) (list a b rest))\n" + "    (nil 'empty)\n" + "    (_ 'other)))\n" + "(def mcons-tail (xs) (match xs ((cons a rest) (list a (null rest) rest)) (_ 'other)))\n" + "(def mguard-shadow (e)\n" + "  (+ 10 (match e\n" + "          ((or (A not _) (B _ not)) :when (not 1) 5)\n" + "          (_ 0))))\n" + "(def sem-extra ()\n" + "  (list\n" + "    (mnum t) (mnum 1.0) (mnum 1) (mnum nil) (mnum 0)\n" + "    (equal (map 1 10) (map t 10))\n" + "    (equal (map 1 10) (map 1.0 10))\n" + "    (equal (map 1 10) (map 1 10))\n" + "    (mguard-shadow (A (lambda (z) 0) 99))\n" + "    (mguard-shadow (B 99 (lambda (z) 0)))\n" + "    (mguard-shadow (A (lambda (z) nil) 99))\n" + "    (= 1 1.0) (= t 1) (= 1 1) (= 1.5 1.5)\n" + "    (if (= 1 1.0) 1 0) (if (= t 1) 1 0)\n" + "    (/ 1.0 0.0) (/ -1.0 0.0) (/ 1.0 -0.0) (/ -1.0 -0.0) (f64= (/ 0.0 0.0) (/ 0.0 0.0))))\n");
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return xarStReport("rev-h5-m1-m3-m4-l1-l2", null, tail(pres));
  } else {
    const forms = tail(pres);
    return xarStMRender(forms, py("py")(js("js")), xarWithPyJsCheck(
      td,
      "revp",
      py,
      js,
      pyOk,
      pyErr,
      jsOk,
      jsErr,
      (() => {
        const pyb = xarWhichCached("python3", td);
        const nodeb = xarWhichCached("node", td);
        const pyWant = "[other, fone, one, other, zero, None, None, True, 15, 15, 10, None, None, True, True, 0, 0, inf, -inf, -inf, inf, None] [two, 1, 2] [1, 2, [3]] [9, True, None]";
        const jsWant = "Symbol(other),Symbol(fone),Symbol(one),Symbol(other),Symbol(zero),null,null,true,15,15,10,null,null,true,true,0,0,Infinity,-Infinity,-Infinity,Infinity,null";
        const [pyRun, pyDet] = xarExecExpect("python3", pyb, [pyb, "-"], (py + "\nprint(sem_extra(), mcons([1, 2]), mcons([1, 2, 3]), mcons_tail([9]))\n"), pyWant, "rev-parity python execution", (td + "/x"));
        const [jsRun, jsDet] = xarExecExpect("node", nodeb, [nodeb, "-"], (js + "\nconsole.log(semExtra().map(String).join(\",\"));\n"), jsWant, "rev-parity node execution", (td + "/x"));
        const pyTxt = xarStMChk(py, _has("al_num_eq(", "rest = rest or None"), _no("case 1:"));
        const ok = (
          al_truthy(pyOk)
            ? (al_truthy(jsOk) ? (al_truthy(pyRun) ? (al_truthy(jsRun) ? pyTxt : null) : null) : null)
            : null
        );
        return xarStReport("rev-h5-m1-m3-m4-l1-l2", ok, (
          al_truthy(ok)
            ? ("H5 numeric match, M1 dict-key al_equal, M3 shadowed expr guard, M4 IEEE f64/0, L1 *rest->None, L2 strict = ok" + xarLiveSkipNote(pyDet, jsDet))
            : (xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)) + " py=" + pyDet + " js=" + jsDet + " txt=" + xarStMTf(pyTxt))
        ));
      })()
    ));
  }
}

/** Sol-5: compact mode must track quasiquote/unquote nesting depth and decode pipe-escaped binders like |cat|. */
/** @caps !io */
export function xarStSol5Compact(): unknown {
  const src = ("(def q () `(defun foo () (string-append \"a\" \"b\")))\n" + "(def q2 (x) `(defun foo () ,(string-append x \"b\") `(inner ,(string-append \"c\" \"d\") ,,(string-append x \"e\"))))\n" + "(def q3 () (quasiquote (defun bar () (string-append \"x\" \"y\"))))\n" + "(def s (|cat|) (string-append \"a\" \"b\"))\n" + "(def s2 () (let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n" + "(def s3 () (let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n" + "(def ok-act () (string-append \"a\" \"b\"))\n");
  return xarWithParsed(
    "sol-5-compact-qq-bar",
    forms,
    src,
    xarStMRenderSrc(src, forms, outSrc(_cmpSrc)(outAst(_cmp)), (() => {
      const srcOk = xarStMChk(outSrc, _has(
        "`(defun foo () (string-append \"a\" \"b\"))",
        ",(cat x \"b\")",
        "`(inner ,(string-append \"c\" \"d\") ,,(cat x \"e\"))",
        "(quasiquote (defun bar () (string-append \"x\" \"y\")))",
        "(def s (|cat|) (string-append \"a\" \"b\"))",
        "(let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
        "(let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
        "(def ok-act () (cat \"a\" \"b\"))"
      ), _no("`(def foo"));
      const astOk = xarStMChk(outAst, _has(
        "(quasiquote (defun foo nil (string-append \"a\" \"b\")))",
        "(unquote (cat x \"b\"))",
        "(unquote (string-append \"c\" \"d\"))",
        "(unquote (cat x \"e\"))",
        "(def s (cat) (string-append \"a\" \"b\"))",
        "(let ((cat (lambda (a b) 77))) (string-append \"a\" \"b\"))",
        "(def ok-act ()\n  (cat \"a\" \"b\"))"
      ), _no("(quasiquote (def foo"));
      const ok = (al_truthy(srcOk) ? astOk : null);
      return xarStReport("sol-5-compact-qq-bar", ok, (
        al_truthy(ok)
          ? "compact source & AST rewriters preserve quasiquote depth and decode |cat|/|\\c\\aT|/|CAT| binders"
          : ("src_ok=" + xarStMTf(srcOk) + " ast_ok=" + xarStMTf(astOk) + "\nSRC:\n" + outSrc + "\nAST:\n" + outAst)
      ));
    })())
  );
}

/**
 * Regression helper for Wave 2 adversarial findings (H1-H3, M4-M8): nested-module Erlang types,
 * colliding type params with Python `compile()`, `_`/arity-mismatch/built-in Erlang types, `!a` unique params, multiline `(fn () R)`, and Rust `Box<dyn Fn>`.
 */
/** @caps (!io !fs !exec) */
export function xarStWave2EdgeChecks(td: unknown): unknown {
  const src = ("(struct (ColBox a-b a_b) (x a-b) (y a_b))\n" + "(type (ColAlias a-b a_b) (pair a-b a_b))\n" + "(def (collide a-b a_b) ((x a-b) (y a_b)) -> (pair a-b a_b) (cons x y))\n" + "(def (take-uniq a) ((x !a)) -> !a x)\n" + "(def higher ((f (fn ((fn (i64) i64)) i64))) -> i64 (f (lambda (n) n)))\n" + "(type LongThunk (fn () (map str (map str (map str (map str (pair i64 str)))))))\n" + "(module Outer (module Inner (type DeepAlias i64)))\n" + "(type (UnderTp _) i64)\n" + "(type (UnderUse _) _)\n" + "(type (ExtraList a b) (list a b))\n" + "(type (ExtraPair a b c) (pair a b c))\n" + "(type (ExtraStruct a b) (struct a b))\n" + "(type (BadHead a) ((i64 a) i64))\n" + "(type (ImpFn a b) (fn (a . b) i64))\n" + "(module ValOnly (export foo) (def foo ((x i64)) -> i64 x))\n" + "(import ValOnly)\n" + "(type foo i64)\n" + "(type bar foo)\n" + "(type node i64)\n" + "(type (list a) a)\n");
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return [null, tail(pres)];
  } else {
    const forms = tail(pres);
    return xarStMRenderSrc(src, forms, py("py")(js("js"), ts("ts"), rs("rust"), goOut(_go), erlOut("erl"), cmpAst(_cmp)), (() => {
      const pyp = xarPathJoin(td, "w2_edge.py");
      const jsp = xarPathJoin(td, "w2_edge.js");
      const gp = xarPathJoin(td, "w2_edge.go");
      const ep = xarPathJoin(td, "alien_mod.erl");
      writeFile(pyp, py);
      writeFile(jsp, js);
      writeFile(gp, goOut);
      writeFile(ep, erlOut);
      const [jsOk, jsErr] = xarValidateJs(jsp);
      const [goOk, goErr] = xarValidateGo(gp);
      const [erlcOk, erlcErr] = xarValidateErl(ep, td);
      const pyb = xarWhichCached("python3", td);
      const pycRes = (
        al_equal(pyb, "")
          ? (() => {
            xarSkip("python3", "wave2-edge python compile", (td + "/x"));
            return [0n, "", "SKIPPED"];
          })()
          : sysExec([pyb, "-c", "import sys; compile(open(sys.argv[1]).read(), sys.argv[1], 'exec')", pyp], "")
      );
      const pyOk = al_bool((head(pycRes) === 0n));
      const pyErr = nth(2n, pycRes);
      xarSafeUnlink(pyp);
      xarSafeUnlink(jsp);
      xarSafeUnlink(gp);
      xarSafeUnlink(ep);
      xarSafeUnlink(xarPathJoin(td, "alien_mod.beam"));
      const h2Ok = (
        al_truthy(xarHasAll(
          py,
          "AB = TypeVar(\"AB\")",
          "AB2 = TypeVar(\"AB2\")",
          "class ColBox(Generic[AB, AB2]):",
          "type ColAlias[AB, AB2] = tuple[AB, AB2]",
          "def collide[AB, AB2](x: AB, y: AB2) -> tuple[AB, AB2]:"
        ))
          ? (
            al_truthy(xarHasAll(
              ts,
              "export type ColAlias<AB, AB2> = [AB, AB2];",
              "export function collide<AB, AB2>(x: AB, y: AB2): [AB, AB2]"
            ))
              ? (
                al_truthy(xarHasAll(
                  rs,
                  "pub type ColAlias<AB, AB2> = (AB, AB2);",
                  "pub fn collide<AB, AB2>(x: AB, y: AB2) -> (AB, AB2)"
                ))
                  ? xarHasAll(
                    goOut,
                    "type ColAlias[AB any, AB2 any] = struct{ Head AB; Tail AB2 }",
                    "func collide[AB any, AB2 any](x AB, y AB2) struct{ Head AB; Tail AB2 }"
                  )
                  : null
              )
              : null
          )
          : null
      );
      const m4Ok = (
        al_truthy(xarStrContainsP(py, "def take_uniq[A](x: A) -> A:"))
          ? (
            al_truthy(xarStrContainsP(js, "@template A @param {A} x @unique x: !a, -> !a @returns {A}"))
              ? (
                al_truthy(xarStrContainsP(ts, "export function takeUniq<A>(x: A): A"))
                  ? (
                    al_truthy(xarStrContainsP(rs, "pub fn take_uniq<A>(x: A) -> A"))
                      ? (
                        al_truthy(xarStrContainsP(goOut, "func takeUniq[A any](x A) A"))
                          ? xarStrContainsP(erlOut, "-spec take_uniq(A) -> A.")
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
      const m6Ok = xarStMChk(cmpAst, _has("(fn ()"), _no("(fn nil"));
      const m8Ok = xarStrContainsP(rs, "pub fn higher(f: impl Fn(Box<dyn Fn(i64) -> i64>) -> i64) -> i64");
      const erlOk = (
        al_truthy(erlcOk)
          ? (
            (!(al_truthy(xarStrContainsP(erlcErr, "local redefinition of built-in type"))))
              ? xarStMChk(erlOut, _has(
                "inner__deepalias/0",
                "-type inner__deepalias() :: integer().",
                "-type undertp(_V) :: integer().",
                "-type underuse(_V) :: _V.",
                "-type extralist(A, _B) :: list(A).",
                "-type extrapair(A, B, _C) :: {A, B}.",
                "-type extrastruct(_A, _B) :: any().",
                "-type badhead(_A) :: any().",
                "-type impfn(_A, _B) :: fun(() -> integer()).",
                "-type foo() :: integer().",
                "-type bar() :: foo().",
                "%% -type node() :: integer().",
                "%% -type list(A) :: A."
              ), _no("valonly__foo()", "node/0", "list/1"))
              : null
          )
          : null
      );
      const ok = (
        al_truthy(pyOk)
          ? (
            al_truthy(jsOk)
              ? (
                al_truthy(goOk)
                  ? (
                    al_truthy(erlOk)
                      ? (al_truthy(h2Ok) ? (al_truthy(m4Ok) ? (al_truthy(m6Ok) ? m8Ok : null) : null) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      return [ok, (
        al_truthy(ok)
          ? ""
          : ("edge[py=" + xarOkstr(pyOk, pyErr) + " js=" + xarOkstr(jsOk, jsErr) + " go=" + xarOkstr(goOk, goErr) + " erlc=" + xarOkstr(erlcOk, erlcErr) + xarStMFlags("h2"(h2Ok), "m4"(m4Ok), "m6"(m6Ok), "m8"(m8Ok), "erl"(erlOk)) + "]")
      )];
    })());
  }
}

