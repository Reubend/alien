// [Alien pure view (ts) | 33 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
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
function al_soft_fma(a: number, b: number, c: number, p: number, minExp: number): number {
  if (!Number.isFinite(a) || !Number.isFinite(b)) return a * b + c;
  if (!Number.isFinite(c)) return c;
  const view = new DataView(new ArrayBuffer(8));
  function unpack(x: number): [bigint, number, boolean] {
    view.setFloat64(0, x);
    const bits = view.getBigUint64(0), e = Number((bits >> 52n) & 2047n);
    const negative = (bits >> 63n) !== 0n;
    const m = (bits & ((1n << 52n) - 1n)) | (e === 0 ? 0n : 1n << 52n);
    return [negative ? -m : m, Math.max(1, e) - 1075, negative];
  }
  const [am, ae, an] = unpack(a), [bm, be, bn] = unpack(b), [cm, ce, cn] = unpack(c);
  const pe = ae + be, base = Math.min(pe, ce);
  const sum = ((am * bm) << BigInt(pe - base)) + (cm << BigInt(ce - base));
  if (sum === 0n) return an !== bn && cn ? -0 : 0;
  const mag = sum < 0n ? -sum : sum;
  const shift = Math.max(0, mag.toString(2).length - p, minExp - base);
  let q = mag >> BigInt(shift);
  if (shift > 0) {
    const half = 1n << BigInt(shift - 1), rem = mag - (q << BigInt(shift));
    if (rem > half || (rem === half && (q & 1n) !== 0n)) q += 1n;
  }
  const e = base + shift;
  // Construct the scale exactly (including subnormal powers of two).
  view.setBigUint64(0, e < -1022 ? 1n << BigInt(e + 1074) : BigInt(Math.min(e, 1024) + 1023) << 52n);
  const rounded = Number(q) * view.getFloat64(0);
  return sum < 0n ? -rounded : rounded;
}
function al_f64_fma(a: number, b: number, c: number): number {
  return al_soft_fma(a, b, c, 53, -1074);
}
function al_f64_floor(x: number): number { return Math.floor(x); }
function al_f64_ceil(x: number): number { return Math.ceil(x); }
function al_f64_trunc(x: number): number { return Math.trunc(x); }
function al_f32_fma(a: number, b: number, c: number): number {
  return Math.fround(al_soft_fma(Math.fround(a), Math.fround(b), Math.fround(c), 24, -149));
}
function al_f16_widen(h: bigint): number {
  const sign = (h & 0x8000n) << 48n, exp = (h >> 10n) & 31n;
  let frac = h & 1023n;
  if (exp === 0n) return (sign !== 0n ? -1 : 1) * (Number(frac) / 16777216);
  if (exp === 31n && frac !== 0n) frac |= 512n; // Quiet, preserving sign and payload where exposed by the engine.
  const view = new DataView(new ArrayBuffer(8));
  view.setBigUint64(0, sign | ((exp === 31n ? 2047n : exp + 1008n) << 52n) | (frac << 42n));
  return view.getFloat64(0);
}
function al_f16_narrow(x: number): bigint {
  const view = new DataView(new ArrayBuffer(4));
  view.setFloat32(0, x);
  const bits = view.getUint32(0);
  const sign = (bits >>> 16) & 0x8000, exp = (bits >>> 23) & 255, frac = bits & 0x7fffff;
  if (exp === 255 && frac !== 0) return 0x7e00n;
  if (exp >= 143) return BigInt(sign | 0x7c00);
  if (exp < 102) return BigInt(sign);
  const shift = exp >= 113 ? 13 : 126 - exp;
  const mant = exp >= 113 ? frac : frac | 0x800000;
  const base = exp >= 113 ? (exp - 112) << 10 : 0;
  // Add half minus one, plus the retained bit for ties-to-even.
  const rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >>> shift) & 1)) >>> shift;
  return BigInt(sign | (base + rounded));
}

/** Declare foundational C++20 value types selected by the dependency set. */
// local
function xarCppPreludeBaseTypes(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "AlSym"("al_sym")(
      "struct AlSym {\n",
      "  std::string name;\n",
      "  bool operator==(const AlSym&) const = default;\n",
      "};\n",
      "template <> struct std::hash<AlSym> {\n",
      "  std::size_t operator()(const AlSym& s) const noexcept { return std::hash<std::string>{}(s.name); }\n",
      "};\n\n"
    ),
    "AlPid"(
      "template <typename M = void>\n",
      "struct AlPid {\n",
      "  int64_t id{};\n",
      "  AlPid() = default;\n",
      "  AlPid(int64_t v) : id(v) {}\n",
      "  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>\n",
      "  AlPid(const AlPid<U>& o) : id(o.id) {}\n",
      "  operator int64_t() const { return id; }\n",
      "  bool operator==(const AlPid&) const = default;\n",
      "};\n\n"
    ),
    "AlBox"("al_unbox")(
      "template <typename T, typename U> struct al_box_accepts : std::is_same<T, U> {};\n",
      "template <typename... Alts, typename U>\n",
      "struct al_box_accepts<std::variant<Alts...>, U>\n",
      "  : std::bool_constant<std::is_same_v<std::variant<Alts...>, U> || (std::is_same_v<Alts, U> || ...)> {};\n",
      "template <typename T> struct AlBox {\n",
      "  std::shared_ptr<T> ptr;\n",
      "  AlBox() = default;\n",
      "  AlBox(std::nullptr_t) : ptr(nullptr) {}\n",
      "  AlBox(std::shared_ptr<T> p) : ptr(std::move(p)) {}\n",
      "  template <typename U, std::enable_if_t<al_box_accepts<T, std::decay_t<U>>::value, int> = 0>\n",
      "  AlBox(U&& v) : ptr(std::make_shared<T>(std::forward<U>(v))) {}\n",
      "  const T& operator*() const { return *ptr; }\n",
      "  T& operator*() { return *ptr; }\n",
      "  const T* operator->() const { return ptr.get(); }\n",
      "  T* operator->() { return ptr.get(); }\n",
      "  explicit operator bool() const { return ptr != nullptr; }\n",
      "  bool is_null() const { return ptr == nullptr; }\n",
      "  operator const T&() const { return *ptr; }\n",
      "};\n\n"
    )
  );
}

/** Define the dynamic value and hash implementation when AlVal is needed. */
// local
function xarCppPreludeDynamicValue(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "AlVal"(
      "struct AlVal {\n",
      "  enum class Kind : uint8_t { Nil, Bool, Int, F64, Str, Sym, Other } kind = Kind::Nil;\n",
      "  int64_t iv = 0;\n",
      "  double fv = 0.0;\n",
      "  std::string sv{};\n",
      "  std::any ov{};\n",
      "  AlVal() = default;\n",
      "  AlVal(std::nullptr_t) : kind(Kind::Nil) {}\n",
      "  AlVal(bool b) : kind(b ? Kind::Bool : Kind::Nil), iv(b ? 1 : 0) {}\n",
      "  template <typename T, std::enable_if_t<std::is_integral_v<std::decay_t<T>> && !std::is_same_v<std::decay_t<T>, bool>, int> = 0>\n",
      "  AlVal(T x) : kind(Kind::Int), iv(static_cast<int64_t>(x)) {}\n",
      "  template <typename T, std::enable_if_t<std::is_floating_point_v<std::decay_t<T>>, int> = 0>\n",
      "  AlVal(T x) : kind(Kind::F64), fv(static_cast<double>(x)) {}\n",
      "  AlVal(std::string s) : kind(Kind::Str), sv(std::move(s)) {}\n",
      "  AlVal(const char* s) : kind(s ? Kind::Str : Kind::Nil), sv(s ? s : \"\") {}\n",
      "  AlVal(const AlVal&) = default;\n",
      "  AlVal(AlVal&&) = default;\n",
      "  AlVal& operator=(const AlVal&) = default;\n",
      "  AlVal& operator=(AlVal&&) = default;\n",
      "  template <typename T, std::enable_if_t<\n",
      "    !std::is_same_v<std::decay_t<T>, AlVal> &&\n",
      "    !std::is_same_v<std::decay_t<T>, std::nullptr_t> &&\n",
      "    !std::is_same_v<std::decay_t<T>, bool> &&\n",
      "    !std::is_integral_v<std::decay_t<T>> &&\n",
      "    !std::is_floating_point_v<std::decay_t<T>> &&\n",
      "    !std::is_same_v<std::decay_t<T>, std::string> &&\n",
      "    !std::is_same_v<std::decay_t<T>, const char*> &&\n",
      "    !std::is_same_v<std::decay_t<T>, char*>, int> = 0>\n",
      "  AlVal(T&& x) : kind(Kind::Other) {\n",
      "    if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) {\n",
      "      kind = Kind::Sym; sv = x.name;\n",
      "    } else if constexpr (requires { x.has_value(); *x; }) {\n",
      "      if (x.has_value()) *this = AlVal(*x);\n",
      "      else kind = Kind::Nil;\n",
      "    } else if constexpr (std::is_copy_constructible_v<std::decay_t<T>>) { ov = std::forward<T>(x); }\n",
      "    else { (void)x; }\n",
      "  }\n",
      "  bool is_null() const { return kind == Kind::Nil; }\n",
      "  bool is_int() const { return kind == Kind::Int; }\n",
      "  bool is_f64() const { return kind == Kind::F64; }\n",
      "  bool is_str() const { return kind == Kind::Str; }\n",
      "  bool is_sym() const { return kind == Kind::Sym; }\n",
      "  explicit operator bool() const { return !is_null(); }\n",
      "  operator int64_t() const { return kind == Kind::Int ? iv : (kind == Kind::F64 ? static_cast<int64_t>(fv) : 0); }\n",
      "  explicit operator double() const { return kind == Kind::F64 ? fv : (kind == Kind::Int ? static_cast<double>(iv) : 0.0); }\n",
      "  operator std::string() const { return sv; }\n",
      (
        (used.has("AlSym") || used.has("al_sym"))
          ? "  operator AlSym() const { return AlSym{sv}; }\n"
          : ""
      ),
      "  template <typename T> operator std::vector<T>() const { if (const auto* p = std::any_cast<std::vector<T>>(&ov)) return *p; return {}; }\n",
      "  template <typename K, typename V> operator std::unordered_map<K, V>() const { if (const auto* p = std::any_cast<std::unordered_map<K, V>>(&ov)) return *p; return {}; }\n",
      "  template <typename A, typename B> operator std::pair<A, B>() const { if (const auto* p = std::any_cast<std::pair<A, B>>(&ov)) return *p; return {}; }\n",
      "  template <typename... Ts> operator std::tuple<Ts...>() const { if (const auto* p = std::any_cast<std::tuple<Ts...>>(&ov)) return *p; return {}; }\n",
      "  template <typename T> const T* try_as() const { return std::any_cast<T>(&ov); }\n",
      "  template <typename... Args> AlVal operator()(Args&&...) const { return {}; }\n",
      "  AlVal operator-() const {\n",
      "    if (kind == Kind::Int) return AlVal(static_cast<int64_t>(0ULL - static_cast<uint64_t>(iv)));\n",
      "    if (kind == Kind::F64) return AlVal(-fv);\n",
      "    return {};\n",
      "  }\n",
      "  AlVal operator~() const { return kind == Kind::Int ? AlVal(~iv) : AlVal{}; }\n",
      "  bool operator!() const { return is_null(); }\n",
      "  template <typename T> static constexpr bool is_mix_v = std::is_arithmetic_v<std::decay_t<T>> || std::is_same_v<std::decay_t<T>, std::nullptr_t> || std::is_same_v<std::decay_t<T>, std::string> || std::is_same_v<std::decay_t<T>, const char*>;\n",
      "  template <typename A, typename B> static constexpr bool is_mixed_pair_v = (std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>) || (is_mix_v<A> && std::is_same_v<std::decay_t<B>, AlVal>);\n",
      "  friend AlVal operator+(const AlVal& a, const AlVal& b) {\n",
      "    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) + static_cast<uint64_t>(b.iv)));\n",
      "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv + b.fv);\n",
      "    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n",
      "    return {};\n",
      "  }\n",
      "  friend AlVal operator-(const AlVal& a, const AlVal& b) {\n",
      "    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) - static_cast<uint64_t>(b.iv)));\n",
      "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv - b.fv);\n",
      "    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n",
      "    return {};\n",
      "  }\n",
      "  friend AlVal operator*(const AlVal& a, const AlVal& b) {\n",
      "    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) * static_cast<uint64_t>(b.iv)));\n",
      "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv * b.fv);\n",
      "    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n",
      "    return {};\n",
      "  }\n",
      "  friend AlVal operator/(const AlVal& a, const AlVal& b) {\n",
      "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv / b.fv);\n",
      "    return {};\n",
      "  }\n",
      "  friend AlVal operator%(const AlVal&, const AlVal&) { return {}; }\n",
      "  friend AlVal operator<<(const AlVal&, const AlVal&) { return {}; }\n",
      "  friend AlVal operator>>(const AlVal&, const AlVal&) { return {}; }\n",
      "  friend AlVal operator&(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv & b.iv) : AlVal{}; }\n",
      "  friend AlVal operator|(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv | b.iv) : AlVal{}; }\n",
      "  friend AlVal operator^(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv ^ b.iv) : AlVal{}; }\n",
      "  friend bool operator==(const AlVal& a, const AlVal& b) {\n",
      "    if (a.kind != b.kind) return false;\n",
      "    switch (a.kind) {\n",
      "      case Kind::Nil: return true;\n",
      "      case Kind::Bool:\n",
      "      case Kind::Int: return a.iv == b.iv;\n",
      "      case Kind::F64: return a.fv == b.fv;\n",
      "      case Kind::Str:\n",
      "      case Kind::Sym: return a.sv == b.sv;\n",
      "      default: return false;\n",
      "    }\n",
      "  }\n",
      "  friend bool operator<(const AlVal& a, const AlVal& b) {\n",
      "    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv < b.iv;\n",
      "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv < b.fv;\n",
      "    return false;\n",
      "  }\n",
      "  friend bool operator<=(const AlVal& a, const AlVal& b) {\n",
      "    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv <= b.iv;\n",
      "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv <= b.fv;\n",
      "    return false;\n",
      "  }\n",
      "  friend bool operator>(const AlVal& a, const AlVal& b) { return b < a; }\n",
      "  friend bool operator>=(const AlVal& a, const AlVal& b) { return b <= a; }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator+(const A& a, const B& b) { return AlVal(a) + AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator-(const A& a, const B& b) { return AlVal(a) - AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator*(const A& a, const B& b) { return AlVal(a) * AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator/(const A& a, const B& b) { return AlVal(a) / AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator%(const A& a, const B& b) { return AlVal(a) % AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator&(const A& a, const B& b) { return AlVal(a) & AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator|(const A& a, const B& b) { return AlVal(a) | AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator^(const A& a, const B& b) { return AlVal(a) ^ AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>, int> = 0> friend bool operator==(const A& a, const B& b) { return a == AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<(const A& a, const B& b) { return AlVal(a) < AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<=(const A& a, const B& b) { return AlVal(a) <= AlVal(b); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>(const A& a, const B& b) { return AlVal(b) < AlVal(a); }\n",
      "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>=(const A& a, const B& b) { return AlVal(b) <= AlVal(a); }\n",
      "};\n",
      "template <> struct std::hash<AlVal> {\n",
      "  std::size_t operator()(const AlVal& v) const noexcept {\n",
      "    return std::hash<int64_t>{}(v.iv) ^ std::hash<std::string>{}(v.sv);\n",
      "  }\n",
      "};\n\n"
    )
  );
}

/** Emit pair/map types, truthiness, conversions and branching helpers. */
// local
function xarCppPreludeValueHelpers(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "AlPair"(
      "struct AlPair {\n",
      "  AlVal head;\n",
      "  AlVal tail;\n",
      "  template <typename A, typename B>\n",
      "  operator std::pair<A, B>() const { return {static_cast<A>(head), static_cast<B>(tail)}; }\n",
      "};\n\n"
    ),
    "AlMap"("using AlMap = std::unordered_map<AlVal, AlVal>;\n\n"),
    "al_sym"("inline AlSym al_sym(std::string s) { return AlSym{std::move(s)}; }\n"),
    "sexp"("template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }\n"),
    "al_list"(
      "template <typename T> using al_list_decay_t = std::conditional_t<std::is_same_v<std::decay_t<T>, const char*>, std::string, std::decay_t<T>>;\n",
      "template <typename... Args> struct al_list_elem { using type = void; };\n",
      "template <typename T, typename... Rest> struct al_list_elem<T, Rest...> { using type = std::conditional_t<(std::is_same_v<al_list_decay_t<T>, al_list_decay_t<Rest>> && ...), al_list_decay_t<T>, void>; };\n",
      "template <typename... Args> inline auto al_list(Args&&... xs) {  // same-typed elements build a real vector\n",
      "  using E = typename al_list_elem<Args...>::type;\n",
      "  if constexpr (std::is_void_v<E>) { ((void)xs, ...); return AlVal{}; }\n",
      "  else return std::vector<E>{E(std::forward<Args>(xs))...};\n",
      "}\n"
    ),
    "al_is_null"(
      "template <typename T> inline bool al_is_null(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return true; }\n",
      "  else if constexpr (std::is_same_v<D, bool>) return !x;\n",
      "  else if constexpr (requires { x.is_null(); }) return x.is_null();\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_is_null(*x);\n",
      "  else if constexpr (requires { x.has_value(); }) return !x.has_value();\n",
      "  else if constexpr (std::is_pointer_v<std::remove_cv_t<std::remove_reference_t<T>>>) return x == nullptr;\n",
      "  else { (void)x; return false; }\n",
      "}\n"
    ),
    "al_list_empty"(
      "template <typename T> inline bool al_list_empty(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);\n",
      "  else if constexpr (!std::is_same_v<D, std::string> &&\n",
      "                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();\n",
      "  else return al_is_null(x);\n",
      "}\n"
    ),
    "al_truthy"("template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }\n"),
    "al_narrow"(
      "template <typename R, typename T> inline R al_narrow(T&& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (std::is_same_v<D, R>) return static_cast<T&&>(x);\n",
      "  else if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return R{}; }\n",
      "  else if constexpr (requires { typename R::value_type; std::declval<const R&>().has_value(); *std::declval<const R&>(); }) {\n",
      "    if constexpr (requires { x.is_null(); }) return x.is_null() ? R{} : R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));\n",
      "    else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? R(al_narrow<typename R::value_type>(*x)) : R{};\n",
      "    else return R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));\n",
      "  } else if constexpr (requires { x.template try_as<R>(); }) {\n",
      "    if (const auto* p = x.template try_as<R>()) return *p;\n",
      "    if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));\n",
      "    else return R{};\n",
      "  } else if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_narrow<R>(*x) : R{};\n",
      "  else if constexpr (!std::is_pointer_v<D> && requires { static_cast<bool>(x); *x; }) return static_cast<bool>(x) ? al_narrow<R>(*x) : R{};\n",
      "  else if constexpr (!std::is_same_v<R, std::string> && !std::is_same_v<D, std::string> &&\n",
      "                     requires { typename R::value_type; std::declval<R&>().push_back(std::declval<typename R::value_type>()); } &&\n",
      "                     requires { x.begin(); x.end(); x.size(); }) {\n",
      "    R out;\n",
      "    if constexpr (requires { out.reserve(x.size()); }) out.reserve(x.size());\n",
      "    for (const auto& e : x) out.push_back(al_narrow<typename R::value_type>(e));\n",
      "    return out;\n",
      "  } else { (void)x; return R{}; }\n",
      "}\n"
    ),
    "al_and"("template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }\n"),
    "al_or"("template <typename A, typename F> inline AlVal al_or(const A& a, F&& b) { return al_truthy(a) ? AlVal(a) : AlVal(b()); }\n"),
    "al_if"(
      "template <typename F1, typename F2> inline auto al_if(bool c, F1&& a, F2&& b) {\n",
      "  using R1 = std::decay_t<std::invoke_result_t<F1>>;\n",
      "  using R2 = std::decay_t<std::invoke_result_t<F2>>;\n",
      "  if constexpr (std::is_same_v<R1, R2>) {\n",
      "    return c ? a() : b();\n",
      "  } else if constexpr ((std::is_same_v<R1, std::string> && !std::is_same_v<R2, std::nullptr_t> && std::is_convertible_v<R2, std::string_view>) ||\n",
      "                       (std::is_same_v<R2, std::string> && !std::is_same_v<R1, std::nullptr_t> && std::is_convertible_v<R1, std::string_view>)) {\n",
      "    return c ? std::string(a()) : std::string(b());\n",
      "  } else if constexpr (std::is_integral_v<R1> && !std::is_same_v<R1, bool> &&\n",
      "                       std::is_integral_v<R2> && !std::is_same_v<R2, bool>) {\n",
      "    return c ? static_cast<int64_t>(a()) : static_cast<int64_t>(b());\n",
      "  } else {\n",
      "    return c ? AlVal(a()) : AlVal(b());\n",
      "  }\n",
      "}\n"
    ),
    "al_first_val"(
      "template <typename T> struct al_is_tuple : std::false_type {};\n",
      "template <typename... Ts> struct al_is_tuple<std::tuple<Ts...>> : std::true_type {};\n",
      "template <typename T> inline auto al_first_val(T&& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (al_is_tuple<D>::value) {\n",
      "    if constexpr (std::tuple_size_v<D> > 0) return std::get<0>(std::forward<T>(x));\n",
      "    else return nullptr;\n",
      "  } else {\n",
      "    return std::forward<T>(x);\n",
      "  }\n",
      "}\n"
    ),
    "al_unbox"(
      "template <typename T> inline const T& al_unbox(const T& x) { return x; }\n",
      "template <typename... Alts> inline const std::variant<Alts...>& al_unbox(const AlBox<std::variant<Alts...>>& x) { return *x.ptr; }\n"
    )
  );
}

/** Emit fixnum arithmetic and equality in operator dependency order. */
// local
function xarCppPreludeArithmetic(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    ("al_shl"("al_shr", "al_fx_add", "al_fx_sub", "al_fx_mul", "al_fx_div", "al_fx_neg"))("inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }\n"),
    "al_div"("al_fx_div")(
      "template <typename A, typename B> inline auto al_div(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {\n",
      "    return static_cast<double>(a) / static_cast<double>(b);\n",
      "  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
      "    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);\n",
      "    if (y == 0) throw std::runtime_error(\"division by zero\");\n",
      "    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);\n",
      "    const int64_t q = x / y, r = x % y;\n",
      "    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;\n",
      "  } else { (void)a; (void)b; return AlVal{}; }\n",
      "}\n"
    ),
    "al_fx_div"(
      "template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
      "    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));\n",
      "  } else { return al_div(a, b); }\n",
      "}\n"
    ),
    "al_mod"(
      "template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
      "    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);\n",
      "    if (y == 0) throw std::runtime_error(\"modulo by zero\");\n",
      "    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};\n",
      "    const int64_t m = x % y;\n",
      "    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;\n",
      "  } else { (void)a; (void)b; return AlVal{}; }\n",
      "}\n"
    ),
    "al_shl"(
      "template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
      "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));\n",
      "  } else { (void)a; (void)b; return AlVal{}; }\n",
      "}\n"
    ),
    "al_shr"(
      "template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
      "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);\n",
      "  } else { (void)a; (void)b; return AlVal{}; }\n",
      "}\n"
    ),
    "al_fx_add"(
      "template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
      "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));\n",
      "  } else { return AlVal(a) + AlVal(b); }\n",
      "}\n"
    ),
    "al_fx_sub"(
      "template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
      "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));\n",
      "  } else { return AlVal(a) - AlVal(b); }\n",
      "}\n"
    ),
    "al_fx_mul"(
      "template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
      "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));\n",
      "  } else { return AlVal(a) * AlVal(b); }\n",
      "}\n"
    ),
    "al_fx_neg"(
      "template <typename A> inline auto al_fx_neg(const A& a) {\n",
      "  using DA = std::decay_t<A>;\n",
      "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {\n",
      "    return al_fx_wrap(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));\n",
      "  } else if constexpr (std::is_floating_point_v<DA>) {\n",
      "    return -static_cast<double>(a);\n",
      "  } else { return -AlVal(a); }\n",
      "}\n"
    ),
    "al_neg"(
      "template <typename A> inline auto al_neg(const A& a) {\n",
      "  using DA = std::decay_t<A>;\n",
      "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {\n",
      "    return static_cast<int64_t>(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));\n",
      "  } else if constexpr (std::is_floating_point_v<DA>) {\n",
      "    return -static_cast<double>(a);\n",
      "  } else { return -AlVal(a); }\n",
      "}\n"
    ),
    "al_eq"(
      "template <typename A, typename B> inline bool al_eq(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }\n",
      "  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {\n",
      "    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }\n",
      "    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }\n",
      "    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }\n",
      "    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }\n",
      "    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }\n",
      "    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }\n",
      "    else { (void)a; (void)b; return false; }\n",
      "  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;\n",
      "  else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);\n",
      "  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) return static_cast<double>(a) == static_cast<double>(b);\n",
      "  else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) return std::string_view(a) == std::string_view(b);\n",
      "  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;\n",
      "  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);\n",
      "  else { (void)a; (void)b; return false; }\n",
      "}\n"
    ),
    "al_equal"(
      "template <typename A, typename B> inline bool al_equal(const A& a, const B& b) {\n",
      "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
      "  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }\n",
      "  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {\n",
      "    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }\n",
      "    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }\n",
      "    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }\n",
      "    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }\n",
      "    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }\n",
      "    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }\n",
      "    else { (void)a; (void)b; return false; }\n",
      "  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;\n",
      "  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {\n",
      "    return static_cast<double>(a) == static_cast<double>(b);\n",
      "  } else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) {\n",
      "    return std::string_view(a) == std::string_view(b);\n",
      "  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);\n",
      "  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;\n",
      "  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);\n",
      "  else { (void)a; (void)b; return false; }\n",
      "}\n"
    )
  );
}

/** Emit list operations, predicates and scalar conversions. */
// local
function xarCppPreludeListAndScalar(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "al_cons"(
      "template <typename H, typename T> inline auto al_cons(H&& h, const T& t) {\n",
      "  using DT = std::decay_t<T>;\n",
      "  if constexpr (requires { t.begin(); t.end(); t.size(); typename DT::value_type; requires !std::is_same_v<DT, std::string>; }) {\n",
      "    using E = typename DT::value_type;\n",
      "    if constexpr (std::is_constructible_v<E, H>) {\n",
      "      DT r; r.reserve(t.size() + 1); r.push_back(E(std::forward<H>(h))); r.insert(r.end(), t.begin(), t.end()); return r;\n",
      "    } else if constexpr (requires { h.has_value(); *h; requires std::is_constructible_v<E, decltype(*h)>; }) {\n",
      "      DT r; r.reserve(t.size() + 1); r.push_back(h.has_value() ? E(*h) : E{}); r.insert(r.end(), t.begin(), t.end()); return r;\n",
      "    } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }\n",
      "  } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }\n",
      "}\n"
    ),
    "al_head"(
      "template <typename C> inline auto al_head(const C& xs) {\n",
      "  using D = std::decay_t<C>;\n",
      "  if constexpr (requires { xs.first; xs.second; }) return xs.first;\n",
      "  else if constexpr (requires { xs.head; }) return xs.head;\n",
      "  else if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<D, std::string>) return xs.empty() ? typename D::value_type{} : static_cast<typename D::value_type>(xs.front());\n",
      "  else { (void)xs; return AlVal{}; }\n",
      "}\n"
    ),
    "al_tail"(
      "template <typename C> inline auto al_tail(const C& xs) {\n",
      "  using D = std::decay_t<C>;\n",
      "  if constexpr (requires { xs.first; xs.second; }) return xs.second;\n",
      "  else if constexpr (requires { xs.tail; }) return xs.tail;\n",
      "  else if constexpr (requires { xs.begin(); xs.end(); xs.empty(); } && !std::is_same_v<D, std::string>) {\n",
      "    if (xs.empty()) return D{};\n",
      "    auto it = xs.begin(); ++it;\n",
      "    return D(it, xs.end());\n",
      "  } else { (void)xs; return AlVal{}; }\n",
      "}\n"
    ),
    "al_list_head_or"(
      "template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {\n",
      "  using DC = std::decay_t<C>;\n",
      "  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {\n",
      "    using E = typename DC::value_type;\n",
      "    return xs.empty() ? static_cast<E>(d) : xs.front();\n",
      "  } else { (void)xs; return AlVal(d); }\n",
      "}\n"
    ),
    "al_is_pair"(
      "template <typename T> inline bool al_is_pair(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (requires { x.head; x.tail; } || requires { x.first; x.second; }) { (void)x; return true; }\n",
      "  else if constexpr (requires { x.empty(); } && !std::is_same_v<D, std::string>) return !x.empty();\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_pair(*x);\n",
      "  else { (void)x; return false; }\n",
      "}\n"
    ),
    "al_is_vec"(
      "template <typename T> inline bool al_is_vec(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);\n",
      "  else { (void)x; return false; }\n",
      "}\n"
    ),
    "al_is_sym"(
      "template <typename T> inline bool al_is_sym(const T& x) {\n",
      "  if constexpr (requires { x.is_sym(); }) return x.is_sym();\n",
      "  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);\n",
      "  else { (void)x; return false; }\n",
      "}\n"
    ),
    "al_is_str"(
      "template <typename T> inline bool al_is_str(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }\n",
      "  else if constexpr (requires { x.is_str(); }) return x.is_str();\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);\n",
      "  else { (void)x; return false; }\n",
      "}\n"
    ),
    "al_is_int"(
      "template <typename T> inline bool al_is_int(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }\n",
      "  else if constexpr (requires { x.is_int(); }) return x.is_int();\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);\n",
      "  else { (void)x; return false; }\n",
      "}\n"
    ),
    "al_is_f64"(
      "template <typename T> inline bool al_is_f64(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }\n",
      "  else if constexpr (requires { x.is_f64(); }) return x.is_f64();\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);\n",
      "  else { (void)x; return false; }\n",
      "}\n"
    ),
    "al_is_map"(
      "template <typename T> inline bool al_is_map(const T& x) {\n",
      "  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);\n",
      "  else { (void)x; return false; }\n",
      "}\n"
    ),
    "al_is_list"("template <typename T> inline bool al_is_list(const T& x) { return al_is_null(x) || al_is_pair(x); }\n"),
    "al_is_future"("template <typename T> inline bool al_is_future(const T&) { return false; }\n"),
    "al_is_pid"("template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }\n"),
    "al_is_fn"("template <typename T> inline bool al_is_fn(const T&) { return false; }\n"),
    "al_int"(
      "template <typename T> inline int64_t al_int(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) return static_cast<int64_t>(x);\n",
      "  else if constexpr (std::is_floating_point_v<D>) return static_cast<int64_t>(x);\n",
      "  else if constexpr (std::is_same_v<D, std::string>) return x.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x));\n",
      "  else if constexpr (std::is_same_v<D, AlVal>) return x.is_str() ? (x.sv.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x.sv))) : static_cast<int64_t>(x);\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_int(*x) : 0;\n",
      "  else { (void)x; return 0; }\n",
      "}\n"
    ),
    "al_f64"(
      "template <typename T> inline double al_f64(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);\n",
      "  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;\n",
      "  else { (void)x; return 0.0; }\n",
      "}\n"
    ),
    "al_str"(
      "template <typename T> inline std::string al_str(const T& x) {\n",
      "  using D = std::decay_t<T>;\n",
      "  if constexpr (std::is_same_v<D, std::string>) return x;\n",
      "  else if constexpr (std::is_array_v<std::remove_reference_t<T>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<T>>>, char>) return std::string(x);\n",
      "  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return x ? std::string(x) : std::string{};\n",
      "  else if constexpr (std::is_same_v<D, std::string_view>) return std::string(x);\n",
      "  else if constexpr (std::is_same_v<D, bool>) return x ? \"t\" : \"nil\";\n",
      "  else if constexpr (std::is_integral_v<D>) return std::to_string(static_cast<int64_t>(x));\n",
      "  else if constexpr (std::is_floating_point_v<D>) return std::to_string(static_cast<double>(x));\n",
      "  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) return x.name;\n",
      "  else if constexpr (std::is_same_v<D, AlVal>) return x.is_int() ? std::to_string(x.iv) : (x.is_f64() ? std::to_string(x.fv) : (x.kind == AlVal::Kind::Bool ? std::string(\"t\") : (x.is_null() ? std::string(\"nil\") : x.sv)));\n",
      "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_str(*x) : std::string(\"nil\");\n",
      "  else { (void)x; return {}; }\n",
      "}\n"
    )
  );
}

/** Emit sequence indexing, vector construction and vector operations. */
// local
function xarCppPreludeSequences(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "al_at"(
      "template <typename C, typename I> inline auto al_at(const C& c, const I& idx) {\n",
      "  using D = std::decay_t<C>;\n",
      "  const int64_t raw = al_int(idx);\n",
      "  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, std::string_view>) {\n",
      "    const int64_t n = static_cast<int64_t>(c.size());\n",
      "    const int64_t k = raw < 0 ? raw + n : raw;\n",
      "    if (k < 0 || k >= n) throw std::out_of_range(\"al_at\");\n",
      "    return static_cast<int64_t>(static_cast<unsigned char>(c[static_cast<std::size_t>(k)]));\n",
      "  } else if constexpr (requires { c.size(); c[std::size_t{0}]; typename D::value_type; }) {\n",
      "    const int64_t n = static_cast<int64_t>(c.size());\n",
      "    const int64_t k = raw < 0 ? raw + n : raw;\n",
      "    if (k < 0 || k >= n) throw std::out_of_range(\"al_at\");\n",
      "    return c[static_cast<std::size_t>(k)];\n",
      "  } else { (void)c; (void)raw; return AlVal{}; }\n",
      "}\n"
    ),
    "al_at_c"(
      "template <std::size_t I, typename C> inline auto al_at_c(const C& c) {\n",
      "  using D = std::decay_t<C>;\n",
      "  if constexpr (requires { std::tuple_size<D>::value; }) {\n",
      "    if constexpr (I < std::tuple_size_v<D>) return std::get<I>(c);\n",
      "    else return AlVal{};\n",
      "  } else { return al_at(c, static_cast<int64_t>(I)); }\n",
      "}\n"
    ),
    "al_nth"("template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }\n"),
    "al_vec_ref"("template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }\n"),
    "al_vec_get_or"(
      "template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {\n",
      "  using DC = std::decay_t<C>;\n",
      "  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {\n",
      "    using E = typename DC::value_type;\n",
      "    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;\n",
      "    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);\n",
      "  } else { (void)c; (void)idx; return AlVal(d); }\n",
      "}\n"
    ),
    "al_vec_from_list"(
      "template <typename C> inline auto al_vec_from_list(const C& xs) {\n",
      "  using D = std::decay_t<C>;\n",
      "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;\n",
      "  else { (void)xs; return std::vector<AlVal>{}; }\n",
      "}\n"
    ),
    "al_i64_vec_from_list"("template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }\n"),
    "al_f64_vec_from_list"("template <typename C> inline std::vector<double> al_f64_vec_from_list(const C&) { return {}; }\n"),
    "al_f32_vec_from_list"("template <typename C> inline std::vector<float> al_f32_vec_from_list(const C&) { return {}; }\n"),
    "al_i32_vec_from_list"("template <typename C> inline std::vector<int32_t> al_i32_vec_from_list(const C&) { return {}; }\n"),
    "al_u8_vec_from_list"("template <typename C> inline std::vector<uint8_t> al_u8_vec_from_list(const C&) { return {}; }\n"),
    "al_vec_sum"(
      "template <typename C> inline auto al_vec_sum(const C& xs) {\n",
      "  using D = std::decay_t<C>;\n",
      "  if constexpr (requires { xs.begin(); xs.end(); typename D::value_type; requires !std::is_same_v<D, std::string> && std::is_arithmetic_v<typename D::value_type>; }) {\n",
      "    using R = std::conditional_t<std::is_floating_point_v<typename D::value_type>, double, int64_t>;\n",
      "    R acc = 0; for (const auto& v : xs) acc += static_cast<R>(v); return acc;\n",
      "  } else { (void)xs; return int64_t{0}; }\n",
      "}\n"
    ),
    "al_i32_vec_make"("inline std::vector<int32_t> al_i32_vec_make(int64_t n, int64_t v) { return std::vector<int32_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<int32_t>(v)); }\n"),
    "al_i64_vec_make"("inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }\n"),
    "al_f64_vec_make"("inline std::vector<double> al_f64_vec_make(int64_t n, double v) { return std::vector<double>(static_cast<std::size_t>(n > 0 ? n : 0), v); }\n"),
    "al_f32_vec_make"("inline std::vector<float> al_f32_vec_make(int64_t n, double v) { return std::vector<float>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<float>(v)); }\n"),
    "al_u8_vec_make"("inline std::vector<uint8_t> al_u8_vec_make(int64_t n, int64_t v) { return std::vector<uint8_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<uint8_t>(v)); }\n"),
    "al_vec_make"("inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }\n"),
    "al_vec_set"(
      "template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {\n",
      "  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {\n",
      "    using E = typename C::value_type;\n",
      "    const int64_t k = al_int(idx);\n",
      "    if (k >= 0 && k < static_cast<int64_t>(c.size())) {\n",
      "      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));\n",
      "      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));\n",
      "      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);\n",
      "    }\n",
      "  } else { (void)idx; (void)v; }\n",
      "  return c;\n",
      "}\n"
    ),
    "al_vec_push"(xarT21CppVecPushDef()),
    "al_vec_dot"(
      "template <typename C> inline auto al_vec_dot(const C& a, const C& b) {\n",
      "  using E = typename std::decay_t<C>::value_type;\n",
      "  using R = std::conditional_t<std::is_floating_point_v<E>, double, int64_t>;\n",
      "  R acc = 0; const std::size_t n = a.size() < b.size() ? a.size() : b.size();\n",
      "  for (std::size_t i = 0; i < n; ++i) acc += static_cast<R>(a[i]) * static_cast<R>(b[i]);\n",
      "  return acc;\n",
      "}\n"
    ),
    "al_u8_vec_find"(
      "template <typename C> inline int64_t al_u8_vec_find(const C& v, int64_t byte_val, int64_t start) {\n",
      "  for (int64_t i = start < 0 ? 0 : start; i < static_cast<int64_t>(v.size()); ++i) {\n",
      "    if (static_cast<int64_t>(v[static_cast<std::size_t>(i)]) == byte_val) return i;\n",
      "  }\n",
      "  return -1;\n",
      "}\n"
    ),
    "al_append"(
      "template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {\n",
      "  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());\n",
      "  else { (void)b; }\n",
      "  return a;\n",
      "}\n"
    ),
    "al_member"(
      "template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {\n",
      "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n",
      "    for (const auto& e : xs) { if (al_equal(x, e)) return true; }\n",
      "    return false;\n",
      "  } else { (void)x; (void)xs; return false; }\n",
      "}\n"
    ),
    "al_assoc"("template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }\n"),
    "al_len"(
      "template <typename C> inline int64_t al_len(const C& c) {\n",
      "  using D = std::decay_t<C>;\n",
      "  if constexpr (requires { c.size(); }) return static_cast<int64_t>(c.size());\n",
      "  else if constexpr (requires { c.is_str(); requires std::is_same_v<std::decay_t<decltype(c.sv)>, std::string>; }) {\n",
      "    if (c.is_str()) return static_cast<int64_t>(c.sv.size());\n",
      "    if (const auto* vp = c.template try_as<std::vector<D>>()) return static_cast<int64_t>(vp->size());\n",
      "    if (const auto* mp = c.template try_as<std::unordered_map<D, D>>()) return static_cast<int64_t>(mp->size());\n",
      "    return 0;\n",
      "  }\n",
      "  else if constexpr (requires { c.has_value(); *c; }) return c.has_value() ? al_len(*c) : int64_t{0};\n",
      "  else if constexpr (requires { std::tuple_size<D>::value; }) { (void)c; return static_cast<int64_t>(std::tuple_size_v<D>); }\n",
      "  else if constexpr (std::is_array_v<std::remove_reference_t<C>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<C>>>, char>) return static_cast<int64_t>(std::string_view(c).size());\n",
      "  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return c ? static_cast<int64_t>(std::string_view(c).size()) : 0;\n",
      "  else { (void)c; return 0; }\n",
      "}\n"
    ),
    "al_sub"(
      "template <typename C, typename I1, typename I2> inline auto al_sub(const C& c, const I1& a, const I2& b) {\n",
      "  using D = std::decay_t<C>;\n",
      "  const int64_t lo0 = al_int(a), hi0 = al_int(b);\n",
      "  if constexpr (std::is_same_v<D, std::string>) {\n",
      "    const int64_t n = static_cast<int64_t>(c.size());\n",
      "    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);\n",
      "    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);\n",
      "    return c.substr(static_cast<std::size_t>(lo), static_cast<std::size_t>(hi - lo));\n",
      "  } else if constexpr (requires { c.begin(); c.size(); }) {\n",
      "    const int64_t n = static_cast<int64_t>(c.size());\n",
      "    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);\n",
      "    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);\n",
      "    return D(c.begin() + lo, c.begin() + hi);\n",
      "  } else { (void)c; (void)lo0; (void)hi0; return AlVal{}; }\n",
      "}\n"
    ),
    "al_cat"(
      "template <typename... Args> inline std::string al_cat(const Args&... args) {\n",
      "  std::string out;\n",
      "  (out.append(al_str(args)), ...);\n",
      "  return out;\n",
      "}\n"
    )
  );
}

/** Emit map operations after their key and value types are available. */
// local
function xarCppPreludeMaps(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "al_get"(
      "template <typename M, typename K> inline auto al_get(const M& m, const K& k) {\n",
      "  using DM = std::decay_t<M>;\n",
      "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
      "    auto it = m.find(static_cast<typename DM::key_type>(k));\n",
      "    return it != m.end() ? it->second : typename DM::mapped_type{};\n",
      "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
      "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_get(*mp, k);\n",
      "    return AlVal{};\n",
      "  } else { (void)m; (void)k; return AlVal{}; }\n",
      "}\n"
    ),
    "al_map_get_or"(
      "template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {\n",
      "  using DM = std::decay_t<M>;\n",
      "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
      "    auto it = m.find(static_cast<typename DM::key_type>(k));\n",
      "    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);\n",
      "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
      "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);\n",
      "    return AlVal(d);\n",
      "  } else { (void)m; (void)k; return AlVal(d); }\n",
      "}\n"
    ),
    "al_put"(
      "template <typename M, typename K, typename V> inline auto al_put(const M& m, const K& k, const V& v) {\n",
      "  using DM = std::decay_t<M>;\n",
      "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
      "    DM r = m; r[static_cast<typename DM::key_type>(k)] = static_cast<typename DM::mapped_type>(v); return r;\n",
      "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
      "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_put(*mp, k, v);\n",
      "    return AlMap{{AlVal(k), AlVal(v)}};\n",
      "  } else if constexpr (requires { m.size(); m[std::size_t{0}]; typename DM::value_type; } && !std::is_same_v<DM, std::string>) {\n",
      "    DM r = m; const int64_t idx = al_int(k);\n",
      "    if (idx >= 0 && idx < static_cast<int64_t>(r.size())) r[static_cast<std::size_t>(idx)] = static_cast<typename DM::value_type>(v);\n",
      "    return r;\n",
      "  } else { (void)m; (void)k; (void)v; return AlMap{}; }\n",
      "}\n"
    ),
    "al_has"(
      "template <typename M, typename K> inline bool al_has(const M& m, const K& k) {\n",
      "  using DM = std::decay_t<M>;\n",
      "  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {\n",
      "    return m.find(static_cast<typename DM::key_type>(k)) != m.end();\n",
      "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
      "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);\n",
      "    return false;\n",
      "  } else { (void)m; (void)k; return false; }\n",
      "}\n"
    ),
    "al_del"(
      "template <typename M, typename K> inline auto al_del(const M& m, const K& k) {\n",
      "  using DM = std::decay_t<M>;\n",
      "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
      "    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;\n",
      "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
      "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);\n",
      "    return AlMap{};\n",
      "  } else { (void)m; (void)k; return AlMap{}; }\n",
      "}\n"
    ),
    "al_map_keys"(
      "template <typename M> inline auto al_map_keys(const M& m) {\n",
      "  using DM = std::decay_t<M>;\n",
      "  if constexpr (requires { typename DM::key_type; }) {\n",
      "    std::vector<typename DM::key_type> out; out.reserve(m.size());\n",
      "    for (const auto& kv : m) out.push_back(kv.first);\n",
      "    return out;\n",
      "  } else { (void)m; return std::vector<AlVal>{}; }\n",
      "}\n"
    ),
    "al_map_vals"(
      "template <typename M> inline auto al_map_vals(const M& m) {\n",
      "  using DM = std::decay_t<M>;\n",
      "  if constexpr (requires { typename DM::mapped_type; }) {\n",
      "    std::vector<typename DM::mapped_type> out; out.reserve(m.size());\n",
      "    for (const auto& kv : m) out.push_back(kv.second);\n",
      "    return out;\n",
      "  } else { (void)m; return std::vector<AlVal>{}; }\n",
      "}\n"
    ),
    "al_map_fold"(
      "template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {\n",
      "  using DM = std::decay_t<M>;\n",
      "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
      "    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);\n",
      "    return acc;\n",
      "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
      "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);\n",
      "    throw std::runtime_error(\"Expected map\");\n",
      "  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error(\"Expected map\"); }\n",
      "}\n"
    )
  );
}

/** Emit call, contract, future and return helpers. */
// local
function xarCppPreludeControl(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "al_apply"("inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }\n"),
    "al_assert"("inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }\n"),
    "al_error"("[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }\n"),
    "al_big_int"("[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string(\"Alien integer literal \") + s + \" exceeds the C++20 view's 64-bit range\"); }\n"),
    "al_nan"("inline double al_nan() { return std::numeric_limits<double>::quiet_NaN(); }\n"),
    "al_inf"("inline double al_inf(double sign) { return sign * std::numeric_limits<double>::infinity(); }\n"),
    "al_catch_return"("template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }\n"),
    "al_return_val"("[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }\n"),
    "al_future"("template <typename F> inline AlVal al_future(F&& fn) { return fn(); }\n"),
    "al_force"("inline AlVal al_force(AlVal f) { return f; }\n"),
    "al_recv"("inline AlVal al_recv() { return nullptr; }\n"),
    "al_recv_timeout"("inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }\n"),
    "al_quasiquote"("inline AlVal al_quasiquote(AlVal x) { return x; }\n"),
    "al_unquote"("inline AlVal al_unquote(AlVal x) { return x; }\n"),
    "al_unquote_splice"("inline AlVal al_unquote_splice(AlVal x) { return x; }\n"),
    "al_values"(
      "inline AlVal al_values() { return {}; }\n",
      "template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }\n"
    ),
    "al_reverse"(
      "template <typename C> inline auto al_reverse(const C& xs) {\n",
      "  using D = std::decay_t<C>;\n",
      "  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());\n",
      "  else return AlVal(xs);\n",
      "}\n"
    ),
    "al_format_sexp"("inline std::string al_format_sexp(const AlVal&) { return {}; }\n")
  );
}

/** Emit text and byte helpers after the sequence and scalar primitives. */
// local
function xarCppPreludeTextAndBytes(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "al_string_join"(
      "template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {\n",
      "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n",
      "    std::string out; bool first = true;\n",
      "    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }\n",
      "    return out;\n",
      "  } else { (void)xs; (void)sep; return {}; }\n",
      "}\n"
    ),
    "al_string_downcase"(
      "inline std::string al_string_downcase(std::string s) {\n",
      "  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }\n",
      "  return s;\n",
      "}\n"
    ),
    "al_string_find"(
      "inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {\n",
      "  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;\n",
      "  const auto pos = s.find(pat, static_cast<std::size_t>(start));\n",
      "  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);\n",
      "}\n"
    ),
    "al_string_eq_at"(
      "inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {\n",
      "  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;\n",
      "  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;\n",
      "}\n"
    ),
    "al_string_ref"(
      "inline std::string al_string_ref(const std::string& s, int64_t idx) {\n",
      "  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;\n",
      "  if (k < 0 || k >= n) throw std::out_of_range(\"al_string_ref\");\n",
      "  return std::string(1, s[static_cast<std::size_t>(k)]);\n",
      "}\n"
    ),
    "al_sha256"("inline std::string al_sha256(const std::string&) { return std::string(32, '\\0'); }\n"),
    "al_hmac_sha256"("inline std::string al_hmac_sha256(const std::string&, const std::string&) { return std::string(32, '\\0'); }\n"),
    "al_print"("inline AlVal al_print(const AlVal&) { return nullptr; }\n"),
    "al_bytes_concat"(
      "template <typename C> inline std::string al_bytes_concat(const C& xs) {\n",
      "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n",
      "    std::string out; for (const auto& s : xs) out += al_str(s); return out;\n",
      "  } else { (void)xs; return {}; }\n",
      "}\n"
    ),
    "al_bytes_byte"("inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }\n"),
    "al_bytes_find_byte"(
      "inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {\n",
      "  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;\n",
      "  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));\n",
      "  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);\n",
      "}\n"
    ),
    "al_bytes_skip_ws"(
      "inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {\n",
      "  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {\n",
      "    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);\n",
      "    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;\n",
      "  }\n",
      "  return i;\n",
      "}\n"
    ),
    "al_bytes_scan_atom"(
      "inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {\n",
      "  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {\n",
      "    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);\n",
      "    if (c <= 32 || c == '(' || c == ')' || c == '\"' || c == ';') break;\n",
      "    ++i;\n",
      "  }\n",
      "  return i;\n",
      "}\n"
    ),
    "al_bytes_u32_at"(
      "inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {\n",
      "  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;\n",
      "  const auto k = static_cast<std::size_t>(i);\n",
      "  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |\n",
      "    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |\n",
      "    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |\n",
      "    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));\n",
      "}\n"
    ),
    "al_bytes_u32"("inline std::string al_bytes_u32(int64_t) { return std::string(4, '\\0'); }\n"),
    "al_bytes_u64"("inline std::string al_bytes_u64(int64_t) { return std::string(8, '\\0'); }\n"),
    "al_bytes_u16"("inline std::string al_bytes_u16(int64_t) { return std::string(2, '\\0'); }\n"),
    "al_bytes_i64"("inline std::string al_bytes_i64(int64_t) { return std::string(8, '\\0'); }\n"),
    "al_bytes_write_file"("inline AlVal al_bytes_write_file(const std::string&, const std::string&) { return nullptr; }\n"),
    "al_bytes_read_file"("inline std::string al_bytes_read_file(const std::string&) { return {}; }\n")
  );
}

/** Emit parser, system, actor, parallel and math runtime helpers. */
// local
function xarCppPreludeRuntime(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "al_try"("template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }\n"),
    "al_parse_lisp"("inline AlVal al_parse_lisp(const std::string&) { return {}; }\n"),
    "al_try_parse_lisp"("inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }\n"),
    "al_read_file"("inline std::string al_read_file(const std::string&) { return {}; }\n"),
    "al_write_file"("inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }\n"),
    "al_write_stdout"("inline AlVal al_write_stdout(const std::string&) { return nullptr; }\n"),
    "al_write_stderr"("inline AlVal al_write_stderr(const std::string&) { return nullptr; }\n"),
    "al_print_err"("inline AlVal al_print_err(const AlVal&) { return nullptr; }\n"),
    "al_sys_exec"("inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }\n"),
    "al_sys_time_ns"("inline int64_t al_sys_time_ns() { return 0; }\n"),
    "al_sys_wall_seconds"("inline int64_t al_sys_wall_seconds() { return 0; }\n"),
    "al_sys_stat"("inline AlVal al_sys_stat(const std::string&) { return nullptr; }\n"),
    "al_sys_argv"("inline std::vector<std::string> al_sys_argv() { return {}; }\n"),
    "al_sys_env"("inline AlVal al_sys_env(const std::string&) { return nullptr; }\n"),
    "al_sys_mkdir"("inline int64_t al_sys_mkdir(const std::string&) { return 0; }\n"),
    "al_sys_unlink"("inline int64_t al_sys_unlink(const std::string&) { return 0; }\n"),
    "al_sys_rmdir"("inline int64_t al_sys_rmdir(const std::string&) { return 0; }\n"),
    "al_sys_exit"("[[noreturn]] inline void al_sys_exit(int64_t) { throw std::runtime_error(\"exit\"); }\n"),
    "al_sys_getpid"("inline int64_t al_sys_getpid() { return 0; }\n"),
    "al_sys_sleep_ms"("inline AlVal al_sys_sleep_ms(int64_t) { return nullptr; }\n"),
    "al_self"("inline AlPid<> al_self() { return 0; }\n"),
    "al_make_pid"("inline AlPid<> al_make_pid(int64_t, int64_t) { return 0; }\n"),
    "al_spawn"("template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }\n"),
    "al_send"("inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }\n"),
    "al_monitor"("inline AlVal al_monitor(const AlVal&) { return nullptr; }\n"),
    "al_node_listen"("template <typename... Args> inline AlVal al_node_listen(Args&&...) { return nullptr; }\n"),
    "al_node_connect"("template <typename... Args> inline AlVal al_node_connect(Args&&...) { return nullptr; }\n"),
    "al_node_send"("template <typename... Args> inline AlVal al_node_send(Args&&...) { return nullptr; }\n"),
    "al_pmap"("inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }\n"),
    "al_pfold"("inline AlVal al_pfold(const AlVal&, const AlVal&, const AlVal&) { return {}; }\n"),
    "al_abs"("template <typename T> inline auto al_abs(const T& x) { if constexpr (std::is_floating_point_v<std::decay_t<T>>) return std::fabs(x); else { const int64_t v = al_int(x); return v < 0 ? static_cast<int64_t>(0ULL - static_cast<uint64_t>(v)) : v; } }\n"),
    "al_min"("template <typename A, typename B> inline auto al_min(const A& a, const B& b) { return a < b ? a : b; }\n"),
    "al_max"("template <typename A, typename B> inline auto al_max(const A& a, const B& b) { return a > b ? a : b; }\n"),
    "al_sqrt"("inline double al_sqrt(double x) { return std::sqrt(x); }\n"),
    "al_floor"("inline double al_floor(double x) { return std::floor(x); }\n"),
    "al_ceil"("inline double al_ceil(double x) { return std::ceil(x); }\n"),
    "al_round"("inline double al_round(double x) { return std::round(x); }\n"),
    "al_jit_call"("template <typename... Args> inline AlVal al_jit_call(Args&&...) { return {}; }\n")
  );
}

/** Emit variant access and predicates after dynamic values and boxes. */
// local
function xarCppPreludeVariants(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "al_get_if"(
      "template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};\n",
      "template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};\n",
      "template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };\n",
      "template <template <typename...> class V, typename Head, typename... Tail>\n",
      "struct al_find_spec<V, Head, Tail...> {\n",
      "  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;\n",
      "};\n",
      "template <typename T, typename U> inline const T* al_get_if(const U& x) {\n",
      "  using D = std::decay_t<U>;\n",
      "  if constexpr (std::is_same_v<D, T>) return &x;\n",
      "  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);\n",
      "  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;\n",
      "  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();\n",
      "  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();\n",
      "  else { (void)x; return nullptr; }\n",
      "}\n",
      "template <template <typename...> class V, typename... Alts>\n",
      "inline auto al_get_if(const std::variant<Alts...>& x) {\n",
      "  using Match = typename al_find_spec<V, Alts...>::type;\n",
      "  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);\n",
      "  else return std::get_if<Match>(&x);\n",
      "}\n",
      "template <template <typename...> class V, typename U>\n",
      "inline auto al_get_if(const U& x) {\n",
      "  using D = std::decay_t<U>;\n",
      "  if constexpr (al_is_spec_of<V, D>::value) return &x;\n",
      "  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {\n",
      "    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);\n",
      "  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();\n",
      "  else { (void)x; return static_cast<const V<>*>(nullptr); }\n",
      "}\n"
    ),
    "al_is"(
      "template <typename T, typename U> inline bool al_is(const U& x) { return al_get_if<T>(x) != nullptr; }\n",
      "template <template <typename...> class V, typename U> inline bool al_is(const U& x) { return al_get_if<V>(x) != nullptr; }\n"
    )
  );
}

/** Emit selected C++20 helpers in declaration dependency order. */
export function xarCppPreludeCode(used: unknown): unknown {
  return (xarCppPreludeBaseTypes(used) + xarCppPreludeDynamicValue(used) + xarCppPreludeValueHelpers(used) + xarCppPreludeArithmetic(used) + xarCppPreludeListAndScalar(used) + xarCppPreludeSequences(used) + xarCppPreludeMaps(used) + xarCppPreludeControl(used) + xarCppPreludeTextAndBytes(used) + xarCppPreludeRuntime(used) + xarCppPreludeVariants(used));
}

/** Test whether byte `c` is a C++ identifier character (`[A-Za-z0-9_]`). */
export function xarCppIdentByteP(c: unknown): unknown {
  return (
    (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
    (
      (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
      ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 95n)))
    )
  );
}

/** Advance `i` past C++ identifier characters `[A-Za-z0-9_]` starting inside `s`. */
export function xarCppScanIdentEnd(s: unknown, i: unknown, n: unknown): unknown {
  if (((i < n) && al_truthy(xarCppIdentByteP(al_at(s, i))))) {
    return xarCppScanIdentEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Single linear scan over `body` jumping directly between `"al_"` tokens via `string-find` to detect all referenced `al_*` helpers in one pass. */
export function xarCppScanAlLoop(body: unknown, pos: unknown, n: unknown, hset: unknown, acc: unknown): unknown {
  const hit = stringFind(body, "al_", pos);
  if ((hit < 0n)) {
    return acc;
  } else {
    const prevOk = (
      al_bool((hit === 0n)) ||
      al_bool((!(al_truthy(xarCppIdentByteP(al_at(body, al_wrap((hit - 1n))))))))
    );
    const end = xarCppScanIdentEnd(body, al_wrap((hit + 3n)), n);
    const nextOk = (
      (end < n)
        ? (() => {
          const c = al_at(body, end);
          return (al_bool((c === 40n)) || al_bool((c === 60n)));
        })()
        : null
    );
    const acc2 = (
      (al_truthy(prevOk) && al_truthy(nextOk))
        ? (() => {
          const tok = al_sub(body, hit, end);
          if (hset.has(tok)) {
            return mapPut(acc, tok, true);
          } else {
            return acc;
          }
        })()
        : acc
    );
    return xarCppScanAlLoop(body, end, n, hset, acc2);
  }
}

/** Single linear scan over `body` jumping between `"Al"` prefixes to detect `AlVal`/`AlSym`/`AlPid`/`AlPair`/`AlMap`/`AlBox`. */
export function xarCppScanAltypesLoop(body: unknown, pos: unknown, n: unknown, tset: unknown, acc: unknown): unknown {
  const hit = stringFind(body, "Al", pos);
  if ((hit < 0n)) {
    return acc;
  } else {
    const prevOk = (
      al_bool((hit === 0n)) ||
      al_bool((!(al_truthy(xarCppIdentByteP(al_at(body, al_wrap((hit - 1n))))))))
    );
    const end = xarCppScanIdentEnd(body, al_wrap((hit + 2n)), n);
    const acc2 = (
      al_truthy(prevOk)
        ? (() => {
          const tok = al_sub(body, hit, end);
          if (tset.has(tok)) {
            return mapPut(acc, tok, true);
          } else {
            return acc;
          }
        })()
        : acc
    );
    return xarCppScanAltypesLoop(body, end, n, tset, acc2);
  }
}

/** Emit typed IEEE floating-point helpers, using the float overload for the binary32 FMA. */
// local
function xarCppFpxPrelude(used: ReadonlyMap<unknown, unknown>): string {
  return xarCgeMPrelude(
    used,
    "al_f64_fma"("inline double al_f64_fma(double a, double b, double c) { return std::fma(a, b, c); }\n"),
    "al_f64_floor"("inline double al_f64_floor(double x) { return std::floor(x); }\n"),
    "al_f64_ceil"("inline double al_f64_ceil(double x) { return std::ceil(x); }\n"),
    "al_f64_trunc"("inline double al_f64_trunc(double x) { return std::trunc(x); }\n"),
    "al_f32_fma"(
      "inline double al_f32_fma(double a, double b, double c) {\n",
      "  return std::fma(static_cast<float>(a), static_cast<float>(b), static_cast<float>(c));\n}\n"
    ),
    "al_f16_widen"(
      "inline double al_f16_widen(int64_t h) {\n",
      "  uint64_t sign = (static_cast<uint64_t>(h) & 0x8000) << 48;\n",
      "  uint64_t frac = h & 1023;\n",
      "  unsigned exp = (h >> 10) & 31;\n",
      "  if (exp == 0) return (sign ? -1.0 : 1.0) * (static_cast<double>(frac) * 0x1p-24);\n",
      "  if (exp == 31 && frac != 0) frac |= 512; // Quiet, preserving sign and payload.\n",
      "  return std::bit_cast<double>(sign | (uint64_t(exp == 31 ? 2047 : exp + 1008) << 52) | (frac << 42));\n}\n"
    ),
    "al_f16_narrow"(
      "inline int64_t al_f16_narrow(double x) {\n",
      "  uint32_t bits = std::bit_cast<uint32_t>(static_cast<float>(x));\n",
      "  uint32_t sign = (bits >> 16) & 0x8000, exp = (bits >> 23) & 255, frac = bits & 0x7fffff;\n",
      "  if (exp == 255 && frac != 0) return 0x7e00;\n",
      "  if (exp >= 143) return sign | 0x7c00;\n",
      "  if (exp < 102) return sign;\n",
      "  unsigned shift = exp >= 113 ? 13 : 126 - exp;\n",
      "  uint32_t mant = exp >= 113 ? frac : frac | 0x800000;\n",
      "  uint32_t base = exp >= 113 ? (exp - 112) << 10 : 0;\n",
      "  // Add half minus one, plus the retained bit for ties-to-even.\n",
      "  uint32_t rounded = (mant + ((1u << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n",
      "  return sign | (base + rounded);\n}\n"
    )
  );
}

/** Compute transitive helper/type dependencies via single-pass linear scanning and emit the selective C++20 runtime prelude. */
export function xarCppRenderPrelude(body: unknown): unknown {
  const n = al_len(body);
  const hset = xarListToSet(xarCppHelperNames());
  const tset = xarListToSet(["AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox"]);
  const u0a = xarCppScanAlLoop(body, 0n, n, hset, new Map());
  const u0b = ((stringFind(body, "sexp(", 0n) >= 0n) ? mapPut(u0a, "sexp", true) : u0a);
  const u0 = xarCppScanAltypesLoop(body, 0n, n, tset, u0b);
  const u1 = (u0.has("al_is") ? mapPut(u0, "al_get_if", true) : u0);
  const u2 = ((u1.has("al_and") || u1.has("al_or")) ? mapPut(u1, "al_truthy", true) : u1);
  const u3 = (
    (u2.has("al_truthy") || u2.has("al_is_list") || u2.has("al_list_empty"))
      ? mapPut(u2, "al_is_null", true)
      : u2
  );
  const u3b = (u3.has("al_is_list") ? mapPut(u3, "al_is_pair", true) : u3);
  const u3c = (u3b.has("al_is_pid") ? mapPut(u3b, "al_is_int", true) : u3b);
  const u4 = (
    (u3c.has("al_error") ||
      u3c.has("al_cat") ||
      u3c.has("al_string_join") ||
      u3c.has("al_bytes_concat"))
      ? mapPut(u3c, "al_str", true)
      : u3c
  );
  const u4b = (
    (u4.has("al_at_c") || u4.has("al_nth") || u4.has("al_vec_ref"))
      ? mapPut(u4, "al_at", true)
      : u4
  );
  const u4c = (
    (u4b.has("al_at") ||
      u4b.has("al_vec_get_or") ||
      u4b.has("al_vec_set") ||
      u4b.has("al_sub") ||
      u4b.has("al_abs") ||
      u4b.has("al_put"))
      ? mapPut(u4b, "al_int", true)
      : u4b
  );
  const u4d = (u4c.has("al_vec_set") ? mapPut(u4c, "al_f64", true) : u4c);
  const u4e = (u4d.has("al_member") ? mapPut(u4d, "al_equal", true) : u4d);
  const u5 = (
    (u4e.has("al_self") || u4e.has("al_make_pid") || u4e.has("al_spawn"))
      ? mapPut(u4e, "AlPid", true)
      : u4e
  );
  const u6 = (u5.has("al_cons") ? mapPut(u5, "AlPair", true) : u5);
  const u7 = ((u6.has("al_put") || u6.has("al_del")) ? mapPut(u6, "AlMap", true) : u6);
  const needsVal = (
    al_bool(u7.has("AlVal")) ||
    (
      al_bool(u7.has("AlPair")) ||
      (
        al_bool(u7.has("AlMap")) ||
        (
          al_bool(u7.has("sexp")) ||
          (
            al_bool(u7.has("al_list")) ||
            (
              al_bool(u7.has("al_is_null")) ||
              (
                al_bool(u7.has("al_and")) ||
                (
                  al_bool(u7.has("al_or")) ||
                  (
                    al_bool(u7.has("al_if")) ||
                    (
                      al_bool(u7.has("al_div")) ||
                      (
                        al_bool(u7.has("al_fx_div")) ||
                        (
                          al_bool(u7.has("al_mod")) ||
                          (
                            al_bool(u7.has("al_shl")) ||
                            (
                              al_bool(u7.has("al_shr")) ||
                              (
                                al_bool(u7.has("al_fx_add")) ||
                                (
                                  al_bool(u7.has("al_fx_sub")) ||
                                  (
                                    al_bool(u7.has("al_fx_mul")) ||
                                    (
                                      al_bool(u7.has("al_fx_neg")) ||
                                      (
                                        al_bool(u7.has("al_neg")) ||
                                        (
                                          al_bool(u7.has("al_eq")) ||
                                          (
                                            al_bool(u7.has("al_equal")) ||
                                            (
                                              al_bool(u7.has("al_cons")) ||
                                              (
                                                al_bool(u7.has("al_head")) ||
                                                (
                                                  al_bool(u7.has("al_tail")) ||
                                                  (
                                                    al_bool(u7.has("al_list_head_or")) ||
                                                    (
                                                      al_bool(u7.has("al_at")) ||
                                                      (
                                                        al_bool(u7.has("al_at_c")) ||
                                                        (
                                                          al_bool(u7.has("al_vec_get_or")) ||
                                                          (
                                                            al_bool(u7.has("al_vec_from_list")) ||
                                                            (
                                                              al_bool(u7.has("al_vec_make")) ||
                                                              (
                                                                al_bool(u7.has("al_sub")) ||
                                                                (
                                                                  al_bool(u7.has("al_int")) ||
                                                                  (
                                                                    al_bool(u7.has("al_f64")) ||
                                                                    (
                                                                      al_bool(u7.has("al_str")) ||
                                                                      (
                                                                        al_bool(u7.has("al_get")) ||
                                                                        (
                                                                          al_bool(u7.has("al_map_get_or")) ||
                                                                          (
                                                                            al_bool(u7.has("al_map_fold")) ||
                                                                            (
                                                                              al_bool(u7.has("al_map_keys")) ||
                                                                              (
                                                                                al_bool(u7.has("al_map_vals")) ||
                                                                                (
                                                                                  al_bool(u7.has("al_apply")) ||
                                                                                  (
                                                                                    al_bool(u7.has("al_error")) ||
                                                                                    (
                                                                                      al_bool(u7.has("al_big_int")) ||
                                                                                      (
                                                                                        al_bool(u7.has("al_catch_return")) ||
                                                                                        (
                                                                                          al_bool(u7.has("al_return_val")) ||
                                                                                          (
                                                                                            al_bool(u7.has("al_future")) ||
                                                                                            (
                                                                                              al_bool(u7.has("al_force")) ||
                                                                                              (
                                                                                                al_bool(u7.has("al_recv")) ||
                                                                                                (
                                                                                                  al_bool(u7.has("al_recv_timeout")) ||
                                                                                                  (
                                                                                                    al_bool(u7.has("al_quasiquote")) ||
                                                                                                    (
                                                                                                      al_bool(u7.has("al_unquote")) ||
                                                                                                      (
                                                                                                        al_bool(u7.has("al_unquote_splice")) ||
                                                                                                        (
                                                                                                          al_bool(u7.has("al_values")) ||
                                                                                                          (
                                                                                                            al_bool(u7.has("al_reverse")) ||
                                                                                                            (
                                                                                                              al_bool(u7.has("al_format_sexp")) ||
                                                                                                              (
                                                                                                                al_bool(u7.has("al_print")) ||
                                                                                                                (
                                                                                                                  al_bool(u7.has("al_print_err")) ||
                                                                                                                  (
                                                                                                                    al_bool(u7.has("al_bytes_write_file")) ||
                                                                                                                    (
                                                                                                                      al_bool(u7.has("al_try")) ||
                                                                                                                      (
                                                                                                                        al_bool(u7.has("al_parse_lisp")) ||
                                                                                                                        (
                                                                                                                          al_bool(u7.has("al_try_parse_lisp")) ||
                                                                                                                          (
                                                                                                                            al_bool(u7.has("al_write_file")) ||
                                                                                                                            (
                                                                                                                              al_bool(u7.has("al_write_stdout")) ||
                                                                                                                              (
                                                                                                                                al_bool(u7.has("al_write_stderr")) ||
                                                                                                                                (
                                                                                                                                  al_bool(u7.has("al_sys_exec")) ||
                                                                                                                                  (
                                                                                                                                    al_bool(u7.has("al_sys_stat")) ||
                                                                                                                                    (
                                                                                                                                      al_bool(u7.has("al_sys_env")) ||
                                                                                                                                      (
                                                                                                                                        al_bool(u7.has("al_sys_sleep_ms")) ||
                                                                                                                                        (
                                                                                                                                          al_bool(u7.has("al_send")) ||
                                                                                                                                          (
                                                                                                                                            al_bool(u7.has("al_monitor")) ||
                                                                                                                                            (
                                                                                                                                              al_bool(u7.has("al_node_listen")) ||
                                                                                                                                              (
                                                                                                                                                al_bool(u7.has("al_node_connect")) ||
                                                                                                                                                (
                                                                                                                                                  al_bool(u7.has("al_node_send")) ||
                                                                                                                                                  (
                                                                                                                                                    al_bool(u7.has("al_pmap")) ||
                                                                                                                                                    (al_bool(u7.has("al_pfold")) || (al_bool(u7.has("al_jit_call")) || al_bool(u7.has("al_assoc"))))
                                                                                                                                                  )
                                                                                                                                                )
                                                                                                                                              )
                                                                                                                                            )
                                                                                                                                          )
                                                                                                                                        )
                                                                                                                                      )
                                                                                                                                    )
                                                                                                                                  )
                                                                                                                                )
                                                                                                                              )
                                                                                                                            )
                                                                                                                          )
                                                                                                                        )
                                                                                                                      )
                                                                                                                    )
                                                                                                                  )
                                                                                                                )
                                                                                                              )
                                                                                                            )
                                                                                                          )
                                                                                                        )
                                                                                                      )
                                                                                                    )
                                                                                                  )
                                                                                                )
                                                                                              )
                                                                                            )
                                                                                          )
                                                                                        )
                                                                                      )
                                                                                    )
                                                                                  )
                                                                                )
                                                                              )
                                                                            )
                                                                          )
                                                                        )
                                                                      )
                                                                    )
                                                                  )
                                                                )
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  );
  const u8 = (al_truthy(needsVal) ? mapPut(u7, "AlVal", true) : u7);
  const t21 = xarT21CppPrelude(body);
  if (((al_len(mapKeys(u8)) === 0n) && (al_len(t21) === 0n))) {
    return "";
  } else {
    return ("// Alien C++20 lightweight runtime declarations\n" + xarCppPreludeCode(u8) + xarCppFpxPrelude(u8) + t21 + "\n");
  }
}

/** Check whether `needle` appears in the tiny `prelude` first before scanning `body`. */
export function xarCppHasInEither(prelude: unknown, body: unknown, needle: unknown): unknown {
  return al_or(xarStrContainsP(prelude, needle), () => xarStrContainsP(body, needle));
}

/** Emit minimal standard C++20 `#include` headers, probing the small prelude before scanning `body`. */
export function xarCppRenderIncludes(prelude: unknown, body: unknown): unknown {
  const needAny = xarStrContainsP(prelude, "std::any");
  const needBit = xarStrContainsP(prelude, "std::bit_cast");
  const needCmath = al_or(
    xarStrContainsP(prelude, "std::fma"),
    () => al_or(
      xarStrContainsP(prelude, "std::isnan"),
      () => al_or(
        xarStrContainsP(prelude, "std::sqrt"),
        () => al_or(
          xarStrContainsP(prelude, "std::floor"),
          () => al_or(
            xarStrContainsP(prelude, "std::ceil"),
            () => al_or(
              xarStrContainsP(prelude, "std::trunc"),
              () => al_or(xarStrContainsP(prelude, "std::round"), () => xarStrContainsP(prelude, "std::fabs"))
            )
          )
        )
      )
    )
  );
  const needCstddef = al_or(
    xarCppHasInEither(prelude, body, "std::size_t"),
    () => xarCppHasInEither(prelude, body, "std::nullptr_t")
  );
  const needLimits = xarCppHasInEither(prelude, body, "std::numeric_limits");
  const needStdexcept = al_or(
    xarCppHasInEither(prelude, body, "std::runtime_error"),
    () => al_or(
      xarStrContainsP(prelude, "std::out_of_range"),
      () => al_or(
        xarStrContainsP(prelude, "std::overflow_error"),
        () => xarStrContainsP(prelude, "std::domain_error")
      )
    )
  );
  const needSv = xarStrContainsP(prelude, "std::string_view");
  const needTuple = al_or(
    xarCppHasInEither(prelude, body, "std::tuple"),
    () => xarStrContainsP(body, "std::make_tuple")
  );
  const needTt = al_or(
    xarStrContainsP(prelude, "std::is_"),
    () => al_or(
      xarStrContainsP(prelude, "std::decay_t"),
      () => al_or(
        xarStrContainsP(prelude, "std::enable_if_t"),
        () => al_or(
          xarStrContainsP(prelude, "std::conditional_t"),
          () => al_or(
            xarStrContainsP(body, "std::type_identity_t"),
            () => xarStrContainsP(body, "std::decay_t")
          )
        )
      )
    )
  );
  const needConcepts = al_or(
    xarCppHasInEither(prelude, body, "std::convertible_to"),
    () => xarCppHasInEither(prelude, body, "std::same_as")
  );
  return ((al_truthy(needAny) ? "#include <any>\n" : "") + (al_truthy(needBit) ? "#include <bit>\n" : "") + (al_truthy(needCmath) ? "#include <cmath>\n" : "") + (al_truthy(needConcepts) ? "#include <concepts>\n" : "") + (al_truthy(needCstddef) ? "#include <cstddef>\n" : "") + "#include <cstdint>\n" + "#include <functional>\n" + (al_truthy(needLimits) ? "#include <limits>\n" : "") + "#include <memory>\n" + "#include <optional>\n" + (al_truthy(needStdexcept) ? "#include <stdexcept>\n" : "") + "#include <string>\n" + (al_truthy(needSv) ? "#include <string_view>\n" : "") + (al_truthy(needTuple) ? "#include <tuple>\n" : "") + (al_truthy(needTt) ? "#include <type_traits>\n" : "") + "#include <unordered_map>\n" + "#include <utility>\n" + "#include <variant>\n" + "#include <vector>\n\n");
}

/** Emit the C++20 view summary header comment and optional file-level effect summary. */
export function xarCppRenderBanner(stats: unknown): unknown {
  const df = al_at(stats, 0n);
  const st = al_at(stats, 1n);
  const ef = al_at(stats, 2n);
  const head_2 = ("// [Alien pure view (cpp) | " + al_str(df) + " fns, " + al_str(st) + " structs | " + al_str(ef) + " effectful]\n");
  const eff = xarFormatEffects(stats);
  const effLine = ((eff === null) ? "" : ("// effects: " + eff + "\n"));
  return (head_2 + effLine + "\n");
}

/** Record a PascalCase declared type name in `stbl`'s scope-keyed `__cpp_decl_types_*` set for C-C3 template-param disambiguation. */
export function xarCppRecordDeclType(modPfx: unknown, pname: unknown, stbl: unknown): unknown {
  const key = ((modPfx === null) ? "__cpp_decl_types_top" : ("__cpp_decl_types_" + modPfx));
  const cur = (stbl.get(key) ?? null);
  const m = ((cur === null) ? new Map() : cur);
  return mapPut(stbl, key, mapPut(m, pname, true));
}

/** Extract field type expressions (or `nil` for untyped fields) from a struct/variant field list. */
export function xarCppExtractFieldTys(fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    const [_fs, hasTy, ty] = xarSplitTypedItem(head(fields));
    return xarCppExtractFieldTys(tail(fields), cons((al_truthy(hasTy) ? ty : null), acc));
  }
}

/** Register `<struct>-<field>` accessor mappings (and boxed field flags for `->` access) in `stbl`. */
export function xarCppPrescanStructAccs(modPfx: unknown, slow: unknown, fields: unknown, boxSet: unknown, kw: unknown, stbl: unknown): unknown {
  if ((!pairp(fields))) {
    return stbl;
  } else {
    const [fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const fraw = al_str(fsym);
    const flow = stringDowncase(fraw);
    const akey = ((modPfx === null) ? (slow + "-" + flow) : (modPfx + "/" + slow + "-" + flow));
    const cfld = xarCppSanitizeIdent(fraw, kw);
    const s1 = xarCppPutIn(stbl, "__cpp_accs", akey, cfld);
    const isBx = (
      al_truthy(hasTy)
        ? (
          (!(boxSet === null))
            ? al_or(
              (
                symbolp(ty)
                  ? (() => {
                    const [_b, nm] = xarStripBang(stringDowncase(al_str(ty)));
                    return al_bool(boxSet.has(nm));
                  })()
                  : null
              ),
              () => (
                pairp(ty)
                  ? (
                    symbolp(head(ty))
                      ? (() => {
                        const [_b, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
                        return al_bool(boxSet.has(hn));
                      })()
                      : null
                  )
                  : null
              )
            )
            : null
        )
        : null
    );
    const s2 = (al_truthy(isBx) ? xarCppPutIn(s1, "__cpp_acc_boxed", akey, true) : s1);
    return xarCppPrescanStructAccs(modPfx, slow, tail(fields), boxSet, kw, s2);
  }
}

/** Set `key` to `val` in the nested prescan table `stbl[tbl]`, creating that table on first use. */
// local
function xarCppPutIn(stbl: unknown, tbl: unknown, key: unknown, val: unknown): unknown {
  const m0 = (stbl.get(tbl) ?? null);
  return mapPut(stbl, tbl, mapPut(((m0 === null) ? new Map() : m0), key, val));
}

/** Register a qualified predicate entry `(cons mod-pfx pshort)` under `pkey` in `stbl["__cpp_preds"]`. */
export function xarCppPutPred(pkey: unknown, modPfx: unknown, pshort: unknown, stbl: unknown): unknown {
  return xarCppPutIn(stbl, "__cpp_preds", pkey, cons(modPfx, pshort));
}

/** Collect lowercased names of all `struct`/`defstruct`/`data`/`deftype` declared in a scope for boxed-accessor prescan. */
export function xarCppPrescanScopeTypes(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (al_truthy(xarStrEq2(al_str(head(f)), "struct", "defstruct")) ||
        al_truthy(xarStrEq2(al_str(head(f)), "data", "deftype"))) &&
      (xarProperListLen(f) >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      const [_ts, traw, _tps] = xarSplitTypeHdr(head(tail(f)));
      return xarCppPrescanScopeTypes(tail(forms), mapPut(acc, stringDowncase(traw), true));
    } else {
      return xarCppPrescanScopeTypes(tail(forms), acc);
    }
  }
}

/** Record C++20 generic/single/renamed ADT variant metadata, owner types, field types, qualified predicates, and declared type names in `stbl`. */
export function xarCppPrescanDataVariants(vs: unknown, modPfx: unknown, tlow: unknown, tname: unknown, tps: unknown, isMulti: unknown, tarity: unknown, boxSet: unknown, kw: unknown, stbl: unknown): unknown {
  if ((!pairp(vs))) {
    return stbl;
  } else {
    const v = head(vs);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vlow = stringDowncase(vraw);
    const vkey = ((modPfx === null) ? vlow : (modPfx + "/" + vlow));
    const vshort0 = xarCppDeclPascal(vraw, modPfx, stbl, kw);
    const same = (al_equal(tlow, vlow) || al_equal(xarCppShortTypeName(tname), vshort0));
    const vshort = ((al_truthy(same) && al_truthy(isMulti)) ? (vshort0 + "Variant") : vshort0);
    const s0 = xarCppRecordDeclType(modPfx, vshort, xarCppRecordDeclType(modPfx, vshort0, mapPut(stbl, ("__cpp_vowner___adt_" + vkey), tname)));
    const s1 = ((al_truthy(same) && (!al_truthy(isMulti))) ? mapPut(s0, ("__cpp_single___adt_" + vkey), true) : ((al_truthy(same) && al_truthy(isMulti)) ? (() => {
      const ren = ((modPfx === null) ? vshort : (xarCppFmtModPath(modPfx, kw) + "::" + vshort));
      return mapPut(s0, ("__cpp_vrename___adt_" + vkey), ren);
    })() : s0));
    const s2 = (
      (tarity > 0n)
        ? mapPut(mapPut(s1, ("__cpp_vgeneric___adt_" + vkey), tname), ("__cpp_vtarity___adt_" + vkey), tarity)
        : s1
    );
    const ftys = (pairp(v) ? xarCppExtractFieldTys(tail(v), null) : null);
    const s2b = (
      (pairp(v) && (!(ftys === null)))
        ? mapPut(s2, ("__cpp_vinfo___adt_" + vkey), cons(tps, ftys))
        : s2
    );
    const s3 = (pairp(v) ? xarCppPrescanStructAccs(modPfx, vlow, tail(v), boxSet, kw, s2b) : s2b);
    const pkey = ((modPfx === null) ? (vlow + "-p") : (modPfx + "/" + vlow + "-p"));
    const s4 = xarCppPutPred(pkey, modPfx, vshort, s3);
    return xarCppPrescanDataVariants(tail(vs), modPfx, tlow, tname, tps, isMulti, tarity, boxSet, kw, s4);
  }
}

/** Prescan C++20 structs, ADTs, type aliases, field accessors, qualified predicates, `-> bool` functions, and param types into `stbl`. */
export function xarCppPrescanExtrasLoop(forms: unknown, modPfx: unknown, kw: unknown, stbl: unknown, cases: unknown, scopeTys: unknown, definedTys: unknown): unknown {
  if ((forms === null)) {
    return stbl;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarCppPrescanExtrasLoop(rem, modPfx, kw, stbl, cases, scopeTys, definedTys);
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const mpfx = stringDowncase(al_str(head(tail(f))));
        const mtys = xarCppPrescanScopeTypes(tail(tail(f)), new Map());
        const s1 = xarCppPrescanExtrasLoop(tail(tail(f)), mpfx, kw, stbl, cases, mtys, new Map());
        return xarCppPrescanExtrasLoop(rem, modPfx, kw, s1, cases, scopeTys, definedTys);
      } else if ((al_truthy(xarStrEq2(hn, "struct", "defstruct")) &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_ssym, sraw, _tps] = xarSplitTypeHdr(head(tail(f)));
        const slow = stringDowncase(sraw);
        const menv = xarEnvWithMod(xarCppEnvEmpty(stbl), modPfx, new Map(), new Map());
        const sshort = xarCppDeclPascal(sraw, modPfx, stbl, kw);
        const fields = xarStructFieldsCtx(f, stbl, new Map(), xarEnvToModCtx(menv));
        const undefSet = mapPut(xarCppDiffSets(mapKeys(scopeTys), definedTys, new Map()), slow, true);
        const s0 = xarCppRecordDeclType(modPfx, sshort, stbl);
        const s1 = xarCppPrescanStructAccs(modPfx, slow, fields, undefSet, kw, s0);
        const pkey = ((modPfx === null) ? (slow + "-p") : (modPfx + "/" + slow + "-p"));
        const s2 = xarCppPutPred(pkey, modPfx, sshort, s1);
        return xarCppPrescanExtrasLoop(rem, modPfx, kw, s2, cases, scopeTys, mapPut(definedTys, slow, true));
      } else if ((al_truthy(xarStrEq2(hn, "data", "deftype")) &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_tsym, traw, tps0] = xarSplitTypeHdr(head(tail(f)));
        const [vtps, _evs] = xarPartitionTparams(tps0);
        const vs = tail(tail(f));
        const tlow = stringDowncase(traw);
        const stbl0 = (al_equal(hn, "deftype") ? xarPrescanDataVariants(tlow, vs, stbl, cases, modPfx) : stbl);
        const tshort = xarCppDeclPascal(traw, modPfx, stbl0, kw);
        const tname = ((modPfx === null) ? tshort : (xarCppFmtModPath(modPfx, kw) + "::" + tshort));
        const isMulti = (pairp(vs) && pairp(tail(vs)));
        const tarity = xarProperListLen(vtps);
        const undefSet = mapPut(xarCppDiffSets(mapKeys(scopeTys), definedTys, new Map()), tlow, true);
        const s0 = xarCppRecordDeclType(modPfx, tshort, stbl0);
        const s0b = (
          (tarity === 0n)
            ? xarCppPutPred(((modPfx === null) ? (tlow + "-p") : (modPfx + "/" + tlow + "-p")), modPfx, tshort, s0)
            : s0
        );
        const s1 = xarCppPrescanDataVariants(vs, modPfx, tlow, tname, vtps, isMulti, tarity, undefSet, kw, s0b);
        return xarCppPrescanExtrasLoop(rem, modPfx, kw, s1, cases, scopeTys, mapPut(definedTys, tlow, true));
      } else if ((al_equal(hn, "type") &&
        (flen >= 3n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_tsym, traw, tps] = xarSplitTypeHdr(head(tail(f)));
        const cname = xarCppDeclPascal(traw, modPfx, stbl, kw);
        const s0 = xarCppRecordDeclType(modPfx, cname, stbl);
        const s1 = (
          (tps === null)
            ? (() => {
              const menv = xarEnvWithMod(xarCppEnvEmpty(s0), modPfx, new Map(), new Map());
              const rhs = xarCppRenderType(head(tail(tail(f))), kw, menv, s0);
              const al0 = (s0.get("__cpp_aliases") ?? null);
              const al1 = ((al0 === null) ? new Map() : al0);
              const al2 = (
                (modPfx === null)
                  ? mapPut(al1, cname, rhs)
                  : mapPut(mapPut(al1, (modPfx + "::" + cname), rhs), (xarCppFmtModPath(modPfx, kw) + "::" + cname), rhs)
              );
              return mapPut(s0, "__cpp_aliases", al2);
            })()
            : s0
        );
        return xarCppPrescanExtrasLoop(rem, modPfx, kw, s1, cases, scopeTys, definedTys);
      } else if (((flen >= 3n) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xarFnHdrP(head(tail(f)))))) {
        const [_fsym, fraw, tps0] = xarSplitFnHdr(head(tail(f)));
        const [vtps, evs] = xarPartitionTparams(tps0);
        const params = head(tail(tail(f)));
        const rest = tail(tail(tail(f)));
        const evset = ((evs === null) ? null : xarTparamStrsToSet(evs, new Map()));
        const vtpset = ((vtps === null) ? null : xarTparamStrsToSet(vtps, new Map()));
        const ptys = (pairp(params) ? xarGoExtractParamTys(params, stbl, null) : null);
        const flow = stringDowncase(fraw);
        const fkey = ((modPfx === null) ? flow : (modPfx + "/" + flow));
        const s1 = ((ptys === null) ? stbl : xarCppPutIn(stbl, "__cpp_fn_ptys", fkey, [modPfx, vtpset, ptys]));
        const [hasRet, rawRet, _hc, _cs, _rq, _en, _dc, _body] = xarSplitDefunPartsEv(rest, evset);
        const isBool = (
          al_truthy(hasRet)
            ? (symbolp(rawRet) ? xarStrEq2(stringDowncase(al_str(rawRet)), "bool", "boolean") : null)
            : null
        );
        const isOpt = (
          al_truthy(hasRet)
            ? (
              pairp(rawRet) &&
              (symbolp(head(rawRet)) && al_equal(stringDowncase(al_str(head(rawRet))), "?"))
            )
            : null
        );
        const menv = (
          (modPfx === null)
            ? xarCppEnvEmpty(s1)
            : xarEnvWithMod(xarCppEnvEmpty(s1), modPfx, new Map(), new Map())
        );
        const isLst = (al_truthy(hasRet) ? xarCppAlienTyIsListP(rawRet, menv, s1) : null);
        const s2 = (al_truthy(isBool) ? xarCppPutIn(s1, "__cpp_fn_bool", fkey, true) : s1);
        const s3 = (al_truthy(isOpt) ? xarCppPutIn(s2, "__cpp_fn_opt", fkey, true) : s2);
        const s4 = (al_truthy(isLst) ? xarCppPutIn(s3, "__cpp_fn_list", fkey, true) : s3);
        const s5 = (
          (al_truthy(hasRet) && (!(vtps === null)) && (!(xarT15Where(head(tail(f))) === null)))
            ? xarCppPutIn(s4, "__cpp_fn_t15_ret", fkey, [vtps, rawRet])
            : s4
        );
        return xarCppPrescanExtrasLoop(rem, modPfx, kw, s5, cases, scopeTys, definedTys);
      } else {
        return xarCppPrescanExtrasLoop(rem, modPfx, kw, stbl, cases, scopeTys, definedTys);
      }
    }
  }
}

/** Entrypoint for C++20 extra prescan collecting scope types, aliases, accessors, predicates, and function signatures. */
export function xarCppPrescanExtras(forms: unknown, modPfx: unknown, kw: unknown, stbl: unknown, cases: unknown): unknown {
  const stys = xarCppPrescanScopeTypes(forms, new Map());
  return xarCppPrescanExtrasLoop(forms, modPfx, kw, stbl, cases, stys, new Map());
}

/**
 * Full C++20 rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, scope ordering, forward
 * decls, single-pass prelude, the checked exact-numeric preamble, includes, and UTF-8 hygiene.
 */
export function xarRenderCppProgramFull(forms0: unknown, annotate: unknown, cases: unknown, docs: unknown): unknown {
  const r = (() => {
    const [forms, info] = xarT11Prepare(forms0, "cpp");
    const stats = xarPrescanWithCases(forms, cases);
    const stblBase = al_at(stats, 7n);
    const kw = xarCppBuildMangle(forms, stblBase);
    const stbl00 = xarFixPascalCollisions(mapPut(stblBase, "__kw_cpp", kw));
    const stbl0 = xarT11Stbl(stbl00, info, "cpp");
    const stbl = xarCppPrescanExtras(forms, null, kw, stbl0, cases);
    const banner = xarCppRenderBanner(stats);
    const env0 = xarCppEnvSeedTopDefs(forms, xarCppEnvEmpty(stbl));
    const body = xarCppRenderScope(forms, env0, stbl, annotate, docs, "t:");
    const numpre = xarT11NumPrelude("cpp", stbl);
    const prelude0 = xarCppRenderPrelude((numpre + body));
    const prelude = (prelude0 + numpre);
    const incs = xarCppRenderIncludes(prelude, body);
    const full = (prelude + body);
    const out = xarCppFixUtf8(((al_len(body) === 0n) ? (banner + incs) : (banner + incs + full)));
    return [out, al_at(stats, 0n), al_at(stats, 1n), al_at(stats, 2n), xarCountLines(out)];
  })();
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), al_at(r, 4n)];
}

/** Render parsed Alien forms to C++20 without raw-source docblocks. */
export function xarRenderCppProgram(forms: unknown, annotate: unknown, cases: unknown): unknown {
  return xarRenderCppProgramFull(forms, annotate, cases, new Map());
}

/** Render an Alien file to C++20 using raw source text to preserve declaration casing and `///` docblocks. */
export function xarRenderCppProgramSrc(src: unknown, forms: unknown, annotate: unknown): unknown {
  return xarRenderCppProgramFull(forms, annotate, xarScanDeclCases(src), xarScanDocblocks(src));
}

