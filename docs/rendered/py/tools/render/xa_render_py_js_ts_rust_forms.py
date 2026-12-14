# [Alien pure view (python) | 98 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits
def al_round_f32(x):
    import math, struct
    try:
        return struct.unpack('>f', struct.pack('>f', x))[0]
    except OverflowError:
        return math.copysign(math.inf, x)
def al_f64_fma(a, b, c):
    from math import fma  # Python 3.13+; no unfused fallback.
    return fma(a, b, c)
def al_f64_floor(x):
    import math
    return x if (not math.isfinite(x) or x == 0.0) else float(math.floor(x))
def al_f64_ceil(x):
    import math
    if not math.isfinite(x) or x == 0.0: return x
    r = float(math.ceil(x))
    return -0.0 if (r == 0.0 and x < 0.0) else r
def al_f64_trunc(x):
    import math
    if not math.isfinite(x) or x == 0.0: return x
    r = float(math.trunc(x))
    return -0.0 if (r == 0.0 and x < 0.0) else r
def al_f32_fma(a, b, c):
    import math, struct
    a, b, c = al_round_f32(a), al_round_f32(b), al_round_f32(c)
    p = a * b  # The binary32 product is exact in binary64.
    if abs(p) < abs(c): p, c = c, p
    s = p + c
    if not math.isfinite(s): return s
    err = c - (s - p)  # FastTwoSum residual.
    if err != 0 and struct.pack('>d', s)[-1] & 1 == 0:
        s = math.nextafter(s, math.copysign(math.inf, err))
    return al_round_f32(s)
def al_f16_widen(h):
    import struct
    sign, exp, frac = (h & 0x8000) << 48, (h >> 10) & 31, h & 1023
    if exp == 0: return (-1.0 if sign else 1.0) * (frac * (2.0 ** -24))
    if exp == 31 and frac: frac |= 512  # Quiet, preserving sign and payload.
    bits = sign | ((2047 if exp == 31 else exp + 1008) << 52) | (frac << 42)
    return struct.unpack('>d', struct.pack('>Q', bits))[0]
def al_f16_narrow(x):
    import math, struct
    x = al_round_f32(x)
    if math.isnan(x): return 0x7e00
    try:
        return int.from_bytes(struct.pack('>e', x), 'big')
    except OverflowError:
        return 0xfc00 if x < 0.0 else 0x7c00

# Emit the Python float bridge. FastTwoSum and round-to-odd leave only one binary32 rounding.
# local
def xar_py_fpx_prelude(used: dict[Any, Any]) -> str:
    return ((
        ("def al_round_f32(x):\n" + "    import math, struct\n" + "    try:\n        return struct.unpack('>f', struct.pack('>f', x))[0]\n" + "    except OverflowError:\n        return math.copysign(math.inf, x)\n")
        if (("al_f32_fma" in used) or ("al_f16_narrow" in used))
        else ""
    ) + xar_pjtr_m_prelude(
        used,
        "al_f64_fma"(("def al_f64_fma(a, b, c):\n" + "    from math import fma  # Python 3.13+; no unfused fallback.\n" + "    return fma(a, b, c)\n")),
        "al_f64_floor"(("def al_f64_floor(x):\n" + "    import math\n" + "    return x if (not math.isfinite(x) or x == 0.0) else float(math.floor(x))\n")),
        "al_f64_ceil"(("def al_f64_ceil(x):\n" + "    import math\n" + "    if not math.isfinite(x) or x == 0.0: return x\n" + "    r = float(math.ceil(x))\n" + "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
        "al_f64_trunc"(("def al_f64_trunc(x):\n" + "    import math\n" + "    if not math.isfinite(x) or x == 0.0: return x\n" + "    r = float(math.trunc(x))\n" + "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
        "al_f32_fma"(("def al_f32_fma(a, b, c):\n" + "    import math, struct\n" + "    a, b, c = al_round_f32(a), al_round_f32(b), al_round_f32(c)\n" + "    p = a * b  # The binary32 product is exact in binary64.\n" + "    if abs(p) < abs(c): p, c = c, p\n" + "    s = p + c\n" + "    if not math.isfinite(s): return s\n" + "    err = c - (s - p)  # FastTwoSum residual.\n" + "    if err != 0 and struct.pack('>d', s)[-1] & 1 == 0:\n" + "        s = math.nextafter(s, math.copysign(math.inf, err))\n" + "    return al_round_f32(s)\n")),
        "al_f16_widen"(("def al_f16_widen(h):\n" + "    import struct\n" + "    sign, exp, frac = (h & 0x8000) << 48, (h >> 10) & 31, h & 1023\n" + "    if exp == 0: return (-1.0 if sign else 1.0) * (frac * (2.0 ** -24))\n" + "    if exp == 31 and frac: frac |= 512  # Quiet, preserving sign and payload.\n" + "    bits = sign | ((2047 if exp == 31 else exp + 1008) << 52) | (frac << 42)\n" + "    return struct.unpack('>d', struct.pack('>Q', bits))[0]\n")),
        "al_f16_narrow"(("def al_f16_narrow(x):\n" + "    import math, struct\n" + "    x = al_round_f32(x)\n" + "    if math.isnan(x): return 0x7e00\n" + "    try:\n        return int.from_bytes(struct.pack('>e', x), 'big')\n" + "    except OverflowError:\n        return 0xfc00 if x < 0.0 else 0x7c00\n"))
    ))

# Emit typed Rust helpers without relying on an unstable f16 type or casting a fused f64 result to f32.
# local
def xar_rust_fpx_prelude(used: dict[Any, Any]) -> str:
    return xar_pjtr_m_prelude(
        used,
        "al_f64_fma"("fn al_f64_fma(a: f64, b: f64, c: f64) -> f64 { f64::mul_add(a, b, c) }\n"),
        "al_f64_floor"("fn al_f64_floor(x: f64) -> f64 { f64::floor(x) }\n"),
        "al_f64_ceil"("fn al_f64_ceil(x: f64) -> f64 { f64::ceil(x) }\n"),
        "al_f64_trunc"("fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }\n"),
        "al_f32_fma"(("fn al_f32_fma(a: f64, b: f64, c: f64) -> f64 {\n" + "    f32::mul_add(a as f32, b as f32, c as f32) as f64\n}\n")),
        "al_f16_widen"(("fn al_f16_widen(h: i64) -> f64 {\n" + "    let sign = ((h as u64) & 0x8000) << 48;\n" + "    let exp = ((h as u64) >> 10) & 31;\n" + "    let mut frac = (h as u64) & 1023;\n" + "    if exp == 0 { return f64::from_bits(sign | ((frac as f64) / 16777216.0).to_bits()); }\n" + "    if exp == 31 && frac != 0 { frac |= 512; } // Quiet, preserving sign and payload.\n" + "    f64::from_bits(sign | ((if exp == 31 { 2047 } else { exp + 1008 }) << 52) | (frac << 42))\n}\n")),
        "al_f16_narrow"(("fn al_f16_narrow(x: f64) -> i64 {\n" + "    let bits = (x as f32).to_bits();\n" + "    let (sign, exp, frac) = ((bits >> 16) & 0x8000, (bits >> 23) & 255, bits & 0x7fffff);\n" + "    if exp == 255 && frac != 0 { return 0x7e00; }\n" + "    if exp >= 143 { return (sign | 0x7c00) as i64; }\n" + "    if exp < 102 { return sign as i64; }\n" + "    let (base, shift, mant) = if exp >= 113 { ((exp - 112) << 10, 13, frac) }\n" + "        else { (0, 126 - exp, frac | 0x800000) };\n" + "    // Add half minus one, plus the retained bit for ties-to-even.\n" + "    let rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n" + "    (sign | (base + rounded)) as i64\n}\n"))
    )

# Align exact signed significands as BigInts and round once to the requested format, including subnormals.
# local
def xar_js_soft_fma(ts: bool) -> str:
    num = (": number" if al_truthy(ts) else "")
    return ("function al_soft_fma(a" + num + ", b" + num + ", c" + num + ", p" + num + ", minExp" + num + ")" + num + " {\n" + "  if (!Number.isFinite(a) || !Number.isFinite(b)) return a * b + c;\n" + "  if (!Number.isFinite(c)) return c;\n" + "  const view = new DataView(new ArrayBuffer(8));\n" + "  function unpack(x" + num + ")" + (": [bigint, number, boolean]" if al_truthy(ts) else "") + " {\n" + "    view.setFloat64(0, x);\n" + "    const bits = view.getBigUint64(0), e = Number((bits >> 52n) & 2047n);\n" + "    const negative = (bits >> 63n) !== 0n;\n" + "    const m = (bits & ((1n << 52n) - 1n)) | (e === 0 ? 0n : 1n << 52n);\n" + "    return [negative ? -m : m, Math.max(1, e) - 1075, negative];\n" + "  }\n" + "  const [am, ae, an] = unpack(a), [bm, be, bn] = unpack(b), [cm, ce, cn] = unpack(c);\n" + "  const pe = ae + be, base = Math.min(pe, ce);\n" + "  const sum = ((am * bm) << BigInt(pe - base)) + (cm << BigInt(ce - base));\n" + "  if (sum === 0n) return an !== bn && cn ? -0 : 0;\n" + "  const mag = sum < 0n ? -sum : sum;\n" + "  const shift = Math.max(0, mag.toString(2).length - p, minExp - base);\n" + "  let q = mag >> BigInt(shift);\n" + "  if (shift > 0) {\n" + "    const half = 1n << BigInt(shift - 1), rem = mag - (q << BigInt(shift));\n" + "    if (rem > half || (rem === half && (q & 1n) !== 0n)) q += 1n;\n" + "  }\n" + "  const e = base + shift;\n" + "  // Construct the scale exactly (including subnormal powers of two).\n" + "  view.setBigUint64(0, e < -1022 ? 1n << BigInt(e + 1074) : BigInt(Math.min(e, 1024) + 1023) << 52n);\n" + "  const rounded = Number(q) * view.getFloat64(0);\n" + "  return sum < 0n ? -rounded : rounded;\n" + "}\n")

# Emit JS/TS wrappers over the exact core and half converters using explicit IEEE bit layouts.
# local
def xar_js_fpx_prelude(used: dict[Any, Any], ts: bool) -> str:
    num = (": number" if al_truthy(ts) else "")
    big = (": bigint" if al_truthy(ts) else "")
    return ((xar_js_soft_fma(ts) if (("al_f64_fma" in used) or ("al_f32_fma" in used)) else "") + xar_pjtr_m_prelude(
        used,
        "al_f64_fma"(("function al_f64_fma(a" + num + ", b" + num + ", c" + num + ")" + num + " {\n" + "  return al_soft_fma(a, b, c, 53, -1074);\n}\n")),
        "al_f64_floor"(("function al_f64_floor(x" + num + ")" + num + " { return Math.floor(x); }\n")),
        "al_f64_ceil"(("function al_f64_ceil(x" + num + ")" + num + " { return Math.ceil(x); }\n")),
        "al_f64_trunc"(("function al_f64_trunc(x" + num + ")" + num + " { return Math.trunc(x); }\n")),
        "al_f32_fma"(("function al_f32_fma(a" + num + ", b" + num + ", c" + num + ")" + num + " {\n" + "  return Math.fround(al_soft_fma(Math.fround(a), Math.fround(b), Math.fround(c), 24, -149));\n}\n")),
        "al_f16_widen"(("function al_f16_widen(h" + big + ")" + num + " {\n" + "  const sign = (h & 0x8000n) << 48n, exp = (h >> 10n) & 31n;\n" + "  let frac = h & 1023n;\n" + "  if (exp === 0n) return (sign !== 0n ? -1 : 1) * (Number(frac) / 16777216);\n" + "  if (exp === 31n && frac !== 0n) frac |= 512n; // Quiet, preserving sign and payload where exposed by the engine.\n" + "  const view = new DataView(new ArrayBuffer(8));\n" + "  view.setBigUint64(0, sign | ((exp === 31n ? 2047n : exp + 1008n) << 52n) | (frac << 42n));\n" + "  return view.getFloat64(0);\n}\n")),
        "al_f16_narrow"(("function al_f16_narrow(x" + num + ")" + big + " {\n" + "  const view = new DataView(new ArrayBuffer(4));\n" + "  view.setFloat32(0, x);\n" + "  const bits = view.getUint32(0);\n" + "  const sign = (bits >>> 16) & 0x8000, exp = (bits >>> 23) & 255, frac = bits & 0x7fffff;\n" + "  if (exp === 255 && frac !== 0) return 0x7e00n;\n" + "  if (exp >= 143) return BigInt(sign | 0x7c00);\n" + "  if (exp < 102) return BigInt(sign);\n" + "  const shift = exp >= 113 ? 13 : 126 - exp;\n" + "  const mant = exp >= 113 ? frac : frac | 0x800000;\n" + "  const base = exp >= 113 ? (exp - 112) << 10 : 0;\n" + "  // Add half minus one, plus the retained bit for ties-to-even.\n" + "  const rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >>> shift) & 1)) >>> shift;\n" + "  return BigInt(sign | (base + rounded));\n}\n"))
    ))

# Select the float prelude without adding helpers to files that do not call these builtins.
def xar_pjtr_fpx_prelude(used: dict[Any, Any], lang: str) -> str:
    if al_equal(lang, "py"):
        return xar_py_fpx_prelude(used)
    elif al_equal(lang, "rust"):
        return xar_rust_fpx_prelude(used)
    else:
        return xar_js_fpx_prelude(used, al_equal(lang, "ts"))

# Format paired `(name, optional-type)` lists as `<pfx><name>: <ty|dflt><sfx>` joined by `jsep`.
# local
def xar_pjtr_m_fmt_fields(fs, ts, dflt: str, pfx: str, sfx: str, jsep: str, acc: XarStrlist) -> str:
    if (fs is None):
        if al_num_eq(al_len(jsep), 0):
            return bytes_concat(reverse(acc))
        else:
            return string_join(reverse(acc), jsep)
    else:
        ty = (dflt if (head(ts) is None) else head(ts))
        return xar_pjtr_m_fmt_fields(tail(fs), tail(ts), dflt, pfx, sfx, jsep, cons((pfx + head(fs) + ": " + ty + sfx), acc))

# Emit rendered trait method signatures for Python, JS, TS, or Rust.
# local
def xar_pjtr_m_trait_methods(ms, tyvar: str, env, stbl_tp, lang: str, kw, acc: XarStrlist) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        d = head(ms)
        nm, ps, rt = xar_trait_method_sig(d, env, stbl_tp, lang, kw)
        line = (xar_trait_default_method_code(d, xar_trait_dflt_of(d, stbl_tp), nm, ps, rt, env, stbl_tp, lang, kw) if (al_truthy(xar_str_eq2(lang, "py", "rust")) and al_truthy(xar_trait_dflt_of(d, stbl_tp))) else (("    def " + nm + "(self" + ("" if al_num_eq(al_len(ps), 0) else (", " + ps)) + ")" + ("" if (rt is None) else (" -> " + rt)) + ": ...\n") if al_equal(lang, "py") else ((" * @property {(" + xar_sanitize_comment(ps, True) + ") => " + xar_sanitize_comment(("any" if (rt is None) else rt), True) + "} " + nm + "\n") if al_equal(lang, "js") else (("  " + nm + "(" + ps + "): " + ("unknown" if (rt is None) else rt) + ";\n") if al_equal(lang, "ts") else (
            lambda sized:
                ("    fn " + nm + "(" + ps + ") -> " + ("Val" if (rt is None) else rt) + sized + ";\n")
        )((" where Self: Sized" if al_truthy(xar_trait_method_needs_sized_p(d, tyvar)) else ""))))))
        return xar_pjtr_m_trait_methods(tail(ms), tyvar, env, stbl_tp, lang, kw, cons(line, acc))

# Emit a rendered expression as a void statement, a `result = ...` contract binding, or a function
# return expression.
def xar_emit_ret_str(s, mode, lvl, lang):
    pad = xar_lang_indent(lang, lvl)
    s2 = xar_indent_cont(s, pad)
    if al_equal(mode, "void"):
        if al_equal(lang, "py"):
            return (pad + s2 + "\n")
        else:
            return (pad + s2 + ";\n")
    elif al_equal(mode, "result"):
        if al_equal(lang, "py"):
            return (pad + "result = " + s2 + "\n")
        else:
            return (pad + "let result = " + s2 + ";\n")
    elif al_equal(lang, "py"):
        return (pad + "return " + s2 + "\n")
    elif al_truthy(xar_str_eq2(lang, "js", "ts")):
        return (pad + "return " + s2 + ";\n")
    else:
        return (pad + s2 + "\n")

# Emit an empty-body fallback (`return nil` in value modes, `pass` in Python void mode, or empty
# string in brace languages).
def xar_emit_pass(mode, lvl, lang):
    pad = xar_lang_indent(lang, lvl)
    if (not al_equal(mode, "void")):
        return xar_emit_ret_str(xar_lit_nil(lang), mode, lvl, lang)
    elif al_equal(lang, "py"):
        return (pad + "pass\n")
    else:
        return ""

# Unwrap an Alien function type `(fn (P...) R [eff])` (ignoring `!` or `(struct ...)` wrappers) into
# `(values t param-types ret-type)`, or `(values nil nil nil)` for non-function types.
def xar_unwrap_fn_type(ty):
    if (pairp(ty) and symbolp(head(ty))):
        _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        args = tail(ty)
        if (al_equal(hn, "struct") and pairp(args) and (tail(args) is None)):
            return xar_unwrap_fn_type(head(args))
        elif (al_truthy(xar_str_eq2(hn, "fn", "function")) and
            pairp(args) and
            al_truthy(xar_proper_list_p(head(args))) and
            pairp(tail(args)) and
            ((tail(tail(args)) is None) or
                ((tail(tail(tail(args))) is None) and al_truthy(xar_eff_spec_valid_p(head(tail(tail(args)))))))):
            return (True, head(args), head(tail(args)))
        else:
            return (None, None, None)
    else:
        return (None, None, None)

# Format Rust closure parameters with explicit `: Type` annotations (`p0: T0, p1: T1`).
def xar_fmt_rust_closure_params(ps, ptys, acc):
    if (ps is None):
        return string_join(reverse(acc), ", ")
    else:
        return xar_fmt_rust_closure_params(tail(ps), tail(ptys), cons((head(ps) + ": " + head(ptys)), acc))

# Render a Rust `(lambda ...)` bound to a local `(fn (P...) R)` type with explicit closure parameter
# and concrete return types so omitting `: impl Fn(...)` on `let` still guides `rustc` inference.
def xar_render_rust_typed_lambda(params, rest, fn_ptys, fn_rty, env, stbl):
    _has_ret, _raw_ret, body = xar_split_defun_body(rest)
    ps, has_rest, env2 = xar_bind_params(params, env, stbl, "rust")
    kw = xar_env_kw(env)
    stbl_dyn = xar_stbl_rust_dyn(stbl, "rust")
    rptys = xar_render_type_list_in(fn_ptys, "rust", kw, env, stbl_dyn, None)
    if ((not al_truthy(has_rest)) and al_num_eq(xar_proper_list_len(ps), xar_proper_list_len(rptys))):
        r_is_fn, _rp, _rr = xar_unwrap_fn_type(fn_rty)
        pstr = xar_fmt_rust_closure_params(ps, rptys, None)
        rstr = ("" if al_truthy(r_is_fn) else (" -> " + xar_render_type_in(fn_rty, "rust", kw, env, stbl_dyn)))
        b1 = ([None] if (body is None) else body)
        stbl_b = xar_stbl_lambda_tys(stbl, params, "rust")
        bstr = xar_render_stmts(b1, "ret", 1, env2, stbl_b, "rust", None)
        return ("(|" + pstr + "|" + rstr + " {\n" + bstr + "})")
    else:
        return xar_render_lambda_expr(params, rest, env, stbl, "rust")

# True when rendered type-parameter name `tv` appears in any trait's bounded-parameter list in `bm`.
def xar_bounds_has_tv_loop(ks: list[str], bm, tv: str) -> bool:
    if (ks is None):
        return None
    elif al_truthy(xar_str_in_list_p(tv, bm.get(head(ks)))):
        return True
    else:
        return xar_bounds_has_tv_loop(tail(ks), bm, tv)

# True when `rhs` is a bare symbol bound to an enclosing Rust type parameter carrying a trait
# bound (and therefore `+ Clone`), so aliasing it in `let` clones instead of moving.
def xar_rust_rhs_bounded_var_p(rhs, stbl) -> bool:
    if ((not (stbl is None)) and
        ("__cur_bounds" in stbl) and
        symbolp(rhs) and
        (not (rhs is None)) and
        (not al_eq(rhs, True))):
        aty = xar_infer_arg_ty(rhs, stbl)
        tpset = xar_eff_tpset(None, stbl)
        bm = stbl.get("__cur_bounds")
        return (
            (
                (
                    (
                        lambda _isb, nm:
                            (
                                lambda tv:
                                    (xar_bounds_has_tv_loop(map_keys(bm), bm, tv) if (not (tv is None)) else None)
                            )(tpset.get(nm))
                    )(*(xar_strip_bang(string_downcase(str(aty)))))
                    if (not (bm is None))
                    else None
                )
                if (not (tpset is None))
                else None
            )
            if symbolp(aty)
            else None
        )
    else:
        return None

# Render a `let`/`let*`/`par-let` RHS expression, propagating Rust `(fn ...)` binding types onto
# direct `(lambda ...)` initializers when the local `: impl Fn(...)` annotation is elided, and
# cloning bare bounded-type-parameter aliases in Rust so the source variable stays usable.
def xar_render_let_rhs(rhs, has_ty, ty, env, stbl, lang):
    if (al_truthy(has_ty) and
        al_equal(lang, "rust") and
        pairp(rhs) and
        symbolp(head(rhs)) and
        al_equal(str(head(rhs)), "lambda") and
        pairp(tail(rhs))):
        is_fn, ptys, rty = xar_unwrap_fn_type(ty)
        if al_truthy(is_fn):
            return xar_render_rust_typed_lambda(head(tail(rhs)), tail(tail(rhs)), ptys, rty, env, stbl)
        else:
            return xar_render_expr(rhs, env, stbl, lang)
    elif (al_equal(lang, "rust") and al_truthy(xar_rust_rhs_bounded_var_p(rhs, stbl))):
        return (xar_render_expr(rhs, env, stbl, lang) + ".clone()")
    else:
        return xar_render_expr(rhs, env, stbl, lang)

# Render a local `let`/`let*`/`par-let` type annotation, omitting top-level Rust `impl Fn(...)`
# types that `rustc` rejects with E0562 while preserving concrete and container types.
def xar_render_let_type(ty, lang, kw, env, stbl):
    ts = xar_render_type_in(ty, lang, kw, env, stbl)
    if (al_equal(lang, "rust") and (al_len(ts) >= 5) and al_equal(al_sub(ts, 0, 5), "impl ")):
        return None
    else:
        return ts

# Flatten `let` bindings into statements (parallel evaluation on outer-env!)
def xar_let_prep_loop(bnds, outer_env, env, stbl, lang, dedup, acc_bnds):
    if (bnds is None):
        return (reverse(acc_bnds), env)
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        rstr = xar_render_let_rhs(rhs, has_ty, ty, outer_env, stbl, lang)
        nm, env2 = xar_env_alloc_wild(sym_2, env, lang, dedup)
        ty_s = (xar_render_let_type(ty, lang, xar_env_kw(env), outer_env, stbl) if al_truthy(has_ty) else None)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        return xar_let_prep_loop(tail(bnds), outer_env, env2, stbl, lang, dedup, cons([nm, rstr, ty_s, is_u], acc_bnds))

# Format a single local binding line with optional gradual type annotation and `!unique` trailing
# comment.
def xar_emit_let_line(nm, rstr, ty_s, is_u, pad, lang):
    r2 = xar_indent_cont(rstr, pad)
    tann = ("" if (ty_s is None) else (": " + ty_s))
    ucmt = (("  # !unique" if al_equal(lang, "py") else " // !unique") if al_truthy(is_u) else "")
    if al_equal(lang, "py"):
        return (pad + nm + tann + " = " + r2 + ucmt + "\n")
    elif al_equal(lang, "js"):
        return (pad + "const " + nm + " = " + r2 + ";" + ucmt + "\n")
    elif al_equal(lang, "ts"):
        return (pad + "const " + nm + tann + " = " + r2 + ";" + ucmt + "\n")
    else:
        return (pad + "let " + nm + tann + " = " + r2 + ";" + ucmt + "\n")

# Render a prepared list of parallel `let` bindings into indented target-language declaration
# statements.
def xar_emit_let_bnds(pbnds, lvl, lang, acc):
    if (pbnds is None):
        return bytes_concat(reverse(acc))
    else:
        b = head(pbnds)
        nm = al_at(b, 0)
        rstr = al_at(b, 1)
        ty_s = al_at(b, 2)
        is_u = al_vec_get_or(b, 3, None)
        pad = xar_lang_indent(lang, lvl)
        line = xar_emit_let_line(nm, rstr, ty_s, is_u, pad, lang)
        return xar_emit_let_bnds(tail(pbnds), lvl, lang, cons(line, acc))

# Flatten `let*` bindings sequentially (tail-recursive!)
def xar_letstar_emit_loop(bnds, lvl, env, stbl, lang, acc):
    if (bnds is None):
        return (env, bytes_concat(reverse(acc)))
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        rstr = xar_render_let_rhs(rhs, has_ty, ty, env, stbl, lang)
        ty_s = (xar_render_let_type(ty, lang, xar_env_kw(env), env, stbl) if al_truthy(has_ty) else None)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        nm, env2 = xar_env_alloc_wild(sym_2, env, lang, True)
        pad = xar_lang_indent(lang, lvl)
        line = xar_emit_let_line(nm, rstr, ty_s, is_u, pad, lang)
        stbl2 = xar_t15_pjtr_let_tys(stbl, [b], None, env, lang)
        return xar_letstar_emit_loop(tail(bnds), lvl, env2, stbl2, lang, cons(line, acc))

# Replace nil entries in a list of optional type strings with a target fallback (e.g. `unknown` in TS, `_` in Rust).
def xar_fill_default_tys(tys, dflt, acc):
    if (tys is None):
        return reverse(acc)
    else:
        return xar_fill_default_tys(tail(tys), dflt, cons((dflt if (head(tys) is None) else head(tys)), acc))

# Allocate fresh lexical binder names and optional rendered types for each target variable of an `mv-let`/`bind` destructuring.
def xar_mvlet_bind_loop(vars, env, stbl, lang, acc_n, acc_t):
    if (vars is None):
        return (reverse(acc_n), reverse(acc_t), env)
    else:
        sym_2, has_ty, ty = xar_split_let_lhs(head(vars))
        nm, env2 = xar_env_alloc_wild(sym_2, env, lang, True)
        ty_s = (xar_render_let_type(ty, lang, xar_env_kw(env), env, stbl) if al_truthy(has_ty) else None)
        return xar_mvlet_bind_loop(tail(vars), env2, stbl, lang, cons(nm, acc_n), cons(ty_s, acc_t))

# Render a multiple-value `mv-let`/`bind` statement as Python tuple unpacking, JS/TS array
# destructuring, or Rust tuple destructuring, preserving optional gradual types where supported.
def xar_emit_mvlet(vars, prod, lvl, env, stbl, lang):
    pstr = xar_render_expr(prod, env, stbl, lang)
    pad = xar_lang_indent(lang, lvl)
    if ((vars is None) or (not al_truthy(xar_proper_list_p(vars)))):
        return (env, xar_emit_ret_str(pstr, "void", lvl, lang))
    else:
        nms, tys, env2 = xar_mvlet_bind_loop(vars, env, stbl, lang, None, None)
        has_ty = xar_any_bounds_p(tys)
        line = ((
            (
                (pad + head(nms) + ": " + head(tys) + " = " + pstr + "\n")
                if (not (head(tys) is None))
                else (pad + head(nms) + " = " + pstr + "\n")
            )
            if (tail(nms) is None)
            else (pad + string_join(nms, ", ") + " = " + pstr + "\n")
        ) if al_equal(lang, "py") else ((
            (pad + "const " + head(nms) + " = " + pstr + ";\n")
            if (tail(nms) is None)
            else (pad + "const [" + string_join(nms, ", ") + "] = " + pstr + ";\n")
        ) if al_equal(lang, "js") else (((
            (pad + "const " + head(nms) + ": " + head(tys) + " = " + pstr + ";\n")
            if (not (head(tys) is None))
            else (pad + "const " + head(nms) + " = " + pstr + ";\n")
        ) if (tail(nms) is None) else ((pad + "const [" + string_join(nms, ", ") + "]: [" + string_join(xar_fill_default_tys(tys, "unknown", None), ", ") + "] = " + pstr + ";\n") if al_truthy(has_ty) else (pad + "const [" + string_join(nms, ", ") + "] = " + pstr + ";\n"))) if al_equal(lang, "ts") else (
            (
                (pad + "let " + head(nms) + ": " + head(tys) + " = " + pstr + ";\n")
                if (tail(nms) is None)
                else (pad + "let (" + string_join(nms, ", ") + "): (" + string_join(xar_fill_default_tys(tys, "_", None), ", ") + ") = " + pstr + ";\n")
            )
            if al_truthy(has_ty)
            else (pad + "let (" + string_join(nms, ", ") + ") = " + pstr + ";\n")
        ))))
        return (env2, line)

# Return `(tst thn els)` when EXPR is a statement-position `(if ...)` with >= 2 args, else nil.
def xar_if_parts(expr):
    if (pairp(expr) and
        symbolp(head(expr)) and
        al_eq(head(expr), sym("if")) and
        (xar_proper_list_len(tail(expr)) >= 2)):
        ea = tail(expr)
        return [head(ea), head(tail(ea)), (head(tail(tail(ea))) if pairp(tail(tail(ea))) else None)]
    else:
        return None

# Push statement(s) onto the tail-recursive if/cond worklist, unpacking single nested `if`/`cond` forms.
def xar_ifcond_push_body(body, lvl: int, rest):
    if (pairp(body) and (tail(body) is None)):
        return cons([sym("stmt"), head(body), lvl], rest)
    else:
        return cons([sym("stmts"), body, lvl], rest)

# Tail-recursively render arbitrarily deep nested `if`/`cond` statements in O(1) stack and O(N) time.
# local
def xar_render_ifcond_loop(work, mode, env, stbl, lang, acc) -> str:
    if (work is None):
        return bytes_concat(reverse(acc))
    else:
        fr = head(work)
        rem = tail(work)
        tag = al_at(fr, 0)
        if al_eq(tag, sym("raw")):
            return xar_render_ifcond_loop(rem, mode, env, stbl, lang, cons(al_at(fr, 1), acc))
        elif al_eq(tag, sym("stmts")):
            return xar_render_ifcond_loop(rem, mode, env, stbl, lang, cons(xar_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), env, stbl, lang, None), acc))
        elif al_eq(tag, sym("stmt")):
            e = al_at(fr, 1)
            lvl = al_at(fr, 2)
            ip = xar_if_parts(e)
            if (not (ip is None)):
                return xar_render_ifcond_loop(cons([sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, True], rem), mode, env, stbl, lang, acc)
            elif (pairp(e) and symbolp(head(e)) and al_eq(head(e), sym("cond"))):
                return xar_render_ifcond_loop(cons([sym("cond-chain"), tail(e), lvl, True], rem), mode, env, stbl, lang, acc)
            else:
                return xar_render_ifcond_loop(rem, mode, env, stbl, lang, cons(xar_render_stmts([e], mode, lvl, env, stbl, lang, None), acc))
        elif al_eq(tag, sym("if-chain")):
            tst = al_at(fr, 1)
            thn = al_at(fr, 2)
            els = al_at(fr, 3)
            lvl = al_at(fr, 4)
            is_first = al_at(fr, 5)
            pad = xar_lang_indent(lang, lvl)
            cstr = xar_render_cond(tst, env, stbl, lang)
            hdr = xar_fmt_if_hdr(
                pad,
                ("if" if al_truthy(is_first) else ("elif" if al_equal(lang, "py") else "} else if")),
                cstr,
                lang
            )
            eip = xar_if_parts(els)
            after = (cons([sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None], rem) if (not (eip is None)) else ((rem if al_equal(lang, "py") else cons([sym("raw"), (pad + "}\n")], rem)) if ((els is None) and al_equal(mode, "void")) else (
                lambda ehdr, r1:
                    cons([sym("raw"), ehdr], cons([sym("stmt"), els, al_wrap((lvl + 1))], r1))
            )(((pad + "else:\n") if al_equal(lang, "py") else (pad + "} else {\n")), (rem if al_equal(lang, "py") else cons([sym("raw"), (pad + "}\n")], rem)))))
            return xar_render_ifcond_loop(cons([sym("stmt"), thn, al_wrap((lvl + 1))], after), mode, env, stbl, lang, cons(hdr, acc))
        else:
            clauses = al_at(fr, 1)
            lvl = al_at(fr, 2)
            is_first = al_at(fr, 3)
            if (not pairp(clauses)):
                tail_2 = ((
                    lambda pad:
                        (
                            lambda ret_s:
                                ((
                                    xar_emit_ret_str(xar_lit_nil(lang), mode, lvl, lang)
                                    if al_truthy(is_first)
                                    else (pad + "else:\n" + ret_s)
                                ) if al_equal(lang, "py") else (
                                    xar_emit_ret_str(xar_lit_nil(lang), mode, lvl, lang)
                                    if al_truthy(is_first)
                                    else (pad + "} else {\n" + ret_s + pad + "}\n")
                                ))
                        )(xar_emit_ret_str(xar_lit_nil(lang), mode, al_wrap((lvl + 1)), lang))
                )(xar_lang_indent(lang, lvl)) if (not al_equal(mode, "void")) else ("" if (al_truthy(is_first) or al_equal(lang, "py")) else (xar_lang_indent(lang, lvl) + "}\n")))
                return xar_render_ifcond_loop(rem, mode, env, stbl, lang, (acc if al_num_eq(al_len(tail_2), 0) else cons(tail_2, acc)))
            else:
                cl = head(clauses)
                crem = tail(clauses)
                if (not pairp(cl)):
                    return xar_render_ifcond_loop(cons([sym("cond-chain"), crem, lvl, is_first], rem), mode, env, stbl, lang, acc)
                else:
                    tst = head(cl)
                    body = ([tst] if (tail(cl) is None) else tail(cl))
                    is_else = (
                        (al_eq(tst, True) and al_bool((xar_env_rmap(env).get("t") is None))) or
                        (pairp(tst) and (al_eq(head(tst), sym("quote")) and al_eq(head(tail(tst)), True)))
                    )
                    pad = xar_lang_indent(lang, lvl)
                    if al_truthy(is_else):
                        if al_truthy(is_first):
                            return xar_render_ifcond_loop(xar_ifcond_push_body(body, lvl, rem), mode, env, stbl, lang, acc)
                        else:
                            hdr = ((pad + "else:\n") if al_equal(lang, "py") else (pad + "} else {\n"))
                            r1 = (rem if al_equal(lang, "py") else cons([sym("raw"), (pad + "}\n")], rem))
                            return xar_render_ifcond_loop(xar_ifcond_push_body(body, al_wrap((lvl + 1)), r1), mode, env, stbl, lang, cons(hdr, acc))
                    else:
                        cstr = xar_render_cond(tst, env, stbl, lang)
                        hdr = xar_fmt_if_hdr(
                            pad,
                            ("if" if al_truthy(is_first) else ("elif" if al_equal(lang, "py") else "} else if")),
                            cstr,
                            lang
                        )
                        return xar_render_ifcond_loop(xar_ifcond_push_body(body, al_wrap((lvl + 1)), cons([sym("cond-chain"), crem, lvl, None], rem)), mode, env, stbl, lang, cons(hdr, acc))

# If / Cond statement renderer (with elif / else if flattening!)
# Render nested `(if c a (if c2 b d))` statements as flat `if`/`elif`/`else` (or `if`/`else
# if`/`else`) chains in O(1) stack and O(N) time.
def xar_render_if_chain(tst, thn, els, mode, lvl, env, stbl, lang, is_first, acc):
    return xar_render_ifcond_loop([[sym("if-chain"), tst, thn, els, lvl, is_first]], mode, env, stbl, lang, acc)

# Lower a statement-position `(cond ...)` into a flat `if`/`elif`/`else` chain, treating `(t ...)` as
# the final `else` branch in O(1) stack and O(N) time.
def xar_render_cond_chain(clauses, mode, lvl, env, stbl, lang, is_first, acc):
    return xar_render_ifcond_loop([[sym("cond-chain"), clauses, lvl, is_first]], mode, env, stbl, lang, acc)

# `case` statement helpers
# Check whether a `case` key is a literal (`nil`, `t`, integer, finite f64, or string) directly
# expressible in Python/Rust native `match`.
def xar_py_lit_key_p(k):
    return (
        True
        if (k is None)
        else (
            True
            if al_eq(k, True)
            else (True if numberp(k) else al_or(xar_finite_f64_p(k), lambda: stringp(k)))
        )
    )

# Check whether every key in a multi-key `case` clause is a native-matchable literal.
def xar_py_lit_keys_p(ks):
    if (ks is None):
        return True
    elif (pairp(ks) and al_truthy(xar_py_lit_key_p(head(ks)))):
        return xar_py_lit_keys_p(tail(ks))
    else:
        return None

# Verify that a `case` form can emit native Python/Rust `match` (all literal keys, non-empty key
# lists, default only in last position).
def xar_py_case_match_ok_p(clauses):
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return None
        else:
            kpat = head(cl)
            if al_truthy(xar_case_default_p(kpat)):
                return al_bool((tail(clauses) is None))
            elif (kpat is None):
                return None
            elif pairp(kpat):
                return (
                    (xar_py_case_match_ok_p(tail(clauses)) if al_truthy(xar_py_lit_keys_p(kpat)) else None)
                    if (not (kpat is None))
                    else None
                )
            else:
                return (xar_py_case_match_ok_p(tail(clauses)) if al_truthy(xar_py_lit_key_p(kpat)) else None)

# Render a single literal `case` key into a Python `match` pattern token.
def xar_py_lit_pat_str(k):
    if (k is None):
        return "None"
    elif al_eq(k, True):
        return "True"
    elif (numberp(k) or f64p(k)):
        return xar_num_lit(k, "py")
    elif stringp(k):
        return xar_escape_str(k)
    else:
        return "_"

# Join multiple literal `case` keys into a Python `k1 | k2` OR-pattern.
def xar_py_lit_pat_list(ks, acc):
    if (not pairp(ks)):
        return string_join(reverse(acc), " | ")
    else:
        return xar_py_lit_pat_list(tail(ks), cons(xar_py_lit_pat_str(head(ks)), acc))

# Emit Python 3.10+ `case` clauses for a literal-key `(case ...)`, adding a `case _: return None`
# default in value modes.
def xar_render_py_case_match(clauses, mode, lvl, env, stbl, has_else, acc):
    if (not pairp(clauses)):
        acc2 = (
            cons(
                (xar_indent(lvl) + "case _:\n" + xar_emit_ret_str("None", mode, al_wrap((lvl + 1)), "py")),
                acc
            )
            if ((not al_truthy(has_else)) and (not al_equal(mode, "void")))
            else acc
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_render_py_case_match(rem, mode, lvl, env, stbl, has_else, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            is_else = xar_case_default_p(kpat)
            pstr = ("_" if al_truthy(is_else) else xar_py_lit_pat_list(xar_case_keys(kpat), None))
            hdr = (xar_indent(lvl) + "case " + pstr + ":\n")
            bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, "py", None)
            return xar_render_py_case_match(rem, mode, lvl, env, stbl, (has_else if al_truthy(has_else) else is_else), cons(bstr, cons(hdr, acc)))

# Lower `(case ...)` into an `if`/`elif`/`else` chain when keys include symbols, empty key lists, or
# a non-final default clause.
def xar_render_case_if(kvar, clauses, mode, lvl, env, stbl, lang, first, acc):
    if (not pairp(clauses)):
        if (not al_equal(mode, "void")):
            pad = xar_lang_indent(lang, lvl)
            if al_equal(lang, "py"):
                tail_2 = (
                    xar_emit_ret_str("None", mode, lvl, lang)
                    if al_truthy(first)
                    else (pad + "else:\n" + xar_emit_ret_str("None", mode, al_wrap((lvl + 1)), lang))
                )
                return bytes_concat(reverse(cons(tail_2, acc)))
            else:
                tail_2 = (
                    xar_emit_ret_str(xar_t12_case_fallback(lang), mode, lvl, lang)
                    if al_truthy(first)
                    else (pad + "} else {\n" + xar_emit_ret_str(xar_t12_case_fallback(lang), mode, al_wrap((lvl + 1)), lang) + pad + "}\n")
                )
                return bytes_concat(reverse(cons(tail_2, acc)))
        elif (al_truthy(first) or al_equal(lang, "py")):
            return bytes_concat(reverse(acc))
        else:
            return bytes_concat(reverse(cons((xar_lang_indent(lang, lvl) + "}\n"), acc)))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_render_case_if(kvar, rem, mode, lvl, env, stbl, lang, first, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            is_else = xar_case_default_p(kpat)
            pad = xar_lang_indent(lang, lvl)
            if al_truthy(is_else):
                if al_truthy(first):
                    b0 = xar_render_stmts(body, mode, lvl, env, stbl, lang, None)
                    return bytes_concat(reverse(cons(b0, acc)))
                else:
                    hdr = ((pad + "else:\n") if al_equal(lang, "py") else (pad + "} else {\n"))
                    bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, lang, None)
                    acc2 = cons(bstr, cons(hdr, acc))
                    if al_equal(lang, "py"):
                        return bytes_concat(reverse(acc2))
                    else:
                        return bytes_concat(reverse(cons((pad + "}\n"), acc2)))
            else:
                keys = xar_case_keys(kpat)
                eq_op = (" === " if al_truthy(xar_str_eq2(lang, "js", "ts")) else " == ")
                or_op = (" or " if al_equal(lang, "py") else " || ")
                cond_s = (
                    xar_lit_false(lang)
                    if (keys is None)
                    else xar_case_if_cond(kvar, keys, eq_op, or_op, lang, None)
                )
                hdr = ((pad + ("if " if al_truthy(first) else "elif ") + cond_s + ":\n") if al_equal(lang, "py") else ((pad + ("if (" if al_truthy(first) else "} else if (") + cond_s + ") {\n") if al_truthy(xar_str_eq2(lang, "js", "ts")) else (pad + ("if " if al_truthy(first) else "} else if ") + cond_s + " {\n")))
                bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, lang, None)
                return xar_render_case_if(kvar, rem, mode, lvl, env, stbl, lang, None, cons(bstr, cons(hdr, acc)))

# Build a disjunction of equality checks (`k == key1 or k == key2`) for a `case`-as-`if` clause.
def xar_case_if_cond(kvar, keys, eq_op, or_op, lang, acc):
    if (not pairp(keys)):
        return string_join(reverse(acc), or_op)
    else:
        chk = (
            ("al_equal(" + kvar + ", " + xar_render_quote(head(keys), lang) + ")")
            if al_equal(lang, "py")
            else (kvar + eq_op + xar_render_quote(head(keys), lang))
        )
        return xar_case_if_cond(kvar, tail(keys), eq_op, or_op, lang, cons(chk, acc))

# Emit stacked JS/TS `case <quoted-key>:` labels for a multi-key `case` branch.
def xar_js_switch_labels(keys, pad, lang, acc):
    if (not pairp(keys)):
        return bytes_concat(reverse(acc))
    else:
        return xar_js_switch_labels(tail(keys), pad, lang, cons((pad + "case " + xar_render_quote(head(keys), lang) + ":\n"), acc))

# Emit JS/TS `switch` cases, dropping unreachable clauses after `else`/`t` so JS `default:` semantics
# match Alien's ordered dispatch.
def xar_render_js_switch(clauses, mode, lvl, env, stbl, lang, has_def, acc):
    if (not pairp(clauses)):
        acc2 = (
            cons(
                (xar_lang_indent(lang, lvl) + "default: {\n" + xar_lang_indent(lang, al_wrap((lvl + 1))) + "return null;\n" + xar_lang_indent(lang, lvl) + "}\n"),
                acc
            )
            if ((not al_truthy(has_def)) and al_equal(mode, "ret"))
            else acc
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_render_js_switch(rem, mode, lvl, env, stbl, lang, has_def, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            is_else = xar_case_default_p(kpat)
            pad = xar_lang_indent(lang, lvl)
            keys = (None if al_truthy(is_else) else xar_case_keys(kpat))
            if ((not al_truthy(is_else)) and (keys is None)):
                return xar_render_js_switch(rem, mode, lvl, env, stbl, lang, has_def, acc)
            elif (al_truthy(is_else) and al_truthy(has_def)):
                return xar_render_js_switch(None, mode, lvl, env, stbl, lang, has_def, acc)
            else:
                lbls = ((pad + "default:\n") if al_truthy(is_else) else xar_js_switch_labels(keys, pad, lang, None))
                open = (pad + "{\n")
                bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, lang, None)
                brk = (
                    (xar_lang_indent(lang, al_wrap((lvl + 1))) + "break;\n")
                    if (al_equal(mode, "void") and (not al_truthy(is_else)))
                    else ""
                )
                cls = (pad + "}\n")
                return xar_render_js_switch((None if al_truthy(is_else) else rem), mode, lvl, env, stbl, lang, (has_def if al_truthy(has_def) else is_else), cons(cls, cons(brk, cons(bstr, cons(open, cons(lbls, acc))))))

# Python PEP 634 `case 0:` / `case 1:` matches bool (`False`/`True`) and floats (`0.0`/`1.0`),
# so only use Python `match` for `case` when no numeric literal keys are present; otherwise use al_equal if-chain.
def xar_py_case_no_num_key_p(k):
    return (al_bool((k is None)) or (al_eq(k, True) or stringp(k)))

def xar_py_case_no_num_keys_p(ks):
    if (ks is None):
        return True
    elif (pairp(ks) and al_truthy(xar_py_case_no_num_key_p(head(ks)))):
        return xar_py_case_no_num_keys_p(tail(ks))
    else:
        return None

def xar_py_case_match_safe_p(clauses):
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return None
        else:
            kpat = head(cl)
            if al_truthy(xar_case_default_p(kpat)):
                return al_bool((tail(clauses) is None))
            elif (kpat is None):
                return None
            elif pairp(kpat):
                return (
                    xar_py_case_match_safe_p(tail(clauses))
                    if al_truthy(xar_py_case_no_num_keys_p(kpat))
                    else None
                )
            else:
                return (xar_py_case_match_safe_p(tail(clauses)) if al_truthy(xar_py_case_no_num_key_p(kpat)) else None)

# Dispatch statement-position `(case ...)` to native Python/Rust `match`, JS/TS `switch`, or an
# `if`/`elif` fallback.
def xar_render_case_stmt(key, clauses, mode, lvl, env, stbl, lang):
    kstr = xar_render_expr(key, env, stbl, lang)
    pad = xar_lang_indent(lang, lvl)
    if al_equal(lang, "py"):
        if al_truthy(xar_py_case_match_safe_p(clauses)):
            return (pad + "match " + kstr + ":\n" + xar_render_py_case_match(clauses, mode, al_wrap((lvl + 1)), env, stbl, None, None))
        else:
            kv, env2 = xar_env_alloc(sym("__xar_case_k"), env, "py", True)
            return (pad + kv + " = " + kstr + "\n" + xar_render_case_if(kv, clauses, mode, lvl, env2, stbl, "py", True, None))
    elif al_truthy(xar_str_eq2(lang, "js", "ts")):
        return (pad + "switch (" + kstr + ") {\n" + xar_render_js_switch(clauses, mode, al_wrap((lvl + 1)), env, stbl, lang, None, None) + pad + "}\n")
    else:
        if al_truthy(xar_py_case_match_ok_p(clauses)):
            return (pad + "match " + kstr + " {\n" + xar_render_rust_case_match(clauses, mode, al_wrap((lvl + 1)), env, stbl, None, None) + pad + "}\n")
        else:
            kv, env2 = xar_env_alloc(sym("__xar_case_k"), env, "rust", True)
            return (pad + "let " + kv + " = " + kstr + ";\n" + xar_render_case_if(kv, clauses, mode, lvl, env2, stbl, "rust", True, None))

# Render a single literal `case` key into a Rust `match` pattern token.
def xar_rust_lit_pat_str(k):
    if (k is None):
        return "None"
    elif al_eq(k, True):
        return "true"
    elif (numberp(k) or f64p(k)):
        return xar_num_lit(k, "rust")
    elif stringp(k):
        return xar_escape_str(k)
    else:
        return "_"

# Join multiple literal `case` keys into a Rust `k1 | k2` pattern.
def xar_rust_lit_pat_list(ks, acc):
    if (not pairp(ks)):
        return string_join(reverse(acc), " | ")
    else:
        return xar_rust_lit_pat_list(tail(ks), cons(xar_rust_lit_pat_str(head(ks)), acc))

# Emit Rust `match` arms for a literal-key `(case ...)`, appending an exhaustive `_ =>` arm when no
# default clause exists.
def xar_render_rust_case_match(clauses, mode, lvl, env, stbl, has_else, acc):
    if (not pairp(clauses)):
        acc2 = (
            cons((xar_indent(lvl) + "_ => " + ("None,\n" if al_equal(mode, "ret") else "{},\n")), acc)
            if (not al_truthy(has_else))
            else acc
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_render_rust_case_match(rem, mode, lvl, env, stbl, has_else, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            is_else = xar_case_default_p(kpat)
            pstr = ("_" if al_truthy(is_else) else xar_rust_lit_pat_list(xar_case_keys(kpat), None))
            pad = xar_indent(lvl)
            hdr = (pad + pstr + " => {\n")
            bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, "rust", None)
            cls = (pad + "}\n")
            return xar_render_rust_case_match(rem, mode, lvl, env, stbl, (has_else if al_truthy(has_else) else is_else), cons(cls, cons(bstr, cons(hdr, acc))))

# Render `match` clauses against an already-bound scrutinee variable, choosing native `match` or
# `if`-chain per target.
def xar_render_match_clauses_on_var(mv, clauses, mode, lvl, env2, stbl, lang, is_adt):
    if al_equal(lang, "py"):
        if al_truthy(xar_py_match_all_ok_in_p(clauses, env2, stbl)):
            return (xar_lang_indent(lang, lvl) + "match " + mv + ":\n" + xar_render_py_match_clauses(clauses, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, None))
        else:
            return xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, "py", True, is_adt, None)
    elif al_truthy(xar_str_eq2(lang, "js", "ts")):
        return xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, lang, True, is_adt, None)
    elif al_truthy(xar_rust_match_all_ok_in_p(clauses, env2, stbl)):
        return (xar_lang_indent(lang, lvl) + "match " + mv + " {\n" + xar_render_rust_match_clauses(clauses, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, None, None) + xar_lang_indent(lang, lvl) + "}\n")
    else:
        return xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, "rust", True, is_adt, None)

# Evaluate a `match` scrutinee once and dispatch its clauses to Python `match`, Rust `match`, or a
# JS/TS/fallback `if`-chain.
def xar_render_match_stmt(scrut, clauses, mode, lvl, env, stbl, lang):
    sstr = xar_render_expr(scrut, env, stbl, lang)
    pad = xar_lang_indent(lang, lvl)
    is_adt = xar_match_adt_in_p(clauses, env, stbl)
    if al_equal(lang, "py"):
        if al_truthy(xar_py_match_all_ok_in_p(clauses, env, stbl)):
            return (pad + "match " + sstr + ":\n" + xar_render_py_match_clauses(clauses, mode, al_wrap((lvl + 1)), env, stbl, is_adt, None))
        else:
            mv, env2 = xar_env_alloc(sym("__xar_m"), env, "py", True)
            return (pad + mv + " = " + sstr + "\n" + xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, "py", True, is_adt, None))
    elif al_truthy(xar_str_eq2(lang, "js", "ts")):
        mv, env2 = xar_env_alloc(sym("__xar_m"), env, lang, True)
        return (pad + "const " + mv + " = " + sstr + ";\n" + xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, lang, True, is_adt, None))
    elif al_truthy(xar_rust_match_all_ok_in_p(clauses, env, stbl)):
        stbl_m = (
            map_put(stbl, "__cur_match_scrut_ty", xar_infer_arg_ty(scrut, stbl))
            if ((not (stbl is None)) and (("__cur_bounds" in stbl) or ("__has_traits" in stbl)))
            else stbl
        )
        return (pad + "match " + sstr + " {\n" + xar_render_rust_match_clauses(clauses, mode, al_wrap((lvl + 1)), env, stbl_m, is_adt, None, None) + pad + "}\n")
    else:
        mv, env2 = xar_env_alloc(sym("__xar_m"), env, "rust", True)
        stbl_m = (
            map_put(stbl, "__cur_match_scrut_ty", xar_infer_arg_ty(scrut, stbl))
            if ((not (stbl is None)) and (("__cur_bounds" in stbl) or ("__has_traits" in stbl)))
            else stbl
        )
        return (pad + "let " + mv + " = " + sstr + ";\n" + xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl_m, "rust", True, is_adt, None))

# Render an actor `(recv-match ...)` statement using `recv()` or `recv_timeout(...)` with optional
# `:after` timeout handling.
def xar_render_recv_match_stmt(clauses, mode, lvl, env, stbl, lang):
    pcls, has_after, to_e, abody = xar_split_recv_clauses(clauses, None)
    pad = xar_lang_indent(lang, lvl)
    is_adt = xar_match_adt_in_p(pcls, env, stbl)
    stbl_r = (xar_stbl_clear_match_scrut(stbl) if al_equal(lang, "rust") else stbl)
    if (not al_truthy(has_after)):
        mv, env2 = xar_env_alloc(sym("__xar_msg"), env, lang, True)
        if al_equal(lang, "py"):
            return (pad + mv + " = recv()  # recv-match\n" + (
                xar_emit_pass(mode, lvl, lang)
                if (pcls is None)
                else xar_render_match_clauses_on_var(mv, pcls, mode, lvl, env2, stbl, lang, is_adt)
            ))
        elif al_truthy(xar_str_eq2(lang, "js", "ts")):
            return (pad + "const " + mv + " = recv(); // recv-match\n" + (
                xar_emit_pass(mode, lvl, lang)
                if (pcls is None)
                else xar_render_match_clauses_on_var(mv, pcls, mode, lvl, env2, stbl, lang, is_adt)
            ))
        else:
            return (pad + "let " + mv + " = recv(); // recv-match\n" + (
                xar_emit_pass(mode, lvl, lang)
                if (pcls is None)
                else xar_render_match_clauses_on_var(mv, pcls, mode, lvl, env2, stbl_r, lang, is_adt)
            ))
    else:
        msgv, env1 = xar_env_alloc(sym("__xar_msg"), env, lang, True)
        mv, env2 = xar_env_alloc(sym("__xar_m"), env1, lang, True)
        tstr = xar_render_expr(to_e, env, stbl, lang)
        pad1 = xar_lang_indent(lang, al_wrap((lvl + 1)))
        astr = xar_render_stmts(abody, mode, al_wrap((lvl + 1)), env1, stbl, lang, None)
        mstr = (
            xar_emit_pass(mode, al_wrap((lvl + 1)), lang)
            if (pcls is None)
            else xar_render_match_clauses_on_var(mv, pcls, mode, al_wrap((lvl + 1)), env2, stbl_r, lang, is_adt)
        )
        if al_equal(lang, "py"):
            return (pad + msgv + " = recv_timeout(" + tstr + ")  # recv-match\n" + pad + "if " + msgv + " is None:\n" + astr + pad + "else:\n" + ("" if (pcls is None) else (pad1 + mv + " = " + msgv + "[1]\n")) + mstr)
        elif al_truthy(xar_str_eq2(lang, "js", "ts")):
            return (pad + "const " + msgv + " = recvTimeout(" + tstr + "); // recv-match\n" + pad + "if (" + msgv + " === null) {\n" + astr + pad + "} else {\n" + ("" if (pcls is None) else (pad1 + "const " + mv + " = " + msgv + "[1];\n")) + mstr + pad + "}\n")
        else:
            astr2 = xar_render_stmts(abody, mode, al_wrap((lvl + 2)), env1, stbl, "rust", None)
            mstr2 = (
                xar_emit_pass(mode, al_wrap((lvl + 2)), lang)
                if (pcls is None)
                else xar_render_match_clauses_on_var(mv, pcls, mode, al_wrap((lvl + 2)), env2, stbl_r, "rust", is_adt)
            )
            pad2 = xar_lang_indent(lang, al_wrap((lvl + 2)))
            return (pad + "let " + msgv + " = recv_timeout(" + tstr + "); // recv-match\n" + pad + "match " + msgv + " {\n" + pad1 + "None => {\n" + astr2 + pad1 + "}\n" + pad1 + "Some(" + mv + ") => {\n" + (pad2 if (pcls is None) else "") + mstr2 + pad1 + "}\n" + pad + "}\n")

# Return true if any statement in a sequence emits block-level local declarations.
def xar_stmts_any_need_block_p(xs, wrap_arena):
    if (not pairp(xs)):
        return None
    elif al_truthy(xar_stmt_needs_block_p(head(xs), wrap_arena)):
        return True
    else:
        return xar_stmts_any_need_block_p(tail(xs), wrap_arena)

# Return true when B is a valid 2-element `(var expr)` binding pair with a binder symbol.
# local
def xar_monadic_pair_bnd_p(b) -> bool:
    return (
        pairp(b) and
        (
            pairp(tail(b)) and
            (
                al_bool((tail(tail(b)) is None)) and
                (
                    symbolp(head(b)) and
                    (al_bool((not (head(b) is None))) and al_bool((not al_eq(head(b), True))))
                )
            )
        )
    )

# Return true when BNDS is a proper list of valid `(var expr)` binding pairs.
# local
def xar_monadic_pair_bnds_p(bnds) -> bool:
    if (bnds is None):
        return True
    elif (pairp(bnds) and al_truthy(xar_monadic_pair_bnd_p(head(bnds)))):
        return xar_monadic_pair_bnds_p(tail(bnds))
    else:
        return None

# Parse `(let-result|let-some [(C1 C2)] ((v e) ...) body...)`, returning `(values ok bnds body)`.
# local
def xar_monadic_parse_adt_let(args):
    if (not pairp(args)):
        return (None, None, None)
    else:
        a0 = head(args)
        rem = tail(args)
        has_ctors = (
            pairp(a0) and
            (
                pairp(tail(a0)) and
                (
                    al_bool((tail(tail(a0)) is None)) and
                    (
                        symbolp(head(a0)) and
                        (
                            al_bool((not (head(a0) is None))) and
                            (
                                al_bool((not al_eq(head(a0), True))) and
                                (
                                    symbolp(head(tail(a0))) and
                                    (al_bool((not (head(tail(a0)) is None))) and al_bool((not al_eq(head(tail(a0)), True))))
                                )
                            )
                        )
                    )
                )
            )
        )
        if al_truthy(has_ctors):
            if (pairp(rem) and
                pairp(tail(rem)) and
                al_truthy(xar_proper_list_p(tail(rem))) and
                al_truthy(xar_monadic_pair_bnds_p(head(rem)))):
                return (True, head(rem), tail(rem))
            else:
                return (None, None, None)
        elif (pairp(rem) and al_truthy(xar_proper_list_p(rem)) and al_truthy(xar_monadic_pair_bnds_p(a0))):
            return (True, a0, rem)
        else:
            return (None, None, None)

# Parse bare or module-qualified `os-let`, `os-try`, `let-result`, or `let-some` forms into `(values kind pfx bnds body)`.
# local
def xar_monadic_parse(expr):
    if (not (pairp(expr) and symbolp(head(expr)))):
        return ("", "", None, None)
    else:
        pfx, bare = xar_bare_head(str(head(expr)))
        args = tail(expr)
        if al_equal(bare, "os-let"):
            if (pairp(args) and
                pairp(tail(args)) and
                al_truthy(xar_proper_list_p(tail(args))) and
                al_truthy(xar_monadic_pair_bnds_p(head(args)))):
                return ("os-let", pfx, head(args), tail(args))
            else:
                return ("", "", None, None)
        elif al_equal(bare, "os-try"):
            if (pairp(args) and
                pairp(tail(args)) and
                al_truthy(xar_proper_list_p(tail(args))) and
                al_truthy(xar_monadic_pair_bnd_p(head(args)))):
                return ("os-try", pfx, [head(args)], tail(args))
            else:
                return ("", "", None, None)
        elif al_truthy(xar_str_eq2(bare, "let-result", "let-some")):
            ok, bnds, body = xar_monadic_parse_adt_let(args)
            if al_truthy(ok):
                return (bare, pfx, bnds, body)
            else:
                return ("", "", None, None)
        else:
            return ("", "", None, None)

# Return true when EXPR is a structurally valid bare or qualified `os-let`/`os-try`/`let-result`/`let-some` form.
def xar_monadic_form_p(expr) -> bool:
    kind, _pfx, _bnds, _body = xar_monadic_parse(expr)
    return al_bool((al_len(kind) > 0))

# Format the optional module qualifier prefix (`os::` in Rust, `os.` in Py/JS/TS, or `""` if bare).
# local
def xar_monadic_qual(pfx: str, env, lang: str) -> str:
    if al_num_eq(al_len(pfx), 0):
        return ""
    else:
        al = (None if (env is None) else xar_env_aliases(env))
        ts_al = (
            al.get(("__ts_alias_" + string_downcase(pfx)))
            if (al_equal(lang, "ts") and (not (al is None)))
            else None
        )
        q = (ts_al if (not (ts_al is None)) else xar_fmt_mod_path(pfx, lang, xar_env_kw(env)))
        return (q + ("::" if al_equal(lang, "rust") else "."))

# Wrap one rendered monadic RHS expression for `os-let`, `os-try`, `let-result`, or `let-some`.
# local
def xar_monadic_wrap_rhs(kind: str, qual: str, rstr: str, lang: str) -> str:
    if al_equal(kind, "os-let"):
        return (qual + ("osStep(" if al_truthy(xar_is_camel(lang)) else "os_step(") + rstr + ")")
    elif al_equal(kind, "os-try"):
        return (qual + ("osTry(" if al_truthy(xar_is_camel(lang)) else "os_try(") + rstr + ")")
    elif al_equal(lang, "rust"):
        needs_p = al_or(
            (string_eq_at(rstr, 0, "if ") if (al_len(rstr) >= 3) else None),
            lambda: (al_bool((al_len(rstr) > 0)) and al_bool(al_num_eq(al_at(rstr, 0), 45)))
        )
        if al_truthy(needs_p):
            return ("(" + rstr + ")?")
        else:
            return (rstr + "?")
    elif al_equal(kind, "let-result"):
        return (("unwrapOk(" if al_truthy(xar_is_camel(lang)) else "unwrap_ok(") + rstr + ")")
    else:
        return (("unwrapSome(" if al_truthy(xar_is_camel(lang)) else "unwrap_some(") + rstr + ")")

# Allocate a sequential monadic binder, keeping `_` unrenamed in Python/Rust while deduplicating in JS/TS.
# local
def xar_monadic_alloc_var(vsym, env, lang: str):
    dedup = (
        None
        if (symbolp(vsym) and al_equal(str(vsym), "_") and (not al_truthy(xar_str_eq2(lang, "js", "ts"))))
        else True
    )
    return xar_env_alloc_wild(vsym, env, lang, dedup)

# Emit the one-line explanatory comment heading a flattened monadic binding block.
# local
def xar_monadic_comment(kind: str, pad: str, lang: str) -> str:
    pfx = ("# " if al_equal(lang, "py") else "// ")
    if al_equal(kind, "os-let"):
        return (pad + pfx + "os-let: sequential kernel requests (exits 1 on capability denial)\n")
    elif al_equal(kind, "let-result"):
        return (pad + pfx + "let-result: short-circuits on Err\n")
    elif al_equal(kind, "let-some"):
        return (pad + pfx + "let-some: short-circuits on None\n")
    else:
        return ""

# Sequentially bind monadic `(var rhs)` pairs in `env` at indentation level `lvl`.
# local
def xar_monadic_emit_loop(bnds, kind: str, qual: str, lvl: int, env, stbl, lang: str, acc):
    if (bnds is None):
        return (env, bytes_concat(reverse(acc)))
    else:
        b = head(bnds)
        vsym = head(b)
        rhs = head(tail(b))
        rstr = xar_render_expr(rhs, env, stbl, lang)
        wrapped = xar_monadic_wrap_rhs(kind, qual, rstr, lang)
        nm, env2 = xar_monadic_alloc_var(vsym, env, lang)
        pad = xar_lang_indent(lang, lvl)
        line = xar_emit_let_line(nm, wrapped, None, None, pad, lang)
        return xar_monadic_emit_loop(tail(bnds), kind, qual, lvl, env2, stbl, lang, cons(line, acc))

# Flatten `os-let`, `os-try`, `let-result`, or `let-some` into sequential statements at level `lvl`.
# local
def xar_render_monadic_stmt(expr, mode, lvl: int, env, stbl, lang: str, acc):
    kind, pfx, bnds, body = xar_monadic_parse(expr)
    qual = xar_monadic_qual(pfx, env, lang)
    pad = xar_lang_indent(lang, lvl)
    cmt = ("" if (bnds is None) else xar_monadic_comment(kind, pad, lang))
    env2, bstr = xar_monadic_emit_loop(bnds, kind, qual, lvl, env, stbl, lang, None)
    hdr = (cmt + bstr)
    return xar_render_stmts(body, mode, lvl, env2, stbl, lang, (acc if al_num_eq(al_len(hdr), 0) else cons(hdr, acc)))

# Lower expression-position monadic bindings in Python into nested immediately invoked lambdas.
# local
def xar_py_monadic_expr_loop(bnds, kind: str, qual: str, body, env, stbl):
    if (bnds is None):
        return xar_render_progn_expr(body, env, stbl, "py")
    else:
        b = head(bnds)
        vsym = head(b)
        rhs = head(tail(b))
        rstr = xar_render_expr(rhs, env, stbl, "py")
        wrapped = xar_monadic_wrap_rhs(kind, qual, rstr, "py")
        nm, env2 = xar_env_alloc_wild(vsym, env, "py", True)
        inner = xar_py_monadic_expr_loop(tail(bnds), kind, qual, body, env2, stbl)
        return xar_py_fmt_iife_lambda(nm, inner, wrapped)

# Lower expression-position `os-let`/`os-try`/`let-result`/`let-some` in Python via nested lambdas.
def xar_py_monadic_expr(expr, env, stbl):
    kind, pfx, bnds, body = xar_monadic_parse(expr)
    return xar_py_monadic_expr_loop(bnds, kind, xar_monadic_qual(pfx, env, "py"), body, env, stbl)

# Return true when a non-tail statement emits block-level local declarations that need `{ ... }`
# scoping in brace-delimited targets (JS/TS/Rust/Go) to avoid duplicate bindings across siblings.
def xar_stmt_needs_block_p(expr, wrap_arena):
    if (pairp(expr) and symbolp(head(expr))):
        hn = str(head(expr))
        if (al_equal(hn, "let") or
            al_equal(hn, "par-let") or
            al_equal(hn, "let*") or
            al_equal(hn, "mv-let") or
            al_equal(hn, "bind") or
            al_equal(hn, "->>") or
            al_equal(hn, "match") or
            al_equal(hn, "case") or
            al_equal(hn, "recv-match") or
            al_truthy(xar_monadic_form_p(expr))):
            return True
        elif al_equal(hn, "progn"):
            return xar_stmts_any_need_block_p(tail(expr), wrap_arena)
        elif (al_truthy(wrap_arena) and al_equal(hn, "with-arena")):
            return xar_stmts_any_need_block_p(tail(expr), wrap_arena)
        else:
            return None
    else:
        return None

# Emit the arena annotation and target-specific block while preserving return mode.
# local
def xar_render_stmt_arena(args, mode, lvl: int, env, stbl, lang: str, acc: XarStrlist) -> str:
    pad = xar_lang_indent(lang, lvl)
    cbody = ([None] if (args is None) else args)
    if al_equal(lang, "py"):
        return bytes_concat(reverse(cons((pad + "# with-arena\n" + xar_render_stmts(cbody, mode, lvl, env, stbl, "py", None)), acc)))
    elif (al_truthy(xar_str_eq2(lang, "js", "ts")) and (not al_equal(mode, "result"))):
        pad1 = xar_lang_indent(lang, al_wrap((lvl + 1)))
        bstr = xar_render_stmts(cbody, mode, al_wrap((lvl + 1)), env, stbl, lang, None)
        return bytes_concat(reverse(cons((pad + "{\n" + pad1 + "// with-arena\n" + bstr + pad + "}\n"), acc)))
    elif al_equal(lang, "rust"):
        pad1 = xar_lang_indent(lang, al_wrap((lvl + 1)))
        bstr = xar_render_stmts(cbody, mode, al_wrap((lvl + 1)), env, stbl, "rust", None)
        return bytes_concat(reverse(cons((pad + "{\n" + pad1 + "// with-arena\n" + bstr + pad + "}\n"), acc)))
    else:
        return bytes_concat(reverse(cons((pad + "// with-arena\n" + xar_render_stmts(cbody, mode, lvl, env, stbl, lang, None)), acc)))

# Emit the target exception boundary with its return-value handling.
# local
def xar_render_stmt_catch_return(args, mode, lvl: int, env, stbl, lang: str, acc: XarStrlist) -> str:
    pad = xar_lang_indent(lang, lvl)
    cbody = ([None] if (args is None) else args)
    bstr = xar_render_stmts(cbody, mode, al_wrap((lvl + 1)), env, stbl, lang, None)
    s = ((pad + "try:\n" + bstr + pad + "except ReturnVal as _rv:\n" + xar_indent(al_wrap((lvl + 1))) + ("return _rv.value\n" if al_equal(mode, "ret") else ("result = _rv.value\n" if al_equal(mode, "result") else "_rv.value\n"))) if al_equal(lang, "py") else ((pad + "try {\n" + bstr + pad + "} catch (_rv) {\n" + xar_indent2(al_wrap((lvl + 1))) + ("return _rv;\n" if al_equal(mode, "ret") else "void _rv;\n") + pad + "}\n") if al_truthy(xar_str_eq2(lang, "js", "ts")) else (pad + "catch_return(|| {\n" + bstr + pad + "})\n")))
    return bytes_concat(reverse(cons(s, acc)))

# Render statement sequences, flattening tail bindings and sequencing in constant stack space.
def xar_render_stmts(stmts, mode, lvl, env, stbl, lang, acc):
    if (not pairp(stmts)):
        return bytes_concat(reverse(cons(xar_emit_pass(mode, lvl, lang), acc)))
    else:
        cur = head(stmts)
        rem = tail(stmts)
        if pairp(rem):
            s1 = (
                (
                    lambda pad:
                        (pad + "{\n" + xar_render_stmts([cur], "void", al_wrap((lvl + 1)), env, stbl, lang, None) + pad + "}\n")
                )(xar_lang_indent(lang, lvl))
                if ((not al_equal(lang, "py")) and al_truthy(xar_stmt_needs_block_p(cur, None)))
                else xar_render_stmts([cur], "void", lvl, env, stbl, lang, None)
            )
            return xar_render_stmts(rem, mode, lvl, env, stbl, lang, cons(s1, acc))
        elif (pairp(cur) and symbolp(head(cur))):
            hn = str(head(cur))
            args = tail(cur)
            if al_equal(hn, "progn"):
                if (args is None):
                    return bytes_concat(reverse(cons(xar_emit_pass(mode, lvl, lang), acc)))
                else:
                    return xar_render_stmts(args, mode, lvl, env, stbl, lang, acc)
            elif al_equal(hn, "with-arena"):
                return xar_render_stmt_arena(args, mode, lvl, env, stbl, lang, acc)
            elif (al_truthy(xar_str_eq2(hn, "let", "par-let")) and pairp(args)):
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                is_par = al_equal(hn, "par-let")
                pad = xar_lang_indent(lang, lvl)
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_render_stmts(body, mode, lvl, env, stbl, lang, acc)
                else:
                    dedup = True
                    pbnds, env2 = xar_let_prep_loop(bnds, env, env, stbl, lang, dedup, None)
                    cmt = (
                        (pad + ("# par-let\n" if al_equal(lang, "py") else "// par-let\n"))
                        if al_truthy(is_par)
                        else ""
                    )
                    bstr = (cmt + xar_emit_let_bnds(pbnds, lvl, lang, None))
                    stbl2 = xar_t15_pjtr_let_tys(stbl, bnds, None, env, lang)
                    return xar_render_stmts(body, mode, lvl, env2, stbl2, lang, cons(bstr, acc))
            elif (al_equal(hn, "let*") and pairp(args)):
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_render_stmts(body, mode, lvl, env, stbl, lang, acc)
                else:
                    env2, bstr = xar_letstar_emit_loop(bnds, lvl, env, stbl, lang, None)
                    stbl2 = xar_t15_pjtr_let_tys(stbl, bnds, True, env, lang)
                    return xar_render_stmts(body, mode, lvl, env2, stbl2, lang, cons(bstr, acc))
            elif (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) and pairp(args) and pairp(tail(args))):
                vars = head(args)
                prod = head(tail(args))
                body = ([None] if (tail(tail(args)) is None) else tail(tail(args)))
                env2, bstr = xar_emit_mvlet(vars, prod, lvl, env, stbl, lang)
                stbl2 = xar_t15_pjtr_mvlet_tys(stbl, vars, prod, lang)
                return xar_render_stmts(body, mode, lvl, env2, stbl2, lang, cons(bstr, acc))
            elif al_equal(hn, "if"):
                n = xar_proper_list_len(args)
                if (n < 2):
                    return bytes_concat(reverse(cons(xar_emit_pass(mode, lvl, lang), acc)))
                else:
                    tst = head(args)
                    thn = head(tail(args))
                    els = (head(tail(tail(args))) if (n >= 3) else None)
                    s = xar_render_if_chain(tst, thn, els, mode, lvl, env, stbl, lang, True, None)
                    return bytes_concat(reverse(cons(s, acc)))
            elif al_equal(hn, "cond"):
                s = xar_render_cond_chain(args, mode, lvl, env, stbl, lang, True, None)
                return bytes_concat(reverse(cons(s, acc)))
            elif al_equal(hn, "->>"):
                return xar_render_stmts([xar_desugar_thread(args, env)], mode, lvl, env, stbl, lang, acc)
            elif (al_equal(hn, "case") and pairp(args)):
                s = xar_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl, lang)
                return bytes_concat(reverse(cons(s, acc)))
            elif (al_equal(hn, "match") and pairp(args)):
                s = xar_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl, lang)
                return bytes_concat(reverse(cons(s, acc)))
            elif (al_equal(hn, "recv-match") and pairp(args)):
                s = xar_render_recv_match_stmt(args, mode, lvl, env, stbl, lang)
                return bytes_concat(reverse(cons(s, acc)))
            elif al_equal(hn, "error"):
                pad = xar_lang_indent(lang, lvl)
                vals = xar_render_expr_list(args, env, stbl, lang, None)
                arg_s = ("\"error\"" if (vals is None) else string_join(vals, ", "))
                line = ((pad + "raise RuntimeError(" + arg_s + ")\n") if al_equal(lang, "py") else ((pad + "throw new Error(" + arg_s + ");\n") if al_truthy(xar_str_eq2(lang, "js", "ts")) else (pad + "panic!(\"{}\", " + al_list_head_or(vals, "\"error\"") + ");\n")))
                return bytes_concat(reverse(cons(line, acc)))
            elif al_equal(hn, "catch-return"):
                return xar_render_stmt_catch_return(args, mode, lvl, env, stbl, lang, acc)
            elif al_equal(hn, "return-val"):
                pad = xar_lang_indent(lang, lvl)
                vstr = (xar_lit_nil(lang) if (args is None) else xar_render_expr(head(args), env, stbl, lang))
                line = ((pad + "raise ReturnVal(" + vstr + ")\n") if al_equal(lang, "py") else ((pad + "throw " + vstr + ";\n") if al_truthy(xar_str_eq2(lang, "js", "ts")) else (pad + "return " + vstr + ";\n")))
                return bytes_concat(reverse(cons(line, acc)))
            elif al_equal(hn, "values"):
                vals = xar_render_expr_list(args, env, stbl, lang, None)
                vstr = (head(vals) if al_num_eq(xar_proper_list_len(vals), 1) else (("[" + string_join(vals, ", ") + "]") if al_truthy(xar_str_eq2(lang, "js", "ts")) else ("()" if al_num_eq(xar_proper_list_len(vals), 0) else ("(" + string_join(vals, ", ") + ")"))))
                return bytes_concat(reverse(cons(xar_emit_ret_str(vstr, mode, lvl, lang), acc)))
            elif ((xar_env_rmap(env).get(hn) is None) and al_truthy(xar_monadic_form_p(cur))):
                return xar_render_monadic_stmt(cur, mode, lvl, env, stbl, lang, acc)
            else:
                estr = xar_render_expr(cur, env, stbl, lang)
                return bytes_concat(reverse(cons(xar_emit_ret_str(estr, mode, lvl, lang), acc)))
        else:
            estr = xar_render_expr(cur, env, stbl, lang)
            return bytes_concat(reverse(cons(xar_emit_ret_str(estr, mode, lvl, lang), acc)))

# Unwrap a typed `&rest` annotation to the per-element type every target's variadic syntax expects:
# a bare type alias is expanded first (so `(type Ids (list i64))` yields `i64`, never `Vec<Ids>`),
# `(list T)`, `(vec T)`, and `(pvec T)` yield `T`, and a bare or empty sequence annotation yields
# `any` so the element type is never wrapped in a sequence twice.
def xar_rest_elem_ty(ty, env, stbl):
    ety = xar_expand_ty_alias(ty, env, stbl, 8)
    if (symbolp(ety) and
        al_truthy((
            lambda nm:
                (
                    al_equal(nm, "list") or
                    (al_equal(nm, "vec") or (al_equal(nm, "vector") or al_equal(nm, "pvec")))
                )
        )(string_downcase(str(ety))))):
        return sym("any")
    elif (pairp(ety) and
        symbolp(head(ety)) and
        al_truthy(xar_proper_list_p(ety)) and
        al_truthy((
            lambda hn:
                (al_equal(hn, "list") or (al_equal(hn, "vec") or al_equal(hn, "pvec")))
        )(string_downcase(str(head(ety)))))):
        if pairp(tail(ety)):
            return head(tail(ety))
        else:
            return sym("any")
    else:
        return ty

# Bind function parameters in lexical scope while collecting rendered types, `&rest`/dotted
# variadic flags, parameter refinement predicates, and `!unique` notes.
def xar_bind_typed_params_rest(ps, is_macro, env, stbl, lang, acc_n, acc_t, acc_p, acc_u):
    kw = xar_env_kw(env)
    if (ps is None):
        return (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    elif (pairp(ps) and symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
        if pairp(tail(ps)):
            sym_2, has_ty, ty, has_pred, pred = xar_split_typed_param(head(tail(ps)))
            nm, env2 = xar_env_alloc_wild(sym_2, env, lang, True)
            stbl_r = (xar_stbl_rust_dyn(stbl, lang) if al_equal(lang, "rust") else stbl)
            tys = (
                xar_render_type_in(xar_rest_elem_ty(ty, env, stbl), lang, kw, env, stbl_r)
                if al_truthy(has_ty)
                else None
            )
            nacc_p = (cons(pred, acc_p) if al_truthy(has_pred) else acc_p)
            nacc_u = (
                cons((nm + ": " + str(ty)), acc_u)
                if (al_truthy(has_ty) and al_truthy(xar_ty_is_unique_p(ty)))
                else acc_u
            )
            return (reverse(cons(nm, acc_n)), reverse(cons(tys, acc_t)), True, reverse(nacc_p), reverse(nacc_u), env2)
        else:
            return (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    elif pairp(ps):
        sym_2, has_ty, ty, has_pred, pred = xar_split_typed_param(head(ps))
        nm, env2 = xar_env_alloc_wild(sym_2, env, lang, True)
        tys = (xar_t21_bor_view(ty, lang, kw, env, stbl) if al_truthy(has_ty) else None)
        nacc_p = (cons(pred, acc_p) if al_truthy(has_pred) else acc_p)
        nacc_u = (
            cons((nm + ": " + str(ty)), acc_u)
            if (al_truthy(has_ty) and al_truthy(xar_ty_is_unique_p(ty)))
            else acc_u
        )
        return xar_bind_typed_params_rest(tail(ps), is_macro, env2, stbl, lang, cons(nm, acc_n), cons(tys, acc_t), nacc_p, nacc_u)
    elif symbolp(ps):
        nm, env2 = xar_env_alloc_wild(ps, env, lang, True)
        return (reverse(cons(nm, acc_n)), reverse(cons(None, acc_t)), is_macro, reverse(acc_p), reverse(acc_u), env2)
    else:
        return (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)

# Bind function parameters and return `(values param-names param-types has-rest new-env)` without
# refinement or uniqueness lists (non-macro).
def xar_bind_typed_params_loop(ps, env, stbl, lang, acc_n, acc_t):
    nms, tys, has_rest, _ps, _us, env2 = xar_bind_typed_params_rest(ps, None, env, stbl, lang, acc_n, acc_t, None, None)
    return (nms, tys, has_rest, env2)

# Bind parameter names and variadic rest flag in lexical scope, discarding type annotations (used for
# untyped lambdas).
def xar_bind_params(ps, env, stbl, lang):
    nms, _tys, has_rest, env2 = xar_bind_typed_params_loop(ps, env, stbl, lang, None, None)
    return (nms, has_rest, env2)

# Format Python function parameters, emitting `*name` for trailing `&rest` params and `: Type` where
# annotated.
def xar_fmt_py_params_ex(pnames, ptypes, has_rest, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        pfx = ("*" if (al_truthy(has_rest) and (tail(pnames) is None)) else "")
        entry = ((pfx + nm) if (ty is None) else (pfx + nm + ": " + ty))
        return xar_fmt_py_params_ex(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))

# Format JavaScript function parameters, emitting `...name` for a trailing `&rest` parameter.
def xar_fmt_js_params(pnames, has_rest, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        entry = (("..." + nm) if (al_truthy(has_rest) and (tail(pnames) is None)) else nm)
        return xar_fmt_js_params(tail(pnames), has_rest, cons(entry, acc))

# Format TypeScript function parameters, emitting `...name: readonly T[]` for trailing `&rest` params
# and defaulting untyped params to `unknown`.
def xar_fmt_ts_params_ex(pnames, ptypes, has_rest, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        et = ("unknown" if (ty is None) else ty)
        is_rest = (al_bool((tail(pnames) is None)) if al_truthy(has_rest) else None)
        entry = (
            (
                lambda arr:
                    ("..." + nm + ": " + arr)
            )((
                    ("readonly (" + et + ")[]")
                    if (al_truthy(xar_str_contains_p(et, "=>")) or
                        al_truthy(xar_str_contains_p(et, " | ")) or
                        ((al_len(et) >= 9) and al_equal(al_sub(et, 0, 9), "readonly ")))
                    else ("readonly " + et + "[]")
                ))
            if al_truthy(is_rest)
            else (nm + ": " + et)
        )
        return xar_fmt_ts_params_ex(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))

# Format TypeScript function parameters, defaulting untyped parameters to `unknown`.
def xar_fmt_ts_params(pnames, ptypes, acc):
    return xar_fmt_ts_params_ex(pnames, ptypes, None, acc)

# Format Rust function parameters, wrapping typed `&rest` params in `Vec<T>` and defaulting untyped
# parameters to `Val`.
def xar_fmt_rust_params_ex(pnames, ptypes, has_rest, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        is_rest = (al_bool((tail(pnames) is None)) if al_truthy(has_rest) else None)
        rt = ("Val" if (ty is None) else (("Vec<" + ty + ">") if al_truthy(is_rest) else ty))
        return xar_fmt_rust_params_ex(tail(pnames), tail(ptypes), has_rest, cons((nm + ": " + rt), acc))

# Extend a function's lexical scope with `result -> result` so `(ensures ...)` postconditions
# reference the captured return value.
def xar_make_ens_env(env, lang):
    rmap = xar_env_rmap(env)
    used = xar_env_used(env)
    kw = xar_env_kw(env)
    return [
        map_put(rmap, "result", "result"),
        map_put(used, "result", True),
        kw,
        xar_env_curmod(env),
        xar_env_aliases(env),
        xar_env_unqual(env)
    ]

# Copy key/value entries from a map into a module-context map under a given key prefix (`__al_` or
# `__uq_`).
def xar_ctx_add_kv_loop(m, pfx, ks, acc):
    if (ks is None):
        return acc
    else:
        return xar_ctx_add_kv_loop(m, pfx, tail(ks), map_put(acc, (pfx + head(ks)), m.get(head(ks))))

# Project the module, alias, and unqualified-import fields of a render environment into the flat map
# format expected by type-context lookups.
def xar_env_to_mod_ctx(env):
    if (env is None):
        return {}
    else:
        cm = xar_env_curmod(env)
        al = xar_env_aliases(env)
        uq = xar_env_unqual(env)
        c0 = ({} if (cm is None) else map_put({}, "__curmod", cm))
        c1 = (c0 if (al is None) else xar_ctx_add_kv_loop(al, "__al_", map_keys(al), c0))
        if (uq is None):
            return c1
        else:
            return xar_ctx_add_kv_loop(uq, "__uq_", map_keys(uq), c1)

# Register explicitly listed `:only` symbols from an `(import ...)` in the unqualified-import lookup
# map.
def xar_env_add_only(uq, tm, xs):
    if (xs is None):
        return uq
    elif pairp(xs):
        return xar_env_add_only((map_put(uq, string_downcase(str(head(xs))), tm) if symbolp(head(xs)) else uq), tm, tail(xs))
    else:
        return uq

# Tail-recursively map a list of lowercased member names to their defining inline module.
def xar_env_add_keys(uq, tm, ks):
    if (ks is None):
        return uq
    else:
        return xar_env_add_keys(map_put(uq, head(ks), tm), tm, tail(ks))

# Reserve sanitized imported identifier names in the `used` set so local variables do not collide
# with imported symbols.
def xar_add_used_idents(ks, lang, kw, used):
    if (ks is None):
        return used
    else:
        return xar_add_used_idents(tail(ks), lang, kw, map_put(used, xar_sanitize_ident(head(ks), lang, kw), True))

# Bind disambiguated TypeScript external `:only` imported symbols in `rmap` when hoisted aliases
# needed a `_2` suffix to avoid colliding with another external import or inline module root.
def xar_ts_bind_only_rmap(onlys, tm, kw, stbl, rmap):
    if (not pairp(onlys)):
        return rmap
    else:
        s = head(onlys)
        if symbolp(s):
            raw = str(s)
            san = xar_sanitize_ident(raw, "ts", kw)
            chosen = (san if (stbl is None) else al_map_get_or(stbl, ("__ts_ext_only_" + tm + ":" + san), san))
            rm1 = (rmap if al_equal(chosen, san) else map_put(rmap, raw, chosen))
            return xar_ts_bind_only_rmap(tail(onlys), tm, kw, stbl, rm1)
        else:
            return xar_ts_bind_only_rmap(tail(onlys), tm, kw, stbl, rmap)

# Apply an `(import ...)` form to the lexical scope environment, updating aliases, unqualified
# imports, disambiguated TypeScript external import bindings, and reserved `used` names.
def xar_env_apply_import(env, f, stbl, lang):
    if (not (pairp(tail(f)) and symbolp(head(tail(f))))):
        return env
    else:
        tm = string_downcase(str(head(tail(f))))
        has_al, alias, has_on, onlys = xar_parse_import_opts(tail(tail(f)), None, None, None, None)
        apfx = (string_downcase(str(alias)) if al_truthy(has_al) else tm)
        kw = xar_env_kw(env)
        al0 = xar_env_aliases(env)
        al1a = map_put(({} if (al0 is None) else al0), apfx, tm)
        is_ts_ext = (al_equal(lang, "ts") and al_bool((not al_truthy(xar_inline_mod_p(tm, stbl)))))
        has_only_l = (
            (al_bool((not (onlys is None))) if al_truthy(xar_proper_list_p(onlys)) else None)
            if al_truthy(has_on)
            else None
        )
        al1 = (
            (
                lambda want_id:
                    (
                        lambda chosen:
                            map_put(al1a, ("__ts_alias_" + apfx), chosen)
                    )((
                            want_id
                            if (stbl is None)
                            else al_map_get_or(stbl, ("__ts_ext_id_" + tm + ":" + want_id), want_id)
                        ))
            )((
                    xar_sanitize_ident(str(alias), "ts", kw)
                    if al_truthy(has_al)
                    else xar_sanitize_ident(str(head(tail(f))), "ts", kw)
                ))
            if (al_truthy(is_ts_ext) and (not al_truthy(has_only_l)))
            else al1a
        )
        rm1 = (
            xar_ts_bind_only_rmap(onlys, tm, kw, stbl, xar_env_rmap(env))
            if (al_truthy(is_ts_ext) and al_truthy(has_only_l))
            else xar_env_rmap(env)
        )
        uq0 = (lambda m: ({} if (m is None) else m))(xar_env_unqual(env))
        uq1 = (xar_env_add_only(uq0, tm, onlys) if (al_truthy(has_on) and al_truthy(xar_proper_list_p(onlys))) else (uq0 if al_truthy(has_al) else (
            lambda exp_all:
                (
                    lambda exps:
                        (
                            xar_env_add_keys(uq0, tm, map_keys(exps))
                            if ((not al_truthy(exp_all)) and (not (exps is None)))
                            else (
                                lambda defs:
                                    (uq0 if (defs is None) else xar_env_add_keys(uq0, tm, map_keys(defs)))
                            )((None if (stbl is None) else stbl.get(("__mod_defs_" + tm))))
                        )
                )((None if (stbl is None) else stbl.get(("__mod_exps_" + tm))))
        )((None if (stbl is None) else stbl.get(("__mod_exp_all_" + tm))))))
        u1 = xar_add_used_idents(map_keys(uq1), lang, kw, xar_env_used(env))
        u2 = map_put(u1, xar_sanitize_ident(apfx, lang, kw), True)
        return [rm1, u2, kw, xar_env_curmod(env), al1, uq1]

# Render `(requires ...)` or `(ensures ...)` contract clauses as Python `assert` or Rust
# `debug_assert!` statements.
def xar_render_contract_asserts(exprs, kind, env, stbl, lang, acc):
    if (exprs is None):
        return bytes_concat(reverse(acc))
    else:
        es = xar_render_cond(head(exprs), env, stbl, lang)
        line = (
            ("    assert " + es + ", \"" + kind + "\"\n")
            if al_equal(lang, "py")
            else ("    debug_assert!(" + es + ");\n")
        )
        return xar_render_contract_asserts(tail(exprs), kind, env, stbl, lang, cons(line, acc))

# Format contract predicates as sanitized JSDoc `@requires` / `@ensures` tags for JS and TS.
def xar_jsdoc_contract_tags(exprs, tag, env, stbl, lang, acc):
    if (exprs is None):
        return reverse(acc)
    else:
        es = xar_sanitize_comment(xar_render_cond(head(exprs), env, stbl, lang), True)
        return xar_jsdoc_contract_tags(tail(exprs), tag, env, stbl, lang, cons(("@" + tag + " " + es), acc))

# Assemble a single-line JSDoc `/** ... */` block combining `@param` (with a `...` rest marker on a
# variadic tail), `@returns`, `@caps`, `@unique`, and contract tags.
def xar_js_jsdoc_tags(pnames, ptypes, has_ret, ret_ty, has_rest, extra_tags, acc):
    if (pnames is None):
        acc1 = xar_rev_append(extra_tags, acc)
        acc2 = (cons(("@returns {" + ret_ty + "}"), acc1) if al_truthy(has_ret) else acc1)
        if (acc2 is None):
            return ""
        else:
            return ("/** " + xar_sanitize_comment(string_join(reverse(acc2), " "), True) + " */\n")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        dots = ("..." if (al_truthy(has_rest) and (tail(pnames) is None)) else "")
        return xar_js_jsdoc_tags(tail(pnames), tail(ptypes), has_ret, ret_ty, has_rest, extra_tags, (acc if (ty is None) else cons(("@param {" + dots + ty + "} " + nm), acc)))

# Render `(decreases ...)` termination measures as indented comments at the top of a function body.
def xar_render_decreases_comments(decs, env, stbl, lang, acc):
    if (decs is None):
        return bytes_concat(reverse(acc))
    else:
        es = xar_sanitize_comment(xar_render_expr(head(decs), env, stbl, lang), None)
        pad = xar_lang_indent(lang, 1)
        cmt = ("# decreases: " if al_equal(lang, "py") else "// decreases: ")
        line = (pad + cmt + es + "\n")
        return xar_render_decreases_comments(tail(decs), env, stbl, lang, cons(line, acc))

# Render a function's static capability annotation (`!caps: ...`) as a preceding header comment for
# Python and Rust.
def xar_render_cap_comment(cap_s, lang):
    if ((cap_s is None) or al_num_eq(al_len(cap_s), 0)):
        return ""
    else:
        cmt = ("# " if al_equal(lang, "py") else "// ")
        clean = xar_sanitize_comment(cap_s, None)
        return (cmt + "!caps: " + clean + "\n")

# Render `!unique` ownership annotations on parameters and return types as a preceding header comment
# for Python and Rust.
def xar_render_uniq_comment(uniq_notes, lang):
    if (uniq_notes is None):
        return ""
    else:
        cmt = ("# " if al_equal(lang, "py") else "// ")
        return (cmt + "!unique: " + xar_sanitize_comment(string_join(uniq_notes, ", "), None) + "\n")

# Allocate function parameters cleanly without colliding with top-level `used` names, then merge
# top-level `used` back for the body, keeping the parameter env's own entries (including the
# `__xar_loc_*` shadow markers) so a parameter always masks a same-named global.
def xar_bind_defun_params_keep_used(params, is_macro, env0, stbl, lang):
    top_used = xar_env_used(env0)
    param_env0 = xar_env_with_used(env0, {})
    pnames, ptypes, has_rest, param_reqs, uniq_ps, env1_raw = xar_bind_typed_params_rest(params, is_macro, param_env0, stbl, lang, None, None, None, None)
    env1 = xar_env_with_used(
        env1_raw,
        xar_merge_used_loop(
            pnames,
            xar_merge_used_loop(xar_env_loc_marks(xar_env_used(env1_raw)), top_used)
        )
    )
    return (pnames, ptypes, has_rest, param_reqs, uniq_ps, env1)

# Render a `def`/`defun`/`def-`/`defun-local`/`defmacro` form with optional generic type parameters,
# effect parameters, gradual types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
# Extend a declaration's own type-parameter map with the enclosing scope's parameters (a
# parameterized impl's `A`, or a trait's type variable spelled `Self`), own parameters winning.
def xar_outer_tpset(otps, onames, kw, tpset):
    if (otps is None):
        return tpset
    else:
        nm = head(otps)
        base = ({} if (tpset is None) else tpset)
        return xar_outer_tpset(tail(otps), onames, kw, (
            base
            if (nm in base)
            else map_put(base, nm, al_map_get_or(({} if (onames is None) else onames), nm, xar_pascal_ident(nm, kw)))
        ))

# Render one definition. A symbol table carrying `__outer_tparams` (and optional `__outer_tp_names`)
# scopes and bounds those enclosing type parameters without declaring them on this definition.
def xar_render_defun_env_ex(form, is_local, is_macro, env0, stbl, lang):
    _fn_sym, fn_raw, tparams0 = xar_split_fn_hdr(head(tail(form)))
    tparams_all, evars = xar_partition_tparams(tparams0)
    lenvs = xar_t12_len_tparams(form, tparams_all)
    tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None)
    params = head(tail(tail(form)))
    rest = tail(tail(tail(form)))
    kw = xar_env_kw(env0)
    cm = xar_env_curmod(env0)
    cmap = xar_hdr_constraints(head(tail(form)))
    in_trait_impl = (al_bool((not (stbl is None))) and al_bool(("__in_trait_impl" in stbl)))
    base_fn0 = xar_sanitize_ident(fn_raw, lang, kw)
    base_fn = ("_wild" if (al_equal(lang, "rust") and al_equal(base_fn0, "_")) else base_fn0)
    fn_name = (
        xar_fix_ident_head((xar_mod_flat_pfx(cm, lang, kw) + "__" + base_fn), kw)
        if ((not (cm is None)) and al_truthy(xar_str_eq2(lang, "py", "js")))
        else base_fn
    )
    mod_ctx = xar_env_to_mod_ctx(env0)
    tvars, tpset0 = xar_disambig_tparams(tparams, kw, None)
    outer = (None if (stbl is None) else stbl.get("__outer_tparams"))
    otps = xar_tparam_strs(outer, None)
    onames = (None if (stbl is None) else stbl.get("__outer_tp_names"))
    tpset = xar_t12_tpset_with_lens(xar_outer_tpset(otps, onames, kw, tpset0), lenvs)
    stbl_in = (stbl if (outer is None) else map_del(map_del(stbl, "__outer_tparams"), "__outer_tp_names"))
    evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
    bounds = xar_tparam_bounds(tparams, cmap, None)
    has_bounds = xar_any_bounds_p(bounds)
    all_tps = xar_append_fast(otps, tparams)
    all_bounds = xar_tparam_bounds(all_tps, xar_hdr_constraints_loop(outer, cmap), None)
    has_all_bounds = xar_any_bounds_p(all_bounds)
    bnote = (xar_bounds_note_in(tvars, bounds, env0, stbl, kw, lang, None) if al_truthy(has_bounds) else "")
    stbl_tp0 = xar_stbl_with_evset(xar_stbl_with_tpset(stbl_in, tpset), evset)
    stbl_tp1 = (
        xar_stbl_with_bounds_in(stbl_tp0, env0, all_tps, all_bounds, tpset)
        if al_truthy(has_all_bounds)
        else stbl_tp0
    )
    stbl_tp2 = xar_t18_rust_fn_types(lang, rest, has_all_bounds, stbl_tp1, params)
    tgen_py0 = xar_py_tgen(tvars, bounds, env0, stbl, kw, None)
    tgen_ts0 = xar_br_tgen(tvars, bounds, env0, stbl, kw, "ts", None)
    tgen_rs = xar_br_tgen(tvars, bounds, env0, stbl, kw, "rust", None)
    req_cmt = (
        ("# requires: " + xar_sanitize_comment(bnote, True) + "\n")
        if (al_truthy(has_bounds) and al_equal(lang, "py") and al_truthy(xar_multi_bound_p(bounds)))
        else ""
    )
    tmpl_acc0 = (
        None
        if (tvars is None)
        else (
            lambda base:
                (
                    xar_append_fast(base, [("@requires " + xar_sanitize_comment(bnote, True))])
                    if (al_len(bnote) > 0)
                    else base
                )
        )([("@template " + string_join(tvars, ", "))])
    )
    tgen_py, tgen_ts, w_ps, w_docs, rs_where, stbl_tp = xar_t15_pjtr_defun_where(
    head(tail(form)),
    params,
    env0,
    stbl_tp2,
    lang,
    kw,
    tgen_py0,
    tgen_ts0,
    tpset
)
    tgen_br = (tgen_rs if al_equal(lang, "rust") else tgen_ts)
    tmpl_acc = xar_append_fast(tmpl_acc0, w_docs)
    has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body = xar_split_defun_parts_ev(rest, evset)
    ret_ty_expr, has_rpred, rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
    pnames, ptypes, has_rest, param_reqs, uniq_ps, env1 = xar_bind_defun_params_keep_used(params, is_macro, env0, stbl_tp, lang)
    reqs = xar_append_fast(param_reqs, reqs0)
    ens = (cons(rpred, ens0) if al_truthy(has_rpred) else ens0)
    ret_ty = (xar_render_type_in(ret_ty_expr, lang, kw, env1, stbl_tp) if al_truthy(has_ret) else None)
    uniq_all = (
        xar_append_fast(uniq_ps, [("-> " + str(ret_ty_expr))])
        if (al_truthy(has_ret) and al_truthy(xar_ty_is_unique_p(ret_ty_expr)))
        else uniq_ps
    )
    cap_s = (xar_fmt_cap_spec(cap_spec) if al_truthy(has_cap) else (string_join(evars, " ") if (not (evars is None)) else None))
    cap_tag = (None if (cap_s is None) else [("@caps " + xar_sanitize_comment(cap_s, True))])
    uniq_tag = (
        None
        if (uniq_all is None)
        else [("@unique " + xar_sanitize_comment(string_join(uniq_all, ", "), True))]
    )
    ens_env = xar_make_ens_env(env1, lang)
    dec_s = xar_render_decreases_comments(decs, env1, stbl_tp, lang, None)
    pstr0 = (xar_fmt_py_params_ex(pnames, ptypes, has_rest, None) if al_equal(lang, "py") else (xar_fmt_ts_params_ex(pnames, ptypes, has_rest, None) if al_equal(lang, "ts") else (xar_fmt_rust_params_ex(pnames, ptypes, has_rest, None) if al_equal(lang, "rust") else xar_fmt_js_params(pnames, has_rest, None))))
    pstr = xar_t15_pjtr_prepend_params(w_ps, pstr0)
    loc_cmt = ("" if al_truthy(in_trait_impl) else (("# macro\n" if al_equal(lang, "py") else "// macro\n") if al_truthy(is_macro) else (("# local\n" if al_equal(lang, "py") else "// local\n") if al_truthy(is_local) else "")))
    if al_equal(lang, "py"):
        cap_cmt = xar_render_cap_comment(cap_s, "py")
        uniq_cmt = xar_render_uniq_comment(uniq_all, "py")
        ret_ann = ((" -> " + ret_ty) if al_truthy(has_ret) else "")
        req_s = xar_render_contract_asserts(reqs, "requires", env1, stbl_tp, "py", None)
        bstr = (
            xar_render_stmts(body, "ret", 1, env1, stbl_tp, "py", None)
            if (ens is None)
            else (xar_render_stmts(body, "result", 1, env1, stbl_tp, "py", None) + xar_render_contract_asserts(ens, "ensures", ens_env, stbl_tp, "py", None) + "    return result\n")
        )
        return (loc_cmt + req_cmt + cap_cmt + uniq_cmt + "def " + fn_name + tgen_py + "(" + pstr + ")" + ret_ann + ":\n" + dec_s + req_s + bstr + "\n")
    elif al_equal(lang, "js"):
        ctags = xar_append_fast(
            cap_tag,
            xar_append_fast(
                uniq_tag,
                xar_append_fast(
                    xar_jsdoc_contract_tags(reqs, "requires", env1, stbl_tp, "js", None),
                    xar_jsdoc_contract_tags(ens, "ensures", ens_env, stbl_tp, "js", None)
                )
            )
        )
        jsdoc = xar_js_jsdoc_tags(pnames, ptypes, has_ret, ret_ty, has_rest, ctags, tmpl_acc)
        bstr = xar_render_stmts(body, "ret", 1, env1, stbl_tp, lang, None)
        return (loc_cmt + jsdoc + "function " + fn_name + "(" + pstr + ") {\n" + dec_s + bstr + "}\n\n")
    elif al_equal(lang, "ts"):
        exp2 = ("" if (al_truthy(is_local) or al_truthy(in_trait_impl)) else "export ")
        ret_ann = (ret_ty if al_truthy(has_ret) else "unknown")
        ctags = xar_append_fast(
            cap_tag,
            xar_append_fast(
                uniq_tag,
                xar_append_fast(
                    xar_jsdoc_contract_tags(reqs, "requires", env1, stbl_tp, "ts", None),
                    xar_jsdoc_contract_tags(ens, "ensures", ens_env, stbl_tp, "ts", None)
                )
            )
        )
        jsdoc = (
            ""
            if (ctags is None)
            else ("/** " + xar_sanitize_comment(string_join(ctags, " "), True) + " */\n")
        )
        bstr = xar_render_stmts(body, "ret", 1, env1, stbl_tp, lang, None)
        return (loc_cmt + jsdoc + exp2 + "function " + fn_name + tgen_br + "(" + pstr + "): " + ret_ann + " {\n" + dec_s + bstr + "}\n\n")
    else:
        stbl_rs = xar_t21_rust_bor_vars(params, stbl_tp)
        cap_cmt = xar_render_cap_comment(cap_s, "rust")
        uniq_cmt = xar_render_uniq_comment(uniq_all, "rust")
        pub = ("" if (al_truthy(is_local) or al_truthy(in_trait_impl)) else "pub ")
        ret_ann = (ret_ty if al_truthy(has_ret) else "Val")
        req_s = xar_render_contract_asserts(reqs, "requires", env1, stbl_rs, "rust", None)
        bstr = (
            xar_render_stmts(body, "ret", 1, env1, stbl_rs, "rust", None)
            if (ens is None)
            else (
                lambda res_bind:
                    (res_bind + xar_render_contract_asserts(ens, "ensures", ens_env, stbl_rs, "rust", None) + "    result\n")
            )((
                    ("    let result = " + xar_indent_cont(xar_render_expr(head(body), env1, stbl_rs, "rust"), "    ") + ";\n")
                    if (tail(body) is None)
                    else ("    let result = {\n" + xar_render_stmts(body, "ret", 2, env1, stbl_rs, "rust", None) + "    };\n")
                ))
        )
        return (loc_cmt + req_cmt + cap_cmt + uniq_cmt + pub + "fn " + fn_name + tgen_br + "(" + pstr + ") -> " + ret_ann + rs_where + " {\n" + dec_s + req_s + bstr + "}\n\n")

# Render a `def`/`defun`/`def-`/`defun-local` form with optional generic type parameters, gradual
# types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
def xar_render_defun_env(form, is_local, env0, stbl, lang):
    return xar_render_defun_env_ex(form, is_local, None, env0, stbl, lang)

# Sanitize struct/variant field names and render their optional gradual types within the active
# scope.
def xar_prep_struct_fields_in(fields, env, stbl, lang, kw, acc_n, acc_t):
    if (not pairp(fields)):
        return (reverse(acc_n), reverse(acc_t))
    else:
        fsym, has_ty, ty = xar_split_typed_item(head(fields))
        fnm = xar_sanitize_ident(str(fsym), lang, kw)
        fty = (xar_render_type_in(ty, lang, kw, env, stbl) if al_truthy(has_ty) else None)
        return xar_prep_struct_fields_in(tail(fields), env, stbl, lang, kw, cons(fnm, acc_n), cons(fty, acc_t))

# Convert generic type-parameter names into keyword-safe PascalCase identifiers (e.g. `a` -> `A`).
def xar_pascal_tparams(tparams, kw, acc):
    if (tparams is None):
        return reverse(acc)
    else:
        return xar_pascal_tparams(tail(tparams), kw, cons(xar_pascal_ident(head(tparams), kw), acc))

# Render a `struct`/`defstruct` declaration as a frozen Python dataclass, frozen JS class, TS
# interface, or Rust struct plus its `make_*` constructor.
def xar_render_defstruct_env(form, env, stbl, lang):
    _ssym, sname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    cname = xar_lookup_pascal_in(sname_raw, env, stbl, kw, lang)
    tvars, tpset = xar_disambig_tparams(tparams, kw, None)
    stbl_tp = xar_stbl_rust_dyn(xar_stbl_with_hdr_params(stbl, tpset, tparams), lang)
    tgen_py = ("" if (tvars is None) else ("(Generic[" + string_join(tvars, ", ") + "])"))
    tgen_br = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
    fields = xar_struct_fields_ctx(form, stbl_tp, ({} if (tpset is None) else tpset), xar_env_to_mod_ctx(env))
    fnames, ftypes = xar_prep_struct_fields_in(fields, env, stbl_tp, lang, kw, None, None)
    if al_equal(lang, "py"):
        flines = (
            "    pass\n"
            if (fnames is None)
            else xar_pjtr_m_fmt_fields(fnames, ftypes, "object", "    ", "\n", "", None)
        )
        return ("@dataclass(frozen=True)\nclass " + cname + tgen_py + ":\n" + flines + "\n")
    elif al_equal(lang, "js"):
        tmpl = ("" if (tvars is None) else ("/** @template " + string_join(tvars, ", ") + " */\n"))
        args = string_join(fnames, ", ")
        assigns = xar_js_struct_assigns(fnames, None)
        return (tmpl + "class " + cname + " {\n  constructor(" + args + ") {\n" + assigns + "    Object.freeze(this);\n  }\n}\n\n")
    elif al_equal(lang, "ts"):
        flines = xar_pjtr_m_fmt_fields(fnames, ftypes, "unknown", "  readonly ", ";\n", "", None)
        return ("export interface " + cname + tgen_br + " {\n" + flines + "}\n\n")
    else:
        flines = xar_pjtr_m_fmt_fields(fnames, ftypes, "Val", "    pub ", ",\n", "", None)
        return (xar_t18b_rust_struct_derive(form, env, stbl) + "pub struct " + cname + tgen_br + " {\n" + flines + "}\n\n" + xar_rust_struct_ctor(sname_raw, cname, tgen_br, fnames, ftypes, env, kw))

# Emit the Rust `make_*` struct constructor (the counterpart of the Go and Erlang ones) so rendered
# `(make-X ...)` calls resolve, skipping it when the program defines that function itself.
def xar_rust_struct_ctor(sname_raw, cname, tgen, fnames, ftypes, env, kw):
    make_raw = ("make-" + sname_raw)
    if (not (xar_env_rmap(env).get(make_raw) is None)):
        return ""
    else:
        return ("pub fn " + xar_sanitize_ident(make_raw, "rust", kw) + tgen + "(" + xar_pjtr_m_fmt_fields(fnames, ftypes, "Val", "", "", ", ", None) + ") -> " + cname + tgen + " {\n" + "    " + cname + " {" + ("" if (fnames is None) else (" " + string_join(fnames, ", ") + " ")) + "}\n}\n\n")

# Scoped symbol table and rendered spelling of a trait's type variable: inside a Rust trait it is
# `Self`, every other target binds it to a PascalCase type parameter. Keep top-level `(fn ...)`
# parameters as `impl Fn(...)` in Rust so trait declarations match their `impl` blocks.
def xar_trait_tp_stbl(tyvar, lang, kw, stbl):
    if al_equal(tyvar, ""):
        return (stbl, "")
    else:
        tv = ("Self" if al_equal(lang, "rust") else xar_pascal_ident(tyvar, kw))
        return (xar_stbl_with_tpset(stbl, map_put({}, tyvar, tv)), tv)

