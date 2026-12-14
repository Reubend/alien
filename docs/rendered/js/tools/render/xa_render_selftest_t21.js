// [Alien pure view (js) | 14 fns, 0 structs | 7 effectful]
// effects: sys-exec=4
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}

/** Fixture exercising every Section 3.5 borrow parameter type across all 10 targets. */
// local
/** @returns {string} */
function xarT21bAllTypesSrc() {
  return ("(struct Pt (x i64))\n" + "(struct Buf (raw i64))\n" + "(def- sum-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n" + "(def rd ((v (&vec i64)) (pts (&vec Pt)) (m (&map str i64)) (p &i64-vec) (u &u8-vec) (i32v &i32-vec)\n" + "         (f64v &f64-vec) (f32v &f32-vec) (s &strbuf) (r (&record (:k i64))) (b &Buf)) -> i64\n" + "  (+ (len v) (+ (sum-i64 p 0) (len pts))))\n" + "(def caller () -> i64\n" + "  (let* (((p !i64-vec) (i64-vec-from-list '(1 2 3))))\n" + "    (sum-i64 p 1)))\n");
}

/** Self-contained runnable fixture exercising borrowed `&vec`, `&i64-vec`, re-lending, slice indexing, and `par-let`. */
// local
/** @returns {string} */
function xarT21bLiveSrc() {
  return ("(def- pick-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-ref p 0) (i64-vec-ref p i)))\n" + "(def- relend-slice ((p &i64-vec) (v (&vec i64))) -> i64\n" + "  (+ (pick-i64 p 2) (vec-ref v 1)))\n" + "(def run-bor () -> i64\n" + "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n" + "         ((v (!vec i64)) (vec 7 8)))\n" + "    (par-let ((a (relend-slice p v)) (c (pick-i64 p 1)))\n" + "      (+ a c))))\n");
}

/**
 * Rust-specific live fixture verifying `i64-vec-sum`, negative literal/runtime slice indices, `match` binder
 * shadowing of a borrowed param, `&Buf` lending, re-lending, and `par-let` under `rustc`.
 */
// local
/** @returns {string} */
function xarT21bRustExtraSrc() {
  return ("(struct Buf (tag i64))\n" + "(data OptVec (NoVec) (OneVec (v i64-vec)))\n" + "(def- sum-slice ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n" + "(def- last-el ((p &i64-vec)) -> i64 (i64-vec-ref p -1))\n" + "(def- shadow-match ((p &i64-vec) (o OptVec)) -> i64\n" + "  (match o ((OneVec p) (sum-slice p -1)) (NoVec (sum-slice p 0))))\n" + "(def- relend-buf ((p &i64-vec) (b &Buf)) -> i64 (+ (sum-slice p -1) (match b ((Buf tag) tag))))\n" + "(def run-rs-bor () -> i64\n" + "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n" + "         (q (i64-vec-make 2 4))\n" + "         (b (make-buf 5)))\n" + "    (par-let ((a (relend-buf p b))\n" + "              (c (last-el p))\n" + "              (d (shadow-match p (OneVec q))))\n" + "      (+ a (+ c d)))))\n");
}

/** Go-runnable live fixture using `len` / `i64-vec-len` + re-lending + `par-let` (`alLen` returns typed `int64` in Go). */
// local
/** @returns {string} */
function xarT21bGoLiveSrc() {
  return ("(def- len-slice ((p &i64-vec)) -> i64 (i64-vec-len p))\n" + "(def- relend-go ((p &i64-vec) (v (&vec i64))) -> i64 (+ (len-slice p) (len v)))\n" + "(def run-go-bor ((p !i64-vec) (v (!vec i64))) -> i64\n" + "  (par-let ((a (relend-go p v)) (c (len-slice p)))\n" + "    (+ a c)))\n");
}

/** Check Python, TypeScript, Rust, and C++20 rendered text for every Section 3.5 borrow spelling. */
// local
/** @param {string} py @param {string} ts @param {string} rs @param {string} cpp @returns {boolean} */
function xarT21bChkPrimary(py, ts, rs, cpp) {
  return (
    al_truthy(xarHasAll(
      py,
      "from collections.abc import Mapping, Sequence",
      "v: Sequence[int]",
      "pts: Sequence[Pt]",
      "m: Mapping[str, int]",
      "p: Sequence[int]",
      "u: Sequence[int]",
      "i32v: Sequence[int]",
      "f64v: Sequence[float]",
      "f32v: Sequence[float]",
      "s: Strbuf",
      "b: Buf"
    ))
      ? (
        al_truthy(xarHasAll(
          ts,
          "v: readonly bigint[]",
          "pts: readonly Pt[]",
          "m: ReadonlyMap<string, bigint>",
          "p: readonly bigint[]",
          "u: Readonly<Uint8Array>",
          "i32v: Readonly<Int32Array>",
          "f64v: Readonly<Float64Array>",
          "f32v: Readonly<Float32Array>",
          "s: Readonly<Strbuf>",
          "Readonly<AlRecord<{ \":k\": bigint }>>",
          "b: Readonly<Buf>"
        ))
          ? (
            al_truthy(xarHasAll(
              rs,
              "v: &[i64]",
              "pts: &[Pt]",
              "m: &HashMap<String, i64>",
              "p: &[i64]",
              "u: &[u8]",
              "i32v: &[i32]",
              "f64v: &[f64]",
              "f32v: &[f32]",
              "s: &Strbuf",
              "r: &HashMap<Val, Val> /* record {",
              "b: &Buf",
              "al_vec_ref(p, i)",
              "fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64)",
              "sum_i64(p, 0)",
              "sum_i64(&p, 1)"
            ))
              ? xarHasAll(
                cpp,
                "const std::vector<int64_t>& v",
                "const std::vector<Pt>& pts",
                "const std::unordered_map<std::string, int64_t>& m",
                "const std::vector<int64_t>& p",
                "const std::vector<uint8_t>& u",
                "const std::vector<int32_t>& i32v",
                "const std::vector<double>& f64v",
                "const std::vector<float>& f32v",
                "const Strbuf& s",
                "const AlMap& /* record {",
                "const Buf& b"
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Check Go, Swift, Kotlin, Erlang, and compact rendered text for every Section 3.5 borrow spelling. */
// local
/** @param {string} goS @param {string} sw @param {string} kt @param {string} erl @param {string} cpt @returns {boolean} */
function xarT21bChkSecondary(goS, sw, kt, erl, cpt) {
  return (
    al_truthy(xarHasAll(
      goS,
      "// &borrow:",
      "v []int64",
      "pts []Pt",
      "m map[string]int64",
      "p []int64",
      "u []uint8",
      "i32v []int32",
      "f64v []float64",
      "f32v []float32",
      "s Strbuf",
      "r map[any]any /* record {",
      "b Buf"
    ))
      ? (
        al_truthy(xarHasAll(
          sw,
          "_ v: [Int64]",
          "_ pts: [Pt]",
          "_ m: [String: Int64]",
          "_ p: [Int64]",
          "_ u: [UInt8]",
          "_ i32v: [Int32]",
          "_ f64v: [Double]",
          "_ f32v: [Float]",
          "_ s: Strbuf",
          "_ b: Buf"
        ))
          ? (
            al_truthy(xarHasAll(
              kt,
              "v: List<Long>",
              "pts: List<Pt>",
              "m: Map<String, Long>",
              "p: LongArray",
              "u: ByteArray",
              "i32v: IntArray",
              "f64v: DoubleArray",
              "f32v: FloatArray",
              "s: Strbuf",
              "b: Buf"
            ))
              ? (
                al_truthy(xarHasAll(
                  erl,
                  "% &borrow:",
                  "list(integer())",
                  "list(pt())",
                  "#{string() => integer()}",
                  "list(float())",
                  "strbuf()",
                  "buf()"
                ))
                  ? (
                    al_truthy(xarHasAll(
                      cpt,
                      "(&vec i64)",
                      "(&vec Pt)",
                      "(&map str i64)",
                      "&i64-vec",
                      "&u8-vec",
                      "&i32-vec",
                      "&f64-vec",
                      "&f32-vec",
                      "&strbuf",
                      "(&record (:k i64))",
                      "&Buf"
                    ))
                      ? al_bool((!(head(xarParseLisp(cpt)) === null)))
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

/** Compile and run the live C++20 borrow fixture under `g++ -std=c++20`, or emit `[SKIP]` if absent. */
// local
/** @param {string} cpp @param {string} want @caps (!io !fs !exec) @returns {boolean} */
function xarT21bRunCpp(td, cpp, want) {
  const gp = xarWhichCached("g++", td);
  if (al_equal(gp, "")) {
    xarSkip("g++", "t21b-borrows g++ -std=c++20", (td + "/x"));
    return true;
  } else {
    const src = xarPathJoin(td, "t21b_bor.cpp");
    const exe = xarPathJoin(td, "t21b_bor_cpp");
    const drv = "\n#include <iostream>\nint main() { std::cout << run_bor() << \"\\n\"; return 0; }\n";
    const _w = writeFile(src, (cpp + drv));
    const cr = sysExec([gp, "-std=c++20", "-O1", "-o", exe, src], "");
    xarSafeUnlink(src);
    if ((!(head(cr) === 0n))) {
      print(("  t21b-borrows g++: " + xarTrim(nth(2n, cr))));
      return null;
    } else {
      const rr = sysExec([exe], "");
      xarSafeUnlink(exe);
      if (((head(rr) === 0n) && al_equal(xarTrim(head(tail(rr))), want))) {
        return true;
      } else {
        print(("  t21b-borrows cpp run: got=" + xarTrim(head(tail(rr))) + " want=" + want));
        return null;
      }
    }
  }
}

/** C++20 fixture whose borrowed element types carry their own record/length comments inside template arguments. */
// local
/** @returns {string} */
function xarT21bCppNestedSrc() {
  return ("(def- mk-k ((k i64)) -> (record (:k i64)) (map ':k k))\n" + "(def- nrec ((rs (&vec (record (:k i64))))) -> i64 (+ (len rs) (get (vec-ref rs 0) ':k)))\n" + "(def- nrec1 ((r (&record (:k i64)))) -> i64 (get r ':k))\n" + "(def- nopt ((os (&vec (? (record (:k i64)))))) -> i64 (len os))\n" + "(def- nlen ((vv (&vec (vec i64 3)))) -> i64 (len vv))\n" + "(def- nkey ((m (&map (record (:k i64)) i64))) -> i64 (len m))\n" + "(def- nfns ((fs (&vec (fn ((record (:k i64))) i64)))) -> i64 (len fs))\n" + "(def- nfix ((v (&vec i64 3))) -> i64 (len v))\n" + "(def run-bor () -> i64\n" + "  (let* (((rs (vec (record (:k i64)))) (vec (mk-k 5) (mk-k 6))))\n" + "    (+ (nrec rs) (nrec1 (mk-k 3)))))\n");
}

/**
 * A borrowed C++20 parameter is `const T&` around the whole type: the `&` goes before a top-level trailing comment
 * only, never into a nested `std::vector<AlMap / * record * />` argument (which formed `std::vector<AlMap&>`).
 */
// local
/** @caps (!io !fs !exec) @returns {boolean} */
function xarT21bChkCppNested(td) {
  const src = xarT21bCppNestedSrc();
  const cpp = xarStMRs(src, tail(xarParseLisp(src)), "cpp", null);
  const shapeOk = (
    al_truthy(xarHasAll(
      cpp,
      "const std::vector<AlMap /* record {:k: int64_t} */>& rs",
      "const AlMap& /* record {:k: int64_t} */ r",
      "const std::vector<std::optional<AlMap /* record {:k: int64_t} */>>& os",
      "const std::vector<std::vector<int64_t> /* len=3 */>& vv",
      "const std::unordered_map<AlMap /* record {:k: int64_t} */, int64_t>& m",
      "const std::vector<std::function<int64_t(AlMap /* record {:k: int64_t} */)>>& fs",
      "const std::vector<int64_t>& /* len=3 */ v"
    ))
      ? (
        al_bool((!(al_truthy(xarStrContainsP(cpp, "AlMap& /* record {:k: int64_t} */>"))))) &&
        (
          al_bool((!(al_truthy(xarStrContainsP(cpp, "AlMap& /* record {:k: int64_t} */)"))))) &&
          al_bool((!(al_truthy(xarStrContainsP(cpp, "int64_t>& /* len=3 */>")))))
        )
      )
      : null
  );
  if ((!al_truthy(shapeOk))) {
    print("  t21b-borrows cpp nested: a borrow `&` landed inside a template argument");
  }
  return (al_truthy(shapeOk) ? xarT21bRunCpp(td, cpp, "10") : null);
}

/**
 * Verify singleton symbol types and JSDoc docblocks containing `* /`, `/ *`, `opt/ * /bin`, `/ * / * /`, and `/ ** / * /`
 * are sanitized across Rust, Go, C++20, JS, and TS and pass live toolchains (`rustc`, `gofmt`, `g++`, `node`).
 */
// local
/** @caps (!io !fs !exec) @returns {boolean} */
function xarT21bChkSymCmt(td) {
  const src = (";; path opt/*/bin and a/*/ globalThis.pwned = 1; //\n" + "(def sym-cmt ((a '|a*/b|) (b '|c/*d|) (c '|opt/*/bin|) (d '|/*/*/|) (e '|/**/*/|) (f '|/*/|) (g '|*/*|)) -> '|opt/*/bin| c)\n" + "(def run-bor () -> i64 (if (equal (sym-cmt '|a*/b| '|c/*d| '|opt/*/bin| '|/*/*/| '|/**/*/| '|/*/| '|*/*|) '|opt/*/bin|) 10 0))\n");
  const forms = tail(xarParseLisp(src));
  const rs = xarStMRs(src, forms, "rust", null);
  const goS = xarStMRs(src, forms, "go", null);
  const cpp = xarStMRs(src, forms, "cpp", null);
  const js = xarStMRs(src, forms, "js", null);
  const ts = xarStMRs(src, forms, "ts", null);
  const txtOk = (
    al_truthy(xarHasAll(
      rs,
      "Symbol /* 'a* /b */",
      "Symbol /* 'c/ *d */",
      "Symbol /* 'opt/ * /bin */",
      "Symbol /* '/ * / * / */",
      "Symbol /* '/ ** / * / */",
      "Symbol /* '/ * / */",
      "Symbol /* '* / * */"
    ))
      ? (
        al_truthy(xarHasAll(goS, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */"))
          ? (
            al_truthy(xarHasAll(cpp, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */"))
              ? (
                al_truthy(xarHasAll(js, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"))
                  ? (
                    al_truthy(xarHasAll(ts, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"))
                      ? (
                        al_bool((!(al_truthy(xarStrContainsP(rs, "'a*/b"))))) &&
                        (
                          al_bool((!(al_truthy(xarStrContainsP(rs, "'c/*d"))))) &&
                          (
                            al_bool((!(al_truthy(xarStrContainsP(rs, "opt/ */bin"))))) &&
                            (
                              al_bool((!(al_truthy(xarStrContainsP(js, "opt/ */bin"))))) &&
                              (
                                al_bool((!(al_truthy(xarStrContainsP(js, "a/ */"))))) &&
                                al_bool((!(al_truthy(xarStrContainsP(ts, "opt/ */bin")))))
                              )
                            )
                          )
                        )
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
  const fJs = xarPathJoin(td, "t21b_symcmt.js");
  const _wj = writeFile(fJs, js);
  const jsOk = (() => {
    const [ok, _e] = xarValidateJs(fJs);
    return ok;
  })();
  const _uj = xarSafeUnlink(fJs);
  const fGo = xarPathJoin(td, "t21b_symcmt.go");
  const _wg = writeFile(fGo, goS);
  const gfOk = (() => {
    const [ok, _e] = xarValidateGo(fGo);
    return ok;
  })();
  const _ug = xarSafeUnlink(fGo);
  const cppOk = xarT21bRunCpp(td, cpp, "10");
  const rsPre = "type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n";
  const rsOk = xarT18StRunRust(td, "t21b_symcmt", rsPre, rs, "fn main() { println!(\"{}\", run_bor()); }\n", "10");
  return (
    al_truthy(txtOk)
      ? (al_truthy(jsOk) ? (al_truthy(gfOk) ? (al_truthy(cppOk) ? rsOk : null) : null) : null)
      : null
  );
}

/**
 * Verify record-field key comments containing overlapping `/ *`/`* /` (such as `:p/ * /q`, `:/ * / * /`, `:/ ** / * /`, `:* / *`)
 * use the 1-byte advance in `xar-cpp-sanitize-comment` across Rust, Go, C++20, Swift, and Kotlin and pass live toolchains.
 */
// local
/** @caps (!io !fs !exec) @returns {boolean} */
function xarT21bChkRecCmt(td) {
  const src = ("(def rec-cmt ((r (record (|:p/*/q| i64) (|:/*/*/| i64) (|:/**/*/| i64) (|:*/*| i64)))) -> i64 10)\n" + "(def run-bor () -> i64 10)\n");
  const forms = tail(xarParseLisp(src));
  const rs = xarStMRs(src, forms, "rust", null);
  const goS = xarStMRs(src, forms, "go", null);
  const cpp = xarStMRs(src, forms, "cpp", null);
  const sw = xarStMRs(src, forms, "swift", null);
  const kt = xarStMRs(src, forms, "kotlin", null);
  const unitOk = (
    al_equal(xarCppSanitizeComment(":p/*/q", true), ":p/ * /q") &&
    (
      al_equal(xarCppSanitizeComment(":/*/*/", true), ":/ * / * /") &&
      (
        al_equal(xarCppSanitizeComment(":/**/*/", true), ":/ ** / * /") &&
        al_equal(xarCppSanitizeComment(":*/*", true), ":* / *")
      )
    )
  );
  const txtOk = (
    al_truthy(unitOk)
      ? (
        al_truthy(xarHasAll(rs, ":p/ * /q: i64", ":* / *: i64", ":* /: i64"))
          ? (
            al_truthy(xarHasAll(goS, ":p/ * /q int64", ":* / * int64", ":* / int64"))
              ? (
                al_truthy(xarHasAll(cpp, ":p/ * /q: int64_t", ":* / *: int64_t", ":* /: int64_t"))
                  ? (
                    al_truthy(xarHasAll(sw, ":p/ * /q: Int64", ":* / *: Int64", ":* /: Int64"))
                      ? (
                        al_truthy(xarHasAll(kt, ":p/ * /q: Long", ":* / *: Long", ":* /: Long"))
                          ? (
                            al_bool((!(al_truthy(xarStrContainsP(rs, ":p/ */q"))))) &&
                            (
                              al_bool((!(al_truthy(xarStrContainsP(goS, ":p/ */q"))))) &&
                              (
                                al_bool((!(al_truthy(xarStrContainsP(cpp, ":p/ */q"))))) &&
                                (
                                  al_bool((!(al_truthy(xarStrContainsP(sw, ":p/ */q"))))) &&
                                  al_bool((!(al_truthy(xarStrContainsP(kt, ":p/ */q")))))
                                )
                              )
                            )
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
  const fGo = xarPathJoin(td, "t21b_reccmt.go");
  const _wg = writeFile(fGo, goS);
  const gfOk = (() => {
    const [ok, _e] = xarValidateGo(fGo);
    return ok;
  })();
  const _ug = xarSafeUnlink(fGo);
  const cppOk = xarT21bRunCpp(td, cpp, "10");
  const rsPre = "use std::collections::HashMap;\n#[derive(Clone, Eq, PartialEq, Hash)] struct Val;\n";
  const rsOk = xarT18StRunRust(td, "t21b_reccmt", rsPre, rs, "fn main() { println!(\"{}\", run_bor()); }\n", "10");
  return (al_truthy(txtOk) ? (al_truthy(gfOk) ? (al_truthy(cppOk) ? rsOk : null) : null) : null);
}

/** Syntax/type-check the live Swift and Kotlin borrow views when their optional compilers exist, else emit `[SKIP]`. */
// local
/** @param {string} sw @param {string} kt @caps (!io !fs !exec) @returns {boolean} */
function xarT21bCheckSwiftKotlin(td, sw, kt) {
  const swb = xarWhichCached("swiftc", td);
  const swOk = (
    al_equal(swb, "")
      ? (() => {
        xarSkip("swiftc", "t21b-borrows swiftc", (td + "/x"));
        return true;
      })()
      : (() => {
        const p = xarPathJoin(td, "t21b_bor.swift");
        const _w = writeFile(p, sw);
        const r = sysExec([swb, "-typecheck", p], "");
        xarSafeUnlink(p);
        return al_bool((head(r) === 0n));
      })()
  );
  const ktb = xarWhichCached("kotlinc", td);
  const ktOk = (
    al_equal(ktb, "")
      ? (() => {
        xarSkip("kotlinc", "t21b-borrows kotlinc", (td + "/x"));
        return true;
      })()
      : (() => {
        const p = xarPathJoin(td, "t21b_bor.kt");
        const jar = xarPathJoin(td, "t21b_bor.jar");
        const _w = writeFile(p, kt);
        const r = sysExec([ktb, p, "-d", jar], "");
        xarSafeUnlink(p);
        xarSafeUnlink(jar);
        return al_bool((head(r) === 0n));
      })()
  );
  return (al_truthy(swOk) ? ktOk : null);
}

/** Run live host toolchain checks on the rendered borrow views (`python3`, `node`, `tsc`, `rustc`, `g++`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`). */
// local
/** @param {string} py @param {string} js @param {string} ts @param {string} rs @param {string} cpp @param {string} goS @param {string} erl @param {string} sw @param {string} kt @caps (!io !fs !exec) @returns {boolean} */
function xarT21bCheckToolchains(td, py, js, ts, rs, cpp, goS, erl, sw, kt) {
  const pyOk = xarT18StRunPy(td, "t21b-borrows", py, "print(run_bor())", "48", true);
  const fJs = xarPathJoin(td, "t21b_bor.js");
  const _wj = writeFile(fJs, js);
  const jsOk = (() => {
    const [ok, _e] = xarValidateJs(fJs);
    return ok;
  })();
  const _uj = xarSafeUnlink(fJs);
  const tsOk = (() => {
    const [ok, _e] = xarT15TestCheckTsc(td, "t21b_bor", ts);
    return ok;
  })();
  const rsTail = "fn main() { println!(\"{}\", run_bor()); }\n";
  const rsOk = xarT18StRunRust(td, "t21b_bor", "", rs, rsTail, "48");
  const rsxSrc = xarT21bRustExtraSrc();
  const rsxOut = xarStMRs(rsxSrc, tail(xarParseLisp(rsxSrc)), "rust", null);
  const rsxOk = (
    al_truthy(xarHasAll(rsxOut, "sum_slice(&p_2, -1)", "al_vec_ref(p, -1)"))
      ? xarT18StRunRust(
        td,
        "t21b_bor_extra",
        "",
        rsxOut,
        "fn main() { println!(\"{}\", run_rs_bor()); }\n",
        "67"
      )
      : null
  );
  const cppOk = xarT21bRunCpp(td, cpp, "48");
  const fGo = xarPathJoin(td, "t21b_bor.go");
  const _wg = writeFile(fGo, goS);
  const gfOk = (() => {
    const [ok, _e] = xarValidateGo(fGo);
    return ok;
  })();
  const _ug = xarSafeUnlink(fGo);
  const goxSrc = xarT21bGoLiveSrc();
  const goxOut = xarStMRs(goxSrc, tail(xarParseLisp(goxSrc)), "go", null);
  const goOk = (
    al_truthy(gfOk)
      ? xarT18StRunGo(
        td,
        "t21bbor",
        goxOut,
        "fmt.Println(runGoBor([]int64{10, 20, 30}, []int64{7, 8}))",
        "8"
      )
      : null
  );
  const fErl = xarPathJoin(td, "alien_mod.erl");
  const _we = writeFile(fErl, erl);
  const erlOk = (() => {
    const [ok, _e] = xarValidateErl(fErl, td);
    return ok;
  })();
  const _ue = xarSafeUnlink(fErl);
  const skOk = xarT21bCheckSwiftKotlin(td, sw, kt);
  const ok = (
    al_truthy(pyOk)
      ? (
        al_truthy(jsOk)
          ? (
            al_truthy(tsOk)
              ? (
                al_truthy(rsOk)
                  ? (
                    al_truthy(rsxOk)
                      ? (al_truthy(cppOk) ? (al_truthy(goOk) ? (al_truthy(erlOk) ? skOk : null) : null) : null)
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
  if ((!al_truthy(ok))) {
    print(("  t21b-borrows tc flags: py=" + al_str(pyOk) + " js=" + al_str(jsOk) + " ts=" + al_str(tsOk) + " rs=" + al_str(rsOk) + " rsx=" + al_str(rsxOk) + " cpp=" + al_str(cppOk) + " gf=" + al_str(gfOk) + " go=" + al_str(goOk) + " erl=" + al_str(erlOk) + " sk=" + al_str(skOk)));
  }
  return ok;
}

/**
 * Wave-T21 Pillar B render check: idiomatic `&T` borrow views across all 9 targets, exact compact round-trip,
 * and live toolchain verification (`rustc`, `g++ -std=c++20`, `tsc`, `python3`, `node`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
 */
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarStT18cBorrows(td) {
  const sa = xarT21bAllTypesSrc();
  const fa = tail(xarParseLisp(sa));
  const py = xarStMRs(sa, fa, "py", null);
  const ts = xarStMRs(sa, fa, "ts", null);
  const rs = xarStMRs(sa, fa, "rust", null);
  const cpp = xarStMRs(sa, fa, "cpp", null);
  const goS = xarStMRs(sa, fa, "go", null);
  const sw = xarStMRs(sa, fa, "swift", null);
  const kt = xarStMRs(sa, fa, "kotlin", null);
  const erl = xarStMRs(sa, fa, "erl", null);
  const cpt = xarStMRcmpSrc(sa, fa, new Map());
  const pOk = xarT21bChkPrimary(py, ts, rs, cpp);
  const sOk = xarT21bChkSecondary(goS, sw, kt, erl, cpt);
  const sl = xarT21bLiveSrc();
  const fl = tail(xarParseLisp(sl));
  const tcOk = xarT21bCheckToolchains(td, xarStMRs(sl, fl, "py", null), xarStMRs(sl, fl, "js", null), xarStMRs(sl, fl, "ts", null), xarStMRs(sl, fl, "rust", null), xarStMRs(sl, fl, "cpp", null), xarStMRs(sl, fl, "go", null), xarStMRs(sl, fl, "erl", null), xarStMRs(sl, fl, "swift", null), xarStMRs(sl, fl, "kotlin", null));
  const nestOk = xarT21bChkCppNested(td);
  const scmtOk = xarT21bChkSymCmt(td);
  const rcmtOk = xarT21bChkRecCmt(td);
  const ok = (
    al_truthy(pOk)
      ? (
        al_truthy(sOk)
          ? (al_truthy(tcOk) ? (al_truthy(nestOk) ? (al_truthy(scmtOk) ? rcmtOk : null) : null) : null)
          : null
      )
      : null
  );
  return xarStReport(
    "t21b-borrow-views (9 views + compact + live toolchains)",
    ok,
    (
      al_truthy(ok)
        ? "all 9 idiomatic &T views, compact round-trip, Rust &arg/re-lend/slice-idx, nested C++ const&, sym-cmt/rec-cmt sanitize, and live toolchains OK"
        : ("primary=" + al_str(pOk) + " secondary=" + al_str(sOk) + " toolchains=" + al_str(tcOk) + " cpp-nested=" + al_str(nestOk) + " sym-cmt=" + al_str(scmtOk) + " rec-cmt=" + al_str(rcmtOk))
    )
  );
}

