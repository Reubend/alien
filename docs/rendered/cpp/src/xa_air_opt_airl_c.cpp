// [Alien pure view (cpp) | 194 fns, 0 structs | 0 effectful]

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
struct AlSym {
  std::string name;
  bool operator==(const AlSym&) const = default;
};
template <> struct std::hash<AlSym> {
  std::size_t operator()(const AlSym& s) const noexcept { return std::hash<std::string>{}(s.name); }
};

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
  operator AlSym() const { return AlSym{sv}; }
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

using AlMap = std::unordered_map<AlVal, AlVal>;

inline AlSym al_sym(std::string s) { return AlSym{std::move(s)}; }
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
template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }
template <typename A, typename F> inline AlVal al_or(const A& a, F&& b) { return al_truthy(a) ? AlVal(a) : AlVal(b()); }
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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {
    return static_cast<double>(a) / static_cast<double>(b);
  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("division by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);
    const int64_t q = x / y, r = x % y;
    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
}
template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) - AlVal(b); }
}
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
}
template <typename A, typename B> inline bool al_eq(const A& a, const B& b) {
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
  else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);
  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) return static_cast<double>(a) == static_cast<double>(b);
  else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) return std::string_view(a) == std::string_view(b);
  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;
  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);
  else { (void)a; (void)b; return false; }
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
template <typename T> inline bool al_is_pair(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.head; x.tail; } || requires { x.first; x.second; }) { (void)x; return true; }
  else if constexpr (requires { x.empty(); } && !std::is_same_v<D, std::string>) return !x.empty();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_pair(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }
  else if constexpr (requires { x.is_str(); }) return x.is_str();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }
  else if constexpr (requires { x.is_int(); }) return x.is_int();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }
  else if constexpr (requires { x.is_f64(); }) return x.is_f64();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
  else { (void)x; return false; }
}
template <typename T> inline int64_t al_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) return static_cast<int64_t>(x);
  else if constexpr (std::is_floating_point_v<D>) return static_cast<int64_t>(x);
  else if constexpr (std::is_same_v<D, std::string>) return x.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x));
  else if constexpr (std::is_same_v<D, AlVal>) return x.is_str() ? (x.sv.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x.sv))) : static_cast<int64_t>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_int(*x) : 0;
  else { (void)x; return 0; }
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
template <typename C, typename I> inline auto al_at(const C& c, const I& idx) {
  using D = std::decay_t<C>;
  const int64_t raw = al_int(idx);
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, std::string_view>) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t k = raw < 0 ? raw + n : raw;
    if (k < 0 || k >= n) throw std::out_of_range("al_at");
    return static_cast<int64_t>(static_cast<unsigned char>(c[static_cast<std::size_t>(k)]));
  } else if constexpr (requires { c.size(); c[std::size_t{0}]; typename D::value_type; }) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t k = raw < 0 ? raw + n : raw;
    if (k < 0 || k >= n) throw std::out_of_range("al_at");
    return c[static_cast<std::size_t>(k)];
  } else { (void)c; (void)raw; return AlVal{}; }
}
template <std::size_t I, typename C> inline auto al_at_c(const C& c) {
  using D = std::decay_t<C>;
  if constexpr (requires { std::tuple_size<D>::value; }) {
    if constexpr (I < std::tuple_size_v<D>) return std::get<I>(c);
    else return AlVal{};
  } else { return al_at(c, static_cast<int64_t>(I)); }
}
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename C> inline int64_t al_len(const C& c) {
  using D = std::decay_t<C>;
  if constexpr (requires { c.size(); }) return static_cast<int64_t>(c.size());
  else if constexpr (requires { c.is_str(); requires std::is_same_v<std::decay_t<decltype(c.sv)>, std::string>; }) {
    if (c.is_str()) return static_cast<int64_t>(c.sv.size());
    if (const auto* vp = c.template try_as<std::vector<D>>()) return static_cast<int64_t>(vp->size());
    if (const auto* mp = c.template try_as<std::unordered_map<D, D>>()) return static_cast<int64_t>(mp->size());
    return 0;
  }
  else if constexpr (requires { c.has_value(); *c; }) return c.has_value() ? al_len(*c) : int64_t{0};
  else if constexpr (requires { std::tuple_size<D>::value; }) { (void)c; return static_cast<int64_t>(std::tuple_size_v<D>); }
  else if constexpr (std::is_array_v<std::remove_reference_t<C>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<C>>>, char>) return static_cast<int64_t>(std::string_view(c).size());
  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return c ? static_cast<int64_t>(std::string_view(c).size()) : 0;
  else { (void)c; return 0; }
}
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
}
template <typename M, typename K> inline auto al_get(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : typename DM::mapped_type{};
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_get(*mp, k);
    return AlVal{};
  } else { (void)m; (void)k; return AlVal{}; }
}
template <typename M, typename K, typename V> inline auto al_put(const M& m, const K& k, const V& v) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r[static_cast<typename DM::key_type>(k)] = static_cast<typename DM::mapped_type>(v); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_put(*mp, k, v);
    return AlMap{{AlVal(k), AlVal(v)}};
  } else if constexpr (requires { m.size(); m[std::size_t{0}]; typename DM::value_type; } && !std::is_same_v<DM, std::string>) {
    DM r = m; const int64_t idx = al_int(k);
    if (idx >= 0 && idx < static_cast<int64_t>(r.size())) r[static_cast<std::size_t>(idx)] = static_cast<typename DM::value_type>(v);
    return r;
  } else { (void)m; (void)k; (void)v; return AlMap{}; }
}
template <typename M, typename K> inline bool al_has(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {
    return m.find(static_cast<typename DM::key_type>(k)) != m.end();
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);
    return false;
  } else { (void)m; (void)k; return false; }
}
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_opt_l_sl_fix_guard(auto blk, auto blks, auto blkidx);
[[nodiscard]] AlVal xa_air_opt_l_sl_sub_ops(auto ops, auto sm, auto acc);
[[nodiscard]] AlVal xa_air_opt_l_sl_apply_sm(auto blocks, auto b, auto nb, auto sm, auto acc);
[[nodiscard]] AlVal xa_air_opt_l_sl_apply_insts(auto insts, auto i, auto n, auto sm, auto acc);
[[nodiscard]] AlVal xa_air_opt_l_sl_blks(auto blks, auto b, auto nb, auto cands, auto self_nm, auto caller_vt, auto caller_fm, auto max_sz, auto caller_ret, auto pfx0, auto sm, auto cnt, auto acc, auto chg);
[[nodiscard]] AlVal xa_air_opt_l_sl_ren_ops(auto ops, auto pfx, auto acc);
[[nodiscard]] AlVal xa_air_opt_l_sl_callee_bps(auto callee);
[[nodiscard]] AlVal xa_air_opt_l_sl_tl_scan(auto caller_fn, auto blks, auto b, auto nb, auto lcands, auto self_nm, auto caller_vt, auto caller_fm, auto upred, auto cret, auto pfx0, auto next_id, auto cnt, auto bacc, auto app_acc, auto cfns, auto has_mut);
[[nodiscard]] AlVal xa_air_opt_l_ic_op_ok_p(auto op);
[[nodiscard]] AlVal xa_air_opt_l_ic_arm_ok_p(auto insts, auto i, auto n);
[[nodiscard]] AlVal xa_air_opt_l_ic_ops_use_p(auto ops, auto nm);
[[nodiscard]] AlVal xa_air_opt_l_ic_vec_uses_p(auto insts, auto i, auto n, auto nm);
[[nodiscard]] AlVal xa_air_opt_l_ic_push_vec(auto v, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_air_opt_l_ic_ret1(auto blk);
[[nodiscard]] AlVal xa_air_opt_l_ic_incnts(auto blocks, auto b, auto nb, auto blkidx, auto ic);
[[nodiscard]] AlVal xa_air_opt_l_ifconv_fn(auto fn);
[[nodiscard]] AlVal xa_air_opt_l_af_u60_p(auto v);
[[nodiscard]] AlVal xa_air_opt_l_af_s60_p(auto v);
[[nodiscard]] AlVal xa_air_opt_l_af_var_imm(auto args);
[[nodiscard]] AlVal xa_air_opt_l_af_fdef_list(auto xs, auto m);
[[nodiscard]] AlVal xa_air_opt_l_af_btbr_dir(auto blk, auto b, auto cn1, auto jtrue1, auto tref, auto nref, auto blks, auto blkidx, auto ic, auto ublk, auto fdef, auto valtbl, auto dead, auto k, auto used);
[[nodiscard]] AlVal xa_air_opt_l_af_find_cmp_idx(auto insts, auto i, auto lim, auto cn);
[[nodiscard]] AlVal xa_air_opt_l_af_tail_pure_no_use_p(auto insts, auto i, auto n, auto cn);
[[nodiscard]] AlVal xa_air_opt_l_alg_fold_fn(auto fn);

/// Mask limit 2^58 (strictly inside 61-bit positive fixnums so all mask ops stay fixnum-exact).
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_lim() {
  return int64_t{288230376151711744LL};
}

/// Trailing-zero bitmask `(2^k - 1)` for non-negative `i64` constant `c` (`0 < c < 2^58`); 0 for odd, `2^58 - 1` for 0.
/// True when `v` is an unboxed Alien fixnum integer (never an f64 or bignum, safe for `fx*` ops).
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_fx_p(auto v) {
  return al_and(
    al_is_int(v),
    [&]() -> AlVal {
      return al_and((!al_is_f64(v)), [&]() -> AlVal { return xa_air_l_fixnum_fits(v); });
    }
  );
}

/// Bitmask of guaranteed trailing zeros of constant `c` within `[0, 2^58)`, or `0` otherwise.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_tzm(auto c) {
  if (!al_truthy(xa_air_opt_l_dm_fx_p(c))) {
    return int64_t{0};
  } else if (c == int64_t{0}) {
    return al_fx_sub(xa_air_opt_l_dm_lim(), int64_t{1});
  } else if ((c < int64_t{0}) || (c >= xa_air_opt_l_dm_lim())) {
    return int64_t{0};
  } else {
    return al_fx_sub((c & al_fx_sub(int64_t{0}, c)), int64_t{1});
  }
}

/// Fill all bits below MSB of positive mask `m < 2^58` -> `(2^(msb(m)+1) - 1)`, or `'all` if outside range.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_fill_low(auto m) {
  if (al_eq(m, al_sym("all"))) {
    return al_sym("all");
  } else if (m == int64_t{0}) {
    return int64_t{0};
  } else if ((m < int64_t{0}) || (m >= xa_air_opt_l_dm_lim())) {
    return al_sym("all");
  } else {
    const auto x1 = (m | al_shr(m, int64_t{1}));
    const auto x2 = (x1 | al_shr(x1, int64_t{2}));
    const auto x3 = (x2 | al_shr(x2, int64_t{4}));
    const auto x4 = (x3 | al_shr(x3, int64_t{8}));
    const auto x5 = (x4 | al_shr(x4, int64_t{16}));
    return (x5 | al_shr(x5, int64_t{32}));
  }
}

/// Trailing-zero mask of operand `opnd` from `lzm`, or 0.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_op_lz(auto opnd, auto lzm) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    return xa_air_opt_l_dm_tzm(xa_air_v_op_arg1(opnd));
  } else if (al_eq(tg, al_sym("var"))) {
    const auto z = al_get(lzm, xa_air_v_op_arg1(opnd));
    if (al_is_int(z)) {
      return z;
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// True when fact list `fl` contains any `(range ...)` fact (so narrow demand must not drop high-bit masks).
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_has_range_p(auto fl) {
  if (al_is_null(fl)) {
    return nullptr;
  } else if (al_is_pair(al_head(fl)) && al_equal(al_head(al_head(fl)), "range")) {
    return true;
  } else {
    return xa_air_opt_l_dm_has_range_p(al_tail(fl));
  }
}

/// Forward pass over instructions `i..n-1` recording guaranteed trailing-zero masks in `lzm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_lz_insts(auto insts, auto i, auto n, auto valtbl, auto lzm) {
  if (i >= n) {
    return lzm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_inst_args(ins);
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return al_head(dsts); }, [&]() { return nullptr; });
    const auto dnm = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_v_dst_name(d0); });
    const auto dty = al_if(al_is_null(d0), [&]() { return ""; }, [&]() { return al_str(xa_air_v_dst_type(d0)); });
    const auto z = [&]() -> AlVal {
      if (al_is_null(dnm)) {
        return int64_t{0};
      } else if (al_equal(op, "l.fix.word") && al_equal(dty, "val") && al_is_pair(args)) {
        return (xa_air_opt_l_dm_op_lz(al_head(args), lzm) | int64_t{7});
      } else if (al_equal(op, "l.select") &&
        (al_equal(dty, "i64") || al_equal(dty, "val")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_pair(al_tail(al_tail(args)))) {
        return (xa_air_opt_l_dm_op_lz(al_nth(int64_t{1}, args), lzm) & xa_air_opt_l_dm_op_lz(al_nth(int64_t{2}, args), lzm));
      } else if (!(al_equal(dty, "i64"))) {
        return int64_t{0};
      } else if (al_equal(op, "l.val.bits") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        const auto z0 = xa_air_opt_l_dm_op_lz(al_head(args), lzm);
        const auto fxp = xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(args)), valtbl), "fix");
        if (al_truthy(fxp)) {
          return (z0 | int64_t{7});
        } else {
          return z0;
        }
      } else if ((al_equal(op, "l.add") ||
          al_equal(op, "l.sub") ||
          al_equal(op, "l.or") ||
          al_equal(op, "l.xor")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        return (xa_air_opt_l_dm_op_lz(al_nth(int64_t{0}, args), lzm) & xa_air_opt_l_dm_op_lz(al_nth(int64_t{1}, args), lzm));
      } else if (al_equal(op, "l.mul") && al_is_pair(args) && al_is_pair(al_tail(args))) {
        return (xa_air_opt_l_dm_op_lz(al_nth(int64_t{0}, args), lzm) | xa_air_opt_l_dm_op_lz(al_nth(int64_t{1}, args), lzm));
      } else if (al_equal(op, "l.and") && al_is_pair(args) && al_is_pair(al_tail(args))) {
        return (xa_air_opt_l_dm_op_lz(al_nth(int64_t{0}, args), lzm) | xa_air_opt_l_dm_op_lz(al_nth(int64_t{1}, args), lzm));
      } else if (al_equal(op, "l.shl") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
        const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
        if (al_truthy(xa_air_opt_l_dm_fx_p(k)) && (k >= int64_t{0}) && (k < int64_t{57})) {
          const auto lim1 = al_fx_sub(xa_air_opt_l_dm_lim(), int64_t{1});
          const auto z0 = xa_air_opt_l_dm_op_lz(al_nth(int64_t{0}, args), lzm);
          const auto low = al_fx_sub(al_shl(int64_t{1}, k), int64_t{1});
          const auto hi = al_shl((z0 & al_shr(lim1, k)), k);
          return (low | hi);
        } else {
          return int64_t{0};
        }
      } else {
        return int64_t{0};
      }
    }();
    return xa_air_opt_l_dm_lz_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      al_if((z > int64_t{0}), [&]() { return al_put(lzm, dnm, z); }, [&]() { return lzm; })
    );
  }
}

/// If block `blk` ends in a fixnum entry-guard (`l.and x 7 == 0` branching to `next` vs `trap`), record `x -> 7` in `lzm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_lz_guard(auto blk, auto blocks, auto blkidx, auto lzm) {
  const auto g = xa_air_opt_l_sl_fix_guard(blk, blocks, blkidx);
  if (al_is_null(g)) {
    return lzm;
  } else {
    const auto d0 = al_head(xa_air_inst_dsts(al_nth(int64_t{2}, g)));
    return al_put(lzm, xa_air_v_dst_name(d0), int64_t{7});
  }
}

/// Compute forward trailing-zero map across all blocks `b..nb-1`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_lz_blks(auto blocks, auto b, auto nb, auto blkidx, auto valtbl, auto lzm) {
  if (b >= nb) {
    return lzm;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    [[maybe_unused]] const auto _x_th_1 = lzm;
    [[maybe_unused]] const auto _x_th_2 = xa_air_opt_l_dm_lz_insts(insts, int64_t{0}, al_len(insts), valtbl, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_opt_l_dm_lz_guard(blk, blocks, blkidx, _x_th_2);
    return xa_air_opt_l_dm_lz_blks(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, valtbl, _x_th_3);
  }
}

/// Merge demand `d` into demand map `dm` for SSA var `nm` (`'all` dominates); returns `(dm . changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_add(auto dm, auto nm, auto d, auto chg) {
  const auto cur = al_get(dm, nm);
  if (al_eq(cur, al_sym("all"))) {
    return al_cons(dm, chg);
  } else if (al_eq(d, al_sym("all"))) {
    return al_cons(al_put(dm, nm, al_sym("all")), true);
  } else if (d == int64_t{0}) {
    return al_cons(dm, chg);
  } else if (al_is_null(cur)) {
    return al_cons(al_put(dm, nm, d), true);
  } else {
    const auto nv = (cur | d);
    if (nv == cur) {
      return al_cons(dm, chg);
    } else {
      return al_cons(al_put(dm, nm, nv), true);
    }
  }
}

/// Merge demand `d` onto a flat list of `'var` operands `vs` (used inside `'blk-ref` args).
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_mark_vars(auto vs, auto d, auto dm, auto chg) {
  if (al_is_null(vs)) {
    return al_cons(dm, chg);
  } else {
    const auto o = al_head(vs);
    if (al_eq(xa_air_v_op_tag(o), al_sym("var"))) {
      const auto r = xa_air_opt_l_dm_add(dm, xa_air_v_op_arg1(o), d, chg);
      return xa_air_opt_l_dm_mark_vars(al_tail(vs), d, al_head(r), al_tail(r));
    } else {
      return xa_air_opt_l_dm_mark_vars(al_tail(vs), d, dm, chg);
    }
  }
}

/// Merge demand `d` onto all `'var` operands in `ops`; returns `(dm . changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_mark_ops(auto ops, auto d, auto dm, auto chg) {
  if (al_is_null(ops)) {
    return al_cons(dm, chg);
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var"))) {
      const auto r = xa_air_opt_l_dm_add(dm, xa_air_v_op_arg1(o), d, chg);
      return xa_air_opt_l_dm_mark_ops(al_tail(ops), d, al_head(r), al_tail(r));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      const auto r = xa_air_opt_l_dm_mark_vars(al_nth(int64_t{2}, o), d, dm, chg);
      return xa_air_opt_l_dm_mark_ops(al_tail(ops), d, al_head(r), al_tail(r));
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, o)) &&
      al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref"))) {
      const auto r = xa_air_opt_l_dm_mark_vars(al_nth(int64_t{2}, al_nth(int64_t{2}, o)), d, dm, chg);
      return xa_air_opt_l_dm_mark_ops(al_tail(ops), d, al_head(r), al_tail(r));
    } else {
      return xa_air_opt_l_dm_mark_ops(al_tail(ops), d, dm, chg);
    }
  }
}

/// Propagate backward bit demand across one instruction `ins`; returns `(dm . changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_back_inst(auto ins, auto valtbl, auto dm, auto chg) {
  const auto dsts = xa_air_inst_dsts(ins);
  const auto op0 = xa_air_inst_op(ins);
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  const auto args = xa_air_inst_args(ins);
  const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return al_head(dsts); }, [&]() { return nullptr; });
  const auto dnm = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_v_dst_name(d0); });
  const auto dty = al_if(al_is_null(d0), [&]() { return ""; }, [&]() { return al_str(xa_air_v_dst_type(d0)); });
  const auto od0 = [&]() -> AlVal {
    if (al_is_null(dnm)) {
      return al_sym("all");
    } else {
      const auto v = al_get(dm, dnm);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }
  }();
  const auto od = al_if((al_is_str(dnm) && al_truthy(xa_air_opt_l_dm_has_range_p(xa_air_v_val_facts(dnm, valtbl)))), [&]() { return al_sym("all"); }, [&]() { return od0; });
  if (al_is_null(dnm)) {
    return xa_air_opt_l_dm_mark_ops(args, al_sym("all"), dm, chg);
  } else if (al_equal(op, "l.fix.word") && al_equal(dty, "val") && al_is_pair(args)) {
    const auto nd = al_if(al_is_int(od), [&]() { return (od | int64_t{7}); }, [&]() { return al_sym("all"); });
    return xa_air_opt_l_dm_mark_ops(al_list(al_nth(int64_t{0}, args)), nd, dm, chg);
  } else if (al_equal(op, "l.val.bits") && al_equal(dty, "i64") && al_is_pair(args)) {
    return xa_air_opt_l_dm_mark_ops(al_list(al_nth(int64_t{0}, args)), od, dm, chg);
  } else if (al_equal(op, "l.select") &&
    (al_equal(dty, "i64") || al_equal(dty, "val")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args)))) {
    const auto r1 = xa_air_opt_l_dm_mark_ops(al_list(al_nth(int64_t{0}, args)), al_sym("all"), dm, chg);
    return xa_air_opt_l_dm_mark_ops(al_tail(args), od, al_head(r1), al_tail(r1));
  } else if (!(al_equal(dty, "i64"))) {
    return xa_air_opt_l_dm_mark_ops(args, al_sym("all"), dm, chg);
  } else if (al_equal(op, "l.and") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
    const auto c = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    if (al_truthy(xa_air_opt_l_dm_fx_p(c)) && (c >= int64_t{0}) && (c < xa_air_opt_l_dm_lim())) {
      const auto nd = al_if(al_eq(od, al_sym("all")), [&]() { return c; }, [&]() { return (od & c); });
      return xa_air_opt_l_dm_mark_ops(al_list(al_nth(int64_t{0}, args)), nd, dm, chg);
    } else {
      return xa_air_opt_l_dm_mark_ops(args, al_sym("all"), dm, chg);
    }
  } else if ((al_equal(op, "l.or") || al_equal(op, "l.xor")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args))) {
    return xa_air_opt_l_dm_mark_ops(args, od, dm, chg);
  } else if ((al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.neg")) &&
    al_is_pair(args)) {
    return xa_air_opt_l_dm_mark_ops(args, xa_air_opt_l_dm_fill_low(od), dm, chg);
  } else if (al_equal(op, "l.shl") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    if (al_truthy(xa_air_opt_l_dm_fx_p(k)) &&
      (k >= int64_t{0}) &&
      (k < int64_t{58}) &&
      al_is_int(od)) {
      return xa_air_opt_l_dm_mark_ops(al_list(al_nth(int64_t{0}, args)), al_shr(od, k), dm, chg);
    } else {
      return xa_air_opt_l_dm_mark_ops(args, al_sym("all"), dm, chg);
    }
  } else {
    return xa_air_opt_l_dm_mark_ops(args, al_sym("all"), dm, chg);
  }
}

/// Backward pass over instructions `i` down to `0`; returns `(dm . changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_back_insts(auto insts, auto i, auto valtbl, auto dm, auto chg) {
  if (i < int64_t{0}) {
    return al_cons(dm, chg);
  } else {
    const auto r = xa_air_opt_l_dm_back_inst(al_vec_ref(insts, i), valtbl, dm, chg);
    return xa_air_opt_l_dm_back_insts(
      insts,
      al_fx_sub(i, int64_t{1}),
      valtbl,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Backward pass over blocks `b` down to `0`; returns `(dm . changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_back_blks(auto blocks, auto b, auto valtbl, auto dm, auto chg) {
  if (b < int64_t{0}) {
    return al_cons(dm, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto r1 = al_if(al_is_null(tm), [&]() { return al_cons(dm, chg); }, [&]() { return xa_air_opt_l_dm_mark_ops(xa_air_term_args(tm), al_sym("all"), dm, chg); });
    const auto insts = xa_air_blk_insts(blk);
    const auto r2 = xa_air_opt_l_dm_back_insts(
      insts,
      al_fx_sub(al_len(insts), int64_t{1}),
      valtbl,
      al_head(r1),
      al_tail(r1)
    );
    return xa_air_opt_l_dm_back_blks(
      blocks,
      al_fx_sub(b, int64_t{1}),
      valtbl,
      al_head(r2),
      al_tail(r2)
    );
  }
}

/// Run backward demand propagation to fixpoint (up to `left` sweeps); returns converged map or nil if unconverged.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_back_fix(auto blocks, auto nb, auto valtbl, auto dm, auto left) {
  if (left <= int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_air_opt_l_dm_back_blks(blocks, al_fx_sub(nb, int64_t{1}), valtbl, dm, nullptr);
    if (al_is_null(al_tail(r))) {
      return al_head(r);
    } else {
      return xa_air_opt_l_dm_back_fix(blocks, nb, valtbl, al_head(r), al_fx_sub(left, int64_t{1}));
    }
  }
}

/// Find the FIRST redundant `(= (v i64) (l.and x (i M)))` in `insts[i..n-1]`; returns `(cons vnm x-op)` or nil.
/// Committing one mask removal per sweep and recomputing `lzm`/`dm` prevents simultaneous removals from invalidating each other.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_find_one_insts(auto insts, auto i, auto n, auto lzm, auto dm) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "l.and") &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
      const auto vnm = xa_air_v_dst_name(al_head(dsts));
      const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
      const auto d = al_get(dm, vnm);
      if (al_truthy(xa_air_opt_l_dm_fx_p(m)) &&
        (m > int64_t{0}) &&
        (m < xa_air_opt_l_dm_lim()) &&
        al_is_int(d) &&
        (d > int64_t{0}) &&
        (d < xa_air_opt_l_dm_lim())) {
        const auto cleared = al_fx_sub(d, (d & m));
        const auto lzx = xa_air_opt_l_dm_op_lz(al_nth(int64_t{0}, args), lzm);
        if ((cleared & lzx) == cleared) {
          return al_cons(vnm, al_nth(int64_t{0}, args));
        } else {
          return xa_air_opt_l_dm_find_one_insts(insts, al_fx_add(i, int64_t{1}), n, lzm, dm);
        }
      } else {
        return xa_air_opt_l_dm_find_one_insts(insts, al_fx_add(i, int64_t{1}), n, lzm, dm);
      }
    } else {
      return xa_air_opt_l_dm_find_one_insts(insts, al_fx_add(i, int64_t{1}), n, lzm, dm);
    }
  }
}

/// Find the FIRST redundant mask across blocks `b..nb-1`; returns `(cons vnm x-op)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_find_one_blks(auto blocks, auto b, auto nb, auto lzm, auto dm) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto hit = xa_air_opt_l_dm_find_one_insts(insts, int64_t{0}, al_len(insts), lzm, dm);
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xa_air_opt_l_dm_find_one_blks(blocks, al_fx_add(b, int64_t{1}), nb, lzm, dm);
    }
  }
}

/// Drop the single dead `(= (vnm ...) ...)` definition across blocks `b..nb-1` immediately after substituting `vnm -> x`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_drop_def_insts(auto insts, auto i, auto n, auto vnm, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto match_p = (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_equal(xa_air_v_dst_name(al_head(dsts)), vnm));
    return xa_air_opt_l_dm_drop_def_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vnm,
      al_if(al_truthy(match_p), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_dm_drop_def_blks(auto blocks, auto b, auto nb, auto vnm, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ni = xa_air_opt_l_dm_drop_def_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      vnm,
      nullptr
    );
    return xa_air_opt_l_dm_drop_def_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vnm,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ni,
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Iterate single-mask removals up to `rem` sweeps, recomputing `lzm` and `dm` fresh after every removal.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_elim_iter(auto blocks, auto nb, auto blkidx, auto vt, auto rem, auto chg) {
  if (rem <= int64_t{0}) {
    return al_cons(blocks, chg);
  } else {
    const auto lzm = xa_air_opt_l_dm_lz_blks(blocks, int64_t{0}, nb, blkidx, vt, AlMap{});
    const auto dm1 = xa_air_opt_l_dm_back_fix(blocks, nb, vt, AlMap{}, int64_t{8});
    const auto hit = al_if(al_is_null(dm1), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_dm_find_one_blks(blocks, int64_t{0}, nb, lzm, dm1); });
    if (al_is_null(hit)) {
      return al_cons(blocks, chg);
    } else {
      const auto rep = al_put(AlMap{}, al_head(hit), al_tail(hit));
      const auto b1 = xa_air_opt_l_sl_apply_sm(blocks, int64_t{0}, nb, rep, nullptr);
      const auto b2 = xa_air_opt_l_dm_drop_def_blks(b1, int64_t{0}, nb, al_head(hit), nullptr);
      return xa_air_opt_l_dm_elim_iter(b2, nb, blkidx, vt, al_fx_sub(rem, int64_t{1}), true);
    }
  }
}

/// Stamp `(attr tag0 t)` onto any `(l.fix.word x)` lacking `tag0` whose input `x` has proven `lz >= 7` in `lzm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_tag0_insts(auto insts, auto i, auto n, auto lzm, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_inst_args(ins);
    const auto at = xa_air_inst_attrs(ins);
    const auto add_t0 = (al_equal(op, "l.fix.word") &&
      al_is_pair(args) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "tag0")))) &&
      ((xa_air_opt_l_dm_op_lz(al_head(args), lzm) & int64_t{7}) == int64_t{7}));
    const auto nins = [&]() -> AlVal {
      if (al_truthy(add_t0)) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op0,
          args,
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          al_cons(al_list("tag0", true), at)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_opt_l_dm_tag0_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      lzm,
      al_cons(nins, acc),
      al_or(chg, [&]() -> AlVal { return add_t0; })
    );
  }
}

/// Apply `xa-air-opt-l-dm-tag0-insts` across blocks `b..nb-1`; returns `(blocks1 . changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dm_tag0_blks(auto blocks, auto b, auto nb, auto lzm, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_opt_l_dm_tag0_insts(insts, int64_t{0}, al_len(insts), lzm, nullptr, nullptr);
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(al_tail(r))) {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_opt_l_dm_tag0_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      lzm,
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// Public AIR-L pass: eliminate `i64` `l.and x (i M)` masks one-at-a-time with fresh demand/known-zero recomputation,
/// then compute fresh `lzm` on the rewritten IR before re-stamping proven `(attr tag0 t)` on `l.fix.word`.
[[nodiscard]] AlVal xa_air_opt_l_demanded_mask_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if (nb <= int64_t{0}) {
    return fn;
  } else {
    const auto vt = xa_air_fn_valtbl(fn);
    const auto bi = xa_air_fn_blkidx(fn);
    const auto er = xa_air_opt_l_dm_elim_iter(blocks, nb, bi, vt, int64_t{64}, nullptr);
    const auto b1 = al_head(er);
    const auto lzm_final = xa_air_opt_l_dm_lz_blks(b1, int64_t{0}, nb, bi, vt, AlMap{});
    const auto t0r = xa_air_opt_l_dm_tag0_blks(b1, int64_t{0}, nb, lzm_final, nullptr, nullptr);
    if (al_is_null(al_tail(er)) && al_is_null(al_tail(t0r))) {
      return fn;
    } else {
      return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, al_head(t0r), bi));
    }
  }
}

/// Check if block `blk` is a pure 3-inst fixnum type-guard (`l.val.bits p; l.and 7; l.eq 0; br c next trap`).
/// Returns `(list pnm next-id bits-inst m1-nm c2-nm)` or nil.
[[nodiscard]] AlVal xa_air_opt_l_sl_fix_guard(auto blk, auto blks, auto blkidx) {
  const auto insts = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  if ((!(al_len(insts) == int64_t{3})) ||
    al_is_null(tm) ||
    al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(insts);
    const auto i1 = al_at_c<1>(insts);
    const auto i2 = al_at_c<2>(insts);
    const auto targs = xa_air_term_args(tm);
    if (al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits") &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.and") &&
      al_equal(al_str(xa_air_inst_op(i2)), "l.eq") &&
      (xa_list_len(targs) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, targs))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref")) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, targs))) &&
      al_is_pair(xa_air_inst_args(i0)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(i0))), al_sym("var"))) {
      const auto b0 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(i0)));
      const auto a1 = xa_air_inst_args(i1);
      const auto m1 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(i1)));
      const auto a2 = xa_air_inst_args(i2);
      const auto c2 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(i2)));
      const auto tid = al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, targs)));
      const auto fid = al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, targs)));
      if (al_is_pair(a1) &&
        al_is_pair(al_tail(a1)) &&
        al_equal(al_nth(int64_t{0}, a1), al_list(al_sym("var"), b0)) &&
        al_equal(al_nth(int64_t{1}, a1), al_list(al_sym("imm-i"), int64_t{7})) &&
        al_is_pair(a2) &&
        al_is_pair(al_tail(a2)) &&
        al_equal(al_nth(int64_t{0}, a2), al_list(al_sym("var"), m1)) &&
        al_equal(al_nth(int64_t{1}, a2), al_list(al_sym("imm-i"), int64_t{0})) &&
        al_equal(al_nth(int64_t{0}, targs), al_list(al_sym("var"), c2)) &&
        al_is_int(tid) &&
        al_is_int(fid) &&
        al_truthy([&]() -> AlVal {
          const auto fb = al_vec_ref(blks, fid);
          const auto ft = xa_air_blk_term(fb);
          return ((al_len(xa_air_blk_insts(fb)) == int64_t{0}) &&
            (!al_is_null(ft)) &&
            al_equal(al_str(xa_air_term_op(ft)), "trap"));
        }())) {
        return al_list(xa_air_v_op_arg1(al_head(xa_air_inst_args(i0))), tid, i0, m1, c2);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// True when none of the dropped peeled-guard temporary SSA names in `drops` are referenced by `insts` or `rv`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_drops_unused_p(auto drops, auto insts, auto rv) {
  if (al_is_null(drops)) {
    return true;
  } else if (al_truthy(xa_air_opt_l_ic_ops_use_p(al_list(rv), al_head(drops))) ||
    al_truthy(xa_air_opt_l_ic_vec_uses_p(insts, int64_t{0}, al_len(insts), al_head(drops)))) {
    return nullptr;
  } else {
    return xa_air_opt_l_sl_drops_unused_p(al_tail(drops), insts, rv);
  }
}

/// Walk linear fixnum entry-guard blocks from `bid` to a single pure straight-line body block.
/// Returns `(list body-blk guarded-pnames-set hoisted-bits-insts-fwd)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_peel_guards(auto bid, auto blks, auto blkidx, auto left, auto gp_m, auto bits_acc, auto drops) {
  if (left <= int64_t{0}) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, bid);
    const auto rv = xa_air_opt_l_ic_ret1(blk);
    if (!al_is_null(rv)) {
      const auto insts = xa_air_blk_insts(blk);
      if ((al_len(insts) <= int64_t{280}) &&
        al_eq(xa_air_v_op_tag(rv), al_sym("var")) &&
        (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")))) &&
        al_truthy(xa_air_opt_l_ic_arm_ok_p(insts, int64_t{0}, al_len(insts))) &&
        al_truthy(xa_air_opt_l_sl_drops_unused_p(drops, insts, rv))) {
        return al_list(blk, gp_m, al_reverse(bits_acc));
      } else {
        return nullptr;
      }
    } else {
      const auto g = xa_air_opt_l_sl_fix_guard(blk, blks, blkidx);
      if (al_is_null(g)) {
        return nullptr;
      } else {
        return xa_air_opt_l_sl_peel_guards(
          al_nth(int64_t{1}, g),
          blks,
          blkidx,
          al_fx_sub(left, int64_t{1}),
          al_put(gp_m, al_nth(int64_t{0}, g), true),
          al_cons(al_nth(int64_t{2}, g), bits_acc),
          al_cons(al_nth(int64_t{3}, g), al_cons(al_nth(int64_t{4}, g), drops))
        );
      }
    }
  }
}

/// True when fact list `fs` contains only `"fix"` and/or `("range" lo hi)` facts (never var-referencing facts like `len-of`).
/// Allow `"fix"`, `(range lo hi)`, `(len-is K)`, and `(kind T)` facts on loop-splice candidates.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_facts_ok_p(auto fs) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_equal(al_str(al_head(fs)), "fix")) {
    return xa_air_opt_l_sl_facts_ok_p(al_tail(fs));
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_pair(al_tail(al_tail(al_head(fs)))) &&
    al_is_int(al_nth(int64_t{1}, al_head(fs))) &&
    al_is_int(al_nth(int64_t{2}, al_head(fs)))) {
    return xa_air_opt_l_sl_facts_ok_p(al_tail(fs));
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "len-is") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_null(al_tail(al_tail(al_head(fs)))) &&
    al_is_int(al_nth(int64_t{1}, al_head(fs)))) {
    return xa_air_opt_l_sl_facts_ok_p(al_tail(fs));
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_null(al_tail(al_tail(al_head(fs))))) {
    return xa_air_opt_l_sl_facts_ok_p(al_tail(fs));
  } else {
    return nullptr;
  }
}

/// Seed `gp-m` with every parameter in `ps` that carries `"fix"`, returning `'reject` on any non-fix/non-range fact.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_seed_param_fix(auto ps, auto gp_m) {
  if (al_is_null(ps)) {
    return gp_m;
  } else {
    const auto p = al_head(ps);
    const auto fs = xa_air_v_param_facts(p);
    if (al_is_null(fs)) {
      return xa_air_opt_l_sl_seed_param_fix(al_tail(ps), gp_m);
    } else if (al_truthy(xa_air_opt_l_sl_facts_ok_p(fs))) {
      return xa_air_opt_l_sl_seed_param_fix(
        al_tail(ps),
        al_if(al_truthy(xa_air_v_has_fact_p(fs, "fix")), [&]() { return al_put(gp_m, xa_air_v_param_name(p), true); }, [&]() { return gp_m; })
      );
    } else {
      return al_sym("reject");
    }
  }
}

/// True when every parameter in `ps` carries only plain, `(fix)`, or `(range lo hi)` facts.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_params_fix_only_p(auto ps) {
  return (!(al_eq(xa_air_opt_l_sl_seed_param_fix(ps, AlMap{}), al_sym("reject"))));
}

/// Collect `l.fix.word` and fixnum `h.const` definitions across `insts[i..n-1]` into `gp`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_fix_insts(auto insts, auto i, auto n, auto gp) {
  if (i >= n) {
    return gp;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return al_head(dsts); }, [&]() { return nullptr; });
    const auto dnm = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_v_dst_name(d0); });
    const auto is_fx = al_and(
      al_is_str(dnm),
      [&]() -> AlVal {
        return al_or(
          al_equal(op, "l.fix.word"),
          [&]() -> AlVal {
            return al_and(
              al_equal(op, "h.const"),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(args),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_int(xa_air_v_op_arg1(al_head(args))),
                          [&]() -> AlVal {
                            return xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(args)));
                          }
                        );
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_opt_l_sl_fix_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(is_fx), [&]() { return al_put(gp, dnm, true); }, [&]() { return gp; })
    );
  }
}

/// Collect `l.fix.word` and fixnum `h.const` definitions across `blks[b..nb-1]` into `gp`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_fix_blks(auto blks, auto b, auto nb, auto gp) {
  if (b >= nb) {
    return gp;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_opt_l_sl_fix_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_opt_l_sl_fix_insts(insts, int64_t{0}, al_len(insts), gp)
    );
  }
}

/// Candidate descriptor `(list fn body-blk gp-m bits-insts)` for a straight-line pure helper, or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_cand_desc(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto vt = xa_air_fn_valtbl(fn);
  if ((nb <= int64_t{0}) ||
    (!al_is_map(xa_air_fn_blkidx(fn))) ||
    (!al_is_map(vt)) ||
    (!(al_equal(xa_air_fn_caps(fn), int64_t{0}))) ||
    al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)) ||
    (!(al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(fn), vt)))) ||
    (!(xa_list_len(xa_air_fn_rets(fn)) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto ep = xa_air_blk_params(al_at_c<0>(blks));
    const auto bps = al_if(al_is_null(ep), [&]() { return xa_air_fn_params(fn); }, [&]() { return ep; });
    const auto gp0 = xa_air_opt_l_sl_seed_param_fix(bps, AlMap{});
    if (al_eq(gp0, al_sym("reject"))) {
      return nullptr;
    } else {
      const auto r = xa_air_opt_l_sl_peel_guards(
        int64_t{0},
        blks,
        xa_air_fn_blkidx(fn),
        int64_t{8},
        gp0,
        nullptr,
        nullptr
      );
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return al_list(fn, al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
      }
    }
  }
}

/// Index pure straight-line helpers (incl. guarded `ffi-export` helpers) by function name.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_collect(auto fns, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    const auto d = xa_air_opt_l_sl_cand_desc(al_head(fns));
    return xa_air_opt_l_sl_collect(
      al_tail(fns),
      al_if(al_is_null(d), [&]() { return m; }, [&]() { return al_put(m, al_str(xa_air_fn_name(al_head(fns))), d); })
    );
  }
}

/// Check that every caller argument's type in `caller-vt` matches its corresponding callee parameter type.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_args_ty_ok_p(auto ps, auto args, auto caller_vt) {
  if (al_is_null(ps) && al_is_null(args)) {
    return true;
  } else if (al_is_null(ps) || al_is_null(args)) {
    return nullptr;
  } else {
    const auto aty = xa_air_v_op_type(al_head(args), caller_vt);
    if ((!al_is_null(aty)) && al_equal(al_str(aty), al_str(xa_air_v_param_type(al_head(ps))))) {
      return xa_air_opt_l_sl_args_ty_ok_p(al_tail(ps), al_tail(args), caller_vt);
    } else {
      return nullptr;
    }
  }
}

/// Walk linear single-pred entry fixnum guards of a caller function to collect entry-proved fixnum params.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_entry_fix_walk(auto bid, auto blks, auto blkidx, auto ic, auto seen, auto left, auto fm) {
  if ((left <= int64_t{0}) || al_has(seen, bid)) {
    return fm;
  } else {
    const auto g = xa_air_opt_l_sl_fix_guard(al_vec_ref(blks, bid), blks, blkidx);
    if (al_is_null(g)) {
      return fm;
    } else {
      const auto nid = al_nth(int64_t{1}, g);
      if ((nid == int64_t{0}) || (!(al_get(ic, nid) == int64_t{1}))) {
        return fm;
      } else {
        return xa_air_opt_l_sl_entry_fix_walk(
          nid,
          blks,
          blkidx,
          ic,
          al_put(seen, bid, true),
          al_fx_sub(left, int64_t{1}),
          al_put(fm, al_nth(int64_t{0}, g), true)
        );
      }
    }
  }
}

/// Collect vars in `insts[i..n-1]` statically known to hold tagged fixnums (`l.fix.word`, integer `h.const`, or `l.select`).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_insts_fix(auto insts, auto i, auto n, auto fm) {
  if (i >= n) {
    return fm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)))) {
      return xa_air_opt_l_sl_insts_fix(insts, al_fx_add(i, int64_t{1}), n, fm);
    } else {
      const auto dn = xa_air_v_dst_name(al_head(dsts));
      const auto op0 = xa_air_inst_op(ins);
      const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
      const auto args = xa_air_inst_args(ins);
      const auto is_fx = [&]() -> AlVal {
        if (al_equal(op, "l.fix.word")) {
          return true;
        } else if (al_equal(op, "h.const") &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")) &&
          al_truthy([&]() -> AlVal {
            const auto k = xa_air_v_op_arg1(al_head(args));
            return (al_is_int(k) &&
              (!al_is_f64(k)) &&
              (k >= int64_t{-1152921504606846976LL}) &&
              (k <= int64_t{1152921504606846975LL}));
          }())) {
          return true;
        } else if (al_equal(op, "l.select") &&
          (xa_list_len(args) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
          al_has(fm, xa_air_v_op_arg1(al_nth(int64_t{1}, args))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")) &&
          al_has(fm, xa_air_v_op_arg1(al_nth(int64_t{2}, args)))) {
          return true;
        } else {
          return nullptr;
        }
      }();
      return xa_air_opt_l_sl_insts_fix(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(al_truthy(is_fx), [&]() { return al_put(fm, dn, true); }, [&]() { return fm; })
      );
    }
  }
}

/// Sweep all blocks `b..nb-1` to collect known-fixnum SSA vars into `fm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_blks_fix(auto blks, auto b, auto nb, auto fm) {
  if (b >= nb) {
    return fm;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_opt_l_sl_blks_fix(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_opt_l_sl_insts_fix(insts, int64_t{0}, al_len(insts), fm)
    );
  }
}

/// Build caller known-fixnum var map (entry-guarded params when no catch handler exists + `l.fix.word` + int `h.const` + `l.select`).
/// Note: `xa-air-opt-l-sl-fix-guard` requires every failure edge to be an empty 0-inst `(trap ...)` block with 0 successors,
/// and each peeled guard block has strictly 3 pure ALU ops (0 calls), so every call in `fn` is strictly dominated by all peeled guards.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_caller_fix_map(auto fn, auto blks, auto nb) {
  const auto bi = xa_air_fn_blkidx(fn);
  const auto ic = xa_air_opt_l_ic_incnts(blks, int64_t{0}, nb, bi, AlMap{});
  [[maybe_unused]] const auto _x_th_1 = al_if(((nb > int64_t{0}) && (!(al_truthy(xa_air_opt_has_handler_p(blks, int64_t{0}, nb))))), [&]() { return xa_air_opt_l_sl_entry_fix_walk(int64_t{0}, blks, bi, ic, AlMap{}, int64_t{8}, AlMap{}); }, [&]() { return AlMap{}; });
  [[maybe_unused]] const auto _x_th_2 = xa_air_opt_l_sl_blks_fix(blks, int64_t{0}, nb, _x_th_1);
  return xa_air_opt_l_sl_blks_fix(blks, int64_t{0}, nb, _x_th_2);
}

/// Check that every guarded or `(fix)`-annotated parameter in `gp-m` receives a caller argument proven `fix` in `caller-vt` or `caller-fm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_args_fix_p(auto ps, auto args, auto gp_m, auto caller_vt, auto caller_fm) {
  if (al_is_null(ps) || al_is_null(args)) {
    return true;
  } else if (al_has(gp_m, xa_air_v_param_name(al_head(ps)))) {
    if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto an = xa_air_v_op_arg1(al_head(args));
        return al_or(
          al_has(caller_fm, an),
          [&]() -> AlVal {
            return xa_air_v_has_fact_p(xa_air_v_val_facts(an, caller_vt), "fix");
          }
        );
      }())) {
      return xa_air_opt_l_sl_args_fix_p(al_tail(ps), al_tail(args), gp_m, caller_vt, caller_fm);
    } else {
      return nullptr;
    }
  } else {
    return xa_air_opt_l_sl_args_fix_p(al_tail(ps), al_tail(args), gp_m, caller_vt, caller_fm);
  }
}

/// Substitute one AIR operand through var-replacement map `sm` (var-name -> operand).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_sub_op(auto o, auto sm) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("var"))) {
    const auto h = al_get(sm, xa_air_v_op_arg1(o));
    if (al_is_null(h)) {
      return o;
    } else {
      return h;
    }
  } else if (al_eq(tg, al_sym("blk-ref"))) {
    return al_list(
      al_sym("blk-ref"),
      al_nth(int64_t{1}, o),
      xa_air_opt_l_sl_sub_ops(al_nth(int64_t{2}, o), sm, nullptr)
    );
  } else if (al_eq(tg, al_sym("sw-arm")) &&
    al_is_pair(al_nth(int64_t{2}, o)) &&
    al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref"))) {
    const auto br = al_nth(int64_t{2}, o);
    return al_list(
      al_sym("sw-arm"),
      al_nth(int64_t{1}, o),
      al_list(
        al_sym("blk-ref"),
        al_nth(int64_t{1}, br),
        xa_air_opt_l_sl_sub_ops(al_nth(int64_t{2}, br), sm, nullptr)
      )
    );
  } else {
    return o;
  }
}

/// Substitute an operand list through `sm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_sub_ops(auto ops, auto sm, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_l_sl_sub_ops(
      al_tail(ops),
      sm,
      al_cons(xa_air_opt_l_sl_sub_op(al_head(ops), sm), acc)
    );
  }
}

/// Seed parameter substitution map `p_i -> arg_i`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_bind_params(auto ps, auto args, auto sm) {
  if (al_is_null(ps) || al_is_null(args)) {
    return sm;
  } else {
    return xa_air_opt_l_sl_bind_params(
      al_tail(ps),
      al_tail(args),
      al_put(sm, xa_air_v_param_name(al_head(ps)), al_head(args))
    );
  }
}

/// Splice renamed callee instructions `i..n-1` onto `acc`, extending local rename map `lm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_splice(auto cinsts, auto i, auto n, auto pfx, auto lm, auto acc) {
  if (i >= n) {
    return al_cons(acc, lm);
  } else {
    const auto ins = al_vec_ref(cinsts, i);
    const auto d0 = al_head(xa_air_inst_dsts(ins));
    const auto onm = xa_air_v_dst_name(d0);
    const auto nnm = al_cat(pfx, onm);
    const auto nargs = xa_air_opt_l_sl_sub_ops(xa_air_inst_args(ins), lm, nullptr);
    const auto nins = xa_air_mk_inst(
      al_list(al_list(nnm, xa_air_v_dst_type(d0))),
      xa_air_inst_op(ins),
      nargs,
      xa_air_inst_facts(ins),
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
    return xa_air_opt_l_sl_splice(
      cinsts,
      al_fx_add(i, int64_t{1}),
      n,
      pfx,
      al_put(lm, onm, al_list(al_sym("var"), nnm)),
      al_cons(nins, acc)
    );
  }
}

/// Splice renamed callee list instructions onto `acc`, extending local rename map `lm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_splice_list(auto xs, auto pfx, auto lm, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(acc, lm);
  } else {
    const auto ins = al_head(xs);
    const auto d0 = al_head(xa_air_inst_dsts(ins));
    const auto onm = xa_air_v_dst_name(d0);
    const auto nnm = al_cat(pfx, onm);
    const auto nargs = xa_air_opt_l_sl_sub_ops(xa_air_inst_args(ins), lm, nullptr);
    const auto nins = xa_air_mk_inst(
      al_list(al_list(nnm, xa_air_v_dst_type(d0))),
      xa_air_inst_op(ins),
      nargs,
      xa_air_inst_facts(ins),
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
    return xa_air_opt_l_sl_splice_list(
      al_tail(xs),
      pfx,
      al_put(lm, onm, al_list(al_sym("var"), nnm)),
      al_cons(nins, acc)
    );
  }
}

/// True when no key in `ks` starts with string prefix `pfx`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_pfx_free_keys_p(auto ks, auto pfx, auto plen) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = al_head(ks);
    return (al_is_str(k) && (al_len(k) >= plen) && al_string_eq_at(k, int64_t{0}, pfx));
  }())) {
    return nullptr;
  } else {
    return xa_air_opt_l_sl_pfx_free_keys_p(al_tail(ks), pfx, plen);
  }
}

/// Choose a fresh prefix `<base><k>_` guaranteed unused as a prefix of any SSA var or block label in `fn`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_fresh_pfx(auto base, auto vks, auto bks, auto k) {
  const auto pfx = al_cat(base, al_cat(al_str(k), "_"));
  if (al_truthy(xa_air_opt_l_sl_pfx_free_keys_p(vks, pfx, al_len(pfx))) &&
    al_truthy(xa_air_opt_l_sl_pfx_free_keys_p(bks, pfx, al_len(pfx)))) {
    return pfx;
  } else {
    return xa_air_opt_l_sl_fresh_pfx(base, vks, bks, al_fx_add(k, int64_t{1}));
  }
}

/// True when a direct `call`/`call.u` instruction has no attributes or ownership facts blocking AIR-L splicing
/// (a `(ret-guard "fix")` attr is allowed iff the callee's return value is independently proved `"fix"` at the splice site).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_call_attrs_ok_p(auto ins, auto caller_vt) {
  const auto attrs = xa_air_inst_attrs(ins);
  const auto facts = xa_air_inst_facts(ins);
  const auto rg = xa_air_v_get_attr(attrs, "ret-guard");
  return ((!(al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "cap")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "caps")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "abi")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "handler")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))) &&
    (al_is_null(rg) || al_equal(al_tail(rg), "fix")) &&
    (!(al_truthy(xa_air_v_has_fact_p(facts, "unique")))) &&
    (!(al_truthy(xa_air_v_has_fact_p(facts, "consuming")))) &&
    (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), caller_vt)))));
}

/// True when any parameter in `ps` carries declared AIR facts that caller arguments must cover.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_params_have_facts_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (!al_is_null(xa_air_v_param_facts(al_head(ps)))) {
    return true;
  } else {
    return xa_air_opt_l_sl_params_have_facts_p(al_tail(ps));
  }
}

/// Tighten `[lo . hi]` range `r` of var `vn` using dominating single-pred branch bounds `(lo-m . hi-m)` in `dom-b`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_apply_dom_b(auto vn, auto r, auto dom_b) {
  if (al_is_null(r) || al_is_null(dom_b)) {
    return r;
  } else {
    const auto lo_m = al_head(dom_b);
    const auto hi_m = al_tail(dom_b);
    const auto lo0 = al_head(r);
    const auto hi0 = al_tail(r);
    const auto lo1 = [&]() -> AlVal {
      if (al_has(lo_m, vn)) {
        const auto dl = al_get(lo_m, vn);
        if (dl > lo0) {
          return dl;
        } else {
          return lo0;
        }
      } else {
        return lo0;
      }
    }();
    const auto hi1 = [&]() -> AlVal {
      if (al_has(hi_m, vn)) {
        const auto dh = al_get(hi_m, vn);
        if (dh < hi0) {
          return dh;
        } else {
          return hi0;
        }
      } else {
        return hi0;
      }
    }();
    if (lo1 <= hi1) {
      return al_cons(lo1, hi1);
    } else {
      return r;
    }
  }
}

/// Extract proven `[lo . hi]` untagged fixnum range from a leaf `i64` bits operand (`l.val.bits` or `imm-i` mult-of-8).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_bits_leaf(auto opnd, auto valtbl, auto blocks, auto dom_b) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(opnd);
    if (al_is_int(k) &&
      (!al_is_f64(k)) &&
      (al_mod(k, int64_t{8}) == int64_t{0}) &&
      al_truthy(xa_air_opt_l_af_s60_p(k))) {
      return al_cons(al_div(k, int64_t{8}), al_div(k, int64_t{8}));
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("var"))) {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
    const auto b = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
    const auto idx = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve); });
    if (!(al_is_int(b) && (b >= int64_t{0}) && al_is_int(idx) && (idx >= int64_t{0}))) {
      return nullptr;
    } else {
      const auto ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if (al_equal(op, "l.val.bits") &&
        al_is_pair(as) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
        const auto vn = xa_air_v_op_arg1(al_head(as));
        return xa_air_opt_l_sl_apply_dom_b(
          vn,
          xa_air_opt_kb_param_rng(xa_air_v_val_facts(vn, valtbl)),
          dom_b
        );
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Extract proven `[lo . hi]` untagged fixnum range from a leaf or `l.add`/`l.sub` of two leaf `i64` bits operands.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_bits_range(auto opnd, auto valtbl, auto blocks, auto dom_b) {
  const auto r0 = xa_air_opt_l_sl_bits_leaf(opnd, valtbl, blocks, dom_b);
  if (al_is_pair(r0)) {
    return r0;
  } else if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
    const auto b = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
    const auto idx = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve); });
    if (!(al_is_int(b) && (b >= int64_t{0}) && al_is_int(idx) && (idx >= int64_t{0}))) {
      return nullptr;
    } else {
      const auto ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xa_list_len(as) == int64_t{2})) {
        const auto r1 = xa_air_opt_l_sl_bits_leaf(al_nth(int64_t{0}, as), valtbl, blocks, dom_b);
        const auto r2 = xa_air_opt_l_sl_bits_leaf(al_nth(int64_t{1}, as), valtbl, blocks, dom_b);
        if (al_is_pair(r1) && al_is_pair(r2)) {
          const auto nlo = al_if(al_equal(op, "l.add"), [&]() { return (al_head(r1) + al_head(r2)); }, [&]() { return (al_head(r1) - al_tail(r2)); });
          const auto nhi = al_if(al_equal(op, "l.add"), [&]() { return (al_tail(r1) + al_tail(r2)); }, [&]() { return (al_tail(r1) - al_head(r2)); });
          if (al_truthy(xa_air_opt_l_af_s60_p(nlo)) && al_truthy(xa_air_opt_l_af_s60_p(nhi))) {
            return al_cons(nlo, nhi);
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Extract proven `[lo . hi]` fixnum range from constant `h.const`/`imm-i`, `l.fix.word (l.and _ (i 8*m))`,
/// or `l.fix.word` of ranged `l.val.bits` / `l.add`/`l.sub` expression (tightened by `dom-b`), or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_arg_range_leaf(auto a, auto valtbl, auto blocks, auto dom_b) {
  if (al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
    al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(a)))) {
    return al_cons(xa_air_v_op_arg1(a), xa_air_v_op_arg1(a));
  } else if (al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
    const auto an = xa_air_v_op_arg1(a);
    const auto pr = xa_air_opt_l_sl_apply_dom_b(
      an,
      xa_air_opt_kb_param_rng(xa_air_v_val_facts(an, valtbl)),
      dom_b
    );
    if (al_is_pair(pr)) {
      return pr;
    } else {
      const auto ve = xa_air_v_val_entry(an, valtbl);
      const auto b = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
      const auto idx = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve); });
      if (al_is_int(b) && (b >= int64_t{0}) && al_is_int(idx) && (idx >= int64_t{0})) {
        const auto ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
        const auto op = al_str(xa_air_inst_op(ins));
        const auto as = xa_air_inst_args(ins);
        if (al_equal(op, "h.const") &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
          al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(al_head(as))))) {
          return al_cons(xa_air_v_op_arg1(al_head(as)), xa_air_v_op_arg1(al_head(as)));
        } else if (al_equal(op, "l.fix.word") &&
          al_is_pair(as) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
          const auto br = xa_air_opt_l_sl_bits_range(al_head(as), valtbl, blocks, dom_b);
          if (al_is_pair(br)) {
            return br;
          } else {
            const auto ve2 = xa_air_v_val_entry(xa_air_v_op_arg1(al_head(as)), valtbl);
            const auto b2 = al_if(al_is_null(ve2), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve2); });
            const auto i2 = al_if(al_is_null(ve2), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve2); });
            if (al_is_int(b2) && (b2 >= int64_t{0}) && al_is_int(i2) && (i2 >= int64_t{0})) {
              const auto in2 = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b2)), i2);
              const auto vi = al_if(al_equal(al_str(xa_air_inst_op(in2)), "l.and"), [&]() { return xa_air_opt_l_af_var_imm(xa_air_inst_args(in2)); }, [&]() { return nullptr; });
              if ((!al_is_null(vi)) &&
                al_truthy(xa_air_opt_l_af_u60_p(al_tail(vi))) &&
                (al_mod(al_tail(vi), int64_t{8}) == int64_t{0})) {
                return al_cons(int64_t{0}, al_div(al_tail(vi), int64_t{8}));
              } else {
                return nullptr;
              }
            } else {
              return nullptr;
            }
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Extend `xa-air-opt-l-sl-arg-range-leaf` by one `l.select` join (`min(lo1, lo2) .. max(hi1, hi2)`).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_arg_range_dh(auto a, auto valtbl, auto blocks, auto dom_hi) {
  const auto r0 = xa_air_opt_l_sl_arg_range_leaf(a, valtbl, blocks, dom_hi);
  if (!al_is_null(r0)) {
    return r0;
  } else if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(a), valtbl);
    const auto b = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
    const auto idx = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve); });
    if (!(al_is_int(b) && (b >= int64_t{0}) && al_is_int(idx) && (idx >= int64_t{0}))) {
      return nullptr;
    } else {
      const auto ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
      const auto as = xa_air_inst_args(ins);
      if (al_equal(al_str(xa_air_inst_op(ins)), "l.select") && (xa_list_len(as) == int64_t{3})) {
        const auto r1 = xa_air_opt_l_sl_arg_range_leaf(al_nth(int64_t{1}, as), valtbl, blocks, dom_hi);
        const auto r2 = xa_air_opt_l_sl_arg_range_leaf(al_nth(int64_t{2}, as), valtbl, blocks, dom_hi);
        if ((!al_is_null(r1)) && (!al_is_null(r2))) {
          return al_cons(al_if((al_head(r1) < al_head(r2)), [&]() { return al_head(r1); }, [&]() { return al_head(r2); }), al_if((al_tail(r1) > al_tail(r2)), [&]() { return al_tail(r1); }, [&]() { return al_tail(r2); }));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_sl_arg_range(auto a, auto valtbl, auto blocks) {
  return xa_air_opt_l_sl_arg_range_dh(a, valtbl, blocks, nullptr);
}

/// True when every fact in `need` is covered by `caller-fm` (`"fix"`), proven range `cr` (`(range lo hi)`/`"fix"`), or `caller-vt`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_need_covered_p(auto need, auto a, auto bp, auto caller_vt, auto caller_blks, auto caller_fm, auto cr) {
  if (al_is_null(need)) {
    return true;
  } else {
    const auto f = al_head(need);
    if ((al_equal(f, "fix") &&
        ((!al_is_null(cr)) ||
          (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_has(caller_fm, xa_air_v_op_arg1(a))))) ||
      ((!al_is_null(cr)) &&
        al_is_pair(f) &&
        al_equal(al_str(al_head(f)), "range") &&
        (xa_list_len(f) == int64_t{3}) &&
        al_is_int(al_nth(int64_t{1}, f)) &&
        al_is_int(al_nth(int64_t{2}, f)) &&
        (al_head(cr) >= al_nth(int64_t{1}, f)) &&
        (al_tail(cr) <= al_nth(int64_t{2}, f))) ||
      (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
        al_truthy(xa_air_opt_licm_facts_sub_p(
          al_list(f),
          xa_air_v_val_facts(xa_air_v_op_arg1(a), caller_vt)
        )))) {
      return xa_air_opt_l_sl_need_covered_p(
        al_tail(need),
        a,
        bp,
        caller_vt,
        caller_blks,
        caller_fm,
        cr
      );
    } else {
      return nullptr;
    }
  }
}

/// Verify caller arguments cover callee parameter facts (with optional dominating-guard `dom-hi` range tightening).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_args_facts_ok_dh(auto cargs, auto bps, auto caller_vt, auto caller_blks, auto caller_fm, auto dom_hi) {
  if (al_is_null(cargs) || al_is_null(bps)) {
    return (al_is_null(cargs) && al_is_null(bps));
  } else {
    const auto a = al_head(cargs);
    const auto bp = al_head(bps);
    const auto need = xa_air_v_param_facts(bp);
    const auto aty = xa_air_v_op_type(a, caller_vt);
    const auto pty = xa_air_v_param_type(bp);
    const auto cr = al_if(al_is_null(need), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_sl_arg_range_dh(a, caller_vt, caller_blks, dom_hi); });
    if ((!al_is_null(aty)) &&
      al_truthy(xa_air_type_eq_p(aty, pty)) &&
      (al_is_null(need) ||
        al_truthy(xa_air_opt_ll_args_ok_p(al_list(a), al_list(bp), caller_vt, caller_blks)) ||
        al_truthy(xa_air_opt_l_sl_need_covered_p(need, a, bp, caller_vt, caller_blks, caller_fm, cr)))) {
      return xa_air_opt_l_sl_args_facts_ok_dh(
        al_tail(cargs),
        al_tail(bps),
        caller_vt,
        caller_blks,
        caller_fm,
        dom_hi
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_sl_args_facts_ok_p(auto cargs, auto bps, auto caller_vt, auto caller_blks, auto caller_fm) {
  return xa_air_opt_l_sl_args_facts_ok_dh(cargs, bps, caller_vt, caller_blks, caller_fm, nullptr);
}

/// Verify caller arguments cover callee parameter facts (when any parameter declares facts).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_pfs_ok_p(auto bps, auto cargs, auto caller_vt, auto caller_blks, auto caller_fm) {
  if (!al_truthy(xa_air_opt_l_sl_params_have_facts_p(bps))) {
    return true;
  } else {
    return xa_air_opt_l_sl_args_facts_ok_p(cargs, bps, caller_vt, caller_blks, caller_fm);
  }
}

/// True when `need` destination facts on a call are covered by the callee's return operand or its substituted caller var.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_ret_facts_ok_p(auto need, auto rv_cal, auto rv_sub, auto callee, auto caller_vt) {
  const auto callee_vt = xa_air_fn_valtbl(callee);
  const auto cblks = xa_air_fn_blocks(callee);
  if (al_is_null(need)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(rv_cal), al_sym("var")) &&
    al_truthy(xa_air_opt_l_sl_need_covered_p(
      need,
      rv_cal,
      nullptr,
      callee_vt,
      cblks,
      xa_air_opt_l_sl_caller_fix_map(callee, cblks, al_len(cblks)),
      xa_air_opt_l_sl_arg_range(rv_cal, callee_vt, cblks)
    ))) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(rv_sub), al_sym("var")) &&
    al_truthy(xa_air_opt_licm_facts_sub_p(
      need,
      xa_air_v_val_facts(xa_air_v_op_arg1(rv_sub), caller_vt)
    ))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Scan one block's instructions `i..n-1`, splicing calls to straight-line pure helpers in `cands`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_blk_insts(auto insts, auto i, auto n, auto cands, auto self_nm, auto caller_vt, auto caller_blks, auto caller_fm, auto max_sz, auto pfx0, auto sm, auto cnt, auto acc, auto chg) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), sm, cnt, chg, caller_fm);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto cal_nm = [&]() -> AlVal {
      if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        al_is_pair(dsts) &&
        al_is_null(al_tail(dsts)) &&
        al_is_pair(args) &&
        al_truthy(xa_air_opt_l_sl_call_attrs_ok_p(ins, caller_vt))) {
        return xa_air_v_callee_name(args);
      } else {
        return nullptr;
      }
    }();
    const auto desc = al_if((al_is_str(cal_nm) && (!(al_equal(cal_nm, self_nm)))), [&]() { return al_get(cands, cal_nm); }, [&]() { return nullptr; });
    const auto callee = al_if(al_is_null(desc), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, desc); });
    const auto cargs = al_if(al_is_null(desc), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_sl_sub_ops(al_tail(args), sm, nullptr); });
    const auto bps = [&]() -> AlVal {
      if (al_is_null(desc)) {
        return nullptr;
      } else {
        const auto cb0 = al_at_c<0>(xa_air_fn_blocks(callee));
        const auto ep = xa_air_blk_params(cb0);
        if (al_is_null(ep)) {
          return xa_air_fn_params(callee);
        } else {
          return ep;
        }
      }
    }();
    const auto body_b = al_if(al_is_null(desc), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, desc); });
    const auto rv0 = al_if(al_is_null(body_b), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_ic_ret1(body_b); });
    const auto need_f0 = xa_air_inst_facts(ins);
    const auto need_f = [&]() -> AlVal {
      if ((!(al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "ret-guard")))) &&
        (!(al_truthy(xa_air_v_has_fact_p(need_f0, "fix"))))) {
        return al_cons("fix", need_f0);
      } else {
        return need_f0;
      }
    }();
    if ((!al_is_null(desc)) &&
      (al_len(xa_air_blk_insts(al_nth(int64_t{1}, desc))) <= max_sz) &&
      (xa_list_len(cargs) == xa_list_len(bps)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), al_str(al_head(xa_air_fn_rets(callee)))) &&
      al_truthy(xa_air_opt_l_sl_args_ty_ok_p(bps, al_tail(args), caller_vt)) &&
      al_truthy(xa_air_opt_l_sl_args_fix_p(bps, cargs, al_nth(int64_t{2}, desc), caller_vt, caller_fm)) &&
      al_truthy(xa_air_opt_l_sl_pfs_ok_p(bps, cargs, caller_vt, caller_blks, caller_fm)) &&
      al_truthy(xa_air_opt_l_sl_ret_facts_ok_p(
        need_f,
        rv0,
        xa_air_opt_l_sl_sub_op(rv0, xa_air_opt_l_sl_bind_params(bps, cargs, AlMap{})),
        callee,
        caller_vt
      ))) {
      const auto lm0 = xa_air_opt_l_sl_bind_params(bps, cargs, AlMap{});
      const auto pfx = al_cat(pfx0, al_cat(al_str(cnt), "_"));
      const auto sp0 = xa_air_opt_l_sl_splice_list(al_nth(int64_t{3}, desc), pfx, lm0, acc);
      const auto sp = xa_air_opt_l_sl_splice(
        xa_air_blk_insts(body_b),
        int64_t{0},
        al_len(xa_air_blk_insts(body_b)),
        pfx,
        al_tail(sp0),
        al_head(sp0)
      );
      const auto rv = xa_air_opt_l_sl_sub_op(rv0, al_tail(sp));
      if (al_eq(xa_air_v_op_tag(rv), al_sym("var"))) {
        const auto fm1 = [&]() -> AlVal {
          if (al_truthy(xa_air_opt_l_sl_ret_facts_ok_p(
            sexp("fix"),
            rv0,
            xa_air_opt_l_sl_sub_op(rv0, lm0),
            callee,
            caller_vt
          ))) {
            return al_put(caller_fm, xa_air_v_op_arg1(rv), true);
          } else {
            return caller_fm;
          }
        }();
        return xa_air_opt_l_sl_blk_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          cands,
          self_nm,
          caller_vt,
          caller_blks,
          fm1,
          max_sz,
          pfx0,
          al_put(sm, xa_air_v_dst_name(al_head(dsts)), rv),
          al_fx_add(cnt, int64_t{1}),
          al_head(sp),
          true
        );
      } else {
        const auto nins = [&]() -> AlVal {
          if (al_len(sm) == int64_t{0}) {
            return ins;
          } else {
            return xa_air_mk_inst(
              dsts,
              op0,
              xa_air_opt_l_sl_sub_ops(args, sm, nullptr),
              need_f0,
              xa_air_inst_src(ins),
              xa_air_inst_attrs(ins)
            );
          }
        }();
        return xa_air_opt_l_sl_blk_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          cands,
          self_nm,
          caller_vt,
          caller_blks,
          caller_fm,
          max_sz,
          pfx0,
          sm,
          cnt,
          al_cons(nins, acc),
          chg
        );
      }
    } else {
      const auto nins = [&]() -> AlVal {
        if (al_len(sm) == int64_t{0}) {
          return ins;
        } else {
          return xa_air_mk_inst(
            dsts,
            op0,
            xa_air_opt_l_sl_sub_ops(args, sm, nullptr),
            need_f0,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
        }
      }();
      return xa_air_opt_l_sl_blk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cands,
        self_nm,
        caller_vt,
        caller_blks,
        caller_fm,
        max_sz,
        pfx0,
        sm,
        cnt,
        al_cons(nins, acc),
        chg
      );
    }
  }
}

/// Apply accumulated substitution `sm` across all blocks of `fn` when any splice occurred.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_apply_sm(auto blocks, auto b, auto nb, auto sm, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto ninsts = xa_air_opt_l_sl_apply_insts(insts, int64_t{0}, ni, sm, nullptr);
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_opt_l_sl_sub_ops(xa_air_term_args(tm), sm, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_opt_l_sl_apply_sm(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      sm,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ninsts,
        ntm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Helper for `xa-air-opt-l-sl-apply-sm` over one block's instructions.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_apply_insts(auto insts, auto i, auto n, auto sm, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_opt_l_sl_apply_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      sm,
      al_cons(xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        xa_air_opt_l_sl_sub_ops(xa_air_inst_args(ins), sm, nullptr),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

/// Inline a plain `tailcall`/`tailcall.u` terminator (no `ret-guard`/ABI/handler attrs) into `blk` if its callee is in `cands`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_try_tail(auto blk, auto cands, auto self_nm, auto caller_vt, auto caller_blks, auto caller_fm, auto max_sz, auto caller_ret, auto pfx0, auto sm, auto cnt) {
  const auto tm = xa_air_blk_term(blk);
  const auto top = [&]() -> AlVal {
    if (al_is_null(tm)) {
      return "";
    } else {
      const auto o = xa_air_term_op(tm);
      if (al_is_str(o)) {
        return o;
      } else {
        return al_str(o);
      }
    }
  }();
  const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (!((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
    al_is_null(xa_air_term_attrs(tm)) &&
    al_is_pair(targs) &&
    al_is_str(caller_ret))) {
    return nullptr;
  } else {
    const auto cal_nm = xa_air_v_callee_name(targs);
    const auto desc = al_if((al_is_str(cal_nm) && (!(al_equal(cal_nm, self_nm)))), [&]() { return al_get(cands, cal_nm); }, [&]() { return nullptr; });
    const auto callee = al_if(al_is_null(desc), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, desc); });
    const auto cargs = al_if(al_is_null(desc), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_sl_sub_ops(al_tail(targs), sm, nullptr); });
    const auto bps = [&]() -> AlVal {
      if (al_is_null(desc)) {
        return nullptr;
      } else {
        const auto cb0 = al_at_c<0>(xa_air_fn_blocks(callee));
        const auto ep = xa_air_blk_params(cb0);
        if (al_is_null(ep)) {
          return xa_air_fn_params(callee);
        } else {
          return ep;
        }
      }
    }();
    if ((!al_is_null(desc)) &&
      (al_len(xa_air_blk_insts(al_nth(int64_t{1}, desc))) <= max_sz) &&
      (xa_list_len(cargs) == xa_list_len(bps)) &&
      al_equal(caller_ret, al_str(al_head(xa_air_fn_rets(callee)))) &&
      al_truthy(xa_air_opt_l_sl_args_ty_ok_p(bps, al_tail(targs), caller_vt)) &&
      al_truthy(xa_air_opt_l_sl_args_fix_p(bps, cargs, al_nth(int64_t{2}, desc), caller_vt, caller_fm)) &&
      al_truthy(xa_air_opt_l_sl_pfs_ok_p(bps, cargs, caller_vt, caller_blks, caller_fm))) {
      const auto body_b = al_nth(int64_t{1}, desc);
      const auto lm0 = xa_air_opt_l_sl_bind_params(bps, cargs, AlMap{});
      const auto pfx = al_cat(pfx0, al_cat(al_str(cnt), "_"));
      const auto cur_i = xa_air_blk_insts(blk);
      const auto acc0 = xa_air_opt_l_ic_push_vec(cur_i, int64_t{0}, al_len(cur_i), nullptr);
      const auto sp0 = xa_air_opt_l_sl_splice_list(al_nth(int64_t{3}, desc), pfx, lm0, acc0);
      const auto sp = xa_air_opt_l_sl_splice(
        xa_air_blk_insts(body_b),
        int64_t{0},
        al_len(xa_air_blk_insts(body_b)),
        pfx,
        al_tail(sp0),
        al_head(sp0)
      );
      const auto rv = xa_air_opt_l_sl_sub_op(xa_air_opt_l_ic_ret1(body_b), al_tail(sp));
      const auto nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_list_to_vec(al_reverse(al_head(sp))),
        xa_air_mk_term("ret", al_list(rv), xa_air_term_src(tm), nullptr),
        xa_air_blk_attrs(blk)
      );
      return al_list(nblk, al_fx_add(cnt, int64_t{1}), true);
    } else {
      return nullptr;
    }
  }
}

/// Transitively resolve variable substitution chain `sm` (so out-of-order block vectors `[entry, use, def]` never leave dangling deleted defs).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_res_op(auto o, auto sm, auto left) {
  if (!(al_eq(xa_air_v_op_tag(o), al_sym("var")))) {
    return o;
  } else {
    const auto h = al_get(sm, xa_air_v_op_arg1(o));
    if (al_is_null(h)) {
      return o;
    } else if (left <= int64_t{0}) {
      return nullptr;
    } else {
      return xa_air_opt_l_sl_res_op(h, sm, al_fx_sub(left, int64_t{1}));
    }
  }
}

/// Flatten `sm` so every mapped key resolves directly to its final non-deleted operand.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_flatten_sm(auto ks, auto sm, auto lim, auto out) {
  if (al_is_null(ks)) {
    return out;
  } else {
    const auto rv = xa_air_opt_l_sl_res_op(al_get(sm, al_head(ks)), sm, lim);
    if (al_is_null(rv)) {
      return nullptr;
    } else {
      return xa_air_opt_l_sl_flatten_sm(al_tail(ks), sm, lim, al_put(out, al_head(ks), rv));
    }
  }
}

/// Inline straight-line pure-ALU helpers across one caller function, then run ifconv + algebraic + demanded-mask cleanup.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_inline_fn(auto fn, auto cands) {
  if ((!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt")))) ||
    (!al_is_map(xa_air_fn_valtbl(fn))) ||
    (!al_is_map(xa_air_fn_blkidx(fn)))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto self_nm = al_str(xa_air_fn_name(fn));
    const auto caller_vt = xa_air_fn_valtbl(fn);
    const auto caller_bi = xa_air_fn_blkidx(fn);
    const auto caller_fm = xa_air_opt_l_sl_caller_fix_map(fn, blks, nb);
    const auto max_sz = (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact")) ? int64_t{240} : int64_t{280});
    const auto rets = xa_air_fn_rets(fn);
    const auto caller_ret = al_if((al_is_pair(rets) && al_is_null(al_tail(rets))), [&]() { return al_str(al_head(rets)); }, [&]() { return nullptr; });
    const auto pfx0 = xa_air_opt_l_sl_fresh_pfx(
      "_sl",
      al_map_keys(caller_vt),
      al_map_keys(caller_bi),
      int64_t{0}
    );
    const auto r = xa_air_opt_l_sl_blks(
      blks,
      int64_t{0},
      nb,
      cands,
      self_nm,
      caller_vt,
      caller_fm,
      max_sz,
      caller_ret,
      pfx0,
      AlMap{},
      int64_t{0},
      nullptr,
      nullptr
    );
    if (al_is_null(al_nth(int64_t{2}, r))) {
      return fn;
    } else {
      const auto b1 = xa_air_list_to_vec(al_reverse(al_nth(int64_t{0}, r)));
      const auto sm0 = al_nth(int64_t{1}, r);
      const auto sm_n = al_len(sm0);
      const auto sm1 = al_if((sm_n == int64_t{0}), [&]() { return sm0; }, [&]() { return xa_air_opt_l_sl_flatten_sm(al_map_keys(sm0), sm0, al_fx_add(sm_n, int64_t{1}), AlMap{}); });
      if (al_is_null(sm1)) {
        return fn;
      } else {
        const auto b2 = al_if((sm_n == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_opt_l_sl_apply_sm(b1, int64_t{0}, nb, sm1, nullptr); });
        return xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn_bi(fn, b2, caller_bi)))));
      }
    }
  }
}

/// Loop over blocks `b..nb-1` splicing calls and tailcalls to straight-line pure helpers.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_blks(auto blks, auto b, auto nb, auto cands, auto self_nm, auto caller_vt, auto caller_fm, auto max_sz, auto caller_ret, auto pfx0, auto sm, auto cnt, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(acc, sm, chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto r = xa_air_opt_l_sl_blk_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      cands,
      self_nm,
      caller_vt,
      blks,
      caller_fm,
      max_sz,
      pfx0,
      sm,
      cnt,
      nullptr,
      nullptr
    );
    const auto nblk0 = xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      al_nth(int64_t{0}, r),
      xa_air_blk_term(blk),
      xa_air_blk_attrs(blk)
    );
    const auto tr = xa_air_opt_l_sl_try_tail(
      nblk0,
      cands,
      self_nm,
      caller_vt,
      blks,
      al_nth(int64_t{4}, r),
      max_sz,
      caller_ret,
      pfx0,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
    const auto nblk = al_if(al_is_null(tr), [&]() { return nblk0; }, [&]() { return al_nth(int64_t{0}, tr); });
    const auto cnt1 = al_if(al_is_null(tr), [&]() { return al_nth(int64_t{2}, r); }, [&]() { return al_nth(int64_t{1}, tr); });
    const auto chg1 = al_or(
      chg,
      [&]() -> AlVal {
        return al_or(al_nth(int64_t{3}, r), [&]() -> AlVal { return (!al_is_null(tr)); });
      }
    );
    return xa_air_opt_l_sl_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      cands,
      self_nm,
      caller_vt,
      al_nth(int64_t{4}, r),
      max_sz,
      caller_ret,
      pfx0,
      al_nth(int64_t{1}, r),
      cnt1,
      al_cons(nblk, acc),
      chg1
    );
  }
}

/// One sweep of straight-line pure-ALU helper inlining across `fns`; returns `(fns1 . changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_mod_sweep(auto fns, auto cands, auto acc, auto chg) {
  if (al_is_null(fns)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto f0 = al_head(fns);
    const auto f1 = xa_air_opt_l_sl_inline_fn(f0, cands);
    return xa_air_opt_l_sl_mod_sweep(
      al_tail(fns),
      cands,
      al_cons(f1, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(f1, f0))); })
    );
  }
}

/// True when AIR-L opcode string `op` is a safe `nogc` memory/FP/ALU op allowed inside spliced loops.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_mem_op_p(auto op) {
  return (al_equal(op, "l.load") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc") ||
    al_equal(op, "l.fma") ||
    al_equal(op, "l.fmsub") ||
    al_equal(op, "l.fmin") ||
    al_equal(op, "l.fmax") ||
    al_equal(op, "l.fcmp") ||
    al_equal(op, "l.bitcast") ||
    al_equal(op, "l.cvt.f64.i64") ||
    al_equal(op, "l.cvt.i64.f64") ||
    al_equal(op, "l.add.ovf") ||
    al_equal(op, "l.sub.ovf") ||
    al_equal(op, "l.umulh") ||
    al_equal(op, "l.mulh"));
}

/// Build unique-predecessor map `tid -> pred-bid` (or `-1` if multi-pred) for dominating-guard range tightening.
/// Sound because callers with handlers or catch/arena regions are rejected by `xa-air-opt-l-sl-tail-loop-fn`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_pred_ops(auto ops, auto b, auto blkidx, auto pm) {
  if (al_is_null(ops)) {
    return pm;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto tid = al_get(blkidx, al_nth(int64_t{1}, o));
      return xa_air_opt_l_sl_pred_ops(
        al_tail(ops),
        b,
        blkidx,
        al_if(al_is_null(tid), [&]() { return pm; }, [&]() { return al_put(pm, tid, al_if(al_has(pm, tid), [&]() { return int64_t{-1}; }, [&]() { return b; })); })
      );
    } else if (al_eq(tg, al_sym("sw-arm")) && al_is_pair(al_nth(int64_t{2}, o))) {
      return xa_air_opt_l_sl_pred_ops(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), b, blkidx, pm);
    } else {
      return xa_air_opt_l_sl_pred_ops(al_tail(ops), b, blkidx, pm);
    }
  }
}

/// Map each block ID in `blks[b..nb-1]` to its unique CFG predecessor block ID, or `-1` if multi-pred.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_uniq_preds(auto blks, auto b, auto nb, auto blkidx, auto pm) {
  if (b >= nb) {
    return pm;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    return xa_air_opt_l_sl_uniq_preds(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_if(al_is_null(tm), [&]() { return pm; }, [&]() { return xa_air_opt_l_sl_pred_ops(xa_air_term_args(tm), b, blkidx, pm); })
    );
  }
}

/// Extract `(list dir var-name bound)` (`'hi` or `'lo`) proved on the false edge of `br c other child`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_br_false_bnd(auto pblk, auto child_nm, auto blks, auto valtbl) {
  const auto tm = xa_air_blk_term(pblk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (!(al_equal(top, "br") &&
    (xa_list_len(ta) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")) &&
    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{2}, ta))), child_nm))) {
    return nullptr;
  } else {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), valtbl);
    const auto cb = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
    const auto ci = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve); });
    if (!(al_is_int(cb) && (cb >= int64_t{0}) && al_is_int(ci) && (ci >= int64_t{0}))) {
      return nullptr;
    } else {
      const auto cins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blks, cb)), ci);
      const auto cop = al_str(xa_air_inst_op(cins));
      const auto cas = xa_air_inst_args(cins);
      if (!((al_equal(cop, "l.gt") ||
          al_equal(cop, "l.ge") ||
          al_equal(cop, "l.eq") ||
          al_equal(cop, "l.lt") ||
          al_equal(cop, "l.le")) &&
        (xa_list_len(cas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")))) {
        return nullptr;
      } else {
        const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
        if (!(al_truthy(xa_air_opt_l_af_s60_p(k)) && (al_mod(k, int64_t{8}) == int64_t{0}))) {
          return nullptr;
        } else {
          const auto ve2 = xa_air_v_val_entry(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), valtbl);
          const auto b2 = al_if(al_is_null(ve2), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve2); });
          const auto i2 = al_if(al_is_null(ve2), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve2); });
          if (!(al_is_int(b2) && (b2 >= int64_t{0}) && al_is_int(i2) && (i2 >= int64_t{0}))) {
            return nullptr;
          } else {
            const auto bi = al_vec_ref(xa_air_blk_insts(al_vec_ref(blks, b2)), i2);
            const auto bas = xa_air_inst_args(bi);
            if (!(al_equal(al_str(xa_air_inst_op(bi)), "l.val.bits") &&
              al_is_pair(bas) &&
              al_eq(xa_air_v_op_tag(al_head(bas)), al_sym("var")))) {
              return nullptr;
            } else {
              const auto vn = xa_air_v_op_arg1(al_head(bas));
              const auto qk = al_div(k, int64_t{8});
              if (al_equal(cop, "l.gt")) {
                return al_list(al_sym("hi"), vn, qk);
              } else if (al_equal(cop, "l.ge")) {
                return al_list(al_sym("hi"), vn, (qk - int64_t{1}));
              } else if (al_equal(cop, "l.lt")) {
                return al_list(al_sym("lo"), vn, qk);
              } else if (al_equal(cop, "l.le")) {
                return al_list(al_sym("lo"), vn, (qk + int64_t{1}));
              } else if (al_equal(cop, "l.eq")) {
                const auto pr = xa_air_opt_kb_param_rng(xa_air_v_val_facts(vn, valtbl));
                if (al_is_pair(pr) && (al_head(pr) == qk)) {
                  return al_list(al_sym("lo"), vn, (qk + int64_t{1}));
                } else if (al_is_pair(pr) && (al_tail(pr) == qk)) {
                  return al_list(al_sym("hi"), vn, (qk - int64_t{1}));
                } else {
                  return nullptr;
                }
              } else {
                return nullptr;
              }
            }
          }
        }
      }
    }
  }
}

/// Walk up single-pred chain (up to `left` hops) from block `bid`, accumulating `(lo-m . hi-m)` dominating bounds.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_dom_hi_walk(auto bid, auto blks, auto upred, auto valtbl, auto left, auto bnds) {
  if ((left <= int64_t{0}) || (bid <= int64_t{0})) {
    return bnds;
  } else {
    const auto pb = al_get(upred, bid);
    if (al_is_null(pb) || (pb < int64_t{0})) {
      return bnds;
    } else {
      const auto h = xa_air_opt_l_sl_br_false_bnd(
        al_vec_ref(blks, pb),
        al_str(xa_air_blk_name(al_vec_ref(blks, bid))),
        blks,
        valtbl
      );
      const auto lo_m = al_head(bnds);
      const auto hi_m = al_tail(bnds);
      const auto bnds1 = [&]() -> AlVal {
        if (al_is_null(h)) {
          return bnds;
        } else if (al_eq(al_nth(int64_t{0}, h), al_sym("hi"))) {
          const auto old = al_get(hi_m, al_nth(int64_t{1}, h));
          return al_cons(lo_m, al_if((al_is_null(old) || (al_nth(int64_t{2}, h) < old)), [&]() { return al_put(hi_m, al_nth(int64_t{1}, h), al_nth(int64_t{2}, h)); }, [&]() { return hi_m; }));
        } else {
          const auto old = al_get(lo_m, al_nth(int64_t{1}, h));
          return al_cons(al_if((al_is_null(old) || (al_nth(int64_t{2}, h) > old)), [&]() { return al_put(lo_m, al_nth(int64_t{1}, h), al_nth(int64_t{2}, h)); }, [&]() { return lo_m; }), hi_m);
        }
      }();
      return xa_air_opt_l_sl_dom_hi_walk(pb, blks, upred, valtbl, al_fx_sub(left, int64_t{1}), bnds1);
    }
  }
}

/// Verify all instructions in `insts[i..n-1]` are safe `nogc` ALU/mem/FP ops (or optional mutual call to `mut-cal`).
/// Returns `(cons ok-p mut-callee-name-or-nil)` where `mut-callee` is `'none` (no calls), a string (1 target), or `'bad`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_mem_insts_ok_p(auto insts, auto i, auto n, auto allow_mut_p, auto mut_tgt) {
  if (i >= n) {
    return al_cons(true, mut_tgt);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    if (al_truthy(xa_air_opt_l_ic_op_ok_p(op)) || al_truthy(xa_air_opt_l_sl_mem_op_p(op))) {
      return xa_air_opt_l_sl_mem_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n, allow_mut_p, mut_tgt);
    } else if (al_truthy(allow_mut_p) &&
      (al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(xa_air_inst_args(ins))) {
      const auto cnm = xa_air_v_callee_name(xa_air_inst_args(ins));
      if (al_is_str(cnm) && (al_eq(mut_tgt, al_sym("none")) || al_equal(mut_tgt, cnm))) {
        return xa_air_opt_l_sl_mem_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n, allow_mut_p, cnm);
      } else {
        return al_cons(nullptr, al_sym("bad"));
      }
    } else {
      return al_cons(nullptr, al_sym("bad"));
    }
  }
}

/// Verify all blocks `bi..nb-1` of a loop candidate contain only allowed ops, safe param facts, and valid terms.
/// Returns `(cons ok-p mut-tgt)` (`'none` = 0 calls; string = tail-only mutual call target).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_loop_blks_ok_p(auto blks, auto bi, auto nb, auto tot, auto max_ins, auto allow_mem_p, auto mut_tgt) {
  if (bi >= nb) {
    return al_cons((tot <= max_ins), mut_tgt);
  } else {
    const auto blk = al_vec_ref(blks, bi);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto tm = xa_air_blk_term(blk);
    const auto top = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return "";
      } else {
        const auto o = xa_air_term_op(tm);
        if (al_is_str(o)) {
          return o;
        } else {
          return al_str(o);
        }
      }
    }();
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tok = al_or(
      (al_equal(top, "ret") && al_is_pair(targs) && al_is_null(al_tail(targs))),
      [&]() -> AlVal {
        return al_or(
          (al_equal(top, "jump") &&
            al_is_pair(targs) &&
            al_is_null(al_tail(targs)) &&
            al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref"))),
          [&]() -> AlVal {
            return al_or(
              (al_equal(top, "br") &&
                (xa_list_len(targs) == int64_t{3}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))),
              [&]() -> AlVal {
                return al_and(
                  allow_mem_p,
                  [&]() -> AlVal {
                    return al_or(
                      xa_air_opt_nonuser_trap_p(top, targs),
                      [&]() -> AlVal {
                        return al_equal(top, "unreachable");
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto ir = al_if(al_truthy(allow_mem_p), [&]() { return xa_air_opt_l_sl_mem_insts_ok_p(insts, int64_t{0}, ni, true, mut_tgt); }, [&]() { return al_cons(xa_air_opt_l_ic_arm_ok_p(insts, int64_t{0}, ni), al_sym("none")); });
    if (al_truthy(tok) &&
      al_truthy(al_head(ir)) &&
      al_truthy(xa_air_opt_l_sl_params_fix_only_p(xa_air_blk_params(blk))) &&
      al_truthy([&]() -> AlVal {
        const auto ba = xa_air_blk_attrs(blk);
        return (!(al_truthy(xa_air_opt_tags_has_p(ba, "handler")) ||
          al_truthy(xa_air_opt_tags_has_p(ba, "lv-wfh")) ||
          al_truthy(xa_air_opt_tags_has_p(ba, "lv-wdisp"))));
      }())) {
      return xa_air_opt_l_sl_loop_blks_ok_p(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        al_fx_add(tot, ni),
        max_ins,
        allow_mem_p,
        al_tail(ir)
      );
    } else {
      return al_cons(nullptr, al_sym("bad"));
    }
  }
}

/// Increment call-site count for `nm` in `cm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_cc_inc(auto cm, auto nm) {
  if (!al_is_str(nm)) {
    return cm;
  } else {
    const auto v = al_get(cm, nm);
    return al_put(cm, nm, al_if(al_is_null(v), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(v, int64_t{1}); }));
  }
}

/// Count direct calls across `insts[i..n-1]`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_cc_insts(auto insts, auto i, auto n, auto cm) {
  if (i >= n) {
    return cm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto cm1 = al_if((al_equal(op, "call") || al_equal(op, "call.u")), [&]() { return xa_air_opt_l_sl_cc_inc(cm, xa_air_v_callee_name(xa_air_inst_args(ins))); }, [&]() { return cm; });
    return xa_air_opt_l_sl_cc_insts(insts, al_fx_add(i, int64_t{1}), n, cm1);
  }
}

/// Count direct calls and tailcalls across `blks[b..nb-1]`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_cc_blks(auto blks, auto b, auto nb, auto cm) {
  if (b >= nb) {
    return cm;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto cm1 = xa_air_opt_l_sl_cc_insts(insts, int64_t{0}, al_len(insts), cm);
    const auto tm = xa_air_blk_term(blk);
    const auto top = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return "";
      } else {
        const auto o = xa_air_term_op(tm);
        if (al_is_str(o)) {
          return o;
        } else {
          return al_str(o);
        }
      }
    }();
    const auto cm2 = al_if((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")), [&]() { return xa_air_opt_l_sl_cc_inc(cm1, xa_air_v_callee_name(xa_air_term_args(tm))); }, [&]() { return cm1; });
    return xa_air_opt_l_sl_cc_blks(blks, al_fx_add(b, int64_t{1}), nb, cm2);
  }
}

/// Count total direct call/tailcall sites per callee across `fns`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_call_counts(auto fns, auto cm) {
  if (al_is_null(fns)) {
    return cm;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_air_opt_l_sl_call_counts(
      al_tail(fns),
      xa_air_opt_l_sl_cc_blks(blks, int64_t{0}, al_len(blks), cm)
    );
  }
}

/// True when `nm` ends in `"__pwf"` (PTW fast twin whose sole extra site is the wrapper tailcall).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_pwf_name_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) >= int64_t{5}) &&
    al_string_eq_at(nm, al_fx_sub(al_len(nm), int64_t{5}), "__pwf"));
}

/// Structural `nogc` proof for a function `fn` in mutual pair `{self-nm, partner-nm}`:
/// verifies every block contains zero allocations, zero GC runtime calls (only cold `rt_err_*`/`rt_prim_*` before
/// `unreachable`), and zero calls/tailcalls outside `{self-nm, partner-nm}`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_insts_nogc_p(auto insts, auto i, auto n, auto self_nm, auto partner_nm, auto term_unreach_p) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_truthy(xa_air_opt_l_ic_op_ok_p(op)) || al_truthy(xa_air_opt_l_sl_mem_op_p(op))) {
      return xa_air_opt_l_sl_insts_nogc_p(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        self_nm,
        partner_nm,
        term_unreach_p
      );
    } else if ((al_equal(op, "call") || al_equal(op, "call.u")) && al_is_pair(as)) {
      const auto cnm = xa_air_v_callee_name(as);
      if (al_is_str(cnm) && (al_equal(cnm, self_nm) || al_equal(cnm, partner_nm))) {
        return xa_air_opt_l_sl_insts_nogc_p(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          self_nm,
          partner_nm,
          term_unreach_p
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(term_unreach_p) &&
      al_equal(op, "call.rt") &&
      (al_fx_add(i, int64_t{1}) == n) &&
      al_is_pair(as)) {
      const auto rtn = xa_air_v_callee_name(as);
      return al_and(
        al_is_str(rtn),
        [&]() -> AlVal {
          return (al_string_eq_at(rtn, int64_t{0}, "rt_err_") ||
            al_string_eq_at(rtn, int64_t{0}, "rt_prim_"));
        }
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_sl_blks_nogc_p(auto blks, auto bi, auto nb, auto self_nm, auto partner_nm) {
  if (bi >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, bi);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tok = [&]() -> AlVal {
      if (al_equal(top, "ret") ||
        al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable")) {
        return true;
      } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) && al_is_pair(targs)) {
        const auto cnm = xa_air_v_callee_name(targs);
        return (al_is_str(cnm) && (al_equal(cnm, self_nm) || al_equal(cnm, partner_nm)));
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(tok) &&
      (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")))) &&
      al_truthy(xa_air_opt_l_sl_insts_nogc_p(
        insts,
        int64_t{0},
        al_len(insts),
        self_nm,
        partner_nm,
        al_equal(top, "unreachable")
      ))) {
      return xa_air_opt_l_sl_blks_nogc_p(blks, al_fx_add(bi, int64_t{1}), nb, self_nm, partner_nm);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_sl_fn_nogc_p(auto fn, auto self_nm, auto partner_nm) {
  const auto blks = xa_air_fn_blocks(fn);
  return xa_air_opt_l_sl_blks_nogc_p(blks, int64_t{0}, al_len(blks), self_nm, partner_nm);
}

/// Collect pure-scalar & structurally verified `nogc` memory-loop helpers for tail/single-site splicing.
/// Note: splicing clones the callee without deleting it; `pwf-twin-p` (`__pwf`, `cnt == 2`) keeps the wrapper's tailcall intact.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_loop_collect(auto fns, auto cc, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    const auto f = al_head(fns);
    const auto nm = al_str(xa_air_fn_name(f));
    const auto blks = xa_air_fn_blocks(f);
    const auto nb = al_len(blks);
    const auto at = xa_air_fn_attrs(f);
    const auto vt = xa_air_fn_valtbl(f);
    const auto cnt = [&]() -> AlVal {
      const auto v = al_get(cc, nm);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    const auto single_p = (cnt == int64_t{1});
    const auto pwf_twin_p = al_and(xa_air_opt_l_sl_pwf_name_p(nm), [&]() -> AlVal { return (cnt == int64_t{2}); });
    const auto mem_p = al_or(single_p, [&]() -> AlVal { return pwf_twin_p; });
    const auto max_b = [&]() -> AlVal {
      if (al_truthy(mem_p)) {
        return int64_t{20};
      } else {
        return int64_t{16};
      }
    }();
    const auto max_i = [&]() -> AlVal {
      if (al_truthy(mem_p)) {
        return int64_t{160};
      } else {
        return int64_t{140};
      }
    }();
    const auto bps = al_if((nb <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_sl_callee_bps(f); });
    const auto gp_m = al_if((nb >= int64_t{2}), [&]() { return xa_air_opt_l_sl_seed_param_fix(bps, AlMap{}); }, [&]() { return al_sym("reject"); });
    const auto br = [&]() -> AlVal {
      if ((nb >= int64_t{2}) &&
        (nb <= max_b) &&
        al_is_map(vt) &&
        (!(al_eq(gp_m, al_sym("reject")))) &&
        al_equal(xa_air_fn_caps(f), int64_t{0}) &&
        (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(f))) &&
        (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) &&
        al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(f), vt)) &&
        (xa_list_len(xa_air_fn_rets(f)) == int64_t{1})) {
        return xa_air_opt_l_sl_loop_blks_ok_p(
          blks,
          int64_t{0},
          nb,
          int64_t{0},
          max_i,
          mem_p,
          al_sym("none")
        );
      } else {
        return al_cons(nullptr, al_sym("bad"));
      }
    }();
    const auto ok = al_and(
      al_head(br),
      [&]() -> AlVal {
        return (al_eq(al_tail(br), al_sym("none")) ||
          (al_is_str(al_tail(br)) && (!(al_equal(al_tail(br), nm)))));
      }
    );
    return xa_air_opt_l_sl_loop_collect(
      al_tail(fns),
      cc,
      [&]() -> AlVal {
        if (al_truthy(ok)) {
          return al_put(m, nm, al_list(
            f,
            al_and(mem_p, [&]() -> AlVal { return al_eq(al_tail(br), al_sym("none")); }),
            bps,
            gp_m,
            al_tail(br)
          ));
        } else {
          return m;
        }
      }()
    );
  }
}

/// Prefix block-ref target names (with disjoint `"b_"` namespace) and SSA var names across an operand for loop splicing.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_ren_op(auto o, auto pfx) {
  const auto tg = xa_air_v_op_tag(o);
  if (al_eq(tg, al_sym("var"))) {
    return al_list(al_sym("var"), al_cat(pfx, xa_air_v_op_arg1(o)));
  } else if (al_eq(tg, al_sym("blk-ref"))) {
    return al_list(
      al_sym("blk-ref"),
      al_cat(pfx, al_cat("b_", al_nth(int64_t{1}, o))),
      xa_air_opt_l_sl_ren_ops(al_nth(int64_t{2}, o), pfx, nullptr)
    );
  } else {
    return o;
  }
}

/// Prefix all operands in `ops` with `pfx`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_ren_ops(auto ops, auto pfx, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_l_sl_ren_ops(
      al_tail(ops),
      pfx,
      al_cons(xa_air_opt_l_sl_ren_op(al_head(ops), pfx), acc)
    );
  }
}

/// Filter param facts keeping verified `"fix"`, `(len-is K)`, and `(kind T)` (dropping `(range ...)`).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_keep_facts(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    return xa_air_opt_l_sl_keep_facts(
      al_tail(fs),
      [&]() -> AlVal {
        if (al_equal(al_str(f), "fix") ||
          (al_is_pair(f) &&
            (al_equal(al_str(al_head(f)), "len-is") || al_equal(al_str(al_head(f)), "kind")))) {
          return al_cons(f, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Prefix all parameter names in `ps` with `pfx`, preserving only verified `"fix"` / `(len-is K)` / `(kind T)` facts.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_ren_params(auto ps, auto pfx, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto nnm = al_cat(pfx, xa_air_v_param_name(p));
    const auto ty = xa_air_v_param_type(p);
    const auto kfs = xa_air_opt_l_sl_keep_facts(xa_air_v_param_facts(p), nullptr);
    const auto np = al_if(al_is_null(kfs), [&]() { return al_list(nnm, ty); }, [&]() { return al_list(nnm, ty, kfs); });
    return xa_air_opt_l_sl_ren_params(al_tail(ps), pfx, al_cons(np, acc));
  }
}

/// Prefix every dst descriptor in `ds` (handles 0-dst stores, 1-dst ops, and 2-dst `l.*.ovf`).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_ren_dsts(auto ds, auto pfx, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    return xa_air_opt_l_sl_ren_dsts(
      al_tail(ds),
      pfx,
      al_cons(al_list(al_cat(pfx, xa_air_v_dst_name(d)), xa_air_v_dst_type(d)), acc)
    );
  }
}

/// Prefix dst names and operand names across `insts[i..n-1]`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_ren_insts(auto insts, auto i, auto n, auto pfx, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ndsts = xa_air_opt_l_sl_ren_dsts(xa_air_inst_dsts(ins), pfx, nullptr);
    const auto nins = xa_air_mk_inst(
      ndsts,
      xa_air_inst_op(ins),
      xa_air_opt_l_sl_ren_ops(xa_air_inst_args(ins), pfx, nullptr),
      xa_air_inst_facts(ins),
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
    return xa_air_opt_l_sl_ren_insts(insts, al_fx_add(i, int64_t{1}), n, pfx, al_cons(nins, acc));
  }
}

/// Clone callee blocks `bi..nb-1` with prefix `pfx` and IDs from `next-id`; if `ret-cont` is non-nil, rewrite `ret v` -> `jump ret-cont v`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_clone_loop_blks(auto cblks, auto bi, auto nb, auto pfx, auto fn_ps, auto ret_cont, auto next_id, auto acc) {
  if (bi >= nb) {
    return al_reverse(acc);
  } else {
    const auto b = al_vec_ref(cblks, bi);
    const auto bps0 = al_if(((bi == int64_t{0}) && al_is_null(xa_air_blk_params(b))), [&]() { return fn_ps; }, [&]() { return xa_air_blk_params(b); });
    const auto nbps = xa_air_opt_l_sl_ren_params(bps0, pfx, nullptr);
    const auto ninsts = xa_air_opt_l_sl_ren_insts(
      xa_air_blk_insts(b),
      int64_t{0},
      al_len(xa_air_blk_insts(b)),
      pfx,
      nullptr
    );
    const auto tm = xa_air_blk_term(b);
    const auto top0 = xa_air_term_op(tm);
    const auto top = al_if(al_is_str(top0), [&]() { return top0; }, [&]() { return al_str(top0); });
    const auto rargs = xa_air_opt_l_sl_ren_ops(xa_air_term_args(tm), pfx, nullptr);
    const auto ntm = [&]() -> AlVal {
      if (al_is_str(ret_cont) && al_equal(top, "ret")) {
        return xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), ret_cont, rargs)),
          xa_air_term_src(tm),
          nullptr
        );
      } else {
        return xa_air_mk_term(top0, rargs, xa_air_term_src(tm), xa_air_term_attrs(tm));
      }
    }();
    const auto nb1 = xa_air_mk_blk(
      next_id,
      al_cat(pfx, al_cat("b_", xa_air_blk_name(b))),
      nbps,
      ninsts,
      ntm,
      xa_air_blk_attrs(b)
    );
    return xa_air_opt_l_sl_clone_loop_blks(
      cblks,
      al_fx_add(bi, int64_t{1}),
      nb,
      pfx,
      fn_ps,
      ret_cont,
      al_fx_add(next_id, int64_t{1}),
      al_cons(nb1, acc)
    );
  }
}

/// Copy slice `insts[i..end-1]` into a vector.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_slice_insts(auto insts, auto i, auto end, auto acc) {
  if (i >= end) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_opt_l_sl_slice_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      end,
      al_cons(al_vec_ref(insts, i), acc)
    );
  }
}

/// True when any instruction in `insts[i..n-1]` opens/closes a catch/arena region or is an `h.case`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_insts_region_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = xa_air_inst_op(al_vec_ref(insts, i));
    const auto s = al_if(al_is_str(o), [&]() { return o; }, [&]() { return al_str(o); });
    return (al_equal(s, "h.case") ||
      al_string_eq_at(s, int64_t{0}, "h.catch") ||
      al_string_eq_at(s, int64_t{0}, "h.arena"));
  }())) {
    return true;
  } else {
    return xa_air_opt_l_sl_insts_region_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when any block in `blks[b..nb-1]` contains a catch/arena region or `h.case` instruction.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_has_region_p(auto blks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    if (al_truthy(xa_air_opt_l_sl_insts_region_p(insts, int64_t{0}, al_len(insts)))) {
      return true;
    } else {
      return xa_air_opt_l_sl_has_region_p(blks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Return entry block parameters of `callee`, falling back to function-level parameters when entry block omits them.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_callee_bps(auto callee) {
  const auto ep = xa_air_blk_params(al_at_c<0>(xa_air_fn_blocks(callee)));
  if (al_is_null(ep)) {
    return xa_air_fn_params(callee);
  } else {
    return ep;
  }
}

/// Verify every `ret` operand across `cblks[bi..cnb-1]` covers `need` facts after `ren-params` cloning.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_loop_rets_ok_p(auto cblks, auto bi, auto cnb, auto callee_vt, auto need) {
  if (al_is_null(need) || (bi >= cnb)) {
    return true;
  } else {
    const auto rv = xa_air_opt_l_ic_ret1(al_vec_ref(cblks, bi));
    if (al_is_null(rv)) {
      return xa_air_opt_l_sl_loop_rets_ok_p(cblks, al_fx_add(bi, int64_t{1}), cnb, callee_vt, need);
    } else if (al_eq(xa_air_v_op_tag(rv), al_sym("var"))) {
      const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(rv), callee_vt);
      const auto fs = al_if(al_is_null(ve), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, ve); });
      const auto idx = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve); });
      const auto pfs = al_if((al_is_int(idx) && (idx >= int64_t{0})), [&]() { return fs; }, [&]() { return xa_air_opt_l_sl_keep_facts(fs, nullptr); });
      if (al_truthy(xa_air_opt_licm_facts_sub_p(need, pfs))) {
        return xa_air_opt_l_sl_loop_rets_ok_p(cblks, al_fx_add(bi, int64_t{1}), cnb, callee_vt, need);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Find the first non-tail `(call (sym single-site-loop) ...)` in `insts[i..n-1]`; returns `(list i callee dst args facts)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_find_nt_loop(auto insts, auto i, auto n, auto lcands, auto self_nm, auto caller_vt, auto caller_blks, auto caller_fm, auto dom_hi) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_is_pair(args) &&
      al_truthy(xa_air_opt_l_sl_call_attrs_ok_p(ins, caller_vt))) {
      const auto cnm = xa_air_v_callee_name(args);
      const auto ent = al_if((al_is_str(cnm) && (!(al_equal(cnm, self_nm)))), [&]() { return al_get(lcands, cnm); }, [&]() { return nullptr; });
      const auto d0 = al_head(dsts);
      if (al_is_pair(ent) &&
        (!(al_is_null(al_nth(int64_t{1}, ent)))) &&
        al_truthy([&]() -> AlVal {
          const auto cfn = al_nth(int64_t{0}, ent);
          const auto bps = al_nth(int64_t{2}, ent);
          const auto gp_m = al_nth(int64_t{3}, ent);
          const auto cblks = xa_air_fn_blocks(cfn);
          return al_and(
            (xa_list_len(al_tail(args)) == xa_list_len(bps)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(xa_air_v_dst_type(d0)), al_str(al_head(xa_air_fn_rets(cfn)))),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_l_sl_args_ty_ok_p(bps, al_tail(args), caller_vt),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_l_sl_args_fix_p(bps, al_tail(args), gp_m, caller_vt, caller_fm),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_opt_l_sl_args_facts_ok_dh(
                              al_tail(args),
                              bps,
                              caller_vt,
                              caller_blks,
                              caller_fm,
                              dom_hi
                            ),
                            [&]() -> AlVal {
                              return xa_air_opt_l_sl_loop_rets_ok_p(
                                cblks,
                                int64_t{0},
                                al_len(cblks),
                                xa_air_fn_valtbl(cfn),
                                xa_air_inst_facts(ins)
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }())) {
        return al_list(i, al_nth(int64_t{0}, ent), d0, al_tail(args), xa_air_inst_facts(ins));
      } else {
        return xa_air_opt_l_sl_find_nt_loop(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          lcands,
          self_nm,
          caller_vt,
          caller_blks,
          caller_fm,
          dom_hi
        );
      }
    } else {
      return xa_air_opt_l_sl_find_nt_loop(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        lcands,
        self_nm,
        caller_vt,
        caller_blks,
        caller_fm,
        dom_hi
      );
    }
  }
}

/// Merge effects of all spliced cyclic callees in `cfns` onto `fn` (including `div` bit 64 unless `fn` is `total`).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_merge_effs(auto fn, auto cfns) {
  if (al_is_null(cfns)) {
    return fn;
  } else {
    return xa_air_opt_l_sl_merge_effs(xa_air_opt_ll_merge_eff(fn, al_head(cfns)), al_tail(cfns));
  }
}

/// Splice pure-scalar / single-site `nogc` memory-loop tailcalls and non-tail loop calls into `fn`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_tail_loop_fn(auto fn, auto lcands) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if ((!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt")))) ||
    al_truthy(xa_air_ipa_top_init_p(fn)) ||
    (!al_is_map(xa_air_fn_valtbl(fn))) ||
    (!al_is_map(xa_air_fn_blkidx(fn))) ||
    (nb > int64_t{56}) ||
    al_truthy(xa_air_opt_has_handler_p(blks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_l_sl_has_region_p(blks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto self_nm = al_str(xa_air_fn_name(fn));
    const auto caller_vt = xa_air_fn_valtbl(fn);
    const auto caller_bi = xa_air_fn_blkidx(fn);
    const auto caller_fm = xa_air_opt_l_sl_caller_fix_map(fn, blks, nb);
    const auto upred = xa_air_opt_l_sl_uniq_preds(blks, int64_t{0}, nb, caller_bi, AlMap{});
    const auto rets = xa_air_fn_rets(fn);
    const auto cret = al_if((al_is_pair(rets) && al_is_null(al_tail(rets))), [&]() { return al_str(al_head(rets)); }, [&]() { return nullptr; });
    const auto pfx0 = xa_air_opt_l_sl_fresh_pfx(
      "_lp",
      al_map_keys(caller_vt),
      al_map_keys(caller_bi),
      int64_t{0}
    );
    const auto r = xa_air_opt_l_sl_tl_scan(
      fn,
      blks,
      int64_t{0},
      nb,
      lcands,
      self_nm,
      caller_vt,
      caller_fm,
      upred,
      cret,
      pfx0,
      nb,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    if (al_is_null(al_nth(int64_t{2}, r))) {
      return fn;
    } else {
      const auto all_b = xa_air_list_to_vec(xa_append_fast(al_reverse(al_nth(int64_t{0}, r)), al_nth(int64_t{1}, r)));
      const auto fn1 = xa_air_opt_l_sl_merge_effs(xa_air_opt_rebuild_fn(fn, all_b), al_nth(int64_t{2}, r));
      const auto fn2 = xa_air_opt_l_fn_core(fn1);
      const auto fn3 = al_if(al_truthy(al_nth(int64_t{3}, r)), [&]() { return fn2; }, [&]() { return xa_air_opt_licm_fn(fn2); });
      return xa_air_opt_unbox_tag_iv_fn(xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_alg_fold_fn(fn3)));
    }
  }
}

/// Scan blocks `b..nb-1` for single-site non-tail loop calls or plain/mutual tailcall loops; returns `(list upd-rev app-fwd cfns has-mut-call)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_tl_scan(auto caller_fn, auto blks, auto b, auto nb, auto lcands, auto self_nm, auto caller_vt, auto caller_fm, auto upred, auto cret, auto pfx0, auto next_id, auto cnt, auto bacc, auto app_acc, auto cfns, auto has_mut) {
  if (b >= nb) {
    return al_list(bacc, app_acc, cfns, has_mut);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto dom_hi = xa_air_opt_l_sl_dom_hi_walk(
      b,
      blks,
      upred,
      caller_vt,
      int64_t{4},
      al_cons(AlMap{}, AlMap{})
    );
    const auto nt = [&]() -> AlVal {
      if (next_id < int64_t{60}) {
        return xa_air_opt_l_sl_find_nt_loop(
          insts,
          int64_t{0},
          ni,
          lcands,
          self_nm,
          caller_vt,
          blks,
          caller_fm,
          dom_hi
        );
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(nt)) {
      const auto ci = al_nth(int64_t{0}, nt);
      const auto callee = al_nth(int64_t{1}, nt);
      const auto d0 = al_nth(int64_t{2}, nt);
      const auto cargs = al_nth(int64_t{3}, nt);
      const auto dfacts = al_nth(int64_t{4}, nt);
      const auto cblks = xa_air_fn_blocks(callee);
      const auto cnb = al_len(cblks);
      const auto pfx = al_cat(pfx0, al_cat(al_str(cnt), "_"));
      const auto cont_nm = al_cat(pfx, "_cont");
      const auto cloned = xa_air_opt_l_sl_clone_loop_blks(
        cblks,
        int64_t{0},
        cnb,
        pfx,
        xa_air_fn_params(callee),
        cont_nm,
        next_id,
        nullptr
      );
      const auto b0_nm = al_cat(pfx, al_cat("b_", xa_air_blk_name(al_at_c<0>(cblks))));
      const auto b_pre = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_opt_l_sl_slice_insts(insts, int64_t{0}, ci, nullptr),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), b0_nm, cargs)),
          nullptr,
          nullptr
        ),
        xa_air_blk_attrs(blk)
      );
      const auto cparam = al_if(al_is_null(dfacts), [&]() { return al_list(xa_air_v_dst_name(d0), xa_air_v_dst_type(d0)); }, [&]() { return al_list(xa_air_v_dst_name(d0), xa_air_v_dst_type(d0), dfacts); });
      const auto b_cont = xa_air_mk_blk(
        al_fx_add(next_id, cnb),
        cont_nm,
        al_list(cparam),
        xa_air_opt_l_sl_slice_insts(insts, al_fx_add(ci, int64_t{1}), ni, nullptr),
        xa_air_blk_term(blk),
        nullptr
      );
      return xa_air_opt_l_sl_tl_scan(
        caller_fn,
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        lcands,
        self_nm,
        caller_vt,
        caller_fm,
        upred,
        cret,
        pfx0,
        al_fx_add(al_fx_add(next_id, cnb), int64_t{1}),
        al_fx_add(cnt, int64_t{1}),
        al_cons(b_pre, bacc),
        xa_append_fast(app_acc, xa_append_fast(cloned, al_list(b_cont))),
        al_cons(callee, cfns),
        has_mut
      );
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto top = [&]() -> AlVal {
        if (al_is_null(tm)) {
          return "";
        } else {
          const auto o = xa_air_term_op(tm);
          if (al_is_str(o)) {
            return o;
          } else {
            return al_str(o);
          }
        }
      }();
      const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      const auto cal_nm = [&]() -> AlVal {
        if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
          al_is_null(xa_air_term_attrs(tm)) &&
          al_is_pair(targs) &&
          al_is_str(cret)) {
          return xa_air_v_callee_name(targs);
        } else {
          return nullptr;
        }
      }();
      const auto ent = al_if((al_is_str(cal_nm) && (!(al_equal(cal_nm, self_nm))) && (next_id < int64_t{60})), [&]() { return al_get(lcands, cal_nm); }, [&]() { return nullptr; });
      const auto callee = al_if(al_is_pair(ent), [&]() { return al_nth(int64_t{0}, ent); }, [&]() { return nullptr; });
      const auto bps = al_if(al_is_pair(ent), [&]() { return al_nth(int64_t{2}, ent); }, [&]() { return nullptr; });
      const auto gp_m = al_if(al_is_pair(ent), [&]() { return al_nth(int64_t{3}, ent); }, [&]() { return nullptr; });
      const auto mut_tgt = al_if(al_is_pair(ent), [&]() { return al_nth(int64_t{4}, ent); }, [&]() { return al_sym("bad"); });
      const auto mut_ok = al_or(
        al_eq(mut_tgt, al_sym("none")),
        [&]() -> AlVal {
          return al_and(
            al_equal(mut_tgt, self_nm),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_l_sl_fn_nogc_p(caller_fn, self_nm, cal_nm),
                [&]() -> AlVal {
                  return xa_air_opt_l_sl_fn_nogc_p(callee, cal_nm, self_nm);
                }
              );
            }
          );
        }
      );
      if ((!al_is_null(callee)) &&
        al_truthy(mut_ok) &&
        (xa_list_len(al_tail(targs)) == xa_list_len(bps)) &&
        al_equal(cret, al_str(al_head(xa_air_fn_rets(callee)))) &&
        al_truthy(xa_air_opt_l_sl_args_ty_ok_p(bps, al_tail(targs), caller_vt)) &&
        al_truthy(xa_air_opt_l_sl_args_fix_p(bps, al_tail(targs), gp_m, caller_vt, caller_fm)) &&
        al_truthy(xa_air_opt_l_sl_args_facts_ok_dh(
          al_tail(targs),
          bps,
          caller_vt,
          blks,
          caller_fm,
          dom_hi
        ))) {
        const auto cblks = xa_air_fn_blocks(callee);
        const auto cnb = al_len(cblks);
        const auto pfx = al_cat(pfx0, al_cat(al_str(cnt), "_"));
        const auto cloned = xa_air_opt_l_sl_clone_loop_blks(
          cblks,
          int64_t{0},
          cnb,
          pfx,
          xa_air_fn_params(callee),
          nullptr,
          next_id,
          nullptr
        );
        const auto b0_nm = al_cat(pfx, al_cat("b_", xa_air_blk_name(al_at_c<0>(cblks))));
        const auto nblk = xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          insts,
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), b0_nm, al_tail(targs))),
            xa_air_term_src(tm),
            nullptr
          ),
          xa_air_blk_attrs(blk)
        );
        return xa_air_opt_l_sl_tl_scan(
          caller_fn,
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          lcands,
          self_nm,
          caller_vt,
          caller_fm,
          upred,
          cret,
          pfx0,
          al_fx_add(next_id, cnb),
          al_fx_add(cnt, int64_t{1}),
          al_cons(nblk, bacc),
          xa_append_fast(app_acc, cloned),
          al_cons(callee, cfns),
          al_or(has_mut, [&]() -> AlVal { return (!(al_eq(mut_tgt, al_sym("none")))); })
        );
      } else {
        return xa_air_opt_l_sl_tl_scan(
          caller_fn,
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          lcands,
          self_nm,
          caller_vt,
          caller_fm,
          upred,
          cret,
          pfx0,
          next_id,
          cnt,
          al_cons(blk, bacc),
          app_acc,
          cfns,
          has_mut
        );
      }
    }
  }
}

/// One sweep of loop splicing across `fns`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_tl_sweep(auto fns, auto lcands, auto acc, auto chg) {
  if (al_is_null(fns)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto f0 = al_head(fns);
    const auto f1 = xa_air_opt_l_sl_tail_loop_fn(f0, lcands);
    return xa_air_opt_l_sl_tl_sweep(
      al_tail(fns),
      lcands,
      al_cons(f1, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(f1, f0))); })
    );
  }
}

/// Bounded loop splice fixpoint (up to `rem` sweeps so nested pure loops collapse into their entry export).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_tl_iter(auto fns, auto rem) {
  if (rem <= int64_t{0}) {
    return fns;
  } else {
    const auto cc = xa_air_opt_l_sl_call_counts(fns, AlMap{});
    const auto lc = xa_air_opt_l_sl_loop_collect(fns, cc, AlMap{});
    if (al_len(lc) == int64_t{0}) {
      return fns;
    } else {
      const auto r = xa_air_opt_l_sl_tl_sweep(fns, lc, nullptr, nullptr);
      if (al_is_null(al_tail(r))) {
        return al_head(r);
      } else {
        return xa_air_opt_l_sl_tl_iter(al_head(r), al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

/// Bounded straight-line inlining fixpoint (up to `rem` sweeps so 3-4 level pure-ALU helper chains collapse completely).
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_mod_iter(auto fns, auto rem) {
  if (rem <= int64_t{0}) {
    return fns;
  } else {
    const auto cands = xa_air_opt_l_sl_collect(fns, AlMap{});
    if (al_len(cands) == int64_t{0}) {
      return fns;
    } else {
      const auto s = xa_air_opt_l_sl_mod_sweep(fns, cands, nullptr, nullptr);
      if (al_is_null(al_tail(s))) {
        return al_head(s);
      } else {
        return xa_air_opt_l_sl_mod_iter(al_head(s), al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

/// Post-PTW/loop-versioning/splice algebraic fold + unbox-tag-iv pass over `fns`.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_post_alg(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto f0 = al_head(fns);
    const auto f1 = xa_air_opt_l_alg_fold_fn(f0);
    const auto f2 = xa_air_opt_unbox_tag_iv_fn(f1);
    const auto f3 = al_if(al_eq(f2, f1), [&]() { return f2; }, [&]() { return xa_air_opt_l_alg_fold_fn(f2); });
    return xa_air_opt_l_sl_post_alg(al_tail(fns), al_cons(f3, acc));
  }
}

/// Pre-splice tagged-IV unboxing pass over `fns` so loop callees unbox while retaining IPA `(range ...)` facts.
// local
[[nodiscard]] AlVal xa_air_opt_l_sl_pre_uiv(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_l_sl_pre_uiv(
      al_tail(fns),
      al_cons(xa_air_opt_unbox_tag_iv_fn(al_head(fns)), acc)
    );
  }
}

/// Module pass: inline pure-ALU straight-line helpers, pre-unbox tagged IVs, splice loops, and run post-LV/PTW algebraic folds.
[[nodiscard]] AlVal xa_air_opt_l_inline_straight_mod(auto fns) {
  return xa_air_opt_l_sl_post_alg(
    xa_air_opt_l_sl_tl_iter(
      xa_air_opt_l_sl_pre_uiv(xa_air_opt_l_sl_mod_iter(fns, int64_t{4}), nullptr),
      int64_t{4}
    ),
    nullptr
  );
}

/// Whitelist of pure, trap-free, cheap scalar ALU opcodes safe to speculate across a branch into `l.select`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_op_ok_p(auto op) {
  return (al_equal(op, "h.const") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "l.select") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.neg") ||
    al_equal(op, "l.not") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.trunc"));
}

/// Scalar value types accepted by `l.select` across x86-64, AArch64, and Wasm32 backends.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_sel_ty_p(auto ty) {
  const auto ts = al_if(al_is_str(ty), [&]() { return ty; }, [&]() { return al_str(ty); });
  return (al_equal(ts, "i64") ||
    al_equal(ts, "i32") ||
    al_equal(ts, "i16") ||
    al_equal(ts, "i8") ||
    al_equal(ts, "b1") ||
    al_equal(ts, "val") ||
    al_equal(ts, "ptr") ||
    al_equal(ts, "f64") ||
    al_equal(ts, "f32"));
}

/// True when `op` is an integer comparison whose output fuses with an immediately following `l.select`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_cmp_op_p(auto op) {
  return (al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge"));
}

/// Verify all instructions `i..n-1` of a candidate arm are pure, single-dst, trap-free scalar ALU ops.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_arm_ok_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)))) {
      return nullptr;
    } else if (!al_truthy(xa_air_opt_l_ic_op_ok_p(op))) {
      return nullptr;
    } else if (al_equal(op, "h.const")) {
      const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      if (al_is_pair(a0) &&
        (al_eq(al_head(a0), al_sym("imm-i")) ||
          al_eq(al_head(a0), al_sym("imm-nil")) ||
          al_eq(al_head(a0), al_sym("imm-t")))) {
        return xa_air_opt_l_ic_arm_ok_p(insts, al_fx_add(i, int64_t{1}), n);
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "l.shl") || al_equal(op, "l.shr") || al_equal(op, "l.sar")) {
      const auto a1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
      if (al_is_pair(a1) &&
        al_eq(al_head(a1), al_sym("imm-i")) &&
        al_truthy(xa_air_opt_l_dm_fx_p(al_nth(int64_t{1}, a1))) &&
        (al_nth(int64_t{1}, a1) >= int64_t{0}) &&
        (al_nth(int64_t{1}, a1) < int64_t{64})) {
        return xa_air_opt_l_ic_arm_ok_p(insts, al_fx_add(i, int64_t{1}), n);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_l_ic_arm_ok_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Strip branch-predicated facts/attrs from hoisted instructions (except unconditional `h.const` facts).
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_strip_inst(auto ins) {
  const auto op0 = xa_air_inst_op(ins);
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  if (al_equal(op, "h.const")) {
    return ins;
  } else {
    return xa_air_mk_inst(
      xa_air_inst_dsts(ins),
      op0,
      xa_air_inst_args(ins),
      nullptr,
      xa_air_inst_src(ins),
      nullptr
    );
  }
}

/// True when any operand in `ops` is `(var nm)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_ops_use_p(auto ops, auto nm) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), nm)) {
    return true;
  } else {
    return xa_air_opt_l_ic_ops_use_p(al_tail(ops), nm);
  }
}

/// True when any instruction in `insts[i..n-1]` uses `(var nm)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_vec_uses_p(auto insts, auto i, auto n, auto nm) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_l_ic_ops_use_p(xa_air_inst_args(al_vec_ref(insts, i)), nm))) {
    return true;
  } else {
    return xa_air_opt_l_ic_vec_uses_p(insts, al_fx_add(i, int64_t{1}), n, nm);
  }
}

/// Collect single-dst type bindings from an arm instruction vector into `tm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_arm_types(auto insts, auto i, auto n, auto tm) {
  if (i >= n) {
    return tm;
  } else {
    const auto d0 = al_head(xa_air_inst_dsts(al_vec_ref(insts, i)));
    return xa_air_opt_l_ic_arm_types(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(tm, xa_air_v_dst_name(d0), al_str(xa_air_v_dst_type(d0)))
    );
  }
}

/// Resolve type string of `'var` operand `opnd` from `valtbl` or hoisted-arm type map `tm`, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_var_ty(auto opnd, auto valtbl, auto tm) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto nm = xa_air_v_op_arg1(opnd);
    const auto t0 = al_get(tm, nm);
    if (al_is_str(t0)) {
      return t0;
    } else {
      const auto ty = xa_air_v_op_type(opnd, valtbl);
      if (al_is_null(ty)) {
        return nullptr;
      } else if (al_is_str(ty)) {
        return ty;
      } else {
        return al_str(ty);
      }
    }
  }
}

/// First fresh SSA name `ic_s_<n>` absent from `valtbl`, `blkidx`, and `used`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_fresh(auto n, auto valtbl, auto blkidx, auto used) {
  const auto nm = al_cat("ic_s_", al_str(n));
  if ((!(al_is_null(al_get(valtbl, nm)))) ||
    (!(al_is_null(al_get(blkidx, nm)))) ||
    al_has(used, nm)) {
    return xa_air_opt_l_ic_fresh(al_fx_add(n, int64_t{1}), valtbl, blkidx, used);
  } else {
    return al_cons(nm, al_fx_add(n, int64_t{1}));
  }
}

/// True when `opnd` is proven `fix` in `valtbl` or `fm` (from `l.fix.word` / integer `h.const`).
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_fix_p(auto opnd, auto valtbl, auto fm) {
  return al_and(
    al_eq(xa_air_v_op_tag(opnd), al_sym("var")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto nm = xa_air_v_op_arg1(opnd);
        return al_or(
          al_has(fm, nm),
          [&]() -> AlVal {
            return xa_air_v_has_fact_p(xa_air_v_val_facts(nm, valtbl), "fix");
          }
        );
      }();
    }
  );
}

/// Collect proven-`fix` dst names from pure arm instructions `i..n-1` into `fm`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_arm_fix(auto insts, auto i, auto n, auto valtbl, auto fm) {
  if (i >= n) {
    return fm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dnm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
    const auto args = xa_air_inst_args(ins);
    const auto is_fx = al_or(
      al_equal(op, "l.fix.word"),
      [&]() -> AlVal {
        return al_or(
          al_and(
            al_equal(op, "h.const"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(args),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")),
                    [&]() -> AlVal {
                      return xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(args)));
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(
              al_equal(op, "l.select"),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(args),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_tail(args)),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(al_tail(al_tail(args))),
                          [&]() -> AlVal {
                            return al_and(
                              xa_air_opt_l_ic_fix_p(al_nth(int64_t{1}, args), valtbl, fm),
                              [&]() -> AlVal {
                                return xa_air_opt_l_ic_fix_p(al_nth(int64_t{2}, args), valtbl, fm);
                              }
                            );
                          }
                        );
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_opt_l_ic_arm_fix(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      al_if(al_truthy(is_fx), [&]() { return al_put(fm, dnm, true); }, [&]() { return fm; })
    );
  }
}

/// Build select instructions and final arg list for join parameters `jps`, true-args `tas`, false-args `fas`.
/// Returns `(list sel-insts-fwd final-args next-n used1)` or nil if any operand pair is incompatible.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_build_sels(auto c_op, auto jps, auto tas, auto fas, auto src, auto valtbl, auto blkidx, auto tm, auto fm, auto n, auto used, auto sels, auto args) {
  if (al_is_null(jps)) {
    return al_list(al_reverse(sels), al_reverse(args), n, used);
  } else if (al_is_null(tas) || al_is_null(fas)) {
    return nullptr;
  } else {
    const auto ta = al_head(tas);
    const auto fa = al_head(fas);
    const auto pty = al_if(al_is_str(al_head(jps)), [&]() { return al_head(jps); }, [&]() { return al_str(xa_air_v_param_type(al_head(jps))); });
    if (al_equal(ta, fa)) {
      return xa_air_opt_l_ic_build_sels(
        c_op,
        al_tail(jps),
        al_tail(tas),
        al_tail(fas),
        src,
        valtbl,
        blkidx,
        tm,
        fm,
        n,
        used,
        sels,
        al_cons(ta, args)
      );
    } else {
      const auto tt = xa_air_opt_l_ic_var_ty(ta, valtbl, tm);
      const auto ft = xa_air_opt_l_ic_var_ty(fa, valtbl, tm);
      if (al_is_str(tt) &&
        al_is_str(ft) &&
        al_equal(tt, pty) &&
        al_equal(ft, pty) &&
        al_truthy(xa_air_opt_l_ic_sel_ty_p(pty))) {
        const auto fr = xa_air_opt_l_ic_fresh(n, valtbl, blkidx, used);
        const auto snm = al_head(fr);
        const auto fcts = [&]() -> AlVal {
          if (al_equal(pty, "val") &&
            al_truthy(xa_air_opt_l_ic_fix_p(ta, valtbl, fm)) &&
            al_truthy(xa_air_opt_l_ic_fix_p(fa, valtbl, fm))) {
            return al_list("fix");
          } else {
            return nullptr;
          }
        }();
        const auto si = xa_air_mk_inst(
          al_list(al_list(snm, pty)),
          "l.select",
          al_list(c_op, ta, fa),
          fcts,
          src,
          nullptr
        );
        return xa_air_opt_l_ic_build_sels(
          c_op,
          al_tail(jps),
          al_tail(tas),
          al_tail(fas),
          src,
          valtbl,
          blkidx,
          tm,
          al_if(al_is_pair(fcts), [&]() { return al_put(fm, snm, true); }, [&]() { return fm; }),
          al_tail(fr),
          al_put(used, snm, true),
          al_cons(si, sels),
          al_cons(al_list(al_sym("var"), snm), args)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Append stripped instructions from `vec[i..n-1]` onto reversed accumulator `acc`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_push_arm(auto v, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_l_ic_push_arm(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_air_opt_l_ic_strip_inst(al_vec_ref(v, i)), acc)
    );
  }
}

/// Push list `xs` in order onto reversed accumulator `acc`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_push_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_opt_l_ic_push_list(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Push vector slice `v[i..n-1]` verbatim onto reversed accumulator `acc`.
[[nodiscard]] AlVal xa_air_opt_l_ic_push_vec(auto v, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_l_ic_push_vec(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), acc));
  }
}

/// Combine `p-insts` with hoisted `t-insts`/`e-insts` and `sel-insts`, placing arms before a trailing `c = l.<cmp>`
/// when neither arm references `c` so backends fuse `cmp` + `cmovcc`/`csel` directly.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_splice_insts(auto p_insts, auto c_name, auto t_insts, auto e_insts, auto sel_insts) {
  const auto np = al_len(p_insts);
  const auto nt = (al_is_null(t_insts) ? int64_t{0} : al_len(t_insts));
  const auto ne = (al_is_null(e_insts) ? int64_t{0} : al_len(e_insts));
  const auto last_i = al_if((np > int64_t{0}), [&]() { return al_vec_ref(p_insts, al_fx_sub(np, int64_t{1})); }, [&]() { return nullptr; });
  const auto l_dsts = al_if(al_is_null(last_i), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(last_i); });
  const auto l_op = [&]() -> AlVal {
    if (al_is_null(last_i)) {
      return "";
    } else {
      const auto o = xa_air_inst_op(last_i);
      if (al_is_str(o)) {
        return o;
      } else {
        return al_str(o);
      }
    }
  }();
  const auto hoist_before_cmp = al_and(
    (np > int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(l_dsts),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(l_dsts)),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_v_dst_name(al_head(l_dsts)), c_name),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_l_ic_cmp_op_p(l_op),
                    [&]() -> AlVal {
                      return (((nt == int64_t{0}) ||
                          (!(al_truthy(xa_air_opt_l_ic_vec_uses_p(t_insts, int64_t{0}, nt, c_name))))) &&
                        ((ne == int64_t{0}) ||
                          (!(al_truthy(xa_air_opt_l_ic_vec_uses_p(e_insts, int64_t{0}, ne, c_name))))));
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  if (al_truthy(hoist_before_cmp)) {
    const auto a0 = xa_air_opt_l_ic_push_vec(p_insts, int64_t{0}, al_fx_sub(np, int64_t{1}), nullptr);
    const auto a1 = al_if((nt == int64_t{0}), [&]() { return a0; }, [&]() { return xa_air_opt_l_ic_push_arm(t_insts, int64_t{0}, nt, a0); });
    [[maybe_unused]] const auto _x_th_1 = al_if((ne == int64_t{0}), [&]() { return a1; }, [&]() { return xa_air_opt_l_ic_push_arm(e_insts, int64_t{0}, ne, a1); });
    [[maybe_unused]] const auto _x_th_2 = al_cons(last_i, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_opt_l_ic_push_list(sel_insts, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_reverse(_x_th_3);
    return xa_air_list_to_vec(_x_th_4);
  } else {
    const auto a0 = xa_air_opt_l_ic_push_vec(p_insts, int64_t{0}, np, nullptr);
    const auto a1 = al_if((nt == int64_t{0}), [&]() { return a0; }, [&]() { return xa_air_opt_l_ic_push_arm(t_insts, int64_t{0}, nt, a0); });
    [[maybe_unused]] const auto _x_th_1 = al_if((ne == int64_t{0}), [&]() { return a1; }, [&]() { return xa_air_opt_l_ic_push_arm(e_insts, int64_t{0}, ne, a1); });
    [[maybe_unused]] const auto _x_th_2 = xa_air_opt_l_ic_push_list(sel_insts, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_reverse(_x_th_2);
    return xa_air_list_to_vec(_x_th_3);
  }
}

/// True when block `blk` (id `bid`) is a valid single-predecessor pure-ALU arm (`<= 5` insts, no params/attrs).
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_valid_arm_p(auto blk, auto bid, auto p_id, auto ic, auto dead, auto mod_m) {
  return al_and(
    (!(bid == p_id)),
    [&]() -> AlVal {
      return al_and(
        (!(bid == int64_t{0})),
        [&]() -> AlVal {
          return al_and(
            (!(al_has(dead, bid))),
            [&]() -> AlVal {
              return al_and(
                (!(al_has(mod_m, bid))),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_get(ic, bid), int64_t{1}),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(xa_air_blk_params(blk)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_opt_l_fd_plain_blk_p(blk),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto ni = al_len(xa_air_blk_insts(blk));
                                return al_and(
                                  (ni <= int64_t{18}),
                                  [&]() -> AlVal {
                                    return xa_air_opt_l_ic_arm_ok_p(xa_air_blk_insts(blk), int64_t{0}, ni);
                                  }
                                );
                              }();
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

/// If `blk` is a shared (`ic > 1`) plain 0-param block whose sole instruction is `(= (d val) (h.const (i K)))`
/// ending in `(ret d)`, clone that single const instruction with a fresh SSA name; returns `(list insts-vec ret-op next-n used1)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_shared_cret(auto blk, auto bid, auto p_id, auto dead, auto mod_m, auto valtbl, auto blkidx, auto n, auto used) {
  if ((bid == p_id) ||
    (bid == int64_t{0}) ||
    al_has(dead, bid) ||
    al_has(mod_m, bid) ||
    (!al_is_null(xa_air_blk_params(blk))) ||
    (!al_truthy(xa_air_opt_l_fd_plain_blk_p(blk)))) {
    return nullptr;
  } else {
    const auto rv = xa_air_opt_l_ic_ret1(blk);
    const auto insts = xa_air_blk_insts(blk);
    if ((!al_is_null(rv)) &&
      al_eq(xa_air_v_op_tag(rv), al_sym("var")) &&
      (al_len(insts) == int64_t{1})) {
      const auto ins = al_at_c<0>(insts);
      const auto dsts = xa_air_inst_dsts(ins);
      const auto op0 = xa_air_inst_op(ins);
      const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
      const auto args = xa_air_inst_args(ins);
      if (al_equal(op, "h.const") &&
        al_is_pair(dsts) &&
        al_is_null(al_tail(dsts)) &&
        al_equal(xa_air_v_dst_name(al_head(dsts)), xa_air_v_op_arg1(rv)) &&
        al_is_pair(args) &&
        al_eq(al_head(al_head(args)), al_sym("imm-i"))) {
        const auto fr = xa_air_opt_l_ic_fresh(n, valtbl, blkidx, used);
        const auto fnm = al_head(fr);
        const auto nins = xa_air_mk_inst(
          al_list(al_list(fnm, xa_air_v_dst_type(al_head(dsts)))),
          xa_air_inst_op(ins),
          args,
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return al_list(
          xa_air_list_to_vec(al_list(nins)),
          al_list(al_sym("var"), fnm),
          al_tail(fr),
          al_put(used, fnm, true)
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Handle 2-ret if-conversion where at least one arm is a shared 1-inst `h.const` ret block (cloned with a fresh SSA name).
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_try_ret2_shared(auto blk, auto b, auto bt, auto be, auto t_id, auto e_id, auto t_ok, auto e_ok, auto c_op, auto c_name, auto src, auto valtbl, auto blkidx, auto dead, auto mod_m, auto n, auto used) {
  const auto vt0 = al_if(al_truthy(t_ok), [&]() { return xa_air_opt_l_ic_ret1(bt); }, [&]() { return nullptr; });
  const auto ve0 = al_if(al_truthy(e_ok), [&]() { return xa_air_opt_l_ic_ret1(be); }, [&]() { return nullptr; });
  const auto ct = al_if((!al_is_null(vt0)), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_ic_shared_cret(bt, t_id, b, dead, mod_m, valtbl, blkidx, n, used); });
  const auto n1 = al_if(al_is_null(ct), [&]() { return n; }, [&]() { return al_nth(int64_t{2}, ct); });
  const auto u1 = al_if(al_is_null(ct), [&]() { return used; }, [&]() { return al_nth(int64_t{3}, ct); });
  const auto ce = al_if((!al_is_null(ve0)), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_ic_shared_cret(be, e_id, b, dead, mod_m, valtbl, blkidx, n1, u1); });
  if ((t_id == e_id) ||
    (al_is_null(vt0) && al_is_null(ct)) ||
    (al_is_null(ve0) && al_is_null(ce))) {
    return nullptr;
  } else {
    const auto ti = al_if(al_is_null(ct), [&]() { return xa_air_blk_insts(bt); }, [&]() { return al_nth(int64_t{0}, ct); });
    const auto ei = al_if(al_is_null(ce), [&]() { return xa_air_blk_insts(be); }, [&]() { return al_nth(int64_t{0}, ce); });
    const auto vt = al_if(al_is_null(ct), [&]() { return vt0; }, [&]() { return al_nth(int64_t{1}, ct); });
    const auto ve = al_if(al_is_null(ce), [&]() { return ve0; }, [&]() { return al_nth(int64_t{1}, ce); });
    const auto n2 = al_if(al_is_null(ce), [&]() { return n1; }, [&]() { return al_nth(int64_t{2}, ce); });
    const auto u2 = al_if(al_is_null(ce), [&]() { return u1; }, [&]() { return al_nth(int64_t{3}, ce); });
    const auto dids = xa_append_fast(
      al_if(al_is_null(ct), [&]() { return al_list(t_id); }, [&]() { return nullptr; }),
      al_if(al_is_null(ce), [&]() { return al_list(e_id); }, [&]() { return nullptr; })
    );
    if (al_fx_add(al_len(ti), al_len(ei)) > int64_t{28}) {
      return nullptr;
    } else {
      const auto tm1 = xa_air_opt_l_ic_arm_types(
        ei,
        int64_t{0},
        al_len(ei),
        xa_air_opt_l_ic_arm_types(ti, int64_t{0}, al_len(ti), AlMap{})
      );
      const auto fm1 = xa_air_opt_l_ic_arm_fix(
        ei,
        int64_t{0},
        al_len(ei),
        valtbl,
        xa_air_opt_l_ic_arm_fix(ti, int64_t{0}, al_len(ti), valtbl, AlMap{})
      );
      const auto rty = xa_air_opt_l_ic_var_ty(vt, valtbl, tm1);
      const auto sr = [&]() -> AlVal {
        if (al_is_str(rty)) {
          return xa_air_opt_l_ic_build_sels(
            c_op,
            al_list(rty),
            al_list(vt),
            al_list(ve),
            src,
            valtbl,
            blkidx,
            tm1,
            fm1,
            n2,
            u2,
            nullptr,
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(sr)) {
        return nullptr;
      } else {
        const auto ninsts = xa_air_opt_l_ic_splice_insts(
          xa_air_blk_insts(blk),
          c_name,
          ti,
          ei,
          al_nth(int64_t{0}, sr)
        );
        const auto nterm = xa_air_mk_term("ret", al_nth(int64_t{1}, sr), src, nullptr);
        return al_list(
          xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ninsts,
            nterm,
            xa_air_blk_attrs(blk)
          ),
          dids,
          al_nth(int64_t{2}, sr),
          al_nth(int64_t{3}, sr)
        );
      }
    }
  }
}

/// Single-value `ret` operand of `blk`, or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_ret1(auto blk) {
  const auto tm = xa_air_blk_term(blk);
  const auto op = [&]() -> AlVal {
    if (al_is_null(tm)) {
      return "";
    } else {
      const auto o = xa_air_term_op(tm);
      if (al_is_str(o)) {
        return o;
      } else {
        return al_str(o);
      }
    }
  }();
  const auto args = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (al_equal(op, "ret") && al_is_pair(args) && al_is_null(al_tail(args))) {
    return al_head(args);
  } else {
    return nullptr;
  }
}

/// Attempt to if-convert block `b` into straight-line `l.select` (diamond to J, triangle to J, or 2-ret diamond).
/// Returns `(list new-blk dead-ids next-n used1)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_try_blk(auto blk, auto b, auto blocks, auto blkidx, auto valtbl, auto ic, auto dead, auto mod_m, auto n, auto used) {
  const auto tm = xa_air_blk_term(blk);
  const auto op = [&]() -> AlVal {
    if (al_is_null(tm)) {
      return "";
    } else {
      const auto o = xa_air_term_op(tm);
      if (al_is_str(o)) {
        return o;
      } else {
        return al_str(o);
      }
    }
  }();
  const auto targs = al_if(al_equal(op, "br"), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
  if (!(al_is_pair(targs) &&
    (xa_list_len(targs) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, targs)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref")))) {
    return nullptr;
  } else {
    const auto c_op = al_nth(int64_t{0}, targs);
    const auto c_name = xa_air_v_op_arg1(c_op);
    const auto t_ref = al_nth(int64_t{1}, targs);
    const auto e_ref = al_nth(int64_t{2}, targs);
    const auto t_id = al_get(blkidx, al_nth(int64_t{1}, t_ref));
    const auto e_id = al_get(blkidx, al_nth(int64_t{1}, e_ref));
    const auto t_ea = al_nth(int64_t{2}, t_ref);
    const auto e_ea = al_nth(int64_t{2}, e_ref);
    const auto src = xa_air_term_src(tm);
    if (al_is_null(t_id) || al_is_null(e_id) || (t_id == b) || (e_id == b)) {
      return nullptr;
    } else {
      const auto bt = al_vec_ref(blocks, t_id);
      const auto be = al_vec_ref(blocks, e_id);
      const auto t_ok = al_and(
        al_is_null(t_ea),
        [&]() -> AlVal {
          return xa_air_opt_l_ic_valid_arm_p(bt, t_id, b, ic, dead, mod_m);
        }
      );
      const auto e_ok = al_and(
        al_is_null(e_ea),
        [&]() -> AlVal {
          return xa_air_opt_l_ic_valid_arm_p(be, e_id, b, ic, dead, mod_m);
        }
      );
      const auto tj = al_if(al_truthy(t_ok), [&]() { return xa_air_opt_l_fd_jump(bt, blkidx); }, [&]() { return nullptr; });
      const auto ej = al_if(al_truthy(e_ok), [&]() { return xa_air_opt_l_fd_jump(be, blkidx); }, [&]() { return nullptr; });
      if (al_truthy(t_ok) &&
        al_truthy(e_ok) &&
        (!(t_id == e_id)) &&
        (!al_is_null(tj)) &&
        (!al_is_null(ej)) &&
        (al_head(tj) == al_head(ej))) {
        const auto j_id = al_head(tj);
        const auto bj = al_vec_ref(blocks, j_id);
        const auto jps = xa_air_blk_params(bj);
        const auto ti = xa_air_blk_insts(bt);
        const auto ei = xa_air_blk_insts(be);
        if ((!(j_id == b)) &&
          (!(j_id == int64_t{0})) &&
          (!(j_id == t_id)) &&
          (!(j_id == e_id)) &&
          al_is_pair(jps) &&
          (xa_list_len(jps) <= int64_t{2}) &&
          (al_fx_add(al_len(ti), al_len(ei)) <= int64_t{14})) {
          const auto tm1 = xa_air_opt_l_ic_arm_types(
            ei,
            int64_t{0},
            al_len(ei),
            xa_air_opt_l_ic_arm_types(ti, int64_t{0}, al_len(ti), AlMap{})
          );
          const auto fm1 = xa_air_opt_l_ic_arm_fix(
            ei,
            int64_t{0},
            al_len(ei),
            valtbl,
            xa_air_opt_l_ic_arm_fix(ti, int64_t{0}, al_len(ti), valtbl, AlMap{})
          );
          const auto sr = xa_air_opt_l_ic_build_sels(
            c_op,
            jps,
            al_tail(tj),
            al_tail(ej),
            src,
            valtbl,
            blkidx,
            tm1,
            fm1,
            n,
            used,
            nullptr,
            nullptr
          );
          if (al_is_null(sr)) {
            return nullptr;
          } else {
            const auto ninsts = xa_air_opt_l_ic_splice_insts(
              xa_air_blk_insts(blk),
              c_name,
              ti,
              ei,
              al_nth(int64_t{0}, sr)
            );
            const auto nterm = xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), xa_air_blk_name(bj), al_nth(int64_t{1}, sr))),
              src,
              nullptr
            );
            return al_list(
              xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
              ),
              al_list(t_id, e_id),
              al_nth(int64_t{2}, sr),
              al_nth(int64_t{3}, sr)
            );
          }
        } else {
          return nullptr;
        }
      } else if (al_is_null(t_ea) &&
        al_is_null(e_ea) &&
        (!(t_id == e_id)) &&
        (!al_is_null(xa_air_opt_l_ic_ret1(bt))) &&
        (!al_is_null(xa_air_opt_l_ic_ret1(be)))) {
        return xa_air_opt_l_ic_try_ret2_shared(
          blk,
          b,
          bt,
          be,
          t_id,
          e_id,
          t_ok,
          e_ok,
          c_op,
          c_name,
          src,
          valtbl,
          blkidx,
          dead,
          mod_m,
          n,
          used
        );
      } else if (al_truthy(t_ok) && (!al_is_null(tj)) && (al_head(tj) == e_id) && (!(e_id == int64_t{0}))) {
        const auto bj = be;
        const auto jps = xa_air_blk_params(bj);
        const auto ti = xa_air_blk_insts(bt);
        if (al_is_pair(jps) && (xa_list_len(jps) <= int64_t{2})) {
          const auto tm1 = xa_air_opt_l_ic_arm_types(ti, int64_t{0}, al_len(ti), AlMap{});
          const auto fm1 = xa_air_opt_l_ic_arm_fix(ti, int64_t{0}, al_len(ti), valtbl, AlMap{});
          const auto sr = xa_air_opt_l_ic_build_sels(
            c_op,
            jps,
            al_tail(tj),
            e_ea,
            src,
            valtbl,
            blkidx,
            tm1,
            fm1,
            n,
            used,
            nullptr,
            nullptr
          );
          if (al_is_null(sr)) {
            return nullptr;
          } else {
            const auto ninsts = xa_air_opt_l_ic_splice_insts(
              xa_air_blk_insts(blk),
              c_name,
              ti,
              nullptr,
              al_nth(int64_t{0}, sr)
            );
            const auto nterm = xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), xa_air_blk_name(bj), al_nth(int64_t{1}, sr))),
              src,
              nullptr
            );
            return al_list(
              xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
              ),
              al_list(t_id),
              al_nth(int64_t{2}, sr),
              al_nth(int64_t{3}, sr)
            );
          }
        } else {
          return nullptr;
        }
      } else if (al_truthy(e_ok) && (!al_is_null(ej)) && (al_head(ej) == t_id) && (!(t_id == int64_t{0}))) {
        const auto bj = bt;
        const auto jps = xa_air_blk_params(bj);
        const auto ei = xa_air_blk_insts(be);
        if (al_is_pair(jps) && (xa_list_len(jps) <= int64_t{2})) {
          const auto tm1 = xa_air_opt_l_ic_arm_types(ei, int64_t{0}, al_len(ei), AlMap{});
          const auto fm1 = xa_air_opt_l_ic_arm_fix(ei, int64_t{0}, al_len(ei), valtbl, AlMap{});
          const auto sr = xa_air_opt_l_ic_build_sels(
            c_op,
            jps,
            t_ea,
            al_tail(ej),
            src,
            valtbl,
            blkidx,
            tm1,
            fm1,
            n,
            used,
            nullptr,
            nullptr
          );
          if (al_is_null(sr)) {
            return nullptr;
          } else {
            const auto ninsts = xa_air_opt_l_ic_splice_insts(
              xa_air_blk_insts(blk),
              c_name,
              nullptr,
              ei,
              al_nth(int64_t{0}, sr)
            );
            const auto nterm = xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), xa_air_blk_name(bj), al_nth(int64_t{1}, sr))),
              src,
              nullptr
            );
            return al_list(
              xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
              ),
              al_list(e_id),
              al_nth(int64_t{2}, sr),
              al_nth(int64_t{3}, sr)
            );
          }
        } else {
          return nullptr;
        }
      } else if ((t_id == e_id) && (!(t_id == int64_t{0}))) {
        const auto bj = bt;
        const auto jps = xa_air_blk_params(bj);
        if (al_is_pair(jps) && (xa_list_len(jps) <= int64_t{2})) {
          const auto sr = xa_air_opt_l_ic_build_sels(
            c_op,
            jps,
            t_ea,
            e_ea,
            src,
            valtbl,
            blkidx,
            AlMap{},
            AlMap{},
            n,
            used,
            nullptr,
            nullptr
          );
          if (al_is_null(sr)) {
            return nullptr;
          } else {
            const auto ninsts = xa_air_opt_l_ic_splice_insts(
              xa_air_blk_insts(blk),
              c_name,
              nullptr,
              nullptr,
              al_nth(int64_t{0}, sr)
            );
            const auto nterm = xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), xa_air_blk_name(bj), al_nth(int64_t{1}, sr))),
              src,
              nullptr
            );
            return al_list(
              xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
              ),
              nullptr,
              al_nth(int64_t{2}, sr),
              al_nth(int64_t{3}, sr)
            );
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Add block IDs in `ids` to map `m`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_mark_dead(auto ids, auto m) {
  if (al_is_null(ids)) {
    return m;
  } else {
    return xa_air_opt_l_ic_mark_dead(al_tail(ids), al_put(m, al_head(ids), true));
  }
}

/// Compute incoming edge count map across all blocks `b..nb-1`.
[[nodiscard]] AlVal xa_air_opt_l_ic_incnts(auto blocks, auto b, auto nb, auto blkidx, auto ic) {
  if (b >= nb) {
    return ic;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_opt_l_ic_incnts(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_if(al_is_null(tm), [&]() { return ic; }, [&]() { return xa_air_opt_l_fd_incnt_ops(xa_air_term_args(tm), blkidx, ic); })
    );
  }
}

/// Scan all blocks for one if-conversion pass: `(list blks-m changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_scan(auto blocks, auto b, auto nb, auto blkidx, auto valtbl, auto ic, auto dead, auto mod_m, auto n, auto used, auto chg) {
  if (b >= nb) {
    return al_cons(mod_m, chg);
  } else if (al_has(dead, b)) {
    return xa_air_opt_l_ic_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      valtbl,
      ic,
      dead,
      mod_m,
      n,
      used,
      chg
    );
  } else {
    const auto r = xa_air_opt_l_ic_try_blk(
      al_vec_ref(blocks, b),
      b,
      blocks,
      blkidx,
      valtbl,
      ic,
      dead,
      mod_m,
      n,
      used
    );
    if (al_is_null(r)) {
      return xa_air_opt_l_ic_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        ic,
        dead,
        mod_m,
        n,
        used,
        chg
      );
    } else {
      return xa_air_opt_l_ic_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        ic,
        xa_air_opt_l_ic_mark_dead(al_nth(int64_t{1}, r), dead),
        al_put(mod_m, b, al_nth(int64_t{0}, r)),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        true
      );
    }
  }
}

/// One bounded fixpoint iteration of pure-ALU diamond/triangle/2-ret if-conversion on `fn`.
/// True when any block in `blocks[b..nb-1]` contains an `h.case` body-edge instruction.
// local
[[nodiscard]] AlVal xa_air_opt_l_ic_insts_hcase_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = xa_air_inst_op(al_vec_ref(insts, i));
    return al_equal(al_if(al_is_str(o), [&]() { return o; }, [&]() { return al_str(o); }), "h.case");
  }())) {
    return true;
  } else {
    return xa_air_opt_l_ic_insts_hcase_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

[[nodiscard]] AlVal xa_air_opt_l_ic_has_hcase_p(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_opt_l_ic_insts_hcase_p(insts, int64_t{0}, al_len(insts)))) {
      return true;
    } else {
      return xa_air_opt_l_ic_has_hcase_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_ifconv_iter(auto fn, auto left) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((left <= int64_t{0}) ||
    (nb < int64_t{3}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_l_ic_has_hcase_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto ic = xa_air_opt_l_ic_incnts(blocks, int64_t{0}, nb, blkidx, AlMap{});
    const auto r = xa_air_opt_l_ic_scan(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      valtbl,
      ic,
      AlMap{},
      AlMap{},
      int64_t{0},
      AlMap{},
      nullptr
    );
    if (al_is_null(al_tail(r))) {
      return fn;
    } else {
      const auto nblks = xa_air_opt_l_fd_rebuild(blocks, int64_t{0}, nb, al_head(r), nullptr);
      const auto fn1 = xa_air_opt_l_fn_core(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn, nblks, blkidx)));
      return xa_air_opt_l_ifconv_iter(fn1, al_fx_sub(left, int64_t{1}));
    }
  }
}

/// Public AIR-L pass: convert small pure-ALU diamonds, triangles, and 2-ret diamonds into branchless `l.select`.
[[nodiscard]] AlVal xa_air_opt_l_ifconv_fn(auto fn) {
  if (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt")))) {
    return fn;
  } else {
    return xa_air_opt_l_ifconv_iter(fn, int64_t{6});
  }
}

/// Self-test Cycle 3 AIR-L straight-line/loop-splice guards: forged `(fix)` param facts and immediate-return identity calls stay sound.
[[nodiscard]] AlVal xa_air_opt_l_c3_selftest() {
  const auto s1 = al_cat("(air-module c3_sl_fix\n", "  (func h_fix ((x val (fix))) -> (val) (attrs loop-opt)\n", "    (block e ((x val (fix))) (= (b i64) (l.val.bits x)) (= (r val) (l.fix.word b) (attr tag0 t)) (ret r)))\n", "  (func id_i ((x i64)) -> (i64) (attrs loop-opt)\n", "    (block e ((x i64)) (ret x)))\n", "  (func lp_fix ((x val (fix)) (n i64)) -> (val) (attrs (effects div) loop-opt)\n", "    (block e ((x val (fix)) (n i64)) (jump (h x n)))\n", "    (block h ((px val (fix)) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n", "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n", "    (block d () (ret px)))\n", "  (func caller ((v val) (c b1) (y i64) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n", "    (block e ((v val) (c b1) (y i64) (n i64))\n", "      (= (a val) (call (sym h_fix) v))\n", "      (= (k i64) (call (sym id_i) (i 42)))\n", "      (= (z i64) (l.select c k y))\n", "      (= (b val) (call (sym lp_fix) a z))\n", "      (ret b))))\n");
  const auto p1 = xa_air_parse_str(s1);
  const auto fns1 = al_if(al_truthy(xa_air_err_p(p1)), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_inline_straight_mod(xa_air_mod_funcs(al_tail(p1))); });
  const auto fc = al_if(al_is_null(fns1), [&]() { return nullptr; }, [&]() { return xa_air_opt_st_find_fn_loop(fns1, "caller"); });
  const auto vr = al_if(al_is_null(fns1), [&]() { return nullptr; }, [&]() { return xa_air_verify_mod(xa_air_mk_mod("c3_sl_fix", nullptr, fns1, nullptr)); });
  const auto ok = ((!al_is_null(fc)) &&
    (!al_is_null(vr)) &&
    (!al_is_null(al_head(vr))) &&
    (xa_air_opt_st_count_callee(fc, "h_fix") == int64_t{1}) &&
    (xa_air_opt_st_count_callee(fc, "id_i") == int64_t{1}) &&
    (xa_air_opt_st_count_callee(fc, "lp_fix") == int64_t{1}));
  return al_append(xa_air_opt_licm_st_fails(
    al_list(xa_air_opt_licm_st_check(ok, "c3-sl-fix-imm-loop-guards")),
    nullptr
  ), xa_air_opt_r2_selftest());
}

/// True when `v` is a non-negative 60-bit fixnum safe for `fxand`/`fxor` (bitwise OR) without sign/bignum overflow.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_u60_p(auto v) {
  return (al_is_int(v) &&
    (!al_is_f64(v)) &&
    (v >= int64_t{0}) &&
    (v <= int64_t{1152921504606846975LL}));
}

/// True when `v` is a signed 60-bit fixnum.
[[nodiscard]] AlVal xa_air_opt_l_af_s60_p(auto v) {
  return (al_is_int(v) &&
    (!al_is_f64(v)) &&
    (v >= int64_t{-1152921504606846976LL}) &&
    (v <= int64_t{1152921504606846975LL}));
}

/// True when `m` is an exact power of two in `[1, 2^60 - 1]`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_pow2_p(auto m) {
  return al_and(
    xa_air_opt_l_af_u60_p(m),
    [&]() -> AlVal {
      return ((m > int64_t{0}) && ((m & al_fx_sub(m, int64_t{1})) == int64_t{0}));
    }
  );
}

/// Shift non-negative 60-bit mask `m` left by `sh` bits (`0 < sh < 60`), returning nil on overflow past bit 59.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_shl_u60(auto m, auto sh) {
  if ((!al_truthy(xa_air_opt_l_af_u60_p(m))) ||
    (!al_is_int(sh)) ||
    al_is_f64(sh) ||
    (sh <= int64_t{0}) ||
    (sh >= int64_t{60})) {
    return nullptr;
  } else if (m <= al_shr(int64_t{1152921504606846975LL}, sh)) {
    return al_shl(m, sh);
  } else {
    return nullptr;
  }
}

/// Allocate a fresh SSA name `_af_<k>` absent from `valtbl` and `used`. Returns `(list name next-k used1)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_fresh(auto pfx, auto k, auto valtbl, auto used) {
  const auto nm = al_cat(pfx, al_str(k));
  if (al_has(valtbl, nm) || al_has(used, nm)) {
    return xa_air_opt_l_af_fresh(pfx, al_fx_add(k, int64_t{1}), valtbl, used);
  } else {
    return al_list(nm, al_fx_add(k, int64_t{1}), al_put(used, nm, true));
  }
}

/// Build function-wide single-dst SSA definition map `var-name -> inst` across blocks `b..nb-1`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_fdef_insts(auto insts, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    return xa_air_opt_l_af_fdef_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return al_put(m, xa_air_v_dst_name(al_head(dsts)), ins); }, [&]() { return m; })
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_l_af_fdef_blks(auto blks, auto b, auto nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_opt_l_af_fdef_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_opt_l_af_fdef_insts(insts, int64_t{0}, al_len(insts), m)
    );
  }
}

/// Match `(var, imm-i)` in either order of binary `args`; returns `(cons var-name imm-val)` or nil.
[[nodiscard]] AlVal xa_air_opt_l_af_var_imm(auto args) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args))))) {
    return nullptr;
  } else {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) && al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
      return al_cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1));
    } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))) {
      return al_cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0));
    } else {
      return nullptr;
    }
  }
}

/// Tail-recursively decompose `opnd` into `(list base-var mask-bits const-bits)` over `l.and`/`l.or` with u60 masks.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_or_decomp_wl(auto wl, auto fdef, auto x_acc, auto m_acc, auto k_acc, auto rem) {
  if (al_is_null(wl)) {
    return al_list(x_acc, m_acc, k_acc);
  } else if (rem <= int64_t{0}) {
    return nullptr;
  } else {
    const auto opnd = al_head(wl);
    const auto rest = al_tail(wl);
    const auto tg = xa_air_v_op_tag(opnd);
    if (al_eq(tg, al_sym("imm-i"))) {
      const auto k = xa_air_v_op_arg1(opnd);
      if (al_truthy(xa_air_opt_l_af_u60_p(k))) {
        return xa_air_opt_l_af_or_decomp_wl(
          rest,
          fdef,
          x_acc,
          m_acc,
          (k_acc | k),
          al_fx_sub(rem, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(tg, al_sym("var"))) {
      const auto di = al_get(fdef, xa_air_v_op_arg1(opnd));
      if (al_is_null(di)) {
        return nullptr;
      } else {
        const auto op0 = xa_air_inst_op(di);
        const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
        const auto as = xa_air_inst_args(di);
        if (al_equal(op, "l.and")) {
          const auto vi = xa_air_opt_l_af_var_imm(as);
          if ((!al_is_null(vi)) &&
            al_truthy(xa_air_opt_l_af_u60_p(al_tail(vi))) &&
            (al_is_null(x_acc) || al_equal(x_acc, al_head(vi)))) {
            return xa_air_opt_l_af_or_decomp_wl(
              rest,
              fdef,
              al_head(vi),
              (m_acc | al_tail(vi)),
              k_acc,
              al_fx_sub(rem, int64_t{1})
            );
          } else {
            return nullptr;
          }
        } else if (al_equal(op, "l.or") && (xa_list_len(as) == int64_t{2})) {
          return xa_air_opt_l_af_or_decomp_wl(
            al_cons(al_nth(int64_t{0}, as), al_cons(al_nth(int64_t{1}, as), rest)),
            fdef,
            x_acc,
            m_acc,
            k_acc,
            al_fx_sub(rem, int64_t{1})
          );
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_af_or_decomp(auto opnd, auto fdef, auto depth) {
  return xa_air_opt_l_af_or_decomp_wl(
    al_list(opnd),
    fdef,
    nullptr,
    int64_t{0},
    int64_t{0},
    al_fx_mul(depth, int64_t{4})
  );
}

/// Try 4A.1 OR-mask merge on `ins`; returns `(list rev-new-insts next-k used1)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_try_or_mask(auto ins, auto d0, auto fdef, auto valtbl, auto k, auto used) {
  const auto as = xa_air_inst_args(ins);
  if (!(al_equal(al_str(xa_air_v_dst_type(d0)), "i64") && (xa_list_len(as) == int64_t{2}))) {
    return nullptr;
  } else {
    const auto r0 = xa_air_opt_l_af_or_decomp(al_nth(int64_t{0}, as), fdef, int64_t{10});
    if (al_is_null(r0)) {
      return nullptr;
    } else {
      const auto r1 = xa_air_opt_l_af_or_decomp(al_nth(int64_t{1}, as), fdef, int64_t{10});
      if (al_is_null(r1)) {
        return nullptr;
      } else {
        const auto x0 = al_nth(int64_t{0}, r0);
        const auto x1 = al_nth(int64_t{0}, r1);
        const auto x = al_if(al_is_null(x0), [&]() { return x1; }, [&]() { return x0; });
        if (al_is_null(x) || ((!al_is_null(x0)) && (!al_is_null(x1)) && (!(al_equal(x0, x1))))) {
          return nullptr;
        } else {
          const auto m_raw = (al_nth(int64_t{1}, r0) | al_nth(int64_t{1}, r1));
          const auto k0 = al_nth(int64_t{2}, r0);
          const auto k1 = al_nth(int64_t{2}, r1);
          const auto k_raw = (k0 | k1);
          const auto m_eff = al_fx_sub(m_raw, (m_raw & k_raw));
          const auto worth = (((!al_is_null(x0)) && (!al_is_null(x1))) ||
            (!((m_raw & k_raw) == int64_t{0})) ||
            ((!(k0 == int64_t{0})) && (!(k1 == int64_t{0}))));
          const auto src = xa_air_inst_src(ins);
          const auto dsts = xa_air_inst_dsts(ins);
          if (!al_truthy(worth)) {
            return nullptr;
          } else if (m_eff == int64_t{0}) {
            return al_list(
              al_list(
                xa_air_mk_inst(
                  dsts,
                  "l.or",
                  al_list(al_list(al_sym("imm-i"), k_raw), al_list(al_sym("imm-i"), int64_t{0})),
                  nullptr,
                  src,
                  nullptr
                )
              ),
              k,
              used
            );
          } else if (k_raw == int64_t{0}) {
            return al_list(
              al_list(
                xa_air_mk_inst(
                  dsts,
                  "l.and",
                  al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), m_eff)),
                  nullptr,
                  src,
                  nullptr
                )
              ),
              k,
              used
            );
          } else {
            const auto fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
            const auto i1 = xa_air_mk_inst(
              al_list(al_list(al_nth(int64_t{0}, fr), "i64")),
              "l.and",
              al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), m_eff)),
              nullptr,
              src,
              nullptr
            );
            const auto i2 = xa_air_mk_inst(
              dsts,
              "l.or",
              al_list(al_list(al_sym("var"), al_nth(int64_t{0}, fr)), al_list(al_sym("imm-i"), k_raw)),
              nullptr,
              src,
              nullptr
            );
            return al_list(al_list(i2, i1), al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr));
          }
        }
      }
    }
  }
}

/// Try 4A.2 shifted single-bit equality fold `((x >> sh) & m) == {0, m}` -> `(x & (m << sh)) {==, !=} 0`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_try_shbit(auto ins, auto op, auto d0, auto fdef, auto valtbl, auto k, auto used) {
  const auto vi = xa_air_opt_l_af_var_imm(xa_air_inst_args(ins));
  if (al_is_null(vi) || (!(al_equal(al_str(xa_air_v_dst_type(d0)), "b1")))) {
    return nullptr;
  } else {
    const auto kv = al_tail(vi);
    const auto ai = al_get(fdef, al_head(vi));
    const auto aop = [&]() -> AlVal {
      if (al_is_null(ai)) {
        return "";
      } else {
        const auto o = xa_air_inst_op(ai);
        if (al_is_str(o)) {
          return o;
        } else {
          return al_str(o);
        }
      }
    }();
    if (!(al_equal(aop, "l.and"))) {
      return nullptr;
    } else {
      const auto avi = xa_air_opt_l_af_var_imm(xa_air_inst_args(ai));
      if (al_is_null(avi) ||
        (!al_truthy(xa_air_opt_l_af_pow2_p(al_tail(avi)))) ||
        (!((kv == int64_t{0}) || (kv == al_tail(avi))))) {
        return nullptr;
      } else {
        const auto m = al_tail(avi);
        const auto si = al_get(fdef, al_head(avi));
        const auto sop = [&]() -> AlVal {
          if (al_is_null(si)) {
            return "";
          } else {
            const auto o = xa_air_inst_op(si);
            if (al_is_str(o)) {
              return o;
            } else {
              return al_str(o);
            }
          }
        }();
        const auto sas = al_if(al_is_null(si), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(si); });
        if (!((al_equal(sop, "l.sar") || al_equal(sop, "l.shr")) &&
          (xa_list_len(sas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("imm-i")))) {
          return nullptr;
        } else {
          const auto xv = xa_air_v_op_arg1(al_nth(int64_t{0}, sas));
          const auto sh = xa_air_v_op_arg1(al_nth(int64_t{1}, sas));
          const auto m2 = al_if(al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, sas), valtbl)), "i64"), [&]() { return xa_air_opt_l_af_shl_u60(m, sh); }, [&]() { return nullptr; });
          if (al_is_null(m2)) {
            return nullptr;
          } else {
            const auto fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
            const auto src = xa_air_inst_src(ins);
            const auto nop = [&]() -> AlVal {
              if (kv == int64_t{0}) {
                return op;
              } else if (al_equal(op, "l.eq")) {
                return "l.ne";
              } else {
                return "l.eq";
              }
            }();
            const auto i1 = xa_air_mk_inst(
              al_list(al_list(al_nth(int64_t{0}, fr), "i64")),
              "l.and",
              al_list(al_list(al_sym("var"), xv), al_list(al_sym("imm-i"), m2)),
              nullptr,
              src,
              nullptr
            );
            const auto i2 = xa_air_mk_inst(
              xa_air_inst_dsts(ins),
              nop,
              al_list(
                al_list(al_sym("var"), al_nth(int64_t{0}, fr)),
                al_list(al_sym("imm-i"), int64_t{0})
              ),
              nullptr,
              src,
              nullptr
            );
            return al_list(al_list(i2, i1), al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr));
          }
        }
      }
    }
  }
}

/// Match a constant `0` or `1` operand of type `val` (`h.const (i 0|1)`) or `i64` (`imm-i 0|1`).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_const_01(auto opnd, auto ty, auto fdef) {
  if (al_equal(ty, "i64")) {
    if (al_eq(xa_air_v_op_tag(opnd), al_sym("imm-i")) &&
      ((xa_air_v_op_arg1(opnd) == int64_t{0}) || (xa_air_v_op_arg1(opnd) == int64_t{1}))) {
      return xa_air_v_op_arg1(opnd);
    } else {
      return nullptr;
    }
  } else if (al_equal(ty, "val") && al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    const auto di = al_get(fdef, xa_air_v_op_arg1(opnd));
    if ((!al_is_null(di)) &&
      al_equal(al_str(xa_air_inst_op(di)), "h.const") &&
      al_is_pair(xa_air_inst_args(di)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(di))), al_sym("imm-i"))) {
      const auto v = xa_air_v_op_arg1(al_head(xa_air_inst_args(di)));
      if ((v == int64_t{0}) || (v == int64_t{1})) {
        return v;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Walk a conjunction `l.select` chain rooted at `ins` returning `{1, 0}` of type `ty` (`val` or `i64`).
/// Returns reversed list of `b1` condition var-names (len >= 2) or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_sel_chain(auto ins, auto ty, auto bdef, auto acc, auto depth) {
  if (al_is_null(ins) || (depth <= int64_t{0})) {
    return nullptr;
  } else {
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto as = xa_air_inst_args(ins);
    if (!(al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")))) {
      return nullptr;
    } else {
      const auto cn = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto ta = al_nth(int64_t{1}, as);
      const auto fa = al_nth(int64_t{2}, as);
      if (!(al_equal(xa_air_opt_l_af_const_01(fa, ty, bdef), int64_t{0}))) {
        return nullptr;
      } else {
        const auto tv = xa_air_opt_l_af_const_01(ta, ty, bdef);
        if (al_equal(tv, int64_t{1})) {
          if (al_is_pair(acc)) {
            return al_cons(cn, acc);
          } else {
            return nullptr;
          }
        } else if (al_eq(xa_air_v_op_tag(ta), al_sym("var"))) {
          return xa_air_opt_l_af_sel_chain(
            al_get(bdef, xa_air_v_op_arg1(ta)),
            ty,
            bdef,
            al_cons(cn, acc),
            al_fx_sub(depth, int64_t{1})
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Collect inner `l.select` var names consumed by another `l.select` in the same block so only chain roots rewrite.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_sel_inner(auto insts, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto as = xa_air_inst_args(ins);
    return xa_air_opt_l_af_sel_inner(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_equal(op, "l.select") &&
          (xa_list_len(as) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
          return al_put(m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)), true);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Match `c = (l.ge (var x) (imm-i 0))` or `(l.le (imm-i 0) (var x))` on `i64` `x`; returns `x` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_ge0_var(auto cn, auto fdef, auto valtbl) {
  const auto di = al_get(fdef, cn);
  if (al_is_null(di)) {
    return nullptr;
  } else {
    const auto op0 = xa_air_inst_op(di);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto as = xa_air_inst_args(di);
    if (al_equal(op, "l.ge") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(al_nth(int64_t{1}, as), al_list(al_sym("imm-i"), int64_t{0})) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, as), valtbl)), "i64")) {
      return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
    } else if (al_equal(op, "l.le") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_nth(int64_t{0}, as), al_list(al_sym("imm-i"), int64_t{0})) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), valtbl)), "i64")) {
      return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    } else {
      return nullptr;
    }
  }
}

/// Partition condition vars `cs` into `(cons ge0-xs other-cs)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_part_ge0(auto cs, auto fdef, auto valtbl, auto gx, auto oc) {
  if (al_is_null(cs)) {
    return al_cons(al_reverse(gx), al_reverse(oc));
  } else {
    const auto x = xa_air_opt_l_af_ge0_var(al_head(cs), fdef, valtbl);
    if (al_is_null(x)) {
      return xa_air_opt_l_af_part_ge0(al_tail(cs), fdef, valtbl, gx, al_cons(al_head(cs), oc));
    } else {
      return xa_air_opt_l_af_part_ge0(al_tail(cs), fdef, valtbl, al_cons(x, gx), oc);
    }
  }
}

/// Emit `l.or` chain over `xs` (`len >= 2`) onto `acc`; returns `(list res-var rev-acc next-k used1)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_emit_or_xs(auto cur, auto xs, auto src, auto valtbl, auto k, auto used, auto acc) {
  if (al_is_null(xs)) {
    return al_list(cur, acc, k, used);
  } else {
    const auto fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
    const auto ni = xa_air_mk_inst(
      al_list(al_list(al_nth(int64_t{0}, fr), "i64")),
      "l.or",
      al_list(al_list(al_sym("var"), cur), al_list(al_sym("var"), al_head(xs))),
      nullptr,
      src,
      nullptr
    );
    return xa_air_opt_l_af_emit_or_xs(
      al_nth(int64_t{0}, fr),
      al_tail(xs),
      src,
      valtbl,
      al_nth(int64_t{1}, fr),
      al_nth(int64_t{2}, fr),
      al_cons(ni, acc)
    );
  }
}

/// Emit `l.zext b1 -> i64` + `l.and` conjunction over `cs` (`len >= 1`); returns `(list res-var rev-acc next-k used1)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_emit_and_cs(auto cur, auto cs, auto src, auto valtbl, auto k, auto used, auto acc) {
  if (al_is_null(cs)) {
    return al_list(cur, acc, k, used);
  } else {
    const auto f1 = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
    const auto iz = xa_air_mk_inst(
      al_list(al_list(al_nth(int64_t{0}, f1), "i64")),
      "l.zext",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(cs))),
      nullptr,
      src,
      nullptr
    );
    if (al_is_null(cur)) {
      return xa_air_opt_l_af_emit_and_cs(
        al_nth(int64_t{0}, f1),
        al_tail(cs),
        src,
        valtbl,
        al_nth(int64_t{1}, f1),
        al_nth(int64_t{2}, f1),
        al_cons(iz, acc)
      );
    } else {
      const auto f2 = xa_air_opt_l_af_fresh("_af_", al_nth(int64_t{1}, f1), valtbl, al_nth(int64_t{2}, f1));
      const auto ia = xa_air_mk_inst(
        al_list(al_list(al_nth(int64_t{0}, f2), "i64")),
        "l.and",
        al_list(al_list(al_sym("var"), cur), al_list(al_sym("var"), al_nth(int64_t{0}, f1))),
        nullptr,
        src,
        nullptr
      );
      return xa_air_opt_l_af_emit_and_cs(
        al_nth(int64_t{0}, f2),
        al_tail(cs),
        src,
        valtbl,
        al_nth(int64_t{1}, f2),
        al_nth(int64_t{2}, f2),
        al_cons(ia, al_cons(iz, acc))
      );
    }
  }
}

/// Try 4A.4 boolean `l.select` conjunction + sign-bit OR fold on root `ins`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_try_bool_sel(auto ins, auto d0, auto bdef, auto fdef, auto inner, auto valtbl, auto k, auto used) {
  const auto dn = xa_air_v_dst_name(d0);
  const auto ty = al_str(xa_air_v_dst_type(d0));
  if (al_has(inner, dn) || (!(al_equal(ty, "val") || al_equal(ty, "i64")))) {
    return nullptr;
  } else {
    const auto cs = xa_air_opt_l_af_sel_chain(ins, ty, bdef, nullptr, int64_t{16});
    if (al_is_null(cs) || (xa_list_len(cs) < int64_t{2})) {
      return nullptr;
    } else {
      const auto pt = xa_air_opt_l_af_part_ge0(cs, fdef, valtbl, nullptr, nullptr);
      const auto gx = al_head(pt);
      const auto oc = al_tail(pt);
      const auto src = xa_air_inst_src(ins);
      const auto r_ge = [&]() -> AlVal {
        if (xa_list_len(gx) >= int64_t{2}) {
          const auto ro = xa_air_opt_l_af_emit_or_xs(al_head(gx), al_tail(gx), src, valtbl, k, used, nullptr);
          const auto fc = xa_air_opt_l_af_fresh("_af_", al_nth(int64_t{2}, ro), valtbl, al_nth(int64_t{3}, ro));
          const auto ic = xa_air_mk_inst(
            al_list(al_list(al_nth(int64_t{0}, fc), "b1")),
            "l.ge",
            al_list(
              al_list(al_sym("var"), al_nth(int64_t{0}, ro)),
              al_list(al_sym("imm-i"), int64_t{0})
            ),
            nullptr,
            src,
            nullptr
          );
          return al_list(
            al_cons(al_nth(int64_t{0}, fc), oc),
            al_cons(ic, al_nth(int64_t{1}, ro)),
            al_nth(int64_t{1}, fc),
            al_nth(int64_t{2}, fc)
          );
        } else {
          return al_list(cs, nullptr, k, used);
        }
      }();
      const auto ra = xa_air_opt_l_af_emit_and_cs(
        nullptr,
        al_nth(int64_t{0}, r_ge),
        src,
        valtbl,
        al_nth(int64_t{2}, r_ge),
        al_nth(int64_t{3}, r_ge),
        al_nth(int64_t{1}, r_ge)
      );
      if (al_equal(ty, "i64")) {
        const auto icp = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.or",
          al_list(
            al_list(al_sym("var"), al_nth(int64_t{0}, ra)),
            al_list(al_sym("imm-i"), int64_t{0})
          ),
          nullptr,
          src,
          nullptr
        );
        return al_list(
          al_cons(icp, al_nth(int64_t{1}, ra)),
          al_nth(int64_t{2}, ra),
          al_nth(int64_t{3}, ra)
        );
      } else {
        const auto fsh = xa_air_opt_l_af_fresh("_af_", al_nth(int64_t{2}, ra), valtbl, al_nth(int64_t{3}, ra));
        const auto ish = xa_air_mk_inst(
          al_list(al_list(al_nth(int64_t{0}, fsh), "i64")),
          "l.shl",
          al_list(
            al_list(al_sym("var"), al_nth(int64_t{0}, ra)),
            al_list(al_sym("imm-i"), int64_t{3})
          ),
          nullptr,
          src,
          nullptr
        );
        const auto ifx = xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.fix.word",
          al_list(al_list(al_sym("var"), al_nth(int64_t{0}, fsh))),
          al_list("fix"),
          src,
          al_list(al_list("tag0", true))
        );
        return al_list(
          al_cons(ifx, al_cons(ish, al_nth(int64_t{1}, ra))),
          al_nth(int64_t{1}, fsh),
          al_nth(int64_t{2}, fsh)
        );
      }
    }
  }
}

/// Try B2.1 two-constant `l.add.ovf`/`l.sub.ovf` fold (s60 operands guarantee zero 64-bit signed overflow).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_try_const_ovf(auto ins, auto op, auto dsts, auto k, auto used) {
  const auto as = xa_air_inst_args(ins);
  if (!((al_equal(op, "l.add.ovf") || al_equal(op, "l.sub.ovf")) &&
    (xa_list_len(dsts) == int64_t{2}) &&
    (xa_list_len(as) == int64_t{2}) &&
    al_is_null(xa_air_inst_facts(ins)) &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_equal(al_str(xa_air_v_dst_type(al_nth(int64_t{0}, dsts))), "i64") &&
    al_equal(al_str(xa_air_v_dst_type(al_nth(int64_t{1}, dsts))), "b1"))) {
    return nullptr;
  } else {
    const auto a = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
    const auto b = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    if (!(al_truthy(xa_air_opt_l_af_s60_p(a)) && al_truthy(xa_air_opt_l_af_s60_p(b)))) {
      return nullptr;
    } else {
      const auto res = al_if(al_equal(op, "l.add.ovf"), [&]() { return (a + b); }, [&]() { return (a - b); });
      const auto src = xa_air_inst_src(ins);
      const auto i1 = xa_air_mk_inst(
        al_list(al_nth(int64_t{0}, dsts)),
        "l.or",
        al_list(al_list(al_sym("imm-i"), res), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        src,
        nullptr
      );
      const auto i2 = xa_air_mk_inst(
        al_list(al_nth(int64_t{1}, dsts)),
        "l.ne",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        src,
        nullptr
      );
      return al_list(al_list(i2, i1), k, used);
    }
  }
}

/// True when `vn` is defined by `(l.sext (type i64) i32_var)` (strictly `[-2^31, 2^31-1]`).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_sext32_p(auto vn, auto fdef, auto valtbl) {
  const auto di = al_get(fdef, vn);
  return al_and(
    (!al_is_null(di)),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_str(xa_air_inst_op(di)), "l.sext"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto as = xa_air_inst_args(di);
            return ((xa_list_len(as) == int64_t{2}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
              al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, as), valtbl)), "i32"));
          }();
        }
      );
    }
  );
}

/// Strictly tail-recursive worklist check that every var in `wl` lies in `[-2^32, 2^32]`
/// (`sext i32`, `add`/`sub` of two `sext i32`, negated, or `l.select` of two).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_s32x_wl(auto wl, auto fdef, auto valtbl, auto rem) {
  if (al_is_null(wl)) {
    return true;
  } else if (rem <= int64_t{0}) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_l_af_sext32_p(al_head(wl), fdef, valtbl))) {
    return xa_air_opt_l_af_s32x_wl(al_tail(wl), fdef, valtbl, al_fx_sub(rem, int64_t{1}));
  } else {
    const auto di = al_get(fdef, al_head(wl));
    if (al_is_null(di)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(di));
      const auto as = xa_air_inst_args(di);
      if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_truthy(xa_air_opt_l_af_sext32_p(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), fdef, valtbl)) &&
        al_truthy(xa_air_opt_l_af_sext32_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), fdef, valtbl))) {
        return xa_air_opt_l_af_s32x_wl(al_tail(wl), fdef, valtbl, al_fx_sub(rem, int64_t{1}));
      } else if (al_equal(op, "l.sub") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
        (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) == int64_t{0}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        return xa_air_opt_l_af_s32x_wl(
          al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), al_tail(wl)),
          fdef,
          valtbl,
          al_fx_sub(rem, int64_t{1})
        );
      } else if (al_equal(op, "l.select") &&
        (xa_list_len(as) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var"))) {
        return xa_air_opt_l_af_s32x_wl(
          al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), al_cons(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), al_tail(wl))),
          fdef,
          valtbl,
          al_fx_sub(rem, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_af_s32x_p(auto vn, auto fdef, auto valtbl) {
  return xa_air_opt_l_af_s32x_wl(al_list(vn), fdef, valtbl, int64_t{16});
}

/// If `vn` is `(l.shl src (i 3))` with `s32x` `src`, return `src` var name; else nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_shl3_s32x(auto vn, auto fdef, auto valtbl) {
  const auto di = al_get(fdef, vn);
  if (al_is_null(di)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_inst_op(di));
    const auto as = xa_air_inst_args(di);
    if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) == int64_t{3}) &&
      al_truthy(xa_air_opt_l_af_s32x_p(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), fdef, valtbl))) {
      return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
    } else {
      return nullptr;
    }
  }
}

/// Try B2.3 `sext i32` + `l.shl _ 3` shift cancellation (`add`/`sub 0`/`select`/`sar`/`cmp`).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_try_shl3(auto ins, auto op, auto d0, auto fdef, auto valtbl, auto k, auto used) {
  const auto as = xa_air_inst_args(ins);
  const auto src = xa_air_inst_src(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  if (al_equal(op, "l.add") &&
    al_equal(al_str(xa_air_v_dst_type(d0)), "i64") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), fdef, valtbl);
    const auto b = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), fdef, valtbl);
    if ((!al_is_null(a)) &&
      (!al_is_null(b)) &&
      al_truthy(xa_air_opt_l_af_sext32_p(a, fdef, valtbl)) &&
      al_truthy(xa_air_opt_l_af_sext32_p(b, fdef, valtbl))) {
      const auto fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
      const auto i1 = xa_air_mk_inst(
        al_list(al_list(al_nth(int64_t{0}, fr), "i64")),
        "l.add",
        al_list(al_list(al_sym("var"), a), al_list(al_sym("var"), b)),
        nullptr,
        src,
        nullptr
      );
      const auto i2 = xa_air_mk_inst(
        dsts,
        "l.shl",
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{0}, fr)),
          al_list(al_sym("imm-i"), int64_t{3})
        ),
        nullptr,
        src,
        nullptr
      );
      return al_list(al_list(i2, i1), al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr));
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.sub") &&
    al_equal(al_str(xa_air_v_dst_type(d0)), "i64") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) == int64_t{0}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), fdef, valtbl);
    if (al_is_null(a)) {
      return nullptr;
    } else {
      const auto fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
      const auto i1 = xa_air_mk_inst(
        al_list(al_list(al_nth(int64_t{0}, fr), "i64")),
        "l.sub",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("var"), a)),
        nullptr,
        src,
        nullptr
      );
      const auto i2 = xa_air_mk_inst(
        dsts,
        "l.shl",
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{0}, fr)),
          al_list(al_sym("imm-i"), int64_t{3})
        ),
        nullptr,
        src,
        nullptr
      );
      return al_list(al_list(i2, i1), al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr));
    }
  } else if (al_equal(op, "l.select") &&
    al_equal(al_str(xa_air_v_dst_type(d0)), "i64") &&
    (xa_list_len(as) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var"))) {
    const auto a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), fdef, valtbl);
    const auto b = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), fdef, valtbl);
    if ((!al_is_null(a)) && (!al_is_null(b))) {
      const auto fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
      const auto i1 = xa_air_mk_inst(
        al_list(al_list(al_nth(int64_t{0}, fr), "i64")),
        "l.select",
        al_list(al_nth(int64_t{0}, as), al_list(al_sym("var"), a), al_list(al_sym("var"), b)),
        nullptr,
        src,
        nullptr
      );
      const auto i2 = xa_air_mk_inst(
        dsts,
        "l.shl",
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{0}, fr)),
          al_list(al_sym("imm-i"), int64_t{3})
        ),
        nullptr,
        src,
        nullptr
      );
      return al_list(al_list(i2, i1), al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr));
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.sar") &&
    al_equal(al_str(xa_air_v_dst_type(d0)), "i64") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) == int64_t{3})) {
    const auto a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), fdef, valtbl);
    if (al_is_null(a)) {
      return nullptr;
    } else {
      return al_list(
        al_list(
          xa_air_mk_inst(
            dsts,
            "l.or",
            al_list(al_list(al_sym("var"), a), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            src,
            nullptr
          )
        ),
        k,
        used
      );
    }
  } else if (al_equal(al_str(xa_air_v_dst_type(d0)), "b1") &&
    (xa_list_len(as) == int64_t{2}) &&
    (al_equal(op, "l.ge") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.ult")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
    const auto a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), fdef, valtbl);
    const auto kv = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    if ((!al_is_null(a)) &&
      al_truthy(xa_air_opt_l_af_s60_p(kv)) &&
      (al_mod(kv, int64_t{8}) == int64_t{0}) &&
      ((!(al_equal(op, "l.ule") || al_equal(op, "l.ult"))) || (kv >= int64_t{0}))) {
      return al_list(
        al_list(
          xa_air_mk_inst(
            dsts,
            op,
            al_list(al_list(al_sym("var"), a), al_list(al_sym("imm-i"), al_div(kv, int64_t{8}))),
            nullptr,
            src,
            nullptr
          )
        ),
        k,
        used
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Rewrite instructions `i..n-1` of one block with 4A.1 (OR-mask), 4A.2 (shifted bit cmp), 4A.4 (bool select),
/// B2.1 (two-const `l.add.ovf`/`l.sub.ovf`), and B2.3 (`sext i32` + `l.shl 3` cancellation).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_rw_insts(auto insts, auto i, auto n, auto bdef, auto fdef, auto inner, auto valtbl, auto k, auto used, auto acc, auto chg) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), fdef, k, used, chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return al_head(dsts); }, [&]() { return nullptr; });
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto rw = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return xa_air_opt_l_af_try_const_ovf(ins, op, dsts, k, used);
      } else if (al_equal(op, "l.or")) {
        return xa_air_opt_l_af_try_or_mask(ins, d0, fdef, valtbl, k, used);
      } else if (al_equal(op, "l.eq") || al_equal(op, "l.ne")) {
        return al_or(
          xa_air_opt_l_af_try_shbit(ins, op, d0, fdef, valtbl, k, used),
          [&]() -> AlVal {
            return xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used);
          }
        );
      } else if (al_equal(op, "l.select")) {
        return al_or(
          xa_air_opt_l_af_try_bool_sel(ins, d0, bdef, fdef, inner, valtbl, k, used),
          [&]() -> AlVal {
            return xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used);
          }
        );
      } else if (al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.ule") ||
        al_equal(op, "l.ult")) {
        return xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(rw)) {
      return xa_air_opt_l_af_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bdef,
        fdef,
        inner,
        valtbl,
        k,
        used,
        al_cons(ins, acc),
        chg
      );
    } else {
      const auto rnew = al_nth(int64_t{0}, rw);
      const auto fdef1 = xa_air_opt_l_af_fdef_list(rnew, fdef);
      return xa_air_opt_l_af_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bdef,
        fdef1,
        inner,
        valtbl,
        al_nth(int64_t{1}, rw),
        al_nth(int64_t{2}, rw),
        xa_append_fast(rnew, acc),
        true
      );
    }
  }
}

/// Add newly generated instructions in list `xs` to `fdef`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_fdef_list(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto dsts = xa_air_inst_dsts(ins);
    return xa_air_opt_l_af_fdef_list(
      al_tail(xs),
      al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return al_put(m, xa_air_v_dst_name(al_head(dsts)), ins); }, [&]() { return m; })
    );
  }
}

/// Sweep all blocks `b..nb-1` for algebraic instruction folds (4A.1, 4A.2, 4A.4).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_inst_blks(auto blks, auto b, auto nb, auto fdef, auto valtbl, auto k, auto used, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto bdef = xa_air_opt_l_af_fdef_insts(insts, int64_t{0}, ni, AlMap{});
    const auto inner = xa_air_opt_l_af_sel_inner(insts, int64_t{0}, ni, AlMap{});
    const auto r = xa_air_opt_l_af_rw_insts(
      insts,
      int64_t{0},
      ni,
      bdef,
      fdef,
      inner,
      valtbl,
      k,
      used,
      nullptr,
      nullptr
    );
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{4}, r))) {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_opt_l_af_inst_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_nth(int64_t{1}, r),
      valtbl,
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{4}, r); })
    );
  }
}

/// Count references to SSA var names inside operand list `ops` (strictly tail-recursive over `blk-ref`/`sw-arm`).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_add_op_uses(auto ops, auto bid, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(o);
      const auto old = al_get(m, vn);
      return xa_air_opt_l_af_add_op_uses(
        al_tail(ops),
        bid,
        al_put(m, vn, [&]() -> AlVal {
          if (al_is_null(old)) {
            return bid;
          } else if (old == bid) {
            return bid;
          } else {
            return int64_t{-1};
          }
        }())
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_opt_l_af_add_op_uses(xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)), bid, m);
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, o)) &&
      al_eq(al_head(al_nth(int64_t{2}, o)), al_sym("blk-ref"))) {
      return xa_air_opt_l_af_add_op_uses(
        xa_append_fast(al_nth(int64_t{2}, al_nth(int64_t{2}, o)), al_tail(ops)),
        bid,
        m
      );
    } else {
      return xa_air_opt_l_af_add_op_uses(al_tail(ops), bid, m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_af_blk_uses_i(auto insts, auto i, auto n, auto bid, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_opt_l_af_blk_uses_i(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      bid,
      xa_air_opt_l_af_add_op_uses(xa_air_inst_args(al_vec_ref(insts, i)), bid, m)
    );
  }
}

/// Map each used var to its sole using block index, or `-1` if used in multiple blocks.
[[nodiscard]] AlVal xa_air_opt_l_af_var_ublk(auto blks, auto b, auto nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto m1 = xa_air_opt_l_af_blk_uses_i(insts, int64_t{0}, al_len(insts), b, m);
    const auto m2 = al_if(al_is_null(tm), [&]() { return m1; }, [&]() { return xa_air_opt_l_af_add_op_uses(xa_air_term_args(tm), b, m1); });
    return xa_air_opt_l_af_var_ublk(blks, al_fx_add(b, int64_t{1}), nb, m2);
  }
}

/// Verify all instructions in block `bid` are pure bit-test ops whose defs are never used outside `bid`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_pure_local_p(auto insts, auto i, auto n, auto bid, auto ublk) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    if ((al_equal(op, "l.and") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.val.bits")) &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_truthy([&]() -> AlVal {
        const auto u = al_get(ublk, xa_air_v_dst_name(al_head(dsts)));
        return (al_is_null(u) || (u == bid));
      }())) {
      return xa_air_opt_l_af_pure_local_p(insts, al_fx_add(i, int64_t{1}), n, bid, ublk);
    } else {
      return nullptr;
    }
  }
}

/// Extract normalized bit-test `(list x m k)` meaning `jump-target iff (x & m) != k`, for condition `cn`
/// with `jump-on-true-p`. Supports `(x & m) != k`, `(x & m) == k` (flipped), and single-bit `(x & m) == 0`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_bittest_of(auto cn, auto jump_on_true_p, auto fdef, auto valtbl) {
  const auto ci = al_get(fdef, cn);
  if (al_is_null(ci)) {
    return nullptr;
  } else {
    const auto op0 = xa_air_inst_op(ci);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto vi = al_if((al_equal(op, "l.eq") || al_equal(op, "l.ne")), [&]() { return xa_air_opt_l_af_var_imm(xa_air_inst_args(ci)); }, [&]() { return nullptr; });
    if (al_is_null(vi) || (!al_truthy(xa_air_opt_l_af_u60_p(al_tail(vi))))) {
      return nullptr;
    } else {
      const auto ai = al_get(fdef, al_head(vi));
      const auto aop = [&]() -> AlVal {
        if (al_is_null(ai)) {
          return "";
        } else {
          const auto o = xa_air_inst_op(ai);
          if (al_is_str(o)) {
            return o;
          } else {
            return al_str(o);
          }
        }
      }();
      const auto avi = al_if(al_equal(aop, "l.and"), [&]() { return xa_air_opt_l_af_var_imm(xa_air_inst_args(ai)); }, [&]() { return nullptr; });
      if (al_is_null(avi) ||
        (!al_truthy(xa_air_opt_l_af_u60_p(al_tail(avi)))) ||
        (!(al_equal(al_str(xa_air_v_op_type(al_list(al_sym("var"), al_head(avi)), valtbl)), "i64")))) {
        return nullptr;
      } else {
        const auto x = al_head(avi);
        const auto m = al_tail(avi);
        const auto kv = al_tail(vi);
        const auto ne_jump = (al_truthy(jump_on_true_p) ? al_equal(op, "l.ne") : al_equal(op, "l.eq"));
        if (al_truthy(ne_jump) && ((kv & m) == kv)) {
          return al_list(x, m, kv);
        } else if ((!al_truthy(ne_jump)) && (kv == int64_t{0}) && al_truthy(xa_air_opt_l_af_pow2_p(m))) {
          return al_list(x, m, m);
        } else if ((!al_truthy(ne_jump)) && (kv == m) && al_truthy(xa_air_opt_l_af_pow2_p(m))) {
          return al_list(x, m, int64_t{0});
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Try 4A.3 disjoint bit-test branch fusion on block `b`. Returns `(list new-blk dead-nid next-k used1)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_try_btbr(auto blk, auto b, auto blks, auto blkidx, auto ic, auto ublk, auto fdef, auto valtbl, auto dead, auto k, auto used) {
  const auto tm = xa_air_blk_term(blk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (!(al_equal(top, "br") &&
    (xa_list_len(ta) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")))) {
    return nullptr;
  } else {
    const auto cn1 = xa_air_v_op_arg1(al_nth(int64_t{0}, ta));
    const auto tref = al_nth(int64_t{1}, ta);
    const auto eref = al_nth(int64_t{2}, ta);
    return al_or(
      xa_air_opt_l_af_btbr_dir(
        blk,
        b,
        cn1,
        true,
        tref,
        eref,
        blks,
        blkidx,
        ic,
        ublk,
        fdef,
        valtbl,
        dead,
        k,
        used
      ),
      [&]() -> AlVal {
        return xa_air_opt_l_af_btbr_dir(
          blk,
          b,
          cn1,
          nullptr,
          eref,
          tref,
          blks,
          blkidx,
          ic,
          ublk,
          fdef,
          valtbl,
          dead,
          k,
          used
        );
      }
    );
  }
}

/// Directional helper for 4A.3: `b` jumps to `tref` when `cn1 == jtrue1`, else falls to single-pred `nref`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_btbr_dir(auto blk, auto b, auto cn1, auto jtrue1, auto tref, auto nref, auto blks, auto blkidx, auto ic, auto ublk, auto fdef, auto valtbl, auto dead, auto k, auto used) {
  if (!(al_is_null(al_nth(int64_t{2}, nref)))) {
    return nullptr;
  } else {
    const auto nid = al_get(blkidx, al_nth(int64_t{1}, nref));
    if (al_is_null(nid) ||
      (nid == b) ||
      (nid == int64_t{0}) ||
      al_has(dead, nid) ||
      (!(al_get(ic, nid) == int64_t{1}))) {
      return nullptr;
    } else {
      const auto nb = al_vec_ref(blks, nid);
      const auto ninsts = xa_air_blk_insts(nb);
      const auto ntm = xa_air_blk_term(nb);
      const auto ntop = al_if(al_is_null(ntm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(ntm)); });
      const auto nta = al_if(al_is_null(ntm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(ntm); });
      if (!(al_is_null(xa_air_blk_params(nb)) &&
        al_equal(ntop, "br") &&
        (xa_list_len(nta) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, nta)), al_sym("var")) &&
        al_truthy(xa_air_opt_l_af_pure_local_p(ninsts, int64_t{0}, al_len(ninsts), nid, ublk)))) {
        return nullptr;
      } else {
        const auto bt1 = xa_air_opt_l_af_bittest_of(cn1, jtrue1, fdef, valtbl);
        const auto nt1 = al_nth(int64_t{1}, nta);
        const auto ne1 = al_nth(int64_t{2}, nta);
        const auto m_true = al_equal(nt1, tref);
        const auto m_false = ((!al_truthy(m_true)) && al_equal(ne1, tref));
        if (al_is_null(bt1) || ((!al_truthy(m_true)) && (!al_truthy(m_false)))) {
          return nullptr;
        } else {
          const auto bt2 = xa_air_opt_l_af_bittest_of(
            xa_air_v_op_arg1(al_nth(int64_t{0}, nta)),
            m_true,
            fdef,
            valtbl
          );
          const auto fin_ref = al_if(al_truthy(m_true), [&]() { return ne1; }, [&]() { return nt1; });
          if (al_is_null(bt2) ||
            (!(al_is_null(al_nth(int64_t{2}, fin_ref)))) ||
            (!(al_is_null(al_nth(int64_t{2}, tref)))) ||
            (!(al_equal(al_nth(int64_t{0}, bt1), al_nth(int64_t{0}, bt2)))) ||
            (!((al_nth(int64_t{1}, bt1) & al_nth(int64_t{1}, bt2)) == int64_t{0})) ||
            al_equal(al_nth(int64_t{1}, fin_ref), xa_air_blk_name(nb))) {
            return nullptr;
          } else {
            const auto f1 = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
            const auto f2 = xa_air_opt_l_af_fresh("_af_", al_nth(int64_t{1}, f1), valtbl, al_nth(int64_t{2}, f1));
            const auto src = xa_air_term_src(xa_air_blk_term(blk));
            const auto ia = xa_air_mk_inst(
              al_list(al_list(al_nth(int64_t{0}, f1), "i64")),
              "l.and",
              al_list(
                al_list(al_sym("var"), al_nth(int64_t{0}, bt1)),
                al_list(al_sym("imm-i"), (al_nth(int64_t{1}, bt1) | al_nth(int64_t{1}, bt2)))
              ),
              nullptr,
              src,
              nullptr
            );
            const auto icm = xa_air_mk_inst(
              al_list(al_list(al_nth(int64_t{0}, f2), "b1")),
              "l.ne",
              al_list(
                al_list(al_sym("var"), al_nth(int64_t{0}, f1)),
                al_list(al_sym("imm-i"), (al_nth(int64_t{2}, bt1) | al_nth(int64_t{2}, bt2)))
              ),
              nullptr,
              src,
              nullptr
            );
            const auto bi = xa_air_blk_insts(blk);
            const auto nvec = xa_air_list_to_vec(al_reverse(al_cons(icm, al_cons(ia, xa_air_opt_l_ic_push_vec(bi, int64_t{0}, al_len(bi), nullptr)))));
            const auto nterm = xa_air_mk_term(
              "br",
              al_list(al_list(al_sym("var"), al_nth(int64_t{0}, f2)), tref, fin_ref),
              src,
              nullptr
            );
            return al_list(
              xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nvec,
                nterm,
                xa_air_blk_attrs(blk)
              ),
              nid,
              al_nth(int64_t{1}, f2),
              al_nth(int64_t{2}, f2)
            );
          }
        }
      }
    }
  }
}

/// Try B2.2 signed-range unsigned compare fusion `(x >= 0) && (x <= K)` -> `(l.ule x (i K))` (or `< K` -> `l.ult`).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_try_rngbr(auto blk, auto b, auto blks, auto blkidx, auto ic, auto ublk, auto fdef, auto valtbl, auto dead, auto k, auto used) {
  const auto tm = xa_air_blk_term(blk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (!(al_equal(top, "br") &&
    (xa_list_len(ta) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))))) {
    return nullptr;
  } else {
    const auto cn1 = xa_air_v_op_arg1(al_nth(int64_t{0}, ta));
    const auto nref = al_nth(int64_t{1}, ta);
    const auto fref = al_nth(int64_t{2}, ta);
    const auto ci1 = al_get(fdef, cn1);
    const auto nid = al_get(blkidx, al_nth(int64_t{1}, nref));
    if (al_is_null(ci1) ||
      al_is_null(nid) ||
      (nid == b) ||
      (nid == int64_t{0}) ||
      al_has(dead, nid) ||
      (!(al_get(ic, nid) == int64_t{1}))) {
      return nullptr;
    } else {
      const auto op1 = al_str(xa_air_inst_op(ci1));
      const auto as1 = xa_air_inst_args(ci1);
      const auto x = [&]() -> AlVal {
        if (al_equal(op1, "l.ge") &&
          (xa_list_len(as1) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as1)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as1)), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as1)) == int64_t{0})) {
          return xa_air_v_op_arg1(al_nth(int64_t{0}, as1));
        } else if (al_equal(op1, "l.gt") &&
          (xa_list_len(as1) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as1)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as1)), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as1)) == int64_t{-1})) {
          return xa_air_v_op_arg1(al_nth(int64_t{0}, as1));
        } else {
          return nullptr;
        }
      }();
      const auto nb = al_vec_ref(blks, nid);
      const auto ninsts = xa_air_blk_insts(nb);
      const auto ntm = xa_air_blk_term(nb);
      const auto ntop = al_if(al_is_null(ntm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(ntm)); });
      const auto nta = al_if(al_is_null(ntm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(ntm); });
      if (al_is_null(x) ||
        (!(al_equal(al_str(xa_air_v_op_type(al_list(al_sym("var"), x), valtbl)), "i64"))) ||
        (!al_is_null(xa_air_blk_params(nb))) ||
        (!al_is_null(xa_air_blk_attrs(nb))) ||
        (!(al_len(ninsts) == int64_t{1})) ||
        (!(al_equal(ntop, "br"))) ||
        (!(xa_list_len(nta) == int64_t{3})) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, nta)), al_sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, nta)), al_sym("blk-ref")))) ||
        (!(al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, nta))))) ||
        (!(al_is_null(al_nth(int64_t{2}, fref)))) ||
        (!(al_equal(al_nth(int64_t{2}, nta), fref))) ||
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, nta)), xa_air_blk_name(nb))) {
        return nullptr;
      } else {
        const auto ci2 = al_at_c<0>(ninsts);
        const auto ds2 = xa_air_inst_dsts(ci2);
        const auto cn2 = xa_air_v_op_arg1(al_nth(int64_t{0}, nta));
        const auto op2 = al_str(xa_air_inst_op(ci2));
        const auto as2 = xa_air_inst_args(ci2);
        if (!(al_is_pair(ds2) &&
          al_is_null(al_tail(ds2)) &&
          al_equal(xa_air_v_dst_name(al_head(ds2)), cn2) &&
          al_truthy([&]() -> AlVal {
            const auto u = al_get(ublk, cn2);
            return (al_is_null(u) || (u == nid));
          }()) &&
          (al_equal(op2, "l.le") || al_equal(op2, "l.lt")) &&
          (xa_list_len(as2) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as2)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as2)), x) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as2)), al_sym("imm-i")))) {
          return nullptr;
        } else {
          const auto kv = xa_air_v_op_arg1(al_nth(int64_t{1}, as2));
          if (!(al_truthy(xa_air_opt_l_af_s60_p(kv)) &&
            al_truthy((al_equal(op2, "l.le") ? (kv >= int64_t{0}) : (kv > int64_t{0}))))) {
            return nullptr;
          } else {
            const auto fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
            const auto src = xa_air_term_src(tm);
            const auto uop = (al_equal(op2, "l.le") ? "l.ule" : "l.ult");
            const auto icm = xa_air_mk_inst(
              al_list(al_list(al_nth(int64_t{0}, fr), "b1")),
              uop,
              al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), kv)),
              nullptr,
              src,
              nullptr
            );
            const auto bi = xa_air_blk_insts(blk);
            const auto nvec = xa_air_list_to_vec(al_reverse(al_cons(icm, xa_air_opt_l_ic_push_vec(bi, int64_t{0}, al_len(bi), nullptr))));
            const auto nterm = xa_air_mk_term(
              "br",
              al_list(al_list(al_sym("var"), al_nth(int64_t{0}, fr)), al_nth(int64_t{1}, nta), fref),
              src,
              nullptr
            );
            return al_list(
              xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nvec,
                nterm,
                xa_air_blk_attrs(blk)
              ),
              nid,
              al_nth(int64_t{1}, fr),
              al_nth(int64_t{2}, fr)
            );
          }
        }
      }
    }
  }
}

/// One pass of 4A.3 disjoint bit-test branch fusion + B2.2 signed-range unsigned fusion across `blks[b..nb-1]`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_btbr_scan(auto blks, auto b, auto nb, auto blkidx, auto ic, auto ublk, auto fdef, auto valtbl, auto dead, auto mod_m, auto k, auto used, auto chg) {
  if (b >= nb) {
    return al_cons(mod_m, chg);
  } else if (al_has(dead, b)) {
    return xa_air_opt_l_af_btbr_scan(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      ic,
      ublk,
      fdef,
      valtbl,
      dead,
      mod_m,
      k,
      used,
      chg
    );
  } else {
    const auto r = al_or(
      xa_air_opt_l_af_try_btbr(
        al_vec_ref(blks, b),
        b,
        blks,
        blkidx,
        ic,
        ublk,
        fdef,
        valtbl,
        dead,
        k,
        used
      ),
      [&]() -> AlVal {
        return xa_air_opt_l_af_try_rngbr(
          al_vec_ref(blks, b),
          b,
          blks,
          blkidx,
          ic,
          ublk,
          fdef,
          valtbl,
          dead,
          k,
          used
        );
      }
    );
    if (al_is_null(r)) {
      return xa_air_opt_l_af_btbr_scan(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        ic,
        ublk,
        fdef,
        valtbl,
        dead,
        mod_m,
        k,
        used,
        chg
      );
    } else {
      return xa_air_opt_l_af_btbr_scan(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        ic,
        ublk,
        fdef,
        valtbl,
        al_put(dead, al_nth(int64_t{1}, r), true),
        al_put(mod_m, b, al_nth(int64_t{0}, r)),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        true
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_af_btbr_iter(auto fn, auto left) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if ((left <= int64_t{0}) || (nb < int64_t{3})) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto ic = xa_air_opt_l_ic_incnts(blks, int64_t{0}, nb, bi, AlMap{});
    const auto ub = xa_air_opt_l_af_var_ublk(blks, int64_t{0}, nb, AlMap{});
    const auto fdef = xa_air_opt_l_af_fdef_blks(blks, int64_t{0}, nb, AlMap{});
    const auto r = xa_air_opt_l_af_btbr_scan(
      blks,
      int64_t{0},
      nb,
      bi,
      ic,
      ub,
      fdef,
      vt,
      AlMap{},
      AlMap{},
      int64_t{0},
      AlMap{},
      nullptr
    );
    if (al_is_null(al_tail(r))) {
      return fn;
    } else {
      const auto nblks = xa_air_opt_l_fd_rebuild(blks, int64_t{0}, nb, al_head(r), nullptr);
      const auto fn1 = xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn, nblks, bi)));
      return xa_air_opt_l_af_btbr_iter(fn1, al_fx_sub(left, int64_t{1}));
    }
  }
}

/// Match a block's final `br` as `(list scrut-var key-imm arm-ref next-ref cond-name)` for 4A.5, or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_eq_br(auto blk, auto b, auto fdef, auto valtbl, auto ublk, auto single_inst_p) {
  const auto insts = xa_air_blk_insts(blk);
  const auto ni = al_len(insts);
  const auto tm = xa_air_blk_term(blk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (!(al_equal(top, "br") &&
    (xa_list_len(ta) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")) &&
    al_truthy((al_truthy(single_inst_p) ? (ni == int64_t{1}) : (ni >= int64_t{1}))))) {
    return nullptr;
  } else {
    const auto cn = xa_air_v_op_arg1(al_nth(int64_t{0}, ta));
    const auto ci = al_if(al_truthy(single_inst_p), [&]() { return al_at_c<0>(insts); }, [&]() { return al_get(fdef, cn); });
    const auto cop = [&]() -> AlVal {
      if (al_is_null(ci)) {
        return "";
      } else {
        const auto o = xa_air_inst_op(ci);
        if (al_is_str(o)) {
          return o;
        } else {
          return al_str(o);
        }
      }
    }();
    const auto vi = al_if((al_equal(cop, "l.eq") || al_equal(cop, "l.ne")), [&]() { return xa_air_opt_l_af_var_imm(xa_air_inst_args(ci)); }, [&]() { return nullptr; });
    if (al_is_null(vi) ||
      (!al_truthy(xa_air_opt_l_af_s60_p(al_tail(vi)))) ||
      (!(al_equal(al_str(xa_air_v_op_type(al_list(al_sym("var"), al_head(vi)), valtbl)), "i64"))) ||
      (al_truthy(single_inst_p) &&
        al_truthy([&]() -> AlVal {
          const auto ds = xa_air_inst_dsts(ci);
          return (!(al_is_pair(ds) &&
            al_is_null(al_tail(ds)) &&
            al_equal(xa_air_v_dst_name(al_head(ds)), cn) &&
            al_truthy([&]() -> AlVal {
              const auto u = al_get(ublk, cn);
              return (al_is_null(u) || (u == b));
            }())));
        }()))) {
      return nullptr;
    } else if (al_equal(cop, "l.eq")) {
      return al_list(al_head(vi), al_tail(vi), al_nth(int64_t{1}, ta), al_nth(int64_t{2}, ta), cn);
    } else {
      return al_list(al_head(vi), al_tail(vi), al_nth(int64_t{2}, ta), al_nth(int64_t{1}, ta), cn);
    }
  }
}

/// Walk linear `l.eq` chain from `nid` collecting `(arms-rev chain-ids-map default-ref)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_eq_walk(auto nid, auto scrut, auto blks, auto blkidx, auto ic, auto fdef, auto valtbl, auto ublk, auto keys, auto arms, auto cids) {
  const auto blk = al_vec_ref(blks, nid);
  if ((nid == int64_t{0}) ||
    al_has(cids, nid) ||
    (!(al_get(ic, nid) == int64_t{1})) ||
    (!al_is_null(xa_air_blk_params(blk)))) {
    return al_list(arms, cids, al_list(al_sym("blk-ref"), xa_air_blk_name(blk), nullptr));
  } else {
    const auto eb = xa_air_opt_l_af_eq_br(blk, nid, fdef, valtbl, ublk, true);
    if (al_is_null(eb) ||
      (!(al_equal(al_nth(int64_t{0}, eb), scrut))) ||
      al_has(keys, al_nth(int64_t{1}, eb)) ||
      (!(al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, eb))))) ||
      (!(al_is_null(al_nth(int64_t{2}, al_nth(int64_t{3}, eb)))))) {
      return al_list(arms, cids, al_list(al_sym("blk-ref"), xa_air_blk_name(blk), nullptr));
    } else {
      const auto nref = al_nth(int64_t{3}, eb);
      const auto arms1 = al_cons(al_cons(al_nth(int64_t{1}, eb), al_nth(int64_t{2}, eb)), arms);
      const auto cids1 = al_put(cids, nid, true);
      const auto keys1 = al_put(keys, al_nth(int64_t{1}, eb), true);
      const auto nxt = al_get(blkidx, al_nth(int64_t{1}, nref));
      if (al_is_null(nxt)) {
        return al_list(arms1, cids1, nref);
      } else {
        return xa_air_opt_l_af_eq_walk(
          nxt,
          scrut,
          blks,
          blkidx,
          ic,
          fdef,
          valtbl,
          ublk,
          keys1,
          arms1,
          cids1
        );
      }
    }
  }
}

/// Tail-recursive insertion-sort for `(key . arm-ref)` pairs in ascending `key` order.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_ins_arm(auto item, auto xs, auto pref) {
  if (al_is_null(xs)) {
    return xa_rev_prepend(pref, al_list(item));
  } else if (al_head(item) < al_head(al_head(xs))) {
    return xa_rev_prepend(pref, al_cons(item, xs));
  } else {
    return xa_air_opt_l_af_ins_arm(item, al_tail(xs), al_cons(al_head(xs), pref));
  }
}

[[nodiscard]] AlVal xa_air_opt_l_af_sort_arms(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_opt_l_af_sort_arms(
      al_tail(xs),
      xa_air_opt_l_af_ins_arm(al_head(xs), acc, nullptr)
    );
  }
}

/// Verify no arm or default target jumps back into any consumed chain block in `cids`.
[[nodiscard]] AlVal xa_air_opt_l_af_targets_safe_p(auto arms, auto dref, auto cids, auto blkidx) {
  if (al_is_null(arms)) {
    const auto id = al_get(blkidx, al_nth(int64_t{1}, dref));
    return (al_is_null(id) || (!(al_has(cids, id))));
  } else {
    const auto id = al_get(blkidx, al_nth(int64_t{1}, al_tail(al_head(arms))));
    if ((!al_is_null(id)) && al_has(cids, id)) {
      return nullptr;
    } else {
      return xa_air_opt_l_af_targets_safe_p(al_tail(arms), dref, cids, blkidx);
    }
  }
}

/// Allocate a fresh block name `_afb_<k>` absent from `blkidx` and `bused`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_fresh_blk(auto k, auto blkidx, auto bused) {
  const auto nm = al_cat("_afb_", al_str(k));
  if (al_has(blkidx, nm) || al_has(bused, nm)) {
    return xa_air_opt_l_af_fresh_blk(al_fx_add(k, int64_t{1}), blkidx, bused);
  } else {
    return al_list(nm, al_fx_add(k, int64_t{1}), al_put(bused, nm, true));
  }
}

/// Split list `xs` at index `n` into `(cons prefix suffix)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_split_n(auto xs, auto n, auto acc) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return al_cons(al_reverse(acc), xs);
  } else {
    return xa_air_opt_l_af_split_n(
      al_tail(xs),
      al_fx_sub(n, int64_t{1}),
      al_cons(al_head(xs), acc)
    );
  }
}

/// Tail-recursive worklist builder for balanced binary decision tree over sorted `arms` (`len >= 1`).
/// Each work item is `(list is-root bid bnm sub-arms)`. Returns `(list root-insts root-term new-blks-rev)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_bt_wl(auto wl, auto scrut, auto dref, auto src, auto nbid, auto vk, auto bk, auto vt, auto blkidx, auto vused, auto bused, auto r_insts, auto r_term, auto blks_acc) {
  if (al_is_null(wl)) {
    return al_list(r_insts, r_term, blks_acc);
  } else {
    const auto it = al_head(wl);
    const auto rest = al_tail(wl);
    const auto is_root = al_nth(int64_t{0}, it);
    const auto bid = al_nth(int64_t{1}, it);
    const auto bnm = al_nth(int64_t{2}, it);
    const auto arms = al_nth(int64_t{3}, it);
    const auto len_a = xa_list_len(arms);
    if (len_a == int64_t{1}) {
      const auto fc = xa_air_opt_l_af_fresh("_af_", vk, vt, vused);
      const auto ic = xa_air_mk_inst(
        al_list(al_list(al_nth(int64_t{0}, fc), "b1")),
        "l.eq",
        al_list(al_list(al_sym("var"), scrut), al_list(al_sym("imm-i"), al_head(al_head(arms)))),
        nullptr,
        src,
        nullptr
      );
      const auto tm = xa_air_mk_term(
        "br",
        al_list(al_list(al_sym("var"), al_nth(int64_t{0}, fc)), al_tail(al_head(arms)), dref),
        src,
        nullptr
      );
      if (al_truthy(is_root)) {
        return xa_air_opt_l_af_bt_wl(
          rest,
          scrut,
          dref,
          src,
          nbid,
          al_nth(int64_t{1}, fc),
          bk,
          vt,
          blkidx,
          al_nth(int64_t{2}, fc),
          bused,
          al_list(ic),
          tm,
          blks_acc
        );
      } else {
        const auto nb = xa_air_mk_blk(bid, bnm, nullptr, xa_air_list_to_vec(al_list(ic)), tm, nullptr);
        return xa_air_opt_l_af_bt_wl(
          rest,
          scrut,
          dref,
          src,
          nbid,
          al_nth(int64_t{1}, fc),
          bk,
          vt,
          blkidx,
          al_nth(int64_t{2}, fc),
          bused,
          r_insts,
          r_term,
          al_cons(nb, blks_acc)
        );
      }
    } else if (len_a == int64_t{2}) {
      const auto rb = xa_air_opt_l_af_fresh_blk(bk, blkidx, bused);
      const auto rnm = al_nth(int64_t{0}, rb);
      const auto rid = nbid;
      const auto fc = xa_air_opt_l_af_fresh("_af_", vk, vt, vused);
      const auto ic = xa_air_mk_inst(
        al_list(al_list(al_nth(int64_t{0}, fc), "b1")),
        "l.eq",
        al_list(al_list(al_sym("var"), scrut), al_list(al_sym("imm-i"), al_head(al_head(arms)))),
        nullptr,
        src,
        nullptr
      );
      const auto tm = xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{0}, fc)),
          al_tail(al_head(arms)),
          al_list(al_sym("blk-ref"), rnm, nullptr)
        ),
        src,
        nullptr
      );
      const auto wl1 = al_cons(al_list(nullptr, rid, rnm, al_tail(arms)), rest);
      if (al_truthy(is_root)) {
        return xa_air_opt_l_af_bt_wl(
          wl1,
          scrut,
          dref,
          src,
          al_fx_add(nbid, int64_t{1}),
          al_nth(int64_t{1}, fc),
          al_nth(int64_t{1}, rb),
          vt,
          blkidx,
          al_nth(int64_t{2}, fc),
          al_nth(int64_t{2}, rb),
          al_list(ic),
          tm,
          blks_acc
        );
      } else {
        const auto nb = xa_air_mk_blk(bid, bnm, nullptr, xa_air_list_to_vec(al_list(ic)), tm, nullptr);
        return xa_air_opt_l_af_bt_wl(
          wl1,
          scrut,
          dref,
          src,
          al_fx_add(nbid, int64_t{1}),
          al_nth(int64_t{1}, fc),
          al_nth(int64_t{1}, rb),
          vt,
          blkidx,
          al_nth(int64_t{2}, fc),
          al_nth(int64_t{2}, rb),
          r_insts,
          r_term,
          al_cons(nb, blks_acc)
        );
      }
    } else {
      const auto sp = xa_air_opt_l_af_split_n(arms, al_fx_div(len_a, int64_t{2}), nullptr);
      const auto l_arms = al_head(sp);
      const auto r_arms = al_tail(sp);
      const auto piv = al_head(al_head(r_arms));
      const auto lb = xa_air_opt_l_af_fresh_blk(bk, blkidx, bused);
      const auto rb = xa_air_opt_l_af_fresh_blk(al_nth(int64_t{1}, lb), blkidx, al_nth(int64_t{2}, lb));
      const auto lnm = al_nth(int64_t{0}, lb);
      const auto rnm = al_nth(int64_t{0}, rb);
      const auto lid = nbid;
      const auto rid = al_fx_add(nbid, int64_t{1});
      const auto fc = xa_air_opt_l_af_fresh("_af_", vk, vt, vused);
      const auto ic = xa_air_mk_inst(
        al_list(al_list(al_nth(int64_t{0}, fc), "b1")),
        "l.lt",
        al_list(al_list(al_sym("var"), scrut), al_list(al_sym("imm-i"), piv)),
        nullptr,
        src,
        nullptr
      );
      const auto tm = xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{0}, fc)),
          al_list(al_sym("blk-ref"), lnm, nullptr),
          al_list(al_sym("blk-ref"), rnm, nullptr)
        ),
        src,
        nullptr
      );
      const auto wl1 = al_cons(al_list(nullptr, lid, lnm, l_arms), al_cons(al_list(nullptr, rid, rnm, r_arms), rest));
      if (al_truthy(is_root)) {
        return xa_air_opt_l_af_bt_wl(
          wl1,
          scrut,
          dref,
          src,
          al_fx_add(nbid, int64_t{2}),
          al_nth(int64_t{1}, fc),
          al_nth(int64_t{1}, rb),
          vt,
          blkidx,
          al_nth(int64_t{2}, fc),
          al_nth(int64_t{2}, rb),
          al_list(ic),
          tm,
          blks_acc
        );
      } else {
        const auto nb = xa_air_mk_blk(bid, bnm, nullptr, xa_air_list_to_vec(al_list(ic)), tm, nullptr);
        return xa_air_opt_l_af_bt_wl(
          wl1,
          scrut,
          dref,
          src,
          al_fx_add(nbid, int64_t{2}),
          al_nth(int64_t{1}, fc),
          al_nth(int64_t{1}, rb),
          vt,
          blkidx,
          al_nth(int64_t{2}, fc),
          al_nth(int64_t{2}, rb),
          r_insts,
          r_term,
          al_cons(nb, blks_acc)
        );
      }
    }
  }
}

/// Try 4A.5 balanced binary search tree conversion on linear `>= 5`-arm `l.eq` chain rooted at `b`.
// local
[[nodiscard]] AlVal xa_air_opt_l_af_bsearch_scan(auto blks, auto b, auto nb, auto blkidx, auto ic, auto fdef, auto vt, auto ublk) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto eb = xa_air_opt_l_af_eq_br(blk, b, fdef, vt, ublk, nullptr);
    if (al_is_null(eb) ||
      (!(al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, eb))))) ||
      (!(al_is_null(al_nth(int64_t{2}, al_nth(int64_t{3}, eb)))))) {
      return xa_air_opt_l_af_bsearch_scan(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        ic,
        fdef,
        vt,
        ublk
      );
    } else {
      const auto nid = al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{3}, eb)));
      if (al_is_null(nid)) {
        return xa_air_opt_l_af_bsearch_scan(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          ic,
          fdef,
          vt,
          ublk
        );
      } else {
        const auto wk = xa_air_opt_l_af_eq_walk(
          nid,
          al_nth(int64_t{0}, eb),
          blks,
          blkidx,
          ic,
          fdef,
          vt,
          ublk,
          al_put(AlMap{}, al_nth(int64_t{1}, eb), true),
          al_list(al_cons(al_nth(int64_t{1}, eb), al_nth(int64_t{2}, eb))),
          al_put(AlMap{}, b, true)
        );
        const auto arms = al_nth(int64_t{0}, wk);
        const auto cids = al_nth(int64_t{1}, wk);
        const auto dref = al_nth(int64_t{2}, wk);
        if ((xa_list_len(arms) >= int64_t{5}) &&
          al_truthy(xa_air_opt_l_af_targets_safe_p(arms, dref, cids, blkidx))) {
          return al_list(b, al_nth(int64_t{0}, eb), xa_air_opt_l_af_sort_arms(arms, nullptr), dref);
        } else {
          return xa_air_opt_l_af_bsearch_scan(
            blks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            ic,
            fdef,
            vt,
            ublk
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_af_bsearch_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if (nb < int64_t{6}) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto ic = xa_air_opt_l_ic_incnts(blks, int64_t{0}, nb, bi, AlMap{});
    const auto fdef = xa_air_opt_l_af_fdef_blks(blks, int64_t{0}, nb, AlMap{});
    const auto ub = xa_air_opt_l_af_var_ublk(blks, int64_t{0}, nb, AlMap{});
    const auto hit = xa_air_opt_l_af_bsearch_scan(blks, int64_t{0}, nb, bi, ic, fdef, vt, ub);
    if (al_is_null(hit)) {
      return fn;
    } else {
      const auto b0 = al_nth(int64_t{0}, hit);
      const auto blk = al_vec_ref(blks, b0);
      const auto bt = xa_air_opt_l_af_bt_wl(
        al_list(al_list(true, b0, xa_air_blk_name(blk), al_nth(int64_t{2}, hit))),
        al_nth(int64_t{1}, hit),
        al_nth(int64_t{3}, hit),
        xa_air_term_src(xa_air_blk_term(blk)),
        nb,
        int64_t{0},
        int64_t{0},
        vt,
        bi,
        AlMap{},
        AlMap{},
        nullptr,
        nullptr,
        nullptr
      );
      const auto bi0 = xa_air_blk_insts(blk);
      const auto ni0 = xa_air_list_to_vec(
        xa_append_fast(
          al_reverse(xa_air_opt_l_ic_push_vec(bi0, int64_t{0}, al_len(bi0), nullptr)),
          al_nth(int64_t{0}, bt)
        )
      );
      const auto nblk0 = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ni0,
        al_nth(int64_t{1}, bt),
        xa_air_blk_attrs(blk)
      );
      const auto base = xa_air_opt_l_fd_rebuild(blks, int64_t{0}, nb, al_put(AlMap{}, b0, nblk0), nullptr);
      const auto all_b = xa_air_list_to_vec(
        xa_append_fast(
          al_reverse(xa_air_opt_l_ic_push_vec(base, int64_t{0}, al_len(base), nullptr)),
          al_reverse(al_nth(int64_t{2}, bt))
        )
      );
      return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn, all_b)));
    }
  }
}

/// Sink single-use `br` comparison `cn` to the end of `blk` past pure intervening instructions (restores cmp+jcc fusion).
// local
[[nodiscard]] AlVal xa_air_opt_l_af_sink_brcmp_blk(auto blk) {
  const auto insts = xa_air_blk_insts(blk);
  const auto ni = al_len(insts);
  const auto tm = xa_air_blk_term(blk);
  const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
  const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (!((ni >= int64_t{2}) &&
    al_equal(top, "br") &&
    (xa_list_len(ta) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")))) {
    return nullptr;
  } else {
    const auto cn = xa_air_v_op_arg1(al_nth(int64_t{0}, ta));
    const auto last_i = al_vec_ref(insts, al_fx_sub(ni, int64_t{1}));
    const auto lds = xa_air_inst_dsts(last_i);
    if (al_is_pair(lds) &&
      al_is_null(al_tail(lds)) &&
      al_equal(xa_air_v_dst_name(al_head(lds)), cn)) {
      return nullptr;
    } else {
      const auto ci = xa_air_opt_l_af_find_cmp_idx(insts, int64_t{0}, al_fx_sub(ni, int64_t{1}), cn);
      if ((ci < int64_t{0}) ||
        (!(al_truthy(xa_air_opt_l_af_tail_pure_no_use_p(insts, al_fx_add(ci, int64_t{1}), ni, cn))))) {
        return nullptr;
      } else {
        const auto cins = al_vec_ref(insts, ci);
        const auto pre = xa_air_opt_l_ic_push_vec(insts, int64_t{0}, ci, nullptr);
        const auto mid = xa_air_opt_l_ic_push_vec(insts, al_fx_add(ci, int64_t{1}), ni, pre);
        const auto nvec = xa_air_list_to_vec(al_reverse(al_cons(cins, mid)));
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          nvec,
          tm,
          xa_air_blk_attrs(blk)
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_af_find_cmp_idx(auto insts, auto i, auto lim, auto cn) {
  if (i >= lim) {
    return int64_t{-1};
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(xa_air_v_dst_name(al_head(ds)), cn) &&
      al_truthy(xa_air_opt_l_cmp_op_p(al_str(xa_air_inst_op(ins))))) {
      return i;
    } else {
      return xa_air_opt_l_af_find_cmp_idx(insts, al_fx_add(i, int64_t{1}), lim, cn);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_af_tail_pure_no_use_p(auto insts, auto i, auto n, auto cn) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_truthy(xa_air_opt_l_ic_op_ok_p(op)) &&
      (!(al_truthy(xa_air_uiv_ops_mention_p(xa_air_inst_args(ins), cn, "__none__"))))) {
      return xa_air_opt_l_af_tail_pure_no_use_p(insts, al_fx_add(i, int64_t{1}), n, cn);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_l_af_sink_blks(auto blks, auto b, auto nb, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto nb1 = xa_air_opt_l_af_sink_brcmp_blk(blk);
    return xa_air_opt_l_af_sink_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_cons(al_if(al_is_null(nb1), [&]() { return blk; }, [&]() { return nb1; }), acc),
      al_or(chg, [&]() -> AlVal { return (!al_is_null(nb1)); })
    );
  }
}

/// Public AIR-L pass: algebraic folds (OR-mask merge, shifted bit-test, bool select + sign-bit OR,
/// two-const `l.*.ovf`, `sext i32` + `l.shl 3` cancellation, disjoint bit-test & signed-range branch fusion,
/// balanced binary search for dense `l.eq` chains, and branch-compare sinking).
[[nodiscard]] AlVal xa_air_opt_l_alg_fold_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if ((!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt")))) ||
    (nb <= int64_t{0}) ||
    al_truthy(xa_air_opt_has_handler_p(blks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_l_ic_has_hcase_p(blks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto fdef = xa_air_opt_l_af_fdef_blks(blks, int64_t{0}, nb, AlMap{});
    const auto vt = xa_air_fn_valtbl(fn);
    const auto r1 = xa_air_opt_l_af_inst_blks(
      blks,
      int64_t{0},
      nb,
      fdef,
      vt,
      int64_t{0},
      AlMap{},
      nullptr,
      nullptr
    );
    const auto fn1 = al_if(al_truthy(al_nth(int64_t{1}, r1)), [&]() { return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, al_nth(int64_t{0}, r1), xa_air_fn_blkidx(fn))); }, [&]() { return fn; });
    const auto fn2 = xa_air_opt_l_af_btbr_iter(fn1, int64_t{4});
    const auto fn3 = xa_air_opt_l_af_bsearch_fn(fn2);
    const auto fn4 = al_if((al_eq(fn1, fn) && al_eq(fn2, fn1) && al_eq(fn3, fn2)), [&]() { return fn; }, [&]() { return xa_air_opt_l_fn_core(fn3); });
    const auto b4 = xa_air_fn_blocks(fn4);
    const auto sr = xa_air_opt_l_af_sink_blks(b4, int64_t{0}, al_len(b4), nullptr, nullptr);
    if (al_truthy(al_tail(sr))) {
      return xa_air_opt_rebuild_fn_bi(fn4, al_head(sr), xa_air_fn_blkidx(fn4));
    } else {
      return fn4;
    }
  }
}

/// Rewrite the cloned `l.eq`/`l.ne` loop guard instruction `cn` to `l.uge`/`l.ult` with IV `xn` on the left.
// local
[[nodiscard]] AlVal xa_air_opt_loop_eq2u_insts(auto insts, int64_t i, int64_t n, auto cn, auto xn, auto eop, auto nop, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto op = al_if(al_equal(d0, cn), [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); }, [&]() { return nullptr; });
    const auto as = al_if(al_equal(op, eop), [&]() { return xa_air_inst_args(ins); }, [&]() { return nullptr; });
    const auto nins = [&]() -> AlVal {
      if ((xa_list_len(as) == int64_t{2}) &&
        al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, as))) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{0}, as)), xn)) {
        return xa_air_mk_inst(ds, nop, as, xa_air_inst_facts(ins), xa_air_inst_src(ins), nullptr);
      } else if ((xa_list_len(as) == int64_t{2}) &&
        al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, as))) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, as)), xn)) {
        return xa_air_mk_inst(
          ds,
          nop,
          al_list(al_nth(int64_t{1}, as), al_nth(int64_t{0}, as)),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nullptr
        );
      } else {
        return ins;
      }
    }();
    return xa_air_opt_loop_eq2u_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      cn,
      xn,
      eop,
      nop,
      al_cons(nins, acc)
    );
  }
}

/// Walk fast-clone blocks `blks` to rewrite guard block `gbn`'s `l.eq`/`l.ne` guard to `l.uge`/`l.ult`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_eq2u_blks(auto blks, auto gbn, auto cn, auto xn, auto eop, auto nop, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(blks);
    const auto b1 = [&]() -> AlVal {
      if (al_equal(xa_air_blk_name(b), gbn)) {
        const auto is = xa_air_blk_insts(b);
        return xa_air_mk_blk(
          xa_air_blk_id(b),
          xa_air_blk_name(b),
          xa_air_blk_params(b),
          xa_air_opt_loop_eq2u_insts(is, int64_t{0}, al_len(is), cn, xn, eop, nop, nullptr),
          xa_air_blk_term(b),
          xa_air_blk_attrs(b)
        );
      } else {
        return b;
      }
    }();
    return xa_air_opt_loop_eq2u_blks(al_tail(blks), gbn, cn, xn, eop, nop, al_cons(b1, acc));
  }
}

/// Rewrite the cloned `l.eq`/`l.ne` loop guard in `cblks` to `l.uge`/`l.ult` once the BCE dispatch proved
/// `0 <= b0 < lim`, `lim + c > lim`, and `(lim - b0) & (c - 1) = 0`, exposing `0 <=u iv <u lim` to AIR-L/MIR CT checks.
[[nodiscard]] AlVal xa_air_opt_loop_eq_to_u(auto cblks, [[maybe_unused]] auto lp, auto iv, [[maybe_unused]] auto dk, [[maybe_unused]] auto fx, auto blocks, auto bmap, auto vmap) {
  const auto gbn = [&]() -> AlVal {
    if (al_truthy(al_at_c<15>(iv)) &&
      al_is_null(al_at_c<13>(iv)) &&
      (al_at_c<14>(iv) == int64_t{0})) {
      return al_get(bmap, xa_air_blk_name(al_vec_ref(blocks, al_at_c<12>(iv))));
    } else {
      return nullptr;
    }
  }();
  const auto cv = al_if(al_is_null(gbn), [&]() { return nullptr; }, [&]() { return al_get(vmap, al_at_c<10>(iv)); });
  const auto cn = al_if(al_truthy(xa_air_opt_licm_var_p(cv)), [&]() { return al_nth(int64_t{1}, cv); }, [&]() { return nullptr; });
  const auto x = al_at_c<3>(iv);
  const auto xn = [&]() -> AlVal {
    if ((!al_is_null(cn)) && al_truthy(xa_air_opt_licm_var_p(x))) {
      const auto rx = al_get(vmap, al_nth(int64_t{1}, x));
      if (al_truthy(xa_air_opt_licm_var_p(rx))) {
        return al_nth(int64_t{1}, rx);
      } else {
        return al_nth(int64_t{1}, x);
      }
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(xn)) {
    return cblks;
  } else {
    const auto inv = al_at_c<11>(iv);
    return xa_air_opt_loop_eq2u_blks(
      cblks,
      gbn,
      cn,
      xn,
      (al_truthy(inv) ? "l.eq" : "l.ne"),
      (al_truthy(inv) ? "l.uge" : "l.ult"),
      nullptr
    );
  }
}

