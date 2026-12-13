# [Alien pure view (python) | 33 fns, 0 structs | 0 effectful]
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
    if type(x) is int: return x
    if type(x) is float:
        if x != x or x == float("inf") or x == float("-inf"): raise ValueError("int of a non-finite float")
        return int(x)
    if type(x) is str:
        i, n = 0, len(x)
        while i < n and x[i] in " \t\n\r": i += 1
        j = i + 1 if i < n and x[i] in "+-" else i
        k = j
        while k < n and "0" <= x[k] <= "9": k += 1
        return int(x[i:k]) if k > j else 0
    raise TypeError("int: unsupported operand")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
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

# Declare foundational C++20 value types selected by the dependency set.
# local
def xar_cpp_prelude_base_types(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Define the dynamic value and hash implementation when AlVal is needed.
# local
def xar_cpp_prelude_dynamic_value(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
                "  operator AlSym() const { return AlSym{sv}; }\n"
                if (("AlSym" in used) or ("al_sym" in used))
                else ""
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
    )

# Emit pair/map types, truthiness, conversions and branching helpers.
# local
def xar_cpp_prelude_value_helpers(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Emit fixnum arithmetic and equality in operator dependency order.
# local
def xar_cpp_prelude_arithmetic(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Emit list operations, predicates and scalar conversions.
# local
def xar_cpp_prelude_list_and_scalar(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Emit sequence indexing, vector construction and vector operations.
# local
def xar_cpp_prelude_sequences(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
        "al_vec_push"(xar_t21_cpp_vec_push_def()),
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
    )

# Emit map operations after their key and value types are available.
# local
def xar_cpp_prelude_maps(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Emit call, contract, future and return helpers.
# local
def xar_cpp_prelude_control(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Emit text and byte helpers after the sequence and scalar primitives.
# local
def xar_cpp_prelude_text_and_bytes(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Emit parser, system, actor, parallel and math runtime helpers.
# local
def xar_cpp_prelude_runtime(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Emit variant access and predicates after dynamic values and boxes.
# local
def xar_cpp_prelude_variants(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Emit selected C++20 helpers in declaration dependency order.
def xar_cpp_prelude_code(used):
    return (xar_cpp_prelude_base_types(used) + xar_cpp_prelude_dynamic_value(used) + xar_cpp_prelude_value_helpers(used) + xar_cpp_prelude_arithmetic(used) + xar_cpp_prelude_list_and_scalar(used) + xar_cpp_prelude_sequences(used) + xar_cpp_prelude_maps(used) + xar_cpp_prelude_control(used) + xar_cpp_prelude_text_and_bytes(used) + xar_cpp_prelude_runtime(used) + xar_cpp_prelude_variants(used))

# Test whether byte `c` is a C++ identifier character (`[A-Za-z0-9_]`).
def xar_cpp_ident_byte_p(c):
    return (
        (al_bool((c >= 97)) and al_bool((c <= 122))) or
        (
            (al_bool((c >= 65)) and al_bool((c <= 90))) or
            ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 95)))
        )
    )

# Advance `i` past C++ identifier characters `[A-Za-z0-9_]` starting inside `s`.
def xar_cpp_scan_ident_end(s, i, n):
    if ((i < n) and al_truthy(xar_cpp_ident_byte_p(al_at(s, i)))):
        return xar_cpp_scan_ident_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Single linear scan over `body` jumping directly between `"al_"` tokens via `string-find` to detect all referenced `al_*` helpers in one pass.
def xar_cpp_scan_al_loop(body, pos, n, hset, acc):
    hit = string_find(body, "al_", pos)
    if (hit < 0):
        return acc
    else:
        prev_ok = (
            al_bool(al_num_eq(hit, 0)) or
            al_bool((not al_truthy(xar_cpp_ident_byte_p(al_at(body, al_wrap((hit - 1)))))))
        )
        end = xar_cpp_scan_ident_end(body, al_wrap((hit + 3)), n)
        next_ok = (
            (lambda c: (al_bool(al_num_eq(c, 40)) or al_bool(al_num_eq(c, 60))))(al_at(body, end))
            if (end < n)
            else None
        )
        acc2 = (
            (lambda tok: (map_put(acc, tok, True) if (tok in hset) else acc))(al_sub(body, hit, end))
            if (al_truthy(prev_ok) and al_truthy(next_ok))
            else acc
        )
        return xar_cpp_scan_al_loop(body, end, n, hset, acc2)

# Single linear scan over `body` jumping between `"Al"` prefixes to detect `AlVal`/`AlSym`/`AlPid`/`AlPair`/`AlMap`/`AlBox`.
def xar_cpp_scan_altypes_loop(body, pos, n, tset, acc):
    hit = string_find(body, "Al", pos)
    if (hit < 0):
        return acc
    else:
        prev_ok = (
            al_bool(al_num_eq(hit, 0)) or
            al_bool((not al_truthy(xar_cpp_ident_byte_p(al_at(body, al_wrap((hit - 1)))))))
        )
        end = xar_cpp_scan_ident_end(body, al_wrap((hit + 2)), n)
        acc2 = (
            (lambda tok: (map_put(acc, tok, True) if (tok in tset) else acc))(al_sub(body, hit, end))
            if al_truthy(prev_ok)
            else acc
        )
        return xar_cpp_scan_altypes_loop(body, end, n, tset, acc2)

# Emit typed IEEE floating-point helpers, using the float overload for the binary32 FMA.
# local
def xar_cpp_fpx_prelude(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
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
    )

# Compute transitive helper/type dependencies via single-pass linear scanning and emit the selective C++20 runtime prelude.
def xar_cpp_render_prelude(body):
    n = al_len(body)
    hset = xar_list_to_set(xar_cpp_helper_names())
    tset = xar_list_to_set(["AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox"])
    u0a = xar_cpp_scan_al_loop(body, 0, n, hset, {})
    u0b = (map_put(u0a, "sexp", True) if (string_find(body, "sexp(", 0) >= 0) else u0a)
    u0 = xar_cpp_scan_altypes_loop(body, 0, n, tset, u0b)
    u1 = (map_put(u0, "al_get_if", True) if ("al_is" in u0) else u0)
    u2 = (map_put(u1, "al_truthy", True) if (("al_and" in u1) or ("al_or" in u1)) else u1)
    u3 = (
        map_put(u2, "al_is_null", True)
        if (("al_truthy" in u2) or ("al_is_list" in u2) or ("al_list_empty" in u2))
        else u2
    )
    u3b = (map_put(u3, "al_is_pair", True) if ("al_is_list" in u3) else u3)
    u3c = (map_put(u3b, "al_is_int", True) if ("al_is_pid" in u3b) else u3b)
    u4 = (
        map_put(u3c, "al_str", True)
        if (("al_error" in u3c) or
            ("al_cat" in u3c) or
            ("al_string_join" in u3c) or
            ("al_bytes_concat" in u3c))
        else u3c
    )
    u4b = (
        map_put(u4, "al_at", True)
        if (("al_at_c" in u4) or ("al_nth" in u4) or ("al_vec_ref" in u4))
        else u4
    )
    u4c = (
        map_put(u4b, "al_int", True)
        if (("al_at" in u4b) or
            ("al_vec_get_or" in u4b) or
            ("al_vec_set" in u4b) or
            ("al_sub" in u4b) or
            ("al_abs" in u4b) or
            ("al_put" in u4b))
        else u4b
    )
    u4d = (map_put(u4c, "al_f64", True) if ("al_vec_set" in u4c) else u4c)
    u4e = (map_put(u4d, "al_equal", True) if ("al_member" in u4d) else u4d)
    u5 = (
        map_put(u4e, "AlPid", True)
        if (("al_self" in u4e) or ("al_make_pid" in u4e) or ("al_spawn" in u4e))
        else u4e
    )
    u6 = (map_put(u5, "AlPair", True) if ("al_cons" in u5) else u5)
    u7 = (map_put(u6, "AlMap", True) if (("al_put" in u6) or ("al_del" in u6)) else u6)
    needs_val = (
        al_bool(("AlVal" in u7)) or
        (
            al_bool(("AlPair" in u7)) or
            (
                al_bool(("AlMap" in u7)) or
                (
                    al_bool(("sexp" in u7)) or
                    (
                        al_bool(("al_list" in u7)) or
                        (
                            al_bool(("al_is_null" in u7)) or
                            (
                                al_bool(("al_and" in u7)) or
                                (
                                    al_bool(("al_or" in u7)) or
                                    (
                                        al_bool(("al_if" in u7)) or
                                        (
                                            al_bool(("al_div" in u7)) or
                                            (
                                                al_bool(("al_fx_div" in u7)) or
                                                (
                                                    al_bool(("al_mod" in u7)) or
                                                    (
                                                        al_bool(("al_shl" in u7)) or
                                                        (
                                                            al_bool(("al_shr" in u7)) or
                                                            (
                                                                al_bool(("al_fx_add" in u7)) or
                                                                (
                                                                    al_bool(("al_fx_sub" in u7)) or
                                                                    (
                                                                        al_bool(("al_fx_mul" in u7)) or
                                                                        (
                                                                            al_bool(("al_fx_neg" in u7)) or
                                                                            (
                                                                                al_bool(("al_neg" in u7)) or
                                                                                (
                                                                                    al_bool(("al_eq" in u7)) or
                                                                                    (
                                                                                        al_bool(("al_equal" in u7)) or
                                                                                        (
                                                                                            al_bool(("al_cons" in u7)) or
                                                                                            (
                                                                                                al_bool(("al_head" in u7)) or
                                                                                                (
                                                                                                    al_bool(("al_tail" in u7)) or
                                                                                                    (
                                                                                                        al_bool(("al_list_head_or" in u7)) or
                                                                                                        (
                                                                                                            al_bool(("al_at" in u7)) or
                                                                                                            (
                                                                                                                al_bool(("al_at_c" in u7)) or
                                                                                                                (
                                                                                                                    al_bool(("al_vec_get_or" in u7)) or
                                                                                                                    (
                                                                                                                        al_bool(("al_vec_from_list" in u7)) or
                                                                                                                        (
                                                                                                                            al_bool(("al_vec_make" in u7)) or
                                                                                                                            (
                                                                                                                                al_bool(("al_sub" in u7)) or
                                                                                                                                (
                                                                                                                                    al_bool(("al_int" in u7)) or
                                                                                                                                    (
                                                                                                                                        al_bool(("al_f64" in u7)) or
                                                                                                                                        (
                                                                                                                                            al_bool(("al_str" in u7)) or
                                                                                                                                            (
                                                                                                                                                al_bool(("al_get" in u7)) or
                                                                                                                                                (
                                                                                                                                                    al_bool(("al_map_get_or" in u7)) or
                                                                                                                                                    (
                                                                                                                                                        al_bool(("al_map_fold" in u7)) or
                                                                                                                                                        (
                                                                                                                                                            al_bool(("al_map_keys" in u7)) or
                                                                                                                                                            (
                                                                                                                                                                al_bool(("al_map_vals" in u7)) or
                                                                                                                                                                (
                                                                                                                                                                    al_bool(("al_apply" in u7)) or
                                                                                                                                                                    (
                                                                                                                                                                        al_bool(("al_error" in u7)) or
                                                                                                                                                                        (
                                                                                                                                                                            al_bool(("al_big_int" in u7)) or
                                                                                                                                                                            (
                                                                                                                                                                                al_bool(("al_catch_return" in u7)) or
                                                                                                                                                                                (
                                                                                                                                                                                    al_bool(("al_return_val" in u7)) or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_bool(("al_future" in u7)) or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_bool(("al_force" in u7)) or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_bool(("al_recv" in u7)) or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_bool(("al_recv_timeout" in u7)) or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_bool(("al_quasiquote" in u7)) or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_bool(("al_unquote" in u7)) or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_bool(("al_unquote_splice" in u7)) or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_bool(("al_values" in u7)) or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_bool(("al_reverse" in u7)) or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_bool(("al_format_sexp" in u7)) or
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_bool(("al_print" in u7)) or
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_bool(("al_print_err" in u7)) or
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_bool(("al_bytes_write_file" in u7)) or
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            al_bool(("al_try" in u7)) or
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                al_bool(("al_parse_lisp" in u7)) or
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    al_bool(("al_try_parse_lisp" in u7)) or
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        al_bool(("al_write_file" in u7)) or
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            al_bool(("al_write_stdout" in u7)) or
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                al_bool(("al_write_stderr" in u7)) or
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    al_bool(("al_sys_exec" in u7)) or
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        al_bool(("al_sys_stat" in u7)) or
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            al_bool(("al_sys_env" in u7)) or
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                al_bool(("al_sys_sleep_ms" in u7)) or
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    al_bool(("al_send" in u7)) or
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        al_bool(("al_monitor" in u7)) or
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            al_bool(("al_node_listen" in u7)) or
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                al_bool(("al_node_connect" in u7)) or
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    al_bool(("al_node_send" in u7)) or
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        al_bool(("al_pmap" in u7)) or
                                                                                                                                                                                                                                                                                                        (al_bool(("al_pfold" in u7)) or (al_bool(("al_jit_call" in u7)) or al_bool(("al_assoc" in u7))))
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
    )
    u8 = (map_put(u7, "AlVal", True) if al_truthy(needs_val) else u7)
    t21 = xar_t21_cpp_prelude(body)
    if (al_num_eq(al_len(map_keys(u8)), 0) and al_num_eq(al_len(t21), 0)):
        return ""
    else:
        return ("// Alien C++20 lightweight runtime declarations\n" + xar_cpp_prelude_code(u8) + xar_cpp_fpx_prelude(u8) + t21 + "\n")

# Check whether `needle` appears in the tiny `prelude` first before scanning `body`.
def xar_cpp_has_in_either(prelude, body, needle):
    return al_or(xar_str_contains_p(prelude, needle), lambda: xar_str_contains_p(body, needle))

# Emit minimal standard C++20 `#include` headers, probing the small prelude before scanning `body`.
def xar_cpp_render_includes(prelude, body):
    need_any = xar_str_contains_p(prelude, "std::any")
    need_bit = xar_str_contains_p(prelude, "std::bit_cast")
    need_cmath = al_or(
        xar_str_contains_p(prelude, "std::fma"),
        lambda: al_or(
            xar_str_contains_p(prelude, "std::isnan"),
            lambda: al_or(
                xar_str_contains_p(prelude, "std::sqrt"),
                lambda: al_or(
                    xar_str_contains_p(prelude, "std::floor"),
                    lambda: al_or(
                        xar_str_contains_p(prelude, "std::ceil"),
                        lambda: al_or(
                            xar_str_contains_p(prelude, "std::trunc"),
                            lambda: al_or(
                                xar_str_contains_p(prelude, "std::round"),
                                lambda: xar_str_contains_p(prelude, "std::fabs")
                            )
                        )
                    )
                )
            )
        )
    )
    need_cstddef = al_or(
        xar_cpp_has_in_either(prelude, body, "std::size_t"),
        lambda: xar_cpp_has_in_either(prelude, body, "std::nullptr_t")
    )
    need_limits = xar_cpp_has_in_either(prelude, body, "std::numeric_limits")
    need_stdexcept = al_or(
        xar_cpp_has_in_either(prelude, body, "std::runtime_error"),
        lambda: al_or(
            xar_str_contains_p(prelude, "std::out_of_range"),
            lambda: al_or(
                xar_str_contains_p(prelude, "std::overflow_error"),
                lambda: xar_str_contains_p(prelude, "std::domain_error")
            )
        )
    )
    need_sv = xar_str_contains_p(prelude, "std::string_view")
    need_tuple = al_or(
        xar_cpp_has_in_either(prelude, body, "std::tuple"),
        lambda: xar_str_contains_p(body, "std::make_tuple")
    )
    need_tt = al_or(
        xar_str_contains_p(prelude, "std::is_"),
        lambda: al_or(
            xar_str_contains_p(prelude, "std::decay_t"),
            lambda: al_or(
                xar_str_contains_p(prelude, "std::enable_if_t"),
                lambda: al_or(
                    xar_str_contains_p(prelude, "std::conditional_t"),
                    lambda: al_or(
                        xar_str_contains_p(body, "std::type_identity_t"),
                        lambda: xar_str_contains_p(body, "std::decay_t")
                    )
                )
            )
        )
    )
    need_concepts = al_or(
        xar_cpp_has_in_either(prelude, body, "std::convertible_to"),
        lambda: xar_cpp_has_in_either(prelude, body, "std::same_as")
    )
    return (("#include <any>\n" if al_truthy(need_any) else "") + ("#include <bit>\n" if al_truthy(need_bit) else "") + ("#include <cmath>\n" if al_truthy(need_cmath) else "") + ("#include <concepts>\n" if al_truthy(need_concepts) else "") + ("#include <cstddef>\n" if al_truthy(need_cstddef) else "") + "#include <cstdint>\n" + "#include <functional>\n" + ("#include <limits>\n" if al_truthy(need_limits) else "") + "#include <memory>\n" + "#include <optional>\n" + ("#include <stdexcept>\n" if al_truthy(need_stdexcept) else "") + "#include <string>\n" + ("#include <string_view>\n" if al_truthy(need_sv) else "") + ("#include <tuple>\n" if al_truthy(need_tuple) else "") + ("#include <type_traits>\n" if al_truthy(need_tt) else "") + "#include <unordered_map>\n" + "#include <utility>\n" + "#include <variant>\n" + "#include <vector>\n\n")

# Emit the C++20 view summary header comment and optional file-level effect summary.
def xar_cpp_render_banner(stats):
    df = al_at(stats, 0)
    st = al_at(stats, 1)
    ef = al_at(stats, 2)
    head_2 = ("// [Alien pure view (cpp) | " + str(df) + " fns, " + str(st) + " structs | " + str(ef) + " effectful]\n")
    eff = xar_format_effects(stats)
    eff_line = ("" if (eff is None) else ("// effects: " + eff + "\n"))
    return (head_2 + eff_line + "\n")

# Record a PascalCase declared type name in `stbl`'s scope-keyed `__cpp_decl_types_*` set for C-C3 template-param disambiguation.
def xar_cpp_record_decl_type(mod_pfx, pname, stbl):
    key = ("__cpp_decl_types_top" if (mod_pfx is None) else ("__cpp_decl_types_" + mod_pfx))
    cur = stbl.get(key)
    m = ({} if (cur is None) else cur)
    return map_put(stbl, key, map_put(m, pname, True))

# Extract field type expressions (or `nil` for untyped fields) from a struct/variant field list.
def xar_cpp_extract_field_tys(fields, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        _fs, has_ty, ty = xar_split_typed_item(head(fields))
        return xar_cpp_extract_field_tys(tail(fields), cons((ty if al_truthy(has_ty) else None), acc))

# Register `<struct>-<field>` accessor mappings (and boxed field flags for `->` access) in `stbl`.
def xar_cpp_prescan_struct_accs(mod_pfx, slow, fields, box_set, kw, stbl):
    if (not pairp(fields)):
        return stbl
    else:
        fsym, has_ty, ty = xar_split_typed_item(head(fields))
        fraw = str(fsym)
        flow = string_downcase(fraw)
        akey = ((slow + "-" + flow) if (mod_pfx is None) else (mod_pfx + "/" + slow + "-" + flow))
        cfld = xar_cpp_sanitize_ident(fraw, kw)
        s1 = xar_cpp_put_in(stbl, "__cpp_accs", akey, cfld)
        is_bx = (
            (
                al_or(
                    (
                        (lambda _b, nm: al_bool((nm in box_set)))(*(xar_strip_bang(string_downcase(str(ty)))))
                        if symbolp(ty)
                        else None
                    ),
                    lambda: (
                        (
                            (lambda _b, hn: al_bool((hn in box_set)))(*(xar_strip_bang(string_downcase(str(head(ty))))))
                            if symbolp(head(ty))
                            else None
                        )
                        if pairp(ty)
                        else None
                    )
                )
                if (not (box_set is None))
                else None
            )
            if al_truthy(has_ty)
            else None
        )
        s2 = (xar_cpp_put_in(s1, "__cpp_acc_boxed", akey, True) if al_truthy(is_bx) else s1)
        return xar_cpp_prescan_struct_accs(mod_pfx, slow, tail(fields), box_set, kw, s2)

# Set `key` to `val` in the nested prescan table `stbl[tbl]`, creating that table on first use.
# local
def xar_cpp_put_in(stbl, tbl, key, val):
    m0 = stbl.get(tbl)
    return map_put(stbl, tbl, map_put(({} if (m0 is None) else m0), key, val))

# Register a qualified predicate entry `(cons mod-pfx pshort)` under `pkey` in `stbl["__cpp_preds"]`.
def xar_cpp_put_pred(pkey, mod_pfx, pshort, stbl):
    return xar_cpp_put_in(stbl, "__cpp_preds", pkey, cons(mod_pfx, pshort))

# Collect lowercased names of all `struct`/`defstruct`/`data`/`deftype` declared in a scope for boxed-accessor prescan.
def xar_cpp_prescan_scope_types(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (al_truthy(xar_str_eq2(str(head(f)), "struct", "defstruct")) or
                al_truthy(xar_str_eq2(str(head(f)), "data", "deftype"))) and
            (xar_proper_list_len(f) >= 2) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            _ts, traw, _tps = xar_split_type_hdr(head(tail(f)))
            return xar_cpp_prescan_scope_types(tail(forms), map_put(acc, string_downcase(traw), True))
        else:
            return xar_cpp_prescan_scope_types(tail(forms), acc)

# Record C++20 generic/single/renamed ADT variant metadata, owner types, field types, qualified predicates, and declared type names in `stbl`.
def xar_cpp_prescan_data_variants(vs, mod_pfx, tlow, tname, tps, is_multi, tarity, box_set, kw, stbl):
    if (not pairp(vs)):
        return stbl
    else:
        v = head(vs)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vlow = string_downcase(vraw)
        vkey = (vlow if (mod_pfx is None) else (mod_pfx + "/" + vlow))
        vshort0 = xar_cpp_decl_pascal(vraw, mod_pfx, stbl, kw)
        same = (al_equal(tlow, vlow) or al_equal(xar_cpp_short_type_name(tname), vshort0))
        vshort = ((vshort0 + "Variant") if (al_truthy(same) and al_truthy(is_multi)) else vshort0)
        s0 = xar_cpp_record_decl_type(mod_pfx, vshort, xar_cpp_record_decl_type(mod_pfx, vshort0, map_put(stbl, ("__cpp_vowner___adt_" + vkey), tname)))
        s1 = (map_put(s0, ("__cpp_single___adt_" + vkey), True) if (al_truthy(same) and (not al_truthy(is_multi))) else ((
            lambda ren:
                map_put(s0, ("__cpp_vrename___adt_" + vkey), ren)
        )((vshort if (mod_pfx is None) else (xar_cpp_fmt_mod_path(mod_pfx, kw) + "::" + vshort))) if (al_truthy(same) and al_truthy(is_multi)) else s0))
        s2 = (
            map_put(map_put(s1, ("__cpp_vgeneric___adt_" + vkey), tname), ("__cpp_vtarity___adt_" + vkey), tarity)
            if (tarity > 0)
            else s1
        )
        ftys = (xar_cpp_extract_field_tys(tail(v), None) if pairp(v) else None)
        s2b = (
            map_put(s2, ("__cpp_vinfo___adt_" + vkey), cons(tps, ftys))
            if (pairp(v) and (not (ftys is None)))
            else s2
        )
        s3 = (xar_cpp_prescan_struct_accs(mod_pfx, vlow, tail(v), box_set, kw, s2b) if pairp(v) else s2b)
        pkey = ((vlow + "-p") if (mod_pfx is None) else (mod_pfx + "/" + vlow + "-p"))
        s4 = xar_cpp_put_pred(pkey, mod_pfx, vshort, s3)
        return xar_cpp_prescan_data_variants(tail(vs), mod_pfx, tlow, tname, tps, is_multi, tarity, box_set, kw, s4)

# Prescan C++20 structs, ADTs, type aliases, field accessors, qualified predicates, `-> bool` functions, and param types into `stbl`.
def xar_cpp_prescan_extras_loop(forms, mod_pfx, kw, stbl, cases, scope_tys, defined_tys):
    if (forms is None):
        return stbl
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, stbl, cases, scope_tys, defined_tys)
        else:
            hn = str(head(f))
            flen = xar_proper_list_len(f)
            if (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                mpfx = string_downcase(str(head(tail(f))))
                mtys = xar_cpp_prescan_scope_types(tail(tail(f)), {})
                s1 = xar_cpp_prescan_extras_loop(tail(tail(f)), mpfx, kw, stbl, cases, mtys, {})
                return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, s1, cases, scope_tys, defined_tys)
            elif (al_truthy(xar_str_eq2(hn, "struct", "defstruct")) and
                (flen >= 2) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _ssym, sraw, _tps = xar_split_type_hdr(head(tail(f)))
                slow = string_downcase(sraw)
                menv = xar_env_with_mod(xar_cpp_env_empty(stbl), mod_pfx, {}, {})
                sshort = xar_cpp_decl_pascal(sraw, mod_pfx, stbl, kw)
                fields = xar_struct_fields_ctx(f, stbl, {}, xar_env_to_mod_ctx(menv))
                undef_set = map_put(xar_cpp_diff_sets(map_keys(scope_tys), defined_tys, {}), slow, True)
                s0 = xar_cpp_record_decl_type(mod_pfx, sshort, stbl)
                s1 = xar_cpp_prescan_struct_accs(mod_pfx, slow, fields, undef_set, kw, s0)
                pkey = ((slow + "-p") if (mod_pfx is None) else (mod_pfx + "/" + slow + "-p"))
                s2 = xar_cpp_put_pred(pkey, mod_pfx, sshort, s1)
                return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, s2, cases, scope_tys, map_put(defined_tys, slow, True))
            elif (al_truthy(xar_str_eq2(hn, "data", "deftype")) and
                (flen >= 2) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _tsym, traw, tps0 = xar_split_type_hdr(head(tail(f)))
                vtps, _evs = xar_partition_tparams(tps0)
                vs = tail(tail(f))
                tlow = string_downcase(traw)
                stbl0 = (xar_prescan_data_variants(tlow, vs, stbl, cases, mod_pfx) if al_equal(hn, "deftype") else stbl)
                tshort = xar_cpp_decl_pascal(traw, mod_pfx, stbl0, kw)
                tname = (tshort if (mod_pfx is None) else (xar_cpp_fmt_mod_path(mod_pfx, kw) + "::" + tshort))
                is_multi = (pairp(vs) and pairp(tail(vs)))
                tarity = xar_proper_list_len(vtps)
                undef_set = map_put(xar_cpp_diff_sets(map_keys(scope_tys), defined_tys, {}), tlow, True)
                s0 = xar_cpp_record_decl_type(mod_pfx, tshort, stbl0)
                s0b = (
                    xar_cpp_put_pred(((tlow + "-p") if (mod_pfx is None) else (mod_pfx + "/" + tlow + "-p")), mod_pfx, tshort, s0)
                    if al_num_eq(tarity, 0)
                    else s0
                )
                s1 = xar_cpp_prescan_data_variants(vs, mod_pfx, tlow, tname, vtps, is_multi, tarity, undef_set, kw, s0b)
                return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, s1, cases, scope_tys, map_put(defined_tys, tlow, True))
            elif (al_equal(hn, "type") and
                (flen >= 3) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _tsym, traw, tps = xar_split_type_hdr(head(tail(f)))
                cname = xar_cpp_decl_pascal(traw, mod_pfx, stbl, kw)
                s0 = xar_cpp_record_decl_type(mod_pfx, cname, stbl)
                s1 = (
                    (
                        lambda menv:
                            (
                                lambda rhs:
                                    (
                                        lambda al0:
                                            (
                                                lambda al1:
                                                    (
                                                        lambda al2:
                                                            map_put(s0, "__cpp_aliases", al2)
                                                    )((
                                                            map_put(al1, cname, rhs)
                                                            if (mod_pfx is None)
                                                            else map_put(map_put(al1, (mod_pfx + "::" + cname), rhs), (xar_cpp_fmt_mod_path(mod_pfx, kw) + "::" + cname), rhs)
                                                        ))
                                            )(({} if (al0 is None) else al0))
                                    )(s0.get("__cpp_aliases"))
                            )(xar_cpp_render_type(head(tail(tail(f))), kw, menv, s0))
                    )(xar_env_with_mod(xar_cpp_env_empty(s0), mod_pfx, {}, {}))
                    if (tps is None)
                    else s0
                )
                return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, s1, cases, scope_tys, defined_tys)
            elif ((flen >= 3) and
                (al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                al_truthy(xar_fn_hdr_p(head(tail(f))))):
                _fsym, fraw, tps0 = xar_split_fn_hdr(head(tail(f)))
                vtps, evs = xar_partition_tparams(tps0)
                params = head(tail(tail(f)))
                rest = tail(tail(tail(f)))
                evset = (None if (evs is None) else xar_tparam_strs_to_set(evs, {}))
                vtpset = (None if (vtps is None) else xar_tparam_strs_to_set(vtps, {}))
                ptys = (xar_go_extract_param_tys(params, stbl, None) if pairp(params) else None)
                flow = string_downcase(fraw)
                fkey = (flow if (mod_pfx is None) else (mod_pfx + "/" + flow))
                s1 = (
                    stbl
                    if (ptys is None)
                    else xar_cpp_put_in(stbl, "__cpp_fn_ptys", fkey, [mod_pfx, vtpset, ptys])
                )
                has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _body = xar_split_defun_parts_ev(rest, evset)
                is_bool = (
                    (xar_str_eq2(string_downcase(str(raw_ret)), "bool", "boolean") if symbolp(raw_ret) else None)
                    if al_truthy(has_ret)
                    else None
                )
                is_opt = (
                    (
                        pairp(raw_ret) and
                        (symbolp(head(raw_ret)) and al_equal(string_downcase(str(head(raw_ret))), "?"))
                    )
                    if al_truthy(has_ret)
                    else None
                )
                menv = (
                    xar_cpp_env_empty(s1)
                    if (mod_pfx is None)
                    else xar_env_with_mod(xar_cpp_env_empty(s1), mod_pfx, {}, {})
                )
                is_lst = (xar_cpp_alien_ty_is_list_p(raw_ret, menv, s1) if al_truthy(has_ret) else None)
                s2 = (xar_cpp_put_in(s1, "__cpp_fn_bool", fkey, True) if al_truthy(is_bool) else s1)
                s3 = (xar_cpp_put_in(s2, "__cpp_fn_opt", fkey, True) if al_truthy(is_opt) else s2)
                s4 = (xar_cpp_put_in(s3, "__cpp_fn_list", fkey, True) if al_truthy(is_lst) else s3)
                s5 = (
                    xar_cpp_put_in(s4, "__cpp_fn_t15_ret", fkey, [vtps, raw_ret])
                    if (al_truthy(has_ret) and (not (vtps is None)) and (not (xar_t15_where(head(tail(f))) is None)))
                    else s4
                )
                return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, s5, cases, scope_tys, defined_tys)
            else:
                return xar_cpp_prescan_extras_loop(rem, mod_pfx, kw, stbl, cases, scope_tys, defined_tys)

# Entrypoint for C++20 extra prescan collecting scope types, aliases, accessors, predicates, and function signatures.
def xar_cpp_prescan_extras(forms, mod_pfx, kw, stbl, cases):
    stys = xar_cpp_prescan_scope_types(forms, {})
    return xar_cpp_prescan_extras_loop(forms, mod_pfx, kw, stbl, cases, stys, {})

# Full C++20 rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, scope ordering, forward
# decls, single-pass prelude, the checked exact-numeric preamble, includes, and UTF-8 hygiene.
def xar_render_cpp_program_full(forms0, annotate, cases, docs):
    r = (
        lambda forms, info:
            (
                lambda stats:
                    (
                        lambda stbl_base:
                            (
                                lambda kw:
                                    (
                                        lambda stbl00:
                                            (
                                                lambda stbl0:
                                                    (
                                                        lambda stbl:
                                                            (
                                                                lambda banner:
                                                                    (
                                                                        lambda env0:
                                                                            (
                                                                                lambda body:
                                                                                    (
                                                                                        lambda numpre:
                                                                                            (
                                                                                                lambda prelude0:
                                                                                                    (
                                                                                                        lambda prelude:
                                                                                                            (
                                                                                                                lambda incs:
                                                                                                                    (
                                                                                                                        lambda full:
                                                                                                                            (
                                                                                                                                lambda out:
                                                                                                                                    [out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
                                                                                                                            )(xar_cpp_fix_utf8(((banner + incs) if al_num_eq(al_len(body), 0) else (banner + incs + full))))
                                                                                                                    )((prelude + body))
                                                                                                            )(xar_cpp_render_includes(prelude, body))
                                                                                                    )((prelude0 + numpre))
                                                                                            )(xar_cpp_render_prelude((numpre + body)))
                                                                                    )(xar_t11_num_prelude("cpp", stbl))
                                                                            )(xar_cpp_render_scope(forms, env0, stbl, annotate, docs, "t:"))
                                                                    )(xar_cpp_env_seed_top_defs(forms, xar_cpp_env_empty(stbl)))
                                                            )(xar_cpp_render_banner(stats))
                                                    )(xar_cpp_prescan_extras(forms, None, kw, stbl0, cases))
                                            )(xar_t11_stbl(stbl00, info, "cpp"))
                                    )(xar_fix_pascal_collisions(map_put(stbl_base, "__kw_cpp", kw)))
                            )(xar_cpp_build_mangle(forms, stbl_base))
                    )(al_at(stats, 7))
            )(xar_prescan_with_cases(forms, cases))
    )(*(xar_t11_prepare(forms0, "cpp")))
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))

# Render parsed Alien forms to C++20 without raw-source docblocks.
def xar_render_cpp_program(forms, annotate, cases):
    return xar_render_cpp_program_full(forms, annotate, cases, {})

# Render an Alien file to C++20 using raw source text to preserve declaration casing and `///` docblocks.
def xar_render_cpp_program_src(src, forms, annotate):
    return xar_render_cpp_program_full(forms, annotate, xar_scan_decl_cases(src), xar_scan_docblocks(src))

