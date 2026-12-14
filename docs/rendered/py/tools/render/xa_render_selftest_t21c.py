# [Alien pure view (python) | 11 fns, 0 structs | 9 effectful]
# effects: sys-exec=8
from __future__ import annotations
from collections.abc import Sequence
def _al_vec_append_max(a, b, max_len):
    if not isinstance(a, list) or not isinstance(b, list): raise TypeError("vec-append: expected vector")
    if len(a) + len(b) > max_len: raise IndexError("vector size limit exceeded")
    return [*a, *b]
def al_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)
def al_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected vector")
    if len(v) >= 33554432: raise IndexError("vector size limit exceeded")
    return [*v, x]
def al_i64_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected i64-vec")
    if type(x) is not int or x < -(1 << 63) or x > (1 << 63) - 1: raise ValueError("i64 out of range")
    if len(v) >= 33554432: raise IndexError("vector size limit exceeded")
    return [*v, x]
def al_f64_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected f64-vec")
    if type(x) not in (int, float): raise TypeError("f64-vec: expected number")
    if len(v) >= 33554432: raise IndexError("vector size limit exceeded")
    return [*v, float(x)]
def al_f32_vec_push(v, x):
    import math, struct
    if not isinstance(v, list): raise TypeError("vec-push: expected f32-vec")
    if type(x) not in (int, float): raise TypeError("f32-vec: expected number")
    fx = float(x)
    try: fx = struct.unpack("f", struct.pack("f", fx))[0]
    except OverflowError: fx = math.copysign(float("inf"), fx)
    if len(v) >= 134217724: raise IndexError("vector size limit exceeded")
    return [*v, fx]
def al_i32_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected i32-vec")
    if type(x) is not int or x < -2147483648 or x > 2147483647: raise ValueError("i32 out of range")
    if len(v) >= 134217724: raise IndexError("vector size limit exceeded")
    return [*v, x]
def al_u8_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected u8-vec")
    if type(x) is not int or x < 0 or x > 255: raise ValueError("u8 out of range")
    if len(v) >= 268435456: raise IndexError("vector size limit exceeded")
    return [*v, x]
def al_vec_sub(v, lo, hi):
    if not isinstance(v, list): raise TypeError("vec-sub: expected vector")
    if type(lo) is not int or type(hi) is not int: raise TypeError("vec-sub: expected integer bounds")
    if lo < 0 or hi < lo or hi > len(v): raise IndexError("Index out of bounds")
    return v[lo:hi]
def al_vec_take(v, k):
    if not isinstance(v, list): raise TypeError("vec-take: expected vector")
    if type(k) is not int: raise TypeError("vec-take: expected integer")
    return al_vec_sub(v, 0, k)
def al_vec_drop(v, k):
    if not isinstance(v, list): raise TypeError("vec-drop: expected vector")
    if type(k) is not int: raise TypeError("vec-drop: expected integer")
    return al_vec_sub(v, k, len(v))
def al_vec_tail(v):
    if not isinstance(v, list): raise TypeError("vec-tail: expected vector")
    return al_vec_sub(v, 1, len(v))
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Check that no internal `__xar_t21_vecop` marker leaked into rendered output.
# local
def xar_t21_st_clean_p(out: str) -> bool:
    return (
        al_bool((al_len(out) > 0)) and
        al_bool((not al_truthy(xar_str_contains_p(out, "__xar_t21_vecop"))))
    )

# Build the six-family compound-length and six-builtin Alien fixture rendered across all 10 targets.
# local
def xar_t21_st_fixture_src() -> str:
    return ("(def (join-vec M N) ((a (vec i64 M)) (b (vec i64 N))) -> (vec i64 (+ M N))\n" + "  (vec-append a b))\n" + "(def (push-i64 N) ((v (i64-vec N)) (x i64)) -> (i64-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (push-f64 N) ((v (f64-vec N)) (x f64)) -> (f64-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (push-f32 N) ((v (f32-vec N)) (x f64)) -> (f32-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (push-i32 N) ((v (i32-vec N)) (x i64)) -> (i32-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (push-u8 N) ((v (u8-vec N)) (x i64)) -> (u8-vec (+ N 1))\n" + "  (vec-push v x))\n" + "(def (join-u8 M N) ((a (u8-vec M)) (b (u8-vec N))) -> (u8-vec (+ M N))\n" + "  (vec-append a b))\n" + "(def (slice-i64 N) ((v (i64-vec N)) (lo i64) (hi i64)) -> i64-vec\n" + "  (vec-sub v lo hi))\n" + "(def (take-f64 N) ((v (f64-vec N)) (k i64)) -> f64-vec\n" + "  (vec-take v k))\n" + "(def (drop-i32 N) ((v (i32-vec N)) (k i64)) -> i32-vec\n" + "  (vec-drop v k))\n" + "(def (tail-u8 N) ((v (u8-vec (+ N 1)))) -> (u8-vec N)\n" + "  (vec-tail v))\n" + "(def (double-len N) ((v (f64-vec (* 2 N)))) -> (f64-vec (- (* 2 N) 1))\n" + "  (vec-tail v))\n" + "(def (bor-join M N) ((a (&f64-vec M)) (b (&f64-vec N))) -> (f64-vec (+ M N))\n" + "  (vec-append a b))\n")

# Verify all 10 targets render compound linear lengths and six-family checked helpers with zero marker leaks.
# local
# !caps: !try
def xar_t21_st_all_targets() -> bool:
    src = xar_t21_st_fixture_src()
    ok_py, py = xar_t15_test_try_render(src, "py")
    ok_js, js = xar_t15_test_try_render(src, "js")
    ok_ts, ts = xar_t15_test_try_render(src, "ts")
    ok_rs, rs = xar_t15_test_try_render(src, "rust")
    ok_go, go = xar_t15_test_try_render(src, "go")
    ok_cpp, cpp = xar_t15_test_try_render(src, "cpp")
    ok_erl, erl = xar_t15_test_try_render(src, "erl")
    ok_sw, sw = xar_t15_test_try_render(src, "swift")
    ok_kt, kt = xar_t15_test_try_render(src, "kotlin")
    ok_cmp, cmp = xar_t15_test_try_render(src, "compact")
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (
                                                                                                                        (
                                                                                                                            (
                                                                                                                                (
                                                                                                                                    (
                                                                                                                                        xar_t15_test_has_list(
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
                                                                                                                                        if al_truthy(ok_cmp)
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if (not al_truthy(xar_str_contains_p(kt, "fun <M")))
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if al_truthy(xar_t15_test_has_list(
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
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if al_truthy(xar_t21_st_clean_p(kt))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if al_truthy(ok_kt)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if (not al_truthy(xar_str_contains_p(sw, "func joinVec<")))
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_truthy(xar_t15_test_has_list(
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
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_truthy(xar_t21_st_clean_p(sw))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy(ok_sw)
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_truthy(xar_t15_test_has_list(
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
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(xar_t21_st_clean_p(erl))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(ok_erl)
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(xar_t15_test_has_list(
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
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xar_t21_st_clean_p(cpp))
                                                                                    else None
                                                                                )
                                                                                if al_truthy(ok_cpp)
                                                                                else None
                                                                            )
                                                                            if (not al_truthy(xar_str_contains_p(go, "func joinVec[")))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xar_t15_test_has_list(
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
                                                                        else None
                                                                    )
                                                                    if al_truthy(xar_t21_st_clean_p(go))
                                                                    else None
                                                                )
                                                                if al_truthy(ok_go)
                                                                else None
                                                            )
                                                            if (not al_truthy(xar_str_contains_p(rs, "fn join_vec<")))
                                                            else None
                                                        )
                                                        if al_truthy(xar_t15_test_has_list(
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
                                                        else None
                                                    )
                                                    if al_truthy(xar_t21_st_clean_p(rs))
                                                    else None
                                                )
                                                if al_truthy(ok_rs)
                                                else None
                                            )
                                            if (not al_truthy(xar_str_contains_p(ts, "function joinVec<")))
                                            else None
                                        )
                                        if al_truthy(xar_t15_test_has_list(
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
                                        else None
                                    )
                                    if al_truthy(xar_t21_st_clean_p(ts))
                                    else None
                                )
                                if al_truthy(ok_ts)
                                else None
                            )
                            if al_truthy(xar_t15_test_has_list(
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
                            else None
                        )
                        if al_truthy(xar_t21_st_clean_p(js))
                        else None
                    )
                    if al_truthy(ok_js)
                    else None
                )
                if al_truthy(xar_t15_test_has_list(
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
                else None
            )
            if al_truthy(xar_t21_st_clean_p(py))
            else None
        )
        if al_truthy(ok_py)
        else None
    )

# Execute rendered Python fixture and verify all six families, fresh results, and checked range/bounds/type traps.
# local
# !caps: (!io !fs !exec !try)
def xar_t21_st_run_py(td) -> bool:
    ok, py = xar_t15_test_try_render(xar_t21_st_fixture_src(), "py")
    if (not al_truthy(ok)):
        return None
    else:
        tail_2 = ("def _tr(f):\n" + "    try: f(); return 'NOERR'\n" + "    except Exception as e: return type(e).__name__\n" + "r1 = join_vec([1, 2], [3])\n" + "r2 = push_i64([10, 20], 30)\n" + "r3 = push_f64([1.5], 2)\n" + "r4 = push_f32([1.0], 0.1)\n" + "r5 = push_i32([1], -2147483648)\n" + "r6 = push_u8([0], 255)\n" + "r7 = slice_i64([10, 20, 30, 40], 1, 3)\n" + "r8 = take_f64([1.0, 2.0, 3.0], 2)\n" + "r9 = drop_i32([1, 2, 3], 1)\n" + "r10 = tail_u8([9, 8, 7])\n" + "e_u8 = _tr(lambda: push_u8([1], 256))\n" + "e_i32 = _tr(lambda: push_i32([1], 2147483648))\n" + "e_i64 = _tr(lambda: push_i64([1], 1 << 63))\n" + "e_neg = _tr(lambda: slice_i64([1, 2], -1, 1))\n" + "e_bool = _tr(lambda: slice_i64([1, 2], True, 2))\n" + "e_empty = _tr(lambda: tail_u8([]))\n" + "e_kind = _tr(lambda: join_vec(42, [1]))\n" + "print(f'{r1}|{r2}|{r3}|{len(r4)}|{r4[1] != 0.1}|{r5}|{r6}|{r7}|{r8}|{r9}|{r10}|{e_u8}|{e_i32}|{e_i64}|{e_neg}|{e_bool}|{e_empty}|{e_kind}')\n")
        return xar_st_run_py(
            td,
            "t21c-py",
            py,
            tail_2,
            "[1, 2, 3]|[10, 20, 30]|[1.5, 2.0]|2|True|[1, -2147483648]|[0, 255]|[20, 30]|[1.0, 2.0]|[2, 3]|[8, 7]|ValueError|ValueError|ValueError|IndexError|TypeError|IndexError|TypeError"
        )

# Execute rendered JS fixture in Node and verify TypedArray family preservation, fresh copies, and checked traps.
# local
# !caps: (!io !fs !exec !try)
def xar_t21_st_run_js(td) -> bool:
    nb = xar_which_cached("node", (td + "/x"))
    if al_equal(nb, ""):
        xar_skip("node", "t21c js run", (td + "/x"))
        return True
    else:
        ok, js = xar_t15_test_try_render(xar_t21_st_fixture_src(), "js")
        if (not al_truthy(ok)):
            return None
        else:
            tail_2 = ("function _tr(f) { try { f(); return 'NOERR'; } catch (e) { return e.name; } }\n" + "const a = new Uint8Array([1, 2]), b = new Uint8Array([3, 4]);\n" + "const u = joinU8(a, b);\n" + "const f64 = pushF64(new Float64Array([1.5]), 2n);\n" + "const f32 = pushF32(new Float32Array([1.0]), 0.1);\n" + "const i32 = pushI32(new Int32Array([5]), 2147483647n);\n" + "const i64 = pushI64([10n], 20n);\n" + "const sl = takeF64(f64, 1n);\n" + "sl[0] = 99.0;\n" + "const fresh = f64[0] === 1.5;\n" + "const tl = tailU8(u);\n" + "const eFam = _tr(() => alVecAppend(new Float64Array([1]), new Int32Array([1])));\n" + "const eU8 = _tr(() => pushU8(a, 256n));\n" + "const eI32 = _tr(() => pushI32(i32, -2147483649n));\n" + "const eI64 = _tr(() => pushI64(i64, 1n << 63n));\n" + "const eNeg = _tr(() => sliceI64([1n, 2n], -1n, 1n));\n" + "const eEmpty = _tr(() => tailU8(new Uint8Array([])));\n" + "console.log([u instanceof Uint8Array, f64 instanceof Float64Array, f32 instanceof Float32Array, i32 instanceof Int32Array, fresh, Array.from(tl).join(','), eFam, eU8, eI32, eI64, eNeg, eEmpty].join('|'));\n")
            fp = xar_path_join(td, "t21c_js.mjs")
            _w = write_file(fp, (js + "\n" + tail_2))
            r = sys_exec([nb, fp], "")
            _u = xar_safe_unlink(fp)
            want = "true|true|true|true|true|2,3,4|TypeError|RangeError|RangeError|RangeError|RangeError|RangeError"
            if (al_num_eq(head(r), 0) and al_equal(xar_trim(head(tail(r))), want)):
                return True
            else:
                print(("  t21c js run: rc=" + str(head(r)) + " out=" + xar_trim(head(tail(r))) + " err=" + xar_trim(nth(2, r))))
                return None

# Build and execute rendered Go fixture (`go vet` + `go build`), verifying all six families and checked panics.
# local
# !caps: (!io !fs !exec !try)
def xar_t21_st_run_go(td) -> bool:
    gob = xar_which_cached("go", (td + "/x"))
    if al_equal(gob, ""):
        xar_skip("go", "t21c go build+run", (td + "/x"))
        return True
    else:
        ok, go = xar_t15_test_try_render(xar_t21_st_fixture_src(), "go")
        if (not al_truthy(ok)):
            return None
        else:
            dir = xar_path_join(td, "t21c_go")
            _mk = sys_mkdir(dir)
            pos = string_find(go, "package alien\n", 0)
            view = (
                (al_sub(go, 0, pos) + "package main\n" + al_sub(go, al_wrap((pos + 14)), al_len(go)))
                if (pos >= 0)
                else go
            )
            drv = ("package main\nimport \"fmt\"\n" + "func traps(f func()) (ok bool) { defer func() { if recover() != nil { ok = true } }(); f(); return false }\n" + "func main() {\n" + "\tu := joinU8([]uint8{1, 2}, []uint8{3})\n" + "\tp := pushU8(u, 255)\n" + "\ts := sliceI64([]int64{10, 20, 30}, 1, 3)\n" + "\ttl := tailU8(u)\n" + "\tpi32 := pushI32([]int32{1}, 2147483647)\n" + "\tpf32 := pushF32([]float32{1.0}, 2.5)\n" + "\teU8 := traps(func() { pushU8(u, 256) })\n" + "\teI32 := traps(func() { pushI32(pi32, 2147483648) })\n" + "\teOob := traps(func() { sliceI64([]int64{1, 2}, -1, 1) })\n" + "\teEmp := traps(func() { tailU8([]uint8{}) })\n" + "\tfmt.Printf(\"%d|%d|%v|%v|%d|%.1f|%v|%v|%v|%v\\n\", len(p), p[3], s, tl, pi32[1], pf32[1], eU8, eI32, eOob, eEmp)\n" + "}\n")
            _m = write_file(xar_path_join(dir, "go.mod"), "module t21c\n\ngo 1.21\n")
            _v = write_file(xar_path_join(dir, "view.go"), view)
            _d = write_file(xar_path_join(dir, "driver_main.go"), drv)
            sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin"
            r = sys_exec(["/bin/sh", "-c", sh, "_", gob, dir], "")
            _rm = sys_exec(["/bin/rm", "-rf", "--", dir], "")
            want = "4|255|[20 30]|[2 3]|2147483647|2.5|true|true|true|true"
            if (al_num_eq(head(r), 0) and al_equal(xar_trim(head(tail(r))), want)):
                return True
            else:
                print(("  t21c go run: rc=" + str(head(r)) + " out=" + xar_trim(head(tail(r))) + " err=" + xar_trim(nth(2, r))))
                return None

# Compile and execute rendered C++20 fixture via `g++ -std=c++20`, verifying all six families and checked exceptions.
# local
# !caps: (!io !fs !exec !try)
def xar_t21_st_run_cpp(td) -> bool:
    gpp = xar_which_cached("g++", (td + "/x"))
    if al_equal(gpp, ""):
        xar_skip("g++", "t21c cpp build+run", (td + "/x"))
        return True
    else:
        ok, cpp = xar_t15_test_try_render(xar_t21_st_fixture_src(), "cpp")
        if (not al_truthy(ok)):
            return None
        else:
            src_p = xar_path_join(td, "t21c_cpp.cpp")
            bin_p = xar_path_join(td, "t21c_cpp_bin")
            drv = ("\n#include <iostream>\n" + "template <typename F> static bool traps(F f) { try { f(); return false; } catch (const std::exception&) { return true; } }\n" + "int main() {\n" + "  auto u = join_u8(std::vector<uint8_t>{1, 2}, std::vector<uint8_t>{3});\n" + "  auto p = push_u8(u, int64_t{255});\n" + "  auto s = slice_i64(std::vector<int64_t>{10, 20, 30}, 1, 3);\n" + "  auto tl = tail_u8(u);\n" + "  auto pi32 = push_i32(std::vector<int32_t>{1}, int64_t{2147483647});\n" + "  auto pf32 = push_f32(std::vector<float>{1.0f}, 2.5);\n" + "  bool eU8 = traps([&]{ (void)push_u8(u, int64_t{256}); });\n" + "  bool eI32 = traps([&]{ (void)push_i32(pi32, int64_t{2147483648LL}); });\n" + "  bool eOob = traps([&]{ (void)slice_i64(std::vector<int64_t>{1, 2}, -1, 1); });\n" + "  bool eEmp = traps([&]{ (void)tail_u8(std::vector<uint8_t>{}); });\n" + "  std::cout << p.size() << '|' << int(p[3]) << '|' << s[0] << ',' << s[1] << '|' << int(tl[0]) << ',' << int(tl[1]) << '|' << pi32[1] << '|' << pf32[1] << '|' << eU8 << '|' << eI32 << '|' << eOob << '|' << eEmp << '\\n';\n" + "  return 0;\n}\n")
            _w = write_file(src_p, (cpp + drv))
            cr = sys_exec([gpp, "-std=c++20", "-O0", "-o", bin_p, src_p], "")
            _u1 = xar_safe_unlink(src_p)
            if (not al_num_eq(head(cr), 0)):
                print(("  t21c cpp compile: " + xar_trim(nth(2, cr))))
                return None
            else:
                rr = sys_exec([bin_p], "")
                _u2 = xar_safe_unlink(bin_p)
                want = "4|255|20,30|2,3|2147483647|2.5|1|1|1|1"
                if (al_num_eq(head(rr), 0) and al_equal(xar_trim(head(tail(rr))), want)):
                    return True
                else:
                    print(("  t21c cpp run: got=" + xar_trim(head(tail(rr))) + " want=" + want))
                    return None

# Verify every non-compact target fails closed with exact `render: <op> on <fam> is not supported in <target>`.
# local
# !caps: (!io !try)
def xar_t21_st_fail_closed_one(src: str, expect_pfx: str, langs) -> bool:
    if (langs is None):
        return True
    else:
        lang = head(langs)
        ok, msg = xar_t15_test_try_render(src, lang)
        want = (expect_pfx + " is not supported in " + lang)
        if ((not al_truthy(ok)) and al_truthy(xar_str_contains_p(msg, want))):
            return xar_t21_st_fail_closed_one(src, expect_pfx, tail(langs))
        else:
            print(("  t21c fail-closed [" + lang + "]: ok=" + str(ok) + " got=" + msg + " want=" + want))
            return None

# Test fail-closed diagnostics for unknown family, mismatched families, and non-vector operand, plus shadowing.
# local
# !caps: (!io !try)
def xar_t21_st_fail_closed_and_shadow() -> bool:
    langs = ["py", "js", "ts", "rust", "go", "cpp", "erl", "swift", "kotlin"]
    ok_unk_p = xar_t21_st_fail_closed_one("(def f (v) (vec-push v 1))\n", "render: vec-push on unknown", langs)
    ok_unk_a = xar_t21_st_fail_closed_one("(def f (a b) (vec-append a b))\n", "render: vec-append on unknown", langs)
    ok_unk_s = xar_t21_st_fail_closed_one("(def f (v) (vec-sub v 0 1))\n", "render: vec-sub on unknown", langs)
    ok_mis = xar_t21_st_fail_closed_one("(def f ((a (vec i64)) (b i64-vec)) (vec-append a b))\n", "render: vec-append on vec and i64-vec", langs)
    ok_nonv = xar_t21_st_fail_closed_one("(def f ((n i64)) (vec-tail n))\n", "render: vec-tail on i64", langs)
    shadow_src = ("(def vec-push ((v i64) (x i64)) -> i64 (+ v x))\n" + "(def use-top ((a i64)) -> i64 (vec-push a 1))\n" + "(def use-loc ((x i64)) -> i64 (let ((vec-tail (lambda ((n i64)) -> i64 n))) (funcall vec-tail x)))\n")
    ok_sh_py, sh_py = xar_t15_test_try_render(shadow_src, "py")
    ok_sh_go, sh_go = xar_t15_test_try_render(shadow_src, "go")
    ok_cmp_unk, cmp_unk = xar_t15_test_try_render("(def f (v) (vec-push v 1))\n", "compact")
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (xar_str_contains_p(cmp_unk, "(vec-push v 1)") if al_truthy(ok_cmp_unk) else None)
                                                if (not al_truthy(xar_str_contains_p(sh_go, "alVecPush(")))
                                                else None
                                            )
                                            if al_truthy(xar_t21_st_clean_p(sh_go))
                                            else None
                                        )
                                        if al_truthy(ok_sh_go)
                                        else None
                                    )
                                    if (not al_truthy(xar_str_contains_p(sh_py, "al_vec_push(")))
                                    else None
                                )
                                if al_truthy(xar_t21_st_clean_p(sh_py))
                                else None
                            )
                            if al_truthy(ok_sh_py)
                            else None
                        )
                        if al_truthy(ok_nonv)
                        else None
                    )
                    if al_truthy(ok_mis)
                    else None
                )
                if al_truthy(ok_unk_s)
                else None
            )
            if al_truthy(ok_unk_a)
            else None
        )
        if al_truthy(ok_unk_p)
        else None
    )

# Run optional `tsc --noEmit --strict` and `rustc` checks on rendered TS/Rust views (`[SKIP]` when absent).
# local
# !caps: (!io !fs !exec !try)
def xar_t21_st_run_opt_tools(td) -> bool:
    src = xar_t21_st_fixture_src()
    ok_ts, ts = xar_t15_test_try_render(src, "ts")
    ok_rs, rs = xar_t15_test_try_render(src, "rust")
    tsc = xar_which_cached("tsc", td)
    ok_tsc = ((xar_skip("tsc", "t21c ts tsc --noEmit --strict", (td + "/x")), True)[-1] if al_equal(tsc, "") else (None if (not al_truthy(ok_ts)) else (
        lambda tp:
            (
                lambda _w:
                    (
                        lambda r:
                            (
                                lambda _u:
                                    (
                                        True
                                        if al_num_eq(head(r), 0)
                                        else (print(("  t21c tsc: " + xar_trim(head(tail(r))) + " " + xar_trim(nth(2, r)))), None)[-1]
                                    )
                            )(xar_safe_unlink(tp))
                    )(sys_exec([tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", tp], ""))
            )(write_file(tp, ts))
    )(xar_path_join(td, "t21c_strict.ts"))))
    rc = xar_which_cached("rustc", td)
    ok_rc = ((xar_skip("rustc", "t21c rust check", (td + "/x")), True)[-1] if al_equal(rc, "") else (None if (not al_truthy(ok_rs)) else (
        lambda rp:
            (
                lambda bp:
                    (
                        lambda tail_2:
                            (
                                lambda _w:
                                    (
                                        lambda cr:
                                            (
                                                lambda _u1:
                                                    (
                                                        (print(("  t21c rustc: " + xar_trim(nth(2, cr)))), None)[-1]
                                                        if (not al_num_eq(head(cr), 0))
                                                        else (
                                                            lambda rr:
                                                                (
                                                                    lambda _u2:
                                                                        (
                                                                            True
                                                                            if (al_num_eq(head(rr), 0) and al_equal(xar_trim(head(tail(rr))), "4|[1, 2, 3, 255]"))
                                                                            else (print(("  t21c rust run: " + xar_trim(head(tail(rr))))), None)[-1]
                                                                        )
                                                                )(xar_safe_unlink(bp))
                                                        )(sys_exec([bp], ""))
                                                    )
                                            )(xar_safe_unlink(rp))
                                    )(sys_exec([rc, "--edition=2021", "-o", bp, rp], ""))
                            )(write_file(rp, (rs + tail_2)))
                    )("\nfn main() { let u = join_u8(vec![1, 2], vec![3]); let p = push_u8(u, 255); println!(\"{}|{:?}\", p.len(), p); }\n")
            )(xar_path_join(td, "t21c_rs_bin"))
    )(xar_path_join(td, "t21c_rs.rs"))))
    return (ok_rc if al_truthy(ok_tsc) else None)

# Run all Wave-T21 Pillar C renderer self-tests (10 targets, live execution, fail-closed diagnostics, shadowing).
# !caps: (!io !fs !exec !try)
def xar_st_t21c(td) -> bool:
    ok_all = xar_t21_st_all_targets()
    ok_py = xar_t21_st_run_py(td)
    ok_js = xar_t21_st_run_js(td)
    ok_go = xar_t21_st_run_go(td)
    ok_cpp = xar_t21_st_run_cpp(td)
    ok_opt = xar_t21_st_run_opt_tools(td)
    ok_fc = xar_t21_st_fail_closed_and_shadow()
    all_ok = (
        (
            (
                (
                    ((ok_fc if al_truthy(ok_opt) else None) if al_truthy(ok_cpp) else None)
                    if al_truthy(ok_go)
                    else None
                )
                if al_truthy(ok_js)
                else None
            )
            if al_truthy(ok_py)
            else None
        )
        if al_truthy(ok_all)
        else None
    )
    return xar_st_report(
        "t21c-linear-vecn-and-six-family-builtins",
        all_ok,
        "10 targets compound lengths, 6-family checked helpers (py/js/go/cpp live + opt tsc/rustc), fail-closed diagnostics, shadowing"
    )

