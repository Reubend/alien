// [Alien pure view (js) | 54 fns, 0 structs | 27 effectful]
// effects: sys-exec=14
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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

/** Render Alien source inside `xa-try`, returning `(values ok output-or-error)`. */
// local
/** @param {string} src @param {string} lang @caps !try */
function xarT18StTryRender(src, lang) {
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    return [null, tail(pres)];
  } else {
    const forms = tail(pres);
    const tr = xaTry(
      (() => {
        if (al_equal(lang, "compact-src")) {
          return xarStMRcmpSrc(src, forms, new Map());
        } else if (al_equal(lang, "compact-ast")) {
          return xarStMRcmp(forms, "", new Map());
        } else {
          return xarStMRs(src, forms, lang, null);
        }
      })
    );
    if ((vecp(tr) && al_eq(al_at(tr, 0n), sym("ok")))) {
      return [true, al_str(al_at(tr, 1n))];
    } else {
      return [null, al_str((vecp(tr) ? al_at(tr, 1n) : tr))];
    }
  }
}

/** Confirm rendered output is non-empty and leaks zero internal Wave-T18 or Wave-T15 markers. */
// local
/** @param {string} out @returns {boolean} */
function xarT18StNoMarkersP(out) {
  return (
    (al_len(out) > 0n)
      ? xarStMHasNone(
        out,
        "__xar_t18_kind",
        "__xar_t18_as",
        "__xar_t18_sym_kind",
        "__xar_t18_sym_as",
        "__xar_t18_map_has",
        "__xar_t18_map_get",
        "__xar_t18_map_size",
        "__xar_t18_failure",
        "__xar_t18_nominal",
        "__xar_t18_field",
        "__xar_t18_nonnil",
        "__xar_t18_equal",
        "__xar_t18_exact",
        "__xar_t18_rs_some",
        "__xar_t15_call",
        "__xar_t15_generic"
      )
      : null
  );
}

/** Verify a fail-closed diagnostic uses the exact Section 10.2 unsupported-construct format for `lang`. */
// local
/** @param {string} msg @param {string} lang @returns {boolean} */
function xarT18StUnsupportedP(msg, lang) {
  return (
    al_truthy(xarStrContainsP(msg, "render: "))
      ? xarStrContainsP(msg, (" is not supported in " + lang))
      : null
  );
}

/** Probe whether the resolved `python3` binary is Python 3.12+ (supporting PEP 695 `type X = ...`). */
// local
/** @param {string} pyb @caps !exec @returns {boolean} */
function xarT18StPy312P(pyb) {
  if (al_equal(pyb, "")) {
    return null;
  } else {
    const r = sysExec([pyb, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 12) else 1)"], "");
    return al_bool((head(r) === 0n));
  }
}

/** Rewrite top-level PEP 695 `type Name = ...` lines to `Name = ...` for Python < 3.12 live execution. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {string} */
function xarT18StPyCompatLoop(s, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const nl = stringFind(s, "\n", i);
    const end = ((nl < 0n) ? n : al_wrap((nl + 1n)));
    const ln = al_sub(s, i, end);
    const ln2 = (
      ((al_len(ln) > 5n) &&
        al_truthy(stringEqAt(ln, 0n, "type ")) &&
        (stringFind(ln, " = ", 5n) >= 0n))
        ? al_sub(ln, 5n, al_len(ln))
        : ln
    );
    return xarT18StPyCompatLoop(s, end, n, cons(ln2, acc));
  }
}

/** Adapt rendered Python for live execution on Python < 3.12 while keeping Python 3.12+ input unmodified. */
// local
/** @param {string} py @param {boolean} is312 @returns {string} */
function xarT18StPyCompat(py, is312) {
  if (al_truthy(is312)) {
    return py;
  } else {
    return xarT18StPyCompatLoop(py, 0n, al_len(py), null);
  }
}

/** Prefer `/usr/bin/python3` when executable to avoid wrapper overhead, else fall back to cached `python3`. */
// local
/** @caps (!fs !exec) @returns {string} */
function xarT18StPyBin(td) {
  if (al_truthy(xarExecFileP("/usr/bin/python3"))) {
    return "/usr/bin/python3";
  } else {
    return xarWhichCached("python3", td);
  }
}

/** Syntax-check and execute rendered Python with `tail`, adapting PEP 695 aliases only on Python < 3.12. */
// local
/** @param {string} label @param {string} py @param {string} tail_2 @param {string} want @param {boolean} is312 @caps (!io !fs !exec) @returns {boolean} */
function xarT18StRunPy(td, label, py, tail_2, want, is312) {
  const pyb = xarT18StPyBin(td);
  if (al_equal(pyb, "")) {
    xarSkip("python3", label, (td + "/x"));
    return true;
  } else {
    const code = xarT18StPyCompat(py, is312);
    const r = sysExec([pyb, "-"], (code + "\n" + tail_2 + "\n"));
    const got = xarTrim(head(tail(r)));
    if (((head(r) === 0n) && al_equal(got, want))) {
      return true;
    } else {
      print(("  " + label + " py: rc=" + al_str(head(r)) + " got=" + got + " want=" + want + " err=" + xarTrim(nth(2n, r))));
      return null;
    }
  }
}

/** Compile and execute the typed Swift view, or report the underlying tool is absent. */
// local
/** @param {string} stem @param {string} code @caps (!io !fs !exec) @returns {boolean} */
function xarT18StCheckSwift(td, stem, code) {
  const swb = xarWhichCached("swiftc", td);
  if (al_equal(swb, "")) {
    xarSkip("swiftc", (stem + " swift build+run"), (td + "/x"));
    return true;
  } else {
    const p = xarPathJoin(td, (stem + ".swift"));
    const bin = xarPathJoin(td, stem);
    const tail_2 = ("\nprint([classify(1), classify(2), opt(nil), opt(3), " + "closed([\":a\": 7]), closed([\":a\": 7, \":b\": 8]), closed([\":b\": 8])].map { String($0) }.joined(separator: \"|\"))\n");
    const _w = writeFile(p, (code + tail_2));
    const r = sysExec([swb, p, "-o", bin], "");
    const run = ((head(r) === 0n) ? sysExec([bin], "") : r);
    xarSafeUnlink(p);
    xarSafeUnlink(bin);
    return (al_bool((head(run) === 0n)) && al_equal(xarTrim(head(tail(run))), "7|8|0|3|1|1|0"));
  }
}

/** Compile and execute the typed Kotlin view, checking both the compiler and Java launcher. */
// local
/** @param {string} stem @param {string} code @caps (!io !fs !exec) @returns {boolean} */
function xarT18StCheckKotlin(td, stem, code) {
  const ktb = xarWhichCached("kotlinc", td);
  const java = xarWhichCached("java", td);
  if (al_equal(ktb, "")) {
    xarSkip("kotlinc", (stem + " kotlin build+run"), (td + "/x"));
    return true;
  } else if (al_equal(java, "")) {
    xarSkip("java", (stem + " kotlin build+run"), (td + "/x"));
    return true;
  } else {
    const p = xarPathJoin(td, (stem + ".kt"));
    const jar = xarPathJoin(td, (stem + ".jar"));
    const tail_2 = ("\nfun main() { println(listOf(classify(1L), classify(2L), opt(null), opt(3L), " + "closed(mapOf(\":a\" to 7L)), closed(mapOf(\":a\" to 7L, \":b\" to 8L)), " + "closed(mapOf(\":b\" to 8L))).joinToString(\"|\")) }\n");
    const _w = writeFile(p, (code + tail_2));
    const r = sysExec([ktb, p, "-include-runtime", "-d", jar], "");
    const run = ((head(r) === 0n) ? sysExec([java, "-jar", jar], "") : r);
    xarSafeUnlink(p);
    xarSafeUnlink(jar);
    return (al_bool((head(run) === 0n)) && al_equal(xarTrim(head(tail(run))), "7|8|0|3|1|1|0"));
  }
}

/** Build, vet, and execute a rendered Go view with a `main` driver in an offline temporary Go module. */
// local
/** @param {string} tag @param {string} goSrc @param {string} driverBody @param {string} want @caps (!io !fs !exec) @returns {boolean} */
function xarT18StRunGo(td, tag, goSrc, driverBody, want) {
  const gob = xarWhichCached("go", (td + "/x"));
  if (al_equal(gob, "")) {
    xarSkip("go", (tag + " go build+run"), (td + "/x"));
    return true;
  } else {
    const dir = xarPathJoin(td, (tag + "_go"));
    const _mk = sysMkdir(dir);
    const pkgLine = "package alien\n";
    const pos = stringFind(goSrc, pkgLine, 0n);
    const view = (
      (pos >= 0n)
        ? (al_sub(goSrc, 0n, pos) + "package main\n" + al_sub(goSrc, al_wrap((pos + al_len(pkgLine))), al_len(goSrc)))
        : goSrc
    );
    const drv = ("package main\nimport \"fmt\"\nfunc main() {\n" + driverBody + "\n}\n");
    const _m = writeFile(xarPathJoin(dir, "go.mod"), ("module " + tag + "\n\ngo 1.21\n"));
    const _v = writeFile(xarPathJoin(dir, "view.go"), view);
    const _d = writeFile(xarPathJoin(dir, "driver_main.go"), drv);
    const sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin";
    const r = sysExec(["/bin/sh", "-c", sh, "_", gob, dir], "");
    sysExec(["/bin/rm", "-rf", "--", dir], "");
    if (((head(r) === 0n) && al_equal(xarTrim(head(tail(r))), want))) {
      return true;
    } else {
      print(("  " + tag + " go: rc=" + al_str(head(r)) + " out=" + xarTrim(head(tail(r))) + " err=" + xarTrim(nth(2n, r))));
      return null;
    }
  }
}

/** Compile and execute a rendered Rust program with optional prelude and `main` tail under `rustc`. */
// local
/** @param {string} stem @param {string} hdr @param {string} rs @param {string} tail_2 @param {string} want @caps (!io !fs !exec) @returns {boolean} */
function xarT18StRunRust(td, stem, hdr, rs, tail_2, want) {
  const rc = xarWhichCached("rustc", td);
  if (al_equal(rc, "")) {
    xarSkip("rustc", (stem + " rust run"), (td + "/x"));
    return true;
  } else {
    const src = xarPathJoin(td, (stem + ".rs"));
    const exe = xarPathJoin(td, (stem + "_bin"));
    const full = (((al_len(hdr) > 0n) ? (hdr + "\n") : "") + rs + "\n" + tail_2 + "\n");
    const _w = writeFile(src, full);
    const cr = sysExec([rc, "--edition=2021", "-o", exe, src], "");
    xarSafeUnlink(src);
    if ((!(head(cr) === 0n))) {
      print(("  " + stem + " rustc: " + xarTrim(nth(2n, cr))));
      return null;
    } else {
      const rr = sysExec([exe], "");
      xarSafeUnlink(exe);
      if (((head(rr) === 0n) && al_equal(xarTrim(head(tail(rr))), want))) {
        return true;
      } else {
        print(("  " + stem + " rust run: rc=" + al_str(head(rr)) + " out=" + xarTrim(head(tail(rr))) + " err=" + xarTrim(nth(2n, rr))));
        return null;
      }
    }
  }
}

/** Verbatim Contract Section 7 worked examples fixture (`route`, `describe`, `f`, `g`, `h`). */
// local
/** @returns {string} */
function xarT18StSec7Src() {
  return ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" + "(def route ((q Req)) -> i64\n" + "  (match q\n" + "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" + "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" + "(def describe (v)\n" + "  (match v\n" + "    (nil 0)\n" + "    ((: n i64) n)\n" + "    ((: s str) (len s))\n" + "    ((record (:path p) &open) (len p))))\n" + "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n" + "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" + "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n");
}

/** Reduced Erlang Section 7 fixture omitting only `(: s str)` (which BEAM erases with integer lists). */
// local
/** @returns {string} */
function xarT18StSec7ErlSrc() {
  return ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" + "(def route ((q Req)) -> i64\n" + "  (match q\n" + "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" + "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" + "(def describe (v)\n" + "  (match v\n" + "    (nil 0)\n" + "    ((: n i64) n)\n" + "    ((record (:path p) &open) (len p))))\n" + "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n" + "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" + "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n");
}

/** Python driver exercising all 17 Contract Section 7 assertions including Match failure and BigInt rejection. */
// local
/** @returns {string} */
function xarT18StSec7PyDrv() {
  return ("def _mf(fn):\n" + "    try:\n" + "        fn()\n" + "        return 'noerr'\n" + "    except Exception as e:\n" + "        return 'mf' if 'Match failure' in str(e) else 'other:' + str(e)\n" + "out = [\n" + "    str(route({sym(':method'): 'GET', sym(':path'): '/ab'})),\n" + "    str(route({sym(':method'): 'GET', sym(':path'): '/ab', sym(':timeout'): 7})),\n" + "    str(route({sym(':method'): 'POST', sym(':path'): '/'})),\n" + "    str(describe(None)), str(describe(7)), str(describe('abc')),\n" + "    str(describe({sym(':path'): 'xy', sym(':z'): 1})),\n" + "    _mf(lambda: describe(sym('q'))),\n" + "    _mf(lambda: describe(1152921504606846976 * 4)),\n" + "    str(f({sym(':a'): 1})), str(f({sym(':a'): 1, sym(':b'): 2}) == sym('no')),\n" + "    str(f({sym(':a'): None}) is None), str(f({}) == sym('no')),\n" + "    str(g({sym(':a'): 4, sym(':q'): 0})), str(g({sym(':a'): 's'})),\n" + "    str(h(1, 2)), str(h(None, 2) == sym('none')),\n" + "]\n" + "print('|'.join(out))\n");
}

/** JavaScript/TypeScript driver exercising all 17 Contract Section 7 assertions. */
// local
/** @param {boolean} isTs @returns {string} */
function xarT18StSec7JsDrv(isTs) {
  const ta = (al_truthy(isTs) ? ": () => unknown" : "");
  const tr = (al_truthy(isTs) ? ": string" : "");
  const ea = (al_truthy(isTs) ? ": any" : "");
  const ma = (al_truthy(isTs) ? "<any, any>" : "");
  return ("function _mf(fn" + ta + ")" + tr + " {\n" + "  try { fn(); return 'noerr'; }\n" + "  catch (e" + ea + ") { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; }\n" + "}\n" + "const out = [\n" + "  String(route(new Map" + ma + "([[sym(':method'), 'GET'], [sym(':path'), '/ab']]))),\n" + "  String(route(new Map" + ma + "([[sym(':method'), 'GET'], [sym(':path'), '/ab'], [sym(':timeout'), 7n]]))),\n" + "  String(route(new Map" + ma + "([[sym(':method'), 'POST'], [sym(':path'), '/']]))),\n" + "  String(describe(null)), String(describe(7n)), String(describe('abc')),\n" + "  String(describe(new Map" + ma + "([[sym(':path'), 'xy'], [sym(':z'), 1n]]))),\n" + "  _mf(() => describe(sym('q'))),\n" + "  _mf(() => describe(1152921504606846976n * 4n)),\n" + "  String(f(new Map" + ma + "([[sym(':a'), 1n]]))),\n" + "  String(f(new Map" + ma + "([[sym(':a'), 1n], [sym(':b'), 2n]])) === sym('no')),\n" + "  String(f(new Map" + ma + "([[sym(':a'), null]])) === null),\n" + "  String(f(new Map" + ma + "()) === sym('no')),\n" + "  String(g(new Map" + ma + "([[sym(':a'), 4n], [sym(':q'), 0n]]))),\n" + "  String(g(new Map" + ma + "([[sym(':a'), 's']]))),\n" + "  (h(1n, 2n)" + (al_truthy(isTs) ? " as any" : "") + ").map(String).join(','),\n" + "  String(h(null, 2n) === sym('none')),\n" + "];\n" + "console.log(out.join('|'));\n");
}

/** Erlang eval expression checking all 16 reduced Contract Section 7 assertions. */
// local
/** @returns {string} */
function xarT18StSec7ErlExpr() {
  return ("begin MF = fun(Fn) -> try Fn(), noerr catch error:match_failure -> mf end end, " + "{alien_mod:route(#{':method' => \"GET\", ':path' => \"/ab\"}), " + "alien_mod:route(#{':method' => \"GET\", ':path' => \"/ab\", ':timeout' => 7}), " + "alien_mod:route(#{':method' => \"POST\", ':path' => \"/\"}), " + "alien_mod:describe(nil), alien_mod:describe(7), " + "alien_mod:describe(#{':path' => \"xy\", ':z' => 1}), " + "MF(fun() -> alien_mod:describe(q) end), " + "MF(fun() -> alien_mod:describe(1152921504606846976 * 4) end), " + "alien_mod:f(#{':a' => 1}), alien_mod:f(#{':a' => 1, ':b' => 2}), " + "alien_mod:f(#{':a' => nil}), alien_mod:f(#{}), " + "alien_mod:g(#{':a' => 4, ':q' => 0}), alien_mod:g(#{':a' => \"s\"}), " + "alien_mod:h(1, 2), alien_mod:h(nil, 2)} end");
}

/** Self-test 1: Contract Section 7 worked examples across Py/JS/TS/Erlang plus Erlang fail-closed str check. */
// local
/** @param {boolean} is312 @caps (!io !fs !exec !try) @returns {boolean} */
function xarT18StSec7Dyn(td, is312) {
  const src = xarT18StSec7Src();
  const esrc = xarT18StSec7ErlSrc();
  const py = xarT15TestRender(src, "py");
  const js = xarT15TestRender(src, "js");
  const ts = xarT15TestRender(src, "ts");
  const erl = xarT15TestRender(esrc, "erl");
  const pyWant = "5003|10|4|0|7|3|2|mf|mf|1|True|True|True|8|-1|[1, 3]|True";
  const jsWant = "5003|10|4|0|7|3|2|mf|mf|1|true|true|true|8|-1|1,3|true";
  const erlWant = "{5003,10,4,0,7,2,mf,mf,1,no,nil,no,8,-1,[1,3],none}";
  const nom = (
    al_truthy(xarT18StNoMarkersP(py))
      ? (
        al_truthy(xarT18StNoMarkersP(js))
          ? (al_truthy(xarT18StNoMarkersP(ts)) ? xarT18StNoMarkersP(erl) : null)
          : null
      )
      : null
  );
  const okPy = xarT18StRunPy(td, "t18-sec7-py", py, xarT18StSec7PyDrv(), pyWant, is312);
  const okJs = xarStRunJs(td, "t18-sec7-js", js, xarT18StSec7JsDrv(null), jsWant);
  const okTs = xarStRunTs(td, "t18_sec7_ts", ts, xarT18StSec7JsDrv(true), jsWant);
  const okErl = xarStRunErl(td, "t18-sec7-erl", erl, xarT18StSec7ErlExpr(), erlWant);
  const [efOk, efMsg] = xarT18StTryRender(src, "erl");
  const [tscOk, tscErr] = xarT15TestCheckTsc(td, "t18_sec7", ts);
  const erlFc = (
    (!al_truthy(efOk))
      ? xarStrContainsP(efMsg, "render: type pattern str is not supported in erl")
      : null
  );
  const ok = (
    al_truthy(nom)
      ? (
        al_truthy(okPy)
          ? (
            al_truthy(okJs)
              ? (al_truthy(okTs) ? (al_truthy(tscOk) ? (al_truthy(okErl) ? erlFc : null) : null) : null)
              : null
          )
          : null
      )
      : null
  );
  return xarStReport(
    "t18-sec7-dynamic",
    ok,
    (
      al_truthy(ok)
        ? "Contract sec 7 (route/describe/f/g/h) live parity on py/js/ts/erl + erl fail-closed (: s str) ok"
        : (xarStMFlags("nom"(nom), "py"(okPy), "js"(okJs), "ts"(okTs), "erl"(okErl), "erl-fc"(erlFc)) + " tsc=" + xarOkstr(tscOk, tscErr) + (al_truthy(erlFc) ? "" : (" erl-msg=" + efMsg)))
    )
  );
}

/** Shared edge-case fixture avoiding `(: s str)` and PEP 634 ADT match so it executes on `/usr/bin/python3`, js, ts, and erl. */
// local
/** @returns {string} */
function xarT18StSemSrc() {
  return ("(def phase-order (v)\n" + "  (match v\n" + "    ((record (:a :opt x (error \"d1\")) (:b 1)) x)\n" + "    (_ 42)))\n" + "(def nested-phase (v)\n" + "  (match v\n" + "    ((record (:left (record (:x :opt xv (error \"ld\")))) (:right (record (:ok 1)))) xv)\n" + "    (_ 99)))\n" + "(def dflt-order (v)\n" + "  (match v\n" + "    ((record (:a :opt x (error \"first\")) (:b :opt y (error \"second\"))) (list x y))\n" + "    (_ 'miss)))\n" + "(def dflt-scope (v)\n" + "  (let ((x 100))\n" + "    (match v\n" + "      ((record (:x x) (:y :opt y (+ x 1))) (list x y))\n" + "      (_ 'miss))))\n" + "(def dflt-guard-trap (v)\n" + "  (match v\n" + "    ((record (:a :opt x (error \"boom\"))) :when nil x)\n" + "    (_ 55)))\n" + "(def dflt-once (v bump)\n" + "  (match v\n" + "    ((record (:a :opt x (funcall bump))) :when (> x 0) (+ x x))\n" + "    (_ -1)))\n" + "(def nil-cases (v)\n" + "  (match v\n" + "    ((record (:a nil)) 'req-nil)\n" + "    ((record (:a x)) (list 'req-val x))\n" + "    ((record (:b :opt nil)) 'opt-nil)\n" + "    ((record (:b :opt x)) (list 'opt-val x))\n" + "    (_ 'other)))\n" + "(def dflt-nil (v)\n" + "  (match v\n" + "    ((record (:a :opt x 99)) (if (null x) -1 x))\n" + "    (_ -2)))\n" + "(def strict-bool (v)\n" + "  (match v\n" + "    ((: b bool) (if b 'bt 'bf))\n" + "    ((: n i64) 'int)\n" + "    (_ 'other)))\n" + "(def strict-bool-rec (v)\n" + "  (match v\n" + "    ((: r (record (:b bool))) 'ok)\n" + "    (_ 'bad)))\n" + "(def bool-or-sym (v)\n" + "  (match v\n" + "    ((: x (or bool sym)) 'bs)\n" + "    (_ 'no)))\n" + "(def sym-only (v)\n" + "  (match v\n" + "    ((: s sym) 'sym)\n" + "    (nil 'was-nil)\n" + "    (_ 'other)))\n" + "(def fix61-kind (v)\n" + "  (match v\n" + "    ((: n i64) 'fix61)\n" + "    ((: b int) 'bigint)\n" + "    ((: f f64) 'float)\n" + "    (_ 'other)))\n" + "(def fixnum-test (v) (match v ((: n fixnum) 1) ((: _ int) 2) (_ 0)))\n" + "(def pun-demo (v) (match v ((record (:host) (:port p) &open) (list host p)) (_ 'no)))\n" + "(def when-some-demo (a b) (when-some ((x a) ((y i64) (+ x b))) (+ x y)))\n" + "(def when-match-demo (v) (when-match (record (:k (: n i64)) &open) v (+ n 1)))\n" + "(def if-some-short (a) (if-some ((x a) (y (error \"second-ran\"))) (+ x y) 'short))\n");
}

/**
 * Mixed ADT + nil typed-match fixture, a parameterized `data` included (separated so Python 3.9 runs the core
 * semantics without PEP 634 `match`).
 */
// local
/** @returns {string} */
function xarT18StAdtMixSrc() {
  return ("(data BoxA (Aa (v i64)))\n" + "(data BoxB (Bb (v i64)))\n" + "(def mk-aa ((v i64)) -> BoxA (Aa v))\n" + "(def mk-bb ((v i64)) -> BoxB (Bb v))\n" + "(def adt-mix (x) (match x (nil 0) ((Aa n) n) ((Bb n) (+ n 10))))\n" + "(data (BoxP a) (Pp (v a)) (Pe))\n" + "(def mk-pp ((v i64)) -> (BoxP i64) (Pp v))\n" + "(def adt-mix-p (x) (match x (nil 0) ((Pp n) (+ n 100)) (Pe 1)))\n");
}

/** Python driver for Section 3 verifying phases, nil, strict bool, fix61, puns, binding forms, and mixed ADTs. */
// local
/** @returns {string} */
function xarT18StSemPyDrv() {
  return ("def _err(fn):\n" + "    try: fn(); return 'noerr'\n" + "    except Exception as e: return str(e)\n" + "c = [0]\n" + "def _b(v):\n" + "    def _f(): c[0] += 1; return v\n" + "    return _f\n" + "c[0] = 0; o1 = dflt_once({}, _b(5)); c1 = c[0]\n" + "c[0] = 0; o2 = dflt_once({}, _b(0)); c2 = c[0]\n" + "c[0] = 0; o3 = dflt_once({sym(':a'): 3}, _b(5)); c3 = c[0]\n" + "c[0] = 0; o4 = dflt_once({sym(':a'): 3, sym(':z'): 1}, _b(5)); c4 = c[0]\n" + "MN, MX = -1152921504606846976, 1152921504606846975\n" + "res = [\n" + "    phase_order({sym(':b'): 2}), phase_order({sym(':a'): 10, sym(':b'): 1}),\n" + "    phase_order({sym(':a'): None, sym(':b'): 1}) is None, _err(lambda: phase_order({sym(':b'): 1})),\n" + "    nested_phase({sym(':left'): {}, sym(':right'): {sym(':ok'): 2}}),\n" + "    _err(lambda: dflt_order({})), _err(lambda: dflt_order({sym(':a'): 1})), dflt_order({sym(':a'): 1, sym(':b'): 2}),\n" + "    dflt_scope({sym(':x'): 7}), dflt_scope({sym(':x'): 7, sym(':y'): 20}),\n" + "    _err(lambda: dflt_guard_trap({})), dflt_guard_trap({sym(':a'): 9}),\n" + "    (o1, c1, o2, c2, o3, c3, o4, c4),\n" + "    nil_cases({sym(':a'): None}), nil_cases({sym(':a'): 7}), nil_cases({}),\n" + "    nil_cases({sym(':b'): None}), nil_cases({sym(':b'): 9}), nil_cases({sym(':c'): 1}),\n" + "    (dflt_nil({}), dflt_nil({sym(':a'): None}), dflt_nil({sym(':a'): 5}), dflt_nil({sym(':a'): 5, sym(':b'): 1})),\n" + "    [strict_bool(v) for v in (True, None, 0, 1, sym('yes'), 'true')],\n" + "    [strict_bool_rec(v) for v in ({sym(':b'): True}, {sym(':b'): None}, {sym(':b'): 1}, {sym(':b'): 0}, {sym(':b'): sym('yes')}, {}, {sym(':b'): True, sym(':x'): 1})],\n" + "    [bool_or_sym(v) for v in (True, None, sym('a'), 0, 1, 'a')],\n" + "    [sym_only(v) for v in (sym('a'), sym(':k'), True, None, 1)],\n" + "    [fix61_kind(v) for v in (0, MN, MX, MN - 1, MX + 1, 1152921504606846976 * 4, 1.5, True, None)],\n" + "    [fixnum_test(v) for v in (MN, MX, MN - 1, MX + 1, True)],\n" + "    pun_demo({sym(':host'): 'srv', sym(':port'): 80, sym(':x'): 1}),\n" + "    (when_some_demo(3, 4), when_some_demo(None, 4) is None),\n" + "    (when_match_demo({sym(':k'): 5, sym(':z'): 0}), when_match_demo({sym(':k'): 'no'}) is None),\n" + "    if_some_short(None),\n" + "]\n" + "print('|'.join(str(x) for x in res))\n");
}

/** Expected Python output string for the Section 3 semantics edge battery. */
// local
/** @returns {string} */
function xarT18StSemPyWant() {
  return ("42|10|True|d1|99|first|second|[1, 2]|[7, 101]|[7, 20]|boom|55|" + "(10, 1, -1, 1, 6, 0, -1, 0)|" + "req-nil|[req-val, 7]|opt-nil|opt-nil|[opt-val, 9]|other|" + "(99, -1, 5, -2)|" + "[bt, bf, int, int, other, other]|" + "[ok, ok, bad, bad, bad, bad, bad]|" + "[bs, bs, bs, no, no, no]|" + "[sym, sym, sym, was-nil, other]|" + "[fix61, fix61, fix61, bigint, bigint, bigint, float, other, other]|" + "[1, 1, 2, 2, 0]|" + "['srv', 80]|(10, True)|(6, True)|short");
}

/** JS/TS driver for Section 3 verifying phases, nil, strict bool, fix61, puns, binding forms, and mixed ADTs. */
// local
/** @param {boolean} isTs @returns {string} */
function xarT18StSemJsDrv(isTs) {
  const ta = (al_truthy(isTs) ? ": () => unknown" : "");
  const ea = (al_truthy(isTs) ? ": any" : "");
  const va = (al_truthy(isTs) ? ": any" : "");
  const ma = (al_truthy(isTs) ? "<any, any>" : "");
  return ("const _err = (fn" + ta + ") => { try { fn(); return 'noerr'; } catch (e" + ea + ") { return String(e && e.message || e); } };\n" + "const _s = (x" + va + ")" + (al_truthy(isTs) ? ": string" : "") + " => typeof x === 'symbol' ? (Symbol.keyFor(x) ?? '') : (x === null ? 'nil' : (Array.isArray(x) ? '[' + x.map(_s).join(',') + ']' : String(x)));\n" + "const _m = (ps" + (al_truthy(isTs) ? ": [any, any][]" : "") + ") => new Map" + ma + "(ps);\n" + "let cnt = 0;\n" + "const _b = (v" + (al_truthy(isTs) ? ": bigint" : "") + ") => () => { cnt++; return v; };\n" + "cnt = 0; const o1 = dfltOnce(_m([]), _b(5n)), c1 = cnt;\n" + "cnt = 0; const o2 = dfltOnce(_m([]), _b(0n)), c2 = cnt;\n" + "cnt = 0; const o3 = dfltOnce(_m([[sym(':a'), 3n]]), _b(5n)), c3 = cnt;\n" + "cnt = 0; const o4 = dfltOnce(_m([[sym(':a'), 3n], [sym(':z'), 1n]]), _b(5n)), c4 = cnt;\n" + "const MN = -1152921504606846976n, MX = 1152921504606846975n;\n" + "const out = [\n" + "  _s(phaseOrder(_m([[sym(':b'), 2n]]))), _s(phaseOrder(_m([[sym(':a'), 10n], [sym(':b'), 1n]]))),\n" + "  _s(phaseOrder(_m([[sym(':a'), null], [sym(':b'), 1n]]))), _err(() => phaseOrder(_m([[sym(':b'), 1n]]))),\n" + "  _s(nestedPhase(_m([[sym(':left'), _m([])], [sym(':right'), _m([[sym(':ok'), 2n]])]]))),\n" + "  _err(() => dfltOrder(_m([]))), _err(() => dfltOrder(_m([[sym(':a'), 1n]]))), _s(dfltOrder(_m([[sym(':a'), 1n], [sym(':b'), 2n]]))),\n" + "  _s(dfltScope(_m([[sym(':x'), 7n]]))), _s(dfltScope(_m([[sym(':x'), 7n], [sym(':y'), 20n]]))),\n" + "  _err(() => dfltGuardTrap(_m([]))), _s(dfltGuardTrap(_m([[sym(':a'), 9n]]))),\n" + "  [o1, c1, o2, c2, o3, c3, o4, c4].map(String).join(','),\n" + "  _s(nilCases(_m([[sym(':a'), null]]))), _s(nilCases(_m([[sym(':a'), 7n]]))), _s(nilCases(_m([]))),\n" + "  _s(nilCases(_m([[sym(':b'), null]]))), _s(nilCases(_m([[sym(':b'), 9n]]))), _s(nilCases(_m([[sym(':c'), 1n]]))),\n" + "  [dfltNil(_m([])), dfltNil(_m([[sym(':a'), null]])), dfltNil(_m([[sym(':a'), 5n]])), dfltNil(_m([[sym(':a'), 5n], [sym(':b'), 1n]]))].map(String).join(','),\n" + "  [true, null, 0n, 1n, sym('yes'), 'true'].map((v) => _s(strictBool(v))).join(','),\n" + "  [_m([[sym(':b'), true]]), _m([[sym(':b'), null]]), _m([[sym(':b'), 1n]]), _m([[sym(':b'), 0n]]), _m([[sym(':b'), sym('yes')]]), _m([]), _m([[sym(':b'), true], [sym(':x'), 1n]])].map((v) => _s(strictBoolRec(v))).join(','),\n" + "  [true, null, sym('a'), 0n, 1n, 'a'].map((v) => _s(boolOrSym(v))).join(','),\n" + "  [sym('a'), sym(':k'), true, null, 1n].map((v) => _s(symOnly(v))).join(','),\n" + "  [0n, MN, MX, MN - 1n, MX + 1n, 1152921504606846976n * 4n, 1.5, true, null].map((v) => _s(fix61Kind(v))).join(','),\n" + "  [MN, MX, MN - 1n, MX + 1n, true].map((v) => String(fixnumTest(v))).join(','),\n" + "  _s(punDemo(_m([[sym(':host'), 'srv'], [sym(':port'), 80n], [sym(':x'), 1n]]))),\n" + "  _s(whenSomeDemo(3n, 4n)) + ',' + _s(whenSomeDemo(null, 4n)),\n" + "  _s(whenMatchDemo(_m([[sym(':k'), 5n], [sym(':z'), 0n]]))) + ',' + _s(whenMatchDemo(_m([[sym(':k'), 'no']]))),\n" + "  _s(ifSomeShort(null)),\n" + "];\n" + "console.log(out.join('|'));\n");
}

/** Expected JS/TS output string for the Section 3 semantics edge battery. */
// local
/** @returns {string} */
function xarT18StSemJsWant() {
  return ("42|10|nil|d1|99|first|second|[1,2]|[7,101]|[7,20]|boom|55|" + "10,1,-1,1,6,0,-1,0|" + "req-nil|[req-val,7]|opt-nil|opt-nil|[opt-val,9]|other|" + "99,-1,5,-2|" + "bt,bf,int,int,other,other|" + "ok,ok,bad,bad,bad,bad,bad|" + "bs,bs,bs,no,no,no|" + "sym,sym,sym,was-nil,other|" + "fix61,fix61,fix61,bigint,bigint,bigint,float,other,other|" + "1,1,2,2,0|" + "[srv,80]|10,nil|6,nil|short");
}

/** Erlang eval expression for Section 3 comparing the full result tuple directly to avoid ~p line wrapping. */
// local
/** @returns {string} */
function xarT18StSemErlExpr() {
  return ("begin Err = fun(Fn) -> try Fn(), noerr catch error:R -> R end end, " + "MkB = fun(V) -> fun() -> put(c, get(c) + 1), V end end, " + "put(c, 0), O1 = alien_mod:dflt_once(#{}, MkB(5)), C1 = get(c), " + "put(c, 0), O2 = alien_mod:dflt_once(#{}, MkB(0)), C2 = get(c), " + "put(c, 0), O3 = alien_mod:dflt_once(#{':a' => 3}, MkB(5)), C3 = get(c), " + "put(c, 0), O4 = alien_mod:dflt_once(#{':a' => 3, ':z' => 1}, MkB(5)), C4 = get(c), " + "MN = -1152921504606846976, MX = 1152921504606846975, " + "Got = {alien_mod:phase_order(#{':b' => 2}), alien_mod:phase_order(#{':a' => 10, ':b' => 1}), " + "alien_mod:phase_order(#{':a' => nil, ':b' => 1}), Err(fun() -> alien_mod:phase_order(#{':b' => 1}) end), " + "alien_mod:nested_phase(#{':left' => #{}, ':right' => #{':ok' => 2}}), " + "Err(fun() -> alien_mod:dflt_order(#{}) end), Err(fun() -> alien_mod:dflt_order(#{':a' => 1}) end), " + "alien_mod:dflt_order(#{':a' => 1, ':b' => 2}), " + "alien_mod:dflt_scope(#{':x' => 7}), alien_mod:dflt_scope(#{':x' => 7, ':y' => 20}), " + "Err(fun() -> alien_mod:dflt_guard_trap(#{}) end), alien_mod:dflt_guard_trap(#{':a' => 9}), " + "{O1, C1, O2, C2, O3, C3, O4, C4}, " + "alien_mod:nil_cases(#{':a' => nil}), alien_mod:nil_cases(#{':a' => 7}), alien_mod:nil_cases(#{}), " + "alien_mod:nil_cases(#{':b' => nil}), alien_mod:nil_cases(#{':b' => 9}), alien_mod:nil_cases(#{':c' => 1}), " + "{alien_mod:dflt_nil(#{}), alien_mod:dflt_nil(#{':a' => nil}), alien_mod:dflt_nil(#{':a' => 5}), alien_mod:dflt_nil(#{':a' => 5, ':b' => 1})}, " + "[alien_mod:strict_bool(V) || V <- [true, nil, 0, 1, yes, \"true\"]], " + "[alien_mod:strict_bool_rec(V) || V <- [#{':b' => true}, #{':b' => nil}, #{':b' => 1}, #{':b' => 0}, #{':b' => yes}, #{}, #{':b' => true, ':x' => 1}]], " + "[alien_mod:bool_or_sym(V) || V <- [true, nil, a, 0, 1, \"a\"]], " + "[alien_mod:sym_only(V) || V <- [a, ':k', true, nil, 1]], " + "[alien_mod:fix61_kind(V) || V <- [0, MN, MX, MN - 1, MX + 1, 1152921504606846976 * 4, 1.5, true, nil]], " + "[alien_mod:fixnum_test(V) || V <- [MN, MX, MN - 1, MX + 1, true]], " + "alien_mod:pun_demo(#{':host' => \"srv\", ':port' => 80, ':x' => 1}), " + "{alien_mod:when_some_demo(3, 4), alien_mod:when_some_demo(nil, 4)}, " + "{alien_mod:when_match_demo(#{':k' => 5, ':z' => 0}), alien_mod:when_match_demo(#{':k' => \"no\"})}, " + "alien_mod:if_some_short(nil)}, " + "Want = {42,10,nil,\"d1\",99,\"first\",\"second\",[1,2],[7,101],[7,20],\"boom\",55," + "{10,1,-1,1,6,0,-1,0},'req-nil',['req-val',7],'opt-nil','opt-nil',['opt-val',9],other," + "{99,-1,5,-2},[bt,bf,int,int,other,other],[ok,ok,bad,bad,bad,bad,bad],[bs,bs,bs,no,no,no]," + "[sym,sym,sym,'was-nil',other],[fix61,fix61,fix61,bigint,bigint,bigint,float,other,other]," + "[1,1,2,2,0],[\"srv\",80],{10,nil},{6,nil},short}, " + "case Got =:= Want of true -> ok; false -> Got end end");
}

/** Execute the mixed ADT + nil typed-match fixture across py (>=3.10 for PEP 634), js, ts, and erl. */
// local
/** @caps (!io !fs !exec) @returns {boolean} */
function xarT18StAdtMixDyn(td) {
  const src = xarT18StAdtMixSrc();
  const py = xarT15TestRender(src, "py");
  const js = xarT15TestRender(src, "js");
  const ts = xarT15TestRender(src, "ts");
  const erl = xarT15TestRender(src, "erl");
  const pyDrv = ("def _mf(fn):\n" + "    try: fn(); return 'noerr'\n" + "    except Exception as e: return 'mf' if 'Match failure' in str(e) else str(e)\n" + "print(f'{adt_mix(None)}|{adt_mix(mk_aa(5))}|{adt_mix(mk_bb(7))}|{_mf(lambda: adt_mix(99))}|'" + "f'{adt_mix_p(None)}|{adt_mix_p(mk_pp(5))}|{_mf(lambda: adt_mix_p(99))}')\n");
  const jsDrv = ("function _mf(fn) { try { fn(); return 'noerr'; } catch (e) { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; } }\n" + "console.log([adtMix(null), adtMix(mkAa(5n)), adtMix(mkBb(7n)), _mf(() => adtMix(99n))," + " adtMixP(null), adtMixP(mkPp(5n)), _mf(() => adtMixP(99n))].map(String).join('|'));\n");
  const tsDrv = ("function _mf(fn: () => unknown): string { try { fn(); return 'noerr'; } catch (e: any) { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; } }\n" + "console.log([adtMix(null), adtMix(mkAa(5n)), adtMix(mkBb(7n)), _mf(() => adtMix(99n))," + " adtMixP(null), adtMixP(mkPp(5n)), _mf(() => adtMixP(99n))].map(String).join('|'));\n");
  const erlExpr = ("begin MF = fun(Fn) -> try Fn(), noerr catch error:match_failure -> mf end end, {alien_mod:adt_mix(nil), alien_mod:adt_mix(alien_mod:mk_aa(5)), alien_mod:adt_mix(alien_mod:mk_bb(7)), MF(fun() -> alien_mod:adt_mix(99) end), " + "alien_mod:adt_mix_p(nil), alien_mod:adt_mix_p(alien_mod:mk_pp(5)), MF(fun() -> alien_mod:adt_mix_p(99) end)} end");
  return (
    al_truthy(xarT18StNoMarkersP(py))
      ? (
        al_truthy(xarT18StNoMarkersP(js))
          ? (
            al_truthy(xarT18StNoMarkersP(ts))
              ? (
                al_truthy(xarT18StNoMarkersP(erl))
                  ? (
                    al_truthy(xarStRunPy(td, "t18-adt-mix-py", py, pyDrv, "0|5|17|mf|0|105|mf"))
                      ? (
                        al_truthy(xarStRunJs(td, "t18-adt-mix-js", js, jsDrv, "0|5|17|mf|0|105|mf"))
                          ? (
                            al_truthy(xarStRunTs(td, "t18_adt_mix_ts", ts, tsDrv, "0|5|17|mf|0|105|mf"))
                              ? xarStRunErl(td, "t18-adt-mix-erl", erl, erlExpr, "{0,5,17,mf,0,105,mf}")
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

/** Self-test 2: defaults-phase ordering, absent/present nil, strict bool, fix61, binding forms across py/js/ts/erl. */
// local
/** @param {boolean} is312 @caps (!io !fs !exec) @returns {boolean} */
function xarT18StSemDyn(td, is312) {
  const src = xarT18StSemSrc();
  const py = xarT15TestRender(src, "py");
  const js = xarT15TestRender(src, "js");
  const ts = xarT15TestRender(src, "ts");
  const erl = xarT15TestRender(src, "erl");
  const nom = (
    al_truthy(xarT18StNoMarkersP(py))
      ? (
        al_truthy(xarT18StNoMarkersP(js))
          ? (al_truthy(xarT18StNoMarkersP(ts)) ? xarT18StNoMarkersP(erl) : null)
          : null
      )
      : null
  );
  const okPy = xarT18StRunPy(td, "t18-sem-py", py, xarT18StSemPyDrv(), xarT18StSemPyWant(), is312);
  const okJs = xarStRunJs(td, "t18-sem-js", js, xarT18StSemJsDrv(null), xarT18StSemJsWant());
  const okTs = xarStRunTs(td, "t18_sem_ts", ts, xarT18StSemJsDrv(true), xarT18StSemJsWant());
  const okErl = xarStRunErl(td, "t18-sem-erl", erl, xarT18StSemErlExpr(), "ok");
  const okAdt = xarT18StAdtMixDyn(td);
  const ok = (
    al_truthy(nom)
      ? (
        al_truthy(okPy)
          ? (al_truthy(okJs) ? (al_truthy(okTs) ? (al_truthy(okErl) ? okAdt : null) : null) : null)
          : null
      )
      : null
  );
  return xarStReport(
    "t18-semantics-edge",
    ok,
    (
      al_truthy(ok)
        ? "defaults-phase ordering (2-phase, nested, scope, guard, once), absent/present nil, strict bool, fix61, puns, when-*/if-*, mixed ADT live across py/js/ts/erl ok"
        : xarStMFlags("nom"(nom), "py"(okPy), "js"(okJs), "ts"(okTs), "erl"(okErl), "adt"(okAdt))
    )
  );
}

/** Go-compilable T18 fixture using typed arithmetic operands (Go `+` does not accept `any` operands). */
// local
/** @returns {string} */
function xarT18StGoSrc() {
  return ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" + "(def route ((q Req)) -> i64\n" + "  (match q\n" + "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) (int tmo)))\n" + "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" + "(def describe (v) -> i64\n" + "  (match v\n" + "    (nil 0)\n" + "    ((: n i64) n)\n" + "    ((: s str) (len s))\n" + "    ((record (:path p) &open) (len p))))\n" + "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n" + "(def g (v) -> i64 (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" + "(def h ((a (? i64)) (b i64)) -> any (if-some (((x i64) a) ((y i64) (+ x b))) (list x y) 'none))\n" + "(def phase-order (v)\n" + "  (match v ((record (:a :opt x (error \"d1\")) (:b 1)) x) (_ 42)))\n" + "(def dflt-nil (v) -> i64\n" + "  (match v ((record (:a :opt x 99)) (if (null x) -1 (int x))) (_ -2)))\n" + "(def strict-bool (v) -> i64\n" + "  (match v ((: b bool) (if b 1 2)) ((: n i64) 3) (_ 4)))\n" + "(def strict-bool-rec (v) -> i64\n" + "  (match v ((: r (record (:b bool))) 1) (_ 0)))\n" + "(def fix61-kind (v) -> i64\n" + "  (match v ((: n i64) 1) ((: b int) 2) ((: f f64) 3) (_ 4)))\n" + "(def if-some-short ((a (? i64))) -> i64\n" + "  (if-some (((x i64) a) ((y i64) (error \"second-ran\"))) (+ x y) 77))\n");
}

/** Go `main` driver body executing Section 7, phases, nil, strict bool, and fix61 boundaries live. */
// local
/** @returns {string} */
function xarT18StGoDrv() {
  return ("catchP := func(fn func()) (msg string) {\n" + "\tdefer func() { if r := recover(); r != nil { msg = fmt.Sprint(r) } }()\n" + "\tfn(); return \"noerr\"\n" + "}\n" + "var a1 int64 = 1\n" + "const mn int64 = -1152921504606846976\n" + "const mx int64 = 1152921504606846975\n" + "r1 := route(map[any]any{alSym(\":method\"): \"GET\", alSym(\":path\"): \"/ab\"})\n" + "r2 := route(map[any]any{alSym(\":method\"): \"GET\", alSym(\":path\"): \"/ab\", alSym(\":timeout\"): int64(7)})\n" + "r3 := route(map[any]any{alSym(\":method\"): \"POST\", alSym(\":path\"): \"/\"})\n" + "d1 := describe(nil); d2 := describe(int64(7)); d3 := describe(\"abc\")\n" + "d4 := describe(map[any]any{alSym(\":path\"): \"xy\", alSym(\":z\"): int64(1)})\n" + "d5 := catchP(func() { _ = describe(alSym(\"q\")) })\n" + "d6 := catchP(func() { _ = describe(int64(1152921504606846976) * 4) })\n" + "f1 := f(map[any]any{alSym(\":a\"): int64(1)})\n" + "f2 := f(map[any]any{alSym(\":a\"): int64(1), alSym(\":b\"): int64(2)}) == alSym(\"no\")\n" + "f3 := f(map[any]any{alSym(\":a\"): nil}) == nil\n" + "f4 := f(map[any]any{}) == alSym(\"no\")\n" + "g1 := g(map[any]any{alSym(\":a\"): int64(4), alSym(\":q\"): int64(0)})\n" + "g2 := g(map[any]any{alSym(\":a\"): \"s\"})\n" + "h1 := fmt.Sprint(h(&a1, 2)); h2 := h(nil, 2) == alSym(\"none\")\n" + "p1 := phaseOrder(map[any]any{alSym(\":b\"): int64(2)})\n" + "p2 := catchP(func() { _ = phaseOrder(map[any]any{alSym(\":b\"): int64(1)}) })\n" + "n1 := dfltNil(map[any]any{}); n2 := dfltNil(map[any]any{alSym(\":a\"): nil}); n3 := dfltNil(map[any]any{alSym(\":a\"): int64(5)})\n" + "sb := fmt.Sprintf(\"%d,%d,%d,%d,%d\", strictBool(true), strictBool(nil), strictBool(int64(0)), strictBool(int64(1)), strictBool(alSym(\"yes\")))\n" + "sr := fmt.Sprintf(\"%d,%d,%d,%d\", strictBoolRec(map[any]any{alSym(\":b\"): true}), strictBoolRec(map[any]any{alSym(\":b\"): nil}), strictBoolRec(map[any]any{alSym(\":b\"): int64(1)}), strictBoolRec(map[any]any{}))\n" + "fx := fmt.Sprintf(\"%d,%d,%d,%d,%d,%d,%d\", fix61Kind(mn), fix61Kind(mx), fix61Kind(mn-1), fix61Kind(mx+1), fix61Kind(1.5), fix61Kind(true), fix61Kind(nil))\n" + "sh := ifSomeShort(nil)\n" + "fmt.Printf(\"%d|%d|%d|%d|%d|%d|%d|%s|%s|%v|%v|%v|%v|%d|%d|%s|%v|%v|%s|%d,%d,%d|%s|%s|%s|%d\\n\", r1, r2, r3, d1, d2, d3, d4, d5, d6, f1, f2, f3, f4, g1, g2, h1, h2, p1, p2, n1, n2, n3, sb, sr, fx, sh)");
}

/** Self-test 3: Go builds the native-typed fixture and declines erased arithmetic in verbatim Section 7. */
// local
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT18StStaticGo(td) {
  const s7 = xarT18StSec7Src();
  const gs = xarT18StGoSrc();
  const want = "5003|10|4|0|7|3|2|Match failure|Match failure|1|true|true|true|8|-1|[1 3]|true|42|d1|99,-1,5|1,2,3,3,4|1,1,0,0|1,1,2,2,3,4,4|77";
  const [ok7, g7] = xarT18StTryRender(s7, "go");
  const [okg, goOut] = xarT18StTryRender(gs, "go");
  const diag = (
    (!al_truthy(ok7))
      ? xarStrContainsP(g7, "render: optional binding with erased numeric operands is not supported in go")
      : null
  );
  if ((!al_truthy(okg))) {
    return xarStReport("t18-static-go", null, ("render err: " + goOut));
  } else {
    return xarStMWithVal(
      td,
      (gfOk(gfErr, "t18_sec7.go", goOut, "go"))(),
      (() => {
        const nom = xarT18StNoMarkersP(goOut);
        const runOk = xarT18StRunGo(td, "t18go", goOut, xarT18StGoDrv(), want);
        const ok = (al_truthy(diag) ? (al_truthy(nom) ? (al_truthy(gfOk) ? runOk : null) : null) : null);
        return xarStReport(
          "t18-static-go",
          ok,
          (
            al_truthy(ok)
              ? "Go compiles and runs the typed sec 7 and edge fixtures; erased arithmetic fails closed"
              : (xarStMFlags("diag"(diag), "nom"(nom), "run"(runOk)) + " gofmt=" + xarOkstr(gfOk, gfErr))
          )
        );
      })()
    );
  }
}

/** C++20 `main` driver executing all 17 verbatim Contract Section 7 assertions under `g++ -std=c++20 -Werror`. */
// local
/** @returns {string} */
function xarT18StCppSec7Tail() {
  return ("#include <iostream>\n" + "int main() {\n" + "  auto mf = [](auto fn) -> std::string {\n" + "    try { (void)fn(); return \"noerr\"; }\n" + "    catch (const std::exception& e) { return std::string(e.what()).find(\"Match failure\") != std::string::npos ? \"mf\" : e.what(); }\n" + "  };\n" + "  auto r1 = route(AlMap{{al_sym(\":method\"), \"GET\"}, {al_sym(\":path\"), \"/ab\"}});\n" + "  auto r2 = route(AlMap{{al_sym(\":method\"), \"GET\"}, {al_sym(\":path\"), \"/ab\"}, {al_sym(\":timeout\"), int64_t{7}}});\n" + "  auto r3 = route(AlMap{{al_sym(\":method\"), \"POST\"}, {al_sym(\":path\"), \"/\"}});\n" + "  auto d1 = static_cast<int64_t>(describe(AlVal(nullptr)));\n" + "  auto d2 = static_cast<int64_t>(describe(AlVal(int64_t{7})));\n" + "  auto d3 = static_cast<int64_t>(describe(AlVal(std::string(\"abc\"))));\n" + "  auto d4 = static_cast<int64_t>(describe(AlVal(AlMap{{al_sym(\":path\"), \"xy\"}, {al_sym(\":z\"), int64_t{1}}})));\n" + "  auto d5 = mf([&]() { return describe(AlVal(al_sym(\"q\"))); });\n" + "  auto d6 = mf([&]() { return describe(AlVal(int64_t{1152921504606846976LL} * 4)); });\n" + "  auto f1 = static_cast<int64_t>(f(AlVal(AlMap{{al_sym(\":a\"), int64_t{1}}})));\n" + "  auto f2 = (f(AlVal(AlMap{{al_sym(\":a\"), int64_t{1}}, {al_sym(\":b\"), int64_t{2}}})) == AlVal(al_sym(\"no\"))) ? 1 : 0;\n" + "  auto f3 = f(AlVal(AlMap{{al_sym(\":a\"), nullptr}})).is_null() ? 1 : 0;\n" + "  auto f4 = (f(AlVal(AlMap{})) == AlVal(al_sym(\"no\"))) ? 1 : 0;\n" + "  auto g1 = static_cast<int64_t>(g(AlVal(AlMap{{al_sym(\":a\"), int64_t{4}}, {al_sym(\":q\"), int64_t{0}}})));\n" + "  auto g2 = static_cast<int64_t>(g(AlVal(AlMap{{al_sym(\":a\"), \"s\"}})));\n" + "  auto hv = static_cast<std::vector<AlVal>>(h(AlVal(int64_t{1}), AlVal(int64_t{2})));\n" + "  auto h1 = (hv.size() == 2 && static_cast<int64_t>(hv[0]) == 1 && static_cast<int64_t>(hv[1]) == 3) ? 1 : 0;\n" + "  auto h2 = (h(AlVal(nullptr), AlVal(int64_t{2})) == AlVal(al_sym(\"none\"))) ? 1 : 0;\n" + "  std::cout << r1 << \"|\" << r2 << \"|\" << r3 << \"|\" << d1 << \"|\" << d2 << \"|\" << d3 << \"|\" << d4 << \"|\"\n" + "            << d5 << \"|\" << d6 << \"|\" << f1 << \"|\" << f2 << \"|\" << f3 << \"|\" << f4 << \"|\"\n" + "            << g1 << \"|\" << g2 << \"|\" << h1 << \"|\" << h2 << \"\\n\";\n" + "  return 0;\n" + "}\n");
}

/** C++20 semantics fixture exercising phases, absent/present nil, strict bool, fix61, puns, and when-* /if-*. */
// local
/** @returns {string} */
function xarT18StCppSemSrc() {
  return ("(def phase-order (v) (match v ((record (:a :opt x (error \"d1\")) (:b 1)) x) (_ 42)))\n" + "(def nested-phase (v)\n" + "  (match v ((record (:left (record (:x :opt xv (error \"ld\")))) (:right (record (:ok 1)))) xv) (_ 99)))\n" + "(def dflt-scope (v)\n" + "  (let ((x 100)) (match v ((record (:x x) (:y :opt y (+ x 1))) (+ (* x 1000) y)) (_ -1))))\n" + "(def dflt-nil (v) (match v ((record (:a :opt x 99)) (if (null x) -1 x)) (_ -2)))\n" + "(def strict-bool (v) (match v ((: b bool) (if b 1 2)) ((: n i64) 3) (_ 4)))\n" + "(def strict-bool-rec (v) (match v ((: r (record (:b bool))) 1) (_ 0)))\n" + "(def fix61-kind (v) (match v ((: n i64) 1) ((: b int) 2) ((: f f64) 3) (_ 4)))\n" + "(def when-some-demo (a b) (when-some ((x a) ((y i64) (+ x b))) (+ x y)))\n" + "(def if-some-short (a) (if-some ((x a) (y (error \"second-ran\"))) (+ x y) 77))\n");
}

/** C++20 `main` driver for the semantics edge fixture. */
// local
/** @returns {string} */
function xarT18StCppSemTail() {
  return ("#include <iostream>\n" + "int main() {\n" + "  auto em = [](auto fn) -> std::string {\n" + "    try { (void)fn(); return \"noerr\"; }\n" + "    catch (const std::exception& e) { return e.what(); }\n" + "  };\n" + "  const int64_t mn = -1152921504606846976LL, mx = 1152921504606846975LL;\n" + "  std::cout << static_cast<int64_t>(phase_order(AlVal(AlMap{{al_sym(\":b\"), int64_t{2}}}))) << \"|\"\n" + "            << em([&]() { return phase_order(AlVal(AlMap{{al_sym(\":b\"), int64_t{1}}})); }) << \"|\"\n" + "            << static_cast<int64_t>(nested_phase(AlVal(AlMap{{al_sym(\":left\"), AlMap{}}, {al_sym(\":right\"), AlMap{{al_sym(\":ok\"), int64_t{2}}}}}))) << \"|\"\n" + "            << static_cast<int64_t>(dflt_scope(AlVal(AlMap{{al_sym(\":x\"), int64_t{7}}}))) << \"|\"\n" + "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{}))) << \",\"\n" + "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{{al_sym(\":a\"), nullptr}}))) << \",\"\n" + "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{{al_sym(\":a\"), int64_t{5}}}))) << \"|\"\n" + "            << static_cast<int64_t>(strict_bool(AlVal(true))) << \",\"\n" + "            << static_cast<int64_t>(strict_bool(AlVal(nullptr))) << \",\"\n" + "            << static_cast<int64_t>(strict_bool(AlVal(int64_t{0}))) << \",\"\n" + "            << static_cast<int64_t>(strict_bool(AlVal(int64_t{1}))) << \",\"\n" + "            << static_cast<int64_t>(strict_bool(AlVal(al_sym(\"yes\")))) << \"|\"\n" + "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), true}}))) << \",\"\n" + "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), nullptr}}))) << \",\"\n" + "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), int64_t{1}}}))) << \",\"\n" + "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{}))) << \"|\"\n" + "            << static_cast<int64_t>(fix61_kind(AlVal(mn))) << \",\"\n" + "            << static_cast<int64_t>(fix61_kind(AlVal(mx))) << \",\"\n" + "            << static_cast<int64_t>(fix61_kind(AlVal(mn - 1))) << \",\"\n" + "            << static_cast<int64_t>(fix61_kind(AlVal(mx + 1))) << \",\"\n" + "            << static_cast<int64_t>(fix61_kind(AlVal(1.5))) << \",\"\n" + "            << static_cast<int64_t>(fix61_kind(AlVal(true))) << \",\"\n" + "            << static_cast<int64_t>(fix61_kind(AlVal(nullptr))) << \"|\"\n" + "            << static_cast<int64_t>(when_some_demo(AlVal(int64_t{3}), AlVal(int64_t{4}))) << \",\"\n" + "            << (when_some_demo(AlVal(nullptr), AlVal(int64_t{4})).is_null() ? 1 : 0) << \"|\"\n" + "            << static_cast<int64_t>(if_some_short(AlVal(nullptr))) << \"\\n\";\n" + "  return 0;\n" + "}\n");
}

/** Self-test 4: C++20 renderer compiles and executes verbatim Section 7 and semantics edge battery under g++ -std=c++20 -Werror. */
// local
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT18StStaticCpp(td) {
  const s7 = xarT18StSec7Src();
  const ss = xarT18StCppSemSrc();
  const w7 = "5003|10|4|0|7|3|2|mf|mf|1|1|1|1|8|-1|1|1";
  const ws = "42|d1|99|7101|99,-1,5|1,2,3,3,4|1,1,0,0|1,1,2,2,3,4,4|10,1|77";
  const [ok7, c7] = xarT18StTryRender(s7, "cpp");
  const [oks, cs] = xarT18StTryRender(ss, "cpp");
  if (((!al_truthy(ok7)) || (!al_truthy(oks)))) {
    return xarStReport(
      "t18-static-cpp",
      null,
      ("render err: s7=" + (al_truthy(ok7) ? "ok" : c7) + " sem=" + (al_truthy(oks) ? "ok" : cs))
    );
  } else {
    const nom = (al_truthy(xarT18StNoMarkersP(c7)) ? xarT18StNoMarkersP(cs) : null);
    const r7 = xarStRunCppOne(td, "t18_sec7_cpp", c7, xarT18StCppSec7Tail(), w7);
    const rs = xarStRunCppOne(td, "t18_sem_cpp", cs, xarT18StCppSemTail(), ws);
    const ok = (al_truthy(nom) ? (al_truthy(r7) ? rs : null) : null);
    return xarStReport(
      "t18-static-cpp",
      ok,
      (
        al_truthy(ok)
          ? "C++20 compiles (-std=c++20 -Werror) and executes verbatim sec 7 (17 checks) + phases/nil/strict-bool/fix61 ok"
          : xarStMFlags("nom"(nom), "sec7-run"(r7), "sem-run"(rs))
      )
    );
  }
}

/** Self-contained Rust fixture exercising typed `if-match` / `when-match` over ADTs (always natively compilable in Rust). */
// local
/** @returns {string} */
function xarT18StRustTypedSrc() {
  return ("(data OptI64 (OptNone) (OptSome (v i64)))\n" + "(def opt-double ((o OptI64)) -> i64 (if-match (OptSome x) o (* x 2) -1))\n" + "(def opt-or-zero ((o OptI64)) -> i64 (if-match (OptSome x) o x 0))\n");
}

/** Check Swift or Kotlin target on `src`: deterministic, balanced delimiters, zero markers, plus optional compiler. */
// local
/** @param {string} stem @param {string} src @param {string} lang @caps (!io !fs !exec !try) */
function xarT18StCheckSkLang(td, stem, src, lang) {
  const [ok1, o1] = xarT18StTryRender(src, lang);
  const [ok2, o2] = xarT18StTryRender(src, lang);
  if ((al_truthy(ok1) && al_truthy(ok2))) {
    const det = al_equal(o1, o2);
    const bal = xarStSkBalancedP(o1);
    const nom = xarT18StNoMarkersP(o1);
    const tool = (al_equal(lang, "swift") ? xarT18StCheckSwift(td, stem, o1) : xarT18StCheckKotlin(td, stem, o1));
    const ok = (al_truthy(det) ? (al_truthy(bal) ? (al_truthy(nom) ? tool : null) : null) : null);
    return [ok, (lang + ":" + xarStMFlags("det"(det), "bal"(bal), "nom"(nom), "tool"(tool)))];
  } else {
    const fc = ((!al_truthy(ok1)) ? xarT18StUnsupportedP(o1, lang) : null);
    return [fc, (lang + ":" + (al_truthy(fc) ? "unsupported-ok" : ("err=" + o1)))];
  }
}

/** A reduced Swift/Kotlin fixture keeps native arithmetic typed where the verbatim union fixture cannot. */
// local
/** @returns {string} */
function xarT18StSkTypedSrc() {
  return ("(def classify ((x i64)) -> i64 (match x (1 7) ((: _ i64) 8) (_ 9)))\n" + "(def opt ((x (? i64))) -> i64 (if-some (y x) y 0))\n" + "(def closed ((x (record (:a i64) (:b :opt i64)))) -> i64\n" + "  (if-match (record (:a _) (:b :opt _)) x 1 0))\n");
}

/** Run the native-review reproducers for homogeneous maps, optionals, and literal precedence. */
// local
/** @returns {string} */
function xarT18StNativeReviewSrc() {
  return ("(def test-map ((x (map sym i64))) -> i64 (if-match (record (:a :opt a 4)) x a 0))\n" + "(def test-opt-map ((x (map sym (? i64)))) -> i64 (if-match (record (:a (: a i64)) &open) x a 0))\n" + "(def test-multi ((a (? i64)) (b i64)) -> i64 (if-some ((x a) (y (+ x b))) y 0))\n" + "(def test-literal ((x (? i64))) -> i64 (match x (1 7) ((: _ i64) 8) (nil 9)))\n");
}

/** Run the same typed cases through native Go and Rust compilers and compare their outputs. */
// local
/** @caps (!io !fs !exec) @returns {boolean} */
function xarT18StNativeReview(td) {
  const src = xarT18StNativeReviewSrc();
  const goOut = xarT15TestRender(src, "go");
  const rsOut = xarT15TestRender(src, "rust");
  const header = "use std::collections::HashMap;\npub type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n";
  const tail_2 = ("fn main() { println!(\"{}|{}|{}|{}|{}|{}|{}|{}\", " + "test_map(HashMap::new()), test_map(HashMap::from([(\":a\", 7)])), " + "test_opt_map(HashMap::from([(\":a\", None)])), test_opt_map(HashMap::from([(\":a\", Some(7))])), " + "test_multi(Some(1), 2), test_multi(None, 2), test_literal(Some(1)), test_literal(None)); }");
  const driver = ("one, seven := int64(1), int64(7)\n" + "fmt.Printf(\"%d|%d|%d|%d|%d|%d|%d|%d\\n\", " + "testMap(map[AlSym]int64{}), testMap(map[AlSym]int64{alSym(\":a\"): 7}), " + "testOptMap(map[AlSym]*int64{alSym(\":a\"): nil}), testOptMap(map[AlSym]*int64{alSym(\":a\"): &seven}), " + "testMulti(&one, 2), testMulti(nil, 2), testLiteral(&one), testLiteral(nil))");
  const want = "4|7|0|7|3|0|7|9";
  const goOk = xarT18StRunGo(td, "t18gonative", goOut, driver, want);
  const rsOk = xarT18StRunRust(td, "t18_rust_native", header, rsOut, tail_2, want);
  return xarStReport(
    "t18-native-review-regressions",
    (al_truthy(goOk) ? rsOk : null),
    xarStMFlags("go"(goOk), "rust"(rsOk))
  );
}

/** Self-test 5: Rust live execution + fail-closed mixed nominal check, plus Swift and Kotlin views (with explicit [SKIP]). */
// local
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT18StStaticRustSk(td) {
  const s7 = xarT18StSec7Src();
  const rsrc = xarT18StRustTypedSrc();
  const mixSrc = "(data A (Aa (v i64)))\n(def m (x) (match x (nil 0) ((Aa n) n)))\n";
  const rsTail = "fn main() { println!(\"{}|{}|{}\", opt_double(OptI64::OptSome(4)), opt_double(OptI64::OptNone), opt_or_zero(OptI64::OptSome(9))); }\n";
  const [okR, rsOut] = xarT18StTryRender(rsrc, "rust");
  const [okR7, rs7] = xarT18StTryRender(s7, "rust");
  const [okRm, rsm] = xarT18StTryRender(mixSrc, "rust");
  const rRun = (
    al_truthy(okR)
      ? (
        al_truthy(xarT18StNoMarkersP(rsOut))
          ? xarT18StRunRust(td, "t18_rust_typed", "", rsOut, rsTail, "8|-1|9")
          : null
      )
      : null
  );
  const r7Ok = (
    al_truthy(okR7)
      ? (al_truthy(xarT18StNoMarkersP(rs7)) ? xarStSkBalancedP(rs7) : null)
      : xarT18StUnsupportedP(rs7, "rust")
  );
  const rmFc = (
    (!al_truthy(okRm))
      ? xarStrContainsP(rsm, "render: mixed nominal match is not supported in rust")
      : null
  );
  const sw = xarT18StCheckSkLang(td, "t18_swift_typed", xarT18StSkTypedSrc(), "swift");
  const kt = xarT18StCheckSkLang(td, "t18_kotlin_typed", xarT18StSkTypedSrc(), "kotlin");
  const swFc = xarT18StDiagAll(s7, ["swift"], "render: optional binding with erased numeric operands is not supported in swift");
  const ktFc = xarT18StDiagAll(s7, ["kotlin"], "render: optional binding with erased numeric operands is not supported in kotlin");
  const ok = (
    al_truthy(rRun)
      ? (
        al_truthy(r7Ok)
          ? (
            al_truthy(rmFc)
              ? (
                al_truthy(al_at(sw, 0n))
                  ? (al_truthy(al_at(kt, 0n)) ? (al_truthy(swFc) ? ktFc : null) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  return xarStReport(
    "t18-static-rust-swift-kotlin",
    ok,
    (
      al_truthy(ok)
        ? "Rust live ADT if-match + sec 7 render/fail-closed + mixed-nominal fail-closed + Swift/Kotlin balanced/deterministic (optional swiftc/kotlinc [SKIP]) ok"
        : (xarStMFlags("rs-run"(rRun), "rs7"(r7Ok), "rs-mix-fc"(rmFc)) + " " + al_at(sw, 1n) + " " + al_at(kt, 1n))
    )
  );
}

/** Assert that rendering `src` fails closed with `needle` for every language in `langs`. */
// local
/** @param {string} src @param {string} needle @caps !try @returns {boolean} */
function xarT18StDiagAll(src, langs, needle) {
  if ((langs === null)) {
    return true;
  } else {
    const [ok, msg] = xarT18StTryRender(src, head(langs));
    if (((!al_truthy(ok)) && al_truthy(xarStrContainsP(msg, needle)))) {
      return xarT18StDiagAll(src, tail(langs), needle);
    } else {
      return null;
    }
  }
}

/** Verify source-preserving and AST compact views preserve all Wave-T18 forms, re-parse, and are idempotent. */
// local
/** @returns {boolean} */
function xarT18StCheckCompact() {
  const s7 = xarT18StSec7Src();
  const ss = xarT18StSemSrc();
  const c7s = xarT15TestRender(s7, "compact-src");
  const c7a = xarT15TestRender(s7, "compact-ast");
  const c7s2 = xarT15TestRender(c7s, "compact-src");
  const css = xarT15TestRender(ss, "compact-src");
  const csa = xarT15TestRender(ss, "compact-ast");
  const p7s = xarParseLisp(c7s);
  const p7a = xarParseLisp(c7a);
  const p7std = xaStdParseLisp(c7s);
  const pss = xarParseLisp(css);
  const psa = xarParseLisp(csa);
  return (
    al_truthy(xarT18StNoMarkersP(c7s))
      ? (
        al_truthy(xarT18StNoMarkersP(c7a))
          ? (
            al_truthy(xarT18StNoMarkersP(css))
              ? (
                al_truthy(xarT18StNoMarkersP(csa))
                  ? (
                    al_equal(c7s, c7s2)
                      ? (
                        (!(head(p7s) === null))
                          ? (
                            (!(head(p7a) === null))
                              ? (
                                (xarProperListLen(p7std) === 6n)
                                  ? (
                                    (xarProperListLen(tail(p7s)) === 6n)
                                      ? (
                                        (!(head(pss) === null))
                                          ? (
                                            (!(head(psa) === null))
                                              ? (
                                                al_truthy(xarT15TestHasList(
                                                  c7s,
                                                  [
                                                    "(record (:method \"GET\") (:path p) (:timeout :opt tmo 5000))",
                                                    "(: n i64)",
                                                    "(: s str)",
                                                    "(record (:path p) &open)",
                                                    "(if-match (record (:a (: x i64)) &open) v (* x 2) -1)",
                                                    "(if-some ((x a) (y (+ x b))) (list x y) 'none)"
                                                  ]
                                                ))
                                                  ? (
                                                    al_truthy(xarT15TestHasList(
                                                      css,
                                                      [
                                                        "(record (:host) (:port p) &open)",
                                                        "(when-some ((x a) ((y i64) (+ x b))) (+ x y))",
                                                        "(when-match (record (:k (: n i64)) &open) v (+ n 1))"
                                                      ]
                                                    ))
                                                      ? (
                                                        al_truthy(xarT15TestHasList(c7a, ["(record", "(: n i64)", "(: s str)", "(if-match", "(if-some"]))
                                                          ? xarT15TestHasList(csa, ["(when-some", "(when-match"])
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
}

/** Verify Contract Section 6 pattern/binding diagnostics and Section 10.2 unsupported-construct diagnostics. */
// local
/** @caps !try */
function xarT18StCheckDiags() {
  const dyn4 = ["py", "js", "ts", "erl"];
  const d1 = xarT18StDiagAll("(def b (v) (match v ((record (a 1)) 1)))", dyn4, "Match error: record pattern key must be a keyword symbol, got a");
  const d2 = xarT18StDiagAll("(def b (v) (match v ((record (:a x) (:a y)) x)))", dyn4, "Match error: duplicate record pattern key :a");
  const d3 = xarT18StDiagAll("(def b (v) (match v ((record (:a 1 2)) 1)))", dyn4, "Match error: malformed record field pattern (:a 1 2), expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)");
  const d4 = xarT18StDiagAll("(def b (v) (match v ((record (:a :opt (cons x y) 1)) x)))", dyn4, "Match error: record pattern default for :a needs a binder or _ (a refutable pattern cannot follow a default)");
  const d5 = xarT18StDiagAll("(def b (v) (match v ((record (:t)) 1)))", dyn4, "Match error: record pattern pun (:t) cannot bind t; write (:t name)");
  const d6 = xarT18StDiagAll("(def b (v) (match v ((record (:nil)) 1)))", dyn4, "Match error: record pattern pun (:nil) cannot bind nil; write (:nil name)");
  const d7 = xarT18StDiagAll("(def b (v) (match v ((record (:a :opt t 1)) 1)))", dyn4, "Match error: record pattern pun (:a :opt t 1) cannot bind t; write (:a name)");
  const d8 = xarT18StDiagAll("(def b (v) (match v ((record &open (:a x)) x)))", dyn4, "Match error: &open must end a record pattern");
  const d9 = xarT18StDiagAll("(def b (v) (match v ((: x) 1)))", dyn4, "Match error: type pattern expects (: pattern type), got (: x)");
  const d10 = xarT18StDiagAll("(def b (v) (if-some (1 v) 1 2))", dyn4, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
  const d11 = xarT18StDiagAll("(def b (v) (if-some (x v) 1 2 3))", dyn4, "if-some: expected at most 1 else expression");
  const d12 = xarT18StDiagAll("(def b (v) (when-some (t v) 1))", dyn4, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
  const d13 = xarT18StDiagAll("(def b (v) (if-match x v))", dyn4, "if-match: expected (if-match pattern expr then [else])");
  const d14 = xarT18StDiagAll("(def b (v) (when-match x v))", dyn4, "when-match: expected (when-match pattern expr body ...)");
  const d15 = xarT18StDiagAll("(def b (v) (->> v (if-some (x 1) x)))", ["py", "js", "ts"], "Invalid ->> step");
  const d16 = xarT18StDiagAll("(def b () (recv-match ((record (:a x)) x)))", ["py", "js", "erl"], "render: Wave-T18 recv-match pattern is not supported in ");
  const ok = (
    al_truthy(d1)
      ? (
        al_truthy(d2)
          ? (
            al_truthy(d3)
              ? (
                al_truthy(d4)
                  ? (
                    al_truthy(d5)
                      ? (
                        al_truthy(d6)
                          ? (
                            al_truthy(d7)
                              ? (
                                al_truthy(d8)
                                  ? (
                                    al_truthy(d9)
                                      ? (
                                        al_truthy(d10)
                                          ? (
                                            al_truthy(d11)
                                              ? (
                                                al_truthy(d12)
                                                  ? (al_truthy(d13) ? (al_truthy(d14) ? (al_truthy(d15) ? d16 : null) : null) : null)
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
  return [ok, (
    al_truthy(ok)
      ? ""
      : (xarStMFlags("d1"(d1), "d2"(d2), "d3"(d3), "d4"(d4), "d5"(d5), "d6"(d6), "d7"(d7), "d8"(d8)) + xarStMFlags(
        "d9"(d9),
        "d10"(d10),
        "d11"(d11),
        "d12"(d12),
        "d13"(d13),
        "d14"(d14),
        "d15"(d15),
        "d16"(d16)
      ))
  )];
}

/** Self-test 6: compact round-trip (src + ast, re-parse, idempotent) and all Contract Section 6/10.2 diagnostics. */
// local
/** @caps (!io !try) @returns {boolean} */
function xarT18StCompactDiags() {
  const cmpOk = xarT18StCheckCompact();
  const [diagOk, diagDetail] = xarT18StCheckDiags();
  const ok = (al_truthy(cmpOk) ? diagOk : null);
  return xarStReport(
    "t18-compact-and-diagnostics",
    ok,
    (
      al_truthy(ok)
        ? "compact src/ast round-trip + idempotence + all Contract sec 6 and sec 10.2 fail-closed diagnostics ok"
        : (xarStMFlags("compact"(cmpOk), "diagnostics"(diagOk)) + diagDetail)
    )
  );
}

/** Exercise review regressions: lexical alias scopes, nested ADT projections, and escaped BEAM symbols. */
// local
/** @returns {string} */
function xarT18StReviewSrc() {
  return ("(def __xar_t18_kind (a b) 9)\n" + "(def marker () (__xar_t18_kind 'i64 1))\n" + "(def identity (if-some) if-some)\n" + "(module One (export test) (type R (record (:a i64)))\n" + "  (def test (v) (if-match (: _ R) v 11 12)))\n" + "(module Two (export test) (type R (record (:b i64)))\n" + "  (def test (v) (if-match (: _ R) v 21 22)))\n" + "(data Box (Wrap (x any)))\n" + "(def extract (v) (if-match (Wrap (: n i64)) v n 0))\n" + "(def nested (v) (if-match (Wrap (record (:x :opt n 42))) v n 0))\n" + "(def driver ()\n" + "  (list (marker) (identity 7) (one/test (map ':a 4)) (two/test (map ':a 4))\n" + "        (extract nil) (extract (Wrap 7)) (nested nil) (nested (Wrap (map)))\n" + "        (if-match (: _ bool) 'true 1 0) (if-match (: _ bool) 'false 1 0)\n" + "        (if-match (: _ bool) t 1 0)))\n");
}

/** Verify scope and nesting regressions against Python, JS, and Erlang, not only emitted text. */
// local
/** @param {boolean} is312 @caps (!io !fs !exec) @returns {boolean} */
function xarT18StReviewRun(td, is312) {
  const src = xarT18StReviewSrc();
  const py = xarT15TestRender(src, "py");
  const js = xarT15TestRender(src, "js");
  const erl = xarT15TestRender(src, "erl");
  const p = xarT18StRunPy(td, "t18-review-py", py, "print(driver())", "[9, 7, 11, 22, 0, 7, 0, 42, 0, 0, 1]", is312);
  const j = xarStRunJs(
    td,
    "t18-review-js",
    js,
    "console.log(driver().map(String).join(','));",
    "9,7,11,22,0,7,0,42,0,0,1"
  );
  const e = xarStRunErl(td, "t18-review-erl", erl, "alien_mod:driver()", "[9,7,11,22,0,7,0,42,0,0,1]");
  return xarStReport(
    "t18-review-regressions",
    (al_truthy(p) ? (al_truthy(j) ? e : null) : null),
    xarStMFlags("py"(p), "js"(j), "erl"(e))
  );
}

/** Positive fixture exercising str-disjoint `sym` type patterns across unions, i64 newtypes, and non-binder patterns. */
// local
/** @returns {string} */
function xarT18StSkSymSrc() {
  return ("(type JobReq (record (:kind str) (:path str) (:timeout :opt i64)))\n" + "(type EventPayload (or i64 sym (? JobReq)))\n" + "(newtype Score i64)\n" + "(type ScoreOrSym (or Score sym))\n" + "(def describe-payload ((v EventPayload)) -> i64\n" + "  (match v (nil 0) ((: n i64) n) ((: tag sym) (len (str tag))) ((record (:path p) &open) 99)))\n" + "(def score-or-sym ((v ScoreOrSym)) -> i64\n" + "  (match v ((: tag sym) (len (str tag))) (_ 0)))\n" + "(def match-sym-t ((v (or i64 sym))) -> i64\n" + "  (match v ((: 't sym) 1) (_ 0)))\n" + "(def match-sym-or ((v (or i64 sym))) -> i64\n" + "  (match v ((: (or t 'hello) sym) 1) (_ 0)))\n");
}

/** Compile and execute the str-disjoint `sym` Swift fixture when `swiftc` is present, else emit `[SKIP]`. */
// local
/** @param {string} code @caps (!io !fs !exec) @returns {boolean} */
function xarT18StRunSwiftSym(td, code) {
  const swb = xarWhichCached("swiftc", td);
  if (al_equal(swb, "")) {
    xarSkip("swiftc", "t18_swift_sym swift build+run", (td + "/x"));
    return true;
  } else {
    const p = xarPathJoin(td, "t18_swift_sym.swift");
    const bin = xarPathJoin(td, "t18_swift_sym");
    const tail_2 = ("\nprint([describePayload(nil), describePayload(Int64(17)), describePayload(\"hello\"), " + "describePayload(true), describePayload([\":path\": \"/jobs\"]), scoreOrSym(\"xy\"), " + "scoreOrSym(Score(val: 7)), matchSymT(true), matchSymT(\"hello\"), matchSymT(Int64(5)), " + "matchSymOr(true), matchSymOr(\"hello\"), matchSymOr(\"other\"), matchSymOr(Int64(5))]" + ".map { String($0) }.joined(separator: \"|\"))\n");
    const _w = writeFile(p, (code + tail_2));
    const r = sysExec([swb, p, "-o", bin], "");
    const run = ((head(r) === 0n) ? sysExec([bin], "") : r);
    xarSafeUnlink(p);
    xarSafeUnlink(bin);
    return (
      al_bool((head(run) === 0n)) &&
      al_equal(xarTrim(head(tail(run))), "0|17|5|1|99|2|0|1|0|0|1|1|0|0")
    );
  }
}

/** Compile and execute the str-disjoint `sym` Kotlin fixture when `kotlinc` and `java` are present, else `[SKIP]`. */
// local
/** @param {string} code @caps (!io !fs !exec) @returns {boolean} */
function xarT18StRunKotlinSym(td, code) {
  const ktb = xarWhichCached("kotlinc", td);
  const java = xarWhichCached("java", td);
  if (al_equal(ktb, "")) {
    xarSkip("kotlinc", "t18_kotlin_sym kotlin build+run", (td + "/x"));
    return true;
  } else if (al_equal(java, "")) {
    xarSkip("java", "t18_kotlin_sym kotlin build+run", (td + "/x"));
    return true;
  } else {
    const p = xarPathJoin(td, "t18_kotlin_sym.kt");
    const jar = xarPathJoin(td, "t18_kotlin_sym.jar");
    const tail_2 = ("\nfun main() { println(listOf(describePayload(null), describePayload(17L), " + "describePayload(\"hello\"), describePayload(true), describePayload(mapOf(\":path\" to \"/jobs\")), " + "scoreOrSym(\"xy\"), scoreOrSym(Score(7L)), matchSymT(true), matchSymT(\"hello\"), matchSymT(5L), " + "matchSymOr(true), matchSymOr(\"hello\"), matchSymOr(\"other\"), matchSymOr(5L))" + ".joinToString(\"|\")) }\n");
    const _w = writeFile(p, (code + tail_2));
    const r = sysExec([ktb, p, "-include-runtime", "-d", jar], "");
    const run = ((head(r) === 0n) ? sysExec([java, "-jar", jar], "") : r);
    xarSafeUnlink(p);
    xarSafeUnlink(jar);
    return (
      al_bool((head(run) === 0n)) &&
      al_equal(xarTrim(head(tail(run))), "0|17|5|1|99|2|0|1|0|0|1|1|0|0")
    );
  }
}

/** Verify non-binder `(: 't sym)` and `(: (or t 'hello) sym)` compare `v` directly without `__xar_t18_sym_as` narrowing. */
// local
/** @caps !try @returns {boolean} */
function xarT18StSkSymLitNoNarrow() {
  const src = ("(def match-sym-t ((v (or i64 sym))) -> i64 (match v ((: 't sym) 1) (_ 0)))\n" + "(def match-sym-or ((v (or i64 sym))) -> i64 (match v ((: (or t 'hello) sym) 1) (_ 0)))\n");
  const [swOk, swOut] = xarT18StTryRender(src, "swift");
  const [ktOk, ktOut] = xarT18StTryRender(src, "kotlin");
  return (
    al_truthy(swOk)
      ? (
        al_truthy(ktOk)
          ? (
            al_truthy(xarT18StNoMarkersP(swOut))
              ? (
                al_truthy(xarT18StNoMarkersP(ktOut))
                  ? (
                    al_truthy(xarStSkBalancedP(swOut))
                      ? (
                        al_truthy(xarStSkBalancedP(ktOut))
                          ? (
                            (!(al_truthy(xarStrContainsP(swOut, "if let b = x as? Bool, b { return \"t\" }"))))
                              ? (
                                (!(al_truthy(xarStrContainsP(ktOut, "is String -> _x; true -> \"t\""))))
                                  ? (
                                    al_truthy(xarStrContainsP(swOut, ", true)"))
                                      ? (
                                        al_truthy(xarStrContainsP(swOut, ", \"hello\")"))
                                          ? (
                                            al_truthy(xarStrContainsP(ktOut, "== (true as Any?)"))
                                              ? xarStrContainsP(ktOut, "== (\"hello\" as Any?)")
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
}

/** Assert that every fixture in `srcs` fails closed on `sym` in both Swift and Kotlin. */
// local
/** @caps !try @returns {boolean} */
function xarT18StSkSymFailAll(srcs) {
  if ((srcs === null)) {
    return true;
  } else {
    return (
      al_truthy(xarT18StDiagAll(head(srcs), ["swift"], "render: type pattern sym is not supported in swift"))
        ? (
          al_truthy(xarT18StDiagAll(head(srcs), ["kotlin"], "render: type pattern sym is not supported in kotlin"))
            ? xarT18StSkSymFailAll(tail(srcs))
            : null
        )
        : null
    );
  }
}

/** Verify fail-closed rejection of `sym` patterns whenever `str`, `bool`, shadowing binders, or type params are possible. */
// local
/** @caps !try @returns {boolean} */
function xarT18StSkSymFailClosed() {
  return xarT18StSkSymFailAll([
    "(def f ((v (or str sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
    "(def f ((v (or bool sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
    "(def f (v) (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
    "(newtype S str)\n(def f ((v (or S sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
    "(def f ((v any)) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
    "(struct T (x i64))\n(def (f T) ((v (or T sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
    "(struct S (x i64))\n(module M (newtype S str) (def f ((v (or S sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
    "(def f ((v (or i64 sym)) (s any)) -> i64 (match s (v (match v ((: tag sym) (len (str tag))) (_ 0)))))\n",
    "(data Box (Box (x any)))\n(def f ((v (or i64 sym)) (b any)) -> i64 (match b ((Box v) (match v ((: tag sym) (len (str tag))) (_ 0))) (_ 0)))\n",
    "(def f ((v (or i64 sym)) (s any)) -> i64 (if-match v s (match v ((: tag sym) (len (str tag))) (_ 0)) 0))\n",
    "(def f ((v (or i64 sym)) (s any)) (when-match v s (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
    "(data Box (Box (x any)))\n(def f ((v (or i64 sym)) (b (or Box sym))) -> i64 (match b ((Box v) (match v ((: tag sym) (len (str tag))) (_ 0))) ((: tag sym) (len (str tag))) (_ 0)))\n",
    "(struct A (x i64))\n(struct (Wrap t) (val t))\n(trait (Show x) (show ((self x) (v (or x sym))) -> i64))\n(impl ((A Show)) (Show (Wrap A)) (def show ((self (Wrap A)) (v (or A sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
    "(struct A (x i64))\n(impl (Show A) (Wrap A) (def show ((self (Wrap A)) (v (or A sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
    "(struct a (x i64))\n(newtype (Wrap a) a)\n(def f ((v (or (Wrap str) sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n"
  ]);
}

/** Self-test 9: Swift/Kotlin str-disjoint `sym` patterns render cleanly and fail closed whenever `str` or `bool` is possible. */
// local
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT18StSkSymDisjoint(td) {
  const src = xarT18StSkSymSrc();
  const [swOk, swOut] = xarT18StTryRender(src, "swift");
  const [ktOk, ktOut] = xarT18StTryRender(src, "kotlin");
  const swShape = (
    al_truthy(swOk)
      ? (
        al_truthy(xarT18StNoMarkersP(swOut))
          ? (
            al_truthy(xarStSkBalancedP(swOut))
              ? (
                al_truthy(xarStrContainsP(swOut, "if v is String { return true }; if let b = v as? Bool { return b }"))
                  ? xarStrContainsP(swOut, "if let b = x as? Bool, b { return \"t\" }")
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const ktShape = (
    al_truthy(ktOk)
      ? (
        al_truthy(xarT18StNoMarkersP(ktOut))
          ? (
            al_truthy(xarStSkBalancedP(ktOut))
              ? (
                al_truthy(xarStrContainsP(ktOut, "_x is String || _x == true"))
                  ? xarStrContainsP(ktOut, "is String -> _x; true -> \"t\"")
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const litOk = xarT18StSkSymLitNoNarrow();
  const swRun = (al_truthy(swShape) ? xarT18StRunSwiftSym(td, swOut) : null);
  const ktRun = (al_truthy(ktShape) ? xarT18StRunKotlinSym(td, ktOut) : null);
  const fcOk = xarT18StSkSymFailClosed();
  const ok = (
    al_truthy(swShape)
      ? (
        al_truthy(ktShape)
          ? (al_truthy(litOk) ? (al_truthy(swRun) ? (al_truthy(ktRun) ? fcOk : null) : null) : null)
          : null
      )
      : null
  );
  return xarStReport(
    "t18-sk-sym-disjoint",
    ok,
    (
      al_truthy(ok)
        ? "Swift/Kotlin str-disjoint sym pattern (EventPayload, i64 newtype, non-binder 't/or) renders cleanly; str/bool/shadowed/tvar/impl fail closed"
        : xarStMFlags(
          "sw"(swShape),
          "kt"(ktShape),
          "lit"(litOk),
          "sw-run"(swRun),
          "kt-run"(ktRun),
          "fc"(fcOk)
        )
    )
  );
}

/** Run all Wave-T18 Pillar A renderer self-tests across all 10 targets (hook into `xar-st-run-one`). */
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarStT18(td) {
  const pyb = xarT18StPyBin(td);
  const is312 = xarT18StPy312P(pyb);
  const ok1 = xarT18StSec7Dyn(td, is312);
  const ok2 = xarT18StSemDyn(td, is312);
  const ok3 = xarT18StStaticGo(td);
  const ok4 = xarT18StStaticCpp(td);
  const ok5 = xarT18StStaticRustSk(td);
  const ok6 = xarT18StCompactDiags();
  const ok7 = xarT18StReviewRun(td, is312);
  const ok8 = xarT18StNativeReview(td);
  const ok9 = xarT18StSkSymDisjoint(td);
  return (
    al_truthy(ok1)
      ? (
        al_truthy(ok2)
          ? (
            al_truthy(ok3)
              ? (
                al_truthy(ok4)
                  ? (
                    al_truthy(ok5)
                      ? (al_truthy(ok6) ? (al_truthy(ok7) ? (al_truthy(ok8) ? ok9 : null) : null) : null)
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

