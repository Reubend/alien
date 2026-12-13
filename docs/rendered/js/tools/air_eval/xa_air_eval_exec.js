// [Alien pure view (js) | 88 fns, 0 structs | 5 effectful]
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)
function al_f64_floor(x) { return Math.floor(x); }
function al_f64_ceil(x) { return Math.ceil(x); }
function al_f64_trunc(x) { return Math.trunc(x); }

/**
 * Binds the arena stack, dead/arena generation sets and memory captured from `st` for the
 * `xaire-call-rt*` runtime-routine groups (expects `st` in scope).
 */
// macro
function xaireWithRtCtx(...body) {
  return [sym("let"), [[sym("astk"), [sym("xaire-st-astk"), sym("st")]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("agen"), [sym("xaire-st-agen"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]]], ...body];
}

/** Box the result of a pure float builtin using AIR's independent integer reference implementations. */
// local
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeState} st @caps !try */
function xaireCallRtFpx(rname, vals, st) {
  return xaireWithRtCtx((() => {
    switch (rname) {
      case "rt_b_f16_bits_to_f32":
      {
        return xaireReqArity(
          1n,
          rname,
          vals,
          xaireOkStar(
            (h(xaireDerefMem(head(vals), dgen, mem)))(),
            ((!al_truthy(integerp(h))) ? xaireTrap("type", "f16-bits->f32 expects an integer") : (((h < -9223372036854775808n) || (h > 9223372036854775807n)) ? xaireTrap("overflow", "f16-bits->f32 expects an integer in i64 range") : [true, [xaireWrapArena(xaireBits32ToF64(xaireF16WidenBits(xaireUwrap(h, 16n))), astk)]]))
          )
        );
      }
      case "rt_b_f32_to_f16_bits":
      {
        return xaireReqArity(
          1n,
          rname,
          vals,
          xaireOkStar(
            (a(xaireRtUnboxF64(head(vals), dgen, mem)))(),
            [true, [xaireF16NarrowBits(xaireF64ToBits32(a))]]
          )
        );
      }
      default:
      {
        return xaireReqArity(
          3n,
          rname,
          vals,
          xaireOkStar(
            (a(xaireRtUnboxF64(head(vals), dgen, mem)))(
              b(xaireRtUnboxF64(nth(1n, vals), dgen, mem)),
              c(xaireRtUnboxF64(nth(2n, vals), dgen, mem))
            ),
            (() => {
              const f = (
                al_equal(rname, "rt_b_f32_fma")
                  ? xaireF32Fma(xaireRoundF32(a), xaireRoundF32(b), xaireRoundF32(c))
                  : xaireF64Fma(a, b, c)
              );
              return [true, [xaireWrapArena(f, astk)]];
            })()
          )
        );
      }
    }
  })());
}

/**
 * Runtime routine fallback for call.rt / tailcall.rt: list accessors, text, futures, f64 boxing and
 * f64 arithmetic here, then the `xaire-call-rt-num-str` -> `-conv` -> `-map` groups for other names.
 */
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeState} st @caps !try */
function xaireCallRt(rname, vals, st) {
  return xaireWithRtCtx((() => {
    switch (rname) {
      case "rt_b_car":
      case "rt_b_cdr":
      case "rt_b_caar":
      case "rt_b_cadr":
      case "rt_b_cdar":
      case "rt_b_cddr":
      {
        return xaireRtAccessor(rname, vals, dgen, mem);
      }
      case "rt_b_len":
      case "rt_b_at":
      case "rt_b_elt":
      {
        return xaireRtSequence(rname, vals, dgen, mem, st);
      }
      case "rt_b_member":
      case "rt_b_assoc":
      {
        return xaireReqArity(
          2n,
          rname,
          vals,
          xaireRtListSearch(head(vals), nth(1n, vals), al_equal(rname, "rt_b_assoc"), dgen, mem)
        );
      }
      case "rt_b_append":
      {
        return xaireRtAppendLoop(head(vals), tail(vals), null, dgen, mem, astk);
      }
      case "rt_b_map_keys":
      case "rt_b_map_del":
      case "rt_b_map_from_pairs":
      case "rt_b_map_merge":
      {
        return xaireRtMapOp(rname, vals, dgen, agen, mem, astk);
      }
      case "rt_b_str":
      case "rt_b_number_to_string":
      case "rt_b_symbol_to_string":
      case "rt_b_format_sexp":
      case "rt_b_format_program":
      case "rt_b_parse_lisp":
      case "rt_b_sha256":
      case "rt_b_hmac_sha256":
      {
        return xaireRtTextOp(rname, vals, dgen, agen, mem, astk);
      }
      case "rt_b_future":
      {
        return xaireReqArity(
          1n,
          "rt_b_future",
          vals,
          xaireOkStar(
            (dc(xaireDeref(nth(0n, vals), dgen)))(),
            (
              al_truthy(xaireTagHeadP(dc, sym("xaire-clo")))
                ? [true, [xaireWrapArena(xaireMkFut(nth(0n, vals)), astk)]]
                : xaireTrap("type", "rt_b_future expects closure")
            )
          )
        );
      }
      case "rt_b_futurep":
      case "rt_b_strbufp":
      {
        return xaireReqArity(
          1n,
          rname,
          vals,
          (() => {
            const kind = (al_equal(rname, "rt_b_strbufp") ? "strbuf" : "future");
            return xaireOkStar(
              (res(xaireValIsKindP(head(vals), kind, dgen, mem)))(),
              [true, [(al_truthy(res) ? true : null)]]
            );
          })()
        );
      }
      case "rt_cons_slow":
      case "rt_b_cons":
      {
        return xaireReqArity(2n, rname, vals, [true, [xaireWrapArena(cons(nth(0n, vals), nth(1n, vals)), astk)]]);
      }
      case "rt_f64_box":
      {
        return xaireReqArity(
          1n,
          "rt_f64_box",
          vals,
          (() => {
            const fv = xaireUnwrapF64(nth(0n, vals));
            if (f64p(fv)) {
              return [true, [xaireWrapArena(fv, astk)]];
            } else {
              return xaireTrap("type", "rt_f64_box expects f64");
            }
          })()
        );
      }
      case "rt_f64_unbox":
      {
        return xaireReqArity(
          1n,
          "rt_f64_unbox",
          vals,
          xaireOkStar((fv(xaireRtUnboxF64(nth(0n, vals), dgen, mem)))(), [true, [xaireMkF64(fv)]])
        );
      }
      case "rt_b_f64_vec_sum_u":
      case "rt_b_f64_vec_dot_u":
      {
        const bname = (al_equal(rname, "rt_b_f64_vec_sum_u") ? "rt_b_f64_vec_sum" : "rt_b_f64_vec_dot");
        return xaireOkStar(
          (rs(xaireCallPackedRt(bname, xairePackedRtSpec(bname), vals, st)))(),
          xaireOkStar((fv(xaireRtUnboxF64(head(rs), dgen, mem)))(), [true, [xaireMkF64(fv)]])
        );
      }
      case "rt_b_f64_vec_axpy_u":
      case "rt_fbip_f64_vec_axpy_u":
      case "rt_b_f64_vec_scale_u":
      {
        const scaleP = al_equal(rname, "rt_b_f64_vec_scale_u");
        const bname = (al_truthy(scaleP) ? "rt_b_f64_vec_scale" : "rt_b_f64_vec_axpy");
        const fv = (
          (xaireListLen(vals) === (al_truthy(scaleP) ? 2n : 3n))
            ? xaireUnwrapF64(nth((al_truthy(scaleP) ? 1n : 0n), vals))
            : null
        );
        if ((!f64p(fv))) {
          return xaireTrap("type", (rname + " expects its operands and an f64 scalar"));
        } else {
          const bv = xaireWrapArena(fv, astk);
          return xaireCallPackedRt(
            bname,
            xairePackedRtSpec(bname),
            (al_truthy(scaleP) ? [head(vals), bv] : cons(bv, tail(vals))),
            st
          );
        }
      }
      case "rt_val_to_i64":
      case "rt_val_to_raw_i64":
      {
        return xaireReqArity(
          1n,
          rname,
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            ((!numberp(dv)) ? xaireTrap("type", (rname + " expects integer")) : (((dv < -9223372036854775808n) || (dv > 9223372036854775807n)) ? xaireTrap(
              "overflow",
              (
                al_equal(rname, "rt_val_to_raw_i64")
                  ? "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)"
                  : "rt_val_to_i64 integer out of i64 range"
              )
            ) : [true, [xaireMkI64(dv)]]))
          )
        );
      }
      case "rt_i64_to_val":
      case "rt_w1d_i64_to_val":
      {
        return xaireReqArity(
          1n,
          rname,
          vals,
          (() => {
            const iv = xaireUnwrapInt(nth(0n, vals));
            if (numberp(iv)) {
              return [true, [(al_truthy(xaireFixnumP(iv)) ? iv : xaireWrapArena(iv, astk))]];
            } else {
              return xaireTrap("type", (rname + " expects i64"));
            }
          })()
        );
      }
      case "rt_u64_to_val":
      case "rt_w1d_u64_to_val":
      {
        return xaireReqArity(
          1n,
          rname,
          vals,
          (() => {
            const iv = xaireUnwrapInt(nth(0n, vals));
            if (numberp(iv)) {
              const u = xaireUwrap(iv, 64n);
              return [true, [(al_truthy(xaireFixnumP(u)) ? u : xaireWrapArena(u, astk))]];
            } else {
              return xaireTrap("type", (rname + " expects i64"));
            }
          })()
        );
      }
      case "rt_w1d_val_to_low_u64":
      {
        return xaireReqArity(
          1n,
          "rt_w1d_val_to_low_u64",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              (numberp(dv) && (!f64p(dv)))
                ? [true, [xaireMkI64(xaireI64Wrap(dv))]]
                : xaireTrap("type", "Expected integer")
            )
          )
        );
      }
      case "rt_w1d_in_nursery":
      case "rt_w1d_strbuf_writable":
      case "rt_w1d_vec_writable":
      {
        return xaireReqArity(1n, rname, vals, [true, [xaireMkI64(0n)]]);
      }
      case "rt_b_f64_add":
      case "rt_b_f64_sub":
      case "rt_b_f64_mul":
      case "rt_b_f64_div":
      {
        return xaireReqArity(
          2n,
          rname,
          vals,
          xaireOkStar(
            (fa(xaireRtUnboxF64(nth(0n, vals), dgen, mem)))(fb(xaireRtUnboxF64(nth(1n, vals), dgen, mem))),
            (() => {
              const r = (() => {
                switch (rname) {
                  case "rt_b_f64_add":
                  {
                    return (fa + fb);
                  }
                  case "rt_b_f64_sub":
                  {
                    return (fa - fb);
                  }
                  case "rt_b_f64_mul":
                  {
                    return (fa * fb);
                  }
                  default:
                  {
                    return (fa / fb);
                  }
                }
              })();
              return [true, [xaireWrapArena(r, astk)]];
            })()
          )
        );
      }
      case "rt_b_f64_fma":
      case "rt_b_f32_fma":
      case "rt_b_f16_bits_to_f32":
      case "rt_b_f32_to_f16_bits":
      {
        return xaireCallRtFpx(rname, vals, st);
      }
      case "rt_b_f64_sqrt":
      case "rt_b_f64_floor":
      case "rt_b_f64_ceil":
      case "rt_b_f64_trunc":
      {
        return xaireReqArity(
          1n,
          rname,
          vals,
          xaireOkStar(
            (fa(xaireRtUnboxF64(nth(0n, vals), dgen, mem)))(),
            (() => {
              const r = (() => {
                switch (rname) {
                  case "rt_b_f64_sqrt":
                  {
                    return f64sqrt(fa);
                  }
                  case "rt_b_f64_floor":
                  {
                    return al_f64_floor(fa);
                  }
                  case "rt_b_f64_ceil":
                  {
                    return al_f64_ceil(fa);
                  }
                  default:
                  {
                    return al_f64_trunc(fa);
                  }
                }
              })();
              return [true, [xaireWrapArena(r, astk)]];
            })()
          )
        );
      }
      case "rt_b_f64_lt":
      case "rt_b_f64_gt":
      case "rt_b_f64_eq":
      {
        return xaireReqArity(
          2n,
          rname,
          vals,
          xaireOkStar(
            (fa(xaireRtUnboxF64(nth(0n, vals), dgen, mem)))(fb(xaireRtUnboxF64(nth(1n, vals), dgen, mem))),
            (() => {
              const res = (() => {
                switch (rname) {
                  case "rt_b_f64_lt":
                  {
                    return al_bool((fa < fb));
                  }
                  case "rt_b_f64_gt":
                  {
                    return al_bool((fa > fb));
                  }
                  default:
                  {
                    return al_bool((fa === fb));
                  }
                }
              })();
              return [true, [(al_truthy(res) ? true : null)]];
            })()
          )
        );
      }
      default:
      {
        return xaireCallRtNumStr(rname, vals, st);
      }
    }
  })());
}

/**
 * Runtime routines for generic arithmetic/comparison, equality, vectors and string access,
 * falling through to `xaire-call-rt-conv` for unmatched names.
 */
// local
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeState} st @caps !try */
function xaireCallRtNumStr(rname, vals, st) {
  return xaireWithRtCtx((() => {
    switch (rname) {
      case "rt_add2":
      case "rt_sub2":
      case "rt_mul2":
      case "rt_div2":
      case "rt_mod2":
      case "rt_b_add":
      case "rt_b_sub":
      case "rt_b_mul":
      {
        return xaireRtNumBinop(rname, vals, dgen, astk, mem);
      }
      case "rt_add2_fold":
      case "rt_sub2_fold":
      case "rt_mul2_fold":
      {
        return xaireRtNumBinop(xaireRtFoldBase(rname), vals, dgen, astk, mem);
      }
      case "rt_b_lt":
      case "rt_b_le":
      case "rt_b_gt":
      case "rt_b_ge":
      case "rt_b_num_eq":
      {
        return xaireRtNumCmp(rname, vals, dgen, mem);
      }
      case "rt_b_equal":
      {
        return xaireReqArity(
          2n,
          "rt_b_equal",
          vals,
          xaireOkStar(
            (eqr(xaireDeepEqualWl([cons(nth(0n, vals), nth(1n, vals))], dgen, mem)))(),
            [true, [(al_truthy(eqr) ? true : null)]]
          )
        );
      }
      case "rt_b_numberp":
      {
        return xaireReqArity(
          1n,
          "rt_b_numberp",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            [true, [(((!al_truthy(xaireRawP(dv))) && numberp(dv)) ? true : null)]]
          )
        );
      }
      case "rt_b_vec":
      {
        return [true, [xaireWrapArena(xaireListToVec(vals), astk)]];
      }
      case "rt_b_vec_make":
      {
        return xaireReqArity(
          2n,
          "rt_b_vec_make",
          vals,
          xaireOkStar(
            (dn(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            xairePackedApply("rt_b_vec_make", vecMake, [dn, nth(1n, vals)], astk, mem)
          )
        );
      }
      case "rt_b_list_to_vec":
      {
        return xaireReqArity(
          1n,
          "rt_b_list_to_vec",
          vals,
          xaireOkStar(
            (elems(xaireFlattenApplyTail(nth(0n, vals), dgen, mem, null)))(),
            (
              (xaireListLen(elems) > 33554432n)
                ? xaireTrap("bounds", "rt_b_list_to_vec: vector size out of range")
                : [true, [xaireWrapArena(xaireListToVec(elems), astk)]]
            )
          )
        );
      }
      case "rt_b_vec_len":
      case "rt_b_length":
      {
        return xaireReqArity(
          1n,
          rname,
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (() => {
              const vlen = xaireVecLenVal(dv, mem);
              if ((!(vlen === null))) {
                return [true, [vlen]];
              } else if ((al_equal(rname, "rt_b_length") && stringp(dv))) {
                return [true, [al_len(dv)]];
              } else if (al_equal(rname, "rt_b_length")) {
                return xaireRtListLength(dv, dgen, mem, 0n);
              } else {
                return xaireTrap("type", "rt_b_vec_len expects vec or struct");
              }
            })()
          )
        );
      }
      case "rt_b_vec_ref":
      {
        return xaireReqArity(
          2n,
          "rt_b_vec_ref",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(rv(xaireVecRefVal(dv, nth(1n, vals), "rt_b_vec_ref", mem, astk))),
            [true, [rv]]
          )
        );
      }
      case "rt_b_vec_set":
      case "rt_fbip_vec_set":
      {
        return xaireReqArity(
          3n,
          rname,
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (vecp(dv) ? xaireOkStar(
              (idx(xaireResolveIdx(nth(1n, vals), al_len(dv), rname)))(),
              [true, [xaireWrapArena(vecSet(dv, idx, nth(2n, vals)), astk)]]
            ) : (al_truthy(xaireTagHeadP(dv, sym("xaire-struct"))) ? (() => {
              const fs = nth(2n, dv);
              return xaireOkStar(
                (idx(xaireResolveIdx(nth(1n, vals), xaireListLen(fs), rname)))(),
                [true, [xaireWrapArena(xaireMkStruct(nth(1n, dv), xaireListSet(fs, idx, nth(2n, vals))), astk)]]
              );
            })() : ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) &&
              (nth(2n, dv) === 5n) &&
              al_equal(xaireHrefHdrKind(nth(1n, dv), mem), 104n)) ? (() => {
              const addr = nth(1n, dv);
              const vlen = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
              return xaireOkStar(
                (idx(xaireResolveIdx(nth(1n, vals), vlen, rname)))(),
                (() => {
                  const nv = xaireListToVec(xaireHrefVecToList(mem, addr, 0n, vlen, null));
                  return [true, [xaireWrapArena(vecSet(nv, idx, nth(2n, vals)), astk)]];
                })()
              );
            })() : xaireTrap("type", (rname + " expects vec or struct")))))
          )
        );
      }
      case "rt_b_vecx_append":
      case "rt_b_vecx_push":
      case "rt_b_vecx_sub":
      case "rt_b_vecx_take":
      case "rt_b_vecx_drop":
      case "rt_b_vecx_tail":
      {
        return xaireRtVecx(rname, vals, st);
      }
      case "rt_b_string_eq_at":
      {
        return xaireRtStringEqAt(vals, dgen, mem);
      }
      case "rt_b_string_join":
      {
        return xaireRtStringJoin(vals, dgen, mem, astk);
      }
      case "rt_b_string_length":
      {
        return xaireReqArity(
          1n,
          "rt_b_string_length",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (stringp(dv) ? [true, [al_len(dv)]] : xaireTrap("type", "rt_b_string_length expects string"))
          )
        );
      }
      case "rt_b_string_find":
      {
        return xaireRtStringFind(vals, dgen);
      }
      case "rt_b_char_code_at":
      {
        return xaireReqArity(
          2n,
          "rt_b_char_code_at",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              (!stringp(dv))
                ? xaireTrap("type", "rt_b_char_code_at expects string")
                : xaireOkStar(
                  (idx(xaireResolveIdx(nth(1n, vals), al_len(dv), "rt_b_char_code_at")))(),
                  [true, [al_at(dv, idx)]]
                )
            )
          )
        );
      }
      case "rt_b_string_ref":
      {
        return xaireReqArity(
          2n,
          "rt_b_string_ref",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              (!stringp(dv))
                ? xaireTrap("type", "rt_b_string_ref expects string")
                : xaireOkStar(
                  (iv(xaireReqFixnum(nth(1n, vals), dgen, "rt_b_string_ref")))(idx(xaireResolveIdx(iv, al_len(dv), "rt_b_string_ref"))),
                  [true, [xaireWrapArena(stringRef(dv, idx), astk)]]
                )
            )
          )
        );
      }
      case "rt_b_char_code":
      {
        return xaireReqArity(
          1n,
          "rt_b_char_code",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              (!stringp(dv))
                ? xaireTrap("type", "rt_b_char_code expects string")
                : [true, [((al_len(dv) === 0n) ? 0n : charCode(dv))]]
            )
          )
        );
      }
      case "rt_b_substring":
      {
        return xaireReqArity(
          3n,
          "rt_b_substring",
          vals,
          xaireOkStar(
            (ds(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              (!stringp(ds))
                ? xaireTrap("type", "rt_b_substring expects string")
                : xaireOkStar(
                  (s0(xaireReqFixnum(nth(1n, vals), dgen, "rt_b_substring")))(e0(xaireReqFixnum(nth(2n, vals), dgen, "rt_b_substring"))),
                  (() => {
                    const slen = al_len(ds);
                    const si = xaireClampStrIdx(s0, slen);
                    const ei = xaireClampStrIdx(e0, slen);
                    return [true, [xaireWrapArena(((ei <= si) ? "" : al_sub(ds, si, ei)), astk)]];
                  })()
                )
            )
          )
        );
      }
      case "rt_b_string_downcase":
      {
        return xaireReqArity(
          1n,
          "rt_b_string_downcase",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              stringp(dv)
                ? [true, [xaireWrapArena(stringDowncase(dv), astk)]]
                : xaireTrap("type", "rt_b_string_downcase expects string")
            )
          )
        );
      }
      case "rt_b_bytes_ascii_upcase":
      case "rt_b_bytes_ascii_downcase":
      {
        return xaireReqArity(
          1n,
          rname,
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            ((!stringp(dv)) ? xaireTrap("type", "Expected string") : (al_equal(rname, "rt_b_bytes_ascii_upcase") ? [true, [xaireWrapArena(bytesAsciiUpcase(dv), astk)]] : [true, [xaireWrapArena(bytesAsciiDowncase(dv), astk)]]))
          )
        );
      }
      case "rt_b_string_to_number":
      {
        return xaireReqArity(
          1n,
          "rt_b_string_to_number",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              (!stringp(dv))
                ? xaireTrap("type", "rt_b_string_to_number expects string")
                : (() => {
                  const iv = stringToNumber(dv);
                  return [true, [(al_truthy(xaireFixnumP(iv)) ? iv : xaireWrapArena(iv, astk))]];
                })()
            )
          )
        );
      }
      case "rt_b_string_to_symbol":
      {
        return xaireReqArity(
          1n,
          "rt_b_string_to_symbol",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              stringp(dv)
                ? [true, [stringToSymbol(dv)]]
                : xaireTrap("type", "rt_b_string_to_symbol expects string")
            )
          )
        );
      }
      default:
      {
        return xaireCallRtConv(rname, vals, st);
      }
    }
  })());
}

/**
 * Runtime routines for symbol/int/f64 conversions, list `nth`/`reverse`, string append and map
 * construction/length, falling through to `xaire-call-rt-map`.
 */
// local
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeState} st @caps !try */
function xaireCallRtConv(rname, vals, st) {
  return xaireWithRtCtx((() => {
    switch (rname) {
      case "rt_b_sym":
      {
        return xaireReqArity(
          1n,
          "rt_b_sym",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (((!(dv === null)) && symbolp(dv)) ? [true, [dv]] : (stringp(dv) ? [true, [stringToSymbol(dv)]] : (al_truthy(slicep(dv)) ? [true, [stringToSymbol(sliceToString(dv))]] : xaireTrap("type", "rt_b_sym expects symbol, string, or slice"))))
          )
        );
      }
      case "rt_b_int":
      {
        return xaireReqArity(
          1n,
          "rt_b_int",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (al_truthy(xaireRawP(dv)) ? xaireTrap("type", "rt_b_int expects number, f64, or string") : ((numberp(dv) && (!f64p(dv))) ? [true, [(al_truthy(xaireFixnumP(dv)) ? dv : xaireWrapArena(dv, astk))]] : (stringp(dv) ? (() => {
              const iv = stringToNumber(dv);
              return [true, [(al_truthy(xaireFixnumP(iv)) ? iv : xaireWrapArena(iv, astk))]];
            })() : (f64p(dv) ? xaireRtF64ToInt(dv, astk) : xaireTrap("type", "rt_b_int expects number, f64, or string")))))
          )
        );
      }
      case "rt_b_f64":
      {
        return xaireReqArity(
          1n,
          "rt_b_f64",
          vals,
          xaireOkStar(
            (dv(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (al_truthy(xaireRawP(dv)) ? xaireTrap("type", "rt_b_f64 expects number or string") : (f64p(dv) ? [true, [xaireWrapArena(dv, astk)]] : ((numberp(dv) || stringp(dv)) ? [true, [xaireWrapArena(f64_2(dv), astk)]] : xaireTrap("type", "rt_b_f64 expects number or string"))))
          )
        );
      }
      case "rt_b_f64_to_int":
      {
        return xaireReqArity(
          1n,
          "rt_b_f64_to_int",
          vals,
          xaireOkStar((fv(xaireRtUnboxF64(nth(0n, vals), dgen, mem)))(), xaireRtF64ToInt(fv, astk))
        );
      }
      case "rt_b_f64_to_str":
      {
        return xaireReqArity(
          1n,
          "rt_b_f64_to_str",
          vals,
          xaireOkStar(
            (dv(xaireDerefLiveHref(nth(0n, vals), dgen, agen)))(),
            (() => {
              const [okf, fv] = xaireRtUnboxF64(dv, dgen, mem);
              if (al_truthy(okf)) {
                return [true, [xaireWrapArena(f64ToStr(fv), astk)]];
              } else if ((al_truthy(xaireTagHeadP(fv, sym("trap"))) && al_equal(nth(1n, fv), "type"))) {
                return xaireTrap("type", "Expected integer");
              } else {
                return [null, fv];
              }
            })()
          )
        );
      }
      case "rt_f64_to_str_raw":
      {
        return xaireReqArity(
          1n,
          "rt_f64_to_str_raw",
          vals,
          (() => {
            const fv = xaireUnwrapF64(nth(0n, vals));
            if (f64p(fv)) {
              return [true, [xaireWrapArena(f64ToStr(fv), astk)]];
            } else {
              return xaireTrap("type", "rt_f64_to_str_raw expects f64");
            }
          })()
        );
      }
      case "rt_b_nth":
      {
        return xaireReqArity(
          2n,
          "rt_b_nth",
          vals,
          xaireOkStar(
            (idx(xaireReqFixnum(nth(0n, vals), dgen, "rt_b_nth")))(),
            ((idx < 0n) ? [true, [null]] : xaireRtNthLoop(idx, nth(1n, vals), dgen, mem))
          )
        );
      }
      case "rt_b_reverse":
      {
        return xaireReqArity(
          1n,
          "rt_b_reverse",
          vals,
          xaireOkStar(
            (revl(xaireRtReverseLoop(nth(0n, vals), null, dgen, mem)))(),
            [true, [xaireWrapArena(revl, astk)]]
          )
        );
      }
      case "rt_str_append2":
      case "rt_b_string_append":
      {
        if ((al_equal(rname, "rt_str_append2") && (!(xaireListLen(vals) === 2n)))) {
          return xaireTrap("arity", "rt_str_append2 expects 2 args");
        } else {
          return xaireOkStar(
            (dvals(xaireDerefList(vals, dgen, null)))(),
            (
              al_truthy(xaireAllStrsP(dvals))
                ? [true, [xaireWrapArena(bytesConcat(dvals), astk)]]
                : xaireTrap("type", (rname + " expects strings"))
            )
          );
        }
      }
      case "rt_b_make_map":
      {
        return xaireReqArity(0n, "rt_b_make_map", vals, [true, [xaireWrapArena(new Map(), astk)]]);
      }
      case "rt_b_map_len":
      {
        return xaireReqArity(
          1n,
          "rt_b_map_len",
          vals,
          xaireOkStar(
            (dm(xaireDerefLiveHref(nth(0n, vals), dgen, agen)))(),
            (mapp(dm) ? [true, [xaireMapCount(dm)]] : ((al_truthy(xaireTagHeadP(dm, sym("xaire-href"))) &&
              (nth(2n, dm) === 5n) &&
              al_equal(xaireHrefHdrKind(nth(1n, dm), mem), 168n)) ? [true, [xaireUnwrapInt(xaireMemLoad(mem, (nth(1n, dm) + 8n), "i64"))]] : xaireTrap("type", "Expected map")))
          )
        );
      }
      default:
      {
        return xaireCallRtMap(rname, vals, st);
      }
    }
  })());
}

/**
 * Runtime routines for map get/has/put, FBIP reverse, string ranges and `rt_b_put`, then the
 * fixnum, packed-vector and byte-op fallbacks or an unknown-routine trap.
 */
// local
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeState} st @caps !try */
function xaireCallRtMap(rname, vals, st) {
  return xaireWithRtCtx((() => {
    switch (rname) {
      case "rt_w1d_hash_seed":
      {
        return xaireReqArity(0n, "rt_w1d_hash_seed", vals, [true, [xaireMkI64(0n)]]);
      }
      case "rt_b_map_get":
      case "rt_b_map_get_sym_raw":
      case "rt_b_map_get_raw":
      {
        return xaireReqArity(
          2n,
          rname,
          vals,
          xaireOkStar(
            (dm(xaireDerefMem(nth(0n, vals), dgen, mem)))(
              _err(xaireCheckNoDeadWl([nth(1n, vals)], dgen, agen)),
              dk(xaireDerefMem(nth(1n, vals), dgen, mem))
            ),
            (mapp(dm) ? [true, [xaireMapGetKey(dm, dk, mem)]] : xaireTrap("type", (rname + " expects map")))
          )
        );
      }
      case "rt_b_map_has":
      case "rt_b_map_has_sym_raw":
      case "rt_b_map_has_raw":
      {
        return xaireReqArity(
          2n,
          rname,
          vals,
          xaireOkStar(
            (dm(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              (!mapp(dm))
                ? xaireTrap("type", (rname + " expects map"))
                : xaireOkStar(
                  (_err(xaireCheckNoDeadWl([nth(1n, vals)], dgen, agen)))(dk(xaireDerefMem(nth(1n, vals), dgen, mem))),
                  [true, [(dm.has(xaireMapKey(dk, mem)) ? true : null)]]
                )
            )
          )
        );
      }
      case "rt_b_map_put":
      case "rt_fbip_map_put":
      {
        return xaireReqArity(
          3n,
          rname,
          vals,
          xaireOkStar(
            (dm(xaireDerefMem(nth(0n, vals), dgen, mem)))(
              _err(xaireCheckNoDeadWl([nth(1n, vals)], dgen, agen)),
              dk(xaireDerefMem(nth(1n, vals), dgen, mem))
            ),
            (
              mapp(dm)
                ? [true, [xaireWrapArena(xaireMapPutKey(dm, dk, nth(2n, vals), mem), astk)]]
                : xaireTrap("type", (rname + " expects map"))
            )
          )
        );
      }
      case "rt_fbip_reverse":
      {
        if (((xaireListLen(vals) < 1n) || (xaireListLen(vals) > 2n))) {
          return xaireTrap("arity", "rt_fbip_reverse expects 1 or 2 args");
        } else {
          const tail_2 = ((xaireListLen(vals) >= 2n) ? nth(1n, vals) : null);
          return xaireOkStar(
            (revl(xaireRevAppendDeref(nth(0n, vals), tail_2, dgen, mem)))(),
            [true, [xaireWrapArena(revl, astk)]]
          );
        }
      }
      case "rt_slice_chk":
      case "rt_str_range_to_str":
      case "rt_str_range_to_sym":
      {
        return xaireReqArity(
          3n,
          rname,
          vals,
          xaireOkStar(
            (rinfo(xaireCheckStrRange(nth(0n, vals), nth(1n, vals), nth(2n, vals), dgen, rname)))(),
            (() => {
              switch (rname) {
                case "rt_slice_chk":
                {
                  return [true, [null]];
                }
                case "rt_str_range_to_str":
                {
                  return [true, [xaireWrapArena(al_sub((nth(0n, rinfo)), nth(1n, rinfo), nth(2n, rinfo)), astk)]];
                }
                default:
                {
                  return [true, [stringToSymbol(al_sub((nth(0n, rinfo)), nth(1n, rinfo), nth(2n, rinfo)))]];
                }
              }
            })()
          )
        );
      }
      case "rt_map_get_str_range":
      {
        return xaireReqArity(
          4n,
          "rt_map_get_str_range",
          vals,
          xaireOkStar(
            (dm(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (
              (!mapp(dm))
                ? xaireTrap("type", "rt_map_get_str_range expects map")
                : xaireOkStar(
                  (rinfo(xaireCheckStrRange(nth(1n, vals), nth(2n, vals), nth(3n, vals), dgen, rname)))(),
                  [true, [xaireMkvVal((dm.get(al_sub((nth(0n, rinfo)), nth(1n, rinfo), nth(2n, rinfo))) ?? null))]]
                )
            )
          )
        );
      }
      case "rt_str_range_eq":
      {
        return xaireReqArity(
          4n,
          "rt_str_range_eq",
          vals,
          xaireOkStar(
            (rinfo(xaireCheckStrRange(nth(0n, vals), nth(1n, vals), nth(2n, vals), dgen, rname)))(d4(xaireDeref(nth(3n, vals), dgen))),
            (
              (stringp(d4) || al_truthy(slicep(d4)))
                ? (() => {
                  const s4 = (al_truthy(slicep(d4)) ? sliceToString(d4) : d4);
                  return [true, [(al_equal(al_sub((nth(0n, rinfo)), nth(1n, rinfo), nth(2n, rinfo)), s4) ? true : null)]];
                })()
                : [true, [null]]
            )
          )
        );
      }
      case "rt_b_put":
      {
        return xaireReqArity(
          3n,
          "rt_b_put",
          vals,
          xaireOkStar(
            (coll(xaireDerefMem(nth(0n, vals), dgen, mem)))(),
            (mapp(coll) ? xaireOkStar(
              (_err(xaireCheckNoDeadWl([nth(1n, vals)], dgen, agen)))(dk(xaireDerefMem(nth(1n, vals), dgen, mem))),
              [true, [xaireWrapArena(xaireMapPutKey(coll, dk, nth(2n, vals), mem), astk)]]
            ) : (vecp(coll) ? xaireOkStar(
              (idx(xaireResolveIdx(nth(1n, vals), al_len(coll), "rt_b_put")))(),
              [true, [xaireWrapArena(vecSet(coll, idx, nth(2n, vals)), astk)]]
            ) : ((Array.isArray(coll) ||
              (coll instanceof Float64Array) ||
              (coll instanceof Float32Array) ||
              (coll instanceof Int32Array) ||
              (coll instanceof Uint8Array)) ? xaireCallPackedRt(rname, cons(3n, put), vals, st) : xaireTrap("type", "rt_b_put expects map or vec"))))
          )
        );
      }
      default:
      {
        if (al_truthy(stringEqAt(rname, 0n, "rt_b_fx"))) {
          const op = xaireRtFxName(rname);
          if ((op === null)) {
            return xaireTrap("user", ("unknown runtime routine: " + rname));
          } else {
            return xaireRtFx(op, vals, dgen);
          }
        } else {
          const pspec = xairePackedRtSpec(rname);
          if ((!(pspec === null))) {
            return xaireCallPackedRt(rname, pspec, vals, st);
          } else {
            const bspec = xaireByteOp(rname);
            if ((bspec === null)) {
              return xaireTrap("user", ("unknown runtime routine: " + rname));
            } else {
              return xaireCallByteOp(bspec, vals, st);
            }
          }
        }
      }
    }
  })());
}

/** Checks that every element in a list is a host string for string concatenation routines. */
/** @param {XaaeAnyList} xs @returns {boolean} */
function xaireAllStrsP(xs) {
  return xaireListEvery(
    ((x) => {
      return stringp(x);
    }),
    xs
  );
}

/** Dereferences every element of a list against `dead-gens`, trapping immediately on any dead arena object. */
/** @param {XaaeAnyList} xs @param {XaaeGenSet} deadGens @param {XaaeAnyList} acc @returns {[boolean, unknown]} */
function xaireDerefList(xs, deadGens, acc) {
  if ((xs === null)) {
    return [true, reverse(acc)];
  } else {
    const [ok, dv] = xaireDeref(head(xs), deadGens);
    if ((ok === null)) {
      return [null, dv];
    } else {
      return xaireDerefList(tail(xs), deadGens, cons(dv, acc));
    }
  }
}

/** Check integer index (raw i64 or val int) and support negative indexing */
/** @param {unknown} iv @param {bigint} lenN @param {string} opname */
function xaireResolveIdx(iv, lenN, opname) {
  const idx = xaireUnwrapStrictInt(iv);
  if ((idx === null)) {
    return [null, [sym("trap"), "type", (opname + ": index must be integer")]];
  } else {
    const idx1 = ((idx < 0n) ? (lenN + idx) : idx);
    if (((idx1 < 0n) || (idx1 >= lenN))) {
      return [null, [
        sym("trap"),
        "bounds",
        (opname + ": index " + (al_str(idx) + (" out of bounds [0.." + (al_str(lenN) + ")"))))
      ]];
    } else {
      return [true, idx1];
    }
  }
}

/** Evaluate generic AIR-H arithmetic with the same integer/f64 split as native code. */
/** @param {string} op @param {unknown} a @param {unknown} b @param {XaaeArenaStack} astk */
function xaireEvalHNumOp(op, a, b, astk) {
  if ((f64p(a) && f64p(b) && (!(al_equal(op, "h.mod"))))) {
    return [true, xaireBoxedF64Binop(op, a, b, astk)];
  } else if (((!numberp(a)) || (!numberp(b)))) {
    return [null, [sym("trap"), "type", (op + ": expected integer operands")]];
  } else if (al_equal(op, "h.add")) {
    const r = (a + b);
    return [true, (al_truthy(xaireFixnumP(r)) ? r : xaireWrapArena(r, astk))];
  } else if (al_equal(op, "h.sub")) {
    const r = (a - b);
    return [true, (al_truthy(xaireFixnumP(r)) ? r : xaireWrapArena(r, astk))];
  } else if (al_equal(op, "h.mul")) {
    const r = (a * b);
    return [true, (al_truthy(xaireFixnumP(r)) ? r : xaireWrapArena(r, astk))];
  } else if (al_equal(op, "h.div")) {
    if ((b === 0n)) {
      return [null, [sym("trap"), "div0", "h.div division by zero"]];
    } else {
      const r = al_div(a, b);
      return [true, (al_truthy(xaireFixnumP(r)) ? r : xaireWrapArena(r, astk))];
    }
  } else if (al_equal(op, "h.mod")) {
    if ((b === 0n)) {
      return [null, [sym("trap"), "div0", "h.mod division by zero"]];
    } else {
      const r = al_mod(a, b);
      return [true, (al_truthy(xaireFixnumP(r)) ? r : xaireWrapArena(r, astk))];
    }
  } else {
    return [null, [sym("trap"), "user", ("unknown h num op " + op)]];
  }
}

/** Evaluates 61-bit wrapping fixnum arithmetic and bitwise/shift-mod-64 ops (`h.fx.*`), trapping on non-fixnums or div0. */
/** @param {string} op @param {unknown} a @param {unknown} b */
function xaireEvalHFxOp(op, a, b) {
  if (((!al_truthy(xaireFixnumP(a))) || (!al_truthy(xaireFixnumP(b))))) {
    return [null, [sym("trap"), "type", (op + ": expected fixnum operands")]];
  } else if (al_equal(op, "h.fx.add")) {
    return [true, xaireFxWrap((a + b))];
  } else if (al_equal(op, "h.fx.sub")) {
    return [true, xaireFxWrap((a - b))];
  } else if (al_equal(op, "h.fx.mul")) {
    return [true, xaireFxWrap((a * b))];
  } else if (al_equal(op, "h.fx.div")) {
    if ((b === 0n)) {
      return [null, [sym("trap"), "div0", "h.fx.div division by zero"]];
    } else {
      return [true, xaireFxWrap(al_div(a, b))];
    }
  } else if (al_equal(op, "h.fx.mod")) {
    if ((b === 0n)) {
      return [null, [sym("trap"), "div0", "h.fx.mod division by zero"]];
    } else {
      return [true, xaireFxWrap(al_mod(a, b))];
    }
  } else if (al_equal(op, "h.fx.and")) {
    return [true, (a & b)];
  } else if (al_equal(op, "h.fx.or")) {
    return [true, (a | b)];
  } else if (al_equal(op, "h.fx.xor")) {
    return [true, (a ^ b)];
  } else if (al_equal(op, "h.fx.shl")) {
    return [true, al_wrap((a << ((b & 63n) & 63n)))];
  } else if (al_equal(op, "h.fx.shr")) {
    return [true, (a >> ((b & 63n) & 63n))];
  } else {
    return [null, [sym("trap"), "user", ("unknown h.fx op " + op)]];
  }
}

/** Evaluate AIR-H identity, deep equality, and fixnum or generic numeric comparisons. */
/** @param {string} op @param {unknown} a @param {unknown} b @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem */
function xaireEvalHCmp(op, a, b, deadGens, mem) {
  switch (op) {
    case "h.eq":
    case "h.ne":
    {
      const same = (
        (al_truthy(xaireTagHeadP(a, sym("xaire-href"))) &&
          al_truthy(xaireTagHeadP(b, sym("xaire-href"))))
          ? (al_bool((nth(1n, a) === nth(1n, b))) && al_bool((nth(2n, a) === nth(2n, b))))
          : al_eq(a, b)
      );
      return [true, xaireMkB1((al_equal(op, "h.eq") ? same : al_bool((!al_truthy(same)))))];
    }
    case "h.equal":
    {
      return xaireOkStar((eqr(xaireDeepEqualWl([cons(a, b)], deadGens, mem)))(), [true, xaireMkB1(eqr)]);
    }
    case "h.fx.eq":
    case "h.fx.lt":
    case "h.fx.le":
    case "h.fx.gt":
    case "h.fx.ge":
    {
      if (((!al_truthy(xaireFixnumP(a))) || (!al_truthy(xaireFixnumP(b))))) {
        return xaireTrap("type", (op + ": expected fixnum operands"));
      } else {
        return [true, xaireMkB1(
          (() => {
            switch (op) {
              case "h.fx.eq":
              {
                return al_bool((a === b));
              }
              case "h.fx.lt":
              {
                return al_bool((a < b));
              }
              case "h.fx.le":
              {
                return al_bool((a <= b));
              }
              case "h.fx.gt":
              {
                return al_bool((a > b));
              }
              default:
              {
                return al_bool((a >= b));
              }
            }
          })()
        )];
      }
    }
    default:
    {
      return xaireOkStar(
        (aa(xaireDerefMem(a, deadGens, mem)))(bb(xaireDerefMem(b, deadGens, mem))),
        ((numberp(aa) && numberp(bb)) ? [true, xaireMkB1(
          (() => {
            switch (op) {
              case "h.num.eq":
              {
                return al_bool((aa === bb));
              }
              case "h.lt":
              {
                return al_bool((aa < bb));
              }
              case "h.le":
              {
                return al_bool((aa <= bb));
              }
              case "h.gt":
              {
                return al_bool((aa > bb));
              }
              case "h.ge":
              {
                return al_bool((aa >= bb));
              }
              default:
              {
                return null;
              }
            }
          })()
        )] : (((al_equal(op, "h.num.eq") || al_equal(op, "h.lt") || al_equal(op, "h.gt")) &&
          f64p(aa) &&
          f64p(bb)) ? [true, xaireMkB1(xaireBoxedF64Cmp(op, aa, bb))] : xaireTrap("type", (op + ": expected integer operands"))))
      );
    }
  }
}

/**
 * Evaluates width-masked AIR-L binary integer ops, including `l.sdiv`/`l.srem` INT64_MIN/-1
 * edge cases, 128-bit high-half multiplies (`l.mulh`/`l.umulh`), and `l.rotr32`.
 */
/** @param {string} op @param {unknown} a @param {unknown} b @param {bigint} w */
function xaireEvalLInt2(op, a, b, w) {
  const wty = ((w === 64n) ? "i64" : ("i" + al_str(w)));
  switch (op) {
    case "l.add":
    {
      return [true, xaireMkIntTyped((a + b), wty)];
    }
    case "l.sub":
    {
      return [true, xaireMkIntTyped((a - b), wty)];
    }
    case "l.mul":
    {
      return [true, xaireMkIntTyped((a * b), wty)];
    }
    case "l.and":
    {
      return [true, xaireMkIntTyped(xaireU64And(a, b), wty)];
    }
    case "l.or":
    {
      return [true, xaireMkIntTyped(xaireU64Or(a, b), wty)];
    }
    case "l.xor":
    {
      return [true, xaireMkIntTyped(xaireU64Xor(a, b), wty)];
    }
    case "l.shl":
    {
      return [true, xaireMkI64(xaireIntWrap((xaireUwrap(a, w) * xairePow2(al_mod(b, 64n))), w))];
    }
    case "l.shr":
    {
      return [true, xaireMkI64(xaireIntWrap(al_div(xaireUwrap(a, w), xairePow2(al_mod(b, 64n))), w))];
    }
    case "l.sar":
    {
      return [true, xaireMkI64(xaireIntWrap(al_div(xaireIntWrap(a, w), xairePow2(al_mod(b, 64n))), w))];
    }
    case "l.sdiv":
    case "l.srem":
    {
      const sa = xaireIntWrap(a, w);
      const sb = xaireIntWrap(b, w);
      const wmin = (0n - xairePow2((w - 1n)));
      if ((sb === 0n)) {
        return xaireTrap("div0", (op + " division by zero"));
      } else if (((sa === wmin) && (sb === -1n))) {
        return [true, xaireMkI64((al_equal(op, "l.sdiv") ? wmin : 0n))];
      } else {
        return [true, xaireMkI64(xaireIntWrap((al_equal(op, "l.sdiv") ? xaireTruncDiv(sa, sb) : xaireTruncRem(sa, sb)), w))];
      }
    }
    case "l.udiv":
    case "l.urem":
    {
      const ua = xaireUwrap(a, w);
      const ub = xaireUwrap(b, w);
      if ((ub === 0n)) {
        return xaireTrap("div0", (op + " division by zero"));
      } else {
        return [true, xaireMkI64(xaireIntWrap((al_equal(op, "l.udiv") ? al_div(ua, ub) : al_mod(ua, ub)), w))];
      }
    }
    case "l.mulh":
    {
      return [true, xaireMkI64(xaireI64Wrap(al_div((xaireI64Wrap(a) * xaireI64Wrap(b)), xaireU64Mod())))];
    }
    case "l.umulh":
    {
      return [true, xaireMkI64(xaireI64Wrap(al_div((xaireUwrap(a, 64n) * xaireUwrap(b, 64n)), xaireU64Mod())))];
    }
    case "l.rotr32":
    {
      return [true, xaireMkI64(xaireRotr32(a, b, w))];
    }
    default:
    {
      return xaireTrap("user", ("unknown l int2 op " + op));
    }
  }
}

/** Maps a host boxed tag-5 value (vec, struct, map, f64, typed vecs, etc.) to its Alien heap header subtag byte. */
function xaireHostTag5Subtag(dv) {
  if (vecp(dv)) {
    return 104n;
  } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))) {
    const ki = xaireKindInfo(nth(1n, dv));
    if ((ki === null)) {
      return 104n;
    } else {
      return nth(0n, ki);
    }
  } else if (mapp(dv)) {
    return 168n;
  } else if (f64p(dv)) {
    return 216n;
  } else if (al_truthy(slicep(dv))) {
    return 200n;
  } else if (al_truthy(strbufp(dv))) {
    return 208n;
  } else if ((dv instanceof Float64Array)) {
    return 56n;
  } else if ((dv instanceof Float32Array)) {
    return 88n;
  } else if (Array.isArray(dv)) {
    return 136n;
  } else if ((dv instanceof Int32Array)) {
    return 184n;
  } else if ((dv instanceof Uint8Array)) {
    return 248n;
  } else if (al_truthy(pidp(dv))) {
    return 72n;
  } else if ((al_truthy(futurep(dv)) || al_truthy(xaireTagHeadP(dv, sym("xaire-fut"))))) {
    return 176n;
  } else {
    return null;
  }
}

/** Fast-path `l.load*` over host-represented boxed values (pairs, closures, f64, vecs, strings, maps, headers at -5). */
/** @param {string} op @param {unknown} mty @param {unknown} base @param {unknown} off @param {XaaeGenSet} dgen */
function xaireHostLoadShortcut(op, mty, base, off, dgen) {
  if ((!(al_equal(op, "l.load") || al_equal(op, "l.load.imm") || al_equal(op, "l.load.vol")))) {
    return [null, null];
  } else {
    const [okd, dv] = xaireDeref(base, dgen);
    if ((okd === null)) {
      return [sym("err"), dv];
    } else if ((pairp(dv) && (!al_truthy(xaireRawP(dv))) && (!al_truthy(xaireSpecialValP(dv))))) {
      if ((off === 7n)) {
        return [true, head(dv)];
      } else if ((off === 15n)) {
        return [true, tail(dv)];
      } else {
        return [null, null];
      }
    } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-clo")))) {
      if (((off >= 36n) && (al_mod((off - 36n), 8n) === 0n))) {
        const idx = al_div((off - 36n), 8n);
        const caps = nth(2n, dv);
        if (((idx >= 0n) && (idx < xaireListLen(caps)))) {
          return [true, nth(idx, caps)];
        } else {
          return [null, null];
        }
      } else {
        return [null, null];
      }
    } else if ((f64p(dv) && (off === 3n))) {
      return [true, xaireMkF64(dv)];
    } else if ((vecp(dv) && (off === 3n))) {
      return [true, xaireMkI64(al_len(dv))];
    } else if ((vecp(dv) && (off >= 11n) && (al_mod((off - 11n), 8n) === 0n))) {
      const idx = al_div((off - 11n), 8n);
      if (((idx >= 0n) && (idx < al_len(dv)))) {
        return [true, al_vec_ref(dv, idx)];
      } else {
        return [null, null];
      }
    } else if ((Array.isArray(dv) && (off === 3n))) {
      return [true, xaireMkI64(al_len(dv))];
    } else if ((Array.isArray(dv) && al_equal(mty, "i64") && (off >= 11n) && (al_mod((off - 11n), 8n) === 0n))) {
      const idx = al_div((off - 11n), 8n);
      if (((idx >= 0n) && (idx < al_len(dv)))) {
        return [true, xaireMkI64(al_vec_ref(dv, idx))];
      } else {
        return [null, null];
      }
    } else if (((dv instanceof Float64Array) && (off === 3n))) {
      return [true, xaireMkI64(al_len(dv))];
    } else if (((dv instanceof Float64Array) &&
      al_equal(mty, "f64") &&
      (off >= 11n) &&
      (al_mod((off - 11n), 8n) === 0n))) {
      const idx = al_div((off - 11n), 8n);
      if (((idx >= 0n) && (idx < al_len(dv)))) {
        return [true, xaireMkF64(al_vec_ref(dv, idx))];
      } else {
        return [null, null];
      }
    } else if (((dv instanceof Float32Array) && (off === 3n))) {
      return [true, xaireMkI64(al_len(dv))];
    } else if (((dv instanceof Int32Array) && (off === 3n))) {
      return [true, xaireMkI64(al_len(dv))];
    } else if (((dv instanceof Uint8Array) && (off === 3n))) {
      return [true, xaireMkI64(al_len(dv))];
    } else if ((stringp(dv) && (off === 6n))) {
      return [true, xaireMkI64(al_len(dv))];
    } else if ((stringp(dv) && al_equal(mty, "i8") && (off >= 14n))) {
      const idx = (off - 14n);
      if (((idx >= 0n) && (idx < al_len(dv)))) {
        return [true, xaireMkIntTyped(al_at(dv, idx), "i8")];
      } else if ((idx === al_len(dv))) {
        return [true, xaireMkIntTyped(0n, "i8")];
      } else {
        return [null, null];
      }
    } else if ((stringp(dv) && al_equal(mty, "i64") && (off >= 14n) && ((off - 14n) < al_len(dv)))) {
      return [true, xaireMkI64(xaireStrWord(dv, (off - 14n), 0n, 1n, 0n))];
    } else if ((stringp(dv) && (al_equal(mty, "i16") || al_equal(mty, "i32") || al_equal(mty, "i64")))) {
      const word = xaireHostStrLoad(dv, (off + 2n), xaireTypeBytes(mty), 0n, 0n);
      if ((word === null)) {
        return [null, null];
      } else {
        return [true, xaireMkIntTyped(word, mty)];
      }
    } else if ((stringp(dv) &&
      (al_equal(mty, "f64") || al_equal(mty, "f32")) &&
      (off >= 14n) &&
      (((off - 14n) + (al_equal(mty, "f64") ? 8n : 4n)) <= al_len(dv)))) {
      return [true, xaireMkF64((al_equal(mty, "f64") ? bytesF64At(dv, (off - 14n)) : bytesF32At(dv, (off - 14n))))];
    } else if ((mapp(dv) && (off === 3n))) {
      return [true, xaireMkI64(xaireMapCount(dv))];
    } else if ((mapp(dv) && (off === 11n))) {
      if ((xaireMapCount(dv) === 0n)) {
        return [true, null];
      } else {
        return [true, [sym("xaire-hamt-fallback")]];
      }
    } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-hamt-fallback"))) && (off === 3n))) {
      return [true, xaireMkI64(4294967296n)];
    } else if (((al_eq(dv, true) || ((!(dv === null)) && symbolp(dv))) && al_equal(mty, "val") && (off === 5n))) {
      return [true, (al_eq(dv, true) ? "t" : stringDowncase(symbolToString(dv)))];
    } else if (((!(dv === null)) && symbolp(dv) && (off === 13n))) {
      return [true, xaireMkI64(0n)];
    } else if ((off === -5n)) {
      const st5 = xaireHostTag5Subtag(dv);
      if ((st5 === null)) {
        return [null, null];
      } else {
        const totb = (vecp(dv) ? (16n + (al_len(dv) * 8n)) : (al_truthy(xaireTagHeadP(dv, sym("xaire-struct"))) ? (
          al_equal(nth(1n, dv), "vec")
            ? (16n + (xaireListLen(nth(2n, dv)) * 8n))
            : ((1n + xaireListLen(nth(2n, dv))) * 8n)
        ) : 16n));
        return [true, xaireMkI64(((totb * 256n) + st5))];
      }
    } else {
      return [null, null];
    }
  }
}

/**
 * Byte at object offset `o` of a host string's heap image (header word, length word, payload, NUL terminator), or nil
 * outside the object.
 */
// local
/** @param {string} s @param {bigint} o */
function xaireHostStrByte(s, o) {
  const n = al_len(s);
  if (((o < 0n) || (o > (16n + n)))) {
    return null;
  } else if ((o < 8n)) {
    return al_mod(al_div(((((n + 24n) - al_mod((n + 24n), 8n)) * 256n) + 16n), xairePow2((8n * o))), 256n);
  } else if ((o < 16n)) {
    return al_mod(al_div(n, xairePow2((8n * (o - 8n)))), 256n);
  } else if ((o < (16n + n))) {
    return al_at(s, (o - 16n));
  } else {
    return 0n;
  }
}

/**
 * Little-endian `w`-byte word at object offset `o` of a host string's heap image (the unaligned word loads read the
 * length word and payload), or nil when any byte lies outside the object.
 */
// local
/** @param {string} s @param {bigint} o @param {bigint} w @param {bigint} k @param {unknown} acc */
function xaireHostStrLoad(s, o, w, k, acc) {
  if ((k >= w)) {
    return acc;
  } else {
    const b = xaireHostStrByte(s, (o + k));
    if ((b === null)) {
      return null;
    } else {
      return xaireHostStrLoad(s, o, w, (k + 1n), (acc + (b * xairePow2((8n * k)))));
    }
  }
}

/**
 * Fast-path indexed `l.loadx` over host vectors (scale 8, disp 11) and strings (i8 payload bytes; i16, i32 and i64
 * words anywhere in the string object; f64 and f32 payload floats, f32 held widened like every interpreted f32).
 */
/** @param {unknown} base @param {unknown} idx @param {unknown} scale @param {unknown} disp @param {unknown} mty @param {XaaeGenSet} dgen */
function xaireHostLoadxShortcut(base, idx, scale, disp, mty, dgen) {
  const [okd, dv] = xaireDeref(base, dgen);
  if ((okd === null)) {
    return [sym("err"), dv];
  } else if ((vecp(dv) &&
    al_equal(mty, "val") &&
    (scale === 8n) &&
    (disp === 11n) &&
    (idx >= 0n) &&
    (idx < al_len(dv)))) {
    return [true, al_vec_ref(dv, idx)];
  } else if ((Array.isArray(dv) &&
    al_equal(mty, "i64") &&
    (scale === 8n) &&
    (disp === 11n) &&
    (idx >= 0n) &&
    (idx < al_len(dv)))) {
    return [true, xaireMkI64(al_vec_ref(dv, idx))];
  } else if (((dv instanceof Float64Array) &&
    al_equal(mty, "f64") &&
    (scale === 8n) &&
    (disp === 11n) &&
    (idx >= 0n) &&
    (idx < al_len(dv)))) {
    return [true, xaireMkF64(al_vec_ref(dv, idx))];
  } else if ((stringp(dv) &&
    al_equal(mty, "i8") &&
    (scale === 1n) &&
    ((idx + (disp - 14n)) >= 0n) &&
    ((idx + (disp - 14n)) <= al_len(dv)))) {
    const p = (idx + (disp - 14n));
    return [true, xaireMkIntTyped(((p < al_len(dv)) ? al_at(dv, p) : 0n), "i8")];
  } else if ((stringp(dv) && (al_equal(mty, "i16") || al_equal(mty, "i32") || al_equal(mty, "i64")))) {
    const word = xaireHostStrLoad(dv, ((idx * scale) + (disp + 2n)), xaireTypeBytes(mty), 0n, 0n);
    if ((word === null)) {
      return [sym("err"), [sym("trap"), "bounds", ("l.loadx " + al_str(mty) + " outside the string object")]];
    } else {
      return [true, xaireMkIntTyped(word, mty)];
    }
  } else if ((stringp(dv) && (al_equal(mty, "f64") || al_equal(mty, "f32")))) {
    const p = (((idx * scale) + disp) - 14n);
    if (((p < 0n) || ((p + (al_equal(mty, "f64") ? 8n : 4n)) > al_len(dv)))) {
      return [sym("err"), [sym("trap"), "bounds", ("l.loadx " + al_str(mty) + " outside the string payload")]];
    } else {
      return [true, xaireMkF64((al_equal(mty, "f64") ? bytesF64At(dv, p) : bytesF32At(dv, p)))];
    }
  } else {
    return [null, null];
  }
}

/** Evaluates 64-bit overflow- and carry/borrow-flagging ops (`l.add.ovf`, `l.sub.ovf`, `l.mul.ovf`, `l.add.c`, `l.sub.c`). */
/** @param {string} op @param {unknown} a @param {unknown} b */
function xaireEvalLOvf(op, a, b) {
  const sa = xaireI64Wrap(a);
  const sb = xaireI64Wrap(b);
  if (al_equal(op, "l.add.ovf")) {
    const sum_2 = (sa + sb);
    const res = xaireI64Wrap(sum_2);
    return [true, [xaireMkI64(res), xaireMkB1(al_bool((!(sum_2 === res))))]];
  } else if (al_equal(op, "l.sub.ovf")) {
    const diff = (sa - sb);
    const res = xaireI64Wrap(diff);
    return [true, [xaireMkI64(res), xaireMkB1(al_bool((!(diff === res))))]];
  } else if (al_equal(op, "l.mul.ovf")) {
    const prod = (sa * sb);
    const res = xaireI64Wrap(prod);
    return [true, [xaireMkI64(res), xaireMkB1(al_bool((!(prod === res))))]];
  } else if (al_equal(op, "l.add.c")) {
    const ua = xaireUwrap(a, 64n);
    const ub = xaireUwrap(b, 64n);
    const usum = (ua + ub);
    const carry = al_bool((usum >= xaireU64Mod()));
    return [true, [xaireMkI64(xaireI64Wrap(usum)), xaireMkB1(carry)]];
  } else if (al_equal(op, "l.sub.c")) {
    const ua = xaireUwrap(a, 64n);
    const ub = xaireUwrap(b, 64n);
    const borrow = al_bool((ua < ub));
    return [true, [xaireMkI64(xaireI64Wrap((ua - ub))), xaireMkB1(borrow)]];
  } else {
    return [null, [sym("trap"), "user", ("unknown ovf op " + op)]];
  }
}

/** Evaluates signed and unsigned 64-bit AIR-L integer comparisons (`l.eq`..`l.uge`) returning a `b1`. */
/** @param {string} op @param {unknown} a @param {unknown} b */
function xaireEvalLCmp(op, a, b) {
  const sa = xaireI64Wrap(a);
  const sb = xaireI64Wrap(b);
  const ua = xaireUwrap(a, 64n);
  const ub = xaireUwrap(b, 64n);
  return xaireMkB1((al_equal(op, "l.eq") ? al_bool((ua === ub)) : (al_equal(op, "l.ne") ? al_bool((!(ua === ub))) : (al_equal(op, "l.lt") ? al_bool((sa < sb)) : (al_equal(op, "l.le") ? al_bool((sa <= sb)) : (al_equal(op, "l.gt") ? al_bool((sa > sb)) : (al_equal(op, "l.ge") ? al_bool((sa >= sb)) : (al_equal(op, "l.ult") ? al_bool((ua < ub)) : (al_equal(op, "l.ule") ? al_bool((ua <= ub)) : (al_equal(op, "l.ugt") ? al_bool((ua > ub)) : (al_equal(op, "l.uge") ? al_bool((ua >= ub)) : null)))))))))));
}

/** Evaluates AIR-L scalar IEEE-754 f64/f32 arithmetic, sqrt, exact FMA, and float/int conversions with INT64_MIN sentinel. */
/** @param {string} op @param {XaaeAnyList} args @param {unknown} d0ty */
function xaireEvalLFloat(op, args, d0ty) {
  const isF32 = al_equal(d0ty, "f32");
  switch (op) {
    case "l.fadd":
    case "l.fsub":
    case "l.fmul":
    case "l.fdiv":
    {
      return xaireReqMinArity(
        2n,
        op,
        args,
        xaireOkStar(
          (a(xaireReqF64(nth(0n, args), op)))(b(xaireReqF64(nth(1n, args), op))),
          (() => {
            const r = (() => {
              switch (op) {
                case "l.fadd":
                {
                  return (a + b);
                }
                case "l.fsub":
                {
                  return (a - b);
                }
                case "l.fmul":
                {
                  return (a * b);
                }
                default:
                {
                  return (a / b);
                }
              }
            })();
            return [true, xaireMkF64((al_truthy(isF32) ? xaireRoundF32(r) : r))];
          })()
        )
      );
    }
    case "l.fmin":
    case "l.fmax":
    {
      return xaireReqMinArity(
        2n,
        op,
        args,
        xaireOkStar(
          (a(xaireReqF64(nth(0n, args), op)))(b(xaireReqF64(nth(1n, args), op))),
          [true, xaireMkF64((al_truthy(xaireFcmp((al_equal(op, "l.fmin") ? "olt" : "ogt"), a, b)) ? a : b))]
        )
      );
    }
    case "l.fsqrt":
    {
      return xaireReqMinArity(
        1n,
        "l.fsqrt",
        args,
        xaireOkStar(
          (a(xaireReqF64(nth(0n, args), op)))(),
          (() => {
            const r = f64sqrt(a);
            return [true, xaireMkF64((al_truthy(isF32) ? xaireRoundF32(r) : r))];
          })()
        )
      );
    }
    case "l.ffloor":
    case "l.fceil":
    case "l.ftrunc":
    {
      return xaireReqMinArity(
        1n,
        op,
        args,
        xaireOkStar(
          (a(xaireReqF64(nth(0n, args), op)))(),
          (() => {
            const r = (() => {
              switch (op) {
                case "l.ffloor":
                {
                  return al_f64_floor(a);
                }
                case "l.fceil":
                {
                  return al_f64_ceil(a);
                }
                default:
                {
                  return al_f64_trunc(a);
                }
              }
            })();
            return [true, xaireMkF64(r)];
          })()
        )
      );
    }
    case "l.fma":
    {
      return xaireReqMinArity(
        3n,
        "l.fma",
        args,
        xaireOkStar(
          (a(xaireReqF64(nth(0n, args), op)))(
            b(xaireReqF64(nth(1n, args), op)),
            c(xaireReqF64(nth(2n, args), op))
          ),
          [true, xaireMkF64((al_truthy(isF32) ? xaireF32Fma(a, b, c) : xaireF64Fma(a, b, c)))]
        )
      );
    }
    case "l.fmsub":
    {
      return xaireReqMinArity(
        3n,
        "l.fmsub",
        args,
        xaireOkStar(
          (a(xaireReqF64(nth(0n, args), op)))(
            b(xaireReqF64(nth(1n, args), op)),
            c(xaireReqF64(nth(2n, args), op))
          ),
          (() => {
            const nb = xaireF64NegBits(b);
            return [true, xaireMkF64((al_truthy(isF32) ? xaireF32Fma(a, nb, c) : xaireF64Fma(a, nb, c)))];
          })()
        )
      );
    }
    case "l.f16.widen":
    {
      return xaireReqMinArity(
        1n,
        op,
        args,
        xaireOkStar(
          (h(xaireReqInt(head(args), op)))(),
          [true, xaireMkF64(xaireBits32ToF64(xaireF16WidenBits(xaireUwrap(h, 16n))))]
        )
      );
    }
    case "l.f16.narrow":
    {
      return xaireReqMinArity(
        1n,
        op,
        args,
        xaireOkStar(
          (f(xaireReqF64(head(args), op)))(),
          [true, xaireMkI64(xaireF16NarrowBits(xaireF64ToBits32(f)))]
        )
      );
    }
    case "l.cvt.i64.f64":
    {
      return xaireReqMinArity(
        1n,
        "l.cvt.i64.f64",
        args,
        xaireOkStar((a(xaireReqF64(nth(0n, args), op)))(), [true, xaireMkI64(xaireCvtF64ToI64(a))])
      );
    }
    case "l.cvt.f64.i64":
    {
      return xaireReqMinArity(
        1n,
        "l.cvt.f64.i64",
        args,
        xaireOkStar((a(xaireReqInt(nth(0n, args), op)))(), [true, xaireMkF64(f64_2(xaireI64Wrap(a)))])
      );
    }
    case "l.cvt.f32.f64":
    {
      return xaireReqMinArity(
        1n,
        "l.cvt.f32.f64",
        args,
        xaireOkStar((a(xaireReqF64(nth(0n, args), op)))(), [true, xaireMkF64(xaireRoundF32(a))])
      );
    }
    case "l.cvt.f64.f32":
    {
      return xaireReqMinArity(
        1n,
        "l.cvt.f64.f32",
        args,
        xaireOkStar((a(xaireReqF64(nth(0n, args), op)))(), [true, xaireMkF64(a)])
      );
    }
    default:
    {
      return xaireTrap("user", ("unknown float op " + op));
    }
  }
}

/**
 * SIMD helpers (float lanes stored as raw bits u64/u32)
 * Decodes a raw binary32 or binary64 SIMD lane bit pattern into a host f64.
 */
/** @param {string} ety @param {unknown} bits @returns {number} */
function xaireSimdLaneToF64(ety, bits) {
  if (al_equal(ety, "f32")) {
    return xaireBits32ToF64(bits);
  } else {
    return xaireBitsToF64(bits);
  }
}

/** Encodes a host f64 into a raw binary32 or binary64 SIMD lane bit pattern. */
/** @param {string} ety @param {number} fv */
function xaireSimdF64ToLane(ety, fv) {
  if (al_equal(ety, "f32")) {
    return xaireF64ToBits32(fv);
  } else {
    return xaireF64ToBits(fv);
  }
}

/** Computes single-lane SIMD addition with binary32/binary64 float rounding or width-masked integer wrap. */
/** @param {string} ety @param {unknown} a @param {unknown} b */
function xaireSimdLaneAdd(ety, a, b) {
  if ((al_equal(ety, "f64") || al_equal(ety, "f32"))) {
    const fa = xaireSimdLaneToF64(ety, a);
    const fb = xaireSimdLaneToF64(ety, b);
    return xaireSimdF64ToLane(ety, (() => {
      const r = (fa + fb);
      if (al_equal(ety, "f32")) {
        return xaireRoundF32(r);
      } else {
        return r;
      }
    })());
  } else {
    return xaireIntWrap((a + b), xaireTypeBits(ety));
  }
}

/** Computes single-lane SIMD subtraction with binary32/binary64 float rounding or width-masked integer wrap. */
/** @param {string} ety @param {unknown} a @param {unknown} b */
function xaireSimdLaneSub(ety, a, b) {
  if ((al_equal(ety, "f64") || al_equal(ety, "f32"))) {
    const fa = xaireSimdLaneToF64(ety, a);
    const fb = xaireSimdLaneToF64(ety, b);
    return xaireSimdF64ToLane(ety, (() => {
      const r = (fa - fb);
      if (al_equal(ety, "f32")) {
        return xaireRoundF32(r);
      } else {
        return r;
      }
    })());
  } else {
    return xaireIntWrap((a - b), xaireTypeBits(ety));
  }
}

/** Computes single-lane SIMD multiplication with binary32/binary64 float rounding or width-masked integer wrap. */
/** @param {string} ety @param {unknown} a @param {unknown} b */
function xaireSimdLaneMul(ety, a, b) {
  if ((al_equal(ety, "f64") || al_equal(ety, "f32"))) {
    const fa = xaireSimdLaneToF64(ety, a);
    const fb = xaireSimdLaneToF64(ety, b);
    return xaireSimdF64ToLane(ety, (() => {
      const r = (fa * fb);
      if (al_equal(ety, "f32")) {
        return xaireRoundF32(r);
      } else {
        return r;
      }
    })());
  } else {
    return xaireIntWrap((a * b), xaireTypeBits(ety));
  }
}

/** Computes single-lane SIMD fused multiply-add using exact single-rounding FMA for floats or wrapped int math. */
/** @param {string} ety @param {unknown} a @param {unknown} b @param {unknown} c */
function xaireSimdLaneFma(ety, a, b, c) {
  if ((al_equal(ety, "f64") || al_equal(ety, "f32"))) {
    const fa = xaireSimdLaneToF64(ety, a);
    const fb = xaireSimdLaneToF64(ety, b);
    const fc = xaireSimdLaneToF64(ety, c);
    return xaireSimdF64ToLane(ety, (al_equal(ety, "f32") ? xaireF32Fma(fa, fb, fc) : xaireF64Fma(fa, fb, fc)));
  } else {
    return xaireIntWrap(((a * b) + c), xaireTypeBits(ety));
  }
}

/** Computes single-lane SIMD equality mask (all-ones bitmask on equal non-NaN lanes, 0 otherwise). */
/** @param {string} ety @param {unknown} a @param {unknown} b */
function xaireSimdLaneCmpeq(ety, a, b) {
  if ((al_equal(ety, "f64") || al_equal(ety, "f32"))) {
    const fa = xaireSimdLaneToF64(ety, a);
    const fb = xaireSimdLaneToF64(ety, b);
    const eqp = (al_bool((fa === fa)) && (al_bool((fb === fb)) && al_bool((fa === fb))));
    if (al_truthy(eqp)) {
      if (al_equal(ety, "f32")) {
        return 4294967295n;
      } else {
        return 18446744073709551615n;
      }
    } else {
      return 0n;
    }
  } else if ((a === b)) {
    return -1n;
  } else {
    return 0n;
  }
}

/** Computes single-lane SIMD signed greater-than mask (all-ones bitmask on ordered a > b, 0 otherwise). */
/** @param {string} ety @param {unknown} a @param {unknown} b */
function xaireSimdLaneCmpgt(ety, a, b) {
  if ((al_equal(ety, "f64") || al_equal(ety, "f32"))) {
    const fa = xaireSimdLaneToF64(ety, a);
    const fb = xaireSimdLaneToF64(ety, b);
    const gtp = (al_bool((fa === fa)) && (al_bool((fb === fb)) && al_bool((fa > fb))));
    if (al_truthy(gtp)) {
      if (al_equal(ety, "f32")) {
        return 4294967295n;
      } else {
        return 18446744073709551615n;
      }
    } else {
      return 0n;
    }
  } else if ((a > b)) {
    return -1n;
  } else {
    return 0n;
  }
}

/** Computes single-lane SIMD min (`min-p = t`: a < b ? a : b) or max (`min-p = nil`: a > b ? a : b), matching SSE min/max. */
/** @param {string} ety @param {unknown} a @param {unknown} b @param {boolean} minP */
function xaireSimdLaneMinmax(ety, a, b, minP) {
  if ((al_equal(ety, "f64") || al_equal(ety, "f32"))) {
    const fa = xaireSimdLaneToF64(ety, a);
    const fb = xaireSimdLaneToF64(ety, b);
    const takeA = (
      (fa === fa)
        ? ((fb === fb) ? (al_truthy(minP) ? al_bool((fa < fb)) : al_bool((fa > fb))) : null)
        : null
    );
    if (al_truthy(takeA)) {
      return a;
    } else {
      return b;
    }
  } else if (al_truthy(minP)) {
    if ((a < b)) {
      return a;
    } else {
      return b;
    }
  } else {
    if ((a > b)) {
      return a;
    } else {
      return b;
    }
  }
}

/** Applies a binary lane op (`v.add`, `v.mul`, `v.min`, `v.max`, `v.cmpeq`, `v.cmpgt`) pairwise across two SIMD lane lists. */
/** @param {string} op @param {string} ety @param {XaaeAnyList} xs @param {XaaeAnyList} ys @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireSimdMap2(op, ety, xs, ys, acc) {
  if (((xs === null) || (ys === null))) {
    return reverse(acc);
  } else {
    const a = head(xs);
    const b = head(ys);
    const r = (al_equal(op, "v.add") ? xaireSimdLaneAdd(ety, a, b) : (al_equal(op, "v.sub") ? xaireSimdLaneSub(ety, a, b) : (al_equal(op, "v.mul") ? xaireSimdLaneMul(ety, a, b) : (al_equal(op, "v.min") ? xaireSimdLaneMinmax(ety, a, b, true) : (al_equal(op, "v.max") ? xaireSimdLaneMinmax(ety, a, b, null) : (al_equal(op, "v.cmpgt") ? xaireSimdLaneCmpgt(ety, a, b) : xaireSimdLaneCmpeq(ety, a, b)))))));
    return xaireSimdMap2(op, ety, tail(xs), tail(ys), cons(r, acc));
  }
}

/**
 * Lane-wise `v.div` (xs[i] / ys[i]) or `v.sqrt` (sqrt of xs[i]) over f64 bit-pattern lanes, with the host IEEE-754
 * `f64/` and `f64sqrt` that scalar `l.fdiv` / `l.fsqrt` use (so every lane is bit-identical to the scalar op).
 */
/** @param {string} op @param {XaaeAnyList} xs @param {XaaeAnyList} ys @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireSimdFdivSqrtLoop(op, xs, ys, acc) {
  if (((xs === null) || (ys === null))) {
    return reverse(acc);
  } else {
    const a = xaireSimdLaneToF64("f64", head(xs));
    const r = (al_equal(op, "v.div") ? (a / xaireSimdLaneToF64("f64", head(ys))) : f64sqrt(a));
    return xaireSimdFdivSqrtLoop(op, tail(xs), tail(ys), cons(xaireSimdF64ToLane("f64", r), acc));
  }
}

/** Applies bitwise `v.or`/`v.and`/`v.xor` lane-wise on integer or raw float bit patterns. */
function xaireSimdBitLoop(op, ety, xs, ys, acc) {
  if (((xs === null) || (ys === null))) {
    return reverse(acc);
  } else {
    const k = (al_equal(op, "v.and") ? 0n : (al_equal(op, "v.or") ? 1n : 2n));
    const r = (
      (al_equal(ety, "f64") || al_equal(ety, "f32"))
        ? xaireU64Binop(head(xs), head(ys), k)
        : (() => {
          const w = xaireTypeBits(ety);
          return xaireIntWrap(xaireU64Binop(xaireUwrap(head(xs), w), xaireUwrap(head(ys), w), k), w);
        })()
    );
    return xaireSimdBitLoop(op, ety, tail(xs), tail(ys), cons(r, acc));
  }
}

/** Widens the n low lanes for `v.widen`: f32 bit patterns to f64 bit patterns, i32 lanes (already sign-wrapped) to i64. */
function xaireSimdWidenLoop(sety, dety, xs, n, acc) {
  if (((n <= 0n) || (xs === null))) {
    return reverse(acc);
  } else {
    return xaireSimdWidenLoop(sety, dety, tail(xs), (n - 1n), cons(
      (
        al_equal(dety, "f64")
          ? xaireSimdF64ToLane("f64", xaireSimdLaneToF64(sety, head(xs)))
          : head(xs)
      ),
      acc
    ));
  }
}

/** Drops the first k lanes of a lane list. */
function xaireSimdDrop(xs, k) {
  if (((k <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xaireSimdDrop(tail(xs), (k - 1n));
  }
}

/** Takes the first n lanes of a lane list. */
function xaireSimdTake(xs, n, acc) {
  if (((n <= 0n) || (xs === null))) {
    return reverse(acc);
  } else {
    return xaireSimdTake(tail(xs), (n - 1n), cons(head(xs), acc));
  }
}

/** Applies `xaire-simd-lane-fma` element-wise across three SIMD lane lists for `v.fma`. */
/** @param {string} ety @param {XaaeAnyList} xs @param {XaaeAnyList} ys @param {XaaeAnyList} zs @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireSimdMap3(ety, xs, ys, zs, acc) {
  if (((xs === null) || (ys === null) || (zs === null))) {
    return reverse(acc);
  } else {
    return xaireSimdMap3(ety, tail(xs), tail(ys), tail(zs), cons(xaireSimdLaneFma(ety, head(xs), head(ys), head(zs)), acc));
  }
}

/** Builds a lane list of length n filled with a single broadcast scalar value. */
/** @template A @param {bigint} n @param {A} v @param {readonly A[]} acc @returns {readonly A[]} */
function xaireSimdBcastLoop(n, v, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaireSimdBcastLoop((n - 1n), v, cons(v, acc));
  }
}

/** Loads n contiguous little-endian SIMD lanes from virtual memory (keeping float lanes as raw bits). */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {string} ety @param {bigint} eb @param {bigint} i @param {bigint} n @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireSimdLoadLoop(mem, addr, ety, eb, i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const raw = (al_equal(ety, "f64") ? xaireReadBytesLeLoop(mem, (addr + (i * eb)), 0n, 8n, 0n) : (al_equal(ety, "f32") ? xaireReadBytesLeLoop(mem, (addr + (i * eb)), 0n, 4n, 0n) : xaireUnwrapInt(xaireMemLoad(mem, (addr + (i * eb)), ety))));
    return xaireSimdLoadLoop(mem, addr, ety, eb, al_wrap((i + 1n)), n, cons(raw, acc));
  }
}

/** Stores SIMD lane values contiguously into virtual memory in little-endian element order. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {string} ety @param {bigint} eb @param {XaaeAnyList} elems @param {bigint} i @returns {XaaeMemMap} */
function xaireSimdStoreLoop(mem, addr, ety, eb, elems, i) {
  if ((elems === null)) {
    return mem;
  } else {
    const nm = (al_equal(ety, "f64") ? xaireWriteBytesLeLoop(mem, (addr + (i * eb)), head(elems), 0n, 8n) : (al_equal(ety, "f32") ? xaireWriteBytesLeLoop(mem, (addr + (i * eb)), head(elems), 0n, 4n) : xaireMemStore(mem, (addr + (i * eb)), ety, xaireMkI64(head(elems)))));
    return xaireSimdStoreLoop(nm, addr, ety, eb, tail(elems), al_wrap((i + 1n)));
  }
}

/** Packs the sign/MSB bit of each SIMD lane into an integer bitmask for `v.movemask`. */
/** @param {string} ety @param {XaaeAnyList} elems @param {unknown} bit @param {unknown} acc */
function xaireSimdMovemaskLoop(ety, elems, bit, acc) {
  if ((elems === null)) {
    return acc;
  } else {
    const el = head(elems);
    const msb = (al_equal(ety, "f64") ? al_bool((xaireUwrap(el, 64n) >= xaireI64Half())) : (al_equal(ety, "f32") ? al_bool((xaireUwrap(el, 32n) >= 2147483648n)) : al_bool((xaireIntWrap(el, xaireTypeBits(ety)) < 0n))));
    return xaireSimdMovemaskLoop(ety, tail(elems), (bit * 2n), (al_truthy(msb) ? (acc + bit) : acc));
  }
}

/** Verifies that a SIMD vector value matches an optional explicit `(vec ETY LANES)` type operand. */
/** @param {XaaeAnyList} v0 @param {unknown} mty @returns {boolean} */
function xaireSimdVecMatchesMtyP(v0, mty) {
  return (
    al_bool((mty === null)) ||
    (
      pairp(mty) &&
      (
        al_eq(head(mty), sym("vec")) &&
        (al_equal(nth(1n, mty), nth(1n, v0)) && al_bool((nth(2n, mty) === xaireListLen(nth(2n, v0)))))
      )
    )
  );
}

/** Checks whether a horizontal `v.reduce` reduction operator is valid for integer or float lanes. */
/** @param {string} rop @param {boolean} isFl @returns {boolean} */
function xaireSimdReduceOpOkP(rop, isFl) {
  if ((al_equal(rop, "add") || al_equal(rop, "mul") || al_equal(rop, "min") || al_equal(rop, "max"))) {
    return true;
  } else if ((al_equal(rop, "and") || al_equal(rop, "or") || al_equal(rop, "xor"))) {
    return al_bool((!al_truthy(isFl)));
  } else {
    return null;
  }
}

/**
 * Horizontally reduces SIMD lanes via add, mul, min, max, and, or, or xor for `v.reduce`.
 * Float add/mul accumulate in f64 (one final f32 rounding in the caller), and float min/max propagate NaN from any lane.
 */
/** @param {string} rop @param {string} ety @param {XaaeAnyList} elems @param {unknown} acc */
function xaireSimdReduceLoop(rop, ety, elems, acc) {
  if ((elems === null)) {
    return acc;
  } else {
    const raw = head(elems);
    const isFl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
    const x = (al_truthy(isFl) ? xaireSimdLaneToF64(ety, raw) : raw);
    const nxt = (al_equal(rop, "mul") ? (al_truthy(isFl) ? (acc * x) : xaireIntWrap((acc * x), xaireTypeBits(ety))) : (al_equal(rop, "min") ? (al_truthy(isFl) ? ((!(acc === acc)) ? acc : ((!(x === x)) ? x : ((x < acc) ? x : acc))) : ((x < acc) ? x : acc)) : (al_equal(rop, "max") ? (al_truthy(isFl) ? ((!(acc === acc)) ? acc : ((!(x === x)) ? x : ((x > acc) ? x : acc))) : ((x > acc) ? x : acc)) : (al_equal(rop, "and") ? xaireIntWrap(xaireU64And(acc, x), xaireTypeBits(ety)) : (al_equal(rop, "or") ? xaireIntWrap(xaireU64Or(acc, x), xaireTypeBits(ety)) : (al_equal(rop, "xor") ? xaireIntWrap(xaireU64Xor(acc, x), xaireTypeBits(ety)) : (al_truthy(isFl) ? (acc + x) : xaireIntWrap((acc + x), xaireTypeBits(ety)))))))));
    return xaireSimdReduceLoop(rop, ety, tail(elems), nxt);
  }
}

/**
 * Models baseline x86-64 ISA capabilities reported by `l.cpu.has` (avx2, fma, the vectorizer's `avx2-fma` select, sse2,
 * sse4.2, lzcnt, tzcnt, popcnt, bmi1/2).
 */
/** @param {string} feat @returns {boolean} */
function xaireCpuHasP(feat) {
  const f = stringDowncase(feat);
  return (
    al_equal(f, "avx2") ||
    (
      al_equal(f, "fma") ||
      (
        al_equal(f, "avx2-fma") ||
        (
          al_equal(f, "sse2") ||
          (
            al_equal(f, "sse4.2") ||
            (
              al_equal(f, "lzcnt") ||
              (
                al_equal(f, "tzcnt") ||
                (al_equal(f, "popcnt") || (al_equal(f, "bmi1") || al_equal(f, "bmi2")))
              )
            )
          )
        )
      )
    )
  );
}

/** Separates an optional leading `imm-type` operand from the remaining instruction operands. */
/** @param {XaaeAnyList} args @param {unknown} defaultTy @returns {[unknown, XaaeAnyList]} */
function xaireExtractMtyAndRest(args, defaultTy) {
  if ((pairp(args) && al_eq(head(head(args)), sym("imm-type")))) {
    return cons(nth(1n, head(args)), tail(args));
  } else {
    return cons(defaultTy, args);
  }
}

/** Performs width- and representation-exact equality comparison for atomic `l.cas` (bitwise for floats, width-masked for ints). */
/** @param {unknown} mty @param {unknown} cur @param {unknown} expv @returns {boolean} */
function xaireCasEqP(mty, cur, expv) {
  if (al_equal(mty, "val")) {
    if ((al_truthy(xaireTagHeadP(cur, sym("xaire-href"))) &&
      al_truthy(xaireTagHeadP(expv, sym("xaire-href"))))) {
      return (al_bool((nth(1n, cur) === nth(1n, expv))) && al_bool((nth(2n, cur) === nth(2n, expv))));
    } else {
      return al_eq(cur, expv);
    }
  } else if (al_equal(mty, "f64")) {
    const fc = xaireUnwrapF64(cur);
    const fe = xaireUnwrapF64(expv);
    return (f64p(fc) && (f64p(fe) && al_bool((xaireF64ToBits(fc) === xaireF64ToBits(fe)))));
  } else if (al_equal(mty, "f32")) {
    const fc = xaireUnwrapF64(cur);
    const fe = xaireUnwrapF64(expv);
    return (f64p(fc) && (f64p(fe) && al_bool((xaireF64ToBits32(fc) === xaireF64ToBits32(fe)))));
  } else if (al_equal(mty, "b1")) {
    return al_equal(xaireB1TrueP(cur), xaireB1TrueP(expv));
  } else {
    const w = xaireTypeBits(mty);
    const ic = xaireUnwrapInt(cur);
    const ie = xaireUnwrapInt(expv);
    return (numberp(ic) && (numberp(ie) && al_bool((xaireUwrap(ic, w) === xaireUwrap(ie, w)))));
  }
}

/** Binds instruction result values `rvals` to `dsts`, checks facts, and advances the interpreter PC by 1. */
// local
/** @param {XaaeState} st @param {XaaeAnyList} dsts @param {XaaeAnyList} rvals @param {XaaeAnyList} facts */
function xaireFinishVals(st, dsts, rvals, facts) {
  const fn = xaireStFn(st);
  return xaireOkStar(
    (nenv(
      xaireBindDstsLoop(
        dsts,
        rvals,
        xaireStEnv(st),
        facts,
        xaireStChkf(st),
        xaireStDgen(st),
        xaireStMem(st),
        al_at(fn, 1n)
      )
    ))(),
    [true, xaireStWithPc(st, fn, xaireStBlk(st), al_wrap((xaireStPc(st) + 1n)), nenv)]
  );
}

/** Binds a single instruction result value `res` to `dsts`, checks facts, and advances the interpreter PC by 1. */
// local
/** @param {XaaeState} st @param {XaaeAnyList} dsts @param {unknown} res @param {XaaeAnyList} facts */
function xaireFinish1(st, dsts, res, facts) {
  return xaireFinishVals(st, dsts, [res], facts);
}

/** Binds instruction results against updated memory `nm` and commits the new memory/heap/TC/fuel state. */
// local
/** @param {XaaeState} st @param {XaaeAnyList} dsts @param {XaaeAnyList} rvals @param {XaaeAnyList} facts @param {XaaeIntMap} agen @param {XaaeMemMap} nm @param {bigint} hp @param {XaaeMemMap} tc @param {bigint} fcost @param {XaaeIntMap} asize */
function xaireFinishMem(st, dsts, rvals, facts, agen, nm, hp, tc, fcost, asize) {
  const fn = xaireStFn(st);
  return xaireOkStar(
    (nenv(
      xaireBindDstsLoop(
        dsts,
        rvals,
        xaireStEnv(st),
        facts,
        xaireStChkf(st),
        xaireStDgen(st),
        nm,
        al_at(fn, 1n)
      )
    ))(),
    [true, xaireStWithMem(st, al_wrap((xaireStPc(st) + 1n)), nenv, agen, nm, hp, tc, fcost, asize)]
  );
}

/** Resolves a base pointer and byte offset into a live effective address, optionally enforcing atomic alignment `align-w`. */
// local
/** @param {unknown} baseV @param {unknown} offV @param {string} op @param {XaaeGenSet} dgen @param {XaaeIntMap} agen @param {unknown} alignW */
function xaireResolveMemAddr(baseV, offV, op, dgen, agen, alignW) {
  return xaireOkStar(
    (baddr(xaireBaseAddr(baseV, dgen, agen)))(
      off(xaireReqInt(offV, op)),
      eff(xaireCheckAddrLive((baddr + off), dgen, agen))
    ),
    (
      (al_truthy(alignW) && (!(al_mod(eff, alignW) === 0n)))
        ? xaireTrap("bounds", (op + ": unaligned atomic access"))
        : [true, eff]
    )
  );
}

/**
 * Binds the operands, destination type and interpreter state fields shared by the AIR-L memory
 * handlers `xaire-eval-l-mem` and `xaire-eval-l-mem-atomic` (expects `inst` and `st` in scope).
 */
// macro
function xaireWithLmemCtx(...body) {
  return [sym("let*"), [[sym("op"), [sym("nth"), 2n, sym("inst")]], [sym("args"), [sym("nth"), 3n, sym("inst")]], [sym("dsts"), [sym("nth"), 1n, sym("inst")]], [sym("facts"), [sym("nth"), 4n, sym("inst")]], [sym("d0ty"), [sym("if"), [sym("pairp"), sym("dsts")], [sym("nth"), 1n, [sym("car"), sym("dsts")]], "i64"]], [sym("fn"), [sym("xaire-st-fn"), sym("st")]], [sym("pc"), [sym("xaire-st-pc"), sym("st")]], [sym("env"), [sym("xaire-st-env"), sym("st")]], [sym("vt"), [sym("at"), sym("fn"), 6n]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("agen"), [sym("xaire-st-agen"), sym("st")]], [sym("asize"), [sym("xaire-st-asize"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]], [sym("hp"), [sym("xaire-st-hp"), sym("st")]], [sym("tc"), [sym("xaire-st-tc"), sym("st")]], [sym("mdata"), [sym("xaire-st-data"), sym("st")]]], ...body];
}

/**
 * Executes AIR-L heap allocation, tagging, `l.addr` and plain/atomic loads and stores (incl. indexed),
 * delegating atomics, memcpy/memset and TC slot ops to `xaire-eval-l-mem-atomic`.
 */
/** @param {XaaeAnyList} inst @param {XaaeState} st */
function xaireEvalLMem(inst, st) {
  return xaireWithLmemCtx((() => {
    switch (op) {
      case "l.alloc":
      case "l.alloc.fill":
      {
        const need = (al_equal(op, "l.alloc.fill") ? 3n : 2n);
        if ((xaireListLen(args) < need)) {
          return xaireTrap("arity", (op + " missing args"));
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(args, env, mdata, vt)))(
              sz(xaireReqInt(nth(0n, vals), op)),
              hdr(xaireReqInt(nth(1n, vals), op))
            ),
            (
              (sz < 0n)
                ? xaireTrap("bounds", "l.alloc negative size")
                : (() => {
                  const asz = (() => {
                    const a = (al_div((sz + 7n), 8n) * 8n);
                    if ((a < 8n)) {
                      return 8n;
                    } else {
                      return a;
                    }
                  })();
                  const fcost = (al_equal(op, "l.alloc.fill") ? (1n + al_div(asz, 8n)) : 1n);
                  if (((xaireStFuel(st) - fcost) < 0n)) {
                    return xaireTrap("fuel", (op + " fuel limit exhausted"));
                  } else {
                    const base = hp;
                    const m1 = xaireMemStore(mem, base, "i64", xaireMkI64(hdr));
                    const m2 = (al_equal(op, "l.alloc.fill") ? xaireAllocFillLoop(m1, base, 8n, asz, nth(2n, vals)) : m1);
                    const agen1 = (
                      (xaireStAstk(st) === null)
                        ? agen
                        : xaireRecordAllocGen(agen, base, 0n, asz, head(head(xaireStAstk(st))))
                    );
                    return xaireFinishMem(st, dsts, [xaireMkPtr(base)], facts, agen1, m2, (hp + asz), tc, fcost, mapPut(asize, base, asz));
                  }
                })()
            )
          );
        }
      }
      case "l.tag":
      {
        return xaireReqMinArity(
          2n,
          "l.tag",
          args,
          xaireOkStar(
            (vals(xaireEvalOps(args, env, mdata, vt)))(addr(xaireBaseAddr(nth(0n, vals), dgen, agen))),
            (() => {
              const tg = xaireUnwrapInt(nth(1n, vals));
              if (((tg === null) || (tg < 0n) || (tg > 7n))) {
                return xaireTrap("bounds", "l.tag invalid tag");
              } else {
                return xaireFinish1(st, dsts, xaireMkHref(addr, tg), facts);
              }
            })()
          )
        );
      }
      case "l.addr":
      {
        return xaireReqMinArity(
          1n,
          "l.addr",
          args,
          xaireOkStar(
            (vals(xaireEvalOps(args, env, mdata, vt)))(dv(xaireDeref(nth(0n, vals), dgen))),
            (() => {
              const addr = (al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) ? nth(1n, dv) : (al_truthy(xaireTagHeadP(dv, sym("xaire-ptr"))) ? (() => {
                const p = nth(1n, dv);
                return (p - al_mod(p, 8n));
              })() : ((dv === null) ? 0n : (al_truthy(xaireFixnumP(dv)) ? xaireUwrap((dv * 8n), 64n) : 0n))));
              return xaireFinish1(st, dsts, xaireMkPtr(addr), facts);
            })()
          )
        );
      }
      case "l.load":
      case "l.load.imm":
      case "l.load.vol":
      case "l.load.acq":
      case "l.load.sc":
      {
        const mr = xaireExtractMtyAndRest(args, d0ty);
        const mty = head(mr);
        const rem = tail(mr);
        if ((xaireListLen(rem) < 2n)) {
          return xaireTrap("arity", (op + " expects base and off"));
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(off(xaireReqInt(nth(1n, vals), op))),
            (() => {
              const [okh, hres] = xaireHostLoadShortcut(op, mty, nth(0n, vals), off, dgen);
              if (al_eq(okh, sym("err"))) {
                return [null, hres];
              } else if ((!(okh === null))) {
                return xaireFinish1(st, dsts, hres, facts);
              } else {
                const isAtom = (al_equal(op, "l.load.acq") || al_equal(op, "l.load.sc"));
                return xaireOkStar(
                  (baddr(xaireBaseAddr(nth(0n, vals), dgen, agen)))(eff(xaireCheckAddrLive((baddr + off), dgen, agen))),
                  (
                    (al_truthy(isAtom) && (!(al_mod(eff, xaireTypeBytes(mty)) === 0n)))
                      ? xaireTrap("bounds", (op + ": unaligned atomic access"))
                      : xaireFinish1(st, dsts, xaireMemLoad(mem, eff, mty), facts)
                  )
                );
              }
            })()
          );
        }
      }
      case "l.store":
      case "l.store.vol":
      case "l.store.rel":
      case "l.store.sc":
      case "l.store.wb":
      {
        const mr = xaireExtractMtyAndRest(args, (al_equal(op, "l.store.wb") ? "val" : null));
        const mty0 = head(mr);
        const rem = tail(mr);
        if ((xaireListLen(rem) < 3n)) {
          return xaireTrap("arity", (op + " expects base, off, val"));
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(),
            (() => {
              const mty = ((mty0 === null) ? xaireOpValType(nth(2n, rem), vt) : mty0);
              const alignW = ((al_equal(op, "l.store.rel") || al_equal(op, "l.store.sc")) ? xaireTypeBytes(mty) : null);
              return xaireOkStar(
                (eff(xaireResolveMemAddr(nth(0n, vals), nth(1n, vals), op, dgen, agen, alignW)))(nm(xaireMemStoreSafe(mem, eff, mty, nth(2n, vals), op))),
                [true, xaireStWithMem(st, al_wrap((pc + 1n)), env, agen, nm, hp, tc, 1n, asize)]
              );
            })()
          );
        }
      }
      case "l.loadx":
      {
        const mr = xaireExtractMtyAndRest(args, d0ty);
        const mty = head(mr);
        const rem = tail(mr);
        if ((xaireListLen(rem) < 2n)) {
          return xaireTrap("arity", "l.loadx expects base and idx");
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(idx(xaireReqInt(nth(1n, vals), op))),
            (() => {
              const scale = ((xaireListLen(vals) >= 3n) ? xaireUnwrapInt(nth(2n, vals)) : 8n);
              const disp = ((xaireListLen(vals) >= 4n) ? xaireUnwrapInt(nth(3n, vals)) : 0n);
              if (((scale === null) || (disp === null))) {
                return xaireTrap("type", "l.loadx scale/disp must be integer");
              } else {
                const [okh, hres] = xaireHostLoadxShortcut(nth(0n, vals), idx, scale, disp, mty, dgen);
                if (al_eq(okh, sym("err"))) {
                  return [null, hres];
                } else if ((!(okh === null))) {
                  return xaireFinish1(st, dsts, hres, facts);
                } else {
                  return xaireOkStar(
                    (baddr(xaireBaseAddr(nth(0n, vals), dgen, agen)))(eff(xaireCheckAddrLive((baddr + ((idx * scale) + disp)), dgen, agen))),
                    xaireFinish1(st, dsts, xaireMemLoad(mem, eff, mty), facts)
                  );
                }
              }
            })()
          );
        }
      }
      case "l.storex":
      {
        const mr = xaireExtractMtyAndRest(args, null);
        const mty0 = head(mr);
        const rem = tail(mr);
        if ((xaireListLen(rem) < 3n)) {
          return xaireTrap("arity", "l.storex expects base, idx, val");
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(
              baddr(xaireBaseAddr(nth(0n, vals), dgen, agen)),
              idx(xaireReqInt(nth(1n, vals), op))
            ),
            (() => {
              const nvals = xaireListLen(vals);
              const scale = ((nvals >= 4n) ? xaireUnwrapInt(nth(2n, vals)) : 8n);
              const disp = ((nvals >= 5n) ? xaireUnwrapInt(nth(3n, vals)) : 0n);
              const sval = head(reverse(vals));
              const mty = ((mty0 === null) ? xaireOpValType(head(reverse(rem)), vt) : mty0);
              if (((scale === null) || (disp === null))) {
                return xaireTrap("type", "l.storex scale/disp must be integer");
              } else {
                return xaireOkStar(
                  (eff(xaireCheckAddrLive((baddr + ((idx * scale) + disp)), dgen, agen)))(nm(xaireMemStoreSafe(mem, eff, mty, sval, op))),
                  [true, xaireStWithMem(st, al_wrap((pc + 1n)), env, agen, nm, hp, tc, 1n, asize)]
                );
              }
            })()
          );
        }
      }
      default:
      {
        return xaireEvalLMemAtomic(inst, st);
      }
    }
  })());
}

/**
 * Executes AIR-L atomics (`l.cas`, `l.xchg`, `l.xadd`), fuel-charged `l.memcpy`/`l.memset`,
 * and TC slot `l.tc.load`/`l.tc.store`, trapping on any other memory op.
 */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st */
function xaireEvalLMemAtomic(inst, st) {
  return xaireWithLmemCtx((() => {
    switch (op) {
      case "l.cas":
      {
        const mr = xaireExtractMtyAndRest(args, d0ty);
        const mty = head(mr);
        const rem = tail(mr);
        if ((xaireListLen(rem) < 4n)) {
          return xaireTrap("arity", "l.cas expects base, off, old, new");
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(eff(xaireResolveMemAddr(nth(0n, vals), nth(1n, vals), op, dgen, agen, xaireTypeBytes(mty)))),
            (() => {
              const cur = xaireMemLoad(mem, eff, mty);
              const eqp = xaireCasEqP(mty, cur, nth(2n, vals));
              return xaireOkStar(
                (nm((al_truthy(eqp) ? xaireMemStoreSafe(mem, eff, mty, nth(3n, vals), op) : [true, mem])))(),
                (() => {
                  const res = ((xaireListLen(dsts) === 2n) ? [cur, xaireMkB1(eqp)] : [cur]);
                  return xaireFinishMem(st, dsts, res, facts, agen, nm, hp, tc, 1n, asize);
                })()
              );
            })()
          );
        }
      }
      case "l.xchg":
      case "l.xadd":
      {
        const mr = xaireExtractMtyAndRest(args, d0ty);
        const mty = head(mr);
        const rem = tail(mr);
        if ((xaireListLen(rem) < 3n)) {
          return xaireTrap("arity", (op + " expects base, off, val"));
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(eff(xaireResolveMemAddr(nth(0n, vals), nth(1n, vals), op, dgen, agen, xaireTypeBytes(mty)))),
            (() => {
              const cur = xaireMemLoad(mem, eff, mty);
              const arg = nth(2n, vals);
              return xaireOkStar(
                (newv(
                  (
                    al_equal(op, "l.xchg")
                      ? [true, arg]
                      : xaireOkStar(
                        (ia(xaireReqInt(arg, op)))(),
                        (() => {
                          const ic = xaireUnwrapInt(cur);
                          return [true, xaireMkIntTyped(((numberp(ic) ? ic : 0n) + ia), mty)];
                        })()
                      )
                  )
                ))(nm(xaireMemStoreSafe(mem, eff, mty, newv, op))),
                xaireFinishMem(st, dsts, [cur], facts, agen, nm, hp, tc, 1n, asize)
              );
            })()
          );
        }
      }
      case "l.memcpy":
      case "l.memset":
      {
        return xaireReqMinArity(
          3n,
          op,
          args,
          xaireOkStar(
            (vals(xaireEvalOps(args, env, mdata, vt)))(
              daddr(xaireBaseAddr(nth(0n, vals), dgen, agen)),
              arg1(
                (
                  al_equal(op, "l.memcpy")
                    ? xaireBaseAddr(nth(1n, vals), dgen, agen)
                    : xaireReqInt(nth(1n, vals), op)
                )
              ),
              n(xaireReqInt(nth(2n, vals), op))
            ),
            ((n < 0n) ? xaireTrap("bounds", (op + " negative length")) : (((xaireStFuel(st) - (1n + n)) < 0n) ? xaireTrap("fuel", (op + " fuel limit exhausted")) : (() => {
              const nm = (
                al_equal(op, "l.memcpy")
                  ? xaireMemcpy(mem, daddr, arg1, n)
                  : xaireMemsetLoop(mem, daddr, arg1, 0n, n)
              );
              return [true, xaireStWithMem(st, al_wrap((pc + 1n)), env, agen, nm, hp, tc, (1n + n), asize)];
            })()))
          )
        );
      }
      case "l.tc.load":
      {
        const mr = xaireExtractMtyAndRest(args, d0ty);
        const mty = head(mr);
        const rem = tail(mr);
        const nrem = xaireListLen(rem);
        const sname = ((pairp(rem) && pairp(head(rem))) ? nth(1n, head(rem)) : "");
        const sinfo = xaireTcSlotInfo(sname);
        const qw = xaireTcSlotQwords(sname);
        if ((sinfo === null)) {
          return xaireTrap("user", ("unknown TC slot: " + sname));
        } else if (((!(nrem === 1n)) && (!(nrem === 2n)))) {
          return xaireTrap("arity", "l.tc.load expects slot [idx]");
        } else {
          return xaireOkStar(
            (ivals(xaireEvalOps(tail(rem), env, mdata, vt)))(idx((pairp(ivals) ? xaireReqInt(head(ivals), op) : [true, 0n]))),
            (
              (pairp(ivals) && ((idx < 0n) || (idx >= qw)))
                ? xaireTrap("bounds", ("l.tc.load index out of bounds for " + sname))
                : (() => {
                  const rawV = (tc.get((nth(0n, sinfo) + (idx * 8n))) ?? null);
                  const res = ((!(rawV === null)) ? rawV : (al_truthy(nth(1n, sinfo)) ? null : (al_equal(mty, "val") ? null : (al_equal(mty, "ptr") ? xaireMkPtr(0n) : (al_equal(mty, "f64") ? xaireMkF64(f64_2(0n)) : xaireMkI64(0n))))));
                  return xaireFinish1(st, dsts, res, facts);
                })()
            )
          );
        }
      }
      case "l.tc.store":
      {
        const mr = xaireExtractMtyAndRest(args, null);
        const rem = tail(mr);
        const sname = ((pairp(rem) && pairp(head(rem))) ? nth(1n, head(rem)) : "");
        const sinfo = xaireTcSlotInfo(sname);
        const qw = xaireTcSlotQwords(sname);
        if ((sinfo === null)) {
          return xaireTrap("user", ("unknown TC slot: " + sname));
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(tail(rem), env, mdata, vt)))(),
            (() => {
              const nvals = xaireListLen(vals);
              if (((nvals < 1n) || (nvals > 2n))) {
                return xaireTrap("arity", "l.tc.store expects slot [idx] val");
              } else {
                return xaireOkStar(
                  (idx(((nvals === 2n) ? xaireReqInt(nth(0n, vals), op) : [true, 0n])))(),
                  (
                    ((nvals === 2n) && ((idx < 0n) || (idx >= qw)))
                      ? xaireTrap("bounds", ("l.tc.store index out of bounds for " + sname))
                      : (() => {
                        const sv = ((nvals === 2n) ? nth(1n, vals) : nth(0n, vals));
                        const ntc = mapPut(tc, (nth(0n, sinfo) + (idx * 8n)), sv);
                        return [true, xaireStWithMem(st, al_wrap((pc + 1n)), env, agen, mem, hp, ntc, 1n, asize)];
                      })()
                  )
                );
              }
            })()
          );
        }
      }
      default:
      {
        return xaireTrap("user", ("unhandled mem op " + op));
      }
    }
  })());
}

/** Initializes payload slots (from offset 8 to limit) of an `l.alloc.fill` allocation with a repeated fill value. */
/** @param {XaaeMemMap} mem @param {unknown} base @param {unknown} off @param {unknown} limit @param {unknown} v @returns {XaaeMemMap} */
function xaireAllocFillLoop(mem, base, off, limit, v) {
  if ((off >= limit)) {
    return mem;
  } else {
    return xaireAllocFillLoop(xaireMemStore(mem, (base + off), "val", v), base, (off + 8n), limit, v);
  }
}

/**
 * Binds the operands, destination type and interpreter state fields shared by the AIR-L SIMD
 * handlers `xaire-eval-simd` and `xaire-eval-simd-lanes` (expects `inst` and `st` in scope).
 */
// macro
function xaireWithSimdCtx(...body) {
  return [sym("let*"), [[sym("op"), [sym("nth"), 2n, sym("inst")]], [sym("args"), [sym("nth"), 3n, sym("inst")]], [sym("dsts"), [sym("nth"), 1n, sym("inst")]], [sym("facts"), [sym("nth"), 4n, sym("inst")]], [sym("d0ty"), [sym("if"), [sym("pairp"), sym("dsts")], [sym("nth"), 1n, [sym("car"), sym("dsts")]], null]], [sym("fn"), [sym("xaire-st-fn"), sym("st")]], [sym("blk"), [sym("xaire-st-blk"), sym("st")]], [sym("pc"), [sym("xaire-st-pc"), sym("st")]], [sym("env"), [sym("xaire-st-env"), sym("st")]], [sym("vt"), [sym("at"), sym("fn"), 6n]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("agen"), [sym("xaire-st-agen"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]], [sym("mdata"), [sym("xaire-st-data"), sym("st")]]], ...body];
}

/** Sum a group of signed products exactly so the caller can wrap once at the specified output width. */
// local
function xaireSdotSum(xs, ys, count, acc) {
  if ((count === 0n)) {
    return acc;
  } else {
    return xaireSdotSum(tail(xs), tail(ys), al_wrap((count - 1n)), (acc + (head(xs) * head(ys))));
  }
}

/** Walk the disjoint groups and accumulate modulo 2^32 in each output lane. */
// local
function xaireSdotLanes(cs, xs, ys, count, out) {
  if ((cs === null)) {
    return reverse(out);
  } else {
    return xaireSdotLanes(tail(cs), xaireSimdDrop(xs, count), xaireSimdDrop(ys, count), count, cons(xaireIntWrap(xaireSdotSum(xs, ys, count, head(cs)), 32n), out));
  }
}

/** Check operand lane kinds and widths before interpreting the signed-dot groups. */
// local
function xaireSdot(cs, xs, ys) {
  const ety = nth(1n, xs);
  const count = (al_equal(ety, "i8") ? 4n : (al_equal(ety, "i16") ? 2n : 0n));
  if (((count > 0n) &&
    al_truthy(xaireTagHeadP(cs, sym("xaire-vec"))) &&
    al_truthy(xaireTagHeadP(xs, sym("xaire-vec"))) &&
    al_truthy(xaireTagHeadP(ys, sym("xaire-vec"))) &&
    al_equal(nth(1n, cs), "i32") &&
    al_equal(nth(1n, ys), ety) &&
    (xaireListLen(nth(2n, cs)) === 4n) &&
    (xaireListLen(nth(2n, xs)) === al_wrap((count * 4n))) &&
    (xaireListLen(nth(2n, ys)) === al_wrap((count * 4n))))) {
    return [true, xaireMkVec("i32", xaireSdotLanes(nth(2n, cs), nth(2n, xs), nth(2n, ys), count, null))];
  } else {
    return xaireTrap("type", "v.sdot expects i32x4 and matching i8x16 or i16x8 operands");
  }
}

/** Convert raw lane bits directly so host float conversion cannot alter a NaN payload. */
// local
/** @param {boolean} widen @param {readonly unknown[]} xs @param {bigint} n @param {readonly unknown[]} out @returns {readonly unknown[]} */
function xaireF16Lanes(widen, xs, n, out) {
  if ((n === 0n)) {
    return reverse(out);
  } else {
    const bits = (
      al_truthy(widen)
        ? xaireF16WidenBits(head(xs))
        : xaireIntWrap(xaireF16NarrowBits(head(xs)), 16n)
    );
    return xaireF16Lanes(widen, tail(xs), al_wrap((n - 1n)), cons(bits, out));
  }
}

/** Interpret both vector conversion shapes and reject invalid half selectors or lane types. */
// local
/** @param {string} op @param {XaaeAnyList} args @param {unknown} env @param {unknown} mdata @param {unknown} vt */
function xaireEvalVF16(op, args, env, mdata, vt) {
  return xaireReqMinArity(
    2n,
    op,
    args,
    xaireOkStar(
      (xs(xaireEvalOps(args, env, mdata, vt)))(),
      (() => {
        const lo = nth(0n, xs);
        const hi = nth(1n, xs);
        if (al_equal(op, "v.f16.widen")) {
          return xaireOkStar(
            (half(xaireReqInt(hi, op)))(),
            (
              (al_truthy(xaireTagHeadP(lo, sym("xaire-vec"))) &&
                al_truthy(xaireSimdVecMatchesMtyP(lo, [sym("vec"), "i16", 8n])) &&
                ((half === 0n) || (half === 1n)))
                ? [true, xaireMkVec("f32", xaireF16Lanes(true, xaireSimdDrop(nth(2n, lo), (half * 4n)), 4n, null))]
                : xaireTrap("type", "v.f16.widen expects i16x8 and a half selector (0 or 1)")
            )
          );
        } else if ((al_truthy(xaireTagHeadP(lo, sym("xaire-vec"))) &&
          al_truthy(xaireTagHeadP(hi, sym("xaire-vec"))) &&
          al_truthy(xaireSimdVecMatchesMtyP(lo, [sym("vec"), "f32", 4n])) &&
          al_truthy(xaireSimdVecMatchesMtyP(hi, [sym("vec"), "f32", 4n])))) {
          return [true, xaireMkVec("i16", xaireF16Lanes(null, append(nth(2n, lo), nth(2n, hi)), 8n, null))];
        } else {
          return xaireTrap("type", "v.f16.narrow expects two f32x4 vectors");
        }
      })()
    )
  );
}

/**
 * Executes AIR-L SIMD memory, elementwise, fused and dot operations, delegating lane operations to
 * `xaire-eval-simd-lanes`.
 */
/** @param {XaaeAnyList} inst @param {XaaeState} st */
function xaireEvalSimd(inst, st) {
  return xaireWithSimdCtx((() => {
    switch (op) {
      case "v.load":
      {
        const mr = xaireExtractMtyAndRest(args, d0ty);
        const vty = head(mr);
        const rem = tail(mr);
        if (((!(pairp(vty) && al_eq(head(vty), sym("vec")))) || (xaireListLen(rem) < 2n))) {
          return xaireTrap("type", "v.load invalid vector type or args");
        } else {
          const ety = nth(1n, vty);
          const lanes = nth(2n, vty);
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(eff(xaireResolveMemAddr(nth(0n, vals), nth(1n, vals), op, dgen, agen, null))),
            xaireFinish1(st, dsts, xaireMkVec(ety, xaireSimdLoadLoop(mem, eff, ety, xaireTypeBytes(ety), 0n, lanes, null)), facts)
          );
        }
      }
      case "v.store":
      {
        const mr = xaireExtractMtyAndRest(args, null);
        const rem = tail(mr);
        if ((xaireListLen(rem) < 3n)) {
          return xaireTrap("arity", "v.store expects base, off, vec");
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(),
            (() => {
              const vv = nth(2n, vals);
              if ((!(al_truthy(xaireTagHeadP(vv, sym("xaire-vec")))))) {
                return xaireTrap("type", "v.store expects vector value");
              } else {
                return xaireOkStar(
                  (eff(xaireResolveMemAddr(nth(0n, vals), nth(1n, vals), op, dgen, agen, null)))(),
                  (() => {
                    const ety = nth(1n, vv);
                    const nm = xaireSimdStoreLoop(mem, eff, ety, xaireTypeBytes(ety), nth(2n, vv), 0n);
                    return [true, xaireStWithMem(
                      st,
                      al_wrap((pc + 1n)),
                      env,
                      agen,
                      nm,
                      al_vec_ref(st, 11n),
                      al_vec_ref(st, 12n),
                      1n,
                      al_vec_ref(st, 20n)
                    )];
                  })()
                );
              }
            })()
          );
        }
      }
      case "v.broadcast":
      {
        const mr = xaireExtractMtyAndRest(args, d0ty);
        const vty = head(mr);
        const rem = tail(mr);
        if (((!(pairp(vty) && al_eq(head(vty), sym("vec")))) || (xaireListLen(rem) < 1n))) {
          return xaireTrap("type", "v.broadcast invalid vector type or args");
        } else {
          const ety = nth(1n, vty);
          const lanes = nth(2n, vty);
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(
              sv(
                (
                  (al_equal(ety, "f64") || al_equal(ety, "f32"))
                    ? xaireOkStar(
                      (fv(xaireReqF64(nth(0n, vals), op)))(),
                      [true, xaireSimdF64ToLane(ety, (al_equal(ety, "f32") ? xaireRoundF32(fv) : fv))]
                    )
                    : xaireOkStar((iv(xaireReqInt(nth(0n, vals), op)))(), [true, xaireIntWrap(iv, xaireTypeBits(ety))])
                )
              )
            ),
            xaireFinish1(st, dsts, xaireMkVec(ety, xaireSimdBcastLoop(lanes, sv, null)), facts)
          );
        }
      }
      case "v.add":
      case "v.sub":
      case "v.mul":
      case "v.min":
      case "v.max":
      case "v.cmpeq":
      case "v.cmpgt":
      case "v.or":
      case "v.and":
      case "v.xor":
      {
        if ((xaireListLen(args) < 2n)) {
          return xaireTrap("arity", (op + " expects 2 vectors"));
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(args, env, mdata, vt)))(),
            (() => {
              const v0 = nth(0n, vals);
              const v1 = nth(1n, vals);
              if (((!(al_truthy(xaireTagHeadP(v0, sym("xaire-vec"))))) ||
                (!(al_truthy(xaireTagHeadP(v1, sym("xaire-vec"))))) ||
                (!(al_equal(nth(1n, v0), nth(1n, v1)))) ||
                (!(xaireListLen(nth(2n, v0)) === xaireListLen(nth(2n, v1)))))) {
                return xaireTrap("type", (op + " expects matching xaire-vec operands"));
              } else {
                const ety = nth(1n, v0);
                const lanes = (
                  (al_equal(op, "v.or") || al_equal(op, "v.and") || al_equal(op, "v.xor"))
                    ? xaireSimdBitLoop(op, ety, nth(2n, v0), nth(2n, v1), null)
                    : xaireSimdMap2(op, ety, nth(2n, v0), nth(2n, v1), null)
                );
                return xaireFinish1(st, dsts, xaireMkVec(ety, lanes), facts);
              }
            })()
          );
        }
      }
      case "v.sdot":
      {
        return xaireOkStar(
          (vs(xaireEvalOps(args, env, mdata, vt)))(v(xaireSdot(nth(0n, vs), nth(1n, vs), nth(2n, vs)))),
          xaireFinish1(st, dsts, v, facts)
        );
      }
      case "v.fma":
      {
        if ((xaireListLen(args) < 3n)) {
          return xaireTrap("arity", "v.fma expects 3 vectors");
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(args, env, mdata, vt)))(),
            (() => {
              const v0 = nth(0n, vals);
              const v1 = nth(1n, vals);
              const v2 = nth(2n, vals);
              if (((!(al_truthy(xaireTagHeadP(v0, sym("xaire-vec"))))) ||
                (!(al_truthy(xaireTagHeadP(v1, sym("xaire-vec"))))) ||
                (!(al_truthy(xaireTagHeadP(v2, sym("xaire-vec"))))) ||
                (!(al_equal(nth(1n, v0), nth(1n, v1)))) ||
                (!(al_equal(nth(1n, v0), nth(1n, v2)))) ||
                (!(xaireListLen(nth(2n, v0)) === xaireListLen(nth(2n, v1)))) ||
                (!(xaireListLen(nth(2n, v0)) === xaireListLen(nth(2n, v2)))))) {
                return xaireTrap("type", "v.fma expects matching xaire-vec operands");
              } else {
                const ety = nth(1n, v0);
                return xaireFinish1(st, dsts, xaireMkVec(ety, xaireSimdMap3(ety, nth(2n, v0), nth(2n, v1), nth(2n, v2), null)), facts);
              }
            })()
          );
        }
      }
      case "v.movemask":
      {
        const hasTy = (pairp(args) && al_eq(head(head(args)), sym("imm-type")));
        const mty = (al_truthy(hasTy) ? nth(1n, head(args)) : null);
        const rem = (al_truthy(hasTy) ? tail(args) : args);
        if ((!(xaireListLen(rem) === 1n))) {
          return xaireTrap("arity", "v.movemask expects exactly 1 vector");
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(),
            (() => {
              const v0 = nth(0n, vals);
              if ((!(al_truthy(xaireTagHeadP(v0, sym("xaire-vec")))))) {
                return xaireTrap("type", "v.movemask expects xaire-vec");
              } else if ((!(al_truthy(xaireSimdVecMatchesMtyP(v0, mty))))) {
                return xaireTrap("type", "v.movemask operand mismatches imm-type");
              } else {
                return xaireFinish1(st, dsts, xaireMkI64(xaireSimdMovemaskLoop(nth(1n, v0), nth(2n, v0), 1n, 0n)), facts);
              }
            })()
          );
        }
      }
      default:
      {
        return xaireEvalSimdLanes(inst, st);
      }
    }
  })());
}

/**
 * Executes the lane-wise SIMD ops `v.div`, `v.sqrt` (f64 lanes only), `v.reduce`, `v.widen`, `v.extract` and the
 * no-op `v.zeroupper`, trapping on any other SIMD op.
 */
// local
/** @param {XaaeAnyList} inst @param {XaaeState} st */
function xaireEvalSimdLanes(inst, st) {
  return xaireWithSimdCtx((() => {
    switch (op) {
      case "v.f16.widen":
      case "v.f16.narrow":
      {
        return xaireOkStar((v(xaireEvalVF16(op, args, env, mdata, vt)))(), xaireFinish1(st, dsts, v, facts));
      }
      case "v.div":
      case "v.sqrt":
      {
        const n = (al_equal(op, "v.div") ? 2n : 1n);
        if ((!(xaireListLen(args) === n))) {
          return xaireTrap("arity", (op + ((n === 2n) ? " expects 2 vectors" : " expects 1 vector")));
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(args, env, mdata, vt)))(),
            (() => {
              const v0 = nth(0n, vals);
              const v1 = nth(al_wrap((n - 1n)), vals);
              if (((!(al_truthy(xaireTagHeadP(v0, sym("xaire-vec"))))) ||
                (!(al_truthy(xaireTagHeadP(v1, sym("xaire-vec"))))) ||
                (!(al_equal(nth(1n, v0), "f64"))) ||
                (!(al_equal(nth(1n, v1), "f64"))) ||
                (!(xaireListLen(nth(2n, v0)) === xaireListLen(nth(2n, v1)))))) {
                return xaireTrap("type", (op + " expects matching f64 xaire-vec operands"));
              } else {
                return xaireFinish1(st, dsts, xaireMkVec("f64", xaireSimdFdivSqrtLoop(op, nth(2n, v0), nth(2n, v1), null)), facts);
              }
            })()
          );
        }
      }
      case "v.reduce":
      {
        const hasRop = (pairp(args) && al_eq(head(head(args)), sym("imm-sym")));
        const rop = (al_truthy(hasRop) ? stringDowncase(nth(1n, head(args))) : "add");
        const rem0 = (al_truthy(hasRop) ? tail(args) : args);
        const hasTy = (pairp(rem0) && al_eq(head(head(rem0)), sym("imm-type")));
        const mty = (al_truthy(hasTy) ? nth(1n, head(rem0)) : null);
        const rem = (al_truthy(hasTy) ? tail(rem0) : rem0);
        if ((!(xaireListLen(rem) === 1n))) {
          return xaireTrap("arity", "v.reduce expects exactly 1 vector");
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(),
            (() => {
              const v0 = nth(0n, vals);
              if (((!(al_truthy(xaireTagHeadP(v0, sym("xaire-vec"))))) || (nth(2n, v0) === null))) {
                return xaireTrap("type", "v.reduce expects non-empty xaire-vec");
              } else if ((!(al_truthy(xaireSimdVecMatchesMtyP(v0, mty))))) {
                return xaireTrap("type", "v.reduce operand mismatches imm-type");
              } else {
                const ety = nth(1n, v0);
                const es = nth(2n, v0);
                const isFl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
                if ((!(al_truthy(xaireSimdReduceOpOkP(rop, isFl))))) {
                  return xaireTrap("type", ("v.reduce invalid reduction op " + rop));
                } else {
                  const init = (al_truthy(isFl) ? xaireSimdLaneToF64(ety, head(es)) : head(es));
                  const red0 = xaireSimdReduceLoop(rop, ety, tail(es), init);
                  const red = (al_equal(ety, "f32") ? xaireRoundF32(red0) : red0);
                  const res = (al_truthy(isFl) ? xaireMkF64(red) : xaireMkIntTyped(red, ety));
                  return xaireFinish1(st, dsts, res, facts);
                }
              }
            })()
          );
        }
      }
      case "v.widen":
      {
        const mr = xaireExtractMtyAndRest(args, d0ty);
        const vty = head(mr);
        const rem = tail(mr);
        if (((!(pairp(vty) && al_eq(head(vty), sym("vec")))) || (!(xaireListLen(rem) === 1n)))) {
          return xaireTrap("type", "v.widen invalid vector type or args");
        } else {
          return xaireOkStar(
            (vals(xaireEvalOps(rem, env, mdata, vt)))(),
            (() => {
              const v0 = nth(0n, vals);
              if (((!(al_truthy(xaireTagHeadP(v0, sym("xaire-vec"))))) ||
                (xaireListLen(nth(2n, v0)) < nth(2n, vty)))) {
                return xaireTrap("type", "v.widen expects a xaire-vec with enough lanes");
              } else {
                const res = xaireMkVec(
                  nth(1n, vty),
                  xaireSimdWidenLoop(nth(1n, v0), nth(1n, vty), nth(2n, v0), nth(2n, vty), null)
                );
                return xaireFinish1(st, dsts, res, facts);
              }
            })()
          );
        }
      }
      case "v.extract":
      {
        const mr = xaireExtractMtyAndRest(args, d0ty);
        const rty = head(mr);
        const rem = tail(mr);
        const kOp = ((pairp(rem) && pairp(tail(rem))) ? nth(1n, rem) : null);
        const k = ((pairp(kOp) && al_eq(head(kOp), sym("imm-i"))) ? nth(1n, kOp) : -1n);
        if (((rty === null) || (k < 0n) || (!(xaireListLen(rem) === 2n)))) {
          return xaireTrap("type", "v.extract expects a type, a vector and an immediate index");
        } else {
          return xaireOkStar(
            (vals(xaireEvalOpsLoop([head(rem)], env, mdata, vt, null)))(),
            (() => {
              const v0 = nth(0n, vals);
              const ety = (al_truthy(xaireTagHeadP(v0, sym("xaire-vec"))) ? nth(1n, v0) : null);
              const es = ((ety === null) ? null : nth(2n, v0));
              const vecP = (pairp(rty) && al_eq(head(rty), sym("vec")));
              const m = (al_truthy(vecP) ? nth(2n, rty) : 1n);
              const first = (k * m);
              if (((ety === null) || ((first + m) > xaireListLen(es)))) {
                return xaireTrap("type", "v.extract lane or part out of range");
              } else {
                const part = xaireSimdTake(xaireSimdDrop(es, first), m, null);
                const lane = head(part);
                const res = (al_truthy(vecP) ? xaireMkVec(ety, part) : ((al_equal(ety, "f64") || al_equal(ety, "f32")) ? xaireMkF64(xaireSimdLaneToF64(ety, lane)) : xaireMkIntTyped(lane, ety)));
                return xaireFinish1(st, dsts, res, facts);
              }
            })()
          );
        }
      }
      case "v.zeroupper":
      {
        return [true, xaireStWithPc(st, fn, blk, al_wrap((pc + 1n)), env)];
      }
      default:
      {
        return xaireTrap("user", ("unknown simd op " + op));
      }
    }
  })());
}

/** Allocates a fresh mutable register-file `!vec` (for `nregs <= 48`) with slot 0 = nil, slot 1 = slot-map, slots 2..n-1 = unbound. */
/** @param {bigint} nregs @param {XaaeStrMap} smap @unique -> (!vec any) @returns {readonly unknown[]} */
function xaireNewRegsMut(nregs, smap) {
  const v = new Array(al_idx(nregs)).fill(xaireMissingOperand); // !unique
  return mapPut(mapPut(v, 0n, null), 1n, smap);
}

/** Allocates an initial SSA environment: dense `vec` when `nregs` is in `2..48`, or empty `(map)` for large functions (`nregs == 0`). */
/** @param {bigint} nregs @param {unknown} smap @returns {XaaeEnvMap} */
function xaireNewRegs(nregs, smap) {
  if (((nregs >= 2n) && (nregs <= 48n))) {
    const v = new Array(al_idx(nregs)).fill(xaireMissingOperand); // !unique
    return mapPut(mapPut(v, 0n, null), 1n, smap);
  } else {
    return new Map();
  }
}

/** Resets SSA slots `i..n-1` of a reused register-file `!vec` back to unbound in place (zero allocation). */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @unique v: (!vec any), -> (!vec any) @returns {readonly unknown[]} */
function xaireClearRegsLoop(v, i, n) {
  if ((i >= n)) {
    return v;
  } else {
    return xaireClearRegsLoop(mapPut(v, i, xaireMissingOperand), al_wrap((i + 1n)), n);
  }
}

/** Clears MV-count slot 0 and SSA slots `2..n-1` in place for zero-allocation self-tailcall reuse. */
/** @param {readonly unknown[]} v @param {bigint} n @unique v: (!vec any), -> (!vec any) @returns {readonly unknown[]} */
function xaireClearRegs(v, n) {
  return xaireClearRegsLoop(mapPut(v, 0n, null), 2n, n);
}

/** Copies elements `i..n-1` from an immutable register-file `vec` into a fresh mutable `!vec`. */
// local
/** @param {readonly unknown[]} src @param {readonly unknown[]} dst @param {bigint} i @param {bigint} n @unique dst: (!vec any), -> (!vec any) @returns {readonly unknown[]} */
function xaireThawRegsLoop(src, dst, i, n) {
  if ((i >= n)) {
    return dst;
  } else {
    return xaireThawRegsLoop(src, mapPut(dst, i, al_at(src, i)), al_wrap((i + 1n)), n);
  }
}

/** Thaws a snapshot register-file `vec` into a fresh `!vec` for in-place execution in `xaire-step-loop-fast`. */
/** @param {XaaeEnvMap} env @unique -> (!vec any) @returns {readonly unknown[]} */
function xaireThawRegs(env) {
  const n = al_len(env);
  return xaireThawRegsLoop(env, new Array(al_idx(n)).fill(xaireMissingOperand), 0n, n);
}

/** Interns an SSA name into `smap` at dense slot `nxt` (`>= 2`) if absent. */
// local
/** @param {string} nm @param {XaaeStrMap} smap @param {bigint} nxt */
function xaireSlotAdd(nm, smap, nxt) {
  if (smap.has(nm)) {
    return [smap, nxt];
  } else {
    return [mapPut(smap, nm, nxt), al_wrap((nxt + 1n))];
  }
}

/** Assigns dense register slots to every parameter in `params`. */
// local
/** @param {XaaeAnyList} params @param {XaaeStrMap} smap @param {bigint} nxt */
function xaireCollectParamsSlots(params, smap, nxt) {
  if ((params === null)) {
    return [smap, nxt];
  } else {
    const [m1, n1] = xaireSlotAdd(head(head(params)), smap, nxt);
    return xaireCollectParamsSlots(tail(params), m1, n1);
  }
}

/** Assigns dense register slots to every instruction destination in `dsts`. */
// local
/** @param {XaaeAnyList} dsts @param {XaaeStrMap} smap @param {bigint} nxt */
function xaireCollectDstsSlots(dsts, smap, nxt) {
  if ((dsts === null)) {
    return [smap, nxt];
  } else {
    const [m1, n1] = xaireSlotAdd(head(head(dsts)), smap, nxt);
    return xaireCollectDstsSlots(tail(dsts), m1, n1);
  }
}

/** Assigns dense register slots to all instruction destinations in a block, bailing out early once `nxt > 48`. */
// local
/** @param {XaaeAnyVec} insts @param {bigint} i @param {bigint} n @param {XaaeStrMap} smap @param {bigint} nxt */
function xaireCollectInstsSlots(insts, i, n, smap, nxt) {
  if (((i >= n) || (nxt > 48n))) {
    return [smap, nxt];
  } else {
    const [m1, n1] = xaireCollectDstsSlots(nth(1n, al_at(insts, i)), smap, nxt);
    return xaireCollectInstsSlots(insts, al_wrap((i + 1n)), n, m1, n1);
  }
}

/** Walks blocks of a function assigning dense slots, bailing out immediately once `nxt > 48` (large function fallback). */
// local
/** @param {XaaeAnyList} blks @param {XaaeStrMap} smap @param {bigint} nxt */
function xaireCollectBlksSlots(blks, smap, nxt) {
  if (((blks === null) || (nxt > 48n))) {
    return [smap, nxt];
  } else {
    const blk = head(blks);
    const insts = nth(3n, blk);
    const [m1, n1] = xaireCollectParamsSlots(nth(2n, blk), smap, nxt);
    if ((n1 > 48n)) {
      return [m1, n1];
    } else {
      const [m2, n2] = xaireCollectInstsSlots(insts, 0n, al_len(insts), m1, n1);
      return xaireCollectBlksSlots(tail(blks), m2, n2);
    }
  }
}

/** Attaches pre-resolved dense slots onto every `'var` operand (recursing into `blk-ref` and `sw-arm` args). */
// local
/** @param {unknown} op @param {XaaeStrMap} smap @returns {unknown} */
function xaireResolveOp(op, smap) {
  if ((!pairp(op))) {
    return op;
  } else {
    const tag = head(op);
    if (al_eq(tag, sym("var"))) {
      const nm = head(tail(op));
      return [sym("var"), nm, al_map_get_or(smap, nm, -1n)];
    } else if (al_eq(tag, sym("blk-ref"))) {
      return [sym("blk-ref"), head(tail(op)), xaireResolveOps(nth(2n, op), smap, null)];
    } else if (al_eq(tag, sym("sw-arm"))) {
      return [sym("sw-arm"), head(tail(op)), xaireResolveOp(nth(2n, op), smap)];
    } else {
      return op;
    }
  }
}

/** Maps `xaire-resolve-op` over an operand list, preserving order. */
// local
/** @param {XaaeAnyList} ops @param {XaaeStrMap} smap @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireResolveOps(ops, smap, acc) {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaireResolveOps(tail(ops), smap, cons(xaireResolveOp(head(ops), smap), acc));
  }
}

/** Attaches dense slots onto every parameter entry `(nm ty facts)` -> `(nm ty facts slot)`. */
// local
/** @param {XaaeAnyList} params @param {XaaeStrMap} smap @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireResolveParams(params, smap, acc) {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const p = head(params);
    return xaireResolveParams(tail(params), smap, cons([nth(0n, p), nth(1n, p), nth(2n, p), al_map_get_or(smap, nth(0n, p), -1n)], acc));
  }
}

/** Attaches dense slots onto every destination entry `(nm ty)` -> `(nm ty slot)`. */
// local
/** @param {XaaeAnyList} dsts @param {XaaeStrMap} smap @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireResolveDsts(dsts, smap, acc) {
  if ((dsts === null)) {
    return reverse(acc);
  } else {
    const d = head(dsts);
    return xaireResolveDsts(tail(dsts), smap, cons([nth(0n, d), nth(1n, d), al_map_get_or(smap, nth(0n, d), -1n)], acc));
  }
}

/** Collects the integer slot vector for a resolved parameter list. */
// local
/** @param {XaaeAnyList} params @param {XaaeAnyList} acc @returns {readonly unknown[]} */
function xaireParamSlotsVec(params, acc) {
  if ((params === null)) {
    return xaireListToVec(reverse(acc));
  } else {
    return xaireParamSlotsVec(tail(params), cons(nth(3n, head(params)), acc));
  }
}

/** Maps fast-path AIR-H and 64-bit AIR-L opcodes to dense integer jump-table tags (`0` = slow path). */
// local
/** @param {unknown} tag @param {unknown} dty @returns {bigint} */
function xaireFopCode(tag, dty) {
  switch (tag) {
    case sym("h.const"):
    {
      return 1n;
    }
    case sym("h.add"):
    {
      return 2n;
    }
    case sym("h.sub"):
    {
      return 3n;
    }
    case sym("h.mul"):
    {
      return 4n;
    }
    case sym("h.div"):
    {
      return 5n;
    }
    case sym("h.mod"):
    {
      return 6n;
    }
    case sym("h.lt"):
    {
      return 7n;
    }
    case sym("h.le"):
    {
      return 8n;
    }
    case sym("h.gt"):
    {
      return 9n;
    }
    case sym("h.ge"):
    {
      return 10n;
    }
    case sym("h.num.eq"):
    {
      return 11n;
    }
    case sym("h.fx.add"):
    {
      return 12n;
    }
    case sym("h.fx.sub"):
    {
      return 13n;
    }
    case sym("h.fx.mul"):
    {
      return 14n;
    }
    case sym("h.fx.and"):
    {
      return 15n;
    }
    case sym("h.fx.or"):
    {
      return 16n;
    }
    case sym("h.fx.xor"):
    {
      return 17n;
    }
    case sym("h.fx.shl"):
    {
      return 18n;
    }
    case sym("h.fx.shr"):
    {
      return 19n;
    }
    case sym("h.fx.eq"):
    {
      return 20n;
    }
    case sym("h.fx.lt"):
    {
      return 21n;
    }
    case sym("h.fx.le"):
    {
      return 22n;
    }
    case sym("h.fx.gt"):
    {
      return 23n;
    }
    case sym("h.fx.ge"):
    {
      return 24n;
    }
    case sym("h.eq"):
    {
      return 25n;
    }
    case sym("h.ne"):
    {
      return 26n;
    }
    case sym("h.null?"):
    {
      return 27n;
    }
    case sym("l.add"):
    {
      if (al_equal(dty, "i64")) {
        return 28n;
      } else {
        return 0n;
      }
    }
    case sym("l.sub"):
    {
      if (al_equal(dty, "i64")) {
        return 29n;
      } else {
        return 0n;
      }
    }
    case sym("l.mul"):
    {
      if (al_equal(dty, "i64")) {
        return 30n;
      } else {
        return 0n;
      }
    }
    case sym("l.eq"):
    {
      return 31n;
    }
    case sym("l.ne"):
    {
      return 32n;
    }
    case sym("l.lt"):
    {
      return 33n;
    }
    case sym("l.le"):
    {
      return 34n;
    }
    case sym("l.gt"):
    {
      return 35n;
    }
    case sym("l.ge"):
    {
      return 36n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** Extracts a resolved `'var` slot (`>= 2`), or `-1` for non-var/unresolved operands. */
// local
/** @param {unknown} op @returns {bigint} */
function xaireOpVarSlot(op) {
  if ((pairp(op) && al_eq(head(op), sym("var")) && pairp(tail(tail(op))))) {
    return nth(2n, op);
  } else {
    return -1n;
  }
}

/** Extracts either a resolved `'var` slot (`>= 2`) or a pre-wrapped `imm-i` `(xaire-i64 val)` for AIR-L fast ops. */
// local
/** @param {unknown} op @returns {unknown} */
function xaireLFastOpnd(op) {
  if (pairp(op)) {
    const t0 = head(op);
    if ((al_eq(t0, sym("var")) && pairp(tail(tail(op))) && (nth(2n, op) >= 2n))) {
      return nth(2n, op);
    } else if (al_eq(t0, sym("imm-i"))) {
      return xaireMkI64(head(tail(op)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Pre-compiles one resolved instruction into `#(fop dslot a0 a1)` for `xaire-step-fast-inst`, or `nil` for slow fallback. */
// local
/** @param {XaaeAnyList} inst @returns {unknown} */
function xaireCompileFinst(inst) {
  const dsts = head(tail(inst));
  const args = nth(3n, inst);
  const facts = nth(4n, inst);
  if ((!(pairp(dsts) && (tail(dsts) === null) && (facts === null)))) {
    return null;
  } else {
    const d0 = head(dsts);
    const dty = nth(1n, d0);
    const dsl = nth(2n, d0);
    const fop = xaireFopCode(head(inst), dty);
    if (((fop <= 0n) || (dsl < 2n))) {
      return null;
    } else if ((fop === 1n)) {
      if ((pairp(args) && (tail(args) === null))) {
        const op0 = head(args);
        const t0 = head(op0);
        if ((al_eq(t0, sym("imm-i")) ||
          al_eq(t0, sym("imm-f")) ||
          al_eq(t0, sym("imm-str")) ||
          al_eq(t0, sym("imm-quote")))) {
          return [1n, dsl, head(tail(op0)), 0n];
        } else if (al_eq(t0, sym("imm-nil"))) {
          return [1n, dsl, null, 0n];
        } else if (al_eq(t0, sym("imm-t"))) {
          return [1n, dsl, true, 0n];
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((fop === 27n)) {
      if ((pairp(args) && (tail(args) === null))) {
        const s0 = xaireOpVarSlot(head(args));
        if ((s0 >= 2n)) {
          return [27n, dsl, s0, 0n];
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((fop >= 28n)) {
      if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
        const o0 = xaireLFastOpnd(head(args));
        const o1 = xaireLFastOpnd(head(tail(args)));
        if (((!(o0 === null)) && (!(o1 === null)))) {
          return [fop, dsl, o0, o1];
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
      const s0 = xaireOpVarSlot(head(args));
      const s1 = xaireOpVarSlot(head(tail(args)));
      if (((s0 >= 2n) && (s1 >= 2n))) {
        return [fop, dsl, s0, s1];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Resolves all instructions of a block into `(values resolved-insts-vec finsts-vec)` using in-place `!vec` fills. */
// local
/** @param {readonly unknown[]} src @param {bigint} i @param {bigint} n @param {XaaeStrMap} smap @param {readonly unknown[]} rvec @param {readonly unknown[]} fvec @unique rvec: (!vec any), fvec: (!vec any) */
function xaireCompileInstsLoop(src, i, n, smap, rvec, fvec) {
  if ((i >= n)) {
    return [rvec, fvec];
  } else {
    const ins = al_at(src, i);
    const rins = [
      nth(0n, ins),
      xaireResolveDsts(nth(1n, ins), smap, null),
      nth(2n, ins),
      xaireResolveOps(nth(3n, ins), smap, null),
      nth(4n, ins),
      nth(5n, ins),
      nth(6n, ins)
    ];
    const fi = xaireCompileFinst(rins);
    return xaireCompileInstsLoop(src, al_wrap((i + 1n)), n, smap, mapPut(rvec, i, rins), mapPut(fvec, i, fi));
  }
}

/** Extracts a 0..3-element vector of resolved `'var` slot indices for fast edge/call binding, or `nil` on mismatch. */
// local
/** @param {XaaeAnyList} aops @param {bigint} want @returns {unknown} */
function xaireEdgeArgSlots(aops, want) {
  if ((want === 0n)) {
    if ((aops === null)) {
      return [];
    } else {
      return null;
    }
  } else if ((want === 1n)) {
    if ((pairp(aops) && (tail(aops) === null))) {
      const s0 = xaireOpVarSlot(head(aops));
      if ((s0 >= 2n)) {
        return [s0];
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((want === 2n)) {
    if ((pairp(aops) && pairp(tail(aops)) && (tail(tail(aops)) === null))) {
      const s0 = xaireOpVarSlot(head(aops));
      const s1 = xaireOpVarSlot(head(tail(aops)));
      if (((s0 >= 2n) && (s1 >= 2n))) {
        return [s0, s1];
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((want === 3n)) {
    if ((pairp(aops) &&
      pairp(tail(aops)) &&
      pairp(tail(tail(aops))) &&
      (tail(tail(tail(aops))) === null))) {
      const s0 = xaireOpVarSlot(head(aops));
      const s1 = xaireOpVarSlot(head(tail(aops)));
      const s2 = xaireOpVarSlot(nth(2n, aops));
      if (((s0 >= 2n) && (s1 >= 2n) && (s2 >= 2n))) {
        return [s0, s1, s2];
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Pre-compiles a block terminator (`br`, `jump`, `tailcall*`) with direct target block IDs and slot vectors, or `nil`. */
// local
/** @param {string} fname @param {XaaeAnyList} term @param {XaaeStrMap} bidMap @param {XaaeStrMap} bpsMap @returns {unknown} */
function xaireCompileFterm(fname, term, bidMap, bpsMap) {
  const ttag = head(term);
  const targs = nth(2n, term);
  switch (ttag) {
    case sym("br"):
    {
      if ((pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs))))) {
        const csl = xaireOpVarSlot(head(targs));
        const bt = head(tail(targs));
        const bf = nth(2n, targs);
        const idt = al_map_get_or(bidMap, head(tail(bt)), -1n);
        const idf = al_map_get_or(bidMap, head(tail(bf)), -1n);
        if (((csl >= 2n) && (idt >= 0n) && (idf >= 0n))) {
          const pst = (bpsMap.get(head(tail(bt))) ?? null);
          const psf = (bpsMap.get(head(tail(bf))) ?? null);
          const ast = xaireEdgeArgSlots(nth(2n, bt), al_len(pst));
          const asf = xaireEdgeArgSlots(nth(2n, bf), al_len(psf));
          if (((!(ast === null)) && (!(asf === null)))) {
            return [1n, csl, idt, pst, ast, idf, psf, asf];
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
    case sym("jump"):
    {
      if ((((pairp(tail(tail(tail(term)))) ? nth(3n, term) : null) === null) &&
        pairp(targs) &&
        al_eq(head(head(targs)), sym("blk-ref")))) {
        const br = head(targs);
        const id = al_map_get_or(bidMap, head(tail(br)), -1n);
        if ((id >= 0n)) {
          const ps = (bpsMap.get(head(tail(br))) ?? null);
          const as = xaireEdgeArgSlots(nth(2n, br), al_len(ps));
          if ((!(as === null))) {
            return [2n, id, ps, as];
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
    case sym("tailcall"):
    case sym("tailcall.u"):
    {
      if ((((pairp(tail(tail(tail(term)))) ? nth(3n, term) : null) === null) &&
        pairp(targs) &&
        stringp(head(tail(head(targs)))))) {
        const cname = head(tail(head(targs)));
        const ca = tail(targs);
        const na = xaireListLen(ca);
        const as = ((na <= 3n) ? xaireEdgeArgSlots(ca, na) : null);
        if ((!(as === null))) {
          if (al_equal(cname, fname)) {
            return [4n, cname, as];
          } else {
            return [3n, cname, as];
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
    default:
    {
      return null;
    }
  }
}

/** Indexes parsed blocks by integer ID `0..nb-1` and pre-resolves each block's parameter slot vector. */
// local
/** @param {XaaeAnyList} blks @param {bigint} bid @param {XaaeStrMap} smap @param {XaaeStrMap} bidMap @param {XaaeStrMap} bpsMap */
function xaireIndexBlksLoop(blks, bid, smap, bidMap, bpsMap) {
  if ((blks === null)) {
    return [bidMap, bpsMap, bid];
  } else {
    const blk = head(blks);
    const bn = nth(1n, blk);
    const rps = xaireResolveParams(nth(2n, blk), smap, null);
    return xaireIndexBlksLoop(tail(blks), al_wrap((bid + 1n)), smap, mapPut(bidMap, bn, bid), mapPut(bpsMap, bn, xaireParamSlotsVec(rps, null)));
  }
}

/** Finalizes all blocks of a function into 8-slot `blk` vectors stored in both `blk-map` and `blks-vec`. */
// local
/** @param {string} fname @param {XaaeAnyList} blks @param {bigint} bid @param {XaaeStrMap} smap @param {XaaeStrMap} bidMap @param {XaaeStrMap} bpsMap @param {XaaeStrMap} bmap @param {readonly unknown[]} bvec @unique bvec: (!vec any) */
function xaireBuildBlksLoop(fname, blks, bid, smap, bidMap, bpsMap, bmap, bvec) {
  if ((blks === null)) {
    return [bmap, bvec];
  } else {
    const blk = head(blks);
    const bn = nth(1n, blk);
    const rps = xaireResolveParams(nth(2n, blk), smap, null);
    const insts = nth(3n, blk);
    const ni = al_len(insts);
    const term0 = nth(4n, blk);
    const tattrs = (pairp(tail(tail(tail(term0)))) ? nth(3n, term0) : null);
    const rterm = [nth(0n, term0), nth(1n, term0), xaireResolveOps(nth(2n, term0), smap, null), tattrs];
    const fterm = xaireCompileFterm(fname, rterm, bidMap, bpsMap);
    const [rinsts, finsts] = xaireCompileInstsLoop(insts, 0n, ni, smap, new Array(al_idx(ni)).fill(null), new Array(al_idx(ni)).fill(null));
    const bobj = [sym("blk"), bn, rps, rinsts, rterm, finsts, fterm, (bpsMap.get(bn) ?? null)];
    return xaireBuildBlksLoop(fname, tail(blks), al_wrap((bid + 1n)), smap, bidMap, bpsMap, mapPut(bmap, bn, bobj), mapPut(bvec, bid, bobj));
  }
}

/** Builds lightweight 8-slot `blk` vectors in `blk-map` for large functions (`> 48` SSA slots) with zero per-instruction pre-pass. */
// local
/** @param {XaaeAnyList} blks @param {XaaeStrMap} bmap @returns {XaaeStrMap} */
function xaireBuildRawBlksLoop(blks, bmap) {
  if ((blks === null)) {
    return bmap;
  } else {
    const blk = head(blks);
    const bn = nth(1n, blk);
    const bobj = [sym("blk"), bn, nth(2n, blk), nth(3n, blk), nth(4n, blk), null, null, null];
    return xaireBuildRawBlksLoop(tail(blks), mapPut(bmap, bn, bobj));
  }
}

/**
 * Compiles parsed function metadata and block list into a 13-slot `fn` vector: dense `!vec` slots + fast opcodes when
 * `nregs <= 48`, or lightweight raw `blk` vectors (`nregs = 0`, string-map env) when `nregs > 48` with O(nb) cost.
 */
/** @param {string} fname @param {XaaeAnyList} fparams @param {XaaeAnyList} rets @param {XaaeAnyList} blks @param {string} entryBname @param {XaaeStrMap} valtypes @param {XaaeAnyList} attrs @returns {readonly unknown[]} */
function xaireCompileFn(fname, fparams, rets, blks, entryBname, valtypes, attrs) {
  const [sm0, n0] = xaireCollectParamsSlots(fparams, new Map(), 2n);
  const [smap, nregs] = xaireCollectBlksSlots(blks, sm0, n0);
  if ((nregs > 48n)) {
    const bmap = xaireBuildRawBlksLoop(blks, new Map());
    return [
      sym("fn"),
      fname,
      fparams,
      rets,
      bmap,
      entryBname,
      valtypes,
      attrs,
      (bmap.get(entryBname) ?? null),
      0n,
      null,
      null,
      null
    ];
  } else {
    const rfparams = xaireResolveParams(fparams, smap, null);
    const fpslots = xaireParamSlotsVec(rfparams, null);
    const [bidMap, bpsMap, nb] = xaireIndexBlksLoop(blks, 0n, smap, new Map(), new Map());
    const [bmap, bvec] = xaireBuildBlksLoop(fname, blks, 0n, smap, bidMap, bpsMap, new Map(), new Array(al_idx(nb)).fill(null));
    return [
      sym("fn"),
      fname,
      rfparams,
      rets,
      bmap,
      entryBname,
      valtypes,
      attrs,
      (bmap.get(entryBname) ?? null),
      nregs,
      smap,
      fpslots,
      bvec
    ];
  }
}

/** Lazily compiles a parsed `fn` descriptor on first invocation (`slot 9 == -1`) and caches it in `fmap`. */
/** @param {readonly unknown[]} fn @param {XaaeStrMap} fmap */
function xaireEnsureFn(fn, fmap) {
  if ((al_at(fn, 9n) >= 0n)) {
    return [fn, fmap];
  } else {
    const cfn = xaireCompileFn(al_at(fn, 1n), al_at(fn, 2n), al_at(fn, 3n), al_at(fn, 10n), al_at(fn, 5n), al_at(fn, 6n), al_at(fn, 7n));
    return [cfn, mapPut(fmap, al_at(fn, 1n), cfn)];
  }
}

