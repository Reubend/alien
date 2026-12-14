// [Alien pure view (rust) | 11 fns, 0 structs | 9 effectful]
// effects: sys-exec=8
fn _al_vec_append_max<T: Clone>(a: &[T], b: &[T], max_len: usize) -> Vec<T> { if a.len().checked_add(b.len()).map_or(true, |n| n > max_len) { panic!("vector size limit exceeded"); } [a, b].concat() }
fn al_vec_append<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 33554432) }
fn al_vec_append_u8(a: &[u8], b: &[u8]) -> Vec<u8> { _al_vec_append_max(a, b, 268435456) }
fn al_vec_push<T: Clone>(v: &[T], x: T) -> Vec<T> { if v.len() >= 33554432 { panic!("vector size limit exceeded"); } let mut out = v.to_vec(); out.push(x); out }
fn al_vec_push_i32(v: &[i32], x: i64) -> Vec<i32> { let e = i32::try_from(x).expect("i32 out of range"); if v.len() >= 134217724 { panic!("vector size limit exceeded"); } let mut out = v.to_vec(); out.push(e); out }
fn al_vec_push_u8(v: &[u8], x: i64) -> Vec<u8> { let e = u8::try_from(x).expect("u8 out of range"); if v.len() >= 268435456 { panic!("vector size limit exceeded"); } let mut out = v.to_vec(); out.push(e); out }
fn al_vec_push_f32(v: &[f32], x: f64) -> Vec<f32> { if v.len() >= 134217724 { panic!("vector size limit exceeded"); } let mut out = v.to_vec(); out.push(x as f32); out }
fn al_vec_sub<T: Clone>(v: &[T], lo: i64, hi: i64) -> Vec<T> { if lo < 0 || hi < lo || (hi as usize) > v.len() { panic!("Index out of bounds"); } v[lo as usize..hi as usize].to_vec() }
fn al_vec_take<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, 0, k) }
fn al_vec_drop<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, k, v.len() as i64) }
fn al_vec_tail<T: Clone>(v: &[T]) -> Vec<T> { al_vec_sub(v, 1, v.len() as i64) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Check that no internal `__xar_t21_vecop` marker leaked into rendered output.
// local
fn xar_t21_st_clean_p(out: String) -> bool {
    ((out.len() > 0) && (!(al_truthy(&(xar_str_contains_p(out, "__xar_t21_vecop"))))))
}

/// Build the six-family compound-length and six-builtin Alien fixture rendered across all 10 targets.
// local
fn xar_t21_st_fixture_src() -> String {
    concat("(def (join-vec M N) ((a (vec i64 M)) (b (vec i64 N))) -> (vec i64 (+ M N))\n", "  (vec-append a b))\n", "(def (push-i64 N) ((v (i64-vec N)) (x i64)) -> (i64-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-f64 N) ((v (f64-vec N)) (x f64)) -> (f64-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-f32 N) ((v (f32-vec N)) (x f64)) -> (f32-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-i32 N) ((v (i32-vec N)) (x i64)) -> (i32-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (push-u8 N) ((v (u8-vec N)) (x i64)) -> (u8-vec (+ N 1))\n", "  (vec-push v x))\n", "(def (join-u8 M N) ((a (u8-vec M)) (b (u8-vec N))) -> (u8-vec (+ M N))\n", "  (vec-append a b))\n", "(def (slice-i64 N) ((v (i64-vec N)) (lo i64) (hi i64)) -> i64-vec\n", "  (vec-sub v lo hi))\n", "(def (take-f64 N) ((v (f64-vec N)) (k i64)) -> f64-vec\n", "  (vec-take v k))\n", "(def (drop-i32 N) ((v (i32-vec N)) (k i64)) -> i32-vec\n", "  (vec-drop v k))\n", "(def (tail-u8 N) ((v (u8-vec (+ N 1)))) -> (u8-vec N)\n", "  (vec-tail v))\n", "(def (double-len N) ((v (f64-vec (* 2 N)))) -> (f64-vec (- (* 2 N) 1))\n", "  (vec-tail v))\n", "(def (bor-join M N) ((a (&f64-vec M)) (b (&f64-vec N))) -> (f64-vec (+ M N))\n", "  (vec-append a b))\n")
}

/// Verify all 10 targets render compound linear lengths and six-family checked helpers with zero marker leaks.
// local
// !caps: !try
fn xar_t21_st_all_targets() -> bool {
    let src = xar_t21_st_fixture_src();
    let (ok_py, py) = xar_t15_test_try_render(src, "py");
    let (ok_js, js) = xar_t15_test_try_render(src, "js");
    let (ok_ts, ts) = xar_t15_test_try_render(src, "ts");
    let (ok_rs, rs) = xar_t15_test_try_render(src, "rust");
    let (ok_go, go) = xar_t15_test_try_render(src, "go");
    let (ok_cpp, cpp) = xar_t15_test_try_render(src, "cpp");
    let (ok_erl, erl) = xar_t15_test_try_render(src, "erl");
    let (ok_sw, sw) = xar_t15_test_try_render(src, "swift");
    let (ok_kt, kt) = xar_t15_test_try_render(src, "kotlin");
    let (ok_cmp, cmp) = xar_t15_test_try_render(src, "compact");
    if al_truthy(&(ok_py)) {
        if al_truthy(&(xar_t21_st_clean_p(py))) {
            if al_truthy(&(xar_t15_test_has_list(
                    py,
                    vec![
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
                ))) {
                if al_truthy(&(ok_js)) {
                    if al_truthy(&(xar_t21_st_clean_p(js))) {
                        if al_truthy(&(xar_t15_test_has_list(
                                js,
                                vec![
                                    "alVecAppend(",
                                    "alVecPushI64(",
                                    "alVecPush(",
                                    "alVecSub(",
                                    "alVecTake(",
                                    "alVecDrop(",
                                    "alVecTail("
                                ]
                            ))) {
                            if al_truthy(&(ok_ts)) {
                                if al_truthy(&(xar_t21_st_clean_p(ts))) {
                                    if al_truthy(&(xar_t15_test_has_list(
                                            ts,
                                            vec![
                                                "/* len=(+ M N) */",
                                                "/* len=(* 2 N) */",
                                                "/* len=(- (* 2 N) 1) */",
                                                "Readonly<Float64Array> /* len=M */",
                                                "alVecAppend(",
                                                "alVecPushI64(",
                                                "alVecPush(",
                                                "alVecSub("
                                            ]
                                        ))) {
                                        if (!(al_truthy(&(xar_str_contains_p(ts, "function joinVec<"))))) {
                                            if al_truthy(&(ok_rs)) {
                                                if al_truthy(&(xar_t21_st_clean_p(rs))) {
                                                    if al_truthy(&(xar_t15_test_has_list(
                                                            rs,
                                                            vec![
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
                                                        ))) {
                                                        if (!(al_truthy(&(xar_str_contains_p(rs, "fn join_vec<"))))) {
                                                            if al_truthy(&(ok_go)) {
                                                                if al_truthy(&(xar_t21_st_clean_p(go))) {
                                                                    if al_truthy(&(xar_t15_test_has_list(
                                                                            go,
                                                                            vec![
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
                                                                        ))) {
                                                                        if (!(al_truthy(&(xar_str_contains_p(go, "func joinVec["))))) {
                                                                            if al_truthy(&(ok_cpp)) {
                                                                                if al_truthy(&(xar_t21_st_clean_p(cpp))) {
                                                                                    if al_truthy(&(xar_t15_test_has_list(
                                                                                            cpp,
                                                                                            vec![
                                                                                                "/* len=(+ M N) */",
                                                                                                "/* len=(* 2 N) */",
                                                                                                "al_vec_append(",
                                                                                                "al_vec_push(",
                                                                                                "al_vec_sub(",
                                                                                                "al_vec_take(",
                                                                                                "al_vec_drop(",
                                                                                                "al_vec_tail("
                                                                                            ]
                                                                                        ))) {
                                                                                        if al_truthy(&(ok_erl)) {
                                                                                            if al_truthy(&(xar_t21_st_clean_p(erl))) {
                                                                                                if al_truthy(&(xar_t15_test_has_list(
                                                                                                        erl,
                                                                                                        vec![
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
                                                                                                    ))) {
                                                                                                    if al_truthy(&(ok_sw)) {
                                                                                                        if al_truthy(&(xar_t21_st_clean_p(sw))) {
                                                                                                            if al_truthy(&(xar_t15_test_has_list(
                                                                                                                    sw,
                                                                                                                    vec![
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
                                                                                                                ))) {
                                                                                                                if (!(al_truthy(&(xar_str_contains_p(sw, "func joinVec<"))))) {
                                                                                                                    if al_truthy(&(ok_kt)) {
                                                                                                                        if al_truthy(&(xar_t21_st_clean_p(kt))) {
                                                                                                                            if al_truthy(&(xar_t15_test_has_list(
                                                                                                                                    kt,
                                                                                                                                    vec![
                                                                                                                                        "/* len=(+ M N) */",
                                                                                                                                        "alVecAppend(",
                                                                                                                                        "alVecPush(",
                                                                                                                                        "alVecSub(",
                                                                                                                                        "alVecTake(",
                                                                                                                                        "alVecDrop(",
                                                                                                                                        "alVecTail("
                                                                                                                                    ]
                                                                                                                                ))) {
                                                                                                                                if (!(al_truthy(&(xar_str_contains_p(kt, "fun <M"))))) {
                                                                                                                                    if al_truthy(&(ok_cmp)) {
                                                                                                                                        xar_t15_test_has_list(
                                                                                                                                            cmp,
                                                                                                                                            vec![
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
                                                                                                                                    } else {
                                                                                                                                        None
                                                                                                                                    }
                                                                                                                                } else {
                                                                                                                                    None
                                                                                                                                }
                                                                                                                            } else {
                                                                                                                                None
                                                                                                                            }
                                                                                                                        } else {
                                                                                                                            None
                                                                                                                        }
                                                                                                                    } else {
                                                                                                                        None
                                                                                                                    }
                                                                                                                } else {
                                                                                                                    None
                                                                                                                }
                                                                                                            } else {
                                                                                                                None
                                                                                                            }
                                                                                                        } else {
                                                                                                            None
                                                                                                        }
                                                                                                    } else {
                                                                                                        None
                                                                                                    }
                                                                                                } else {
                                                                                                    None
                                                                                                }
                                                                                            } else {
                                                                                                None
                                                                                            }
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Execute rendered Python fixture and verify all six families, fresh results, and checked range/bounds/type traps.
// local
// !caps: (!io !fs !exec !try)
fn xar_t21_st_run_py(td: Val) -> bool {
    let (ok, py) = xar_t15_test_try_render(xar_t21_st_fixture_src(), "py");
    if (!al_truthy(&(ok))) {
        None
    } else {
        let tail_2 = concat("def _tr(f):\n", "    try: f(); return 'NOERR'\n", "    except Exception as e: return type(e).__name__\n", "r1 = join_vec([1, 2], [3])\n", "r2 = push_i64([10, 20], 30)\n", "r3 = push_f64([1.5], 2)\n", "r4 = push_f32([1.0], 0.1)\n", "r5 = push_i32([1], -2147483648)\n", "r6 = push_u8([0], 255)\n", "r7 = slice_i64([10, 20, 30, 40], 1, 3)\n", "r8 = take_f64([1.0, 2.0, 3.0], 2)\n", "r9 = drop_i32([1, 2, 3], 1)\n", "r10 = tail_u8([9, 8, 7])\n", "e_u8 = _tr(lambda: push_u8([1], 256))\n", "e_i32 = _tr(lambda: push_i32([1], 2147483648))\n", "e_i64 = _tr(lambda: push_i64([1], 1 << 63))\n", "e_neg = _tr(lambda: slice_i64([1, 2], -1, 1))\n", "e_bool = _tr(lambda: slice_i64([1, 2], True, 2))\n", "e_empty = _tr(lambda: tail_u8([]))\n", "e_kind = _tr(lambda: join_vec(42, [1]))\n", "print(f'{r1}|{r2}|{r3}|{len(r4)}|{r4[1] != 0.1}|{r5}|{r6}|{r7}|{r8}|{r9}|{r10}|{e_u8}|{e_i32}|{e_i64}|{e_neg}|{e_bool}|{e_empty}|{e_kind}')\n");
        xar_st_run_py(
            td,
            "t21c-py",
            py,
            tail_2,
            "[1, 2, 3]|[10, 20, 30]|[1.5, 2.0]|2|True|[1, -2147483648]|[0, 255]|[20, 30]|[1.0, 2.0]|[2, 3]|[8, 7]|ValueError|ValueError|ValueError|IndexError|TypeError|IndexError|TypeError"
        )
    }
}

/// Execute rendered JS fixture in Node and verify TypedArray family preservation, fresh copies, and checked traps.
// local
// !caps: (!io !fs !exec !try)
fn xar_t21_st_run_js(td: Val) -> bool {
    let nb = xar_which_cached("node", concat(td, "/x"));
    if (nb == "") {
        xar_skip("node", "t21c js run", concat(td, "/x"));
        true
    } else {
        let (ok, js) = xar_t15_test_try_render(xar_t21_st_fixture_src(), "js");
        if (!al_truthy(&(ok))) {
            None
        } else {
            let tail_2 = concat("function _tr(f) { try { f(); return 'NOERR'; } catch (e) { return e.name; } }\n", "const a = new Uint8Array([1, 2]), b = new Uint8Array([3, 4]);\n", "const u = joinU8(a, b);\n", "const f64 = pushF64(new Float64Array([1.5]), 2n);\n", "const f32 = pushF32(new Float32Array([1.0]), 0.1);\n", "const i32 = pushI32(new Int32Array([5]), 2147483647n);\n", "const i64 = pushI64([10n], 20n);\n", "const sl = takeF64(f64, 1n);\n", "sl[0] = 99.0;\n", "const fresh = f64[0] === 1.5;\n", "const tl = tailU8(u);\n", "const eFam = _tr(() => alVecAppend(new Float64Array([1]), new Int32Array([1])));\n", "const eU8 = _tr(() => pushU8(a, 256n));\n", "const eI32 = _tr(() => pushI32(i32, -2147483649n));\n", "const eI64 = _tr(() => pushI64(i64, 1n << 63n));\n", "const eNeg = _tr(() => sliceI64([1n, 2n], -1n, 1n));\n", "const eEmpty = _tr(() => tailU8(new Uint8Array([])));\n", "console.log([u instanceof Uint8Array, f64 instanceof Float64Array, f32 instanceof Float32Array, i32 instanceof Int32Array, fresh, Array.from(tl).join(','), eFam, eU8, eI32, eI64, eNeg, eEmpty].join('|'));\n");
            let fp = xar_path_join(td, "t21c_js.mjs");
            let _w = write_file(fp, concat(js, "\n", tail_2));
            let r = sys_exec(vec![nb, fp], "");
            let _u = xar_safe_unlink(fp);
            let want = "true|true|true|true|true|2,3,4|TypeError|RangeError|RangeError|RangeError|RangeError|RangeError";
            if ((head(r) == 0) && (xar_trim(head(tail(r))) == want)) {
                true
            } else {
                print(concat("  t21c js run: rc=", head(r).to_string(), " out=", xar_trim(head(tail(r))), " err=", xar_trim(nth(2, r))));
                None
            }
        }
    }
}

/// Build and execute rendered Go fixture (`go vet` + `go build`), verifying all six families and checked panics.
// local
// !caps: (!io !fs !exec !try)
fn xar_t21_st_run_go(td: Val) -> bool {
    let gob = xar_which_cached("go", concat(td, "/x"));
    if (gob == "") {
        xar_skip("go", "t21c go build+run", concat(td, "/x"));
        true
    } else {
        let (ok, go) = xar_t15_test_try_render(xar_t21_st_fixture_src(), "go");
        if (!al_truthy(&(ok))) {
            None
        } else {
            let dir = xar_path_join(td, "t21c_go");
            let _mk = sys_mkdir(dir);
            let pos = string_find(go, "package alien\n", 0);
            let view = if (pos >= 0) {
                concat((&go[0..pos] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "package main\n", (&go[al_wrap((pos + 14))..go.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            } else {
                go
            };
            let drv = concat("package main\nimport \"fmt\"\n", "func traps(f func()) (ok bool) { defer func() { if recover() != nil { ok = true } }(); f(); return false }\n", "func main() {\n", "\tu := joinU8([]uint8{1, 2}, []uint8{3})\n", "\tp := pushU8(u, 255)\n", "\ts := sliceI64([]int64{10, 20, 30}, 1, 3)\n", "\ttl := tailU8(u)\n", "\tpi32 := pushI32([]int32{1}, 2147483647)\n", "\tpf32 := pushF32([]float32{1.0}, 2.5)\n", "\teU8 := traps(func() { pushU8(u, 256) })\n", "\teI32 := traps(func() { pushI32(pi32, 2147483648) })\n", "\teOob := traps(func() { sliceI64([]int64{1, 2}, -1, 1) })\n", "\teEmp := traps(func() { tailU8([]uint8{}) })\n", "\tfmt.Printf(\"%d|%d|%v|%v|%d|%.1f|%v|%v|%v|%v\\n\", len(p), p[3], s, tl, pi32[1], pf32[1], eU8, eI32, eOob, eEmp)\n", "}\n");
            let _m = write_file(xar_path_join(dir, "go.mod"), "module t21c\n\ngo 1.21\n");
            let _v = write_file(xar_path_join(dir, "view.go"), view);
            let _d = write_file(xar_path_join(dir, "driver_main.go"), drv);
            let sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin";
            let r = sys_exec(vec!["/bin/sh", "-c", sh, "_", gob, dir], "");
            let _rm = sys_exec(vec!["/bin/rm", "-rf", "--", dir], "");
            let want = "4|255|[20 30]|[2 3]|2147483647|2.5|true|true|true|true";
            if ((head(r) == 0) && (xar_trim(head(tail(r))) == want)) {
                true
            } else {
                print(concat("  t21c go run: rc=", head(r).to_string(), " out=", xar_trim(head(tail(r))), " err=", xar_trim(nth(2, r))));
                None
            }
        }
    }
}

/// Compile and execute rendered C++20 fixture via `g++ -std=c++20`, verifying all six families and checked exceptions.
// local
// !caps: (!io !fs !exec !try)
fn xar_t21_st_run_cpp(td: Val) -> bool {
    let gpp = xar_which_cached("g++", concat(td, "/x"));
    if (gpp == "") {
        xar_skip("g++", "t21c cpp build+run", concat(td, "/x"));
        true
    } else {
        let (ok, cpp) = xar_t15_test_try_render(xar_t21_st_fixture_src(), "cpp");
        if (!al_truthy(&(ok))) {
            None
        } else {
            let src_p = xar_path_join(td, "t21c_cpp.cpp");
            let bin_p = xar_path_join(td, "t21c_cpp_bin");
            let drv = concat("\n#include <iostream>\n", "template <typename F> static bool traps(F f) { try { f(); return false; } catch (const std::exception&) { return true; } }\n", "int main() {\n", "  auto u = join_u8(std::vector<uint8_t>{1, 2}, std::vector<uint8_t>{3});\n", "  auto p = push_u8(u, int64_t{255});\n", "  auto s = slice_i64(std::vector<int64_t>{10, 20, 30}, 1, 3);\n", "  auto tl = tail_u8(u);\n", "  auto pi32 = push_i32(std::vector<int32_t>{1}, int64_t{2147483647});\n", "  auto pf32 = push_f32(std::vector<float>{1.0f}, 2.5);\n", "  bool eU8 = traps([&]{ (void)push_u8(u, int64_t{256}); });\n", "  bool eI32 = traps([&]{ (void)push_i32(pi32, int64_t{2147483648LL}); });\n", "  bool eOob = traps([&]{ (void)slice_i64(std::vector<int64_t>{1, 2}, -1, 1); });\n", "  bool eEmp = traps([&]{ (void)tail_u8(std::vector<uint8_t>{}); });\n", "  std::cout << p.size() << '|' << int(p[3]) << '|' << s[0] << ',' << s[1] << '|' << int(tl[0]) << ',' << int(tl[1]) << '|' << pi32[1] << '|' << pf32[1] << '|' << eU8 << '|' << eI32 << '|' << eOob << '|' << eEmp << '\\n';\n", "  return 0;\n}\n");
            let _w = write_file(src_p, concat(cpp, drv));
            let cr = sys_exec(vec![gpp, "-std=c++20", "-O0", "-o", bin_p, src_p], "");
            let _u1 = xar_safe_unlink(src_p);
            if (!(head(cr) == 0)) {
                print(concat("  t21c cpp compile: ", xar_trim(nth(2, cr))));
                None
            } else {
                let rr = sys_exec(vec![bin_p], "");
                let _u2 = xar_safe_unlink(bin_p);
                let want = "4|255|20,30|2,3|2147483647|2.5|1|1|1|1";
                if ((head(rr) == 0) && (xar_trim(head(tail(rr))) == want)) {
                    true
                } else {
                    print(concat("  t21c cpp run: got=", xar_trim(head(tail(rr))), " want=", want));
                    None
                }
            }
        }
    }
}

/// Verify every non-compact target fails closed with exact `render: <op> on <fam> is not supported in <target>`.
// local
// !caps: (!io !try)
fn xar_t21_st_fail_closed_one(src: String, expect_pfx: String, langs: Val) -> bool {
    if langs.is_none() {
        true
    } else {
        let lang = head(langs);
        let (ok, msg) = xar_t15_test_try_render(src, lang);
        let want = concat(expect_pfx, " is not supported in ", lang);
        if ((!al_truthy(&(ok))) && al_truthy(&(xar_str_contains_p(msg, want)))) {
            xar_t21_st_fail_closed_one(src, expect_pfx, tail(langs))
        } else {
            print(concat("  t21c fail-closed [", lang, "]: ok=", ok.to_string(), " got=", msg, " want=", want));
            None
        }
    }
}

/// Test fail-closed diagnostics for unknown family, mismatched families, and non-vector operand, plus shadowing.
// local
// !caps: (!io !try)
fn xar_t21_st_fail_closed_and_shadow() -> bool {
    let langs = vec!["py", "js", "ts", "rust", "go", "cpp", "erl", "swift", "kotlin"];
    let ok_unk_p = xar_t21_st_fail_closed_one("(def f (v) (vec-push v 1))\n", "render: vec-push on unknown", langs);
    let ok_unk_a = xar_t21_st_fail_closed_one("(def f (a b) (vec-append a b))\n", "render: vec-append on unknown", langs);
    let ok_unk_s = xar_t21_st_fail_closed_one("(def f (v) (vec-sub v 0 1))\n", "render: vec-sub on unknown", langs);
    let ok_mis = xar_t21_st_fail_closed_one("(def f ((a (vec i64)) (b i64-vec)) (vec-append a b))\n", "render: vec-append on vec and i64-vec", langs);
    let ok_nonv = xar_t21_st_fail_closed_one("(def f ((n i64)) (vec-tail n))\n", "render: vec-tail on i64", langs);
    let shadow_src = concat("(def vec-push ((v i64) (x i64)) -> i64 (+ v x))\n", "(def use-top ((a i64)) -> i64 (vec-push a 1))\n", "(def use-loc ((x i64)) -> i64 (let ((vec-tail (lambda ((n i64)) -> i64 n))) (funcall vec-tail x)))\n");
    let (ok_sh_py, sh_py) = xar_t15_test_try_render(shadow_src, "py");
    let (ok_sh_go, sh_go) = xar_t15_test_try_render(shadow_src, "go");
    let (ok_cmp_unk, cmp_unk) = xar_t15_test_try_render("(def f (v) (vec-push v 1))\n", "compact");
    if al_truthy(&(ok_unk_p)) {
        if al_truthy(&(ok_unk_a)) {
            if al_truthy(&(ok_unk_s)) {
                if al_truthy(&(ok_mis)) {
                    if al_truthy(&(ok_nonv)) {
                        if al_truthy(&(ok_sh_py)) {
                            if al_truthy(&(xar_t21_st_clean_p(sh_py))) {
                                if (!(al_truthy(&(xar_str_contains_p(sh_py, "al_vec_push("))))) {
                                    if al_truthy(&(ok_sh_go)) {
                                        if al_truthy(&(xar_t21_st_clean_p(sh_go))) {
                                            if (!(al_truthy(&(xar_str_contains_p(sh_go, "alVecPush("))))) {
                                                (if al_truthy(&(ok_cmp_unk)) { xar_str_contains_p(cmp_unk, "(vec-push v 1)") } else { None })
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Run optional `tsc --noEmit --strict` and `rustc` checks on rendered TS/Rust views (`[SKIP]` when absent).
// local
// !caps: (!io !fs !exec !try)
fn xar_t21_st_run_opt_tools(td: Val) -> bool {
    let src = xar_t21_st_fixture_src();
    let (ok_ts, ts) = xar_t15_test_try_render(src, "ts");
    let (ok_rs, rs) = xar_t15_test_try_render(src, "rust");
    let tsc = xar_which_cached("tsc", td);
    let ok_tsc = (if (tsc == "") { {
        xar_skip("tsc", "t21c ts tsc --noEmit --strict", concat(td, "/x"));
        true
    } } else { (if (!al_truthy(&(ok_ts))) { None } else { {
        let tp = xar_path_join(td, "t21c_strict.ts");
        let _w = write_file(tp, ts);
        let r = sys_exec(vec![tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", tp], "");
        let _u = xar_safe_unlink(tp);
        if (head(r) == 0) {
            true
        } else {
            print(concat("  t21c tsc: ", xar_trim(head(tail(r))), " ", xar_trim(nth(2, r))));
            None
        }
    } }) });
    let rc = xar_which_cached("rustc", td);
    let ok_rc = (if (rc == "") { {
        xar_skip("rustc", "t21c rust check", concat(td, "/x"));
        true
    } } else { (if (!al_truthy(&(ok_rs))) { None } else { {
        let rp = xar_path_join(td, "t21c_rs.rs");
        let bp = xar_path_join(td, "t21c_rs_bin");
        let tail_2 = "\nfn main() { let u = join_u8(vec![1, 2], vec![3]); let p = push_u8(u, 255); println!(\"{}|{:?}\", p.len(), p); }\n";
        let _w = write_file(rp, concat(rs, tail_2));
        let cr = sys_exec(vec![rc, "--edition=2021", "-o", bp, rp], "");
        let _u1 = xar_safe_unlink(rp);
        if (!(head(cr) == 0)) {
            print(concat("  t21c rustc: ", xar_trim(nth(2, cr))));
            None
        } else {
            let rr = sys_exec(vec![bp], "");
            let _u2 = xar_safe_unlink(bp);
            if ((head(rr) == 0) && (xar_trim(head(tail(rr))) == "4|[1, 2, 3, 255]")) {
                true
            } else {
                print(concat("  t21c rust run: ", xar_trim(head(tail(rr)))));
                None
            }
        }
    } }) });
    (if al_truthy(&(ok_tsc)) { ok_rc } else { None })
}

/// Run all Wave-T21 Pillar C renderer self-tests (10 targets, live execution, fail-closed diagnostics, shadowing).
// !caps: (!io !fs !exec !try)
pub fn xar_st_t21c(td: Val) -> bool {
    let ok_all = xar_t21_st_all_targets();
    let ok_py = xar_t21_st_run_py(td);
    let ok_js = xar_t21_st_run_js(td);
    let ok_go = xar_t21_st_run_go(td);
    let ok_cpp = xar_t21_st_run_cpp(td);
    let ok_opt = xar_t21_st_run_opt_tools(td);
    let ok_fc = xar_t21_st_fail_closed_and_shadow();
    let all_ok = if al_truthy(&(ok_all)) {
        if al_truthy(&(ok_py)) {
            if al_truthy(&(ok_js)) {
                if al_truthy(&(ok_go)) {
                    (if al_truthy(&(ok_cpp)) { (if al_truthy(&(ok_opt)) { ok_fc } else { None }) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    xar_st_report(
        "t21c-linear-vecn-and-six-family-builtins",
        all_ok,
        "10 targets compound lengths, 6-family checked helpers (py/js/go/cpp live + opt tsc/rustc), fail-closed diagnostics, shadowing"
    )
}

