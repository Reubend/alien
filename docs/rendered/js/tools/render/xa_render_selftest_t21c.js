// [Alien pure view (js) | 11 fns, 0 structs | 9 effectful]
// effects: sys-exec=8
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function _alVecMax(v) {
  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;
  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;
  if (v instanceof Uint8Array) return 268435456;
  return -1;
}
function alVecAppend(a, b) {
  const maxLen = _alVecMax(a);
  if (maxLen < 0) throw new TypeError("vec-append: expected vector");
  if (_alVecMax(b) < 0 || a.constructor !== b.constructor) throw new TypeError("vec-append: vector family mismatch");
  if (a.length + b.length > maxLen) throw new RangeError("vector size limit exceeded");
  if (Array.isArray(a)) return [...a, ...b];
  const out = new a.constructor(a.length + b.length);
  out.set(a, 0); out.set(b, a.length); return out;
}
function alVecPush(v, x) {
  const maxLen = _alVecMax(v);
  if (maxLen < 0) throw new TypeError("vec-push: expected vector");
  if (Array.isArray(v)) {
    if (v.length >= maxLen) throw new RangeError("vector size limit exceeded");
    return [...v, x];
  }
  let elem;
  if (v instanceof Float64Array) {
    if (typeof x !== "number" && typeof x !== "bigint") throw new TypeError("f64-vec: expected number");
    elem = Number(x);
  } else if (v instanceof Float32Array) {
    if (typeof x !== "number" && typeof x !== "bigint") throw new TypeError("f32-vec: expected number");
    elem = Math.fround(Number(x));
  } else if (v instanceof Int32Array) {
    if (typeof x !== "bigint" || x < -2147483648n || x > 2147483647n) throw new RangeError("i32 out of range");
    elem = Number(x);
  } else {
    if (typeof x !== "bigint" || x < 0n || x > 255n) throw new RangeError("u8 out of range");
    elem = Number(x);
  }
  if (v.length >= maxLen) throw new RangeError("vector size limit exceeded");
  const out = new v.constructor(v.length + 1);
  out.set(v, 0); out[v.length] = elem; return out;
}
function alVecPushI64(v, x) {
  if (!Array.isArray(v)) throw new TypeError("vec-push: expected i64-vec");
  if (typeof x !== "bigint" || x < -9223372036854775808n || x > 9223372036854775807n) throw new RangeError("i64 out of range");
  if (v.length >= 33554432) throw new RangeError("vector size limit exceeded");
  return [...v, x];
}
function alVecSub(v, lo, hi) {
  if (_alVecMax(v) < 0) throw new TypeError("vec-sub: expected vector");
  if (typeof lo !== "bigint" || typeof hi !== "bigint") throw new TypeError("index must be an integer");
  const i = Number(lo), j = Number(hi);
  if (i < 0 || j < i || j > v.length) throw new RangeError("Index out of bounds");
  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));
}
function alVecTake(v, k) { return alVecSub(v, 0n, k); }
function alVecDrop(v, k) {
  if (_alVecMax(v) < 0) throw new TypeError("vec-drop: expected vector");
  return alVecSub(v, k, BigInt(v.length));
}
function alVecTail(v) {
  if (_alVecMax(v) < 0) throw new TypeError("vec-tail: expected vector");
  return alVecSub(v, 1n, BigInt(v.length));
}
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

/** Check that no internal `__xar_t21_vecop` marker leaked into rendered output. */
// local
/** @param {string} out @returns {boolean} */
function xarT21StCleanP(out) {
  return (
    al_bool((al_len(out) > 0n)) &&
    al_bool((!(al_truthy(xarStrContainsP(out, "__xar_t21_vecop")))))
  );
}

/** Build the six-family compound-length and six-builtin Alien fixture rendered across all 10 targets. */
// local
/** @returns {string} */
function xarT21StFixtureSrc() {
  return ("(def (join-vec M N) ((a (vec i64 M)) (b (vec i64 N))) -> (vec i64 (+ M N))\n" + "  (vec-append a b))\n" + "(def (push-i64 N) ((v (i64-vec N)) (x i64)) -> (i64-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (push-f64 N) ((v (f64-vec N)) (x f64)) -> (f64-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (push-f32 N) ((v (f32-vec N)) (x f64)) -> (f32-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (push-i32 N) ((v (i32-vec N)) (x i64)) -> (i32-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (push-u8 N) ((v (u8-vec N)) (x i64)) -> (u8-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (join-u8 M N) ((a (u8-vec M)) (b (u8-vec N))) -> (u8-vec (+ M N))\n" + "  (vec-append a b))\n" + "(def (slice-i64 N) ((v (i64-vec N)) (lo i64) (hi i64)) -> i64-vec\n" + "  (vec-sub v lo hi))\n" + "(def (take-f64 N) ((v (f64-vec N)) (k i64)) -> f64-vec\n" + "  (vec-take v k))\n" + "(def (drop-i32 N) ((v (i32-vec N)) (k i64)) -> i32-vec\n" + "  (vec-drop v k))\n" + "(def (tail-u8 N) ((v (u8-vec (+ N 1)))) -> (u8-vec N)\n" + "  (vec-tail v))\n" + "(def (double-len N) ((v (f64-vec (* 2 N)))) -> (f64-vec (- (* 2 N) 1))\n" + "  (vec-tail v))\n" + "(def (bor-join M N) ((a (&f64-vec M)) (b (&f64-vec N))) -> (f64-vec (+ M N))\n" + "  (vec-append a b))\n");
}

/** Verify all 10 targets render compound linear lengths and six-family checked helpers with zero marker leaks. */
// local
/** @caps !try @returns {boolean} */
function xarT21StAllTargets() {
  const src = xarT21StFixtureSrc();
  const [okPy, py] = xarT15TestTryRender(src, "py");
  const [okJs, js] = xarT15TestTryRender(src, "js");
  const [okTs, ts] = xarT15TestTryRender(src, "ts");
  const [okRs, rs] = xarT15TestTryRender(src, "rust");
  const [okGo, go] = xarT15TestTryRender(src, "go");
  const [okCpp, cpp] = xarT15TestTryRender(src, "cpp");
  const [okErl, erl] = xarT15TestTryRender(src, "erl");
  const [okSw, sw] = xarT15TestTryRender(src, "swift");
  const [okKt, kt] = xarT15TestTryRender(src, "kotlin");
  const [okCmp, cmp] = xarT15TestTryRender(src, "compact");
  return (
    al_truthy(okPy)
      ? (
        al_truthy(xarT21StCleanP(py))
          ? (
            al_truthy(xarT15TestHasList(
              py,
              [
                "from typing import",
                "Annotated",
                "Sequence[float]",
                "Annotated[Sequence[float], \"M\"]",
                "\"(+ M N)\"",
                "\"(- (* 2 N) 1)\"",
                "al_vec_append(",
                "al_i64_vec_push(",
                "al_f64_vec_push(",
                "al_f32_vec_push(",
                "al_i32_vec_push(",
                "al_u8_vec_push(",
                "al_vec_sub(",
                "al_vec_take(",
                "al_vec_drop(",
                "al_vec_tail("
              ]
            ))
              ? (
                al_truthy(okJs)
                  ? (
                    al_truthy(xarT21StCleanP(js))
                      ? (
                        al_truthy(xarT15TestHasList(
                          js,
                          [
                            "alVecAppend(",
                            "alVecPushI64(",
                            "alVecPush(",
                            "alVecSub(",
                            "alVecTake(",
                            "alVecDrop(",
                            "alVecTail("
                          ]
                        ))
                          ? (
                            al_truthy(okTs)
                              ? (
                                al_truthy(xarT21StCleanP(ts))
                                  ? (
                                    al_truthy(xarT15TestHasList(
                                      ts,
                                      [
                                        "/* len=(+ M N) */",
                                        "/* len=(* 2 N) */",
                                        "/* len=(- (* 2 N) 1) */",
                                        "Readonly<Float64Array> /* len=M */",
                                        "alVecAppend(",
                                        "alVecPushI64(",
                                        "alVecPush(",
                                        "alVecSub("
                                      ]
                                    ))
                                      ? (
                                        (!(al_truthy(xarStrContainsP(ts, "function joinVec<"))))
                                          ? (
                                            al_truthy(okRs)
                                              ? (
                                                al_truthy(xarT21StCleanP(rs))
                                                  ? (
                                                    al_truthy(xarT15TestHasList(
                                                      rs,
                                                      [
                                                        "/* len=(+ M N) */",
                                                        "/* len=(* 2 N) */",
                                                        "al_vec_append(a, b)",
                                                        "al_vec_append(",
                                                        "al_vec_append_u8(",
                                                        "al_vec_push(",
                                                        "al_vec_push_i32(",
                                                        "al_vec_push_u8(",
                                                        "al_vec_push_f32(",
                                                        "al_vec_sub(",
                                                        "al_vec_take(",
                                                        "al_vec_drop(",
                                                        "al_vec_tail("
                                                      ]
                                                    ))
                                                      ? (
                                                        (!(al_truthy(xarStrContainsP(rs, "fn join_vec<"))))
                                                          ? (
                                                            al_truthy(okGo)
                                                              ? (
                                                                al_truthy(xarT21StCleanP(go))
                                                                  ? (
                                                                    al_truthy(xarT15TestHasList(
                                                                      go,
                                                                      [
                                                                        "/* len=(+ M N) */",
                                                                        "/* len=(* 2 N) */",
                                                                        "alVecAppend(",
                                                                        "alVecPush(",
                                                                        "alVecPushI32(",
                                                                        "alVecPushU8(",
                                                                        "alVecPushF32(",
                                                                        "alVecSub(",
                                                                        "alVecTake(",
                                                                        "alVecDrop(",
                                                                        "alVecTail("
                                                                      ]
                                                                    ))
                                                                      ? (
                                                                        (!(al_truthy(xarStrContainsP(go, "func joinVec["))))
                                                                          ? (
                                                                            al_truthy(okCpp)
                                                                              ? (
                                                                                al_truthy(xarT21StCleanP(cpp))
                                                                                  ? (
                                                                                    al_truthy(xarT15TestHasList(
                                                                                      cpp,
                                                                                      [
                                                                                        "/* len=(+ M N) */",
                                                                                        "/* len=(* 2 N) */",
                                                                                        "al_vec_append(",
                                                                                        "al_vec_push(",
                                                                                        "al_vec_sub(",
                                                                                        "al_vec_take(",
                                                                                        "al_vec_drop(",
                                                                                        "al_vec_tail("
                                                                                      ]
                                                                                    ))
                                                                                      ? (
                                                                                        al_truthy(okErl)
                                                                                          ? (
                                                                                            al_truthy(xarT21StCleanP(erl))
                                                                                              ? (
                                                                                                al_truthy(xarT15TestHasList(
                                                                                                  erl,
                                                                                                  [
                                                                                                    "al_vec_append(",
                                                                                                    "al_vec_append_u8(",
                                                                                                    "al_i64_vec_push(",
                                                                                                    "al_f64_vec_push(",
                                                                                                    "al_f32_vec_push(",
                                                                                                    "al_i32_vec_push(",
                                                                                                    "al_u8_vec_push(",
                                                                                                    "al_vec_sub(",
                                                                                                    "al_vec_take(",
                                                                                                    "al_vec_drop(",
                                                                                                    "al_vec_tail("
                                                                                                  ]
                                                                                                ))
                                                                                                  ? (
                                                                                                    al_truthy(okSw)
                                                                                                      ? (
                                                                                                        al_truthy(xarT21StCleanP(sw))
                                                                                                          ? (
                                                                                                            al_truthy(xarT15TestHasList(
                                                                                                              sw,
                                                                                                              [
                                                                                                                "/* len=(+ M N) */",
                                                                                                                "alVecAppend(",
                                                                                                                "alVecPush(",
                                                                                                                "alVecPushI32(",
                                                                                                                "alVecPushU8(",
                                                                                                                "alVecPushF32(",
                                                                                                                "alVecSub(",
                                                                                                                "alVecTake(",
                                                                                                                "alVecDrop(",
                                                                                                                "alVecTail("
                                                                                                              ]
                                                                                                            ))
                                                                                                              ? (
                                                                                                                (!(al_truthy(xarStrContainsP(sw, "func joinVec<"))))
                                                                                                                  ? (
                                                                                                                    al_truthy(okKt)
                                                                                                                      ? (
                                                                                                                        al_truthy(xarT21StCleanP(kt))
                                                                                                                          ? (
                                                                                                                            al_truthy(xarT15TestHasList(
                                                                                                                              kt,
                                                                                                                              [
                                                                                                                                "/* len=(+ M N) */",
                                                                                                                                "alVecAppend(",
                                                                                                                                "alVecPush(",
                                                                                                                                "alVecSub(",
                                                                                                                                "alVecTake(",
                                                                                                                                "alVecDrop(",
                                                                                                                                "alVecTail("
                                                                                                                              ]
                                                                                                                            ))
                                                                                                                              ? (
                                                                                                                                (!(al_truthy(xarStrContainsP(kt, "fun <M"))))
                                                                                                                                  ? (
                                                                                                                                    al_truthy(okCmp)
                                                                                                                                      ? xarT15TestHasList(
                                                                                                                                        cmp,
                                                                                                                                        [
                                                                                                                                          "(vec i64 (+ M N))",
                                                                                                                                          "(f64-vec (- (* 2 N) 1))",
                                                                                                                                          "(vec-append a b)",
                                                                                                                                          "(vec-push v x)",
                                                                                                                                          "(vec-sub v lo hi)",
                                                                                                                                          "(vec-take v k)",
                                                                                                                                          "(vec-drop v k)",
                                                                                                                                          "(vec-tail v)"
                                                                                                                                        ]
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

/** Execute rendered Python fixture and verify all six families, fresh results, and checked range/bounds/type traps. */
// local
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT21StRunPy(td) {
  const [ok, py] = xarT15TestTryRender(xarT21StFixtureSrc(), "py");
  if ((!al_truthy(ok))) {
    return null;
  } else {
    const tail_2 = ("def _tr(f):\n" + "    try: f(); return 'NOERR'\n" + "    except Exception as e: return type(e).__name__\n" + "r1 = join_vec([1, 2], [3])\n" + "r2 = push_i64([10, 20], 30)\n" + "r3 = push_f64([1.5], 2)\n" + "r4 = push_f32([1.0], 0.1)\n" + "r5 = push_i32([1], -2147483648)\n" + "r6 = push_u8([0], 255)\n" + "r7 = slice_i64([10, 20, 30, 40], 1, 3)\n" + "r8 = take_f64([1.0, 2.0, 3.0], 2)\n" + "r9 = drop_i32([1, 2, 3], 1)\n" + "r10 = tail_u8([9, 8, 7])\n" + "e_u8 = _tr(lambda: push_u8([1], 256))\n" + "e_i32 = _tr(lambda: push_i32([1], 2147483648))\n" + "e_i64 = _tr(lambda: push_i64([1], 1 << 63))\n" + "e_neg = _tr(lambda: slice_i64([1, 2], -1, 1))\n" + "e_bool = _tr(lambda: slice_i64([1, 2], True, 2))\n" + "e_empty = _tr(lambda: tail_u8([]))\n" + "e_kind = _tr(lambda: join_vec(42, [1]))\n" + "print(f'{r1}|{r2}|{r3}|{len(r4)}|{r4[1] != 0.1}|{r5}|{r6}|{r7}|{r8}|{r9}|{r10}|{e_u8}|{e_i32}|{e_i64}|{e_neg}|{e_bool}|{e_empty}|{e_kind}')\n");
    return xarStRunPy(
      td,
      "t21c-py",
      py,
      tail_2,
      "[1, 2, 3]|[10, 20, 30]|[1.5, 2.0]|2|True|[1, -2147483648]|[0, 255]|[20, 30]|[1.0, 2.0]|[2, 3]|[8, 7]|ValueError|ValueError|ValueError|IndexError|TypeError|IndexError|TypeError"
    );
  }
}

/** Execute rendered JS fixture in Node and verify TypedArray family preservation, fresh copies, and checked traps. */
// local
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT21StRunJs(td) {
  const nb = xarWhichCached("node", (td + "/x"));
  if (al_equal(nb, "")) {
    xarSkip("node", "t21c js run", (td + "/x"));
    return true;
  } else {
    const [ok, js] = xarT15TestTryRender(xarT21StFixtureSrc(), "js");
    if ((!al_truthy(ok))) {
      return null;
    } else {
      const tail_2 = ("function _tr(f) { try { f(); return 'NOERR'; } catch (e) { return e.name; } }\n" + "const a = new Uint8Array([1, 2]), b = new Uint8Array([3, 4]);\n" + "const u = joinU8(a, b);\n" + "const f64 = pushF64(new Float64Array([1.5]), 2n);\n" + "const f32 = pushF32(new Float32Array([1.0]), 0.1);\n" + "const i32 = pushI32(new Int32Array([5]), 2147483647n);\n" + "const i64 = pushI64([10n], 20n);\n" + "const sl = takeF64(f64, 1n);\n" + "sl[0] = 99.0;\n" + "const fresh = f64[0] === 1.5;\n" + "const tl = tailU8(u);\n" + "const eFam = _tr(() => alVecAppend(new Float64Array([1]), new Int32Array([1])));\n" + "const eU8 = _tr(() => pushU8(a, 256n));\n" + "const eI32 = _tr(() => pushI32(i32, -2147483649n));\n" + "const eI64 = _tr(() => pushI64(i64, 1n << 63n));\n" + "const eNeg = _tr(() => sliceI64([1n, 2n], -1n, 1n));\n" + "const eEmpty = _tr(() => tailU8(new Uint8Array([])));\n" + "console.log([u instanceof Uint8Array, f64 instanceof Float64Array, f32 instanceof Float32Array, i32 instanceof Int32Array, fresh, Array.from(tl).join(','), eFam, eU8, eI32, eI64, eNeg, eEmpty].join('|'));\n");
      const fp = xarPathJoin(td, "t21c_js.mjs");
      const _w = writeFile(fp, (js + "\n" + tail_2));
      const r = sysExec([nb, fp], "");
      const _u = xarSafeUnlink(fp);
      const want = "true|true|true|true|true|2,3,4|TypeError|RangeError|RangeError|RangeError|RangeError|RangeError";
      if (((head(r) === 0n) && al_equal(xarTrim(head(tail(r))), want))) {
        return true;
      } else {
        print(("  t21c js run: rc=" + al_str(head(r)) + " out=" + xarTrim(head(tail(r))) + " err=" + xarTrim(nth(2n, r))));
        return null;
      }
    }
  }
}

/** Build and execute rendered Go fixture (`go vet` + `go build`), verifying all six families and checked panics. */
// local
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT21StRunGo(td) {
  const gob = xarWhichCached("go", (td + "/x"));
  if (al_equal(gob, "")) {
    xarSkip("go", "t21c go build+run", (td + "/x"));
    return true;
  } else {
    const [ok, go] = xarT15TestTryRender(xarT21StFixtureSrc(), "go");
    if ((!al_truthy(ok))) {
      return null;
    } else {
      const dir = xarPathJoin(td, "t21c_go");
      const _mk = sysMkdir(dir);
      const pos = stringFind(go, "package alien\n", 0n);
      const view = (
        (pos >= 0n)
          ? (al_sub(go, 0n, pos) + "package main\n" + al_sub(go, al_wrap((pos + 14n)), al_len(go)))
          : go
      );
      const drv = ("package main\nimport \"fmt\"\n" + "func traps(f func()) (ok bool) { defer func() { if recover() != nil { ok = true } }(); f(); return false }\n" + "func main() {\n" + "\tu := joinU8([]uint8{1, 2}, []uint8{3})\n" + "\tp := pushU8(u, 255)\n" + "\ts := sliceI64([]int64{10, 20, 30}, 1, 3)\n" + "\ttl := tailU8(u)\n" + "\tpi32 := pushI32([]int32{1}, 2147483647)\n" + "\tpf32 := pushF32([]float32{1.0}, 2.5)\n" + "\teU8 := traps(func() { pushU8(u, 256) })\n" + "\teI32 := traps(func() { pushI32(pi32, 2147483648) })\n" + "\teOob := traps(func() { sliceI64([]int64{1, 2}, -1, 1) })\n" + "\teEmp := traps(func() { tailU8([]uint8{}) })\n" + "\tfmt.Printf(\"%d|%d|%v|%v|%d|%.1f|%v|%v|%v|%v\\n\", len(p), p[3], s, tl, pi32[1], pf32[1], eU8, eI32, eOob, eEmp)\n" + "}\n");
      const _m = writeFile(xarPathJoin(dir, "go.mod"), "module t21c\n\ngo 1.21\n");
      const _v = writeFile(xarPathJoin(dir, "view.go"), view);
      const _d = writeFile(xarPathJoin(dir, "driver_main.go"), drv);
      const sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin";
      const r = sysExec(["/bin/sh", "-c", sh, "_", gob, dir], "");
      const _rm = sysExec(["/bin/rm", "-rf", "--", dir], "");
      const want = "4|255|[20 30]|[2 3]|2147483647|2.5|true|true|true|true";
      if (((head(r) === 0n) && al_equal(xarTrim(head(tail(r))), want))) {
        return true;
      } else {
        print(("  t21c go run: rc=" + al_str(head(r)) + " out=" + xarTrim(head(tail(r))) + " err=" + xarTrim(nth(2n, r))));
        return null;
      }
    }
  }
}

/** Compile and execute rendered C++20 fixture via `g++ -std=c++20`, verifying all six families and checked exceptions. */
// local
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT21StRunCpp(td) {
  const gpp = xarWhichCached("g++", (td + "/x"));
  if (al_equal(gpp, "")) {
    xarSkip("g++", "t21c cpp build+run", (td + "/x"));
    return true;
  } else {
    const [ok, cpp] = xarT15TestTryRender(xarT21StFixtureSrc(), "cpp");
    if ((!al_truthy(ok))) {
      return null;
    } else {
      const srcP = xarPathJoin(td, "t21c_cpp.cpp");
      const binP = xarPathJoin(td, "t21c_cpp_bin");
      const drv = ("\n#include <iostream>\n" + "template <typename F> static bool traps(F f) { try { f(); return false; } catch (const std::exception&) { return true; } }\n" + "int main() {\n" + "  auto u = join_u8(std::vector<uint8_t>{1, 2}, std::vector<uint8_t>{3});\n" + "  auto p = push_u8(u, int64_t{255});\n" + "  auto s = slice_i64(std::vector<int64_t>{10, 20, 30}, 1, 3);\n" + "  auto tl = tail_u8(u);\n" + "  auto pi32 = push_i32(std::vector<int32_t>{1}, int64_t{2147483647});\n" + "  auto pf32 = push_f32(std::vector<float>{1.0f}, 2.5);\n" + "  bool eU8 = traps([&]{ (void)push_u8(u, int64_t{256}); });\n" + "  bool eI32 = traps([&]{ (void)push_i32(pi32, int64_t{2147483648LL}); });\n" + "  bool eOob = traps([&]{ (void)slice_i64(std::vector<int64_t>{1, 2}, -1, 1); });\n" + "  bool eEmp = traps([&]{ (void)tail_u8(std::vector<uint8_t>{}); });\n" + "  std::cout << p.size() << '|' << int(p[3]) << '|' << s[0] << ',' << s[1] << '|' << int(tl[0]) << ',' << int(tl[1]) << '|' << pi32[1] << '|' << pf32[1] << '|' << eU8 << '|' << eI32 << '|' << eOob << '|' << eEmp << '\\n';\n" + "  return 0;\n}\n");
      const _w = writeFile(srcP, (cpp + drv));
      const cr = sysExec([gpp, "-std=c++20", "-O0", "-o", binP, srcP], "");
      const _u1 = xarSafeUnlink(srcP);
      if ((!(head(cr) === 0n))) {
        print(("  t21c cpp compile: " + xarTrim(nth(2n, cr))));
        return null;
      } else {
        const rr = sysExec([binP], "");
        const _u2 = xarSafeUnlink(binP);
        const want = "4|255|20,30|2,3|2147483647|2.5|1|1|1|1";
        if (((head(rr) === 0n) && al_equal(xarTrim(head(tail(rr))), want))) {
          return true;
        } else {
          print(("  t21c cpp run: got=" + xarTrim(head(tail(rr))) + " want=" + want));
          return null;
        }
      }
    }
  }
}

/** Verify every non-compact target fails closed with exact `render: <op> on <fam> is not supported in <target>`. */
// local
/** @param {string} src @param {string} expectPfx @caps (!io !try) @returns {boolean} */
function xarT21StFailClosedOne(src, expectPfx, langs) {
  if ((langs === null)) {
    return true;
  } else {
    const lang = head(langs);
    const [ok, msg] = xarT15TestTryRender(src, lang);
    const want = (expectPfx + " is not supported in " + lang);
    if (((!al_truthy(ok)) && al_truthy(xarStrContainsP(msg, want)))) {
      return xarT21StFailClosedOne(src, expectPfx, tail(langs));
    } else {
      print(("  t21c fail-closed [" + lang + "]: ok=" + al_str(ok) + " got=" + msg + " want=" + want));
      return null;
    }
  }
}

/** Test fail-closed diagnostics for unknown family, mismatched families, and non-vector operand, plus shadowing. */
// local
/** @caps (!io !try) @returns {boolean} */
function xarT21StFailClosedAndShadow() {
  const langs = ["py", "js", "ts", "rust", "go", "cpp", "erl", "swift", "kotlin"];
  const okUnkP = xarT21StFailClosedOne("(def f (v) (vec-push v 1))\n", "render: vec-push on unknown", langs);
  const okUnkA = xarT21StFailClosedOne("(def f (a b) (vec-append a b))\n", "render: vec-append on unknown", langs);
  const okUnkS = xarT21StFailClosedOne("(def f (v) (vec-sub v 0 1))\n", "render: vec-sub on unknown", langs);
  const okMis = xarT21StFailClosedOne("(def f ((a (vec i64)) (b i64-vec)) (vec-append a b))\n", "render: vec-append on vec and i64-vec", langs);
  const okNonv = xarT21StFailClosedOne("(def f ((n i64)) (vec-tail n))\n", "render: vec-tail on i64", langs);
  const shadowSrc = ("(def vec-push ((v i64) (x i64)) -> i64 (+ v x))\n" + "(def use-top ((a i64)) -> i64 (vec-push a 1))\n" + "(def use-loc ((x i64)) -> i64 (let ((vec-tail (lambda ((n i64)) -> i64 n))) (funcall vec-tail x)))\n");
  const [okShPy, shPy] = xarT15TestTryRender(shadowSrc, "py");
  const [okShGo, shGo] = xarT15TestTryRender(shadowSrc, "go");
  const [okCmpUnk, cmpUnk] = xarT15TestTryRender("(def f (v) (vec-push v 1))\n", "compact");
  return (
    al_truthy(okUnkP)
      ? (
        al_truthy(okUnkA)
          ? (
            al_truthy(okUnkS)
              ? (
                al_truthy(okMis)
                  ? (
                    al_truthy(okNonv)
                      ? (
                        al_truthy(okShPy)
                          ? (
                            al_truthy(xarT21StCleanP(shPy))
                              ? (
                                (!(al_truthy(xarStrContainsP(shPy, "al_vec_push("))))
                                  ? (
                                    al_truthy(okShGo)
                                      ? (
                                        al_truthy(xarT21StCleanP(shGo))
                                          ? (
                                            (!(al_truthy(xarStrContainsP(shGo, "alVecPush("))))
                                              ? (al_truthy(okCmpUnk) ? xarStrContainsP(cmpUnk, "(vec-push v 1)") : null)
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

/** Run optional `tsc --noEmit --strict` and `rustc` checks on rendered TS/Rust views (`[SKIP]` when absent). */
// local
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT21StRunOptTools(td) {
  const src = xarT21StFixtureSrc();
  const [okTs, ts] = xarT15TestTryRender(src, "ts");
  const [okRs, rs] = xarT15TestTryRender(src, "rust");
  const tsc = xarWhichCached("tsc", td);
  const okTsc = (al_equal(tsc, "") ? (() => {
    xarSkip("tsc", "t21c ts tsc --noEmit --strict", (td + "/x"));
    return true;
  })() : ((!al_truthy(okTs)) ? null : (() => {
    const tp = xarPathJoin(td, "t21c_strict.ts");
    const _w = writeFile(tp, ts);
    const r = sysExec([tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", tp], "");
    const _u = xarSafeUnlink(tp);
    if ((head(r) === 0n)) {
      return true;
    } else {
      print(("  t21c tsc: " + xarTrim(head(tail(r))) + " " + xarTrim(nth(2n, r))));
      return null;
    }
  })()));
  const rc = xarWhichCached("rustc", td);
  const okRc = (al_equal(rc, "") ? (() => {
    xarSkip("rustc", "t21c rust check", (td + "/x"));
    return true;
  })() : ((!al_truthy(okRs)) ? null : (() => {
    const rp = xarPathJoin(td, "t21c_rs.rs");
    const bp = xarPathJoin(td, "t21c_rs_bin");
    const tail_2 = "\nfn main() { let u = join_u8(vec![1, 2], vec![3]); let p = push_u8(u, 255); println!(\"{}|{:?}\", p.len(), p); }\n";
    const _w = writeFile(rp, (rs + tail_2));
    const cr = sysExec([rc, "--edition=2021", "-o", bp, rp], "");
    const _u1 = xarSafeUnlink(rp);
    if ((!(head(cr) === 0n))) {
      print(("  t21c rustc: " + xarTrim(nth(2n, cr))));
      return null;
    } else {
      const rr = sysExec([bp], "");
      const _u2 = xarSafeUnlink(bp);
      if (((head(rr) === 0n) && al_equal(xarTrim(head(tail(rr))), "4|[1, 2, 3, 255]"))) {
        return true;
      } else {
        print(("  t21c rust run: " + xarTrim(head(tail(rr)))));
        return null;
      }
    }
  })()));
  return (al_truthy(okTsc) ? okRc : null);
}

/** Run all Wave-T21 Pillar C renderer self-tests (10 targets, live execution, fail-closed diagnostics, shadowing). */
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarStT21c(td) {
  const okAll = xarT21StAllTargets();
  const okPy = xarT21StRunPy(td);
  const okJs = xarT21StRunJs(td);
  const okGo = xarT21StRunGo(td);
  const okCpp = xarT21StRunCpp(td);
  const okOpt = xarT21StRunOptTools(td);
  const okFc = xarT21StFailClosedAndShadow();
  const allOk = (
    al_truthy(okAll)
      ? (
        al_truthy(okPy)
          ? (
            al_truthy(okJs)
              ? (al_truthy(okGo) ? (al_truthy(okCpp) ? (al_truthy(okOpt) ? okFc : null) : null) : null)
              : null
          )
          : null
      )
      : null
  );
  return xarStReport(
    "t21c-linear-vecn-and-six-family-builtins",
    allOk,
    "10 targets compound lengths, 6-family checked helpers (py/js/go/cpp live + opt tsc/rustc), fail-closed diagnostics, shadowing"
  );
}

