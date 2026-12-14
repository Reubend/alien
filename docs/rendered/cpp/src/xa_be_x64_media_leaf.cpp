// [Alien pure view (cpp) | 90 fns, 0 structs | 0 effectful]

#include <any>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

// Alien C++20 lightweight runtime declarations
struct AlVal {
  enum class Kind : uint8_t { Nil, Bool, Int, F64, Str, Sym, Other } kind = Kind::Nil;
  int64_t iv = 0;
  double fv = 0.0;
  std::string sv{};
  std::any ov{};
  AlVal() = default;
  AlVal(std::nullptr_t) : kind(Kind::Nil) {}
  AlVal(bool b) : kind(b ? Kind::Bool : Kind::Nil), iv(b ? 1 : 0) {}
  template <typename T, std::enable_if_t<std::is_integral_v<std::decay_t<T>> && !std::is_same_v<std::decay_t<T>, bool>, int> = 0>
  AlVal(T x) : kind(Kind::Int), iv(static_cast<int64_t>(x)) {}
  template <typename T, std::enable_if_t<std::is_floating_point_v<std::decay_t<T>>, int> = 0>
  AlVal(T x) : kind(Kind::F64), fv(static_cast<double>(x)) {}
  AlVal(std::string s) : kind(Kind::Str), sv(std::move(s)) {}
  AlVal(const char* s) : kind(s ? Kind::Str : Kind::Nil), sv(s ? s : "") {}
  AlVal(const AlVal&) = default;
  AlVal(AlVal&&) = default;
  AlVal& operator=(const AlVal&) = default;
  AlVal& operator=(AlVal&&) = default;
  template <typename T, std::enable_if_t<
    !std::is_same_v<std::decay_t<T>, AlVal> &&
    !std::is_same_v<std::decay_t<T>, std::nullptr_t> &&
    !std::is_same_v<std::decay_t<T>, bool> &&
    !std::is_integral_v<std::decay_t<T>> &&
    !std::is_floating_point_v<std::decay_t<T>> &&
    !std::is_same_v<std::decay_t<T>, std::string> &&
    !std::is_same_v<std::decay_t<T>, const char*> &&
    !std::is_same_v<std::decay_t<T>, char*>, int> = 0>
  AlVal(T&& x) : kind(Kind::Other) {
    if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) {
      kind = Kind::Sym; sv = x.name;
    } else if constexpr (requires { x.has_value(); *x; }) {
      if (x.has_value()) *this = AlVal(*x);
      else kind = Kind::Nil;
    } else if constexpr (std::is_copy_constructible_v<std::decay_t<T>>) { ov = std::forward<T>(x); }
    else { (void)x; }
  }
  bool is_null() const { return kind == Kind::Nil; }
  bool is_int() const { return kind == Kind::Int; }
  bool is_f64() const { return kind == Kind::F64; }
  bool is_str() const { return kind == Kind::Str; }
  bool is_sym() const { return kind == Kind::Sym; }
  explicit operator bool() const { return !is_null(); }
  operator int64_t() const { return kind == Kind::Int ? iv : (kind == Kind::F64 ? static_cast<int64_t>(fv) : 0); }
  explicit operator double() const { return kind == Kind::F64 ? fv : (kind == Kind::Int ? static_cast<double>(iv) : 0.0); }
  operator std::string() const { return sv; }
  template <typename T> operator std::vector<T>() const { if (const auto* p = std::any_cast<std::vector<T>>(&ov)) return *p; return {}; }
  template <typename K, typename V> operator std::unordered_map<K, V>() const { if (const auto* p = std::any_cast<std::unordered_map<K, V>>(&ov)) return *p; return {}; }
  template <typename A, typename B> operator std::pair<A, B>() const { if (const auto* p = std::any_cast<std::pair<A, B>>(&ov)) return *p; return {}; }
  template <typename... Ts> operator std::tuple<Ts...>() const { if (const auto* p = std::any_cast<std::tuple<Ts...>>(&ov)) return *p; return {}; }
  template <typename T> const T* try_as() const { return std::any_cast<T>(&ov); }
  template <typename... Args> AlVal operator()(Args&&...) const { return {}; }
  AlVal operator-() const {
    if (kind == Kind::Int) return AlVal(static_cast<int64_t>(0ULL - static_cast<uint64_t>(iv)));
    if (kind == Kind::F64) return AlVal(-fv);
    return {};
  }
  AlVal operator~() const { return kind == Kind::Int ? AlVal(~iv) : AlVal{}; }
  bool operator!() const { return is_null(); }
  template <typename T> static constexpr bool is_mix_v = std::is_arithmetic_v<std::decay_t<T>> || std::is_same_v<std::decay_t<T>, std::nullptr_t> || std::is_same_v<std::decay_t<T>, std::string> || std::is_same_v<std::decay_t<T>, const char*>;
  template <typename A, typename B> static constexpr bool is_mixed_pair_v = (std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>) || (is_mix_v<A> && std::is_same_v<std::decay_t<B>, AlVal>);
  friend AlVal operator+(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) + static_cast<uint64_t>(b.iv)));
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv + b.fv);
    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error("Alien arithmetic: cannot mix int and f64 (Alien raises a type error)");
    return {};
  }
  friend AlVal operator-(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) - static_cast<uint64_t>(b.iv)));
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv - b.fv);
    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error("Alien arithmetic: cannot mix int and f64 (Alien raises a type error)");
    return {};
  }
  friend AlVal operator*(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) * static_cast<uint64_t>(b.iv)));
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv * b.fv);
    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error("Alien arithmetic: cannot mix int and f64 (Alien raises a type error)");
    return {};
  }
  friend AlVal operator/(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv / b.fv);
    return {};
  }
  friend AlVal operator%(const AlVal&, const AlVal&) { return {}; }
  friend AlVal operator<<(const AlVal&, const AlVal&) { return {}; }
  friend AlVal operator>>(const AlVal&, const AlVal&) { return {}; }
  friend AlVal operator&(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv & b.iv) : AlVal{}; }
  friend AlVal operator|(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv | b.iv) : AlVal{}; }
  friend AlVal operator^(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv ^ b.iv) : AlVal{}; }
  friend bool operator==(const AlVal& a, const AlVal& b) {
    if (a.kind != b.kind) return false;
    switch (a.kind) {
      case Kind::Nil: return true;
      case Kind::Bool:
      case Kind::Int: return a.iv == b.iv;
      case Kind::F64: return a.fv == b.fv;
      case Kind::Str:
      case Kind::Sym: return a.sv == b.sv;
      default: return false;
    }
  }
  friend bool operator<(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv < b.iv;
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv < b.fv;
    return false;
  }
  friend bool operator<=(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv <= b.iv;
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv <= b.fv;
    return false;
  }
  friend bool operator>(const AlVal& a, const AlVal& b) { return b < a; }
  friend bool operator>=(const AlVal& a, const AlVal& b) { return b <= a; }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator+(const A& a, const B& b) { return AlVal(a) + AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator-(const A& a, const B& b) { return AlVal(a) - AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator*(const A& a, const B& b) { return AlVal(a) * AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator/(const A& a, const B& b) { return AlVal(a) / AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator%(const A& a, const B& b) { return AlVal(a) % AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator&(const A& a, const B& b) { return AlVal(a) & AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator|(const A& a, const B& b) { return AlVal(a) | AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator^(const A& a, const B& b) { return AlVal(a) ^ AlVal(b); }
  template <typename A, typename B, std::enable_if_t<std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>, int> = 0> friend bool operator==(const A& a, const B& b) { return a == AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<(const A& a, const B& b) { return AlVal(a) < AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<=(const A& a, const B& b) { return AlVal(a) <= AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>(const A& a, const B& b) { return AlVal(b) < AlVal(a); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>=(const A& a, const B& b) { return AlVal(b) <= AlVal(a); }
};
template <> struct std::hash<AlVal> {
  std::size_t operator()(const AlVal& v) const noexcept {
    return std::hash<int64_t>{}(v.iv) ^ std::hash<std::string>{}(v.sv);
  }
};

struct AlPair {
  AlVal head;
  AlVal tail;
  template <typename A, typename B>
  operator std::pair<A, B>() const { return {static_cast<A>(head), static_cast<B>(tail)}; }
};

template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }
template <typename T> using al_list_decay_t = std::conditional_t<std::is_same_v<std::decay_t<T>, const char*>, std::string, std::decay_t<T>>;
template <typename... Args> struct al_list_elem { using type = void; };
template <typename T, typename... Rest> struct al_list_elem<T, Rest...> { using type = std::conditional_t<(std::is_same_v<al_list_decay_t<T>, al_list_decay_t<Rest>> && ...), al_list_decay_t<T>, void>; };
template <typename... Args> inline auto al_list(Args&&... xs) {  // same-typed elements build a real vector
  using E = typename al_list_elem<Args...>::type;
  if constexpr (std::is_void_v<E>) { ((void)xs, ...); return AlVal{}; }
  else return std::vector<E>{E(std::forward<Args>(xs))...};
}
template <typename T> inline bool al_is_null(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return true; }
  else if constexpr (std::is_same_v<D, bool>) return !x;
  else if constexpr (requires { x.is_null(); }) return x.is_null();
  else if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_is_null(*x);
  else if constexpr (requires { x.has_value(); }) return !x.has_value();
  else if constexpr (std::is_pointer_v<std::remove_cv_t<std::remove_reference_t<T>>>) return x == nullptr;
  else { (void)x; return false; }
}
template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }
template <typename F1, typename F2> inline auto al_if(bool c, F1&& a, F2&& b) {
  using R1 = std::decay_t<std::invoke_result_t<F1>>;
  using R2 = std::decay_t<std::invoke_result_t<F2>>;
  if constexpr (std::is_same_v<R1, R2>) {
    return c ? a() : b();
  } else if constexpr ((std::is_same_v<R1, std::string> && !std::is_same_v<R2, std::nullptr_t> && std::is_convertible_v<R2, std::string_view>) ||
                       (std::is_same_v<R2, std::string> && !std::is_same_v<R1, std::nullptr_t> && std::is_convertible_v<R1, std::string_view>)) {
    return c ? std::string(a()) : std::string(b());
  } else if constexpr (std::is_integral_v<R1> && !std::is_same_v<R1, bool> &&
                       std::is_integral_v<R2> && !std::is_same_v<R2, bool>) {
    return c ? static_cast<int64_t>(a()) : static_cast<int64_t>(b());
  } else {
    return c ? AlVal(a()) : AlVal(b());
  }
}
template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("modulo by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};
    const int64_t m = x % y;
    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline bool al_equal(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }
  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {
    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }
    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }
    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }
    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }
    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }
    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }
    else { (void)a; (void)b; return false; }
  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;
  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {
    return static_cast<double>(a) == static_cast<double>(b);
  } else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) {
    return std::string_view(a) == std::string_view(b);
  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);
  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;
  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);
  else { (void)a; (void)b; return false; }
}
template <typename H, typename T> inline auto al_cons(H&& h, const T& t) {
  using DT = std::decay_t<T>;
  if constexpr (requires { t.begin(); t.end(); t.size(); typename DT::value_type; requires !std::is_same_v<DT, std::string>; }) {
    using E = typename DT::value_type;
    if constexpr (std::is_constructible_v<E, H>) {
      DT r; r.reserve(t.size() + 1); r.push_back(E(std::forward<H>(h))); r.insert(r.end(), t.begin(), t.end()); return r;
    } else if constexpr (requires { h.has_value(); *h; requires std::is_constructible_v<E, decltype(*h)>; }) {
      DT r; r.reserve(t.size() + 1); r.push_back(h.has_value() ? E(*h) : E{}); r.insert(r.end(), t.begin(), t.end()); return r;
    } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }
  } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }
}
template <typename C> inline auto al_head(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.first; xs.second; }) return xs.first;
  else if constexpr (requires { xs.head; }) return xs.head;
  else if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<D, std::string>) return xs.empty() ? typename D::value_type{} : static_cast<typename D::value_type>(xs.front());
  else { (void)xs; return AlVal{}; }
}
template <typename C> inline auto al_tail(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.first; xs.second; }) return xs.second;
  else if constexpr (requires { xs.tail; }) return xs.tail;
  else if constexpr (requires { xs.begin(); xs.end(); xs.empty(); } && !std::is_same_v<D, std::string>) {
    if (xs.empty()) return D{};
    auto it = xs.begin(); ++it;
    return D(it, xs.end());
  } else { (void)xs; return AlVal{}; }
}
template <typename T> inline std::string al_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string>) return x;
  else if constexpr (std::is_array_v<std::remove_reference_t<T>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<T>>>, char>) return std::string(x);
  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return x ? std::string(x) : std::string{};
  else if constexpr (std::is_same_v<D, std::string_view>) return std::string(x);
  else if constexpr (std::is_same_v<D, bool>) return x ? "t" : "nil";
  else if constexpr (std::is_integral_v<D>) return std::to_string(static_cast<int64_t>(x));
  else if constexpr (std::is_floating_point_v<D>) return std::to_string(static_cast<double>(x));
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) return x.name;
  else if constexpr (std::is_same_v<D, AlVal>) return x.is_int() ? std::to_string(x.iv) : (x.is_f64() ? std::to_string(x.fv) : (x.kind == AlVal::Kind::Bool ? std::string("t") : (x.is_null() ? std::string("nil") : x.sv)));
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_str(*x) : std::string("nil");
  else { (void)x; return {}; }
}
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] AlVal xa_r4x_eq_bytes_avx_val_ir();
[[nodiscard]] AlVal xa_r5v_norm_b0(auto acc, auto _base_r);
[[nodiscard]] AlVal xa_r5v_dec_blk_param(auto acc, auto pfx, auto fused_p);

/// Pack a list of byte integers into a raw byte string.
// local
[[nodiscard]] AlVal xa_r4x_bytes(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_r4x_bytes(al_tail(bs), al_cons(al_bytes_byte(al_head(bs)), acc));
  }
}

/// Emit raw x86-64 machine-code bytes onto an `xa-asm` accumulator.
// local
[[nodiscard]] AlVal xa_r4x_raw(auto acc, auto bs) {
  return xa_asm(acc, ascii(xa_r4x_bytes(bs, nullptr)));
}

/// Store a list of 32-bit words to `[rsp + off]` using scratch GPR `tmp`.
// local
[[nodiscard]] AlVal xa_r4x_st32s(auto acc, auto tmp, auto off, auto ws) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_r4x_st32s(
      xa_asm(acc, mov_ri(tmp, al_head(ws)), mov_mr32(int64_t{4}, off, tmp)),
      tmp,
      (off + int64_t{4}),
      al_tail(ws)
    );
  }
}

/// Materialize a 128-bit constant on `[rsp + off]` and load into `xmm` (legacy SSE movdqu).
// local
[[nodiscard]] AlVal xa_r4x_ld128(auto acc, auto xmm, auto tmp, auto off, auto ws) {
  return xa_asm(xa_r4x_st32s(acc, tmp, off, ws), movdqu_xm(xmm, int64_t{4}, off));
}

/// Compute optional REX prefix (0 if unneeded) for (reg, rm).
// local
[[nodiscard]] AlVal xa_r4x_rex(auto reg, auto rm) {
  const auto r = ((reg >= int64_t{8}) ? int64_t{4} : int64_t{0});
  const auto b = ((rm >= int64_t{8}) ? int64_t{1} : int64_t{0});
  if ((r == int64_t{0}) && (b == int64_t{0})) {
    return int64_t{0};
  } else {
    return (int64_t{64} + r + b);
  }
}

/// Compute reg-reg ModRM byte.
// local
[[nodiscard]] AlVal xa_r4x_mrm(auto reg, auto rm) {
  return (int64_t{192} + (al_mod(reg, int64_t{8}) * int64_t{8}) + al_mod(rm, int64_t{8}));
}

/// Emit legacy `66 [REX] 0F opc dst, src`.
// local
[[nodiscard]] AlVal xa_r4x_sse2(auto acc, auto opc, auto dst, auto src) {
  const auto rex = xa_r4x_rex(dst, src);
  const auto m = xa_r4x_mrm(dst, src);
  return xa_r4x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, opc, m); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, opc, m); })
  );
}

/// Emit legacy `66 [REX] 0F 38 opc dst, src` (e.g. pshufb = 0).
// local
[[nodiscard]] AlVal xa_r4x_sse38(auto acc, auto opc, auto dst, auto src) {
  const auto rex = xa_r4x_rex(dst, src);
  const auto m = xa_r4x_mrm(dst, src);
  return xa_r4x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, int64_t{56}, opc, m); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, int64_t{56}, opc, m); })
  );
}

/// Emit legacy `66 [REX.B] 0F opc /ext dst, imm8`.
// local
[[nodiscard]] AlVal xa_r4x_sse_imm(auto acc, auto opc, auto ext, auto dst, auto imm) {
  const auto rex = xa_r4x_rex(int64_t{0}, dst);
  const auto m = xa_r4x_mrm(ext, dst);
  return xa_r4x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, opc, m, imm); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, opc, m, imm); })
  );
}

/// Emit 3-byte VEX reg-reg instruction (`pp=66` by default; `imm < 0` omits imm8).
// local
[[nodiscard]] AlVal xa_r4x_vex(auto acc, auto mmmmm, auto w, auto l, auto vvvv, auto opc, auto reg, auto rm, auto imm) {
  const auto r_inv = ((reg >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((rm >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + mmmmm);
  const auto b2 = ((w * int64_t{128}) + ((int64_t{15} - vvvv) * int64_t{8}) + (l * int64_t{4}) + int64_t{1});
  const auto m = xa_r4x_mrm(reg, rm);
  return xa_r4x_raw(
    acc,
    al_if((imm < int64_t{0}), [&]() { return al_list(int64_t{196}, b1, b2, opc, m); }, [&]() { return al_list(int64_t{196}, b1, b2, opc, m, imm); })
  );
}

/// Emit 3-byte VEX `vmovdqu` load/store for XMM (`L=0, pp=F3(2)`) at `[base + disp8]` (base != rsp/r12).
// local
[[nodiscard]] AlVal xa_r4x_vxmm_mem(auto acc, auto store_p, auto xmm, auto base, auto disp) {
  const auto r_inv = ((xmm >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((base >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + int64_t{1});
  const auto b2 = (int64_t{120} + int64_t{2});
  const auto opc = (al_truthy(store_p) ? int64_t{127} : int64_t{111});
  const auto d = al_mod((disp + int64_t{256}), int64_t{256});
  if (al_mod(base, int64_t{8}) == int64_t{4}) {
    return xa_r4x_raw(
      acc,
      al_list(
        int64_t{196},
        b1,
        b2,
        opc,
        (int64_t{64} + (al_mod(xmm, int64_t{8}) * int64_t{8}) + int64_t{4}),
        int64_t{36},
        d
      )
    );
  } else {
    return xa_r4x_raw(
      acc,
      al_list(
        int64_t{196},
        b1,
        b2,
        opc,
        (int64_t{64} + (al_mod(xmm, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8})),
        d
      )
    );
  }
}

/// Emit VEX `vmovd xmm, [base]` (0F 6E, pp=66, L=0, W=0, base != rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r4x_vmovd_xm(auto acc, auto xmm, auto base) {
  const auto r_inv = ((xmm >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((base >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + int64_t{1});
  return xa_r4x_raw(
    acc,
    al_list(
      int64_t{196},
      b1,
      int64_t{121},
      int64_t{110},
      ((al_mod(xmm, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8}))
    )
  );
}

/// Emit VEX `vmovq xmm, [base]` (F3 0F 7E, L=0, W=0, base != rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r4x_vmovq_xm(auto acc, auto xmm, auto base) {
  const auto r_inv = ((xmm >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((base >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + int64_t{1});
  return xa_r4x_raw(
    acc,
    al_list(
      int64_t{196},
      b1,
      int64_t{122},
      int64_t{126},
      ((al_mod(xmm, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8}))
    )
  );
}

/// Emit VEX `vmovq xmm, r64` (`66 W=1 0F 6E`).
// local
[[nodiscard]] AlVal xa_r4x_vmovq_xr(auto acc, auto xmm, auto r64) {
  return xa_r4x_vex(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{110},
    xmm,
    r64,
    int64_t{-1}
  );
}

/// Emit VEX `vmovq [base], xmm` (`66 0F D6`, L=0, base != rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r4x_vmovq_mx(auto acc, auto base, auto xmm) {
  const auto r_inv = ((xmm >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((base >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + int64_t{1});
  return xa_r4x_raw(
    acc,
    al_list(
      int64_t{196},
      b1,
      int64_t{121},
      int64_t{214},
      ((al_mod(xmm, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8}))
    )
  );
}

/// Emit legacy `movq xmm, [base]` (`F3 [REX] 0F 7E`, base != rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r4x_movq_xm(auto acc, auto xmm, auto base) {
  const auto rex = xa_r4x_rex(xmm, base);
  const auto m = ((al_mod(xmm, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8}));
  return xa_r4x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{243}, int64_t{15}, int64_t{126}, m); }, [&]() { return al_list(int64_t{243}, rex, int64_t{15}, int64_t{126}, m); })
  );
}

/// Emit legacy `movq [base], xmm` (`66 [REX] 0F D6`, base != rsp/rbp/r12/r13).
// local
[[nodiscard]] AlVal xa_r4x_movq_mx(auto acc, auto base, auto xmm) {
  const auto rex = xa_r4x_rex(xmm, base);
  const auto m = ((al_mod(xmm, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8}));
  return xa_r4x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, int64_t{214}, m); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, int64_t{214}, m); })
  );
}

/// Emit one AVX2 byte-op loop (32B/iter) for `op` at label `lbl`: r6=dst, r2=a, r1=b, r8=cnt32 > 0.
// local
[[nodiscard]] AlVal xa_r4x_byte_op_avx_arm(auto acc, auto lbl, auto op) {
  const auto a0 = xa_asm(
    acc,
    label(lbl),
    vmovdqu_ym(int64_t{0}, int64_t{2}, int64_t{0}),
    vmovdqu_ym(int64_t{1}, int64_t{1}, int64_t{0})
  );
  const auto a1 = [&]() -> AlVal {
    if (op == int64_t{0}) {
      return xa_r4x_vex(
        a0,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{252},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      );
    } else if (op == int64_t{1}) {
      return xa_r4x_vex(
        a0,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{248},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      );
    } else if (op == int64_t{2}) {
      const auto b0 = xa_r4x_vex(
        a0,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{224},
        int64_t{2},
        int64_t{1},
        int64_t{-1}
      );
      const auto b1 = xa_r4x_vex(
        b0,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{239},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      );
      const auto b2 = xa_r4x_vex(
        b1,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{219},
        int64_t{0},
        int64_t{3},
        int64_t{-1}
      );
      return xa_r4x_vex(
        b2,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{248},
        int64_t{0},
        int64_t{0},
        int64_t{-1}
      );
    } else if (op == int64_t{3}) {
      const auto b0 = xa_r4x_vex(
        a0,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{216},
        int64_t{2},
        int64_t{1},
        int64_t{-1}
      );
      const auto b1 = xa_r4x_vex(
        b0,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{216},
        int64_t{1},
        int64_t{0},
        int64_t{-1}
      );
      return xa_r4x_vex(
        b1,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{235},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      );
    } else if (op == int64_t{4}) {
      return xa_r4x_vex(
        a0,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{218},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      );
    } else {
      return xa_r4x_vex(
        a0,
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{222},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      );
    }
  }();
  return xa_asm(
    a1,
    vmovdqu_my(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{32}),
    add_ri(int64_t{2}, int64_t{32}),
    add_ri(int64_t{1}, int64_t{32}),
    sub_ri(int64_t{8}, int64_t{32}),
    jcc("ne", lbl),
    vzeroupper(),
    jmp(int64_t{29})
  );
}

/// Emit one SSE2 byte-op loop (16B/iter) for `op` at label `lbl`: r6=dst, r2=a, r1=b, r8=cnt16 > 0.
// local
[[nodiscard]] AlVal xa_r4x_byte_op_sse_arm(auto acc, auto lbl, auto op) {
  const auto a0 = xa_asm(
    acc,
    label(lbl),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{1}, int64_t{0})
  );
  const auto a1 = [&]() -> AlVal {
    if (op == int64_t{0}) {
      return xa_r4x_sse2(a0, int64_t{252}, int64_t{0}, int64_t{1});
    } else if (op == int64_t{1}) {
      return xa_r4x_sse2(a0, int64_t{248}, int64_t{0}, int64_t{1});
    } else if (op == int64_t{2}) {
      const auto b0 = xa_asm(a0, movdqa_xx(int64_t{2}, int64_t{0}));
      const auto b1 = xa_r4x_sse2(b0, int64_t{224}, int64_t{2}, int64_t{1});
      const auto b2 = xa_r4x_sse2(
        xa_r4x_sse2(b1, int64_t{239}, int64_t{0}, int64_t{1}),
        int64_t{219},
        int64_t{0},
        int64_t{3}
      );
      return xa_asm(
        xa_r4x_sse2(b2, int64_t{248}, int64_t{2}, int64_t{0}),
        movdqa_xx(int64_t{0}, int64_t{2})
      );
    } else if (op == int64_t{3}) {
      const auto b0 = xa_asm(a0, movdqa_xx(int64_t{2}, int64_t{0}));
      const auto b1 = xa_r4x_sse2(b0, int64_t{216}, int64_t{2}, int64_t{1});
      const auto b2 = xa_r4x_sse2(b1, int64_t{216}, int64_t{1}, int64_t{0});
      return xa_asm(
        xa_r4x_sse2(b2, int64_t{235}, int64_t{2}, int64_t{1}),
        movdqa_xx(int64_t{0}, int64_t{2})
      );
    } else if (op == int64_t{4}) {
      return xa_r4x_sse2(a0, int64_t{218}, int64_t{0}, int64_t{1});
    } else {
      return xa_r4x_sse2(a0, int64_t{222}, int64_t{0}, int64_t{1});
    }
  }();
  return xa_asm(
    a1,
    movdqu_mx(int64_t{6}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{16}),
    add_ri(int64_t{1}, int64_t{16}),
    sub_ri(int64_t{8}, int64_t{16}),
    jcc("ne", lbl),
    jmp(int64_t{29})
  );
}

/// Emit `rt_r4_byte_op_hw(rdi=op, rsi=dst, rdx=a, rcx=b, r8=cnt, r9=mode) -> rax=0`.
// local
[[nodiscard]] AlVal xa_r4x_byte_op_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r4_byte_op_hw"),
    sub_ri(int64_t{4}, int64_t{24}),
    cmp_ri(int64_t{9}, int64_t{2}),
    jcc("ne", int64_t{10}),
    mov_ri(int64_t{0}, int64_t{16843009})
  );
  const auto a1 = xa_r4x_vex(
    xa_r4x_vmovq_xr(a0, int64_t{3}, int64_t{0}),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{88},
    int64_t{3},
    int64_t{3},
    int64_t{-1}
  );
  const auto a2 = xa_asm(
    a1,
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", int64_t{1}),
    cmp_ri(int64_t{7}, int64_t{1}),
    jcc("e", int64_t{2}),
    cmp_ri(int64_t{7}, int64_t{2}),
    jcc("e", int64_t{3}),
    cmp_ri(int64_t{7}, int64_t{3}),
    jcc("e", int64_t{4}),
    cmp_ri(int64_t{7}, int64_t{4}),
    jcc("e", int64_t{5}),
    jmp(int64_t{6})
  );
  const auto a3 = xa_r4x_byte_op_avx_arm(
    xa_r4x_byte_op_avx_arm(
      xa_r4x_byte_op_avx_arm(
        xa_r4x_byte_op_avx_arm(
          xa_r4x_byte_op_avx_arm(
            xa_r4x_byte_op_avx_arm(a2, int64_t{1}, int64_t{0}),
            int64_t{2},
            int64_t{1}
          ),
          int64_t{3},
          int64_t{2}
        ),
        int64_t{4},
        int64_t{3}
      ),
      int64_t{5},
      int64_t{4}
    ),
    int64_t{6},
    int64_t{5}
  );
  const auto a4 = xa_r4x_ld128(
    xa_asm(a3, label(int64_t{10})),
    int64_t{3},
    int64_t{0},
    int64_t{0},
    sexp(int64_t{16843009}, int64_t{16843009}, int64_t{16843009}, int64_t{16843009})
  );
  const auto a5 = xa_asm(
    a4,
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", int64_t{11}),
    cmp_ri(int64_t{7}, int64_t{1}),
    jcc("e", int64_t{12}),
    cmp_ri(int64_t{7}, int64_t{2}),
    jcc("e", int64_t{13}),
    cmp_ri(int64_t{7}, int64_t{3}),
    jcc("e", int64_t{14}),
    cmp_ri(int64_t{7}, int64_t{4}),
    jcc("e", int64_t{15}),
    jmp(int64_t{16})
  );
  const auto a6 = xa_r4x_byte_op_sse_arm(
    xa_r4x_byte_op_sse_arm(
      xa_r4x_byte_op_sse_arm(
        xa_r4x_byte_op_sse_arm(
          xa_r4x_byte_op_sse_arm(
            xa_r4x_byte_op_sse_arm(a5, int64_t{11}, int64_t{0}),
            int64_t{12},
            int64_t{1}
          ),
          int64_t{13},
          int64_t{2}
        ),
        int64_t{14},
        int64_t{3}
      ),
      int64_t{15},
      int64_t{4}
    ),
    int64_t{16},
    int64_t{5}
  );
  return al_reverse(xa_asm(
    a6,
    label(int64_t{29}),
    xor_rr(int64_t{0}, int64_t{0}),
    add_ri(int64_t{4}, int64_t{24}),
    ret()
  ));
}

/// Emit `rt_r4_swizzle4_hw(rdi=dst, rsi=src, rdx=perm, rcx=cnt_px, r8=mode) -> rax=0`.
/// Builds 16B shuffle + OR-0xff masks on `[rsp..rsp+31]`, then runs AVX2 8px/iter or SSSE3 4px/iter.
// local
[[nodiscard]] AlVal xa_r4x_swizzle4_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r4_swizzle4_hw"),
    sub_ri(int64_t{4}, int64_t{56}),
    xor_rr(int64_t{9}, int64_t{9}),
    label(int64_t{1}),
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{3}),
    mov_rr(int64_t{11}, int64_t{10}),
    add_rr(int64_t{11}, int64_t{11}),
    add_rr(int64_t{11}, int64_t{10}),
    mov_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{11}),
    shr_rcl(int64_t{0}),
    and_ri(int64_t{0}, int64_t{7}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{32}),
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{-4}),
    cmp_ri(int64_t{0}, int64_t{4}),
    jcc("ge", int64_t{2}),
    add_rr(int64_t{0}, int64_t{10}),
    mov_mr8(int64_t{4}, int64_t{0}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr8(int64_t{4}, int64_t{16}, int64_t{0}),
    jmp(int64_t{3}),
    label(int64_t{2}),
    mov_ri(int64_t{10}, int64_t{128}),
    mov_mr8(int64_t{4}, int64_t{0}, int64_t{10}),
    cmp_ri(int64_t{0}, int64_t{5}),
    mov_ri(int64_t{10}, int64_t{0}),
    mov_ri(int64_t{11}, int64_t{255}),
    cmovcc("e", int64_t{10}, int64_t{11}),
    mov_mr8(int64_t{4}, int64_t{16}, int64_t{10}),
    label(int64_t{3}),
    add_ri(int64_t{4}, int64_t{1}),
    add_ri(int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("b", int64_t{1}),
    sub_ri(int64_t{4}, int64_t{16}),
    cmp_ri(int64_t{8}, int64_t{2}),
    jcc("ne", int64_t{5})
  );
  const auto a1 = xa_r4x_vxmm_mem(
    xa_r4x_vxmm_mem(a0, nullptr, int64_t{1}, int64_t{4}, int64_t{0}),
    nullptr,
    int64_t{2},
    int64_t{4},
    int64_t{16}
  );
  const auto a2 = xa_r4x_vex(
    xa_r4x_vex(
      a1,
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{56},
      int64_t{1},
      int64_t{1},
      int64_t{1}
    ),
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{56},
    int64_t{2},
    int64_t{2},
    int64_t{1}
  );
  const auto a3 = xa_asm(a2, label(int64_t{4}), vmovdqu_ym(int64_t{0}, int64_t{6}, int64_t{0}));
  const auto a4 = xa_r4x_vex(
    xa_r4x_vex(
      a3,
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{235},
    int64_t{0},
    int64_t{2},
    int64_t{-1}
  );
  const auto a5 = xa_asm(
    a4,
    vmovdqu_my(int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{32}),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{1}, int64_t{8}),
    jcc("ne", int64_t{4}),
    vzeroupper(),
    jmp(int64_t{9}),
    label(int64_t{5}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{0}),
    movdqu_xm(int64_t{2}, int64_t{4}, int64_t{16}),
    label(int64_t{6}),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0})
  );
  const auto a6 = xa_r4x_sse2(
    xa_r4x_sse38(a5, int64_t{0}, int64_t{0}, int64_t{1}),
    int64_t{235},
    int64_t{0},
    int64_t{2}
  );
  return al_reverse(xa_asm(
    a6,
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{16}),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{4}),
    jcc("ne", int64_t{6}),
    label(int64_t{9}),
    xor_rr(int64_t{0}, int64_t{0}),
    add_ri(int64_t{4}, int64_t{56}),
    ret()
  ));
}

/// Emit `rt_r4_deinterleave_hw(rdi=dst, rsi=dstr, rdx=src, rcx=ch, r8=cnt16, r9=mode) -> rax=0`.
/// SSSE3 16 pixels/iter for ch in {2, 3, 4} (dst planes at rdi + c*rsi).
// local
[[nodiscard]] AlVal xa_r4x_deinterleave_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r4_deinterleave_hw"),
    sub_ri(int64_t{4}, int64_t{104}),
    mov_rr(int64_t{10}, int64_t{7}),
    add_rr(int64_t{10}, int64_t{6}),
    mov_rr(int64_t{11}, int64_t{10}),
    add_rr(int64_t{11}, int64_t{6}),
    mov_rr(int64_t{9}, int64_t{11}),
    add_rr(int64_t{9}, int64_t{6}),
    cmp_ri(int64_t{1}, int64_t{2}),
    jcc("e", int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{4}),
    jcc("e", int64_t{4}),
    jmp(int64_t{7})
  );
  const auto a1 = xa_r4x_ld128(
    xa_asm(a0, label(int64_t{1})),
    int64_t{5},
    int64_t{0},
    int64_t{0},
    sexp(int64_t{100925952}, int64_t{235670024}, int64_t{117768961}, int64_t{252513033})
  );
  const auto a2 = xa_asm(
    a1,
    label(int64_t{2}),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{2}, int64_t{16})
  );
  const auto a3 = xa_r4x_sse38(
    xa_r4x_sse38(a2, int64_t{0}, int64_t{0}, int64_t{5}),
    int64_t{0},
    int64_t{1},
    int64_t{5}
  );
  const auto a4 = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_asm(a3, movdqa_xx(int64_t{2}, int64_t{0})),
      int64_t{108},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{109},
    int64_t{2},
    int64_t{1}
  );
  const auto a5 = xa_asm(
    a4,
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{10}, int64_t{0}, int64_t{2}),
    add_ri(int64_t{7}, int64_t{16}),
    add_ri(int64_t{10}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{32}),
    sub_ri(int64_t{8}, int64_t{16}),
    jcc("ne", int64_t{2}),
    jmp(int64_t{9})
  );
  const auto a6 = xa_r4x_ld128(
    xa_asm(a5, label(int64_t{4})),
    int64_t{5},
    int64_t{0},
    int64_t{0},
    sexp(int64_t{201851904}, int64_t{218694913}, int64_t{235537922}, int64_t{252380931})
  );
  const auto a7 = xa_asm(
    a6,
    label(int64_t{5}),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{2}, int64_t{16}),
    movdqu_xm(int64_t{2}, int64_t{2}, int64_t{32}),
    movdqu_xm(int64_t{3}, int64_t{2}, int64_t{48})
  );
  const auto a8 = xa_r4x_sse38(
    xa_r4x_sse38(
      xa_r4x_sse38(
        xa_r4x_sse38(a7, int64_t{0}, int64_t{0}, int64_t{5}),
        int64_t{0},
        int64_t{1},
        int64_t{5}
      ),
      int64_t{0},
      int64_t{2},
      int64_t{5}
    ),
    int64_t{0},
    int64_t{3},
    int64_t{5}
  );
  const auto a9 = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_asm(a8, movdqa_xx(int64_t{4}, int64_t{0}), movdqa_xx(int64_t{6}, int64_t{2})),
      int64_t{98},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{106},
    int64_t{4},
    int64_t{1}
  );
  const auto aa = xa_r4x_sse2(
    xa_r4x_sse2(a9, int64_t{98}, int64_t{2}, int64_t{3}),
    int64_t{106},
    int64_t{6},
    int64_t{3}
  );
  const auto ab = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_asm(aa, movdqa_xx(int64_t{1}, int64_t{0}), movdqa_xx(int64_t{3}, int64_t{4})),
      int64_t{108},
      int64_t{0},
      int64_t{2}
    ),
    int64_t{109},
    int64_t{1},
    int64_t{2}
  );
  const auto ac = xa_r4x_sse2(
    xa_r4x_sse2(ab, int64_t{108}, int64_t{4}, int64_t{6}),
    int64_t{109},
    int64_t{3},
    int64_t{6}
  );
  const auto ad = xa_asm(
    ac,
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{10}, int64_t{0}, int64_t{1}),
    movdqu_mx(int64_t{11}, int64_t{0}, int64_t{4}),
    movdqu_mx(int64_t{9}, int64_t{0}, int64_t{3}),
    add_ri(int64_t{7}, int64_t{16}),
    add_ri(int64_t{10}, int64_t{16}),
    add_ri(int64_t{11}, int64_t{16}),
    add_ri(int64_t{9}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{64}),
    sub_ri(int64_t{8}, int64_t{16}),
    jcc("ne", int64_t{5}),
    jmp(int64_t{9})
  );
  const auto am = xa_asm(
    ad,
    label(int64_t{7}),
    label(int64_t{8}),
    xor_rr(int64_t{0}, int64_t{0}),
    label(int64_t{6}),
    movzx_rm8(int64_t{1}, int64_t{2}, int64_t{0}),
    mov_mr8(int64_t{7}, int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{2}, int64_t{1}),
    mov_mr8(int64_t{10}, int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{2}, int64_t{2}),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{1}),
    add_ri(int64_t{2}, int64_t{3}),
    add_ri(int64_t{7}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    add_ri(int64_t{11}, int64_t{1}),
    add_ri(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{16}),
    jcc("b", int64_t{6}),
    sub_ri(int64_t{8}, int64_t{16}),
    jcc("ne", int64_t{8})
  );
  return al_reverse(xa_asm(
    am,
    label(int64_t{9}),
    xor_rr(int64_t{0}, int64_t{0}),
    add_ri(int64_t{4}, int64_t{104}),
    ret()
  ));
}

/// Emit `rt_r4_interleave_hw(rdi=dst, rsi=src, rdx=sstr, rcx=ch, r8=cnt16, r9=mode) -> rax=0`.
/// SSSE3 16 pixels/iter for ch in {2, 3, 4} (src planes at rsi + c*rdx).
// local
[[nodiscard]] AlVal xa_r4x_interleave_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r4_interleave_hw"),
    mov_rr(int64_t{10}, int64_t{6}),
    add_rr(int64_t{10}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{10}),
    add_rr(int64_t{11}, int64_t{2}),
    mov_rr(int64_t{9}, int64_t{11}),
    add_rr(int64_t{9}, int64_t{2}),
    cmp_ri(int64_t{1}, int64_t{2}),
    jcc("e", int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{4}),
    jcc("e", int64_t{4}),
    jmp(int64_t{7})
  );
  const auto a1 = xa_asm(
    a0,
    label(int64_t{1}),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{10}, int64_t{0}),
    movdqa_xx(int64_t{2}, int64_t{0})
  );
  const auto a2 = xa_r4x_sse2(
    xa_r4x_sse2(a1, int64_t{96}, int64_t{0}, int64_t{1}),
    int64_t{104},
    int64_t{2},
    int64_t{1}
  );
  const auto a3 = xa_asm(
    a2,
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{7}, int64_t{16}, int64_t{2}),
    add_ri(int64_t{7}, int64_t{32}),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{10}, int64_t{16}),
    sub_ri(int64_t{8}, int64_t{16}),
    jcc("ne", int64_t{1}),
    jmp(int64_t{9})
  );
  const auto a4 = xa_asm(
    a3,
    label(int64_t{4}),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{10}, int64_t{0}),
    movdqu_xm(int64_t{2}, int64_t{11}, int64_t{0}),
    movdqu_xm(int64_t{3}, int64_t{9}, int64_t{0}),
    movdqa_xx(int64_t{4}, int64_t{0}),
    movdqa_xx(int64_t{5}, int64_t{2})
  );
  const auto a5 = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_r4x_sse2(
        xa_r4x_sse2(a4, int64_t{96}, int64_t{0}, int64_t{1}),
        int64_t{104},
        int64_t{4},
        int64_t{1}
      ),
      int64_t{96},
      int64_t{2},
      int64_t{3}
    ),
    int64_t{104},
    int64_t{5},
    int64_t{3}
  );
  const auto a6 = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_asm(a5, movdqa_xx(int64_t{1}, int64_t{0}), movdqa_xx(int64_t{3}, int64_t{4})),
      int64_t{97},
      int64_t{0},
      int64_t{2}
    ),
    int64_t{105},
    int64_t{1},
    int64_t{2}
  );
  const auto a7 = xa_r4x_sse2(
    xa_r4x_sse2(a6, int64_t{97}, int64_t{4}, int64_t{5}),
    int64_t{105},
    int64_t{3},
    int64_t{5}
  );
  const auto a8 = xa_asm(
    a7,
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{7}, int64_t{16}, int64_t{1}),
    movdqu_mx(int64_t{7}, int64_t{32}, int64_t{4}),
    movdqu_mx(int64_t{7}, int64_t{48}, int64_t{3}),
    add_ri(int64_t{7}, int64_t{64}),
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{10}, int64_t{16}),
    add_ri(int64_t{11}, int64_t{16}),
    add_ri(int64_t{9}, int64_t{16}),
    sub_ri(int64_t{8}, int64_t{16}),
    jcc("ne", int64_t{4}),
    jmp(int64_t{9})
  );
  const auto a9 = xa_asm(
    a8,
    label(int64_t{7}),
    xor_rr(int64_t{0}, int64_t{0}),
    label(int64_t{6}),
    movzx_rm8(int64_t{1}, int64_t{6}, int64_t{0}),
    mov_mr8(int64_t{7}, int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{10}, int64_t{0}),
    mov_mr8(int64_t{7}, int64_t{1}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{11}, int64_t{0}),
    mov_mr8(int64_t{7}, int64_t{2}, int64_t{1}),
    add_ri(int64_t{7}, int64_t{3}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    add_ri(int64_t{11}, int64_t{1}),
    add_ri(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{16}),
    jcc("b", int64_t{6}),
    sub_ri(int64_t{8}, int64_t{16}),
    jcc("ne", int64_t{7})
  );
  return al_reverse(xa_asm(a9, label(int64_t{9}), xor_rr(int64_t{0}, int64_t{0}), ret()));
}

/// Emit VEX lane-loader for `rt_r4_macc_u8_hw` AVX2 path: loads 16 u8s from `[r11]` with stride `r10` into `xmm2`,
/// using masks in `xmm6` (even), `xmm7` (dup-even), `xmm8` (stride-4) and clobbering `rax, xmm3, xmm4, xmm5`.
// local
[[nodiscard]] AlVal xa_r4x_macc_load_avx(auto acc) {
  const auto a0 = xa_asm(
    acc,
    cmp_ri(int64_t{10}, int64_t{1}),
    jcc("e", int64_t{11}),
    cmp_ri(int64_t{10}, int64_t{-4}),
    jcc("e", int64_t{12}),
    cmp_ri(int64_t{10}, int64_t{-2}),
    jcc("e", int64_t{13}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", int64_t{14}),
    cmp_ri(int64_t{10}, int64_t{2}),
    jcc("e", int64_t{15}),
    cmp_ri(int64_t{10}, int64_t{4}),
    jcc("e", int64_t{16}),
    jmp(int64_t{17})
  );
  const auto a1 = xa_asm(
    xa_r4x_vxmm_mem(
      xa_asm(a0, label(int64_t{11})),
      nullptr,
      int64_t{2},
      int64_t{11},
      int64_t{0}
    ),
    add_ri(int64_t{11}, int64_t{16}),
    jmp(int64_t{18})
  );
  const auto a2 = xa_asm(
    xa_r4x_vex(
      xa_r4x_vxmm_mem(
        xa_asm(a1, label(int64_t{12})),
        nullptr,
        int64_t{2},
        int64_t{11},
        int64_t{0}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{0},
      int64_t{2},
      int64_t{7},
      int64_t{-1}
    ),
    add_ri(int64_t{11}, int64_t{16}),
    jmp(int64_t{18})
  );
  const auto a3 = xa_asm(
    xa_r4x_vex(
      xa_r4x_vmovq_xm(xa_asm(a2, label(int64_t{13})), int64_t{2}, int64_t{11}),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{96},
      int64_t{2},
      int64_t{2},
      int64_t{-1}
    ),
    add_ri(int64_t{11}, int64_t{8}),
    jmp(int64_t{18})
  );
  const auto a4 = xa_asm(
    xa_r4x_vex(
      xa_r4x_vmovq_xr(
        xa_asm(a3, label(int64_t{14}), movzx_rm8(int64_t{0}, int64_t{11}, int64_t{0})),
        int64_t{2},
        int64_t{0}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{120},
      int64_t{2},
      int64_t{2},
      int64_t{-1}
    ),
    jmp(int64_t{18})
  );
  const auto a5 = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vxmm_mem(
        xa_r4x_vxmm_mem(
          xa_asm(a4, label(int64_t{15})),
          nullptr,
          int64_t{2},
          int64_t{11},
          int64_t{0}
        ),
        nullptr,
        int64_t{3},
        int64_t{11},
        int64_t{16}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{0},
      int64_t{2},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{0},
    int64_t{3},
    int64_t{6},
    int64_t{-1}
  );
  const auto a6 = xa_asm(
    xa_r4x_vex(
      a5,
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{108},
      int64_t{2},
      int64_t{3},
      int64_t{-1}
    ),
    add_ri(int64_t{11}, int64_t{32}),
    jmp(int64_t{18})
  );
  const auto a7 = xa_r4x_vxmm_mem(
    xa_r4x_vxmm_mem(
      xa_r4x_vxmm_mem(
        xa_r4x_vxmm_mem(
          xa_asm(a6, label(int64_t{16})),
          nullptr,
          int64_t{2},
          int64_t{11},
          int64_t{0}
        ),
        nullptr,
        int64_t{3},
        int64_t{11},
        int64_t{16}
      ),
      nullptr,
      int64_t{4},
      int64_t{11},
      int64_t{32}
    ),
    nullptr,
    int64_t{5},
    int64_t{11},
    int64_t{48}
  );
  const auto a8 = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vex(
        xa_r4x_vex(
          a7,
          int64_t{2},
          int64_t{0},
          int64_t{0},
          int64_t{2},
          int64_t{0},
          int64_t{2},
          int64_t{8},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{3},
        int64_t{0},
        int64_t{3},
        int64_t{8},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{0},
      int64_t{4},
      int64_t{8},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{5},
    int64_t{0},
    int64_t{5},
    int64_t{8},
    int64_t{-1}
  );
  const auto a9 = xa_asm(
    xa_r4x_vex(
      xa_r4x_vex(
        xa_r4x_vex(
          a8,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{2},
          int64_t{98},
          int64_t{2},
          int64_t{3},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{98},
        int64_t{4},
        int64_t{5},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{108},
      int64_t{2},
      int64_t{4},
      int64_t{-1}
    ),
    add_ri(int64_t{11}, int64_t{64}),
    jmp(int64_t{18})
  );
  const auto aa = xa_asm(
    a9,
    label(int64_t{17}),
    xor_rr(int64_t{0}, int64_t{0}),
    label(int64_t{19}),
    movzx_rm8(int64_t{3}, int64_t{11}, int64_t{0}),
    mov_mr8(int64_t{4}, int64_t{64}, int64_t{3}),
    add_ri(int64_t{4}, int64_t{1}),
    add_ri(int64_t{11}, int64_t{3}),
    add_ri(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{16}),
    jcc("b", int64_t{19}),
    sub_ri(int64_t{4}, int64_t{16})
  );
  return xa_asm(
    xa_r4x_vxmm_mem(aa, nullptr, int64_t{2}, int64_t{4}, int64_t{64}),
    label(int64_t{18})
  );
}

/// Emit one contiguous stride-1 lane accumulation for `rt_r4_macc_u8_hw` AVX2 fast path (16 u8s from [preg] * cymm).
// local
[[nodiscard]] AlVal xa_r4x_macc_st1_lane(auto acc, auto preg, auto cymm) {
  const auto a0 = xa_asm(
    xa_r4x_vxmm_mem(acc, nullptr, int64_t{2}, preg, int64_t{0}),
    add_ri(preg, int64_t{16})
  );
  const auto a1 = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vex(
        a0,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{49},
        int64_t{3},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{64},
      int64_t{3},
      cymm,
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{254},
    int64_t{0},
    int64_t{3},
    int64_t{-1}
  );
  return xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vex(
        xa_r4x_vex(
          a1,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{115},
          int64_t{3},
          int64_t{2},
          int64_t{8}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{49},
        int64_t{4},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{64},
      int64_t{4},
      cymm,
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{254},
    int64_t{1},
    int64_t{4},
    int64_t{-1}
  );
}

/// Emit register-resident all-stride-1 AVX2 fast path for `rt_r4_macc_u8_hw` (nl in 2..4, zero stack/branch loop).
/// Guards ptrs[2..3]/spec[32..40] loads behind nl>=3 and nl==4 so callers need only provide active lane slots.
// local
[[nodiscard]] AlVal xa_r4x_macc_avx_st1(auto acc) {
  const auto a0 = xa_asm(
    acc,
    mov_rm(int64_t{3}, int64_t{2}, int64_t{0}),
    cmp_ri(int64_t{3}, int64_t{2}),
    jcc("b", int64_t{34}),
    cmp_ri(int64_t{3}, int64_t{4}),
    jcc("a", int64_t{34}),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{48}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", int64_t{34}),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{56}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", int64_t{34}),
    cmp_ri(int64_t{3}, int64_t{3}),
    jcc("b", int64_t{35}),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{64}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", int64_t{34}),
    cmp_ri(int64_t{3}, int64_t{4}),
    jcc("b", int64_t{35}),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{72}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", int64_t{34}),
    label(int64_t{35}),
    mov_rm(int64_t{8}, int64_t{6}, int64_t{0}),
    mov_rm(int64_t{9}, int64_t{6}, int64_t{8})
  );
  const auto a1 = xa_r4x_vex(
    xa_r4x_vmovq_xr(
      xa_asm(a0, mov_rm(int64_t{0}, int64_t{2}, int64_t{16})),
      int64_t{11},
      int64_t{0}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{88},
    int64_t{11},
    int64_t{11},
    int64_t{-1}
  );
  const auto a2 = xa_r4x_vex(
    xa_r4x_vmovq_xr(
      xa_asm(a1, mov_rm(int64_t{0}, int64_t{2}, int64_t{24})),
      int64_t{12},
      int64_t{0}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{88},
    int64_t{12},
    int64_t{12},
    int64_t{-1}
  );
  const auto a3 = xa_r4x_vex(
    xa_r4x_vmovq_xr(
      xa_asm(
        a2,
        cmp_ri(int64_t{3}, int64_t{3}),
        jcc("b", int64_t{31}),
        mov_rm(int64_t{10}, int64_t{6}, int64_t{16}),
        mov_rm(int64_t{0}, int64_t{2}, int64_t{32})
      ),
      int64_t{13},
      int64_t{0}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{88},
    int64_t{13},
    int64_t{13},
    int64_t{-1}
  );
  const auto a4 = xa_r4x_vex(
    xa_r4x_vmovq_xr(
      xa_asm(
        a3,
        cmp_ri(int64_t{3}, int64_t{4}),
        jcc("b", int64_t{31}),
        mov_rm(int64_t{11}, int64_t{6}, int64_t{24}),
        mov_rm(int64_t{0}, int64_t{2}, int64_t{40})
      ),
      int64_t{14},
      int64_t{0}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{88},
    int64_t{14},
    int64_t{14},
    int64_t{-1}
  );
  const auto a5 = xa_r4x_vex(
    xa_r4x_vex(
      xa_asm(a4, label(int64_t{31})),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{111},
      int64_t{0},
      int64_t{9},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{111},
    int64_t{1},
    int64_t{9},
    int64_t{-1}
  );
  const auto a6 = xa_r4x_macc_st1_lane(
    xa_r4x_macc_st1_lane(a5, int64_t{8}, int64_t{11}),
    int64_t{9},
    int64_t{12}
  );
  const auto a7 = xa_r4x_macc_st1_lane(
    xa_asm(a6, cmp_ri(int64_t{3}, int64_t{2}), jcc("e", int64_t{33})),
    int64_t{10},
    int64_t{13}
  );
  const auto a8 = xa_r4x_macc_st1_lane(
    xa_asm(a7, cmp_ri(int64_t{3}, int64_t{3}), jcc("e", int64_t{33})),
    int64_t{11},
    int64_t{14}
  );
  const auto a9 = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vex(
        xa_r4x_vex(
          xa_r4x_vex(
            xa_r4x_vex(
              xa_asm(a8, label(int64_t{33})),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{226},
              int64_t{0},
              int64_t{10},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{1},
            int64_t{226},
            int64_t{1},
            int64_t{10},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{107},
          int64_t{0},
          int64_t{1},
          int64_t{-1}
        ),
        int64_t{3},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{216}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{103},
      int64_t{0},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{3},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{216}
  );
  return xa_asm(
    xa_r4x_vxmm_mem(a9, true, int64_t{0}, int64_t{7}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{16}),
    jcc("ne", int64_t{31}),
    vzeroupper(),
    jmp(int64_t{29}),
    label(int64_t{34})
  );
}

/// Emit `rt_r4_macc_u8_hw(rdi=dst, rsi=ptrs, rdx=spec, rcx=cnt16, r8=mode) -> rax=0`.
/// AVX2 (mode==2): unified 32-bit `vpmulld` handling all |c_k| <= 65535 at 16 B/iter (plus stride-1 fast path).
/// SSSE3 (mode==1): narrow |c_k| <= 32767 via 16-bit `pmaddwd` at 8 B/iter (looped 2x = 16 B/iter).
// local
[[nodiscard]] AlVal xa_r4x_macc_avx_body(auto acc) {
  const auto a3 = xa_r4x_vmovq_xr(
    xa_asm(
      xa_r4x_vex(
        xa_r4x_vmovq_xr(
          xa_asm(acc, mov_rm(int64_t{0}, int64_t{2}, int64_t{80})),
          int64_t{9},
          int64_t{0}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{88},
        int64_t{9},
        int64_t{9},
        int64_t{-1}
      ),
      mov_rm(int64_t{0}, int64_t{2}, int64_t{88})
    ),
    int64_t{10},
    int64_t{0}
  );
  const auto as = xa_r4x_macc_avx_st1(a3);
  const auto a0 = xa_r4x_st32s(
    xa_r4x_st32s(
      xa_r4x_st32s(
        as,
        int64_t{0},
        int64_t{0},
        sexp(int64_t{100925952}, int64_t{235670024}, int64_t{-2139062144}, int64_t{-2139062144})
      ),
      int64_t{0},
      int64_t{16},
      sexp(int64_t{33685504}, int64_t{101057540}, int64_t{168429576}, int64_t{235801612})
    ),
    int64_t{0},
    int64_t{32},
    sexp(
      int64_t{201851904},
      int64_t{-2139062144},
      int64_t{-2139062144},
      int64_t{-2139062144}
    )
  );
  const auto a1 = xa_r4x_vxmm_mem(
    xa_r4x_vxmm_mem(
      xa_r4x_vxmm_mem(a0, nullptr, int64_t{6}, int64_t{4}, int64_t{0}),
      nullptr,
      int64_t{7},
      int64_t{4},
      int64_t{16}
    ),
    nullptr,
    int64_t{8},
    int64_t{4},
    int64_t{32}
  );
  const auto a4 = xa_asm(
    xa_r4x_vex(
      xa_r4x_vex(
        xa_asm(
          a1,
          mov_rm(int64_t{0}, int64_t{6}, int64_t{0}),
          mov_mr(int64_t{4}, int64_t{80}, int64_t{0}),
          mov_rm(int64_t{0}, int64_t{6}, int64_t{8}),
          mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
          mov_rm(int64_t{0}, int64_t{6}, int64_t{16}),
          mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
          mov_rm(int64_t{0}, int64_t{6}, int64_t{24}),
          mov_mr(int64_t{4}, int64_t{104}, int64_t{0}),
          label(int64_t{1})
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{111},
        int64_t{0},
        int64_t{9},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{111},
      int64_t{1},
      int64_t{9},
      int64_t{-1}
    ),
    xor_rr(int64_t{9}, int64_t{9}),
    label(int64_t{2}),
    mov_rr(int64_t{0}, int64_t{9}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{4}),
    mov_rm(int64_t{11}, int64_t{0}, int64_t{80}),
    mov_rr(int64_t{0}, int64_t{9}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_rm(int64_t{10}, int64_t{0}, int64_t{48})
  );
  const auto a5 = xa_r4x_macc_load_avx(a4);
  const auto a6 = xa_asm(
    a5,
    mov_rr(int64_t{0}, int64_t{9}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{4}),
    mov_mr(int64_t{0}, int64_t{80}, int64_t{11}),
    mov_rr(int64_t{0}, int64_t{9}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{16})
  );
  const auto a7 = xa_r4x_vex(
    xa_r4x_vmovq_xr(a6, int64_t{5}, int64_t{0}),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{88},
    int64_t{5},
    int64_t{5},
    int64_t{-1}
  );
  const auto a8 = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vex(
        a7,
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{49},
        int64_t{3},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{64},
      int64_t{3},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{254},
    int64_t{0},
    int64_t{3},
    int64_t{-1}
  );
  const auto a9 = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vex(
        xa_r4x_vex(
          a8,
          int64_t{1},
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{115},
          int64_t{3},
          int64_t{2},
          int64_t{8}
        ),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{49},
        int64_t{4},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{4},
      int64_t{64},
      int64_t{4},
      int64_t{5},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{254},
    int64_t{1},
    int64_t{4},
    int64_t{-1}
  );
  const auto aa = xa_asm(
    a9,
    add_ri(int64_t{9}, int64_t{1}),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{0}),
    cmp_rr(int64_t{9}, int64_t{0}),
    jcc("b", int64_t{2})
  );
  const auto ab = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vex(
        xa_r4x_vex(
          xa_r4x_vex(
            xa_r4x_vex(
              aa,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{0},
              int64_t{226},
              int64_t{0},
              int64_t{10},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{1},
            int64_t{226},
            int64_t{1},
            int64_t{10},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{0},
          int64_t{107},
          int64_t{0},
          int64_t{1},
          int64_t{-1}
        ),
        int64_t{3},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{216}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{103},
      int64_t{0},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{3},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{216}
  );
  return xa_asm(
    xa_r4x_vxmm_mem(ab, true, int64_t{0}, int64_t{7}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{16}),
    jcc("ne", int64_t{1}),
    vzeroupper(),
    jmp(int64_t{29})
  );
}

/// Emit SSSE3 narrow-coeff body for `rt_r4_macc_u8_hw` (mode==1, |c_k| <= 32767, 16 B/iter via 2x8B pmaddwd).
// local
[[nodiscard]] AlVal xa_r4x_macc_sse_body(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label(int64_t{20}),
    mov_rm(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{80}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{6}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{6}, int64_t{16}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{6}, int64_t{24}),
    mov_mr(int64_t{4}, int64_t{104}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{80}),
    movq_xr(int64_t{9}, int64_t{0}),
    pshufd_xxi(int64_t{9}, int64_t{9}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{88}),
    movq_xr(int64_t{10}, int64_t{0}),
    pxor_xx(int64_t{11}, int64_t{11}),
    label(int64_t{21}),
    movdqa_xx(int64_t{0}, int64_t{9}),
    movdqa_xx(int64_t{1}, int64_t{9}),
    xor_rr(int64_t{9}, int64_t{9}),
    label(int64_t{22}),
    mov_rr(int64_t{0}, int64_t{9}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{4}),
    mov_rm(int64_t{11}, int64_t{0}, int64_t{80}),
    mov_rr(int64_t{0}, int64_t{9}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_rm(int64_t{10}, int64_t{0}, int64_t{48}),
    xor_rr(int64_t{0}, int64_t{0}),
    label(int64_t{23}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", int64_t{24}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("g", int64_t{25}),
    mov_rr(int64_t{3}, int64_t{0}),
    shr_ri(int64_t{3}, int64_t{1}),
    cmp_ri(int64_t{10}, int64_t{-4}),
    jcc("ne", int64_t{26}),
    add_rr(int64_t{3}, int64_t{3}),
    jmp(int64_t{26}),
    label(int64_t{24}),
    xor_rr(int64_t{3}, int64_t{3}),
    jmp(int64_t{26}),
    label(int64_t{25}),
    mov_rr(int64_t{3}, int64_t{0}),
    imul_rr(int64_t{3}, int64_t{10}),
    label(int64_t{26}),
    add_rr(int64_t{3}, int64_t{11}),
    movzx_rm8(int64_t{3}, int64_t{3}, int64_t{0}),
    mov_mr8(int64_t{4}, int64_t{64}, int64_t{3}),
    add_ri(int64_t{4}, int64_t{1}),
    add_ri(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{8}),
    jcc("b", int64_t{23}),
    sub_ri(int64_t{4}, int64_t{8}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", int64_t{27}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("g", int64_t{28}),
    mov_ri(int64_t{3}, int64_t{4}),
    cmp_ri(int64_t{10}, int64_t{-4}),
    jcc("ne", int64_t{30}),
    mov_ri(int64_t{3}, int64_t{8}),
    label(int64_t{30}),
    add_rr(int64_t{11}, int64_t{3}),
    jmp(int64_t{27}),
    label(int64_t{28}),
    mov_rr(int64_t{3}, int64_t{10}),
    shl_ri(int64_t{3}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{3}),
    label(int64_t{27}),
    mov_rr(int64_t{0}, int64_t{9}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{4}),
    mov_mr(int64_t{0}, int64_t{80}, int64_t{11}),
    mov_rr(int64_t{0}, int64_t{9}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{16}),
    and_ri(int64_t{0}, int64_t{65535}),
    movq_xr(int64_t{5}, int64_t{0}),
    pshufd_xxi(int64_t{5}, int64_t{5}, int64_t{0})
  );
  const auto a2 = xa_r4x_sse2(
    xa_asm(a0, movdqu_xm(int64_t{2}, int64_t{4}, int64_t{64})),
    int64_t{96},
    int64_t{2},
    int64_t{11}
  );
  const auto a3 = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_r4x_sse2(
        xa_asm(a2, movdqa_xx(int64_t{3}, int64_t{2})),
        int64_t{97},
        int64_t{3},
        int64_t{11}
      ),
      int64_t{245},
      int64_t{3},
      int64_t{5}
    ),
    int64_t{254},
    int64_t{0},
    int64_t{3}
  );
  const auto a4 = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_r4x_sse2(a3, int64_t{105}, int64_t{2}, int64_t{11}),
      int64_t{245},
      int64_t{2},
      int64_t{5}
    ),
    int64_t{254},
    int64_t{1},
    int64_t{2}
  );
  const auto a5 = xa_asm(
    a4,
    add_ri(int64_t{9}, int64_t{1}),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{0}),
    cmp_rr(int64_t{9}, int64_t{0}),
    jcc("b", int64_t{22})
  );
  const auto a6 = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_r4x_sse2(
        xa_r4x_sse2(a5, int64_t{226}, int64_t{0}, int64_t{10}),
        int64_t{226},
        int64_t{1},
        int64_t{10}
      ),
      int64_t{107},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{103},
    int64_t{0},
    int64_t{0}
  );
  return xa_asm(
    xa_r4x_movq_mx(a6, int64_t{7}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{8}),
    sub_ri(int64_t{1}, int64_t{8}),
    jcc("ne", int64_t{21})
  );
}

/// Emit `rt_r4_macc_u8_hw(rdi=dst, rsi=ptrs, rdx=spec, rcx=cnt16, r8=mode) -> rax=0`.
// local
[[nodiscard]] AlVal xa_r4x_macc_u8_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r4_macc_u8_hw"),
    push(int64_t{3}),
    sub_ri(int64_t{4}, int64_t{120}),
    cmp_ri(int64_t{8}, int64_t{2}),
    jcc("ne", int64_t{20})
  );
  const auto a1 = xa_r4x_macc_sse_body(xa_r4x_macc_avx_body(a0));
  return al_reverse(xa_asm(
    a1,
    label(int64_t{29}),
    xor_rr(int64_t{0}, int64_t{0}),
    add_ri(int64_t{4}, int64_t{120}),
    pop(int64_t{3}),
    ret()
  ));
}

/// Emit `rt_r4_resample_h_hw(rdi=dst16, rsi=src, rdx=tidx, rcx=tw, r8=toff, r9=params) -> rax=0`.
/// AVX2 ch==4 horizontal resampler with exact 64-bit `vpmuldq`/`vpaddq` accumulators + deterministic clamp_i32.
// local
[[nodiscard]] AlVal xa_r4x_resample_h_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r4_resample_h_hw"),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{40}),
    mov_rr(int64_t{12}, int64_t{7}),
    mov_rr(int64_t{13}, int64_t{6}),
    mov_rr(int64_t{14}, int64_t{2}),
    mov_rr(int64_t{15}, int64_t{1}),
    mov_rr(int64_t{3}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    label(int64_t{1}),
    mov_rm(int64_t{0}, int64_t{3}, int64_t{0}),
    cmp_rr(int64_t{10}, int64_t{0}),
    jcc("ae", int64_t{9}),
    mov_rr(int64_t{0}, int64_t{10}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{8}),
    mov_rm(int64_t{11}, int64_t{0}, int64_t{0}),
    mov_rm(int64_t{9}, int64_t{0}, int64_t{8})
  );
  const auto a1 = xa_asm(
    xa_r4x_vex(
      a0,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{239},
      int64_t{0},
      int64_t{0},
      int64_t{-1}
    ),
    label(int64_t{2}),
    cmp_rr(int64_t{11}, int64_t{9}),
    jcc("ae", int64_t{3}),
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{14}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{0}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{13})
  );
  const auto a2 = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vmovd_xm(a1, int64_t{1}, int64_t{0}),
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{49},
      int64_t{1},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{37},
    int64_t{1},
    int64_t{1},
    int64_t{-1}
  );
  const auto a3 = xa_asm(
    a2,
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{0})
  );
  const auto a4 = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vex(
        xa_r4x_vmovq_xr(a3, int64_t{2}, int64_t{0}),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{89},
        int64_t{2},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{40},
      int64_t{1},
      int64_t{2},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{212},
    int64_t{0},
    int64_t{1},
    int64_t{-1}
  );
  const auto a5 = xa_asm(
    a4,
    add_ri(int64_t{11}, int64_t{1}),
    jmp(int64_t{2}),
    label(int64_t{3}),
    vmovdqu_my(int64_t{4}, int64_t{0}, int64_t{0}),
    xor_rr(int64_t{11}, int64_t{11}),
    label(int64_t{4}),
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{4}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{16}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", int64_t{5}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{24}),
    add_rr(int64_t{0}, int64_t{1}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{32}),
    sar_rcl(int64_t{0}),
    jmp(int64_t{6}),
    label(int64_t{5}),
    shl_ri(int64_t{0}, int64_t{8}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{24}),
    add_rr(int64_t{0}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{32}),
    div_r(int64_t{1}),
    label(int64_t{6}),
    mov_ri(int64_t{1}, int64_t{-2147483648}),
    cmp_rr(int64_t{0}, int64_t{1}),
    cmovcc("l", int64_t{0}, int64_t{1}),
    mov_ri(int64_t{1}, int64_t{2147483647}),
    cmp_rr(int64_t{0}, int64_t{1}),
    cmovcc("g", int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{10}),
    shl_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{1}, int64_t{11}),
    shl_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{1}, int64_t{12}),
    mov_mr32(int64_t{1}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{11}, int64_t{1}),
    cmp_ri(int64_t{11}, int64_t{4}),
    jcc("b", int64_t{4}),
    add_ri(int64_t{10}, int64_t{1}),
    jmp(int64_t{1})
  );
  return al_reverse(xa_asm(
    a5,
    label(int64_t{9}),
    vzeroupper(),
    xor_rr(int64_t{0}, int64_t{0}),
    add_ri(int64_t{4}, int64_t{40}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    ret()
  ));
}

/// Emit `rt_r4_resample_v16_hw(rdi=dst, rsi=hbuf, rdx=hstr, rcx=tidx, r8=tw, r9=desc) -> rax=0`.
/// AVX2 vertical resampler with exact 64-bit `vpmovsxdq`+`vpmuldq`+`vpaddq` accumulators for all i32 hbuf values.
// local
[[nodiscard]] AlVal xa_r4x_resample_v16_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_r4_resample_v16_hw"),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{40}),
    mov_rr(int64_t{12}, int64_t{7}),
    mov_rr(int64_t{13}, int64_t{6}),
    mov_rr(int64_t{14}, int64_t{1}),
    mov_rr(int64_t{15}, int64_t{8}),
    mov_rr(int64_t{3}, int64_t{9}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{2}),
    xor_rr(int64_t{10}, int64_t{10}),
    label(int64_t{1}),
    mov_rm(int64_t{0}, int64_t{3}, int64_t{8}),
    cmp_rr(int64_t{10}, int64_t{0}),
    jcc("ae", int64_t{9}),
    mov_rm(int64_t{11}, int64_t{3}, int64_t{16}),
    mov_rm(int64_t{9}, int64_t{3}, int64_t{24})
  );
  const auto a1 = xa_asm(
    xa_r4x_vex(
      a0,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{239},
      int64_t{0},
      int64_t{0},
      int64_t{-1}
    ),
    label(int64_t{2}),
    cmp_rr(int64_t{11}, int64_t{9}),
    jcc("ae", int64_t{3}),
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{14}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{32}),
    sub_rr(int64_t{0}, int64_t{1}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{32}),
    imul_rr(int64_t{0}, int64_t{1}),
    add_rr(int64_t{0}, int64_t{10}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{13})
  );
  const auto a2 = xa_r4x_vex(
    xa_r4x_vxmm_mem(a1, nullptr, int64_t{1}, int64_t{0}, int64_t{0}),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{37},
    int64_t{1},
    int64_t{1},
    int64_t{-1}
  );
  const auto a3 = xa_asm(
    a2,
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{0})
  );
  const auto a4 = xa_r4x_vex(
    xa_r4x_vex(
      xa_r4x_vex(
        xa_r4x_vmovq_xr(a3, int64_t{2}, int64_t{0}),
        int64_t{2},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{89},
        int64_t{2},
        int64_t{2},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{40},
      int64_t{1},
      int64_t{2},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{212},
    int64_t{0},
    int64_t{1},
    int64_t{-1}
  );
  const auto a5 = xa_asm(
    a4,
    add_ri(int64_t{11}, int64_t{1}),
    jmp(int64_t{2}),
    label(int64_t{3}),
    vmovdqu_my(int64_t{4}, int64_t{0}, int64_t{0}),
    xor_rr(int64_t{11}, int64_t{11}),
    label(int64_t{4}),
    mov_rr(int64_t{0}, int64_t{11}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{4}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{48}),
    add_rr(int64_t{0}, int64_t{1}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{40}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", int64_t{5}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{56}),
    sar_rcl(int64_t{0}),
    jmp(int64_t{7}),
    label(int64_t{5}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("g", int64_t{6}),
    xor_rr(int64_t{0}, int64_t{0}),
    jmp(int64_t{7}),
    label(int64_t{6}),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{56}),
    div_r(int64_t{1}),
    label(int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    cmovcc("l", int64_t{0}, int64_t{1}),
    mov_ri(int64_t{1}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{255}),
    cmovcc("g", int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{10}),
    add_rr(int64_t{1}, int64_t{11}),
    add_rr(int64_t{1}, int64_t{12}),
    mov_mr8(int64_t{1}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{11}, int64_t{1}),
    cmp_ri(int64_t{11}, int64_t{4}),
    jcc("b", int64_t{4}),
    add_ri(int64_t{10}, int64_t{4}),
    jmp(int64_t{1})
  );
  return al_reverse(xa_asm(
    a5,
    label(int64_t{9}),
    vzeroupper(),
    xor_rr(int64_t{0}, int64_t{0}),
    add_ri(int64_t{4}, int64_t{40}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    ret()
  ));
}

/// Dispatch R4 hand-assembled x86-64 SysV `x64-hw-leaf` routines by name (returns nil if not an R4 leaf).
[[nodiscard]] AlVal xa_x64_r4_media_leaf_ir(auto fname) {
  if (al_equal(fname, "rt_r4_byte_op_hw")) {
    return xa_r4x_byte_op_ir();
  } else if (al_equal(fname, "rt_r4_swizzle4_hw")) {
    return xa_r4x_swizzle4_ir();
  } else if (al_equal(fname, "rt_r4_deinterleave_hw")) {
    return xa_r4x_deinterleave_ir();
  } else if (al_equal(fname, "rt_r4_interleave_hw")) {
    return xa_r4x_interleave_ir();
  } else if (al_equal(fname, "rt_r4_macc_u8_hw")) {
    return xa_r4x_macc_u8_ir();
  } else if (al_equal(fname, "rt_r4_resample_h_hw")) {
    return xa_r4x_resample_h_ir();
  } else if (al_equal(fname, "rt_r4_resample_v16_hw")) {
    return xa_r4x_resample_v16_ir();
  } else if (al_equal(fname, "rt_w1x_eq_bytes_avx_val")) {
    return xa_r4x_eq_bytes_avx_val_ir();
  } else {
    return xa_x64_r5_media_leaf_ir(fname);
  }
}

/// Emit legacy `pclmulqdq dst, src, imm8` (`66 [REX] 0F 3A 44 ModRM imm8`).
// local
[[nodiscard]] AlVal xa_crcx_pclmul(auto acc, auto dst, auto src, auto imm) {
  const auto rex = xa_r4x_rex(dst, src);
  const auto m = xa_r4x_mrm(dst, src);
  return xa_r4x_raw(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, int64_t{58}, int64_t{68}, m, imm); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, int64_t{58}, int64_t{68}, m, imm); })
  );
}

/// Emit 3-byte VEX `vpclmulqdq dst, src1, src2, imm8` (`l = 0` for XMM, `l = 1` for YMM).
// local
[[nodiscard]] AlVal xa_crcx_vpclmul(auto acc, auto l, auto dst, auto src1, auto src2, auto imm) {
  return xa_r4x_vex(acc, int64_t{3}, int64_t{0}, l, src1, int64_t{68}, dst, src2, imm);
}

/// Emit 3-byte VEX `vpxor ymm_dst, ymm_src, [base + disp]` (`base` != rsp/rbp/r12/r13, `-128 <= disp <= 127`).
// local
[[nodiscard]] AlVal xa_crcx_vpxor_ym(auto acc, auto dst, auto src, auto base, auto disp) {
  const auto r_inv = ((dst >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((base >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + int64_t{1});
  const auto b2 = (((int64_t{15} - src) * int64_t{8}) + int64_t{5});
  if (disp == int64_t{0}) {
    return xa_r4x_raw(
      acc,
      al_list(
        int64_t{196},
        b1,
        b2,
        int64_t{239},
        ((al_mod(dst, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8}))
      )
    );
  } else {
    return xa_r4x_raw(
      acc,
      al_list(
        int64_t{196},
        b1,
        b2,
        int64_t{239},
        (int64_t{64} + (al_mod(dst, int64_t{8}) * int64_t{8}) + al_mod(base, int64_t{8})),
        al_mod((disp + int64_t{256}), int64_t{256})
      )
    );
  }
}

/// Emit 3-byte VEX `vptest ymm_a, ymm_b` (`ZF=1` iff `(ymm_a & ymm_b) == 0`; `mmmmm=0F38(2), W=0, L=1, pp=66(1)`).
// local
[[nodiscard]] AlVal xa_r4x_vptest_yy(auto acc, auto a, auto b) {
  return xa_r4x_vex(
    acc,
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{23},
    a,
    b,
    int64_t{-1}
  );
}

/// Emit `rt_w1x_eq_bytes_avx_val(rdi=a, rsi=b, rdx=n >= 64) -> rax=rt_val_t/7` (SysV x86-64 `x64-hw-leaf`).
/// Zero-peel fast entry when `a` is 32B-aligned and `n >= 256` with exact-multiple early exit; otherwise checks head 32B,
/// aligns `a` to 32B, streams 256B/iter memory-fused 8x `vpxor` + `vptest`, then straight-line 128B/64B/32B + final 32B tail.
// local
[[nodiscard]] AlVal xa_r4x_eq_bytes_avx_val_ir() {
  const auto a0 = xa_asm(
    nullptr,
    align16(),
    label("rt_w1x_eq_bytes_avx_val"),
    test_ri(int64_t{7}, int64_t{31}),
    jcc("ne", int64_t{9}),
    cmp_ri(int64_t{2}, int64_t{256}),
    jcc("b", int64_t{9}),
    add_ri(int64_t{7}, int64_t{128}),
    add_ri(int64_t{6}, int64_t{128})
  );
  const auto a1 = xa_asm(
    al_cons(sexp(int64_t{191}), a0),
    label(int64_t{1}),
    vmovdqu_ym(int64_t{1}, int64_t{7}, int64_t{-128})
  );
  const auto a2 = xa_asm(
    xa_crcx_vpxor_ym(a1, int64_t{1}, int64_t{1}, int64_t{6}, int64_t{-128}),
    vmovdqu_ym(int64_t{2}, int64_t{7}, int64_t{-96})
  );
  const auto a3 = xa_asm(
    xa_crcx_vpxor_ym(a2, int64_t{2}, int64_t{2}, int64_t{6}, int64_t{-96}),
    vpor_yyy(int64_t{1}, int64_t{1}, int64_t{2}),
    vmovdqu_ym(int64_t{2}, int64_t{7}, int64_t{-64})
  );
  const auto a4 = xa_asm(
    xa_crcx_vpxor_ym(a3, int64_t{2}, int64_t{2}, int64_t{6}, int64_t{-64}),
    vmovdqu_ym(int64_t{3}, int64_t{7}, int64_t{-32})
  );
  const auto a5 = xa_asm(
    xa_crcx_vpxor_ym(a4, int64_t{3}, int64_t{3}, int64_t{6}, int64_t{-32}),
    vpor_yyy(int64_t{2}, int64_t{2}, int64_t{3}),
    vpor_yyy(int64_t{1}, int64_t{1}, int64_t{2}),
    vmovdqu_ym(int64_t{2}, int64_t{7}, int64_t{0})
  );
  const auto a6 = xa_asm(
    xa_crcx_vpxor_ym(a5, int64_t{2}, int64_t{2}, int64_t{6}, int64_t{0}),
    vmovdqu_ym(int64_t{3}, int64_t{7}, int64_t{32})
  );
  const auto a7 = xa_asm(
    xa_crcx_vpxor_ym(a6, int64_t{3}, int64_t{3}, int64_t{6}, int64_t{32}),
    vpor_yyy(int64_t{2}, int64_t{2}, int64_t{3}),
    vmovdqu_ym(int64_t{3}, int64_t{7}, int64_t{64})
  );
  const auto a8 = xa_asm(
    xa_crcx_vpxor_ym(a7, int64_t{3}, int64_t{3}, int64_t{6}, int64_t{64}),
    vmovdqu_ym(int64_t{4}, int64_t{7}, int64_t{96})
  );
  const auto a9a = xa_asm(
    xa_r4x_vptest_yy(
      xa_asm(
        xa_crcx_vpxor_ym(a8, int64_t{4}, int64_t{4}, int64_t{6}, int64_t{96}),
        vpor_yyy(int64_t{3}, int64_t{3}, int64_t{4}),
        vpor_yyy(int64_t{2}, int64_t{2}, int64_t{3}),
        vpor_yyy(int64_t{1}, int64_t{1}, int64_t{2})
      ),
      int64_t{1},
      int64_t{1}
    ),
    jcc("ne", int64_t{5}),
    add_ri(int64_t{7}, int64_t{256}),
    add_ri(int64_t{6}, int64_t{256}),
    sub_ri(int64_t{2}, int64_t{256}),
    cmp_ri(int64_t{2}, int64_t{256}),
    jcc("ae", int64_t{1}),
    test_rr(int64_t{2}, int64_t{2}),
    jcc("e", int64_t{6}),
    sub_ri(int64_t{7}, int64_t{128}),
    sub_ri(int64_t{6}, int64_t{128}),
    jmp(int64_t{3}),
    label(int64_t{9}),
    vmovdqu_ym(int64_t{1}, int64_t{7}, int64_t{0})
  );
  const auto a9 = xa_asm(
    xa_r4x_vptest_yy(
      xa_crcx_vpxor_ym(a9a, int64_t{1}, int64_t{1}, int64_t{6}, int64_t{0}),
      int64_t{1},
      int64_t{1}
    ),
    jcc("ne", int64_t{5}),
    mov_rr(int64_t{1}, int64_t{7}),
    and_ri(int64_t{1}, int64_t{31}),
    mov_ri(int64_t{10}, int64_t{32}),
    sub_rr(int64_t{10}, int64_t{1}),
    add_rr(int64_t{7}, int64_t{10}),
    add_rr(int64_t{6}, int64_t{10}),
    sub_rr(int64_t{2}, int64_t{10}),
    cmp_ri(int64_t{2}, int64_t{256}),
    jcc("b", int64_t{3}),
    add_ri(int64_t{7}, int64_t{128}),
    add_ri(int64_t{6}, int64_t{128}),
    jmp(int64_t{1}),
    label(int64_t{3}),
    mov_rr(int64_t{8}, int64_t{7}),
    add_rr(int64_t{8}, int64_t{2}),
    sub_ri(int64_t{8}, int64_t{32}),
    mov_rr(int64_t{9}, int64_t{6}),
    add_rr(int64_t{9}, int64_t{2}),
    sub_ri(int64_t{9}, int64_t{32}),
    cmp_ri(int64_t{2}, int64_t{128}),
    jcc("b", int64_t{7}),
    vmovdqu_ym(int64_t{1}, int64_t{7}, int64_t{0})
  );
  const auto a10 = xa_asm(
    xa_crcx_vpxor_ym(a9, int64_t{1}, int64_t{1}, int64_t{6}, int64_t{0}),
    vmovdqu_ym(int64_t{2}, int64_t{7}, int64_t{32})
  );
  const auto a11 = xa_asm(
    xa_crcx_vpxor_ym(a10, int64_t{2}, int64_t{2}, int64_t{6}, int64_t{32}),
    vpor_yyy(int64_t{1}, int64_t{1}, int64_t{2}),
    vmovdqu_ym(int64_t{2}, int64_t{7}, int64_t{64})
  );
  const auto a12 = xa_asm(
    xa_crcx_vpxor_ym(a11, int64_t{2}, int64_t{2}, int64_t{6}, int64_t{64}),
    vmovdqu_ym(int64_t{3}, int64_t{7}, int64_t{96})
  );
  const auto a13 = xa_asm(
    xa_r4x_vptest_yy(
      xa_asm(
        xa_crcx_vpxor_ym(a12, int64_t{3}, int64_t{3}, int64_t{6}, int64_t{96}),
        vpor_yyy(int64_t{2}, int64_t{2}, int64_t{3}),
        vpor_yyy(int64_t{1}, int64_t{1}, int64_t{2})
      ),
      int64_t{1},
      int64_t{1}
    ),
    jcc("ne", int64_t{5}),
    add_ri(int64_t{7}, int64_t{128}),
    add_ri(int64_t{6}, int64_t{128}),
    sub_ri(int64_t{2}, int64_t{128}),
    label(int64_t{7}),
    cmp_ri(int64_t{2}, int64_t{64}),
    jcc("b", int64_t{8}),
    vmovdqu_ym(int64_t{1}, int64_t{7}, int64_t{0})
  );
  const auto a14 = xa_asm(
    xa_crcx_vpxor_ym(a13, int64_t{1}, int64_t{1}, int64_t{6}, int64_t{0}),
    vmovdqu_ym(int64_t{2}, int64_t{7}, int64_t{32})
  );
  const auto a15 = xa_asm(
    xa_r4x_vptest_yy(
      xa_asm(
        xa_crcx_vpxor_ym(a14, int64_t{2}, int64_t{2}, int64_t{6}, int64_t{32}),
        vpor_yyy(int64_t{1}, int64_t{1}, int64_t{2})
      ),
      int64_t{1},
      int64_t{1}
    ),
    jcc("ne", int64_t{5}),
    add_ri(int64_t{7}, int64_t{64}),
    add_ri(int64_t{6}, int64_t{64}),
    sub_ri(int64_t{2}, int64_t{64}),
    label(int64_t{8}),
    cmp_ri(int64_t{2}, int64_t{32}),
    jcc("b", int64_t{4}),
    vmovdqu_ym(int64_t{1}, int64_t{7}, int64_t{0})
  );
  const auto aa = xa_asm(
    xa_r4x_vptest_yy(
      xa_crcx_vpxor_ym(a15, int64_t{1}, int64_t{1}, int64_t{6}, int64_t{0}),
      int64_t{1},
      int64_t{1}
    ),
    jcc("ne", int64_t{5}),
    sub_ri(int64_t{2}, int64_t{32}),
    label(int64_t{4}),
    test_rr(int64_t{2}, int64_t{2}),
    jcc("e", int64_t{6}),
    vmovdqu_ym(int64_t{1}, int64_t{8}, int64_t{0})
  );
  const auto ab = xa_asm(
    xa_r4x_vptest_yy(
      xa_crcx_vpxor_ym(aa, int64_t{1}, int64_t{1}, int64_t{9}, int64_t{0}),
      int64_t{1},
      int64_t{1}
    ),
    jcc("ne", int64_t{5}),
    label(int64_t{6}),
    vzeroupper(),
    mov_rrip(int64_t{0}, "rt_val_t"),
    mov_gsi64(int64_t{224}, int64_t{0}),
    ret(),
    label(int64_t{5}),
    vzeroupper(),
    mov_ri(int64_t{0}, int64_t{7}),
    mov_gsi64(int64_t{224}, int64_t{0}),
    ret()
  );
  return al_reverse(ab);
}

/// Load 128-bit `{lo64, hi64}` into legacy `xmm` via pure GPR moves + `punpcklqdq` (zero STLF; clobbers r9, tmp).
// local
[[nodiscard]] AlVal xa_crcx_load_xmm_q(auto acc, auto xmm, auto tmp, auto lo64, auto hi64) {
  return xa_asm(
    acc,
    mov_ri(int64_t{9}, lo64),
    movq_xr(xmm, int64_t{9}),
    mov_ri(int64_t{9}, hi64),
    movq_xr(tmp, int64_t{9}),
    punpcklqdq_xx(xmm, tmp)
  );
}

/// Broadcast 128-bit `{lo64, hi64}` into both lanes of `ymm` via VEX `vmovq` + `vpunpcklqdq` + `vinserti128` (clobbers r9, tmp).
// local
[[nodiscard]] AlVal xa_crcx_load_ymm_bcast(auto acc, auto ymm, auto tmp, auto lo64, auto hi64) {
  const auto a0 = xa_r4x_vmovq_xr(xa_asm(acc, mov_ri(int64_t{9}, lo64)), ymm, int64_t{9});
  const auto a1 = xa_r4x_vmovq_xr(xa_asm(a0, mov_ri(int64_t{9}, hi64)), tmp, int64_t{9});
  const auto a2 = xa_r4x_vex(
    a1,
    int64_t{1},
    int64_t{0},
    int64_t{0},
    ymm,
    int64_t{108},
    ymm,
    tmp,
    int64_t{-1}
  );
  return xa_r4x_vex(
    a2,
    int64_t{3},
    int64_t{0},
    int64_t{1},
    ymm,
    int64_t{56},
    ymm,
    ymm,
    int64_t{1}
  );
}

/// Fold legacy XMM `reg` by `key` (`[k_lo, k_hi]`) and XOR with `[rsi + off]` (clobbers xmm4, xmm7).
// local
[[nodiscard]] AlVal xa_crcx_sse_fold_mem(auto acc, auto reg, auto key, auto off) {
  const auto a0 = xa_asm(acc, movdqa_xx(int64_t{4}, reg));
  const auto a1 = xa_crcx_pclmul(xa_crcx_pclmul(a0, reg, key, int64_t{0}), int64_t{4}, key, int64_t{17});
  return xa_asm(
    a1,
    movdqu_xm(int64_t{7}, int64_t{6}, off),
    pxor_xx(reg, int64_t{4}),
    pxor_xx(reg, int64_t{7})
  );
}

/// Fold two independent 256-bit YMM accumulators (`r0`, `r1`) by `key` (`ymm5`) and XOR with `[rsi + o0/o1]`.
// local
[[nodiscard]] AlVal xa_crcx_vfold2_mem(auto acc, auto r0, auto r1, auto o0, auto o1) {
  const auto a0 = xa_crcx_vpclmul(
    xa_crcx_vpclmul(acc, int64_t{1}, int64_t{4}, r0, int64_t{5}, int64_t{0}),
    int64_t{1},
    r0,
    r0,
    int64_t{5},
    int64_t{17}
  );
  const auto a1 = xa_crcx_vpclmul(
    xa_crcx_vpclmul(a0, int64_t{1}, int64_t{6}, r1, int64_t{5}, int64_t{0}),
    int64_t{1},
    r1,
    r1,
    int64_t{5},
    int64_t{17}
  );
  const auto a2 = xa_asm(a1, vpxor_yyy(r0, r0, int64_t{4}), vpxor_yyy(r1, r1, int64_t{6}));
  return xa_crcx_vpxor_ym(xa_crcx_vpxor_ym(a2, r0, r0, int64_t{6}, o0), r1, r1, int64_t{6}, o1);
}

/// Emit the 256-bit AVX2 + VPCLMULQDQ path (`label 1` entry when `len >= 128`, gated on bit 4 of `rcx`).
/// Runs 128 B/iter 4-YMM fold, 64B->32B->16B tree-fold, 32 B/iter tail, `vzeroupper`, then jumps to `label 3`.
// local
[[nodiscard]] AlVal xa_crcx_vpclmul_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label(int64_t{1}),
    test_ri(int64_t{1}, int64_t{16}),
    jcc("e", int64_t{6}),
    vmovdqu_ym(int64_t{0}, int64_t{6}, int64_t{0}),
    vmovdqu_ym(int64_t{1}, int64_t{6}, int64_t{32}),
    vmovdqu_ym(int64_t{2}, int64_t{6}, int64_t{64}),
    vmovdqu_ym(int64_t{3}, int64_t{6}, int64_t{96})
  );
  const auto a1 = xa_asm(
    xa_r4x_vmovq_xr(a0, int64_t{4}, int64_t{0}),
    vpxor_yyy(int64_t{0}, int64_t{0}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{128}),
    sub_ri(int64_t{2}, int64_t{128}),
    cmp_ri(int64_t{2}, int64_t{128}),
    jcc("b", int64_t{2})
  );
  const auto a2 = xa_asm(
    xa_crcx_load_ymm_bcast(
      a1,
      int64_t{5},
      int64_t{6},
      int64_t{8196649842LL},
      int64_t{5544863872LL}
    ),
    label(int64_t{11})
  );
  const auto a3 = xa_asm(
    xa_crcx_vfold2_mem(
      xa_crcx_vfold2_mem(a2, int64_t{0}, int64_t{1}, int64_t{0}, int64_t{32}),
      int64_t{2},
      int64_t{3},
      int64_t{64},
      int64_t{96}
    ),
    add_ri(int64_t{6}, int64_t{128}),
    sub_ri(int64_t{2}, int64_t{128}),
    cmp_ri(int64_t{2}, int64_t{128}),
    jcc("ae", int64_t{11}),
    label(int64_t{2})
  );
  const auto a4 = xa_crcx_load_ymm_bcast(
    a3,
    int64_t{5},
    int64_t{6},
    int64_t{5708721108LL},
    int64_t{7631803798LL}
  );
  const auto a5 = xa_crcx_vpclmul(
    xa_crcx_vpclmul(
      xa_crcx_vpclmul(
        xa_crcx_vpclmul(a4, int64_t{1}, int64_t{4}, int64_t{0}, int64_t{5}, int64_t{0}),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{5},
        int64_t{17}
      ),
      int64_t{1},
      int64_t{6},
      int64_t{1},
      int64_t{5},
      int64_t{0}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{5},
    int64_t{17}
  );
  const auto a6 = xa_asm(
    a5,
    vpxor_yyy(int64_t{2}, int64_t{2}, int64_t{4}),
    vpxor_yyy(int64_t{2}, int64_t{2}, int64_t{0}),
    vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{6}),
    vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{1})
  );
  const auto a7 = xa_crcx_load_ymm_bcast(
    a6,
    int64_t{5},
    int64_t{6},
    int64_t{4057597354LL},
    int64_t{5810447206LL}
  );
  const auto a8 = xa_asm(
    xa_crcx_vpclmul(
      xa_crcx_vpclmul(a7, int64_t{1}, int64_t{4}, int64_t{2}, int64_t{5}, int64_t{0}),
      int64_t{1},
      int64_t{2},
      int64_t{2},
      int64_t{5},
      int64_t{17}
    ),
    vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{4}),
    vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{2}),
    label(int64_t{12}),
    cmp_ri(int64_t{2}, int64_t{32}),
    jcc("b", int64_t{13})
  );
  const auto a9 = xa_asm(
    xa_crcx_vpxor_ym(
      xa_asm(
        xa_crcx_vpclmul(
          xa_crcx_vpclmul(a8, int64_t{1}, int64_t{4}, int64_t{3}, int64_t{5}, int64_t{0}),
          int64_t{1},
          int64_t{3},
          int64_t{3},
          int64_t{5},
          int64_t{17}
        ),
        vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{4})
      ),
      int64_t{3},
      int64_t{3},
      int64_t{6},
      int64_t{0}
    ),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{2}, int64_t{32}),
    jmp(int64_t{12}),
    label(int64_t{13})
  );
  const auto a10 = xa_r4x_vex(
    a9,
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{57},
    int64_t{3},
    int64_t{0},
    int64_t{1}
  );
  const auto a11 = xa_r4x_vex(
    xa_r4x_vmovq_xr(
      xa_asm(
        xa_r4x_vmovq_xr(
          xa_asm(a10, mov_ri(int64_t{9}, int64_t{6259578832LL})),
          int64_t{6},
          int64_t{9}
        ),
        mov_ri(int64_t{9}, int64_t{3433693342LL})
      ),
      int64_t{7},
      int64_t{9}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{6},
    int64_t{108},
    int64_t{6},
    int64_t{7},
    int64_t{-1}
  );
  const auto a12 = xa_crcx_vpclmul(
    xa_crcx_vpclmul(a11, int64_t{0}, int64_t{4}, int64_t{3}, int64_t{6}, int64_t{0}),
    int64_t{0},
    int64_t{3},
    int64_t{3},
    int64_t{6},
    int64_t{17}
  );
  return xa_asm(
    xa_r4x_vex(
      xa_r4x_vex(
        a12,
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{3},
        int64_t{239},
        int64_t{3},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{3},
      int64_t{239},
      int64_t{3},
      int64_t{0},
      int64_t{-1}
    ),
    vzeroupper(),
    jmp(int64_t{3})
  );
}

/// Emit the 4-way 64B SSE PCLMULQDQ path (`label 6` entry for 64..127 B or non-VPCLMULQDQ CPUs >= 128 B).
/// Uses a 2-step parallel tree-fold (xmm0->xmm2, xmm1->xmm3 by k256; xmm2->xmm3 by k128), then jumps to `label 3`.
// local
[[nodiscard]] AlVal xa_crcx_sse64_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label(int64_t{6}),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{6}, int64_t{16}),
    movdqu_xm(int64_t{2}, int64_t{6}, int64_t{32}),
    movdqu_xm(int64_t{3}, int64_t{6}, int64_t{48}),
    movq_xr(int64_t{4}, int64_t{0}),
    pxor_xx(int64_t{0}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{64}),
    sub_ri(int64_t{2}, int64_t{64}),
    cmp_ri(int64_t{2}, int64_t{64}),
    jcc("b", int64_t{8})
  );
  const auto a1 = xa_asm(
    xa_crcx_load_xmm_q(
      a0,
      int64_t{5},
      int64_t{6},
      int64_t{5708721108LL},
      int64_t{7631803798LL}
    ),
    label(int64_t{7})
  );
  const auto a2 = xa_crcx_sse_fold_mem(
    xa_crcx_sse_fold_mem(
      xa_crcx_sse_fold_mem(
        xa_crcx_sse_fold_mem(a1, int64_t{0}, int64_t{5}, int64_t{0}),
        int64_t{1},
        int64_t{5},
        int64_t{16}
      ),
      int64_t{2},
      int64_t{5},
      int64_t{32}
    ),
    int64_t{3},
    int64_t{5},
    int64_t{48}
  );
  const auto a3 = xa_crcx_load_xmm_q(
    xa_asm(
      a2,
      add_ri(int64_t{6}, int64_t{64}),
      sub_ri(int64_t{2}, int64_t{64}),
      cmp_ri(int64_t{2}, int64_t{64}),
      jcc("ae", int64_t{7}),
      label(int64_t{8})
    ),
    int64_t{5},
    int64_t{7},
    int64_t{4057597354LL},
    int64_t{5810447206LL}
  );
  const auto a4 = xa_crcx_pclmul(
    xa_crcx_pclmul(
      xa_asm(a3, movdqa_xx(int64_t{4}, int64_t{0})),
      int64_t{0},
      int64_t{5},
      int64_t{0}
    ),
    int64_t{4},
    int64_t{5},
    int64_t{17}
  );
  const auto a5 = xa_crcx_pclmul(
    xa_crcx_pclmul(
      xa_asm(a4, movdqa_xx(int64_t{7}, int64_t{1})),
      int64_t{1},
      int64_t{5},
      int64_t{0}
    ),
    int64_t{7},
    int64_t{5},
    int64_t{17}
  );
  const auto a6 = xa_crcx_load_xmm_q(
    xa_asm(
      a5,
      pxor_xx(int64_t{2}, int64_t{0}),
      pxor_xx(int64_t{2}, int64_t{4}),
      pxor_xx(int64_t{3}, int64_t{1}),
      pxor_xx(int64_t{3}, int64_t{7})
    ),
    int64_t{6},
    int64_t{7},
    int64_t{6259578832LL},
    int64_t{3433693342LL}
  );
  const auto a7 = xa_crcx_pclmul(
    xa_crcx_pclmul(
      xa_asm(a6, movdqa_xx(int64_t{4}, int64_t{2})),
      int64_t{2},
      int64_t{6},
      int64_t{0}
    ),
    int64_t{4},
    int64_t{6},
    int64_t{17}
  );
  return xa_asm(
    a7,
    pxor_xx(int64_t{3}, int64_t{2}),
    pxor_xx(int64_t{3}, int64_t{4}),
    jmp(int64_t{3})
  );
}

/// Emit shared 16B fold loop (`label 3`), zero-memory overlapping pshufb tail (`label 4`), and Barrett (`label 5`).
/// Expects `xmm3` = 128-bit folded state, `xmm6` = k128, `rsi` = remaining ptr, `rdx` = remaining len (`0..63`).
// local
[[nodiscard]] AlVal xa_crcx_tail_barrett_onto(auto acc) {
  const auto a0 = xa_asm(
    xa_crcx_sse_fold_mem(
      xa_asm(acc, label(int64_t{3}), cmp_ri(int64_t{2}, int64_t{16}), jcc("b", int64_t{4})),
      int64_t{3},
      int64_t{6},
      int64_t{0}
    ),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{2}, int64_t{16}),
    jmp(int64_t{3}),
    label(int64_t{4}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", int64_t{5}),
    mov_rr(int64_t{9}, int64_t{6}),
    add_rr(int64_t{9}, int64_t{2}),
    sub_ri(int64_t{9}, int64_t{16}),
    movdqu_xm(int64_t{7}, int64_t{9}, int64_t{0})
  );
  const auto a1 = xa_crcx_load_xmm_q(
    a0,
    int64_t{5},
    int64_t{4},
    int64_t{506097522914230528LL},
    int64_t{1084818905618843912LL}
  );
  const auto a2 = xa_asm(
    a1,
    mov_rr(int64_t{9}, int64_t{2}),
    add_ri(int64_t{9}, int64_t{112}),
    movq_xr(int64_t{4}, int64_t{9}),
    pxor_xx(int64_t{0}, int64_t{0}),
    pshufb_xx(int64_t{4}, int64_t{0}),
    paddb_xx(int64_t{5}, int64_t{4}),
    mov_ri(int64_t{9}, int64_t{2155905152LL}),
    movq_xr(int64_t{1}, int64_t{9}),
    pshufd_xxi(int64_t{1}, int64_t{1}, int64_t{0}),
    pxor_xx(int64_t{1}, int64_t{5}),
    movdqa_xx(int64_t{2}, int64_t{3}),
    pshufb_xx(int64_t{2}, int64_t{1}),
    pshufb_xx(int64_t{3}, int64_t{5}),
    pcmpgtb_xx(int64_t{0}, int64_t{1}),
    pandn_xx(int64_t{0}, int64_t{7}),
    pxor_xx(int64_t{3}, int64_t{0}),
    movdqa_xx(int64_t{4}, int64_t{2})
  );
  const auto a3 = xa_asm(
    xa_crcx_pclmul(
      xa_crcx_pclmul(a2, int64_t{2}, int64_t{6}, int64_t{0}),
      int64_t{4},
      int64_t{6},
      int64_t{17}
    ),
    pxor_xx(int64_t{3}, int64_t{2}),
    pxor_xx(int64_t{3}, int64_t{4}),
    label(int64_t{5}),
    movdqa_xx(int64_t{4}, int64_t{3})
  );
  const auto a4 = xa_asm(
    xa_crcx_pclmul(
      xa_r4x_sse_imm(a3, int64_t{115}, int64_t{3}, int64_t{4}, int64_t{8}),
      int64_t{3},
      int64_t{6},
      int64_t{16}
    ),
    pxor_xx(int64_t{3}, int64_t{4}),
    movq_xr(int64_t{7}, int64_t{8}),
    mov_ri(int64_t{9}, int64_t{5969371428LL}),
    movq_xr(int64_t{5}, int64_t{9}),
    movdqa_xx(int64_t{4}, int64_t{3})
  );
  const auto a5 = xa_asm(
    xa_crcx_pclmul(
      xa_r4x_sse2(
        xa_r4x_sse_imm(a4, int64_t{115}, int64_t{3}, int64_t{4}, int64_t{4}),
        int64_t{219},
        int64_t{3},
        int64_t{7}
      ),
      int64_t{3},
      int64_t{5},
      int64_t{0}
    ),
    pxor_xx(int64_t{3}, int64_t{4})
  );
  const auto a6 = xa_crcx_load_xmm_q(
    a5,
    int64_t{5},
    int64_t{4},
    int64_t{8439010881LL},
    int64_t{7976584769LL}
  );
  const auto a7 = xa_crcx_pclmul(
    xa_r4x_sse2(
      xa_crcx_pclmul(
        xa_r4x_sse2(
          xa_asm(a6, movdqa_xx(int64_t{4}, int64_t{3})),
          int64_t{219},
          int64_t{3},
          int64_t{7}
        ),
        int64_t{3},
        int64_t{5},
        int64_t{0}
      ),
      int64_t{219},
      int64_t{3},
      int64_t{7}
    ),
    int64_t{3},
    int64_t{5},
    int64_t{16}
  );
  return xa_asm(
    a7,
    pxor_xx(int64_t{3}, int64_t{4}),
    movq_rx(int64_t{0}, int64_t{3}),
    shr_ri(int64_t{0}, int64_t{32}),
    xor_rr(int64_t{0}, int64_t{8}),
    ret()
  );
}

/// Emit the parallel 48..63 B 2-way SSE PCLMULQDQ path (`label 9`): folds block0 by k256 and block1 by k128
/// into block2 in one latency step, then jumps straight to `label 4` (`0 <= rem <= 15`).
// local
[[nodiscard]] AlVal xa_crcx_sse48_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label(int64_t{9}),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{6}, int64_t{16}),
    movdqu_xm(int64_t{3}, int64_t{6}, int64_t{32}),
    movq_xr(int64_t{4}, int64_t{0}),
    pxor_xx(int64_t{0}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{48}),
    sub_ri(int64_t{2}, int64_t{48})
  );
  const auto a1 = xa_crcx_load_xmm_q(
    a0,
    int64_t{5},
    int64_t{7},
    int64_t{4057597354LL},
    int64_t{5810447206LL}
  );
  const auto a2 = xa_crcx_load_xmm_q(
    a1,
    int64_t{6},
    int64_t{7},
    int64_t{6259578832LL},
    int64_t{3433693342LL}
  );
  const auto a3 = xa_crcx_pclmul(
    xa_crcx_pclmul(
      xa_asm(a2, movdqa_xx(int64_t{4}, int64_t{0})),
      int64_t{0},
      int64_t{5},
      int64_t{0}
    ),
    int64_t{4},
    int64_t{5},
    int64_t{17}
  );
  const auto a4 = xa_crcx_pclmul(
    xa_crcx_pclmul(
      xa_asm(a3, movdqa_xx(int64_t{7}, int64_t{1})),
      int64_t{1},
      int64_t{6},
      int64_t{0}
    ),
    int64_t{7},
    int64_t{6},
    int64_t{17}
  );
  return xa_asm(
    a4,
    pxor_xx(int64_t{3}, int64_t{0}),
    pxor_xx(int64_t{3}, int64_t{4}),
    pxor_xx(int64_t{3}, int64_t{1}),
    pxor_xx(int64_t{3}, int64_t{7}),
    jmp(int64_t{4})
  );
}

/// Emit 256-bit AVX2+VPCLMULQDQ (`len >= 128`, gated on bit 2 of `rt_has_sse42`) and 128-bit SSE4.2+PCLMULQDQ
/// (`len >= 64`, gated on bit 1 of `rt_has_sse42`) Castagnoli CRC32C folding paths for `rt_crc32c_hw`.
/// Expects `rax` = zero-extended `~seed`, `rsi` = ptr, `rdx` = len, `r10` = `rt_has_sse42`; folds into `xmm3` and
/// reduces those 16 bytes via two `crc32q` instructions before falling into `.Lrt_crc32c_hw_1w`.
[[nodiscard]] AlVal xa_rt_crc32c_fast_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    cmp_ri(int64_t{2}, int64_t{64}),
    jcc("b", ".Lrt_crc32c_hw_1w"),
    mov_rrip(int64_t{10}, "rt_has_sse42"),
    cmp_ri(int64_t{2}, int64_t{128}),
    jcc("b", ".Lrt_crc32c_hw_chk_sse"),
    test_ri(int64_t{10}, int64_t{4}),
    jcc("e", ".Lrt_crc32c_hw_chk_sse"),
    vmovdqu_ym(int64_t{0}, int64_t{6}, int64_t{0}),
    vmovdqu_ym(int64_t{1}, int64_t{6}, int64_t{32}),
    vmovdqu_ym(int64_t{2}, int64_t{6}, int64_t{64}),
    vmovdqu_ym(int64_t{3}, int64_t{6}, int64_t{96})
  );
  const auto a1 = xa_asm(
    xa_r4x_vmovq_xr(a0, int64_t{4}, int64_t{0}),
    vpxor_yyy(int64_t{0}, int64_t{0}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{128}),
    sub_ri(int64_t{2}, int64_t{128}),
    cmp_ri(int64_t{2}, int64_t{128}),
    jcc("b", ".Lrt_crc32c_vp_f64")
  );
  const auto a2 = xa_asm(
    xa_crcx_load_ymm_bcast(
      a1,
      int64_t{5},
      int64_t{6},
      int64_t{1771228834},
      int64_t{221995154}
    ),
    label(".Lrt_crc32c_vp_lp")
  );
  const auto a3 = xa_asm(
    xa_crcx_vfold2_mem(
      xa_crcx_vfold2_mem(a2, int64_t{0}, int64_t{1}, int64_t{0}, int64_t{32}),
      int64_t{2},
      int64_t{3},
      int64_t{64},
      int64_t{96}
    ),
    add_ri(int64_t{6}, int64_t{128}),
    sub_ri(int64_t{2}, int64_t{128}),
    cmp_ri(int64_t{2}, int64_t{128}),
    jcc("ae", ".Lrt_crc32c_vp_lp"),
    label(".Lrt_crc32c_vp_f64")
  );
  const auto a4 = xa_crcx_load_ymm_bcast(
    a3,
    int64_t{5},
    int64_t{6},
    int64_t{1947135746},
    int64_t{2655706616LL}
  );
  const auto a5 = xa_crcx_vpclmul(
    xa_crcx_vpclmul(
      xa_crcx_vpclmul(
        xa_crcx_vpclmul(a4, int64_t{1}, int64_t{4}, int64_t{0}, int64_t{5}, int64_t{0}),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{5},
        int64_t{17}
      ),
      int64_t{1},
      int64_t{6},
      int64_t{1},
      int64_t{5},
      int64_t{0}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{5},
    int64_t{17}
  );
  const auto a6 = xa_asm(
    a5,
    vpxor_yyy(int64_t{2}, int64_t{2}, int64_t{4}),
    vpxor_yyy(int64_t{2}, int64_t{2}, int64_t{0}),
    vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{6}),
    vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{1})
  );
  const auto a7 = xa_crcx_load_ymm_bcast(
    a6,
    int64_t{5},
    int64_t{6},
    int64_t{5239383610LL},
    int64_t{3125789326LL}
  );
  const auto a8 = xa_asm(
    xa_crcx_vpclmul(
      xa_crcx_vpclmul(a7, int64_t{1}, int64_t{4}, int64_t{2}, int64_t{5}, int64_t{0}),
      int64_t{1},
      int64_t{2},
      int64_t{2},
      int64_t{5},
      int64_t{17}
    ),
    vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{4}),
    vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{2}),
    label(".Lrt_crc32c_vp_32"),
    cmp_ri(int64_t{2}, int64_t{32}),
    jcc("b", ".Lrt_crc32c_vp_16")
  );
  const auto a9 = xa_asm(
    xa_crcx_vpxor_ym(
      xa_asm(
        xa_crcx_vpclmul(
          xa_crcx_vpclmul(a8, int64_t{1}, int64_t{4}, int64_t{3}, int64_t{5}, int64_t{0}),
          int64_t{1},
          int64_t{3},
          int64_t{3},
          int64_t{5},
          int64_t{17}
        ),
        vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{4})
      ),
      int64_t{3},
      int64_t{3},
      int64_t{6},
      int64_t{0}
    ),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{2}, int64_t{32}),
    jmp(".Lrt_crc32c_vp_32"),
    label(".Lrt_crc32c_vp_16")
  );
  const auto a10 = xa_r4x_vex(
    a9,
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{57},
    int64_t{3},
    int64_t{0},
    int64_t{1}
  );
  const auto a11 = xa_r4x_vex(
    xa_r4x_vmovq_xr(
      xa_asm(
        xa_r4x_vmovq_xr(
          xa_asm(a10, mov_ri(int64_t{9}, int64_t{4060876286LL})),
          int64_t{6},
          int64_t{9}
        ),
        mov_ri(int64_t{9}, int64_t{5583670230LL})
      ),
      int64_t{7},
      int64_t{9}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{6},
    int64_t{108},
    int64_t{6},
    int64_t{7},
    int64_t{-1}
  );
  const auto a12 = xa_crcx_vpclmul(
    xa_crcx_vpclmul(a11, int64_t{0}, int64_t{4}, int64_t{3}, int64_t{6}, int64_t{0}),
    int64_t{0},
    int64_t{3},
    int64_t{3},
    int64_t{6},
    int64_t{17}
  );
  const auto a13 = xa_asm(
    xa_r4x_vex(
      xa_r4x_vex(
        a12,
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{3},
        int64_t{239},
        int64_t{3},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{3},
      int64_t{239},
      int64_t{3},
      int64_t{0},
      int64_t{-1}
    ),
    vzeroupper(),
    jmp(".Lrt_crc32c_hw_fin16"),
    label(".Lrt_crc32c_hw_chk_sse"),
    test_ri(int64_t{10}, int64_t{2}),
    jcc("e", ".Lrt_crc32c_hw_1w"),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{6}, int64_t{16}),
    movdqu_xm(int64_t{2}, int64_t{6}, int64_t{32}),
    movdqu_xm(int64_t{3}, int64_t{6}, int64_t{48}),
    movq_xr(int64_t{4}, int64_t{0}),
    pxor_xx(int64_t{0}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{64}),
    sub_ri(int64_t{2}, int64_t{64}),
    cmp_ri(int64_t{2}, int64_t{64}),
    jcc("b", ".Lrt_crc32c_sse_f32")
  );
  const auto a14 = xa_asm(
    xa_crcx_load_xmm_q(
      a13,
      int64_t{5},
      int64_t{6},
      int64_t{1947135746},
      int64_t{2655706616LL}
    ),
    label(".Lrt_crc32c_sse_lp")
  );
  const auto a15 = xa_crcx_sse_fold_mem(
    xa_crcx_sse_fold_mem(
      xa_crcx_sse_fold_mem(
        xa_crcx_sse_fold_mem(a14, int64_t{0}, int64_t{5}, int64_t{0}),
        int64_t{1},
        int64_t{5},
        int64_t{16}
      ),
      int64_t{2},
      int64_t{5},
      int64_t{32}
    ),
    int64_t{3},
    int64_t{5},
    int64_t{48}
  );
  const auto a16 = xa_crcx_load_xmm_q(
    xa_asm(
      a15,
      add_ri(int64_t{6}, int64_t{64}),
      sub_ri(int64_t{2}, int64_t{64}),
      cmp_ri(int64_t{2}, int64_t{64}),
      jcc("ae", ".Lrt_crc32c_sse_lp"),
      label(".Lrt_crc32c_sse_f32")
    ),
    int64_t{5},
    int64_t{7},
    int64_t{5239383610LL},
    int64_t{3125789326LL}
  );
  const auto a17 = xa_crcx_pclmul(
    xa_crcx_pclmul(
      xa_asm(a16, movdqa_xx(int64_t{4}, int64_t{0})),
      int64_t{0},
      int64_t{5},
      int64_t{0}
    ),
    int64_t{4},
    int64_t{5},
    int64_t{17}
  );
  const auto a18 = xa_crcx_pclmul(
    xa_crcx_pclmul(
      xa_asm(a17, movdqa_xx(int64_t{7}, int64_t{1})),
      int64_t{1},
      int64_t{5},
      int64_t{0}
    ),
    int64_t{7},
    int64_t{5},
    int64_t{17}
  );
  const auto a19 = xa_crcx_load_xmm_q(
    xa_asm(
      a18,
      pxor_xx(int64_t{2}, int64_t{0}),
      pxor_xx(int64_t{2}, int64_t{4}),
      pxor_xx(int64_t{3}, int64_t{1}),
      pxor_xx(int64_t{3}, int64_t{7})
    ),
    int64_t{6},
    int64_t{7},
    int64_t{4060876286LL},
    int64_t{5583670230LL}
  );
  const auto a20 = xa_crcx_pclmul(
    xa_crcx_pclmul(
      xa_asm(a19, movdqa_xx(int64_t{4}, int64_t{2})),
      int64_t{2},
      int64_t{6},
      int64_t{0}
    ),
    int64_t{4},
    int64_t{6},
    int64_t{17}
  );
  const auto a21 = xa_asm(
    a20,
    pxor_xx(int64_t{3}, int64_t{2}),
    pxor_xx(int64_t{3}, int64_t{4}),
    label(".Lrt_crc32c_hw_fin16"),
    movq_rx(int64_t{10}, int64_t{3})
  );
  const auto a22 = xa_asm(
    xa_r4x_sse_imm(a21, int64_t{115}, int64_t{3}, int64_t{3}, int64_t{8}),
    movq_rx(int64_t{11}, int64_t{3}),
    xor_rr(int64_t{0}, int64_t{0})
  );
  return xa_r4x_raw(
    a22,
    al_list(
      int64_t{242},
      int64_t{73},
      int64_t{15},
      int64_t{56},
      int64_t{241},
      int64_t{194},
      int64_t{242},
      int64_t{73},
      int64_t{15},
      int64_t{56},
      int64_t{241},
      int64_t{195}
    )
  );
}

/// Emit frameless `rt_crc32_ieee_hw(rdi=seed_u32, rsi=ptr, rdx=len, rcx=flags) -> rax=crc_u32` (`len >= 16`).
/// 16..47 B uses 16B PCLMULQDQ + pshufb tail; 48..63 B uses parallel 2-way fold; >= 64 B uses 4-way SSE64;
/// >= 128 B uses 256-bit AVX2 VPCLMULQDQ (128 B/iter + tree-fold + vzeroupper) when bit 4 of `flags` is set.
[[nodiscard]] AlVal xa_x64_crc32_ieee_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_crc32_ieee_hw"),
    mov_rr32(int64_t{0}, int64_t{7}),
    mov_ri(int64_t{8}, int64_t{4294967295LL}),
    xor_rr(int64_t{0}, int64_t{8}),
    cmp_ri(int64_t{2}, int64_t{128}),
    jcc("ae", int64_t{1}),
    cmp_ri(int64_t{2}, int64_t{64}),
    jcc("ae", int64_t{6}),
    cmp_ri(int64_t{2}, int64_t{48}),
    jcc("ae", int64_t{9}),
    movdqu_xm(int64_t{3}, int64_t{6}, int64_t{0}),
    movq_xr(int64_t{4}, int64_t{0}),
    pxor_xx(int64_t{3}, int64_t{4}),
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{2}, int64_t{16})
  );
  [[maybe_unused]] const auto _x_th_1 = xa_crcx_load_xmm_q(
    a0,
    int64_t{6},
    int64_t{7},
    int64_t{6259578832LL},
    int64_t{3433693342LL}
  );
  [[maybe_unused]] const auto _x_th_2 = xa_crcx_tail_barrett_onto(_x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_crcx_sse48_onto(_x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_crcx_sse64_onto(_x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_crcx_vpclmul_onto(_x_th_4);
  return al_reverse(_x_th_5);
}

/// Inline VP8L color-cache insert for pixel in rdi(7): if cc_size([rsp+56]) != 0, cc[hash(v, cb)] = v.
/// Clobbers rax(0), rcx(1), r11(11). `imul eax, edi, 0x1e35a7bd` = `(105 199 189 167 53 30)`.
// local
[[nodiscard]] AlVal xa_r5w_cc_upd(auto acc, auto lbl_skip) {
  return xa_asm(
    xa_r4x_raw(
      xa_asm(
        acc,
        mov_rm(int64_t{0}, int64_t{4}, int64_t{56}),
        cmp_ri(int64_t{0}, int64_t{0}),
        jcc("e", lbl_skip)
      ),
      sexp(int64_t{105}, int64_t{199}, int64_t{189}, int64_t{167}, int64_t{53}, int64_t{30})
    ),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{48}),
    shr_rcl(int64_t{0}),
    shl_ri(int64_t{0}, int64_t{2}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{40}),
    add_rr(int64_t{11}, int64_t{0}),
    mov_mr32(int64_t{11}, int64_t{0}, int64_t{7}),
    label(lbl_skip)
  );
}

/// Inline loop header: exit to Lr5w_next_tile if r14 >= tile_end; refill r12/r13 to 56..63b if r13 < 49.
// local
[[nodiscard]] AlVal xa_r5w_lp_hdr(auto acc, auto lbl_lp, auto lbl_go) {
  return xa_asm(
    acc,
    label(lbl_lp),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{24}),
    cmp_rr(int64_t{14}, int64_t{0}),
    jcc("ae", "Lr5w_next_tile"),
    cmp_ri(int64_t{13}, int64_t{49}),
    jcc("ae", lbl_go),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{16}),
    cmp_rr(int64_t{3}, int64_t{0}),
    jcc("a", "Lr5w_plain"),
    mov_rm(int64_t{6}, int64_t{3}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{13}),
    shl_rcl(int64_t{6}),
    or_rr(int64_t{12}, int64_t{6}),
    mov_ri(int64_t{1}, int64_t{63}),
    sub_rr(int64_t{1}, int64_t{13}),
    shr_ri(int64_t{1}, int64_t{3}),
    add_rr(int64_t{3}, int64_t{1}),
    or_ri(int64_t{13}, int64_t{56}),
    label(lbl_go)
  );
}

/// Inline secondary lookup when primary entry in `reg` has len==15 (`is-b=t` for B/BA with len in bits 8..11).
/// Reads bit-word from `wreg`, resolves `reg = sec_pool[idx + ((wreg >> 10) & ((1<<sb)-1))]`, or jumps to Lr5w_sec if OOB/0.
/// Clobbers rax(0), rcx(1), r11(11).
// local
[[nodiscard]] AlVal xa_r5w_sec_resolve(auto acc, auto reg, auto wreg, auto is_b, auto lbl_ok) {
  if (al_truthy(is_b)) {
    return xa_asm(
      acc,
      mov_rr(int64_t{1}, reg),
      shr_ri(int64_t{1}, int64_t{8}),
      and_ri(int64_t{1}, int64_t{15}),
      cmp_ri(int64_t{1}, int64_t{15}),
      jcc("ne", lbl_ok),
      mov_rr(int64_t{1}, reg),
      and_ri(int64_t{1}, int64_t{7}),
      cmp_ri(int64_t{1}, int64_t{1}),
      jcc("b", "Lr5w_sec"),
      cmp_ri(int64_t{1}, int64_t{5}),
      jcc("a", "Lr5w_sec"),
      mov_ri(int64_t{11}, int64_t{1}),
      shl_rcl(int64_t{11}),
      sub_ri(int64_t{11}, int64_t{1}),
      mov_rr(int64_t{0}, wreg),
      shr_ri(int64_t{0}, int64_t{10}),
      and_rr(int64_t{0}, int64_t{11}),
      shr_ri(reg, int64_t{12}),
      and_ri(reg, int64_t{65535}),
      add_rr(reg, int64_t{0}),
      mov_rm(int64_t{11}, int64_t{4}, int64_t{168}),
      cmp_rr(reg, int64_t{11}),
      jcc("ae", "Lr5w_sec"),
      shl_ri(reg, int64_t{2}),
      mov_rm(int64_t{11}, int64_t{4}, int64_t{160}),
      add_rr(reg, int64_t{11}),
      mov_rm32(reg, reg, int64_t{0}),
      cmp_ri(reg, int64_t{0}),
      jcc("e", "Lr5w_sec"),
      label(lbl_ok)
    );
  } else {
    return xa_asm(
      acc,
      mov_rr(int64_t{1}, reg),
      and_ri(int64_t{1}, int64_t{15}),
      cmp_ri(int64_t{1}, int64_t{15}),
      jcc("ne", lbl_ok),
      mov_rr(int64_t{1}, reg),
      shr_ri(int64_t{1}, int64_t{4}),
      and_ri(int64_t{1}, int64_t{7}),
      cmp_ri(int64_t{1}, int64_t{1}),
      jcc("b", "Lr5w_sec"),
      cmp_ri(int64_t{1}, int64_t{5}),
      jcc("a", "Lr5w_sec"),
      mov_ri(int64_t{11}, int64_t{1}),
      shl_rcl(int64_t{11}),
      sub_ri(int64_t{11}, int64_t{1}),
      mov_rr(int64_t{0}, wreg),
      shr_ri(int64_t{0}, int64_t{10}),
      and_rr(int64_t{0}, int64_t{11}),
      shr_ri(reg, int64_t{8}),
      and_ri(reg, int64_t{65535}),
      add_rr(reg, int64_t{0}),
      mov_rm(int64_t{11}, int64_t{4}, int64_t{168}),
      cmp_rr(reg, int64_t{11}),
      jcc("ae", "Lr5w_sec"),
      shl_ri(reg, int64_t{2}),
      mov_rm(int64_t{11}, int64_t{4}, int64_t{160}),
      add_rr(reg, int64_t{11}),
      mov_rm32(reg, reg, int64_t{0}),
      cmp_ri(reg, int64_t{0}),
      jcc("e", "Lr5w_sec"),
      label(lbl_ok)
    );
  }
}

/// Emit specialized mode 0 (grb), mode 1 (g-only), and mode 2 (rgba) tight tile loops with inline 2-level secondary.
// local
[[nodiscard]] AlVal xa_r5w_modes_onto(auto acc) {
  const auto a0 = xa_asm(
    xa_r4x_raw(
      xa_asm(
        xa_r5w_lp_hdr(acc, "Lr5w_m0", "Lr5w_m0_g"),
        mov_rr(int64_t{0}, int64_t{12}),
        and_ri(int64_t{0}, int64_t{1023})
      ),
      sexp(int64_t{73}, int64_t{99}, int64_t{20}, int64_t{135})
    ),
    cmp_ri(int64_t{2}, int64_t{16777216}),
    jcc("l", "Lr5w_m0_sl"),
    mov_rr(int64_t{8}, int64_t{12}),
    mov_rr(int64_t{10}, int64_t{13}),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{7}, int64_t{0}, int64_t{8192}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", "Lr5w_sec")
  );
  const auto a0b = xa_asm(
    xa_r5w_sec_resolve(a0, int64_t{7}, int64_t{8}, true, "Lr5w_m0_b0"),
    mov_rr(int64_t{1}, int64_t{7}),
    shr_ri(int64_t{1}, int64_t{8}),
    and_ri(int64_t{1}, int64_t{15}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    jcc("l", "Lr5w_sec"),
    mov_rr(int64_t{12}, int64_t{8}),
    mov_rr(int64_t{13}, int64_t{10}),
    and_ri(int64_t{7}, int64_t{-16776961}),
    and_ri(int64_t{2}, int64_t{16776960}),
    or_rr(int64_t{7}, int64_t{2}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{7}),
    add_ri(int64_t{14}, int64_t{4})
  );
  const auto a1 = xa_asm(
    xa_r5w_cc_upd(a0b, "Lr5w_m0_c0"),
    jmp("Lr5w_m0"),
    label("Lr5w_m0_sl"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5w_sec"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("l", "Lr5w_m0_neg")
  );
  const auto a1b = xa_asm(
    xa_r5w_sec_resolve(a1, int64_t{2}, int64_t{12}, nullptr, "Lr5w_m0_g1"),
    movsx_rr(int64_t{32}, int64_t{2}, int64_t{2}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("l", "Lr5w_m0_neg"),
    mov_rr(int64_t{8}, int64_t{12}),
    mov_rr(int64_t{10}, int64_t{13}),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{6}, int64_t{0}, int64_t{4096}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("le", "Lr5w_sec")
  );
  const auto a1c = xa_asm(
    xa_r5w_sec_resolve(a1b, int64_t{6}, int64_t{8}, nullptr, "Lr5w_m0_r1"),
    mov_rr(int64_t{1}, int64_t{6}),
    and_ri(int64_t{1}, int64_t{15}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{7}, int64_t{0}, int64_t{8192}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", "Lr5w_sec")
  );
  const auto a1d = xa_asm(
    xa_r5w_sec_resolve(a1c, int64_t{7}, int64_t{8}, true, "Lr5w_m0_b1"),
    mov_rr(int64_t{1}, int64_t{7}),
    shr_ri(int64_t{1}, int64_t{8}),
    and_ri(int64_t{1}, int64_t{15}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    jcc("l", "Lr5w_sec"),
    mov_rr(int64_t{12}, int64_t{8}),
    mov_rr(int64_t{13}, int64_t{10}),
    and_ri(int64_t{7}, int64_t{-16776961}),
    and_ri(int64_t{6}, int64_t{16711680}),
    and_ri(int64_t{2}, int64_t{65280}),
    or_rr(int64_t{7}, int64_t{6}),
    or_rr(int64_t{7}, int64_t{2}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{7}),
    add_ri(int64_t{14}, int64_t{4})
  );
  const auto a2 = xa_asm(
    xa_r5w_cc_upd(a1d, "Lr5w_m0_c1"),
    jmp("Lr5w_m0"),
    label("Lr5w_m0_neg"),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    mov_rr(int64_t{0}, int64_t{2}),
    shr_ri(int64_t{0}, int64_t{4}),
    and_ri(int64_t{0}, int64_t{4095}),
    cmp_ri(int64_t{0}, int64_t{280}),
    jcc("b", "Lr5w_match"),
    jmp("Lr5w_cchit")
  );
  const auto a2a = xa_asm(
    xa_r5w_lp_hdr(a2, "Lr5w_m1", "Lr5w_m1_g"),
    mov_rr(int64_t{0}, int64_t{12}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{2}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5w_sec")
  );
  const auto a2b = xa_asm(
    xa_r5w_sec_resolve(a2a, int64_t{2}, int64_t{12}, nullptr, "Lr5w_m1_g1"),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    mov_rr(int64_t{0}, int64_t{2}),
    shr_ri(int64_t{0}, int64_t{4}),
    and_ri(int64_t{0}, int64_t{4095}),
    cmp_ri(int64_t{0}, int64_t{256}),
    jcc("ae", "Lr5w_g_hi"),
    cmp_rr(int64_t{1}, int64_t{13}),
    jcc("a", "Lr5w_sec"),
    shr_rcl(int64_t{12}),
    sub_rr(int64_t{13}, int64_t{1}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{72}),
    shl_ri(int64_t{0}, int64_t{8}),
    or_rr(int64_t{7}, int64_t{0}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{7}),
    add_ri(int64_t{14}, int64_t{4})
  );
  const auto a3 = xa_asm(
    xa_r5w_cc_upd(a2b, "Lr5w_m1_c0"),
    jmp("Lr5w_m1"),
    label("Lr5w_g_hi"),
    cmp_ri(int64_t{0}, int64_t{280}),
    jcc("b", "Lr5w_match"),
    jmp("Lr5w_cchit")
  );
  const auto a3a = xa_asm(
    xa_r5w_lp_hdr(a3, "Lr5w_m2", "Lr5w_m2_g"),
    mov_rr(int64_t{0}, int64_t{12}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{2}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5w_sec")
  );
  const auto a3b = xa_asm(
    xa_r5w_sec_resolve(a3a, int64_t{2}, int64_t{12}, nullptr, "Lr5w_m2_g1"),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    mov_rr(int64_t{0}, int64_t{2}),
    shr_ri(int64_t{0}, int64_t{4}),
    and_ri(int64_t{0}, int64_t{4095}),
    cmp_ri(int64_t{0}, int64_t{256}),
    jcc("ae", "Lr5w_g_hi"),
    mov_rr(int64_t{8}, int64_t{12}),
    mov_rr(int64_t{10}, int64_t{13}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    shl_ri(int64_t{0}, int64_t{8}),
    mov_rr(int64_t{7}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{6}, int64_t{0}, int64_t{4096}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5w_sec")
  );
  const auto a3c = xa_asm(
    xa_r5w_sec_resolve(a3b, int64_t{6}, int64_t{8}, nullptr, "Lr5w_m2_r1"),
    mov_rr(int64_t{1}, int64_t{6}),
    and_ri(int64_t{1}, int64_t{15}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    and_ri(int64_t{6}, int64_t{16711680}),
    or_rr(int64_t{7}, int64_t{6}),
    mov_rr(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{6}, int64_t{0}, int64_t{8192}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5w_sec")
  );
  const auto a3d = xa_asm(
    xa_r5w_sec_resolve(a3c, int64_t{6}, int64_t{8}, true, "Lr5w_m2_b1"),
    mov_rr(int64_t{1}, int64_t{6}),
    shr_ri(int64_t{1}, int64_t{8}),
    and_ri(int64_t{1}, int64_t{15}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    and_ri(int64_t{6}, int64_t{255}),
    or_rr(int64_t{7}, int64_t{6}),
    mov_rr(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{6}, int64_t{0}, int64_t{12288}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5w_sec")
  );
  const auto a3e = xa_asm(
    xa_r5w_sec_resolve(a3d, int64_t{6}, int64_t{8}, nullptr, "Lr5w_m2_a1"),
    mov_rr(int64_t{1}, int64_t{6}),
    and_ri(int64_t{1}, int64_t{15}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    jcc("l", "Lr5w_sec"),
    and_ri(int64_t{6}, int64_t{-16777216}),
    or_rr(int64_t{7}, int64_t{6}),
    mov_rr(int64_t{12}, int64_t{8}),
    mov_rr(int64_t{13}, int64_t{10}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{7}),
    add_ri(int64_t{14}, int64_t{4})
  );
  const auto a4 = xa_asm(
    xa_r5w_cc_upd(a3e, "Lr5w_m2_c0"),
    jmp("Lr5w_m2"),
    label("Lr5w_cchit"),
    sub_ri(int64_t{0}, int64_t{280}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{56}),
    cmp_rr(int64_t{0}, int64_t{6}),
    jcc("ae", "Lr5w_sec"),
    cmp_rr(int64_t{1}, int64_t{13}),
    jcc("a", "Lr5w_sec"),
    shr_rcl(int64_t{12}),
    sub_rr(int64_t{13}, int64_t{1}),
    shl_ri(int64_t{0}, int64_t{2}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{40}),
    add_rr(int64_t{6}, int64_t{0}),
    mov_rm32(int64_t{7}, int64_t{6}, int64_t{0}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{7}),
    add_ri(int64_t{14}, int64_t{4})
  );
  const auto a5 = xa_asm(xa_r5w_cc_upd(a4, "Lr5w_cc_c0"), jmp("Lr5w_reenter"));
  return a5;
}

/// Emit VP8L inline LZ77 match decode (length prefix + 10-bit D at +16384 with inline secondary + 2D dmap) and SIMD/RLE copy.
// local
[[nodiscard]] AlVal xa_r5w_match_onto(auto acc) {
  const auto a0a = xa_asm(
    acc,
    label("Lr5w_match"),
    mov_rr(int64_t{8}, int64_t{12}),
    mov_rr(int64_t{10}, int64_t{13}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    jcc("l", "Lr5w_sec"),
    sub_ri(int64_t{0}, int64_t{256}),
    cmp_ri(int64_t{0}, int64_t{4}),
    jcc("ae", "Lr5w_ml_ex"),
    add_ri(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{0}),
    jmp("Lr5w_ml_dn"),
    label("Lr5w_ml_ex"),
    mov_rr(int64_t{1}, int64_t{0}),
    sub_ri(int64_t{1}, int64_t{2}),
    shr_ri(int64_t{1}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{0}),
    and_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{9}, int64_t{2}),
    shl_rcl(int64_t{9}),
    mov_ri(int64_t{6}, int64_t{1}),
    shl_rcl(int64_t{6}),
    sub_ri(int64_t{6}, int64_t{1}),
    and_rr(int64_t{6}, int64_t{8}),
    add_rr(int64_t{9}, int64_t{6}),
    add_ri(int64_t{9}, int64_t{1}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    jcc("l", "Lr5w_sec"),
    label("Lr5w_ml_dn"),
    cmp_ri(int64_t{10}, int64_t{33}),
    jcc("l", "Lr5w_sec"),
    mov_rr(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{2}, int64_t{0}, int64_t{16384}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5w_sec")
  );
  const auto a0 = xa_asm(
    xa_r5w_sec_resolve(a0a, int64_t{2}, int64_t{8}, nullptr, "Lr5w_md_s1"),
    mov_rr(int64_t{1}, int64_t{2}),
    and_ri(int64_t{1}, int64_t{15}),
    mov_rr(int64_t{0}, int64_t{2}),
    shr_ri(int64_t{0}, int64_t{4}),
    and_ri(int64_t{0}, int64_t{63}),
    cmp_ri(int64_t{0}, int64_t{40}),
    jcc("ae", "Lr5w_sec"),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    jcc("l", "Lr5w_sec"),
    cmp_ri(int64_t{0}, int64_t{4}),
    jcc("ae", "Lr5w_md_ex"),
    add_ri(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{2}, int64_t{0}),
    jmp("Lr5w_md_dn"),
    label("Lr5w_md_ex"),
    mov_rr(int64_t{1}, int64_t{0}),
    sub_ri(int64_t{1}, int64_t{2}),
    shr_ri(int64_t{1}, int64_t{1}),
    mov_rr(int64_t{2}, int64_t{0}),
    and_ri(int64_t{2}, int64_t{1}),
    add_ri(int64_t{2}, int64_t{2}),
    shl_rcl(int64_t{2}),
    mov_ri(int64_t{6}, int64_t{1}),
    shl_rcl(int64_t{6}),
    sub_ri(int64_t{6}, int64_t{1}),
    and_rr(int64_t{6}, int64_t{8}),
    add_rr(int64_t{2}, int64_t{6}),
    add_ri(int64_t{2}, int64_t{1}),
    shr_rcl(int64_t{8}),
    sub_rr(int64_t{10}, int64_t{1}),
    jcc("l", "Lr5w_sec"),
    label("Lr5w_md_dn"),
    cmp_ri(int64_t{2}, int64_t{120}),
    jcc("a", "Lr5w_md_lin"),
    sub_ri(int64_t{2}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{88}),
    add_rr(int64_t{2}, int64_t{11}),
    movzx_rm8(int64_t{6}, int64_t{2}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{6}),
    shr_ri(int64_t{0}, int64_t{4}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{64}),
    imul_rr(int64_t{0}, int64_t{11}),
    mov_ri(int64_t{2}, int64_t{8}),
    and_ri(int64_t{6}, int64_t{15}),
    sub_rr(int64_t{2}, int64_t{6}),
    add_rr(int64_t{2}, int64_t{0}),
    cmp_ri(int64_t{2}, int64_t{1}),
    jcc("ge", "Lr5w_md_chk"),
    mov_ri(int64_t{2}, int64_t{1}),
    jmp("Lr5w_md_chk"),
    label("Lr5w_md_lin"),
    sub_ri(int64_t{2}, int64_t{120}),
    label("Lr5w_md_chk"),
    mov_rr(int64_t{6}, int64_t{2}),
    shl_ri(int64_t{6}, int64_t{2}),
    mov_rr(int64_t{0}, int64_t{14}),
    sub_rr(int64_t{0}, int64_t{5}),
    cmp_rr(int64_t{6}, int64_t{0}),
    jcc("a", "Lr5w_badref"),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    sub_rr(int64_t{0}, int64_t{14}),
    cmp_rr(int64_t{11}, int64_t{0}),
    jcc("a", "Lr5w_badref"),
    mov_rr(int64_t{12}, int64_t{8}),
    mov_rr(int64_t{13}, int64_t{10}),
    mov_rr(int64_t{8}, int64_t{14}),
    sub_rr(int64_t{8}, int64_t{6}),
    cmp_ri(int64_t{2}, int64_t{1}),
    jcc("ne", "Lr5w_mc_gen"),
    mov_rm32(int64_t{7}, int64_t{8}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{7}),
    shl_ri(int64_t{0}, int64_t{32}),
    or_rr(int64_t{0}, int64_t{7}),
    movq_xr(int64_t{0}, int64_t{0})
  );
  const auto a0b = xa_asm(
    xa_r4x_raw(a0, sexp(int64_t{102}, int64_t{15}, int64_t{108}, int64_t{192})),
    label("Lr5w_mrle4"),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("b", "Lr5w_mrle1"),
    movdqu_mx(int64_t{14}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{14}, int64_t{16}),
    sub_ri(int64_t{9}, int64_t{4}),
    jmp("Lr5w_mrle4"),
    label("Lr5w_mrle1"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5w_mrle_cc"),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{7}),
    add_ri(int64_t{14}, int64_t{4}),
    sub_ri(int64_t{9}, int64_t{1}),
    jmp("Lr5w_mrle1"),
    label("Lr5w_mrle_cc")
  );
  const auto a1 = xa_asm(
    xa_r5w_cc_upd(a0b, "Lr5w_mrle_dn"),
    jmp("Lr5w_reenter"),
    label("Lr5w_mc_gen"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{56}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5w_mc_cc"),
    cmp_ri(int64_t{2}, int64_t{4}),
    jcc("b", "Lr5w_mc_nc1"),
    label("Lr5w_mc_nc4"),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("b", "Lr5w_mc_nc1"),
    movdqu_xm(int64_t{0}, int64_t{8}, int64_t{0}),
    movdqu_mx(int64_t{14}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{8}, int64_t{16}),
    add_ri(int64_t{14}, int64_t{16}),
    sub_ri(int64_t{9}, int64_t{4}),
    jmp("Lr5w_mc_nc4"),
    label("Lr5w_mc_nc1"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5w_reenter"),
    mov_rm32(int64_t{7}, int64_t{8}, int64_t{0}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{7}),
    add_ri(int64_t{8}, int64_t{4}),
    add_ri(int64_t{14}, int64_t{4}),
    sub_ri(int64_t{9}, int64_t{1}),
    jmp("Lr5w_mc_nc1"),
    label("Lr5w_mc_cc"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5w_reenter"),
    mov_rm32(int64_t{7}, int64_t{8}, int64_t{0}),
    mov_mr32(int64_t{14}, int64_t{0}, int64_t{7}),
    add_ri(int64_t{8}, int64_t{4}),
    add_ri(int64_t{14}, int64_t{4}),
    sub_ri(int64_t{9}, int64_t{1})
  );
  const auto a2 = xa_asm(
    xa_r4x_raw(
      a1,
      sexp(int64_t{105}, int64_t{199}, int64_t{189}, int64_t{167}, int64_t{53}, int64_t{30})
    ),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{48}),
    shr_rcl(int64_t{0}),
    shl_ri(int64_t{0}, int64_t{2}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{40}),
    add_rr(int64_t{11}, int64_t{0}),
    mov_mr32(int64_t{11}, int64_t{0}, int64_t{7}),
    jmp("Lr5w_mc_cc")
  );
  return a2;
}

/// Emit `Lr5w_vp8l_dec` whole-image outer tile driver (flt=15, bpp=3; r11 = send).
/// Frame (192B): [rsp+160]=sec_ptr, [rsp+168]=sec_len (u32 slots), vtabs stride = 20480B (5*4096).
[[nodiscard]] AlVal xa_r5x_vp8l_dec_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5w_vp8l_dec"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{192}),
    mov_rr(int64_t{5}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{2}),
    mov_rr(int64_t{0}, int64_t{11}),
    add_rr(int64_t{0}, int64_t{2}),
    sub_ri(int64_t{0}, int64_t{16}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{0}),
    add_rr(int64_t{8}, int64_t{5}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{8}),
    mov_rm32(int64_t{0}, int64_t{1}, int64_t{120}),
    mov_mr(int64_t{4}, int64_t{128}, int64_t{0}),
    mov_rm32(int64_t{6}, int64_t{1}, int64_t{124}),
    add_rr(int64_t{6}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{104}, int64_t{6}),
    mov_rm(int64_t{7}, int64_t{8}, int64_t{72}),
    mov_rr(int64_t{6}, int64_t{7}),
    shl_ri(int64_t{6}, int64_t{32}),
    shr_ri(int64_t{6}, int64_t{32}),
    add_rr(int64_t{6}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{6}),
    shr_ri(int64_t{7}, int64_t{32}),
    mov_mr(int64_t{4}, int64_t{168}, int64_t{7}),
    mov_rr(int64_t{7}, int64_t{0}),
    shl_ri(int64_t{7}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{0}),
    shl_ri(int64_t{7}, int64_t{12}),
    add_rr(int64_t{7}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{160}, int64_t{7}),
    mov_rm(int64_t{10}, int64_t{8}, int64_t{0}),
    mov_rm(int64_t{14}, int64_t{8}, int64_t{8}),
    shl_ri(int64_t{14}, int64_t{2}),
    add_rr(int64_t{14}, int64_t{5}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{16}),
    mov_mr(int64_t{4}, int64_t{136}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{24}),
    mov_mr(int64_t{4}, int64_t{144}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{32}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{5}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{40}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{40}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5w_nocc"),
    mov_ri(int64_t{0}, int64_t{32}),
    sub_rr(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{48}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1}),
    shl_rcl(int64_t{0}),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{0}),
    jmp("Lr5w_ccok"),
    label("Lr5w_nocc"),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{48}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{0}),
    label("Lr5w_ccok"),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{48}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{56}),
    mov_mr(int64_t{4}, int64_t{112}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{64}),
    mov_mr(int64_t{4}, int64_t{120}, int64_t{0}),
    mov_rr(int64_t{3}, int64_t{10}),
    shr_ri(int64_t{3}, int64_t{3}),
    add_rr(int64_t{3}, int64_t{2}),
    xor_rr(int64_t{12}, int64_t{12}),
    xor_rr(int64_t{13}, int64_t{13}),
    mov_rr(int64_t{1}, int64_t{10}),
    and_ri(int64_t{1}, int64_t{7}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5w_tile_sel"),
    movzx_rm8(int64_t{12}, int64_t{3}, int64_t{0}),
    shr_rcl(int64_t{12}),
    mov_ri(int64_t{13}, int64_t{8}),
    sub_rr(int64_t{13}, int64_t{1}),
    add_ri(int64_t{3}, int64_t{1}),
    jmp("Lr5w_tile_sel"),
    label("Lr5w_next_tile"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    cmp_rr(int64_t{14}, int64_t{0}),
    jcc("ae", "Lr5w_plain"),
    mov_rr(int64_t{0}, int64_t{14}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{152}),
    sub_rr(int64_t{0}, int64_t{6}),
    shr_ri(int64_t{0}, int64_t{2}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{136}),
    add_rr(int64_t{0}, int64_t{6}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{64}),
    cmp_rr(int64_t{0}, int64_t{7}),
    jcc("b", "Lr5w_xy_s"),
    xor_rr(int64_t{2}, int64_t{2}),
    div_r(int64_t{7}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{144}),
    add_rr(int64_t{6}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{144}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{136}, int64_t{2}),
    jmp("Lr5w_tile_sel"),
    label("Lr5w_xy_s"),
    mov_mr(int64_t{4}, int64_t{136}, int64_t{0}),
    label("Lr5w_tile_sel"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    cmp_rr(int64_t{14}, int64_t{0}),
    jcc("ae", "Lr5w_plain"),
    mov_mr(int64_t{4}, int64_t{152}, int64_t{14}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{112}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5w_ts_meta"),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    jmp("Lr5w_ts_gid"),
    label("Lr5w_ts_meta"),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{144}),
    shr_rcl(int64_t{6}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{120}),
    imul_rr(int64_t{6}, int64_t{7}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{136}),
    shr_rcl(int64_t{7}),
    mov_rr(int64_t{8}, int64_t{6}),
    add_rr(int64_t{8}, int64_t{7}),
    shl_ri(int64_t{8}, int64_t{2}),
    mov_rm(int64_t{9}, int64_t{4}, int64_t{104}),
    add_rr(int64_t{8}, int64_t{9}),
    mov_rm32(int64_t{0}, int64_t{8}, int64_t{0}),
    mov_rm(int64_t{10}, int64_t{4}, int64_t{64}),
    mov_rr(int64_t{11}, int64_t{7}),
    add_ri(int64_t{11}, int64_t{1}),
    label("Lr5w_ts_coal"),
    mov_rr(int64_t{2}, int64_t{11}),
    shl_rcl(int64_t{2}),
    cmp_rr(int64_t{2}, int64_t{10}),
    jcc("ae", "Lr5w_ts_cap"),
    add_ri(int64_t{8}, int64_t{4}),
    mov_rm32(int64_t{6}, int64_t{8}, int64_t{0}),
    cmp_rr(int64_t{6}, int64_t{0}),
    jcc("ne", "Lr5w_ts_end"),
    add_ri(int64_t{11}, int64_t{1}),
    jmp("Lr5w_ts_coal"),
    label("Lr5w_ts_cap"),
    mov_rr(int64_t{2}, int64_t{10}),
    label("Lr5w_ts_end"),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{136}),
    sub_rr(int64_t{2}, int64_t{6}),
    shl_ri(int64_t{2}, int64_t{2}),
    add_rr(int64_t{2}, int64_t{14}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{32}),
    cmp_rr(int64_t{2}, int64_t{6}),
    jcc("be", "Lr5w_ts_te"),
    mov_rr(int64_t{2}, int64_t{6}),
    label("Lr5w_ts_te"),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{2}),
    label("Lr5w_ts_gid"),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{128}),
    cmp_rr(int64_t{0}, int64_t{6}),
    jcc("ae", "Lr5w_sec"),
    mov_rr(int64_t{15}, int64_t{0}),
    shl_ri(int64_t{15}, int64_t{2}),
    add_rr(int64_t{15}, int64_t{0}),
    shl_ri(int64_t{15}, int64_t{12}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{96}),
    add_rr(int64_t{15}, int64_t{6}),
    shl_ri(int64_t{0}, int64_t{3}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{88}),
    add_rr(int64_t{0}, int64_t{6}),
    mov_rm32(int64_t{6}, int64_t{0}, int64_t{128}),
    mov_mr(int64_t{4}, int64_t{80}, int64_t{6}),
    mov_rm32(int64_t{7}, int64_t{0}, int64_t{132}),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{7}),
    label("Lr5w_reenter"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5w_m0"),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("e", "Lr5w_m1"),
    jmp("Lr5w_m2")
  );
  const auto a1 = xa_r5w_match_onto(xa_r5w_modes_onto(a0));
  const auto a2 = xa_asm(
    a1,
    label("Lr5w_plain"),
    mov_ri(int64_t{7}, int64_t{1}),
    jmp("Lr5w_fin"),
    label("Lr5w_sec"),
    mov_ri(int64_t{7}, int64_t{2}),
    jmp("Lr5w_fin"),
    label("Lr5w_badref"),
    mov_ri(int64_t{7}, int64_t{-10}),
    label("Lr5w_fin"),
    mov_rr(int64_t{0}, int64_t{14}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{152}),
    sub_rr(int64_t{0}, int64_t{6}),
    shr_ri(int64_t{0}, int64_t{2}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{136}),
    add_rr(int64_t{0}, int64_t{6}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{64}),
    cmp_rr(int64_t{0}, int64_t{11}),
    jcc("b", "Lr5w_fxy"),
    xor_rr(int64_t{2}, int64_t{2}),
    div_r(int64_t{11}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{144}),
    add_rr(int64_t{6}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{144}, int64_t{6}),
    mov_rr(int64_t{0}, int64_t{2}),
    label("Lr5w_fxy"),
    mov_mr(int64_t{4}, int64_t{136}, int64_t{0}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{0}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{8}),
    sub_rr(int64_t{3}, int64_t{2}),
    shl_ri(int64_t{3}, int64_t{3}),
    sub_rr(int64_t{3}, int64_t{13}),
    mov_mr(int64_t{8}, int64_t{0}, int64_t{3}),
    sub_rr(int64_t{14}, int64_t{5}),
    shr_ri(int64_t{14}, int64_t{2}),
    mov_mr(int64_t{8}, int64_t{8}, int64_t{14}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{136}),
    mov_mr(int64_t{8}, int64_t{16}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{144}),
    mov_mr(int64_t{8}, int64_t{24}, int64_t{0}),
    mov_mr(int64_t{8}, int64_t{72}, int64_t{7}),
    add_ri(int64_t{4}, int64_t{192}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    jmp(int64_t{29})
  );
  return a2;
}

/// Inline 32-bit SWAR big-endian refill for progressive AC scans (r12=bb, r13=bc, rbx=src, rbp=src_safe_end).
// local
[[nodiscard]] AlVal xa_r5p_ac_refill(auto acc, auto lbl_ok, auto lbl_sl, auto lbl_lp, auto lbl_ff, auto lbl_dn) {
  return xa_asm(
    acc,
    cmp_ri(int64_t{13}, int64_t{31}),
    jcc("ae", lbl_ok),
    cmp_rr(int64_t{3}, int64_t{5}),
    jcc("a", lbl_sl),
    mov_rm32(int64_t{0}, int64_t{3}, int64_t{0}),
    bswap32(int64_t{0}),
    mov_rr(int64_t{6}, int64_t{0}),
    mov_ri(int64_t{11}, int64_t{-1}),
    shl_ri(int64_t{11}, int64_t{32}),
    shr_ri(int64_t{11}, int64_t{32}),
    xor_rr(int64_t{6}, int64_t{11}),
    sub_ri(int64_t{6}, int64_t{16843009}),
    and_rr(int64_t{6}, int64_t{0}),
    and_ri(int64_t{6}, int64_t{-2139062144}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", lbl_sl),
    shl_ri(int64_t{12}, int64_t{32}),
    or_rr(int64_t{12}, int64_t{0}),
    add_ri(int64_t{13}, int64_t{32}),
    add_ri(int64_t{3}, int64_t{4}),
    jmp(lbl_ok),
    label(lbl_sl),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{40}),
    label(lbl_lp),
    cmp_ri(int64_t{13}, int64_t{56}),
    jcc("a", lbl_dn),
    cmp_rr(int64_t{3}, int64_t{2}),
    jcc("ae", lbl_dn),
    movzx_rm8(int64_t{0}, int64_t{3}, int64_t{0}),
    add_ri(int64_t{3}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{255}),
    jcc("ne", lbl_ff),
    cmp_rr(int64_t{3}, int64_t{2}),
    jcc("ae", al_cat(lbl_dn, "_b")),
    movzx_rm8(int64_t{6}, int64_t{3}, int64_t{0}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", al_cat(lbl_dn, "_b")),
    add_ri(int64_t{3}, int64_t{1}),
    label(lbl_ff),
    shl_ri(int64_t{12}, int64_t{8}),
    or_rr(int64_t{12}, int64_t{0}),
    add_ri(int64_t{13}, int64_t{8}),
    jmp(lbl_lp),
    label(al_cat(lbl_dn, "_b")),
    sub_ri(int64_t{3}, int64_t{1}),
    label(lbl_dn),
    label(lbl_ok)
  );
}

/// Inline 10-bit fast + 1..16-bit canonical slow AC Huffman decode from r15 ([0..4095]=10b fast, [4096..]=slow).
/// Returns sym (0..255) in rax(0), consumes bits from (r12, r13); jumps to Lr5jp_rb on error/EOF.
// local
[[nodiscard]] AlVal xa_r5p_ac_huff(auto acc, auto pfx) {
  const auto a0 = xa_r5p_ac_refill(
    acc,
    al_cat(pfx, "_ok"),
    al_cat(pfx, "_sl"),
    al_cat(pfx, "_lp"),
    al_cat(pfx, "_ff"),
    al_cat(pfx, "_dn")
  );
  const auto a1 = xa_asm(
    a0,
    cmp_ri(int64_t{13}, int64_t{10}),
    jcc("b", al_cat(pfx, "_sw")),
    mov_rr(int64_t{1}, int64_t{13}),
    sub_ri(int64_t{1}, int64_t{10}),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_rcl(int64_t{0}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{15}),
    mov_rm32(int64_t{0}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", al_cat(pfx, "_sw")),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{31}),
    cmp_rr(int64_t{1}, int64_t{13}),
    jcc("a", "Lr5jp_rb"),
    sub_rr(int64_t{13}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{6}),
    jmp(al_cat(pfx, "_gt")),
    label(al_cat(pfx, "_sw")),
    mov_ri(int64_t{6}, int64_t{1}),
    label(al_cat(pfx, "_sp")),
    cmp_ri(int64_t{6}, int64_t{16}),
    jcc("a", "Lr5jp_rb"),
    cmp_rr(int64_t{6}, int64_t{13}),
    jcc("a", "Lr5jp_rb"),
    mov_rr(int64_t{1}, int64_t{13}),
    sub_rr(int64_t{1}, int64_t{6}),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_rcl(int64_t{0}),
    mov_rr(int64_t{1}, int64_t{6}),
    mov_ri(int64_t{2}, int64_t{1}),
    shl_rcl(int64_t{2}),
    sub_ri(int64_t{2}, int64_t{1}),
    and_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{6}),
    sub_ri(int64_t{2}, int64_t{1}),
    shl_ri(int64_t{2}, int64_t{2}),
    add_rr(int64_t{2}, int64_t{15}),
    mov_rm32(int64_t{11}, int64_t{2}, int64_t{4096}),
    movsx_rr(int64_t{32}, int64_t{11}, int64_t{11}),
    cmp_rr(int64_t{0}, int64_t{11}),
    jcc("ge", al_cat(pfx, "_sn")),
    sub_rr(int64_t{13}, int64_t{6}),
    mov_rm32(int64_t{11}, int64_t{2}, int64_t{4160}),
    movsx_rr(int64_t{32}, int64_t{11}, int64_t{11}),
    add_rr(int64_t{0}, int64_t{11}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("l", "Lr5jp_rb"),
    cmp_ri(int64_t{0}, int64_t{255}),
    jcc("a", "Lr5jp_rb"),
    add_rr(int64_t{0}, int64_t{15}),
    movzx_rm8(int64_t{0}, int64_t{0}, int64_t{4224}),
    jmp(al_cat(pfx, "_gt")),
    label(al_cat(pfx, "_sn")),
    add_ri(int64_t{6}, int64_t{1}),
    jmp(al_cat(pfx, "_sp")),
    label(al_cat(pfx, "_gt"))
  );
  return a1;
}

/// Emit Progressive AC First (ah==0) block body: r7(rdi)=bptr, r14=eb, [rsp+48]=ss, [rsp+56]=se, [rsp+64]=al.
// local
[[nodiscard]] AlVal xa_r5p_ac_first_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5jp_f0"),
    cmp_ri(int64_t{14}, int64_t{0}),
    jcc("le", "Lr5jp_f0_go"),
    sub_ri(int64_t{14}, int64_t{1}),
    jmp("Lr5jp_next"),
    label("Lr5jp_f0_go"),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{48}),
    label("Lr5jp_f0_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{56}),
    cmp_rr(int64_t{8}, int64_t{0}),
    jcc("g", "Lr5jp_next")
  );
  const auto a1 = xa_r5p_ac_huff(a0, "Lr5jpf");
  const auto a2 = xa_asm(
    a1,
    mov_rr(int64_t{9}, int64_t{0}),
    and_ri(int64_t{9}, int64_t{15}),
    shr_ri(int64_t{0}, int64_t{4}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("ne", "Lr5jp_f0_nz"),
    cmp_ri(int64_t{0}, int64_t{15}),
    jcc("ne", "Lr5jp_f0_eb"),
    add_ri(int64_t{8}, int64_t{16}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{56}),
    cmp_rr(int64_t{8}, int64_t{6}),
    jcc("g", "Lr5jp_rb"),
    jmp("Lr5jp_f0_lp"),
    label("Lr5jp_f0_eb"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5jp_next"),
    cmp_rr(int64_t{0}, int64_t{13}),
    jcc("a", "Lr5jp_rb"),
    sub_rr(int64_t{13}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{13}),
    mov_rr(int64_t{6}, int64_t{12}),
    shr_rcl(int64_t{6}),
    mov_rr(int64_t{1}, int64_t{0}),
    mov_ri(int64_t{11}, int64_t{1}),
    shl_rcl(int64_t{11}),
    mov_rr(int64_t{14}, int64_t{11}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{6}, int64_t{11}),
    add_rr(int64_t{14}, int64_t{6}),
    sub_ri(int64_t{14}, int64_t{1}),
    jmp("Lr5jp_next"),
    label("Lr5jp_f0_nz"),
    cmp_ri(int64_t{9}, int64_t{10}),
    jcc("a", "Lr5jp_rb"),
    add_rr(int64_t{8}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{56}),
    cmp_rr(int64_t{8}, int64_t{6}),
    jcc("g", "Lr5jp_rb"),
    cmp_rr(int64_t{9}, int64_t{13}),
    jcc("a", "Lr5jp_rb"),
    sub_rr(int64_t{13}, int64_t{9}),
    mov_rr(int64_t{1}, int64_t{13}),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_rcl(int64_t{0}),
    mov_rr(int64_t{1}, int64_t{9}),
    mov_ri(int64_t{11}, int64_t{1}),
    shl_rcl(int64_t{11}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{0}, int64_t{11}),
    mov_rr(int64_t{1}, int64_t{9}),
    sub_ri(int64_t{1}, int64_t{1}),
    mov_ri(int64_t{6}, int64_t{1}),
    shl_rcl(int64_t{6}),
    mov_rr(int64_t{2}, int64_t{0}),
    sub_rr(int64_t{2}, int64_t{11}),
    cmp_rr(int64_t{0}, int64_t{6}),
    cmovcc("b", int64_t{0}, int64_t{2}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{64}),
    shl_rcl(int64_t{0}),
    mov_rr(int64_t{11}, int64_t{8}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_rr(int64_t{11}, int64_t{7}),
    mov_mr16(int64_t{11}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{8}, int64_t{1}),
    jmp("Lr5jp_f0_lp")
  );
  return a2;
}

/// Fast 1-bit refill for AC Refine loops: skips refill completely whenever r13 >= 1 (97% of all refine bits!).
// local
[[nodiscard]] AlVal xa_r5p_ac_refill1(auto acc, auto lbl_ok, auto lbl_sl, auto lbl_lp, auto lbl_ff, auto lbl_dn) {
  return xa_asm(
    acc,
    cmp_ri(int64_t{13}, int64_t{1}),
    jcc("ae", lbl_ok),
    cmp_rr(int64_t{3}, int64_t{5}),
    jcc("a", lbl_sl),
    mov_rm32(int64_t{0}, int64_t{3}, int64_t{0}),
    bswap32(int64_t{0}),
    mov_rr(int64_t{6}, int64_t{0}),
    mov_ri(int64_t{11}, int64_t{-1}),
    shl_ri(int64_t{11}, int64_t{32}),
    shr_ri(int64_t{11}, int64_t{32}),
    xor_rr(int64_t{6}, int64_t{11}),
    sub_ri(int64_t{6}, int64_t{16843009}),
    and_rr(int64_t{6}, int64_t{0}),
    and_ri(int64_t{6}, int64_t{-2139062144}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", lbl_sl),
    shl_ri(int64_t{12}, int64_t{32}),
    or_rr(int64_t{12}, int64_t{0}),
    add_ri(int64_t{13}, int64_t{32}),
    add_ri(int64_t{3}, int64_t{4}),
    jmp(lbl_ok),
    label(lbl_sl),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{40}),
    label(lbl_lp),
    cmp_ri(int64_t{13}, int64_t{56}),
    jcc("a", lbl_dn),
    cmp_rr(int64_t{3}, int64_t{2}),
    jcc("ae", lbl_dn),
    movzx_rm8(int64_t{0}, int64_t{3}, int64_t{0}),
    add_ri(int64_t{3}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{255}),
    jcc("ne", lbl_ff),
    cmp_rr(int64_t{3}, int64_t{2}),
    jcc("ae", al_cat(lbl_dn, "_b")),
    movzx_rm8(int64_t{6}, int64_t{3}, int64_t{0}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", al_cat(lbl_dn, "_b")),
    add_ri(int64_t{3}, int64_t{1}),
    label(lbl_ff),
    shl_ri(int64_t{12}, int64_t{8}),
    or_rr(int64_t{12}, int64_t{0}),
    add_ri(int64_t{13}, int64_t{8}),
    jmp(lbl_lp),
    label(al_cat(lbl_dn, "_b")),
    sub_ri(int64_t{3}, int64_t{1}),
    label(lbl_dn),
    label(lbl_ok)
  );
}

/// Emit Progressive AC Refine (ah>0) block body: r7(rdi)=bptr, r14=eb, [rsp+48]=ss, [rsp+56]=se, [rsp+72]=p1v, [rsp+80]=m1v.
/// Preserves snapshot of block coeffs in [rsp+192..319] lazily (skipped on all-zero EOBRUN blocks for +15ms win!).
// local
[[nodiscard]] AlVal xa_r5p_ac_ref_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5jp_r0"),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{48}),
    cmp_ri(int64_t{14}, int64_t{0}),
    jcc("g", "Lr5jp_r_tail_nosnap"),
    movdqu_xm(int64_t{0}, int64_t{7}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{7}, int64_t{16}),
    movdqu_xm(int64_t{2}, int64_t{7}, int64_t{32}),
    movdqu_xm(int64_t{3}, int64_t{7}, int64_t{48}),
    movdqu_mx(int64_t{4}, int64_t{192}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{208}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{224}, int64_t{2}),
    movdqu_mx(int64_t{4}, int64_t{240}, int64_t{3}),
    movdqu_xm(int64_t{0}, int64_t{7}, int64_t{64}),
    movdqu_xm(int64_t{1}, int64_t{7}, int64_t{80}),
    movdqu_xm(int64_t{2}, int64_t{7}, int64_t{96}),
    movdqu_xm(int64_t{3}, int64_t{7}, int64_t{112}),
    movdqu_mx(int64_t{4}, int64_t{256}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{272}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{288}, int64_t{2}),
    movdqu_mx(int64_t{4}, int64_t{304}, int64_t{3}),
    label("Lr5jp_r_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{56}),
    cmp_rr(int64_t{8}, int64_t{0}),
    jcc("g", "Lr5jp_next")
  );
  const auto a1 = xa_r5p_ac_huff(a0, "Lr5jpr");
  const auto a2 = xa_asm(
    a1,
    mov_rr(int64_t{9}, int64_t{0}),
    and_ri(int64_t{9}, int64_t{15}),
    shr_ri(int64_t{0}, int64_t{4}),
    cmp_ri(int64_t{9}, int64_t{1}),
    jcc("a", "Lr5jp_rb_r"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5jp_r_sz0"),
    cmp_ri(int64_t{13}, int64_t{1}),
    jcc("b", "Lr5jp_rb_r"),
    sub_ri(int64_t{13}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{13}),
    mov_rr(int64_t{6}, int64_t{12}),
    shr_rcl(int64_t{6}),
    and_ri(int64_t{6}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{72}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{6}, int64_t{0}),
    cmovcc("e", int64_t{11}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{11}),
    mov_rr(int64_t{9}, int64_t{0}),
    mov_ri(int64_t{10}, int64_t{1}),
    jmp("Lr5jp_r_sc"),
    label("Lr5jp_r_sz0"),
    cmp_ri(int64_t{0}, int64_t{15}),
    jcc("ne", "Lr5jp_r_eb"),
    mov_ri(int64_t{9}, int64_t{15}),
    xor_rr(int64_t{10}, int64_t{10}),
    jmp("Lr5jp_r_sc"),
    label("Lr5jp_r_eb"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5jp_r_ebr"),
    mov_ri(int64_t{14}, int64_t{1}),
    jmp("Lr5jp_r_tail"),
    label("Lr5jp_r_ebr"),
    cmp_rr(int64_t{0}, int64_t{13}),
    jcc("a", "Lr5jp_rb_r"),
    sub_rr(int64_t{13}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{13}),
    mov_rr(int64_t{6}, int64_t{12}),
    shr_rcl(int64_t{6}),
    mov_rr(int64_t{1}, int64_t{0}),
    mov_ri(int64_t{11}, int64_t{1}),
    shl_rcl(int64_t{11}),
    mov_rr(int64_t{14}, int64_t{11}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{6}, int64_t{11}),
    add_rr(int64_t{14}, int64_t{6}),
    jmp("Lr5jp_r_tail"),
    label("Lr5jp_r_sc"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{56}),
    cmp_rr(int64_t{8}, int64_t{0}),
    jcc("g", "Lr5jp_rb_r"),
    mov_rr(int64_t{11}, int64_t{8}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_rr(int64_t{11}, int64_t{7})
  );
  const auto a3 = xa_asm(
    xa_r4x_raw(a2, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5jp_r_z")
  );
  const auto a4 = xa_r5p_ac_refill1(a3, "Lr5jrs_ok", "Lr5jrs_sl", "Lr5jrs_lp", "Lr5jrs_ff", "Lr5jrs_dn");
  const auto a5 = xa_asm(
    a4,
    cmp_ri(int64_t{13}, int64_t{1}),
    jcc("b", "Lr5jp_rb_r"),
    sub_ri(int64_t{13}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{13}),
    mov_rr(int64_t{6}, int64_t{12}),
    shr_rcl(int64_t{6}),
    and_ri(int64_t{6}, int64_t{1}),
    mov_rr(int64_t{11}, int64_t{8}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_rr(int64_t{11}, int64_t{7})
  );
  const auto a6 = xa_asm(
    xa_r4x_raw(a5, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{72}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{0}, int64_t{0}),
    cmovcc("l", int64_t{2}, int64_t{1}),
    xor_rr(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{0}),
    cmovcc("e", int64_t{2}, int64_t{1}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_mr16(int64_t{11}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{8}, int64_t{1}),
    jmp("Lr5jp_r_sc"),
    label("Lr5jp_r_z"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5jp_r_zd"),
    sub_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    jmp("Lr5jp_r_sc"),
    label("Lr5jp_r_zd"),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", "Lr5jp_r_zrl"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{88}),
    mov_mr16(int64_t{11}, int64_t{0}, int64_t{0}),
    label("Lr5jp_r_zrl"),
    add_ri(int64_t{8}, int64_t{1}),
    jmp("Lr5jp_r_lp"),
    label("Lr5jp_r_tail_nosnap"),
    mov_ri(int64_t{10}, int64_t{1}),
    jmp("Lr5jp_r_tgo"),
    label("Lr5jp_r_tail"),
    xor_rr(int64_t{10}, int64_t{10}),
    label("Lr5jp_r_tgo"),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{56}),
    cmp_rr(int64_t{8}, int64_t{6}),
    jcc("g", "Lr5jp_r_tdn"),
    pxor_xx(int64_t{7}, int64_t{7}),
    movdqu_xm(int64_t{0}, int64_t{7}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{7}, int64_t{16}),
    movdqu_xm(int64_t{2}, int64_t{7}, int64_t{32}),
    movdqu_xm(int64_t{3}, int64_t{7}, int64_t{48})
  );
  const auto a6b = xa_asm(
    xa_r4x_sse2(
      xa_r4x_sse2(
        xa_r4x_sse2(
          xa_r4x_sse2(
            xa_r4x_sse2(
              xa_r4x_sse2(
                xa_r4x_sse2(a6, int64_t{117}, int64_t{0}, int64_t{7}),
                int64_t{117},
                int64_t{1},
                int64_t{7}
              ),
              int64_t{117},
              int64_t{2},
              int64_t{7}
            ),
            int64_t{117},
            int64_t{3},
            int64_t{7}
          ),
          int64_t{99},
          int64_t{0},
          int64_t{1}
        ),
        int64_t{99},
        int64_t{2},
        int64_t{3}
      ),
      int64_t{215},
      int64_t{0},
      int64_t{0}
    ),
    xor_ri(int64_t{0}, int64_t{65535}),
    and_ri(int64_t{0}, int64_t{65535}),
    mov_rr(int64_t{9}, int64_t{0})
  );
  const auto a6c = xa_asm(
    xa_r4x_sse2(a6b, int64_t{215}, int64_t{2}, int64_t{2}),
    xor_ri(int64_t{2}, int64_t{65535}),
    and_ri(int64_t{2}, int64_t{65535}),
    shl_ri(int64_t{2}, int64_t{16}),
    or_rr(int64_t{9}, int64_t{2}),
    movdqu_xm(int64_t{0}, int64_t{7}, int64_t{64}),
    movdqu_xm(int64_t{1}, int64_t{7}, int64_t{80}),
    movdqu_xm(int64_t{2}, int64_t{7}, int64_t{96}),
    movdqu_xm(int64_t{3}, int64_t{7}, int64_t{112})
  );
  const auto a6d = xa_asm(
    xa_r4x_sse2(
      xa_r4x_sse2(
        xa_r4x_sse2(
          xa_r4x_sse2(
            xa_r4x_sse2(
              xa_r4x_sse2(
                xa_r4x_sse2(a6c, int64_t{117}, int64_t{0}, int64_t{7}),
                int64_t{117},
                int64_t{1},
                int64_t{7}
              ),
              int64_t{117},
              int64_t{2},
              int64_t{7}
            ),
            int64_t{117},
            int64_t{3},
            int64_t{7}
          ),
          int64_t{99},
          int64_t{0},
          int64_t{1}
        ),
        int64_t{99},
        int64_t{2},
        int64_t{3}
      ),
      int64_t{215},
      int64_t{0},
      int64_t{0}
    ),
    xor_ri(int64_t{0}, int64_t{65535}),
    and_ri(int64_t{0}, int64_t{65535}),
    shl_ri(int64_t{0}, int64_t{32}),
    or_rr(int64_t{9}, int64_t{0})
  );
  const auto a7 = xa_asm(
    xa_r4x_sse2(a6d, int64_t{215}, int64_t{2}, int64_t{2}),
    xor_ri(int64_t{2}, int64_t{65535}),
    and_ri(int64_t{2}, int64_t{65535}),
    shl_ri(int64_t{2}, int64_t{48}),
    or_rr(int64_t{9}, int64_t{2}),
    mov_ri(int64_t{1}, int64_t{63}),
    sub_rr(int64_t{1}, int64_t{6}),
    shl_rcl(int64_t{9}),
    shr_rcl(int64_t{9}),
    mov_rr(int64_t{1}, int64_t{8}),
    shr_rcl(int64_t{9}),
    shl_rcl(int64_t{9}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5jp_r_tdn"),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", "Lr5jp_rt_lp"),
    movdqu_xm(int64_t{0}, int64_t{7}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{7}, int64_t{16}),
    movdqu_xm(int64_t{2}, int64_t{7}, int64_t{32}),
    movdqu_xm(int64_t{3}, int64_t{7}, int64_t{48}),
    movdqu_mx(int64_t{4}, int64_t{192}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{208}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{224}, int64_t{2}),
    movdqu_mx(int64_t{4}, int64_t{240}, int64_t{3}),
    movdqu_xm(int64_t{0}, int64_t{7}, int64_t{64}),
    movdqu_xm(int64_t{1}, int64_t{7}, int64_t{80}),
    movdqu_xm(int64_t{2}, int64_t{7}, int64_t{96}),
    movdqu_xm(int64_t{3}, int64_t{7}, int64_t{112}),
    movdqu_mx(int64_t{4}, int64_t{256}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{272}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{288}, int64_t{2}),
    movdqu_mx(int64_t{4}, int64_t{304}, int64_t{3}),
    label("Lr5jp_rt_lp"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5jp_r_tdn")
  );
  const auto a7b = xa_asm(
    xa_r4x_raw(a7, sexp(int64_t{77}, int64_t{15}, int64_t{188}, int64_t{193})),
    mov_rr(int64_t{11}, int64_t{9}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{9}, int64_t{11})
  );
  const auto a8 = xa_r5p_ac_refill1(a7b, "Lr5jrt_ok", "Lr5jrt_sl", "Lr5jrt_lp", "Lr5jrt_ff", "Lr5jrt_dn");
  const auto a9 = xa_asm(
    a8,
    cmp_ri(int64_t{13}, int64_t{1}),
    jcc("b", "Lr5jp_rb_r"),
    sub_ri(int64_t{13}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{13}),
    mov_rr(int64_t{6}, int64_t{12}),
    shr_rcl(int64_t{6}),
    and_ri(int64_t{6}, int64_t{1}),
    mov_rr(int64_t{11}, int64_t{8}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_rr(int64_t{11}, int64_t{7})
  );
  const auto a10 = xa_asm(
    xa_r4x_raw(a9, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{72}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{0}, int64_t{0}),
    cmovcc("l", int64_t{2}, int64_t{1}),
    xor_rr(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{0}),
    cmovcc("e", int64_t{2}, int64_t{1}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_mr16(int64_t{11}, int64_t{0}, int64_t{0}),
    jmp("Lr5jp_rt_lp"),
    label("Lr5jp_r_tdn"),
    sub_ri(int64_t{14}, int64_t{1}),
    jmp("Lr5jp_next"),
    label("Lr5jp_rb_r"),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{192}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{208}),
    movdqu_xm(int64_t{2}, int64_t{4}, int64_t{224}),
    movdqu_xm(int64_t{3}, int64_t{4}, int64_t{240}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{7}, int64_t{16}, int64_t{1}),
    movdqu_mx(int64_t{7}, int64_t{32}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{48}, int64_t{3}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{256}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{272}),
    movdqu_xm(int64_t{2}, int64_t{4}, int64_t{288}),
    movdqu_xm(int64_t{3}, int64_t{4}, int64_t{304}),
    movdqu_mx(int64_t{7}, int64_t{64}, int64_t{0}),
    movdqu_mx(int64_t{7}, int64_t{80}, int64_t{1}),
    movdqu_mx(int64_t{7}, int64_t{96}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{112}, int64_t{3}),
    jmp("Lr5jp_rb")
  );
  return a10;
}

/// Emit `Lr5j_prog_ac` (dispatched via flt=15, bpp=6 mode0=AC-first / bpp=7 mode1=AC-refine; r11 = send).
/// Frame (336B): [0]=dp, [8]=s_base, [16]=st_ptr, [24]=mode, [32]=nblks, [40]=s_end, [48]=ss, [56]=se, [64]=al,
/// [72]=p1v, [80]=m1v, [88]=nv, [96]=bw, [104]=cbw, [112]=blk, [120]=bx, [128]=by, [136..167]=snap(src,bb,bc,eb).
[[nodiscard]] AlVal xa_r5x_jpeg_prog_ac_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5j_prog_ac"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{336}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{2}),
    mov_rr(int64_t{15}, int64_t{1}),
    sub_ri(int64_t{9}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{9}),
    mov_rr(int64_t{0}, int64_t{11}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{40}, int64_t{0}),
    mov_rr(int64_t{5}, int64_t{0}),
    sub_ri(int64_t{5}, int64_t{4}),
    add_rr(int64_t{8}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{8}),
    mov_rm(int64_t{3}, int64_t{8}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{2}),
    mov_rm(int64_t{12}, int64_t{8}, int64_t{8}),
    mov_rm(int64_t{13}, int64_t{8}, int64_t{16}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{24}),
    mov_mr(int64_t{4}, int64_t{112}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{32}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{1}),
    mov_rm(int64_t{14}, int64_t{8}, int64_t{40}),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{48}),
    mov_rr(int64_t{7}, int64_t{6}),
    and_ri(int64_t{7}, int64_t{63}),
    mov_mr(int64_t{4}, int64_t{48}, int64_t{7}),
    mov_rr(int64_t{7}, int64_t{6}),
    shr_ri(int64_t{7}, int64_t{8}),
    and_ri(int64_t{7}, int64_t{63}),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{7}),
    mov_rr(int64_t{1}, int64_t{6}),
    shr_ri(int64_t{1}, int64_t{16}),
    and_ri(int64_t{1}, int64_t{15}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{1}),
    mov_ri(int64_t{7}, int64_t{1}),
    shl_rcl(int64_t{7}),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{7}),
    neg_r(int64_t{7}),
    mov_mr(int64_t{4}, int64_t{80}, int64_t{7}),
    mov_rr(int64_t{7}, int64_t{6}),
    shr_ri(int64_t{7}, int64_t{24}),
    and_ri(int64_t{7}, int64_t{65535}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{7}),
    mov_rr(int64_t{7}, int64_t{6}),
    shr_ri(int64_t{7}, int64_t{40}),
    and_ri(int64_t{7}, int64_t{65535}),
    mov_mr(int64_t{4}, int64_t{104}, int64_t{7}),
    xor_rr(int64_t{2}, int64_t{2}),
    div_r(int64_t{7}),
    mov_mr(int64_t{4}, int64_t{128}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{120}, int64_t{2}),
    label("Lr5jp_blp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{112}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{32}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5jp_ok"),
    mov_mr(int64_t{4}, int64_t{136}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{144}, int64_t{12}),
    mov_mr(int64_t{4}, int64_t{152}, int64_t{13}),
    mov_mr(int64_t{4}, int64_t{160}, int64_t{14}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{128}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{96}),
    imul_rr(int64_t{7}, int64_t{6}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{120}),
    add_rr(int64_t{7}, int64_t{6}),
    shl_ri(int64_t{7}, int64_t{7}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{0}),
    add_rr(int64_t{7}, int64_t{6}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{24}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5jp_f0"),
    jmp("Lr5jp_r0")
  );
  const auto a1 = xa_r5p_ac_ref_onto(xa_r5p_ac_first_onto(a0));
  const auto a2 = xa_asm(
    a1,
    label("Lr5jp_next"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{112}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{112}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{120}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{104}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("b", "Lr5jp_bxok"),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{128}),
    add_ri(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{128}, int64_t{1}),
    label("Lr5jp_bxok"),
    mov_mr(int64_t{4}, int64_t{120}, int64_t{0}),
    jmp("Lr5jp_blp"),
    label("Lr5jp_rb"),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{136}),
    mov_rm(int64_t{12}, int64_t{4}, int64_t{144}),
    mov_rm(int64_t{13}, int64_t{4}, int64_t{152}),
    mov_rm(int64_t{14}, int64_t{4}, int64_t{160}),
    mov_ri(int64_t{7}, int64_t{2}),
    jmp("Lr5jp_fin"),
    label("Lr5jp_ok"),
    mov_ri(int64_t{7}, int64_t{1}),
    label("Lr5jp_fin"),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{16}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{8}),
    sub_rr(int64_t{3}, int64_t{2}),
    mov_mr(int64_t{8}, int64_t{0}, int64_t{3}),
    mov_mr(int64_t{8}, int64_t{8}, int64_t{12}),
    mov_mr(int64_t{8}, int64_t{16}, int64_t{13}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{112}),
    mov_mr(int64_t{8}, int64_t{24}, int64_t{0}),
    mov_mr(int64_t{8}, int64_t{40}, int64_t{14}),
    mov_mr(int64_t{8}, int64_t{56}, int64_t{7}),
    add_ri(int64_t{4}, int64_t{336}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    jmp(int64_t{29})
  );
  return a2;
}

/// Zero-loop, zero-branch, zero-scratch exact 32-bit SSE2 WHT4x4 on [rsp+128..159] (s16[16]) for Lr5v_vp8_res.
// local
[[nodiscard]] AlVal xa_r5f_wht_onto(auto acc) {
  const auto bf = [=](auto a) -> AlVal {
    return xa_r4x_sse2(
      xa_r4x_sse2(
        xa_r4x_sse2(
          xa_r4x_sse2(
            xa_asm(
              xa_r4x_sse2(
                xa_r4x_sse2(
                  xa_r4x_sse2(
                    xa_r4x_sse2(
                      xa_asm(a, movdqa_xx(int64_t{4}, int64_t{0}), movdqa_xx(int64_t{5}, int64_t{1})),
                      int64_t{254},
                      int64_t{4},
                      int64_t{3}
                    ),
                    int64_t{250},
                    int64_t{0},
                    int64_t{3}
                  ),
                  int64_t{254},
                  int64_t{5},
                  int64_t{2}
                ),
                int64_t{250},
                int64_t{1},
                int64_t{2}
              ),
              movdqa_xx(int64_t{2}, int64_t{4}),
              movdqa_xx(int64_t{3}, int64_t{0})
            ),
            int64_t{250},
            int64_t{2},
            int64_t{5}
          ),
          int64_t{254},
          int64_t{4},
          int64_t{5}
        ),
        int64_t{250},
        int64_t{3},
        int64_t{1}
      ),
      int64_t{254},
      int64_t{0},
      int64_t{1}
    );
  };
  const auto tr4d = [=](auto a) -> AlVal {
    return xa_r4x_sse2(
      xa_r4x_sse2(
        xa_r4x_sse2(
          xa_r4x_sse2(
            xa_asm(
              xa_r4x_sse2(
                xa_r4x_sse2(
                  xa_r4x_sse2(
                    xa_r4x_sse2(
                      xa_asm(
                        a,
                        movdqa_xx(int64_t{5}, int64_t{4}),
                        movdqa_xx(int64_t{6}, int64_t{2}),
                        movdqa_xx(int64_t{7}, int64_t{2})
                      ),
                      int64_t{98},
                      int64_t{5},
                      int64_t{0}
                    ),
                    int64_t{106},
                    int64_t{4},
                    int64_t{0}
                  ),
                  int64_t{98},
                  int64_t{6},
                  int64_t{3}
                ),
                int64_t{106},
                int64_t{7},
                int64_t{3}
              ),
              movdqa_xx(int64_t{0}, int64_t{5}),
              movdqa_xx(int64_t{1}, int64_t{5}),
              movdqa_xx(int64_t{2}, int64_t{4}),
              movdqa_xx(int64_t{3}, int64_t{4})
            ),
            int64_t{108},
            int64_t{0},
            int64_t{6}
          ),
          int64_t{109},
          int64_t{1},
          int64_t{6}
        ),
        int64_t{108},
        int64_t{2},
        int64_t{7}
      ),
      int64_t{109},
      int64_t{3},
      int64_t{7}
    );
  };
  const auto a0 = xa_r4x_raw(
    xa_r4x_sse2(
      xa_r4x_sse2(
        xa_r4x_sse2(
          xa_r4x_sse2(
            xa_asm(
              acc,
              movdqu_xm(int64_t{0}, int64_t{4}, int64_t{128}),
              movdqu_xm(int64_t{2}, int64_t{4}, int64_t{144}),
              movdqa_xx(int64_t{1}, int64_t{0}),
              movdqa_xx(int64_t{3}, int64_t{2})
            ),
            int64_t{97},
            int64_t{0},
            int64_t{0}
          ),
          int64_t{105},
          int64_t{1},
          int64_t{1}
        ),
        int64_t{97},
        int64_t{2},
        int64_t{2}
      ),
      int64_t{105},
      int64_t{3},
      int64_t{3}
    ),
    sexp(
      int64_t{102},
      int64_t{15},
      int64_t{114},
      int64_t{224},
      int64_t{16},
      int64_t{102},
      int64_t{15},
      int64_t{114},
      int64_t{225},
      int64_t{16},
      int64_t{102},
      int64_t{15},
      int64_t{114},
      int64_t{226},
      int64_t{16},
      int64_t{102},
      int64_t{15},
      int64_t{114},
      int64_t{227},
      int64_t{16}
    )
  );
  const auto a1 = tr4d(bf(a0));
  const auto a2 = xa_r4x_raw(
    bf(xa_r4x_sse2(
      xa_asm(
        a1,
        mov_ri(int64_t{0}, int64_t{3}),
        movq_xr(int64_t{5}, int64_t{0}),
        pshufd_xxi(int64_t{5}, int64_t{5}, int64_t{0})
      ),
      int64_t{254},
      int64_t{0},
      int64_t{5}
    )),
    sexp(
      int64_t{102},
      int64_t{15},
      int64_t{114},
      int64_t{228},
      int64_t{3},
      int64_t{102},
      int64_t{15},
      int64_t{114},
      int64_t{224},
      int64_t{3},
      int64_t{102},
      int64_t{15},
      int64_t{114},
      int64_t{226},
      int64_t{3},
      int64_t{102},
      int64_t{15},
      int64_t{114},
      int64_t{227},
      int64_t{3}
    )
  );
  const auto a3 = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_r4x_raw(
        tr4d(a2),
        sexp(
          int64_t{102},
          int64_t{15},
          int64_t{114},
          int64_t{240},
          int64_t{16},
          int64_t{102},
          int64_t{15},
          int64_t{114},
          int64_t{241},
          int64_t{16},
          int64_t{102},
          int64_t{15},
          int64_t{114},
          int64_t{242},
          int64_t{16},
          int64_t{102},
          int64_t{15},
          int64_t{114},
          int64_t{243},
          int64_t{16},
          int64_t{102},
          int64_t{15},
          int64_t{114},
          int64_t{224},
          int64_t{16},
          int64_t{102},
          int64_t{15},
          int64_t{114},
          int64_t{225},
          int64_t{16},
          int64_t{102},
          int64_t{15},
          int64_t{114},
          int64_t{226},
          int64_t{16},
          int64_t{102},
          int64_t{15},
          int64_t{114},
          int64_t{227},
          int64_t{16}
        )
      ),
      int64_t{107},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{107},
    int64_t{2},
    int64_t{3}
  );
  const auto a4 = xa_r4x_sse2(
    xa_r4x_sse2(
      xa_r4x_sse2(
        xa_asm(
          a3,
          movdqu_mx(int64_t{4}, int64_t{128}, int64_t{0}),
          movdqu_mx(int64_t{4}, int64_t{144}, int64_t{2})
        ),
        int64_t{235},
        int64_t{0},
        int64_t{2}
      ),
      int64_t{116},
      int64_t{0},
      int64_t{11}
    ),
    int64_t{215},
    int64_t{0},
    int64_t{0}
  );
  return xa_asm(
    a4,
    mov_rm(int64_t{2}, int64_t{4}, int64_t{312}),
    mov_rr(int64_t{6}, int64_t{2}),
    or_ri(int64_t{6}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{65535}),
    cmovcc("ne", int64_t{2}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{312}, int64_t{2}),
    jmp("Lr5vf_ystart")
  );
}

/// Emit Y/U/V per-MB fused recon+token-decode loop body for Lr5v_vp8_res (32B L1D-hot coeffs at [rsp+928..1695]).
/// r6 packs (bidx | (nzb << 8) | (first_k << 16)) & r5 advances +32/block (0 [rsp+56]/[rsp+72]/[rsp+288] traffic!).
// local
[[nodiscard]] AlVal xa_r5f_mb_body_onto(auto acc) {
  return xa_asm(
    xa_r4x_raw(
      xa_asm(
        xa_r4x_raw(
          xa_asm(
            xa_r5v_norm_b0(
              xa_asm(
                xa_r4x_raw(
                  xa_asm(
                    acc,
                    label("Lr5vf_ystart"),
                    mov_rm(int64_t{7}, int64_t{4}, int64_t{280}),
                    mov_rm(int64_t{0}, int64_t{4}, int64_t{304}),
                    mov_ri(int64_t{6}, int64_t{65536}),
                    mov_rr(int64_t{10}, int64_t{15}),
                    cmp_ri(int64_t{0}, int64_t{0}),
                    jcc("e", "Lr5vf_ysa"),
                    xor_rr(int64_t{6}, int64_t{6}),
                    add_ri(int64_t{10}, int64_t{792}),
                    label("Lr5vf_ysa"),
                    movzx_rm16(int64_t{1}, int64_t{7}, int64_t{0}),
                    mov_mr(int64_t{4}, int64_t{88}, int64_t{1}),
                    movzx_rm16(int64_t{1}, int64_t{7}, int64_t{2}),
                    mov_mr(int64_t{4}, int64_t{96}, int64_t{1}),
                    mov_rr(int64_t{5}, int64_t{4}),
                    add_ri(int64_t{5}, int64_t{928}),
                    label("Lr5vf_blp"),
                    mov_rr(int64_t{0}, int64_t{6}),
                    and_ri(int64_t{0}, int64_t{31}),
                    cmp_ri(int64_t{0}, int64_t{24}),
                    jcc("ae", "Lr5vf_recon"),
                    cmp_ri(int64_t{0}, int64_t{16}),
                    jcc("ne", "Lr5vf_bctx"),
                    mov_rm(int64_t{7}, int64_t{4}, int64_t{280}),
                    mov_ri(int64_t{6}, int64_t{16}),
                    mov_rr(int64_t{10}, int64_t{15}),
                    add_ri(int64_t{10}, int64_t{528}),
                    movzx_rm16(int64_t{1}, int64_t{7}, int64_t{8}),
                    mov_mr(int64_t{4}, int64_t{88}, int64_t{1}),
                    movzx_rm16(int64_t{1}, int64_t{7}, int64_t{10}),
                    mov_mr(int64_t{4}, int64_t{96}, int64_t{1}),
                    label("Lr5vf_bctx"),
                    mov_rr(int64_t{2}, int64_t{0}),
                    add_rr(int64_t{2}, int64_t{15}),
                    movzx_rm8(int64_t{2}, int64_t{2}, int64_t{1344}),
                    and_ri(int64_t{6}, int64_t{65567}),
                    mov_rr(int64_t{7}, int64_t{2}),
                    shl_ri(int64_t{7}, int64_t{8}),
                    or_rr(int64_t{6}, int64_t{7}),
                    mov_rr(int64_t{1}, int64_t{2}),
                    and_ri(int64_t{1}, int64_t{15}),
                    shr_ri(int64_t{2}, int64_t{4})
                  ),
                  sexp(
                    int64_t{68},
                    int64_t{15},
                    int64_t{182},
                    int64_t{140},
                    int64_t{12},
                    int64_t{192},
                    int64_t{6},
                    int64_t{0},
                    int64_t{0},
                    int64_t{15},
                    int64_t{182},
                    int64_t{188},
                    int64_t{20},
                    int64_t{208},
                    int64_t{6},
                    int64_t{0},
                    int64_t{0}
                  )
                ),
                add_rr(int64_t{9}, int64_t{7}),
                mov_rr(int64_t{8}, int64_t{6}),
                shr_ri(int64_t{8}, int64_t{16}),
                jmp("Lr5vf_dec_blk"),
                label("Lr5vf_blk_emp_n")
              ),
              int64_t{6}
            ),
            label("Lr5vf_blk_emp"),
            mov_rr(int64_t{0}, int64_t{6}),
            and_ri(int64_t{0}, int64_t{31}),
            cmp_ri(int64_t{0}, int64_t{24}),
            jcc("e", "Lr5vf_y2_emp"),
            xor_rr(int64_t{11}, int64_t{11}),
            mov_rr(int64_t{2}, int64_t{6}),
            shr_ri(int64_t{2}, int64_t{8}),
            mov_rr(int64_t{1}, int64_t{2}),
            and_ri(int64_t{1}, int64_t{15}),
            shr_ri(int64_t{2}, int64_t{4}),
            and_ri(int64_t{2}, int64_t{15})
          ),
          sexp(
            int64_t{68},
            int64_t{136},
            int64_t{132},
            int64_t{4},
            int64_t{160},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{68},
            int64_t{136},
            int64_t{156},
            int64_t{12},
            int64_t{192},
            int64_t{6},
            int64_t{0},
            int64_t{0},
            int64_t{68},
            int64_t{136},
            int64_t{156},
            int64_t{20},
            int64_t{208},
            int64_t{6},
            int64_t{0},
            int64_t{0}
          )
        ),
        add_ri(int64_t{6}, int64_t{1}),
        add_ri(int64_t{5}, int64_t{32}),
        jmp("Lr5vf_blp"),
        label("Lr5vf_y2_emp"),
        xor_rr(int64_t{2}, int64_t{2}),
        mov_mr8(int64_t{4}, int64_t{1736}, int64_t{2}),
        mov_mr8(int64_t{4}, int64_t{1752}, int64_t{2}),
        jmp("Lr5vf_ystart"),
        label("Lr5vf_fin_yuv"),
        mov_rr(int64_t{7}, int64_t{6}),
        shr_ri(int64_t{7}, int64_t{16}),
        xor_rr(int64_t{11}, int64_t{11}),
        mov_ri(int64_t{1}, int64_t{11}),
        cmp_rr(int64_t{8}, int64_t{7}),
        cmovcc("g", int64_t{11}, int64_t{1}),
        mov_rr(int64_t{2}, int64_t{6}),
        shr_ri(int64_t{2}, int64_t{8}),
        mov_rr(int64_t{1}, int64_t{2}),
        and_ri(int64_t{1}, int64_t{15}),
        shr_ri(int64_t{2}, int64_t{4}),
        and_ri(int64_t{2}, int64_t{15})
      ),
      sexp(
        int64_t{68},
        int64_t{136},
        int64_t{132},
        int64_t{4},
        int64_t{160},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{68},
        int64_t{136},
        int64_t{156},
        int64_t{12},
        int64_t{192},
        int64_t{6},
        int64_t{0},
        int64_t{0},
        int64_t{68},
        int64_t{136},
        int64_t{156},
        int64_t{20},
        int64_t{208},
        int64_t{6},
        int64_t{0},
        int64_t{0}
      )
    ),
    movzx_rm16(int64_t{7}, int64_t{5}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{8}),
    sub_ri(int64_t{2}, int64_t{1}),
    cmp_ri(int64_t{8}, int64_t{1}),
    cmovcc("e", int64_t{2}, int64_t{7}),
    cmp_ri(int64_t{11}, int64_t{0}),
    cmovcc("e", int64_t{2}, int64_t{11}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{312}),
    mov_rr(int64_t{1}, int64_t{7}),
    or_ri(int64_t{1}, int64_t{2}),
    cmp_ri(int64_t{2}, int64_t{0}),
    cmovcc("ne", int64_t{7}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{312}, int64_t{7}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{5}, int64_t{32}),
    jmp("Lr5vf_blp")
  );
}

/// Phase B of Lr5v_vp8_res: register-promoted (r5=cur_meta, r12=cptr, r13=dst, r14=bidx) Y/U/V pred + IDCT on 768B L1D-hot coeffs!
// local
[[nodiscard]] AlVal xa_r5f_mb_recon_onto(auto acc) {
  return xa_asm(
    acc,
    label("Lr5vf_recon"),
    mov_rm(int64_t{5}, int64_t{4}, int64_t{80}),
    mov_mr(int64_t{4}, int64_t{192}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{1696}, int64_t{12}),
    mov_mr(int64_t{4}, int64_t{1704}, int64_t{13}),
    mov_mr(int64_t{4}, int64_t{1712}, int64_t{14}),
    mov_rm(int64_t{15}, int64_t{4}, int64_t{216}),
    mov_rm(int64_t{13}, int64_t{4}, int64_t{64}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{304}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vf_rif"),
    mov_rr(int64_t{7}, int64_t{13}),
    movzx_rm8(int64_t{0}, int64_t{5}, int64_t{4}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{40}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{256}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vf_ryh"),
    mov_ri(int64_t{10}, int64_t{1}),
    label("Lr5vf_ryh"),
    mov_ri(int64_t{9}, int64_t{16}),
    call("Lr5v_pred_sq"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{312}),
    and_ri(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vf_ruv"),
    xor_rr(int64_t{14}, int64_t{14}),
    mov_rr(int64_t{12}, int64_t{4}),
    add_ri(int64_t{12}, int64_t{928}),
    label("Lr5vf_rysl"),
    mov_rr(int64_t{6}, int64_t{14}),
    add_rr(int64_t{6}, int64_t{4}),
    movzx_rm8(int64_t{8}, int64_t{6}, int64_t{160}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{312}),
    and_ri(int64_t{2}, int64_t{1}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5vf_rys_ny"),
    mov_rr(int64_t{6}, int64_t{14}),
    shl_ri(int64_t{6}, int64_t{1}),
    add_rr(int64_t{6}, int64_t{4}),
    movzx_rm16(int64_t{2}, int64_t{6}, int64_t{128}),
    mov_mr16(int64_t{12}, int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{8}, int64_t{1}),
    jcc("g", "Lr5vf_rys_go"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5vf_rysn"),
    jmp("Lr5vf_rys_go"),
    label("Lr5vf_rys_ny"),
    cmp_ri(int64_t{8}, int64_t{1}),
    jcc("le", "Lr5vf_rysn"),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_mr16(int64_t{12}, int64_t{0}, int64_t{2}),
    label("Lr5vf_rys_go"),
    mov_rr(int64_t{10}, int64_t{12}),
    mov_rr(int64_t{7}, int64_t{13}),
    call("Lr5vi_sub"),
    label("Lr5vf_rysn"),
    add_ri(int64_t{14}, int64_t{1}),
    add_ri(int64_t{12}, int64_t{32}),
    add_ri(int64_t{13}, int64_t{4}),
    mov_rr(int64_t{1}, int64_t{14}),
    and_ri(int64_t{1}, int64_t{3}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5vf_rysl"),
    mov_rr(int64_t{1}, int64_t{15}),
    shl_ri(int64_t{1}, int64_t{2}),
    sub_ri(int64_t{1}, int64_t{16}),
    add_rr(int64_t{13}, int64_t{1}),
    cmp_ri(int64_t{14}, int64_t{16}),
    jcc("b", "Lr5vf_rysl"),
    jmp("Lr5vf_ruv"),
    label("Lr5vf_rif"),
    xor_rr(int64_t{1}, int64_t{1}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{40}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5vf_ria"),
    or_ri(int64_t{1}, int64_t{9}),
    label("Lr5vf_ria"),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{256}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5vf_rib"),
    or_ri(int64_t{1}, int64_t{2}),
    label("Lr5vf_rib"),
    add_ri(int64_t{2}, int64_t{1}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{248}),
    cmp_rr(int64_t{2}, int64_t{6}),
    jcc("ae", "Lr5vf_ric"),
    or_ri(int64_t{1}, int64_t{16}),
    label("Lr5vf_ric"),
    mov_mr(int64_t{4}, int64_t{208}, int64_t{1}),
    xor_rr(int64_t{14}, int64_t{14}),
    mov_rr(int64_t{12}, int64_t{4}),
    add_ri(int64_t{12}, int64_t{928}),
    label("Lr5vf_rifl"),
    mov_rr(int64_t{7}, int64_t{13}),
    lea_rip(int64_t{6}, "Lr5vf_fl16"),
    add_rr(int64_t{6}, int64_t{14}),
    movzx_rm8(int64_t{8}, int64_t{6}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{208}),
    or_rr(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{6}, int64_t{5}),
    add_rr(int64_t{6}, int64_t{14}),
    movzx_rm8(int64_t{0}, int64_t{6}, int64_t{4}),
    call("Lr5v_pred_four"),
    mov_rr(int64_t{6}, int64_t{14}),
    add_rr(int64_t{6}, int64_t{4}),
    movzx_rm8(int64_t{8}, int64_t{6}, int64_t{160}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5vf_rifn"),
    mov_rr(int64_t{10}, int64_t{12}),
    mov_rr(int64_t{7}, int64_t{13}),
    call("Lr5vi_sub"),
    label("Lr5vf_rifn"),
    add_ri(int64_t{14}, int64_t{1}),
    add_ri(int64_t{12}, int64_t{32}),
    add_ri(int64_t{13}, int64_t{4}),
    mov_rr(int64_t{1}, int64_t{14}),
    and_ri(int64_t{1}, int64_t{3}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5vf_rifl"),
    mov_rr(int64_t{1}, int64_t{15}),
    shl_ri(int64_t{1}, int64_t{2}),
    sub_ri(int64_t{1}, int64_t{16}),
    add_rr(int64_t{13}, int64_t{1}),
    cmp_ri(int64_t{14}, int64_t{16}),
    jcc("b", "Lr5vf_rifl"),
    label("Lr5vf_ruv"),
    shr_ri(int64_t{15}, int64_t{1}),
    mov_rm(int64_t{13}, int64_t{4}, int64_t{272}),
    mov_rr(int64_t{7}, int64_t{13}),
    movzx_rm8(int64_t{0}, int64_t{5}, int64_t{3}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{40}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{256}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vf_ruh"),
    mov_ri(int64_t{10}, int64_t{1}),
    label("Lr5vf_ruh"),
    mov_ri(int64_t{9}, int64_t{8}),
    call("Lr5v_pred_sq"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{312}),
    and_ri(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vf_rvp"),
    mov_ri(int64_t{14}, int64_t{16}),
    mov_rr(int64_t{12}, int64_t{4}),
    add_ri(int64_t{12}, int64_t{1440}),
    label("Lr5vf_rul"),
    mov_rr(int64_t{6}, int64_t{14}),
    add_rr(int64_t{6}, int64_t{4}),
    movzx_rm8(int64_t{8}, int64_t{6}, int64_t{160}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5vf_run"),
    mov_rr(int64_t{10}, int64_t{12}),
    mov_rr(int64_t{7}, int64_t{13}),
    call("Lr5vi_sub"),
    label("Lr5vf_run"),
    add_ri(int64_t{14}, int64_t{1}),
    add_ri(int64_t{12}, int64_t{32}),
    add_ri(int64_t{13}, int64_t{4}),
    mov_rr(int64_t{1}, int64_t{14}),
    and_ri(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5vf_rul"),
    mov_rr(int64_t{1}, int64_t{15}),
    shl_ri(int64_t{1}, int64_t{2}),
    sub_ri(int64_t{1}, int64_t{8}),
    add_rr(int64_t{13}, int64_t{1}),
    cmp_ri(int64_t{14}, int64_t{20}),
    jcc("b", "Lr5vf_rul"),
    label("Lr5vf_rvp"),
    mov_rm(int64_t{13}, int64_t{4}, int64_t{216}),
    mov_rr(int64_t{1}, int64_t{13}),
    shl_ri(int64_t{13}, int64_t{3}),
    shl_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{13}, int64_t{1}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{272}),
    add_rr(int64_t{13}, int64_t{1}),
    mov_rr(int64_t{7}, int64_t{13}),
    movzx_rm8(int64_t{0}, int64_t{5}, int64_t{3}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{40}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{256}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vf_rvh"),
    mov_ri(int64_t{10}, int64_t{1}),
    label("Lr5vf_rvh"),
    mov_ri(int64_t{9}, int64_t{8}),
    call("Lr5v_pred_sq"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{312}),
    and_ri(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vf_rdn"),
    mov_ri(int64_t{14}, int64_t{20}),
    mov_rr(int64_t{12}, int64_t{4}),
    add_ri(int64_t{12}, int64_t{1568}),
    label("Lr5vf_rvl"),
    mov_rr(int64_t{6}, int64_t{14}),
    add_rr(int64_t{6}, int64_t{4}),
    movzx_rm8(int64_t{8}, int64_t{6}, int64_t{160}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5vf_rvn"),
    mov_rr(int64_t{10}, int64_t{12}),
    mov_rr(int64_t{7}, int64_t{13}),
    call("Lr5vi_sub"),
    label("Lr5vf_rvn"),
    add_ri(int64_t{14}, int64_t{1}),
    add_ri(int64_t{12}, int64_t{32}),
    add_ri(int64_t{13}, int64_t{4}),
    mov_rr(int64_t{1}, int64_t{14}),
    and_ri(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5vf_rvl"),
    mov_rr(int64_t{1}, int64_t{15}),
    shl_ri(int64_t{1}, int64_t{2}),
    sub_ri(int64_t{1}, int64_t{8}),
    add_rr(int64_t{13}, int64_t{1}),
    cmp_ri(int64_t{14}, int64_t{24}),
    jcc("b", "Lr5vf_rvl"),
    label("Lr5vf_rdn"),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{192}),
    mov_rm(int64_t{15}, int64_t{4}, int64_t{200}),
    mov_rm(int64_t{12}, int64_t{4}, int64_t{1696}),
    mov_rm(int64_t{13}, int64_t{4}, int64_t{1704}),
    mov_rm(int64_t{14}, int64_t{4}, int64_t{1712}),
    jmp("Lr5vf_mbdone")
  );
}

/// Emit `Lr5v_vp8_res` (flt=20 mode=0 -> rt_r5_vp8_lpf_hw bit16=1, bit17=0, bit18=0, bit19=0):
/// Fused whole-row VP8 per-MB 768B L1D-hot decode-then-recon + LF-meta (0 STLF stalls, 0 107 KiB row_res, 0 per-blk swaps!).
/// Entry: r11=has_top|(mb_w<<1)|(send<<12), rsi=yuv_b, rdx=s_base, rcx=v8tab.
[[nodiscard]] AlVal xa_r5x_vp8_res_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5v_vp8_res"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{1760}),
    mov_mr(int64_t{4}, int64_t{240}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{200}, int64_t{1}),
    mov_rr(int64_t{15}, int64_t{1}),
    pxor_xx(int64_t{11}, int64_t{11}),
    mov_ri(int64_t{0}, int64_t{134154239}),
    movq_xr(int64_t{12}, int64_t{0}),
    pshufd_xxi(int64_t{12}, int64_t{12}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{-134088703}),
    movq_xr(int64_t{13}, int64_t{0}),
    pshufd_xxi(int64_t{13}, int64_t{13}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1316703867}),
    movq_xr(int64_t{14}, int64_t{0}),
    pshufd_xxi(int64_t{14}, int64_t{14}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{-1970500980}),
    movq_xr(int64_t{15}, int64_t{0}),
    pshufd_xxi(int64_t{15}, int64_t{15}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{11}),
    and_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{40}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{11}),
    shr_ri(int64_t{1}, int64_t{1}),
    and_ri(int64_t{1}, int64_t{2047}),
    mov_mr(int64_t{4}, int64_t{248}, int64_t{1}),
    shr_ri(int64_t{11}, int64_t{12}),
    add_rr(int64_t{11}, int64_t{2}),
    sub_ri(int64_t{11}, int64_t{4}),
    mov_mr(int64_t{4}, int64_t{48}, int64_t{11}),
    mov_rr(int64_t{7}, int64_t{1}),
    shl_ri(int64_t{7}, int64_t{4}),
    mov_mr(int64_t{4}, int64_t{216}, int64_t{7}),
    mov_rr(int64_t{8}, int64_t{7}),
    shl_ri(int64_t{8}, int64_t{6}),
    mov_rr(int64_t{9}, int64_t{7}),
    shl_ri(int64_t{9}, int64_t{3}),
    add_rr(int64_t{8}, int64_t{9}),
    add_rr(int64_t{8}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{264}, int64_t{8}),
    mov_rr(int64_t{9}, int64_t{1}),
    shl_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{9}, int64_t{103}),
    and_ri(int64_t{9}, int64_t{-8}),
    add_rr(int64_t{9}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{904}, int64_t{9}),
    mov_rm(int64_t{3}, int64_t{8}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{2}),
    mov_rm(int64_t{12}, int64_t{8}, int64_t{8}),
    mov_rm(int64_t{13}, int64_t{8}, int64_t{16}),
    sub_ri(int64_t{13}, int64_t{1}),
    mov_rm(int64_t{14}, int64_t{8}, int64_t{24}),
    cmp_ri(int64_t{14}, int64_t{-7}),
    jcc("ge", "Lr5vf_shi"),
    xor_rr(int64_t{12}, int64_t{12}),
    jmp("Lr5vf_shd"),
    label("Lr5vf_shi"),
    mov_ri(int64_t{1}, int64_t{56}),
    sub_rr(int64_t{1}, int64_t{14}),
    shl_rcl(int64_t{12}),
    label("Lr5vf_shd"),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{256}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{1744}, int64_t{0}),
    mov_mr8(int64_t{4}, int64_t{1752}, int64_t{0}),
    label("Lr5vf_mloop"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{256}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{248}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5vf_allok"),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{12}),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{13}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{14}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{1744}),
    mov_mr(int64_t{4}, int64_t{232}, int64_t{6}),
    movzx_rm8(int64_t{6}, int64_t{4}, int64_t{1752}),
    mov_mr(int64_t{4}, int64_t{224}, int64_t{6}),
    mov_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{2}),
    add_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{2}),
    add_rr(int64_t{5}, int64_t{15}),
    add_ri(int64_t{5}, int64_t{1456}),
    mov_mr(int64_t{4}, int64_t{80}, int64_t{5}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{216}),
    mov_rr(int64_t{8}, int64_t{7}),
    shl_ri(int64_t{8}, int64_t{5}),
    mov_rr(int64_t{9}, int64_t{0}),
    shl_ri(int64_t{9}, int64_t{4}),
    add_rr(int64_t{8}, int64_t{9}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{240}),
    add_rr(int64_t{8}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{8}),
    mov_rr(int64_t{8}, int64_t{7}),
    shl_ri(int64_t{8}, int64_t{6}),
    mov_rr(int64_t{9}, int64_t{7}),
    shl_ri(int64_t{9}, int64_t{3}),
    sub_rr(int64_t{8}, int64_t{9}),
    mov_rr(int64_t{9}, int64_t{0}),
    shl_ri(int64_t{9}, int64_t{3}),
    add_rr(int64_t{8}, int64_t{9}),
    add_rr(int64_t{8}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{272}, int64_t{8}),
    mov_rr(int64_t{7}, int64_t{0}),
    shl_ri(int64_t{7}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{264}),
    add_rr(int64_t{7}, int64_t{11}),
    movzx_rm16(int64_t{7}, int64_t{7}, int64_t{96}),
    movq_xr(int64_t{0}, int64_t{7}),
    lea_rip(int64_t{1}, "Lr5v_ntu_tab"),
    movdqu_xm(int64_t{1}, int64_t{1}, int64_t{0}),
    movdqu_xm(int64_t{2}, int64_t{1}, int64_t{16}),
    movdqu_xm(int64_t{3}, int64_t{1}, int64_t{32})
  );
  const auto a0n = xa_asm(
    xa_r4x_sse2(
      xa_r4x_sse2(
        xa_r4x_sse2(
          xa_r4x_sse38(a0, int64_t{0}, int64_t{0}, int64_t{1}),
          int64_t{219},
          int64_t{0},
          int64_t{2}
        ),
        int64_t{116},
        int64_t{0},
        int64_t{11}
      ),
      int64_t{223},
      int64_t{0},
      int64_t{3}
    ),
    movdqu_mx(int64_t{4}, int64_t{1728}, int64_t{0}),
    movzx_rm8(int64_t{0}, int64_t{5}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{304}, int64_t{0}),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{312}, int64_t{2}),
    movdqu_mx(int64_t{4}, int64_t{160}, int64_t{11}),
    movdqu_mx(int64_t{4}, int64_t{176}, int64_t{11}),
    movzx_rm8(int64_t{1}, int64_t{5}, int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vf_noskip"),
    mov_mr(int64_t{4}, int64_t{1728}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{1744}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vf_recon"),
    mov_mr8(int64_t{4}, int64_t{1736}, int64_t{2}),
    mov_mr8(int64_t{4}, int64_t{1752}, int64_t{2}),
    jmp("Lr5vf_recon"),
    label("Lr5vf_noskip"),
    movzx_rm8(int64_t{0}, int64_t{5}, int64_t{0}),
    and_ri(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{1}),
    add_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{1}, int64_t{15}),
    add_ri(int64_t{1}, int64_t{1408}),
    mov_mr(int64_t{4}, int64_t{280}, int64_t{1}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{304}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vf_ystart"),
    mov_ri(int64_t{6}, int64_t{24}),
    xor_rr(int64_t{8}, int64_t{8}),
    mov_rr(int64_t{10}, int64_t{15}),
    add_ri(int64_t{10}, int64_t{264}),
    mov_rr(int64_t{5}, int64_t{4}),
    add_ri(int64_t{5}, int64_t{128}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{280}),
    movzx_rm16(int64_t{0}, int64_t{7}, int64_t{4}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
    movzx_rm16(int64_t{0}, int64_t{7}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
    movzx_rm8(int64_t{9}, int64_t{4}, int64_t{1736}),
    movzx_rm8(int64_t{1}, int64_t{4}, int64_t{1752}),
    add_rr(int64_t{9}, int64_t{1}),
    jmp("Lr5vf_dec_blk"),
    label("Lr5vf_blk_ret_n")
  );
  const auto a0b = xa_asm(
    xa_r5v_norm_b0(a0n, int64_t{6}),
    label("Lr5vf_blk_ret"),
    mov_rr(int64_t{0}, int64_t{6}),
    and_ri(int64_t{0}, int64_t{31}),
    cmp_ri(int64_t{0}, int64_t{24}),
    jcc("ne", "Lr5vf_fin_yuv"),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_ri(int64_t{1}, int64_t{11}),
    cmp_ri(int64_t{8}, int64_t{0}),
    cmovcc("ne", int64_t{2}, int64_t{1}),
    mov_mr8(int64_t{4}, int64_t{1736}, int64_t{2}),
    mov_mr8(int64_t{4}, int64_t{1752}, int64_t{2}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5vf_ystart"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{312}, int64_t{0})
  );
  const auto a1 = xa_asm(
    xa_r5v_dec_blk_param(
      xa_r5f_mb_recon_onto(xa_r5f_mb_body_onto(xa_r5f_wht_onto(a0b))),
      "Lr5vf_",
      true
    ),
    label("Lr5vf_mbdone"),
    pxor_xx(int64_t{11}, int64_t{11}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{1728})
  );
  const auto a2 = xa_asm(
    xa_r5x_sse2(
      xa_r5x_sse2(a1, int64_t{116}, int64_t{1}, int64_t{11}),
      int64_t{215},
      int64_t{7},
      int64_t{1}
    ),
    xor_ri(int64_t{7}, int64_t{511}),
    and_ri(int64_t{7}, int64_t{511}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{256}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{264}),
    add_rr(int64_t{1}, int64_t{11}),
    mov_mr16(int64_t{1}, int64_t{96}, int64_t{7}),
    movzx_rm8(int64_t{2}, int64_t{5}, int64_t{0}),
    and_ri(int64_t{2}, int64_t{3}),
    shl_ri(int64_t{2}, int64_t{1}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{304}),
    or_rr(int64_t{2}, int64_t{6}),
    shl_ri(int64_t{2}, int64_t{2}),
    add_rr(int64_t{2}, int64_t{11}),
    mov_rm32(int64_t{2}, int64_t{2}, int64_t{64}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("ne", "Lr5vf_lfst"),
    movzx_rm8(int64_t{7}, int64_t{5}, int64_t{1}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("ne", "Lr5vf_lfsk"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{312}),
    and_ri(int64_t{7}, int64_t{2}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("ne", "Lr5vf_lfst"),
    label("Lr5vf_lfsk"),
    or_ri(int64_t{2}, int64_t{16777216}),
    label("Lr5vf_lfst"),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{2}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{904}),
    add_rr(int64_t{1}, int64_t{11}),
    mov_mr32(int64_t{1}, int64_t{0}, int64_t{2}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{256}, int64_t{0}),
    jmp("Lr5vf_mloop"),
    label("Lr5vf_eof"),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{8}),
    mov_rm(int64_t{12}, int64_t{4}, int64_t{16}),
    mov_rm(int64_t{13}, int64_t{4}, int64_t{24}),
    mov_rm(int64_t{14}, int64_t{4}, int64_t{32}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{232}),
    mov_mr(int64_t{4}, int64_t{1744}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{224}),
    mov_mr8(int64_t{4}, int64_t{1752}, int64_t{0}),
    mov_ri(int64_t{7}, int64_t{2}),
    jmp("Lr5vf_fin"),
    label("Lr5vf_allok"),
    mov_ri(int64_t{7}, int64_t{1}),
    label("Lr5vf_fin"),
    cmp_ri(int64_t{14}, int64_t{52}),
    jcc("le", "Lr5vf_fok"),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{0}),
    cmp_rr(int64_t{3}, int64_t{2}),
    jcc("be", "Lr5vf_fok"),
    sub_ri(int64_t{14}, int64_t{8}),
    sub_ri(int64_t{3}, int64_t{1}),
    label("Lr5vf_fok"),
    cmp_ri(int64_t{14}, int64_t{-7}),
    jcc("ge", "Lr5vf_sho"),
    xor_rr(int64_t{12}, int64_t{12}),
    jmp("Lr5vf_shod"),
    label("Lr5vf_sho"),
    mov_ri(int64_t{1}, int64_t{56}),
    sub_rr(int64_t{1}, int64_t{14}),
    shr_rcl(int64_t{12}),
    label("Lr5vf_shod"),
    pxor_xx(int64_t{0}, int64_t{0}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{1744})
  );
  const auto a3 = xa_asm(
    xa_r5x_sse2(
      xa_r5x_sse2(a2, int64_t{116}, int64_t{1}, int64_t{0}),
      int64_t{215},
      int64_t{6},
      int64_t{1}
    ),
    xor_ri(int64_t{6}, int64_t{511}),
    and_ri(int64_t{6}, int64_t{511}),
    mov_rm(int64_t{5}, int64_t{4}, int64_t{264}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{0}),
    sub_rr(int64_t{3}, int64_t{2}),
    add_ri(int64_t{13}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{0}, int64_t{3}),
    mov_mr(int64_t{5}, int64_t{8}, int64_t{12}),
    mov_mr(int64_t{5}, int64_t{16}, int64_t{13}),
    mov_mr(int64_t{5}, int64_t{24}, int64_t{14}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{256}),
    mov_mr(int64_t{5}, int64_t{40}, int64_t{0}),
    mov_mr(int64_t{5}, int64_t{48}, int64_t{6}),
    mov_mr(int64_t{5}, int64_t{56}, int64_t{7}),
    add_ri(int64_t{4}, int64_t{1760}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
  return a3;
}

/// Emit exact RFC 6386 VP8 4x4 IDCT add for one block at r10=cptr (s16[16]), r7=dst_ptr, r15=stride, r8=eob.
/// Clobbers rax,rbx,rcx,rdx,rsi,r9,r11,xmm0..11 (preserves r12..r14 & xmm12..15 on all paths incl. Lr5vi_fulla).
// local
[[nodiscard]] AlVal xa_r5v_idct_one_onto(auto acc) {
  const auto a0 = xa_asm(acc, label("Lr5vi_sub"), mov_rr(int64_t{11}, int64_t{10}));
  const auto a1 = xa_r4x_sse2(
    xa_r4x_raw(
      xa_asm(
        xa_r4x_raw(
          xa_asm(
            xa_r4x_sse2(
              xa_r4x_raw(
                xa_asm(
                  xa_r4x_raw(
                    xa_asm(
                      xa_r4x_raw(a0, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
                      cmp_ri(int64_t{8}, int64_t{1}),
                      jcc("g", "Lr5vi_full"),
                      add_ri(int64_t{0}, int64_t{4}),
                      sar_ri(int64_t{0}, int64_t{3}),
                      movq_xr(int64_t{1}, int64_t{0}),
                      pxor_xx(int64_t{2}, int64_t{2}),
                      mov_rr(int64_t{6}, int64_t{7})
                    ),
                    sexp(int64_t{102}, int64_t{15}, int64_t{110}, int64_t{6})
                  ),
                  add_rr(int64_t{6}, int64_t{15})
                ),
                sexp(int64_t{102}, int64_t{15}, int64_t{110}, int64_t{30})
              ),
              int64_t{98},
              int64_t{0},
              int64_t{3}
            ),
            add_rr(int64_t{6}, int64_t{15})
          ),
          sexp(int64_t{102}, int64_t{15}, int64_t{110}, int64_t{38})
        ),
        add_rr(int64_t{6}, int64_t{15})
      ),
      sexp(int64_t{102}, int64_t{15}, int64_t{110}, int64_t{30})
    ),
    int64_t{98},
    int64_t{4},
    int64_t{3}
  );
  const auto a2s = xa_asm(
    xa_r4x_raw(
      a1,
      sexp(
        int64_t{242},
        int64_t{15},
        int64_t{112},
        int64_t{201},
        int64_t{0},
        int64_t{102},
        int64_t{15},
        int64_t{108},
        int64_t{201},
        int64_t{102},
        int64_t{15},
        int64_t{96},
        int64_t{194},
        int64_t{102},
        int64_t{15},
        int64_t{96},
        int64_t{226},
        int64_t{102},
        int64_t{15},
        int64_t{237},
        int64_t{193},
        int64_t{102},
        int64_t{15},
        int64_t{237},
        int64_t{225},
        int64_t{102},
        int64_t{15},
        int64_t{103},
        int64_t{196}
      )
    ),
    movq_rx(int64_t{0}, int64_t{0}),
    pshufd_xxi(int64_t{0}, int64_t{0}, int64_t{78}),
    movq_rx(int64_t{2}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{7}),
    mov_mr32(int64_t{6}, int64_t{0}, int64_t{0}),
    shr_ri(int64_t{0}, int64_t{32}),
    add_rr(int64_t{6}, int64_t{15}),
    mov_mr32(int64_t{6}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{6}, int64_t{15}),
    mov_mr32(int64_t{6}, int64_t{0}, int64_t{2}),
    shr_ri(int64_t{2}, int64_t{32}),
    add_rr(int64_t{6}, int64_t{15}),
    mov_mr32(int64_t{6}, int64_t{0}, int64_t{2}),
    ret(),
    label("Lr5vi_full"),
    movdqu_xm(int64_t{0}, int64_t{10}, int64_t{0}),
    movdqu_xm(int64_t{2}, int64_t{10}, int64_t{16}),
    movdqa_xx(int64_t{4}, int64_t{0}),
    movdqa_xx(int64_t{5}, int64_t{0}),
    movdqa_xx(int64_t{6}, int64_t{13})
  );
  const auto a2t = xa_asm(
    xa_r4x_raw(
      a2s,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{238},
        int64_t{226},
        int64_t{102},
        int64_t{15},
        int64_t{234},
        int64_t{234},
        int64_t{102},
        int64_t{65},
        int64_t{15},
        int64_t{101},
        int64_t{228},
        int64_t{102},
        int64_t{15},
        int64_t{101},
        int64_t{245},
        int64_t{102},
        int64_t{15},
        int64_t{235},
        int64_t{230},
        int64_t{102},
        int64_t{15},
        int64_t{215},
        int64_t{196}
      )
    ),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vi_fulla"),
    pshufd_xxi(int64_t{1}, int64_t{0}, int64_t{78}),
    pshufd_xxi(int64_t{3}, int64_t{2}, int64_t{78}),
    movdqa_xx(int64_t{6}, int64_t{14}),
    movdqa_xx(int64_t{7}, int64_t{15}),
    movdqa_xx(int64_t{4}, int64_t{0}),
    movdqa_xx(int64_t{5}, int64_t{0}),
    movdqa_xx(int64_t{8}, int64_t{1}),
    movdqa_xx(int64_t{9}, int64_t{1}),
    movdqa_xx(int64_t{10}, int64_t{3}),
    movdqa_xx(int64_t{11}, int64_t{3})
  );
  const auto a2u = xa_asm(
    xa_r4x_raw(
      a2t,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{253},
        int64_t{226},
        int64_t{102},
        int64_t{15},
        int64_t{249},
        int64_t{234},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{229},
        int64_t{199},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{253},
        int64_t{193},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{229},
        int64_t{214},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{253},
        int64_t{211},
        int64_t{102},
        int64_t{69},
        int64_t{15},
        int64_t{249},
        int64_t{194},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{229},
        int64_t{206},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{253},
        int64_t{201},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{229},
        int64_t{223},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{253},
        int64_t{219},
        int64_t{102},
        int64_t{69},
        int64_t{15},
        int64_t{253},
        int64_t{203}
      )
    ),
    movdqa_xx(int64_t{0}, int64_t{4}),
    movdqa_xx(int64_t{3}, int64_t{4}),
    movdqa_xx(int64_t{1}, int64_t{5}),
    movdqa_xx(int64_t{2}, int64_t{5})
  );
  const auto a2v = xa_asm(
    xa_r4x_raw(
      a2u,
      sexp(
        int64_t{102},
        int64_t{65},
        int64_t{15},
        int64_t{253},
        int64_t{193},
        int64_t{102},
        int64_t{65},
        int64_t{15},
        int64_t{249},
        int64_t{217},
        int64_t{102},
        int64_t{65},
        int64_t{15},
        int64_t{253},
        int64_t{200},
        int64_t{102},
        int64_t{65},
        int64_t{15},
        int64_t{249},
        int64_t{208},
        int64_t{102},
        int64_t{15},
        int64_t{97},
        int64_t{193},
        int64_t{102},
        int64_t{15},
        int64_t{97},
        int64_t{211}
      )
    ),
    movdqa_xx(int64_t{4}, int64_t{0})
  );
  const auto a2w = xa_asm(
    xa_r4x_raw(
      a2v,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{98},
        int64_t{194},
        int64_t{102},
        int64_t{15},
        int64_t{106},
        int64_t{226}
      )
    ),
    pshufd_xxi(int64_t{1}, int64_t{0}, int64_t{78}),
    movdqa_xx(int64_t{2}, int64_t{4}),
    pshufd_xxi(int64_t{3}, int64_t{4}, int64_t{78}),
    lea_rip(int64_t{0}, "Lr5v_ntu_tab"),
    movdqu_xm(int64_t{5}, int64_t{0}, int64_t{48})
  );
  const auto a2x = xa_asm(
    xa_r4x_raw(a2w, sexp(int64_t{102}, int64_t{15}, int64_t{253}, int64_t{197})),
    movdqa_xx(int64_t{4}, int64_t{0}),
    movdqa_xx(int64_t{5}, int64_t{0}),
    movdqa_xx(int64_t{8}, int64_t{1}),
    movdqa_xx(int64_t{9}, int64_t{1}),
    movdqa_xx(int64_t{10}, int64_t{3}),
    movdqa_xx(int64_t{11}, int64_t{3})
  );
  const auto a2y = xa_asm(
    xa_r4x_raw(
      a2x,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{253},
        int64_t{226},
        int64_t{102},
        int64_t{15},
        int64_t{249},
        int64_t{234},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{229},
        int64_t{199},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{253},
        int64_t{193},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{229},
        int64_t{214},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{253},
        int64_t{211},
        int64_t{102},
        int64_t{69},
        int64_t{15},
        int64_t{249},
        int64_t{194},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{229},
        int64_t{206},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{253},
        int64_t{201},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{229},
        int64_t{223},
        int64_t{102},
        int64_t{68},
        int64_t{15},
        int64_t{253},
        int64_t{219},
        int64_t{102},
        int64_t{69},
        int64_t{15},
        int64_t{253},
        int64_t{203}
      )
    ),
    movdqa_xx(int64_t{0}, int64_t{4}),
    movdqa_xx(int64_t{3}, int64_t{4}),
    movdqa_xx(int64_t{1}, int64_t{5}),
    movdqa_xx(int64_t{2}, int64_t{5})
  );
  const auto a2z = xa_asm(
    xa_r4x_raw(
      a2y,
      sexp(
        int64_t{102},
        int64_t{65},
        int64_t{15},
        int64_t{253},
        int64_t{193},
        int64_t{102},
        int64_t{65},
        int64_t{15},
        int64_t{249},
        int64_t{217},
        int64_t{102},
        int64_t{65},
        int64_t{15},
        int64_t{253},
        int64_t{200},
        int64_t{102},
        int64_t{65},
        int64_t{15},
        int64_t{249},
        int64_t{208},
        int64_t{102},
        int64_t{15},
        int64_t{113},
        int64_t{224},
        int64_t{3},
        int64_t{102},
        int64_t{15},
        int64_t{113},
        int64_t{225},
        int64_t{3},
        int64_t{102},
        int64_t{15},
        int64_t{113},
        int64_t{226},
        int64_t{3},
        int64_t{102},
        int64_t{15},
        int64_t{113},
        int64_t{227},
        int64_t{3},
        int64_t{102},
        int64_t{15},
        int64_t{97},
        int64_t{193},
        int64_t{102},
        int64_t{15},
        int64_t{97},
        int64_t{211}
      )
    ),
    movdqa_xx(int64_t{4}, int64_t{0})
  );
  const auto a2z1 = xa_r4x_sse2(
    xa_r4x_raw(
      xa_asm(
        xa_r4x_raw(
          xa_asm(
            xa_r4x_sse2(
              xa_r4x_raw(
                xa_asm(
                  xa_r4x_raw(
                    xa_asm(
                      xa_r4x_raw(
                        a2z,
                        sexp(
                          int64_t{102},
                          int64_t{15},
                          int64_t{98},
                          int64_t{194},
                          int64_t{102},
                          int64_t{15},
                          int64_t{106},
                          int64_t{226}
                        )
                      ),
                      label("Lr5vi_add16"),
                      pxor_xx(int64_t{2}, int64_t{2}),
                      mov_rr(int64_t{3}, int64_t{7})
                    ),
                    sexp(int64_t{102}, int64_t{15}, int64_t{110}, int64_t{51})
                  ),
                  add_rr(int64_t{3}, int64_t{15})
                ),
                sexp(int64_t{102}, int64_t{15}, int64_t{110}, int64_t{43})
              ),
              int64_t{98},
              int64_t{6},
              int64_t{5}
            ),
            add_rr(int64_t{3}, int64_t{15})
          ),
          sexp(int64_t{102}, int64_t{15}, int64_t{110}, int64_t{59})
        ),
        add_rr(int64_t{3}, int64_t{15})
      ),
      sexp(int64_t{102}, int64_t{15}, int64_t{110}, int64_t{43})
    ),
    int64_t{98},
    int64_t{7},
    int64_t{5}
  );
  const auto a2 = xa_asm(
    xa_r4x_raw(
      a2z1,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{96},
        int64_t{242},
        int64_t{102},
        int64_t{15},
        int64_t{96},
        int64_t{250},
        int64_t{102},
        int64_t{15},
        int64_t{237},
        int64_t{240},
        int64_t{102},
        int64_t{15},
        int64_t{237},
        int64_t{252},
        int64_t{102},
        int64_t{15},
        int64_t{103},
        int64_t{247}
      )
    ),
    movq_rx(int64_t{0}, int64_t{6}),
    pshufd_xxi(int64_t{6}, int64_t{6}, int64_t{78}),
    movq_rx(int64_t{2}, int64_t{6}),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    shr_ri(int64_t{0}, int64_t{32}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{2}),
    shr_ri(int64_t{2}, int64_t{32}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{2}),
    ret(),
    label("Lr5vi_fulla"),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    sub_ri(int64_t{4}, int64_t{64}),
    xor_rr(int64_t{9}, int64_t{9}),
    label("Lr5vi_v"),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("ae", "Lr5vi_h_init"),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_rr(int64_t{11}, int64_t{10})
  );
  const auto a3 = xa_asm(
    xa_r4x_raw(a2, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
    add_ri(int64_t{11}, int64_t{8})
  );
  const auto a4 = xa_asm(
    xa_r4x_raw(a3, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{11})),
    add_ri(int64_t{11}, int64_t{8})
  );
  const auto a5 = xa_asm(
    xa_r4x_raw(a4, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{19})),
    add_ri(int64_t{11}, int64_t{8})
  );
  const auto a6 = xa_asm(
    xa_r4x_raw(a5, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{51})),
    mov_rr(int64_t{12}, int64_t{0}),
    add_rr(int64_t{12}, int64_t{2}),
    mov_rr(int64_t{13}, int64_t{0}),
    sub_rr(int64_t{13}, int64_t{2}),
    mov_rr(int64_t{14}, int64_t{1}),
    mov_ri(int64_t{11}, int64_t{35468}),
    imul_rr(int64_t{14}, int64_t{11}),
    sar_ri(int64_t{14}, int64_t{16}),
    mov_rr(int64_t{2}, int64_t{6}),
    mov_ri(int64_t{11}, int64_t{20091}),
    imul_rr(int64_t{2}, int64_t{11}),
    sar_ri(int64_t{2}, int64_t{16}),
    add_rr(int64_t{2}, int64_t{6}),
    sub_rr(int64_t{14}, int64_t{2}),
    mov_rr(int64_t{0}, int64_t{1}),
    imul_rr(int64_t{0}, int64_t{11}),
    sar_ri(int64_t{0}, int64_t{16}),
    add_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{2}, int64_t{6}),
    mov_ri(int64_t{11}, int64_t{35468}),
    imul_rr(int64_t{2}, int64_t{11}),
    sar_ri(int64_t{2}, int64_t{16}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{4}),
    mov_rr(int64_t{1}, int64_t{12}),
    add_rr(int64_t{1}, int64_t{0}),
    mov_mr32(int64_t{11}, int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{13}),
    add_rr(int64_t{1}, int64_t{14}),
    mov_mr32(int64_t{11}, int64_t{16}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{13}),
    sub_rr(int64_t{1}, int64_t{14}),
    mov_mr32(int64_t{11}, int64_t{32}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{12}),
    sub_rr(int64_t{1}, int64_t{0}),
    mov_mr32(int64_t{11}, int64_t{48}, int64_t{1}),
    add_ri(int64_t{9}, int64_t{1}),
    jmp("Lr5vi_v"),
    label("Lr5vi_h_init"),
    xor_rr(int64_t{9}, int64_t{9}),
    mov_rr(int64_t{3}, int64_t{7}),
    pxor_xx(int64_t{2}, int64_t{2}),
    label("Lr5vi_h"),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("ae", "Lr5vi_sret"),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{4}),
    add_rr(int64_t{11}, int64_t{4}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    movsx_rr(int64_t{32}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{0}, int64_t{4}),
    mov_rm32(int64_t{1}, int64_t{11}, int64_t{4}),
    movsx_rr(int64_t{32}, int64_t{1}, int64_t{1}),
    mov_rm32(int64_t{2}, int64_t{11}, int64_t{8}),
    movsx_rr(int64_t{32}, int64_t{2}, int64_t{2}),
    mov_rm32(int64_t{6}, int64_t{11}, int64_t{12}),
    movsx_rr(int64_t{32}, int64_t{6}, int64_t{6}),
    mov_rr(int64_t{12}, int64_t{0}),
    add_rr(int64_t{12}, int64_t{2}),
    mov_rr(int64_t{13}, int64_t{0}),
    sub_rr(int64_t{13}, int64_t{2}),
    mov_rr(int64_t{14}, int64_t{1}),
    mov_ri(int64_t{11}, int64_t{35468}),
    imul_rr(int64_t{14}, int64_t{11}),
    sar_ri(int64_t{14}, int64_t{16}),
    mov_rr(int64_t{2}, int64_t{6}),
    mov_ri(int64_t{11}, int64_t{20091}),
    imul_rr(int64_t{2}, int64_t{11}),
    sar_ri(int64_t{2}, int64_t{16}),
    add_rr(int64_t{2}, int64_t{6}),
    sub_rr(int64_t{14}, int64_t{2}),
    mov_rr(int64_t{0}, int64_t{1}),
    imul_rr(int64_t{0}, int64_t{11}),
    sar_ri(int64_t{0}, int64_t{16}),
    add_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{2}, int64_t{6}),
    mov_ri(int64_t{11}, int64_t{35468}),
    imul_rr(int64_t{2}, int64_t{11}),
    sar_ri(int64_t{2}, int64_t{16}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{12}),
    add_rr(int64_t{1}, int64_t{0}),
    sar_ri(int64_t{1}, int64_t{3}),
    mov_mr32(int64_t{4}, int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{13}),
    add_rr(int64_t{1}, int64_t{14}),
    sar_ri(int64_t{1}, int64_t{3}),
    mov_mr32(int64_t{4}, int64_t{4}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{13}),
    sub_rr(int64_t{1}, int64_t{14}),
    sar_ri(int64_t{1}, int64_t{3}),
    mov_mr32(int64_t{4}, int64_t{8}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{12}),
    sub_rr(int64_t{1}, int64_t{0}),
    sar_ri(int64_t{1}, int64_t{3}),
    mov_mr32(int64_t{4}, int64_t{12}, int64_t{1}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{3}, int64_t{0}),
    movq_xr(int64_t{0}, int64_t{0})
  );
  const auto a7 = xa_asm(
    xa_r4x_raw(
      a6,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{107},
        int64_t{201},
        int64_t{102},
        int64_t{15},
        int64_t{96},
        int64_t{194},
        int64_t{102},
        int64_t{15},
        int64_t{237},
        int64_t{193},
        int64_t{102},
        int64_t{15},
        int64_t{103},
        int64_t{192}
      )
    ),
    movq_rx(int64_t{0}, int64_t{0}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    add_ri(int64_t{9}, int64_t{1}),
    jmp("Lr5vi_h"),
    label("Lr5vi_sret"),
    add_ri(int64_t{4}, int64_t{64}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    ret()
  );
  return a7;
}

/// Emit `Lr5v_vp8_idct` (dispatched via rt_r5_vp8_lpf_hw bit16=1,bit17=1): batched 4x4 IDCT add.
/// Entry: r11 = mode(1..3) | (blk_arg << 3), rsi=dp(pl + pl_off), rdx=rp(mb_u8), rcx=stride.
[[nodiscard]] AlVal xa_r5x_vp8_idct_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5v_vp8_idct"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{128}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{2}),
    mov_rr(int64_t{15}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{134154239}),
    movq_xr(int64_t{12}, int64_t{0}),
    pshufd_xxi(int64_t{12}, int64_t{12}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{-134088703}),
    movq_xr(int64_t{13}, int64_t{0}),
    pshufd_xxi(int64_t{13}, int64_t{13}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1316703867}),
    movq_xr(int64_t{14}, int64_t{0}),
    pshufd_xxi(int64_t{14}, int64_t{14}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{-1970500980}),
    movq_xr(int64_t{15}, int64_t{0}),
    pshufd_xxi(int64_t{15}, int64_t{15}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{11}),
    and_ri(int64_t{0}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{80}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{11}),
    shr_ri(int64_t{1}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", "Lr5vi_mbc"),
    xor_rr(int64_t{1}, int64_t{1}),
    mov_ri(int64_t{2}, int64_t{16}),
    jmp("Lr5vi_go"),
    label("Lr5vi_mbc"),
    mov_rr(int64_t{2}, int64_t{1}),
    add_ri(int64_t{2}, int64_t{4}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("e", "Lr5vi_go"),
    sub_ri(int64_t{2}, int64_t{3}),
    label("Lr5vi_go"),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{104}, int64_t{2}),
    label("Lr5vi_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{96}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{104}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5vi_done"),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{72}),
    mov_rr(int64_t{8}, int64_t{0}),
    add_rr(int64_t{8}, int64_t{2}),
    movzx_rm8(int64_t{8}, int64_t{8}, int64_t{80}),
    mov_rr(int64_t{10}, int64_t{0}),
    shl_ri(int64_t{10}, int64_t{5}),
    add_rr(int64_t{10}, int64_t{2}),
    add_ri(int64_t{10}, int64_t{128}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("ne", "Lr5vi_run"),
    movzx_rm16(int64_t{6}, int64_t{10}, int64_t{0}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5vi_next"),
    label("Lr5vi_run"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{64}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{6}, int64_t{3}),
    jcc("e", "Lr5vi_one"),
    cmp_ri(int64_t{6}, int64_t{2}),
    jcc("e", "Lr5vi_uv_off"),
    mov_rr(int64_t{1}, int64_t{0}),
    shr_ri(int64_t{1}, int64_t{2}),
    shl_ri(int64_t{1}, int64_t{2}),
    imul_rr(int64_t{1}, int64_t{15}),
    add_rr(int64_t{7}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{3}),
    shl_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{1}),
    jmp("Lr5vi_one"),
    label("Lr5vi_uv_off"),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{88}),
    sub_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    shr_ri(int64_t{1}, int64_t{1}),
    shl_ri(int64_t{1}, int64_t{2}),
    imul_rr(int64_t{1}, int64_t{15}),
    add_rr(int64_t{7}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{1}),
    shl_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{1}),
    label("Lr5vi_one"),
    call("Lr5vi_sub"),
    label("Lr5vi_next"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{96}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
    jmp("Lr5vi_lp"),
    label("Lr5vi_done"),
    add_ri(int64_t{4}, int64_t{128}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
  const auto a1 = xa_r5v_idct_one_onto(a0);
  return a1;
}

/// Restore zero-load 3-cycle bsr normalization (faster than 5c indexed SIB load on Zen 4!).
// local
[[nodiscard]] AlVal xa_r5v_norm_b0(auto acc, [[maybe_unused]] auto _base_r) {
  return xa_asm(
    xa_r4x_raw(acc, sexp(int64_t{76}, int64_t{141}, int64_t{104}, int64_t{1})),
    bsr_rr(int64_t{1}, int64_t{13}),
    xor_ri(int64_t{1}, int64_t{7}),
    shl_rcl(int64_t{13}),
    sub_ri(int64_t{13}, int64_t{1}),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{14}, int64_t{1})
  );
}

// local
[[nodiscard]] AlVal xa_r5v_norm_b1(auto acc, [[maybe_unused]] auto _base_r) {
  return xa_asm(
    acc,
    bsr_rr(int64_t{1}, int64_t{13}),
    xor_ri(int64_t{1}, int64_t{7}),
    shl_rcl(int64_t{13}),
    sub_ri(int64_t{13}, int64_t{1}),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{14}, int64_t{1})
  );
}

/// Single-branch VP8 bit decode (bsr path for cold GE2/row-res): jumps to lbl-zero on bit=0, falls through on bit=1.
// local
[[nodiscard]] AlVal xa_r5v_bit_rm1_j0(auto acc, auto lbl_zero, auto lbl_one) {
  return xa_asm(
    xa_r4x_raw(
      xa_asm(
        acc,
        imul_rr(int64_t{0}, int64_t{13}),
        shr_ri(int64_t{0}, int64_t{8}),
        mov_rr(int64_t{2}, int64_t{12}),
        shr_ri(int64_t{2}, int64_t{56}),
        cmp_rr(int64_t{2}, int64_t{0}),
        jcc("a", lbl_one)
      ),
      sexp(int64_t{76}, int64_t{141}, int64_t{104}, int64_t{1})
    ),
    bsr_rr(int64_t{1}, int64_t{13}),
    xor_ri(int64_t{1}, int64_t{7}),
    shl_rcl(int64_t{13}),
    sub_ri(int64_t{13}, int64_t{1}),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{14}, int64_t{1}),
    jmp(lbl_zero),
    label(lbl_one),
    sub_rr(int64_t{13}, int64_t{0}),
    add_ri(int64_t{0}, int64_t{1}),
    shl_ri(int64_t{0}, int64_t{56}),
    sub_rr(int64_t{12}, int64_t{0}),
    bsr_rr(int64_t{1}, int64_t{13}),
    xor_ri(int64_t{1}, int64_t{7}),
    shl_rcl(int64_t{13}),
    sub_ri(int64_t{13}, int64_t{1}),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{14}, int64_t{1})
  );
}

/// Out-of-line bit=0 norm variant (SIB LUT base-r): jbe -> lbl-z, falls through on bit=1 with ZERO jmp!
// local
[[nodiscard]] AlVal xa_r5v_bit_jbe(auto acc, auto lbl_z, auto base_r) {
  return xa_r5v_norm_b1(
    xa_asm(
      acc,
      imul_rr(int64_t{0}, int64_t{13}),
      shr_ri(int64_t{0}, int64_t{8}),
      mov_rr(int64_t{2}, int64_t{12}),
      shr_ri(int64_t{2}, int64_t{56}),
      cmp_rr(int64_t{2}, int64_t{0}),
      jcc("be", lbl_z),
      sub_rr(int64_t{13}, int64_t{0}),
      add_ri(int64_t{0}, int64_t{1}),
      shl_ri(int64_t{0}, int64_t{56}),
      sub_rr(int64_t{12}, int64_t{0})
    ),
    base_r
  );
}

/// Out-of-line bit=1 norm variant (SIB LUT base-r): ja -> lbl-o, falls through on bit=0 with ZERO jmp!
// local
[[nodiscard]] AlVal xa_r5v_bit_ja(auto acc, auto lbl_o, auto base_r) {
  return xa_r5v_norm_b0(
    xa_asm(
      acc,
      imul_rr(int64_t{0}, int64_t{13}),
      shr_ri(int64_t{0}, int64_t{8}),
      mov_rr(int64_t{2}, int64_t{12}),
      shr_ri(int64_t{2}, int64_t{56}),
      cmp_rr(int64_t{2}, int64_t{0}),
      jcc("a", lbl_o)
    ),
    base_r
  );
}

/// Branchless range-m1 VP8 bit decode returning bit (0/1) in rdx(2); sub sets CF directly (mov preserves CF!).
// local
[[nodiscard]] AlVal xa_r5v_bool_val_rm1(auto acc, [[maybe_unused]] auto _base_r) {
  return xa_asm(
    xa_r4x_raw(
      xa_asm(
        acc,
        imul_rr(int64_t{0}, int64_t{13}),
        shr_ri(int64_t{0}, int64_t{8}),
        mov_rr(int64_t{6}, int64_t{13}),
        sub_rr(int64_t{6}, int64_t{0})
      ),
      sexp(int64_t{76}, int64_t{141}, int64_t{104}, int64_t{1})
    ),
    mov_rr(int64_t{0}, int64_t{13}),
    shl_ri(int64_t{0}, int64_t{56}),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{12}),
    sub_rr(int64_t{1}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1}),
    cmovcc("ae", int64_t{13}, int64_t{6}),
    cmovcc("ae", int64_t{12}, int64_t{1}),
    cmovcc("ae", int64_t{2}, int64_t{0}),
    bsr_rr(int64_t{1}, int64_t{13}),
    xor_ri(int64_t{1}, int64_t{7}),
    shl_rcl(int64_t{13}),
    sub_ri(int64_t{13}, int64_t{1}),
    shl_rcl(int64_t{12}),
    sub_rr(int64_t{14}, int64_t{1})
  );
}

/// Emit inline WHT4x4 from [rsp+128..159] -> [r5 + 128 + k*32] (16 Y DCs) for Lr5v_vp8_row_res.
// local
[[nodiscard]] AlVal xa_r5v_row_wht_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    xor_rr(int64_t{9}, int64_t{9}),
    label("Lr5vr_wv"),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("ae", "Lr5vr_whi"),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_rr(int64_t{11}, int64_t{4}),
    add_ri(int64_t{11}, int64_t{128})
  );
  const auto a1 = xa_asm(
    xa_r4x_raw(a0, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{3})),
    add_ri(int64_t{11}, int64_t{8})
  );
  const auto a2 = xa_asm(
    xa_r4x_raw(a1, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{11})),
    add_ri(int64_t{11}, int64_t{8})
  );
  const auto a3 = xa_asm(
    xa_r4x_raw(a2, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{19})),
    add_ri(int64_t{11}, int64_t{8})
  );
  return xa_asm(
    xa_r4x_raw(a3, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{51})),
    mov_rr(int64_t{7}, int64_t{0}),
    add_rr(int64_t{7}, int64_t{6}),
    sub_rr(int64_t{0}, int64_t{6}),
    mov_rr(int64_t{8}, int64_t{1}),
    add_rr(int64_t{8}, int64_t{2}),
    mov_rr(int64_t{10}, int64_t{1}),
    sub_rr(int64_t{10}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{4}),
    add_ri(int64_t{11}, int64_t{160}),
    mov_rr(int64_t{1}, int64_t{7}),
    add_rr(int64_t{1}, int64_t{8}),
    mov_mr32(int64_t{11}, int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{10}),
    mov_mr32(int64_t{11}, int64_t{16}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{7}),
    sub_rr(int64_t{1}, int64_t{8}),
    mov_mr32(int64_t{11}, int64_t{32}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    sub_rr(int64_t{1}, int64_t{10}),
    mov_mr32(int64_t{11}, int64_t{48}, int64_t{1}),
    add_ri(int64_t{9}, int64_t{1}),
    jmp("Lr5vr_wv"),
    label("Lr5vr_whi"),
    xor_rr(int64_t{9}, int64_t{9}),
    label("Lr5vr_wh"),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("ae", "Lr5vr_ystart"),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{4}),
    add_rr(int64_t{11}, int64_t{4}),
    add_ri(int64_t{11}, int64_t{160}),
    mov_rm32(int64_t{0}, int64_t{11}, int64_t{0}),
    movsx_rr(int64_t{32}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{0}, int64_t{3}),
    mov_rm32(int64_t{1}, int64_t{11}, int64_t{4}),
    movsx_rr(int64_t{32}, int64_t{1}, int64_t{1}),
    mov_rm32(int64_t{2}, int64_t{11}, int64_t{8}),
    movsx_rr(int64_t{32}, int64_t{2}, int64_t{2}),
    mov_rm32(int64_t{6}, int64_t{11}, int64_t{12}),
    movsx_rr(int64_t{32}, int64_t{6}, int64_t{6}),
    mov_rr(int64_t{7}, int64_t{0}),
    add_rr(int64_t{7}, int64_t{6}),
    sub_rr(int64_t{0}, int64_t{6}),
    mov_rr(int64_t{8}, int64_t{1}),
    add_rr(int64_t{8}, int64_t{2}),
    mov_rr(int64_t{10}, int64_t{1}),
    sub_rr(int64_t{10}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{9}),
    shl_ri(int64_t{11}, int64_t{7}),
    add_rr(int64_t{11}, int64_t{5}),
    add_ri(int64_t{11}, int64_t{128}),
    mov_rr(int64_t{1}, int64_t{7}),
    add_rr(int64_t{1}, int64_t{8}),
    sar_ri(int64_t{1}, int64_t{3}),
    mov_mr16(int64_t{11}, int64_t{0}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{10}),
    sar_ri(int64_t{1}, int64_t{3}),
    mov_mr16(int64_t{11}, int64_t{32}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{7}),
    sub_rr(int64_t{1}, int64_t{8}),
    sar_ri(int64_t{1}, int64_t{3}),
    mov_mr16(int64_t{11}, int64_t{64}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    sub_rr(int64_t{1}, int64_t{10}),
    sar_ri(int64_t{1}, int64_t{3}),
    mov_mr16(int64_t{11}, int64_t{96}, int64_t{1}),
    add_ri(int64_t{9}, int64_t{1}),
    jmp("Lr5vr_wh")
  );
}

[[nodiscard]] AlVal xa_r5x_vp8_row_res_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5v_vp8_row_res"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{832}),
    mov_mr(int64_t{4}, int64_t{240}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{2}),
    mov_rr(int64_t{15}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{11}),
    add_rr(int64_t{0}, int64_t{2}),
    sub_ri(int64_t{0}, int64_t{4}),
    mov_mr(int64_t{4}, int64_t{48}, int64_t{0}),
    mov_rm(int64_t{3}, int64_t{6}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{2}),
    mov_rm(int64_t{12}, int64_t{6}, int64_t{8}),
    mov_rm(int64_t{13}, int64_t{6}, int64_t{16}),
    sub_ri(int64_t{13}, int64_t{1}),
    mov_rm(int64_t{14}, int64_t{6}, int64_t{24}),
    cmp_ri(int64_t{14}, int64_t{-7}),
    jcc("ge", "Lr5vr_shi"),
    xor_rr(int64_t{12}, int64_t{12}),
    jmp("Lr5vr_shd"),
    label("Lr5vr_shi"),
    mov_ri(int64_t{1}, int64_t{56}),
    sub_rr(int64_t{1}, int64_t{14}),
    shl_rcl(int64_t{12}),
    label("Lr5vr_shd"),
    mov_rm(int64_t{0}, int64_t{6}, int64_t{32}),
    mov_mr(int64_t{4}, int64_t{248}, int64_t{0}),
    shl_ri(int64_t{0}, int64_t{1}),
    add_ri(int64_t{0}, int64_t{71}),
    and_ri(int64_t{0}, int64_t{-8}),
    add_rr(int64_t{0}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{264}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{256}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{296}, int64_t{0}),
    label("Lr5vr_mloop"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{256}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{248}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5vr_allok"),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{12}),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{13}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{14}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{296}),
    mov_mr(int64_t{4}, int64_t{232}, int64_t{6}),
    mov_rr(int64_t{6}, int64_t{0}),
    shl_ri(int64_t{6}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{0}),
    shl_ri(int64_t{6}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{15}),
    add_ri(int64_t{6}, int64_t{1456}),
    mov_mr(int64_t{4}, int64_t{272}, int64_t{6}),
    mov_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{3}),
    sub_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{7}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{264}),
    add_rr(int64_t{5}, int64_t{7}),
    mov_rr(int64_t{7}, int64_t{0}),
    shl_ri(int64_t{7}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{240}),
    add_rr(int64_t{7}, int64_t{11}),
    movzx_rm16(int64_t{7}, int64_t{7}, int64_t{64}),
    mov_mr(int64_t{4}, int64_t{288}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{224}, int64_t{7}),
    movzx_rm8(int64_t{0}, int64_t{6}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{304}, int64_t{0}),
    movzx_rm8(int64_t{1}, int64_t{6}, int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vr_noskip"),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_mr8(int64_t{5}, int64_t{0}, int64_t{2}),
    xor_rr(int64_t{2}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vr_skk"),
    mov_ri(int64_t{2}, int64_t{256}),
    label("Lr5vr_skk"),
    and_rr(int64_t{7}, int64_t{2}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{296}),
    and_rr(int64_t{11}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{296}, int64_t{11}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{256}),
    shl_ri(int64_t{0}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{240}),
    add_rr(int64_t{0}, int64_t{11}),
    mov_mr16(int64_t{0}, int64_t{64}, int64_t{7}),
    jmp("Lr5vr_mnext"),
    label("Lr5vr_noskip"),
    movzx_rm8(int64_t{0}, int64_t{6}, int64_t{0}),
    and_ri(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{1}),
    add_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{1}, int64_t{15}),
    add_ri(int64_t{1}, int64_t{1408}),
    mov_mr(int64_t{4}, int64_t{280}, int64_t{1}),
    pxor_xx(int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{128}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{144}, int64_t{0}),
    movdqu_mx(int64_t{5}, int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{5}, int64_t{80}, int64_t{0}),
    movdqu_mx(int64_t{5}, int64_t{96}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{312}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{304}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vr_ystart"),
    mov_ri(int64_t{0}, int64_t{24}),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{0}),
    xor_rr(int64_t{8}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{8}),
    mov_rr(int64_t{10}, int64_t{15}),
    add_ri(int64_t{10}, int64_t{264}),
    mov_rr(int64_t{0}, int64_t{4}),
    add_ri(int64_t{0}, int64_t{128}),
    mov_mr(int64_t{4}, int64_t{80}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{280}),
    movzx_rm16(int64_t{0}, int64_t{6}, int64_t{4}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
    movzx_rm16(int64_t{0}, int64_t{6}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
    mov_rm(int64_t{9}, int64_t{4}, int64_t{288}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{1}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{296}),
    shr_ri(int64_t{1}, int64_t{8}),
    and_ri(int64_t{1}, int64_t{1}),
    add_rr(int64_t{9}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{9}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{9}),
    add_rr(int64_t{0}, int64_t{9}),
    add_rr(int64_t{9}, int64_t{0}),
    jmp("Lr5vr_dec_blk"),
    label("Lr5vr_blk_ret"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{56}),
    cmp_ri(int64_t{0}, int64_t{24}),
    jcc("ne", "Lr5vr_fin_yuv"),
    xor_rr(int64_t{6}, int64_t{6}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5vr_yza"),
    mov_ri(int64_t{6}, int64_t{256}),
    label("Lr5vr_yza"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{288}),
    and_ri(int64_t{0}, int64_t{-257}),
    or_rr(int64_t{0}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{288}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{296}),
    and_ri(int64_t{0}, int64_t{-257}),
    or_rr(int64_t{0}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{296}, int64_t{0}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5vr_ystart"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{312}, int64_t{0})
  );
  const auto a4 = xa_asm(
    xa_r5v_row_wht_onto(a0),
    label("Lr5vr_ystart"),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{280}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{304}),
    mov_ri(int64_t{1}, int64_t{1}),
    mov_rr(int64_t{10}, int64_t{15}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", "Lr5vr_ysa"),
    xor_rr(int64_t{1}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{792}),
    label("Lr5vr_ysa"),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{1}),
    movzx_rm16(int64_t{1}, int64_t{6}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{1}),
    movzx_rm16(int64_t{1}, int64_t{6}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{1}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{0}),
    label("Lr5vr_blp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{56}),
    cmp_ri(int64_t{0}, int64_t{24}),
    jcc("ae", "Lr5vr_mbdone"),
    cmp_ri(int64_t{0}, int64_t{16}),
    jcc("ne", "Lr5vr_bctx"),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{280}),
    xor_rr(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{1}),
    mov_rr(int64_t{10}, int64_t{15}),
    add_ri(int64_t{10}, int64_t{528}),
    movzx_rm16(int64_t{1}, int64_t{6}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{1}),
    movzx_rm16(int64_t{1}, int64_t{6}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{1}),
    label("Lr5vr_bctx"),
    mov_rr(int64_t{6}, int64_t{0}),
    shl_ri(int64_t{6}, int64_t{5}),
    add_rr(int64_t{6}, int64_t{5}),
    add_ri(int64_t{6}, int64_t{128}),
    mov_mr(int64_t{4}, int64_t{80}, int64_t{6}),
    mov_rr(int64_t{6}, int64_t{0}),
    add_rr(int64_t{6}, int64_t{15}),
    movzx_rm8(int64_t{6}, int64_t{6}, int64_t{1344}),
    mov_rr(int64_t{1}, int64_t{6}),
    and_ri(int64_t{1}, int64_t{15}),
    mov_rm(int64_t{9}, int64_t{4}, int64_t{288}),
    shr_rcl(int64_t{9}),
    and_ri(int64_t{9}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{6}),
    shr_ri(int64_t{1}, int64_t{4}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{296}),
    shr_rcl(int64_t{7}),
    and_ri(int64_t{7}, int64_t{1}),
    add_rr(int64_t{9}, int64_t{7}),
    mov_rr(int64_t{1}, int64_t{9}),
    shl_ri(int64_t{1}, int64_t{3}),
    add_rr(int64_t{1}, int64_t{9}),
    add_rr(int64_t{1}, int64_t{9}),
    add_rr(int64_t{9}, int64_t{1}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{72}),
    jmp("Lr5vr_dec_blk"),
    label("Lr5vr_fin_yuv"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("ne", "Lr5vr_fynz"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5vr_bnx"),
    label("Lr5vr_fynz"),
    mov_rr(int64_t{6}, int64_t{0}),
    add_rr(int64_t{6}, int64_t{5}),
    mov_mr8(int64_t{6}, int64_t{80}, int64_t{8}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{72}),
    xor_rr(int64_t{11}, int64_t{11}),
    cmp_rr(int64_t{8}, int64_t{7}),
    jcc("le", "Lr5vr_fnz"),
    mov_ri(int64_t{11}, int64_t{1}),
    label("Lr5vr_fnz"),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("ne", "Lr5vr_updnt"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", "Lr5vr_chdc_chk"),
    label("Lr5vr_updnt"),
    mov_rr(int64_t{6}, int64_t{0}),
    add_rr(int64_t{6}, int64_t{15}),
    movzx_rm8(int64_t{6}, int64_t{6}, int64_t{1344}),
    mov_rr(int64_t{1}, int64_t{6}),
    and_ri(int64_t{1}, int64_t{15}),
    mov_ri(int64_t{2}, int64_t{1}),
    shl_rcl(int64_t{2}),
    mov_rr(int64_t{9}, int64_t{2}),
    xor_ri(int64_t{9}, int64_t{-1}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{288}),
    and_rr(int64_t{1}, int64_t{9}),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", "Lr5vr_nta"),
    or_rr(int64_t{1}, int64_t{2}),
    label("Lr5vr_nta"),
    mov_mr(int64_t{4}, int64_t{288}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{6}),
    shr_ri(int64_t{1}, int64_t{4}),
    mov_ri(int64_t{2}, int64_t{1}),
    shl_rcl(int64_t{2}),
    mov_rr(int64_t{9}, int64_t{2}),
    xor_ri(int64_t{9}, int64_t{-1}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{296}),
    and_rr(int64_t{1}, int64_t{9}),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", "Lr5vr_nla"),
    or_rr(int64_t{1}, int64_t{2}),
    label("Lr5vr_nla"),
    mov_mr(int64_t{4}, int64_t{296}, int64_t{1}),
    label("Lr5vr_chdc_chk"),
    cmp_ri(int64_t{8}, int64_t{1}),
    jcc("g", "Lr5vr_shz"),
    cmp_ri(int64_t{7}, int64_t{1}),
    jcc("e", "Lr5vr_chdc"),
    cmp_ri(int64_t{8}, int64_t{1}),
    jcc("ne", "Lr5vr_bnx"),
    label("Lr5vr_chdc"),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{7}, int64_t{1}),
    jcc("ne", "Lr5vr_chdcr"),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{312}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("ne", "Lr5vr_chdcr"),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_mr16(int64_t{11}, int64_t{0}, int64_t{2}),
    jmp("Lr5vr_bnx"),
    label("Lr5vr_chdcr")
  );
  const auto a5 = xa_asm(
    xa_r4x_raw(a4, sexp(int64_t{73}, int64_t{15}, int64_t{191}, int64_t{19})),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5vr_bnx"),
    label("Lr5vr_shz"),
    mov_ri(int64_t{2}, int64_t{1}),
    mov_mr8(int64_t{5}, int64_t{0}, int64_t{2}),
    label("Lr5vr_bnx"),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{0}),
    jmp("Lr5vr_blp"),
    label("Lr5vr_mbdone"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{256}),
    shl_ri(int64_t{0}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{240}),
    add_rr(int64_t{0}, int64_t{11}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{288}),
    mov_mr16(int64_t{0}, int64_t{64}, int64_t{7}),
    label("Lr5vr_mnext"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{256}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{256}, int64_t{0}),
    jmp("Lr5vr_mloop")
  );
  const auto a6 = xa_r5v_dec_blk_param(a5, "Lr5vr_", nullptr);
  const auto a7 = xa_asm(
    a6,
    label("Lr5vr_eof"),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{8}),
    mov_rm(int64_t{12}, int64_t{4}, int64_t{16}),
    mov_rm(int64_t{13}, int64_t{4}, int64_t{24}),
    mov_rm(int64_t{14}, int64_t{4}, int64_t{32}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{232}),
    mov_mr(int64_t{4}, int64_t{296}, int64_t{0}),
    mov_ri(int64_t{7}, int64_t{2}),
    jmp("Lr5vr_fin"),
    label("Lr5vr_allok"),
    mov_ri(int64_t{7}, int64_t{1}),
    label("Lr5vr_fin"),
    cmp_ri(int64_t{14}, int64_t{52}),
    jcc("le", "Lr5vr_fok"),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{0}),
    cmp_rr(int64_t{3}, int64_t{2}),
    jcc("be", "Lr5vr_fok"),
    sub_ri(int64_t{14}, int64_t{8}),
    sub_ri(int64_t{3}, int64_t{1}),
    label("Lr5vr_fok"),
    cmp_ri(int64_t{14}, int64_t{-7}),
    jcc("ge", "Lr5vr_sho"),
    xor_rr(int64_t{12}, int64_t{12}),
    jmp("Lr5vr_shod"),
    label("Lr5vr_sho"),
    mov_ri(int64_t{1}, int64_t{56}),
    sub_rr(int64_t{1}, int64_t{14}),
    shr_rcl(int64_t{12}),
    label("Lr5vr_shod"),
    mov_rm(int64_t{5}, int64_t{4}, int64_t{240}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{0}),
    sub_rr(int64_t{3}, int64_t{2}),
    add_ri(int64_t{13}, int64_t{1}),
    mov_mr(int64_t{5}, int64_t{0}, int64_t{3}),
    mov_mr(int64_t{5}, int64_t{8}, int64_t{12}),
    mov_mr(int64_t{5}, int64_t{16}, int64_t{13}),
    mov_mr(int64_t{5}, int64_t{24}, int64_t{14}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{256}),
    mov_mr(int64_t{5}, int64_t{40}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{296}),
    mov_mr(int64_t{5}, int64_t{48}, int64_t{0}),
    mov_mr(int64_t{5}, int64_t{56}, int64_t{7}),
    add_ri(int64_t{4}, int64_t{832}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
  return a7;
}

/// Emit `Lr5j_prog_dc` (flt 15 bpp=9, invoked via flt 19 mode 3):
/// Progressive 4:2:0 interleaved DC First (Ah==0) and DC Refine (Ah>0) across all mrows*mc MCUs in ONE call!
/// Entry: r11=0, rsi=dp(dc_buf), rdx=rp(data), rcx=pp(dc_htab: [t0_f(4096)|t1_f(4096)|t0_s(512)|t1_s(512)]), r8=st_off.
/// State at [dp+st_off]: +0=pos, +8=ah, +16=al, +24=mc|(mrows<<16)|(bw0<<32)|(bw1<<48), +32=off1, +40=off2, +48=tds, +56=send/status.
[[nodiscard]] AlVal xa_r5x_jpeg_prog_dc_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5j_prog_dc"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{160}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{2}),
    mov_rr(int64_t{15}, int64_t{1}),
    add_rr(int64_t{8}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{8}),
    mov_rm(int64_t{3}, int64_t{8}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{16}),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{24}),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{65535}),
    mov_mr(int64_t{4}, int64_t{48}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    shr_ri(int64_t{1}, int64_t{16}),
    and_ri(int64_t{1}, int64_t{65535}),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    shr_ri(int64_t{1}, int64_t{32}),
    and_ri(int64_t{1}, int64_t{65535}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{48}),
    and_ri(int64_t{0}, int64_t{65535}),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{32}),
    mov_mr(int64_t{4}, int64_t{80}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{40}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{48}),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{0}),
    shr_ri(int64_t{1}, int64_t{8}),
    and_ri(int64_t{1}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{104}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{16}),
    and_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{112}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{56}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{40}, int64_t{0}),
    mov_rr(int64_t{5}, int64_t{0}),
    sub_ri(int64_t{5}, int64_t{4}),
    xor_rr(int64_t{12}, int64_t{12}),
    xor_rr(int64_t{13}, int64_t{13}),
    mov_mr(int64_t{4}, int64_t{120}, int64_t{12}),
    mov_mr(int64_t{4}, int64_t{136}, int64_t{12}),
    mov_mr(int64_t{4}, int64_t{144}, int64_t{12}),
    mov_mr(int64_t{4}, int64_t{152}, int64_t{12}),
    label("Lr5jpd_mylp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{120}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{56}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5jpd_ok"),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{128}, int64_t{0}),
    label("Lr5jpd_mxlp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{128}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{48}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5jpd_mynx"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5jpd_ref"),
    xor_rr(int64_t{14}, int64_t{14}),
    label("Lr5jpd_blp"),
    cmp_ri(int64_t{14}, int64_t{6}),
    jcc("ae", "Lr5jpd_mxnx")
  );
  const auto a1 = xa_r5p_ac_refill(
    a0,
    "Lr5jpd_rok",
    "Lr5jpd_rsl",
    "Lr5jpd_rlp",
    "Lr5jpd_rff",
    "Lr5jpd_rdn"
  );
  const auto a2 = xa_asm(
    a1,
    xor_rr(int64_t{7}, int64_t{7}),
    cmp_ri(int64_t{14}, int64_t{4}),
    jcc("b", "Lr5jpd_c0"),
    mov_rr(int64_t{7}, int64_t{14}),
    sub_ri(int64_t{7}, int64_t{3}),
    label("Lr5jpd_c0"),
    mov_rr(int64_t{11}, int64_t{7}),
    shl_ri(int64_t{11}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{4}),
    mov_rm(int64_t{6}, int64_t{11}, int64_t{96}),
    mov_rr(int64_t{10}, int64_t{6}),
    shl_ri(int64_t{10}, int64_t{12}),
    add_rr(int64_t{10}, int64_t{15}),
    mov_rr(int64_t{9}, int64_t{6}),
    shl_ri(int64_t{9}, int64_t{9}),
    add_ri(int64_t{9}, int64_t{8192}),
    cmp_ri(int64_t{13}, int64_t{10}),
    jcc("b", "Lr5jpd_sl"),
    mov_rr(int64_t{1}, int64_t{13}),
    sub_ri(int64_t{1}, int64_t{10}),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_rcl(int64_t{0}),
    and_ri(int64_t{0}, int64_t{1023}),
    shl_ri(int64_t{0}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{10}),
    mov_rm32(int64_t{0}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5jpd_sl"),
    mov_rr(int64_t{1}, int64_t{0}),
    and_ri(int64_t{1}, int64_t{31}),
    cmp_rr(int64_t{1}, int64_t{13}),
    jcc("a", "Lr5jpd_rb"),
    mov_rr(int64_t{6}, int64_t{0}),
    and_ri(int64_t{6}, int64_t{32}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5jpd_unf"),
    sub_rr(int64_t{13}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{10}),
    sub_ri(int64_t{0}, int64_t{2048}),
    jmp("Lr5jpd_have"),
    label("Lr5jpd_sl"),
    mov_ri(int64_t{8}, int64_t{1}),
    label("Lr5jpd_sllp"),
    cmp_ri(int64_t{8}, int64_t{16}),
    jcc("a", "Lr5jpd_rb"),
    cmp_rr(int64_t{8}, int64_t{13}),
    jcc("a", "Lr5jpd_rb"),
    mov_rr(int64_t{1}, int64_t{13}),
    sub_rr(int64_t{1}, int64_t{8}),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_rcl(int64_t{0}),
    mov_rr(int64_t{1}, int64_t{8}),
    mov_ri(int64_t{11}, int64_t{1}),
    shl_rcl(int64_t{11}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{0}, int64_t{11}),
    mov_rr(int64_t{11}, int64_t{8}),
    sub_ri(int64_t{11}, int64_t{1}),
    shl_ri(int64_t{11}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{9}),
    add_rr(int64_t{11}, int64_t{15}),
    mov_rm32(int64_t{6}, int64_t{11}, int64_t{0}),
    movsx_rr(int64_t{32}, int64_t{6}, int64_t{6}),
    cmp_rr(int64_t{0}, int64_t{6}),
    jcc("ge", "Lr5jpd_slnx"),
    mov_rm32(int64_t{2}, int64_t{11}, int64_t{64}),
    movsx_rr(int64_t{32}, int64_t{2}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("l", "Lr5jpd_rb"),
    cmp_ri(int64_t{0}, int64_t{255}),
    jcc("a", "Lr5jpd_rb"),
    sub_rr(int64_t{13}, int64_t{8}),
    add_rr(int64_t{0}, int64_t{15}),
    add_rr(int64_t{0}, int64_t{9}),
    movzx_rm8(int64_t{0}, int64_t{0}, int64_t{128}),
    jmp("Lr5jpd_sym"),
    label("Lr5jpd_slnx"),
    add_ri(int64_t{8}, int64_t{1}),
    jmp("Lr5jpd_sllp"),
    label("Lr5jpd_unf"),
    sub_rr(int64_t{13}, int64_t{1}),
    shr_ri(int64_t{0}, int64_t{6}),
    label("Lr5jpd_sym"),
    cmp_ri(int64_t{0}, int64_t{11}),
    jcc("a", "Lr5jpd_rb"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5jpd_have"),
    mov_rr(int64_t{9}, int64_t{0})
  );
  const auto a3 = xa_r5p_ac_refill(
    a2,
    "Lr5jpd_raok",
    "Lr5jpd_rasl",
    "Lr5jpd_ralp",
    "Lr5jpd_raff",
    "Lr5jpd_radn"
  );
  const auto a4 = xa_asm(
    a3,
    cmp_rr(int64_t{9}, int64_t{13}),
    jcc("a", "Lr5jpd_rb"),
    sub_rr(int64_t{13}, int64_t{9}),
    mov_rr(int64_t{1}, int64_t{13}),
    mov_rr(int64_t{0}, int64_t{12}),
    shr_rcl(int64_t{0}),
    mov_rr(int64_t{1}, int64_t{9}),
    mov_ri(int64_t{11}, int64_t{1}),
    shl_rcl(int64_t{11}),
    sub_ri(int64_t{11}, int64_t{1}),
    and_rr(int64_t{0}, int64_t{11}),
    mov_rr(int64_t{1}, int64_t{9}),
    sub_ri(int64_t{1}, int64_t{1}),
    mov_ri(int64_t{6}, int64_t{1}),
    shl_rcl(int64_t{6}),
    mov_rr(int64_t{2}, int64_t{0}),
    sub_rr(int64_t{2}, int64_t{11}),
    cmp_rr(int64_t{0}, int64_t{6}),
    cmovcc("b", int64_t{0}, int64_t{2}),
    label("Lr5jpd_have"),
    mov_rr(int64_t{11}, int64_t{7}),
    shl_ri(int64_t{11}, int64_t{3}),
    add_rr(int64_t{11}, int64_t{4}),
    mov_rm(int64_t{2}, int64_t{11}, int64_t{136}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_mr(int64_t{11}, int64_t{136}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{24}),
    shl_rcl(int64_t{0}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{120}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{128}),
    cmp_ri(int64_t{14}, int64_t{4}),
    jcc("ae", "Lr5jpd_stuv"),
    shl_ri(int64_t{6}, int64_t{1}),
    cmp_ri(int64_t{14}, int64_t{2}),
    jcc("b", "Lr5jpd_sty0"),
    add_ri(int64_t{6}, int64_t{1}),
    label("Lr5jpd_sty0"),
    shl_ri(int64_t{2}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{14}),
    and_ri(int64_t{1}, int64_t{1}),
    add_rr(int64_t{2}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{64}),
    imul_rr(int64_t{6}, int64_t{11}),
    add_rr(int64_t{6}, int64_t{2}),
    shl_ri(int64_t{6}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{0}),
    add_rr(int64_t{6}, int64_t{11}),
    mov_mr16(int64_t{6}, int64_t{0}, int64_t{0}),
    jmp("Lr5jpd_bnx"),
    label("Lr5jpd_stuv"),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{72}),
    imul_rr(int64_t{6}, int64_t{11}),
    add_rr(int64_t{6}, int64_t{2}),
    shl_ri(int64_t{6}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{14}, int64_t{4}),
    jcc("e", "Lr5jpd_stcb"),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{88}),
    label("Lr5jpd_stcb"),
    add_rr(int64_t{6}, int64_t{11}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{0}),
    add_rr(int64_t{6}, int64_t{11}),
    mov_mr16(int64_t{6}, int64_t{0}, int64_t{0}),
    label("Lr5jpd_bnx"),
    add_ri(int64_t{14}, int64_t{1}),
    jmp("Lr5jpd_blp"),
    label("Lr5jpd_ref")
  );
  const auto a5 = xa_r5p_ac_refill(
    a4,
    "Lr5jpd_rfok",
    "Lr5jpd_rfsl",
    "Lr5jpd_rflp",
    "Lr5jpd_rfff",
    "Lr5jpd_rfdn"
  );
  const auto a6 = xa_asm(
    a5,
    cmp_ri(int64_t{13}, int64_t{6}),
    jcc("b", "Lr5jpd_rb"),
    sub_ri(int64_t{13}, int64_t{6}),
    mov_rr(int64_t{1}, int64_t{13}),
    mov_rr(int64_t{8}, int64_t{12}),
    shr_rcl(int64_t{8}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{24}),
    mov_ri(int64_t{9}, int64_t{1}),
    shl_rcl(int64_t{9}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{120}),
    shl_ri(int64_t{6}, int64_t{1}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{64}),
    imul_rr(int64_t{6}, int64_t{11}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{128}),
    shl_ri(int64_t{2}, int64_t{1}),
    add_rr(int64_t{6}, int64_t{2}),
    shl_ri(int64_t{6}, int64_t{1}),
    mov_rm(int64_t{10}, int64_t{4}, int64_t{0}),
    add_rr(int64_t{6}, int64_t{10}),
    shl_ri(int64_t{11}, int64_t{1}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{8}),
    and_ri(int64_t{2}, int64_t{32}),
    cmp_ri(int64_t{2}, int64_t{0}),
    cmovcc("ne", int64_t{0}, int64_t{9}),
    mov_mr16(int64_t{6}, int64_t{0}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{8}),
    and_ri(int64_t{2}, int64_t{16}),
    cmp_ri(int64_t{2}, int64_t{0}),
    cmovcc("ne", int64_t{0}, int64_t{9}),
    mov_mr16(int64_t{6}, int64_t{2}, int64_t{0}),
    add_rr(int64_t{6}, int64_t{11}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{8}),
    and_ri(int64_t{2}, int64_t{8}),
    cmp_ri(int64_t{2}, int64_t{0}),
    cmovcc("ne", int64_t{0}, int64_t{9}),
    mov_mr16(int64_t{6}, int64_t{0}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{8}),
    and_ri(int64_t{2}, int64_t{4}),
    cmp_ri(int64_t{2}, int64_t{0}),
    cmovcc("ne", int64_t{0}, int64_t{9}),
    mov_mr16(int64_t{6}, int64_t{2}, int64_t{0}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{120}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{72}),
    imul_rr(int64_t{6}, int64_t{11}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{128}),
    add_rr(int64_t{6}, int64_t{2}),
    shl_ri(int64_t{6}, int64_t{1}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{80}),
    add_rr(int64_t{7}, int64_t{6}),
    add_rr(int64_t{7}, int64_t{10}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{8}),
    and_ri(int64_t{2}, int64_t{2}),
    cmp_ri(int64_t{2}, int64_t{0}),
    cmovcc("ne", int64_t{0}, int64_t{9}),
    mov_mr16(int64_t{7}, int64_t{0}, int64_t{0}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{88}),
    add_rr(int64_t{7}, int64_t{6}),
    add_rr(int64_t{7}, int64_t{10}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{2}, int64_t{8}),
    and_ri(int64_t{2}, int64_t{1}),
    cmp_ri(int64_t{2}, int64_t{0}),
    cmovcc("ne", int64_t{0}, int64_t{9}),
    mov_mr16(int64_t{7}, int64_t{0}, int64_t{0}),
    label("Lr5jpd_mxnx"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{128}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{128}, int64_t{0}),
    jmp("Lr5jpd_mxlp"),
    label("Lr5jpd_mynx"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{120}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{120}, int64_t{0}),
    jmp("Lr5jpd_mylp"),
    label("Lr5jpd_rb"),
    mov_ri(int64_t{7}, int64_t{2}),
    jmp("Lr5jpd_fin"),
    label("Lr5jpd_ok"),
    mov_ri(int64_t{7}, int64_t{1}),
    label("Lr5jpd_fin"),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{16}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{8}),
    sub_rr(int64_t{3}, int64_t{2}),
    mov_rr(int64_t{0}, int64_t{13}),
    shr_ri(int64_t{0}, int64_t{3}),
    sub_rr(int64_t{3}, int64_t{0}),
    mov_mr(int64_t{8}, int64_t{0}, int64_t{3}),
    mov_mr(int64_t{8}, int64_t{56}, int64_t{7}),
    add_ri(int64_t{4}, int64_t{160}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    jmp(int64_t{29})
  );
  return a6;
}

/// Callable SSE2 sz x sz (16x16 or 8x8) VP8 intra predictor `Lr5v_pred_sq` (0=DC, 1=TM, 2=V, 3=H, exact RFC 6386!).
// local
[[nodiscard]] AlVal xa_r5v_pred_sq_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5v_pred_sq"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5ps_nv"),
    mov_rr(int64_t{1}, int64_t{8}),
    or_rr(int64_t{1}, int64_t{10}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5ps_dcs"),
    mov_ri(int64_t{0}, int64_t{128}),
    jmp("Lr5ps_fill"),
    label("Lr5ps_dcs"),
    xor_rr(int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5ps_dcl"),
    mov_rr(int64_t{2}, int64_t{7}),
    sub_rr(int64_t{2}, int64_t{15}),
    pxor_xx(int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("ne", "Lr5ps_dct8"),
    movdqu_xm(int64_t{1}, int64_t{2}, int64_t{0})
  );
  const auto a0s = xa_asm(
    xa_r4x_raw(a0, sexp(int64_t{102}, int64_t{15}, int64_t{246}, int64_t{200})),
    pshufd_xxi(int64_t{2}, int64_t{1}, int64_t{78})
  );
  const auto a0s2 = xa_asm(
    xa_r4x_raw(a0s, sexp(int64_t{102}, int64_t{15}, int64_t{212}, int64_t{202})),
    movq_rx(int64_t{0}, int64_t{1}),
    jmp("Lr5ps_dcl"),
    label("Lr5ps_dct8"),
    mov_rm(int64_t{6}, int64_t{2}, int64_t{0}),
    movq_xr(int64_t{1}, int64_t{6})
  );
  const auto a0s3 = xa_asm(
    xa_r4x_raw(a0s2, sexp(int64_t{102}, int64_t{15}, int64_t{246}, int64_t{200})),
    movq_rx(int64_t{0}, int64_t{1}),
    label("Lr5ps_dcl"),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", "Lr5ps_dcd"),
    mov_rr(int64_t{2}, int64_t{7}),
    sub_ri(int64_t{2}, int64_t{1}),
    xor_rr(int64_t{1}, int64_t{1}),
    label("Lr5ps_dclp"),
    cmp_rr(int64_t{1}, int64_t{9}),
    jcc("ae", "Lr5ps_dcd"),
    movzx_rm8(int64_t{6}, int64_t{2}, int64_t{0}),
    add_rr(int64_t{0}, int64_t{6}),
    add_rr(int64_t{2}, int64_t{15}),
    add_ri(int64_t{1}, int64_t{1}),
    jmp("Lr5ps_dclp"),
    label("Lr5ps_dcd"),
    mov_rr(int64_t{1}, int64_t{8}),
    and_rr(int64_t{1}, int64_t{10}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5ps_dco"),
    add_rr(int64_t{0}, int64_t{9}),
    mov_ri(int64_t{1}, int64_t{4}),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("ne", "Lr5ps_dcsh"),
    mov_ri(int64_t{1}, int64_t{5}),
    jmp("Lr5ps_dcsh"),
    label("Lr5ps_dco"),
    mov_rr(int64_t{6}, int64_t{9}),
    shr_ri(int64_t{6}, int64_t{1}),
    add_rr(int64_t{0}, int64_t{6}),
    mov_ri(int64_t{1}, int64_t{3}),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("ne", "Lr5ps_dcsh"),
    mov_ri(int64_t{1}, int64_t{4}),
    label("Lr5ps_dcsh"),
    shr_rcl(int64_t{0}),
    label("Lr5ps_fill"),
    and_ri(int64_t{0}, int64_t{255}),
    mov_ri(int64_t{1}, int64_t{72340172838076673LL}),
    imul_rr(int64_t{0}, int64_t{1}),
    movq_xr(int64_t{0}, int64_t{0}),
    pshufd_xxi(int64_t{0}, int64_t{0}, int64_t{68}),
    mov_rr(int64_t{2}, int64_t{7}),
    mov_rr(int64_t{1}, int64_t{9}),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("ne", "Lr5ps_fe"),
    label("Lr5ps_fs"),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{2}, int64_t{15}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", "Lr5ps_fs"),
    ret(),
    label("Lr5ps_fe"),
    mov_mr(int64_t{2}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{2}, int64_t{15}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", "Lr5ps_fe"),
    ret(),
    label("Lr5ps_nv"),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ne", "Lr5ps_nh"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("ne", "Lr5ps_vt"),
    mov_ri(int64_t{0}, int64_t{127}),
    jmp("Lr5ps_fill"),
    label("Lr5ps_vt"),
    mov_rr(int64_t{2}, int64_t{7}),
    sub_rr(int64_t{2}, int64_t{15}),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_rr(int64_t{1}, int64_t{9}),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("ne", "Lr5ps_ve"),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    label("Lr5ps_vs"),
    movdqu_mx(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", "Lr5ps_vs"),
    ret(),
    label("Lr5ps_ve"),
    mov_rm(int64_t{0}, int64_t{2}, int64_t{0}),
    label("Lr5ps_vel"),
    mov_mr(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", "Lr5ps_vel"),
    ret(),
    label("Lr5ps_nh"),
    cmp_ri(int64_t{0}, int64_t{3}),
    jcc("ne", "Lr5ps_tm"),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("ne", "Lr5ps_hl"),
    mov_ri(int64_t{0}, int64_t{129}),
    jmp("Lr5ps_fill"),
    label("Lr5ps_hl"),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_rr(int64_t{1}, int64_t{9}),
    mov_ri(int64_t{6}, int64_t{72340172838076673LL}),
    label("Lr5ps_hlp"),
    movzx_rm8(int64_t{0}, int64_t{3}, int64_t{-1}),
    imul_rr(int64_t{0}, int64_t{6}),
    mov_mr(int64_t{3}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("ne", "Lr5ps_hen"),
    mov_mr(int64_t{3}, int64_t{8}, int64_t{0}),
    label("Lr5ps_hen"),
    add_rr(int64_t{3}, int64_t{15}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", "Lr5ps_hlp"),
    ret(),
    label("Lr5ps_tm"),
    mov_ri(int64_t{11}, int64_t{127}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5ps_tlt"),
    mov_ri(int64_t{11}, int64_t{129}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", "Lr5ps_tlt"),
    mov_rr(int64_t{2}, int64_t{7}),
    sub_rr(int64_t{2}, int64_t{15}),
    movzx_rm8(int64_t{11}, int64_t{2}, int64_t{-1}),
    label("Lr5ps_tlt"),
    pxor_xx(int64_t{4}, int64_t{4}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("ne", "Lr5ps_tmt"),
    mov_ri(int64_t{0}, int64_t{8323199}),
    movq_xr(int64_t{1}, int64_t{0}),
    pshufd_xxi(int64_t{1}, int64_t{1}, int64_t{0}),
    movdqa_xx(int64_t{2}, int64_t{1}),
    jmp("Lr5ps_tml"),
    label("Lr5ps_tmt"),
    mov_rr(int64_t{2}, int64_t{7}),
    sub_rr(int64_t{2}, int64_t{15}),
    movdqu_xm(int64_t{1}, int64_t{2}, int64_t{0}),
    movdqa_xx(int64_t{2}, int64_t{1})
  );
  const auto a1 = xa_asm(
    xa_r4x_raw(
      a0s3,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{96},
        int64_t{204},
        int64_t{102},
        int64_t{15},
        int64_t{104},
        int64_t{212}
      )
    ),
    label("Lr5ps_tml"),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_rr(int64_t{1}, int64_t{9}),
    label("Lr5ps_tmlp"),
    mov_ri(int64_t{0}, int64_t{129}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", "Lr5ps_tmlv"),
    movzx_rm8(int64_t{0}, int64_t{3}, int64_t{-1}),
    label("Lr5ps_tmlv"),
    sub_rr(int64_t{0}, int64_t{11}),
    movq_xr(int64_t{3}, int64_t{0})
  );
  const auto a2 = xa_asm(
    xa_r4x_raw(
      xa_asm(
        xa_r4x_raw(
          a1,
          sexp(
            int64_t{242},
            int64_t{15},
            int64_t{112},
            int64_t{219},
            int64_t{0},
            int64_t{102},
            int64_t{15},
            int64_t{108},
            int64_t{219}
          )
        ),
        movdqa_xx(int64_t{0}, int64_t{1})
      ),
      sexp(int64_t{102}, int64_t{15}, int64_t{237}, int64_t{195})
    ),
    cmp_ri(int64_t{9}, int64_t{16}),
    jcc("e", "Lr5ps_tms")
  );
  const auto a3 = xa_asm(
    xa_r4x_raw(a2, sexp(int64_t{102}, int64_t{15}, int64_t{103}, int64_t{192})),
    movq_rx(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{3}, int64_t{0}, int64_t{0}),
    jmp("Lr5ps_tmnx"),
    label("Lr5ps_tms"),
    movdqa_xx(int64_t{4}, int64_t{2})
  );
  const auto a4 = xa_asm(
    xa_r4x_raw(
      a3,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{237},
        int64_t{227},
        int64_t{102},
        int64_t{15},
        int64_t{103},
        int64_t{196}
      )
    ),
    movdqu_mx(int64_t{3}, int64_t{0}, int64_t{0}),
    label("Lr5ps_tmnx"),
    add_rr(int64_t{3}, int64_t{15}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", "Lr5ps_tmlp"),
    ret()
  );
  return a4;
}

/// Frameless direct-branch fast paths for 4x4 modes 0 (DC), 1 (TM), 2 (VE), and 3..9 (0-branch pshufb).
// local
[[nodiscard]] AlVal xa_r5v_pred4x4_fast(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5v_pred_four"),
    mov_rr(int64_t{2}, int64_t{7}),
    sub_rr(int64_t{2}, int64_t{15}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ae", "Lr5pf_ge2"),
    mov_rr(int64_t{6}, int64_t{8}),
    and_ri(int64_t{6}, int64_t{3}),
    cmp_ri(int64_t{6}, int64_t{3}),
    jcc("ne", "Lr5pf_gslow"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5pf_ftm"),
    movzx_rm8(int64_t{0}, int64_t{2}, int64_t{0}),
    movzx_rm8(int64_t{1}, int64_t{2}, int64_t{1}),
    add_rr(int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{2}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{2}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{3}, int64_t{7}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    add_rr(int64_t{0}, int64_t{1}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    add_rr(int64_t{0}, int64_t{1}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    add_rr(int64_t{0}, int64_t{1}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    add_rr(int64_t{0}, int64_t{1}),
    add_ri(int64_t{0}, int64_t{4}),
    shr_ri(int64_t{0}, int64_t{3}),
    mov_ri(int64_t{1}, int64_t{16843009}),
    imul_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    ret(),
    label("Lr5pf_ftm"),
    pxor_xx(int64_t{4}, int64_t{4}),
    mov_rm32(int64_t{0}, int64_t{2}, int64_t{0}),
    movq_xr(int64_t{1}, int64_t{0})
  );
  const auto a0t = xa_asm(
    xa_r4x_raw(a0, sexp(int64_t{102}, int64_t{15}, int64_t{96}, int64_t{204})),
    movzx_rm8(int64_t{0}, int64_t{2}, int64_t{-1}),
    movq_xr(int64_t{2}, int64_t{0}),
    mov_rr(int64_t{3}, int64_t{7}),
    movzx_rm8(int64_t{0}, int64_t{3}, int64_t{-1}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    shl_ri(int64_t{1}, int64_t{16}),
    or_rr(int64_t{0}, int64_t{1}),
    movq_xr(int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{6}, int64_t{3}, int64_t{-1}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    shl_ri(int64_t{1}, int64_t{16}),
    or_rr(int64_t{6}, int64_t{1}),
    movq_xr(int64_t{3}, int64_t{6})
  );
  return xa_asm(
    xa_r4x_raw(
      a0t,
      sexp(
        int64_t{242},
        int64_t{15},
        int64_t{112},
        int64_t{210},
        int64_t{0},
        int64_t{102},
        int64_t{15},
        int64_t{108},
        int64_t{210},
        int64_t{102},
        int64_t{15},
        int64_t{108},
        int64_t{201},
        int64_t{102},
        int64_t{15},
        int64_t{249},
        int64_t{202},
        int64_t{102},
        int64_t{15},
        int64_t{97},
        int64_t{192},
        int64_t{102},
        int64_t{15},
        int64_t{98},
        int64_t{192},
        int64_t{102},
        int64_t{15},
        int64_t{97},
        int64_t{219},
        int64_t{102},
        int64_t{15},
        int64_t{98},
        int64_t{219},
        int64_t{102},
        int64_t{15},
        int64_t{237},
        int64_t{193},
        int64_t{102},
        int64_t{15},
        int64_t{237},
        int64_t{217},
        int64_t{102},
        int64_t{15},
        int64_t{103},
        int64_t{195}
      )
    ),
    movq_rx(int64_t{0}, int64_t{0}),
    pshufd_xxi(int64_t{0}, int64_t{0}, int64_t{78}),
    movq_rx(int64_t{2}, int64_t{0}),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    shr_ri(int64_t{0}, int64_t{32}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{2}),
    shr_ri(int64_t{2}, int64_t{32}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{2}),
    ret()
  );
}

/// Callable exact RFC 6386 4x4 VP8 intra predictor `Lr5v_pred_four` (ALL 10 modes 0..9!).
/// Zero-STLF register border build (r10=lo8 [L3,L3,L2,L1,L0,A,T0,T1], r11=hi8 [T2,T3,R0..R3,R3,0]) -> direct movq+punpcklqdq!
// local
[[nodiscard]] AlVal xa_r5v_pred4x4_onto(auto acc) {
  const auto a0v = xa_asm(
    xa_r5v_pred4x4_fast(acc),
    label("Lr5pf_ge2"),
    mov_rr(int64_t{6}, int64_t{8}),
    and_ri(int64_t{6}, int64_t{7}),
    cmp_ri(int64_t{6}, int64_t{7}),
    jcc("ne", "Lr5pf_gslow"),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ne", "Lr5pf_g39"),
    lea_rip(int64_t{1}, "Lr5v_lpf_consts")
  );
  const auto a0ve = xa_asm(
    xa_r4x_raw(
      xa_asm(
        xa_r4x_raw(
          xa_asm(
            xa_r4x_raw(
              a0v,
              sexp(int64_t{243}, int64_t{15}, int64_t{126}, int64_t{66}, int64_t{255})
            ),
            movdqa_xx(int64_t{1}, int64_t{0}),
            movdqa_xx(int64_t{2}, int64_t{0}),
            movdqu_xm(int64_t{4}, int64_t{1}, int64_t{96})
          ),
          sexp(
            int64_t{102},
            int64_t{15},
            int64_t{115},
            int64_t{217},
            int64_t{1},
            int64_t{102},
            int64_t{15},
            int64_t{115},
            int64_t{218},
            int64_t{2}
          )
        ),
        movdqa_xx(int64_t{5}, int64_t{0})
      ),
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{239},
        int64_t{234},
        int64_t{102},
        int64_t{15},
        int64_t{219},
        int64_t{236},
        int64_t{102},
        int64_t{15},
        int64_t{224},
        int64_t{194},
        int64_t{102},
        int64_t{15},
        int64_t{248},
        int64_t{197},
        int64_t{102},
        int64_t{15},
        int64_t{224},
        int64_t{193},
        int64_t{102},
        int64_t{15},
        int64_t{126},
        int64_t{192}
      )
    ),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    ret(),
    label("Lr5pf_g39"),
    mov_rr(int64_t{3}, int64_t{7}),
    movzx_rm8(int64_t{10}, int64_t{3}, int64_t{-1}),
    shl_ri(int64_t{10}, int64_t{8}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    or_rr(int64_t{10}, int64_t{1}),
    shl_ri(int64_t{10}, int64_t{8}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    or_rr(int64_t{10}, int64_t{1}),
    shl_ri(int64_t{10}, int64_t{8}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    or_rr(int64_t{10}, int64_t{1}),
    shl_ri(int64_t{10}, int64_t{8}),
    or_rr(int64_t{10}, int64_t{1}),
    mov_rm(int64_t{1}, int64_t{2}, int64_t{-1}),
    mov_rr(int64_t{6}, int64_t{1}),
    shl_ri(int64_t{6}, int64_t{40}),
    or_rr(int64_t{10}, int64_t{6}),
    mov_rr(int64_t{11}, int64_t{1}),
    shr_ri(int64_t{11}, int64_t{24}),
    movzx_rm8(int64_t{1}, int64_t{2}, int64_t{7}),
    mov_rr(int64_t{6}, int64_t{1}),
    shl_ri(int64_t{6}, int64_t{40}),
    or_rr(int64_t{11}, int64_t{6}),
    shl_ri(int64_t{1}, int64_t{48}),
    or_rr(int64_t{11}, int64_t{1}),
    jmp("Lr5pf_avgs"),
    label("Lr5pf_gslow"),
    mov_ri(int64_t{10}, int64_t{129}),
    mov_rr(int64_t{1}, int64_t{10}),
    shl_ri(int64_t{1}, int64_t{8}),
    or_rr(int64_t{10}, int64_t{1}),
    mov_rr(int64_t{1}, int64_t{10}),
    shl_ri(int64_t{1}, int64_t{16}),
    or_rr(int64_t{10}, int64_t{1}),
    shl_ri(int64_t{10}, int64_t{8}),
    or_ri(int64_t{10}, int64_t{129}),
    mov_rr(int64_t{6}, int64_t{8}),
    and_ri(int64_t{6}, int64_t{2}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5pf_la"),
    mov_rr(int64_t{3}, int64_t{7}),
    movzx_rm8(int64_t{10}, int64_t{3}, int64_t{-1}),
    shl_ri(int64_t{10}, int64_t{8}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    or_rr(int64_t{10}, int64_t{1}),
    shl_ri(int64_t{10}, int64_t{8}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    or_rr(int64_t{10}, int64_t{1}),
    shl_ri(int64_t{10}, int64_t{8}),
    add_rr(int64_t{3}, int64_t{15}),
    movzx_rm8(int64_t{1}, int64_t{3}, int64_t{-1}),
    or_rr(int64_t{10}, int64_t{1}),
    shl_ri(int64_t{10}, int64_t{8}),
    or_rr(int64_t{10}, int64_t{1}),
    label("Lr5pf_la"),
    mov_ri(int64_t{1}, int64_t{127}),
    mov_rr(int64_t{6}, int64_t{8}),
    and_ri(int64_t{6}, int64_t{3}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5pf_xa"),
    cmp_ri(int64_t{6}, int64_t{2}),
    jcc("e", "Lr5pf_xa"),
    mov_ri(int64_t{1}, int64_t{129}),
    cmp_ri(int64_t{6}, int64_t{3}),
    jcc("ne", "Lr5pf_xa"),
    movzx_rm8(int64_t{1}, int64_t{2}, int64_t{-1}),
    label("Lr5pf_xa"),
    shl_ri(int64_t{1}, int64_t{40}),
    or_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{1}, int64_t{2139062143}),
    mov_rr(int64_t{6}, int64_t{8}),
    and_ri(int64_t{6}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5pf_ta"),
    mov_rm32(int64_t{1}, int64_t{2}, int64_t{0}),
    label("Lr5pf_ta"),
    mov_rr(int64_t{11}, int64_t{1}),
    shr_ri(int64_t{11}, int64_t{16}),
    shl_ri(int64_t{1}, int64_t{48}),
    or_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{1}, int64_t{2139062143}),
    mov_rr(int64_t{6}, int64_t{8}),
    and_ri(int64_t{6}, int64_t{4}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5pf_arb"),
    mov_rr(int64_t{6}, int64_t{8}),
    and_ri(int64_t{6}, int64_t{1}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5pf_ard"),
    mov_rm32(int64_t{1}, int64_t{2}, int64_t{4}),
    jmp("Lr5pf_ard"),
    label("Lr5pf_arb"),
    mov_rr(int64_t{6}, int64_t{8}),
    and_ri(int64_t{6}, int64_t{8}),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", "Lr5pf_ard"),
    mov_rr(int64_t{3}, int64_t{8}),
    shr_ri(int64_t{3}, int64_t{5}),
    shl_ri(int64_t{3}, int64_t{2}),
    imul_rr(int64_t{3}, int64_t{15}),
    mov_rr(int64_t{6}, int64_t{2}),
    sub_rr(int64_t{6}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{8}),
    and_ri(int64_t{3}, int64_t{16}),
    cmp_ri(int64_t{3}, int64_t{0}),
    jcc("e", "Lr5pf_arc"),
    mov_rm32(int64_t{1}, int64_t{6}, int64_t{4}),
    jmp("Lr5pf_ard"),
    label("Lr5pf_arc"),
    movzx_rm8(int64_t{1}, int64_t{6}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{1}),
    shl_ri(int64_t{3}, int64_t{8}),
    or_rr(int64_t{1}, int64_t{3}),
    mov_rr(int64_t{3}, int64_t{1}),
    shl_ri(int64_t{3}, int64_t{16}),
    or_rr(int64_t{1}, int64_t{3}),
    label("Lr5pf_ard"),
    mov_rr(int64_t{6}, int64_t{1}),
    shl_ri(int64_t{6}, int64_t{16}),
    or_rr(int64_t{11}, int64_t{6}),
    shr_ri(int64_t{1}, int64_t{24}),
    shl_ri(int64_t{1}, int64_t{48}),
    or_rr(int64_t{11}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5pf_ma"),
    sub_ri(int64_t{4}, int64_t{16}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{11}),
    movzx_rm8(int64_t{0}, int64_t{4}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{4}, int64_t{2}),
    add_rr(int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{4}, int64_t{3}),
    add_rr(int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{4}, int64_t{4}),
    add_rr(int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{4}, int64_t{6}),
    add_rr(int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{4}, int64_t{7}),
    add_rr(int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{4}, int64_t{8}),
    add_rr(int64_t{0}, int64_t{1}),
    movzx_rm8(int64_t{1}, int64_t{4}, int64_t{9}),
    add_rr(int64_t{0}, int64_t{1}),
    add_ri(int64_t{0}, int64_t{4}),
    shr_ri(int64_t{0}, int64_t{3}),
    mov_ri(int64_t{1}, int64_t{16843009}),
    imul_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{4}, int64_t{16}),
    ret(),
    label("Lr5pf_ma"),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", "Lr5pf_avgs"),
    sub_ri(int64_t{4}, int64_t{16}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{11}),
    pxor_xx(int64_t{4}, int64_t{4}),
    mov_rm32(int64_t{0}, int64_t{4}, int64_t{6}),
    movq_xr(int64_t{1}, int64_t{0})
  );
  const auto a1 = xa_asm(
    xa_r4x_raw(a0ve, sexp(int64_t{102}, int64_t{15}, int64_t{96}, int64_t{204})),
    movzx_rm8(int64_t{0}, int64_t{4}, int64_t{5}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{16}),
    or_rr(int64_t{0}, int64_t{1}),
    movq_xr(int64_t{2}, int64_t{0}),
    pshufd_xxi(int64_t{2}, int64_t{2}, int64_t{0})
  );
  const auto a2 = xa_asm(
    xa_r4x_raw(a1, sexp(int64_t{102}, int64_t{15}, int64_t{249}, int64_t{202})),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_ri(int64_t{6}, int64_t{4}),
    label("Lr5pf_tml"),
    mov_rr(int64_t{11}, int64_t{4}),
    add_rr(int64_t{11}, int64_t{6}),
    movzx_rm8(int64_t{0}, int64_t{11}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{0}),
    shl_ri(int64_t{1}, int64_t{16}),
    or_rr(int64_t{0}, int64_t{1}),
    movq_xr(int64_t{0}, int64_t{0}),
    pshufd_xxi(int64_t{0}, int64_t{0}, int64_t{0})
  );
  const auto a3 = xa_asm(
    xa_r4x_raw(
      a2,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{237},
        int64_t{193},
        int64_t{102},
        int64_t{15},
        int64_t{103},
        int64_t{192}
      )
    ),
    movq_rx(int64_t{0}, int64_t{0}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{15}),
    sub_ri(int64_t{6}, int64_t{1}),
    jcc("ne", "Lr5pf_tml"),
    add_ri(int64_t{4}, int64_t{16}),
    ret(),
    label("Lr5pf_avgs"),
    movq_xr(int64_t{0}, int64_t{10}),
    movq_xr(int64_t{1}, int64_t{11})
  );
  const auto a4 = xa_asm(
    xa_r4x_raw(a3, sexp(int64_t{102}, int64_t{15}, int64_t{108}, int64_t{193})),
    movdqa_xx(int64_t{1}, int64_t{0}),
    movdqa_xx(int64_t{2}, int64_t{0}),
    movdqa_xx(int64_t{3}, int64_t{0})
  );
  const auto a4b = xa_asm(
    xa_r4x_raw(
      a4,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{115},
        int64_t{217},
        int64_t{1},
        int64_t{102},
        int64_t{15},
        int64_t{115},
        int64_t{218},
        int64_t{2},
        int64_t{102},
        int64_t{15},
        int64_t{224},
        int64_t{217}
      )
    ),
    lea_rip(int64_t{1}, "Lr5v_lpf_consts"),
    movdqu_xm(int64_t{4}, int64_t{1}, int64_t{96}),
    movdqa_xx(int64_t{5}, int64_t{0})
  );
  const auto a5 = xa_asm(
    xa_r4x_raw(
      a4b,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{239},
        int64_t{234},
        int64_t{102},
        int64_t{15},
        int64_t{219},
        int64_t{236},
        int64_t{102},
        int64_t{15},
        int64_t{224},
        int64_t{194},
        int64_t{102},
        int64_t{15},
        int64_t{248},
        int64_t{197},
        int64_t{102},
        int64_t{15},
        int64_t{224},
        int64_t{193}
      )
    ),
    mov_ri(int64_t{1}, int64_t{9}),
    cmp_ri(int64_t{0}, int64_t{9}),
    cmovcc("a", int64_t{0}, int64_t{1}),
    sub_ri(int64_t{0}, int64_t{2}),
    shl_ri(int64_t{0}, int64_t{5}),
    lea_rip(int64_t{1}, "Lr5pf_shuf"),
    add_rr(int64_t{1}, int64_t{0}),
    movdqu_xm(int64_t{4}, int64_t{1}, int64_t{0}),
    movdqu_xm(int64_t{5}, int64_t{1}, int64_t{16})
  );
  return xa_asm(
    xa_r4x_raw(
      a5,
      sexp(
        int64_t{102},
        int64_t{15},
        int64_t{56},
        int64_t{0},
        int64_t{196},
        int64_t{102},
        int64_t{15},
        int64_t{56},
        int64_t{0},
        int64_t{221},
        int64_t{102},
        int64_t{15},
        int64_t{235},
        int64_t{195}
      )
    ),
    movq_rx(int64_t{1}, int64_t{0}),
    pshufd_xxi(int64_t{0}, int64_t{0}, int64_t{78}),
    movq_rx(int64_t{2}, int64_t{0}),
    mov_rr(int64_t{3}, int64_t{7}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{1}),
    shr_ri(int64_t{1}, int64_t{32}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{1}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{2}),
    shr_ri(int64_t{2}, int64_t{32}),
    add_rr(int64_t{3}, int64_t{15}),
    mov_mr32(int64_t{3}, int64_t{0}, int64_t{2}),
    ret()
  );
}

/// Emit `Lr5v_vp8_row_recon` (bit16=1,bit17=1,bit18=1 in rt_r5_vp8_lpf_hw):
/// Reconstructs an ENTIRE macroblock row (mb_x = 0..r5_done-1) of Y (kind=0), U (kind=1), or V (kind=2) in ONE call!
[[nodiscard]] AlVal xa_r5x_vp8_row_recon_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("Lr5v_vp8_row_recon"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{128}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{6}),
    mov_ri(int64_t{0}, int64_t{134154239}),
    movq_xr(int64_t{12}, int64_t{0}),
    pshufd_xxi(int64_t{12}, int64_t{12}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{-134088703}),
    movq_xr(int64_t{13}, int64_t{0}),
    pshufd_xxi(int64_t{13}, int64_t{13}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1316703867}),
    movq_xr(int64_t{14}, int64_t{0}),
    pshufd_xxi(int64_t{14}, int64_t{14}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{-1970500980}),
    movq_xr(int64_t{15}, int64_t{0}),
    pshufd_xxi(int64_t{15}, int64_t{15}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{11}),
    and_ri(int64_t{0}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{11}),
    shr_ri(int64_t{0}, int64_t{2}),
    and_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{11}),
    shr_ri(int64_t{0}, int64_t{4}),
    and_ri(int64_t{0}, int64_t{4095}),
    mov_mr(int64_t{4}, int64_t{40}, int64_t{0}),
    shl_ri(int64_t{0}, int64_t{1}),
    add_ri(int64_t{0}, int64_t{71}),
    and_ri(int64_t{0}, int64_t{-8}),
    add_rr(int64_t{0}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{11}),
    shr_ri(int64_t{0}, int64_t{16}),
    and_ri(int64_t{0}, int64_t{4095}),
    mov_mr(int64_t{4}, int64_t{48}, int64_t{0}),
    mov_rr(int64_t{15}, int64_t{11}),
    shr_ri(int64_t{15}, int64_t{28}),
    and_ri(int64_t{15}, int64_t{32767}),
    add_ri(int64_t{1}, int64_t{1456}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{1}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{0}),
    label("Lr5vrr_mlp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{56}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{48}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5vrr_done"),
    mov_rr(int64_t{12}, int64_t{0}),
    shl_ri(int64_t{12}, int64_t{3}),
    sub_rr(int64_t{12}, int64_t{0}),
    shl_ri(int64_t{12}, int64_t{7}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{8}),
    add_rr(int64_t{12}, int64_t{6}),
    mov_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{2}),
    add_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{2}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{16}),
    add_rr(int64_t{5}, int64_t{2}),
    movzx_rm8(int64_t{1}, int64_t{5}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{1}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{24}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("ne", "Lr5vrr_uv"),
    mov_rr(int64_t{13}, int64_t{0}),
    shl_ri(int64_t{13}, int64_t{4}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{0}),
    add_rr(int64_t{13}, int64_t{2}),
    movzx_rm8(int64_t{1}, int64_t{5}, int64_t{2}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5vrr_if"),
    mov_rr(int64_t{7}, int64_t{13}),
    movzx_rm8(int64_t{0}, int64_t{5}, int64_t{4}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{32}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{56}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vrr_hla"),
    mov_ri(int64_t{10}, int64_t{1}),
    label("Lr5vrr_hla"),
    mov_ri(int64_t{9}, int64_t{16}),
    call("Lr5v_pred_sq"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{88}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vrr_mnx"),
    movzx_rm8(int64_t{0}, int64_t{12}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vrr_mnx"),
    xor_rr(int64_t{14}, int64_t{14}),
    label("Lr5vrr_ysl"),
    mov_rr(int64_t{8}, int64_t{14}),
    add_rr(int64_t{8}, int64_t{12}),
    movzx_rm8(int64_t{8}, int64_t{8}, int64_t{80}),
    mov_rr(int64_t{10}, int64_t{14}),
    shl_ri(int64_t{10}, int64_t{5}),
    add_rr(int64_t{10}, int64_t{12}),
    add_ri(int64_t{10}, int64_t{128}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("ne", "Lr5vrr_ysg"),
    movzx_rm16(int64_t{1}, int64_t{10}, int64_t{0}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vrr_ysn"),
    label("Lr5vrr_ysg"),
    mov_rr(int64_t{7}, int64_t{13}),
    call("Lr5vi_sub"),
    label("Lr5vrr_ysn"),
    add_ri(int64_t{14}, int64_t{1}),
    add_ri(int64_t{13}, int64_t{4}),
    mov_rr(int64_t{1}, int64_t{14}),
    and_ri(int64_t{1}, int64_t{3}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5vrr_ysl"),
    mov_rr(int64_t{1}, int64_t{15}),
    shl_ri(int64_t{1}, int64_t{2}),
    sub_ri(int64_t{1}, int64_t{16}),
    add_rr(int64_t{13}, int64_t{1}),
    cmp_ri(int64_t{14}, int64_t{16}),
    jcc("b", "Lr5vrr_ysl"),
    jmp("Lr5vrr_mnx"),
    label("Lr5vrr_if"),
    xor_rr(int64_t{1}, int64_t{1}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{32}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5vrr_fht"),
    or_ri(int64_t{1}, int64_t{9}),
    label("Lr5vrr_fht"),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{56}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5vrr_fhl"),
    or_ri(int64_t{1}, int64_t{2}),
    label("Lr5vrr_fhl"),
    add_ri(int64_t{2}, int64_t{1}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{40}),
    cmp_rr(int64_t{2}, int64_t{6}),
    jcc("ae", "Lr5vrr_far"),
    or_ri(int64_t{1}, int64_t{16}),
    label("Lr5vrr_far"),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{1}),
    xor_rr(int64_t{14}, int64_t{14}),
    label("Lr5vrr_ifl"),
    mov_rr(int64_t{1}, int64_t{14}),
    shr_ri(int64_t{1}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{14}),
    and_ri(int64_t{2}, int64_t{3}),
    mov_rr(int64_t{7}, int64_t{13}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{96}),
    mov_rr(int64_t{6}, int64_t{1}),
    shl_ri(int64_t{6}, int64_t{5}),
    or_rr(int64_t{8}, int64_t{6}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vrr_sya"),
    or_ri(int64_t{8}, int64_t{1}),
    label("Lr5vrr_sya"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", "Lr5vrr_sxa"),
    or_ri(int64_t{8}, int64_t{2}),
    label("Lr5vrr_sxa"),
    cmp_ri(int64_t{2}, int64_t{3}),
    jcc("ae", "Lr5vrr_sxc"),
    or_ri(int64_t{8}, int64_t{4}),
    label("Lr5vrr_sxc"),
    mov_rr(int64_t{6}, int64_t{5}),
    add_rr(int64_t{6}, int64_t{14}),
    movzx_rm8(int64_t{0}, int64_t{6}, int64_t{4}),
    call("Lr5v_pred_four"),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{88}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5vrr_ifn"),
    mov_rr(int64_t{8}, int64_t{14}),
    add_rr(int64_t{8}, int64_t{12}),
    movzx_rm8(int64_t{8}, int64_t{8}, int64_t{80}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5vrr_ifn"),
    mov_rr(int64_t{10}, int64_t{14}),
    shl_ri(int64_t{10}, int64_t{5}),
    add_rr(int64_t{10}, int64_t{12}),
    add_ri(int64_t{10}, int64_t{128}),
    mov_rr(int64_t{7}, int64_t{13}),
    call("Lr5vi_sub"),
    label("Lr5vrr_ifn"),
    add_ri(int64_t{14}, int64_t{1}),
    add_ri(int64_t{13}, int64_t{4}),
    mov_rr(int64_t{1}, int64_t{14}),
    and_ri(int64_t{1}, int64_t{3}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5vrr_ifl"),
    mov_rr(int64_t{1}, int64_t{15}),
    shl_ri(int64_t{1}, int64_t{2}),
    sub_ri(int64_t{1}, int64_t{16}),
    add_rr(int64_t{13}, int64_t{1}),
    cmp_ri(int64_t{14}, int64_t{16}),
    jcc("b", "Lr5vrr_ifl"),
    jmp("Lr5vrr_mnx"),
    label("Lr5vrr_uv"),
    mov_rr(int64_t{13}, int64_t{0}),
    shl_ri(int64_t{13}, int64_t{3}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{0}),
    add_rr(int64_t{13}, int64_t{1}),
    mov_rr(int64_t{7}, int64_t{13}),
    movzx_rm8(int64_t{0}, int64_t{5}, int64_t{3}),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{32}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{56}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vrr_uhl"),
    mov_ri(int64_t{10}, int64_t{1}),
    label("Lr5vrr_uhl"),
    mov_ri(int64_t{9}, int64_t{8}),
    call("Lr5v_pred_sq"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{88}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vrr_mnx"),
    movzx_rm8(int64_t{0}, int64_t{12}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vrr_mnx"),
    mov_ri(int64_t{14}, int64_t{16}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{24}),
    cmp_ri(int64_t{1}, int64_t{1}),
    jcc("e", "Lr5vrr_uvb"),
    mov_ri(int64_t{14}, int64_t{20}),
    label("Lr5vrr_uvb"),
    mov_rr(int64_t{0}, int64_t{14}),
    add_ri(int64_t{0}, int64_t{4}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
    label("Lr5vrr_uvl"),
    mov_rr(int64_t{8}, int64_t{14}),
    add_rr(int64_t{8}, int64_t{12}),
    movzx_rm8(int64_t{8}, int64_t{8}, int64_t{80}),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5vrr_uvn"),
    mov_rr(int64_t{10}, int64_t{14}),
    shl_ri(int64_t{10}, int64_t{5}),
    add_rr(int64_t{10}, int64_t{12}),
    add_ri(int64_t{10}, int64_t{128}),
    mov_rr(int64_t{7}, int64_t{13}),
    call("Lr5vi_sub"),
    label("Lr5vrr_uvn"),
    add_ri(int64_t{14}, int64_t{1}),
    add_ri(int64_t{13}, int64_t{4}),
    mov_rr(int64_t{1}, int64_t{14}),
    and_ri(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", "Lr5vrr_uvl"),
    mov_rr(int64_t{1}, int64_t{15}),
    shl_ri(int64_t{1}, int64_t{2}),
    sub_ri(int64_t{1}, int64_t{8}),
    add_rr(int64_t{13}, int64_t{1}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{96}),
    cmp_rr(int64_t{14}, int64_t{0}),
    jcc("b", "Lr5vrr_uvl"),
    label("Lr5vrr_mnx"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{56}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{0}),
    jmp("Lr5vrr_mlp"),
    label("Lr5vrr_done"),
    add_ri(int64_t{4}, int64_t{128}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
  return xa_r5v_pred4x4_onto(xa_r5v_pred_sq_onto(a0));
}

/// Emit `Lr5j_prog_safe` (flt 15 bpp=10, invoked via flt 19 mode 5): exact wrap-free AVX2 prog-plane-safe? check.
[[nodiscard]] AlVal xa_r5x_jpeg_prog_safe_onto(auto acc) {
  const auto chk16_clean = [=](auto a, auto rc, auto rq) -> AlVal {
    return xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              xa_r5x_vex(
                xa_r5x_vex(
                  xa_r5x_vex(
                    a,
                    int64_t{1},
                    int64_t{0},
                    int64_t{1},
                    rc,
                    int64_t{229},
                    int64_t{8},
                    rq,
                    int64_t{-1}
                  ),
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  rc,
                  int64_t{213},
                  int64_t{9},
                  rq,
                  int64_t{-1}
                ),
                int64_t{1},
                int64_t{0},
                int64_t{1},
                int64_t{10},
                int64_t{113},
                int64_t{4},
                int64_t{9},
                int64_t{15}
              ),
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{8},
              int64_t{239},
              int64_t{8},
              int64_t{10},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{9},
            int64_t{253},
            int64_t{9},
            int64_t{13},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{9},
          int64_t{219},
          int64_t{9},
          int64_t{14},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{12},
        int64_t{235},
        int64_t{12},
        int64_t{8},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{12},
      int64_t{235},
      int64_t{12},
      int64_t{9},
      int64_t{-1}
    );
  };
  const auto a0 = xa_r5x_vex(
    xa_r5x_vex(
      xa_asm(
        acc,
        label("Lr5j_prog_safe"),
        vmovdqu_ym(int64_t{4}, int64_t{1}, int64_t{0}),
        vmovdqu_ym(int64_t{5}, int64_t{1}, int64_t{32}),
        vmovdqu_ym(int64_t{6}, int64_t{1}, int64_t{64}),
        vmovdqu_ym(int64_t{7}, int64_t{1}, int64_t{96}),
        vpxor_yyy(int64_t{15}, int64_t{15}, int64_t{15}),
        vpxor_yyy(int64_t{12}, int64_t{12}, int64_t{12}),
        mov_ri(int64_t{0}, int64_t{67109888})
      ),
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{110},
      int64_t{13},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{88},
    int64_t{13},
    int64_t{13},
    int64_t{-1}
  );
  const auto a1 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_asm(a0, mov_ri(int64_t{0}, int64_t{-134154240})),
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{110},
        int64_t{14},
        int64_t{0},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{88},
      int64_t{14},
      int64_t{14},
      int64_t{-1}
    ),
    label("Lr5jps_lp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", "Lr5jps_end"),
    vmovdqu_ym(int64_t{0}, int64_t{2}, int64_t{0}),
    vmovdqu_ym(int64_t{1}, int64_t{2}, int64_t{32}),
    vmovdqu_ym(int64_t{2}, int64_t{2}, int64_t{64}),
    vmovdqu_ym(int64_t{3}, int64_t{2}, int64_t{96})
  );
  const auto a2 = xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_r5x_vex(
          xa_r5x_vex(
            xa_r5x_vex(
              a1,
              int64_t{1},
              int64_t{0},
              int64_t{1},
              int64_t{1},
              int64_t{235},
              int64_t{8},
              int64_t{2},
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0},
            int64_t{1},
            int64_t{8},
            int64_t{235},
            int64_t{8},
            int64_t{3},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{0},
          int64_t{1},
          int64_t{8},
          int64_t{117},
          int64_t{8},
          int64_t{15},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{215},
        int64_t{0},
        int64_t{8},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{117},
      int64_t{9},
      int64_t{15},
      int64_t{-1}
    ),
    movsx_rr(int64_t{32}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{-1}),
    jcc("ne", "Lr5jps_chk")
  );
  const auto a3 = xa_asm(
    xa_r5x_vex(
      a2,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{9},
      int64_t{-1}
    ),
    or_ri(int64_t{0}, int64_t{3}),
    movsx_rr(int64_t{32}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{-1}),
    jcc("e", "Lr5jps_nx"),
    label("Lr5jps_chk")
  );
  const auto a4 = chk16_clean(chk16_clean(chk16_clean(chk16_clean(a3, int64_t{0}, int64_t{4}), int64_t{1}, int64_t{5}), int64_t{2}, int64_t{6}), int64_t{3}, int64_t{7});
  return xa_asm(
    xa_r5x_vex(
      xa_r5x_vex(
        xa_asm(
          a4,
          label("Lr5jps_nx"),
          add_ri(int64_t{2}, int64_t{128}),
          sub_ri(int64_t{8}, int64_t{1}),
          jmp("Lr5jps_lp"),
          label("Lr5jps_end")
        ),
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{12},
        int64_t{117},
        int64_t{12},
        int64_t{15},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{215},
      int64_t{0},
      int64_t{12},
      int64_t{-1}
    ),
    movsx_rr(int64_t{32}, int64_t{0}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{-1}),
    jcc("e", "Lr5jps_ok"),
    mov_ri(int64_t{1}, int64_t{2}),
    label("Lr5jps_ok"),
    mov_mr8(int64_t{6}, int64_t{0}, int64_t{1}),
    vzeroupper(),
    mov_ri(int64_t{0}, int64_t{1}),
    jmp(int64_t{29})
  );
}

/// Shared parameterized single-block VP8 token decoder for both Lr5v_vp8_row_res ("Lr5vr_") and fused Lr5v_vp8_res ("Lr5vf_").
/// Straight-line fallthrough pipeline: cblp -> EOB=1 -> cbpa -> ZERO=1 -> ONE=0 -> cbone -> rfo -> cblp (zero redundant jmps!).
// local
[[nodiscard]] AlVal xa_r5v_dec_blk_param(auto acc, auto pfx, auto fused_p) {
  const auto l = [=](auto nm) -> AlVal {
    return al_cat(pfx, nm);
  };
  const auto refill = [=](auto a, auto lbl, auto minb) -> AlVal {
    return xa_asm(
      a,
      cmp_ri(int64_t{14}, minb),
      jcc("ge", lbl),
      mov_rm(int64_t{0}, int64_t{4}, int64_t{48}),
      cmp_rr(int64_t{3}, int64_t{0}),
      jcc("a", l("eof")),
      mov_rm32(int64_t{0}, int64_t{3}, int64_t{0}),
      bswap32(int64_t{0}),
      mov_ri(int64_t{1}, int64_t{24}),
      sub_rr(int64_t{1}, int64_t{14}),
      shl_rcl(int64_t{0}),
      or_rr(int64_t{12}, int64_t{0}),
      add_ri(int64_t{14}, int64_t{32}),
      add_ri(int64_t{3}, int64_t{4}),
      label(lbl)
    );
  };
  const auto a0 = xa_asm(acc, label(l("dec_blk")));
  const auto a0r = refill(a0, l("rff"), int64_t{22});
  const auto a0p = xa_asm(
    xa_r4x_raw(
      a0r,
      sexp(
        int64_t{67},
        int64_t{15},
        int64_t{182},
        int64_t{188},
        int64_t{7},
        int64_t{48},
        int64_t{5},
        int64_t{0},
        int64_t{0}
      )
    ),
    add_rr(int64_t{7}, int64_t{9}),
    add_rr(int64_t{7}, int64_t{10}),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{0})
  );
  const auto a0z = [&]() -> AlVal {
    if (al_truthy(fused_p)) {
      return xa_asm(
        xa_r5v_bit_jbe(a0p, "Lr5vf_blk_emp_n", int64_t{6}),
        movdqu_mx(int64_t{5}, int64_t{0}, int64_t{11}),
        movdqu_mx(int64_t{5}, int64_t{16}, int64_t{11})
      );
    } else {
      return xa_asm(
        xa_r5v_bit_rm1_j0(a0p, l("blk_ret"), l("pzf")),
        mov_rm(int64_t{1}, int64_t{4}, int64_t{80}),
        pxor_xx(int64_t{0}, int64_t{0}),
        cmp_ri(int64_t{8}, int64_t{0}),
        jcc("e", l("lza")),
        mov_rm(int64_t{2}, int64_t{4}, int64_t{312}),
        cmp_ri(int64_t{2}, int64_t{0}),
        jcc("e", l("lza")),
        movzx_rm16(int64_t{0}, int64_t{1}, int64_t{0}),
        movdqu_mx(int64_t{1}, int64_t{0}, int64_t{0}),
        movdqu_mx(int64_t{1}, int64_t{16}, int64_t{0}),
        mov_mr16(int64_t{1}, int64_t{0}, int64_t{0}),
        jmp(l("cbpa")),
        label(l("lza")),
        movdqu_mx(int64_t{1}, int64_t{0}, int64_t{0}),
        movdqu_mx(int64_t{1}, int64_t{16}, int64_t{0})
      );
    }
  }();
  const auto a4 = xa_asm(
    xa_r5v_bit_jbe(
      xa_asm(a0z, label(l("cbpa")), movzx_rm8(int64_t{0}, int64_t{7}, int64_t{1})),
      l("cbz_n"),
      int64_t{6}
    ),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{2})
  );
  const auto a5 = xa_asm(
    xa_r4x_raw(
      xa_asm(
        xa_r5v_bit_ja(a4, l("cbgea_n"), int64_t{6}),
        mov_ri(int64_t{9}, int64_t{11}),
        mov_rm(int64_t{11}, int64_t{4}, int64_t{96}),
        mov_rm(int64_t{0}, int64_t{4}, int64_t{88}),
        cmp_ri(int64_t{8}, int64_t{0}),
        cmovcc("e", int64_t{11}, int64_t{0}),
        label(l("rfo"))
      ),
      sexp(int64_t{73}, int64_t{141}, int64_t{85}, int64_t{2})
    ),
    shr_ri(int64_t{2}, int64_t{1}),
    shl_ri(int64_t{2}, int64_t{56}),
    lea_rm(int64_t{0}, int64_t{13}, int64_t{-1}),
    mov_rr(int64_t{7}, int64_t{11}),
    neg_r(int64_t{7}),
    mov_rr(int64_t{1}, int64_t{12}),
    sub_rr(int64_t{1}, int64_t{2}),
    cmovcc("ae", int64_t{13}, int64_t{0}),
    cmovcc("ae", int64_t{12}, int64_t{1}),
    cmovcc("ae", int64_t{11}, int64_t{7}),
    or_ri(int64_t{13}, int64_t{1}),
    add_rr(int64_t{12}, int64_t{12}),
    sub_ri(int64_t{14}, int64_t{1})
  );
  const auto a5a = xa_asm(
    xa_r4x_raw(
      al_if(al_truthy(fused_p), [&]() { return a5; }, [&]() { return xa_asm(a5, mov_rm(int64_t{2}, int64_t{4}, int64_t{80})); }),
      [&]() -> AlVal {
        if (al_truthy(fused_p)) {
          return sexp(
            int64_t{67},
            int64_t{15},
            int64_t{182},
            int64_t{148},
            int64_t{7},
            int64_t{32},
            int64_t{5},
            int64_t{0},
            int64_t{0},
            int64_t{102},
            int64_t{68},
            int64_t{137},
            int64_t{92},
            int64_t{85},
            int64_t{0}
          );
        } else {
          return sexp(
            int64_t{67},
            int64_t{15},
            int64_t{182},
            int64_t{132},
            int64_t{7},
            int64_t{32},
            int64_t{5},
            int64_t{0},
            int64_t{0},
            int64_t{102},
            int64_t{68},
            int64_t{137},
            int64_t{28},
            int64_t{66}
          );
        }
      }()
    ),
    add_ri(int64_t{8}, int64_t{1}),
    label(l("cblp")),
    cmp_ri(int64_t{8}, int64_t{16}),
    jcc("ae", l("blk_ret"))
  );
  const auto a1 = refill(a5a, l("rfa"), int64_t{22});
  const auto a2 = xa_asm(
    xa_r4x_raw(
      a1,
      sexp(
        int64_t{67},
        int64_t{15},
        int64_t{182},
        int64_t{188},
        int64_t{7},
        int64_t{48},
        int64_t{5},
        int64_t{0},
        int64_t{0}
      )
    ),
    add_rr(int64_t{7}, int64_t{9}),
    add_rr(int64_t{7}, int64_t{10}),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{0})
  );
  const auto a5b = xa_asm(
    xa_r5v_norm_b0(
      xa_asm(
        al_if(al_truthy(fused_p), [&]() { return xa_r5v_bit_jbe(a2, "Lr5vf_blk_ret_n", int64_t{6}); }, [&]() { return xa_r5v_bit_rm1_j0(a2, l("blk_ret"), l("pza")); }),
        jmp(l("cbpa")),
        label(l("cbz_n"))
      ),
      int64_t{6}
    ),
    label(l("cbz")),
    add_ri(int64_t{8}, int64_t{1}),
    cmp_ri(int64_t{8}, int64_t{16}),
    jcc("ae", l("blk_ret"))
  );
  const auto a5d = xa_asm(
    xa_r5v_norm_b1(
      xa_asm(
        xa_r4x_raw(
          refill(a5b, l("rfe"), int64_t{15}),
          sexp(
            int64_t{67},
            int64_t{15},
            int64_t{182},
            int64_t{188},
            int64_t{7},
            int64_t{48},
            int64_t{5},
            int64_t{0},
            int64_t{0}
          )
        ),
        add_rr(int64_t{7}, int64_t{10}),
        jmp(l("cbpa")),
        label(l("cbgea_n")),
        sub_rr(int64_t{13}, int64_t{0}),
        add_ri(int64_t{0}, int64_t{1}),
        shl_ri(int64_t{0}, int64_t{56}),
        sub_rr(int64_t{12}, int64_t{0})
      ),
      int64_t{6}
    ),
    label(l("cbgea")),
    mov_ri(int64_t{9}, int64_t{22})
  );
  const auto a5s = al_if(al_truthy(fused_p), [&]() { return xa_asm(a5d, mov_mr(int64_t{4}, int64_t{288}, int64_t{6})); }, [&]() { return a5d; });
  const auto a5r = xa_asm(
    refill(a5s, l("rfg"), int64_t{22}),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{3})
  );
  const auto a6 = xa_asm(
    xa_r5v_bit_rm1_j0(a5r, l("cbtfa"), l("pda")),
    jmp(l("cbgeb")),
    label(l("cbtfa")),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{4})
  );
  const auto a7 = xa_asm(
    xa_r5v_bit_rm1_j0(a6, l("cbtw"), l("pdb")),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{5}),
    jmp(l("cbtf")),
    label(l("cbtw")),
    mov_ri(int64_t{11}, int64_t{2}),
    jmp(l("cbsign")),
    label(l("cbtf"))
  );
  const auto a8 = xa_asm(
    xa_r5v_bool_val_rm1(a7, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{2}),
    add_ri(int64_t{11}, int64_t{3}),
    jmp(l("cbsign")),
    label(l("cbgeb"))
  );
  const auto a9 = refill(a8, l("rfb"), int64_t{22});
  const auto a10 = xa_asm(
    xa_r5v_bit_rm1_j0(
      xa_asm(a9, movzx_rm8(int64_t{0}, int64_t{7}, int64_t{6})),
      l("cbfx"),
      l("pdd")
    ),
    jmp(l("cbcat")),
    label(l("cbfx")),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{7})
  );
  const auto a11 = xa_asm(
    xa_r5v_bit_rm1_j0(a10, l("cbfs"), l("pde")),
    jmp(l("cbst")),
    label(l("cbfs")),
    mov_ri(int64_t{0}, int64_t{159})
  );
  const auto a12 = xa_asm(
    xa_r5v_bool_val_rm1(a11, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{2}),
    add_ri(int64_t{11}, int64_t{5}),
    jmp(l("cbsign")),
    label(l("cbst"))
  );
  const auto a12r = xa_asm(refill(a12, l("rfh"), int64_t{22}), mov_ri(int64_t{0}, int64_t{165}));
  const auto a13 = xa_asm(
    xa_r5v_bool_val_rm1(a12r, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{2}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_ri(int64_t{11}, int64_t{7}),
    mov_ri(int64_t{0}, int64_t{145})
  );
  const auto a14 = xa_asm(
    xa_r5v_bool_val_rm1(a13, int64_t{0}),
    add_rr(int64_t{11}, int64_t{2}),
    jmp(l("cbsign")),
    label(l("cbcat")),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{8})
  );
  const auto a15 = xa_asm(
    xa_r5v_bool_val_rm1(a14, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{112}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{9})
  );
  const auto a16 = xa_asm(
    xa_r5v_bool_val_rm1(a15, int64_t{0}),
    mov_rm(int64_t{11}, int64_t{4}, int64_t{112}),
    shl_ri(int64_t{11}, int64_t{1}),
    add_rr(int64_t{11}, int64_t{2}),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("ne", l("ctb")),
    mov_ri(int64_t{7}, int64_t{1376}),
    mov_ri(int64_t{0}, int64_t{3}),
    mov_ri(int64_t{6}, int64_t{11}),
    jmp(l("ctgo")),
    label(l("ctb")),
    cmp_ri(int64_t{11}, int64_t{1}),
    jcc("ne", l("ctc")),
    mov_ri(int64_t{7}, int64_t{1380}),
    mov_ri(int64_t{0}, int64_t{4}),
    mov_ri(int64_t{6}, int64_t{19}),
    jmp(l("ctgo")),
    label(l("ctc")),
    cmp_ri(int64_t{11}, int64_t{2}),
    jcc("ne", l("ctd")),
    mov_ri(int64_t{7}, int64_t{1384}),
    mov_ri(int64_t{0}, int64_t{5}),
    mov_ri(int64_t{6}, int64_t{35}),
    jmp(l("ctgo")),
    label(l("ctd")),
    mov_ri(int64_t{7}, int64_t{1392}),
    mov_ri(int64_t{0}, int64_t{11}),
    mov_ri(int64_t{6}, int64_t{67}),
    label(l("ctgo")),
    add_rr(int64_t{7}, int64_t{15}),
    mov_mr(int64_t{4}, int64_t{112}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{120}, int64_t{6}),
    xor_rr(int64_t{11}, int64_t{11}),
    label(l("ctlp")),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{112}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", l("ctdn")),
    sub_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{112}, int64_t{0})
  );
  const auto a17 = refill(a16, l("rfc"), int64_t{22});
  const auto a18 = xa_asm(
    xa_r5v_bool_val_rm1(
      xa_asm(
        a17,
        movzx_rm8(int64_t{0}, int64_t{7}, int64_t{0}),
        add_ri(int64_t{7}, int64_t{1})
      ),
      int64_t{0}
    ),
    shl_ri(int64_t{11}, int64_t{1}),
    or_rr(int64_t{11}, int64_t{2}),
    jmp(l("ctlp")),
    label(l("ctdn")),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{120}),
    add_rr(int64_t{11}, int64_t{6}),
    label(l("cbsign"))
  );
  const auto a19 = refill(a18, l("rfd"), int64_t{22});
  return xa_asm(
    al_if(al_truthy(fused_p), [&]() { return xa_asm(a19, mov_rm(int64_t{6}, int64_t{4}, int64_t{288})); }, [&]() { return a19; }),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{96}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{88}),
    cmp_ri(int64_t{8}, int64_t{0}),
    cmovcc("e", int64_t{0}, int64_t{2}),
    imul_rr(int64_t{11}, int64_t{0}),
    jmp(l("rfo"))
  );
}

/// Emit `Lr5v_vp8_p0_row` (bit16=1, bit17=0, bit18=0, bit19=1 in rt_r5_vp8_lpf_hw):
/// Whole-row Partition 0 intra-mode bool-decoder writing [seg,skip,is_i4,uv_m,ym/bmode[0..15]] DIRECTLY into v8tab[1456..]!
/// Eliminates vp8-parse-intra-row-step! AND pack-v8-row-meta! (-3.0 ms!). All labels end in [a-z]!
/// Entry: r11=send, rsi=dp(v8tab), rdx=rp(s base), rcx=p0_off (inside v8tab: [0..63]=state, [64..963]=bm_probs(900), [964..981]=bm_tree(18 s8), [984..]=top_bmode[mb_w*4]).
/// State at [v8tab+p0_off]: +0=pos, +8=val, +16=rng, +24=bits, +32=flags(b0=seg_upd,b1=skip_on,b8..15=skip_p,b16..23=sp0,b24..31=sp1,b32..39=sp2), +40=mb_w, +48=b_left(4B), +56=status.
[[nodiscard]] AlVal xa_r5x_vp8_p0_row_onto(auto acc) {
  const auto refill = [=](auto a, auto lbl) -> AlVal {
    return xa_asm(
      a,
      cmp_ri(int64_t{14}, int64_t{21}),
      jcc("ge", lbl),
      mov_rm(int64_t{0}, int64_t{4}, int64_t{48}),
      cmp_rr(int64_t{3}, int64_t{0}),
      jcc("a", "Lr5vp_eof"),
      mov_rm32(int64_t{0}, int64_t{3}, int64_t{0}),
      bswap32(int64_t{0}),
      mov_ri(int64_t{1}, int64_t{24}),
      sub_rr(int64_t{1}, int64_t{14}),
      shl_rcl(int64_t{0}),
      or_rr(int64_t{12}, int64_t{0}),
      add_ri(int64_t{14}, int64_t{32}),
      add_ri(int64_t{3}, int64_t{4}),
      label(lbl)
    );
  };
  const auto refill1 = [=](auto a, auto lbl) -> AlVal {
    return xa_asm(
      a,
      cmp_ri(int64_t{14}, int64_t{8}),
      jcc("ge", lbl),
      mov_rm(int64_t{0}, int64_t{4}, int64_t{48}),
      cmp_rr(int64_t{3}, int64_t{0}),
      jcc("a", "Lr5vp_eof"),
      mov_rm32(int64_t{0}, int64_t{3}, int64_t{0}),
      bswap32(int64_t{0}),
      mov_ri(int64_t{1}, int64_t{24}),
      sub_rr(int64_t{1}, int64_t{14}),
      shl_rcl(int64_t{0}),
      or_rr(int64_t{12}, int64_t{0}),
      add_ri(int64_t{14}, int64_t{32}),
      add_ri(int64_t{3}, int64_t{4}),
      label(lbl)
    );
  };
  const auto a0 = xa_asm(
    acc,
    label("Lr5v_vp8_p0_row"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{128}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{6}),
    add_rr(int64_t{1}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{1}),
    mov_rr(int64_t{15}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{11}),
    add_rr(int64_t{0}, int64_t{2}),
    sub_ri(int64_t{0}, int64_t{4}),
    mov_mr(int64_t{4}, int64_t{48}, int64_t{0}),
    mov_rm(int64_t{3}, int64_t{15}, int64_t{0}),
    add_rr(int64_t{3}, int64_t{2}),
    mov_rm(int64_t{12}, int64_t{15}, int64_t{8}),
    mov_rm(int64_t{13}, int64_t{15}, int64_t{16}),
    sub_ri(int64_t{13}, int64_t{1}),
    mov_rm(int64_t{14}, int64_t{15}, int64_t{24}),
    cmp_ri(int64_t{14}, int64_t{-7}),
    jcc("ge", "Lr5vp_shi"),
    xor_rr(int64_t{12}, int64_t{12}),
    jmp("Lr5vp_shd"),
    label("Lr5vp_shi"),
    mov_ri(int64_t{1}, int64_t{56}),
    sub_rr(int64_t{1}, int64_t{14}),
    shl_rcl(int64_t{12}),
    label("Lr5vp_shd"),
    mov_mr(int64_t{4}, int64_t{56}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{12}),
    mov_mr(int64_t{4}, int64_t{72}, int64_t{13}),
    mov_mr(int64_t{4}, int64_t{80}, int64_t{14}),
    mov_rm(int64_t{0}, int64_t{15}, int64_t{32}),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{15}, int64_t{40}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{104}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{40}, int64_t{0}),
    label("Lr5vp_mlp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{40}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{32}),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5vp_ok"),
    mov_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{2}),
    add_rr(int64_t{5}, int64_t{0}),
    shl_ri(int64_t{5}, int64_t{2}),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{8}),
    add_rr(int64_t{5}, int64_t{6}),
    add_ri(int64_t{5}, int64_t{1456}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{5}),
    mov_rr(int64_t{6}, int64_t{0}),
    shl_ri(int64_t{6}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{15}),
    mov_rm32(int64_t{6}, int64_t{6}, int64_t{984}),
    mov_mr32(int64_t{4}, int64_t{96}, int64_t{6})
  );
  const auto a1 = refill(a0, "Lr5vp_rfa");
  const auto a2 = xa_asm(
    a1,
    xor_rr(int64_t{2}, int64_t{2}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{24}),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vp_segd"),
    mov_rr(int64_t{0}, int64_t{7}),
    shr_ri(int64_t{0}, int64_t{16}),
    and_ri(int64_t{0}, int64_t{255})
  );
  const auto a3 = xa_asm(
    xa_r5v_bool_val_rm1(a2, int64_t{10}),
    mov_rr(int64_t{9}, int64_t{2}),
    shl_ri(int64_t{9}, int64_t{1}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{24}),
    mov_rr(int64_t{0}, int64_t{7}),
    shr_ri(int64_t{0}, int64_t{24}),
    and_ri(int64_t{0}, int64_t{255}),
    mov_rr(int64_t{6}, int64_t{7}),
    shr_ri(int64_t{6}, int64_t{32}),
    and_ri(int64_t{6}, int64_t{255}),
    cmp_ri(int64_t{2}, int64_t{0}),
    cmovcc("ne", int64_t{0}, int64_t{6})
  );
  const auto a5 = xa_asm(
    xa_r5v_bool_val_rm1(a3, int64_t{10}),
    or_rr(int64_t{2}, int64_t{9}),
    label("Lr5vp_segd"),
    mov_mr8(int64_t{5}, int64_t{0}, int64_t{2}),
    xor_rr(int64_t{2}, int64_t{2}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{24}),
    mov_rr(int64_t{0}, int64_t{7}),
    and_ri(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vp_skd"),
    mov_rr(int64_t{0}, int64_t{7}),
    shr_ri(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{255})
  );
  const auto a6 = xa_asm(
    xa_r5v_bool_val_rm1(a5, int64_t{10}),
    label("Lr5vp_skd"),
    mov_mr8(int64_t{5}, int64_t{1}, int64_t{2})
  );
  const auto a6r = xa_asm(refill(a6, "Lr5vp_rfy"), mov_ri(int64_t{0}, int64_t{145}));
  const auto a7 = xa_asm(
    xa_r5v_bit_rm1_j0(a6r, "Lr5vp_i4", "Lr5vp_pym"),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr8(int64_t{5}, int64_t{2}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{156})
  );
  const auto a8 = xa_asm(
    xa_r5v_bool_val_rm1(a7, int64_t{10}),
    mov_rr(int64_t{9}, int64_t{2}),
    mov_ri(int64_t{0}, int64_t{163}),
    mov_ri(int64_t{6}, int64_t{128}),
    cmp_ri(int64_t{2}, int64_t{0}),
    cmovcc("ne", int64_t{0}, int64_t{6})
  );
  const auto a9b = xa_asm(
    xa_r5v_bool_val_rm1(a8, int64_t{10}),
    shl_ri(int64_t{9}, int64_t{1}),
    or_rr(int64_t{9}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{9}),
    shl_ri(int64_t{1}, int64_t{2}),
    mov_ri(int64_t{2}, int64_t{4896}),
    shr_rcl(int64_t{2}),
    and_ri(int64_t{2}, int64_t{3}),
    mov_mr8(int64_t{5}, int64_t{4}, int64_t{2}),
    mov_rr(int64_t{0}, int64_t{2}),
    shl_ri(int64_t{0}, int64_t{8}),
    or_rr(int64_t{2}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{2}),
    shl_ri(int64_t{0}, int64_t{16}),
    or_rr(int64_t{2}, int64_t{0}),
    mov_mr32(int64_t{4}, int64_t{104}, int64_t{2}),
    jmp("Lr5vp_uv"),
    label("Lr5vp_i4"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr8(int64_t{5}, int64_t{2}, int64_t{0}),
    xor_rr(int64_t{8}, int64_t{8}),
    label("Lr5vp_blp"),
    cmp_ri(int64_t{8}, int64_t{16}),
    jcc("ae", "Lr5vp_uv"),
    mov_rr(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{6}, int64_t{4}),
    add_rr(int64_t{6}, int64_t{0}),
    movzx_rm8(int64_t{7}, int64_t{6}, int64_t{96}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vp_lmok"),
    mov_rr(int64_t{1}, int64_t{8}),
    shr_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{1}, int64_t{4}),
    movzx_rm8(int64_t{9}, int64_t{1}, int64_t{104}),
    label("Lr5vp_lmok"),
    imul_rri(int64_t{7}, int64_t{7}, int64_t{90}),
    imul_rri(int64_t{0}, int64_t{9}, int64_t{9}),
    add_rr(int64_t{7}, int64_t{0}),
    add_rr(int64_t{7}, int64_t{15}),
    add_ri(int64_t{7}, int64_t{64})
  );
  const auto a10a = refill(a9b, "Lr5vp_rfb");
  const auto a10b = xa_asm(
    xa_r5v_bit_jbe(
      xa_asm(a10a, movzx_rm8(int64_t{0}, int64_t{7}, int64_t{0})),
      "Lr5vp_mdc",
      int64_t{10}
    ),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{1})
  );
  const auto a10c = xa_asm(
    xa_r5v_bit_jbe(a10b, "Lr5vp_mtm", int64_t{10}),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{2})
  );
  const auto a10d = refill(xa_r5v_bit_jbe(a10c, "Lr5vp_mve", int64_t{10}), "Lr5vp_rfd");
  const auto a11a = xa_asm(
    xa_r5v_bit_jbe(
      xa_asm(a10d, movzx_rm8(int64_t{0}, int64_t{7}, int64_t{3})),
      "Lr5vp_bml",
      int64_t{10}
    ),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{6})
  );
  const auto a11b = xa_asm(
    xa_r5v_bit_jbe(a11a, "Lr5vp_mld", int64_t{10}),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{7})
  );
  const auto a11c = xa_asm(
    refill1(xa_r5v_bit_jbe(a11b, "Lr5vp_mvl", int64_t{10}), "Lr5vp_rfh"),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{8})
  );
  const auto a11d = xa_asm(
    xa_r5v_norm_b0(
      xa_asm(
        xa_r5v_bool_val_rm1(a11c, int64_t{10}),
        mov_rr(int64_t{9}, int64_t{2}),
        add_ri(int64_t{9}, int64_t{8}),
        jmp("Lr5vp_bmst"),
        label("Lr5vp_bml")
      ),
      int64_t{10}
    ),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{4})
  );
  const auto a11e = xa_asm(
    xa_r5v_bit_jbe(a11d, "Lr5vp_mhe", int64_t{10}),
    movzx_rm8(int64_t{0}, int64_t{7}, int64_t{5})
  );
  const auto a12 = xa_asm(
    xa_r5v_norm_b0(
      xa_asm(
        xa_r5v_bool_val_rm1(a11e, int64_t{10}),
        mov_rr(int64_t{9}, int64_t{2}),
        add_ri(int64_t{9}, int64_t{4}),
        jmp("Lr5vp_bmst"),
        label("Lr5vp_mdc"),
        xor_rr(int64_t{9}, int64_t{9}),
        jmp("Lr5vp_bmzn"),
        label("Lr5vp_mtm"),
        mov_ri(int64_t{9}, int64_t{1}),
        jmp("Lr5vp_bmzn"),
        label("Lr5vp_mve"),
        mov_ri(int64_t{9}, int64_t{2}),
        jmp("Lr5vp_bmzn"),
        label("Lr5vp_mhe"),
        mov_ri(int64_t{9}, int64_t{3}),
        jmp("Lr5vp_bmzn"),
        label("Lr5vp_mld"),
        mov_ri(int64_t{9}, int64_t{6}),
        jmp("Lr5vp_bmzn"),
        label("Lr5vp_mvl"),
        mov_ri(int64_t{9}, int64_t{7}),
        label("Lr5vp_bmzn")
      ),
      int64_t{10}
    ),
    label("Lr5vp_bmst"),
    mov_rr(int64_t{6}, int64_t{5}),
    add_rr(int64_t{6}, int64_t{8}),
    mov_mr8(int64_t{6}, int64_t{4}, int64_t{9}),
    mov_rr(int64_t{0}, int64_t{8}),
    and_ri(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{6}, int64_t{4}),
    add_rr(int64_t{6}, int64_t{0}),
    mov_mr8(int64_t{6}, int64_t{96}, int64_t{9}),
    cmp_ri(int64_t{0}, int64_t{3}),
    jcc("ne", "Lr5vp_bnx"),
    mov_rr(int64_t{1}, int64_t{8}),
    shr_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{1}, int64_t{4}),
    mov_mr8(int64_t{1}, int64_t{104}, int64_t{9}),
    label("Lr5vp_bnx"),
    add_ri(int64_t{8}, int64_t{1}),
    jmp("Lr5vp_blp"),
    label("Lr5vp_uv")
  );
  const auto a13 = refill(a12, "Lr5vp_rfc");
  const auto a14 = xa_asm(
    xa_r5v_bit_rm1_j0(
      xa_asm(a13, mov_ri(int64_t{0}, int64_t{142})),
      "Lr5vp_uvz",
      "Lr5vp_pua"
    ),
    mov_ri(int64_t{0}, int64_t{114})
  );
  const auto a15 = xa_asm(
    xa_r5v_bit_rm1_j0(a14, "Lr5vp_uvv", "Lr5vp_pub"),
    mov_ri(int64_t{0}, int64_t{183})
  );
  const auto a16 = xa_asm(
    xa_r5v_bool_val_rm1(a15, int64_t{10}),
    shl_ri(int64_t{2}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{3}),
    sub_rr(int64_t{0}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{0}),
    jmp("Lr5vp_uvst"),
    label("Lr5vp_uvz"),
    xor_rr(int64_t{2}, int64_t{2}),
    jmp("Lr5vp_uvst"),
    label("Lr5vp_uvv"),
    mov_ri(int64_t{2}, int64_t{2}),
    label("Lr5vp_uvst"),
    mov_mr8(int64_t{5}, int64_t{3}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{40}),
    add_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{40}, int64_t{0}),
    jmp("Lr5vp_mlp"),
    label("Lr5vp_eof"),
    mov_rm(int64_t{3}, int64_t{4}, int64_t{56}),
    mov_rm(int64_t{12}, int64_t{4}, int64_t{64}),
    mov_rm(int64_t{13}, int64_t{4}, int64_t{72}),
    mov_rm(int64_t{14}, int64_t{4}, int64_t{80}),
    mov_ri(int64_t{7}, int64_t{2}),
    jmp("Lr5vp_fin"),
    label("Lr5vp_ok"),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{32}),
    mov_rm(int64_t{5}, int64_t{4}, int64_t{8}),
    add_ri(int64_t{5}, int64_t{1456}),
    mov_rr(int64_t{6}, int64_t{15}),
    add_ri(int64_t{6}, int64_t{984}),
    label("Lr5vp_cmtlp"),
    cmp_rr(int64_t{0}, int64_t{1}),
    jcc("ae", "Lr5vp_cmtdn"),
    movzx_rm8(int64_t{2}, int64_t{5}, int64_t{2}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("ne", "Lr5vp_cmti"),
    movzx_rm8(int64_t{2}, int64_t{5}, int64_t{4}),
    mov_rr(int64_t{7}, int64_t{2}),
    shl_ri(int64_t{7}, int64_t{8}),
    or_rr(int64_t{2}, int64_t{7}),
    mov_rr(int64_t{7}, int64_t{2}),
    shl_ri(int64_t{7}, int64_t{16}),
    or_rr(int64_t{2}, int64_t{7}),
    jmp("Lr5vp_cmtst"),
    label("Lr5vp_cmti"),
    mov_rm32(int64_t{2}, int64_t{5}, int64_t{16}),
    label("Lr5vp_cmtst"),
    mov_mr32(int64_t{6}, int64_t{0}, int64_t{2}),
    add_ri(int64_t{5}, int64_t{20}),
    add_ri(int64_t{6}, int64_t{4}),
    add_ri(int64_t{0}, int64_t{1}),
    jmp("Lr5vp_cmtlp"),
    label("Lr5vp_cmtdn"),
    mov_ri(int64_t{7}, int64_t{1}),
    label("Lr5vp_fin"),
    cmp_ri(int64_t{14}, int64_t{-7}),
    jcc("ge", "Lr5vp_sho"),
    xor_rr(int64_t{12}, int64_t{12}),
    jmp("Lr5vp_shod"),
    label("Lr5vp_sho"),
    mov_ri(int64_t{1}, int64_t{56}),
    sub_rr(int64_t{1}, int64_t{14}),
    shr_rcl(int64_t{12}),
    label("Lr5vp_shod"),
    mov_rm(int64_t{15}, int64_t{4}, int64_t{16}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{0}),
    sub_rr(int64_t{3}, int64_t{2}),
    add_ri(int64_t{13}, int64_t{1}),
    mov_mr(int64_t{15}, int64_t{0}, int64_t{3}),
    mov_mr(int64_t{15}, int64_t{8}, int64_t{12}),
    mov_mr(int64_t{15}, int64_t{16}, int64_t{13}),
    mov_mr(int64_t{15}, int64_t{24}, int64_t{14}),
    mov_mr(int64_t{15}, int64_t{56}, int64_t{7}),
    add_ri(int64_t{4}, int64_t{128}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
  return a16;
}

/// Pair lo64 (xmm0..7 = cols 0..7) with hi64 ([rcx + r*8] = cols 8..15) and store 8x 16-byte aligned rows to [rdi]!
// local
[[nodiscard]] AlVal xa_r5v_pair_st16(auto acc, auto r) {
  if (r >= int64_t{8}) {
    return acc;
  } else {
    return xa_r5v_pair_st16(
      xa_asm(
        xa_r5x_sse2(
          xa_r5x_raw(
            acc,
            [&]() -> AlVal {
              if (r == int64_t{0}) {
                return sexp(int64_t{243}, int64_t{68}, int64_t{15}, int64_t{126}, int64_t{1});
              } else {
                return al_list(
                  int64_t{243},
                  int64_t{68},
                  int64_t{15},
                  int64_t{126},
                  int64_t{65},
                  (r * int64_t{8})
                );
              }
            }()
          ),
          int64_t{108},
          r,
          int64_t{8}
        ),
        movdqu_mx(int64_t{7}, int64_t{0}, r),
        add_rr(int64_t{7}, int64_t{2})
      ),
      (r + int64_t{1})
    );
  }
}

/// Store 4 rows (4B each) packed in 16B `xmm xr` to [rcx] advancing rcx += 4*rdx (preserves xmm4..7).
// local
[[nodiscard]] AlVal xa_r5v_st4r(auto acc, auto xr) {
  return xa_asm(
    acc,
    movq_rx(int64_t{0}, xr),
    mov_mr32(int64_t{1}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    shr_ri(int64_t{0}, int64_t{32}),
    mov_mr32(int64_t{1}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    pshufd_xxi(int64_t{8}, xr, int64_t{78}),
    movq_rx(int64_t{0}, int64_t{8}),
    mov_mr32(int64_t{1}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    shr_ri(int64_t{0}, int64_t{32}),
    mov_mr32(int64_t{1}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2})
  );
}

/// Load 4 rows x 4 bytes from [rcx] (advancing rcx += 4*rdx) and pack into rA=[c0|c1|c2|c3] (4x i32; clobbers rB..rD).
// local
[[nodiscard]] AlVal xa_r5v_ld4r(auto acc, auto ra, auto rb, auto rc, auto rd) {
  const auto ld1 = [=](auto a, auto r) -> AlVal {
    return xa_asm(
      xa_r4x_raw(
        a,
        [&]() -> AlVal {
          if (r < int64_t{8}) {
            return al_list(int64_t{102}, int64_t{15}, int64_t{110}, ((r * int64_t{8}) + int64_t{1}));
          } else {
            return al_list(
              int64_t{102},
              int64_t{68},
              int64_t{15},
              int64_t{110},
              (((r - int64_t{8}) * int64_t{8}) + int64_t{1})
            );
          }
        }()
      ),
      add_rr(int64_t{1}, int64_t{2})
    );
  };
  const auto a0 = ld1(ld1(ld1(ld1(acc, ra), rb), rc), rd);
  return xa_r5x_sse2(
    xa_r5x_sse2(xa_r5x_sse2(a0, int64_t{96}, ra, rb), int64_t{96}, rc, rd),
    int64_t{97},
    ra,
    rc
  );
}

/// Load 16 rows x 4 bytes from [rcx] (stride rdx) -> xmm4..7 = cols 0..3 (16B each, 0 stack spills!).
// local
[[nodiscard]] AlVal xa_r5v_ld4c16(auto acc) {
  const auto a0 = xa_r5v_ld4r(
    xa_r5v_ld4r(
      xa_r5v_ld4r(
        xa_r5v_ld4r(acc, int64_t{4}, int64_t{5}, int64_t{6}, int64_t{7}),
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{8}
      ),
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9}
    ),
    int64_t{7},
    int64_t{8},
    int64_t{9},
    int64_t{10}
  );
  const auto a1 = xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(
            a0,
            movdqa_xx(int64_t{0}, int64_t{4}),
            movdqa_xx(int64_t{1}, int64_t{4}),
            movdqa_xx(int64_t{2}, int64_t{6}),
            movdqa_xx(int64_t{3}, int64_t{6})
          ),
          int64_t{98},
          int64_t{0},
          int64_t{5}
        ),
        int64_t{106},
        int64_t{1},
        int64_t{5}
      ),
      int64_t{98},
      int64_t{2},
      int64_t{7}
    ),
    int64_t{106},
    int64_t{3},
    int64_t{7}
  );
  return xa_r5x_sse2(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_asm(
            a1,
            movdqa_xx(int64_t{4}, int64_t{0}),
            movdqa_xx(int64_t{5}, int64_t{0}),
            movdqa_xx(int64_t{6}, int64_t{1}),
            movdqa_xx(int64_t{7}, int64_t{1})
          ),
          int64_t{108},
          int64_t{4},
          int64_t{2}
        ),
        int64_t{109},
        int64_t{5},
        int64_t{2}
      ),
      int64_t{108},
      int64_t{6},
      int64_t{3}
    ),
    int64_t{109},
    int64_t{7},
    int64_t{3}
  );
}

/// Emit fused ZERO-STLF 4-edge Vertical Y LPF `Lr5v_lpf_v16i` (optional V-MB when r7=mb_blh!=0 + +4/+8/+12 -> 16B movdqu writeback!).
/// Eliminates 100% of V-MB -> V-inner STLF stalls (cols 0..3 stay in regs, cols -4..-1 written as disjoint 4B stores!).
// local
[[nodiscard]] AlVal xa_r5v_lpf_16i_onto(auto acc) {
  const auto v0 = xa_asm(
    acc,
    label("Lr5v_lpf_v16i"),
    sub_ri(int64_t{4}, int64_t{376}),
    mov_ri(int64_t{0}, int64_t{16}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{1}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{10}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", int64_t{860}),
    mov_ri(int64_t{10}, int64_t{1}),
    mov_rr(int64_t{8}, int64_t{7}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{7}),
    and_ri(int64_t{11}, int64_t{255}),
    mov_rr(int64_t{1}, int64_t{6}),
    sub_ri(int64_t{1}, int64_t{4})
  );
  const auto vm1 = xa_r5x_lpf_q8(
    xa_asm(
      xa_r5x_tr8x8_u8(
        xa_r5x_lpf_ld8(
          xa_asm(
            xa_r5x_lpf_q8(
              xa_asm(
                xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(v0, int64_t{0}, nullptr)),
                mov_rr(int64_t{1}, int64_t{4}),
                add_ri(int64_t{1}, int64_t{104})
              ),
              int64_t{0},
              int64_t{0}
            ),
            mov_rr(int64_t{1}, int64_t{2}),
            shl_ri(int64_t{1}, int64_t{3}),
            add_rr(int64_t{1}, int64_t{6}),
            sub_ri(int64_t{1}, int64_t{4})
          ),
          int64_t{0},
          nullptr
        )
      ),
      mov_rr(int64_t{1}, int64_t{4}),
      add_ri(int64_t{1}, int64_t{104})
    ),
    int64_t{1},
    int64_t{0}
  );
  const auto vm2 = xa_r5v_st4r(
    xa_r5v_st4r(
      xa_r5v_st4r(
        xa_r5v_st4r(
          xa_asm(
            xa_r5x_sse2(
              xa_r5x_sse2(
                xa_r5x_sse2(
                  xa_r5x_sse2(
                    xa_asm(
                      xa_r5x_sse2(
                        xa_r5x_sse2(
                          xa_r5x_sse2(
                            xa_r5x_sse2(
                              xa_asm(
                                xa_r5x_lpf_core(vm1, int64_t{850}, int64_t{800}, nullptr),
                                mov_ri(int64_t{0}, int64_t{1}),
                                mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
                                movdqa_xx(int64_t{8}, int64_t{0}),
                                movdqa_xx(int64_t{9}, int64_t{0}),
                                movdqa_xx(int64_t{10}, int64_t{2}),
                                movdqa_xx(int64_t{11}, int64_t{2})
                              ),
                              int64_t{96},
                              int64_t{8},
                              int64_t{1}
                            ),
                            int64_t{104},
                            int64_t{9},
                            int64_t{1}
                          ),
                          int64_t{96},
                          int64_t{10},
                          int64_t{3}
                        ),
                        int64_t{104},
                        int64_t{11},
                        int64_t{3}
                      ),
                      movdqa_xx(int64_t{0}, int64_t{8}),
                      movdqa_xx(int64_t{1}, int64_t{8}),
                      movdqa_xx(int64_t{2}, int64_t{9}),
                      movdqa_xx(int64_t{3}, int64_t{9})
                    ),
                    int64_t{97},
                    int64_t{0},
                    int64_t{10}
                  ),
                  int64_t{105},
                  int64_t{1},
                  int64_t{10}
                ),
                int64_t{97},
                int64_t{2},
                int64_t{11}
              ),
              int64_t{105},
              int64_t{3},
              int64_t{11}
            ),
            mov_rr(int64_t{1}, int64_t{6}),
            sub_ri(int64_t{1}, int64_t{4})
          ),
          int64_t{0}
        ),
        int64_t{1}
      ),
      int64_t{2}
    ),
    int64_t{3}
  );
  const auto vm3 = xa_asm(
    vm2,
    label(int64_t{850}),
    movdqu_mx(int64_t{4}, int64_t{168}, int64_t{4}),
    movdqu_mx(int64_t{4}, int64_t{184}, int64_t{5}),
    movdqu_mx(int64_t{4}, int64_t{200}, int64_t{6}),
    movdqu_mx(int64_t{4}, int64_t{216}, int64_t{7}),
    mov_rr(int64_t{1}, int64_t{6}),
    add_ri(int64_t{1}, int64_t{4})
  );
  const auto vm4 = xa_asm(
    xa_r5x_lpf_q8(
      xa_asm(
        xa_r5x_tr8x8_u8(
          xa_r5x_lpf_ld8(
            xa_asm(
              xa_r5x_lpf_q8(
                xa_asm(
                  xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(vm3, int64_t{0}, nullptr)),
                  mov_rr(int64_t{1}, int64_t{4}),
                  add_ri(int64_t{1}, int64_t{104})
                ),
                int64_t{0},
                int64_t{0}
              ),
              mov_rr(int64_t{1}, int64_t{2}),
              shl_ri(int64_t{1}, int64_t{3}),
              add_rr(int64_t{1}, int64_t{6}),
              add_ri(int64_t{1}, int64_t{4})
            ),
            int64_t{0},
            nullptr
          )
        ),
        mov_rr(int64_t{1}, int64_t{4}),
        add_ri(int64_t{1}, int64_t{104})
      ),
      int64_t{1},
      int64_t{0}
    ),
    movdqu_mx(int64_t{4}, int64_t{296}, int64_t{4}),
    movdqu_mx(int64_t{4}, int64_t{312}, int64_t{5}),
    movdqu_mx(int64_t{4}, int64_t{328}, int64_t{6}),
    movdqu_mx(int64_t{4}, int64_t{344}, int64_t{7}),
    movdqa_xx(int64_t{4}, int64_t{0}),
    movdqa_xx(int64_t{5}, int64_t{1}),
    movdqa_xx(int64_t{6}, int64_t{2}),
    movdqa_xx(int64_t{7}, int64_t{3}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{168}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{184}),
    movdqu_xm(int64_t{2}, int64_t{4}, int64_t{200}),
    movdqu_xm(int64_t{3}, int64_t{4}, int64_t{216}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{96}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rr(int64_t{8}, int64_t{7}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{7}),
    and_ri(int64_t{11}, int64_t{255}),
    jmp(int64_t{861}),
    label(int64_t{860}),
    mov_rr(int64_t{8}, int64_t{1}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{1}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{1}),
    and_ri(int64_t{11}, int64_t{255}),
    mov_rr(int64_t{1}, int64_t{6})
  );
  const auto v1 = xa_asm(
    xa_r5x_lpf_q8(
      xa_asm(
        xa_r5x_tr8x8_u8(
          xa_r5x_lpf_ld8(
            xa_asm(
              xa_r5x_lpf_q8(
                xa_asm(
                  xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(vm4, int64_t{0}, nullptr)),
                  mov_rr(int64_t{1}, int64_t{4}),
                  add_ri(int64_t{1}, int64_t{104})
                ),
                int64_t{0},
                int64_t{0}
              ),
              mov_rr(int64_t{1}, int64_t{2}),
              shl_ri(int64_t{1}, int64_t{3}),
              add_rr(int64_t{1}, int64_t{6})
            ),
            int64_t{0},
            nullptr
          )
        ),
        mov_rr(int64_t{1}, int64_t{4}),
        add_ri(int64_t{1}, int64_t{104})
      ),
      int64_t{1},
      int64_t{0}
    ),
    mov_rr(int64_t{1}, int64_t{6}),
    add_ri(int64_t{1}, int64_t{8})
  );
  const auto v1b = xa_asm(
    xa_r5v_ld4c16(
      xa_asm(
        v1,
        movdqu_mx(int64_t{4}, int64_t{168}, int64_t{0}),
        movdqu_mx(int64_t{4}, int64_t{184}, int64_t{1}),
        movdqu_mx(int64_t{4}, int64_t{200}, int64_t{2}),
        movdqu_mx(int64_t{4}, int64_t{216}, int64_t{3}),
        movdqu_mx(int64_t{4}, int64_t{232}, int64_t{4}),
        movdqu_mx(int64_t{4}, int64_t{248}, int64_t{5}),
        movdqu_mx(int64_t{4}, int64_t{264}, int64_t{6}),
        movdqu_mx(int64_t{4}, int64_t{280}, int64_t{7})
      )
    ),
    movdqu_mx(int64_t{4}, int64_t{296}, int64_t{4}),
    movdqu_mx(int64_t{4}, int64_t{312}, int64_t{5}),
    movdqu_mx(int64_t{4}, int64_t{328}, int64_t{6}),
    movdqu_mx(int64_t{4}, int64_t{344}, int64_t{7}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{168}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{184}),
    movdqu_xm(int64_t{2}, int64_t{4}, int64_t{200}),
    movdqu_xm(int64_t{3}, int64_t{4}, int64_t{216}),
    movdqu_xm(int64_t{4}, int64_t{4}, int64_t{232}),
    movdqu_xm(int64_t{5}, int64_t{4}, int64_t{248}),
    movdqu_xm(int64_t{6}, int64_t{4}, int64_t{264}),
    movdqu_xm(int64_t{7}, int64_t{4}, int64_t{280}),
    label(int64_t{861})
  );
  const auto v2 = xa_asm(
    xa_r5x_lpf_core(v1b, int64_t{150}, int64_t{100}, nullptr),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
    label(int64_t{150}),
    movdqu_mx(int64_t{4}, int64_t{168}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{184}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{200}, int64_t{2}),
    movdqu_mx(int64_t{4}, int64_t{216}, int64_t{3}),
    movdqa_xx(int64_t{0}, int64_t{4}),
    movdqa_xx(int64_t{1}, int64_t{5}),
    movdqa_xx(int64_t{2}, int64_t{6}),
    movdqa_xx(int64_t{3}, int64_t{7}),
    movdqu_xm(int64_t{4}, int64_t{4}, int64_t{296}),
    movdqu_xm(int64_t{5}, int64_t{4}, int64_t{312}),
    movdqu_xm(int64_t{6}, int64_t{4}, int64_t{328}),
    movdqu_xm(int64_t{7}, int64_t{4}, int64_t{344})
  );
  const auto v4 = xa_asm(
    xa_r5v_ld4c16(
      xa_asm(
        xa_r5x_lpf_core(v2, int64_t{250}, int64_t{200}, nullptr),
        mov_ri(int64_t{0}, int64_t{1}),
        mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
        label(int64_t{250}),
        movdqu_mx(int64_t{4}, int64_t{232}, int64_t{0}),
        movdqu_mx(int64_t{4}, int64_t{248}, int64_t{1}),
        movdqu_mx(int64_t{4}, int64_t{264}, int64_t{2}),
        movdqu_mx(int64_t{4}, int64_t{280}, int64_t{3}),
        movdqu_mx(int64_t{4}, int64_t{296}, int64_t{4}),
        movdqu_mx(int64_t{4}, int64_t{312}, int64_t{5}),
        movdqu_mx(int64_t{4}, int64_t{328}, int64_t{6}),
        movdqu_mx(int64_t{4}, int64_t{344}, int64_t{7}),
        mov_rr(int64_t{1}, int64_t{6}),
        add_ri(int64_t{1}, int64_t{12})
      )
    ),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{296}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{312}),
    movdqu_xm(int64_t{2}, int64_t{4}, int64_t{328}),
    movdqu_xm(int64_t{3}, int64_t{4}, int64_t{344})
  );
  const auto v4b = xa_asm(
    xa_r5x_lpf_core(v4, int64_t{350}, int64_t{300}, nullptr),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
    label(int64_t{350}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{88}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{359}),
    mov_rr(int64_t{1}, int64_t{4}),
    add_ri(int64_t{1}, int64_t{296})
  );
  const auto v4c = xa_r5x_lpf_q8(
    xa_asm(
      xa_r5x_tr8x8_u8(
        xa_r5x_lpf_q8(
          xa_asm(
            xa_r5x_lpf_q8(
              xa_asm(
                xa_r5x_tr8x8_u8(xa_r5x_lpf_q8(v4b, int64_t{2}, int64_t{0})),
                mov_rr(int64_t{1}, int64_t{4}),
                add_ri(int64_t{1}, int64_t{104})
              ),
              int64_t{0},
              int64_t{0}
            ),
            mov_rr(int64_t{1}, int64_t{4}),
            add_ri(int64_t{1}, int64_t{296})
          ),
          int64_t{3},
          int64_t{0}
        )
      ),
      mov_rr(int64_t{1}, int64_t{4}),
      add_ri(int64_t{1}, int64_t{296})
    ),
    int64_t{0},
    int64_t{0}
  );
  const auto v4d = xa_asm(
    v4c,
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{168}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{184}),
    movdqu_xm(int64_t{2}, int64_t{4}, int64_t{200}),
    movdqu_xm(int64_t{3}, int64_t{4}, int64_t{216}),
    movdqu_xm(int64_t{4}, int64_t{4}, int64_t{232}),
    movdqu_xm(int64_t{5}, int64_t{4}, int64_t{248}),
    movdqu_xm(int64_t{6}, int64_t{4}, int64_t{264}),
    movdqu_xm(int64_t{7}, int64_t{4}, int64_t{280}),
    mov_rr(int64_t{1}, int64_t{4}),
    add_ri(int64_t{1}, int64_t{168})
  );
  const auto v4e = xa_r5v_pair_st16(
    xa_asm(
      xa_r5x_tr8x8_u8(xa_r5x_lpf_q8(v4d, int64_t{2}, int64_t{0})),
      mov_rr(int64_t{1}, int64_t{4}),
      add_ri(int64_t{1}, int64_t{104}),
      mov_rr(int64_t{7}, int64_t{6})
    ),
    int64_t{0}
  );
  const auto v5 = xa_asm(
    xa_r5v_pair_st16(
      xa_asm(
        xa_r5x_tr8x8_u8(
          xa_r5x_lpf_q8(
            xa_asm(v4e, mov_rr(int64_t{1}, int64_t{4}), add_ri(int64_t{1}, int64_t{168})),
            int64_t{3},
            int64_t{0}
          )
        ),
        mov_rr(int64_t{1}, int64_t{4}),
        add_ri(int64_t{1}, int64_t{296})
      ),
      int64_t{0}
    ),
    label(int64_t{359}),
    add_ri(int64_t{4}, int64_t{376}),
    ret()
  );
  return v5;
}

/// Emit fused 4-edge Horizontal Y LPF `Lr5v_lpf_h16i` (optional H-MB when r7=mb_blh!=0 + +4/+8/+12 inner; 0 row0..3 reload!).
// local
[[nodiscard]] AlVal xa_r5v_lpf_h16_onto(auto acc) {
  const auto hstore = [=](auto a, auto lskip, auto lhev) -> AlVal {
    return xa_asm(
      a,
      mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
      cmp_ri(int64_t{0}, int64_t{0}),
      jcc("e", lhev),
      movdqu_mx(int64_t{7}, int64_t{0}, int64_t{2}),
      add_rr(int64_t{7}, int64_t{2}),
      movdqu_mx(int64_t{7}, int64_t{0}, int64_t{3}),
      add_rr(int64_t{7}, int64_t{2}),
      movdqu_mx(int64_t{7}, int64_t{0}, int64_t{4}),
      add_rr(int64_t{7}, int64_t{2}),
      movdqu_mx(int64_t{7}, int64_t{0}, int64_t{5}),
      jmp(lskip),
      label(lhev),
      add_rr(int64_t{7}, int64_t{2}),
      movdqu_mx(int64_t{7}, int64_t{0}, int64_t{3}),
      add_rr(int64_t{7}, int64_t{2}),
      movdqu_mx(int64_t{7}, int64_t{0}, int64_t{4}),
      label(lskip)
    );
  };
  const auto h00 = xa_asm(
    acc,
    label("Lr5v_lpf_h16i"),
    sub_ri(int64_t{4}, int64_t{104}),
    mov_ri(int64_t{0}, int64_t{16}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{1}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", int64_t{760}),
    mov_ri(int64_t{10}, int64_t{1}),
    mov_rr(int64_t{8}, int64_t{7}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{7}),
    and_ri(int64_t{11}, int64_t{255}),
    mov_rr(int64_t{1}, int64_t{6}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{0}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{1}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{2}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{3}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{4}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{5}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{6}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{7}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2})
  );
  const auto h01 = xa_asm(
    xa_r5x_lpf_core(h00, int64_t{750}, int64_t{700}, nullptr),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
    mov_rr(int64_t{7}, int64_t{6}),
    sub_rr(int64_t{7}, int64_t{2}),
    sub_rr(int64_t{7}, int64_t{2}),
    sub_rr(int64_t{7}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{749}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{1}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{3}),
    jmp(int64_t{750}),
    label(int64_t{749}),
    add_rr(int64_t{7}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{3}),
    label(int64_t{750}),
    movdqa_xx(int64_t{0}, int64_t{4}),
    movdqa_xx(int64_t{1}, int64_t{5}),
    movdqa_xx(int64_t{2}, int64_t{6}),
    movdqa_xx(int64_t{3}, int64_t{7}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{88}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rr(int64_t{8}, int64_t{7}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{7}),
    and_ri(int64_t{11}, int64_t{255}),
    movdqu_xm(int64_t{4}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{5}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{6}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{7}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    jmp(int64_t{761}),
    label(int64_t{760}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rr(int64_t{8}, int64_t{1}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{1}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{1}),
    and_ri(int64_t{11}, int64_t{255}),
    mov_rr(int64_t{1}, int64_t{6}),
    movdqu_xm(int64_t{0}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{1}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{2}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{3}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{4}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{5}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{6}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{7}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    label(int64_t{761})
  );
  const auto h1 = xa_asm(
    xa_r5x_lpf_core(h01, int64_t{452}, int64_t{400}, nullptr),
    mov_rr(int64_t{7}, int64_t{6}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{96}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{453}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{1}),
    add_rr(int64_t{7}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{454}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{3}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{4}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{5}),
    jmp(int64_t{450}),
    label(int64_t{454}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{3}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{4}),
    jmp(int64_t{450}),
    label(int64_t{453}),
    add_rr(int64_t{7}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{451}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{3}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{4}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{5}),
    jmp(int64_t{450}),
    label(int64_t{451}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{3}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{4}),
    jmp(int64_t{450}),
    label(int64_t{452}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{96}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{450}),
    mov_rr(int64_t{7}, int64_t{6}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{0}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{1}),
    add_rr(int64_t{7}, int64_t{2}),
    movdqu_mx(int64_t{7}, int64_t{0}, int64_t{2}),
    label(int64_t{450})
  );
  const auto h2 = xa_asm(
    h1,
    movdqa_xx(int64_t{0}, int64_t{4}),
    movdqa_xx(int64_t{1}, int64_t{5}),
    movdqa_xx(int64_t{2}, int64_t{6}),
    movdqa_xx(int64_t{3}, int64_t{7}),
    movdqu_xm(int64_t{4}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{5}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{6}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{7}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2})
  );
  const auto h3 = hstore(xa_asm(
    xa_r5x_lpf_core(h2, int64_t{550}, int64_t{500}, nullptr),
    mov_rr(int64_t{7}, int64_t{2}),
    shl_ri(int64_t{7}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{6})
  ), int64_t{550}, int64_t{551});
  const auto h4 = xa_asm(
    h3,
    movdqa_xx(int64_t{0}, int64_t{4}),
    movdqa_xx(int64_t{1}, int64_t{5}),
    movdqa_xx(int64_t{2}, int64_t{6}),
    movdqa_xx(int64_t{3}, int64_t{7}),
    movdqu_xm(int64_t{4}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{5}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{6}, int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{2}),
    movdqu_xm(int64_t{7}, int64_t{1}, int64_t{0})
  );
  const auto h5 = hstore(xa_asm(
    xa_r5x_lpf_core(h4, int64_t{650}, int64_t{600}, nullptr),
    mov_rr(int64_t{7}, int64_t{2}),
    shl_ri(int64_t{7}, int64_t{3}),
    add_rr(int64_t{7}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{2}),
    add_rr(int64_t{7}, int64_t{6})
  ), int64_t{650}, int64_t{651});
  return xa_asm(h5, add_ri(int64_t{4}, int64_t{104}), ret());
}

/// Store list of xmm row regs `rs` via movq (`hi-p=nil`, U) or movhpd (`hi-p=t`, V) to [rcx], advancing rcx += rdx.
// local
[[nodiscard]] AlVal xa_r5v_uv_st(auto acc, auto hi_p, auto rs) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_r5v_uv_st(
      xa_asm(
        al_if(al_truthy(hi_p), [&]() { return xa_r5x_movhpd_mx(acc, al_head(rs)); }, [&]() { return xa_r5x_movq_mx(acc, int64_t{1}, int64_t{0}, al_head(rs)); }),
        add_rr(int64_t{1}, int64_t{2})
      ),
      hi_p,
      al_tail(rs)
    );
  }
}

/// Emit fused ZERO-STLF paired U+V Chroma LPF: `Lr5v_lpf_v8uv` (V-MB + V+4) and `Lr5v_lpf_h8uv` (H-MB + H+4).
// local
[[nodiscard]] AlVal xa_r5v_lpf_uv8_onto(auto acc) {
  const auto st_h4 = [=](auto a, auto hi_p, auto ldn, auto lnm, auto lnh, auto lnh2) -> AlVal {
    return xa_asm(
      xa_r5v_uv_st(
        xa_asm(
          xa_r5v_uv_st(
            xa_asm(
              xa_r5v_uv_st(
                xa_asm(
                  xa_r5v_uv_st(
                    xa_asm(
                      xa_r5v_uv_st(
                        xa_asm(
                          a,
                          mov_rm(int64_t{0}, int64_t{4}, int64_t{96}),
                          cmp_ri(int64_t{0}, int64_t{0}),
                          jcc("e", lnm)
                        ),
                        hi_p,
                        sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3})
                      ),
                      mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
                      cmp_ri(int64_t{0}, int64_t{0}),
                      jcc("e", lnh)
                    ),
                    hi_p,
                    sexp(int64_t{4}, int64_t{5})
                  ),
                  jmp(ldn),
                  label(lnh)
                ),
                hi_p,
                sexp(int64_t{4})
              ),
              jmp(ldn),
              label(lnm),
              add_rr(int64_t{1}, int64_t{2}),
              add_rr(int64_t{1}, int64_t{2}),
              mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
              cmp_ri(int64_t{0}, int64_t{0}),
              jcc("e", lnh2)
            ),
            hi_p,
            sexp(int64_t{2}, int64_t{3}, int64_t{4}, int64_t{5})
          ),
          jmp(ldn),
          label(lnh2),
          add_rr(int64_t{1}, int64_t{2})
        ),
        hi_p,
        sexp(int64_t{3}, int64_t{4})
      ),
      label(ldn)
    );
  };
  const auto v0 = xa_asm(
    acc,
    label("Lr5v_lpf_v8uv"),
    sub_ri(int64_t{4}, int64_t{248}),
    mov_ri(int64_t{0}, int64_t{17}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{1}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{10}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", int64_t{960}),
    mov_ri(int64_t{10}, int64_t{1}),
    mov_rr(int64_t{8}, int64_t{7}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{7}),
    and_ri(int64_t{11}, int64_t{255}),
    mov_rr(int64_t{1}, int64_t{6}),
    sub_ri(int64_t{1}, int64_t{4})
  );
  const auto v1 = xa_r5x_lpf_q8(
    xa_asm(
      xa_r5x_tr8x8_u8(
        xa_r5x_lpf_ld8(
          xa_asm(
            xa_r5x_lpf_q8(
              xa_asm(
                xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(v0, int64_t{0}, nullptr)),
                mov_rr(int64_t{1}, int64_t{4}),
                add_ri(int64_t{1}, int64_t{104})
              ),
              int64_t{0},
              int64_t{0}
            ),
            mov_rr(int64_t{1}, int64_t{2}),
            shl_ri(int64_t{1}, int64_t{4}),
            mov_rr(int64_t{0}, int64_t{2}),
            shl_ri(int64_t{0}, int64_t{3}),
            add_rr(int64_t{1}, int64_t{0}),
            add_rr(int64_t{1}, int64_t{6}),
            sub_ri(int64_t{1}, int64_t{4})
          ),
          int64_t{0},
          nullptr
        )
      ),
      mov_rr(int64_t{1}, int64_t{4}),
      add_ri(int64_t{1}, int64_t{104})
    ),
    int64_t{1},
    int64_t{0}
  );
  const auto v2 = xa_r5v_st4r(
    xa_r5v_st4r(
      xa_asm(
        xa_r5v_st4r(
          xa_r5v_st4r(
            xa_asm(
              xa_r5x_sse2(
                xa_r5x_sse2(
                  xa_r5x_sse2(
                    xa_r5x_sse2(
                      xa_asm(
                        xa_r5x_sse2(
                          xa_r5x_sse2(
                            xa_r5x_sse2(
                              xa_r5x_sse2(
                                xa_asm(
                                  xa_r5x_lpf_core(v1, int64_t{950}, int64_t{900}, nullptr),
                                  mov_ri(int64_t{0}, int64_t{1}),
                                  mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
                                  movdqa_xx(int64_t{8}, int64_t{0}),
                                  movdqa_xx(int64_t{9}, int64_t{0}),
                                  movdqa_xx(int64_t{10}, int64_t{2}),
                                  movdqa_xx(int64_t{11}, int64_t{2})
                                ),
                                int64_t{96},
                                int64_t{8},
                                int64_t{1}
                              ),
                              int64_t{104},
                              int64_t{9},
                              int64_t{1}
                            ),
                            int64_t{96},
                            int64_t{10},
                            int64_t{3}
                          ),
                          int64_t{104},
                          int64_t{11},
                          int64_t{3}
                        ),
                        movdqa_xx(int64_t{0}, int64_t{8}),
                        movdqa_xx(int64_t{1}, int64_t{8}),
                        movdqa_xx(int64_t{2}, int64_t{9}),
                        movdqa_xx(int64_t{3}, int64_t{9})
                      ),
                      int64_t{97},
                      int64_t{0},
                      int64_t{10}
                    ),
                    int64_t{105},
                    int64_t{1},
                    int64_t{10}
                  ),
                  int64_t{97},
                  int64_t{2},
                  int64_t{11}
                ),
                int64_t{105},
                int64_t{3},
                int64_t{11}
              ),
              mov_rr(int64_t{1}, int64_t{6}),
              sub_ri(int64_t{1}, int64_t{4})
            ),
            int64_t{0}
          ),
          int64_t{1}
        ),
        mov_rr(int64_t{0}, int64_t{2}),
        shl_ri(int64_t{0}, int64_t{4}),
        add_rr(int64_t{1}, int64_t{0})
      ),
      int64_t{2}
    ),
    int64_t{3}
  );
  const auto v3 = xa_asm(
    xa_r5x_sse2(
      xa_r5x_sse2(
        xa_r5x_sse2(
          xa_r5x_sse2(
            xa_asm(
              xa_r5x_sse2(
                xa_r5x_sse2(
                  xa_r5x_sse2(
                    xa_r5x_sse2(
                      xa_asm(
                        xa_r5v_ld4r(
                          xa_r5v_ld4r(
                            xa_asm(
                              xa_r5v_ld4r(
                                xa_r5v_ld4r(
                                  xa_asm(
                                    v2,
                                    label(int64_t{950}),
                                    movdqu_mx(int64_t{4}, int64_t{168}, int64_t{4}),
                                    movdqu_mx(int64_t{4}, int64_t{184}, int64_t{5}),
                                    movdqu_mx(int64_t{4}, int64_t{200}, int64_t{6}),
                                    movdqu_mx(int64_t{4}, int64_t{216}, int64_t{7}),
                                    mov_rr(int64_t{1}, int64_t{6}),
                                    add_ri(int64_t{1}, int64_t{4})
                                  ),
                                  int64_t{4},
                                  int64_t{5},
                                  int64_t{6},
                                  int64_t{7}
                                ),
                                int64_t{5},
                                int64_t{6},
                                int64_t{7},
                                int64_t{8}
                              ),
                              mov_rr(int64_t{0}, int64_t{2}),
                              shl_ri(int64_t{0}, int64_t{4}),
                              add_rr(int64_t{1}, int64_t{0})
                            ),
                            int64_t{6},
                            int64_t{7},
                            int64_t{8},
                            int64_t{9}
                          ),
                          int64_t{7},
                          int64_t{8},
                          int64_t{9},
                          int64_t{10}
                        ),
                        movdqa_xx(int64_t{0}, int64_t{4}),
                        movdqa_xx(int64_t{1}, int64_t{4}),
                        movdqa_xx(int64_t{2}, int64_t{6}),
                        movdqa_xx(int64_t{3}, int64_t{6})
                      ),
                      int64_t{98},
                      int64_t{0},
                      int64_t{5}
                    ),
                    int64_t{106},
                    int64_t{1},
                    int64_t{5}
                  ),
                  int64_t{98},
                  int64_t{2},
                  int64_t{7}
                ),
                int64_t{106},
                int64_t{3},
                int64_t{7}
              ),
              movdqa_xx(int64_t{4}, int64_t{0}),
              movdqa_xx(int64_t{5}, int64_t{0}),
              movdqa_xx(int64_t{6}, int64_t{1}),
              movdqa_xx(int64_t{7}, int64_t{1})
            ),
            int64_t{108},
            int64_t{4},
            int64_t{2}
          ),
          int64_t{109},
          int64_t{5},
          int64_t{2}
        ),
        int64_t{108},
        int64_t{6},
        int64_t{3}
      ),
      int64_t{109},
      int64_t{7},
      int64_t{3}
    ),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{168}),
    movdqu_xm(int64_t{1}, int64_t{4}, int64_t{184}),
    movdqu_xm(int64_t{2}, int64_t{4}, int64_t{200}),
    movdqu_xm(int64_t{3}, int64_t{4}, int64_t{216}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{96}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rr(int64_t{8}, int64_t{7}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{7}),
    and_ri(int64_t{11}, int64_t{255}),
    jmp(int64_t{961}),
    label(int64_t{960}),
    mov_rr(int64_t{8}, int64_t{1}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{1}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{1}),
    and_ri(int64_t{11}, int64_t{255}),
    mov_rr(int64_t{1}, int64_t{6})
  );
  const auto v4 = xa_asm(
    xa_r5x_lpf_q8(
      xa_asm(
        xa_r5x_tr8x8_u8(
          xa_r5x_lpf_ld8(
            xa_asm(
              xa_r5x_lpf_q8(
                xa_asm(
                  xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(v3, int64_t{0}, nullptr)),
                  mov_rr(int64_t{1}, int64_t{4}),
                  add_ri(int64_t{1}, int64_t{104})
                ),
                int64_t{0},
                int64_t{0}
              ),
              mov_rr(int64_t{1}, int64_t{2}),
              shl_ri(int64_t{1}, int64_t{4}),
              mov_rr(int64_t{0}, int64_t{2}),
              shl_ri(int64_t{0}, int64_t{3}),
              add_rr(int64_t{1}, int64_t{0}),
              add_rr(int64_t{1}, int64_t{6})
            ),
            int64_t{0},
            nullptr
          )
        ),
        mov_rr(int64_t{1}, int64_t{4}),
        add_ri(int64_t{1}, int64_t{104})
      ),
      int64_t{1},
      int64_t{0}
    ),
    label(int64_t{961})
  );
  const auto v5 = xa_asm(
    xa_r5x_lpf_vstore_mb(
      xa_asm(
        xa_r5x_tr8x8_u8(
          xa_r5x_lpf_q8(
            xa_asm(
              xa_r5x_lpf_vstore_mb(
                xa_asm(
                  xa_r5x_tr8x8_u8(
                    xa_r5x_lpf_q8(
                      xa_asm(
                        xa_r5x_lpf_core(v4, int64_t{1050}, int64_t{1000}, nullptr),
                        mov_ri(int64_t{0}, int64_t{1}),
                        mov_mr(int64_t{4}, int64_t{88}, int64_t{0}),
                        label(int64_t{1050}),
                        mov_rm(int64_t{0}, int64_t{4}, int64_t{88}),
                        cmp_ri(int64_t{0}, int64_t{0}),
                        jcc("e", int64_t{1059}),
                        mov_rr(int64_t{1}, int64_t{4}),
                        add_ri(int64_t{1}, int64_t{104})
                      ),
                      int64_t{2},
                      int64_t{0}
                    )
                  ),
                  mov_rr(int64_t{1}, int64_t{6})
                ),
                int64_t{0}
              ),
              mov_rr(int64_t{1}, int64_t{4}),
              add_ri(int64_t{1}, int64_t{104})
            ),
            int64_t{3},
            int64_t{0}
          )
        ),
        mov_rr(int64_t{1}, int64_t{2}),
        shl_ri(int64_t{1}, int64_t{4}),
        mov_rr(int64_t{0}, int64_t{2}),
        shl_ri(int64_t{0}, int64_t{3}),
        add_rr(int64_t{1}, int64_t{0}),
        add_rr(int64_t{1}, int64_t{6})
      ),
      int64_t{0}
    ),
    label(int64_t{1059}),
    add_ri(int64_t{4}, int64_t{248}),
    ret()
  );
  const auto h0 = xa_asm(
    v5,
    label("Lr5v_lpf_h8uv"),
    sub_ri(int64_t{4}, int64_t{104}),
    mov_ri(int64_t{0}, int64_t{17}),
    mov_mr(int64_t{4}, int64_t{64}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{88}, int64_t{1}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", int64_t{1160}),
    mov_ri(int64_t{10}, int64_t{1}),
    mov_rr(int64_t{8}, int64_t{7}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{7}),
    and_ri(int64_t{11}, int64_t{255}),
    mov_rr(int64_t{1}, int64_t{6}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2}),
    sub_rr(int64_t{1}, int64_t{2})
  );
  const auto h1 = xa_r5x_lpf_ld8(
    xa_asm(
      xa_r5x_lpf_ld8(h0, int64_t{0}, nullptr),
      mov_rr(int64_t{1}, int64_t{2}),
      shl_ri(int64_t{1}, int64_t{4}),
      mov_rr(int64_t{0}, int64_t{2}),
      shl_ri(int64_t{0}, int64_t{2}),
      add_rr(int64_t{1}, int64_t{0}),
      add_rr(int64_t{1}, int64_t{6})
    ),
    int64_t{0},
    true
  );
  const auto h2 = xa_asm(
    xa_r5v_uv_st(
      xa_asm(
        xa_r5v_uv_st(
          xa_asm(
            xa_r5v_uv_st(
              xa_asm(
                xa_r5v_uv_st(
                  xa_asm(
                    xa_r5x_lpf_core(h1, int64_t{1150}, int64_t{1100}, nullptr),
                    mov_ri(int64_t{0}, int64_t{1}),
                    mov_mr(int64_t{4}, int64_t{96}, int64_t{0}),
                    mov_rr(int64_t{1}, int64_t{6}),
                    sub_rr(int64_t{1}, int64_t{2}),
                    sub_rr(int64_t{1}, int64_t{2}),
                    sub_rr(int64_t{1}, int64_t{2}),
                    mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
                    cmp_ri(int64_t{0}, int64_t{0}),
                    jcc("e", int64_t{1148})
                  ),
                  nullptr,
                  sexp(int64_t{1}, int64_t{2}, int64_t{3})
                ),
                jmp(int64_t{1149}),
                label(int64_t{1148}),
                add_rr(int64_t{1}, int64_t{2}),
                add_rr(int64_t{1}, int64_t{2})
              ),
              nullptr,
              sexp(int64_t{3})
            ),
            label(int64_t{1149}),
            mov_rr(int64_t{1}, int64_t{2}),
            shl_ri(int64_t{1}, int64_t{4}),
            mov_rr(int64_t{0}, int64_t{2}),
            shl_ri(int64_t{0}, int64_t{2}),
            add_rr(int64_t{1}, int64_t{0}),
            add_rr(int64_t{1}, int64_t{2}),
            add_rr(int64_t{1}, int64_t{6}),
            mov_rm(int64_t{0}, int64_t{4}, int64_t{80}),
            cmp_ri(int64_t{0}, int64_t{0}),
            jcc("e", int64_t{1147})
          ),
          true,
          sexp(int64_t{1}, int64_t{2}, int64_t{3})
        ),
        jmp(int64_t{1150}),
        label(int64_t{1147}),
        add_rr(int64_t{1}, int64_t{2}),
        add_rr(int64_t{1}, int64_t{2})
      ),
      true,
      sexp(int64_t{3})
    ),
    label(int64_t{1150}),
    movdqa_xx(int64_t{0}, int64_t{4}),
    movdqa_xx(int64_t{1}, int64_t{5}),
    movdqa_xx(int64_t{2}, int64_t{6}),
    movdqa_xx(int64_t{3}, int64_t{7}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{88}),
    xor_rr(int64_t{10}, int64_t{10}),
    mov_rr(int64_t{8}, int64_t{7}),
    shr_ri(int64_t{8}, int64_t{16}),
    and_ri(int64_t{8}, int64_t{255}),
    shl_ri(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, int64_t{1}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{8}),
    and_ri(int64_t{9}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{7}),
    and_ri(int64_t{11}, int64_t{255}),
    mov_rr(int64_t{1}, int64_t{2}),
    shl_ri(int64_t{1}, int64_t{2}),
    add_rr(int64_t{1}, int64_t{6})
  );
  const auto h3 = xa_asm(
    xa_r5x_lpf_ld8(
      xa_asm(
        xa_r5x_lpf_ld8(
          xa_asm(
            xa_r5x_lpf_ld8(
              xa_asm(
                xa_r5x_lpf_ld8(h2, int64_t{4}, nullptr),
                mov_rr(int64_t{1}, int64_t{2}),
                shl_ri(int64_t{1}, int64_t{4}),
                mov_rr(int64_t{0}, int64_t{2}),
                shl_ri(int64_t{0}, int64_t{3}),
                add_rr(int64_t{1}, int64_t{0}),
                mov_rr(int64_t{0}, int64_t{2}),
                shl_ri(int64_t{0}, int64_t{2}),
                add_rr(int64_t{1}, int64_t{0}),
                add_rr(int64_t{1}, int64_t{6})
              ),
              int64_t{4},
              true
            ),
            jmp(int64_t{1161}),
            label(int64_t{1160}),
            xor_rr(int64_t{10}, int64_t{10}),
            mov_rr(int64_t{8}, int64_t{1}),
            shr_ri(int64_t{8}, int64_t{16}),
            and_ri(int64_t{8}, int64_t{255}),
            shl_ri(int64_t{8}, int64_t{1}),
            add_ri(int64_t{8}, int64_t{1}),
            mov_rr(int64_t{9}, int64_t{1}),
            shr_ri(int64_t{9}, int64_t{8}),
            and_ri(int64_t{9}, int64_t{255}),
            mov_rr(int64_t{11}, int64_t{1}),
            and_ri(int64_t{11}, int64_t{255}),
            mov_rr(int64_t{1}, int64_t{6})
          ),
          int64_t{0},
          nullptr
        ),
        mov_rr(int64_t{1}, int64_t{2}),
        shl_ri(int64_t{1}, int64_t{4}),
        mov_rr(int64_t{0}, int64_t{2}),
        shl_ri(int64_t{0}, int64_t{3}),
        add_rr(int64_t{1}, int64_t{0}),
        add_rr(int64_t{1}, int64_t{6})
      ),
      int64_t{0},
      true
    ),
    label(int64_t{1161})
  );
  const auto h4a = st_h4(xa_asm(
    xa_r5x_lpf_core(h3, int64_t{1252}, int64_t{1200}, nullptr),
    mov_rr(int64_t{1}, int64_t{6})
  ), nullptr, int64_t{1255}, int64_t{1253}, int64_t{1254}, int64_t{1251});
  const auto h4b = st_h4(xa_asm(
    h4a,
    mov_rr(int64_t{1}, int64_t{2}),
    shl_ri(int64_t{1}, int64_t{4}),
    mov_rr(int64_t{0}, int64_t{2}),
    shl_ri(int64_t{0}, int64_t{3}),
    add_rr(int64_t{1}, int64_t{0}),
    add_rr(int64_t{1}, int64_t{6})
  ), true, int64_t{1259}, int64_t{1256}, int64_t{1257}, int64_t{1258});
  const auto h4 = xa_asm(
    xa_r5v_uv_st(
      xa_asm(
        xa_r5v_uv_st(
          xa_asm(
            h4b,
            jmp(int64_t{1250}),
            label(int64_t{1252}),
            mov_rm(int64_t{0}, int64_t{4}, int64_t{96}),
            cmp_ri(int64_t{0}, int64_t{0}),
            jcc("e", int64_t{1250}),
            mov_rr(int64_t{1}, int64_t{6})
          ),
          nullptr,
          sexp(int64_t{0}, int64_t{1}, int64_t{2})
        ),
        mov_rr(int64_t{1}, int64_t{2}),
        shl_ri(int64_t{1}, int64_t{4}),
        mov_rr(int64_t{0}, int64_t{2}),
        shl_ri(int64_t{0}, int64_t{3}),
        add_rr(int64_t{1}, int64_t{0}),
        add_rr(int64_t{1}, int64_t{6})
      ),
      true,
      sexp(int64_t{0}, int64_t{1}, int64_t{2})
    ),
    label(int64_t{1250}),
    add_ri(int64_t{4}, int64_t{104}),
    ret()
  );
  return h4;
}

/// Emit `Lr5v_lpf_plane` (bit16=1, bit17=1, bit18=0, bit19=1 in rt_r5_vp8_lpf_hw):
/// Whole-plane normal VP8 loop filter in ONE x86-64 leaf call (3 calls vs 130,560 AIR calls/frame!).
[[nodiscard]] AlVal xa_r5x_vp8_lpf_plane_onto(auto acc) {
  return xa_asm(
    xa_r5v_lpf_uv8_onto(xa_r5v_lpf_h16_onto(xa_r5v_lpf_16i_onto(acc))),
    label("Lr5v_lpf_plane"),
    push(int64_t{5}),
    push(int64_t{3}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{40}),
    mov_rr(int64_t{12}, int64_t{6}),
    mov_rr(int64_t{13}, int64_t{2}),
    mov_rr(int64_t{14}, int64_t{1}),
    mov_ri(int64_t{15}, int64_t{8}),
    mov_rr(int64_t{0}, int64_t{11}),
    and_ri(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vlp_sz"),
    mov_ri(int64_t{15}, int64_t{16}),
    label("Lr5vlp_sz"),
    mov_rr(int64_t{0}, int64_t{11}),
    shr_ri(int64_t{0}, int64_t{1}),
    and_ri(int64_t{0}, int64_t{2047}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{0}),
    mov_rr(int64_t{0}, int64_t{11}),
    shr_ri(int64_t{0}, int64_t{12}),
    and_ri(int64_t{0}, int64_t{2047}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{0}),
    mov_rr(int64_t{1}, int64_t{11}),
    shr_ri(int64_t{1}, int64_t{24}),
    and_ri(int64_t{1}, int64_t{1}),
    shr_ri(int64_t{11}, int64_t{23}),
    and_ri(int64_t{11}, int64_t{1}),
    mov_rr(int64_t{0}, int64_t{15}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", "Lr5vlp_cn"),
    mov_ri(int64_t{0}, int64_t{17}),
    label("Lr5vlp_cn"),
    shl_ri(int64_t{0}, int64_t{12}),
    shl_ri(int64_t{11}, int64_t{24}),
    or_rr(int64_t{0}, int64_t{11}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{0}),
    xor_rr(int64_t{3}, int64_t{3}),
    label("Lr5vlp_ylp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{8}),
    cmp_rr(int64_t{3}, int64_t{0}),
    jcc("ae", "Lr5vlp_done"),
    xor_rr(int64_t{5}, int64_t{5}),
    label("Lr5vlp_xlp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{0}),
    cmp_rr(int64_t{5}, int64_t{0}),
    jcc("ae", "Lr5vlp_ynx"),
    movzx_rm8(int64_t{0}, int64_t{14}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vlp_xnx"),
    movzx_rm8(int64_t{1}, int64_t{14}, int64_t{1}),
    movzx_rm8(int64_t{2}, int64_t{14}, int64_t{2}),
    movzx_rm8(int64_t{6}, int64_t{14}, int64_t{3}),
    shl_ri(int64_t{0}, int64_t{1}),
    add_rr(int64_t{0}, int64_t{1}),
    mov_rr(int64_t{7}, int64_t{1}),
    shl_ri(int64_t{7}, int64_t{8}),
    or_rr(int64_t{7}, int64_t{2}),
    mov_rr(int64_t{8}, int64_t{0}),
    shl_ri(int64_t{8}, int64_t{16}),
    or_rr(int64_t{8}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{8}),
    add_ri(int64_t{0}, int64_t{4}),
    shl_ri(int64_t{0}, int64_t{16}),
    or_rr(int64_t{0}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    and_ri(int64_t{0}, int64_t{-256}),
    or_rr(int64_t{0}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    and_ri(int64_t{0}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vlp_vc"),
    cmp_ri(int64_t{15}, int64_t{16}),
    jcc("e", "Lr5vlp_vy"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    shr_ri(int64_t{0}, int64_t{12}),
    and_ri(int64_t{0}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{17}),
    jcc("ne", "Lr5vlp_vc"),
    xor_rr(int64_t{7}, int64_t{7}),
    cmp_ri(int64_t{5}, int64_t{0}),
    jcc("e", "Lr5vlp_vug"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{16}),
    label("Lr5vlp_vug"),
    mov_rr(int64_t{6}, int64_t{12}),
    mov_rr(int64_t{2}, int64_t{13}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{24}),
    call("Lr5v_lpf_v8uv"),
    jmp("Lr5vlp_hm"),
    label("Lr5vlp_vy"),
    xor_rr(int64_t{7}, int64_t{7}),
    cmp_ri(int64_t{5}, int64_t{0}),
    jcc("e", "Lr5vlp_vfg"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{16}),
    label("Lr5vlp_vfg"),
    mov_rr(int64_t{6}, int64_t{12}),
    mov_rr(int64_t{2}, int64_t{13}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{24}),
    call("Lr5v_lpf_v16i"),
    jmp("Lr5vlp_hm"),
    label("Lr5vlp_vc"),
    cmp_ri(int64_t{5}, int64_t{0}),
    jcc("e", "Lr5vlp_vi"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{32}),
    shr_ri(int64_t{7}, int64_t{8}),
    and_ri(int64_t{7}, int64_t{65535}),
    or_ri(int64_t{7}, int64_t{1}),
    mov_rr(int64_t{6}, int64_t{12}),
    mov_rr(int64_t{2}, int64_t{13}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{16}),
    call("Lr5v_lpf_go"),
    label("Lr5vlp_vi"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    and_ri(int64_t{0}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vlp_hm"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{32}),
    shr_ri(int64_t{7}, int64_t{8}),
    and_ri(int64_t{7}, int64_t{65535}),
    or_ri(int64_t{7}, int64_t{3}),
    mov_rr(int64_t{6}, int64_t{12}),
    add_ri(int64_t{6}, int64_t{4}),
    mov_rr(int64_t{2}, int64_t{13}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{24}),
    call("Lr5v_lpf_go"),
    label("Lr5vlp_hm"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    and_ri(int64_t{0}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vlp_hmc"),
    cmp_ri(int64_t{15}, int64_t{16}),
    jcc("e", "Lr5vlp_hy"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    shr_ri(int64_t{0}, int64_t{12}),
    and_ri(int64_t{0}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{17}),
    jcc("ne", "Lr5vlp_hmc"),
    xor_rr(int64_t{7}, int64_t{7}),
    cmp_ri(int64_t{3}, int64_t{0}),
    jcc("ne", "Lr5vlp_huf"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    shr_ri(int64_t{0}, int64_t{24}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vlp_hug"),
    label("Lr5vlp_huf"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{16}),
    label("Lr5vlp_hug"),
    mov_rr(int64_t{6}, int64_t{12}),
    mov_rr(int64_t{2}, int64_t{13}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{24}),
    call("Lr5v_lpf_h8uv"),
    jmp("Lr5vlp_xnx"),
    label("Lr5vlp_hy"),
    xor_rr(int64_t{7}, int64_t{7}),
    cmp_ri(int64_t{3}, int64_t{0}),
    jcc("ne", "Lr5vlp_hmf"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    shr_ri(int64_t{0}, int64_t{24}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vlp_hmfg"),
    label("Lr5vlp_hmf"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{16}),
    label("Lr5vlp_hmfg"),
    mov_rr(int64_t{6}, int64_t{12}),
    mov_rr(int64_t{2}, int64_t{13}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{24}),
    call("Lr5v_lpf_h16i"),
    jmp("Lr5vlp_xnx"),
    label("Lr5vlp_hmc"),
    cmp_ri(int64_t{3}, int64_t{0}),
    jcc("ne", "Lr5vlp_hmg"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    shr_ri(int64_t{0}, int64_t{24}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", "Lr5vlp_hi"),
    label("Lr5vlp_hmg"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{32}),
    shr_ri(int64_t{7}, int64_t{8}),
    and_ri(int64_t{7}, int64_t{65535}),
    mov_rr(int64_t{6}, int64_t{12}),
    mov_rr(int64_t{2}, int64_t{13}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{16}),
    call("Lr5v_lpf_go"),
    label("Lr5vlp_hi"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    and_ri(int64_t{0}, int64_t{255}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", "Lr5vlp_xnx"),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{32}),
    shr_ri(int64_t{7}, int64_t{8}),
    and_ri(int64_t{7}, int64_t{65535}),
    or_ri(int64_t{7}, int64_t{2}),
    mov_rr(int64_t{6}, int64_t{13}),
    shl_ri(int64_t{6}, int64_t{2}),
    add_rr(int64_t{6}, int64_t{12}),
    mov_rr(int64_t{2}, int64_t{13}),
    mov_rm(int64_t{1}, int64_t{4}, int64_t{24}),
    call("Lr5v_lpf_go"),
    label("Lr5vlp_xnx"),
    add_rr(int64_t{12}, int64_t{15}),
    add_ri(int64_t{14}, int64_t{4}),
    add_ri(int64_t{5}, int64_t{1}),
    jmp("Lr5vlp_xlp"),
    label("Lr5vlp_ynx"),
    mov_rr(int64_t{0}, int64_t{15}),
    sub_ri(int64_t{0}, int64_t{1}),
    imul_rr(int64_t{0}, int64_t{13}),
    add_rr(int64_t{12}, int64_t{0}),
    add_ri(int64_t{3}, int64_t{1}),
    jmp("Lr5vlp_ylp"),
    label("Lr5vlp_done"),
    add_ri(int64_t{4}, int64_t{40}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{3}),
    pop(int64_t{5}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

