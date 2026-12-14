// [Alien pure view (js) | 9 fns, 0 structs | 5 effectful]
// effects: sys-exec=5
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Render Alien source string `src` to `lang` (`compact-src` / `compact-ast` supported). */
// local
/** @param {string} src @param {string} lang @returns {string} */
function xarT21aTestRender(src, lang) {
  const pres = xarParseLisp(src);
  if ((head(pres) === null)) {
    throw new Error(("t21a-test parse error: " + tail(pres)));
  } else {
    const forms = tail(pres);
    if (al_equal(lang, "compact-src")) {
      return xarStMRcmpSrc(src, forms, new Map());
    } else if (al_equal(lang, "compact-ast")) {
      return xarStMRcmp(forms, "", new Map());
    } else {
      return xarStMRs(src, forms, lang, null);
    }
  }
}

/** True when none of `needles` occurs in `hay`. */
// local
/** @param {string} hay @returns {boolean} */
function xarT21aHasNone(hay, needles) {
  if ((needles === null)) {
    return true;
  } else if (al_truthy(xarStrContainsP(hay, head(needles)))) {
    return null;
  } else {
    return xarT21aHasNone(hay, tail(needles));
  }
}

/** Compile and execute a rendered Go program with a custom `main` driver body, reporting `[SKIP]` if `go` is absent. */
// local
/** @param {string} tag @param {string} src @param {string} driver @param {string} want @caps (!io !fs !exec) @returns {boolean} */
function xarT21aRunGo(td, tag, src, driver, want) {
  const gob = xarWhichCached("go", (td + "/x"));
  if (al_equal(gob, "")) {
    xarSkip("go", (tag + " go build"), (td + "/x"));
    return true;
  } else {
    const pkgLine = "package alien\n";
    const pos = stringFind(src, pkgLine, 0n);
    const hdr = ("package main\nimport \"fmt\"\nfunc main() { " + driver + " }\n");
    const full = (
      (pos >= 0n)
        ? (al_sub(src, 0n, pos) + hdr + al_sub(src, al_wrap((pos + al_len(pkgLine))), al_len(src)))
        : src
    );
    const gp = xarPathJoin(td, (tag + "_main.go"));
    const bin = xarPathJoin(td, (tag + "_bin"));
    writeFile(gp, full);
    const bres = sysExec([gob, "build", "-o", bin, gp], "");
    xarSafeUnlink(gp);
    if ((!(head(bres) === 0n))) {
      xarSafeUnlink(bin);
      return null;
    } else {
      const rres = sysExec([bin], "");
      xarSafeUnlink(bin);
      return (al_bool((head(rres) === 0n)) && al_equal(xarTrim(head(tail(rres))), want));
    }
  }
}

/** Run `tsc --noEmit` on `ts` when `tsc` is installed, reporting `[SKIP]` otherwise. */
// local
/** @param {string} stem @param {string} ts @caps (!io !fs !exec) @returns {boolean} */
function xarT21aCheckTsc(td, stem, ts) {
  const tsc = xarWhichCached("tsc", td);
  if (al_equal(tsc, "")) {
    xarSkip("tsc", ("t21a " + stem + " ts"), (td + "/x"));
    return true;
  } else {
    const fp = xarPathJoin(td, (stem + ".ts"));
    writeFile(fp, ts);
    const r = sysExec([tsc, "--noEmit", "--strict", "--target", "ES2022", fp], "");
    xarSafeUnlink(fp);
    return al_bool((head(r) === 0n));
  }
}

/** Run `swiftc -parse` when `swiftc` is installed, reporting `[SKIP]` otherwise. */
// local
/** @param {string} stem @param {string} code @caps (!io !fs !exec) @returns {boolean} */
function xarT21aCheckSwift(td, stem, code) {
  const sw = xarWhichCached("swiftc", td);
  if (al_equal(sw, "")) {
    xarSkip("swiftc", ("t21a " + stem + " swift"), (td + "/x"));
    return true;
  } else {
    const fp = xarPathJoin(td, (stem + ".swift"));
    writeFile(fp, code);
    const r = sysExec([sw, "-parse", fp], "");
    xarSafeUnlink(fp);
    return al_bool((head(r) === 0n));
  }
}

/** Run `kotlinc` when installed, reporting `[SKIP]` otherwise. */
// local
/** @param {string} stem @param {string} code @caps (!io !fs !exec) @returns {boolean} */
function xarT21aCheckKotlin(td, stem, code) {
  const kt = xarWhichCached("kotlinc", td);
  if (al_equal(kt, "")) {
    xarSkip("kotlinc", ("t21a " + stem + " kotlin"), (td + "/x"));
    return true;
  } else {
    const fp = xarPathJoin(td, (stem + ".kt"));
    const jar = xarPathJoin(td, (stem + ".jar"));
    writeFile(fp, code);
    const r = sysExec([kt, fp, "-d", jar], "");
    xarSafeUnlink(fp);
    xarSafeUnlink(jar);
    return al_bool((head(r) === 0n));
  }
}

/**
 * Canonical Section 2.1 / 8.2 newtype fixture covering primitive, custom-field, string, heap, affine, refined, and generic
 * newtypes, plus a `&Scores` borrow of a plain heap newtype.
 */
// local
/** @returns {string} */
function xarT21aFixtureSrc() {
  return ("(newtype UserId i64)\n" + "(newtype Price f64 amount)\n" + "(newtype Name str)\n" + "(newtype Scores (vec i64))\n" + "(newtype Buf (!vec i64))\n" + "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n" + "(newtype (Tagged a) a)\n" + "(def add-ids ((a UserId) (b UserId)) -> UserId\n" + "  (make-userid (+ (userid-val a) (userid-val b))))\n" + "(def bump-price ((p Price)) -> f64\n" + "  (f64+ (price-amount p) 1.5))\n" + "(def unwrap-tag ((t (Tagged i64))) -> i64\n" + "  (tagged-val t))\n" + "(def first-score ((s &Scores)) -> i64\n" + "  (if (> (vec-len (scores-val s)) 0) 1 0))\n" + "(def run-nt () -> i64\n" + "  (+ (userid-val (add-ids (make-userid 20) (make-userid 22)))\n" + "     (unwrap-tag (make-tagged 0))))\n");
}

/** Check exact Section 8.2 text expectations and absence of broken `newtype(` calls across all 9 views. */
// local
/** @param {string} py @param {string} js @param {string} ts @param {string} rs @param {string} go @param {string} cpp @param {string} sw @param {string} kt @param {string} erl @returns {boolean} */
function xarT21aTextOk(py, js, ts, rs, go, cpp, sw, kt, erl) {
  const noBroken = ["newtype(", "al_toplevel"];
  return (
    al_truthy(xarT15TestHasList(
      py,
      [
        "from typing import Any, NewType",
        "UserId = NewType(\"UserId\", int)",
        "Price = NewType(\"Price\", float)",
        "UserId("
      ]
    ))
      ? (
        al_truthy(xarT21aHasNone(py, noBroken))
          ? (
            al_truthy(xarT15TestHasList(js, ["@typedef {bigint} UserId", "@typedef {number} Price"]))
              ? (
                al_truthy(xarT21aHasNone(js, noBroken))
                  ? (
                    al_truthy(xarT15TestHasList(
                      ts,
                      [
                        "type UserId = bigint & { readonly __brand: \"UserId\" };",
                        "type Price = number & { readonly __brand: \"Price\" };",
                        "type Tagged<A> = A & { readonly __brand: \"Tagged\" };",
                        "as UserId)",
                        "as bigint)"
                      ]
                    ))
                      ? (
                        al_truthy(xarT21aHasNone(ts, noBroken))
                          ? (
                            al_truthy(xarT15TestHasList(
                              rs,
                              [
                                "#[repr(transparent)]\n#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]\npub struct UserId(pub i64);",
                                "#[repr(transparent)]\n#[derive(Clone, Copy, Debug, PartialEq)]\npub struct Price(pub f64);",
                                "#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq, Eq, Hash)]\npub struct Name(pub String);",
                                "#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq)]\npub struct Scores(pub Vec<i64>);",
                                "#[repr(transparent)]\n#[derive(Debug)]\npub struct Buf(pub Vec<i64>);",
                                "#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq)]\npub struct Tagged<A>(pub A);",
                                "pub fn first_score(s: &Scores) -> i64",
                                "UserId(",
                                ".0"
                              ]
                            ))
                              ? (
                                al_truthy(xarT21aHasNone(rs, noBroken))
                                  ? (
                                    al_truthy(xarT15TestHasList(
                                      go,
                                      [
                                        "type UserId int64",
                                        "type Price float64",
                                        "type Tagged[A any] struct{ Val A }",
                                        "UserId(",
                                        "int64(",
                                        ".Val"
                                      ]
                                    ))
                                      ? (
                                        al_truthy(xarT21aHasNone(go, noBroken))
                                          ? (
                                            al_truthy(xarT15TestHasList(
                                              cpp,
                                              [
                                                "struct UserId { int64_t val; bool operator==(const UserId&) const = default; };",
                                                "struct Price { double amount; bool operator==(const Price&) const = default; };",
                                                "struct Tagged { A val; bool operator==(const Tagged&) const = default; };",
                                                "UserId{",
                                                ".val",
                                                ".amount"
                                              ]
                                            ))
                                              ? (
                                                al_truthy(xarT21aHasNone(cpp, noBroken))
                                                  ? (
                                                    al_truthy(xarT15TestHasList(
                                                      sw,
                                                      [
                                                        "struct UserId: Hashable { var val: Int64 }",
                                                        "struct Price: Equatable { var amount: Double }",
                                                        "struct Tagged<A> { var val: A }",
                                                        "UserId(val: ",
                                                        ".val",
                                                        ".amount"
                                                      ]
                                                    ))
                                                      ? (
                                                        al_truthy(xarT21aHasNone(sw, noBroken))
                                                          ? (
                                                            al_truthy(xarT15TestHasList(
                                                              kt,
                                                              [
                                                                "@JvmInline value class UserId(val `val`: Long)",
                                                                "@JvmInline value class Price(val amount: Double)",
                                                                "@JvmInline value class Tagged<A>(val `val`: A)",
                                                                "UserId(",
                                                                ".`val`",
                                                                ".amount"
                                                              ]
                                                            ))
                                                              ? (
                                                                al_truthy(xarT21aHasNone(kt, noBroken))
                                                                  ? (
                                                                    al_truthy(xarT15TestHasList(
                                                                      erl,
                                                                      ["-opaque userid() :: integer().", "-opaque price() :: float().", "-opaque tagged(A) :: A."]
                                                                    ))
                                                                      ? xarT21aHasNone(erl, noBroken)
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
}

/** Run live toolchain compilation/execution checks on all 9 rendered views + compact verbatim + `->>` mirror. */
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT21aTestRun(td) {
  const src = xarT21aFixtureSrc();
  const py = xarT21aTestRender(src, "py");
  const js = xarT21aTestRender(src, "js");
  const ts = xarT21aTestRender(src, "ts");
  const rs = xarT21aTestRender(src, "rust");
  const go = xarT21aTestRender(src, "go");
  const cpp = xarT21aTestRender(src, "cpp");
  const sw = xarT21aTestRender(src, "swift");
  const kt = xarT21aTestRender(src, "kotlin");
  const erl = xarT21aTestRender(src, "erl");
  const csrc = xarT21aTestRender(src, "compact-src");
  const cast = xarT21aTestRender(src, "compact-ast");
  const txtOk = xarT21aTextOk(py, js, ts, rs, go, cpp, sw, kt, erl);
  const cmpOk = (
    al_truthy(xarT15TestHasList(csrc, ["(newtype UserId i64)", "(make-userid 20)", "(userid-val a)"]))
      ? xarT15TestHasList(cast, ["(newtype userid i64)", "(make-userid 20)", "(userid-val a)"])
      : null
  );
  const thOk = (
    al_truthy(xarThreadBadHeadP("newtype"))
      ? (
        al_truthy(xarThreadBadHeadP("pack-dyn"))
          ? (
            al_truthy(xarThreadBadHeadP("quasiquote"))
              ? (
                al_truthy(xarThreadBadHeadP("unquote"))
                  ? (al_truthy(xarThreadBadHeadP("unquote-splicing")) ? xarThreadBadHeadP("defmacro") : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const pyOk = xarStRunPy(td, "t21a py", py, "print(run_nt())", "42");
  const jsOk = xarStRunJs(td, "t21a js", js, "console.log(runNt().toString());", "42");
  const tsOk = xarT21aCheckTsc(td, "t21a_nt", ts);
  const rsOk = xarStRunRust(td, "t21a_rs", rs, "fn main() { println!(\"{}\", run_nt()); }\n", "42");
  const goOk = xarT21aRunGo(td, "t21ant", go, "fmt.Println(runNt())", "42");
  const cppOk = xarStRunCppOne(
    td,
    "t21a_cpp",
    cpp,
    "#include <iostream>\nint main() { std::cout << run_nt() << \"\\n\"; return 0; }\n",
    "42"
  );
  const erlOk = xarStRunErl(td, "t21a erl", erl, "alien_mod:run_nt()", "42");
  const swOk = (al_truthy(xarStSkBalancedP(sw)) ? xarT21aCheckSwift(td, "t21a_nt", sw) : null);
  const ktOk = (al_truthy(xarStSkBalancedP(kt)) ? xarT21aCheckKotlin(td, "t21a_nt", kt) : null);
  const allOk = (
    al_truthy(txtOk)
      ? (
        al_truthy(cmpOk)
          ? (
            al_truthy(thOk)
              ? (
                al_truthy(pyOk)
                  ? (
                    al_truthy(jsOk)
                      ? (
                        al_truthy(tsOk)
                          ? (
                            al_truthy(rsOk)
                              ? (
                                al_truthy(goOk)
                                  ? (al_truthy(cppOk) ? (al_truthy(erlOk) ? (al_truthy(swOk) ? ktOk : null) : null) : null)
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
  return xarStReport(
    "t21a-newtype-all-targets",
    allOk,
    (
      al_truthy(allOk)
        ? "all 9 targets + compact verbatim + Rust derives + Go u.Val + Kotlin value class + live toolchain checks ok"
        : ("txt=" + al_str(txtOk) + " cmp=" + al_str(cmpOk) + " th=" + al_str(thOk) + " py=" + al_str(pyOk) + " js=" + al_str(jsOk) + " ts=" + al_str(tsOk) + " rs=" + al_str(rsOk) + " go=" + al_str(goOk) + " cpp=" + al_str(cppOk) + " erl=" + al_str(erlOk) + " sw=" + al_str(swOk) + " kt=" + al_str(ktOk))
    )
  );
}

