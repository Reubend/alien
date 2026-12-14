// [Alien pure view (rust) | 98 fns, 0 structs | 0 effectful]
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;
pub fn al_int_add(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_add(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_sub(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_sub(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_mul(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_mul(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,
// as Alien raises a type error.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum AlienNum {
    Int(AlienInt),
    F64(f64),
}
impl From<i32> for AlienNum {
    fn from(x: i32) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i64> for AlienNum {
    fn from(x: i64) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i128> for AlienNum {
    fn from(x: i128) -> Self {
        AlienNum::Int(x)
    }
}
impl From<f64> for AlienNum {
    fn from(x: f64) -> Self {
        AlienNum::F64(x)
    }
}
impl PartialOrd for AlienNum {
    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {
        match (self, o) {
            (AlienNum::Int(a), AlienNum::Int(b)) => a.partial_cmp(b),
            (AlienNum::F64(a), AlienNum::F64(b)) => a.partial_cmp(b),
            _ => panic!("Alien num comparison: cannot mix int and f64"),
        }
    }
}
impl std::fmt::Display for AlienNum {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            AlienNum::Int(v) => write!(f, "{}", v),
            AlienNum::F64(v) => write!(f, "{:?}", v),
        }
    }
}
pub fn al_num_from<T: Into<AlienNum>>(x: T) -> AlienNum {
    x.into()
}
pub fn al_num_arith(a: AlienNum, b: AlienNum, op: char) -> AlienNum {
    match (a, b) {
        (AlienNum::Int(x), AlienNum::Int(y)) => AlienNum::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),
        (AlienNum::F64(x), AlienNum::F64(y)) => AlienNum::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),
        _ => panic!("Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)"),
    }
}
pub fn al_num_add(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '+')
}
impl std::ops::Add for AlienNum {
    type Output = AlienNum;
    fn add(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '+')
    }
}
pub fn al_num_sub(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '-')
}
impl std::ops::Sub for AlienNum {
    type Output = AlienNum;
    fn sub(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '-')
    }
}
pub fn al_num_mul(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '*')
}
impl std::ops::Mul for AlienNum {
    type Output = AlienNum;
    fn mul(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '*')
    }
}

fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits
fn al_f64_fma(a: f64, b: f64, c: f64) -> f64 { f64::mul_add(a, b, c) }
fn al_f64_floor(x: f64) -> f64 { f64::floor(x) }
fn al_f64_ceil(x: f64) -> f64 { f64::ceil(x) }
fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }
fn al_f32_fma(a: f64, b: f64, c: f64) -> f64 {
    f32::mul_add(a as f32, b as f32, c as f32) as f64
}
fn al_f16_widen(h: i64) -> f64 {
    let sign = ((h as u64) & 0x8000) << 48;
    let exp = ((h as u64) >> 10) & 31;
    let mut frac = (h as u64) & 1023;
    if exp == 0 { return f64::from_bits(sign | ((frac as f64) / 16777216.0).to_bits()); }
    if exp == 31 && frac != 0 { frac |= 512; } // Quiet, preserving sign and payload.
    f64::from_bits(sign | ((if exp == 31 { 2047 } else { exp + 1008 }) << 52) | (frac << 42))
}
fn al_f16_narrow(x: f64) -> i64 {
    let bits = (x as f32).to_bits();
    let (sign, exp, frac) = ((bits >> 16) & 0x8000, (bits >> 23) & 255, bits & 0x7fffff);
    if exp == 255 && frac != 0 { return 0x7e00; }
    if exp >= 143 { return (sign | 0x7c00) as i64; }
    if exp < 102 { return sign as i64; }
    let (base, shift, mant) = if exp >= 113 { ((exp - 112) << 10, 13, frac) }
        else { (0, 126 - exp, frac | 0x800000) };
    // Add half minus one, plus the retained bit for ties-to-even.
    let rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;
    (sign | (base + rounded)) as i64
}

/// Emit the Python float bridge. FastTwoSum and round-to-odd leave only one binary32 rounding.
// local
fn xar_py_fpx_prelude(used: HashMap<Val, Val>) -> String {
    concat(if (used.contains_key("al_f32_fma") || used.contains_key("al_f16_narrow")) {
        concat("def al_round_f32(x):\n", "    import math, struct\n", "    try:\n        return struct.unpack('>f', struct.pack('>f', x))[0]\n", "    except OverflowError:\n        return math.copysign(math.inf, x)\n")
    } else {
        ""
    }, xar_pjtr_m_prelude(
        used,
        "al_f64_fma"(concat("def al_f64_fma(a, b, c):\n", "    from math import fma  # Python 3.13+; no unfused fallback.\n", "    return fma(a, b, c)\n")),
        "al_f64_floor"(concat("def al_f64_floor(x):\n", "    import math\n", "    return x if (not math.isfinite(x) or x == 0.0) else float(math.floor(x))\n")),
        "al_f64_ceil"(concat("def al_f64_ceil(x):\n", "    import math\n", "    if not math.isfinite(x) or x == 0.0: return x\n", "    r = float(math.ceil(x))\n", "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
        "al_f64_trunc"(concat("def al_f64_trunc(x):\n", "    import math\n", "    if not math.isfinite(x) or x == 0.0: return x\n", "    r = float(math.trunc(x))\n", "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
        "al_f32_fma"(concat("def al_f32_fma(a, b, c):\n", "    import math, struct\n", "    a, b, c = al_round_f32(a), al_round_f32(b), al_round_f32(c)\n", "    p = a * b  # The binary32 product is exact in binary64.\n", "    if abs(p) < abs(c): p, c = c, p\n", "    s = p + c\n", "    if not math.isfinite(s): return s\n", "    err = c - (s - p)  # FastTwoSum residual.\n", "    if err != 0 and struct.pack('>d', s)[-1] & 1 == 0:\n", "        s = math.nextafter(s, math.copysign(math.inf, err))\n", "    return al_round_f32(s)\n")),
        "al_f16_widen"(concat("def al_f16_widen(h):\n", "    import struct\n", "    sign, exp, frac = (h & 0x8000) << 48, (h >> 10) & 31, h & 1023\n", "    if exp == 0: return (-1.0 if sign else 1.0) * (frac * (2.0 ** -24))\n", "    if exp == 31 and frac: frac |= 512  # Quiet, preserving sign and payload.\n", "    bits = sign | ((2047 if exp == 31 else exp + 1008) << 52) | (frac << 42)\n", "    return struct.unpack('>d', struct.pack('>Q', bits))[0]\n")),
        "al_f16_narrow"(concat("def al_f16_narrow(x):\n", "    import math, struct\n", "    x = al_round_f32(x)\n", "    if math.isnan(x): return 0x7e00\n", "    try:\n        return int.from_bytes(struct.pack('>e', x), 'big')\n", "    except OverflowError:\n        return 0xfc00 if x < 0.0 else 0x7c00\n"))
    ))
}

/// Emit typed Rust helpers without relying on an unstable f16 type or casting a fused f64 result to f32.
// local
fn xar_rust_fpx_prelude(used: HashMap<Val, Val>) -> String {
    xar_pjtr_m_prelude(
        used,
        "al_f64_fma"("fn al_f64_fma(a: f64, b: f64, c: f64) -> f64 { f64::mul_add(a, b, c) }\n"),
        "al_f64_floor"("fn al_f64_floor(x: f64) -> f64 { f64::floor(x) }\n"),
        "al_f64_ceil"("fn al_f64_ceil(x: f64) -> f64 { f64::ceil(x) }\n"),
        "al_f64_trunc"("fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }\n"),
        "al_f32_fma"(concat("fn al_f32_fma(a: f64, b: f64, c: f64) -> f64 {\n", "    f32::mul_add(a as f32, b as f32, c as f32) as f64\n}\n")),
        "al_f16_widen"(concat("fn al_f16_widen(h: i64) -> f64 {\n", "    let sign = ((h as u64) & 0x8000) << 48;\n", "    let exp = ((h as u64) >> 10) & 31;\n", "    let mut frac = (h as u64) & 1023;\n", "    if exp == 0 { return f64::from_bits(sign | ((frac as f64) / 16777216.0).to_bits()); }\n", "    if exp == 31 && frac != 0 { frac |= 512; } // Quiet, preserving sign and payload.\n", "    f64::from_bits(sign | ((if exp == 31 { 2047 } else { exp + 1008 }) << 52) | (frac << 42))\n}\n")),
        "al_f16_narrow"(concat("fn al_f16_narrow(x: f64) -> i64 {\n", "    let bits = (x as f32).to_bits();\n", "    let (sign, exp, frac) = ((bits >> 16) & 0x8000, (bits >> 23) & 255, bits & 0x7fffff);\n", "    if exp == 255 && frac != 0 { return 0x7e00; }\n", "    if exp >= 143 { return (sign | 0x7c00) as i64; }\n", "    if exp < 102 { return sign as i64; }\n", "    let (base, shift, mant) = if exp >= 113 { ((exp - 112) << 10, 13, frac) }\n", "        else { (0, 126 - exp, frac | 0x800000) };\n", "    // Add half minus one, plus the retained bit for ties-to-even.\n", "    let rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n", "    (sign | (base + rounded)) as i64\n}\n"))
    )
}

/// Align exact signed significands as BigInts and round once to the requested format, including subnormals.
// local
fn xar_js_soft_fma(ts: bool) -> String {
    let num = (if al_truthy(&(ts)) { ": number" } else { "" });
    concat("function al_soft_fma(a", num, ", b", num, ", c", num, ", p", num, ", minExp", num, ")", num, " {\n", "  if (!Number.isFinite(a) || !Number.isFinite(b)) return a * b + c;\n", "  if (!Number.isFinite(c)) return c;\n", "  const view = new DataView(new ArrayBuffer(8));\n", "  function unpack(x", num, ")", (if al_truthy(&(ts)) { ": [bigint, number, boolean]" } else { "" }), " {\n", "    view.setFloat64(0, x);\n", "    const bits = view.getBigUint64(0), e = Number((bits >> 52n) & 2047n);\n", "    const negative = (bits >> 63n) !== 0n;\n", "    const m = (bits & ((1n << 52n) - 1n)) | (e === 0 ? 0n : 1n << 52n);\n", "    return [negative ? -m : m, Math.max(1, e) - 1075, negative];\n", "  }\n", "  const [am, ae, an] = unpack(a), [bm, be, bn] = unpack(b), [cm, ce, cn] = unpack(c);\n", "  const pe = ae + be, base = Math.min(pe, ce);\n", "  const sum = ((am * bm) << BigInt(pe - base)) + (cm << BigInt(ce - base));\n", "  if (sum === 0n) return an !== bn && cn ? -0 : 0;\n", "  const mag = sum < 0n ? -sum : sum;\n", "  const shift = Math.max(0, mag.toString(2).length - p, minExp - base);\n", "  let q = mag >> BigInt(shift);\n", "  if (shift > 0) {\n", "    const half = 1n << BigInt(shift - 1), rem = mag - (q << BigInt(shift));\n", "    if (rem > half || (rem === half && (q & 1n) !== 0n)) q += 1n;\n", "  }\n", "  const e = base + shift;\n", "  // Construct the scale exactly (including subnormal powers of two).\n", "  view.setBigUint64(0, e < -1022 ? 1n << BigInt(e + 1074) : BigInt(Math.min(e, 1024) + 1023) << 52n);\n", "  const rounded = Number(q) * view.getFloat64(0);\n", "  return sum < 0n ? -rounded : rounded;\n", "}\n")
}

/// Emit JS/TS wrappers over the exact core and half converters using explicit IEEE bit layouts.
// local
fn xar_js_fpx_prelude(used: HashMap<Val, Val>, ts: bool) -> String {
    let num = (if al_truthy(&(ts)) { ": number" } else { "" });
    let big = (if al_truthy(&(ts)) { ": bigint" } else { "" });
    concat(if (used.contains_key("al_f64_fma") || used.contains_key("al_f32_fma")) {
        xar_js_soft_fma(ts)
    } else {
        ""
    }, xar_pjtr_m_prelude(
        used,
        "al_f64_fma"(concat("function al_f64_fma(a", num, ", b", num, ", c", num, ")", num, " {\n", "  return al_soft_fma(a, b, c, 53, -1074);\n}\n")),
        "al_f64_floor"(concat("function al_f64_floor(x", num, ")", num, " { return Math.floor(x); }\n")),
        "al_f64_ceil"(concat("function al_f64_ceil(x", num, ")", num, " { return Math.ceil(x); }\n")),
        "al_f64_trunc"(concat("function al_f64_trunc(x", num, ")", num, " { return Math.trunc(x); }\n")),
        "al_f32_fma"(concat("function al_f32_fma(a", num, ", b", num, ", c", num, ")", num, " {\n", "  return Math.fround(al_soft_fma(Math.fround(a), Math.fround(b), Math.fround(c), 24, -149));\n}\n")),
        "al_f16_widen"(concat("function al_f16_widen(h", big, ")", num, " {\n", "  const sign = (h & 0x8000n) << 48n, exp = (h >> 10n) & 31n;\n", "  let frac = h & 1023n;\n", "  if (exp === 0n) return (sign !== 0n ? -1 : 1) * (Number(frac) / 16777216);\n", "  if (exp === 31n && frac !== 0n) frac |= 512n; // Quiet, preserving sign and payload where exposed by the engine.\n", "  const view = new DataView(new ArrayBuffer(8));\n", "  view.setBigUint64(0, sign | ((exp === 31n ? 2047n : exp + 1008n) << 52n) | (frac << 42n));\n", "  return view.getFloat64(0);\n}\n")),
        "al_f16_narrow"(concat("function al_f16_narrow(x", num, ")", big, " {\n", "  const view = new DataView(new ArrayBuffer(4));\n", "  view.setFloat32(0, x);\n", "  const bits = view.getUint32(0);\n", "  const sign = (bits >>> 16) & 0x8000, exp = (bits >>> 23) & 255, frac = bits & 0x7fffff;\n", "  if (exp === 255 && frac !== 0) return 0x7e00n;\n", "  if (exp >= 143) return BigInt(sign | 0x7c00);\n", "  if (exp < 102) return BigInt(sign);\n", "  const shift = exp >= 113 ? 13 : 126 - exp;\n", "  const mant = exp >= 113 ? frac : frac | 0x800000;\n", "  const base = exp >= 113 ? (exp - 112) << 10 : 0;\n", "  // Add half minus one, plus the retained bit for ties-to-even.\n", "  const rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >>> shift) & 1)) >>> shift;\n", "  return BigInt(sign | (base + rounded));\n}\n"))
    ))
}

/// Select the float prelude without adding helpers to files that do not call these builtins.
pub fn xar_pjtr_fpx_prelude(used: HashMap<Val, Val>, lang: String) -> String {
    if (lang == "py") {
        xar_py_fpx_prelude(used)
    } else if (lang == "rust") {
        xar_rust_fpx_prelude(used)
    } else {
        xar_js_fpx_prelude(used, (lang == "ts"))
    }
}

/// Format paired `(name, optional-type)` lists as `<pfx><name>: <ty|dflt><sfx>` joined by `jsep`.
// local
fn xar_pjtr_m_fmt_fields(fs: Val, ts: Val, dflt: String, pfx: String, sfx: String, jsep: String, acc: XarStrlist) -> String {
    if fs.is_none() {
        if (jsep.len() == 0) {
            bytes_concat(reverse(acc))
        } else {
            string_join(reverse(acc), jsep)
        }
    } else {
        let ty = (if head(ts).is_none() { dflt } else { head(ts) });
        xar_pjtr_m_fmt_fields(tail(fs), tail(ts), dflt, pfx, sfx, jsep, cons(concat(pfx, head(fs), ": ", ty, sfx), acc))
    }
}

/// Emit rendered trait method signatures for Python, JS, TS, or Rust.
// local
fn xar_pjtr_m_trait_methods(ms: Val, tyvar: String, env: Val, stbl_tp: Val, lang: String, kw: Val, acc: XarStrlist) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let d = head(ms);
        let (nm, ps, rt) = xar_trait_method_sig(d, env, stbl_tp, lang, kw);
        let line = (if (al_truthy(&(xar_str_eq2(lang, "py", "rust"))) && al_truthy(&(xar_trait_dflt_of(d, stbl_tp)))) { xar_trait_default_method_code(d, xar_trait_dflt_of(d, stbl_tp), nm, ps, rt, env, stbl_tp, lang, kw) } else { (if (lang == "py") { concat("    def ", nm, "(self", (if (ps.len() == 0) { "" } else { concat(", ", ps) }), ")", (if rt.is_none() { "" } else { concat(" -> ", rt) }), ": ...\n") } else { (if (lang == "js") { concat(" * @property {(", xar_sanitize_comment(ps, true), ") => ", xar_sanitize_comment((if rt.is_none() { "any" } else { rt }), true), "} ", nm, "\n") } else { (if (lang == "ts") { concat("  ", nm, "(", ps, "): ", (if rt.is_none() { "unknown" } else { rt }), ";\n") } else { {
            let sized = (if al_truthy(&(xar_trait_method_needs_sized_p(d, tyvar))) { " where Self: Sized" } else { "" });
            concat("    fn ", nm, "(", ps, ") -> ", (if rt.is_none() { "Val" } else { rt }), sized, ";\n")
        } }) }) }) });
        xar_pjtr_m_trait_methods(tail(ms), tyvar, env, stbl_tp, lang, kw, cons(line, acc))
    }
}

/// Emit a rendered expression as a void statement, a `result = ...` contract binding, or a function
/// return expression.
pub fn xar_emit_ret_str(s: Val, mode: Val, lvl: Val, lang: Val) -> Val {
    let pad = xar_lang_indent(lang, lvl);
    let s2 = xar_indent_cont(s, pad);
    if (mode == "void") {
        if (lang == "py") {
            concat(pad, s2, "\n")
        } else {
            concat(pad, s2, ";\n")
        }
    } else if (mode == "result") {
        if (lang == "py") {
            concat(pad, "result = ", s2, "\n")
        } else {
            concat(pad, "let result = ", s2, ";\n")
        }
    } else if (lang == "py") {
        concat(pad, "return ", s2, "\n")
    } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        concat(pad, "return ", s2, ";\n")
    } else {
        concat(pad, s2, "\n")
    }
}

/// Emit an empty-body fallback (`return nil` in value modes, `pass` in Python void mode, or empty
/// string in brace languages).
pub fn xar_emit_pass(mode: Val, lvl: Val, lang: Val) -> Val {
    let pad = xar_lang_indent(lang, lvl);
    if (!(mode == "void")) {
        xar_emit_ret_str(xar_lit_nil(lang), mode, lvl, lang)
    } else if (lang == "py") {
        concat(pad, "pass\n")
    } else {
        ""
    }
}

/// Unwrap an Alien function type `(fn (P...) R [eff])` (ignoring `!` or `(struct ...)` wrappers) into
/// `(values t param-types ret-type)`, or `(values nil nil nil)` for non-function types.
pub fn xar_unwrap_fn_type(ty: Val) -> Val {
    if (pairp(ty) && symbolp(head(ty))) {
        let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        let args = tail(ty);
        if ((hn == "struct") && pairp(args) && tail(args).is_none()) {
            xar_unwrap_fn_type(head(args))
        } else if (al_truthy(&(xar_str_eq2(hn, "fn", "function"))) &&
            pairp(args) &&
            al_truthy(&(xar_proper_list_p(head(args)))) &&
            pairp(tail(args)) &&
            (tail(tail(args)).is_none() ||
                (tail(tail(tail(args))).is_none() && al_truthy(&(xar_eff_spec_valid_p(head(tail(tail(args))))))))) {
            (true, head(args), head(tail(args)))
        } else {
            (None, None, None)
        }
    } else {
        (None, None, None)
    }
}

/// Format Rust closure parameters with explicit `: Type` annotations (`p0: T0, p1: T1`).
pub fn xar_fmt_rust_closure_params(ps: Val, ptys: Val, acc: Val) -> Val {
    if ps.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        xar_fmt_rust_closure_params(tail(ps), tail(ptys), cons(concat(head(ps), ": ", head(ptys)), acc))
    }
}

/// Render a Rust `(lambda ...)` bound to a local `(fn (P...) R)` type with explicit closure parameter
/// and concrete return types so omitting `: impl Fn(...)` on `let` still guides `rustc` inference.
pub fn xar_render_rust_typed_lambda(params: Val, rest: Val, fn_ptys: Val, fn_rty: Val, env: Val, stbl: Val) -> Val {
    let (_has_ret, _raw_ret, body) = xar_split_defun_body(rest);
    let (ps, has_rest, env2) = xar_bind_params(params, env, stbl, "rust");
    let kw = xar_env_kw(env);
    let stbl_dyn = xar_stbl_rust_dyn(stbl, "rust");
    let rptys = xar_render_type_list_in(fn_ptys, "rust", kw, env, stbl_dyn, None);
    if ((!al_truthy(&(has_rest))) && (xar_proper_list_len(ps) == xar_proper_list_len(rptys))) {
        let (r_is_fn, _rp, _rr) = xar_unwrap_fn_type(fn_rty);
        let pstr = xar_fmt_rust_closure_params(ps, rptys, None);
        let rstr = if al_truthy(&(r_is_fn)) {
            ""
        } else {
            concat(" -> ", xar_render_type_in(fn_rty, "rust", kw, env, stbl_dyn))
        };
        let b1 = (if body.is_none() { vec![None] } else { body });
        let stbl_b = xar_stbl_lambda_tys(stbl, params, "rust");
        let bstr = xar_render_stmts(b1, "ret", 1, env2, stbl_b, "rust", None);
        concat("(|", pstr, "|", rstr, " {\n", bstr, "})")
    } else {
        xar_render_lambda_expr(params, rest, env, stbl, "rust")
    }
}

/// True when rendered type-parameter name `tv` appears in any trait's bounded-parameter list in `bm`.
pub fn xar_bounds_has_tv_loop(ks: Vec<String>, bm: Val, tv: String) -> bool {
    if ks.is_none() {
        None
    } else if al_truthy(&(xar_str_in_list_p(tv, bm.get(head(ks))))) {
        true
    } else {
        xar_bounds_has_tv_loop(tail(ks), bm, tv)
    }
}

/// True when `rhs` is a bare symbol bound to an enclosing Rust type parameter carrying a trait
/// bound (and therefore `+ Clone`), so aliasing it in `let` clones instead of moving.
pub fn xar_rust_rhs_bounded_var_p(rhs: Val, stbl: Val) -> bool {
    if ((!stbl.is_none()) &&
        stbl.contains_key("__cur_bounds") &&
        symbolp(rhs) &&
        (!rhs.is_none()) &&
        (!(al_eq(rhs, true)))) {
        let aty = xar_infer_arg_ty(rhs, stbl);
        let tpset = xar_eff_tpset(None, stbl);
        let bm = stbl.get("__cur_bounds");
        if symbolp(aty) {
            if (!tpset.is_none()) {
                if (!bm.is_none()) {
                    {
                        let (_isb, nm) = xar_strip_bang(string_downcase(aty.to_string()));
                        let tv = tpset.get(nm);
                        (if (!tv.is_none()) { xar_bounds_has_tv_loop(map_keys(bm), bm, tv) } else { None })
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

/// Render a `let`/`let*`/`par-let` RHS expression, propagating Rust `(fn ...)` binding types onto
/// direct `(lambda ...)` initializers when the local `: impl Fn(...)` annotation is elided, and
/// cloning bare bounded-type-parameter aliases in Rust so the source variable stays usable.
pub fn xar_render_let_rhs(rhs: Val, has_ty: Val, ty: Val, env: Val, stbl: Val, lang: Val) -> Val {
    if (al_truthy(&(has_ty)) &&
        (lang == "rust") &&
        pairp(rhs) &&
        symbolp(head(rhs)) &&
        (head(rhs).to_string() == "lambda") &&
        pairp(tail(rhs))) {
        let (is_fn, ptys, rty) = xar_unwrap_fn_type(ty);
        if al_truthy(&(is_fn)) {
            xar_render_rust_typed_lambda(head(tail(rhs)), tail(tail(rhs)), ptys, rty, env, stbl)
        } else {
            xar_render_expr(rhs, env, stbl, lang)
        }
    } else if ((lang == "rust") && al_truthy(&(xar_rust_rhs_bounded_var_p(rhs, stbl)))) {
        concat(xar_render_expr(rhs, env, stbl, lang), ".clone()")
    } else {
        xar_render_expr(rhs, env, stbl, lang)
    }
}

/// Render a local `let`/`let*`/`par-let` type annotation, omitting top-level Rust `impl Fn(...)`
/// types that `rustc` rejects with E0562 while preserving concrete and container types.
pub fn xar_render_let_type(ty: Val, lang: Val, kw: Val, env: Val, stbl: Val) -> Val {
    let ts = xar_render_type_in(ty, lang, kw, env, stbl);
    if ((lang == "rust") &&
        (ts.len() >= 5) &&
        ((&ts[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "impl ")) {
        None
    } else {
        ts
    }
}

/// Flatten `let` bindings into statements (parallel evaluation on outer-env!)
pub fn xar_let_prep_loop(bnds: Val, outer_env: Val, env: Val, stbl: Val, lang: Val, dedup: Val, acc_bnds: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc_bnds), env)
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let rstr = xar_render_let_rhs(rhs, has_ty, ty, outer_env, stbl, lang);
        let (nm, env2) = xar_env_alloc_wild(sym_2, env, lang, dedup);
        let ty_s = if al_truthy(&(has_ty)) {
            xar_render_let_type(ty, lang, xar_env_kw(env), outer_env, stbl)
        } else {
            None
        };
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        xar_let_prep_loop(tail(bnds), outer_env, env2, stbl, lang, dedup, cons(vec![nm, rstr, ty_s, is_u], acc_bnds))
    }
}

/// Format a single local binding line with optional gradual type annotation and `!unique` trailing
/// comment.
pub fn xar_emit_let_line(nm: Val, rstr: Val, ty_s: Val, is_u: Val, pad: Val, lang: Val) -> Val {
    let r2 = xar_indent_cont(rstr, pad);
    let tann = (if ty_s.is_none() { "" } else { concat(": ", ty_s) });
    let ucmt = if al_truthy(&(is_u)) {
        (if (lang == "py") { "  # !unique" } else { " // !unique" })
    } else {
        ""
    };
    if (lang == "py") {
        concat(pad, nm, tann, " = ", r2, ucmt, "\n")
    } else if (lang == "js") {
        concat(pad, "const ", nm, " = ", r2, ";", ucmt, "\n")
    } else if (lang == "ts") {
        concat(pad, "const ", nm, tann, " = ", r2, ";", ucmt, "\n")
    } else {
        concat(pad, "let ", nm, tann, " = ", r2, ";", ucmt, "\n")
    }
}

/// Render a prepared list of parallel `let` bindings into indented target-language declaration
/// statements.
pub fn xar_emit_let_bnds(pbnds: Val, lvl: Val, lang: Val, acc: Val) -> Val {
    if pbnds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let b = head(pbnds);
        let nm = al_at(b, 0);
        let rstr = al_at(b, 1);
        let ty_s = al_at(b, 2);
        let is_u = al_vec_get_or(b, 3, None);
        let pad = xar_lang_indent(lang, lvl);
        let line = xar_emit_let_line(nm, rstr, ty_s, is_u, pad, lang);
        xar_emit_let_bnds(tail(pbnds), lvl, lang, cons(line, acc))
    }
}

/// Flatten `let*` bindings sequentially (tail-recursive!)
pub fn xar_letstar_emit_loop(bnds: Val, lvl: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, bytes_concat(reverse(acc)))
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let rstr = xar_render_let_rhs(rhs, has_ty, ty, env, stbl, lang);
        let ty_s = if al_truthy(&(has_ty)) {
            xar_render_let_type(ty, lang, xar_env_kw(env), env, stbl)
        } else {
            None
        };
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        let (nm, env2) = xar_env_alloc_wild(sym_2, env, lang, true);
        let pad = xar_lang_indent(lang, lvl);
        let line = xar_emit_let_line(nm, rstr, ty_s, is_u, pad, lang);
        let stbl2 = xar_t15_pjtr_let_tys(stbl, vec![b], None, env, lang);
        xar_letstar_emit_loop(tail(bnds), lvl, env2, stbl2, lang, cons(line, acc))
    }
}

/// Replace nil entries in a list of optional type strings with a target fallback (e.g. `unknown` in TS, `_` in Rust).
pub fn xar_fill_default_tys(tys: Val, dflt: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        xar_fill_default_tys(tail(tys), dflt, cons((if head(tys).is_none() { dflt } else { head(tys) }), acc))
    }
}

/// Allocate fresh lexical binder names and optional rendered types for each target variable of an `mv-let`/`bind` destructuring.
pub fn xar_mvlet_bind_loop(vars: Val, env: Val, stbl: Val, lang: Val, acc_n: Val, acc_t: Val) -> Val {
    if vars.is_none() {
        (reverse(acc_n), reverse(acc_t), env)
    } else {
        let (sym_2, has_ty, ty) = xar_split_let_lhs(head(vars));
        let (nm, env2) = xar_env_alloc_wild(sym_2, env, lang, true);
        let ty_s = if al_truthy(&(has_ty)) {
            xar_render_let_type(ty, lang, xar_env_kw(env), env, stbl)
        } else {
            None
        };
        xar_mvlet_bind_loop(tail(vars), env2, stbl, lang, cons(nm, acc_n), cons(ty_s, acc_t))
    }
}

/// Render a multiple-value `mv-let`/`bind` statement as Python tuple unpacking, JS/TS array
/// destructuring, or Rust tuple destructuring, preserving optional gradual types where supported.
pub fn xar_emit_mvlet(vars: Val, prod: Val, lvl: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let pstr = xar_render_expr(prod, env, stbl, lang);
    let pad = xar_lang_indent(lang, lvl);
    if (vars.is_none() || (!al_truthy(&(xar_proper_list_p(vars))))) {
        (env, xar_emit_ret_str(pstr, "void", lvl, lang))
    } else {
        let (nms, tys, env2) = xar_mvlet_bind_loop(vars, env, stbl, lang, None, None);
        let has_ty = xar_any_bounds_p(tys);
        let line = (if (lang == "py") { if tail(nms).is_none() {
            if (!head(tys).is_none()) {
                concat(pad, head(nms), ": ", head(tys), " = ", pstr, "\n")
            } else {
                concat(pad, head(nms), " = ", pstr, "\n")
            }
        } else {
            concat(pad, string_join(nms, ", "), " = ", pstr, "\n")
        } } else { (if (lang == "js") { if tail(nms).is_none() {
            concat(pad, "const ", head(nms), " = ", pstr, ";\n")
        } else {
            concat(pad, "const [", string_join(nms, ", "), "] = ", pstr, ";\n")
        } } else { (if (lang == "ts") { (if tail(nms).is_none() { if (!head(tys).is_none()) {
            concat(pad, "const ", head(nms), ": ", head(tys), " = ", pstr, ";\n")
        } else {
            concat(pad, "const ", head(nms), " = ", pstr, ";\n")
        } } else { (if al_truthy(&(has_ty)) { concat(pad, "const [", string_join(nms, ", "), "]: [", string_join(xar_fill_default_tys(tys, "unknown", None), ", "), "] = ", pstr, ";\n") } else { concat(pad, "const [", string_join(nms, ", "), "] = ", pstr, ";\n") }) }) } else { if al_truthy(&(has_ty)) {
            if tail(nms).is_none() {
                concat(pad, "let ", head(nms), ": ", head(tys), " = ", pstr, ";\n")
            } else {
                concat(pad, "let (", string_join(nms, ", "), "): (", string_join(xar_fill_default_tys(tys, "_", None), ", "), ") = ", pstr, ";\n")
            }
        } else {
            concat(pad, "let (", string_join(nms, ", "), ") = ", pstr, ";\n")
        } }) }) });
        (env2, line)
    }
}

/// Return `(tst thn els)` when EXPR is a statement-position `(if ...)` with >= 2 args, else nil.
pub fn xar_if_parts(expr: Val) -> Val {
    if (pairp(expr) &&
        symbolp(head(expr)) &&
        al_eq(head(expr), sym("if")) &&
        (xar_proper_list_len(tail(expr)) >= 2)) {
        let ea = tail(expr);
        vec![head(ea), head(tail(ea)), (if pairp(tail(tail(ea))) { head(tail(tail(ea))) } else { None })]
    } else {
        None
    }
}

/// Push statement(s) onto the tail-recursive if/cond worklist, unpacking single nested `if`/`cond` forms.
pub fn xar_ifcond_push_body(body: Val, lvl: i64, rest: Val) -> Val {
    if (pairp(body) && tail(body).is_none()) {
        cons(vec![sym("stmt"), head(body), lvl], rest)
    } else {
        cons(vec![sym("stmts"), body, lvl], rest)
    }
}

/// Tail-recursively render arbitrarily deep nested `if`/`cond` statements in O(1) stack and O(N) time.
// local
fn xar_render_ifcond_loop(work: Val, mode: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> String {
    if work.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let fr = head(work);
        let rem = tail(work);
        let tag = al_at(fr, 0);
        if al_eq(tag, sym("raw")) {
            xar_render_ifcond_loop(rem, mode, env, stbl, lang, cons(al_at(fr, 1), acc))
        } else if al_eq(tag, sym("stmts")) {
            xar_render_ifcond_loop(rem, mode, env, stbl, lang, cons(xar_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), env, stbl, lang, None), acc))
        } else if al_eq(tag, sym("stmt")) {
            let e = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let ip = xar_if_parts(e);
            if (!ip.is_none()) {
                xar_render_ifcond_loop(cons(vec![sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, true], rem), mode, env, stbl, lang, acc)
            } else if (pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond"))) {
                xar_render_ifcond_loop(cons(vec![sym("cond-chain"), tail(e), lvl, true], rem), mode, env, stbl, lang, acc)
            } else {
                xar_render_ifcond_loop(rem, mode, env, stbl, lang, cons(xar_render_stmts(vec![e], mode, lvl, env, stbl, lang, None), acc))
            }
        } else if al_eq(tag, sym("if-chain")) {
            let tst = al_at(fr, 1);
            let thn = al_at(fr, 2);
            let els = al_at(fr, 3);
            let lvl = al_at(fr, 4);
            let is_first = al_at(fr, 5);
            let pad = xar_lang_indent(lang, lvl);
            let cstr = xar_render_cond(tst, env, stbl, lang);
            let hdr = xar_fmt_if_hdr(
                pad,
                (if al_truthy(&(is_first)) { "if" } else { (if (lang == "py") { "elif" } else { "} else if" }) }),
                cstr,
                lang
            );
            let eip = xar_if_parts(els);
            let after = (if (!eip.is_none()) { cons(vec![sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None], rem) } else { (if (els.is_none() && (mode == "void")) { (if (lang == "py") { rem } else { cons(vec![sym("raw"), concat(pad, "}\n")], rem) }) } else { {
                let ehdr = (if (lang == "py") { concat(pad, "else:\n") } else { concat(pad, "} else {\n") });
                let r1 = (if (lang == "py") { rem } else { cons(vec![sym("raw"), concat(pad, "}\n")], rem) });
                cons(vec![sym("raw"), ehdr], cons(vec![sym("stmt"), els, al_wrap((lvl + 1))], r1))
            } }) });
            xar_render_ifcond_loop(cons(vec![sym("stmt"), thn, al_wrap((lvl + 1))], after), mode, env, stbl, lang, cons(hdr, acc))
        } else {
            let clauses = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let is_first = al_at(fr, 3);
            if (!pairp(clauses)) {
                let tail_2 = (if (!(mode == "void")) { {
                    let pad = xar_lang_indent(lang, lvl);
                    let ret_s = xar_emit_ret_str(xar_lit_nil(lang), mode, al_wrap((lvl + 1)), lang);
                    if (lang == "py") {
                        if al_truthy(&(is_first)) {
                            xar_emit_ret_str(xar_lit_nil(lang), mode, lvl, lang)
                        } else {
                            concat(pad, "else:\n", ret_s)
                        }
                    } else {
                        if al_truthy(&(is_first)) {
                            xar_emit_ret_str(xar_lit_nil(lang), mode, lvl, lang)
                        } else {
                            concat(pad, "} else {\n", ret_s, pad, "}\n")
                        }
                    }
                } } else { (if (al_truthy(&(is_first)) || (lang == "py")) { "" } else { concat(xar_lang_indent(lang, lvl), "}\n") }) });
                xar_render_ifcond_loop(rem, mode, env, stbl, lang, (if (tail_2.len() == 0) { acc } else { cons(tail_2, acc) }))
            } else {
                let cl = head(clauses);
                let crem = tail(clauses);
                if (!pairp(cl)) {
                    xar_render_ifcond_loop(cons(vec![sym("cond-chain"), crem, lvl, is_first], rem), mode, env, stbl, lang, acc)
                } else {
                    let tst = head(cl);
                    let body = (if tail(cl).is_none() { vec![tst] } else { tail(cl) });
                    let is_else = (
                        (al_eq(tst, true) && xar_env_rmap(env).get("t").is_none()) ||
                        (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
                    );
                    let pad = xar_lang_indent(lang, lvl);
                    if al_truthy(&(is_else)) {
                        if al_truthy(&(is_first)) {
                            xar_render_ifcond_loop(xar_ifcond_push_body(body, lvl, rem), mode, env, stbl, lang, acc)
                        } else {
                            let hdr = (if (lang == "py") { concat(pad, "else:\n") } else { concat(pad, "} else {\n") });
                            let r1 = (if (lang == "py") { rem } else { cons(vec![sym("raw"), concat(pad, "}\n")], rem) });
                            xar_render_ifcond_loop(xar_ifcond_push_body(body, al_wrap((lvl + 1)), r1), mode, env, stbl, lang, cons(hdr, acc))
                        }
                    } else {
                        let cstr = xar_render_cond(tst, env, stbl, lang);
                        let hdr = xar_fmt_if_hdr(
                            pad,
                            (if al_truthy(&(is_first)) { "if" } else { (if (lang == "py") { "elif" } else { "} else if" }) }),
                            cstr,
                            lang
                        );
                        xar_render_ifcond_loop(xar_ifcond_push_body(body, al_wrap((lvl + 1)), cons(vec![sym("cond-chain"), crem, lvl, None], rem)), mode, env, stbl, lang, cons(hdr, acc))
                    }
                }
            }
        }
    }
}

/// If / Cond statement renderer (with elif / else if flattening!)
/// Render nested `(if c a (if c2 b d))` statements as flat `if`/`elif`/`else` (or `if`/`else
/// if`/`else`) chains in O(1) stack and O(N) time.
pub fn xar_render_if_chain(tst: Val, thn: Val, els: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val, is_first: Val, acc: Val) -> Val {
    xar_render_ifcond_loop(vec![vec![sym("if-chain"), tst, thn, els, lvl, is_first]], mode, env, stbl, lang, acc)
}

/// Lower a statement-position `(cond ...)` into a flat `if`/`elif`/`else` chain, treating `(t ...)` as
/// the final `else` branch in O(1) stack and O(N) time.
pub fn xar_render_cond_chain(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val, is_first: Val, acc: Val) -> Val {
    xar_render_ifcond_loop(vec![vec![sym("cond-chain"), clauses, lvl, is_first]], mode, env, stbl, lang, acc)
}

/// `case` statement helpers
/// Check whether a `case` key is a literal (`nil`, `t`, integer, finite f64, or string) directly
/// expressible in Python/Rust native `match`.
pub fn xar_py_lit_key_p(k: Val) -> Val {
    if k.is_none() {
        true
    } else {
        if al_eq(k, true) {
            true
        } else {
            (if numberp(k) { true } else { al_or(xar_finite_f64_p(k), || stringp(k)) })
        }
    }
}

/// Check whether every key in a multi-key `case` clause is a native-matchable literal.
pub fn xar_py_lit_keys_p(ks: Val) -> Val {
    if ks.is_none() {
        true
    } else if (pairp(ks) && al_truthy(&(xar_py_lit_key_p(head(ks))))) {
        xar_py_lit_keys_p(tail(ks))
    } else {
        None
    }
}

/// Verify that a `case` form can emit native Python/Rust `match` (all literal keys, non-empty key
/// lists, default only in last position).
pub fn xar_py_case_match_ok_p(clauses: Val) -> Val {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            None
        } else {
            let kpat = head(cl);
            if al_truthy(&(xar_case_default_p(kpat))) {
                tail(clauses).is_none()
            } else if kpat.is_none() {
                None
            } else if pairp(kpat) {
                if (!kpat.is_none()) {
                    if al_truthy(&(xar_py_lit_keys_p(kpat))) {
                        xar_py_case_match_ok_p(tail(clauses))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                if al_truthy(&(xar_py_lit_key_p(kpat))) {
                    xar_py_case_match_ok_p(tail(clauses))
                } else {
                    None
                }
            }
        }
    }
}

/// Render a single literal `case` key into a Python `match` pattern token.
pub fn xar_py_lit_pat_str(k: Val) -> Val {
    if k.is_none() {
        "None"
    } else if al_eq(k, true) {
        "True"
    } else if (numberp(k) || f64p(k)) {
        xar_num_lit(k, "py")
    } else if stringp(k) {
        xar_escape_str(k)
    } else {
        "_"
    }
}

/// Join multiple literal `case` keys into a Python `k1 | k2` OR-pattern.
pub fn xar_py_lit_pat_list(ks: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        string_join(reverse(acc), " | ")
    } else {
        xar_py_lit_pat_list(tail(ks), cons(xar_py_lit_pat_str(head(ks)), acc))
    }
}

/// Emit Python 3.10+ `case` clauses for a literal-key `(case ...)`, adding a `case _: return None`
/// default in value modes.
pub fn xar_render_py_case_match(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, has_else: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        let acc2 = if ((!al_truthy(&(has_else))) && (!(mode == "void"))) {
            cons(
                concat(xar_indent(lvl), "case _:\n", xar_emit_ret_str("None", mode, al_wrap((lvl + 1)), "py")),
                acc
            )
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_render_py_case_match(rem, mode, lvl, env, stbl, has_else, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let is_else = xar_case_default_p(kpat);
            let pstr = (if al_truthy(&(is_else)) { "_" } else { xar_py_lit_pat_list(xar_case_keys(kpat), None) });
            let hdr = concat(xar_indent(lvl), "case ", pstr, ":\n");
            let bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, "py", None);
            xar_render_py_case_match(rem, mode, lvl, env, stbl, (if al_truthy(&(has_else)) { has_else } else { is_else }), cons(bstr, cons(hdr, acc)))
        }
    }
}

/// Lower `(case ...)` into an `if`/`elif`/`else` chain when keys include symbols, empty key lists, or
/// a non-final default clause.
pub fn xar_render_case_if(kvar: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val, first: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        if (!(mode == "void")) {
            let pad = xar_lang_indent(lang, lvl);
            if (lang == "py") {
                let tail_2 = if al_truthy(&(first)) {
                    xar_emit_ret_str("None", mode, lvl, lang)
                } else {
                    concat(pad, "else:\n", xar_emit_ret_str("None", mode, al_wrap((lvl + 1)), lang))
                };
                bytes_concat(reverse(cons(tail_2, acc)))
            } else {
                let tail_2 = if al_truthy(&(first)) {
                    xar_emit_ret_str(xar_t12_case_fallback(lang), mode, lvl, lang)
                } else {
                    concat(pad, "} else {\n", xar_emit_ret_str(xar_t12_case_fallback(lang), mode, al_wrap((lvl + 1)), lang), pad, "}\n")
                };
                bytes_concat(reverse(cons(tail_2, acc)))
            }
        } else if (al_truthy(&(first)) || (lang == "py")) {
            bytes_concat(reverse(acc))
        } else {
            bytes_concat(reverse(cons(concat(xar_lang_indent(lang, lvl), "}\n"), acc)))
        }
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_render_case_if(kvar, rem, mode, lvl, env, stbl, lang, first, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let is_else = xar_case_default_p(kpat);
            let pad = xar_lang_indent(lang, lvl);
            if al_truthy(&(is_else)) {
                if al_truthy(&(first)) {
                    let b0 = xar_render_stmts(body, mode, lvl, env, stbl, lang, None);
                    bytes_concat(reverse(cons(b0, acc)))
                } else {
                    let hdr = (if (lang == "py") { concat(pad, "else:\n") } else { concat(pad, "} else {\n") });
                    let bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, lang, None);
                    let acc2 = cons(bstr, cons(hdr, acc));
                    if (lang == "py") {
                        bytes_concat(reverse(acc2))
                    } else {
                        bytes_concat(reverse(cons(concat(pad, "}\n"), acc2)))
                    }
                }
            } else {
                let keys = xar_case_keys(kpat);
                let eq_op = (if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) { " === " } else { " == " });
                let or_op = (if (lang == "py") { " or " } else { " || " });
                let cond_s = if keys.is_none() {
                    xar_lit_false(lang)
                } else {
                    xar_case_if_cond(kvar, keys, eq_op, or_op, lang, None)
                };
                let hdr = (if (lang == "py") { concat(pad, (if al_truthy(&(first)) { "if " } else { "elif " }), cond_s, ":\n") } else { (if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) { concat(pad, (if al_truthy(&(first)) { "if (" } else { "} else if (" }), cond_s, ") {\n") } else { concat(pad, (if al_truthy(&(first)) { "if " } else { "} else if " }), cond_s, " {\n") }) });
                let bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, lang, None);
                xar_render_case_if(kvar, rem, mode, lvl, env, stbl, lang, None, cons(bstr, cons(hdr, acc)))
            }
        }
    }
}

/// Build a disjunction of equality checks (`k == key1 or k == key2`) for a `case`-as-`if` clause.
pub fn xar_case_if_cond(kvar: Val, keys: Val, eq_op: Val, or_op: Val, lang: Val, acc: Val) -> Val {
    if (!pairp(keys)) {
        string_join(reverse(acc), or_op)
    } else {
        let chk = if (lang == "py") {
            concat("al_equal(", kvar, ", ", xar_render_quote(head(keys), lang), ")")
        } else {
            concat(kvar, eq_op, xar_render_quote(head(keys), lang))
        };
        xar_case_if_cond(kvar, tail(keys), eq_op, or_op, lang, cons(chk, acc))
    }
}

/// Emit stacked JS/TS `case <quoted-key>:` labels for a multi-key `case` branch.
pub fn xar_js_switch_labels(keys: Val, pad: Val, lang: Val, acc: Val) -> Val {
    if (!pairp(keys)) {
        bytes_concat(reverse(acc))
    } else {
        xar_js_switch_labels(tail(keys), pad, lang, cons(concat(pad, "case ", xar_render_quote(head(keys), lang), ":\n"), acc))
    }
}

/// Emit JS/TS `switch` cases, dropping unreachable clauses after `else`/`t` so JS `default:` semantics
/// match Alien's ordered dispatch.
pub fn xar_render_js_switch(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val, has_def: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        let acc2 = if ((!al_truthy(&(has_def))) && (mode == "ret")) {
            cons(
                concat(xar_lang_indent(lang, lvl), "default: {\n", xar_lang_indent(lang, al_wrap((lvl + 1))), "return null;\n", xar_lang_indent(lang, lvl), "}\n"),
                acc
            )
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_render_js_switch(rem, mode, lvl, env, stbl, lang, has_def, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let is_else = xar_case_default_p(kpat);
            let pad = xar_lang_indent(lang, lvl);
            let keys = (if al_truthy(&(is_else)) { None } else { xar_case_keys(kpat) });
            if ((!al_truthy(&(is_else))) && keys.is_none()) {
                xar_render_js_switch(rem, mode, lvl, env, stbl, lang, has_def, acc)
            } else if (al_truthy(&(is_else)) && al_truthy(&(has_def))) {
                xar_render_js_switch(None, mode, lvl, env, stbl, lang, has_def, acc)
            } else {
                let lbls = if al_truthy(&(is_else)) {
                    concat(pad, "default:\n")
                } else {
                    xar_js_switch_labels(keys, pad, lang, None)
                };
                let open = concat(pad, "{\n");
                let bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, lang, None);
                let brk = if ((mode == "void") && (!al_truthy(&(is_else)))) {
                    concat(xar_lang_indent(lang, al_wrap((lvl + 1))), "break;\n")
                } else {
                    ""
                };
                let cls = concat(pad, "}\n");
                xar_render_js_switch((if al_truthy(&(is_else)) { None } else { rem }), mode, lvl, env, stbl, lang, (if al_truthy(&(has_def)) { has_def } else { is_else }), cons(cls, cons(brk, cons(bstr, cons(open, cons(lbls, acc))))))
            }
        }
    }
}

/// Python PEP 634 `case 0:` / `case 1:` matches bool (`False`/`True`) and floats (`0.0`/`1.0`),
/// so only use Python `match` for `case` when no numeric literal keys are present; otherwise use al_equal if-chain.
pub fn xar_py_case_no_num_key_p(k: Val) -> Val {
    (k.is_none() || (al_eq(k, true) || stringp(k)))
}

pub fn xar_py_case_no_num_keys_p(ks: Val) -> Val {
    if ks.is_none() {
        true
    } else if (pairp(ks) && al_truthy(&(xar_py_case_no_num_key_p(head(ks))))) {
        xar_py_case_no_num_keys_p(tail(ks))
    } else {
        None
    }
}

pub fn xar_py_case_match_safe_p(clauses: Val) -> Val {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            None
        } else {
            let kpat = head(cl);
            if al_truthy(&(xar_case_default_p(kpat))) {
                tail(clauses).is_none()
            } else if kpat.is_none() {
                None
            } else if pairp(kpat) {
                if al_truthy(&(xar_py_case_no_num_keys_p(kpat))) {
                    xar_py_case_match_safe_p(tail(clauses))
                } else {
                    None
                }
            } else {
                if al_truthy(&(xar_py_case_no_num_key_p(kpat))) {
                    xar_py_case_match_safe_p(tail(clauses))
                } else {
                    None
                }
            }
        }
    }
}

/// Dispatch statement-position `(case ...)` to native Python/Rust `match`, JS/TS `switch`, or an
/// `if`/`elif` fallback.
pub fn xar_render_case_stmt(key: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let kstr = xar_render_expr(key, env, stbl, lang);
    let pad = xar_lang_indent(lang, lvl);
    if (lang == "py") {
        if al_truthy(&(xar_py_case_match_safe_p(clauses))) {
            concat(pad, "match ", kstr, ":\n", xar_render_py_case_match(clauses, mode, al_wrap((lvl + 1)), env, stbl, None, None))
        } else {
            let (kv, env2) = xar_env_alloc(sym("__xar_case_k"), env, "py", true);
            concat(pad, kv, " = ", kstr, "\n", xar_render_case_if(kv, clauses, mode, lvl, env2, stbl, "py", true, None))
        }
    } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        concat(pad, "switch (", kstr, ") {\n", xar_render_js_switch(clauses, mode, al_wrap((lvl + 1)), env, stbl, lang, None, None), pad, "}\n")
    } else {
        if al_truthy(&(xar_py_case_match_ok_p(clauses))) {
            concat(pad, "match ", kstr, " {\n", xar_render_rust_case_match(clauses, mode, al_wrap((lvl + 1)), env, stbl, None, None), pad, "}\n")
        } else {
            let (kv, env2) = xar_env_alloc(sym("__xar_case_k"), env, "rust", true);
            concat(pad, "let ", kv, " = ", kstr, ";\n", xar_render_case_if(kv, clauses, mode, lvl, env2, stbl, "rust", true, None))
        }
    }
}

/// Render a single literal `case` key into a Rust `match` pattern token.
pub fn xar_rust_lit_pat_str(k: Val) -> Val {
    if k.is_none() {
        "None"
    } else if al_eq(k, true) {
        "true"
    } else if (numberp(k) || f64p(k)) {
        xar_num_lit(k, "rust")
    } else if stringp(k) {
        xar_escape_str(k)
    } else {
        "_"
    }
}

/// Join multiple literal `case` keys into a Rust `k1 | k2` pattern.
pub fn xar_rust_lit_pat_list(ks: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        string_join(reverse(acc), " | ")
    } else {
        xar_rust_lit_pat_list(tail(ks), cons(xar_rust_lit_pat_str(head(ks)), acc))
    }
}

/// Emit Rust `match` arms for a literal-key `(case ...)`, appending an exhaustive `_ =>` arm when no
/// default clause exists.
pub fn xar_render_rust_case_match(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, has_else: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        let acc2 = if (!al_truthy(&(has_else))) {
            cons(concat(xar_indent(lvl), "_ => ", (if (mode == "ret") { "None,\n" } else { "{},\n" })), acc)
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_render_rust_case_match(rem, mode, lvl, env, stbl, has_else, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let is_else = xar_case_default_p(kpat);
            let pstr = (if al_truthy(&(is_else)) { "_" } else { xar_rust_lit_pat_list(xar_case_keys(kpat), None) });
            let pad = xar_indent(lvl);
            let hdr = concat(pad, pstr, " => {\n");
            let bstr = xar_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, "rust", None);
            let cls = concat(pad, "}\n");
            xar_render_rust_case_match(rem, mode, lvl, env, stbl, (if al_truthy(&(has_else)) { has_else } else { is_else }), cons(cls, cons(bstr, cons(hdr, acc))))
        }
    }
}

/// Render `match` clauses against an already-bound scrutinee variable, choosing native `match` or
/// `if`-chain per target.
pub fn xar_render_match_clauses_on_var(mv: Val, clauses: Val, mode: Val, lvl: Val, env2: Val, stbl: Val, lang: Val, is_adt: Val) -> Val {
    if (lang == "py") {
        if al_truthy(&(xar_py_match_all_ok_in_p(clauses, env2, stbl))) {
            concat(xar_lang_indent(lang, lvl), "match ", mv, ":\n", xar_render_py_match_clauses(clauses, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, None))
        } else {
            xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, "py", true, is_adt, None)
        }
    } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, lang, true, is_adt, None)
    } else if al_truthy(&(xar_rust_match_all_ok_in_p(clauses, env2, stbl))) {
        concat(xar_lang_indent(lang, lvl), "match ", mv, " {\n", xar_render_rust_match_clauses(clauses, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, None, None), xar_lang_indent(lang, lvl), "}\n")
    } else {
        xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, "rust", true, is_adt, None)
    }
}

/// Evaluate a `match` scrutinee once and dispatch its clauses to Python `match`, Rust `match`, or a
/// JS/TS/fallback `if`-chain.
pub fn xar_render_match_stmt(scrut: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let sstr = xar_render_expr(scrut, env, stbl, lang);
    let pad = xar_lang_indent(lang, lvl);
    let is_adt = xar_match_adt_in_p(clauses, env, stbl);
    if (lang == "py") {
        if al_truthy(&(xar_py_match_all_ok_in_p(clauses, env, stbl))) {
            concat(pad, "match ", sstr, ":\n", xar_render_py_match_clauses(clauses, mode, al_wrap((lvl + 1)), env, stbl, is_adt, None))
        } else {
            let (mv, env2) = xar_env_alloc(sym("__xar_m"), env, "py", true);
            concat(pad, mv, " = ", sstr, "\n", xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, "py", true, is_adt, None))
        }
    } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        let (mv, env2) = xar_env_alloc(sym("__xar_m"), env, lang, true);
        concat(pad, "const ", mv, " = ", sstr, ";\n", xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl, lang, true, is_adt, None))
    } else if al_truthy(&(xar_rust_match_all_ok_in_p(clauses, env, stbl))) {
        let stbl_m = if ((!stbl.is_none()) && (stbl.contains_key("__cur_bounds") || stbl.contains_key("__has_traits"))) {
            map_put(stbl, "__cur_match_scrut_ty", xar_infer_arg_ty(scrut, stbl))
        } else {
            stbl
        };
        concat(pad, "match ", sstr, " {\n", xar_render_rust_match_clauses(clauses, mode, al_wrap((lvl + 1)), env, stbl_m, is_adt, None, None), pad, "}\n")
    } else {
        let (mv, env2) = xar_env_alloc(sym("__xar_m"), env, "rust", true);
        let stbl_m = if ((!stbl.is_none()) && (stbl.contains_key("__cur_bounds") || stbl.contains_key("__has_traits"))) {
            map_put(stbl, "__cur_match_scrut_ty", xar_infer_arg_ty(scrut, stbl))
        } else {
            stbl
        };
        concat(pad, "let ", mv, " = ", sstr, ";\n", xar_render_if_match_clauses(mv, clauses, mode, lvl, env2, stbl_m, "rust", true, is_adt, None))
    }
}

/// Render an actor `(recv-match ...)` statement using `recv()` or `recv_timeout(...)` with optional
/// `:after` timeout handling.
pub fn xar_render_recv_match_stmt(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let (pcls, has_after, to_e, abody) = xar_split_recv_clauses(clauses, None);
    let pad = xar_lang_indent(lang, lvl);
    let is_adt = xar_match_adt_in_p(pcls, env, stbl);
    let stbl_r = (if (lang == "rust") { xar_stbl_clear_match_scrut(stbl) } else { stbl });
    if (!al_truthy(&(has_after))) {
        let (mv, env2) = xar_env_alloc(sym("__xar_msg"), env, lang, true);
        if (lang == "py") {
            concat(pad, mv, " = recv()  # recv-match\n", if pcls.is_none() {
                xar_emit_pass(mode, lvl, lang)
            } else {
                xar_render_match_clauses_on_var(mv, pcls, mode, lvl, env2, stbl, lang, is_adt)
            })
        } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            concat(pad, "const ", mv, " = recv(); // recv-match\n", if pcls.is_none() {
                xar_emit_pass(mode, lvl, lang)
            } else {
                xar_render_match_clauses_on_var(mv, pcls, mode, lvl, env2, stbl, lang, is_adt)
            })
        } else {
            concat(pad, "let ", mv, " = recv(); // recv-match\n", if pcls.is_none() {
                xar_emit_pass(mode, lvl, lang)
            } else {
                xar_render_match_clauses_on_var(mv, pcls, mode, lvl, env2, stbl_r, lang, is_adt)
            })
        }
    } else {
        let (msgv, env1) = xar_env_alloc(sym("__xar_msg"), env, lang, true);
        let (mv, env2) = xar_env_alloc(sym("__xar_m"), env1, lang, true);
        let tstr = xar_render_expr(to_e, env, stbl, lang);
        let pad1 = xar_lang_indent(lang, al_wrap((lvl + 1)));
        let astr = xar_render_stmts(abody, mode, al_wrap((lvl + 1)), env1, stbl, lang, None);
        let mstr = if pcls.is_none() {
            xar_emit_pass(mode, al_wrap((lvl + 1)), lang)
        } else {
            xar_render_match_clauses_on_var(mv, pcls, mode, al_wrap((lvl + 1)), env2, stbl_r, lang, is_adt)
        };
        if (lang == "py") {
            concat(pad, msgv, " = recv_timeout(", tstr, ")  # recv-match\n", pad, "if ", msgv, " is None:\n", astr, pad, "else:\n", (if pcls.is_none() { "" } else { concat(pad1, mv, " = ", msgv, "[1]\n") }), mstr)
        } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
            concat(pad, "const ", msgv, " = recvTimeout(", tstr, "); // recv-match\n", pad, "if (", msgv, " === null) {\n", astr, pad, "} else {\n", (if pcls.is_none() { "" } else { concat(pad1, "const ", mv, " = ", msgv, "[1];\n") }), mstr, pad, "}\n")
        } else {
            let astr2 = xar_render_stmts(abody, mode, al_wrap((lvl + 2)), env1, stbl, "rust", None);
            let mstr2 = if pcls.is_none() {
                xar_emit_pass(mode, al_wrap((lvl + 2)), lang)
            } else {
                xar_render_match_clauses_on_var(mv, pcls, mode, al_wrap((lvl + 2)), env2, stbl_r, "rust", is_adt)
            };
            let pad2 = xar_lang_indent(lang, al_wrap((lvl + 2)));
            concat(pad, "let ", msgv, " = recv_timeout(", tstr, "); // recv-match\n", pad, "match ", msgv, " {\n", pad1, "None => {\n", astr2, pad1, "}\n", pad1, "Some(", mv, ") => {\n", (if pcls.is_none() { pad2 } else { "" }), mstr2, pad1, "}\n", pad, "}\n")
        }
    }
}

/// Return true if any statement in a sequence emits block-level local declarations.
pub fn xar_stmts_any_need_block_p(xs: Val, wrap_arena: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xar_stmt_needs_block_p(head(xs), wrap_arena))) {
        true
    } else {
        xar_stmts_any_need_block_p(tail(xs), wrap_arena)
    }
}

/// Return true when B is a valid 2-element `(var expr)` binding pair with a binder symbol.
// local
fn xar_monadic_pair_bnd_p(b: Val) -> bool {
    (
        pairp(b) &&
        (
            pairp(tail(b)) &&
            (
                tail(tail(b)).is_none() &&
                (symbolp(head(b)) && ((!head(b).is_none()) && (!(al_eq(head(b), true)))))
            )
        )
    )
}

/// Return true when BNDS is a proper list of valid `(var expr)` binding pairs.
// local
fn xar_monadic_pair_bnds_p(bnds: Val) -> bool {
    if bnds.is_none() {
        true
    } else if (pairp(bnds) && al_truthy(&(xar_monadic_pair_bnd_p(head(bnds))))) {
        xar_monadic_pair_bnds_p(tail(bnds))
    } else {
        None
    }
}

/// Parse `(let-result|let-some [(C1 C2)] ((v e) ...) body...)`, returning `(values ok bnds body)`.
// local
fn xar_monadic_parse_adt_let(args: Val) -> Val {
    if (!pairp(args)) {
        (None, None, None)
    } else {
        let a0 = head(args);
        let rem = tail(args);
        let has_ctors = (
            pairp(a0) &&
            (
                pairp(tail(a0)) &&
                (
                    tail(tail(a0)).is_none() &&
                    (
                        symbolp(head(a0)) &&
                        (
                            (!head(a0).is_none()) &&
                            (
                                (!(al_eq(head(a0), true))) &&
                                (symbolp(head(tail(a0))) && ((!head(tail(a0)).is_none()) && (!(al_eq(head(tail(a0)), true)))))
                            )
                        )
                    )
                )
            )
        );
        if al_truthy(&(has_ctors)) {
            if (pairp(rem) &&
                pairp(tail(rem)) &&
                al_truthy(&(xar_proper_list_p(tail(rem)))) &&
                al_truthy(&(xar_monadic_pair_bnds_p(head(rem))))) {
                (true, head(rem), tail(rem))
            } else {
                (None, None, None)
            }
        } else if (pairp(rem) &&
            al_truthy(&(xar_proper_list_p(rem))) &&
            al_truthy(&(xar_monadic_pair_bnds_p(a0)))) {
            (true, a0, rem)
        } else {
            (None, None, None)
        }
    }
}

/// Parse bare or module-qualified `os-let`, `os-try`, `let-result`, or `let-some` forms into `(values kind pfx bnds body)`.
// local
fn xar_monadic_parse(expr: Val) -> Val {
    if (!(pairp(expr) && symbolp(head(expr)))) {
        ("", "", None, None)
    } else {
        let (pfx, bare) = xar_bare_head(head(expr).to_string());
        let args = tail(expr);
        if (bare == "os-let") {
            if (pairp(args) &&
                pairp(tail(args)) &&
                al_truthy(&(xar_proper_list_p(tail(args)))) &&
                al_truthy(&(xar_monadic_pair_bnds_p(head(args))))) {
                ("os-let", pfx, head(args), tail(args))
            } else {
                ("", "", None, None)
            }
        } else if (bare == "os-try") {
            if (pairp(args) &&
                pairp(tail(args)) &&
                al_truthy(&(xar_proper_list_p(tail(args)))) &&
                al_truthy(&(xar_monadic_pair_bnd_p(head(args))))) {
                ("os-try", pfx, vec![head(args)], tail(args))
            } else {
                ("", "", None, None)
            }
        } else if al_truthy(&(xar_str_eq2(bare, "let-result", "let-some"))) {
            let (ok, bnds, body) = xar_monadic_parse_adt_let(args);
            if al_truthy(&(ok)) {
                (bare, pfx, bnds, body)
            } else {
                ("", "", None, None)
            }
        } else {
            ("", "", None, None)
        }
    }
}

/// Return true when EXPR is a structurally valid bare or qualified `os-let`/`os-try`/`let-result`/`let-some` form.
pub fn xar_monadic_form_p(expr: Val) -> bool {
    let (kind, _pfx, _bnds, _body) = xar_monadic_parse(expr);
    (kind.len() > 0)
}

/// Format the optional module qualifier prefix (`os::` in Rust, `os.` in Py/JS/TS, or `""` if bare).
// local
fn xar_monadic_qual(pfx: String, env: Val, lang: String) -> String {
    if (pfx.len() == 0) {
        ""
    } else {
        let al = (if env.is_none() { None } else { xar_env_aliases(env) });
        let ts_al = if ((lang == "ts") && (!al.is_none())) {
            al.get(concat("__ts_alias_", string_downcase(pfx)))
        } else {
            None
        };
        let q = (if (!ts_al.is_none()) { ts_al } else { xar_fmt_mod_path(pfx, lang, xar_env_kw(env)) });
        concat(q, (if (lang == "rust") { "::" } else { "." }))
    }
}

/// Wrap one rendered monadic RHS expression for `os-let`, `os-try`, `let-result`, or `let-some`.
// local
fn xar_monadic_wrap_rhs(kind: String, qual: String, rstr: String, lang: String) -> String {
    if (kind == "os-let") {
        concat(qual, (if al_truthy(&(xar_is_camel(lang))) { "osStep(" } else { "os_step(" }), rstr, ")")
    } else if (kind == "os-try") {
        concat(qual, (if al_truthy(&(xar_is_camel(lang))) { "osTry(" } else { "os_try(" }), rstr, ")")
    } else if (lang == "rust") {
        let needs_p = al_or(
            (if (rstr.len() >= 3) { string_eq_at(rstr, 0, "if ") } else { None }),
            || ((rstr.len() > 0) && (al_at(rstr, 0) == 45))
        );
        if al_truthy(&(needs_p)) {
            concat("(", rstr, ")?")
        } else {
            concat(rstr, "?")
        }
    } else if (kind == "let-result") {
        concat((if al_truthy(&(xar_is_camel(lang))) { "unwrapOk(" } else { "unwrap_ok(" }), rstr, ")")
    } else {
        concat((if al_truthy(&(xar_is_camel(lang))) { "unwrapSome(" } else { "unwrap_some(" }), rstr, ")")
    }
}

/// Allocate a sequential monadic binder, keeping `_` unrenamed in Python/Rust while deduplicating in JS/TS.
// local
fn xar_monadic_alloc_var(vsym: Val, env: Val, lang: String) -> Val {
    let dedup = if (symbolp(vsym) && (vsym.to_string() == "_") && (!(al_truthy(&(xar_str_eq2(lang, "js", "ts")))))) {
        None
    } else {
        true
    };
    xar_env_alloc_wild(vsym, env, lang, dedup)
}

/// Emit the one-line explanatory comment heading a flattened monadic binding block.
// local
fn xar_monadic_comment(kind: String, pad: String, lang: String) -> String {
    let pfx = (if (lang == "py") { "# " } else { "// " });
    if (kind == "os-let") {
        concat(pad, pfx, "os-let: sequential kernel requests (exits 1 on capability denial)\n")
    } else if (kind == "let-result") {
        concat(pad, pfx, "let-result: short-circuits on Err\n")
    } else if (kind == "let-some") {
        concat(pad, pfx, "let-some: short-circuits on None\n")
    } else {
        ""
    }
}

/// Sequentially bind monadic `(var rhs)` pairs in `env` at indentation level `lvl`.
// local
fn xar_monadic_emit_loop(bnds: Val, kind: String, qual: String, lvl: i64, env: Val, stbl: Val, lang: String, acc: Val) -> Val {
    if bnds.is_none() {
        (env, bytes_concat(reverse(acc)))
    } else {
        let b = head(bnds);
        let vsym = head(b);
        let rhs = head(tail(b));
        let rstr = xar_render_expr(rhs, env, stbl, lang);
        let wrapped = xar_monadic_wrap_rhs(kind, qual, rstr, lang);
        let (nm, env2) = xar_monadic_alloc_var(vsym, env, lang);
        let pad = xar_lang_indent(lang, lvl);
        let line = xar_emit_let_line(nm, wrapped, None, None, pad, lang);
        xar_monadic_emit_loop(tail(bnds), kind, qual, lvl, env2, stbl, lang, cons(line, acc))
    }
}

/// Flatten `os-let`, `os-try`, `let-result`, or `let-some` into sequential statements at level `lvl`.
// local
fn xar_render_monadic_stmt(expr: Val, mode: Val, lvl: i64, env: Val, stbl: Val, lang: String, acc: Val) -> Val {
    let (kind, pfx, bnds, body) = xar_monadic_parse(expr);
    let qual = xar_monadic_qual(pfx, env, lang);
    let pad = xar_lang_indent(lang, lvl);
    let cmt = (if bnds.is_none() { "" } else { xar_monadic_comment(kind, pad, lang) });
    let (env2, bstr) = xar_monadic_emit_loop(bnds, kind, qual, lvl, env, stbl, lang, None);
    let hdr = concat(cmt, bstr);
    xar_render_stmts(body, mode, lvl, env2, stbl, lang, (if (hdr.len() == 0) { acc } else { cons(hdr, acc) }))
}

/// Lower expression-position monadic bindings in Python into nested immediately invoked lambdas.
// local
fn xar_py_monadic_expr_loop(bnds: Val, kind: String, qual: String, body: Val, env: Val, stbl: Val) -> Val {
    if bnds.is_none() {
        xar_render_progn_expr(body, env, stbl, "py")
    } else {
        let b = head(bnds);
        let vsym = head(b);
        let rhs = head(tail(b));
        let rstr = xar_render_expr(rhs, env, stbl, "py");
        let wrapped = xar_monadic_wrap_rhs(kind, qual, rstr, "py");
        let (nm, env2) = xar_env_alloc_wild(vsym, env, "py", true);
        let inner = xar_py_monadic_expr_loop(tail(bnds), kind, qual, body, env2, stbl);
        xar_py_fmt_iife_lambda(nm, inner, wrapped)
    }
}

/// Lower expression-position `os-let`/`os-try`/`let-result`/`let-some` in Python via nested lambdas.
pub fn xar_py_monadic_expr(expr: Val, env: Val, stbl: Val) -> Val {
    let (kind, pfx, bnds, body) = xar_monadic_parse(expr);
    xar_py_monadic_expr_loop(bnds, kind, xar_monadic_qual(pfx, env, "py"), body, env, stbl)
}

/// Return true when a non-tail statement emits block-level local declarations that need `{ ... }`
/// scoping in brace-delimited targets (JS/TS/Rust/Go) to avoid duplicate bindings across siblings.
pub fn xar_stmt_needs_block_p(expr: Val, wrap_arena: Val) -> Val {
    if (pairp(expr) && symbolp(head(expr))) {
        let hn = head(expr).to_string();
        if ((hn == "let") ||
            (hn == "par-let") ||
            (hn == "let*") ||
            (hn == "mv-let") ||
            (hn == "bind") ||
            (hn == "->>") ||
            (hn == "match") ||
            (hn == "case") ||
            (hn == "recv-match") ||
            al_truthy(&(xar_monadic_form_p(expr)))) {
            true
        } else if (hn == "progn") {
            xar_stmts_any_need_block_p(tail(expr), wrap_arena)
        } else if (al_truthy(&(wrap_arena)) && (hn == "with-arena")) {
            xar_stmts_any_need_block_p(tail(expr), wrap_arena)
        } else {
            None
        }
    } else {
        None
    }
}

/// Emit the arena annotation and target-specific block while preserving return mode.
// local
fn xar_render_stmt_arena(args: Val, mode: Val, lvl: i64, env: Val, stbl: Val, lang: String, acc: XarStrlist) -> String {
    let pad = xar_lang_indent(lang, lvl);
    let cbody = (if args.is_none() { vec![None] } else { args });
    if (lang == "py") {
        bytes_concat(reverse(cons(concat(pad, "# with-arena\n", xar_render_stmts(cbody, mode, lvl, env, stbl, "py", None)), acc)))
    } else if (al_truthy(&(xar_str_eq2(lang, "js", "ts"))) && (!(mode == "result"))) {
        let pad1 = xar_lang_indent(lang, al_wrap((lvl + 1)));
        let bstr = xar_render_stmts(cbody, mode, al_wrap((lvl + 1)), env, stbl, lang, None);
        bytes_concat(reverse(cons(concat(pad, "{\n", pad1, "// with-arena\n", bstr, pad, "}\n"), acc)))
    } else if (lang == "rust") {
        let pad1 = xar_lang_indent(lang, al_wrap((lvl + 1)));
        let bstr = xar_render_stmts(cbody, mode, al_wrap((lvl + 1)), env, stbl, "rust", None);
        bytes_concat(reverse(cons(concat(pad, "{\n", pad1, "// with-arena\n", bstr, pad, "}\n"), acc)))
    } else {
        bytes_concat(reverse(cons(concat(pad, "// with-arena\n", xar_render_stmts(cbody, mode, lvl, env, stbl, lang, None)), acc)))
    }
}

/// Emit the target exception boundary with its return-value handling.
// local
fn xar_render_stmt_catch_return(args: Val, mode: Val, lvl: i64, env: Val, stbl: Val, lang: String, acc: XarStrlist) -> String {
    let pad = xar_lang_indent(lang, lvl);
    let cbody = (if args.is_none() { vec![None] } else { args });
    let bstr = xar_render_stmts(cbody, mode, al_wrap((lvl + 1)), env, stbl, lang, None);
    let s = (if (lang == "py") { concat(pad, "try:\n", bstr, pad, "except ReturnVal as _rv:\n", xar_indent(al_wrap((lvl + 1))), (if (mode == "ret") { "return _rv.value\n" } else { (if (mode == "result") { "result = _rv.value\n" } else { "_rv.value\n" }) })) } else { (if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) { concat(pad, "try {\n", bstr, pad, "} catch (_rv) {\n", xar_indent2(al_wrap((lvl + 1))), (if (mode == "ret") { "return _rv;\n" } else { "void _rv;\n" }), pad, "}\n") } else { concat(pad, "catch_return(|| {\n", bstr, pad, "})\n") }) });
    bytes_concat(reverse(cons(s, acc)))
}

/// Render statement sequences, flattening tail bindings and sequencing in constant stack space.
pub fn xar_render_stmts(stmts: Val, mode: Val, lvl: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if (!pairp(stmts)) {
        bytes_concat(reverse(cons(xar_emit_pass(mode, lvl, lang), acc)))
    } else {
        let cur = head(stmts);
        let rem = tail(stmts);
        if pairp(rem) {
            let s1 = if ((!(lang == "py")) && al_truthy(&(xar_stmt_needs_block_p(cur, None)))) {
                {
                    let pad = xar_lang_indent(lang, lvl);
                    concat(pad, "{\n", xar_render_stmts(vec![cur], "void", al_wrap((lvl + 1)), env, stbl, lang, None), pad, "}\n")
                }
            } else {
                xar_render_stmts(vec![cur], "void", lvl, env, stbl, lang, None)
            };
            xar_render_stmts(rem, mode, lvl, env, stbl, lang, cons(s1, acc))
        } else if (pairp(cur) && symbolp(head(cur))) {
            let hn = head(cur).to_string();
            let args = tail(cur);
            if (hn == "progn") {
                if args.is_none() {
                    bytes_concat(reverse(cons(xar_emit_pass(mode, lvl, lang), acc)))
                } else {
                    xar_render_stmts(args, mode, lvl, env, stbl, lang, acc)
                }
            } else if (hn == "with-arena") {
                xar_render_stmt_arena(args, mode, lvl, env, stbl, lang, acc)
            } else if (al_truthy(&(xar_str_eq2(hn, "let", "par-let"))) && pairp(args)) {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                let is_par = (hn == "par-let");
                let pad = xar_lang_indent(lang, lvl);
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_render_stmts(body, mode, lvl, env, stbl, lang, acc)
                } else {
                    let dedup = true;
                    let (pbnds, env2) = xar_let_prep_loop(bnds, env, env, stbl, lang, dedup, None);
                    let cmt = if al_truthy(&(is_par)) {
                        concat(pad, (if (lang == "py") { "# par-let\n" } else { "// par-let\n" }))
                    } else {
                        ""
                    };
                    let bstr = concat(cmt, xar_emit_let_bnds(pbnds, lvl, lang, None));
                    let stbl2 = xar_t15_pjtr_let_tys(stbl, bnds, None, env, lang);
                    xar_render_stmts(body, mode, lvl, env2, stbl2, lang, cons(bstr, acc))
                }
            } else if ((hn == "let*") && pairp(args)) {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_render_stmts(body, mode, lvl, env, stbl, lang, acc)
                } else {
                    let (env2, bstr) = xar_letstar_emit_loop(bnds, lvl, env, stbl, lang, None);
                    let stbl2 = xar_t15_pjtr_let_tys(stbl, bnds, true, env, lang);
                    xar_render_stmts(body, mode, lvl, env2, stbl2, lang, cons(bstr, acc))
                }
            } else if (al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) && pairp(args) && pairp(tail(args))) {
                let vars = head(args);
                let prod = head(tail(args));
                let body = (if tail(tail(args)).is_none() { vec![None] } else { tail(tail(args)) });
                let (env2, bstr) = xar_emit_mvlet(vars, prod, lvl, env, stbl, lang);
                let stbl2 = xar_t15_pjtr_mvlet_tys(stbl, vars, prod, lang);
                xar_render_stmts(body, mode, lvl, env2, stbl2, lang, cons(bstr, acc))
            } else if (hn == "if") {
                let n = xar_proper_list_len(args);
                if (n < 2) {
                    bytes_concat(reverse(cons(xar_emit_pass(mode, lvl, lang), acc)))
                } else {
                    let tst = head(args);
                    let thn = head(tail(args));
                    let els = (if (n >= 3) { head(tail(tail(args))) } else { None });
                    let s = xar_render_if_chain(tst, thn, els, mode, lvl, env, stbl, lang, true, None);
                    bytes_concat(reverse(cons(s, acc)))
                }
            } else if (hn == "cond") {
                let s = xar_render_cond_chain(args, mode, lvl, env, stbl, lang, true, None);
                bytes_concat(reverse(cons(s, acc)))
            } else if (hn == "->>") {
                xar_render_stmts(vec![xar_desugar_thread(args, env)], mode, lvl, env, stbl, lang, acc)
            } else if ((hn == "case") && pairp(args)) {
                let s = xar_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl, lang);
                bytes_concat(reverse(cons(s, acc)))
            } else if ((hn == "match") && pairp(args)) {
                let s = xar_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl, lang);
                bytes_concat(reverse(cons(s, acc)))
            } else if ((hn == "recv-match") && pairp(args)) {
                let s = xar_render_recv_match_stmt(args, mode, lvl, env, stbl, lang);
                bytes_concat(reverse(cons(s, acc)))
            } else if (hn == "error") {
                let pad = xar_lang_indent(lang, lvl);
                let vals = xar_render_expr_list(args, env, stbl, lang, None);
                let arg_s = (if vals.is_none() { "\"error\"" } else { string_join(vals, ", ") });
                let line = (if (lang == "py") { concat(pad, "raise RuntimeError(", arg_s, ")\n") } else { (if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) { concat(pad, "throw new Error(", arg_s, ");\n") } else { concat(pad, "panic!(\"{}\", ", al_list_head_or(vals, "\"error\""), ");\n") }) });
                bytes_concat(reverse(cons(line, acc)))
            } else if (hn == "catch-return") {
                xar_render_stmt_catch_return(args, mode, lvl, env, stbl, lang, acc)
            } else if (hn == "return-val") {
                let pad = xar_lang_indent(lang, lvl);
                let vstr = (if args.is_none() { xar_lit_nil(lang) } else { xar_render_expr(head(args), env, stbl, lang) });
                let line = (if (lang == "py") { concat(pad, "raise ReturnVal(", vstr, ")\n") } else { (if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) { concat(pad, "throw ", vstr, ";\n") } else { concat(pad, "return ", vstr, ";\n") }) });
                bytes_concat(reverse(cons(line, acc)))
            } else if (hn == "values") {
                let vals = xar_render_expr_list(args, env, stbl, lang, None);
                let vstr = (if (xar_proper_list_len(vals) == 1) { head(vals) } else { (if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) { concat("[", string_join(vals, ", "), "]") } else { (if (xar_proper_list_len(vals) == 0) { "()" } else { concat("(", string_join(vals, ", "), ")") }) }) });
                bytes_concat(reverse(cons(xar_emit_ret_str(vstr, mode, lvl, lang), acc)))
            } else if (xar_env_rmap(env).get(hn).is_none() && al_truthy(&(xar_monadic_form_p(cur)))) {
                xar_render_monadic_stmt(cur, mode, lvl, env, stbl, lang, acc)
            } else {
                let estr = xar_render_expr(cur, env, stbl, lang);
                bytes_concat(reverse(cons(xar_emit_ret_str(estr, mode, lvl, lang), acc)))
            }
        } else {
            let estr = xar_render_expr(cur, env, stbl, lang);
            bytes_concat(reverse(cons(xar_emit_ret_str(estr, mode, lvl, lang), acc)))
        }
    }
}

/// Unwrap a typed `&rest` annotation to the per-element type every target's variadic syntax expects:
/// a bare type alias is expanded first (so `(type Ids (list i64))` yields `i64`, never `Vec<Ids>`),
/// `(list T)`, `(vec T)`, and `(pvec T)` yield `T`, and a bare or empty sequence annotation yields
/// `any` so the element type is never wrapped in a sequence twice.
pub fn xar_rest_elem_ty(ty: Val, env: Val, stbl: Val) -> Val {
    let ety = xar_expand_ty_alias(ty, env, stbl, 8);
    if (symbolp(ety) &&
        al_truthy(&({
            let nm = string_downcase(ety.to_string());
            ((nm == "list") || ((nm == "vec") || ((nm == "vector") || (nm == "pvec"))))
        }))) {
        sym("any")
    } else if (pairp(ety) &&
        symbolp(head(ety)) &&
        al_truthy(&(xar_proper_list_p(ety))) &&
        al_truthy(&({
            let hn = string_downcase(head(ety).to_string());
            ((hn == "list") || ((hn == "vec") || (hn == "pvec")))
        }))) {
        if pairp(tail(ety)) {
            head(tail(ety))
        } else {
            sym("any")
        }
    } else {
        ty
    }
}

/// Bind function parameters in lexical scope while collecting rendered types, `&rest`/dotted
/// variadic flags, parameter refinement predicates, and `!unique` notes.
pub fn xar_bind_typed_params_rest(ps: Val, is_macro: Val, env: Val, stbl: Val, lang: Val, acc_n: Val, acc_t: Val, acc_p: Val, acc_u: Val) -> Val {
    let kw = xar_env_kw(env);
    if ps.is_none() {
        (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    } else if (pairp(ps) && symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
        if pairp(tail(ps)) {
            let (sym_2, has_ty, ty, has_pred, pred) = xar_split_typed_param(head(tail(ps)));
            let (nm, env2) = xar_env_alloc_wild(sym_2, env, lang, true);
            let stbl_r = (if (lang == "rust") { xar_stbl_rust_dyn(stbl, lang) } else { stbl });
            let tys = if al_truthy(&(has_ty)) {
                xar_render_type_in(xar_rest_elem_ty(ty, env, stbl), lang, kw, env, stbl_r)
            } else {
                None
            };
            let nacc_p = (if al_truthy(&(has_pred)) { cons(pred, acc_p) } else { acc_p });
            let nacc_u = if (al_truthy(&(has_ty)) && al_truthy(&(xar_ty_is_unique_p(ty)))) {
                cons(concat(nm, ": ", ty.to_string()), acc_u)
            } else {
                acc_u
            };
            (reverse(cons(nm, acc_n)), reverse(cons(tys, acc_t)), true, reverse(nacc_p), reverse(nacc_u), env2)
        } else {
            (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
        }
    } else if pairp(ps) {
        let (sym_2, has_ty, ty, has_pred, pred) = xar_split_typed_param(head(ps));
        let (nm, env2) = xar_env_alloc_wild(sym_2, env, lang, true);
        let tys = (if al_truthy(&(has_ty)) { xar_t21_bor_view(ty, lang, kw, env, stbl) } else { None });
        let nacc_p = (if al_truthy(&(has_pred)) { cons(pred, acc_p) } else { acc_p });
        let nacc_u = if (al_truthy(&(has_ty)) && al_truthy(&(xar_ty_is_unique_p(ty)))) {
            cons(concat(nm, ": ", ty.to_string()), acc_u)
        } else {
            acc_u
        };
        xar_bind_typed_params_rest(tail(ps), is_macro, env2, stbl, lang, cons(nm, acc_n), cons(tys, acc_t), nacc_p, nacc_u)
    } else if symbolp(ps) {
        let (nm, env2) = xar_env_alloc_wild(ps, env, lang, true);
        (reverse(cons(nm, acc_n)), reverse(cons(None, acc_t)), is_macro, reverse(acc_p), reverse(acc_u), env2)
    } else {
        (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    }
}

/// Bind function parameters and return `(values param-names param-types has-rest new-env)` without
/// refinement or uniqueness lists (non-macro).
pub fn xar_bind_typed_params_loop(ps: Val, env: Val, stbl: Val, lang: Val, acc_n: Val, acc_t: Val) -> Val {
    let (nms, tys, has_rest, _ps, _us, env2) = xar_bind_typed_params_rest(ps, None, env, stbl, lang, acc_n, acc_t, None, None);
    (nms, tys, has_rest, env2)
}

/// Bind parameter names and variadic rest flag in lexical scope, discarding type annotations (used for
/// untyped lambdas).
pub fn xar_bind_params(ps: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let (nms, _tys, has_rest, env2) = xar_bind_typed_params_loop(ps, env, stbl, lang, None, None);
    (nms, has_rest, env2)
}

/// Format Python function parameters, emitting `*name` for trailing `&rest` params and `: Type` where
/// annotated.
pub fn xar_fmt_py_params_ex(pnames: Val, ptypes: Val, has_rest: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let pfx = (if (al_truthy(&(has_rest)) && tail(pnames).is_none()) { "*" } else { "" });
        let entry = (if ty.is_none() { concat(pfx, nm) } else { concat(pfx, nm, ": ", ty) });
        xar_fmt_py_params_ex(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))
    }
}

/// Format JavaScript function parameters, emitting `...name` for a trailing `&rest` parameter.
pub fn xar_fmt_js_params(pnames: Val, has_rest: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let entry = (if (al_truthy(&(has_rest)) && tail(pnames).is_none()) { concat("...", nm) } else { nm });
        xar_fmt_js_params(tail(pnames), has_rest, cons(entry, acc))
    }
}

/// Format TypeScript function parameters, emitting `...name: readonly T[]` for trailing `&rest` params
/// and defaulting untyped params to `unknown`.
pub fn xar_fmt_ts_params_ex(pnames: Val, ptypes: Val, has_rest: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let et = (if ty.is_none() { "unknown" } else { ty });
        let is_rest = (if al_truthy(&(has_rest)) { tail(pnames).is_none() } else { None });
        let entry = if al_truthy(&(is_rest)) {
            {
                let arr = if (al_truthy(&(xar_str_contains_p(et, "=>"))) ||
                        al_truthy(&(xar_str_contains_p(et, " | "))) ||
                        ((et.len() >= 9) &&
                            ((&et[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "readonly "))) {
                    concat("readonly (", et, ")[]")
                } else {
                    concat("readonly ", et, "[]")
                };
                concat("...", nm, ": ", arr)
            }
        } else {
            concat(nm, ": ", et)
        };
        xar_fmt_ts_params_ex(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))
    }
}

/// Format TypeScript function parameters, defaulting untyped parameters to `unknown`.
pub fn xar_fmt_ts_params(pnames: Val, ptypes: Val, acc: Val) -> Val {
    xar_fmt_ts_params_ex(pnames, ptypes, None, acc)
}

/// Format Rust function parameters, wrapping typed `&rest` params in `Vec<T>` and defaulting untyped
/// parameters to `Val`.
pub fn xar_fmt_rust_params_ex(pnames: Val, ptypes: Val, has_rest: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let is_rest = (if al_truthy(&(has_rest)) { tail(pnames).is_none() } else { None });
        let rt = (if ty.is_none() { "Val" } else { (if al_truthy(&(is_rest)) { concat("Vec<", ty, ">") } else { ty }) });
        xar_fmt_rust_params_ex(tail(pnames), tail(ptypes), has_rest, cons(concat(nm, ": ", rt), acc))
    }
}

/// Extend a function's lexical scope with `result -> result` so `(ensures ...)` postconditions
/// reference the captured return value.
pub fn xar_make_ens_env(env: Val, lang: Val) -> Val {
    let rmap = xar_env_rmap(env);
    let used = xar_env_used(env);
    let kw = xar_env_kw(env);
    vec![
        map_put(rmap, "result", "result"),
        map_put(used, "result", true),
        kw,
        xar_env_curmod(env),
        xar_env_aliases(env),
        xar_env_unqual(env)
    ]
}

/// Copy key/value entries from a map into a module-context map under a given key prefix (`__al_` or
/// `__uq_`).
pub fn xar_ctx_add_kv_loop(m: Val, pfx: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xar_ctx_add_kv_loop(m, pfx, tail(ks), map_put(acc, concat(pfx, head(ks)), m.get(head(ks))))
    }
}

/// Project the module, alias, and unqualified-import fields of a render environment into the flat map
/// format expected by type-context lookups.
pub fn xar_env_to_mod_ctx(env: Val) -> Val {
    if env.is_none() {
        HashMap::new()
    } else {
        let cm = xar_env_curmod(env);
        let al = xar_env_aliases(env);
        let uq = xar_env_unqual(env);
        let c0 = (if cm.is_none() { HashMap::new() } else { map_put(HashMap::new(), "__curmod", cm) });
        let c1 = (if al.is_none() { c0 } else { xar_ctx_add_kv_loop(al, "__al_", map_keys(al), c0) });
        if uq.is_none() {
            c1
        } else {
            xar_ctx_add_kv_loop(uq, "__uq_", map_keys(uq), c1)
        }
    }
}

/// Register explicitly listed `:only` symbols from an `(import ...)` in the unqualified-import lookup
/// map.
pub fn xar_env_add_only(uq: Val, tm: Val, xs: Val) -> Val {
    if xs.is_none() {
        uq
    } else if pairp(xs) {
        xar_env_add_only((if symbolp(head(xs)) { map_put(uq, string_downcase(head(xs).to_string()), tm) } else { uq }), tm, tail(xs))
    } else {
        uq
    }
}

/// Tail-recursively map a list of lowercased member names to their defining inline module.
pub fn xar_env_add_keys(uq: Val, tm: Val, ks: Val) -> Val {
    if ks.is_none() {
        uq
    } else {
        xar_env_add_keys(map_put(uq, head(ks), tm), tm, tail(ks))
    }
}

/// Reserve sanitized imported identifier names in the `used` set so local variables do not collide
/// with imported symbols.
pub fn xar_add_used_idents(ks: Val, lang: Val, kw: Val, used: Val) -> Val {
    if ks.is_none() {
        used
    } else {
        xar_add_used_idents(tail(ks), lang, kw, map_put(used, xar_sanitize_ident(head(ks), lang, kw), true))
    }
}

/// Bind disambiguated TypeScript external `:only` imported symbols in `rmap` when hoisted aliases
/// needed a `_2` suffix to avoid colliding with another external import or inline module root.
pub fn xar_ts_bind_only_rmap(onlys: Val, tm: Val, kw: Val, stbl: Val, rmap: Val) -> Val {
    if (!pairp(onlys)) {
        rmap
    } else {
        let s = head(onlys);
        if symbolp(s) {
            let raw = s.to_string();
            let san = xar_sanitize_ident(raw, "ts", kw);
            let chosen = if stbl.is_none() {
                san
            } else {
                al_map_get_or(stbl, concat("__ts_ext_only_", tm, ":", san), san)
            };
            let rm1 = (if (chosen == san) { rmap } else { map_put(rmap, raw, chosen) });
            xar_ts_bind_only_rmap(tail(onlys), tm, kw, stbl, rm1)
        } else {
            xar_ts_bind_only_rmap(tail(onlys), tm, kw, stbl, rmap)
        }
    }
}

/// Apply an `(import ...)` form to the lexical scope environment, updating aliases, unqualified
/// imports, disambiguated TypeScript external import bindings, and reserved `used` names.
pub fn xar_env_apply_import(env: Val, f: Val, stbl: Val, lang: Val) -> Val {
    if (!(pairp(tail(f)) && symbolp(head(tail(f))))) {
        env
    } else {
        let tm = string_downcase(head(tail(f)).to_string());
        let (has_al, alias, has_on, onlys) = xar_parse_import_opts(tail(tail(f)), None, None, None, None);
        let apfx = (if al_truthy(&(has_al)) { string_downcase(alias.to_string()) } else { tm });
        let kw = xar_env_kw(env);
        let al0 = xar_env_aliases(env);
        let al1a = map_put((if al0.is_none() { HashMap::new() } else { al0 }), apfx, tm);
        let is_ts_ext = ((lang == "ts") && (!(al_truthy(&(xar_inline_mod_p(tm, stbl))))));
        let has_only_l = if al_truthy(&(has_on)) {
            (if al_truthy(&(xar_proper_list_p(onlys))) { (!onlys.is_none()) } else { None })
        } else {
            None
        };
        let al1 = if (al_truthy(&(is_ts_ext)) && (!al_truthy(&(has_only_l)))) {
            {
                let want_id = if al_truthy(&(has_al)) {
                    xar_sanitize_ident(alias.to_string(), "ts", kw)
                } else {
                    xar_sanitize_ident(head(tail(f)).to_string(), "ts", kw)
                };
                let chosen = if stbl.is_none() {
                    want_id
                } else {
                    al_map_get_or(stbl, concat("__ts_ext_id_", tm, ":", want_id), want_id)
                };
                map_put(al1a, concat("__ts_alias_", apfx), chosen)
            }
        } else {
            al1a
        };
        let rm1 = if (al_truthy(&(is_ts_ext)) && al_truthy(&(has_only_l))) {
            xar_ts_bind_only_rmap(onlys, tm, kw, stbl, xar_env_rmap(env))
        } else {
            xar_env_rmap(env)
        };
        let uq0 = {
            let m = xar_env_unqual(env);
            if m.is_none() {
                HashMap::new()
            } else {
                m
            }
        };
        let uq1 = (if (al_truthy(&(has_on)) && al_truthy(&(xar_proper_list_p(onlys)))) { xar_env_add_only(uq0, tm, onlys) } else { (if al_truthy(&(has_al)) { uq0 } else { {
            let exp_all = (if stbl.is_none() { None } else { stbl.get(concat("__mod_exp_all_", tm)) });
            let exps = (if stbl.is_none() { None } else { stbl.get(concat("__mod_exps_", tm)) });
            if ((!al_truthy(&(exp_all))) && (!exps.is_none())) {
                xar_env_add_keys(uq0, tm, map_keys(exps))
            } else {
                let defs = (if stbl.is_none() { None } else { stbl.get(concat("__mod_defs_", tm)) });
                if defs.is_none() {
                    uq0
                } else {
                    xar_env_add_keys(uq0, tm, map_keys(defs))
                }
            }
        } }) });
        let u1 = xar_add_used_idents(map_keys(uq1), lang, kw, xar_env_used(env));
        let u2 = map_put(u1, xar_sanitize_ident(apfx, lang, kw), true);
        vec![rm1, u2, kw, xar_env_curmod(env), al1, uq1]
    }
}

/// Render `(requires ...)` or `(ensures ...)` contract clauses as Python `assert` or Rust
/// `debug_assert!` statements.
pub fn xar_render_contract_asserts(exprs: Val, kind: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if exprs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let es = xar_render_cond(head(exprs), env, stbl, lang);
        let line = if (lang == "py") {
            concat("    assert ", es, ", \"", kind, "\"\n")
        } else {
            concat("    debug_assert!(", es, ");\n")
        };
        xar_render_contract_asserts(tail(exprs), kind, env, stbl, lang, cons(line, acc))
    }
}

/// Format contract predicates as sanitized JSDoc `@requires` / `@ensures` tags for JS and TS.
pub fn xar_jsdoc_contract_tags(exprs: Val, tag: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if exprs.is_none() {
        reverse(acc)
    } else {
        let es = xar_sanitize_comment(xar_render_cond(head(exprs), env, stbl, lang), true);
        xar_jsdoc_contract_tags(tail(exprs), tag, env, stbl, lang, cons(concat("@", tag, " ", es), acc))
    }
}

/// Assemble a single-line JSDoc `/** ... */` block combining `@param` (with a `...` rest marker on a
/// variadic tail), `@returns`, `@caps`, `@unique`, and contract tags.
pub fn xar_js_jsdoc_tags(pnames: Val, ptypes: Val, has_ret: Val, ret_ty: Val, has_rest: Val, extra_tags: Val, acc: Val) -> Val {
    if pnames.is_none() {
        let acc1 = xar_rev_append(extra_tags, acc);
        let acc2 = (if al_truthy(&(has_ret)) { cons(concat("@returns {", ret_ty, "}"), acc1) } else { acc1 });
        if acc2.is_none() {
            ""
        } else {
            concat("/** ", xar_sanitize_comment(string_join(reverse(acc2), " "), true), " */\n")
        }
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let dots = (if (al_truthy(&(has_rest)) && tail(pnames).is_none()) { "..." } else { "" });
        xar_js_jsdoc_tags(tail(pnames), tail(ptypes), has_ret, ret_ty, has_rest, extra_tags, (if ty.is_none() { acc } else { cons(concat("@param {", dots, ty, "} ", nm), acc) }))
    }
}

/// Render `(decreases ...)` termination measures as indented comments at the top of a function body.
pub fn xar_render_decreases_comments(decs: Val, env: Val, stbl: Val, lang: Val, acc: Val) -> Val {
    if decs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let es = xar_sanitize_comment(xar_render_expr(head(decs), env, stbl, lang), None);
        let pad = xar_lang_indent(lang, 1);
        let cmt = (if (lang == "py") { "# decreases: " } else { "// decreases: " });
        let line = concat(pad, cmt, es, "\n");
        xar_render_decreases_comments(tail(decs), env, stbl, lang, cons(line, acc))
    }
}

/// Render a function's static capability annotation (`!caps: ...`) as a preceding header comment for
/// Python and Rust.
pub fn xar_render_cap_comment(cap_s: Val, lang: Val) -> Val {
    if (cap_s.is_none() || (cap_s.len() == 0)) {
        ""
    } else {
        let cmt = (if (lang == "py") { "# " } else { "// " });
        let clean = xar_sanitize_comment(cap_s, None);
        concat(cmt, "!caps: ", clean, "\n")
    }
}

/// Render `!unique` ownership annotations on parameters and return types as a preceding header comment
/// for Python and Rust.
pub fn xar_render_uniq_comment(uniq_notes: Val, lang: Val) -> Val {
    if uniq_notes.is_none() {
        ""
    } else {
        let cmt = (if (lang == "py") { "# " } else { "// " });
        concat(cmt, "!unique: ", xar_sanitize_comment(string_join(uniq_notes, ", "), None), "\n")
    }
}

/// Allocate function parameters cleanly without colliding with top-level `used` names, then merge
/// top-level `used` back for the body, keeping the parameter env's own entries (including the
/// `__xar_loc_*` shadow markers) so a parameter always masks a same-named global.
pub fn xar_bind_defun_params_keep_used(params: Val, is_macro: Val, env0: Val, stbl: Val, lang: Val) -> Val {
    let top_used = xar_env_used(env0);
    let param_env0 = xar_env_with_used(env0, HashMap::new());
    let (pnames, ptypes, has_rest, param_reqs, uniq_ps, env1_raw) = xar_bind_typed_params_rest(params, is_macro, param_env0, stbl, lang, None, None, None, None);
    let env1 = xar_env_with_used(
        env1_raw,
        xar_merge_used_loop(
            pnames,
            xar_merge_used_loop(xar_env_loc_marks(xar_env_used(env1_raw)), top_used)
        )
    );
    (pnames, ptypes, has_rest, param_reqs, uniq_ps, env1)
}

/// Render a `def`/`defun`/`def-`/`defun-local`/`defmacro` form with optional generic type parameters,
/// effect parameters, gradual types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
/// Extend a declaration's own type-parameter map with the enclosing scope's parameters (a
/// parameterized impl's `A`, or a trait's type variable spelled `Self`), own parameters winning.
pub fn xar_outer_tpset(otps: Val, onames: Val, kw: Val, tpset: Val) -> Val {
    if otps.is_none() {
        tpset
    } else {
        let nm = head(otps);
        let base = (if tpset.is_none() { HashMap::new() } else { tpset });
        xar_outer_tpset(tail(otps), onames, kw, if base.contains_key(nm) {
            base
        } else {
            map_put(base, nm, al_map_get_or((if onames.is_none() { HashMap::new() } else { onames }), nm, xar_pascal_ident(nm, kw)))
        })
    }
}

/// Render one definition. A symbol table carrying `__outer_tparams` (and optional `__outer_tp_names`)
/// scopes and bounds those enclosing type parameters without declaring them on this definition.
pub fn xar_render_defun_env_ex(form: Val, is_local: Val, is_macro: Val, env0: Val, stbl: Val, lang: Val) -> Val {
    let (_fn_sym, fn_raw, tparams0) = xar_split_fn_hdr(head(tail(form)));
    let (tparams_all, evars) = xar_partition_tparams(tparams0);
    let lenvs = xar_t12_len_tparams(form, tparams_all);
    let tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None);
    let params = head(tail(tail(form)));
    let rest = tail(tail(tail(form)));
    let kw = xar_env_kw(env0);
    let cm = xar_env_curmod(env0);
    let cmap = xar_hdr_constraints(head(tail(form)));
    let in_trait_impl = ((!stbl.is_none()) && stbl.contains_key("__in_trait_impl"));
    let base_fn0 = xar_sanitize_ident(fn_raw, lang, kw);
    let base_fn = (if ((lang == "rust") && (base_fn0 == "_")) { "_wild" } else { base_fn0 });
    let fn_name = if ((!cm.is_none()) && al_truthy(&(xar_str_eq2(lang, "py", "js")))) {
        xar_fix_ident_head(concat(xar_mod_flat_pfx(cm, lang, kw), "__", base_fn), kw)
    } else {
        base_fn
    };
    let mod_ctx = xar_env_to_mod_ctx(env0);
    let (tvars, tpset0) = xar_disambig_tparams(tparams, kw, None);
    let outer = (if stbl.is_none() { None } else { stbl.get("__outer_tparams") });
    let otps = xar_tparam_strs(outer, None);
    let onames = (if stbl.is_none() { None } else { stbl.get("__outer_tp_names") });
    let tpset = xar_t12_tpset_with_lens(xar_outer_tpset(otps, onames, kw, tpset0), lenvs);
    let stbl_in = if outer.is_none() {
        stbl
    } else {
        map_del(map_del(stbl, "__outer_tparams"), "__outer_tp_names")
    };
    let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
    let bounds = xar_tparam_bounds(tparams, cmap, None);
    let has_bounds = xar_any_bounds_p(bounds);
    let all_tps = xar_append_fast(otps, tparams);
    let all_bounds = xar_tparam_bounds(all_tps, xar_hdr_constraints_loop(outer, cmap), None);
    let has_all_bounds = xar_any_bounds_p(all_bounds);
    let bnote = if al_truthy(&(has_bounds)) {
        xar_bounds_note_in(tvars, bounds, env0, stbl, kw, lang, None)
    } else {
        ""
    };
    let stbl_tp0 = xar_stbl_with_evset(xar_stbl_with_tpset(stbl_in, tpset), evset);
    let stbl_tp1 = if al_truthy(&(has_all_bounds)) {
        xar_stbl_with_bounds_in(stbl_tp0, env0, all_tps, all_bounds, tpset)
    } else {
        stbl_tp0
    };
    let stbl_tp2 = xar_t18_rust_fn_types(lang, rest, has_all_bounds, stbl_tp1, params);
    let tgen_py0 = xar_py_tgen(tvars, bounds, env0, stbl, kw, None);
    let tgen_ts0 = xar_br_tgen(tvars, bounds, env0, stbl, kw, "ts", None);
    let tgen_rs = xar_br_tgen(tvars, bounds, env0, stbl, kw, "rust", None);
    let req_cmt = if (al_truthy(&(has_bounds)) && (lang == "py") && al_truthy(&(xar_multi_bound_p(bounds)))) {
        concat("# requires: ", xar_sanitize_comment(bnote, true), "\n")
    } else {
        ""
    };
    let tmpl_acc0 = if tvars.is_none() {
        None
    } else {
        {
            let base = vec![concat("@template ", string_join(tvars, ", "))];
            if (bnote.len() > 0) {
                xar_append_fast(base, vec![concat("@requires ", xar_sanitize_comment(bnote, true))])
            } else {
                base
            }
        }
    };
    let (tgen_py, tgen_ts, w_ps, w_docs, rs_where, stbl_tp) = xar_t15_pjtr_defun_where(
    head(tail(form)),
    params,
    env0,
    stbl_tp2,
    lang,
    kw,
    tgen_py0,
    tgen_ts0,
    tpset
);
    let tgen_br = (if (lang == "rust") { tgen_rs } else { tgen_ts });
    let tmpl_acc = xar_append_fast(tmpl_acc0, w_docs);
    let (has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body) = xar_split_defun_parts_ev(rest, evset);
    let (ret_ty_expr, has_rpred, rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
} else {
    (None, None, None)
};
    let (pnames, ptypes, has_rest, param_reqs, uniq_ps, env1) = xar_bind_defun_params_keep_used(params, is_macro, env0, stbl_tp, lang);
    let reqs = xar_append_fast(param_reqs, reqs0);
    let ens = (if al_truthy(&(has_rpred)) { cons(rpred, ens0) } else { ens0 });
    let ret_ty = if al_truthy(&(has_ret)) {
        xar_render_type_in(ret_ty_expr, lang, kw, env1, stbl_tp)
    } else {
        None
    };
    let uniq_all = if (al_truthy(&(has_ret)) && al_truthy(&(xar_ty_is_unique_p(ret_ty_expr)))) {
        xar_append_fast(uniq_ps, vec![concat("-> ", ret_ty_expr.to_string())])
    } else {
        uniq_ps
    };
    let cap_s = (if al_truthy(&(has_cap)) { xar_fmt_cap_spec(cap_spec) } else { (if (!evars.is_none()) { string_join(evars, " ") } else { None }) });
    let cap_tag = (if cap_s.is_none() { None } else { vec![concat("@caps ", xar_sanitize_comment(cap_s, true))] });
    let uniq_tag = if uniq_all.is_none() {
        None
    } else {
        vec![concat("@unique ", xar_sanitize_comment(string_join(uniq_all, ", "), true))]
    };
    let ens_env = xar_make_ens_env(env1, lang);
    let dec_s = xar_render_decreases_comments(decs, env1, stbl_tp, lang, None);
    let pstr0 = (if (lang == "py") { xar_fmt_py_params_ex(pnames, ptypes, has_rest, None) } else { (if (lang == "ts") { xar_fmt_ts_params_ex(pnames, ptypes, has_rest, None) } else { (if (lang == "rust") { xar_fmt_rust_params_ex(pnames, ptypes, has_rest, None) } else { xar_fmt_js_params(pnames, has_rest, None) }) }) });
    let pstr = xar_t15_pjtr_prepend_params(w_ps, pstr0);
    let loc_cmt = (if al_truthy(&(in_trait_impl)) { "" } else { (if al_truthy(&(is_macro)) { (if (lang == "py") { "# macro\n" } else { "// macro\n" }) } else { (if al_truthy(&(is_local)) { (if (lang == "py") { "# local\n" } else { "// local\n" }) } else { "" }) }) });
    if (lang == "py") {
        let cap_cmt = xar_render_cap_comment(cap_s, "py");
        let uniq_cmt = xar_render_uniq_comment(uniq_all, "py");
        let ret_ann = (if al_truthy(&(has_ret)) { concat(" -> ", ret_ty) } else { "" });
        let req_s = xar_render_contract_asserts(reqs, "requires", env1, stbl_tp, "py", None);
        let bstr = if ens.is_none() {
            xar_render_stmts(body, "ret", 1, env1, stbl_tp, "py", None)
        } else {
            concat(xar_render_stmts(body, "result", 1, env1, stbl_tp, "py", None), xar_render_contract_asserts(ens, "ensures", ens_env, stbl_tp, "py", None), "    return result\n")
        };
        concat(loc_cmt, req_cmt, cap_cmt, uniq_cmt, "def ", fn_name, tgen_py, "(", pstr, ")", ret_ann, ":\n", dec_s, req_s, bstr, "\n")
    } else if (lang == "js") {
        let ctags = xar_append_fast(
            cap_tag,
            xar_append_fast(
                uniq_tag,
                xar_append_fast(
                    xar_jsdoc_contract_tags(reqs, "requires", env1, stbl_tp, "js", None),
                    xar_jsdoc_contract_tags(ens, "ensures", ens_env, stbl_tp, "js", None)
                )
            )
        );
        let jsdoc = xar_js_jsdoc_tags(pnames, ptypes, has_ret, ret_ty, has_rest, ctags, tmpl_acc);
        let bstr = xar_render_stmts(body, "ret", 1, env1, stbl_tp, lang, None);
        concat(loc_cmt, jsdoc, "function ", fn_name, "(", pstr, ") {\n", dec_s, bstr, "}\n\n")
    } else if (lang == "ts") {
        let exp2 = (if (al_truthy(&(is_local)) || al_truthy(&(in_trait_impl))) { "" } else { "export " });
        let ret_ann = (if al_truthy(&(has_ret)) { ret_ty } else { "unknown" });
        let ctags = xar_append_fast(
            cap_tag,
            xar_append_fast(
                uniq_tag,
                xar_append_fast(
                    xar_jsdoc_contract_tags(reqs, "requires", env1, stbl_tp, "ts", None),
                    xar_jsdoc_contract_tags(ens, "ensures", ens_env, stbl_tp, "ts", None)
                )
            )
        );
        let jsdoc = if ctags.is_none() {
            ""
        } else {
            concat("/** ", xar_sanitize_comment(string_join(ctags, " "), true), " */\n")
        };
        let bstr = xar_render_stmts(body, "ret", 1, env1, stbl_tp, lang, None);
        concat(loc_cmt, jsdoc, exp2, "function ", fn_name, tgen_br, "(", pstr, "): ", ret_ann, " {\n", dec_s, bstr, "}\n\n")
    } else {
        let stbl_rs = xar_t21_rust_bor_vars(params, stbl_tp);
        let cap_cmt = xar_render_cap_comment(cap_s, "rust");
        let uniq_cmt = xar_render_uniq_comment(uniq_all, "rust");
        let pub_ = (if (al_truthy(&(is_local)) || al_truthy(&(in_trait_impl))) { "" } else { "pub " });
        let ret_ann = (if al_truthy(&(has_ret)) { ret_ty } else { "Val" });
        let req_s = xar_render_contract_asserts(reqs, "requires", env1, stbl_rs, "rust", None);
        let bstr = if ens.is_none() {
            xar_render_stmts(body, "ret", 1, env1, stbl_rs, "rust", None)
        } else {
            {
                let res_bind = if tail(body).is_none() {
                    concat("    let result = ", xar_indent_cont(xar_render_expr(head(body), env1, stbl_rs, "rust"), "    "), ";\n")
                } else {
                    concat("    let result = {\n", xar_render_stmts(body, "ret", 2, env1, stbl_rs, "rust", None), "    };\n")
                };
                concat(res_bind, xar_render_contract_asserts(ens, "ensures", ens_env, stbl_rs, "rust", None), "    result\n")
            }
        };
        concat(loc_cmt, req_cmt, cap_cmt, uniq_cmt, pub_, "fn ", fn_name, tgen_br, "(", pstr, ") -> ", ret_ann, rs_where, " {\n", dec_s, req_s, bstr, "}\n\n")
    }
}

/// Render a `def`/`defun`/`def-`/`defun-local` form with optional generic type parameters, gradual
/// types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
pub fn xar_render_defun_env(form: Val, is_local: Val, env0: Val, stbl: Val, lang: Val) -> Val {
    xar_render_defun_env_ex(form, is_local, None, env0, stbl, lang)
}

/// Sanitize struct/variant field names and render their optional gradual types within the active
/// scope.
pub fn xar_prep_struct_fields_in(fields: Val, env: Val, stbl: Val, lang: Val, kw: Val, acc_n: Val, acc_t: Val) -> Val {
    if (!pairp(fields)) {
        (reverse(acc_n), reverse(acc_t))
    } else {
        let (fsym, has_ty, ty) = xar_split_typed_item(head(fields));
        let fnm = xar_sanitize_ident(fsym.to_string(), lang, kw);
        let fty = (if al_truthy(&(has_ty)) { xar_render_type_in(ty, lang, kw, env, stbl) } else { None });
        xar_prep_struct_fields_in(tail(fields), env, stbl, lang, kw, cons(fnm, acc_n), cons(fty, acc_t))
    }
}

/// Convert generic type-parameter names into keyword-safe PascalCase identifiers (e.g. `a` -> `A`).
pub fn xar_pascal_tparams(tparams: Val, kw: Val, acc: Val) -> Val {
    if tparams.is_none() {
        reverse(acc)
    } else {
        xar_pascal_tparams(tail(tparams), kw, cons(xar_pascal_ident(head(tparams), kw), acc))
    }
}

/// Render a `struct`/`defstruct` declaration as a frozen Python dataclass, frozen JS class, TS
/// interface, or Rust struct plus its `make_*` constructor.
pub fn xar_render_defstruct_env(form: Val, env: Val, stbl: Val, lang: Val) -> Val {
    let (_ssym, sname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let cname = xar_lookup_pascal_in(sname_raw, env, stbl, kw, lang);
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, None);
    let stbl_tp = xar_stbl_rust_dyn(xar_stbl_with_hdr_params(stbl, tpset, tparams), lang);
    let tgen_py = (if tvars.is_none() { "" } else { concat("(Generic[", string_join(tvars, ", "), "])") });
    let tgen_br = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
    let fields = xar_struct_fields_ctx(
        form,
        stbl_tp,
        (if tpset.is_none() { HashMap::new() } else { tpset }),
        xar_env_to_mod_ctx(env)
    );
    let (fnames, ftypes) = xar_prep_struct_fields_in(fields, env, stbl_tp, lang, kw, None, None);
    if (lang == "py") {
        let flines = if fnames.is_none() {
            "    pass\n"
        } else {
            xar_pjtr_m_fmt_fields(fnames, ftypes, "object", "    ", "\n", "", None)
        };
        concat("@dataclass(frozen=True)\nclass ", cname, tgen_py, ":\n", flines, "\n")
    } else if (lang == "js") {
        let tmpl = (if tvars.is_none() { "" } else { concat("/** @template ", string_join(tvars, ", "), " */\n") });
        let args = string_join(fnames, ", ");
        let assigns = xar_js_struct_assigns(fnames, None);
        concat(tmpl, "class ", cname, " {\n  constructor(", args, ") {\n", assigns, "    Object.freeze(this);\n  }\n}\n\n")
    } else if (lang == "ts") {
        let flines = xar_pjtr_m_fmt_fields(fnames, ftypes, "unknown", "  readonly ", ";\n", "", None);
        concat("export interface ", cname, tgen_br, " {\n", flines, "}\n\n")
    } else {
        let flines = xar_pjtr_m_fmt_fields(fnames, ftypes, "Val", "    pub ", ",\n", "", None);
        concat(xar_t18b_rust_struct_derive(form, env, stbl), "pub struct ", cname, tgen_br, " {\n", flines, "}\n\n", xar_rust_struct_ctor(sname_raw, cname, tgen_br, fnames, ftypes, env, kw))
    }
}

/// Emit the Rust `make_*` struct constructor (the counterpart of the Go and Erlang ones) so rendered
/// `(make-X ...)` calls resolve, skipping it when the program defines that function itself.
pub fn xar_rust_struct_ctor(sname_raw: Val, cname: Val, tgen: Val, fnames: Val, ftypes: Val, env: Val, kw: Val) -> Val {
    let make_raw = concat("make-", sname_raw);
    if (!xar_env_rmap(env).get(make_raw).is_none()) {
        ""
    } else {
        concat("pub fn ", xar_sanitize_ident(make_raw, "rust", kw), tgen, "(", xar_pjtr_m_fmt_fields(fnames, ftypes, "Val", "", "", ", ", None), ") -> ", cname, tgen, " {\n", "    ", cname, " {", (if fnames.is_none() { "" } else { concat(" ", string_join(fnames, ", "), " ") }), "}\n}\n\n")
    }
}

/// Scoped symbol table and rendered spelling of a trait's type variable: inside a Rust trait it is
/// `Self`, every other target binds it to a PascalCase type parameter. Keep top-level `(fn ...)`
/// parameters as `impl Fn(...)` in Rust so trait declarations match their `impl` blocks.
pub fn xar_trait_tp_stbl(tyvar: Val, lang: Val, kw: Val, stbl: Val) -> Val {
    if (tyvar == "") {
        (stbl, "")
    } else {
        let tv = (if (lang == "rust") { "Self" } else { xar_pascal_ident(tyvar, kw) });
        (xar_stbl_with_tpset(stbl, map_put(HashMap::new(), tyvar, tv)), tv)
    }
}

