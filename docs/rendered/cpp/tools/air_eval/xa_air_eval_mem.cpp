// [Alien pure view (cpp) | 191 fns, 0 structs | 4 effectful]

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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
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
template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);
    return AlVal(d);
  } else { (void)m; (void)k; return AlVal(d); }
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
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
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
inline std::string al_hmac_sha256(const std::string&, const std::string&) { return std::string(32, '\0'); }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c <= 32 || c == '(' || c == ')' || c == '"' || c == ';') break;
    ++i;
  }
  return i;
}
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }

/// Engine state is private to the interpreter; AIR values never observe this representation.
using XaaeState = std::vector<AlVal>;

[[nodiscard]] XaaeParseRes xaire_parse_len_lin(AlVal form);
[[nodiscard]] AlVal xaire_parse_len_lin_terms(AlVal xs, AlVal acc);
[[nodiscard]] AlVal xaire_packed_rt_spec_ext(std::string rname);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_deref_live_href(AlVal v, XaaeGenSet dgen, XaaeIntMap agen);
[[nodiscard]] std::string xaire_rt_type_name(AlVal v, XaaeMemMap mem);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_map_pairs(auto xs, XaaeAnyMap m, XaaeGenSet dgen, XaaeIntMap agen, XaaeMemMap mem, XaaeArenaStack astk);

/// Initial virtual heap bump pointer (0x10000000) above the raw data segment.
[[nodiscard]] int64_t xaire_hp_init() {
  return int64_t{268435456};
}

/// Initializes the simulated Thread Context map with nursery bounds, caps-mask, and virtual stack pointer.
[[nodiscard]] XaaeMemMap xaire_tc_init() {
  const auto tc = AlMap{};
  const auto tc_2 = al_put(tc, int64_t{0}, int64_t{0});
  const auto tc_3 = al_put(tc_2, int64_t{16}, int64_t{268435456});
  const auto tc_4 = al_put(tc_3, int64_t{24}, int64_t{268500992});
  const auto tc_5 = al_put(tc_4, int64_t{32}, int64_t{65536});
  const auto tc_6 = al_put(tc_5, int64_t{200}, int64_t{0});
  const auto tc_7 = al_put(tc_6, int64_t{208}, int64_t{0});
  const auto tc_8 = al_put(tc_7, int64_t{216}, int64_t{0});
  const auto tc_9 = al_put(tc_8, int64_t{496}, int64_t{1023});
  const auto tc_10 = al_put(tc_9, int64_t{65496}, int64_t{0});
  const auto tc_11 = al_put(tc_10, int64_t{-1}, int64_t{268500992});
  const auto tc_12 = al_put(tc_11, int64_t{-2}, int64_t{536870912});
  return tc_12;
}

/// Encodes a runtime value into its 64-bit tagged Alien machine word representation (nil=7, t=19, fixnum<<3, href|tag).
[[nodiscard]] AlVal xaire_val_to_word64(auto v) {
  if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-href")))) {
    return xaire_uwrap((al_nth(int64_t{1}, v) + al_nth(int64_t{2}, v)), int64_t{64});
  } else if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-ptr")))) {
    return al_nth(int64_t{1}, v);
  } else if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-i64")))) {
    return xaire_uwrap(al_nth(int64_t{1}, v), int64_t{64});
  } else if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-f64")))) {
    return xaire_f64_to_bits(al_nth(int64_t{1}, v));
  } else if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-b1")))) {
    if (al_truthy(al_nth(int64_t{1}, v))) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_is_null(v)) {
    return int64_t{7};
  } else if (al_eq(v, true)) {
    return int64_t{19};
  } else if (al_truthy(xaire_fixnum_p(v))) {
    return xaire_uwrap((v * int64_t{8}), int64_t{64});
  } else if (al_is_f64(v)) {
    return xaire_f64_to_bits(v);
  } else {
    return int64_t{0};
  }
}

/// Decodes a 64-bit tagged Alien machine word back into nil, t, a signed fixnum, or a tagged heap href.
[[nodiscard]] AlVal xaire_word64_to_val(auto u64) {
  const auto tg = al_mod(u64, int64_t{8});
  if (u64 == int64_t{7}) {
    return nullptr;
  } else if (u64 == int64_t{19}) {
    return true;
  } else if (tg == int64_t{0}) {
    return al_div(xaire_i64_wrap(u64), int64_t{8});
  } else {
    return xaire_mk_href((u64 - tg), tg);
  }
}

/// Decode as a signed word, then arithmetically shift past the three tag bits.
/// This also discards nonzero tag bits on inputs that were not already aligned.
[[nodiscard]] AlVal xaire_fix_word_to_val(auto w) {
  const auto n = xaire_i64_wrap(w);
  if (al_truthy(xaire_fixnum_p(n))) {
    return al_shr(n, int64_t{3});
  } else {
    return al_div(n, int64_t{8});
  }
}

/// Extracts a 64-bit unsigned integer from a virtual-memory word cell (wraw, wval, or bare int).
[[nodiscard]] AlVal xaire_word_as_u64(auto w) {
  if (al_is_null(w)) {
    return int64_t{0};
  } else if (al_truthy(xaire_tag_head_p(w, al_sym("wraw")))) {
    return al_nth(int64_t{1}, w);
  } else if (al_truthy(xaire_tag_head_p(w, al_sym("wval")))) {
    return xaire_val_to_word64(al_nth(int64_t{1}, w));
  } else if (al_is_int(w)) {
    return xaire_uwrap(w, int64_t{64});
  } else {
    return int64_t{0};
  }
}

/// Extracts a boxed runtime value from a virtual-memory word cell, preserving host objects stored as wval.
[[nodiscard]] AlVal xaire_word_as_val(auto w) {
  if (al_is_null(w)) {
    return nullptr;
  } else if (al_truthy(xaire_tag_head_p(w, al_sym("wval")))) {
    return al_nth(int64_t{1}, w);
  } else if (al_truthy(xaire_tag_head_p(w, al_sym("wraw")))) {
    return xaire_word64_to_val(al_nth(int64_t{1}, w));
  } else if (al_is_int(w)) {
    return xaire_word64_to_val(xaire_uwrap(w, int64_t{64}));
  } else {
    return w;
  }
}

/// Reads a single byte from an arbitrary byte address inside the 8-byte-aligned word memory map.
[[nodiscard]] int64_t xaire_read_byte(XaaeMemMap mem, AlVal addr) {
  const auto off = al_mod(addr, int64_t{8});
  const auto waddr = (addr - off);
  const auto u = xaire_word_as_u64(al_get(mem, waddr));
  return al_mod(al_div(u, xaire_pow2((off * int64_t{8}))), int64_t{256});
}

/// Updates a single byte inside an 8-byte word cell, converting the touched word into raw wraw bits.
[[nodiscard]] XaaeMemMap xaire_write_byte(XaaeMemMap mem, AlVal addr, AlVal b) {
  const auto off = al_mod(addr, int64_t{8});
  const auto waddr = (addr - off);
  const auto u = xaire_word_as_u64(al_get(mem, waddr));
  const auto sh = xaire_pow2((off * int64_t{8}));
  const auto oldb = al_mod(al_div(u, sh), int64_t{256});
  const auto nu = ((u - (oldb * sh)) + (al_mod(b, int64_t{256}) * sh));
  return al_put(mem, waddr, al_list(al_sym("wraw"), nu));
}

/// Tail-recursively reads n little-endian bytes from virtual memory into an unsigned integer.
[[nodiscard]] AlVal xaire_read_bytes_le_loop(XaaeMemMap mem, AlVal addr, int64_t i, int64_t n, AlVal acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto b = xaire_read_byte(mem, (addr + i));
    return xaire_read_bytes_le_loop(
      mem,
      addr,
      al_fx_add(i, int64_t{1}),
      n,
      (acc + (b * xaire_pow2((i * int64_t{8}))))
    );
  }
}

/// Tail-recursively writes the low n little-endian bytes of an unsigned integer into virtual memory.
[[nodiscard]] XaaeMemMap xaire_write_bytes_le_loop(XaaeMemMap mem, AlVal addr, AlVal u, int64_t i, int64_t n) {
  if (i >= n) {
    return mem;
  } else {
    return xaire_write_bytes_le_loop(
      xaire_write_byte(mem, (addr + i), al_mod(u, int64_t{256})),
      addr,
      al_div(u, int64_t{256}),
      al_fx_add(i, int64_t{1}),
      n
    );
  }
}

/// Loads a typed AIR value (val, ptr, f64, f32, b1, i64..i8) from virtual memory, preserving wval on aligned val loads.
[[nodiscard]] AlVal xaire_mem_load(XaaeMemMap mem, AlVal addr, AlVal ty) {
  if (al_equal(ty, "val") && (al_mod(addr, int64_t{8}) == int64_t{0})) {
    return xaire_word_as_val(al_get(mem, addr));
  } else if (al_equal(ty, "val")) {
    return xaire_word64_to_val(xaire_read_bytes_le_loop(mem, addr, int64_t{0}, int64_t{8}, int64_t{0}));
  } else if (al_equal(ty, "ptr")) {
    const auto u = al_if((al_mod(addr, int64_t{8}) == int64_t{0}), [&]() { return xaire_word_as_u64(al_get(mem, addr)); }, [&]() { return xaire_read_bytes_le_loop(mem, addr, int64_t{0}, int64_t{8}, int64_t{0}); });
    return xaire_mk_ptr(u);
  } else if (al_equal(ty, "f64")) {
    const auto u = al_if((al_mod(addr, int64_t{8}) == int64_t{0}), [&]() { return xaire_word_as_u64(al_get(mem, addr)); }, [&]() { return xaire_read_bytes_le_loop(mem, addr, int64_t{0}, int64_t{8}, int64_t{0}); });
    return xaire_mk_f64(xaire_bits_to_f64(u));
  } else if (al_equal(ty, "f32")) {
    const auto u = xaire_read_bytes_le_loop(mem, addr, int64_t{0}, int64_t{4}, int64_t{0});
    return xaire_mk_f64(xaire_bits32_to_f64(u));
  } else if (al_equal(ty, "b1")) {
    const auto b = xaire_read_byte(mem, addr);
    return xaire_mk_b1((!(b == int64_t{0})));
  } else if (al_equal(ty, "i64")) {
    const auto u = al_if((al_mod(addr, int64_t{8}) == int64_t{0}), [&]() { return xaire_word_as_u64(al_get(mem, addr)); }, [&]() { return xaire_read_bytes_le_loop(mem, addr, int64_t{0}, int64_t{8}, int64_t{0}); });
    return xaire_mk_i64(u);
  } else if (al_equal(ty, "i32") || al_equal(ty, "i16") || al_equal(ty, "i8")) {
    const auto w = xaire_type_bits(ty);
    const auto nb = al_div(w, int64_t{8});
    const auto u = xaire_read_bytes_le_loop(mem, addr, int64_t{0}, nb, int64_t{0});
    return xaire_mk_int_typed(u, ty);
  } else {
    return xaire_mk_i64(xaire_read_bytes_le_loop(mem, addr, int64_t{0}, int64_t{8}, int64_t{0}));
  }
}

/// Stores a typed AIR value into virtual memory, using wval for aligned val stores and little-endian bytes otherwise.
[[nodiscard]] XaaeMemMap xaire_mem_store(XaaeMemMap mem, AlVal addr, AlVal ty, AlVal v) {
  if (al_equal(ty, "val") && (al_mod(addr, int64_t{8}) == int64_t{0})) {
    return al_put(mem, addr, al_list(al_sym("wval"), v));
  } else if (al_equal(ty, "val")) {
    return xaire_write_bytes_le_loop(mem, addr, xaire_val_to_word64(v), int64_t{0}, int64_t{8});
  } else if (al_equal(ty, "ptr")) {
    const auto u = xaire_uwrap(xaire_unwrap_int(v), int64_t{64});
    if (al_mod(addr, int64_t{8}) == int64_t{0}) {
      return al_put(mem, addr, al_list(al_sym("wraw"), u));
    } else {
      return xaire_write_bytes_le_loop(mem, addr, u, int64_t{0}, int64_t{8});
    }
  } else if (al_equal(ty, "f64")) {
    const auto u = xaire_f64_to_bits(xaire_unwrap_f64(v));
    if (al_mod(addr, int64_t{8}) == int64_t{0}) {
      return al_put(mem, addr, al_list(al_sym("wraw"), u));
    } else {
      return xaire_write_bytes_le_loop(mem, addr, u, int64_t{0}, int64_t{8});
    }
  } else if (al_equal(ty, "f32")) {
    const auto u = xaire_f64_to_bits32(xaire_unwrap_f64(v));
    return xaire_write_bytes_le_loop(mem, addr, u, int64_t{0}, int64_t{4});
  } else if (al_equal(ty, "b1")) {
    return xaire_write_byte(mem, addr, (al_truthy(xaire_b1_true_p(v)) ? int64_t{1} : int64_t{0}));
  } else if (al_equal(ty, "i64")) {
    const auto u = xaire_uwrap(xaire_unwrap_int(v), int64_t{64});
    if (al_mod(addr, int64_t{8}) == int64_t{0}) {
      return al_put(mem, addr, al_list(al_sym("wraw"), u));
    } else {
      return xaire_write_bytes_le_loop(mem, addr, u, int64_t{0}, int64_t{8});
    }
  } else if (al_equal(ty, "i32") || al_equal(ty, "i16") || al_equal(ty, "i8")) {
    const auto w = xaire_type_bits(ty);
    const auto nb = al_div(w, int64_t{8});
    const auto u = xaire_uwrap(xaire_unwrap_int(v), w);
    return xaire_write_bytes_le_loop(mem, addr, u, int64_t{0}, nb);
  } else {
    return xaire_write_bytes_le_loop(
      mem,
      addr,
      xaire_uwrap(xaire_unwrap_int(v), int64_t{64}),
      int64_t{0},
      int64_t{8}
    );
  }
}

/// Validates that the stored value matches the float or integer/pointer memory type before calling xaire-mem-store.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_mem_store_safe(XaaeMemMap mem, AlVal addr, AlVal ty, AlVal v, std::string op) {
  if (al_equal(ty, "f64") || al_equal(ty, "f32")) {
    const auto fv = xaire_unwrap_f64(v);
    if (al_is_f64(fv)) {
      return std::make_tuple(true, xaire_mem_store(mem, addr, ty, v));
    } else {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(op, ": expected f64 for ", al_cat(ty, " store"))));
    }
  } else if (al_equal(ty, "ptr") ||
    al_equal(ty, "i64") ||
    al_equal(ty, "i32") ||
    al_equal(ty, "i16") ||
    al_equal(ty, "i8")) {
    const auto iv = xaire_unwrap_int(v);
    if (al_is_int(iv)) {
      return std::make_tuple(true, xaire_mem_store(mem, addr, ty, v));
    } else {
      return std::make_tuple(nullptr, al_list(
        al_sym("trap"),
        "type",
        al_cat(op, ": expected int/ptr for ", al_cat(ty, " store"))
      ));
    }
  } else {
    return std::make_tuple(true, xaire_mem_store(mem, addr, ty, v));
  }
}

/// Checks whether the 8-byte word containing an address belongs to a dead arena generation, trapping on UAF.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_addr_live(AlVal addr, XaaeGenSet dead_gens, XaaeIntMap alloc_gens) {
  const auto aligned = (addr - al_mod(addr, int64_t{8}));
  const auto agen = al_get(alloc_gens, aligned);
  if (al_is_int(agen) && al_has(dead_gens, agen)) {
    return std::make_tuple(nullptr, al_list(
      al_sym("trap"),
      "arena-use-after-free",
      al_cat("access to dead arena address 0x", xaire_to_hex(addr))
    ));
  } else {
    return std::make_tuple(true, addr);
  }
}

/// Extracts an effective base address from a ptr, tag-folded href (base + tag), or int and verifies arena liveness.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_base_addr(AlVal base, XaaeGenSet dead_gens, XaaeIntMap alloc_gens) {
  const auto [ok, dv] = xaire_deref(base, dead_gens);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else {
    const auto addr = [&]() -> AlVal {
      if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-ptr")))) {
        return al_nth(int64_t{1}, dv);
      } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href")))) {
        return (al_nth(int64_t{1}, dv) + al_nth(int64_t{2}, dv));
      } else if (al_is_int(dv)) {
        return dv;
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(addr)) {
      return std::make_tuple(nullptr, al_list(
        al_sym("trap"),
        "type",
        al_cat("expected ptr/val address, got ", xaire_format_val(base))
      ));
    } else {
      return xaire_check_addr_live(addr, dead_gens, alloc_gens);
    }
  }
}

/// Forward word-granularity copy loop preserving wval boxed entries when src, dst, and length are 8-byte aligned.
[[nodiscard]] XaaeMemMap xaire_memcpy_words_loop(XaaeMemMap mem, AlVal dst, AlVal src, AlVal i, AlVal n) {
  if (i >= n) {
    return mem;
  } else {
    const auto w = al_get(mem, (src + i));
    const auto nm = al_if(al_is_null(w), [&]() { return al_del(mem, (dst + i)); }, [&]() { return al_put(mem, (dst + i), w); });
    return xaire_memcpy_words_loop(nm, dst, src, (i + int64_t{8}), n);
  }
}

/// Zero-initializes 8-byte words across an allocated stack buffer for l.alloca.
[[nodiscard]] XaaeMemMap xaire_zero_mem_loop(XaaeMemMap mem, AlVal base, int64_t off, int64_t limit) {
  if (off >= limit) {
    return mem;
  } else {
    return xaire_zero_mem_loop(
      al_put(mem, (base + off), al_list(al_sym("wraw"), int64_t{0})),
      base,
      (off + int64_t{8}),
      limit
    );
  }
}

/// Backward word-granularity copy loop preserving wval entries for overlapping aligned regions.
[[nodiscard]] XaaeMemMap xaire_memcpy_words_rev_loop(XaaeMemMap mem, AlVal dst, AlVal src, AlVal i) {
  if (i < int64_t{0}) {
    return mem;
  } else {
    const auto w = al_get(mem, (src + i));
    const auto nm = al_if(al_is_null(w), [&]() { return al_del(mem, (dst + i)); }, [&]() { return al_put(mem, (dst + i), w); });
    return xaire_memcpy_words_rev_loop(nm, dst, src, (i - int64_t{8}));
  }
}

/// Forward byte-by-byte memory copy loop for unaligned transfers.
[[nodiscard]] XaaeMemMap xaire_memcpy_loop(XaaeMemMap mem, AlVal dst, AlVal src, AlVal i, AlVal n) {
  if (i >= n) {
    return mem;
  } else {
    const auto b = xaire_read_byte(mem, (src + i));
    return xaire_memcpy_loop(xaire_write_byte(mem, (dst + i), b), dst, src, (i + int64_t{1}), n);
  }
}

/// Backward byte-by-byte memory copy loop handling overlapping unaligned transfers safely.
[[nodiscard]] XaaeMemMap xaire_memcpy_rev_loop(XaaeMemMap mem, AlVal dst, AlVal src, AlVal i) {
  if (i < int64_t{0}) {
    return mem;
  } else {
    const auto b = xaire_read_byte(mem, (src + i));
    return xaire_memcpy_rev_loop(xaire_write_byte(mem, (dst + i), b), dst, src, (i - int64_t{1}));
  }
}

/// Copies n bytes in virtual memory, preserving wval objects on aligned copies and handling overlap safely.
[[nodiscard]] XaaeMemMap xaire_memcpy(XaaeMemMap mem, AlVal dst, AlVal src, AlVal n) {
  if (n <= int64_t{0}) {
    return mem;
  } else if ((al_mod(dst, int64_t{8}) == int64_t{0}) &&
    (al_mod(src, int64_t{8}) == int64_t{0}) &&
    (al_mod(n, int64_t{8}) == int64_t{0})) {
    if ((dst > src) && (dst < (src + n))) {
      return xaire_memcpy_words_rev_loop(mem, dst, src, (n - int64_t{8}));
    } else {
      return xaire_memcpy_words_loop(mem, dst, src, int64_t{0}, n);
    }
  } else if ((dst > src) && (dst < (src + n))) {
    return xaire_memcpy_rev_loop(mem, dst, src, (n - int64_t{1}));
  } else {
    return xaire_memcpy_loop(mem, dst, src, int64_t{0}, n);
  }
}

/// Tail-recursive byte fill loop implementing AIR-L l.memset.
[[nodiscard]] XaaeMemMap xaire_memset_loop(XaaeMemMap mem, AlVal dst, AlVal bytev, AlVal i, AlVal n) {
  if (i >= n) {
    return mem;
  } else {
    return xaire_memset_loop(
      xaire_write_byte(mem, (dst + i), bytev),
      dst,
      bytev,
      (i + int64_t{1}),
      n
    );
  }
}

/// Wraps a successful parser result as (t . value).
[[nodiscard]] XaaeParseRes xaire_ok(AlVal v) {
  return al_cons(true, v);
}

/// Wraps a parser failure diagnostic as (nil . message).
[[nodiscard]] XaaeParseRes xaire_err(std::string msg) {
  return al_cons(nullptr, msg);
}

/// Tests whether a parser result pair represents an error.
[[nodiscard]] bool xaire_err_p(XaaeParseRes r) {
  return al_is_null(al_head(r));
}

/// Tail-recursively maps an effect-polymorphic fallible parser function over a list, short-circuiting on the first error.
// effects: !e
template <typename A = AlVal>
[[nodiscard]] XaaeParseRes xaire_parse_map_loop(std::type_identity_t<std::function<XaaeParseRes(A)>> parse_fn, std::vector<A> xs, XaaeAnyList acc) {
  if (al_list_empty(xs)) {
    return xaire_ok(al_reverse(acc));
  } else {
    const auto r = parse_fn(al_head(xs));
    if (xaire_err_p(r)) {
      return r;
    } else {
      return xaire_parse_map_loop(parse_fn, al_tail(xs), al_cons(al_tail(r), acc));
    }
  }
}

/// Parses S-expressions non-trappingly via `try-parse-lisp` (skipping an optional `#!` shebang),
/// returning `(t . forms)` on success or `(nil . msg)` on syntax error.
[[nodiscard]] XaaeParseRes xaire_safe_parse_lisp(std::string src) {
  const auto r = al_try_parse_lisp(src);
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return xaire_ok(al_at_c<1>(r));
  } else {
    return xaire_err(al_at_c<1>(r));
  }
}

/// Recognizes valid AIR scalar type names (val, i64/i32/i16/i8, f64/f32, ptr, b1).
[[nodiscard]] bool xaire_scalar_type_p(AlVal ty) {
  return (al_equal(ty, "val") ||
    al_equal(ty, "i64") ||
    al_equal(ty, "i32") ||
    al_equal(ty, "i16") ||
    al_equal(ty, "i8") ||
    al_equal(ty, "f64") ||
    al_equal(ty, "f32") ||
    al_equal(ty, "ptr") ||
    al_equal(ty, "b1"));
}

/// Recognizes valid SIMD vector lane element types (i64..i8, f64, f32).
[[nodiscard]] bool xaire_vec_elem_p(AlVal ty) {
  return (al_equal(ty, "i64") ||
    al_equal(ty, "i32") ||
    al_equal(ty, "i16") ||
    al_equal(ty, "i8") ||
    al_equal(ty, "f64") ||
    al_equal(ty, "f32"));
}

/// Parses an AIR scalar type name or SIMD vector type form `(v|vec ELEM LANES)`.
[[nodiscard]] XaaeParseRes xaire_parse_type(AlVal form) {
  if (al_is_sym(form)) {
    const auto s = al_str(form);
    if (xaire_scalar_type_p(s)) {
      return xaire_ok(s);
    } else {
      return xaire_err(al_cat("invalid type ", s));
    }
  } else if (al_is_str(form)) {
    if (xaire_scalar_type_p(form)) {
      return xaire_ok(form);
    } else {
      return xaire_err(al_cat("invalid type ", form));
    }
  } else if (al_is_pair(form) &&
    al_truthy(xaire_proper_list_p(form)) &&
    (xaire_list_len(form) == int64_t{3})) {
    const auto hd = xaire_ident_str(al_head(form));
    const auto el = xaire_ident_str(al_nth(int64_t{1}, form));
    const auto lanes = al_nth(int64_t{2}, form);
    if ((al_equal(hd, "v") || al_equal(hd, "vec")) &&
      al_is_str(el) &&
      xaire_vec_elem_p(el) &&
      al_is_int(lanes) &&
      (lanes >= int64_t{1}) &&
      (lanes <= int64_t{65536})) {
      return xaire_ok(al_list(al_sym("vec"), el, lanes));
    } else {
      return xaire_err("invalid vector type");
    }
  } else {
    return xaire_err("invalid type form");
  }
}

/// Recognizes valid bare symbolic AIR §4.2 fact names (fix, nonzero, immutable, unique, young, noescape).
[[nodiscard]] bool xaire_fact_valid_str_p(AlVal s) {
  return (al_equal(s, "fix") ||
    al_equal(s, "nonzero") ||
    al_equal(s, "immutable") ||
    al_equal(s, "unique") ||
    al_equal(s, "young") ||
    al_equal(s, "noescape"));
}

/// Parses a single AIR fact annotation: bare fact name or structured `(kind K)`, `(tag N)`, `(range LO HI)`, `(len-of V)`,
/// and the W13-C claims `(len-lin K (C P) ...)` and `(shape NAME)`; the internal `(cert ...)` wrapper is rejected.
[[nodiscard]] XaaeParseRes xaire_parse_fact(AlVal form) {
  if (al_is_sym(form)) {
    const auto s = al_str(form);
    if (xaire_fact_valid_str_p(s)) {
      return xaire_ok(s);
    } else {
      return xaire_err(al_cat("invalid fact ", s));
    }
  } else if (al_is_str(form)) {
    if (xaire_fact_valid_str_p(form)) {
      return xaire_ok(form);
    } else {
      return xaire_err(al_cat("invalid fact ", form));
    }
  } else if (al_is_pair(form) && al_truthy(xaire_proper_list_p(form))) {
    const auto hd = xaire_ident_str(al_head(form));
    const auto n = xaire_list_len(form);
    if (al_equal(hd, "kind") && (n == int64_t{2})) {
      const auto k = xaire_ident_str(al_nth(int64_t{1}, form));
      if (al_is_str(k) && (al_equal(k, "list") || (!al_is_null(xaire_kind_info(k))))) {
        return xaire_ok(al_list("kind", k));
      } else {
        return xaire_err("invalid kind in fact");
      }
    } else if (al_equal(hd, "tag") && (n == int64_t{2})) {
      const auto tg = al_nth(int64_t{1}, form);
      if (al_is_int(tg) && (tg >= int64_t{0}) && (tg <= int64_t{7})) {
        return xaire_ok(al_list("tag", tg));
      } else {
        return xaire_err("invalid tag in fact");
      }
    } else if (al_equal(hd, "range") && (n == int64_t{3})) {
      const auto lo = al_nth(int64_t{1}, form);
      const auto hi = al_nth(int64_t{2}, form);
      if (al_is_int(lo) && al_is_int(hi) && (lo <= hi)) {
        return xaire_ok(al_list("range", lo, hi));
      } else {
        return xaire_err("invalid range in fact");
      }
    } else if (al_equal(hd, "len-of") && (n == int64_t{2})) {
      const auto vn = xaire_val_ident_str(al_nth(int64_t{1}, form));
      if (al_is_str(vn)) {
        return xaire_ok(al_list("len-of", vn));
      } else {
        return xaire_err("invalid len-of in fact");
      }
    } else if (al_equal(hd, "len-is") && (n == int64_t{2})) {
      const auto k = al_nth(int64_t{1}, form);
      if (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{0}) && (k <= int64_t{1048576})) {
        return xaire_ok(al_list("len-is", k));
      } else {
        return xaire_err("invalid len-is in fact");
      }
    } else if (al_equal(hd, "len-class") && (n == int64_t{2})) {
      const auto c = xaire_ident_str(al_nth(int64_t{1}, form));
      if (al_is_str(c) && (al_len(c) > int64_t{0})) {
        return xaire_ok(al_list("len-class", c));
      } else {
        return xaire_err("invalid len-class in fact");
      }
    } else if (al_equal(hd, "len-lin") && (n >= int64_t{2})) {
      return xaire_parse_len_lin(form);
    } else if (al_equal(hd, "shape") && (n == int64_t{2})) {
      const auto nm = xaire_ident_str(al_nth(int64_t{1}, form));
      if (al_is_str(nm) && (al_len(nm) > int64_t{0})) {
        return xaire_ok(al_list("shape", nm));
      } else {
        return xaire_err("invalid shape in fact");
      }
    } else if (al_equal(hd, "cert")) {
      return xaire_err("air-parse: reserved (cert ...) fact");
    } else {
      return xaire_err("invalid fact form");
    }
  } else {
    return xaire_err("invalid fact form");
  }
}

/// Parses a W13-C `(len-lin K (C P) ...)` claim (Section 7.2 schema: integer `|K| < 2^40`, `K >= 0` without peers, at
/// most 4 peer terms with `1 <= C <= 2^16` naming SSA values) into `("len-lin" K (C "P") ...)`; the claim is inert
/// and only checked dynamically under `--check-facts`.
[[nodiscard]] XaaeParseRes xaire_parse_len_lin(AlVal form) {
  const auto k = al_nth(int64_t{1}, form);
  const auto ts = xaire_parse_len_lin_terms(al_tail(al_tail(form)), nullptr);
  if (al_is_int(k) &&
    (!al_is_f64(k)) &&
    (k < int64_t{1099511627776LL}) &&
    (k > int64_t{-1099511627776LL}) &&
    (!(al_eq(ts, al_sym("bad")))) &&
    (al_is_pair(ts) || (k >= int64_t{0})) &&
    (xaire_list_len(ts) <= int64_t{4})) {
    return xaire_ok(al_cons("len-lin", al_cons(k, ts)));
  } else {
    return xaire_err("invalid len-lin in fact");
  }
}

/// `(C "P")` peer terms of a parsed `len-lin` form, or 'bad.
[[nodiscard]] AlVal xaire_parse_len_lin_terms(AlVal xs, AlVal acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) &&
    al_truthy(xaire_proper_list_p(al_head(xs))) &&
    (xaire_list_len(al_head(xs)) == int64_t{2}) &&
    al_is_int(al_nth(int64_t{0}, al_head(xs))) &&
    (!(al_is_f64(al_nth(int64_t{0}, al_head(xs))))) &&
    (al_nth(int64_t{0}, al_head(xs)) >= int64_t{1}) &&
    (al_nth(int64_t{0}, al_head(xs)) <= int64_t{65536}) &&
    al_is_str(xaire_val_ident_str(al_nth(int64_t{1}, al_head(xs))))) {
    return xaire_parse_len_lin_terms(
      al_tail(xs),
      al_cons(al_list(
        al_nth(int64_t{0}, al_head(xs)),
        xaire_val_ident_str(al_nth(int64_t{1}, al_head(xs)))
      ), acc)
    );
  } else {
    return al_sym("bad");
  }
}

/// Tail-recursively parses a list of AIR fact annotations, short-circuiting on the first error.
[[nodiscard]] XaaeParseRes xaire_parse_facts_loop(XaaeAnyList xs, XaaeAnyList acc) {
  return xaire_parse_map_loop(xaire_parse_fact, xs, acc);
}

/// Parses a function or block parameter as bare `name` (default val) or `(name type [facts...])`.
[[nodiscard]] XaaeParseRes xaire_parse_param(AlVal form) {
  if (al_is_sym(form)) {
    const auto nm = xaire_val_ident_str(form);
    if (al_is_null(nm)) {
      return xaire_err("invalid param name");
    } else {
      return xaire_ok(al_list(nm, "val", nullptr));
    }
  } else if (al_is_pair(form) &&
    al_truthy(xaire_proper_list_p(form)) &&
    (xaire_list_len(form) >= int64_t{2})) {
    const auto nm = xaire_val_ident_str(al_head(form));
    if (al_is_null(nm)) {
      return xaire_err("invalid param name");
    } else {
      const auto tr = xaire_parse_type(al_nth(int64_t{1}, form));
      if (xaire_err_p(tr)) {
        return tr;
      } else {
        const auto rest = al_tail(al_tail(form));
        if (al_is_null(rest)) {
          return xaire_ok(al_list(nm, al_tail(tr), nullptr));
        } else if (al_is_null(al_tail(rest))) {
          const auto f1 = al_head(rest);
          if (al_is_null(f1)) {
            return xaire_ok(al_list(nm, al_tail(tr), nullptr));
          } else {
            const auto sfr = xaire_parse_fact(f1);
            if (!xaire_err_p(sfr)) {
              return xaire_ok(al_list(nm, al_tail(tr), al_list(al_tail(sfr))));
            } else if (al_is_pair(f1) && al_truthy(xaire_proper_list_p(f1))) {
              const auto lfr = xaire_parse_facts_loop(f1, nullptr);
              if (xaire_err_p(lfr)) {
                return lfr;
              } else {
                return xaire_ok(al_list(nm, al_tail(tr), al_tail(lfr)));
              }
            } else {
              return sfr;
            }
          }
        } else {
          const auto fr = xaire_parse_facts_loop(rest, nullptr);
          if (xaire_err_p(fr)) {
            return fr;
          } else {
            return xaire_ok(al_list(nm, al_tail(tr), al_tail(fr)));
          }
        }
      }
    }
  } else {
    return xaire_err("malformed parameter");
  }
}

/// Parses a parameter list into `(name type facts)` triples.
[[nodiscard]] XaaeParseRes xaire_parse_params_loop(XaaeAnyList xs, XaaeAnyList acc) {
  return xaire_parse_map_loop(xaire_parse_param, xs, acc);
}

/// Parses the return type list following `->` in a function signature.
[[nodiscard]] XaaeParseRes xaire_parse_rets_loop(XaaeAnyList xs, XaaeAnyList acc) {
  return xaire_parse_map_loop(xaire_parse_type, xs, acc);
}

/// Checks whether a string uses the `#x...` / `#X...` 64-bit IEEE-754 hex float literal prefix.
[[nodiscard]] bool xaire_hex_imm_p(std::string s) {
  const auto n = al_len(s);
  if ((n < int64_t{3}) || (n > int64_t{18})) {
    return false;
  } else {
    return ((al_at_c<0>(s) == int64_t{35}) &&
      ((al_at_c<1>(s) == int64_t{120}) || (al_at_c<1>(s) == int64_t{88})));
  }
}

/// Advances an index past contiguous ASCII decimal digits for float literal validation.
[[nodiscard]] int64_t xaire_scan_digits(std::string s, int64_t i, int64_t n) {
  if ((i >= n) || (al_at(s, i) < int64_t{48}) || (al_at(s, i) > int64_t{57})) {
    return i;
  } else {
    return xaire_scan_digits(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Validates decimal/scientific float literal syntax so invalid text traps cleanly before calling host `f64`.
[[nodiscard]] bool xaire_fl_lit_valid_p(std::string s) {
  const auto n = al_len(s);
  const auto c0 = al_if((n > int64_t{0}), [&]() { return al_at_c<0>(s); }, [&]() { return int64_t{0}; });
  const auto i1 = (((c0 == int64_t{45}) || (c0 == int64_t{43})) ? int64_t{1} : int64_t{0});
  const auto e1 = xaire_scan_digits(s, i1, n);
  if (e1 == i1) {
    return false;
  } else {
    const auto dot = ((e1 < n) && (al_at(s, e1) == int64_t{46}));
    const auto e2 = al_if(al_truthy(dot), [&]() { return xaire_scan_digits(s, al_fx_add(e1, int64_t{1}), n); }, [&]() { return e1; });
    if (al_truthy(dot) && (e2 == al_fx_add(e1, int64_t{1}))) {
      return false;
    } else {
      const auto e3 = [&]() -> AlVal {
        if ((e2 < n) && ((al_at(s, e2) == int64_t{101}) || (al_at(s, e2) == int64_t{69}))) {
          const auto j = [&]() -> AlVal {
            if ((al_fx_add(e2, int64_t{1}) < n) &&
              ((al_at(s, al_fx_add(e2, int64_t{1})) == int64_t{45}) ||
                (al_at(s, al_fx_add(e2, int64_t{1})) == int64_t{43}))) {
              return al_fx_add(e2, int64_t{2});
            } else {
              return al_fx_add(e2, int64_t{1});
            }
          }();
          const auto k = xaire_scan_digits(s, j, n);
          if (k == j) {
            return int64_t{-1};
          } else {
            return k;
          }
        } else {
          return e2;
        }
      }();
      return (e3 == n);
    }
  }
}

/// Parses a float token string supporting `#x` IEEE-754 bit patterns, +/-inf, nan, and validated decimal literals.
[[nodiscard]] AlVal xaire_parse_f64_str(std::string s) {
  const auto low = al_string_downcase(s);
  if (xaire_hex_imm_p(s)) {
    const auto u = xaire_parse_hex(al_sub(s, int64_t{2}, al_len(s)));
    if (al_is_null(u)) {
      return nullptr;
    } else {
      return xaire_bits_to_f64(u);
    }
  } else if (al_equal(low, "inf") || al_equal(low, "+inf")) {
    return xaire_f64_inf();
  } else if (al_equal(low, "-inf")) {
    return xaire_f64_ninf();
  } else if (al_equal(low, "nan")) {
    return xaire_f64_nan();
  } else if (xaire_fl_lit_valid_p(s)) {
    return al_f64(s);
  } else {
    return nullptr;
  }
}

/// Parses the argument of an `(f ...)` immediate float operand into an `imm-f` AST node.
[[nodiscard]] XaaeParseRes xaire_parse_f_operand(AlVal v) {
  if (al_is_f64(v)) {
    return xaire_ok(al_list(al_sym("imm-f"), v));
  } else if (al_is_int(v)) {
    return xaire_ok(al_list(al_sym("imm-f"), al_f64(v)));
  } else if (al_is_sym(v) || al_is_str(v)) {
    const auto s = al_if(al_is_sym(v), [&]() { return al_str(v); }, [&]() { return v; });
    const auto fv = xaire_parse_f64_str(s);
    if (al_is_f64(fv)) {
      return xaire_ok(al_list(al_sym("imm-f"), fv));
    } else {
      return xaire_err(al_cat("invalid float literal ", s));
    }
  } else {
    return xaire_err("invalid (f ...) operand");
  }
}

/// Parses a non-block AIR operand: variable, literal, or tagged form (quote, i, f, sym, str, data, type, kind, fact, vec).
[[nodiscard]] XaaeParseRes xaire_parse_simple_op(AlVal form) {
  if (al_is_null(form)) {
    return xaire_ok(al_list(al_sym("imm-nil")));
  } else if (al_equal(form, true)) {
    return xaire_ok(al_list(al_sym("imm-t")));
  } else if (al_is_sym(form)) {
    const auto s = al_str(form);
    if (al_len(s) > int64_t{0}) {
      return xaire_ok(al_list(al_sym("var"), s));
    } else {
      return xaire_err("empty var name");
    }
  } else if (al_is_int(form)) {
    return xaire_ok(al_list(al_sym("imm-i"), form));
  } else if (al_is_f64(form)) {
    return xaire_ok(al_list(al_sym("imm-f"), form));
  } else if (al_is_str(form)) {
    return xaire_ok(al_list(al_sym("imm-str"), form));
  } else if (al_is_pair(form) && al_truthy(xaire_proper_list_p(form))) {
    const auto hd = xaire_ident_str(al_head(form));
    const auto n = xaire_list_len(form);
    if (al_equal(hd, "quote") && (n == int64_t{2})) {
      return xaire_ok(al_list(al_sym("imm-quote"), al_nth(int64_t{1}, form)));
    } else if (al_equal(hd, "i") && (n == int64_t{2}) && al_is_int(al_nth(int64_t{1}, form))) {
      return xaire_ok(al_list(al_sym("imm-i"), al_nth(int64_t{1}, form)));
    } else if (al_equal(hd, "f") && (n == int64_t{2})) {
      return xaire_parse_f_operand(al_nth(int64_t{1}, form));
    } else if (al_equal(hd, "sym") && (n == int64_t{2})) {
      const auto v = al_nth(int64_t{1}, form);
      if (al_is_sym(v)) {
        return xaire_ok(al_list(al_sym("imm-sym"), al_str(v)));
      } else if (al_is_str(v)) {
        return xaire_ok(al_list(al_sym("imm-sym"), al_string_downcase(v)));
      } else {
        return xaire_err("invalid (sym ...)");
      }
    } else if (al_equal(hd, "str") && (n == int64_t{2}) && al_is_str(al_nth(int64_t{1}, form))) {
      return xaire_ok(al_list(al_sym("imm-str"), al_nth(int64_t{1}, form)));
    } else if (al_equal(hd, "data") && (n == int64_t{2})) {
      const auto lbl = xaire_ident_str(al_nth(int64_t{1}, form));
      if (al_is_null(lbl)) {
        return xaire_err("invalid (data ...)");
      } else {
        return xaire_ok(al_list(al_sym("imm-data"), lbl));
      }
    } else if (al_equal(hd, "type") && (n == int64_t{2})) {
      const auto tr = xaire_parse_type(al_nth(int64_t{1}, form));
      if (xaire_err_p(tr)) {
        return tr;
      } else {
        return xaire_ok(al_list(al_sym("imm-type"), al_tail(tr)));
      }
    } else if (al_equal(hd, "kind") && (n == int64_t{2})) {
      const auto k = xaire_ident_str(al_nth(int64_t{1}, form));
      if (al_truthy(xaire_guard_kind_p(k))) {
        return xaire_ok(al_list(al_sym("imm-kind"), k));
      } else {
        return xaire_err("unknown kind");
      }
    } else if (al_equal(hd, "fact") && (n == int64_t{2})) {
      const auto fr = xaire_parse_fact(al_nth(int64_t{1}, form));
      if (xaire_err_p(fr)) {
        return fr;
      } else {
        return xaire_ok(al_list(al_sym("imm-fact"), al_tail(fr)));
      }
    } else if (al_equal(hd, "v") || al_equal(hd, "vec")) {
      const auto tr = xaire_parse_type(form);
      if (xaire_err_p(tr)) {
        return tr;
      } else {
        return xaire_ok(al_list(al_sym("imm-type"), al_tail(tr)));
      }
    } else {
      return xaire_err("malformed operand form");
    }
  } else {
    return xaire_err("malformed operand");
  }
}

/// Parses the edge-argument operand list of a block target reference.
[[nodiscard]] XaaeParseRes xaire_parse_blk_ref_args(XaaeAnyList xs, XaaeAnyList acc) {
  return xaire_parse_map_loop(xaire_parse_simple_op, xs, acc);
}

/// Parses a block target reference `bname` or `(bname arg...)` into a `blk-ref` AST node.
[[nodiscard]] XaaeParseRes xaire_parse_blk_ref(AlVal form) {
  if (al_is_sym(form) || al_is_str(form)) {
    const auto bn = xaire_ident_str(form);
    if (al_is_null(bn)) {
      return xaire_err("empty block ref");
    } else {
      return xaire_ok(al_list(al_sym("blk-ref"), bn, nullptr));
    }
  } else if (al_is_pair(form) && al_truthy(xaire_proper_list_p(form))) {
    const auto bn = xaire_ident_str(al_head(form));
    if (al_is_null(bn)) {
      return xaire_err("empty block ref");
    } else {
      const auto ar = xaire_parse_blk_ref_args(al_tail(form), nullptr);
      if (xaire_err_p(ar)) {
        return ar;
      } else {
        return xaire_ok(al_list(al_sym("blk-ref"), bn, al_tail(ar)));
      }
    }
  } else {
    return xaire_err("malformed block ref");
  }
}

/// Parse `(blk name ...)` specially; avoid walking other operand lists twice.
[[nodiscard]] XaaeParseRes xaire_parse_operand(AlVal form) {
  if (al_is_pair(form) &&
    al_is_pair(al_tail(form)) &&
    al_equal(xaire_ident_str(al_head(form)), "blk") &&
    al_truthy(xaire_proper_list_p(al_tail(form)))) {
    return xaire_parse_blk_ref(al_tail(form));
  } else {
    return xaire_parse_simple_op(form);
  }
}

/// Tail-recursively parses a sequence of general AIR operands.
[[nodiscard]] XaaeParseRes xaire_parse_op_list(XaaeAnyList xs, XaaeAnyList acc) {
  return xaire_parse_map_loop(xaire_parse_operand, xs, acc);
}

/// Identifies memory, atomic, and SIMD load/store ops that accept an optional leading type operand.
[[nodiscard]] bool xaire_op_takes_type0_p(std::string op) {
  return (al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.vol") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc") ||
    al_equal(op, "l.cas") ||
    al_equal(op, "l.xchg") ||
    al_equal(op, "l.xadd") ||
    al_equal(op, "v.load") ||
    al_equal(op, "v.store"));
}

/// Identifies call, closure, CPU, syscall, symbol-address, and trap ops whose first operand is a bare symbol name.
[[nodiscard]] bool xaire_op_takes_sym0_p(std::string op) {
  return (al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.rt") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "call.ext.raw") ||
    al_equal(op, "tailcall") ||
    al_equal(op, "tailcall.u") ||
    al_equal(op, "tailcall.rt") ||
    al_equal(op, "h.clo.new") ||
    al_equal(op, "l.cpu.has") ||
    al_equal(op, "l.sys") ||
    al_equal(op, "l.sym.addr") ||
    al_equal(op, "trap"));
}

/// Tests whether a raw S-expression form is an explicit `(type ...)` wrapper or valid bare AIR type.
[[nodiscard]] bool xaire_type_form_p(AlVal x) {
  return ((al_is_pair(x) &&
      al_truthy(xaire_proper_list_p(x)) &&
      al_equal(xaire_ident_str(al_head(x)), "type")) ||
    (!xaire_err_p(xaire_parse_type(x))));
}

/// Parses a leading type operand (explicit `(type T)` or bare `T`) into an `imm-type` node.
[[nodiscard]] XaaeParseRes xaire_parse_type_arg0(AlVal a0) {
  if (al_is_pair(a0) &&
    al_truthy(xaire_proper_list_p(a0)) &&
    al_equal(xaire_ident_str(al_head(a0)), "type")) {
    return xaire_parse_simple_op(a0);
  } else {
    const auto tr = xaire_parse_type(a0);
    if (xaire_err_p(tr)) {
      return tr;
    } else {
      return xaire_ok(al_list(al_sym("imm-type"), al_tail(tr)));
    }
  }
}

/// Parses a leading bare symbol or string name as an `imm-sym` node, falling back to general operand parsing.
[[nodiscard]] XaaeParseRes xaire_parse_sym_arg0(AlVal a0) {
  if (al_is_sym(a0) && (!(al_equal(a0, true)))) {
    const auto s = al_str(a0);
    if (al_len(s) > int64_t{0}) {
      return xaire_ok(al_list(al_sym("imm-sym"), s));
    } else {
      return xaire_err("empty sym arg0");
    }
  } else if (al_is_str(a0)) {
    if (al_len(a0) > int64_t{0}) {
      return xaire_ok(al_list(al_sym("imm-sym"), a0));
    } else {
      return xaire_err("empty str arg0");
    }
  } else {
    return xaire_parse_operand(a0);
  }
}

/// Parses the kind operand of `h.is` / `h.check` (bare kind or `(kind K)`), including `fix`, `nil`, `number`, and `list`.
[[nodiscard]] XaaeParseRes xaire_parse_kind_arg0(AlVal a0) {
  if (al_is_pair(a0) &&
    al_truthy(xaire_proper_list_p(a0)) &&
    al_equal(xaire_ident_str(al_head(a0)), "kind")) {
    return xaire_parse_simple_op(a0);
  } else {
    const auto k = xaire_ident_str(a0);
    if (al_truthy(xaire_guard_kind_p(k))) {
      return xaire_ok(al_list(al_sym("imm-kind"), k));
    } else {
      return xaire_err("unknown kind");
    }
  }
}

/// Parses the fact operand of `h.refine` (bare fact or `(fact F)`) into an `imm-fact` node.
[[nodiscard]] XaaeParseRes xaire_parse_fact_arg(AlVal a1) {
  if (al_is_pair(a1) &&
    al_truthy(xaire_proper_list_p(a1)) &&
    al_equal(xaire_ident_str(al_head(a1)), "fact")) {
    return xaire_parse_simple_op(a1);
  } else {
    const auto fr = xaire_parse_fact(a1);
    if (xaire_err_p(fr)) {
      return fr;
    } else {
      return xaire_ok(al_list(al_sym("imm-fact"), al_tail(fr)));
    }
  }
}

/// Parses a `switch` / `h.case` dispatch key (nil, t, int, symbol, string, or tagged `(i|sym|str ...)`).
[[nodiscard]] XaaeParseRes xaire_parse_sw_key(AlVal k) {
  if (al_is_null(k)) {
    return xaire_ok(al_list(al_sym("k-nil")));
  } else if (al_eq(k, true)) {
    return xaire_ok(al_list(al_sym("k-t")));
  } else if (al_is_int(k)) {
    return xaire_ok(al_list(al_sym("k-int"), k));
  } else if (al_is_sym(k)) {
    return xaire_ok(al_list(al_sym("k-sym"), al_str(k)));
  } else if (al_is_str(k)) {
    return xaire_ok(al_list(al_sym("k-str"), k));
  } else if (al_is_pair(k) && al_truthy(xaire_proper_list_p(k)) && (xaire_list_len(k) == int64_t{2})) {
    const auto hd = xaire_ident_str(al_head(k));
    if (al_equal(hd, "i") && al_is_int(al_nth(int64_t{1}, k))) {
      return xaire_ok(al_list(al_sym("k-int"), al_nth(int64_t{1}, k)));
    } else if (al_equal(hd, "sym")) {
      const auto s = xaire_ident_str(al_nth(int64_t{1}, k));
      if (al_is_str(s)) {
        return xaire_ok(al_list(al_sym("k-sym"), s));
      } else {
        return xaire_err("invalid switch key");
      }
    } else if (al_equal(hd, "str") && al_is_str(al_nth(int64_t{1}, k))) {
      return xaire_ok(al_list(al_sym("k-str"), al_nth(int64_t{1}, k)));
    } else {
      return xaire_err("invalid switch key");
    }
  } else {
    return xaire_err("invalid switch key");
  }
}

/// Distinguishes a single tagged switch key `(i|sym|str V)` from a grouped list of multiple keys sharing one arm.
[[nodiscard]] bool xaire_sw_key_tag_list_p(AlVal k) {
  return (al_is_pair(k) &&
    al_truthy(xaire_proper_list_p(k)) &&
    (xaire_list_len(k) == int64_t{2}) &&
    al_truthy([&]() -> AlVal {
      const auto hd = xaire_ident_str(al_head(k));
      return (al_equal(hd, "i") || al_equal(hd, "sym") || al_equal(hd, "str"));
    }()));
}

/// Expands a multi-key arm `((k1 k2 ...) target)` into individual `sw-arm` nodes targeting the same block.
[[nodiscard]] XaaeParseRes xaire_parse_sw_key_group(XaaeAnyList ks, AlVal bref, XaaeAnyList acc) {
  if (al_is_null(ks)) {
    return xaire_ok(al_reverse(acc));
  } else {
    const auto kr = xaire_parse_sw_key(al_head(ks));
    if (xaire_err_p(kr)) {
      return kr;
    } else {
      return xaire_parse_sw_key_group(
        al_tail(ks),
        bref,
        al_cons(al_list(al_sym("sw-arm"), al_tail(kr), bref), acc)
      );
    }
  }
}

/// Parses a single `(key-or-keys target)` arm of a `switch` or `h.case` dispatch.
[[nodiscard]] XaaeParseRes xaire_parse_sw_arm(AlVal arm) {
  if (!(al_is_pair(arm) &&
    al_truthy(xaire_proper_list_p(arm)) &&
    (xaire_list_len(arm) == int64_t{2}))) {
    return xaire_err("malformed switch arm");
  } else {
    const auto kform = al_head(arm);
    const auto br = xaire_parse_blk_ref(al_nth(int64_t{1}, arm));
    if (xaire_err_p(br)) {
      return br;
    } else if (al_is_pair(kform) &&
      al_truthy(xaire_proper_list_p(kform)) &&
      (!xaire_sw_key_tag_list_p(kform))) {
      return xaire_parse_sw_key_group(kform, al_tail(br), nullptr);
    } else {
      const auto kr = xaire_parse_sw_key(kform);
      if (xaire_err_p(kr)) {
        return kr;
      } else {
        return xaire_ok(al_list(al_list(al_sym("sw-arm"), al_tail(kr), al_tail(br))));
      }
    }
  }
}

/// Parses switch arms in order and accumulates their flattened keys in reverse for a single final reversal.
[[nodiscard]] XaaeParseRes xaire_parse_sw_arms(XaaeAnyList xs, XaaeAnyList rev_arms) {
  if (al_is_null(xs)) {
    return xaire_ok(al_reverse(rev_arms));
  } else {
    const auto ar = xaire_parse_sw_arm(al_head(xs));
    if (xaire_err_p(ar)) {
      return ar;
    } else {
      return xaire_parse_sw_arms(al_tail(xs), xaire_rev_append(al_tail(ar), rev_arms));
    }
  }
}

/// Checks whether every element of a list has the 2-element shape of a switch arm.
[[nodiscard]] bool xaire_all_sw_arms_p(XaaeAnyList xs) {
  return al_truthy(xaire_list_every(
    [=](AlVal x) -> bool {
      return (al_is_pair(x) && al_truthy(xaire_proper_list_p(x)) && (xaire_list_len(x) == int64_t{2}));
    },
    xs
  ));
}

/// Detects grouped `((k1 b1) (k2 b2) ...)` switch-arm syntax without misclassifying a tagged `(i|sym|str ...)` operand.
[[nodiscard]] bool xaire_grouped_sw_arms_p(AlVal r1) {
  if (al_is_null(r1)) {
    return true;
  } else if (al_is_pair(r1) && al_truthy(xaire_proper_list_p(r1)) && xaire_all_sw_arms_p(r1)) {
    const auto a0 = al_head(r1);
    const auto hd = xaire_ident_str(al_head(a0));
    return (((!(al_equal(hd, "i"))) && (!(al_equal(hd, "sym"))) && (!(al_equal(hd, "str")))) ||
      al_is_pair(al_nth(int64_t{1}, a0)));
  } else {
    return false;
  }
}

/// Recognizes a `(default target)` clause in `switch` and `h.case`.
[[nodiscard]] bool xaire_default_clause_p(AlVal x) {
  return (al_is_pair(x) &&
    al_truthy(xaire_proper_list_p(x)) &&
    (xaire_list_len(x) == int64_t{2}) &&
    al_equal(xaire_ident_str(al_head(x)), "default"));
}

/// Recognizes head tags of structured operands (i, f, sym, str, data, type, kind, fact, blk) to disambiguate flat `h.case` arms.
[[nodiscard]] bool xaire_op_tag_hd_p(AlVal hd) {
  return (al_equal(hd, "i") ||
    al_equal(hd, "f") ||
    al_equal(hd, "sym") ||
    al_equal(hd, "str") ||
    al_equal(hd, "data") ||
    al_equal(hd, "type") ||
    al_equal(hd, "kind") ||
    al_equal(hd, "fact") ||
    al_equal(hd, "blk"));
}

/// Parses ungrouped `h.case` tail entries supporting `(default ...)`, `(key target)` arms, and bare trailing default targets.
[[nodiscard]] XaaeParseRes xaire_parse_hcase_flat(XaaeAnyList xs, XaaeAnyList acc) {
  if (al_is_null(xs)) {
    return xaire_ok(acc);
  } else {
    const auto x = al_head(xs);
    const auto rem = al_tail(xs);
    if (al_is_pair(x) && al_truthy(xaire_proper_list_p(x)) && (xaire_list_len(x) == int64_t{2})) {
      const auto hd = xaire_ident_str(al_head(x));
      const auto x1 = al_nth(int64_t{1}, x);
      if (al_equal(hd, "default")) {
        const auto dr = xaire_parse_blk_ref(x1);
        if (xaire_err_p(dr)) {
          return dr;
        } else {
          return xaire_parse_hcase_flat(rem, xaire_append(acc, al_list(al_tail(dr))));
        }
      } else if (xaire_op_tag_hd_p(hd) && (!al_is_pair(x1))) {
        const auto or1 = xaire_parse_operand(x);
        if (xaire_err_p(or1)) {
          return or1;
        } else {
          return xaire_parse_hcase_flat(rem, xaire_append(acc, al_list(al_tail(or1))));
        }
      } else {
        const auto ar = xaire_parse_sw_arm(x);
        if (xaire_err_p(ar)) {
          return ar;
        } else {
          return xaire_parse_hcase_flat(rem, xaire_append(acc, al_tail(ar)));
        }
      }
    } else if (al_is_null(rem) && (al_is_sym(x) || al_is_str(x))) {
      const auto dr = xaire_parse_blk_ref(x);
      if (xaire_err_p(dr)) {
        return dr;
      } else {
        return xaire_parse_hcase_flat(rem, xaire_append(acc, al_list(al_tail(dr))));
      }
    } else {
      const auto or1 = xaire_parse_operand(x);
      if (xaire_err_p(or1)) {
        return or1;
      } else {
        return xaire_parse_hcase_flat(rem, xaire_append(acc, al_list(al_tail(or1))));
      }
    }
  }
}

/// Parses the arm list and optional `(default ...)` clause of an `h.case` instruction or terminator.
[[nodiscard]] XaaeParseRes xaire_parse_hcase_tail(XaaeAnyList rest) {
  if (al_is_null(rest)) {
    return xaire_ok(nullptr);
  } else {
    const auto r1 = al_head(rest);
    const auto tail = al_tail(rest);
    if (xaire_grouped_sw_arms_p(r1) && (al_is_null(tail) || xaire_default_clause_p(al_head(tail)))) {
      const auto ar = xaire_parse_sw_arms(r1, nullptr);
      if (xaire_err_p(ar)) {
        return ar;
      } else if (al_is_null(tail)) {
        return xaire_ok(al_tail(ar));
      } else {
        const auto dr = xaire_parse_blk_ref(al_nth(int64_t{1}, al_head(tail)));
        const auto rr = xaire_parse_op_list(al_tail(tail), nullptr);
        if (xaire_err_p(dr)) {
          return dr;
        } else if (xaire_err_p(rr)) {
          return rr;
        } else {
          return xaire_ok(xaire_append(al_tail(ar), al_cons(al_tail(dr), al_tail(rr))));
        }
      }
    } else {
      return xaire_parse_hcase_flat(rest, nullptr);
    }
  }
}

/// Parses a leading type operand followed by ordinary operands for typed AIR-L instructions.
[[nodiscard]] XaaeParseRes xaire_parse_typed0_rest(AlVal a0, XaaeAnyList rest) {
  const auto r0 = xaire_parse_type_arg0(a0);
  if (xaire_err_p(r0)) {
    return r0;
  } else {
    const auto rr = xaire_parse_op_list(rest, nullptr);
    if (xaire_err_p(rr)) {
      return rr;
    } else {
      return xaire_ok(al_cons(al_tail(r0), al_tail(rr)));
    }
  }
}

/// Parses a leading symbol operand followed by ordinary operands for named-target instructions.
[[nodiscard]] XaaeParseRes xaire_parse_sym0_rest(AlVal a0, XaaeAnyList rest) {
  const auto r0 = xaire_parse_sym_arg0(a0);
  if (xaire_err_p(r0)) {
    return r0;
  } else {
    const auto rr = xaire_parse_op_list(rest, nullptr);
    if (xaire_err_p(rr)) {
      return rr;
    } else {
      return xaire_ok(al_cons(al_tail(r0), al_tail(rr)));
    }
  }
}

/// Dispatches op-specific argument parsing rules (types, symbols, kinds, facts, TC slots, predicates, and `h.case`).
[[nodiscard]] XaaeParseRes xaire_parse_op_args(std::string op, XaaeAnyList raw_args) {
  if (al_is_null(raw_args)) {
    return xaire_ok(nullptr);
  } else {
    const auto a0 = al_head(raw_args);
    const auto rest = al_tail(raw_args);
    const auto n = xaire_list_len(raw_args);
    if (xaire_op_takes_type0_p(op)) {
      if (xaire_type_form_p(a0)) {
        return xaire_parse_typed0_rest(a0, rest);
      } else {
        return xaire_parse_op_list(raw_args, nullptr);
      }
    } else if (al_equal(op, "l.tc.load") || al_equal(op, "l.tc.store")) {
      if (((al_equal(op, "l.tc.load") && (n >= int64_t{2})) ||
          (al_equal(op, "l.tc.store") && (n >= int64_t{3}))) &&
        xaire_type_form_p(a0)) {
        const auto r0 = xaire_parse_type_arg0(a0);
        const auto r1 = xaire_parse_sym_arg0(al_head(rest));
        const auto rr = xaire_parse_op_list(al_tail(rest), nullptr);
        if (xaire_err_p(r0)) {
          return r0;
        } else if (xaire_err_p(r1)) {
          return r1;
        } else if (xaire_err_p(rr)) {
          return rr;
        } else {
          return xaire_ok(al_cons(al_tail(r0), al_cons(al_tail(r1), al_tail(rr))));
        }
      } else {
        return xaire_parse_sym0_rest(a0, rest);
      }
    } else if (al_equal(op, "l.store.wb") && (n == int64_t{4}) && xaire_type_form_p(a0)) {
      return xaire_parse_typed0_rest(a0, rest);
    } else if ((al_equal(op, "l.zext") ||
        al_equal(op, "l.sext") ||
        al_equal(op, "l.trunc") ||
        al_equal(op, "l.bitcast") ||
        al_equal(op, "v.broadcast") ||
        al_equal(op, "v.movemask") ||
        al_equal(op, "v.widen")) &&
      (n == int64_t{2}) &&
      xaire_type_form_p(a0)) {
      return xaire_parse_typed0_rest(a0, rest);
    } else if (al_equal(op, "v.extract") && (n == int64_t{3}) && xaire_type_form_p(a0)) {
      return xaire_parse_typed0_rest(a0, rest);
    } else if (xaire_op_takes_sym0_p(op)) {
      return xaire_parse_sym0_rest(a0, rest);
    } else if (al_equal(op, "h.is") || al_equal(op, "h.check")) {
      const auto r0 = xaire_parse_kind_arg0(a0);
      const auto rr = xaire_parse_op_list(rest, nullptr);
      if (xaire_err_p(r0)) {
        return r0;
      } else if (xaire_err_p(rr)) {
        return rr;
      } else {
        return xaire_ok(al_cons(al_tail(r0), al_tail(rr)));
      }
    } else if (al_equal(op, "h.refine") && (n == int64_t{2})) {
      const auto r0 = xaire_parse_operand(a0);
      const auto r1 = xaire_parse_fact_arg(al_nth(int64_t{1}, raw_args));
      if (xaire_err_p(r0)) {
        return r0;
      } else if (xaire_err_p(r1)) {
        return r1;
      } else {
        return xaire_ok(al_list(al_tail(r0), al_tail(r1)));
      }
    } else if (al_equal(op, "h.catch.enter") && (n == int64_t{1})) {
      const auto br1 = [&]() -> AlVal {
        if (al_is_pair(a0) &&
          al_truthy(xaire_proper_list_p(a0)) &&
          al_equal(xaire_ident_str(al_head(a0)), "blk")) {
          return xaire_parse_blk_ref(al_tail(a0));
        } else {
          return xaire_parse_blk_ref(a0);
        }
      }();
      if (xaire_err_p(br1)) {
        return br1;
      } else {
        return xaire_ok(al_list(al_tail(br1)));
      }
    } else if (al_equal(op, "l.fcmp") &&
      (n == int64_t{3}) &&
      (al_is_sym(a0) ||
        al_is_str(a0) ||
        (al_is_pair(a0) &&
          al_truthy(xaire_proper_list_p(a0)) &&
          al_equal(xaire_ident_str(al_head(a0)), "sym")))) {
      return xaire_parse_sym0_rest(a0, rest);
    } else if (al_equal(op, "v.reduce") &&
      ((n == int64_t{2}) || (n == int64_t{3})) &&
      (al_is_sym(a0) ||
        al_is_str(a0) ||
        (al_is_pair(a0) &&
          al_truthy(xaire_proper_list_p(a0)) &&
          al_equal(xaire_ident_str(al_head(a0)), "sym")))) {
      return xaire_parse_sym0_rest(a0, rest);
    } else if (al_equal(op, "l.fence") && (n == int64_t{1}) && al_is_sym(a0)) {
      return xaire_ok(al_list(al_list(al_sym("imm-sym"), al_str(a0))));
    } else if (al_equal(op, "h.struct.new") || (al_equal(op, "h.struct.get") && (n == int64_t{3}))) {
      const auto k0 = xaire_ident_str(a0);
      if (al_is_str(k0) && (!al_is_null(xaire_kind_info(k0)))) {
        const auto rr = xaire_parse_op_list(rest, nullptr);
        if (xaire_err_p(rr)) {
          return rr;
        } else {
          return xaire_ok(al_cons(al_list(al_sym("imm-kind"), k0), al_tail(rr)));
        }
      } else {
        return xaire_parse_op_list(raw_args, nullptr);
      }
    } else if (al_equal(op, "h.case")) {
      const auto r0 = xaire_parse_operand(a0);
      const auto rr = xaire_parse_hcase_tail(rest);
      if (xaire_err_p(r0)) {
        return r0;
      } else if (xaire_err_p(rr)) {
        return rr;
      } else {
        return xaire_ok(al_cons(al_tail(r0), al_tail(rr)));
      }
    } else {
      return xaire_parse_op_list(raw_args, nullptr);
    }
  }
}

/// Identifies trailing instruction metadata clauses: `facts`, `src`, `ord`, `reuse`, `cap`, `eff`, `attr`.
[[nodiscard]] bool xaire_clause_head_p(AlVal x) {
  if (al_is_pair(x) && al_truthy(xaire_proper_list_p(x))) {
    const auto hd = xaire_ident_str(al_head(x));
    return (al_equal(hd, "facts") ||
      al_equal(hd, "src") ||
      al_equal(hd, "ord") ||
      al_equal(hd, "reuse") ||
      al_equal(hd, "cap") ||
      al_equal(hd, "eff") ||
      al_equal(hd, "attr"));
  } else {
    return false;
  }
}

/// Peels recognized trailing metadata clauses off a reversed argument list, preserving operand order.
[[nodiscard]] std::pair<XaaeAnyList, XaaeAnyList> xaire_split_tail_clauses(XaaeAnyList rev_xs, XaaeAnyList clauses) {
  if (al_is_pair(rev_xs) && xaire_clause_head_p(al_head(rev_xs))) {
    return xaire_split_tail_clauses(al_tail(rev_xs), al_cons(al_head(rev_xs), clauses));
  } else {
    return std::pair<XaaeAnyList, XaaeAnyList>{al_reverse(rev_xs), clauses};
  }
}

/// Parses trailing metadata clauses into `(facts src attrs)` for instructions and terminators.
[[nodiscard]] XaaeParseRes xaire_parse_clauses(XaaeAnyList xs, XaaeAnyList facts, AlVal src, XaaeAnyList attrs) {
  if (al_is_null(xs)) {
    return xaire_ok(al_list(facts, src, al_reverse(attrs)));
  } else {
    const auto cl = al_head(xs);
    if (!(al_is_pair(cl) && al_truthy(xaire_proper_list_p(cl)))) {
      return xaire_err("malformed trailing clause");
    } else {
      const auto hd = xaire_ident_str(al_head(cl));
      if (al_equal(hd, "facts")) {
        const auto fr = xaire_parse_facts_loop(al_tail(cl), nullptr);
        if (xaire_err_p(fr)) {
          return fr;
        } else {
          return xaire_parse_clauses(al_tail(xs), xaire_append(facts, al_tail(fr)), src, attrs);
        }
      } else if (al_equal(hd, "src")) {
        return xaire_parse_clauses(al_tail(xs), facts, al_nth(int64_t{1}, cl), attrs);
      } else if (al_equal(hd, "ord")) {
        return xaire_parse_clauses(
          al_tail(xs),
          facts,
          src,
          al_cons(al_list("ord", xaire_ident_str(al_nth(int64_t{1}, cl))), attrs)
        );
      } else if (al_equal(hd, "reuse")) {
        const auto rv = al_if((xaire_list_len(cl) == int64_t{2}), [&]() { return al_nth(int64_t{1}, cl); }, [&]() { return true; });
        return xaire_parse_clauses(
          al_tail(xs),
          facts,
          src,
          al_cons(al_list("reuse", (!al_is_null(rv))), attrs)
        );
      } else if (al_equal(hd, "attr")) {
        return xaire_parse_clauses(
          al_tail(xs),
          facts,
          src,
          al_cons(al_list(xaire_ident_str(al_nth(int64_t{1}, cl)), al_nth(int64_t{2}, cl)), attrs)
        );
      } else {
        return xaire_parse_clauses(al_tail(xs), facts, src, attrs);
      }
    }
  }
}

/// Parses one SSA destination binding as `name` (default val) or `(name type)`.
[[nodiscard]] XaaeParseRes xaire_parse_dst_spec(AlVal spec) {
  if (al_is_sym(spec) || al_is_str(spec)) {
    const auto nm = xaire_val_ident_str(spec);
    if (al_is_null(nm)) {
      return xaire_err("invalid dst name");
    } else {
      return xaire_ok(al_list(nm, "val"));
    }
  } else if (al_is_pair(spec) &&
    al_truthy(xaire_proper_list_p(spec)) &&
    (xaire_list_len(spec) == int64_t{2})) {
    const auto nm = xaire_val_ident_str(al_head(spec));
    const auto tr = xaire_parse_type(al_nth(int64_t{1}, spec));
    if (al_is_null(nm)) {
      return xaire_err("invalid dst name");
    } else if (xaire_err_p(tr)) {
      return tr;
    } else {
      return xaire_ok(al_list(nm, al_tail(tr)));
    }
  } else {
    return xaire_err("malformed dst spec");
  }
}

/// Parses a list of SSA destination specifications for multi-result instructions.
[[nodiscard]] XaaeParseRes xaire_parse_dsts_loop(XaaeAnyList xs, XaaeAnyList acc) {
  return xaire_parse_map_loop(xaire_parse_dst_spec, xs, acc);
}

/// Disambiguates a single typed destination `(x i64)` from a 2-destination list `(x y)` where `y` is not a type.
[[nodiscard]] bool xaire_single_typed_dst_p(AlVal dst_form) {
  return (al_is_pair(dst_form) &&
    al_truthy(xaire_proper_list_p(dst_form)) &&
    (xaire_list_len(dst_form) == int64_t{2}) &&
    (!al_is_null(xaire_val_ident_str(al_head(dst_form)))) &&
    (!(xaire_err_p(xaire_parse_type(al_nth(int64_t{1}, dst_form))))));
}

/// Parses the LHS destination specification of `(= dsts (op ...))` (empty, single bare/typed, or multi-result list).
[[nodiscard]] XaaeParseRes xaire_parse_dsts(AlVal dst_form) {
  if (al_is_null(dst_form)) {
    return xaire_ok(nullptr);
  } else if (al_is_sym(dst_form)) {
    const auto nm = xaire_val_ident_str(dst_form);
    if (al_is_null(nm)) {
      return xaire_err("invalid dst");
    } else {
      return xaire_ok(al_list(al_list(nm, "val")));
    }
  } else if (xaire_single_typed_dst_p(dst_form)) {
    const auto tr = xaire_parse_type(al_nth(int64_t{1}, dst_form));
    return xaire_ok(al_list(al_list(xaire_val_ident_str(al_head(dst_form)), al_tail(tr))));
  } else if (al_is_pair(dst_form) && al_truthy(xaire_proper_list_p(dst_form))) {
    return xaire_parse_dsts_loop(dst_form, nullptr);
  } else {
    return xaire_err("malformed dst list");
  }
}

/// Cache the opcode for case dispatch while retaining the spelling for traps and sub-operations.
// local
[[nodiscard]] AlVal xaire_inst_tag(auto head, std::optional<std::string> op) {
  if (al_is_sym(head)) {
    return head;
  } else if (al_is_null(op)) {
    return nullptr;
  } else {
    const auto tag = al_sym(op);
    if (al_equal(al_str(tag), op)) {
      return tag;
    } else {
      return nullptr;
    }
  }
}

/// Parses a non-terminator AIR instruction (`(= dsts (op ...))` or void `(op ...)`) with trailing clauses.
[[nodiscard]] XaaeParseRes xaire_parse_inst(AlVal form) {
  if (!(al_is_pair(form) && al_truthy(xaire_proper_list_p(form)))) {
    return xaire_err("malformed instruction");
  } else {
    const auto hd = xaire_ident_str(al_head(form));
    if (al_equal(hd, "=")) {
      if (xaire_list_len(form) < int64_t{3}) {
        return xaire_err("(= dst (op ...)) requires dst and op");
      } else {
        const auto dr = xaire_parse_dsts(al_nth(int64_t{1}, form));
        const auto opform = al_nth(int64_t{2}, form);
        const auto clauses = al_tail(al_tail(al_tail(form)));
        if (xaire_err_p(dr)) {
          return dr;
        } else if (!(al_is_pair(opform) && al_truthy(xaire_proper_list_p(opform)))) {
          return xaire_err("expected (op ...) in =");
        } else {
          const auto op = xaire_ident_str(al_head(opform));
          const auto ar = al_if(al_is_null(op), [&]() { return xaire_err("empty op"); }, [&]() { return xaire_parse_op_args(op, al_tail(opform)); });
          const auto cr = xaire_parse_clauses(clauses, nullptr, nullptr, nullptr);
          if (xaire_err_p(ar)) {
            return ar;
          } else if (xaire_err_p(cr)) {
            return cr;
          } else {
            const auto ci = al_tail(cr);
            return xaire_ok(
              al_list(
                xaire_inst_tag(al_head(opform), op),
                al_tail(dr),
                op,
                al_tail(ar),
                al_nth(int64_t{0}, ci),
                al_nth(int64_t{1}, ci),
                al_nth(int64_t{2}, ci)
              )
            );
          }
        }
      }
    } else {
      const auto split = xaire_split_tail_clauses(al_reverse(al_tail(form)), nullptr);
      const auto raw_args = al_head(split);
      const auto clauses = al_tail(split);
      const auto ar = al_if(al_is_null(hd), [&]() { return xaire_err("empty op"); }, [&]() { return xaire_parse_op_args(hd, raw_args); });
      const auto cr = xaire_parse_clauses(clauses, nullptr, nullptr, nullptr);
      if (xaire_err_p(ar)) {
        return ar;
      } else if (xaire_err_p(cr)) {
        return cr;
      } else {
        const auto ci = al_tail(cr);
        return xaire_ok(
          al_list(
            xaire_inst_tag(al_head(form), hd),
            nullptr,
            hd,
            al_tail(ar),
            al_nth(int64_t{0}, ci),
            al_nth(int64_t{1}, ci),
            al_nth(int64_t{2}, ci)
          )
        );
      }
    }
  }
}

/// Splits flat ungrouped `switch` arms from the mandatory `(default target)` clause.
[[nodiscard]] XaaeParseRes xaire_split_switch_flat(XaaeAnyList xs, XaaeAnyList acc) {
  if (al_is_null(xs)) {
    return xaire_err("switch missing (default ...)");
  } else if (xaire_default_clause_p(al_head(xs))) {
    return xaire_ok(al_list(al_reverse(acc), al_head(xs), al_tail(xs)));
  } else {
    return xaire_split_switch_flat(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Parses a block terminator (`br`, `jump`, `switch`, `ret`, `tailcall*`, `h.catch-ret`, `trap`, `h.case`, `unreachable`).
[[nodiscard]] XaaeParseRes xaire_parse_term(AlVal form) {
  if (!(al_is_pair(form) && al_truthy(xaire_proper_list_p(form)))) {
    return xaire_err("malformed terminator");
  } else {
    const auto op = xaire_ident_str(al_head(form));
    if (al_is_null(op)) {
      return xaire_err("empty terminator op");
    } else if (al_equal(op, "br")) {
      const auto raw = al_tail(form);
      if (xaire_list_len(raw) < int64_t{3}) {
        return xaire_err("br requires cond and 2 targets");
      } else {
        const auto cnd = xaire_parse_operand(al_nth(int64_t{0}, raw));
        const auto b1 = xaire_parse_blk_ref(al_nth(int64_t{1}, raw));
        const auto b2 = xaire_parse_blk_ref(al_nth(int64_t{2}, raw));
        const auto cr = xaire_parse_clauses(al_tail(al_tail(al_tail(raw))), nullptr, nullptr, nullptr);
        if (xaire_err_p(cnd)) {
          return cnd;
        } else if (xaire_err_p(b1)) {
          return b1;
        } else if (xaire_err_p(b2)) {
          return b2;
        } else if (xaire_err_p(cr)) {
          return cr;
        } else {
          return xaire_ok(
            al_list(
              xaire_inst_tag(al_head(form), op),
              op,
              al_list(al_tail(cnd), al_tail(b1), al_tail(b2))
            )
          );
        }
      }
    } else if (al_equal(op, "jump")) {
      const auto raw = al_tail(form);
      if (al_is_null(raw)) {
        return xaire_err("jump requires target");
      } else {
        const auto split = xaire_split_tail_clauses(al_reverse(al_tail(raw)), nullptr);
        const auto ra = al_cons(al_head(raw), al_head(split));
        const auto cr = xaire_parse_clauses(al_tail(split), nullptr, nullptr, nullptr);
        const auto br1 = [&]() -> AlVal {
          if ((xaire_list_len(ra) == int64_t{1}) && al_is_pair(al_head(ra))) {
            return xaire_parse_blk_ref(al_head(ra));
          } else {
            const auto bn = xaire_ident_str(al_head(ra));
            const auto ar = xaire_parse_blk_ref_args(al_tail(ra), nullptr);
            if (al_is_null(bn)) {
              return xaire_err("invalid jump target");
            } else if (xaire_err_p(ar)) {
              return ar;
            } else {
              return xaire_ok(al_list(al_sym("blk-ref"), bn, al_tail(ar)));
            }
          }
        }();
        if (xaire_err_p(br1)) {
          return br1;
        } else if (xaire_err_p(cr)) {
          return cr;
        } else {
          return xaire_ok(
            al_list(
              xaire_inst_tag(al_head(form), op),
              op,
              al_list(al_tail(br1)),
              al_nth(int64_t{2}, al_tail(cr))
            )
          );
        }
      }
    } else if (al_equal(op, "switch")) {
      const auto raw = al_tail(form);
      if (xaire_list_len(raw) < int64_t{2}) {
        return xaire_err("switch requires value, arms, default");
      } else {
        const auto vr = xaire_parse_operand(al_head(raw));
        const auto rest = al_tail(raw);
        if (xaire_err_p(vr)) {
          return vr;
        } else {
          const auto r1 = al_head(rest);
          if (xaire_grouped_sw_arms_p(r1) &&
            (xaire_list_len(rest) >= int64_t{2}) &&
            xaire_default_clause_p(al_nth(int64_t{1}, rest))) {
            const auto ar = xaire_parse_sw_arms(r1, nullptr);
            const auto dr = xaire_parse_blk_ref(al_nth(int64_t{1}, al_nth(int64_t{1}, rest)));
            if (xaire_err_p(ar)) {
              return ar;
            } else if (xaire_err_p(dr)) {
              return dr;
            } else {
              return xaire_ok(
                al_list(
                  xaire_inst_tag(al_head(form), op),
                  op,
                  al_cons(al_tail(vr), xaire_append(al_tail(ar), al_list(al_tail(dr))))
                )
              );
            }
          } else {
            const auto sr = xaire_split_switch_flat(rest, nullptr);
            if (xaire_err_p(sr)) {
              return sr;
            } else {
              const auto si = al_tail(sr);
              const auto ar = xaire_parse_sw_arms(al_nth(int64_t{0}, si), nullptr);
              const auto dr = xaire_parse_blk_ref(al_nth(int64_t{1}, al_nth(int64_t{1}, si)));
              if (xaire_err_p(ar)) {
                return ar;
              } else if (xaire_err_p(dr)) {
                return dr;
              } else {
                return xaire_ok(
                  al_list(
                    xaire_inst_tag(al_head(form), op),
                    op,
                    al_cons(al_tail(vr), xaire_append(al_tail(ar), al_list(al_tail(dr))))
                  )
                );
              }
            }
          }
        }
      }
    } else {
      const auto split = xaire_split_tail_clauses(al_reverse(al_tail(form)), nullptr);
      const auto ar = xaire_parse_op_args(op, al_head(split));
      const auto cr = xaire_parse_clauses(al_tail(split), nullptr, nullptr, nullptr);
      if (xaire_err_p(ar)) {
        return ar;
      } else if (xaire_err_p(cr)) {
        return cr;
      } else {
        return xaire_ok(
          al_list(
            xaire_inst_tag(al_head(form), op),
            op,
            al_tail(ar),
            al_nth(int64_t{2}, al_tail(cr))
          )
        );
      }
    }
  }
}

/// Parses a block's instruction sequence and final terminator, rejecting empty blocks without a terminator.
[[nodiscard]] XaaeParseRes xaire_parse_blk_body(XaaeAnyList xs, XaaeAnyList acc) {
  if (al_is_null(xs)) {
    return xaire_err("block missing terminator");
  } else if (al_is_null(al_tail(xs))) {
    const auto tr = xaire_parse_term(al_head(xs));
    if (xaire_err_p(tr)) {
      return tr;
    } else {
      return xaire_ok(al_cons(al_reverse(acc), al_tail(tr)));
    }
  } else {
    const auto ir = xaire_parse_inst(al_head(xs));
    if (xaire_err_p(ir)) {
      return ir;
    } else {
      return xaire_parse_blk_body(al_tail(xs), al_cons(al_tail(ir), acc));
    }
  }
}

/// Parses `(block name (params...) [(attrs ...)] insts... term)` into a `blk` record with a vector of instructions.
[[nodiscard]] XaaeParseRes xaire_parse_block(AlVal form) {
  if (!(al_is_pair(form) &&
    al_truthy(xaire_proper_list_p(form)) &&
    (xaire_list_len(form) >= int64_t{4}))) {
    return xaire_err("malformed block");
  } else {
    const auto hd = xaire_ident_str(al_head(form));
    const auto bname = xaire_ident_str(al_nth(int64_t{1}, form));
    const auto pforms = al_nth(int64_t{2}, form);
    const auto rest = al_tail(al_tail(al_tail(form)));
    if (!(al_equal(hd, "block"))) {
      return xaire_err("expected (block ...)");
    } else if (al_is_null(bname)) {
      return xaire_err("invalid block name");
    } else if (!al_truthy(xaire_proper_list_p(pforms))) {
      return xaire_err("block params must be list");
    } else {
      const auto pr = xaire_parse_params_loop(pforms, nullptr);
      if (xaire_err_p(pr)) {
        return pr;
      } else {
        const auto has_attrs = al_and(
          al_is_pair(rest),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_head(rest)),
              [&]() -> AlVal {
                return al_and(
                  xaire_proper_list_p(al_head(rest)),
                  [&]() -> AlVal {
                    return al_equal(xaire_ident_str(al_head(al_head(rest))), "attrs");
                  }
                );
              }
            );
          }
        );
        const auto body = al_if(al_truthy(has_attrs), [&]() { return al_tail(rest); }, [&]() { return rest; });
        const auto br1 = xaire_parse_blk_body(body, nullptr);
        if (xaire_err_p(br1)) {
          return br1;
        } else {
          return xaire_ok(
            al_list(
              al_sym("blk"),
              bname,
              al_tail(pr),
              xaire_list_to_vec(al_head(al_tail(br1))),
              al_tail(al_tail(br1))
            )
          );
        }
      }
    }
  }
}

/// Records declared parameter types into a function's `valtypes` map for width-sensitive AIR-L ops.
[[nodiscard]] XaaeStrMap xaire_reg_params_types(XaaeAnyList params, XaaeStrMap valtypes) {
  if (al_is_null(params)) {
    return valtypes;
  } else {
    const auto p = al_head(params);
    return xaire_reg_params_types(
      al_tail(params),
      al_put(valtypes, al_nth(int64_t{0}, p), al_nth(int64_t{1}, p))
    );
  }
}

/// Records declared SSA destination types into a function's `valtypes` map.
[[nodiscard]] XaaeStrMap xaire_reg_dsts_types(XaaeAnyList dsts, std::string op, XaaeAnyList args, XaaeStrMap valtypes) {
  if (al_is_null(dsts)) {
    return valtypes;
  } else {
    const auto d = al_head(dsts);
    const auto dname = al_nth(int64_t{0}, d);
    [[maybe_unused]] const auto _x_th_1 = d;
    [[maybe_unused]] const auto _x_th_2 = al_nth(int64_t{1}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_put(valtypes, dname, _x_th_2);
    return xaire_reg_dsts_types(al_tail(dsts), op, args, _x_th_3);
  }
}

/// Walks a block's instruction vector to register all SSA destination types in `valtypes`.
[[nodiscard]] XaaeStrMap xaire_reg_insts_types(XaaeAnyVec insts, int64_t i, int64_t n, XaaeStrMap valtypes) {
  if (i >= n) {
    return valtypes;
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xaire_reg_insts_types(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xaire_reg_dsts_types(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        valtypes
      )
    );
  }
}

/// Parses all basic blocks of a function into a block list, tracking the entry block name and accumulated `valtypes`.
[[nodiscard]] XaaeParseRes xaire_parse_blocks_loop(XaaeAnyList bforms, XaaeAnyList blks_rev, AlVal first_blk, XaaeStrMap valtypes) {
  if (al_is_null(bforms)) {
    return xaire_ok(al_list(al_reverse(blks_rev), first_blk, valtypes));
  } else {
    const auto br1 = xaire_parse_block(al_head(bforms));
    if (xaire_err_p(br1)) {
      return br1;
    } else {
      const auto blk = al_tail(br1);
      const auto bn = al_nth(int64_t{1}, blk);
      const auto fb = al_if(al_is_null(first_blk), [&]() { return bn; }, [&]() { return first_blk; });
      const auto vt1 = xaire_reg_params_types(al_nth(int64_t{2}, blk), valtypes);
      const auto insts = al_nth(int64_t{3}, blk);
      const auto vt2 = xaire_reg_insts_types(insts, int64_t{0}, al_len(insts), vt1);
      return xaire_parse_blocks_loop(al_tail(bforms), al_cons(blk, blks_rev), fb, vt2);
    }
  }
}

/// Parses `(func name (params...) [-> (rets...)] [(attrs ...)] blocks...)` into a compiled `fn` vector.
[[nodiscard]] XaaeParseRes xaire_parse_func(AlVal form) {
  if (!(al_is_pair(form) &&
    al_truthy(xaire_proper_list_p(form)) &&
    (xaire_list_len(form) >= int64_t{4}))) {
    return xaire_err("malformed func");
  } else {
    const auto hd = xaire_ident_str(al_head(form));
    const auto fname = xaire_ident_str(al_nth(int64_t{1}, form));
    const auto pforms = al_nth(int64_t{2}, form);
    const auto after_p = al_tail(al_tail(al_tail(form)));
    if (!(al_equal(hd, "func"))) {
      return xaire_err("expected (func ...)");
    } else if (al_is_null(fname)) {
      return xaire_err("invalid func name");
    } else if (!al_truthy(xaire_proper_list_p(pforms))) {
      return xaire_err("func params must be list");
    } else {
      const auto pr = xaire_parse_params_loop(pforms, nullptr);
      if (xaire_err_p(pr)) {
        return pr;
      } else {
        const auto has_arrow = (al_is_pair(after_p) && al_equal(xaire_ident_str(al_head(after_p)), "->"));
        const auto rr = [&]() -> AlVal {
          if (al_truthy(has_arrow)) {
            if (al_is_pair(al_tail(after_p)) &&
              al_truthy(xaire_proper_list_p(al_nth(int64_t{1}, after_p)))) {
              return xaire_parse_rets_loop(al_nth(int64_t{1}, after_p), nullptr);
            } else {
              return xaire_err("-> must be followed by return types");
            }
          } else {
            return xaire_ok(nullptr);
          }
        }();
        const auto body0 = al_if(al_truthy(has_arrow), [&]() { return al_tail(al_tail(after_p)); }, [&]() { return after_p; });
        if (xaire_err_p(rr)) {
          return rr;
        } else {
          const auto has_attrs = al_and(
            al_is_pair(body0),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_head(body0)),
                [&]() -> AlVal {
                  return al_and(
                    xaire_proper_list_p(al_head(body0)),
                    [&]() -> AlVal {
                      return al_equal(xaire_ident_str(al_head(al_head(body0))), "attrs");
                    }
                  );
                }
              );
            }
          );
          const auto bforms = al_if(al_truthy(has_attrs), [&]() { return al_tail(body0); }, [&]() { return body0; });
          if (al_is_null(bforms)) {
            return xaire_err("func requires at least one block");
          } else {
            const auto br1 = xaire_parse_blocks_loop(
              bforms,
              nullptr,
              nullptr,
              xaire_reg_params_types(al_tail(pr), AlMap{})
            );
            if (xaire_err_p(br1)) {
              return br1;
            } else {
              const auto bi = al_tail(br1);
              return xaire_ok(
                std::vector<AlVal>{
                  al_sym("fn"),
                  fname,
                  al_tail(pr),
                  al_tail(rr),
                  nullptr,
                  al_nth(int64_t{1}, bi),
                  al_nth(int64_t{2}, bi),
                  al_if(al_truthy(has_attrs), [&]() { return al_tail(al_head(body0)); }, [&]() { return nullptr; }),
                  nullptr,
                  int64_t{-1},
                  al_nth(int64_t{0}, bi),
                  nullptr,
                  nullptr,
                }
              );
            }
          }
        }
      }
    }
  }
}

/// Checks that a data payload element is an integer byte in 0..255.
[[nodiscard]] bool xaire_byte_int_p(AlVal x) {
  return (al_is_int(x) && (!al_is_f64(x)) && (x >= int64_t{0}) && (x <= int64_t{255}));
}

/// Validates that a list contains only integer byte values 0..255.
[[nodiscard]] bool xaire_byte_list_ok_p(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (xaire_byte_int_p(al_head(xs))) {
      return xaire_byte_list_ok_p(al_tail(xs));
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// Validates and extracts byte elements 0..255 from a vector data payload.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_byte_vec_to_list(XaaeAnyVec v, int64_t i, int64_t n, XaaeIntList acc) {
  if (i >= n) {
    return std::make_tuple(true, al_reverse(acc));
  } else {
    const auto b = al_vec_ref(v, i);
    if (xaire_byte_int_p(b)) {
      return xaire_byte_vec_to_list(v, al_fx_add(i, int64_t{1}), n, al_cons(b, acc));
    } else {
      return std::make_tuple(nullptr, "invalid byte in vector");
    }
  }
}

/// Accepts either a list or vector of bytes 0..255 for `bytes` and `raw` data declarations.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_extract_byte_list(AlVal payload) {
  if (xaire_byte_list_ok_p(payload)) {
    return std::make_tuple(true, payload);
  } else if (al_is_vec(payload)) {
    return xaire_byte_vec_to_list(payload, int64_t{0}, al_len(payload), nullptr);
  } else {
    return std::make_tuple(nullptr, "expected list or vector of bytes 0..255");
  }
}

/// Converts a list of byte integers into a host byte-string.
[[nodiscard]] std::string xaire_byte_list_to_str_loop(XaaeIntList bs, XaaeStrList acc) {
  if (al_is_null(bs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xaire_byte_list_to_str_loop(al_tail(bs), al_cons(al_bytes_byte(al_head(bs)), acc));
  }
}

/// Encodes a host string as a NUL-terminated list of byte integers for `raw` data materialization.
[[nodiscard]] XaaeIntList xaire_str_to_cbytes_loop(std::string s, int64_t i, int64_t n, XaaeIntList acc) {
  if (i >= n) {
    return al_reverse(al_cons(int64_t{0}, acc));
  } else {
    return xaire_str_to_cbytes_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(al_at(s, i), acc));
  }
}

/// Resolves a `(data label kind payload)` declaration into its runtime value or deferred `xaire-raw-bytes` buffer.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_resolve_data_val(std::string kind, AlVal payload) {
  if (al_equal(kind, "string")) {
    return std::make_tuple(true, al_if(al_is_str(payload), [&]() { return payload; }, [&]() { return al_str(payload); }));
  } else if (al_equal(kind, "bytes")) {
    if (al_is_str(payload)) {
      return std::make_tuple(true, payload);
    } else {
      const auto [ok, bs] = xaire_extract_byte_list(payload);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, al_cat("invalid bytes payload: ", bs));
      } else {
        return std::make_tuple(true, xaire_byte_list_to_str_loop(bs, nullptr));
      }
    }
  } else if (al_equal(kind, "raw")) {
    if (al_is_int(payload) && (!al_is_f64(payload))) {
      return std::make_tuple(true, xaire_mk_i64(payload));
    } else if (al_is_str(payload)) {
      return std::make_tuple(true, al_list(
        al_sym("xaire-raw-bytes"),
        xaire_str_to_cbytes_loop(payload, int64_t{0}, al_len(payload), nullptr)
      ));
    } else {
      const auto [ok, bs] = xaire_extract_byte_list(payload);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, al_cat("invalid raw payload: ", bs));
      } else {
        return std::make_tuple(true, al_list(al_sym("xaire-raw-bytes"), bs));
      }
    }
  } else if (al_equal(kind, "symbol")) {
    return std::make_tuple(true, al_if(al_is_sym(payload), [&]() { return payload; }, [&]() { return al_sym(al_str(payload)); }));
  } else if (al_equal(kind, "bigint")) {
    if (al_is_int(payload) && (!al_is_f64(payload))) {
      return std::make_tuple(true, payload);
    } else if (al_is_str(payload)) {
      const auto iv = xaire_parse_int_str(payload);
      if (al_is_int(iv)) {
        return std::make_tuple(true, iv);
      } else {
        return std::make_tuple(nullptr, al_cat("invalid bigint payload: ", payload));
      }
    } else {
      return std::make_tuple(nullptr, "invalid bigint payload");
    }
  } else if (al_equal(kind, "f64")) {
    if (al_is_f64(payload)) {
      return std::make_tuple(true, payload);
    } else if (al_is_int(payload)) {
      return std::make_tuple(true, al_f64(payload));
    } else if (al_is_str(payload) || al_is_sym(payload)) {
      const auto s = al_if(al_is_sym(payload), [&]() { return al_str(payload); }, [&]() { return payload; });
      const auto fv = xaire_parse_f64_str(s);
      if (al_is_f64(fv)) {
        return std::make_tuple(true, fv);
      } else {
        return std::make_tuple(nullptr, al_cat("invalid f64 payload: ", s));
      }
    } else {
      return std::make_tuple(nullptr, "invalid f64 payload");
    }
  } else if (al_equal(kind, "vec")) {
    return std::make_tuple(true, [&]() -> AlVal {
      if (al_is_vec(payload)) {
        return payload;
      } else if (al_is_null(payload)) {
        return std::vector<AlVal>{};
      } else if (al_truthy(xaire_proper_list_p(payload))) {
        return xaire_list_to_vec(payload);
      } else {
        return std::vector<AlVal>{payload};
      }
    }());
  } else if (al_equal(kind, "pair")) {
    return std::make_tuple(true, payload);
  } else {
    return std::make_tuple(true, payload);
  }
}

/// Parses top-level `(air-module ...)` items (`attrs`, `data`, `func`) into data/function maps and declaration order.
[[nodiscard]] XaaeParseRes xaire_parse_mod_items(XaaeAnyList items, XaaeStrMap data_map, XaaeStrMap fn_map, XaaeStrList fn_order) {
  if (al_is_null(items)) {
    return xaire_ok(al_list(data_map, fn_map, al_reverse(fn_order)));
  } else {
    const auto it = al_head(items);
    if (!(al_is_pair(it) && al_truthy(xaire_proper_list_p(it)))) {
      return xaire_err("malformed module item");
    } else {
      const auto hd = xaire_ident_str(al_head(it));
      if (al_equal(hd, "attrs")) {
        return xaire_parse_mod_items(al_tail(items), data_map, fn_map, fn_order);
      } else if (al_equal(hd, "data")) {
        if (!(xaire_list_len(it) == int64_t{4})) {
          return xaire_err("(data LABEL KIND PAYLOAD) expects 3 args");
        } else {
          const auto lbl = xaire_ident_str(al_nth(int64_t{1}, it));
          const auto kind = xaire_ident_str(al_nth(int64_t{2}, it));
          const auto pl = al_nth(int64_t{3}, it);
          if (al_is_null(lbl) || al_is_null(kind)) {
            return xaire_err("invalid data label/kind");
          } else {
            const auto [ok, dv] = xaire_resolve_data_val(kind, pl);
            if (al_is_null(ok)) {
              return xaire_err(dv);
            } else {
              return xaire_parse_mod_items(al_tail(items), al_put(data_map, lbl, dv), fn_map, fn_order);
            }
          }
        }
      } else if (al_equal(hd, "func")) {
        const auto fr = xaire_parse_func(it);
        if (xaire_err_p(fr)) {
          return fr;
        } else {
          const auto fn = al_tail(fr);
          return xaire_parse_mod_items(
            al_tail(items),
            data_map,
            al_put(fn_map, al_at_c<1>(fn), fn),
            al_cons(al_at_c<1>(fn), fn_order)
          );
        }
      } else {
        return xaire_err(al_cat("unknown module item ", al_if(al_is_str(hd), [&]() { return hd; }, [&]() { return ""; })));
      }
    }
  }
}

/// Parses a full AIR-H/AIR-L module string into a `mod` record, reporting syntax or schema errors without crashing.
[[nodiscard]] XaaeParseRes xaire_parse_module(AlVal src) {
  if (!al_is_str(src)) {
    return xaire_err("expected string AIR source");
  } else {
    const auto pr = xaire_safe_parse_lisp(src);
    if (xaire_err_p(pr)) {
      return pr;
    } else {
      const auto forms = al_tail(pr);
      if (al_is_null(forms)) {
        return xaire_err("empty AIR source");
      } else if (al_is_pair(al_tail(forms))) {
        return xaire_err("expected single (air-module ...) form");
      } else {
        const auto m = al_head(forms);
        if (!(al_is_pair(m) &&
          al_truthy(xaire_proper_list_p(m)) &&
          (xaire_list_len(m) >= int64_t{2}) &&
          al_equal(xaire_ident_str(al_head(m)), "air-module"))) {
          return xaire_err("expected (air-module NAME ...)");
        } else {
          const auto ir = xaire_parse_mod_items(al_tail(al_tail(m)), AlMap{}, AlMap{}, nullptr);
          if (xaire_err_p(ir)) {
            return ir;
          } else {
            const auto info = al_tail(ir);
            return xaire_ok(
              al_list(
                al_sym("mod"),
                xaire_ident_str(al_nth(int64_t{1}, m)),
                al_nth(int64_t{0}, info),
                al_nth(int64_t{1}, info),
                al_nth(int64_t{2}, info)
              )
            );
          }
        }
      }
    }
  }
}

/// Reads slot 0 of engine state: the currently executing function record.
// macro
[[nodiscard]] AlVal xaire_st_fn(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{0}));
}

/// Reads slot 1 of engine state: the currently executing basic block record.
// macro
[[nodiscard]] AlVal xaire_st_blk(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{1}));
}

/// Reads slot 2 of engine state: the instruction index within the current block.
// macro
[[nodiscard]] AlVal xaire_st_pc(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{2}));
}

/// Reads slot 3 of engine state: the SSA variable environment map (plus symbol-keyed MV result-count tables).
// macro
[[nodiscard]] AlVal xaire_st_env(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{3}));
}

/// Reads slot 4 of engine state: the explicit call-return frame stack.
// local
[[nodiscard]] XaaeAnyList xaire_st_cstk(XaaeState st) {
  return al_at_c<4>(st);
}

/// Reads slot 5 of engine state: the dynamic `h.catch.enter` handler stack.
// local
[[nodiscard]] XaaeAnyList xaire_st_kstk(XaaeState st) {
  return al_at_c<5>(st);
}

/// Reads slot 6 of engine state: the active arena stack of `(gen-id . owner-fid)` pairs.
// macro
[[nodiscard]] AlVal xaire_st_astk(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{6}));
}

/// Reads slot 7 of engine state: the next monotonic arena generation counter.
// macro
[[nodiscard]] AlVal xaire_st_ngen(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{7}));
}

/// Reads slot 8 of engine state: the map of exited/dead arena generations for UAF detection.
// macro
[[nodiscard]] AlVal xaire_st_dgen(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{8}));
}

/// Reads slot 9 of engine state: the map from 8-byte aligned heap addresses to owning arena generations.
// local
[[nodiscard]] XaaeIntMap xaire_st_agen(XaaeState st) {
  return al_at_c<9>(st);
}

/// Reads slot 10 of engine state: the virtual memory map of 8-byte aligned addresses to words.
// macro
[[nodiscard]] AlVal xaire_st_mem(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{10}));
}

/// Reads slot 11 of engine state: the virtual heap bump pointer.
// local
[[nodiscard]] AlVal xaire_st_hp(XaaeState st) {
  return al_at_c<11>(st);
}

/// Reads slot 12 of engine state: the simulated Thread Context slot map.
// macro
[[nodiscard]] AlVal xaire_st_tc(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{12}));
}

/// Reads slot 13 of engine state: remaining execution fuel before trapping with `fuel`.
// macro
[[nodiscard]] AlVal xaire_st_fuel(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{13}));
}

/// Reads slot 14 of engine state: the monotonic cycle counter returned by `l.cycles`.
// local
[[nodiscard]] AlVal xaire_st_cyc(XaaeState st) {
  return al_at_c<14>(st);
}

/// Reads slot 15 of engine state: the module `(data ...)` label-to-value map.
// macro
[[nodiscard]] AlVal xaire_st_data(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{15}));
}

/// Reads slot 16 of engine state: the module function-name-to-record map.
// macro
[[nodiscard]] AlVal xaire_st_fmap(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{16}));
}

/// Reads slot 17 of engine state: the `--check-facts` dynamic verification toggle.
// macro
[[nodiscard]] AlVal xaire_st_chkf(auto st) {
  return al_quasiquote(sexp(al_sym("vec-ref"), al_unquote(st), int64_t{17}));
}

/// Reads slot 18 of engine state: the next monotonic call frame id counter.
// local
[[nodiscard]] int64_t xaire_st_nfid(XaaeState st) {
  return al_at_c<18>(st);
}

/// Reads slot 19 of engine state: the current call frame id used to scope catch/arena frames and O(1) TCO.
// local
[[nodiscard]] int64_t xaire_st_cfid(XaaeState st) {
  return al_at_c<19>(st);
}

/// Reads slot 20 of engine state: the map from heap allocation base addresses to byte sizes for evacuation.
// local
[[nodiscard]] XaaeIntMap xaire_st_asize(XaaeState st) {
  return al_at_c<20>(st);
}

/// Reads slot 21 of engine state: the active closure value exposed by `l.clo.self`.
// local
[[nodiscard]] AlVal xaire_st_cur_clo(XaaeState st) {
  return al_at_c<21>(st);
}

/// Advances engine state to the next block/PC/environment while decrementing fuel and incrementing cycles by 1.
// local
[[nodiscard]] XaaeState xaire_st_with_pc(XaaeState st, std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, XaaeEnvMap env) {
  return XaaeState{
    fn,
    blk,
    pc,
    env,
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<6>(st),
    al_at_c<7>(st),
    al_at_c<8>(st),
    al_at_c<9>(st),
    al_at_c<10>(st),
    al_at_c<11>(st),
    al_at_c<12>(st),
    (al_at_c<13>(st) - int64_t{1}),
    (al_at_c<14>(st) + int64_t{1}),
    al_at_c<15>(st),
    al_at_c<16>(st),
    al_at_c<17>(st),
    al_at_c<18>(st),
    al_at_c<19>(st),
    al_at_c<20>(st),
    al_at_c<21>(st),
  };
}

/// Updates engine state after a memory, heap, or TC mutation while charging the operation's fuel cost.
// local
[[nodiscard]] XaaeState xaire_st_with_mem(XaaeState st, int64_t pc, XaaeEnvMap env, XaaeIntMap agen, XaaeMemMap mem, AlVal hp, XaaeMemMap tc, AlVal fuel_cost, XaaeIntMap asize) {
  return XaaeState{
    al_at_c<0>(st),
    al_at_c<1>(st),
    pc,
    env,
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<6>(st),
    al_at_c<7>(st),
    al_at_c<8>(st),
    agen,
    mem,
    hp,
    tc,
    (al_at_c<13>(st) - fuel_cost),
    (al_at_c<14>(st) + fuel_cost),
    al_at_c<15>(st),
    al_at_c<16>(st),
    al_at_c<17>(st),
    al_at_c<18>(st),
    al_at_c<19>(st),
    asize,
    al_at_c<21>(st),
  };
}

/// Unwraps an integer/pointer operand or returns a `type` trap naming the instruction.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_req_int(AlVal v, std::string op) {
  const auto n = xaire_unwrap_int(v);
  if (al_is_int(n)) {
    return std::make_tuple(true, n);
  } else {
    return std::make_tuple(nullptr, al_list(
      al_sym("trap"),
      "type",
      al_cat(op, ": expected integer/ptr, got ", xaire_format_val(v))
    ));
  }
}

/// Unwraps an f64 operand or returns a `type` trap naming the instruction.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_req_f64(AlVal v, std::string op) {
  const auto x = xaire_unwrap_f64(v);
  if (al_is_f64(x)) {
    return std::make_tuple(true, x);
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(op, ": expected f64, got ", xaire_format_val(v))));
  }
}

/// Evaluates a parsed AIR operand via dense O(1) register-file indexing, preserving bound nil and operand traps.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_eval_op(XaaeAnyList op, XaaeEnvMap env, XaaeStrMap mod_data, [[maybe_unused]] XaaeStrMap valtypes) {
  const auto xar_case_k = al_head(op);
  if (al_equal(xar_case_k, al_sym("var"))) {
    const auto r1 = al_tail(op);
    const auto nm = al_head(r1);
    const auto v = [&]() -> AlVal {
      if (al_is_vec(env)) {
        const auto r2 = al_tail(r1);
        const auto sl = al_if(al_is_pair(r2), [&]() { return al_head(r2); }, [&]() { return al_map_get_or(al_at_c<1>(env), nm, int64_t{-1}); });
        if (sl >= int64_t{2}) {
          return al_at(env, sl);
        } else {
          return xaire_missing_operand;
        }
      } else {
        return al_map_get_or(env, nm, xaire_missing_operand);
      }
    }();
    if (al_eq(v, xaire_missing_operand)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", al_cat("undefined SSA variable: ", nm)));
    } else {
      return std::make_tuple(true, v);
    }
  } else if (al_equal(xar_case_k, al_sym("imm-i"))) {
    return std::make_tuple(true, xaire_mk_i64(al_head(al_tail(op))));
  } else if (al_equal(xar_case_k, al_sym("imm-f"))) {
    return std::make_tuple(true, xaire_mk_f64(al_head(al_tail(op))));
  } else if (al_equal(xar_case_k, al_sym("imm-nil"))) {
    return std::make_tuple(true, nullptr);
  } else if (al_equal(xar_case_k, al_sym("imm-t"))) {
    return std::make_tuple(true, true);
  } else if (al_equal(xar_case_k, al_sym("imm-sym"))) {
    return std::make_tuple(true, al_sym(al_head(al_tail(op))));
  } else if (al_equal(xar_case_k, al_sym("imm-str")) || al_equal(xar_case_k, al_sym("imm-quote"))) {
    return std::make_tuple(true, al_head(al_tail(op)));
  } else if (al_equal(xar_case_k, al_sym("imm-data"))) {
    const auto lbl = al_head(al_tail(op));
    const auto v = al_map_get_or(mod_data, lbl, xaire_missing_operand);
    if (al_eq(v, xaire_missing_operand)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", al_cat("unknown data label: ", lbl)));
    } else {
      return std::make_tuple(true, v);
    }
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", al_cat("cannot evaluate operand ", al_format_sexp(op))));
  }
}

/// Collects long operand lists without growing the host stack, trapping at the first undefined operand.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_eval_ops_loop(XaaeAnyList ops, XaaeEnvMap env, XaaeStrMap mod_data, XaaeStrMap valtypes, XaaeAnyList acc) {
  if (al_is_null(ops)) {
    return std::make_tuple(true, al_reverse(acc));
  } else {
    const auto [ok, v] = xaire_eval_op(al_head(ops), env, mod_data, valtypes);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, v);
    } else {
      return xaire_eval_ops_loop(al_tail(ops), env, mod_data, valtypes, al_cons(v, acc));
    }
  }
}

/// Build the common zero-, one- and two-operand lists directly, preserving left-to-right traps.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_eval_ops(XaaeAnyList ops, XaaeEnvMap env, XaaeStrMap mod_data, XaaeStrMap valtypes) {
  if (al_is_null(ops)) {
    return std::make_tuple(true, nullptr);
  } else {
    const auto [ok, a] = xaire_eval_op(al_head(ops), env, mod_data, valtypes);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, a);
    } else {
      const auto rest = al_tail(ops);
      if (al_is_null(rest)) {
        return std::make_tuple(true, al_list(a));
      } else {
        const auto [ok2, b] = xaire_eval_op(al_head(rest), env, mod_data, valtypes);
        if (al_is_null(ok2)) {
          return std::make_tuple(nullptr, b);
        } else {
          const auto tail = al_tail(rest);
          if (al_is_null(tail)) {
            return std::make_tuple(true, al_list(a, b));
          } else {
            return xaire_eval_ops_loop(tail, env, mod_data, valtypes, al_list(b, a));
          }
        }
      }
    }
  }
}

/// Determines an operand's static AIR type from `valtypes` (or immediate tag) for width-sensitive ops like `l.sext`/`l.store`.
[[nodiscard]] AlVal xaire_op_val_type(XaaeAnyList op, XaaeStrMap valtypes) {
  const auto tag = al_head(op);
  if (al_eq(tag, al_sym("var"))) {
    return al_map_get_or(valtypes, al_nth(int64_t{1}, op), "val");
  } else if (al_eq(tag, al_sym("imm-i"))) {
    return "i64";
  } else if (al_eq(tag, al_sym("imm-f"))) {
    return "f64";
  } else {
    return "val";
  }
}

/// Writes parameter bindings in place into a thawed register-file `!vec` with arity checking.
// local
// !unique: regs: (!vec any)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_bind_params_mut(XaaeAnyList params, XaaeAnyList vals, std::vector<AlVal> regs, std::string ctx) {
  if (al_is_null(params) && al_is_null(vals)) {
    return std::make_tuple(true, regs);
  } else if (al_is_null(params) || al_is_null(vals)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(ctx, ": parameter arity mismatch")));
  } else {
    const auto p = al_head(params);
    const auto sl = al_nth(int64_t{3}, p);
    return xaire_bind_params_mut(
      al_tail(params),
      al_tail(vals),
      al_if((sl >= int64_t{2}), [&]() { return al_put(regs, sl, al_head(vals)); }, [&]() { return regs; }),
      ctx
    );
  }
}

/// Writes parameter bindings into a string-keyed environment map in O(arity) with zero vector copies.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_bind_params_map(XaaeAnyList params, XaaeAnyList vals, AlMap env, std::string ctx) {
  if (al_is_null(params) && al_is_null(vals)) {
    return std::make_tuple(true, env);
  } else if (al_is_null(params) || al_is_null(vals)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(ctx, ": parameter arity mismatch")));
  } else {
    return xaire_bind_params_map(
      al_tail(params),
      al_tail(vals),
      al_put(env, al_head(al_head(params)), al_head(vals)),
      ctx
    );
  }
}

/// Binds all parameter names to argument values in parallel before fact checks so cross-param `(len-of ...)` sees new bindings.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_bind_params_env(XaaeAnyList params, XaaeAnyList vals, XaaeEnvMap env, std::string ctx) {
  if (al_is_null(params) && al_is_null(vals)) {
    return std::make_tuple(true, env);
  } else if (al_is_null(params) || al_is_null(vals)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(ctx, ": parameter arity mismatch")));
  } else if (al_is_vec(env)) {
    return xaire_bind_params_mut(params, vals, xaire_thaw_regs(env), ctx);
  } else {
    return xaire_bind_params_map(params, vals, env, ctx);
  }
}

/// Runs `--check-facts` assertions on every parameter after the full parameter environment has been bound.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_params_facts(XaaeAnyList params, XaaeEnvMap env, XaaeGenSet dead_gens, XaaeMemMap mem, std::string ctx) {
  if (al_is_null(params)) {
    return std::make_tuple(true, nullptr);
  } else {
    const auto p = al_head(params);
    const auto nm = al_nth(int64_t{0}, p);
    const auto facts = al_nth(int64_t{2}, p);
    if (al_is_null(facts)) {
      return xaire_check_params_facts(al_tail(params), env, dead_gens, mem, ctx);
    } else {
      const auto pv = al_if(al_is_vec(env), [&]() { return al_at(env, al_nth(int64_t{3}, p)); }, [&]() { return al_map_get_or(env, nm, xaire_missing_operand); });
      const auto [ok, err] = xaire_check_facts_list(pv, facts, env, dead_gens, mem, al_cat(ctx, " param ", nm));
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, err);
      } else {
        return xaire_check_params_facts(al_tail(params), env, dead_gens, mem, ctx);
      }
    }
  }
}

/// Binds function or block parameters with arity checking and optional `--check-facts` verification.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_bind_params_loop(XaaeAnyList params, XaaeAnyList vals, XaaeEnvMap env, bool chk_facts, XaaeGenSet dead_gens, XaaeMemMap mem, std::string ctx) {
  const auto [ok, nenv] = xaire_bind_params_env(params, vals, env, ctx);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, nenv);
  } else if (al_is_null(chk_facts)) {
    return std::make_tuple(true, nenv);
  } else {
    const auto [ok2, err] = xaire_check_params_facts(params, nenv, dead_gens, mem, ctx);
    if (al_is_null(ok2)) {
      return std::make_tuple(nullptr, err);
    } else {
      return std::make_tuple(true, nenv);
    }
  }
}

/// Writes multi-destination bindings into a thawed register-file `!vec` in place.
// local
// !unique: regs: (!vec any)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_bind_dsts_mut(XaaeAnyList dsts, XaaeAnyList vals, std::vector<AlVal> regs, std::string ctx) {
  if (al_is_null(dsts)) {
    return std::make_tuple(true, regs);
  } else if (al_is_null(vals)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(ctx, ": missing return value")));
  } else {
    const auto sl = al_nth(int64_t{2}, al_head(dsts));
    return xaire_bind_dsts_mut(
      al_tail(dsts),
      al_tail(vals),
      al_if((sl >= int64_t{2}), [&]() { return al_put(regs, sl, al_head(vals)); }, [&]() { return regs; }),
      ctx
    );
  }
}

/// Writes multi-destination bindings into a string-keyed environment map in O(k).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_bind_dsts_map(XaaeAnyList dsts, XaaeAnyList vals, AlMap env, std::string ctx) {
  if (al_is_null(dsts)) {
    return std::make_tuple(true, env);
  } else if (al_is_null(vals)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(ctx, ": missing return value")));
  } else {
    return xaire_bind_dsts_map(
      al_tail(dsts),
      al_tail(vals),
      al_put(env, al_head(al_head(dsts)), al_head(vals)),
      ctx
    );
  }
}

/// Binds instruction SSA destinations to result values and checks trailing `(facts ...)` on dst0 only.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_bind_dsts_loop(XaaeAnyList dsts, XaaeAnyList vals, XaaeEnvMap env, XaaeAnyList facts, bool chk_facts, XaaeGenSet dead_gens, XaaeMemMap mem, std::string ctx) {
  if (al_is_null(dsts)) {
    return std::make_tuple(true, env);
  } else if (al_is_null(vals)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(ctx, ": missing return value")));
  } else if (al_is_null(al_tail(dsts))) {
    const auto d = al_head(dsts);
    const auto nm = al_head(d);
    const auto v = al_head(vals);
    const auto env1 = [&]() -> AlVal {
      if (al_is_vec(env)) {
        const auto sl = al_nth(int64_t{2}, d);
        if (sl >= int64_t{2}) {
          return al_vec_set(env, sl, v);
        } else {
          return env;
        }
      } else {
        return al_put(env, nm, v);
      }
    }();
    if (chk_facts && (!al_is_null(facts))) {
      const auto [ok, err] = xaire_check_facts_list(v, facts, env1, dead_gens, mem, al_cat(ctx, " dst ", nm));
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, err);
      } else {
        return std::make_tuple(true, env1);
      }
    } else {
      return std::make_tuple(true, env1);
    }
  } else {
    const auto d0 = al_head(dsts);
    const auto nm0 = al_head(d0);
    const auto v0 = al_head(vals);
    const auto [ok1, env1] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_is_vec(env)) {
        return xaire_bind_dsts_mut(dsts, vals, xaire_thaw_regs(env), ctx);
      } else {
        return xaire_bind_dsts_map(dsts, vals, env, ctx);
      }
    }();
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, env1);
    } else if (chk_facts && (!al_is_null(facts))) {
      const auto [ok2, err] = xaire_check_facts_list(v0, facts, env1, dead_gens, mem, al_cat(ctx, " dst ", nm0));
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, err);
      } else {
        return std::make_tuple(true, env1);
      }
    } else {
      return std::make_tuple(true, env1);
    }
  }
}

/// Evaluates edge arguments, binds target block parameters (with parallel swap semantics), and transfers control.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_jump_to_blk(XaaeState st, std::vector<AlVal> fn, std::string bname, XaaeAnyList edge_arg_ops) {
  const auto blk_map = al_at_c<4>(fn);
  const auto tblk = al_get(blk_map, bname);
  if (al_is_null(tblk)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", al_cat("unknown block: ", bname)));
  } else {
    const auto env = xaire_st_env(st);
    const auto vt = al_at_c<6>(fn);
    const auto mdata = xaire_st_data(st);
    const auto [ok, eargs] = xaire_eval_ops(edge_arg_ops, env, mdata, vt);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, eargs);
    } else {
      const auto [ok2, nenv] = xaire_bind_params_loop(
        al_at_c<2>(tblk),
        eargs,
        env,
        al_truthy(xaire_st_chkf(st)),
        xaire_st_dgen(st),
        xaire_st_mem(st),
        al_cat(al_at_c<1>(fn), ":", bname)
      );
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, nenv);
      } else {
        return std::make_tuple(true, xaire_st_with_pc(st, fn, tblk, int64_t{0}, nenv));
      }
    }
  }
}

/// Pops any stale `h.catch.enter` entries owned by frames deeper than the returning frame id.
[[nodiscard]] XaaeAnyList xaire_drop_catches_for_frame(XaaeAnyList kstk, int64_t rfid) {
  if (al_is_null(kstk)) {
    return nullptr;
  } else if (al_nth(int64_t{0}, al_head(kstk)) > rfid) {
    return xaire_drop_catches_for_frame(al_tail(kstk), rfid);
  } else {
    return kstk;
  }
}

/// Unwinds the arena stack down to a saved catch depth, marking all unwound arena generations dead.
[[nodiscard]] std::pair<XaaeArenaStack, XaaeGenSet> xaire_unwind_arenas_to(XaaeArenaStack astk, int64_t target_depth, XaaeGenSet dgen) {
  if (xaire_list_len(astk) <= target_depth) {
    return std::pair<XaaeArenaStack, XaaeGenSet>{astk, dgen};
  } else {
    return xaire_unwind_arenas_to(
      al_tail(astk),
      target_depth,
      al_put(dgen, al_head(al_head(astk)), true)
    );
  }
}

/// Tail-recursive 56-bit polynomial hash loop used to synthesize non-aliasing pseudo-addresses.
[[nodiscard]] int64_t xaire_str_hash56_loop(std::string s, int64_t i, int64_t n, int64_t h) {
  if (i >= n) {
    return (int64_t{1} + al_mod(h, int64_t{72057594037927935LL}));
  } else {
    return xaire_str_hash56_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_mod(((h * int64_t{131}) + (al_at(s, i) + int64_t{1})), int64_t{72057594037927936LL})
    );
  }
}

/// Computes a deterministic nonzero 56-bit hash for `l.val.bits` and `l.sym.addr` synthetic pointers.
[[nodiscard]] int64_t xaire_str_hash56(std::string s) {
  return xaire_str_hash56_loop(s, int64_t{0}, al_len(s), int64_t{2166136261LL});
}

/// Share boxed f64 arithmetic between AIR-H instructions and AIR-L runtime fallbacks.
[[nodiscard]] AlVal xaire_boxed_f64_binop(std::string op, double a, double b, XaaeArenaStack astk) {
  return xaire_wrap_arena(
    [&]() -> AlVal {
      if (al_equal(op, "h.add") || al_equal(op, "rt_add2") || al_equal(op, "rt_b_add")) {
        return (a + b);
      } else if (al_equal(op, "h.sub") || al_equal(op, "rt_sub2") || al_equal(op, "rt_b_sub")) {
        return (a - b);
      } else if (al_equal(op, "h.mul") || al_equal(op, "rt_mul2") || al_equal(op, "rt_b_mul")) {
        return (a * b);
      } else {
        return (a / b);
      }
    }(),
    astk
  );
}

/// Share the IEEE ordered comparisons admitted by the dynamic numeric operations.
[[nodiscard]] bool xaire_boxed_f64_cmp(std::string op, double a, double b) {
  if (al_equal(op, "h.lt") || al_equal(op, "rt_b_lt")) {
    return (a < b);
  } else if (al_equal(op, "h.gt") || al_equal(op, "rt_b_gt")) {
    return (a > b);
  } else {
    return (a == b);
  }
}

/// Map a later direct-fold step's slow path (`rt_add2_fold`, `rt_sub2_fold`, `rt_mul2_fold`) to its binary routine:
/// both trap on a mixed f64/non-f64 pair (only the native diagnostic text differs), so they share one implementation.
[[nodiscard]] std::string xaire_rt_fold_base(std::string rname) {
  if (al_equal(rname, "rt_add2_fold")) {
    return "rt_add2";
  } else if (al_equal(rname, "rt_sub2_fold")) {
    return "rt_sub2";
  } else if (al_equal(rname, "rt_mul2_fold")) {
    return "rt_mul2";
  } else {
    return rname;
  }
}

/// Implements runtime numeric binary routines (`rt_add2`, `rt_b_add`, etc.) with BigInt arena wrapping and div0 traps.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_num_binop(std::string rname, XaaeAnyList vals, XaaeGenSet dgen, XaaeArenaStack astk, XaaeMemMap mem) {
  if (!(xaire_list_len(vals) == int64_t{2})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(rname, " expects 2 args")));
  } else {
    const auto [ok1, a] = xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem);
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, a);
    } else {
      const auto [ok2, b] = xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, b);
      } else if (al_is_int(a) && al_is_int(b)) {
        if ((al_equal(rname, "rt_div2") || al_equal(rname, "rt_mod2")) && (b == int64_t{0})) {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "div0", al_cat(rname, ": division by zero")));
        } else {
          const auto r = [&]() -> AlVal {
            if (al_equal(rname, "rt_add2") || al_equal(rname, "rt_b_add")) {
              return (a + b);
            } else if (al_equal(rname, "rt_sub2") || al_equal(rname, "rt_b_sub")) {
              return (a - b);
            } else if (al_equal(rname, "rt_mul2") || al_equal(rname, "rt_b_mul")) {
              return (a * b);
            } else if (al_equal(rname, "rt_div2")) {
              return al_div(a, b);
            } else {
              return al_mod(a, b);
            }
          }();
          return std::make_tuple(true, al_list(al_if(al_truthy(xaire_fixnum_p(r)), [&]() { return r; }, [&]() { return xaire_wrap_arena(r, astk); })));
        }
      } else if (al_is_f64(a) && al_is_f64(b) && (!(al_equal(rname, "rt_mod2")))) {
        return std::make_tuple(true, al_list(xaire_boxed_f64_binop(rname, a, b, astk)));
      } else {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(rname, " expects matching numbers")));
      }
    }
  }
}

/// Implements runtime numeric comparisons (`rt_b_lt`..`rt_b_num_eq`) over matching integers or f64s.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_num_cmp(std::string rname, XaaeAnyList vals, XaaeGenSet dgen, XaaeMemMap mem) {
  if (!(xaire_list_len(vals) == int64_t{2})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(rname, " expects 2 args")));
  } else {
    const auto [ok1, a] = xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem);
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, a);
    } else {
      const auto [ok2, b] = xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, b);
      } else if (al_is_int(a) && al_is_int(b)) {
        const auto res = [&]() -> AlVal {
          if (al_equal(rname, "rt_b_lt")) {
            return (a < b);
          } else if (al_equal(rname, "rt_b_le")) {
            return (a <= b);
          } else if (al_equal(rname, "rt_b_gt")) {
            return (a > b);
          } else if (al_equal(rname, "rt_b_ge")) {
            return (a >= b);
          } else {
            return (a == b);
          }
        }();
        return std::make_tuple(true, al_list(al_if(al_truthy(res), [&]() { return true; }, [&]() { return nullptr; })));
      } else if (al_is_f64(a) &&
        al_is_f64(b) &&
        (!(al_equal(rname, "rt_b_le") || al_equal(rname, "rt_b_ge")))) {
        return std::make_tuple(true, al_list(al_if(xaire_boxed_f64_cmp(rname, a, b), [&]() { return true; }, [&]() { return nullptr; })));
      } else {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(rname, " expects matching numbers")));
      }
    }
  }
}

/// Dereferences and bounds-checks `(str/slice, i, j)` arguments for `rt_slice_chk` and `rt_str_range_*` routines.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_str_range(AlVal s_op, AlVal i_op, AlVal j_op, XaaeGenSet dgen, std::string opname) {
  const auto [ok1, ds] = xaire_deref(s_op, dgen);
  if (al_is_null(ok1)) {
    return std::make_tuple(nullptr, ds);
  } else if (!(al_is_str(ds) || al_truthy(slicep(ds)))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(opname, ": expected string or slice")));
  } else {
    const auto s0 = al_if(al_truthy(slicep(ds)), [&]() { return slice_to_string(ds); }, [&]() { return ds; });
    const auto slen = al_len(s0);
    const auto [ok2, di] = xaire_deref(i_op, dgen);
    if (al_is_null(ok2)) {
      return std::make_tuple(nullptr, di);
    } else {
      const auto [ok3, dj] = xaire_deref(j_op, dgen);
      if (al_is_null(ok3)) {
        return std::make_tuple(nullptr, dj);
      } else if ((!al_truthy(xaire_fixnum_p(di))) ||
        (!al_truthy(xaire_fixnum_p(dj))) ||
        (di < int64_t{0}) ||
        (di > dj) ||
        (dj > slen)) {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "bounds", al_cat(opname, ": range out of bounds")));
      } else {
        return std::make_tuple(true, al_list(s0, di, dj));
      }
    }
  }
}

/// Extracts total allocation byte size from the upper bits of an AIR-L heap object's header word.
[[nodiscard]] AlVal xaire_href_totb(AlVal addr, XaaeMemMap mem) {
  const auto w = al_get(mem, addr);
  if (al_truthy(xaire_tag_head_p(w, al_sym("wraw")))) {
    return al_div(al_nth(int64_t{1}, w), int64_t{256});
  } else if (al_is_int(w)) {
    return al_div(w, int64_t{256});
  } else {
    return int64_t{0};
  }
}

/// Reads all boxed `val` elements of a tag-5 heap vector href (header kind 104) into a host list.
[[nodiscard]] XaaeAnyList xaire_href_vec_to_list(XaaeMemMap mem, AlVal addr, int64_t i, int64_t n, XaaeAnyList acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xaire_href_vec_to_list(
      mem,
      addr,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xaire_mem_load(mem, (addr + int64_t{16} + (i * int64_t{8})), "val"), acc)
    );
  }
}

/// Unboxes an f64 from a host float, integer, tag-5 kind-216 heap f64 href, or tag-6 heap BigInt href.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_unbox_f64(AlVal v, XaaeGenSet dgen, XaaeMemMap mem) {
  const auto [okd, dv] = xaire_deref(v, dgen);
  if (al_is_null(okd)) {
    return std::make_tuple(nullptr, dv);
  } else if (al_is_f64(dv)) {
    return std::make_tuple(true, dv);
  } else if (al_is_int(dv)) {
    return std::make_tuple(true, al_f64(dv));
  } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
    (al_nth(int64_t{2}, dv) == int64_t{5})) {
    const auto hk = xaire_href_hdr_kind(al_nth(int64_t{1}, dv), mem);
    if (al_is_int(hk) && (hk == int64_t{216})) {
      return std::make_tuple(true, xaire_unwrap_f64(xaire_mem_load(mem, (al_nth(int64_t{1}, dv) + int64_t{8}), "f64")));
    } else {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "expected f64 or number"));
    }
  } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
    (al_nth(int64_t{2}, dv) == int64_t{6})) {
    const auto iv = xaire_href_bigint_val(al_nth(int64_t{1}, dv), mem);
    if (al_is_int(iv)) {
      const auto sign = xaire_unwrap_int(xaire_mem_load(mem, (al_nth(int64_t{1}, dv) + int64_t{8}), "i64"));
      return std::make_tuple(true, al_if(((iv == int64_t{0}) && al_is_int(sign) && (sign < int64_t{0})), [&]() { return xaire_f64_neg_zero(); }, [&]() { return al_f64(iv); }));
    } else {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "expected f64 or number"));
    }
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "expected f64 or number"));
  }
}

/// Dereferences an index argument and requires a 61-bit fixnum (or raw i64), rejecting BigInts and non-integers.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_req_fixnum(AlVal v, XaaeGenSet dgen, std::string opname) {
  const auto [ok, dv] = xaire_deref(v, dgen);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-i64")))) {
    return std::make_tuple(true, al_nth(int64_t{1}, dv));
  } else if (al_truthy(xaire_fixnum_p(dv))) {
    return std::make_tuple(true, dv);
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(opname, ": index must be fixnum")));
  }
}

/// Evaluate string-find with the same index boundaries as the native runtime.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_string_find(XaaeAnyList vals, XaaeGenSet dgen) {
  if (!(xaire_list_len(vals) == int64_t{3})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_string_find expects 3 args"));
  } else {
    const auto [okh, hay] = xaire_deref(al_nth(int64_t{0}, vals), dgen);
    if (al_is_null(okh)) {
      return std::make_tuple(nullptr, hay);
    } else {
      const auto [okn, needle] = xaire_deref(al_nth(int64_t{1}, vals), dgen);
      if (al_is_null(okn)) {
        return std::make_tuple(nullptr, needle);
      } else if (!(al_is_str(hay) && al_is_str(needle))) {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "rt_b_string_find expects strings"));
      } else {
        const auto [oki, start] = xaire_req_fixnum(al_nth(int64_t{2}, vals), dgen, "rt_b_string_find");
        if (al_is_null(oki)) {
          return std::make_tuple(nullptr, start);
        } else if (start > al_len(hay)) {
          return std::make_tuple(true, al_list(int64_t{-1}));
        } else {
          const auto from = al_if((start < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return start; });
          return std::make_tuple(true, al_list(al_string_find(hay, needle, from)));
        }
      }
    }
  }
}

/// Wraps a negative string index by adding length and clamps the result into [0, slen] for `rt_b_substring`.
[[nodiscard]] int64_t xaire_clamp_str_idx(int64_t idx, int64_t slen) {
  const auto i1 = al_if((idx < int64_t{0}), [&]() { return (idx + slen); }, [&]() { return idx; });
  if (i1 < int64_t{0}) {
    return int64_t{0};
  } else if (i1 > slen) {
    return slen;
  } else {
    return i1;
  }
}

/// Cycle-guarded helper indexing a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_nth_vis(int64_t i, AlVal xs, XaaeGenSet dgen, XaaeMemMap mem, XaaeGenSet vis) {
  const auto [ok0, dv0] = xaire_deref(xs, dgen);
  if (al_is_null(ok0)) {
    return std::make_tuple(nullptr, dv0);
  } else if (al_truthy(xaire_tag_head_p(dv0, al_sym("xaire-href"))) &&
    (al_nth(int64_t{2}, dv0) == int64_t{1}) &&
    (!al_is_null(mem))) {
    const auto addr = al_nth(int64_t{1}, dv0);
    if (i == int64_t{0}) {
      return std::make_tuple(true, al_list(xaire_mem_load(mem, (addr + int64_t{8}), "val")));
    } else if (al_has(vis, addr)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "fuel", "cyclic heap list in nth"));
    } else {
      return xaire_rt_nth_vis(
        (i - int64_t{1}),
        xaire_mem_load(mem, (addr + int64_t{16}), "val"),
        dgen,
        mem,
        al_put(vis, addr, true)
      );
    }
  } else if (al_is_pair(dv0) &&
    (!al_truthy(xaire_raw_p(dv0))) &&
    (!al_truthy(xaire_special_val_p(dv0)))) {
    if (i == int64_t{0}) {
      return std::make_tuple(true, al_list(al_head(dv0)));
    } else {
      return xaire_rt_nth_vis((i - int64_t{1}), al_tail(dv0), dgen, mem, vis);
    }
  } else {
    return std::make_tuple(true, al_list(nullptr));
  }
}

/// Tail-recursively indexes a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
[[nodiscard]] AlVal xaire_rt_nth_loop(int64_t i, AlVal xs, XaaeGenSet dgen, XaaeMemMap mem) {
  return xaire_rt_nth_vis(i, xs, dgen, mem, AlMap{});
}

/// Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_reverse_vis(AlVal xs, XaaeAnyList acc, XaaeGenSet dgen, XaaeMemMap mem, XaaeGenSet vis) {
  const auto [ok0, dv0] = xaire_deref(xs, dgen);
  if (al_is_null(ok0)) {
    return std::make_tuple(nullptr, dv0);
  } else if (al_truthy(xaire_tag_head_p(dv0, al_sym("xaire-href"))) &&
    (al_nth(int64_t{2}, dv0) == int64_t{1}) &&
    (!al_is_null(mem))) {
    const auto addr = al_nth(int64_t{1}, dv0);
    if (al_has(vis, addr)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "fuel", "cyclic heap list in reverse"));
    } else {
      return xaire_rt_reverse_vis(
        xaire_mem_load(mem, (addr + int64_t{16}), "val"),
        al_cons(xaire_mem_load(mem, (addr + int64_t{8}), "val"), acc),
        dgen,
        mem,
        al_put(vis, addr, true)
      );
    }
  } else if (al_is_pair(dv0) &&
    (!al_truthy(xaire_raw_p(dv0))) &&
    (!al_truthy(xaire_special_val_p(dv0)))) {
    return xaire_rt_reverse_vis(al_tail(dv0), al_cons(al_head(dv0), acc), dgen, mem, vis);
  } else {
    return std::make_tuple(true, acc);
  }
}

/// Tail-recursively reverses a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
[[nodiscard]] AlVal xaire_rt_reverse_loop(AlVal xs, XaaeAnyList acc, XaaeGenSet dgen, XaaeMemMap mem) {
  return xaire_rt_reverse_vis(xs, acc, dgen, mem, AlMap{});
}

/// Converts an f64 to a signed 64-bit integer with exact IEEE-754 range checks matching `rt_b_f64_to_int`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_f64_to_int(double fv, XaaeArenaStack astk) {
  const auto bits = xaire_f64_to_bits(fv);
  const auto abs_bits = al_mod(bits, xaire_i64_half());
  if (abs_bits >= int64_t{4890909195324358656LL}) {
    if (bits == al_big_int("14114281232179134464")) {
      return std::make_tuple(true, al_list(xaire_wrap_arena(xaire_i64_min(), astk)));
    } else {
      return std::make_tuple(nullptr, al_list(
        al_sym("trap"),
        "overflow",
        "f64->int: value is NaN, infinite, or outside the 64-bit integer range"
      ));
    }
  } else {
    const auto iv = al_int(fv);
    return std::make_tuple(true, al_list(al_if(al_truthy(xaire_fixnum_p(iv)), [&]() { return iv; }, [&]() { return xaire_wrap_arena(iv, astk); })));
  }
}

/// Resolve packed-vector, slice and builder entries to the trusted host builtins and their arities.
[[nodiscard]] AlVal xaire_packed_rt_spec(std::string rname) {
  const auto xar_case_k = rname;
  if (al_equal(xar_case_k, "rt_b_i64_vec_from_list")) {
    return al_cons(int64_t{1}, i64_vec_from_list);
  } else if (al_equal(xar_case_k, "rt_b_i64_vec_make")) {
    return al_cons(int64_t{2}, i64_vec_make);
  } else if (al_equal(xar_case_k, "rt_b_i64_vecp")) {
    return al_cons(int64_t{1}, i64_vecp);
  } else if (al_equal(xar_case_k, "rt_b_i64_vec_len")) {
    return al_cons(int64_t{1}, i64_vec_len);
  } else if (al_equal(xar_case_k, "rt_b_i64_vec_ref")) {
    return al_cons(int64_t{2}, i64_vec_ref);
  } else if (al_equal(xar_case_k, "rt_b_i64_vec_set") || al_equal(xar_case_k, "rt_fbip_i64_vec_set")) {
    return al_cons(int64_t{3}, i64_vec_set);
  } else if (al_equal(xar_case_k, "rt_b_i64_vec_sum")) {
    return al_cons(int64_t{1}, i64_vec_sum);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_from_list")) {
    return al_cons(int64_t{1}, f64_vec_from_list);
  } else if (al_equal(xar_case_k, "rt_b_f64_vecp")) {
    return al_cons(int64_t{1}, f64_vecp);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_len")) {
    return al_cons(int64_t{1}, f64_vec_len);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_ref")) {
    return al_cons(int64_t{2}, f64_vec_ref);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_set") || al_equal(xar_case_k, "rt_fbip_f64_vec_set")) {
    return al_cons(int64_t{3}, f64_vec_set);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_sum")) {
    return al_cons(int64_t{1}, f64_vec_sum);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_dot")) {
    return al_cons(int64_t{2}, f64_vec_dot);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_add")) {
    return al_cons(int64_t{2}, f64_vec_add);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_mul")) {
    return al_cons(int64_t{2}, f64_vec_mul);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_scale")) {
    return al_cons(int64_t{2}, f64_vec_scale);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_axpy") || al_equal(xar_case_k, "rt_fbip_f64_vec_axpy")) {
    return al_cons(int64_t{3}, f64_vec_axpy);
  } else if (al_equal(xar_case_k, "rt_b_f32_vec_from_list")) {
    return al_cons(int64_t{1}, f32_vec_from_list);
  } else if (al_equal(xar_case_k, "rt_b_f32_vec_make")) {
    return al_cons(int64_t{2}, f32_vec_make);
  } else if (al_equal(xar_case_k, "rt_b_f64_vec_make")) {
    return al_cons(int64_t{2}, f64_vec_make);
  } else if (al_equal(xar_case_k, "rt_b_f32_vecp")) {
    return al_cons(int64_t{1}, f32_vecp);
  } else if (al_equal(xar_case_k, "rt_b_f32_vec_len")) {
    return al_cons(int64_t{1}, f32_vec_len);
  } else if (al_equal(xar_case_k, "rt_b_f32_vec_ref")) {
    return al_cons(int64_t{2}, f32_vec_ref);
  } else if (al_equal(xar_case_k, "rt_b_f32_vec_set") || al_equal(xar_case_k, "rt_fbip_f32_vec_set")) {
    return al_cons(int64_t{3}, f32_vec_set);
  } else if (al_equal(xar_case_k, "rt_b_f32_vec_sum")) {
    return al_cons(int64_t{1}, f32_vec_sum);
  } else if (al_equal(xar_case_k, "rt_b_f32_vec_dot")) {
    return al_cons(int64_t{2}, f32_vec_dot);
  } else if (al_equal(xar_case_k, "rt_b_f32_vec_add")) {
    return al_cons(int64_t{2}, f32_vec_add);
  } else if (al_equal(xar_case_k, "rt_b_f32_vec_scale")) {
    return al_cons(int64_t{2}, f32_vec_scale);
  } else if (al_equal(xar_case_k, "rt_b_i32_vec_from_list")) {
    return al_cons(int64_t{1}, i32_vec_from_list);
  } else if (al_equal(xar_case_k, "rt_b_i32_vec_make")) {
    return al_cons(int64_t{2}, i32_vec_make);
  } else if (al_equal(xar_case_k, "rt_b_i32_vecp")) {
    return al_cons(int64_t{1}, i32_vecp);
  } else if (al_equal(xar_case_k, "rt_b_i32_vec_len")) {
    return al_cons(int64_t{1}, i32_vec_len);
  } else if (al_equal(xar_case_k, "rt_b_i32_vec_ref")) {
    return al_cons(int64_t{2}, i32_vec_ref);
  } else if (al_equal(xar_case_k, "rt_b_i32_vec_set") || al_equal(xar_case_k, "rt_fbip_i32_vec_set")) {
    return al_cons(int64_t{3}, i32_vec_set);
  } else if (al_equal(xar_case_k, "rt_b_i32_vec_sum")) {
    return al_cons(int64_t{1}, i32_vec_sum);
  } else if (al_equal(xar_case_k, "rt_b_i32_vec_dot")) {
    return al_cons(int64_t{2}, i32_vec_dot);
  } else if (al_equal(xar_case_k, "rt_b_i32_vec_add")) {
    return al_cons(int64_t{2}, i32_vec_add);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_from_list")) {
    return al_cons(int64_t{1}, u8_vec_from_list);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_make")) {
    return al_cons(int64_t{2}, u8_vec_make);
  } else if (al_equal(xar_case_k, "rt_b_u8_vecp")) {
    return al_cons(int64_t{1}, u8_vecp);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_len")) {
    return al_cons(int64_t{1}, u8_vec_len);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_ref")) {
    return al_cons(int64_t{2}, u8_vec_ref);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_set") || al_equal(xar_case_k, "rt_fbip_u8_vec_set")) {
    return al_cons(int64_t{3}, u8_vec_set);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_u16_at")) {
    return al_cons(int64_t{2}, u8_vec_u16_at);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_u32_at")) {
    return al_cons(int64_t{2}, u8_vec_u32_at);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_u56_at")) {
    return al_cons(int64_t{2}, u8_vec_u56_at);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_set_u16") || al_equal(xar_case_k, "rt_fbip_u8_vec_set_u16")) {
    return al_cons(int64_t{3}, u8_vec_set_u16);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_set_u32") || al_equal(xar_case_k, "rt_fbip_u8_vec_set_u32")) {
    return al_cons(int64_t{3}, u8_vec_set_u32);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_set_u56") || al_equal(xar_case_k, "rt_fbip_u8_vec_set_u56")) {
    return al_cons(int64_t{3}, u8_vec_set_u56);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_copy") || al_equal(xar_case_k, "rt_fbip_u8_vec_copy")) {
    return al_cons(int64_t{5}, u8_vec_copy);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_fill") || al_equal(xar_case_k, "rt_fbip_u8_vec_fill")) {
    return al_cons(int64_t{4}, u8_vec_fill);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_eq_range")) {
    return al_cons(int64_t{5}, u8_vec_eq_range);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_sum")) {
    return al_cons(int64_t{1}, u8_vec_sum);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_find")) {
    return al_cons(int64_t{3}, u8_vec_find);
  } else if (al_equal(xar_case_k, "rt_b_slice")) {
    return al_cons(int64_t{3}, slice);
  } else if (al_equal(xar_case_k, "rt_b_slicep")) {
    return al_cons(int64_t{1}, slicep);
  } else if (al_equal(xar_case_k, "rt_b_slice_len")) {
    return al_cons(int64_t{1}, slice_len);
  } else if (al_equal(xar_case_k, "rt_b_slice_ref")) {
    return al_cons(int64_t{2}, slice_ref);
  } else if (al_equal(xar_case_k, "rt_b_slice_to_string")) {
    return al_cons(int64_t{1}, slice_to_string);
  } else if (al_equal(xar_case_k, "rt_b_slice_to_symbol")) {
    return al_cons(int64_t{1}, slice_to_symbol);
  } else if (al_equal(xar_case_k, "rt_b_slice_eq")) {
    return al_cons(int64_t{2}, slice_eq);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_new")) {
    return al_cons(int64_t{1}, strbuf_new);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_len")) {
    return al_cons(int64_t{1}, strbuf_len);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_to_str") || al_equal(xar_case_k, "rt_fbip_strbuf_to_str")) {
    return al_cons(int64_t{1}, strbuf_to_str);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_byte") || al_equal(xar_case_k, "rt_fbip_strbuf_push_byte")) {
    return al_cons(int64_t{2}, strbuf_push_byte_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_str") || al_equal(xar_case_k, "rt_fbip_strbuf_push_str")) {
    return al_cons(int64_t{2}, strbuf_push_str_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_slice") || al_equal(xar_case_k, "rt_fbip_strbuf_push_slice")) {
    return al_cons(int64_t{4}, strbuf_push_slice_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_backref") || al_equal(xar_case_k, "rt_fbip_strbuf_push_backref")) {
    return al_cons(int64_t{3}, strbuf_push_backref_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_i64") || al_equal(xar_case_k, "rt_fbip_strbuf_push_i64")) {
    return al_cons(int64_t{2}, strbuf_push_i64_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_u16") || al_equal(xar_case_k, "rt_fbip_strbuf_push_u16")) {
    return al_cons(int64_t{2}, strbuf_push_u16_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_u32") || al_equal(xar_case_k, "rt_fbip_strbuf_push_u32")) {
    return al_cons(int64_t{2}, strbuf_push_u32_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_u56") || al_equal(xar_case_k, "rt_fbip_strbuf_push_u56")) {
    return al_cons(int64_t{2}, strbuf_push_u56_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_u64") || al_equal(xar_case_k, "rt_fbip_strbuf_push_u64")) {
    return al_cons(int64_t{2}, strbuf_push_u64_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_f64") || al_equal(xar_case_k, "rt_fbip_strbuf_push_f64")) {
    return al_cons(int64_t{2}, strbuf_push_f64_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_push_f32") || al_equal(xar_case_k, "rt_fbip_strbuf_push_f32")) {
    return al_cons(int64_t{2}, strbuf_push_f32_bang);
  } else if (al_equal(xar_case_k, "rt_b_strbuf_clear") || al_equal(xar_case_k, "rt_fbip_strbuf_clear")) {
    return al_cons(int64_t{1}, strbuf_clear_bang);
  } else if (al_equal(xar_case_k, "rt_b_f64_to_bits")) {
    return al_cons(int64_t{1}, f64_to_bits);
  } else if (al_equal(xar_case_k, "rt_b_bits_to_f64")) {
    return al_cons(int64_t{1}, bits_to_f64);
  } else if (al_equal(xar_case_k, "rt_b_i64_popcnt")) {
    return al_cons(int64_t{1}, i64_popcnt);
  } else if (al_equal(xar_case_k, "rt_b_i64_ctz")) {
    return al_cons(int64_t{1}, i64_ctz);
  } else if (al_equal(xar_case_k, "rt_b_i64_clz")) {
    return al_cons(int64_t{1}, i64_clz);
  } else if (al_equal(xar_case_k, "rt_b_crc32_ieee_str")) {
    return al_cons(int64_t{4}, crc32_ieee_str);
  } else if (al_equal(xar_case_k, "rt_b_crc32_ieee_u8_vec")) {
    return al_cons(int64_t{4}, crc32_ieee_u8_vec);
  } else if (al_equal(xar_case_k, "rt_b_adler32_update")) {
    return al_cons(int64_t{4}, adler32_update);
  } else if (al_equal(xar_case_k, "rt_b_adler32_combine")) {
    return al_cons(int64_t{3}, adler32_combine);
  } else {
    return xaire_packed_rt_spec_ext(rname);
  }
}

/// Resolve u64 word-arithmetic, u8-vec blit/copy-str, and sha256-slice runtime entries to host builtins.
// local
[[nodiscard]] AlVal xaire_packed_rt_spec_ext(std::string rname) {
  const auto xar_case_k = rname;
  if (al_equal(xar_case_k, "rt_b_u8_vec_copy_str") || al_equal(xar_case_k, "rt_fbip_u8_vec_copy_str")) {
    return al_cons(int64_t{3}, u8_vec_copy_str);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_copy_str_2d") || al_equal(xar_case_k, "rt_fbip_u8_vec_copy_str_2d")) {
    return al_cons(int64_t{5}, u8_vec_copy_str_2d);
  } else if (al_equal(xar_case_k, "rt_b_u8_vec_blit_2d") || al_equal(xar_case_k, "rt_fbip_u8_vec_blit_2d")) {
    return al_cons(int64_t{8}, u8_vec_blit_2d);
  } else if (al_equal(xar_case_k, "rt_b_bytes_sha256_slice")) {
    return al_cons(int64_t{4}, bytes_sha256_slice);
  } else if (al_equal(xar_case_k, "rt_b_u64")) {
    return al_cons(int64_t{1}, u64);
  } else if (al_equal(xar_case_k, "rt_b_u64_to_i64")) {
    return al_cons(int64_t{1}, u64_to_i64);
  } else if (al_equal(xar_case_k, "rt_b_u64_not")) {
    return al_cons(int64_t{1}, u64_not);
  } else if (al_equal(xar_case_k, "rt_b_u64_bswap")) {
    return al_cons(int64_t{1}, u64_bswap);
  } else if (al_equal(xar_case_k, "rt_b_u64_add")) {
    return al_cons(int64_t{2}, u64_plus_);
  } else if (al_equal(xar_case_k, "rt_b_u64_sub")) {
    return al_cons(int64_t{2}, u64_);
  } else if (al_equal(xar_case_k, "rt_b_u64_mul")) {
    return al_cons(int64_t{2}, u64_star_);
  } else if (al_equal(xar_case_k, "rt_b_u64_mulhi")) {
    return al_cons(int64_t{2}, u64_mulhi);
  } else if (al_equal(xar_case_k, "rt_b_u64_div")) {
    return al_cons(int64_t{2}, u64_div);
  } else if (al_equal(xar_case_k, "rt_b_u64_rem")) {
    return al_cons(int64_t{2}, u64_rem);
  } else if (al_equal(xar_case_k, "rt_b_u64_add_carry")) {
    return al_cons(int64_t{2}, u64_add_carry);
  } else if (al_equal(xar_case_k, "rt_b_u64_sub_borrow")) {
    return al_cons(int64_t{2}, u64_sub_borrow);
  } else if (al_equal(xar_case_k, "rt_b_u64_and")) {
    return al_cons(int64_t{2}, u64_and);
  } else if (al_equal(xar_case_k, "rt_b_u64_or")) {
    return al_cons(int64_t{2}, u64_or);
  } else if (al_equal(xar_case_k, "rt_b_u64_xor")) {
    return al_cons(int64_t{2}, u64_xor);
  } else if (al_equal(xar_case_k, "rt_b_u64_shl")) {
    return al_cons(int64_t{2}, u64_shl);
  } else if (al_equal(xar_case_k, "rt_b_u64_shr")) {
    return al_cons(int64_t{2}, u64_shr);
  } else if (al_equal(xar_case_k, "rt_b_u64_sar")) {
    return al_cons(int64_t{2}, u64_sar);
  } else if (al_equal(xar_case_k, "rt_b_u64_rotl")) {
    return al_cons(int64_t{2}, u64_rotl);
  } else if (al_equal(xar_case_k, "rt_b_u64_rotr")) {
    return al_cons(int64_t{2}, u64_rotr);
  } else if (al_equal(xar_case_k, "rt_b_u64_eq")) {
    return al_cons(int64_t{2}, u64_eq_);
  } else if (al_equal(xar_case_k, "rt_b_u64_lt")) {
    return al_cons(int64_t{2}, u64_lt_);
  } else if (al_equal(xar_case_k, "rt_b_u64_le")) {
    return al_cons(int64_t{2}, u64_lt_x_eq_);
  } else if (al_equal(xar_case_k, "rt_b_u64_gt")) {
    return al_cons(int64_t{2}, u64_gt_);
  } else if (al_equal(xar_case_k, "rt_b_u64_ge")) {
    return al_cons(int64_t{2}, u64_gt_x_eq_);
  } else {
    return nullptr;
  }
}

/// Check arena liveness before reifying a tag-1 heap cell or boxed lane from AIR-L memory.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_packed_deref(AlVal x, XaaeGenSet dgen, XaaeIntMap agen, XaaeMemMap mem) {
  const auto [ok, dv] = xaire_deref_live_href(x, dgen, agen);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else {
    return xaire_deref_mem(dv, dgen, mem);
  }
}

/// Dismantle the VM list spine first (including AIR-L heap pairs); never send VM wrappers to the host builtin.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_packed_list(AlVal xs, XaaeGenSet dgen, XaaeIntMap agen, XaaeMemMap mem, XaaeAnyList acc) {
  const auto [ok, dv] = xaire_packed_deref(xs, dgen, agen, mem);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else if (al_is_null(dv)) {
    return std::make_tuple(true, al_reverse(acc));
  } else if (al_is_pair(dv) && (!al_truthy(xaire_raw_p(dv))) && (!al_truthy(xaire_special_val_p(dv)))) {
    return xaire_packed_list(al_tail(dv), dgen, agen, mem, al_cons(al_head(dv), acc));
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "pair", "Expected pair"));
  }
}

/// Dereference argument values, reifying boxed f64 and preserving any VM arena-lifetime trap.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_packed_args(XaaeAnyList xs, XaaeGenSet dgen, XaaeIntMap agen, XaaeMemMap mem, XaaeAnyList acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(true, al_reverse(acc));
  } else {
    const auto [ok, dv] = xaire_packed_deref(al_head(xs), dgen, agen, mem);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, dv);
    } else {
      return xaire_packed_args(al_tail(xs), dgen, agen, mem, al_cons(dv, acc));
    }
  }
}

/// Recover the native error type name for a virtual value passed to the host as a wrapper.
// local
[[nodiscard]] std::optional<std::string> xaire_virtual_type_name(AlVal v, XaaeMemMap mem) {
  if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-clo")))) {
    return "function";
  } else if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-struct")))) {
    if (al_equal(al_nth(int64_t{1}, v), "vec")) {
      return "vec";
    } else {
      return "struct";
    }
  } else if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-fut"))) ||
    al_truthy(xaire_tag_head_p(v, al_sym("xaire-hamt-fallback")))) {
    return "object";
  } else if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-href")))) {
    const auto xar_case_k = al_nth(int64_t{2}, v);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{1}:
        {
          return "pair";
        }
        case int64_t{2}:
        {
          return "string";
        }
        case int64_t{3}:
        {
          return "symbol";
        }
        case int64_t{4}:
        {
          return "function";
        }
        case int64_t{6}:
        {
          return "integer";
        }
        case int64_t{5}:
        {
          const auto xar_case_k_2 = xaire_href_hdr_kind(al_nth(int64_t{1}, v), mem);
          if (al_is_int(xar_case_k_2)) {
            switch (al_int(xar_case_k_2)) {
              case int64_t{56}:
              {
                return "f64-vec";
              }
              case int64_t{72}:
              {
                return "pid";
              }
              case int64_t{88}:
              {
                return "f32-vec";
              }
              case int64_t{104}:
              {
                return "vec";
              }
              case int64_t{120}:
              case int64_t{152}:
              {
                return "struct";
              }
              case int64_t{136}:
              {
                return "i64-vec";
              }
              case int64_t{168}:
              {
                return "map";
              }
              case int64_t{184}:
              {
                return "i32-vec";
              }
              case int64_t{200}:
              {
                return "slice";
              }
              case int64_t{216}:
              {
                return "f64";
              }
              case int64_t{248}:
              {
                return "u8-vec";
              }
              default: break;
            }
          }
          return "object";
        }
        default: break;
      }
    }
    return "object";
  } else if (al_truthy(else_)) {
    return std::nullopt;
  } else {
    return std::nullopt;
  }
}

/// Run a checked host builtin and translate its native error into a catchable interpreter trap.
// effects: !try
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_packed_apply(std::string rname, auto f, XaaeAnyList args, XaaeArenaStack astk, XaaeMemMap mem) {
  const auto r = al_try([=]() -> AlVal {
    return al_apply(f, args);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    const auto v = al_at_c<1>(r);
    return std::make_tuple(true, al_list(al_if((al_is_null(v) || al_is_sym(v) || al_truthy(xaire_fixnum_p(v))), [&]() { return v; }, [&]() { return xaire_wrap_arena(v, astk); })));
  } else {
    const auto raw = al_at_c<1>(r);
    const auto n = (al_is_str(raw) ? al_len(raw) : int64_t{0});
    const auto msg = al_if(((n > int64_t{0}) && (al_at(raw, al_fx_sub(n, int64_t{1})) == int64_t{10})), [&]() { return al_sub(raw, int64_t{0}, al_fx_sub(n, int64_t{1})); }, [&]() { return raw; });
    const auto kind = [&]() -> AlVal {
      if (al_equal(msg, "Index out of bounds") ||
        (al_is_str(msg) &&
          (al_len(msg) >= int64_t{24}) &&
          al_equal(al_sub(msg, int64_t{0}, int64_t{24}), "Vector size out of range"))) {
        return "bounds";
      } else if (al_equal(msg, "Expected pair")) {
        return "pair";
      } else if (al_equal(msg, "Division by zero")) {
        return "div0";
      } else {
        return "type";
      }
    }();
    const auto bits_op = (al_equal(rname, "rt_b_f64_to_bits") || al_equal(rname, "rt_b_bits_to_f64"));
    const auto strbuf_op = al_or(
      bits_op,
      [&]() -> AlVal {
        return (al_string_eq_at(rname, int64_t{0}, "rt_b_strbuf_") ||
          al_string_eq_at(rname, int64_t{0}, "rt_fbip_strbuf_"));
      }
    );
    const auto prefix = [&]() -> AlVal {
      if (!(al_truthy(strbuf_op) && al_is_str(msg))) {
        return nullptr;
      } else if (al_string_eq_at(msg, int64_t{0}, "strbuf: expected builder, got ")) {
        return "strbuf: expected builder, got ";
      } else if (al_string_eq_at(msg, int64_t{0}, "expected an f64 value, got ") &&
        (al_truthy(bits_op) || al_is_pair(al_tail(args)))) {
        return "expected an f64 value, got ";
      } else if (al_truthy(else_)) {
        return nullptr;
      } else {
        return nullptr;
      }
    }();
    const auto virtual_type = [&]() -> AlVal {
      if (al_is_null(prefix)) {
        return nullptr;
      } else if (al_truthy(bits_op) || al_string_eq_at(prefix, int64_t{0}, "strbuf")) {
        return xaire_virtual_type_name(al_head(args), mem);
      } else if (al_truthy(else_)) {
        return xaire_virtual_type_name(al_head(al_tail(args)), mem);
      } else {
        return nullptr;
      }
    }();
    return std::make_tuple(nullptr, al_list(
      al_sym("trap"),
      kind,
      [&]() -> AlVal {
        if (al_truthy(virtual_type)) {
          return al_cat(prefix, virtual_type, "\n");
        } else if (al_truthy(strbuf_op)) {
          return raw;
        } else if (al_truthy(else_)) {
          return msg;
        } else {
          return nullptr;
        }
      }()
    ));
  }
}

/// Dispatch constructor and accessor calls through the same fallback for AIR-H, AIR-L and builtin closures.
// effects: !try
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_call_packed_rt(std::string rname, auto spec, XaaeAnyList vals, XaaeState st) {
  const auto argc = al_head(spec);
  const auto f = al_tail(spec);
  const auto dgen = xaire_st_dgen(st);
  const auto agen = xaire_st_agen(st);
  const auto mem = xaire_st_mem(st);
  const auto astk = xaire_st_astk(st);
  if (!(xaire_list_len(vals) == argc)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(rname, " expects ", al_str(argc), " args")));
  } else if ((al_len(rname) >= int64_t{10}) &&
    al_equal(al_sub(rname, al_fx_sub(al_len(rname), int64_t{10}), al_len(rname)), "_from_list")) {
    const auto [ok, xs] = xaire_packed_list(al_head(vals), dgen, agen, mem, nullptr);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, xs);
    } else {
      const auto [ok2, elems] = xaire_packed_args(xs, dgen, agen, mem, nullptr);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, elems);
      } else {
        return xaire_packed_apply(rname, f, al_list(elems), astk, mem);
      }
    }
  } else {
    const auto [ok, args] = xaire_packed_args(vals, dgen, agen, mem, nullptr);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, args);
    } else {
      return xaire_packed_apply(rname, f, args, astk, mem);
    }
  }
}

/// Recognize the same byte primitives from a direct runtime call or a first-class builtin closure.
[[nodiscard]] AlVal xaire_byte_op(std::string key) {
  const auto xar_case_k = key;
  if (al_equal(xar_case_k, "bytes-byte") || al_equal(xar_case_k, "rt_b_bytes_byte")) {
    return sexp("rt_b_bytes_byte", int64_t{1}, al_sym("byte"));
  } else if (al_equal(xar_case_k, "bytes-u32") || al_equal(xar_case_k, "rt_b_bytes_u32")) {
    return sexp("rt_b_bytes_u32", int64_t{1}, al_sym("u32"));
  } else if (al_equal(xar_case_k, "bytes-u64") || al_equal(xar_case_k, "rt_b_bytes_u64")) {
    return sexp("rt_b_bytes_u64", int64_t{1}, al_sym("u64"));
  } else if (al_equal(xar_case_k, "bytes-concat") || al_equal(xar_case_k, "rt_b_bytes_concat")) {
    return sexp("rt_b_bytes_concat", int64_t{1}, al_sym("concat"));
  } else if (al_equal(xar_case_k, "bytes-u32-at") || al_equal(xar_case_k, "rt_b_bytes_u32_at")) {
    return sexp("rt_b_bytes_u32_at", int64_t{2}, al_sym("u32-at"), int64_t{4});
  } else if (al_equal(xar_case_k, "bytes-u16-at") || al_equal(xar_case_k, "rt_b_bytes_u16_at")) {
    return sexp("rt_b_bytes_u16_at", int64_t{2}, al_sym("u16-at"), int64_t{2});
  } else if (al_equal(xar_case_k, "bytes-u56-at") || al_equal(xar_case_k, "rt_b_bytes_u56_at")) {
    return sexp("rt_b_bytes_u56_at", int64_t{2}, al_sym("u56-at"), int64_t{7});
  } else if (al_equal(xar_case_k, "bytes-u16be-at") || al_equal(xar_case_k, "rt_b_bytes_u16be_at")) {
    return sexp("rt_b_bytes_u16be_at", int64_t{2}, al_sym("u16be-at"), int64_t{2});
  } else if (al_equal(xar_case_k, "bytes-u32be-at") || al_equal(xar_case_k, "rt_b_bytes_u32be_at")) {
    return sexp("rt_b_bytes_u32be_at", int64_t{2}, al_sym("u32be-at"), int64_t{4});
  } else if (al_equal(xar_case_k, "bytes-f64-at") || al_equal(xar_case_k, "rt_b_bytes_f64_at")) {
    return sexp("rt_b_bytes_f64_at", int64_t{2}, al_sym("f64-at"), int64_t{8});
  } else if (al_equal(xar_case_k, "bytes-f32-at") || al_equal(xar_case_k, "rt_b_bytes_f32_at")) {
    return sexp("rt_b_bytes_f32_at", int64_t{2}, al_sym("f32-at"), int64_t{4});
  } else if (al_equal(xar_case_k, "bytes-f64be-at") || al_equal(xar_case_k, "rt_b_bytes_f64be_at")) {
    return sexp("rt_b_bytes_f64be_at", int64_t{2}, al_sym("f64be-at"), int64_t{8});
  } else if (al_equal(xar_case_k, "bytes-u64-at") || al_equal(xar_case_k, "rt_b_bytes_u64_at")) {
    return sexp("rt_b_bytes_u64_at", int64_t{2}, al_sym("u64-at"), int64_t{8});
  } else if (al_equal(xar_case_k, "bytes-i64-at") || al_equal(xar_case_k, "rt_b_bytes_i64_at")) {
    return sexp("rt_b_bytes_i64_at", int64_t{2}, al_sym("i64-at"), int64_t{8});
  } else if (al_equal(xar_case_k, "bytes-patch-u32") || al_equal(xar_case_k, "rt_b_bytes_patch_u32")) {
    return sexp("rt_b_bytes_patch_u32", int64_t{3}, al_sym("patch"), int64_t{4});
  } else if (al_equal(xar_case_k, "bytes-skip-ws") || al_equal(xar_case_k, "rt_b_bytes_skip_ws")) {
    return sexp("rt_b_bytes_skip_ws", int64_t{2}, al_sym("ws"));
  } else if (al_equal(xar_case_k, "bytes-scan-atom") || al_equal(xar_case_k, "rt_b_bytes_scan_atom")) {
    return sexp("rt_b_bytes_scan_atom", int64_t{2}, al_sym("atom"));
  } else if (al_equal(xar_case_k, "bytes-find-byte") || al_equal(xar_case_k, "rt_b_bytes_find_byte")) {
    return sexp("rt_b_bytes_find_byte", int64_t{3}, al_sym("find"));
  } else if (al_equal(xar_case_k, "bytes-find-non-ascii") || al_equal(xar_case_k, "rt_b_bytes_find_non_ascii")) {
    return sexp("rt_b_bytes_find_non_ascii", int64_t{2}, al_sym("non-ascii"));
  } else if (al_equal(xar_case_k, "bytes-find-html-special") || al_equal(xar_case_k, "rt_b_bytes_find_html_special")) {
    return sexp("rt_b_bytes_find_html_special", int64_t{2}, al_sym("html"));
  } else if (al_equal(xar_case_k, "bytes-find-byte-in") || al_equal(xar_case_k, "rt_b_bytes_find_byte_in")) {
    return sexp("rt_b_bytes_find_byte_in", int64_t{4}, al_sym("find-in"));
  } else if (al_equal(xar_case_k, "bytes-find-json-special") || al_equal(xar_case_k, "rt_b_bytes_find_json_special")) {
    return sexp("rt_b_bytes_find_json_special", int64_t{3}, al_sym("special"));
  } else if (al_equal(xar_case_k, "bytes-skip-json-ws") || al_equal(xar_case_k, "rt_b_bytes_skip_json_ws")) {
    return sexp("rt_b_bytes_skip_json_ws", int64_t{3}, al_sym("json-ws"));
  } else if (al_equal(xar_case_k, "bytes-write-file") || al_equal(xar_case_k, "rt_b_bytes_write_file")) {
    return sexp("rt_b_bytes_write_file", int64_t{3}, al_sym("write"));
  } else if (al_equal(xar_case_k, "bytes-xxh32") || al_equal(xar_case_k, "rt_b_bytes_xxh32")) {
    return sexp("rt_b_bytes_xxh32", int64_t{4}, al_sym("xxh32"));
  } else if (al_equal(xar_case_k, "bytes-xxh64") || al_equal(xar_case_k, "rt_b_bytes_xxh64")) {
    return sexp("rt_b_bytes_xxh64", int64_t{4}, al_sym("xxh64"));
  } else if (al_equal(xar_case_k, "bytes-xxh64-low") || al_equal(xar_case_k, "rt_b_bytes_xxh64_low")) {
    return sexp("rt_b_bytes_xxh64_low", int64_t{4}, al_sym("xxh64-low"));
  } else {
    return nullptr;
  }
}

/// Interpret the range hashes like the native rt_w1d_xxh_entry: a string ("Expected string"), then three exact
/// integers ("Expected integer"), then 0 <= start <= end <= (len s); the host builtin hashes the range and a BigInt
/// XXH64 is arena-wrapped like every interpreted allocation.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_byte_xxh(AlSym op, XaaeAnyList args, XaaeGenSet dgen, XaaeArenaStack astk, XaaeMemMap mem) {
  const auto [ok_s, s] = xaire_deref_mem(al_nth(int64_t{0}, args), dgen, mem);
  const auto [ok_a, a] = xaire_deref_mem(al_nth(int64_t{1}, args), dgen, mem);
  const auto [ok_b, b] = xaire_deref_mem(al_nth(int64_t{2}, args), dgen, mem);
  const auto [ok_k, k] = xaire_deref_mem(al_nth(int64_t{3}, args), dgen, mem);
  if (al_is_null(ok_s)) {
    return std::make_tuple(nullptr, s);
  } else if (al_is_null(ok_a)) {
    return std::make_tuple(nullptr, a);
  } else if (al_is_null(ok_b)) {
    return std::make_tuple(nullptr, b);
  } else if (al_is_null(ok_k)) {
    return std::make_tuple(nullptr, k);
  } else if (!al_is_str(s)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected string"));
  } else if (!(al_truthy(integerp(a)) && al_truthy(integerp(b)) && al_truthy(integerp(k)))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected integer"));
  } else if ((!al_truthy(fixnump(a))) ||
    (!al_truthy(fixnump(b))) ||
    (a < int64_t{0}) ||
    (b < a) ||
    (b > al_len(s))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "bounds", "Index out of bounds"));
  } else {
    const auto h = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("xxh32"))) {
        return bytes_xxh32(s, a, b, k);
      } else if (al_equal(xar_case_k, al_sym("xxh64"))) {
        return bytes_xxh64(s, a, b, k);
      } else {
        return bytes_xxh64_low(s, a, b, k);
      }
    }();
    return std::make_tuple(true, al_list(al_if(al_truthy(fixnump(h)), [&]() { return h; }, [&]() { return xaire_wrap_arena(h, astk); })));
  }
}

/// Resolve the interpreted cons spine and each arena-wrapped string before concatenating.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_byte_concat(AlVal xs, XaaeGenSet dgen, XaaeMemMap mem, XaaeStrList acc) {
  const auto [ok, rest] = xaire_deref_mem(xs, dgen, mem);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, rest);
  } else if (al_is_null(rest)) {
    return std::make_tuple(true, al_bytes_concat(al_reverse(acc)));
  } else if ((!al_is_pair(rest)) ||
    al_truthy(xaire_raw_p(rest)) ||
    al_truthy(xaire_special_val_p(rest))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected pair"));
  } else {
    const auto [ok_item, item] = xaire_deref_mem(al_head(rest), dgen, mem);
    if (al_is_null(ok_item)) {
      return std::make_tuple(nullptr, item);
    } else if (!al_is_str(item)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected string"));
    } else {
      return xaire_byte_concat(al_tail(rest), dgen, mem, al_cons(item, acc));
    }
  }
}

/// Distinguish reader/patch range checks from scanner offsets (which clamp in the native primitive).
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_byte_indexed(AlSym op, AlVal width, std::string text, XaaeAnyList args, XaaeGenSet dgen, XaaeArenaStack astk, XaaeMemMap mem) {
  const auto [ok, i] = xaire_deref_mem(al_head(args), dgen, mem);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, i);
  } else if ((!al_truthy(xaire_fixnum_p(i))) ||
    (al_truthy(width) && ((i < int64_t{0}) || ((i + width) > al_len(text))))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "bounds", "Index out of bounds"));
  } else if (al_eq(op, al_sym("ws"))) {
    return std::make_tuple(true, al_list(al_bytes_skip_ws(text, i)));
  } else if (al_eq(op, al_sym("atom"))) {
    return std::make_tuple(true, al_list(al_bytes_scan_atom(text, i)));
  } else if (al_eq(op, al_sym("html"))) {
    return std::make_tuple(true, al_list(bytes_find_html_special(text, i)));
  } else if (al_eq(op, al_sym("non-ascii"))) {
    if ((i < int64_t{0}) || (i > al_len(text))) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "bounds", "Index out of bounds"));
    } else {
      return std::make_tuple(true, al_list(bytes_find_non_ascii(text, i)));
    }
  } else if (al_eq(op, al_sym("patch"))) {
    const auto [ok_value, n] = xaire_deref_mem(al_head(al_tail(args)), dgen, mem);
    if (al_is_null(ok_value)) {
      return std::make_tuple(nullptr, n);
    } else if (!al_is_int(n)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected integer"));
    } else {
      return std::make_tuple(true, al_list(xaire_wrap_arena(bytes_patch_u32(text, i, al_mod(n, int64_t{4294967296LL})), astk)));
    }
  } else if (al_eq(op, al_sym("find-in")) ||
    al_eq(op, al_sym("special")) ||
    al_eq(op, al_sym("json-ws"))) {
    const auto [ok_end, end] = xaire_deref_mem(al_head(al_tail(args)), dgen, mem);
    if (al_is_null(ok_end)) {
      return std::make_tuple(nullptr, end);
    } else if (!al_truthy(xaire_fixnum_p(end))) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "bounds", "Index out of bounds"));
    } else if (al_eq(op, al_sym("special"))) {
      return std::make_tuple(true, al_list(bytes_find_json_special(text, i, end)));
    } else if (al_eq(op, al_sym("json-ws"))) {
      return std::make_tuple(true, al_list(bytes_skip_json_ws(text, i, end)));
    } else {
      const auto [ok_byte, n] = xaire_deref_mem(al_nth(int64_t{2}, args), dgen, mem);
      if (al_is_null(ok_byte)) {
        return std::make_tuple(nullptr, n);
      } else if (!al_truthy(xaire_fixnum_p(n))) {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "bounds", "Index out of bounds"));
      } else {
        return std::make_tuple(true, al_list(bytes_find_byte_in(text, i, end, n)));
      }
    }
  } else if (al_eq(op, al_sym("find"))) {
    const auto [ok_byte, n] = xaire_deref_mem(al_head(al_tail(args)), dgen, mem);
    if (al_is_null(ok_byte)) {
      return std::make_tuple(nullptr, n);
    } else if (!al_truthy(xaire_fixnum_p(n))) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "bounds", "Index out of bounds"));
    } else {
      return std::make_tuple(true, al_list(al_bytes_find_byte(text, i, n)));
    }
  } else {
    const auto n = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("u32-at"))) {
        return al_bytes_u32_at(text, i);
      } else if (al_equal(xar_case_k, al_sym("u64-at"))) {
        return bytes_u64_at(text, i);
      } else if (al_equal(xar_case_k, al_sym("u16-at"))) {
        return bytes_u16_at(text, i);
      } else if (al_equal(xar_case_k, al_sym("u56-at"))) {
        return bytes_u56_at(text, i);
      } else if (al_equal(xar_case_k, al_sym("u16be-at"))) {
        return bytes_u16be_at(text, i);
      } else if (al_equal(xar_case_k, al_sym("u32be-at"))) {
        return bytes_u32be_at(text, i);
      } else if (al_equal(xar_case_k, al_sym("f64-at"))) {
        return bytes_f64_at(text, i);
      } else if (al_equal(xar_case_k, al_sym("f32-at"))) {
        return bytes_f32_at(text, i);
      } else if (al_equal(xar_case_k, al_sym("f64be-at"))) {
        return bytes_f64be_at(text, i);
      } else {
        return bytes_i64_at(text, i);
      }
    }();
    return std::make_tuple(true, al_list(al_if(al_truthy(xaire_fixnum_p(n)), [&]() { return n; }, [&]() { return xaire_wrap_arena(n, astk); })));
  }
}

/// Interpret pure binary primitives without bypassing the interpreter's ban on host filesystem writes.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_call_byte_op(XaaeAnyList spec, XaaeAnyList args, XaaeState st) {
  const auto rname = al_head(spec);
  const auto arity = al_nth(int64_t{1}, spec);
  const auto op = al_nth(int64_t{2}, spec);
  const auto dgen = xaire_st_dgen(st);
  const auto mem = xaire_st_mem(st);
  const auto astk = xaire_st_astk(st);
  if (!(xaire_list_len(args) == arity)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(rname, " expects ", al_str(arity), " args")));
  } else if (al_eq(op, al_sym("write"))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "cap", "bytes-write-file not permitted in interpreter"));
  } else if (al_eq(op, al_sym("concat"))) {
    const auto [ok, text] = xaire_byte_concat(al_head(args), dgen, mem, nullptr);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, text);
    } else {
      return std::make_tuple(true, al_list(xaire_wrap_arena(text, astk)));
    }
  } else if (al_eq(op, al_sym("xxh32")) || al_eq(op, al_sym("xxh64")) || al_eq(op, al_sym("xxh64-low"))) {
    return xaire_byte_xxh(op, args, dgen, astk, mem);
  } else if (al_eq(op, al_sym("find-in"))) {
    const auto [ok_byte, n] = xaire_deref_mem(al_nth(int64_t{3}, args), dgen, mem);
    if (al_is_null(ok_byte)) {
      return std::make_tuple(nullptr, n);
    } else if (!al_truthy(xaire_fixnum_p(n))) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "bounds", "Index out of bounds"));
    } else {
      const auto [ok, v] = xaire_deref_mem(al_head(args), dgen, mem);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, v);
      } else if (!al_is_str(v)) {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected string"));
      } else {
        return xaire_byte_indexed(op, al_nth(int64_t{3}, spec), v, al_tail(args), dgen, astk, mem);
      }
    }
  } else {
    const auto [ok, v] = xaire_deref_mem(al_head(args), dgen, mem);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, v);
    } else if (arity == int64_t{1}) {
      if (!al_is_int(v)) {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected integer"));
      } else {
        const auto text = [&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_equal(xar_case_k, al_sym("byte"))) {
            return al_bytes_byte(al_mod(v, int64_t{256}));
          } else if (al_equal(xar_case_k, al_sym("u32"))) {
            return al_bytes_u32(al_mod(v, int64_t{4294967296LL}));
          } else {
            return al_bytes_u64(al_mod(v, al_big_int("18446744073709551616")));
          }
        }();
        return std::make_tuple(true, al_list(al_if(al_eq(op, al_sym("byte")), [&]() { return text; }, [&]() { return xaire_wrap_arena(text, astk); })));
      }
    } else if (!al_is_str(v)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected string"));
    } else {
      return xaire_byte_indexed(op, al_nth(int64_t{3}, spec), v, al_tail(args), dgen, astk, mem);
    }
  }
}

/// Reads a runtime operand without following references past the lifetime of their arena.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_deref_live_href(AlVal v, XaaeGenSet dgen, XaaeIntMap agen) {
  const auto [ok, dv] = xaire_deref(v, dgen);
  if (al_truthy(ok) && al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href")))) {
    const auto [okl, res] = xaire_check_addr_live(al_nth(int64_t{1}, dv), dgen, agen);
    if (al_truthy(okl)) {
      return std::make_tuple(true, dv);
    } else {
      return std::make_tuple(nullptr, res);
    }
  } else {
    return std::make_tuple(ok, dv);
  }
}

/// Recognizes a user pair after shallow dereferencing (including AIR-L heap cons cells).
[[nodiscard]] bool xaire_rt_pair_p(AlVal v) {
  return (al_is_pair(v) && (!al_truthy(xaire_raw_p(v))) && (!al_truthy(xaire_special_val_p(v))));
}

/// Checks for a byte match using boxed source arguments and the public runtime errors.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_string_eq_at(XaaeAnyList vals, XaaeGenSet dgen, XaaeMemMap mem) {
  if (!(xaire_list_len(vals) == int64_t{3})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_string_eq_at expects 3 args"));
  } else {
    const auto [ok1, s] = xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem);
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, s);
    } else {
      const auto [ok2, i] = xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, i);
      } else {
        const auto [ok3, pat] = xaire_deref_mem(al_nth(int64_t{2}, vals), dgen, mem);
        if (al_is_null(ok3)) {
          return std::make_tuple(nullptr, pat);
        } else if ((!al_is_str(s)) || (!al_is_str(pat))) {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected string\n"));
        } else if (!al_is_int(i)) {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected integer\n"));
        } else {
          return std::make_tuple(true, al_list(
            al_and(
              xaire_fixnum_p(i),
              [&]() -> AlVal {
                return ((i >= int64_t{0}) && al_string_eq_at(s, i, pat));
              }
            )
          ));
        }
      }
    }
  }
}

/// Validates each cons cell and string independently, retaining the original first element for singleton joins.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_join_loop(auto xs, std::string sep, XaaeGenSet dgen, XaaeMemMap mem, XaaeArenaStack astk, auto first, XaaeStrList rev) {
  const auto [ok, v] = xaire_deref_mem(xs, dgen, mem);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, v);
  } else if (al_is_null(v)) {
    return std::make_tuple(true, al_list(
      [&]() -> AlVal {
        if (al_is_null(rev)) {
          return "";
        } else if (al_is_null(al_tail(rev))) {
          return first;
        } else {
          return xaire_wrap_arena(al_string_join(al_reverse(rev), sep), astk);
        }
      }()
    ));
  } else if (!xaire_rt_pair_p(v)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected pair\n"));
  } else {
    const auto [oks, s] = xaire_deref(al_head(v), dgen);
    if (al_is_null(oks)) {
      return std::make_tuple(nullptr, s);
    } else if (!al_is_str(s)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected string\n"));
    } else {
      return xaire_rt_join_loop(
        al_tail(v),
        sep,
        dgen,
        mem,
        astk,
        al_if(al_is_null(rev), [&]() { return al_head(v); }, [&]() { return first; }),
        al_cons(s, rev)
      );
    }
  }
}

/// Validates separator and list elements for `rt_b_string_join` (both direct calls and closures).
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_string_join(XaaeAnyList vals, XaaeGenSet dgen, XaaeMemMap mem, XaaeArenaStack astk) {
  if (!(xaire_list_len(vals) == int64_t{2})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_string_join expects 2 args"));
  } else {
    const auto [ok, sep] = xaire_deref(al_nth(int64_t{1}, vals), dgen);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, sep);
    } else if (!al_is_str(sep)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected string\n"));
    } else {
      return xaire_rt_join_loop(al_head(vals), sep, dgen, mem, astk, nullptr, nullptr);
    }
  }
}

/// Dispatches boxed sequence operations (`len`, `at`, `elt`), delegating packed vectors and slices to `xaire-call-packed-rt`.
// effects: !try
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_sequence(std::string rname, XaaeAnyList vals, XaaeGenSet dgen, XaaeMemMap mem, XaaeState st) {
  const auto len_p = al_equal(rname, "rt_b_len");
  const auto elt_p = al_equal(rname, "rt_b_elt");
  const auto n = (al_truthy(len_p) ? int64_t{1} : int64_t{2});
  if (!(xaire_list_len(vals) == n)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(rname, " expects ", al_str(n), " args")));
  } else {
    const auto [ok, v] = xaire_deref_live_href(al_head(vals), dgen, xaire_st_agen(st));
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, v);
    } else {
      const auto href = xaire_tag_head_p(v, al_sym("xaire-href"));
      const auto addr = al_if(al_truthy(href), [&]() { return al_nth(int64_t{1}, v); }, [&]() { return int64_t{0}; });
      const auto hk = al_if((al_truthy(href) && (al_nth(int64_t{2}, v) == int64_t{5}) && (!al_is_null(mem))), [&]() { return xaire_href_hdr_kind(addr, mem); }, [&]() { return nullptr; });
      const auto hkm = al_if(al_is_int(hk), [&]() { return hk; }, [&]() { return int64_t{-1}; });
      const auto vec_like = al_or(
        al_is_vec(v),
        [&]() -> AlVal {
          return al_or(
            xaire_tag_head_p(v, al_sym("xaire-struct")),
            [&]() -> AlVal {
              return ((hkm == int64_t{104}) || (hkm == int64_t{120}) || (hkm == int64_t{152}));
            }
          );
        }
      );
      const auto list_like = al_or(
        al_is_null(v),
        [&]() -> AlVal {
          return al_or(
            xaire_rt_pair_p(v),
            [&]() -> AlVal {
              return al_and(href, [&]() -> AlVal { return (al_nth(int64_t{2}, v) == int64_t{1}); });
            }
          );
        }
      );
      if (al_truthy(len_p)) {
        if (al_is_str(v)) {
          return std::make_tuple(true, al_list(al_len(v)));
        } else if (al_truthy(slicep(v))) {
          return std::make_tuple(true, al_list(al_len(v)));
        } else if (al_is_map(v)) {
          return std::make_tuple(true, al_list(xaire_map_count(v)));
        } else if (hkm == int64_t{168}) {
          return xaire_call_rt("rt_b_map_len", vals, st);
        } else if ((hkm == int64_t{56}) ||
          (hkm == int64_t{88}) ||
          (hkm == int64_t{136}) ||
          (hkm == int64_t{184}) ||
          (hkm == int64_t{248})) {
          return std::make_tuple(true, al_list(xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"))));
        } else if (hkm == int64_t{200}) {
          return std::make_tuple(true, al_list(xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{24}), "i64"))));
        } else if (al_is_vec(v)) {
          return std::make_tuple(true, al_list(al_len(v)));
        } else if (al_is_vec(v)) {
          return std::make_tuple(true, al_list(al_len(v)));
        } else if (al_is_vec(v)) {
          return std::make_tuple(true, al_list(al_len(v)));
        } else if (al_is_vec(v)) {
          return std::make_tuple(true, al_list(al_len(v)));
        } else if (al_is_vec(v)) {
          return std::make_tuple(true, al_list(al_len(v)));
        } else if (al_truthy(vec_like)) {
          return xaire_call_rt("rt_b_vec_len", vals, st);
        } else if (al_truthy(list_like)) {
          return xaire_rt_list_length(v, dgen, mem, int64_t{0});
        } else {
          return std::make_tuple(nullptr, al_list(
            al_sym("trap"),
            "type",
            al_cat("len expects str, vec, map, slice, or list, got ", xaire_rt_type_name(v, mem), "\n")
          ));
        }
      } else if (al_is_str(v)) {
        return xaire_call_rt((al_truthy(elt_p) ? "rt_b_string_ref" : "rt_b_char_code_at"), vals, st);
      } else if (al_truthy(vec_like)) {
        return xaire_call_rt("rt_b_vec_ref", vals, st);
      } else if ((!al_truthy(elt_p)) && al_truthy(slicep(v))) {
        return xaire_call_rt("rt_b_slice_ref", vals, st);
      } else if ((!al_truthy(elt_p)) && al_is_vec(v)) {
        return xaire_call_rt("rt_b_i64_vec_ref", vals, st);
      } else if ((!al_truthy(elt_p)) && al_is_vec(v)) {
        return xaire_call_rt("rt_b_f64_vec_ref", vals, st);
      } else if ((!al_truthy(elt_p)) && al_is_vec(v)) {
        return xaire_call_rt("rt_b_f32_vec_ref", vals, st);
      } else if ((!al_truthy(elt_p)) && al_is_vec(v)) {
        return xaire_call_rt("rt_b_i32_vec_ref", vals, st);
      } else if ((!al_truthy(elt_p)) && al_is_vec(v)) {
        return xaire_call_rt("rt_b_u8_vec_ref", vals, st);
      } else if (al_truthy(list_like) || al_truthy(elt_p)) {
        return xaire_call_rt("rt_b_nth", al_list(al_nth(int64_t{1}, vals), v), st);
      } else {
        return std::make_tuple(nullptr, al_list(
          al_sym("trap"),
          "type",
          al_cat("at expects str, list, vec, typed vec, or slice, got ", xaire_rt_type_name(v, mem), "\n")
        ));
      }
    }
  }
}

/// Names boxed values (including AIR-L heap f64, BigInt, and map hrefs) in polymorphic collection diagnostics.
[[nodiscard]] std::string xaire_rt_type_name(AlVal v, XaaeMemMap mem) {
  if (al_is_int(v)) {
    return "integer";
  } else if (al_is_f64(v)) {
    return "f64";
  } else if (al_is_sym(v)) {
    return "symbol";
  } else if (al_is_map(v)) {
    return "map";
  } else if (al_truthy(strbufp(v))) {
    return "strbuf";
  } else if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-clo")))) {
    return "function";
  } else if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-href")))) {
    const auto tg = al_nth(int64_t{2}, v);
    if (tg == int64_t{6}) {
      return "integer";
    } else if (tg == int64_t{4}) {
      return "function";
    } else if ((tg == int64_t{5}) && (!al_is_null(mem))) {
      const auto hk = xaire_href_hdr_kind(al_nth(int64_t{1}, v), mem);
      if (al_equal(hk, int64_t{216})) {
        return "f64";
      } else if (al_equal(hk, int64_t{168})) {
        return "map";
      } else if (al_equal(hk, int64_t{208})) {
        return "strbuf";
      } else {
        return "object";
      }
    } else {
      return "object";
    }
  } else {
    return "object";
  }
}

/// Reads either field without losing access to virtual heap-backed pairs.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_pair_field(auto v, bool car_p, XaaeGenSet dgen, XaaeMemMap mem) {
  const auto [ok, p] = xaire_deref_mem(v, dgen, mem);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, p);
  } else if (al_is_null(p)) {
    return std::make_tuple(true, nullptr);
  } else if (!xaire_rt_pair_p(p)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected pair\n"));
  } else {
    return std::make_tuple(true, al_if(car_p, [&]() { return al_head(p); }, [&]() { return al_tail(p); }));
  }
}

/// Implements pair accessors for both runtime calls and first-class closures.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_accessor(std::string rname, XaaeAnyList vals, XaaeGenSet dgen, XaaeMemMap mem) {
  if (!(xaire_list_len(vals) == int64_t{1})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(rname, " expects 1 arg")));
  } else {
    const auto [ok, v] = xaire_rt_pair_field(
      al_head(vals),
      (al_equal(rname, "rt_b_car") ||
        al_equal(rname, "rt_b_caar") ||
        al_equal(rname, "rt_b_cdar")),
      dgen,
      mem
    );
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, v);
    } else if (al_equal(rname, "rt_b_car") || al_equal(rname, "rt_b_cdr")) {
      return std::make_tuple(true, al_list(v));
    } else {
      const auto [ok2, w] = xaire_rt_pair_field(
        v,
        (al_equal(rname, "rt_b_caar") || al_equal(rname, "rt_b_cadr")),
        dgen,
        mem
      );
      if (al_truthy(ok2)) {
        return std::make_tuple(true, al_list(w));
      } else {
        return std::make_tuple(nullptr, w);
      }
    }
  }
}

/// Finds a member tail or association entry without copying it, preserving object identity.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_list_search(auto needle, auto xs, bool assoc_p, XaaeGenSet dgen, XaaeMemMap mem) {
  const auto [ok, v] = xaire_deref_mem(xs, dgen, mem);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, v);
  } else if (!xaire_rt_pair_p(v)) {
    return std::make_tuple(true, al_list(nullptr));
  } else {
    const auto [oke, entry] = [&]() -> std::tuple<AlVal, AlVal> {
      if (assoc_p) {
        return xaire_deref_mem(al_head(v), dgen, mem);
      } else {
        return std::make_tuple(true, nullptr);
      }
    }();
    if (al_is_null(oke)) {
      return std::make_tuple(nullptr, entry);
    } else if (assoc_p && (!xaire_rt_pair_p(entry))) {
      return xaire_rt_list_search(needle, al_tail(v), assoc_p, dgen, mem);
    } else {
      const auto [okm, hit] = xaire_deep_equal_wl(
        al_list(al_cons(needle, al_if(assoc_p, [&]() { return al_head(entry); }, [&]() { return al_head(v); }))),
        dgen,
        mem
      );
      if (al_is_null(okm)) {
        return std::make_tuple(nullptr, hit);
      } else if (al_truthy(hit)) {
        return std::make_tuple(true, al_list(al_if(assoc_p, [&]() { return al_head(v); }, [&]() { return xs; })));
      } else {
        return xaire_rt_list_search(needle, al_tail(v), assoc_p, dgen, mem);
      }
    }
  }
}

/// Moves a reversed prefix onto an arbitrary (possibly dotted) list tail.
[[nodiscard]] AlVal xaire_rt_append_prefix(XaaeAnyList rev, auto tail) {
  if (al_is_null(rev)) {
    return tail;
  } else {
    return xaire_rt_append_prefix(al_tail(rev), al_cons(al_head(rev), tail));
  }
}

/// Copies the cons prefixes of each argument except the final tail, which may be any value.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_append_loop(auto cur, XaaeAnyList rest, XaaeAnyList rev, XaaeGenSet dgen, XaaeMemMap mem, XaaeArenaStack astk) {
  if (al_is_null(rest)) {
    return std::make_tuple(true, al_list(al_if(al_is_null(rev), [&]() { return cur; }, [&]() { return xaire_wrap_arena(xaire_rt_append_prefix(rev, cur), astk); })));
  } else {
    const auto [ok, v] = xaire_deref_mem(cur, dgen, mem);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, v);
    } else if (xaire_rt_pair_p(v)) {
      return xaire_rt_append_loop(al_tail(v), rest, al_cons(al_head(v), rev), dgen, mem, astk);
    } else {
      return xaire_rt_append_loop(al_head(rest), al_tail(rest), rev, dgen, mem, astk);
    }
  }
}

/// Applies the pure collection calls whose result can be represented as a host map or list.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_map_op(std::string rname, XaaeAnyList vals, XaaeGenSet dgen, XaaeIntMap agen, XaaeMemMap mem, XaaeArenaStack astk) {
  const auto keys_p = al_equal(rname, "rt_b_map_keys");
  const auto pairs_p = al_equal(rname, "rt_b_map_from_pairs");
  const auto merge_p = al_equal(rname, "rt_b_map_merge");
  const auto n = ((al_truthy(keys_p) || al_truthy(pairs_p)) ? int64_t{1} : int64_t{2});
  if (!(xaire_list_len(vals) == n)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(rname, " expects ", al_str(n), " args")));
  } else if (al_truthy(pairs_p)) {
    return xaire_rt_map_pairs(al_head(vals), AlMap{}, dgen, agen, mem, astk);
  } else {
    const auto [ok, m] = xaire_deref_mem(al_head(vals), dgen, mem);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, m);
    } else if (!al_is_map(m)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected map\n"));
    } else if (al_truthy(keys_p)) {
      return std::make_tuple(true, al_list(xaire_wrap_arena(xaire_map_orig_keys(m), astk)));
    } else {
      const auto [ok2, k] = xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, k);
      } else if (al_truthy(merge_p)) {
        if (!al_is_map(k)) {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected map\n"));
        } else {
          return std::make_tuple(true, al_list(xaire_wrap_arena(xaire_map_merge(m, k), astk)));
        }
      } else {
        const auto [ok3, err] = xaire_check_no_dead_wl(al_list(al_nth(int64_t{1}, vals)), dgen, agen);
        if (al_truthy(ok3)) {
          return std::make_tuple(true, al_list(xaire_wrap_arena(al_del(m, xaire_map_key(k, mem)), astk)));
        } else {
          return std::make_tuple(nullptr, err);
        }
      }
    }
  }
}

/// Builds the map in source order so the last occurrence of each key wins.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_map_pairs(auto xs, XaaeAnyMap m, XaaeGenSet dgen, XaaeIntMap agen, XaaeMemMap mem, XaaeArenaStack astk) {
  const auto [ok, v] = xaire_deref_mem(xs, dgen, mem);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, v);
  } else if (!xaire_rt_pair_p(v)) {
    return std::make_tuple(true, al_list(xaire_wrap_arena(m, astk)));
  } else {
    const auto [oke, entry] = xaire_deref_mem(al_head(v), dgen, mem);
    if (al_is_null(oke)) {
      return std::make_tuple(nullptr, entry);
    } else if (!xaire_rt_pair_p(entry)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected pair\n"));
    } else {
      const auto [okc, err] = xaire_check_no_dead_wl(al_list(al_head(entry)), dgen, agen);
      if (al_is_null(okc)) {
        return std::make_tuple(nullptr, err);
      } else {
        const auto [okk, key] = xaire_deref_mem(al_head(entry), dgen, mem);
        if (al_truthy(okk)) {
          return xaire_rt_map_pairs(
            al_tail(v),
            xaire_map_put_key(m, key, al_tail(entry), mem),
            dgen,
            agen,
            mem,
            astk
          );
        } else {
          return std::make_tuple(nullptr, key);
        }
      }
    }
  }
}

/// Host closure sentinel substituted for VM closures during format-sexp/format-program so nested functions print as #<fn>.
[[nodiscard]] AlVal xaire_fmt_fn_sentinel(auto x) {
  return x;
}

/// Unforgeable private closure tag marking pre-formatted opaque AIR-L heap values (e.g. kind-168 maps of any length).
[[nodiscard]] AlVal xaire_fmt_raw_tag(auto x) {
  return al_cons(x, nullptr);
}

/// Formats non-structural tag-5 AIR-L heap objects (#<map:N>, packed vecs, pid, future, or #<obj>) in O(1).
[[nodiscard]] std::string xaire_href_opaque_sexp(AlVal addr, int64_t hk, XaaeMemMap mem) {
  if (hk == int64_t{168}) {
    const auto mlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
    if (al_is_int(mlen) && (mlen >= int64_t{0})) {
      return al_cat("#<map:", al_cat(al_str(mlen), ">"));
    } else {
      return "#<obj>";
    }
  } else if ((hk == int64_t{136}) ||
    (hk == int64_t{56}) ||
    (hk == int64_t{88}) ||
    (hk == int64_t{184}) ||
    (hk == int64_t{248})) {
    const auto vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
    const auto pfx = [&]() -> AlVal {
      if (hk == int64_t{136}) {
        return "#<i64-vec:";
      } else if (hk == int64_t{56}) {
        return "#<f64-vec:";
      } else if (hk == int64_t{88}) {
        return "#<f32-vec:";
      } else if (hk == int64_t{184}) {
        return "#<i32-vec:";
      } else {
        return "#<u8-vec:";
      }
    }();
    if (al_is_int(vlen) && (vlen >= int64_t{0})) {
      return al_cat(pfx, al_cat(al_str(vlen), ">"));
    } else {
      return "#<obj>";
    }
  } else if (hk == int64_t{176}) {
    return "#<future>";
  } else if (hk == int64_t{72}) {
    const auto pv = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
    if (al_is_int(pv)) {
      const auto u = xaire_uwrap(pv, int64_t{64});
      const auto hi = al_div(u, int64_t{4294967296LL});
      const auto lo = al_mod(u, int64_t{4294967296LL});
      return al_cat("#<pid:", al_cat(al_str(hi), al_cat(".", al_cat(al_str(lo), ">"))));
    } else {
      return "#<obj>";
    }
  } else {
    return "#<obj>";
  }
}

/// Walks a cons spine (host pairs or tag-1 heap hrefs) while checking arena liveness at each link.
/// Returns (values ok elems-in-order dotted-tail), with dotted-tail nil for proper lists.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaire_reify_collect_spine(AlVal cur, XaaeMemMap mem, XaaeGenSet dgen, XaaeIntMap agen, XaaeAnyList rev_acc) {
  const auto [ok, dv] = xaire_deref_live_href(cur, dgen, agen);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv, nullptr);
  } else if (al_is_null(dv)) {
    return std::make_tuple(true, al_reverse(rev_acc), nullptr);
  } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
    (al_nth(int64_t{2}, dv) == int64_t{1}) &&
    (!al_is_null(mem))) {
    const auto addr = al_nth(int64_t{1}, dv);
    return xaire_reify_collect_spine(
      xaire_mem_load(mem, (addr + int64_t{16}), "val"),
      mem,
      dgen,
      agen,
      al_cons(xaire_mem_load(mem, (addr + int64_t{8}), "val"), rev_acc)
    );
  } else if (xaire_rt_pair_p(dv)) {
    return xaire_reify_collect_spine(al_tail(dv), mem, dgen, agen, al_cons(al_head(dv), rev_acc));
  } else {
    return std::make_tuple(true, al_reverse(rev_acc), dv);
  }
}

/// Explicit-stack iterative state machine reifying VM wrappers, closures, and AIR-L heap values at arbitrary depth.
/// Returns (values ok reified-val has-raw-p) without host-stack recursion.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaire_reify_sexp_loop(AlSym mode, AlVal v, XaaeAnyList stk, bool has_raw, XaaeMemMap mem, XaaeGenSet dgen, XaaeIntMap agen) {
  if (al_eq(mode, al_sym("enter"))) {
    const auto [ok, dv] = xaire_deref_live_href(v, dgen, agen);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, dv, nullptr);
    } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-clo")))) {
      const auto [okc, err] = xaire_check_no_dead_wl(al_nth(int64_t{2}, dv), dgen, agen);
      if (al_is_null(okc)) {
        return std::make_tuple(nullptr, err, nullptr);
      } else {
        return xaire_reify_sexp_loop(
          al_sym("ret"),
          xaire_fmt_fn_sentinel,
          stk,
          has_raw,
          mem,
          dgen,
          agen
        );
      }
    } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-fut")))) {
      const auto [okc, err] = xaire_check_no_dead_wl(al_list(al_nth(int64_t{1}, dv)), dgen, agen);
      if (al_is_null(okc)) {
        return std::make_tuple(nullptr, err, nullptr);
      } else {
        return xaire_reify_sexp_loop(
          al_sym("ret"),
          al_cons(xaire_fmt_raw_tag, "#<future>"),
          stk,
          true,
          mem,
          dgen,
          agen
        );
      }
    } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-struct")))) {
      const auto sk = al_nth(int64_t{1}, dv);
      if (al_equal(sk, "vec") || al_equal(sk, "raw-f64-struct") || al_equal(sk, "raw-i64-struct")) {
        const auto items = al_nth(int64_t{2}, dv);
        if (al_is_null(items)) {
          return xaire_reify_sexp_loop(
            al_sym("ret"),
            std::vector<AlVal>{},
            stk,
            has_raw,
            mem,
            dgen,
            agen
          );
        } else {
          return xaire_reify_sexp_loop(
            al_sym("enter"),
            al_head(items),
            al_cons(al_list(al_sym("vec-items"), al_tail(items), nullptr), stk),
            has_raw,
            mem,
            dgen,
            agen
          );
        }
      } else {
        return xaire_reify_sexp_loop(
          al_sym("ret"),
          al_cons(xaire_fmt_raw_tag, "#<obj>"),
          stk,
          true,
          mem,
          dgen,
          agen
        );
      }
    } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href")))) {
      const auto addr = al_nth(int64_t{1}, dv);
      const auto htag = al_nth(int64_t{2}, dv);
      if ((htag == int64_t{1}) && (!al_is_null(mem))) {
        const auto [oks, elems, tail] = xaire_reify_collect_spine(dv, mem, dgen, agen, nullptr);
        if (al_is_null(oks)) {
          return std::make_tuple(nullptr, elems, nullptr);
        } else {
          return xaire_reify_sexp_loop(
            al_sym("enter"),
            al_head(elems),
            al_cons(al_list(al_sym("list-elems"), al_tail(elems), nullptr, (!al_is_null(tail)), tail), stk),
            has_raw,
            mem,
            dgen,
            agen
          );
        }
      } else if (htag == int64_t{4}) {
        return xaire_reify_sexp_loop(
          al_sym("ret"),
          xaire_fmt_fn_sentinel,
          stk,
          has_raw,
          mem,
          dgen,
          agen
        );
      } else if ((htag == int64_t{5}) && (!al_is_null(mem))) {
        const auto hk = xaire_href_hdr_kind(addr, mem);
        if (al_is_int(hk) && (hk == int64_t{104})) {
          const auto vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
          if (al_is_int(vlen) && (vlen >= int64_t{0})) {
            const auto items = xaire_href_vec_to_list(mem, addr, int64_t{0}, vlen, nullptr);
            if (al_is_null(items)) {
              return xaire_reify_sexp_loop(
                al_sym("ret"),
                std::vector<AlVal>{},
                stk,
                has_raw,
                mem,
                dgen,
                agen
              );
            } else {
              return xaire_reify_sexp_loop(
                al_sym("enter"),
                al_head(items),
                al_cons(al_list(al_sym("vec-items"), al_tail(items), nullptr), stk),
                has_raw,
                mem,
                dgen,
                agen
              );
            }
          } else {
            return xaire_reify_sexp_loop(
              al_sym("ret"),
              al_cons(xaire_fmt_raw_tag, "#<obj>"),
              stk,
              true,
              mem,
              dgen,
              agen
            );
          }
        } else if (al_is_int(hk) && ((hk == int64_t{120}) || (hk == int64_t{152}))) {
          const auto totb = xaire_href_totb(addr, mem);
          if (totb >= int64_t{16}) {
            const auto fs = xaire_href_raw_struct_fields(
              mem,
              addr,
              int64_t{16},
              totb,
              (hk == int64_t{120}),
              nullptr
            );
            return xaire_reify_sexp_loop(
              al_sym("enter"),
              xaire_mem_load(mem, (addr + int64_t{8}), "val"),
              al_cons(al_list(al_sym("raw-struct"), fs), stk),
              has_raw,
              mem,
              dgen,
              agen
            );
          } else {
            return xaire_reify_sexp_loop(
              al_sym("ret"),
              al_cons(xaire_fmt_raw_tag, "#<obj>"),
              stk,
              true,
              mem,
              dgen,
              agen
            );
          }
        } else if (al_is_int(hk) && (hk == int64_t{216})) {
          return xaire_reify_sexp_loop(
            al_sym("ret"),
            xaire_unwrap_f64(xaire_mem_load(mem, (addr + int64_t{8}), "f64")),
            stk,
            has_raw,
            mem,
            dgen,
            agen
          );
        } else if (al_is_int(hk)) {
          return xaire_reify_sexp_loop(
            al_sym("ret"),
            al_cons(xaire_fmt_raw_tag, xaire_href_opaque_sexp(addr, hk, mem)),
            stk,
            true,
            mem,
            dgen,
            agen
          );
        } else {
          return xaire_reify_sexp_loop(
            al_sym("ret"),
            al_cons(xaire_fmt_raw_tag, "#<obj>"),
            stk,
            true,
            mem,
            dgen,
            agen
          );
        }
      } else if ((htag == int64_t{6}) && (!al_is_null(mem))) {
        const auto iv = xaire_href_bigint_val(addr, mem);
        if (al_is_int(iv)) {
          return xaire_reify_sexp_loop(al_sym("ret"), iv, stk, has_raw, mem, dgen, agen);
        } else {
          return xaire_reify_sexp_loop(
            al_sym("ret"),
            al_cons(xaire_fmt_raw_tag, "#<obj>"),
            stk,
            true,
            mem,
            dgen,
            agen
          );
        }
      } else {
        return xaire_reify_sexp_loop(
          al_sym("ret"),
          al_cons(xaire_fmt_raw_tag, "#<obj>"),
          stk,
          true,
          mem,
          dgen,
          agen
        );
      }
    } else if (xaire_rt_pair_p(dv)) {
      const auto [oks, elems, tail] = xaire_reify_collect_spine(dv, mem, dgen, agen, nullptr);
      if (al_is_null(oks)) {
        return std::make_tuple(nullptr, elems, nullptr);
      } else {
        return xaire_reify_sexp_loop(
          al_sym("enter"),
          al_head(elems),
          al_cons(al_list(al_sym("list-elems"), al_tail(elems), nullptr, (!al_is_null(tail)), tail), stk),
          has_raw,
          mem,
          dgen,
          agen
        );
      }
    } else if (al_is_vec(dv)) {
      const auto items = xaire_vec_to_list(dv);
      if (al_is_null(items)) {
        return xaire_reify_sexp_loop(
          al_sym("ret"),
          std::vector<AlVal>{},
          stk,
          has_raw,
          mem,
          dgen,
          agen
        );
      } else {
        return xaire_reify_sexp_loop(
          al_sym("enter"),
          al_head(items),
          al_cons(al_list(al_sym("vec-items"), al_tail(items), nullptr), stk),
          has_raw,
          mem,
          dgen,
          agen
        );
      }
    } else if (al_is_map(dv)) {
      const auto [okm, err] = xaire_check_no_dead_wl(al_list(dv), dgen, agen);
      if (al_is_null(okm)) {
        return std::make_tuple(nullptr, err, nullptr);
      } else {
        return xaire_reify_sexp_loop(al_sym("ret"), xaire_map_plain(dv), stk, has_raw, mem, dgen, agen);
      }
    } else {
      return xaire_reify_sexp_loop(al_sym("ret"), dv, stk, has_raw, mem, dgen, agen);
    }
  } else if (al_is_null(stk)) {
    return std::make_tuple(true, v, has_raw);
  } else {
    const auto fr = al_head(stk);
    const auto rest = al_tail(stk);
    const auto ftag = al_head(fr);
    if (al_eq(ftag, al_sym("vec-items"))) {
      const auto rem = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(v, al_nth(int64_t{2}, fr));
      if (al_is_null(rem)) {
        return xaire_reify_sexp_loop(
          al_sym("ret"),
          xaire_list_to_vec(al_reverse(ndone)),
          rest,
          has_raw,
          mem,
          dgen,
          agen
        );
      } else {
        return xaire_reify_sexp_loop(
          al_sym("enter"),
          al_head(rem),
          al_cons(al_list(al_sym("vec-items"), al_tail(rem), ndone), rest),
          has_raw,
          mem,
          dgen,
          agen
        );
      }
    } else if (al_eq(ftag, al_sym("raw-struct"))) {
      return xaire_reify_sexp_loop(
        al_sym("ret"),
        xaire_list_to_vec(al_cons(v, al_nth(int64_t{1}, fr))),
        rest,
        has_raw,
        mem,
        dgen,
        agen
      );
    } else if (al_eq(ftag, al_sym("list-elems"))) {
      const auto rem = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(v, al_nth(int64_t{2}, fr));
      const auto has_tail = al_nth(int64_t{3}, fr);
      const auto raw_tail = al_nth(int64_t{4}, fr);
      if (!al_is_null(rem)) {
        return xaire_reify_sexp_loop(
          al_sym("enter"),
          al_head(rem),
          al_cons(al_list(al_sym("list-elems"), al_tail(rem), ndone, has_tail, raw_tail), rest),
          has_raw,
          mem,
          dgen,
          agen
        );
      } else if (al_truthy(has_tail)) {
        return xaire_reify_sexp_loop(
          al_sym("enter"),
          raw_tail,
          al_cons(al_list(al_sym("list-tail"), ndone), rest),
          has_raw,
          mem,
          dgen,
          agen
        );
      } else {
        return xaire_reify_sexp_loop(al_sym("ret"), al_reverse(ndone), rest, has_raw, mem, dgen, agen);
      }
    } else {
      return xaire_reify_sexp_loop(
        al_sym("ret"),
        xaire_rt_append_prefix(al_nth(int64_t{1}, fr), v),
        rest,
        has_raw,
        mem,
        dgen,
        agen
      );
    }
  }
}

/// Reifies VM wrappers, nested closures, and AIR-L heap objects iteratively for S-expression and program formatting.
[[nodiscard]] AlVal xaire_reify_sexp_val(AlVal v, XaaeMemMap mem, XaaeGenSet dgen, XaaeIntMap agen) {
  return xaire_reify_sexp_loop(al_sym("enter"), v, nullptr, false, mem, dgen, agen);
}

/// Collects elements along a reified cons spine while stopping before any opaque `(xaire-fmt-raw-tag . text)` tail.
[[nodiscard]] std::pair<XaaeAnyList, AlVal> xaire_collect_reified_pair(AlVal p, XaaeAnyList acc) {
  if (al_is_pair(p) && (!(al_eq(al_head(p), xaire_fmt_raw_tag)))) {
    return xaire_collect_reified_pair(al_tail(p), al_cons(al_head(p), acc));
  } else {
    return std::pair<XaaeAnyList, AlVal>{acc, p};
  }
}

/// Verifies that a reified host value is a nil-terminated proper list without treating raw-tag cells as pairs.
[[nodiscard]] bool xaire_reify_proper_list_p(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && (!(al_eq(al_head(xs), xaire_fmt_raw_tag)))) {
    return xaire_reify_proper_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Explicit-stack formatter matching native `format-sexp` at arbitrary nesting depth, including opaque AIR-L heap tags.
[[nodiscard]] std::string xaire_format_sexp_loop(XaaeFmtStk stk, XaaeStrList out) {
  if (al_is_null(stk)) {
    return al_bytes_concat(al_reverse(out));
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(top);
    const auto item = al_tail(top);
    if (tag == int64_t{0}) {
      return xaire_format_sexp_loop(rem, al_cons(item, out));
    } else if (al_is_pair(item) && al_eq(al_head(item), xaire_fmt_raw_tag)) {
      return xaire_format_sexp_loop(rem, al_cons(al_tail(item), out));
    } else if (al_is_pair(item)) {
      const auto col = xaire_collect_reified_pair(item, nullptr);
      return xaire_format_sexp_loop(
        xaire_push_sep_items(
          al_reverse(al_head(col)),
          al_if(al_is_null(al_tail(col)), [&]() { return al_cons(al_cons(int64_t{0}, ")"), rem); }, [&]() { return al_cons(al_cons(int64_t{0}, " . "), al_cons(al_cons(int64_t{1}, al_tail(col)), al_cons(al_cons(int64_t{0}, ")"), rem))); })
        ),
        al_cons("(", out)
      );
    } else if (al_is_vec(item)) {
      const auto es = xaire_vec_to_list(item);
      return xaire_format_sexp_loop(
        xaire_push_sep_items(es, al_cons(al_cons(int64_t{0}, ")"), rem)),
        al_cons("#(", out)
      );
    } else {
      return xaire_format_sexp_loop(rem, al_cons(al_format_sexp(item), out));
    }
  }
}

/// Formats a reified value into its canonical native S-expression string representation.
[[nodiscard]] std::string xaire_format_sexp_reified(AlVal rv) {
  return xaire_format_sexp_loop(al_list(al_cons(int64_t{1}, rv)), nullptr);
}

/// Picks a lowercase alphanumeric prefix absent from `flat` so placeholder symbols cannot collide with program text.
[[nodiscard]] std::string xaire_fresh_raw_prefix(std::string flat, std::string pfx) {
  if (al_string_find(flat, pfx, int64_t{0}) < int64_t{0}) {
    return pfx;
  } else {
    return xaire_fresh_raw_prefix(flat, al_cat(pfx, "x"));
  }
}

/// Replaces all occurrences of `needle` in `s` with `rep` tail-recursively.
[[nodiscard]] std::string xaire_str_replace_loop(std::string s, std::string needle, std::string rep, int64_t pos, XaaeStrList acc) {
  const auto hit = al_string_find(s, needle, pos);
  if (hit < int64_t{0}) {
    return al_bytes_concat(al_reverse(al_cons(al_sub(s, pos, al_len(s)), acc)));
  } else {
    return xaire_str_replace_loop(
      s,
      needle,
      rep,
      (hit + al_len(needle)),
      al_cons(rep, al_cons(al_sub(s, pos, hit), acc))
    );
  }
}

/// Substitutes recorded `(placeholder . raw-text)` pairs back into formatted program output.
[[nodiscard]] std::string xaire_apply_raw_subs(std::string text, XaaePairList<std::string, std::string> subs) {
  if (al_is_null(subs)) {
    return text;
  } else {
    const auto pr = al_head(subs);
    return xaire_apply_raw_subs(
      xaire_str_replace_loop(text, al_head(pr), al_tail(pr), int64_t{0}, nullptr),
      al_tail(subs)
    );
  }
}

/// Iteratively replaces `(xaire-fmt-raw-tag . text)` leaves with collision-free lowercase symbols for `format-program`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_subst_raw_loop(AlSym mode, AlVal v, XaaeAnyList stk, std::string pfx, int64_t idx, XaaePairList<std::string, std::string> subs) {
  if (al_eq(mode, al_sym("enter"))) {
    if (al_is_pair(v) && al_eq(al_head(v), xaire_fmt_raw_tag)) {
      const auto tok = al_cat(pfx, al_cat(al_str(idx), "z"));
      return xaire_subst_raw_loop(
        al_sym("ret"),
        al_sym(tok),
        stk,
        pfx,
        al_fx_add(idx, int64_t{1}),
        al_cons(al_cons(tok, al_tail(v)), subs)
      );
    } else if (al_is_pair(v)) {
      const auto col = xaire_collect_reified_pair(v, nullptr);
      const auto elems = al_reverse(al_head(col));
      const auto tail = al_tail(col);
      return xaire_subst_raw_loop(
        al_sym("enter"),
        al_head(elems),
        al_cons(al_list(al_sym("list-elems"), al_tail(elems), nullptr, (!al_is_null(tail)), tail), stk),
        pfx,
        idx,
        subs
      );
    } else if (al_is_vec(v)) {
      const auto items = xaire_vec_to_list(v);
      if (al_is_null(items)) {
        return xaire_subst_raw_loop(al_sym("ret"), std::vector<AlVal>{}, stk, pfx, idx, subs);
      } else {
        return xaire_subst_raw_loop(
          al_sym("enter"),
          al_head(items),
          al_cons(al_list(al_sym("vec-items"), al_tail(items), nullptr), stk),
          pfx,
          idx,
          subs
        );
      }
    } else {
      return xaire_subst_raw_loop(al_sym("ret"), v, stk, pfx, idx, subs);
    }
  } else if (al_is_null(stk)) {
    return std::make_tuple(v, subs);
  } else {
    const auto fr = al_head(stk);
    const auto rest = al_tail(stk);
    const auto ftag = al_head(fr);
    if (al_eq(ftag, al_sym("vec-items"))) {
      const auto rem = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(v, al_nth(int64_t{2}, fr));
      if (al_is_null(rem)) {
        return xaire_subst_raw_loop(
          al_sym("ret"),
          xaire_list_to_vec(al_reverse(ndone)),
          rest,
          pfx,
          idx,
          subs
        );
      } else {
        return xaire_subst_raw_loop(
          al_sym("enter"),
          al_head(rem),
          al_cons(al_list(al_sym("vec-items"), al_tail(rem), ndone), rest),
          pfx,
          idx,
          subs
        );
      }
    } else if (al_eq(ftag, al_sym("list-elems"))) {
      const auto rem = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(v, al_nth(int64_t{2}, fr));
      const auto has_tail = al_nth(int64_t{3}, fr);
      const auto raw_tail = al_nth(int64_t{4}, fr);
      if (!al_is_null(rem)) {
        return xaire_subst_raw_loop(
          al_sym("enter"),
          al_head(rem),
          al_cons(al_list(al_sym("list-elems"), al_tail(rem), ndone, has_tail, raw_tail), rest),
          pfx,
          idx,
          subs
        );
      } else if (al_truthy(has_tail)) {
        return xaire_subst_raw_loop(
          al_sym("enter"),
          raw_tail,
          al_cons(al_list(al_sym("list-tail"), ndone), rest),
          pfx,
          idx,
          subs
        );
      } else {
        return xaire_subst_raw_loop(al_sym("ret"), al_reverse(ndone), rest, pfx, idx, subs);
      }
    } else {
      return xaire_subst_raw_loop(
        al_sym("ret"),
        xaire_rt_append_prefix(al_nth(int64_t{1}, fr), v),
        rest,
        pfx,
        idx,
        subs
      );
    }
  }
}

/// Formats a reified proper list of forms via host `format-program`, preserving any opaque AIR-L heap summaries.
[[nodiscard]] std::string xaire_format_program_reified(AlVal rv, bool has_raw) {
  if (al_is_null(has_raw)) {
    return format_program(rv);
  } else {
    const auto pfx = xaire_fresh_raw_prefix(xaire_format_sexp_reified(rv), "xairerawtok");
    const auto [clean, subs] = xaire_subst_raw_loop(al_sym("enter"), rv, nullptr, pfx, int64_t{0}, nullptr);
    return xaire_apply_raw_subs(format_program(clean), subs);
  }
}

/// Runs public conversion, reader, and digest builtins on dereferenced arguments with source-style traps.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_text_op(std::string rname, XaaeAnyList vals, XaaeGenSet dgen, XaaeIntMap agen, XaaeMemMap mem, XaaeArenaStack astk) {
  const auto hmac_p = al_equal(rname, "rt_b_hmac_sha256");
  const auto n = (al_truthy(hmac_p) ? int64_t{2} : int64_t{1});
  const auto op = al_head(vals);
  if (!(xaire_list_len(vals) == n)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat(rname, " expects ", al_str(n), " args")));
  } else {
    const auto [okl, lv] = xaire_deref_live_href(op, dgen, agen);
    if (al_is_null(okl)) {
      return std::make_tuple(nullptr, lv);
    } else {
      const auto [ok, v] = xaire_deref_mem(lv, dgen, mem);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, v);
      } else if (al_equal(rname, "rt_b_number_to_string")) {
        if (al_is_int(v)) {
          return std::make_tuple(true, al_list(xaire_wrap_arena(al_str(v), astk)));
        } else {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected integer\n"));
        }
      } else if (al_equal(rname, "rt_b_symbol_to_string")) {
        if (al_is_null(v) || al_is_sym(v)) {
          return std::make_tuple(true, al_list(al_if(al_is_null(v), [&]() { return "nil"; }, [&]() { return al_str(v); })));
        } else {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Runtime type error\n"));
        }
      } else if (al_equal(rname, "rt_b_str") && al_is_str(v)) {
        return std::make_tuple(true, al_list(op));
      } else if (al_equal(rname, "rt_b_str") &&
        (al_is_int(v) || al_is_f64(v) || al_truthy(slicep(v)) || al_is_null(v) || al_is_sym(v))) {
        return std::make_tuple(true, al_list(xaire_wrap_arena(al_str(v), astk)));
      } else if (al_equal(rname, "rt_b_format_sexp") ||
        al_equal(rname, "rt_b_str") ||
        al_equal(rname, "rt_b_format_program")) {
        const auto [okc, err] = xaire_check_no_dead_wl(al_list(op), dgen, agen);
        if (al_is_null(okc)) {
          return std::make_tuple(nullptr, err);
        } else {
          const auto [okr, rv, has_raw] = xaire_reify_sexp_val(op, mem, dgen, agen);
          if (al_is_null(okr)) {
            return std::make_tuple(nullptr, rv);
          } else if (al_equal(rname, "rt_b_format_program")) {
            if (xaire_reify_proper_list_p(rv)) {
              return std::make_tuple(true, al_list(xaire_wrap_arena(xaire_format_program_reified(rv, al_truthy(has_raw)), astk)));
            } else {
              return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected pair\n"));
            }
          } else {
            return std::make_tuple(true, al_list(xaire_wrap_arena(xaire_format_sexp_reified(rv), astk)));
          }
        }
      } else if (!al_is_str(v)) {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected string\n"));
      } else if (al_equal(rname, "rt_b_parse_lisp")) {
        const auto r = xaire_safe_parse_lisp(v);
        if (xaire_err_p(r)) {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", al_tail(r)));
        } else {
          return std::make_tuple(true, al_list(xaire_wrap_arena(al_tail(r), astk)));
        }
      } else if (al_truthy(hmac_p)) {
        const auto [ok2, s] = xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem);
        if (al_is_null(ok2)) {
          return std::make_tuple(nullptr, s);
        } else if (!al_is_str(s)) {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected string\n"));
        } else {
          return std::make_tuple(true, al_list(xaire_wrap_arena(al_hmac_sha256(v, s), astk)));
        }
      } else {
        return std::make_tuple(true, al_list(xaire_wrap_arena(al_sha256(v), astk)));
      }
    }
  }
}

/// Uses the host fixnum operations after checking source-level arity and operand types.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_rt_fx(std::string op, XaaeAnyList vals, XaaeGenSet dgen) {
  const auto n = xaire_list_len(vals);
  const auto unary = ((n == int64_t{1}) && al_equal(op, "fx-"));
  if (!(al_truthy(unary) || (n == int64_t{2}))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "Arity mismatch\n"));
  } else {
    const auto [ok, vs] = xaire_deref_list(vals, dgen, nullptr);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, vs);
    } else {
      const auto a = al_if(al_truthy(unary), [&]() { return int64_t{0}; }, [&]() { return al_head(vs); });
      const auto b = al_if(al_truthy(unary), [&]() { return al_head(vs); }, [&]() { return al_nth(int64_t{1}, vs); });
      if (!(al_truthy(xaire_fixnum_p(a)) && al_truthy(xaire_fixnum_p(b)))) {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected integer\n"));
      } else if ((b == int64_t{0}) && (al_equal(op, "fx/") || al_equal(op, "fxmod"))) {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "div0", "Division by zero\n"));
      } else {
        return std::make_tuple(true, al_list(
          [&]() -> AlVal {
            if (al_equal(op, "fx+")) {
              return al_fx_add(a, b);
            } else if (al_equal(op, "fx-")) {
              return al_fx_sub(a, b);
            } else if (al_equal(op, "fx*")) {
              return al_fx_mul(a, b);
            } else if (al_equal(op, "fx/")) {
              return al_fx_div(a, b);
            } else if (al_equal(op, "fxmod")) {
              return al_mod(a, b);
            } else if (al_equal(op, "fx<")) {
              return (a < b);
            } else if (al_equal(op, "fx>")) {
              return (a > b);
            } else if (al_equal(op, "fx<=")) {
              return (a <= b);
            } else if (al_equal(op, "fx>=")) {
              return (a >= b);
            } else if (al_equal(op, "fx=")) {
              return (a == b);
            } else if (al_equal(op, "fxand")) {
              return (a & b);
            } else if (al_equal(op, "fxor")) {
              return (a | b);
            } else if (al_equal(op, "fxxor")) {
              return (a ^ b);
            } else if (al_equal(op, "fxshl")) {
              return al_shl(a, b);
            } else if (al_equal(op, "fxmulhi")) {
              return fxmulhi(a, b);
            } else {
              return al_shr(a, b);
            }
          }()
        ));
      }
    }
  }
}

/// Maps each fixnum runtime entry point to its source-level builtin name.
[[nodiscard]] AlVal xaire_rt_fx_name(std::string rname) {
  if (al_equal(rname, "rt_b_fx_add")) {
    return "fx+";
  } else if (al_equal(rname, "rt_b_fx_sub") || al_equal(rname, "rt_b_fx_sub_v")) {
    return "fx-";
  } else if (al_equal(rname, "rt_b_fx_mul")) {
    return "fx*";
  } else if (al_equal(rname, "rt_b_fx_div")) {
    return "fx/";
  } else if (al_equal(rname, "rt_b_fx_mod")) {
    return "fxmod";
  } else if (al_equal(rname, "rt_b_fx_lt")) {
    return "fx<";
  } else if (al_equal(rname, "rt_b_fx_gt")) {
    return "fx>";
  } else if (al_equal(rname, "rt_b_fx_le")) {
    return "fx<=";
  } else if (al_equal(rname, "rt_b_fx_ge")) {
    return "fx>=";
  } else if (al_equal(rname, "rt_b_fx_eq")) {
    return "fx=";
  } else if (al_equal(rname, "rt_b_fxand")) {
    return "fxand";
  } else if (al_equal(rname, "rt_b_fxor")) {
    return "fxor";
  } else if (al_equal(rname, "rt_b_fxxor")) {
    return "fxxor";
  } else if (al_equal(rname, "rt_b_fxshl")) {
    return "fxshl";
  } else if (al_equal(rname, "rt_b_fxshr")) {
    return "fxshr";
  } else if (al_equal(rname, "rt_b_fxmulhi")) {
    return "fxmulhi";
  } else {
    return nullptr;
  }
}

/// Extracts the element count of a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, returning `nil` otherwise.
// local
[[nodiscard]] AlVal xaire_vec_len_val(AlVal dv, XaaeMemMap mem) {
  if (al_is_vec(dv)) {
    return al_len(dv);
  } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-struct")))) {
    return xaire_list_len(al_nth(int64_t{2}, dv));
  } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
    (al_nth(int64_t{2}, dv) == int64_t{5})) {
    const auto addr = al_nth(int64_t{1}, dv);
    const auto hk = xaire_href_hdr_kind(addr, mem);
    if (al_equal(hk, int64_t{104})) {
      return xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
    } else if (al_equal(hk, int64_t{120}) || al_equal(hk, int64_t{152})) {
      return al_div((xaire_href_totb(addr, mem) - int64_t{8}), int64_t{8});
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Reads element `idx-v` from a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, boxing raw fields in `astk`.
// local
[[nodiscard]] AlVal xaire_vec_ref_val(AlVal dv, AlVal idx_v, std::string op, XaaeMemMap mem, XaaeArenaStack astk) {
  if (al_is_vec(dv)) {
    return xaire_ok_star_(
      (idx(xaire_resolve_idx(idx_v, al_len(dv), op)))(),
      al_values(true, al_vec_ref(dv, idx))
    );
  } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-struct")))) {
    const auto fs = al_nth(int64_t{2}, dv);
    return xaire_ok_star_(
      (idx(xaire_resolve_idx(idx_v, xaire_list_len(fs), op)))(),
      al_values(true, al_nth(idx, fs))
    );
  } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
    (al_nth(int64_t{2}, dv) == int64_t{5})) {
    const auto addr = al_nth(int64_t{1}, dv);
    const auto hk = xaire_href_hdr_kind(addr, mem);
    if (al_equal(hk, int64_t{104})) {
      const auto vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
      return xaire_ok_star_(
        (idx(xaire_resolve_idx(idx_v, vlen, op)))(),
        al_values(true, xaire_mem_load(mem, (addr + int64_t{16} + (idx * int64_t{8})), "val"))
      );
    } else if (al_equal(hk, int64_t{120}) || al_equal(hk, int64_t{152})) {
      const auto nfields = al_div((xaire_href_totb(addr, mem) - int64_t{8}), int64_t{8});
      return xaire_ok_star_(
        (idx(xaire_resolve_idx(idx_v, nfields, op)))(),
        al_values(true, [&]() -> AlVal {
          if (idx == int64_t{0}) {
            return xaire_mem_load(mem, (addr + int64_t{8}), "val");
          } else if (hk == int64_t{120}) {
            return xaire_wrap_arena(
              xaire_unwrap_f64(xaire_mem_load(mem, (addr + int64_t{16} + ((idx - int64_t{1}) * int64_t{8})), "f64")),
              astk
            );
          } else {
            const auto iv = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{16} + ((idx - int64_t{1}) * int64_t{8})), "i64"));
            if (al_truthy(xaire_fixnum_p(iv))) {
              return iv;
            } else {
              return xaire_wrap_arena(iv, astk);
            }
          }
        }())
      );
    } else {
      return xaire_trap("type", al_cat(op, " expects vec or struct"));
    }
  } else {
    return xaire_trap("type", al_cat(op, " expects vec or struct"));
  }
}

