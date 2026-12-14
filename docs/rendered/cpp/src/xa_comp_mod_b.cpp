// [Alien pure view (cpp) | 122 fns, 0 structs | 11 effectful]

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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_sym(const T& x) {
  if constexpr (requires { x.is_sym(); }) return x.is_sym();
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);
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
template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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
template <typename C, typename I1, typename I2> inline auto al_sub(const C& c, const I1& a, const I2& b) {
  using D = std::decay_t<C>;
  const int64_t lo0 = al_int(a), hi0 = al_int(b);
  if constexpr (std::is_same_v<D, std::string>) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);
    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);
    return c.substr(static_cast<std::size_t>(lo), static_cast<std::size_t>(hi - lo));
  } else if constexpr (requires { c.begin(); c.size(); }) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);
    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);
    return D(c.begin() + lo, c.begin() + hi);
  } else { (void)c; (void)lo0; (void)hi0; return AlVal{}; }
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }

[[nodiscard]] AlVal xa_par_pack_cacc(auto cacc, auto rev_idx, auto pk_fwd, auto rels_fwd);
[[nodiscard]] AlVal xa_par_preintern_loop(auto stk, auto mod);
[[nodiscard]] AlVal xa_o2_precheck_types_with(auto mod, auto mres_tbl);
[[nodiscard]] AlVal xa_sbx_depth_loop(auto stk, auto maxd, auto tot, auto wtot, auto lw);
[[nodiscard]] AlVal xa_jit_sym_skip(auto symalist, auto lmask);
[[nodiscard]] AlVal xa_jit_ext_table(auto symalist, auto need);
[[nodiscard]] AlVal xa_jit_x64_compile(auto forms, auto symalist, auto jitvbase);
[[nodiscard]] AlVal xa_jit_aln_canon(auto full, auto uforms, auto symalist, auto jitvbase, auto entry);
[[nodiscard]] AlVal xa_jit_aln_diag(auto full, auto symalist);
[[nodiscard]] AlVal xa_jit_aln_overlap(auto uforms, auto embed, auto symalist, auto jitvbase, auto entry, auto pm);
[[nodiscard]] AlVal xa_fev_clo_p(auto v);
[[nodiscard]] AlVal xa_fev_apply_bi(auto hn, auto args, auto fuel, auto mem);
[[nodiscard]] AlVal xa_umac_push_vec_q(auto v, int64_t i, int64_t n, auto stk);
[[nodiscard]] AlVal xa_umac_syms_in_next(auto forms, auto cmap, auto dups, AlMap csym, auto out);

/// Split a raw byte-string chunk in reverse code accumulator `cacc` into 1..6 byte packed fixnum chunks for `i64-vec`.
// local
[[nodiscard]] AlVal xa_par_pack_str(auto s, auto pos, auto cacc, auto rev_idx, auto pk_fwd, auto rels_fwd) {
  if (pos <= int64_t{0}) {
    return xa_par_pack_cacc(cacc, rev_idx, pk_fwd, rels_fwd);
  } else {
    const auto k = al_if((pos >= int64_t{6}), [&]() { return int64_t{6}; }, [&]() { return pos; });
    const auto lo = al_fx_sub(pos, k);
    const auto w = xa_par_pack_str_word(s, lo, pos, int64_t{0}, al_shl(k, int64_t{56}));
    return xa_par_pack_str(
      s,
      lo,
      cacc,
      al_fx_add(rev_idx, int64_t{1}),
      al_cons(w, pk_fwd),
      rels_fwd
    );
  }
}

/// Pack a chunk's code accumulator into an `i64-vec` and indexed relocations (`!i64-vec` native, list fallback on Stage-0 VM).
[[nodiscard]] AlVal xa_par_pack_cacc(auto cacc, auto rev_idx, auto pk_fwd, auto rels_fwd) {
  if ((rev_idx == int64_t{0}) &&
    al_is_null(pk_fwd) &&
    al_is_null(rels_fwd) &&
    (!(al_eq(al_i64_vec_make(int64_t{0}, int64_t{0}), al_i64_vec_make(int64_t{0}, int64_t{0}))))) {
    const auto total = xa_par_count_cacc(cacc, int64_t{0});
    if (total == int64_t{0}) {
      return al_list(int64_t{0}, al_i64_vec_make(int64_t{0}, int64_t{0}), nullptr);
    } else {
      return xa_par_fill_cacc(
        cacc,
        int64_t{0},
        al_fx_sub(total, int64_t{1}),
        al_i64_vec_make(total, int64_t{0}),
        nullptr
      );
    }
  } else if (al_is_null(cacc)) {
    return al_list(rev_idx, al_i64_vec_from_list(pk_fwd), rels_fwd);
  } else {
    const auto el = al_head(cacc);
    if (al_is_pair(el)) {
      return xa_par_pack_cacc(
        al_tail(cacc),
        al_fx_add(rev_idx, int64_t{1}),
        al_cons(int64_t{0}, pk_fwd),
        al_cons(al_cons(rev_idx, el), rels_fwd)
      );
    } else if (al_is_str(el)) {
      return xa_par_pack_str(el, al_len(el), al_tail(cacc), rev_idx, pk_fwd, rels_fwd);
    } else {
      return xa_par_pack_cacc(
        al_tail(cacc),
        al_fx_add(rev_idx, int64_t{1}),
        al_cons(el, pk_fwd),
        rels_fwd
      );
    }
  }
}

/// Prepend `n` single-byte `nop` (0x90) instructions to 16-byte-align a parallel code chunk.
[[nodiscard]] AlVal xa_push_nops(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_push_nops(al_fx_sub(n, int64_t{1}), al_cons(xa_pk1(int64_t{144}), acc));
  }
}

/// Unpack a worker's packed `i64-vec` and shift its relocations by `chunk-vbase` back into the master code accumulator.
[[nodiscard]] AlVal xa_par_unpack_pvec(auto pvec, auto idx, auto plen, auto last, auto rels, auto chunk_vbase, auto acc) {
  if (idx >= plen) {
    return acc;
  } else if ((!al_is_null(rels)) && (idx == al_fx_sub(last, al_head(al_head(rels))))) {
    const auto el = al_tail(al_head(rels));
    const auto ref = al_cons(al_head(el), al_fx_add(chunk_vbase, al_tail(el)));
    return xa_par_unpack_pvec(
      pvec,
      al_fx_add(idx, int64_t{1}),
      plen,
      last,
      al_tail(rels),
      chunk_vbase,
      al_cons(ref, acc)
    );
  } else {
    return xa_par_unpack_pvec(
      pvec,
      al_fx_add(idx, int64_t{1}),
      plen,
      last,
      rels,
      chunk_vbase,
      al_cons(al_vec_ref(pvec, idx), acc)
    );
  }
}

/// Merge a worker's newly interned symbol/string/bignum entries into the master module intern table.
[[nodiscard]] AlVal xa_par_merge_intern_map(auto ord, auto tbl) {
  if (al_is_null(ord)) {
    return tbl;
  } else {
    const auto it = al_head(ord);
    if (al_is_null(xa_sb_get(al_tail(it), tbl))) {
      return xa_par_merge_intern_map(al_tail(ord), xa_sb_put(al_tail(it), al_head(it), tbl));
    } else {
      return xa_par_merge_intern_map(al_tail(ord), tbl);
    }
  }
}

/// Push all elements of a vector onto the pre-interning traversal stack.
[[nodiscard]] AlVal xa_par_push_vec(auto v, auto idx, auto acc) {
  if (idx < int64_t{0}) {
    return acc;
  } else {
    return xa_par_push_vec(v, (idx - int64_t{1}), al_cons(al_at(v, idx), acc));
  }
}

/// Pre-intern a `case` datum (string, bignum, or non-keyword symbol) into the master module before forking parallel workers.
[[nodiscard]] AlVal xa_par_preintern_case_key(auto k, auto mod) {
  if (al_is_null(k)) {
    return mod;
  } else if (al_is_str(k)) {
    return al_tail(xa_cmod_intern_str(k, mod));
  } else if (al_is_int(k)) {
    if (al_truthy(xa_fixnum_fits(k))) {
      return mod;
    } else {
      return al_tail(xa_cmod_intern_big(al_str(k), mod));
    }
  } else if (al_is_sym(k)) {
    const auto low = al_string_downcase(al_str(k));
    if (al_eq(k, true) ||
      al_equal(low, "else") ||
      al_equal(low, "otherwise") ||
      al_equal(low, "default")) {
      return mod;
    } else {
      return al_tail(xa_cmod_intern_sym(low, mod));
    }
  } else {
    return mod;
  }
}

/// Pre-intern a list of `case` datums before parallel compilation.
[[nodiscard]] AlVal xa_par_preintern_case_keys(auto ks, auto mod) {
  if (al_is_null(al_is_pair(ks))) {
    return mod;
  } else {
    return xa_par_preintern_case_keys(al_tail(ks), xa_par_preintern_case_key(al_head(ks), mod));
  }
}

/// Pre-intern all datum keys of `case` clauses and push their clause bodies onto the pre-intern traversal stack.
[[nodiscard]] AlVal xa_par_preintern_case_cls(auto cls, auto mod, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return al_cons(mod, stk);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      const auto kh = al_head(cl);
      const auto m1 = al_if(al_is_pair(kh), [&]() { return xa_par_preintern_case_keys(kh, mod); }, [&]() { return xa_par_preintern_case_key(kh, mod); });
      return xa_par_preintern_case_cls(al_tail(cls), m1, al_cons(al_tail(cl), stk));
    } else {
      return xa_par_preintern_case_cls(al_tail(cls), mod, stk);
    }
  }
}

/// Pre-intern one node directly along list spines, skipping symbol/fixnum heads with zero stack consing while
/// preserving exact left-to-right literal intern order.
[[nodiscard]] AlVal xa_par_preintern_node(auto cur, auto rem, auto mod) {
  if (al_is_pair(cur)) {
    const auto hd = al_head(cur);
    const auto tl = al_tail(cur);
    if (al_eq(hd, al_sym("quote"))) {
      const auto m1 = [&]() -> AlVal {
        if (al_is_pair(tl)) {
          const auto qv = al_head(tl);
          if (al_is_str(qv)) {
            return al_tail(xa_cmod_intern_str(qv, mod));
          } else if (al_is_int(qv)) {
            if (al_truthy(xa_fixnum_fits(qv))) {
              return mod;
            } else {
              return al_tail(xa_cmod_intern_big(al_str(qv), mod));
            }
          } else if (al_is_sym(qv) && (!al_is_null(qv)) && (!(al_eq(qv, true)))) {
            return al_tail(xa_cmod_intern_sym(al_str(qv), mod));
          } else {
            return mod;
          }
        } else {
          return mod;
        }
      }();
      if (al_is_null(rem)) {
        return m1;
      } else {
        return xa_par_preintern_node(al_head(rem), al_tail(rem), m1);
      }
    } else if (al_eq(hd, al_sym("case")) && al_is_pair(tl)) {
      const auto pr = xa_par_preintern_case_cls(al_tail(tl), mod, al_cons(al_head(tl), rem));
      return xa_par_preintern_loop(al_tail(pr), al_head(pr));
    } else if (al_is_pair(hd)) {
      return xa_par_preintern_node(
        hd,
        al_if(al_is_null(tl), [&]() { return rem; }, [&]() { return al_cons(tl, rem); }),
        mod
      );
    } else if (al_is_sym(hd) || al_is_null(hd)) {
      if (!al_is_null(tl)) {
        return xa_par_preintern_node(tl, rem, mod);
      } else if (al_is_null(rem)) {
        return mod;
      } else {
        return xa_par_preintern_node(al_head(rem), al_tail(rem), mod);
      }
    } else if (al_is_str(hd)) {
      const auto m1 = al_tail(xa_cmod_intern_str(hd, mod));
      if (!al_is_null(tl)) {
        return xa_par_preintern_node(tl, rem, m1);
      } else if (al_is_null(rem)) {
        return m1;
      } else {
        return xa_par_preintern_node(al_head(rem), al_tail(rem), m1);
      }
    } else if (al_is_int(hd)) {
      const auto m1 = al_if(al_truthy(xa_fixnum_fits(hd)), [&]() { return mod; }, [&]() { return al_tail(xa_cmod_intern_big(al_str(hd), mod)); });
      if (!al_is_null(tl)) {
        return xa_par_preintern_node(tl, rem, m1);
      } else if (al_is_null(rem)) {
        return m1;
      } else {
        return xa_par_preintern_node(al_head(rem), al_tail(rem), m1);
      }
    } else if (al_is_vec(hd)) {
      return xa_par_preintern_loop(
        xa_par_push_vec(
          hd,
          (al_len(hd) - int64_t{1}),
          al_if(al_is_null(tl), [&]() { return rem; }, [&]() { return al_cons(tl, rem); })
        ),
        mod
      );
    } else if (!al_is_null(tl)) {
      return xa_par_preintern_node(tl, rem, mod);
    } else if (al_is_null(rem)) {
      return mod;
    } else {
      return xa_par_preintern_node(al_head(rem), al_tail(rem), mod);
    }
  } else if (al_is_str(cur)) {
    const auto m1 = al_tail(xa_cmod_intern_str(cur, mod));
    if (al_is_null(rem)) {
      return m1;
    } else {
      return xa_par_preintern_node(al_head(rem), al_tail(rem), m1);
    }
  } else if (al_is_int(cur)) {
    const auto m1 = al_if(al_truthy(xa_fixnum_fits(cur)), [&]() { return mod; }, [&]() { return al_tail(xa_cmod_intern_big(al_str(cur), mod)); });
    if (al_is_null(rem)) {
      return m1;
    } else {
      return xa_par_preintern_node(al_head(rem), al_tail(rem), m1);
    }
  } else if (al_is_vec(cur)) {
    return xa_par_preintern_loop(xa_par_push_vec(cur, (al_len(cur) - int64_t{1}), rem), mod);
  } else if (al_is_null(rem)) {
    return mod;
  } else {
    return xa_par_preintern_node(al_head(rem), al_tail(rem), mod);
  }
}

/// Visit literals in source order so parallel workers share the same pre-assigned IDs.
[[nodiscard]] AlVal xa_par_preintern_loop(auto stk, auto mod) {
  if (al_is_null(stk)) {
    return mod;
  } else {
    return xa_par_preintern_node(al_head(stk), al_tail(stk), mod);
  }
}

/// Pre-intern literals across all module functions (including `--trace` wrappers) prior to 4-way parallel codegen.
[[nodiscard]] AlVal xa_par_preintern_defuns(auto names, auto mod) {
  if (al_is_null(names)) {
    return mod;
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto tr = xa_maybe_trace_fn(fname, al_nth(int64_t{2}, frec), al_nth(int64_t{3}, frec), mod);
    return xa_par_preintern_defuns(
      al_tail(names),
      xa_par_preintern_loop(al_list(al_tail(tr)), mod)
    );
  }
}

/// Merge parallel worker chunk outputs in `[idx, end-idx)` (relocated code/vecs, labels, cold IR, interned literals, data) into the master module.
[[nodiscard]] AlVal xa_par_merge_chunks_range(auto res_vec, auto idx, auto end_idx, auto mod1b, auto vbase, auto pos, auto gtbl, auto acc, auto cold, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data, auto keep_vec_p) {
  if (idx >= end_idx) {
    const auto mod2 = xa_cmod_upd(
      mod1b,
      al_sym(":code"),
      nullptr,
      al_sym(":cold"),
      cold,
      al_sym(":id"),
      (xa_cmod_xcmid(mod1b) + ((end_idx + int64_t{1}) * int64_t{10000000})),
      al_sym(":lams"),
      nullptr,
      al_sym(":syms"),
      syms,
      al_sym(":symord"),
      symord,
      al_sym(":strs"),
      strs,
      al_sym(":strord"),
      strord,
      al_sym(":bigs"),
      bigs,
      al_sym(":bigord"),
      bigord,
      al_sym(":quos"),
      quos,
      al_sym(":data"),
      data
    );
    return al_cons(mod2, al_list(pos, gtbl, acc));
  } else {
    const auto cres = al_at(res_vec, idx);
    const auto cpos = al_nth(int64_t{0}, cres);
    const auto plen = al_nth(int64_t{1}, cres);
    const auto pvec = al_nth(int64_t{2}, cres);
    const auto rels = al_nth(int64_t{3}, cres);
    const auto sdefs = al_nth(int64_t{4}, cres);
    const auto cvbase = al_fx_add(vbase, pos);
    const auto gtbl1 = xa_rt_bss_bind_labels(sdefs, cvbase, gtbl);
    const auto acc1 = [&]() -> AlVal {
      if (al_truthy(keep_vec_p)) {
        if (plen == int64_t{0}) {
          return acc;
        } else {
          return al_cons(std::vector<AlVal>{pvec, plen, rels, cvbase}, acc);
        }
      } else {
        return xa_par_unpack_pvec(
          pvec,
          int64_t{0},
          plen,
          al_fx_sub(plen, int64_t{1}),
          rels,
          cvbase,
          acc
        );
      }
    }();
    const auto cold1 = xa_append_fast(al_nth(int64_t{5}, cres), cold);
    const auto csyms = al_nth(int64_t{6}, cres);
    const auto cstrs = al_nth(int64_t{7}, cres);
    const auto cbigs = al_nth(int64_t{8}, cres);
    const auto syms1 = xa_par_merge_intern_map(csyms, syms);
    const auto symord1 = xa_append_fast(csyms, symord);
    const auto strs1 = xa_par_merge_intern_map(cstrs, strs);
    const auto strord1 = xa_append_fast(cstrs, strord);
    const auto bigs1 = xa_par_merge_intern_map(cbigs, bigs);
    const auto bigord1 = xa_append_fast(cbigs, bigord);
    const auto quos1 = xa_append_fast(al_nth(int64_t{9}, cres), quos);
    const auto data1 = xa_append_fast(al_nth(int64_t{10}, cres), data);
    return xa_par_merge_chunks_range(
      res_vec,
      al_fx_add(idx, int64_t{1}),
      end_idx,
      xa_dws_merge_dbg_cmod(mod1b, cres, int64_t{11}),
      vbase,
      al_fx_add(pos, cpos),
      gtbl1,
      acc1,
      cold1,
      syms1,
      symord1,
      strs1,
      strord1,
      bigs1,
      bigord1,
      quos1,
      data1,
      keep_vec_p
    );
  }
}

/// Merge all parallel worker chunk outputs in `res-vec` into the master module.
[[nodiscard]] AlVal xa_par_merge_chunks_opts(auto res_vec, auto idx, auto mod1b, auto vbase, auto pos, auto gtbl, auto acc, auto cold, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data, auto keep_vec_p) {
  return xa_par_merge_chunks_range(
    res_vec,
    idx,
    al_len(res_vec),
    mod1b,
    vbase,
    pos,
    gtbl,
    acc,
    cold,
    syms,
    symord,
    strs,
    strord,
    bigs,
    bigord,
    quos,
    data,
    keep_vec_p
  );
}

/// Whether `xa-o2-precheck-types-with` checks anything (it returns non-nil exactly then).
[[nodiscard]] AlVal xa_o2_precheck_applies_p(auto mod) {
  return (!(al_truthy(xa_cmod_no_typecheck_p(mod)) ||
    al_truthy(xa_typ_table_empty_p(xa_cmod_typtbl(mod)))));
}

/// Run a deferred frontend type check: `(o2pre mod mres)` (the `-O2` declared-type precheck) or `(gtyp names funs tops
/// ft2 st0 msets wlim)` (the generic checker over the pre-strip bodies). Both only validate, raising on a type error, so
/// this returns `t`.
[[nodiscard]] AlVal xa_air_run_deferred_chk(auto chk) {
  if (al_is_null(chk)) {
    return true;
  } else if (al_eq(al_head(chk), al_sym("o2pre"))) {
    [[maybe_unused]] const auto _m = xa_o2_precheck_types_with(al_nth(int64_t{1}, chk), al_nth(int64_t{2}, chk));
    return true;
  } else {
    [[maybe_unused]] const auto _g = xa_gtyp_check_mod_lim(
      al_nth(int64_t{1}, chk),
      al_nth(int64_t{2}, chk),
      al_nth(int64_t{3}, chk),
      al_nth(int64_t{4}, chk),
      al_nth(int64_t{5}, chk),
      al_nth(int64_t{6}, chk),
      al_nth(int64_t{7}, chk)
    );
    return true;
  }
}

/// Type-check declared annotations on the un-rewritten module before `-O2` transforms can simplify expressions away,
/// reusing precomputed `mres-tbl` entries during fixparam inference.
[[nodiscard]] AlVal xa_o2_precheck_types_with(auto mod, auto mres_tbl) {
  if (al_truthy(xa_cmod_no_typecheck_p(mod)) ||
    al_truthy(xa_typ_table_empty_p(xa_cmod_typtbl(mod)))) {
    return nullptr;
  } else {
    return xa_infer_types_mod_opts(xa_infer_fixparams_with(mod, mres_tbl), true, nullptr);
  }
}

/// Dispatch AArch64 W^X JIT compilation to the AIR AArch64 backend.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_a64_to_jit(auto forms, auto symalist, auto jitvbase) {
  return xa_be_a64_compile_jit(forms, symalist, jitvbase);
}

/// Dispatch sandboxed AArch64 W^X JIT compilation to the AIR AArch64 backend.
// effects: !io
[[nodiscard]] AlVal xa_compile_air_a64_to_jit_sandbox(auto forms0, auto symalist, auto jitvbase, auto caps) {
  return xa_be_a64_compile_jit_sandbox(forms0, symalist, jitvbase, caps);
}

/// Dispatch x86-64 W^X JIT compilation to the AIR x86-64 backend.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_x64_to_jit(auto forms, auto symalist, auto jitvbase) {
  return xa_be_x64_compile_jit(forms, symalist, jitvbase);
}

/// Dispatch sandboxed x86-64 W^X JIT compilation to the AIR x86-64 backend.
// effects: !io
[[nodiscard]] AlVal xa_compile_air_x64_to_jit_sandbox(auto forms0, auto symalist, auto jitvbase, auto caps) {
  return xa_be_x64_compile_jit_sandbox(forms0, symalist, jitvbase, caps);
}

/// Find the JIT host's runtime architecture marker in its `rt_jit_symtab` alist: `air-a64` (AArch64 takes precedence
/// if both markers are present), `air-x64`, or nil when the table carries neither marker. `xa-jit-sym-skip` with the
/// marker lengths 13 and 17 (mask 139264) jumps between the only entries a marker name could match.
[[nodiscard]] AlVal xa_jit_host_kind(auto symalist, auto air_x64_p) {
  const auto c = xa_jit_sym_skip(symalist, int64_t{139264});
  if (al_is_null(c)) {
    if (al_truthy(air_x64_p)) {
      return al_sym("air-x64");
    } else {
      return nullptr;
    }
  } else if (al_equal(al_head(al_head(c)), "__xa_arch_a64")) {
    return al_sym("air-a64");
  } else if (al_equal(al_head(al_head(c)), "__xa_arch_x64_air")) {
    return xa_jit_host_kind(al_tail(c), true);
  } else {
    return xa_jit_host_kind(al_tail(c), air_x64_p);
  }
}

/// Embedded-stdlib functions a demand-compiled `--jit-aln` unit keeps as roots: every hook the whole-program JIT
/// shake keeps (`xa-shake-mod`), the variadic `apply` proper-list guard, and the AIR builds' hook-mask roots
/// (`xa-air-std-roots`), since lowering may call them by label; a root the program does not define is ignored.
[[nodiscard]] AlVal xa_jit_aln_std_roots(auto mod, auto uforms) {
  const auto aot = xa_air_std_roots(
    nullptr,
    xa_air_needed_hook_mask(uforms, nullptr, nullptr),
    xa_cmod_trace_fn(mod)
  );
  return al_cons("xa-std-proper-list-p", al_cons("xa-std-parse-lisp", al_cons("xa-std-format-sexp", al_cons("xa-std-format-program", al_cons("xa-std-sort-keys", al_cons("xa-std-f64-parse", aot))))));
}

/// Restrict a fully checked JIT module to the functions reachable from `entry`, the top-level forms and the stdlib
/// roots (BFS over the call graph, as AIR builds shake); lowering and codegen then see only the kept functions.
[[nodiscard]] AlVal xa_jit_aln_demand_shake(auto mod, auto uforms, auto entry) {
  const auto r0 = xa_shake_seed_names(
    xa_jit_aln_std_roots(mod, uforms),
    xa_cmod_xcmfuns(mod),
    nullptr,
    nullptr
  );
  return xa_shake_mod_finish(mod, al_list(entry), r0);
}

/// True when the module declares an `extern-c` or `export-c` binding. The x86-64 JIT host links no FFI runtime, so such
/// a unit keeps the whole-program compile and fails exactly as it does, unreachable FFI calls included.
[[nodiscard]] AlVal xa_jit_aln_ffi_p(auto mod) {
  const auto ffi = xa_cmod_ffi(mod);
  return (al_is_pair(ffi) && ((!al_is_null(al_head(ffi))) || (!al_is_null(al_tail(ffi)))));
}

/// Scan instructions `i..n-1` of one AIR block: nil on a `call.ext`/`call.ext.raw` (an FFI call the JIT cannot link),
/// else `need` extended with the name of every `call.rt` runtime target.
[[nodiscard]] AlVal xa_jit_aln_scan_insts(auto insts, auto i, auto n, auto need) {
  if (i >= n) {
    return need;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(ins);
    if (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw")) {
      return nullptr;
    } else if (al_equal(op, "call.rt")) {
      const auto a0 = al_head(xa_air_inst_args(ins));
      const auto nm = al_if((al_is_pair(a0) && al_eq(al_head(a0), al_sym("imm-sym"))), [&]() { return al_nth(int64_t{1}, a0); }, [&]() { return nullptr; });
      return xa_jit_aln_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_if((al_is_str(nm) && (!(al_has(need, nm)))), [&]() { return al_put(need, nm, true); }, [&]() { return need; })
      );
    } else {
      return xa_jit_aln_scan_insts(insts, al_fx_add(i, int64_t{1}), n, need);
    }
  }
}

/// Scan blocks `i..n-1` of one AIR function with `xa-jit-aln-scan-insts` (nil stays nil).
[[nodiscard]] AlVal xa_jit_aln_scan_blks(auto blks, auto i, auto n, auto need) {
  if (al_is_null(need)) {
    return nullptr;
  } else if (i >= n) {
    return need;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
    return xa_jit_aln_scan_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_jit_aln_scan_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), need)
    );
  }
}

/// Scan every function of a lowered AIR module: the set of `call.rt` target names, or nil on an FFI call.
[[nodiscard]] AlVal xa_jit_aln_scan_fns(auto fns, auto need) {
  if (al_is_null(need)) {
    return nullptr;
  } else if (al_is_null(fns)) {
    return need;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_jit_aln_scan_fns(
      al_tail(fns),
      xa_jit_aln_scan_blks(blks, int64_t{0}, xa_air_v_nblks(blks), need)
    );
  }
}

/// `vec` or `map` when quoted datum `qv` is a cons headed by the `__xa_vec_lit` / `__xa_map_lit` literal tag that
/// `xa-init-build-qval` decodes, else nil.
[[nodiscard]] AlVal xa_jit_aln_qtag(auto qv) {
  if (al_is_pair(qv) && al_is_sym(al_head(qv))) {
    const auto s = al_str(al_head(qv));
    if (al_equal(s, "__xa_vec_lit")) {
      return al_sym("vec");
    } else if (al_equal(s, "__xa_map_lit")) {
      return al_sym("map");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Push the elements of a quoted list spine and its tail onto `stk`, stopping like `xa-be-a64-q-list-split` at a cell headed
/// by a literal tag (the init builder decodes that tail as a vector or map literal).
[[nodiscard]] AlVal xa_jit_aln_qspine(auto xs, auto stk) {
  if (!al_is_pair(xs)) {
    return al_cons(xs, stk);
  } else if (!al_is_null(xa_jit_aln_qtag(xs))) {
    return al_cons(xs, stk);
  } else {
    return xa_jit_aln_qspine(al_tail(xs), al_cons(al_head(xs), stk));
  }
}

/// Push the entries of a quoted map literal's pair list onto `stk`, or `bad` unless it is a proper list whose every
/// entry builds a cons (`rt_b_map_from_pairs` raises "Expected pair" at JIT init on anything else; conservative).
[[nodiscard]] AlVal xa_jit_aln_qmap_entries(auto pairs, auto stk) {
  if (al_is_null(pairs)) {
    return stk;
  } else if (!al_is_pair(pairs)) {
    return al_sym("bad");
  } else if ((!al_is_pair(al_head(pairs))) || (!al_is_null(xa_jit_aln_qtag(al_head(pairs))))) {
    return al_sym("bad");
  } else {
    return xa_jit_aln_qmap_entries(al_tail(pairs), al_cons(al_head(pairs), stk));
  }
}

/// True when every quoted datum on `stk` (normalized as `xa-cmod-add-quote` receives it) builds at JIT init without
/// error: the atoms `xa-init-build-qval` accepts, proper `__xa_vec_lit` element lists, list spines and map literals
/// whose entries are conses. Anything else is reported unsafe.
[[nodiscard]] AlVal xa_jit_aln_qv_ok_p(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto qv = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_null(qv) || al_is_int(qv) || al_is_str(qv) || al_is_sym(qv) || al_is_f64(qv)) {
      return xa_jit_aln_qv_ok_p(rest);
    } else if (!al_is_pair(qv)) {
      return nullptr;
    } else {
      const auto xar_case_k = xa_jit_aln_qtag(qv);
      if (al_equal(xar_case_k, al_sym("vec"))) {
        if (xa_chk_plen(al_tail(qv), int64_t{0}) < int64_t{0}) {
          return nullptr;
        } else {
          return xa_jit_aln_qv_ok_p(xa_append_fast(al_tail(qv), rest));
        }
      } else if (al_equal(xar_case_k, al_sym("map"))) {
        const auto s2 = xa_jit_aln_qmap_entries(al_tail(qv), rest);
        if (al_eq(s2, al_sym("bad"))) {
          return nullptr;
        } else {
          return xa_jit_aln_qv_ok_p(s2);
        }
      } else {
        return xa_jit_aln_qv_ok_p(xa_jit_aln_qspine(qv, rest));
      }
    }
  }
}

/// True when elements `i..n-1` of a typed-vector data payload are all fixnums.
[[nodiscard]] AlVal xa_jit_aln_tvec_loop(auto v, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto x = al_vec_ref(v, i);
    return al_and(al_is_int(x), [&]() -> AlVal { return xa_fixnum_fits(x); });
  }())) {
    return xa_jit_aln_tvec_loop(v, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// True when every data item of a lowered module (`(label kind payload)`) is one the x86-64 backend emits and the JIT
/// init builds without error: quoted pair/vector/map literals pass `xa-jit-aln-qv-ok-p`, typed-vector payloads are nil
/// or vectors of fixnums, and other kinds never fail.
[[nodiscard]] AlVal xa_jit_aln_data_ok_p(auto items) {
  if (al_is_null(items)) {
    return true;
  } else {
    const auto it = al_head(items);
    const auto kind = al_nth(int64_t{1}, it);
    const auto payload = al_nth(int64_t{2}, it);
    const auto ok = [&]() -> AlVal {
      if (al_equal(kind, "pair") || al_equal(kind, "vec") || al_equal(kind, "map")) {
        return xa_jit_aln_qv_ok_p(al_list(xa_be_x64_norm_qval(payload)));
      } else if (al_equal(kind, "u8-vec") || al_equal(kind, "i32-vec") || al_equal(kind, "i64-vec")) {
        return al_or(
          al_is_null(payload),
          [&]() -> AlVal {
            return al_and(
              al_is_vec(payload),
              [&]() -> AlVal {
                return xa_jit_aln_tvec_loop(payload, int64_t{0}, al_len(payload));
              }
            );
          }
        );
      } else {
        return true;
      }
    }();
    if (al_truthy(ok)) {
      return xa_jit_aln_data_ok_p(al_tail(items));
    } else {
      return nullptr;
    }
  }
}

/// True when the whole module, lowered for diagnostics, holds something whose codegen, linking or init could fail:
/// an FFI call, a `call.rt` target missing from the host JIT symbol table, or quoted/typed-vector data the init could
/// reject. Such a unit keeps the whole-program compile, so unreachable code fails exactly as it does there.
[[nodiscard]] AlVal xa_jit_aln_whole_p(auto hmod, auto symalist) {
  const auto need = xa_jit_aln_scan_fns(xa_air_mod_funcs(hmod), AlMap{});
  if (al_is_null(need)) {
    return true;
  } else if (!al_truthy(xa_jit_aln_data_ok_p(xa_air_mod_data(hmod)))) {
    return true;
  } else if (al_len(need) == int64_t{0}) {
    return nullptr;
  } else {
    return (!(al_len(xa_jit_ext_table(symalist, need)) == al_len(need)));
  }
}

/// Demand-driven x86-64 compile of the top-level `--jit-aln <file> --call <entry>` unit: every front-end, lowering,
/// codegen, link and init diagnostic of the whole program fires as in the whole-program compile (`xa-jit-aln-canon`).
/// After user macro expansion the overlapped pipeline (`xa-jit-aln-overlap`) runs; if it raises anything, the
/// backend's whole-program JIT front end and the canonical demand compile run instead, outside the trap, so every
/// error (and which error wins) is exactly the canonical one. User macros are pure (sandboxed expanders), so the
/// fallback may expand them again.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_jit_aln_compile_x64(auto forms, auto symalist, auto jitvbase, auto entry) {
  const auto upm = xa_expand_user_macros_pm(forms, nullptr, nullptr);
  const auto uforms = al_head(upm);
  const auto pm = al_tail(upm);
  const auto embed = al_or(
    xa_forms_use_std_p(al_list(uforms)),
    [&]() -> AlVal {
      return xa_air_rest_apply_plp_p(uforms);
    }
  );
  const auto r = al_try([=]() -> AlVal {
    return xa_jit_aln_overlap(uforms, embed, symalist, jitvbase, entry, pm);
  });
  if (al_equal(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    const auto fr = xa_be_x64_jit_frontend(forms);
    return xa_jit_aln_canon(al_head(fr), al_tail(fr), symalist, jitvbase, entry);
  }
}

/// Function count from which `xa-jit-x64-from-cmod` fans its optimizer and codegen out over the worker pool
/// (`xa-air-opt-hl-fns`, `xa-be-x64-jit-compile-irs`). A parallel map nested in a pool task runs inline, so a module
/// this large compiles on the calling thread after the overlapped checks rather than inside one of their tasks (the
/// checks themselves, and the diagnostics lowering, are single-threaded).
[[nodiscard]] AlVal xa_jit_aln_par_min() {
  return int64_t{24};
}

/// W^X JIT entry the runtime looks up by name: compile user forms into a relocatable code/data payload at `jitvbase`
/// with the AIR backend matching the host runtime's architecture marker; raises when the host carries no marker.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_jit_compile(auto forms, auto symalist, auto jitvbase) {
  const auto xar_case_k = xa_jit_host_kind(symalist, nullptr);
  if (al_equal(xar_case_k, al_sym("air-a64"))) {
    return xa_be_a64_compile_jit(forms, symalist, jitvbase);
  } else if (al_equal(xar_case_k, al_sym("air-x64"))) {
    return xa_jit_x64_compile(forms, symalist, jitvbase);
  } else {
    throw std::runtime_error(al_str("xa-jit-compile: the JIT host runtime carries no architecture marker"));
  }
}

/// W^X JIT entry `rt_w2s_jit_cli_exec` alone calls (out of band, by export name) for the top-level
/// `--jit-aln <file> --call <entry>` unit; nested `xa-jit-call` compiles and source forms cannot reach it. The x86-64
/// backend compiles only what `entry` and the top-level forms reach (`xa-jit-aln-compile-x64`); AArch64 compiles the
/// whole program.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_jit_compile_demand(auto forms, auto symalist, auto jitvbase, auto entry) {
  const auto xar_case_k = xa_jit_host_kind(symalist, nullptr);
  if (al_equal(xar_case_k, al_sym("air-a64"))) {
    return xa_be_a64_compile_jit(forms, symalist, jitvbase);
  } else if (al_equal(xar_case_k, al_sym("air-x64"))) {
    if (al_is_str(entry) && (al_len(entry) > int64_t{0})) {
      return xa_jit_aln_compile_x64(forms, symalist, jitvbase, entry);
    } else {
      return xa_jit_x64_compile(forms, symalist, jitvbase);
    }
  } else {
    throw std::runtime_error(al_str("xa-jit-compile: the JIT host runtime carries no architecture marker"));
  }
}

/// Sandbox source shape/cost guard. Compilation runs before fuel applies and the compiler recurses over the
/// source shape, so hostile sources could (a) overflow the native stack of the host/daemon (nested ~10^5
/// deep, one list ~10^5 wide, or a few hundred wide levels whose pending cdr frames add up) or (b) burn
/// minutes of compile CPU in super-linear paths: n-ary + - * (quadratic desugaring, ~0.6 s at 1024 args),
/// nested lambdas (closure conversion ~cubic in the nesting depth, ~20 s at depth 250) and lambdas that
/// capture many variables (~0.14 ms per captured reference per enclosing lambda, ~10 s at 2000 x 24).
/// Iterative walk (explicit stack of (form depth lambda-ctx)); every list element sits one level below its
/// list (quoted data counts too). Limits: nesting depth 256, 2048 elements per list, 10000 list elements in
/// total, lambda nesting depth 24, sum over (+ - *) forms of (argument count)^2 <= 131072 (one 362-argument
/// form), and a lambda-capture budget of 1500 (every symbol element inside a lambda, call heads included --
/// captured variables can be called, `(v0) (v1) ...` --, counts once per enclosing lambda: an upper bound on
/// the captured references). Worst-case compile time at the limits is
/// ~0.5 s (many distinct quoted symbols dominate). The loop returns t or the error text.
[[nodiscard]] AlVal xa_sbx_push_kids(auto x, auto d, auto ld, auto inq, auto wlim, auto n, auto syms, auto stk) {
  if (al_is_pair(x)) {
    if (n >= wlim) {
      return "wide";
    } else {
      const auto stk1 = al_if(al_is_pair(al_head(x)), [&]() { return al_cons(al_list(al_head(x), d, ld, inq), stk); }, [&]() { return stk; });
      const auto syms1 = al_if(al_is_sym(al_head(x)), [&]() { return (syms + int64_t{1}); }, [&]() { return syms; });
      return xa_sbx_push_kids(al_tail(x), d, ld, inq, wlim, (n + int64_t{1}), syms1, stk1);
    }
  } else {
    return al_list(stk, n, syms);
  }
}

/// Check whether a list form's head is a symbol matching `nm` for sandbox source shape/cost guards.
[[nodiscard]] AlVal xa_sbx_head_is(auto form, auto nm) {
  if (al_is_pair(form)) {
    const auto hd = al_head(form);
    if (al_is_sym(hd)) {
      return al_equal(al_str(hd), nm);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Check whether a form is an n-ary `+`, `-`, or `*` expression subject to the quadratic argument budget.
[[nodiscard]] AlVal xa_sbx_arith_head_p(auto form) {
  if (al_truthy(xa_sbx_head_is(form, "+"))) {
    return true;
  } else if (al_truthy(xa_sbx_head_is(form, "-"))) {
    return true;
  } else {
    return xa_sbx_head_is(form, "*");
  }
}

/// Return the canonical error message for sandbox sources exceeding nesting depth or list-element size limits.
[[nodiscard]] AlVal xa_sbx_msg_shape() {
  return "Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)";
}

/// Return the canonical error message for sandbox sources exceeding arithmetic, lambda-depth, or capture-budget limits.
[[nodiscard]] AlVal xa_sbx_msg_cost() {
  return "Sandbox source too expensive to compile (n-ary + - * argument budget, lambda nesting > 24 or lambda capture budget exceeded)";
}

/// Update total element count, quadratic arithmetic weight, and lambda-capture budget after expanding one list node.
[[nodiscard]] AlVal xa_sbx_step(auto r, auto form, auto ld, auto tot, auto wtot, auto lw, auto maxd) {
  const auto tot2 = (tot + al_nth(int64_t{1}, r));
  if (tot2 > int64_t{10000}) {
    return xa_sbx_msg_shape();
  } else {
    const auto argc = (al_nth(int64_t{1}, r) - int64_t{1});
    const auto w2 = al_if(al_truthy(xa_sbx_arith_head_p(form)), [&]() { return (wtot + (argc * argc)); }, [&]() { return wtot; });
    const auto lw2 = (lw + (ld * al_nth(int64_t{2}, r)));
    if (w2 > int64_t{131072}) {
      return xa_sbx_msg_cost();
    } else if (lw2 > int64_t{1500}) {
      return xa_sbx_msg_cost();
    } else {
      return xa_sbx_depth_loop(al_head(r), maxd, tot2, w2, lw2);
    }
  }
}

/// Iterative worklist checker enforcing nesting depth, list width, total size, lambda depth, and compile-cost budgets on sandbox input.
[[nodiscard]] AlVal xa_sbx_depth_loop(auto stk, auto maxd, auto tot, auto wtot, auto lw) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto top = al_head(stk);
    const auto form = al_head(top);
    const auto d = al_nth(int64_t{1}, top);
    const auto ld = (al_nth(int64_t{2}, top) + (al_truthy(xa_sbx_head_is(form, "lambda")) ? int64_t{1} : int64_t{0}));
    const auto inq = al_or(al_nth(int64_t{3}, top), [&]() -> AlVal { return xa_sbx_head_is(form, "quote"); });
    if (d > maxd) {
      return xa_sbx_msg_shape();
    } else if (ld > int64_t{24}) {
      return xa_sbx_msg_cost();
    } else {
      const auto r = xa_sbx_push_kids(
        form,
        (d + int64_t{1}),
        ld,
        inq,
        (al_truthy(inq) ? int64_t{4096} : int64_t{2048}),
        int64_t{0},
        int64_t{0},
        al_tail(stk)
      );
      if (al_is_str(r)) {
        return xa_sbx_msg_shape();
      } else {
        return xa_sbx_step(r, form, ld, tot, wtot, lw, maxd);
      }
    }
  }
}

/// Validate sandbox source shape and compile-cost limits before running macro expansion or codegen.
[[nodiscard]] AlVal xa_sbx_check_depth(auto forms) {
  const auto r = xa_sbx_depth_loop(
    al_list(al_list(forms, int64_t{0}, int64_t{0}, nullptr)),
    int64_t{256},
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  if (al_is_str(r)) {
    throw std::runtime_error(al_str(r));
  } else {
    return true;
  }
}

/// Sandbox JIT entry the runtime looks up by name: the hardened AIR sandbox compile (AST shape/cost limits, purity,
/// capability isolation, fuel checks, no defmacro) for the host runtime's architecture, routed like `xa-jit-compile`.
// effects: !io
[[nodiscard]] AlVal xa_jit_compile_sandbox(auto forms0, auto symalist, auto jitvbase, auto caps) {
  const auto xar_case_k = xa_jit_host_kind(symalist, nullptr);
  if (al_equal(xar_case_k, al_sym("air-a64"))) {
    return xa_be_a64_compile_jit_sandbox(forms0, symalist, jitvbase, caps);
  } else if (al_equal(xar_case_k, al_sym("air-x64"))) {
    return xa_be_x64_compile_jit_sandbox(forms0, symalist, jitvbase, caps);
  } else {
    throw std::runtime_error(al_str("xa-jit-compile-sandbox: the JIT host runtime carries no architecture marker"));
  }
}

/// The first cell of `symalist` (or nil) whose entry name is a string with length bit set in `lmask` (lengths of 60
/// and more always pass), see `xa-jit-sym-len-mask`. A call-free loop (one tag and one length test per entry, no string
/// comparison or hashing) that walks the ~1,170-entry runtime alist in registers; it takes `(car (car cell))` of every
/// cell it passes, so a malformed alist raises exactly where a name-comparing walk would.
// local
[[nodiscard]] AlVal xa_jit_sym_skip(auto symalist, auto lmask) {
  if (al_is_null(symalist)) {
    return nullptr;
  } else {
    const auto nm = al_head(al_head(symalist));
    if (al_is_str(nm) &&
      al_truthy([&]() -> AlVal {
        const auto n = al_len(nm);
        return ((n >= int64_t{60}) || (!((lmask & al_shl(int64_t{1}, n)) == int64_t{0})));
      }())) {
      return symalist;
    } else {
      return xa_jit_sym_skip(al_tail(symalist), lmask);
    }
  }
}

/// Bit `n` of the result is set for every name length `n` < 60 in `names`; -1 (every bit) once a name is 60 bytes or
/// longer, so `xa-jit-sym-skip` can rule out an alist entry by its length alone without missing a needed name.
// local
[[nodiscard]] AlVal xa_jit_sym_len_mask(auto names, auto mask) {
  if (al_is_null(names)) {
    return mask;
  } else if (mask < int64_t{0}) {
    return mask;
  } else {
    const auto n = al_len(al_head(names));
    return xa_jit_sym_len_mask(
      al_tail(names),
      al_if((n < int64_t{60}), [&]() { return (mask | al_shl(int64_t{1}, n)); }, [&]() { return int64_t{-1}; })
    );
  }
}

/// Bind the host symbols in `need` to their `rt_jit_symtab` addresses in one walk over `symalist`, inserting exactly
/// what `xa-be-x64-jit-ext-need` inserts in the same order (only names in `need`; a later duplicate wins), so the
/// external table and the linked bytes are identical. `xa-jit-sym-skip` passes over every entry whose name length bit
/// is clear in `lmask` (`xa-jit-sym-len-mask` of the needed names) without hashing its name: a unit typically needs a
/// handful of the ~1,170 host symbols, so only the few same-length names reach the string-keyed `need` probe.
// local
[[nodiscard]] AlVal xa_jit_ext_bind(auto symalist, auto need, auto lmask, auto tbl) {
  const auto c = xa_jit_sym_skip(symalist, lmask);
  if (al_is_null(c)) {
    return tbl;
  } else {
    const auto ent = al_head(c);
    const auto nm = al_head(ent);
    return xa_jit_ext_bind(
      al_tail(c),
      need,
      lmask,
      al_if(al_has(need, nm), [&]() { return al_put(tbl, nm, al_tail(ent)); }, [&]() { return tbl; })
    );
  }
}

/// The external table of a unit needing the host symbols in `need` (empty when it needs none).
[[nodiscard]] AlVal xa_jit_ext_table(auto symalist, auto need) {
  if (al_len(need) == int64_t{0}) {
    return AlMap{};
  } else {
    return xa_jit_ext_bind(
      symalist,
      need,
      xa_jit_sym_len_mask(al_map_keys(need), int64_t{0}),
      AlMap{}
    );
  }
}

/// `xa-be-x64-emit-jit` (keep the two in step) with the host-symbol table bound by `xa-jit-ext-table`: links user, init
/// and top-level IR plus data into a W^X JIT package at `jitvbase` (user functions precede `xa_init_program`, top-level
/// code and far veneers follow it). The table holds only the externals the unit references (per call, nothing shared
/// or stale across threads or units) and doubles as the assembler seed, so the package is byte-identical to the
/// backend entry's (`xa-compile-air-x64-to-jit`).
[[nodiscard]] AlVal xa_jit_x64_emit(auto u_irs, auto init_ir, auto top_irs, auto udata, auto symalist, auto jitvbase) {
  const auto u_n = xa_be_x64_jit_norm_irs(u_irs, nullptr);
  const auto init_n = xa_norm_insts(init_ir);
  const auto top_n = xa_be_x64_jit_norm_irs(top_irs, nullptr);
  const auto udata_n = xa_norm_insts(udata);
  const auto local_lbls = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = AlMap{};
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_jit_collect_irs_lbls(u_n, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_jit_collect_lbls(init_n, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_jit_collect_irs_lbls(top_n, _x_th_3);
    return xa_be_x64_jit_collect_lbls(udata_n, _x_th_4);
  }();
  const auto need = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = AlMap{};
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_jit_need_irs(u_n, local_lbls, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_jit_need_lbls(init_n, local_lbls, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_jit_need_irs(top_n, local_lbls, _x_th_3);
    return xa_be_x64_jit_need_lbls(udata_n, local_lbls, _x_th_4);
  }();
  const auto ext_tbl = xa_jit_ext_table(symalist, need);
  const auto jc = al_list(local_lbls, ext_tbl, jitvbase);
  const auto sst0 = xa_stream_new(int64_t{0}, ext_tbl);
  const auto r1 = xa_be_x64_jit_stream_irs(u_n, jc, int64_t{0}, AlMap{}, nullptr, sst0);
  const auto r2 = xa_be_x64_jit_stream_irs(
    al_list(init_n),
    jc,
    al_nth(int64_t{1}, r1),
    al_nth(int64_t{2}, r1),
    al_nth(int64_t{3}, r1),
    al_nth(int64_t{0}, r1)
  );
  const auto r3 = xa_be_x64_jit_stream_irs(
    top_n,
    jc,
    al_nth(int64_t{1}, r2),
    al_nth(int64_t{2}, r2),
    al_nth(int64_t{3}, r2),
    al_nth(int64_t{0}, r2)
  );
  const auto ven_rev = al_nth(int64_t{3}, r3);
  const auto sst4 = al_if(al_is_null(ven_rev), [&]() { return al_nth(int64_t{0}, r3); }, [&]() { return xa_stream_add_ir(al_reverse(ven_rev), jitvbase, al_nth(int64_t{0}, r3)); });
  return xa_stream_finish_jit(
    sst4,
    xa_be_x64_jit_rewrite_data(udata_n, local_lbls, ext_tbl, nullptr),
    jitvbase
  );
}

/// `xa-be-x64-compile-jit-from-cmod` (keep the two in step) linked by `xa-jit-x64-emit`: lowers a prepared cmod through
/// AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for sandboxes) to x86-64 and links a W^X
/// JIT package; the top-level function and its lifted lambdas are split past `xa_init_program` like the AOT layout.
[[nodiscard]] AlVal xa_jit_x64_from_cmod(auto cmod0, auto symalist, auto jitvbase) {
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("jit", true, nullptr));
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  const auto data_map = xa_air_build_data_map_loop(xa_air_mod_data(hmod), AlMap{});
  const auto sb = (!al_is_null(xa_cmod_sandbox_p(cmod0)));
  const auto lmod = al_if(al_truthy(sb), [&]() { return xa_air_opt_verify_hmod(true, hmod); }, [&]() { return xa_air_opt_compile_hmod(nullptr, hmod); });
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
  const auto cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
  const auto target = xa_air_ra_target_x64();
  const auto f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), nullptr, nullptr);
  const auto upr = xa_be_x64_jit_compile_irs(
    al_head(f_sp),
    fn_lbl_map,
    data_map,
    cmod0b,
    sb,
    sb,
    (!al_truthy(sb)),
    target,
    nullptr
  );
  const auto tpr = xa_be_x64_jit_compile_irs(
    al_tail(f_sp),
    fn_lbl_map,
    data_map,
    al_tail(upr),
    sb,
    sb,
    nullptr,
    target,
    nullptr
  );
  const auto ipr = xa_be_x64_jit_init_program_ir(al_tail(tpr), top_fn, fn_lbl_map);
  return xa_jit_x64_emit(
    al_head(upr),
    al_tail(ipr),
    al_head(tpr),
    xa_build_user_data(al_head(ipr)),
    symalist,
    jitvbase
  );
}

/// x86-64 W^X JIT compile of raw forms (the backend's whole-program JIT front end, then `xa-jit-x64-from-cmod`).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_jit_x64_compile(auto forms, auto symalist, auto jitvbase) {
  return xa_jit_x64_from_cmod(al_head(xa_be_x64_jit_frontend(forms)), symalist, jitvbase);
}

/// Front end of the overlapped demand compile from the prepared forms `mforms` through the function-caps check: scan,
/// `&rest` lowering, export uniqueness and function caps, the steps `xa-be-x64-jit-frontend` runs between its stdlib
/// prelude and its uniqueness check (keep the two in step; the canonical fallback calls that front end itself).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_jit_aln_fe_mod(auto mforms) {
  const auto no_tc = xa_cli_no_typecheck_p();
  const auto strict_tc = xa_cli_strict_types_p();
  const auto mod0a = xa_cmod_new();
  const auto mod0 = [&]() -> AlVal {
    if (al_truthy(no_tc) || al_truthy(strict_tc)) {
      return xa_cmod_set_o2(
        mod0a,
        al_list(nullptr, nullptr, nullptr, xa_cflags_with_tc(nullptr, no_tc, strict_tc))
      );
    } else {
      return mod0a;
    }
  }();
  const auto mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(mforms, mod0));
  return xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), nullptr);
}

/// `xa-prep-forms-with` of the user-macro-expanded forms for the overlapped compile, returning `(forms . rchk)`. With
/// the stdlib embedded it runs unchanged (`rchk` nil). Otherwise the passes of `xa-prep-forms-opts` run (keep the two
/// in step) without its final reserved-name check, which parses the embedded stdlib; `rchk` (`(uforms . forms)`)
/// hands that check to the overlapped wave, where `xa-jit-aln-chk-prep` reruns the canonical prelude.
[[nodiscard]] AlVal xa_jit_aln_prep_fast(auto uforms, auto embed, auto pm) {
  if (al_truthy(embed)) {
    return al_cons(xa_mod_localize_gen_privs(xa_prep_forms_with(uforms, true), pm), nullptr);
  } else {
    const auto flags = xa_fe_scan_forms_opts(uforms, nullptr);
    const auto forms = al_if((!(al_equal((flags & int64_t{1}), int64_t{0}))), [&]() { return xa_nvl_forms(uforms); }, [&]() { return uforms; });
    const auto hasmod = (!(al_equal((flags & int64_t{2}), int64_t{0})));
    const auto modded = al_if(al_truthy(hasmod), [&]() { return xa_expand_modules(forms); }, [&]() { return forms; });
    const auto expanded0 = [&]() -> AlVal {
      if (al_truthy(hasmod)) {
        return xa_expand_macros(modded);
      } else if (!(al_equal((flags & int64_t{4}), int64_t{0}))) {
        return xa_expand_macros_body(modded, int64_t{0});
      } else if (al_truthy(xa_tr_needs_p(modded))) {
        return xa_expand_macros_body(modded, int64_t{0});
      } else if (al_truthy(xa_ref_needs_p(modded))) {
        return xa_expand_macros_body(modded, int64_t{0});
      } else {
        return modded;
      }
    }();
    const auto expanded = xa_mod_localize_gen_privs(expanded0, pm);
    return al_cons(expanded, al_list(uforms, expanded, pm));
  }
}

/// Deferred half of `xa-jit-aln-prep-fast` (nil: nothing pending): the canonical `xa-prep-forms-with`, reserved-name
/// check included, must reproduce the fast prelude's forms. A reserved name, or any drift between the two preludes,
/// raises and sends the compile down the canonical order; returns t.
[[nodiscard]] AlVal xa_jit_aln_chk_prep(auto rchk) {
  if (al_is_null(rchk)) {
    return true;
  } else if (al_equal(xa_mod_localize_gen_privs(
    xa_prep_forms_with(al_nth(int64_t{0}, rchk), nullptr),
    al_nth(int64_t{2}, rchk)
  ), al_nth(int64_t{1}, rchk))) {
    return true;
  } else {
    throw std::runtime_error(al_str("xa-jit-aln: the fast stdlib prelude differs from xa-prep-forms-with"));
  }
}

/// Canonical demand compile of a checked module: the whole program `full` goes through the same AIR lowering call the
/// whole-program compile makes when the shake drops anything, so every lowering diagnostic fires in code that never
/// runs. A unit with FFI declarations, or whose lowered module `xa-jit-aln-whole-p` flags (codegen, link or init
/// failures the shaken compile would skip), takes the whole-program compile; otherwise only the functions that `entry`
/// and the top-level forms reach are lowered for codegen, optimized, register-allocated and JIT-compiled.
[[nodiscard]] AlVal xa_jit_aln_canon(auto full, auto uforms, auto symalist, auto jitvbase, auto entry) {
  const auto kept = xa_jit_aln_demand_shake(full, uforms, entry);
  if (xa_list_len(xa_cmod_xcmfunord(kept)) == xa_list_len(xa_cmod_xcmfunord(full))) {
    return xa_jit_x64_from_cmod(kept, symalist, jitvbase);
  } else if (al_truthy(xa_jit_aln_ffi_p(full))) {
    return xa_jit_x64_from_cmod(full, symalist, jitvbase);
  } else if (al_eq(xa_jit_aln_diag(full, symalist), al_sym("whole"))) {
    return xa_jit_x64_from_cmod(full, symalist, jitvbase);
  } else {
    return xa_jit_x64_from_cmod(kept, symalist, jitvbase);
  }
}

/// Diagnostics half of a demand compile: lower the whole checked module with the whole-program compile's AIR lowering
/// call (raising the same lowering diagnostics) and report `whole` when `xa-jit-aln-whole-p` finds a codegen, link or
/// init failure the shaken compile would skip, else `kept`.
[[nodiscard]] AlVal xa_jit_aln_diag(auto full, auto symalist) {
  const auto lr = xa_air_l_lower_mod_cmod_opts(
    full,
    xa_air_pick_top_fn(xa_cmod_xcmfuns(full), int64_t{0}),
    al_list("jit", true, nullptr)
  );
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  if (al_truthy(xa_jit_aln_whole_p(hmod, symalist))) {
    return al_sym("whole");
  } else {
    return al_sym("kept");
  }
}

/// `xa-jit-aln-whole-p` evidence of one slice of a module's scanned definitions, lowered exactly as
/// `xa-air-l-lower-mod-cmod-opts` lowers them (the module's resolved signatures `fn-sigs`, FFI callback table `cbt`
/// and options, fresh lowering state) and raising its first lowering error: the slice's `call.rt` target set (nil on
/// an FFI call) consed with whether every data item it produced builds at JIT init.
[[nodiscard]] AlVal xa_jit_aln_diag_chunk(auto defs, auto fn_sigs, auto cbt, auto pure_clo, auto top_fn) {
  if (al_is_null(defs)) {
    return al_cons(AlMap{}, true);
  } else {
    const auto st0 = xa_air_l_mk_st(fn_sigs, cbt, nullptr, int64_t{0});
    const auto st0a = xa_air_l_st_set_opts(st0, pure_clo, nullptr, nullptr, top_fn);
    const auto lr = xa_air_l_lower_defs_loop(defs, st0a, nullptr);
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_cons(xa_jit_aln_scan_fns(al_head(al_tail(lr)), AlMap{}), xa_jit_aln_data_ok_p(al_tail(al_tail(lr))));
    }
  }
}

/// `xa-jit-aln-whole-p` over the per-slice evidence `rs` of `xa-jit-aln-diag-chunk`: t on an FFI call, on data the init
/// could reject, or when the slices' `call.rt` targets are not all bound in `symalist`.
[[nodiscard]] AlVal xa_jit_aln_diag_whole_p(auto rs, auto symalist, auto need) {
  if (al_is_null(rs)) {
    if (al_len(need) == int64_t{0}) {
      return nullptr;
    } else {
      return (!(al_len(xa_jit_ext_table(symalist, need)) == al_len(need)));
    }
  } else if (al_is_null(al_head(al_head(rs)))) {
    return true;
  } else if (!al_truthy(al_tail(al_head(rs)))) {
    return true;
  } else {
    return xa_jit_aln_diag_whole_p(
      al_tail(rs),
      symalist,
      xa_be_wasm_vlh_merge_skip(al_map_keys(al_head(al_head(rs))), al_head(al_head(rs)), need)
    );
  }
}

/// Parallel `xa-jit-aln-diag` of the overlapped demand compile: the whole-program AIR scan of `full` (closed-world
/// analysis and resolved signatures, raising its diagnostics), then its definitions lowered as four LPT-balanced slices
/// in one nested `par-let`, each returning only the small `xa-jit-aln-whole-p` evidence (no lowered CFG crosses
/// threads). Lowering a definition depends only on the scan result, so a slice raises exactly the errors the
/// sequential lowering raises for its definitions (the AOT build lowers whole programs the same way); the effect
/// fixpoint that follows lowering only rewrites effect masks, which no part of the verdict reads.
[[nodiscard]] AlVal xa_jit_aln_diag_par(auto full, auto symalist) {
  const auto op = xa_air_l_cmod_parse_opts(al_list("jit", true, nullptr));
  const auto pure_clo = xa_air_l_cmod_pure_clo_p(full, al_nth(int64_t{1}, op));
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(full), int64_t{0});
  const auto sr = xa_air_l_scan_cmod(full, top_fn, al_nth(int64_t{2}, op));
  if (al_truthy(xa_air_err_p(sr))) {
    throw std::runtime_error(al_str(al_tail(sr)));
  } else {
    const auto fn_sigs = al_nth(int64_t{0}, al_tail(sr));
    const auto cbt = xa_air_l_cb_data_tbl(xa_ffi_collect_callback_map(full));
    const auto ch = xa_air_lpt_partition(
      xa_air_weight_defs_loop(al_nth(int64_t{1}, al_tail(sr)), nullptr),
      int64_t{4}
    );
    const auto rs = [&]() -> AlVal {
      // par-let
      const auto r0 = xa_jit_aln_diag_chunk(al_nth(int64_t{0}, ch), fn_sigs, cbt, pure_clo, top_fn);
      const auto r1 = xa_jit_aln_diag_chunk(al_nth(int64_t{1}, ch), fn_sigs, cbt, pure_clo, top_fn);
      const auto r2 = xa_jit_aln_diag_chunk(al_nth(int64_t{2}, ch), fn_sigs, cbt, pure_clo, top_fn);
      const auto r3 = xa_jit_aln_diag_chunk(al_nth(int64_t{3}, ch), fn_sigs, cbt, pure_clo, top_fn);
      return al_list(r0, r1, r2, r3);
    }();
    if (al_truthy(xa_jit_aln_diag_whole_p(rs, symalist, AlMap{}))) {
      return al_sym("whole");
    } else {
      return al_sym("kept");
    }
  }
}

/// Deferred uniqueness check of the overlapped demand compile: `xa-check-unique-mod` validates and hands back its
/// module unchanged, which this re-verifies (a check that rewrote its module raises here, so the compile falls back
/// to the canonical order); returns t.
[[nodiscard]] AlVal xa_jit_aln_chk_unique(auto mod) {
  if (al_eq(xa_check_unique_mod(mod), mod)) {
    return true;
  } else {
    throw std::runtime_error(al_str("xa-jit-aln: the uniqueness check changed its module"));
  }
}

/// `xa-jit-x64-from-cmod` of `mod` overlapped with the deferred prelude, uniqueness and generic type checks:
/// inside one `par-let` when `mod` compiles sequentially anyway, else after them on the calling thread (see
/// `xa-jit-aln-par-min`).
[[nodiscard]] AlVal xa_jit_aln_checked_compile(auto rchk, auto mod1c, auto gchk, auto mod, auto symalist, auto jitvbase) {
  if (xa_list_len(xa_cmod_xcmfunord(mod)) >= xa_jit_aln_par_min()) {
    [[maybe_unused]] const auto _c = [&]() -> AlVal {
      // par-let
      const auto cr = xa_jit_aln_chk_prep(rchk);
      const auto cu = xa_jit_aln_chk_unique(mod1c);
      const auto cg = xa_air_run_deferred_chk(gchk);
      return al_and(cr, [&]() -> AlVal { return al_and(cu, [&]() -> AlVal { return cg; }); });
    }();
    return xa_jit_x64_from_cmod(mod, symalist, jitvbase);
  } else {
    // par-let
    const auto cr = xa_jit_aln_chk_prep(rchk);
    const auto cu = xa_jit_aln_chk_unique(mod1c);
    const auto cg = xa_air_run_deferred_chk(gchk);
    const auto p = xa_jit_x64_from_cmod(mod, symalist, jitvbase);
    return p;
  }
}

/// Unquoted AST weight of the functions `names` of a module (`funs` records, see `xa-air-expr-weight-loop`), added to
/// `acc` and capped near `lim`.
[[nodiscard]] AlVal xa_jit_aln_mod_weight(auto names, auto funs, auto acc, auto lim) {
  if (al_is_null(names) || (acc >= lim)) {
    return acc;
  } else {
    const auto hit = xa_sb_get(al_head(names), funs);
    return xa_jit_aln_mod_weight(
      al_tail(names),
      funs,
      al_if(al_is_null(hit), [&]() { return acc; }, [&]() { return xa_air_expr_weight_loop(al_list(al_nth(int64_t{3}, al_tail(hit))), acc, lim); }),
      lim
    );
  }
}

/// True when a checked demand module is large enough for the overlapped wave to pay for entering the worker pool
/// (thread start-up, the shared-heap publication GC): 8192 weight units of whole-program diagnostics lowering, or 2048
/// when the generic type checker (`gchk`, typically the embedded stdlib's typed helpers) rides along. Smaller units
/// stay single-threaded.
[[nodiscard]] AlVal xa_jit_aln_overlap_worth_p(auto full, auto gchk) {
  const auto w = xa_jit_aln_mod_weight(
    xa_cmod_xcmfunord(full),
    xa_cmod_xcmfuns(full),
    int64_t{0},
    int64_t{8192}
  );
  return ((w >= int64_t{8192}) || ((!al_is_null(gchk)) && (w >= int64_t{2048})));
}

/// Overlapped demand compile from the user-macro-expanded forms: the same front end and decisions as the canonical
/// order (`xa-be-x64-jit-frontend`, `xa-jit-aln-canon`) on the same module, with the validation-only checks (the
/// prelude's reserved-name check, uniqueness, and the generic type checker handed back by
/// `xa-infer-types-mod-core`) deferred into one `par-let` wave together with the parallel whole-program diagnostics
/// lowering and the speculative compile of the kept functions; a compile that turns out to need the whole program
/// recompiles it afterwards. Every check runs before a package is returned and deferring changes no module, so the
/// package equals the canonical one; any raise sends `xa-jit-aln-compile-x64` down the canonical order instead.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_jit_aln_overlap(auto uforms, auto embed, auto symalist, auto jitvbase, auto entry, auto pm) {
  const auto pr = xa_jit_aln_prep_fast(uforms, embed, pm);
  const auto rchk = al_tail(pr);
  const auto mod1c = xa_jit_aln_fe_mod(al_head(pr));
  const auto tr = xa_infer_types_mod_core(
    xa_infer_fixparams(xa_shake_mod(mod1c, nullptr)),
    true,
    true,
    true
  );
  const auto full = al_head(tr);
  const auto gchk = al_tail(tr);
  const auto kept = xa_jit_aln_demand_shake(full, uforms, entry);
  const auto nk = xa_list_len(xa_cmod_xcmfunord(kept));
  if (!(al_truthy(xa_jit_aln_overlap_worth_p(full, gchk)))) {
    [[maybe_unused]] const auto _r = xa_jit_aln_chk_prep(rchk);
    [[maybe_unused]] const auto _u = xa_jit_aln_chk_unique(mod1c);
    [[maybe_unused]] const auto _g = xa_air_run_deferred_chk(gchk);
    return xa_jit_aln_canon(full, uforms, symalist, jitvbase, entry);
  } else if (nk == xa_list_len(xa_cmod_xcmfunord(full))) {
    return xa_jit_aln_checked_compile(rchk, mod1c, gchk, kept, symalist, jitvbase);
  } else if (al_truthy(xa_jit_aln_ffi_p(full))) {
    return xa_jit_aln_checked_compile(rchk, mod1c, gchk, full, symalist, jitvbase);
  } else if (nk >= xa_jit_aln_par_min()) {
    const auto d = [&]() -> AlVal {
      // par-let
      const auto cr = xa_jit_aln_chk_prep(rchk);
      const auto cu = xa_jit_aln_chk_unique(mod1c);
      const auto cg = xa_air_run_deferred_chk(gchk);
      const auto w = xa_jit_aln_diag_par(full, symalist);
      return w;
    }();
    return xa_jit_x64_from_cmod(
      al_if(al_eq(d, al_sym("whole")), [&]() { return full; }, [&]() { return kept; }),
      symalist,
      jitvbase
    );
  } else {
    const auto r = [&]() -> AlVal {
      // par-let
      const auto cr = xa_jit_aln_chk_prep(rchk);
      const auto cu = xa_jit_aln_chk_unique(mod1c);
      const auto cg = xa_air_run_deferred_chk(gchk);
      const auto w = xa_jit_aln_diag_par(full, symalist);
      const auto p = xa_jit_x64_from_cmod(kept, symalist, jitvbase);
      return al_cons(w, p);
    }();
    if (al_eq(al_head(r), al_sym("whole"))) {
      return xa_jit_x64_from_cmod(full, symalist, jitvbase);
    } else {
      return al_tail(r);
    }
  }
}

/// Bind one parameter spec `p` into lexical map `lex` (mirror of `__xam_bind_one`).
[[nodiscard]] AlVal xa_umac_fw_bind_one(auto p, auto lex) {
  const auto s = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
  if (al_is_sym(s) && (!al_is_null(s))) {
    const auto sn = al_string_downcase(al_str(s));
    if (al_equal(sn, "&rest")) {
      return lex;
    } else {
      return al_put(lex, sn, true);
    }
  } else {
    return lex;
  }
}

/// Bind all parameter specs `ps` into lexical map `lex`.
[[nodiscard]] AlVal xa_umac_fw_bind_ps(auto ps, auto lex) {
  if (al_is_null(ps)) {
    return lex;
  } else if (al_is_pair(ps)) {
    return xa_umac_fw_bind_ps(al_tail(ps), xa_umac_fw_bind_one(al_head(ps), lex));
  } else {
    return xa_umac_fw_bind_one(ps, lex);
  }
}

/// Collect pattern-bound variable names into `lex` (returns `nil` on `record` pattern to fall back to sandbox JIT).
// local
[[nodiscard]] AlVal xa_umac_fw_pat_lex_l(auto stk, auto lex) {
  if (al_is_null(stk)) {
    return lex;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(p) || al_eq(p, true) || al_is_int(p) || al_is_str(p)) {
      return xa_umac_fw_pat_lex_l(rem, lex);
    } else if (al_is_sym(p)) {
      const auto s = al_string_downcase(al_str(p));
      return xa_umac_fw_pat_lex_l(
        rem,
        al_if(al_equal(s, "_"), [&]() { return lex; }, [&]() { return al_put(lex, s, true); })
      );
    } else if (al_is_pair(p)) {
      const auto hd = al_head(p);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") ||
          al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit"))) {
        return xa_umac_fw_pat_lex_l(rem, lex);
      } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "record")) {
        return nullptr;
      } else if (al_is_sym(hd) &&
        al_equal(al_str(hd), ":") &&
        (xa_ffi_list_len_loop(p, int64_t{0}) == int64_t{3})) {
        return xa_umac_fw_pat_lex_l(al_cons(al_nth(int64_t{1}, p), rem), lex);
      } else {
        return xa_umac_fw_pat_lex_l(xa_ffi_push_any(al_tail(p), rem), lex);
      }
    } else {
      return xa_umac_fw_pat_lex_l(rem, lex);
    }
  }
}

/// Pattern lexical binder honoring `else` wildcard arm.
[[nodiscard]] AlVal xa_umac_fw_pat_lex(auto pat, auto lex) {
  if (al_is_sym(pat) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return lex;
  } else {
    return xa_umac_fw_pat_lex_l(al_list(pat), lex);
  }
}

/// Fast zero-alloc scan checking whether `x` contains any symbol in module resolution map `mm`.
// local
[[nodiscard]] AlVal xa_umac_fmrq(auto x, auto stk, auto mm) {
  if (al_is_pair(x)) {
    const auto a = al_head(x);
    if (al_is_pair(a)) {
      return xa_umac_fmrq(a, al_cons(al_tail(x), stk), mm);
    } else if (al_is_sym(a) && (!al_is_null(a)) && al_has(mm, al_string_downcase(al_str(a)))) {
      return true;
    } else {
      return xa_umac_fmrq(al_tail(x), stk, mm);
    }
  } else if (al_is_sym(x) && (!al_is_null(x)) && al_has(mm, al_string_downcase(al_str(x)))) {
    return true;
  } else if (al_is_null(stk)) {
    return nullptr;
  } else {
    return xa_umac_fmrq(al_head(stk), al_tail(stk), mm);
  }
}

/// Pop `n` values from `vs` onto `acc` and push the resulting list onto the remaining stack (mirror of `__xam_mr_pop`).
// local
[[nodiscard]] AlVal xa_umac_fmr_pop(auto n, auto vs, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(acc, vs);
  } else {
    return xa_umac_fmr_pop(al_fx_sub(n, int64_t{1}), al_tail(vs), al_cons(al_head(vs), acc));
  }
}

/// Queue reversed expressions `rxs` under scope `sc` onto module-resolution worklist `wk`.
[[nodiscard]] AlVal xa_umac_fmr_xr(auto rxs, auto sc, auto wk) {
  if (al_is_null(rxs)) {
    return wk;
  } else {
    return xa_umac_fmr_xr(al_tail(rxs), sc, al_cons(al_list(int64_t{0}, al_head(rxs), sc), wk));
  }
}

/// Queue forward expressions `xs` under scope `sc` onto `wk`.
// local
[[nodiscard]] AlVal xa_umac_fmr_xs(auto xs, auto sc, auto wk) {
  return xa_umac_fmr_xr(al_reverse(xs), sc, wk);
}

/// Queue reversed parameter specs `rps` (resolving 3-element refinement predicates) onto `wk`.
// local
[[nodiscard]] AlVal xa_umac_fmr_pr(auto rps, auto psc, auto wk) {
  if (al_is_null(rps)) {
    return wk;
  } else {
    const auto p = al_head(rps);
    return xa_umac_fmr_pr(
      al_tail(rps),
      psc,
      al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_cons(al_list(int64_t{1}, al_head(p)), al_cons(al_list(int64_t{1}, al_nth(int64_t{1}, p)), al_cons(al_list(int64_t{0}, al_nth(int64_t{2}, p), psc), al_cons(al_list(int64_t{1}, al_tail(al_tail(al_tail(p)))), al_cons(al_list(int64_t{4}), al_cons(al_list(int64_t{4}), al_cons(al_list(int64_t{4}), wk))))))); }, [&]() { return al_cons(al_list(int64_t{1}, p), wk); })
    );
  }
}

/// Queue `let`/`let*`/`par-let` bindings and body for module-output resolution.
// local
[[nodiscard]] AlVal xa_umac_fmr_bn(auto bs, auto osc, auto isstar, auto nsc, auto racc, auto nb, auto x, auto wk) {
  if (al_is_null(bs)) {
    return xa_rev_prepend(
      racc,
      al_cons(al_list(int64_t{2}, nb, nullptr), xa_umac_fmr_xs(
        al_tail(al_tail(x)),
        nsc,
        al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(x, int64_t{0}), nullptr), wk)
      ))
    );
  } else {
    const auto b = al_head(bs);
    if (al_is_pair(b) && (xa_ffi_list_len_loop(b, int64_t{0}) == int64_t{2})) {
      return xa_umac_fmr_bn(
        al_tail(bs),
        osc,
        isstar,
        xa_umac_fw_bind_one(al_head(b), nsc),
        al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), al_cons(al_list(
          int64_t{0},
          al_nth(int64_t{1}, b),
          al_if(al_truthy(isstar), [&]() { return nsc; }, [&]() { return osc; })
        ), al_cons(al_list(int64_t{1}, al_head(b)), racc))),
        al_fx_add(nb, int64_t{1}),
        x,
        wk
      );
    } else {
      return xa_umac_fmr_bn(
        al_tail(bs),
        osc,
        isstar,
        xa_umac_fw_bind_one(b, nsc),
        al_cons(al_list(int64_t{1}, b), racc),
        al_fx_add(nb, int64_t{1}),
        x,
        wk
      );
    }
  }
}

/// Queue reversed `cond`/`case`/`match`/`recv-match` clauses for module-output resolution; returns `nil` on `record` pat.
// local
[[nodiscard]] AlVal xa_umac_fmr_clr(auto rcls, auto sc, auto mode, auto wk) {
  if (al_is_null(rcls)) {
    return wk;
  } else {
    const auto cl = al_head(rcls);
    if (xa_ffi_list_len_loop(cl, int64_t{0}) < int64_t{1}) {
      return xa_umac_fmr_clr(al_tail(rcls), sc, mode, al_cons(al_list(int64_t{1}, cl), wk));
    } else if (mode == int64_t{0}) {
      return xa_umac_fmr_clr(al_tail(rcls), sc, mode, al_cons(al_list(int64_t{5}, cl, sc), wk));
    } else if (mode == int64_t{1}) {
      return xa_umac_fmr_clr(
        al_tail(rcls),
        sc,
        mode,
        al_cons(al_list(int64_t{1}, al_head(cl)), xa_umac_fmr_xs(
          al_tail(cl),
          sc,
          al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(cl, int64_t{0}), nullptr), wk)
        ))
      );
    } else if ((mode == int64_t{3}) &&
      al_is_pair(al_head(cl)) &&
      al_is_sym(al_head(al_head(cl))) &&
      (!al_is_null(al_head(al_head(cl)))) &&
      al_equal(al_string_downcase(al_str(al_head(al_head(cl)))), ":after") &&
      al_is_pair(al_tail(al_head(cl)))) {
      return xa_umac_fmr_clr(
        al_tail(rcls),
        sc,
        mode,
        al_cons(al_list(int64_t{1}, al_head(al_head(cl))), al_cons(al_list(int64_t{0}, al_nth(int64_t{1}, al_head(cl)), sc), al_cons(al_list(int64_t{1}, al_tail(al_tail(al_head(cl)))), al_cons(al_list(int64_t{4}), al_cons(al_list(int64_t{4}), xa_umac_fmr_xs(
          al_tail(cl),
          sc,
          al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(cl, int64_t{0}), nullptr), wk)
        ))))))
      );
    } else {
      const auto nsc = xa_umac_fw_pat_lex(al_head(cl), sc);
      if (al_is_null(nsc)) {
        return nullptr;
      } else {
        return xa_umac_fmr_clr(
          al_tail(rcls),
          sc,
          mode,
          al_cons(al_list(int64_t{1}, al_head(cl)), xa_umac_fmr_xs(
            al_tail(cl),
            nsc,
            al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(cl, int64_t{0}), nullptr), wk)
          ))
        );
      }
    }
  }
}

/// Queue `if-some`/`when-some` sequential bindings and branches for module-output resolution.
// local
[[nodiscard]] AlVal xa_umac_fmr_sbn(auto bs, auto osc, auto nsc, auto racc, auto nb, auto rest, auto isif, auto lenx, auto wk) {
  if (al_is_null(bs)) {
    return xa_rev_prepend(
      racc,
      al_cons(al_list(int64_t{2}, nb, nullptr), al_if((al_truthy(isif) && al_is_pair(rest)), [&]() { return al_cons(al_list(int64_t{0}, al_head(rest), nsc), xa_umac_fmr_xs(al_tail(rest), osc, al_cons(al_list(int64_t{2}, lenx, nullptr), wk))); }, [&]() { return xa_umac_fmr_xs(rest, nsc, al_cons(al_list(int64_t{2}, lenx, nullptr), wk)); }))
    );
  } else {
    const auto b = al_head(bs);
    if (al_is_pair(b) && (xa_ffi_list_len_loop(b, int64_t{0}) == int64_t{2})) {
      return xa_umac_fmr_sbn(
        al_tail(bs),
        osc,
        xa_umac_fw_bind_one(al_head(b), nsc),
        al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), al_cons(al_list(int64_t{0}, al_nth(int64_t{1}, b), nsc), al_cons(al_list(int64_t{1}, al_head(b)), racc))),
        al_fx_add(nb, int64_t{1}),
        rest,
        isif,
        lenx,
        wk
      );
    } else {
      return xa_umac_fmr_sbn(
        al_tail(bs),
        osc,
        xa_umac_fw_bind_one(b, nsc),
        al_cons(al_list(int64_t{1}, b), racc),
        al_fx_add(nb, int64_t{1}),
        rest,
        isif,
        lenx,
        wk
      );
    }
  }
}

/// Queue `if-some`/`when-some` onto the module-output resolution stack.
// local
[[nodiscard]] AlVal xa_umac_fmr_some(auto x, auto isif, auto sc, auto wk) {
  const auto lx = xa_ffi_list_len_loop(x, int64_t{0});
  if ((lx < int64_t{3}) || al_is_null(al_is_pair(al_nth(int64_t{1}, x)))) {
    return al_cons(al_list(int64_t{1}, x), wk);
  } else {
    const auto sp = al_nth(int64_t{1}, x);
    const auto rest = al_tail(al_tail(x));
    if (al_is_sym(al_head(sp)) && (xa_ffi_list_len_loop(sp, int64_t{0}) == int64_t{2})) {
      const auto bsc = xa_umac_fw_bind_one(al_head(sp), sc);
      return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{1}, al_head(sp)), al_cons(al_list(int64_t{0}, al_nth(int64_t{1}, sp), sc), al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), al_if((al_truthy(isif) && al_is_pair(rest)), [&]() { return al_cons(al_list(int64_t{0}, al_head(rest), bsc), xa_umac_fmr_xs(al_tail(rest), sc, al_cons(al_list(int64_t{2}, lx, nullptr), wk))); }, [&]() { return xa_umac_fmr_xs(rest, bsc, al_cons(al_list(int64_t{2}, lx, nullptr), wk)); })))));
    } else if (xa_ffi_list_len_loop(sp, int64_t{0}) >= int64_t{0}) {
      return xa_umac_fmr_sbn(
        sp,
        sc,
        sc,
        al_list(al_list(int64_t{1}, al_head(x))),
        int64_t{0},
        rest,
        isif,
        lx,
        wk
      );
    } else {
      return al_cons(al_list(int64_t{1}, x), wk);
    }
  }
}

/// Queue `if-match`/`when-match` onto the module-output resolution stack; returns `nil` on `record` patterns.
// local
[[nodiscard]] AlVal xa_umac_fmr_ifm(auto x, auto isif, auto sc, auto wk) {
  const auto lx = xa_ffi_list_len_loop(x, int64_t{0});
  if (lx < int64_t{4}) {
    return al_cons(al_list(int64_t{1}, x), wk);
  } else {
    const auto pat = al_nth(int64_t{1}, x);
    const auto psc = xa_umac_fw_pat_lex(al_nth(int64_t{1}, x), sc);
    const auto rest = al_tail(al_tail(al_tail(x)));
    if (al_is_null(psc)) {
      return nullptr;
    } else {
      return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{1}, pat), al_cons(al_list(int64_t{0}, al_nth(int64_t{2}, x), sc), al_if((al_truthy(isif) && al_is_pair(rest)), [&]() { return al_cons(al_list(int64_t{0}, al_head(rest), psc), xa_umac_fmr_xs(al_tail(rest), sc, al_cons(al_list(int64_t{2}, lx, nullptr), wk))); }, [&]() { return xa_umac_fmr_xs(rest, psc, al_cons(al_list(int64_t{2}, lx, nullptr), wk)); }))));
    }
  }
}

/// Queue one form `x` with head `hn` onto module-output resolution stack `wk`; returns `nil` on unsupported construct.
// local
[[nodiscard]] AlVal xa_umac_fmr_form(auto x, auto hn, auto sc, auto wk) {
  if (al_truthy(xa_str_in(
      hn,
      "quote",
      "__xa_vec_lit",
      "unquote",
      "unquote-splicing",
      "struct",
      "defstruct",
      "data",
      "type",
      "trait",
      "impl",
      "defmacro",
      "module",
      "import",
      "export",
      "export-c",
      "extern-c",
      "law",
      "bidi-law",
      "verify-theorem"
    )) ||
    ((al_string_find(hn, "__xa_", int64_t{0}) == int64_t{0}) &&
      (al_string_find(hn, "meta", int64_t{0}) >= int64_t{0}))) {
    return al_cons(al_list(int64_t{1}, x), wk);
  } else if (al_equal(hn, "quasiquote")) {
    if (xa_ffi_list_len_loop(x, int64_t{0}) == int64_t{2}) {
      return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{3}, al_nth(int64_t{1}, x), int64_t{0}, sc), al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), wk)));
    } else {
      return al_cons(al_list(int64_t{1}, x), wk);
    }
  } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
    if ((xa_ffi_list_len_loop(x, int64_t{0}) < int64_t{2}) ||
      (xa_ffi_list_len_loop(al_nth(int64_t{1}, x), int64_t{0}) < int64_t{0})) {
      return al_cons(al_list(int64_t{1}, x), wk);
    } else {
      return xa_umac_fmr_bn(
        al_nth(int64_t{1}, x),
        sc,
        al_equal(hn, "let*"),
        sc,
        al_list(al_list(int64_t{1}, al_head(x))),
        int64_t{0},
        x,
        wk
      );
    }
  } else if (al_equal(hn, "lambda")) {
    if (xa_ffi_list_len_loop(x, int64_t{0}) < int64_t{2}) {
      return al_cons(al_list(int64_t{1}, x), wk);
    } else {
      const auto ps = al_nth(int64_t{1}, x);
      const auto psc = xa_umac_fw_bind_ps(ps, sc);
      const auto aft = al_tail(al_tail(x));
      const auto hasr = (al_is_pair(aft) &&
        al_is_sym(al_head(aft)) &&
        al_equal(al_str(al_head(aft)), "->") &&
        al_is_pair(al_tail(aft)));
      const auto tl = xa_umac_fmr_xs(
        al_if(al_truthy(hasr), [&]() { return al_tail(al_tail(aft)); }, [&]() { return aft; }),
        psc,
        al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(x, int64_t{0}), nullptr), wk)
      );
      const auto tl2 = al_if(al_truthy(hasr), [&]() { return al_cons(al_list(int64_t{1}, al_head(aft)), al_cons(al_list(int64_t{1}, al_nth(int64_t{1}, aft)), tl)); }, [&]() { return tl; });
      return al_cons(al_list(int64_t{1}, al_head(x)), [&]() -> AlVal {
        if (xa_ffi_list_len_loop(ps, int64_t{0}) < int64_t{0}) {
          return al_cons(al_list(int64_t{1}, ps), tl2);
        } else {
          return xa_umac_fmr_pr(
            al_reverse(ps),
            psc,
            al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(ps, int64_t{0}), nullptr), tl2)
          );
        }
      }());
    }
  } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
    if (xa_ffi_list_len_loop(x, int64_t{0}) >= int64_t{3}) {
      return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{1}, al_nth(int64_t{1}, x)), al_cons(al_list(int64_t{0}, al_nth(int64_t{2}, x), sc), xa_umac_fmr_xs(
        al_tail(al_tail(al_tail(x))),
        xa_umac_fw_bind_ps(al_nth(int64_t{1}, x), sc),
        al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(x, int64_t{0}), nullptr), wk)
      ))));
    } else {
      return al_cons(al_list(int64_t{1}, x), wk);
    }
  } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
    return xa_umac_fmr_some(x, al_equal(hn, "if-some"), sc, wk);
  } else if (al_equal(hn, "if-match") || al_equal(hn, "when-match")) {
    return xa_umac_fmr_ifm(x, al_equal(hn, "if-match"), sc, wk);
  } else if (al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local")) {
    return nullptr;
  } else if (al_equal(hn, "cond")) {
    const auto w1 = xa_umac_fmr_clr(
      al_reverse(al_tail(x)),
      sc,
      int64_t{0},
      al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(x, int64_t{0}), nullptr), wk)
    );
    if (al_is_null(w1)) {
      return nullptr;
    } else {
      return al_cons(al_list(int64_t{1}, al_head(x)), w1);
    }
  } else if (al_equal(hn, "case") || al_equal(hn, "match")) {
    if (xa_ffi_list_len_loop(x, int64_t{0}) >= int64_t{2}) {
      const auto w1 = xa_umac_fmr_clr(
        al_reverse(al_tail(al_tail(x))),
        sc,
        (al_equal(hn, "case") ? int64_t{1} : int64_t{2}),
        al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(x, int64_t{0}), nullptr), wk)
      );
      if (al_is_null(w1)) {
        return nullptr;
      } else {
        return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{0}, al_nth(int64_t{1}, x), sc), w1));
      }
    } else {
      return al_cons(al_list(int64_t{1}, x), wk);
    }
  } else if (al_equal(hn, "recv-match")) {
    const auto w1 = xa_umac_fmr_clr(
      al_reverse(al_tail(x)),
      sc,
      int64_t{3},
      al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(x, int64_t{0}), nullptr), wk)
    );
    if (al_is_null(w1)) {
      return nullptr;
    } else {
      return al_cons(al_list(int64_t{1}, al_head(x)), w1);
    }
  } else if (al_truthy(xa_str_in(
    hn,
    "if",
    "and",
    "or",
    "progn",
    "values",
    "with-arena",
    "catch-return",
    "return-val",
    "future",
    "->>",
    "__xa_while",
    "__xa_setq"
  ))) {
    return al_cons(al_list(int64_t{6}, x, sc), wk);
  } else {
    return al_cons(al_list(int64_t{5}, x, sc), wk);
  }
}

/// Explicit-stack module-output resolver (mirror of `__xam_mr_run`); returns `(t . resolved)` or `nil` on fallback.
// local
[[nodiscard]] AlVal xa_umac_fmr_run(auto wk, auto vs, auto mm) {
  if (al_is_null(wk)) {
    return al_cons(true, al_head(vs));
  } else {
    const auto it = al_head(wk);
    const auto rem = al_tail(wk);
    const auto k = al_head(it);
    if (k == int64_t{0}) {
      const auto x = al_nth(int64_t{1}, it);
      const auto sc = al_nth(int64_t{2}, it);
      if (al_is_sym(x)) {
        const auto res = [&]() -> AlVal {
          if (al_is_null(x)) {
            return x;
          } else {
            const auto nm = al_string_downcase(al_str(x));
            if (al_has(sc, nm)) {
              return x;
            } else {
              const auto q = al_get(mm, nm);
              if (al_is_null(q)) {
                return x;
              } else {
                return q;
              }
            }
          }
        }();
        return xa_umac_fmr_run(rem, al_cons(res, vs), mm);
      } else if (al_is_null(al_is_pair(x)) || (xa_ffi_list_len_loop(x, int64_t{0}) < int64_t{0})) {
        return xa_umac_fmr_run(rem, al_cons(x, vs), mm);
      } else if (al_is_null(al_head(x)) || al_is_null(al_is_sym(al_head(x)))) {
        return xa_umac_fmr_run(al_cons(al_list(int64_t{5}, x, sc), rem), vs, mm);
      } else {
        const auto nw = xa_umac_fmr_form(x, al_string_downcase(al_str(al_head(x))), sc, rem);
        if (al_is_null(nw)) {
          return nullptr;
        } else {
          return xa_umac_fmr_run(nw, vs, mm);
        }
      }
    } else if (k == int64_t{1}) {
      return xa_umac_fmr_run(rem, al_cons(al_nth(int64_t{1}, it), vs), mm);
    } else if (k == int64_t{2}) {
      return xa_umac_fmr_run(
        rem,
        xa_umac_fmr_pop(al_nth(int64_t{1}, it), vs, al_nth(int64_t{2}, it)),
        mm
      );
    } else if (k == int64_t{3}) {
      const auto q = al_nth(int64_t{1}, it);
      const auto d = al_nth(int64_t{2}, it);
      const auto sc = al_nth(int64_t{3}, it);
      if (al_is_null(al_is_pair(q))) {
        return xa_umac_fmr_run(rem, al_cons(q, vs), mm);
      } else {
        const auto hd = al_head(q);
        const auto hn = al_if((al_is_sym(hd) && (!al_is_null(hd))), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
        const auto one = (al_is_pair(al_tail(q)) && al_is_null(al_tail(al_tail(q))));
        if (al_truthy(one) && (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"))) {
          return xa_umac_fmr_run(
            al_cons(al_list(int64_t{1}, hd), al_cons(al_if((d == int64_t{0}), [&]() { return al_list(int64_t{0}, al_nth(int64_t{1}, q), sc); }, [&]() { return al_list(int64_t{3}, al_nth(int64_t{1}, q), al_fx_sub(d, int64_t{1}), sc); }), al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), rem))),
            vs,
            mm
          );
        } else if (al_truthy(one) && al_equal(hn, "quasiquote")) {
          return xa_umac_fmr_run(
            al_cons(al_list(int64_t{1}, hd), al_cons(al_list(int64_t{3}, al_nth(int64_t{1}, q), al_fx_add(d, int64_t{1}), sc), al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), rem))),
            vs,
            mm
          );
        } else {
          return xa_umac_fmr_run(
            al_cons(al_list(int64_t{3}, hd, d, sc), al_cons(al_list(int64_t{3}, al_tail(q), d, sc), al_cons(al_list(int64_t{4}), rem))),
            vs,
            mm
          );
        }
      }
    } else if (k == int64_t{4}) {
      return xa_umac_fmr_run(
        rem,
        al_cons(al_cons(al_head(al_tail(vs)), al_head(vs)), al_tail(al_tail(vs))),
        mm
      );
    } else if (k == int64_t{5}) {
      return xa_umac_fmr_run(
        xa_umac_fmr_xs(
          al_nth(int64_t{1}, it),
          al_nth(int64_t{2}, it),
          al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(al_nth(int64_t{1}, it), int64_t{0}), nullptr), rem)
        ),
        vs,
        mm
      );
    } else {
      return xa_umac_fmr_run(
        al_cons(al_list(int64_t{1}, al_head(al_nth(int64_t{1}, it))), xa_umac_fmr_xs(
          al_tail(al_nth(int64_t{1}, it)),
          al_nth(int64_t{2}, it),
          al_cons(al_list(int64_t{2}, xa_ffi_list_len_loop(al_nth(int64_t{1}, it), int64_t{0}), nullptr), rem)
        )),
        vs,
        mm
      );
    }
  }
}

/// Resolve free module-local names in macro output `ex` when a module macro expands inside its own module;
/// returns `(t . ex2)` or `nil` on fallback.
[[nodiscard]] AlVal xa_umac_fmr_out(auto ex, auto hn, auto lex, auto ctx) {
  const auto m = al_get(lex, int64_t{0});
  if ((!al_is_null(m)) && al_equal(m, al_get(al_at_c<3>(ctx), hn))) {
    const auto mm = al_get(al_at_c<5>(ctx), m);
    if ((!al_is_null(mm)) && al_truthy(xa_umac_fmrq(ex, nullptr, mm))) {
      return xa_umac_fmr_run(al_list(al_list(int64_t{0}, ex, lex)), nullptr, mm);
    } else {
      return al_cons(true, ex);
    }
  } else {
    return al_cons(true, ex);
  }
}

/// Return proper-list length of `xs` (>= 0), -1 if improper, or -2 if exceeding step budget `lim`.
[[nodiscard]] AlVal xa_fev_plen_lim(auto xs, auto acc, auto lim) {
  if (al_is_null(xs)) {
    return acc;
  } else if (lim <= int64_t{0}) {
    return int64_t{-2};
  } else if (!al_is_pair(xs)) {
    return int64_t{-1};
  } else {
    return xa_fev_plen_lim(al_tail(xs), al_fx_add(acc, int64_t{1}), al_fx_sub(lim, int64_t{1}));
  }
}

/// Return proper-list length of `xs` (>= 0), or -1 if improper.
[[nodiscard]] AlVal xa_fev_plen(auto xs, auto acc) {
  return xa_fev_plen_lim(xs, acc, int64_t{200000});
}

/// Safe `nth` charging fuel per step; returns `(list t val rem-fuel rem-mem)` or `nil`.
// local
[[nodiscard]] AlVal xa_fev_safe_nth(auto i, auto xs, auto fuel, auto mem) {
  if ((fuel <= int64_t{0}) || (i < int64_t{0}) || (!al_is_pair(xs))) {
    return nullptr;
  } else if (i == int64_t{0}) {
    return al_list(true, al_head(xs), al_fx_sub(fuel, int64_t{1}), mem);
  } else {
    return xa_fev_safe_nth(al_fx_sub(i, int64_t{1}), al_tail(xs), al_fx_sub(fuel, int64_t{1}), mem);
  }
}

/// Tail-recursive safe `append` charging fuel and allocation bytes per copied element and requiring EVERY argument
/// (including the last) to be a proper list; returns `(list t val rem-fuel rem-mem)` or `nil`.
// local
[[nodiscard]] AlVal xa_fev_safe_append_loop(auto args, auto rev_lists, auto fuel, auto mem) {
  if (al_is_null(args)) {
    return al_list(true, xa_air_rt_w1d_concat_rev(rev_lists, nullptr), fuel, mem);
  } else {
    const auto pl = xa_fev_plen_lim(al_head(args), int64_t{0}, fuel);
    if (pl < int64_t{0}) {
      return nullptr;
    } else {
      const auto f1 = al_fx_sub(fuel, al_fx_add(pl, int64_t{1}));
      if (al_is_null(al_tail(args))) {
        if (f1 <= int64_t{0}) {
          return nullptr;
        } else {
          return al_list(true, xa_air_rt_w1d_concat_rev(rev_lists, al_head(args)), f1, mem);
        }
      } else {
        const auto m1 = al_fx_sub(mem, al_fx_mul(pl, int64_t{32}));
        if ((f1 <= int64_t{0}) || (m1 <= int64_t{0})) {
          return nullptr;
        } else {
          return xa_fev_safe_append_loop(al_tail(args), al_cons(al_head(args), rev_lists), f1, m1);
        }
      }
    }
  }
}

/// Safe `cat`/`string-append` over string arguments capped at 262,144 bytes and charged against both `fuel` and `mem`.
// local
[[nodiscard]] AlVal xa_fev_safe_cat(auto args, auto tot, auto rev_acc, auto fuel, auto mem) {
  if (al_is_null(args)) {
    const auto f1 = al_fx_sub(fuel, al_fx_add(int64_t{1}, al_shr(tot, int64_t{4})));
    const auto m1 = al_fx_sub(mem, al_fx_add(tot, int64_t{32}));
    if ((f1 <= int64_t{0}) || (m1 <= int64_t{0})) {
      return nullptr;
    } else {
      return al_list(true, xa_join_rev(rev_acc), f1, m1);
    }
  } else if (!al_is_str(al_head(args))) {
    return nullptr;
  } else {
    const auto nt = al_fx_add(tot, al_len(al_head(args)));
    if (nt > int64_t{262144}) {
      return nullptr;
    } else {
      return xa_fev_safe_cat(al_tail(args), nt, al_cons(al_head(args), rev_acc), fuel, mem);
    }
  }
}

/// Fuel-bounded structural equality over `(a . b)` pairs on `stk` (short-circuiting on `eq`), returning `(list t bool rem-fuel)` or `nil`.
[[nodiscard]] AlVal xa_fev_safe_equal(auto stk, auto fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(stk)) {
    return al_list(true, true, fuel);
  } else {
    const auto a = al_head(al_head(stk));
    const auto b = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    const auto f1 = al_fx_sub(fuel, int64_t{1});
    if (al_truthy(xa_fev_clo_p(a)) || al_truthy(xa_fev_clo_p(b))) {
      return nullptr;
    } else if (al_eq(a, b)) {
      return xa_fev_safe_equal(rem, f1);
    } else if (al_is_pair(a) && al_is_pair(b)) {
      return xa_fev_safe_equal(
        al_cons(al_cons(al_head(a), al_head(b)), al_cons(al_cons(al_tail(a), al_tail(b)), rem)),
        f1
      );
    } else if (al_is_pair(a) || al_is_pair(b) || al_is_vec(a) || al_is_vec(b)) {
      if (al_is_vec(a) && al_is_vec(b)) {
        return nullptr;
      } else {
        return al_list(true, nullptr, f1);
      }
    } else if (al_equal(a, b)) {
      return xa_fev_safe_equal(rem, f1);
    } else {
      return al_list(true, nullptr, f1);
    }
  }
}

/// Verify an AST value fits within `lim` tree nodes before calling host `format-sexp`, returning remaining budget or -1.
// local
[[nodiscard]] AlVal xa_fev_tree_ok(auto stk, auto lim) {
  if (lim <= int64_t{0}) {
    return int64_t{-1};
  } else if (al_is_null(stk)) {
    return lim;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x)) {
      return xa_fev_tree_ok(
        al_cons(al_head(x), al_cons(al_tail(x), rem)),
        al_fx_sub(lim, int64_t{1})
      );
    } else if (al_is_vec(x)) {
      return int64_t{-1};
    } else {
      return xa_fev_tree_ok(rem, al_fx_sub(lim, int64_t{1}));
    }
  }
}

/// Safe `member` using fuel-bounded equality over a proper list; returns `(list t sublist-or-nil rem-fuel)` or `nil`.
[[nodiscard]] AlVal xa_fev_safe_member(auto x, auto xs, auto fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(xs)) {
    return al_list(true, nullptr, fuel);
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    const auto eqr = xa_fev_safe_equal(al_list(al_cons(x, al_head(xs))), fuel);
    if (al_is_null(eqr)) {
      return nullptr;
    } else if (al_truthy(al_nth(int64_t{1}, eqr))) {
      return al_list(true, xs, al_nth(int64_t{2}, eqr));
    } else {
      return xa_fev_safe_member(x, al_tail(xs), al_nth(int64_t{2}, eqr));
    }
  }
}

/// Safe `assoc` using fuel-bounded equality over an alist of pairs; returns `(list t pair-or-nil rem-fuel rem-mem)` or `nil`.
// local
[[nodiscard]] AlVal xa_fev_safe_assoc(auto k, auto xs, auto fuel, auto mem) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(xs)) {
    return al_list(true, nullptr, fuel, mem);
  } else if ((!al_is_pair(xs)) || (!al_is_pair(al_head(xs)))) {
    return nullptr;
  } else {
    const auto eqr = xa_fev_safe_equal(al_list(al_cons(k, al_head(al_head(xs)))), fuel);
    if (al_is_null(eqr)) {
      return nullptr;
    } else if (al_truthy(al_nth(int64_t{1}, eqr))) {
      return al_list(true, al_head(xs), al_nth(int64_t{2}, eqr), mem);
    } else {
      return xa_fev_safe_assoc(k, al_tail(xs), al_nth(int64_t{2}, eqr), mem);
    }
  }
}

/// Drop `n` leading pairs from `xs` for `__xam_drop`.
// local
[[nodiscard]] AlVal xa_fev_drop(auto n, auto xs) {
  if ((n <= int64_t{0}) || al_is_null(xs) || (!al_is_pair(xs))) {
    return xs;
  } else {
    return xa_fev_drop(al_fx_sub(n, int64_t{1}), al_tail(xs));
  }
}

/// True when `x` is a host fixnum (non-f64 number fitting in signed 61-bit fixnum range).
// local
[[nodiscard]] AlVal xa_fev_fixp(auto x) {
  return al_and(
    al_is_int(x),
    [&]() -> AlVal {
      return al_and((!al_is_f64(x)), [&]() -> AlVal { return xa_fixnum_fits(x); });
    }
  );
}

/// Variadic fixnum sum loop for `+` with 2+ arguments; returns `(list t sum fuel mem)` or `nil` on overflow/non-fixnum.
// local
[[nodiscard]] AlVal xa_fev_sum_loop(auto xs, auto acc, auto fuel, auto mem) {
  if (al_is_null(xs)) {
    return al_list(true, acc, fuel, mem);
  } else if (!al_truthy(xa_fev_fixp(al_head(xs)))) {
    return nullptr;
  } else {
    const auto r = (acc + al_head(xs));
    if (al_truthy(xa_fixnum_fits(r))) {
      return xa_fev_sum_loop(al_tail(xs), r, fuel, mem);
    } else {
      return nullptr;
    }
  }
}

/// Variadic fixnum product loop for `*` with 2+ arguments; returns `(list t prod fuel mem)` or `nil` on overflow/non-fixnum.
// local
[[nodiscard]] AlVal xa_fev_mul_loop(auto xs, auto acc, auto fuel, auto mem) {
  if (al_is_null(xs)) {
    return al_list(true, acc, fuel, mem);
  } else if (!al_truthy(xa_fev_fixp(al_head(xs)))) {
    return nullptr;
  } else {
    const auto b = al_head(xs);
    if ((acc >= int64_t{-100000000}) &&
      (acc <= int64_t{100000000}) &&
      (b >= int64_t{-100000000}) &&
      (b <= int64_t{100000000})) {
      return xa_fev_mul_loop(al_tail(xs), al_fx_mul(acc, b), fuel, mem);
    } else {
      return nullptr;
    }
  }
}

/// Safe fixnum arithmetic & comparisons; returns `(list t val fuel mem)` or `nil` on overflow/bignum/div0.
// local
[[nodiscard]] AlVal xa_fev_bi_num(auto hn, auto args, auto fuel, auto mem) {
  if (al_equal(hn, "+") && al_is_pair(args) && al_is_pair(al_tail(args))) {
    return xa_fev_sum_loop(args, int64_t{0}, fuel, mem);
  } else if (al_equal(hn, "*") && al_is_pair(args) && al_is_pair(al_tail(args))) {
    return xa_fev_mul_loop(args, int64_t{1}, fuel, mem);
  } else if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
    const auto a = al_head(args);
    const auto b = al_nth(int64_t{1}, args);
    if (al_truthy(xa_fev_fixp(a)) && al_truthy(xa_fev_fixp(b))) {
      if (al_equal(hn, "fx+")) {
        const auto r = (a + b);
        if (al_truthy(xa_fixnum_fits(r))) {
          return al_list(true, r, fuel, mem);
        } else {
          return nullptr;
        }
      } else if (al_equal(hn, "fx-") || al_equal(hn, "-")) {
        const auto r = (a - b);
        if (al_truthy(xa_fixnum_fits(r))) {
          return al_list(true, r, fuel, mem);
        } else {
          return nullptr;
        }
      } else if (al_equal(hn, "fx*")) {
        if ((a >= int64_t{-100000000}) &&
          (a <= int64_t{100000000}) &&
          (b >= int64_t{-100000000}) &&
          (b <= int64_t{100000000})) {
          return al_list(true, al_fx_mul(a, b), fuel, mem);
        } else {
          return nullptr;
        }
      } else if (al_equal(hn, "fx/")) {
        if (b == int64_t{0}) {
          return nullptr;
        } else {
          return al_list(true, al_fx_div(a, b), fuel, mem);
        }
      } else if (al_equal(hn, "/")) {
        if (b == int64_t{0}) {
          return nullptr;
        } else {
          const auto r = al_div(a, b);
          if (al_truthy(xa_fixnum_fits(r))) {
            return al_list(true, r, fuel, mem);
          } else {
            return nullptr;
          }
        }
      } else if (al_equal(hn, "fxmod") || al_equal(hn, "mod")) {
        if (b == int64_t{0}) {
          return nullptr;
        } else {
          return al_list(true, al_mod(a, b), fuel, mem);
        }
      } else if (al_equal(hn, "fx=") || al_equal(hn, "=")) {
        return al_list(true, (a == b), fuel, mem);
      } else if (al_equal(hn, "fx<") || al_equal(hn, "<")) {
        return al_list(true, (a < b), fuel, mem);
      } else if (al_equal(hn, "fx>") || al_equal(hn, ">")) {
        return al_list(true, (a > b), fuel, mem);
      } else if (al_equal(hn, "fx<=") || al_equal(hn, "<=")) {
        return al_list(true, (a <= b), fuel, mem);
      } else if (al_equal(hn, "fx>=") || al_equal(hn, ">=")) {
        return al_list(true, (a >= b), fuel, mem);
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

/// True when `v` is an internal direct-host evaluator closure object (must never leak as a vector or AST datum).
[[nodiscard]] AlVal xa_fev_clo_p(auto v) {
  return (al_is_vec(v) && (al_len(v) == int64_t{4}) && al_eq(al_at_c<0>(v), al_sym("__fev_clo")));
}

/// True when any node in bounded worklist `stk` is an internal direct-host closure object.
[[nodiscard]] AlVal xa_fev_has_clo_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_fev_clo_p(x))) {
      return true;
    } else if (al_is_pair(x)) {
      return xa_fev_has_clo_p(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    } else {
      return xa_fev_has_clo_p(rem);
    }
  }
}

/// Validate a proper list of strings for `bytes-concat` while charging fuel and summing byte lengths.
// local
[[nodiscard]] AlVal xa_fev_safe_bcat_scan(auto xs, auto tot, auto fuel, auto mem) {
  if ((fuel <= int64_t{0}) || (mem <= int64_t{0})) {
    return nullptr;
  } else if (al_is_null(xs)) {
    return al_cons(tot, fuel);
  } else if (al_is_pair(xs) && al_is_str(al_head(xs))) {
    const auto nt = al_fx_add(tot, al_len(al_head(xs)));
    if (al_fx_sub(mem, al_fx_add(nt, int64_t{32})) <= int64_t{0}) {
      return nullptr;
    } else {
      return xa_fev_safe_bcat_scan(al_tail(xs), nt, al_fx_sub(fuel, int64_t{1}), mem);
    }
  } else {
    return nullptr;
  }
}

/// Safe string/symbol/index builtins charging fuel & allocation bytes and rejecting bignum indices cleanly.
// local
[[nodiscard]] AlVal xa_fev_bi_str(auto hn, auto args, auto n, auto fuel, auto mem) {
  if (al_equal(hn, "str")) {
    if ((n == int64_t{1}) &&
      al_truthy([&]() -> AlVal {
        const auto a = al_head(args);
        return (al_is_null(a) || al_eq(a, true) || al_is_sym(a) || al_is_str(a) || al_is_int(a));
      }())) {
      const auto s = al_str(al_head(args));
      const auto m1 = al_fx_sub(mem, al_fx_add(al_len(s), int64_t{32}));
      if (m1 <= int64_t{0}) {
        return nullptr;
      } else {
        return al_list(true, s, fuel, m1);
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "symbol-to-string")) {
    if ((n == int64_t{1}) && al_is_sym(al_head(args))) {
      const auto s = al_str(al_head(args));
      const auto m1 = al_fx_sub(mem, al_fx_add(al_len(s), int64_t{32}));
      if (m1 <= int64_t{0}) {
        return nullptr;
      } else {
        return al_list(true, s, fuel, m1);
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "bytes-byte")) {
    if ((n == int64_t{1}) &&
      al_truthy(xa_fev_fixp(al_head(args))) &&
      (al_head(args) >= int64_t{0}) &&
      (al_head(args) <= int64_t{255}) &&
      (mem > int64_t{32})) {
      return al_list(true, al_bytes_byte(al_head(args)), fuel, al_fx_sub(mem, int64_t{32}));
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "bytes-u32")) {
    if ((n == int64_t{1}) &&
      al_truthy(xa_fev_fixp(al_head(args))) &&
      (al_head(args) >= int64_t{0}) &&
      (al_head(args) <= int64_t{4294967295LL}) &&
      (mem > int64_t{32})) {
      return al_list(true, al_bytes_u32(al_head(args)), fuel, al_fx_sub(mem, int64_t{32}));
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "bytes-concat")) {
    if (n == int64_t{1}) {
      const auto sc = xa_fev_safe_bcat_scan(al_head(args), int64_t{0}, fuel, mem);
      if (al_is_null(sc)) {
        return nullptr;
      } else {
        const auto m1 = al_fx_sub(mem, al_fx_add(al_head(sc), int64_t{32}));
        if (m1 <= int64_t{0}) {
          return nullptr;
        } else {
          return al_list(true, al_bytes_concat(al_head(args)), al_tail(sc), m1);
        }
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "sym") || al_equal(hn, "string-to-symbol")) {
    if ((n == int64_t{1}) &&
      al_is_str(al_head(args)) &&
      (al_len(al_head(args)) > int64_t{0}) &&
      (al_len(al_head(args)) <= int64_t{4096})) {
      const auto m1 = al_fx_sub(mem, al_fx_add(al_len(al_head(args)), int64_t{32}));
      if (m1 <= int64_t{0}) {
        return nullptr;
      } else {
        return al_list(true, al_sym(al_head(args)), fuel, m1);
      }
    } else if (al_equal(hn, "sym") && (n == int64_t{1}) && al_is_sym(al_head(args))) {
      return al_list(true, al_head(args), fuel, mem);
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "string-downcase")) {
    if ((n == int64_t{1}) && al_is_str(al_head(args))) {
      const auto ln = al_len(al_head(args));
      const auto f1 = al_fx_sub(fuel, al_fx_add(int64_t{1}, al_shr(ln, int64_t{4})));
      const auto m1 = al_fx_sub(mem, al_fx_add(ln, int64_t{32}));
      if ((f1 <= int64_t{0}) || (m1 <= int64_t{0})) {
        return nullptr;
      } else {
        return al_list(true, al_string_downcase(al_head(args)), f1, m1);
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "cat") || al_equal(hn, "string-append")) {
    return xa_fev_safe_cat(args, int64_t{0}, nullptr, fuel, mem);
  } else if (al_equal(hn, "len") || al_equal(hn, "length") || al_equal(hn, "string-length")) {
    if (n == int64_t{1}) {
      const auto a = al_head(args);
      if (al_is_str(a)) {
        return al_list(true, al_len(a), fuel, mem);
      } else if ((!(al_equal(hn, "string-length"))) && al_is_vec(a) && (!al_truthy(xa_fev_clo_p(a)))) {
        return al_list(true, al_len(a), fuel, mem);
      } else if ((!(al_equal(hn, "string-length"))) && (al_is_null(a) || al_is_pair(a))) {
        const auto pl = xa_fev_plen_lim(a, int64_t{0}, fuel);
        if (pl >= int64_t{0}) {
          return al_list(true, pl, al_fx_sub(fuel, al_fx_add(pl, int64_t{1})), mem);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "sub") || al_equal(hn, "substring")) {
    if ((n == int64_t{3}) &&
      al_is_str(al_head(args)) &&
      al_truthy(xa_fev_fixp(al_nth(int64_t{1}, args))) &&
      al_truthy(xa_fev_fixp(al_nth(int64_t{2}, args)))) {
      const auto s = al_head(args);
      const auto i = al_nth(int64_t{1}, args);
      const auto j = al_nth(int64_t{2}, args);
      if ((i >= int64_t{0}) && (i <= j) && (j <= al_len(s))) {
        const auto m1 = al_fx_sub(mem, al_fx_add(al_fx_sub(j, i), int64_t{32}));
        if (m1 <= int64_t{0}) {
          return nullptr;
        } else {
          return al_list(true, al_sub(s, i, j), fuel, m1);
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "string-find")) {
    if ((n == int64_t{3}) &&
      al_is_str(al_head(args)) &&
      al_is_str(al_nth(int64_t{1}, args)) &&
      al_truthy(xa_fev_fixp(al_nth(int64_t{2}, args)))) {
      const auto s = al_head(args);
      const auto i = al_nth(int64_t{2}, args);
      if ((i >= int64_t{0}) && (i <= al_len(s))) {
        return al_list(true, al_string_find(s, al_nth(int64_t{1}, args), i), fuel, mem);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "string-eq-at")) {
    if ((n == int64_t{3}) &&
      al_is_str(al_head(args)) &&
      al_truthy(xa_fev_fixp(al_nth(int64_t{1}, args))) &&
      al_is_str(al_nth(int64_t{2}, args)) &&
      (al_nth(int64_t{1}, args) >= int64_t{0})) {
      return al_list(
        true,
        al_string_eq_at(al_head(args), al_nth(int64_t{1}, args), al_nth(int64_t{2}, args)),
        fuel,
        mem
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "char-code-at") || al_equal(hn, "byte") || al_equal(hn, "at")) {
    if ((n == int64_t{2}) && al_truthy(xa_fev_fixp(al_nth(int64_t{1}, args)))) {
      const auto a = al_head(args);
      const auto i = al_nth(int64_t{1}, args);
      if (al_is_str(a) && (i >= int64_t{0}) && (i < al_len(a))) {
        return al_list(true, al_at(a, i), fuel, mem);
      } else if (al_equal(hn, "at") &&
        al_is_vec(a) &&
        (!al_truthy(xa_fev_clo_p(a))) &&
        (i >= int64_t{0}) &&
        (i < al_len(a))) {
        return al_list(true, al_vec_ref(a, i), fuel, mem);
      } else if (al_equal(hn, "at") && al_is_pair(a)) {
        return xa_fev_safe_nth(i, a, fuel, mem);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "format-sexp")) {
    if (n == int64_t{1}) {
      const auto cap = al_if((fuel < int64_t{8192}), [&]() { return fuel; }, [&]() { return int64_t{8192}; });
      const auto rem = xa_fev_tree_ok(al_list(al_head(args)), cap);
      if (rem < int64_t{0}) {
        return nullptr;
      } else {
        const auto fs = al_format_sexp(al_head(args));
        const auto m1 = al_fx_sub(mem, al_fx_add(al_len(fs), int64_t{32}));
        if (m1 <= int64_t{0}) {
          return nullptr;
        } else {
          return al_list(true, fs, al_fx_sub(fuel, al_fx_sub(cap, rem)), m1);
        }
      }
    } else {
      return nullptr;
    }
  } else {
    return xa_fev_bi_num(hn, args, fuel, mem);
  }
}

/// Fast symbol-keyed dispatch for hot pure builtins in `xa-fev-apply-call`, falling back to string-keyed `xa-fev-apply-bi`.
[[nodiscard]] AlVal xa_fev_apply_bi_sym(auto hd, auto args, auto fuel, auto mem) {
  if ((fuel <= int64_t{1}) || (mem <= int64_t{0})) {
    return nullptr;
  } else if (al_eq(hd, al_sym("cons"))) {
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_null(al_tail(al_tail(args))) &&
      (mem > int64_t{32})) {
      return al_list(
        true,
        al_cons(al_head(args), al_head(al_tail(args))),
        al_fx_sub(fuel, int64_t{3}),
        al_fx_sub(mem, int64_t{32})
      );
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("car"))) {
    if (al_is_pair(args) && al_is_null(al_tail(args)) && al_is_pair(al_head(args))) {
      return al_list(true, al_head(al_head(args)), al_fx_sub(fuel, int64_t{2}), mem);
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("cdr"))) {
    if (al_is_pair(args) && al_is_null(al_tail(args)) && al_is_pair(al_head(args))) {
      return al_list(true, al_tail(al_head(args)), al_fx_sub(fuel, int64_t{2}), mem);
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("null")) || al_eq(hd, al_sym("not"))) {
    if (al_is_pair(args) && al_is_null(al_tail(args))) {
      return al_list(true, al_is_null(al_head(args)), al_fx_sub(fuel, int64_t{2}), mem);
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("byte"))) {
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_null(al_tail(al_tail(args))) &&
      al_is_str(al_head(args)) &&
      al_truthy(xa_fev_fixp(al_head(al_tail(args))))) {
      const auto s = al_head(args);
      const auto i = al_head(al_tail(args));
      if ((i >= int64_t{0}) && (i < al_len(s))) {
        return al_list(true, al_at(s, i), al_fx_sub(fuel, int64_t{3}), mem);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("=")) || al_eq(hd, al_sym("fx="))) {
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_null(al_tail(al_tail(args))) &&
      al_truthy(xa_fev_fixp(al_head(args))) &&
      al_truthy(xa_fev_fixp(al_head(al_tail(args))))) {
      return al_list(
        true,
        (al_head(args) == al_head(al_tail(args))),
        al_fx_sub(fuel, int64_t{3}),
        mem
      );
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("<")) || al_eq(hd, al_sym("fx<"))) {
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_null(al_tail(al_tail(args))) &&
      al_truthy(xa_fev_fixp(al_head(args))) &&
      al_truthy(xa_fev_fixp(al_head(al_tail(args))))) {
      return al_list(
        true,
        (al_head(args) < al_head(al_tail(args))),
        al_fx_sub(fuel, int64_t{3}),
        mem
      );
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym(">=")) || al_eq(hd, al_sym("fx>="))) {
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_null(al_tail(al_tail(args))) &&
      al_truthy(xa_fev_fixp(al_head(args))) &&
      al_truthy(xa_fev_fixp(al_head(al_tail(args))))) {
      return al_list(
        true,
        (al_head(args) >= al_head(al_tail(args))),
        al_fx_sub(fuel, int64_t{3}),
        mem
      );
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("<=")) || al_eq(hd, al_sym("fx<="))) {
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_null(al_tail(al_tail(args))) &&
      al_truthy(xa_fev_fixp(al_head(args))) &&
      al_truthy(xa_fev_fixp(al_head(al_tail(args))))) {
      return al_list(
        true,
        (al_head(args) <= al_head(al_tail(args))),
        al_fx_sub(fuel, int64_t{3}),
        mem
      );
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("+")) || al_eq(hd, al_sym("fx+"))) {
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_null(al_tail(al_tail(args))) &&
      al_truthy(xa_fev_fixp(al_head(args))) &&
      al_truthy(xa_fev_fixp(al_head(al_tail(args))))) {
      const auto r = (al_head(args) + al_head(al_tail(args)));
      if (al_truthy(xa_fixnum_fits(r))) {
        return al_list(true, r, al_fx_sub(fuel, int64_t{3}), mem);
      } else {
        return nullptr;
      }
    } else {
      return xa_fev_apply_bi(al_str(hd), args, fuel, mem);
    }
  } else if (al_eq(hd, al_sym("-")) || al_eq(hd, al_sym("fx-"))) {
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_null(al_tail(al_tail(args))) &&
      al_truthy(xa_fev_fixp(al_head(args))) &&
      al_truthy(xa_fev_fixp(al_head(al_tail(args))))) {
      const auto r = (al_head(args) - al_head(al_tail(args)));
      if (al_truthy(xa_fixnum_fits(r))) {
        return al_list(true, r, al_fx_sub(fuel, int64_t{3}), mem);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("bytes-byte"))) {
    if (al_is_pair(args) &&
      al_is_null(al_tail(args)) &&
      al_truthy(xa_fev_fixp(al_head(args))) &&
      (al_head(args) >= int64_t{0}) &&
      (al_head(args) <= int64_t{255}) &&
      (mem > int64_t{32})) {
      return al_list(
        true,
        al_bytes_byte(al_head(args)),
        al_fx_sub(fuel, int64_t{2}),
        al_fx_sub(mem, int64_t{32})
      );
    } else {
      return nullptr;
    }
  } else {
    return xa_fev_apply_bi(al_str(hd), args, fuel, mem);
  }
}

/// Apply a pure builtin `hn` to evaluated argument list `args` charging fuel & allocation bytes; returns
/// `(list t val rem-fuel rem-mem)` or `nil` to fall back cleanly to the sandbox JIT.
[[nodiscard]] AlVal xa_fev_apply_bi(auto hn, auto args, auto fuel, auto mem) {
  const auto n = xa_fev_plen_lim(args, int64_t{0}, fuel);
  if (n < int64_t{0}) {
    return nullptr;
  } else {
    const auto f1 = al_fx_sub(fuel, al_fx_add(n, int64_t{1}));
    if ((f1 <= int64_t{0}) || (mem <= int64_t{0})) {
      return nullptr;
    } else if (al_equal(hn, "cons")) {
      if ((n == int64_t{2}) && (mem > int64_t{32})) {
        return al_list(
          true,
          al_cons(al_head(args), al_nth(int64_t{1}, args)),
          f1,
          al_fx_sub(mem, int64_t{32})
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "car")) {
      if ((n == int64_t{1}) && al_is_pair(al_head(args))) {
        return al_list(true, al_head(al_head(args)), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "cdr")) {
      if ((n == int64_t{1}) && al_is_pair(al_head(args))) {
        return al_list(true, al_tail(al_head(args)), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "caar")) {
      if ((n == int64_t{1}) && al_is_pair(al_head(args)) && al_is_pair(al_head(al_head(args)))) {
        return al_list(true, al_head(al_head(al_head(args))), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "cadr")) {
      if ((n == int64_t{1}) && al_is_pair(al_head(args)) && al_is_pair(al_tail(al_head(args)))) {
        return al_list(true, al_head(al_tail(al_head(args))), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "cdar")) {
      if ((n == int64_t{1}) && al_is_pair(al_head(args)) && al_is_pair(al_head(al_head(args)))) {
        return al_list(true, al_tail(al_head(al_head(args))), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "cddr")) {
      if ((n == int64_t{1}) && al_is_pair(al_head(args)) && al_is_pair(al_tail(al_head(args)))) {
        return al_list(true, al_tail(al_tail(al_head(args))), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "list")) {
      const auto m1 = al_fx_sub(mem, al_fx_mul(n, int64_t{32}));
      if (m1 <= int64_t{0}) {
        return nullptr;
      } else {
        return al_list(true, args, f1, m1);
      }
    } else if (al_equal(hn, "append")) {
      return xa_fev_safe_append_loop(args, nullptr, f1, mem);
    } else if (al_equal(hn, "reverse")) {
      if (n == int64_t{1}) {
        const auto pl = xa_fev_plen_lim(al_head(args), int64_t{0}, f1);
        if (pl < int64_t{0}) {
          return nullptr;
        } else {
          const auto m1 = al_fx_sub(mem, al_fx_mul(pl, int64_t{32}));
          if (m1 <= int64_t{0}) {
            return nullptr;
          } else {
            return al_list(true, al_reverse(al_head(args)), al_fx_sub(f1, al_fx_add(pl, int64_t{1})), m1);
          }
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "nth")) {
      if ((n == int64_t{2}) && al_truthy(xa_fev_fixp(al_head(args)))) {
        return xa_fev_safe_nth(al_head(args), al_nth(int64_t{1}, args), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "null") || al_equal(hn, "not")) {
      if (n == int64_t{1}) {
        return al_list(true, al_is_null(al_head(args)), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "pairp")) {
      if (n == int64_t{1}) {
        return al_list(true, al_is_pair(al_head(args)), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "symbolp")) {
      if (n == int64_t{1}) {
        return al_list(true, al_is_sym(al_head(args)), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "stringp")) {
      if (n == int64_t{1}) {
        return al_list(true, al_is_str(al_head(args)), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "numberp")) {
      if (n == int64_t{1}) {
        return al_list(true, al_is_int(al_head(args)), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "f64p")) {
      if (n == int64_t{1}) {
        return al_list(true, al_is_f64(al_head(args)), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "vecp")) {
      if ((n == int64_t{1}) && (!al_truthy(xa_fev_clo_p(al_head(args))))) {
        return al_list(true, al_is_vec(al_head(args)), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "eq")) {
      if (n == int64_t{2}) {
        const auto a = al_head(args);
        const auto b = al_nth(int64_t{1}, args);
        if (al_truthy(xa_fev_clo_p(a)) || al_truthy(xa_fev_clo_p(b))) {
          return nullptr;
        } else if (al_eq(a, b)) {
          return al_list(true, true, f1, mem);
        } else if ((al_is_str(a) && al_is_str(b)) ||
          (al_is_f64(a) && al_is_f64(b)) ||
          (al_is_int(a) &&
            al_is_int(b) &&
            (!al_truthy(xa_fev_fixp(a))) &&
            (!al_truthy(xa_fev_fixp(b))))) {
          return nullptr;
        } else {
          return al_list(true, nullptr, f1, mem);
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "equal")) {
      if ((n == int64_t{2}) &&
        (!al_truthy(xa_fev_clo_p(al_head(args)))) &&
        (!(al_truthy(xa_fev_clo_p(al_nth(int64_t{1}, args)))))) {
        const auto r = xa_fev_safe_equal(al_list(al_cons(al_head(args), al_nth(int64_t{1}, args))), f1);
        if (al_is_null(r)) {
          return nullptr;
        } else {
          return al_list(true, al_nth(int64_t{1}, r), al_nth(int64_t{2}, r), mem);
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "member")) {
      if (n == int64_t{2}) {
        const auto r = xa_fev_safe_member(al_head(args), al_nth(int64_t{1}, args), f1);
        if (al_is_null(r)) {
          return nullptr;
        } else {
          return al_list(true, al_nth(int64_t{1}, r), al_nth(int64_t{2}, r), mem);
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "assoc")) {
      if (n == int64_t{2}) {
        return xa_fev_safe_assoc(al_head(args), al_nth(int64_t{1}, args), f1, mem);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "__xam_mg")) {
      if ((n == int64_t{2}) &&
        al_is_int(al_head(args)) &&
        (!al_is_f64(al_head(args))) &&
        al_is_str(al_nth(int64_t{1}, args)) &&
        (al_len(al_nth(int64_t{1}, args)) <= int64_t{1024})) {
        const auto res = al_sym(al_cat("__mg_", al_cat(al_str(al_head(args)), al_cat("_", al_nth(int64_t{1}, args)))));
        const auto m1 = al_fx_sub(mem, int64_t{64});
        if (m1 <= int64_t{0}) {
          return nullptr;
        } else {
          return al_list(true, res, f1, m1);
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "__xam_spl")) {
      if (n == int64_t{1}) {
        const auto pl = xa_fev_plen_lim(al_head(args), int64_t{0}, f1);
        if (pl >= int64_t{0}) {
          return al_list(true, al_head(args), al_fx_sub(f1, al_fx_add(pl, int64_t{1})), mem);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "xa-std-proper-list-p")) {
      if (n == int64_t{1}) {
        const auto pl = xa_fev_plen_lim(al_head(args), int64_t{0}, f1);
        if (pl >= int64_t{0}) {
          return al_list(true, true, al_fx_sub(f1, al_fx_add(pl, int64_t{1})), mem);
        } else if (pl == int64_t{-1}) {
          return al_list(true, nullptr, f1, mem);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "__xam_len")) {
      if ((n == int64_t{2}) && al_truthy(xa_fev_fixp(al_nth(int64_t{1}, args)))) {
        const auto pl = xa_fev_plen_lim(al_head(args), int64_t{0}, f1);
        if (pl >= int64_t{0}) {
          return al_list(
            true,
            al_fx_add(al_nth(int64_t{1}, args), pl),
            al_fx_sub(f1, al_fx_add(pl, int64_t{1})),
            mem
          );
        } else if (pl == int64_t{-1}) {
          return al_list(true, int64_t{-1}, f1, mem);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "__xam_drop")) {
      if ((n == int64_t{2}) &&
        al_truthy(xa_fev_fixp(al_head(args))) &&
        (al_head(args) >= int64_t{0}) &&
        (al_head(args) < f1)) {
        return al_list(
          true,
          xa_fev_drop(al_head(args), al_nth(int64_t{1}, args)),
          al_fx_sub(f1, al_head(args)),
          mem
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "error")) {
      return nullptr;
    } else {
      return xa_fev_bi_str(hn, args, n, f1, mem);
    }
  }
}

/// Add `__mg_<id>_*` symbol `x` to `am` when valid (generic `>=` handles bignum ids safely).
// local
[[nodiscard]] AlVal xa_umac_fw_mg_add(auto x, auto am) {
  if (al_is_sym(x)) {
    const auto s = al_string_downcase(al_str(x));
    if ((al_len(s) >= int64_t{7}) &&
      al_string_eq_at(s, int64_t{0}, "__mg_") &&
      (xa_umac_parse_mg_id_loop(s, int64_t{5}, al_len(s), int64_t{0}) >= int64_t{0})) {
      return al_put(am, s, true);
    } else {
      return am;
    }
  } else {
    return am;
  }
}

/// Collect all `__mg_<id>_*` symbols across AST worklist into map `am`.
[[nodiscard]] AlVal xa_umac_fw_mgc(auto x, auto rem, auto am) {
  if (al_is_pair(x)) {
    const auto a = al_head(x);
    if (al_is_pair(a) || al_is_vec(a)) {
      return xa_umac_fw_mgc(a, al_cons(al_tail(x), rem), am);
    } else {
      return xa_umac_fw_mgc(al_tail(x), rem, xa_umac_fw_mg_add(a, am));
    }
  } else if (al_is_vec(x)) {
    const auto r2 = xa_umac_push_vec(x, int64_t{0}, al_len(x), rem);
    if (al_is_null(r2)) {
      return am;
    } else {
      return xa_umac_fw_mgc(al_head(r2), al_tail(r2), am);
    }
  } else if (al_is_null(rem)) {
    return xa_umac_fw_mg_add(x, am);
  } else {
    return xa_umac_fw_mgc(al_head(rem), al_tail(rem), xa_umac_fw_mg_add(x, am));
  }
}

/// Budget-charged check whether `s` is derived from a gensym prefix in `am` (`__mg_<id>_<pfx><non-alnum>...`);
/// returns `(cons matched-bool rem-bud)` or `nil` when `bud` is exhausted (sealing O(N^2) long-symbol CPU DoS).
// local
[[nodiscard]] AlVal xa_umac_fw_derived_bud(auto s, auto am, auto i, auto n, auto bud) {
  if (bud <= int64_t{0}) {
    return nullptr;
  } else if (i >= n) {
    return al_cons(nullptr, bud);
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return (!(((c >= int64_t{48}) && (c <= int64_t{57})) ||
      ((c >= int64_t{97}) && (c <= int64_t{122})) ||
      ((c >= int64_t{65}) && (c <= int64_t{90}))));
  }())) {
    const auto b1 = al_fx_sub(bud, al_fx_add(i, int64_t{1}));
    if (b1 <= int64_t{0}) {
      return nullptr;
    } else if (al_has(am, al_sub(s, int64_t{0}, i))) {
      return al_cons(true, b1);
    } else {
      return xa_umac_fw_derived_bud(s, am, al_fx_add(i, int64_t{1}), n, b1);
    }
  } else {
    return xa_umac_fw_derived_bud(s, am, al_fx_add(i, int64_t{1}), n, al_fx_sub(bud, int64_t{1}));
  }
}

/// True when `sh` is one of the allowed `__xa_b_<builtin>` alias heads in macro output.
// local
[[nodiscard]] AlVal xa_umac_fw_ok_bi_p(auto sh) {
  return al_and(
    (al_len(sh) > int64_t{7}),
    [&]() -> AlVal {
      return al_and(
        al_string_eq_at(sh, int64_t{0}, "__xa_b_"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto bn = al_sub(sh, int64_t{7}, al_len(sh));
            return ((al_string_find(bn, "|", int64_t{0}) < int64_t{0}) &&
              (al_string_find("|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|", al_cat("|", al_cat(bn, "|")), int64_t{0}) >= int64_t{0}));
          }();
        }
      );
    }
  );
}

/// Check whether lowercase symbol `target` appears anywhere in bounded AST worklist `stk`.
// local
[[nodiscard]] AlVal xa_umac_fw_sym_in_p(auto stk, auto target) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if (al_equal(al_string_downcase(al_str(x)), target)) {
        return true;
      } else {
        return xa_umac_fw_sym_in_p(rem, target);
      }
    } else if (al_is_pair(x)) {
      return xa_umac_fw_sym_in_p(al_cons(al_head(x), al_cons(al_tail(x), rem)), target);
    } else if (al_is_vec(x)) {
      return xa_umac_fw_sym_in_p(xa_umac_push_vec(x, int64_t{0}, al_len(x), rem), target);
    } else {
      return xa_umac_fw_sym_in_p(rem, target);
    }
  }
}

/// Bounded check that macro input `args` stays within `rem-nodes` (16,384) and nesting `max-d` (256), matching
/// sandbox pre-checks so oversized inputs fall back immediately to the real OS sandbox.
[[nodiscard]] AlVal xa_umac_fw_arg_ok_p(auto stk, auto rem_n, auto max_d) {
  if (rem_n <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(stk)) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto d = al_tail(it);
    const auto rem = al_tail(stk);
    if (d > max_d) {
      return nullptr;
    } else if (al_is_pair(x)) {
      return xa_umac_fw_arg_ok_p(
        al_cons(al_cons(al_head(x), al_fx_add(d, int64_t{1})), al_cons(al_cons(al_tail(x), d), rem)),
        al_fx_sub(rem_n, int64_t{1}),
        max_d
      );
    } else if (al_is_vec(x)) {
      return nullptr;
    } else if (al_is_sym(x) && (al_len(al_str(x)) > int64_t{4096})) {
      return nullptr;
    } else if (al_is_str(x) && (al_len(x) > int64_t{4096})) {
      return nullptr;
    } else {
      return xa_umac_fw_arg_ok_p(rem, al_fx_sub(rem_n, int64_t{1}), max_d);
    }
  }
}

/// Compiled host mirror of `__xam_chk_out_l`: validates hygiene, privacy, gensyms (bignum-safe and budget-charged),
/// serializability, tree node budget `bud`, and nesting depth `<= 256`; returns `(cons gm rem-bud)` or `nil` on fallback.
[[nodiscard]] AlVal xa_umac_fchk_out_l(auto stk, auto args, auto mid, auto am, auto hn, auto ctx, auto gm, auto bud) {
  if (bud <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(stk)) {
    return al_cons(gm, bud);
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto d = al_tail(it);
    const auto rem = al_tail(stk);
    const auto b1 = al_fx_sub(bud, int64_t{1});
    if (d > int64_t{256}) {
      return nullptr;
    } else if (al_is_sym(x)) {
      const auto s = al_string_downcase(al_str(x));
      const auto sn = al_len(s);
      if (sn > int64_t{4096}) {
        return nullptr;
      } else if ((sn >= int64_t{5}) &&
        (al_string_eq_at(s, int64_t{0}, "__xa_") ||
          ((sn >= int64_t{6}) && al_string_eq_at(s, int64_t{0}, "__xam_")))) {
        return nullptr;
      } else if (al_truthy([&]() -> AlVal {
        const auto pm = al_get(al_at_c<2>(ctx), s);
        return ((!al_is_null(pm)) &&
          (!(al_equal(pm, al_get(al_at_c<3>(ctx), hn)))) &&
          al_is_null(xa_umac_fw_sym_in_p(al_list(args), s)));
      }())) {
        return nullptr;
      } else if ((sn >= int64_t{7}) && al_string_eq_at(s, int64_t{0}, "__mg_")) {
        const auto id = xa_umac_parse_mg_id_loop(s, int64_t{5}, sn, int64_t{0});
        if (id < int64_t{0}) {
          return xa_umac_fchk_out_l(rem, args, mid, am, hn, ctx, gm, b1);
        } else if (al_equal(id, mid)) {
          return xa_umac_fchk_out_l(rem, args, mid, am, hn, ctx, al_put(gm, s, mid), b1);
        } else {
          const auto am2 = al_if(al_is_int(am), [&]() { return xa_obj_x64_str_set(al_get(al_at_c<4>(ctx), hn), xa_umac_fw_mgc(args, nullptr, AlMap{})); }, [&]() { return am; });
          if (al_has(am2, s)) {
            return xa_umac_fchk_out_l(rem, args, mid, am2, hn, ctx, gm, b1);
          } else {
            const auto dr = xa_umac_fw_derived_bud(s, am2, int64_t{7}, sn, al_fx_sub(b1, sn));
            if ((!al_is_null(dr)) &&
              al_truthy(al_head(dr)) &&
              al_truthy([&]() -> AlVal {
                const auto ow = al_get(gm, s);
                return (al_is_null(ow) || al_equal(ow, mid));
              }())) {
              return xa_umac_fchk_out_l(rem, args, mid, am2, hn, ctx, al_put(gm, s, mid), al_tail(dr));
            } else {
              return nullptr;
            }
          }
        }
      } else {
        return xa_umac_fchk_out_l(rem, args, mid, am, hn, ctx, gm, b1);
      }
    } else if (al_is_pair(x)) {
      if (al_is_sym(al_head(x)) &&
        al_truthy([&]() -> AlVal {
          const auto sh = al_string_downcase(al_str(al_head(x)));
          return al_or(al_equal(sh, "__xa_vec_lit"), [&]() -> AlVal { return xa_umac_fw_ok_bi_p(sh); });
        }())) {
        return xa_umac_fchk_out_l(
          al_cons(al_cons(al_tail(x), al_fx_add(d, int64_t{1})), rem),
          args,
          mid,
          am,
          hn,
          ctx,
          gm,
          b1
        );
      } else {
        return xa_umac_fchk_out_l(
          al_cons(al_cons(al_head(x), al_fx_add(d, int64_t{1})), al_cons(al_cons(al_tail(x), d), rem)),
          args,
          mid,
          am,
          hn,
          ctx,
          gm,
          b1
        );
      }
    } else if (al_is_vec(x)) {
      return nullptr;
    } else if (al_is_null(x) || al_is_int(x) || al_is_f64(x) || al_is_str(x)) {
      return xa_umac_fchk_out_l(rem, args, mid, am, hn, ctx, gm, b1);
    } else {
      return nullptr;
    }
  }
}

/// True when symbol string `s` (length `n`) spells `module`, `import`, `newtype`, or `<alias>/newtype` (case-insensitive).
// local
[[nodiscard]] bool xa_umac_decl_cand_p(auto s, int64_t n) {
  if (n == int64_t{6}) {
    const auto c0 = al_at_c<0>(s);
    const auto c1 = al_at_c<1>(s);
    if (((c0 == int64_t{109}) || (c0 == int64_t{77})) &&
      ((c1 == int64_t{111}) || (c1 == int64_t{79}))) {
      return al_equal(al_string_downcase(s), "module");
    } else if (((c0 == int64_t{105}) || (c0 == int64_t{73})) &&
      ((c1 == int64_t{109}) || (c1 == int64_t{77}))) {
      return al_equal(al_string_downcase(s), "import");
    } else {
      return false;
    }
  } else if (n == int64_t{7}) {
    const auto c0 = al_at_c<0>(s);
    const auto c1 = al_at_c<1>(s);
    return (((c0 == int64_t{110}) || (c0 == int64_t{78})) &&
      ((c1 == int64_t{101}) || (c1 == int64_t{69})) &&
      al_equal(al_string_downcase(s), "newtype"));
  } else if ((n > int64_t{8}) && (al_at(s, al_fx_sub(n, int64_t{8})) == int64_t{47})) {
    const auto c1 = al_at(s, al_fx_sub(n, int64_t{7}));
    const auto c2 = al_at(s, al_fx_sub(n, int64_t{6}));
    return (((c1 == int64_t{110}) || (c1 == int64_t{78})) &&
      ((c2 == int64_t{101}) || (c2 == int64_t{69})) &&
      al_string_eq_at(al_string_downcase(s), al_fx_sub(n, int64_t{8}), "/newtype"));
  } else {
    return false;
  }
}

/// Inspect symbol `x` and update fused prescan flags (bit 2: `__*`, bit 32: `__mg_*`).
// local
[[nodiscard]] int64_t xa_umac_ps_sym(auto x, int64_t fl) {
  const auto s = al_str(x);
  const auto n = al_len(s);
  if ((n >= int64_t{2}) && (al_at_c<0>(s) == int64_t{95}) && (al_at_c<1>(s) == int64_t{95})) {
    const auto fl1 = (fl | int64_t{2});
    if ((n >= int64_t{7}) &&
      (al_at_c<4>(s) == int64_t{95}) &&
      al_truthy([&]() -> AlVal {
        const auto c2 = al_at_c<2>(s);
        const auto c3 = al_at_c<3>(s);
        return (((c2 == int64_t{109}) || (c2 == int64_t{77})) &&
          ((c3 == int64_t{103}) || (c3 == int64_t{71})));
      }())) {
      return (fl1 | int64_t{32});
    } else {
      return fl1;
    }
  } else {
    return fl;
  }
}

/// Fast zero-alloc cdr-spine prescan inside a single form body (below declaration level), updating `fl`
/// (bit 1: vecp or f64p, bit 2: `__*`, bit 4: nested decl head, bit 32: `__mg_*`). Over-approximates across `quote`
/// heads so `case`/`match`/`let` clauses headed by `quote` never bypass `xa-nt-desugar-forms` or `xa-mod-chk-nested-modimp`.
// local
[[nodiscard]] int64_t xa_umac_ps_walk(auto x, auto is_hd, auto stk, int64_t fl) {
  if (al_is_pair(x)) {
    const auto hd = al_head(x);
    const auto tl = al_tail(x);
    if (al_is_pair(hd)) {
      const auto hd0 = al_head(hd);
      const auto fl1 = [&]() -> AlVal {
        if (al_is_sym(hd0) && (!al_is_null(hd0))) {
          const auto s = al_str(hd0);
          const auto n = al_len(s);
          const auto fl0 = xa_umac_ps_sym(hd0, fl);
          if (xa_umac_decl_cand_p(s, n)) {
            return (fl0 | int64_t{4});
          } else {
            return fl0;
          }
        } else {
          return fl;
        }
      }();
      return xa_umac_ps_walk(
        al_if(al_is_sym(hd0), [&]() { return al_tail(hd); }, [&]() { return hd; }),
        (!al_is_sym(hd0)),
        al_if(al_is_null(tl), [&]() { return stk; }, [&]() { return al_cons(al_cons(tl, nullptr), stk); }),
        fl1
      );
    } else if (al_is_sym(hd) && (!al_is_null(hd))) {
      const auto fl0 = xa_umac_ps_sym(hd, fl);
      const auto fl1 = al_if((al_truthy(is_hd) && xa_umac_decl_cand_p(al_str(hd), al_len(al_str(hd)))), [&]() { return (fl0 | int64_t{4}); }, [&]() { return fl0; });
      return xa_umac_ps_walk(tl, nullptr, stk, fl1);
    } else if (al_is_vec(hd)) {
      return xa_umac_ps_walk(
        tl,
        nullptr,
        xa_umac_push_vec_q(hd, int64_t{0}, al_len(hd), stk),
        (fl | int64_t{1})
      );
    } else if (al_is_f64(hd)) {
      return xa_umac_ps_walk(tl, nullptr, stk, (fl | int64_t{1}));
    } else {
      return xa_umac_ps_walk(tl, nullptr, stk, fl);
    }
  } else if (al_is_sym(x) && (!al_is_null(x))) {
    const auto fl1 = xa_umac_ps_sym(x, fl);
    if (al_is_null(stk)) {
      return fl1;
    } else {
      const auto it = al_head(stk);
      return xa_umac_ps_walk(al_head(it), al_tail(it), al_tail(stk), fl1);
    }
  } else if (al_is_vec(x)) {
    const auto s1 = xa_umac_push_vec_q(x, int64_t{0}, al_len(x), stk);
    const auto fl1 = (fl | int64_t{1});
    if (al_is_null(s1)) {
      return fl1;
    } else {
      const auto it = al_head(s1);
      return xa_umac_ps_walk(al_head(it), al_tail(it), al_tail(s1), fl1);
    }
  } else if (al_is_f64(x)) {
    const auto fl1 = (fl | int64_t{1});
    if (al_is_null(stk)) {
      return fl1;
    } else {
      const auto it = al_head(stk);
      return xa_umac_ps_walk(al_head(it), al_tail(it), al_tail(stk), fl1);
    }
  } else if (al_is_null(stk)) {
    return fl;
  } else {
    const auto it = al_head(stk);
    return xa_umac_ps_walk(al_head(it), al_tail(it), al_tail(stk), fl);
  }
}

/// Push elements of vector `v[i..n)` (`is-hd` true per element) onto prescan stack `stk`.
// local
[[nodiscard]] AlVal xa_umac_push_vec_q(auto v, int64_t i, int64_t n, auto stk) {
  if (i >= n) {
    return stk;
  } else {
    return xa_umac_push_vec_q(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_cons(al_at(v, i), true), stk)
    );
  }
}

/// Tail-recursive worker for `xa-umac-prescan-top` using explicit continuation stack `stk` for top-level `(module ...)` bodies.
// local
[[nodiscard]] int64_t xa_umac_prescan_top_stk(auto forms, auto in_mod, auto stk, int64_t fl) {
  if (!al_is_pair(forms)) {
    const auto fl1 = al_if(al_is_null(forms), [&]() { return fl; }, [&]() { return xa_umac_ps_walk(forms, true, nullptr, fl); });
    if (al_is_null(stk)) {
      return fl1;
    } else {
      return xa_umac_prescan_top_stk(al_head(al_head(stk)), al_tail(al_head(stk)), al_tail(stk), fl1);
    }
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
      const auto hd = al_head(f);
      const auto s = al_str(hd);
      const auto n = al_len(s);
      const auto fl0 = xa_umac_ps_sym(hd, fl);
      if ((n == int64_t{6}) &&
        al_truthy([&]() -> AlVal {
          const auto c0 = al_at_c<0>(s);
          return ((c0 == int64_t{109}) || (c0 == int64_t{77}));
        }()) &&
        al_equal(al_string_downcase(s), "module")) {
        const auto fl1 = al_if(al_truthy(in_mod), [&]() { return (fl0 | int64_t{12}); }, [&]() { return (fl0 | int64_t{8}); });
        if ((!al_truthy(in_mod)) && al_is_pair(al_tail(f))) {
          return xa_umac_prescan_top_stk(
            al_tail(al_tail(f)),
            true,
            al_cons(al_cons(rem, nullptr), stk),
            xa_umac_ps_walk(al_head(al_tail(f)), true, nullptr, fl1)
          );
        } else {
          return xa_umac_prescan_top_stk(
            rem,
            in_mod,
            stk,
            xa_umac_ps_walk(al_tail(f), nullptr, nullptr, fl1)
          );
        }
      } else if ((n == int64_t{6}) &&
        al_truthy([&]() -> AlVal {
          const auto c0 = al_at_c<0>(s);
          return ((c0 == int64_t{105}) || (c0 == int64_t{73}));
        }()) &&
        al_equal(al_string_downcase(s), "import")) {
        return xa_umac_prescan_top_stk(
          rem,
          in_mod,
          stk,
          xa_umac_ps_walk(al_tail(f), nullptr, nullptr, (fl0 | int64_t{8}))
        );
      } else if (xa_umac_decl_cand_p(s, n)) {
        const auto low = al_string_downcase(s);
        const auto fl1 = al_if(al_truthy(xa_nt_head_any_p(low)), [&]() { return (fl0 | int64_t{16}); }, [&]() { return fl0; });
        return xa_umac_prescan_top_stk(
          rem,
          in_mod,
          stk,
          xa_umac_ps_walk(al_tail(f), nullptr, nullptr, fl1)
        );
      } else {
        return xa_umac_prescan_top_stk(
          rem,
          in_mod,
          stk,
          xa_umac_ps_walk(al_tail(f), nullptr, nullptr, fl0)
        );
      }
    } else {
      return xa_umac_prescan_top_stk(rem, in_mod, stk, xa_umac_ps_walk(f, true, nullptr, fl));
    }
  }
}

/// Scan one top-level or direct module-body form list `forms` for the fused `xa-expand-user-macros-pm` prescan:
/// bit 1 `vecp`, bit 2 non-quoted `__*`, bit 4 nested decl, bit 8 top `module`/`import`, bit 16 top/mod `newtype`, bit 32 `__mg_*`.
[[nodiscard]] int64_t xa_umac_prescan_top(auto forms, auto in_mod, int64_t fl) {
  return xa_umac_prescan_top_stk(forms, in_mod, nullptr, fl);
}

/// Fast post-expansion `xa-nt-desugar-forms` skipping `xa-nt-chk-nested` when no `newtype` candidate appears anywhere.
[[nodiscard]] AlVal xa_umac_nt_desugar_fast(auto forms) {
  const auto pf = xa_umac_prescan_top(forms, nullptr, int64_t{0});
  if ((pf & int64_t{20}) == int64_t{0}) {
    return forms;
  } else {
    return xa_nt_desugar_forms(forms);
  }
}

/// Build symbol-keyed `!map` `csym` from candidate map key list `ks` (lowercase symbol -> lowercase name string).
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_umac_cmap_syms(auto ks, AlMap acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_umac_cmap_syms(al_tail(ks), al_put(acc, al_sym(al_head(ks)), al_head(ks)));
  }
}

/// Direct-spine candidate symbol collector caching lowercase non-candidate symbols as `0` in `!map` `csym`.
// local
// !unique: csym: !map
[[nodiscard]] AlVal xa_umac_syms_in_walk(auto forms, auto cmap, auto dups, auto x, auto stk, AlMap csym, auto out) {
  if (al_is_pair(x)) {
    const auto hd = al_head(x);
    const auto tl = al_tail(x);
    if (al_is_pair(hd)) {
      return xa_umac_syms_in_walk(
        forms,
        cmap,
        dups,
        hd,
        al_if(al_is_null(tl), [&]() { return stk; }, [&]() { return al_cons(tl, stk); }),
        csym,
        out
      );
    } else if (al_is_sym(hd) && (!al_is_null(hd))) {
      const auto r0 = al_get(csym, hd);
      if (al_eq(r0, int64_t{0})) {
        if (!al_is_null(tl)) {
          return xa_umac_syms_in_walk(forms, cmap, dups, tl, stk, csym, out);
        } else if (al_is_pair(stk)) {
          return xa_umac_syms_in_walk(forms, cmap, dups, al_head(stk), al_tail(stk), csym, out);
        } else {
          return xa_umac_syms_in_next(forms, cmap, dups, csym, out);
        }
      } else if (!al_is_null(r0)) {
        const auto o1 = al_cons(r0, out);
        if (!al_is_null(tl)) {
          return xa_umac_syms_in_walk(forms, cmap, dups, tl, stk, csym, o1);
        } else if (al_is_pair(stk)) {
          return xa_umac_syms_in_walk(forms, cmap, dups, al_head(stk), al_tail(stk), csym, o1);
        } else {
          return xa_umac_syms_in_next(forms, cmap, dups, csym, o1);
        }
      } else {
        const auto s = al_str(hd);
        const auto up = xa_str_has_upper_p(s, int64_t{0}, al_len(s));
        const auto low = al_if(al_truthy(up), [&]() { return al_string_downcase(s); }, [&]() { return s; });
        const auto hit = al_if(al_truthy(up), [&]() { return xa_sb_has_p(low, cmap); }, [&]() { return nullptr; });
        const auto o1 = al_if(al_truthy(hit), [&]() { return al_cons(low, out); }, [&]() { return out; });
        const AlMap c1 = al_put(csym, hd, al_if(al_truthy(hit), [&]() { return low; }, [&]() { return int64_t{0}; })); // !unique
        if (!al_is_null(tl)) {
          return xa_umac_syms_in_walk(forms, cmap, dups, tl, stk, c1, o1);
        } else if (al_is_pair(stk)) {
          return xa_umac_syms_in_walk(forms, cmap, dups, al_head(stk), al_tail(stk), c1, o1);
        } else {
          return xa_umac_syms_in_next(forms, cmap, dups, c1, o1);
        }
      }
    } else if (al_is_vec(hd)) {
      return xa_umac_syms_in_walk(
        forms,
        cmap,
        dups,
        al_if(al_is_null(tl), [&]() { return nullptr; }, [&]() { return tl; }),
        xa_umac_push_vec(hd, int64_t{0}, al_len(hd), stk),
        csym,
        out
      );
    } else if (!al_is_null(tl)) {
      return xa_umac_syms_in_walk(forms, cmap, dups, tl, stk, csym, out);
    } else if (al_is_pair(stk)) {
      return xa_umac_syms_in_walk(forms, cmap, dups, al_head(stk), al_tail(stk), csym, out);
    } else {
      return xa_umac_syms_in_next(forms, cmap, dups, csym, out);
    }
  } else if (al_is_sym(x) && (!al_is_null(x))) {
    const auto r0 = al_get(csym, x);
    if (al_eq(r0, int64_t{0})) {
      if (al_is_pair(stk)) {
        return xa_umac_syms_in_walk(forms, cmap, dups, al_head(stk), al_tail(stk), csym, out);
      } else {
        return xa_umac_syms_in_next(forms, cmap, dups, csym, out);
      }
    } else if (!al_is_null(r0)) {
      if (al_is_pair(stk)) {
        return xa_umac_syms_in_walk(
          forms,
          cmap,
          dups,
          al_head(stk),
          al_tail(stk),
          csym,
          al_cons(r0, out)
        );
      } else {
        return xa_umac_syms_in_next(forms, cmap, dups, csym, al_cons(r0, out));
      }
    } else {
      const auto s = al_str(x);
      const auto up = xa_str_has_upper_p(s, int64_t{0}, al_len(s));
      const auto low = al_if(al_truthy(up), [&]() { return al_string_downcase(s); }, [&]() { return s; });
      const auto hit = al_if(al_truthy(up), [&]() { return xa_sb_has_p(low, cmap); }, [&]() { return nullptr; });
      const auto o1 = al_if(al_truthy(hit), [&]() { return al_cons(low, out); }, [&]() { return out; });
      const AlMap c1 = al_put(csym, x, al_if(al_truthy(hit), [&]() { return low; }, [&]() { return int64_t{0}; })); // !unique
      if (al_is_pair(stk)) {
        return xa_umac_syms_in_walk(forms, cmap, dups, al_head(stk), al_tail(stk), c1, o1);
      } else {
        return xa_umac_syms_in_next(forms, cmap, dups, c1, o1);
      }
    }
  } else if (al_is_vec(x)) {
    const auto s1 = xa_umac_push_vec(x, int64_t{0}, al_len(x), stk);
    if (al_is_pair(s1)) {
      return xa_umac_syms_in_walk(forms, cmap, dups, al_head(s1), al_tail(s1), csym, out);
    } else {
      return xa_umac_syms_in_next(forms, cmap, dups, csym, out);
    }
  } else if (al_is_pair(stk)) {
    return xa_umac_syms_in_walk(forms, cmap, dups, al_head(stk), al_tail(stk), csym, out);
  } else {
    return xa_umac_syms_in_next(forms, cmap, dups, csym, out);
  }
}

/// Advance fused non-candidate symbol scan to the next non-prunable top-level form.
// !unique: csym: !map
[[nodiscard]] AlVal xa_umac_syms_in_next(auto forms, auto cmap, auto dups, AlMap csym, auto out) {
  if (al_is_null(forms)) {
    return out;
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_is_prunable_cand_p(f, cmap, dups))) {
      return xa_umac_syms_in_next(al_tail(forms), cmap, dups, csym, out);
    } else {
      return xa_umac_syms_in_walk(al_tail(forms), cmap, dups, f, nullptr, csym, out);
    }
  }
}

