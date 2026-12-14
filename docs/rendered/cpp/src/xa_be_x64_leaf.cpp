// [Alien pure view (cpp) | 225 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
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

[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramps_loop_opt2(auto exps, auto lib_pfx, auto td, auto fn_lbl_map, auto idx, auto out_p, auto used_out_p, auto acc);
[[nodiscard]] AlVal xa_be_x64_leaf_selftest_cases_m(auto good, auto exp_good, auto trap, auto head);
[[nodiscard]] AlVal xa_be_x64_leaf_selftest_cases_a(auto add1, auto retnil, auto rett, auto i64p, auto ii, auto ib);
[[nodiscard]] AlVal xa_be_x64_wide_bcast_bad_p(auto rem, auto d0_ty, auto vmap, auto loc_map);
[[nodiscard]] AlVal xa_be_x64_wide_mem_bad_p(auto rem, auto ext, auto vmap, auto loc_map);
[[nodiscard]] AlVal xa_be_x64_wide_spill_loop(auto ns, auto valtbl, auto vmap, auto loc_map);
[[nodiscard]] AlVal xa_be_x64_wide_unlowered_blks(auto blocks, int64_t b, int64_t nb, auto valtbl, auto vmap, auto loc_map);
[[nodiscard]] AlVal xa_be_x64_wide_unlowered_insts(auto insts, int64_t i, auto valtbl, auto vmap, auto loc_map);
[[nodiscard]] AlVal xa_be_x64_v_ext_disp(auto ext);
[[nodiscard]] AlVal xa_be_x64_vsf_blks(auto blocks, auto b, auto nb, auto valtbl, auto ucm, auto acc, auto chg);
[[nodiscard]] AlVal xa_be_x64_vsf_pick(auto insts, auto i, auto n, auto valtbl, auto ucm, auto cm, auto km);
[[nodiscard]] AlVal xa_be_x64_vsf_keep(auto ks, auto cm, auto km, auto ucm, auto acc);
[[nodiscard]] AlVal xa_be_x64_vsf_insts(auto insts, auto i, auto n, auto fm, auto acc);
[[nodiscard]] AlVal xa_be_t2_collect_air_calls_i(auto insts, auto i, auto n, auto tgt, auto acc);
[[nodiscard]] AlVal xa_be_t2_str_list(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_x64_fpx_read(auto dst, auto feature);
[[nodiscard]] AlVal xa_be_x64_fpx_require(auto ins, auto marker);

/// Report whether an FFI scalar type is one the leaf entry tags in place: i64/int and u64/c-ptr after a 61-bit range
/// check, i32/u32 always.
[[nodiscard]] AlVal xa_be_x64_leaf_int_fty_p(auto fty) {
  return (al_equal(fty, "i64") ||
    al_equal(fty, "int") ||
    al_equal(fty, "u64") ||
    al_equal(fty, "c-ptr") ||
    al_equal(fty, "i32") ||
    al_equal(fty, "u32"));
}

/// Check an export-c signature against the leaf entry: at most 6 integer/pointer/bool params (all in rdi..r9) and an
/// i64/int/bool/void return; f64/f32/c-str params or returns keep the general trampoline.
[[nodiscard]] AlVal xa_be_x64_leaf_sig_ok_p(auto params, auto ret_ty, auto n) {
  if (al_is_null(params)) {
    return (al_equal(ret_ty, "i64") ||
      al_equal(ret_ty, "int") ||
      al_equal(ret_ty, "bool") ||
      al_equal(ret_ty, "void"));
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if ((n < int64_t{6}) && (al_truthy(xa_be_x64_leaf_int_fty_p(fty)) || al_equal(fty, "bool"))) {
      return xa_be_x64_leaf_sig_ok_p(al_tail(params), ret_ty, al_fx_add(n, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Return the SysV argument registers holding tagged fixnums once the leaf entry tagged the integer/pointer params
/// (bool params hold nil/t and are left out).
[[nodiscard]] AlVal xa_be_x64_leaf_fix_regs(auto params, auto gi, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    return xa_be_x64_leaf_fix_regs(
      al_tail(params),
      al_fx_add(gi, int64_t{1}),
      al_if(al_truthy(xa_be_x64_leaf_int_fty_p(xa_be_x64_param_fty(al_head(params)))), [&]() { return al_cons(al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9})), acc); }, [&]() { return acc; })
    );
  }
}

/// Tail-recursively test whether x is equal to an element of xs.
[[nodiscard]] AlVal xa_be_x64_leaf_in_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_be_x64_leaf_in_p(x, al_tail(xs));
  }
}

/// Report whether an AIR-L opcode may appear in a leaf body: constants, pinned refinements, tag/untag, select,
/// integer ALU, bit counts and compares (no memory, TC, allocation, call, division, overflow branch or check).
[[nodiscard]] AlVal xa_be_x64_leaf_air_op_ok_p(auto op) {
  return xa_be_x64_leaf_in_p(
    op,
    sexp(
      "h.const",
      "h.refine",
      "l.val.bits",
      "l.fix.word",
      "l.select",
      "l.add",
      "l.sub",
      "l.mul",
      "l.and",
      "l.or",
      "l.xor",
      "l.shl",
      "l.shr",
      "l.sar",
      "l.neg",
      "l.not",
      "l.clz",
      "l.ctz",
      "l.popcnt",
      "l.bswap",
      "l.rotr32",
      "l.eq",
      "l.ne",
      "l.lt",
      "l.le",
      "l.gt",
      "l.ge",
      "l.ult",
      "l.ule",
      "l.ugt",
      "l.uge",
      "l.zext",
      "l.sext",
      "l.trunc"
    )
  );
}

/// Add every SSA name defined by dsts (instruction destinations or block parameters) to defs, returning 'fail when a
/// name is missing or already defined.
[[nodiscard]] AlVal xa_be_x64_leaf_add_defs(auto dsts, auto defs) {
  if (al_is_null(dsts)) {
    return defs;
  } else {
    const auto nm = xa_air_v_dst_name(al_head(dsts));
    if (al_is_null(nm) || al_has(defs, nm)) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_add_defs(al_tail(dsts), al_put(defs, nm, true));
    }
  }
}

/// Return the SSA names of a parameter list in order.
[[nodiscard]] AlVal xa_be_x64_leaf_names(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_leaf_names(al_tail(ps), al_cons(xa_air_v_param_name(al_head(ps)), acc));
  }
}

/// Prepend the fixnum rule (dst . source operands) of one leaf instruction onto rules: l.fix.word and an in-range
/// integer h.const always yield a tagged fixnum, h.refine and l.select do when every source does.
[[nodiscard]] AlVal xa_be_x64_leaf_inst_rule(auto op, auto args, auto d0, auto rules) {
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  if (al_is_null(d0)) {
    return rules;
  } else if (al_equal(op, "l.fix.word")) {
    return al_cons(al_cons(d0, nullptr), rules);
  } else if (al_equal(op, "h.const")) {
    if (al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("imm-i")) &&
      al_is_int(al_nth(int64_t{1}, a0)) &&
      al_truthy(xa_be_x64_fixnum_fits(al_nth(int64_t{1}, a0)))) {
      return al_cons(al_cons(d0, nullptr), rules);
    } else {
      return rules;
    }
  } else if (al_equal(op, "h.refine") && al_is_pair(a0)) {
    return al_cons(al_cons(d0, al_list(a0)), rules);
  } else if (al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3})) {
    return al_cons(al_cons(d0, al_tail(args)), rules);
  } else {
    return rules;
  }
}

/// Scan instructions i..n-1 of one leaf candidate block into (defs rules), or 'fail when an instruction is not a
/// whitelisted pure scalar op, an h.const is not an integer/nil/t immediate, or an SSA name is redefined.
[[nodiscard]] AlVal xa_be_x64_leaf_air_insts(auto insts, auto i, auto n, auto defs, auto rules) {
  if (i >= n) {
    return al_list(defs, rules);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
    const auto ndefs = xa_be_x64_leaf_add_defs(dsts, defs);
    if (!al_truthy(xa_be_x64_leaf_air_op_ok_p(op))) {
      return al_sym("fail");
    } else if (al_equal(op, "h.const") &&
      (!(al_is_pair(a0) &&
        (al_eq(al_head(a0), al_sym("imm-i")) ||
          al_eq(al_head(a0), al_sym("imm-nil")) ||
          al_eq(al_head(a0), al_sym("imm-t")))))) {
      return al_sym("fail");
    } else if (al_eq(ndefs, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_air_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ndefs,
        xa_be_x64_leaf_inst_rule(
          op,
          args,
          al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; }),
          rules
        )
      );
    }
  }
}

/// Report whether an AIR-L terminator operand is a block reference (blk-ref name args).
[[nodiscard]] AlVal xa_be_x64_leaf_bref_p(auto o) {
  return (al_is_pair(o) && al_eq(al_head(o), al_sym("blk-ref")) && al_is_pair(al_tail(o)));
}

/// Scan blocks b..nb-1 of a leaf candidate, threading st = (defs rules edges rets bparams pnames): instructions, non-entry
/// block parameters as SSA definitions, jump/br edges as (target . args), ret operands, each non-entry block's
/// parameter names, and all of them. Returns 'fail on any other terminator, a multi-value ret, an edge into entry or a
/// block name defined twice (which would bind edges to the wrong parameters).
[[nodiscard]] AlVal xa_be_x64_leaf_air_blks(auto blks, auto b, auto nb, auto entry, auto st) {
  if (b >= nb) {
    return st;
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto dup = ((b > int64_t{0}) &&
      (al_has(al_nth(int64_t{4}, st), xa_air_blk_name(blk)) ||
        al_equal(xa_air_blk_name(blk), entry)));
    const auto bps = al_if((b == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(blk); });
    const auto bnames = xa_be_x64_leaf_names(bps, nullptr);
    const auto defs1 = xa_be_x64_leaf_add_defs(bps, al_nth(int64_t{0}, st));
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = [&]() -> AlVal {
      if (al_eq(defs1, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_x64_leaf_air_insts(
          insts,
          int64_t{0},
          xa_air_v_ninsts(insts),
          defs1,
          al_nth(int64_t{1}, st)
        );
      }
    }();
    const auto tm = xa_air_blk_term(blk);
    const auto top = xa_air_term_op(tm);
    const auto targs = xa_air_term_args(tm);
    const auto bpm = al_if((b == int64_t{0}), [&]() { return al_nth(int64_t{4}, st); }, [&]() { return al_put(al_nth(int64_t{4}, st), xa_air_blk_name(blk), bnames); });
    const auto pns = xa_rev_prepend(bnames, al_nth(int64_t{5}, st));
    const auto edges = al_nth(int64_t{2}, st);
    const auto rets = al_nth(int64_t{3}, st);
    const auto rt = al_if((al_equal(top, "br") && (xa_list_len(targs) == int64_t{3})), [&]() { return al_nth(int64_t{1}, targs); }, [&]() { return nullptr; });
    const auto rf = al_if((al_equal(top, "br") && (xa_list_len(targs) == int64_t{3})), [&]() { return al_nth(int64_t{2}, targs); }, [&]() { return nullptr; });
    const auto rj = al_if((al_equal(top, "jump") && (xa_list_len(targs) == int64_t{1})), [&]() { return al_head(targs); }, [&]() { return nullptr; });
    if (al_truthy(dup) || al_eq(ir, al_sym("fail"))) {
      return al_sym("fail");
    } else if (al_equal(top, "ret") && (xa_list_len(targs) == int64_t{1})) {
      return xa_be_x64_leaf_air_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        entry,
        al_list(
          al_nth(int64_t{0}, ir),
          al_nth(int64_t{1}, ir),
          edges,
          al_cons(al_head(targs), rets),
          bpm,
          pns
        )
      );
    } else if (al_equal(top, "trap")) {
      return xa_be_x64_leaf_air_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        entry,
        al_list(al_nth(int64_t{0}, ir), al_nth(int64_t{1}, ir), edges, rets, bpm, pns)
      );
    } else if (al_truthy(xa_be_x64_leaf_bref_p(rj)) && (!(al_equal(al_nth(int64_t{1}, rj), entry)))) {
      return xa_be_x64_leaf_air_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        entry,
        al_list(
          al_nth(int64_t{0}, ir),
          al_nth(int64_t{1}, ir),
          al_cons(al_cons(al_nth(int64_t{1}, rj), al_nth(int64_t{2}, rj)), edges),
          rets,
          bpm,
          pns
        )
      );
    } else if (al_truthy(xa_be_x64_leaf_bref_p(rt)) &&
      al_truthy(xa_be_x64_leaf_bref_p(rf)) &&
      (!(al_equal(al_nth(int64_t{1}, rt), entry))) &&
      (!(al_equal(al_nth(int64_t{1}, rf), entry)))) {
      return xa_be_x64_leaf_air_blks(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        entry,
        al_list(
          al_nth(int64_t{0}, ir),
          al_nth(int64_t{1}, ir),
          al_cons(al_cons(al_nth(int64_t{1}, rt), al_nth(int64_t{2}, rt)), al_cons(al_cons(al_nth(int64_t{1}, rf), al_nth(int64_t{2}, rf)), edges)),
          rets,
          bpm,
          pns
        )
      );
    } else {
      return al_sym("fail");
    }
  }
}

/// Prepend each argument operand of one edge onto the source list of the target parameter at the same position.
[[nodiscard]] AlVal xa_be_x64_leaf_zip_srcs(auto pnames, auto args, auto srcs) {
  if (al_is_null(pnames) || al_is_null(args)) {
    return srcs;
  } else {
    return xa_be_x64_leaf_zip_srcs(
      al_tail(pnames),
      al_tail(args),
      al_put(srcs, al_head(pnames), al_cons(al_head(args), al_get(srcs, al_head(pnames))))
    );
  }
}

/// Collect the incoming operands of every non-entry block parameter from edges (target . args) into srcs
/// (param -> operands); 'fail on an unknown target block or an argument-count mismatch.
[[nodiscard]] AlVal xa_be_x64_leaf_edge_srcs(auto edges, auto bpm, auto srcs) {
  if (al_is_null(edges)) {
    return srcs;
  } else {
    const auto e = al_head(edges);
    const auto pnames = al_get(bpm, al_head(e));
    if (al_has(bpm, al_head(e)) && (xa_list_len(pnames) == xa_list_len(al_tail(e)))) {
      return xa_be_x64_leaf_edge_srcs(
        al_tail(edges),
        bpm,
        xa_be_x64_leaf_zip_srcs(pnames, al_tail(e), srcs)
      );
    } else {
      return al_sym("fail");
    }
  }
}

/// Prepend the rule (param . incoming operands) of every non-entry block parameter some edge reaches onto rules
/// (a parameter with no incoming edge is never assumed to hold a fixnum).
[[nodiscard]] AlVal xa_be_x64_leaf_bparam_rules(auto pnames, auto srcs, auto rules) {
  if (al_is_null(pnames)) {
    return rules;
  } else {
    const auto ss = al_get(srcs, al_head(pnames));
    return xa_be_x64_leaf_bparam_rules(
      al_tail(pnames),
      srcs,
      al_if(al_is_null(ss), [&]() { return rules; }, [&]() { return al_cons(al_cons(al_head(pnames), ss), rules); })
    );
  }
}

/// Seed the rules with (param) for every Alien parameter whose FFI type the leaf entry tags as a fixnum.
[[nodiscard]] AlVal xa_be_x64_leaf_param_rules(auto fps, auto params, auto rules) {
  if (al_is_null(fps) || al_is_null(params)) {
    return rules;
  } else {
    return xa_be_x64_leaf_param_rules(
      al_tail(fps),
      al_tail(params),
      al_if(al_truthy(xa_be_x64_leaf_int_fty_p(xa_be_x64_param_fty(al_head(params)))), [&]() { return al_cons(al_cons(xa_air_v_param_name(al_head(fps)), nullptr), rules); }, [&]() { return rules; })
    );
  }
}

/// Report whether AIR-L operand o is a tagged fixnum val under the candidate map fm (SSA name -> t). An (i n) immediate
/// is a raw i64 word, never a tagged val, so only SSA names count.
[[nodiscard]] AlVal xa_be_x64_leaf_fix_opnd_p(auto o, auto fm) {
  return (al_is_pair(o) &&
    al_eq(al_head(o), al_sym("var")) &&
    (!(al_is_null(al_get(fm, al_nth(int64_t{1}, o))))));
}

/// Report whether every operand of os is a tagged fixnum under fm.
[[nodiscard]] AlVal xa_be_x64_leaf_all_fix_p(auto os, auto fm) {
  if (al_is_null(os)) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_fix_opnd_p(al_head(os), fm))) {
    return xa_be_x64_leaf_all_fix_p(al_tail(os), fm);
  } else {
    return nullptr;
  }
}

/// Seed the candidate map with every rule head.
[[nodiscard]] AlVal xa_be_x64_leaf_fm_init(auto rules, auto fm) {
  if (al_is_null(rules)) {
    return fm;
  } else {
    return xa_be_x64_leaf_fm_init(al_tail(rules), al_put(fm, al_head(al_head(rules)), true));
  }
}

/// One refinement sweep: drop every candidate that has a source operand which is not a fixnum under fm, returning
/// (fm . changed-p).
[[nodiscard]] AlVal xa_be_x64_leaf_fm_sweep(auto rules, auto fm, auto changed) {
  if (al_is_null(rules)) {
    return al_cons(fm, changed);
  } else {
    const auto r = al_head(rules);
    if (al_truthy(al_get(fm, al_head(r))) &&
      (!(al_truthy(xa_be_x64_leaf_all_fix_p(al_tail(r), fm))))) {
      return xa_be_x64_leaf_fm_sweep(al_tail(rules), al_put(fm, al_head(r), nullptr), true);
    } else {
      return xa_be_x64_leaf_fm_sweep(al_tail(rules), fm, changed);
    }
  }
}

/// Sweep to the greatest fixpoint: each surviving name is a tagged argument, an l.fix.word or in-range integer h.const
/// result, or defined only from surviving names, so by induction over SSA execution it holds a tagged fixnum on every
/// run. 'fail if fuel runs out.
[[nodiscard]] AlVal xa_be_x64_leaf_fm_fix(auto rules, auto fm, auto fuel) {
  const auto r = xa_be_x64_leaf_fm_sweep(rules, fm, nullptr);
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (fuel <= int64_t{0}) {
    return al_sym("fail");
  } else {
    return xa_be_x64_leaf_fm_fix(rules, al_head(r), al_fx_sub(fuel, int64_t{1}));
  }
}

/// Report whether every parameter of ps has AIR type val.
[[nodiscard]] AlVal xa_be_x64_leaf_all_val_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(al_head(ps)), "val"))) {
    return xa_be_x64_leaf_all_val_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// AIR-L half of the leaf proof for export target fn: val parameters and one val result (what the trampoline passes
/// and untags), SSA, whitelisted pure scalar instructions, jump/br/ret/trap terminators, no edge back into the entry
/// block, one value per ret and, for an i64/int return, a tagged fixnum at every ret. Traps stay to
/// xa-be-x64-leaf-clone-ir, which must prove each one unreachable.
[[nodiscard]] AlVal xa_be_x64_leaf_air_ok_p(auto fn, auto params, auto ret_ty) {
  const auto fps = xa_air_fn_params(fn);
  const auto rets = xa_air_fn_rets(fn);
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blks);
  const auto b0 = al_if((nb > int64_t{0}), [&]() { return xa_air_v_blk_at(blks, int64_t{0}); }, [&]() { return nullptr; });
  const auto defs0 = xa_be_x64_leaf_add_defs(fps, AlMap{});
  const auto st = [&]() -> AlVal {
    if (al_is_null(b0) ||
      al_eq(defs0, al_sym("fail")) ||
      (!al_truthy(xa_be_x64_leaf_all_val_p(fps))) ||
      (!(al_is_pair(rets) &&
        al_is_null(al_tail(rets)) &&
        al_truthy(xa_air_v_type_is_p(al_head(rets), "val")))) ||
      (!(xa_list_len(fps) == xa_list_len(params))) ||
      (!(al_equal(xa_be_x64_leaf_names(xa_air_blk_params(b0), nullptr), xa_be_x64_leaf_names(fps, nullptr))))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_air_blks(
        blks,
        int64_t{0},
        nb,
        xa_air_blk_name(b0),
        al_list(
          defs0,
          xa_be_x64_leaf_param_rules(fps, params, nullptr),
          nullptr,
          nullptr,
          AlMap{},
          nullptr
        )
      );
    }
  }();
  const auto srcs = al_if(al_eq(st, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_x64_leaf_edge_srcs(al_nth(int64_t{2}, st), al_nth(int64_t{4}, st), AlMap{}); });
  const auto rules = al_if(al_eq(srcs, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_bparam_rules(al_nth(int64_t{5}, st), srcs, al_nth(int64_t{1}, st)); });
  const auto fm = [&]() -> AlVal {
    if (al_eq(srcs, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_fm_fix(
        rules,
        xa_be_x64_leaf_fm_init(rules, AlMap{}),
        al_fx_add(xa_list_len(rules), int64_t{1})
      );
    }
  }();
  if (al_eq(fm, al_sym("fail"))) {
    return nullptr;
  } else if (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) {
    return xa_be_x64_leaf_all_fix_p(al_nth(int64_t{3}, st), fm);
  } else {
    return true;
  }
}

/// Report whether r is a caller-saved GPR a leaf clone may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, or Win64
/// rax/rcx/rdx/r8..r11 (rdi and rsi are callee-saved on Win64 and strictly forbidden there).
[[nodiscard]] AlVal xa_be_x64_leaf_reg_ok_p_win(auto r, auto win64_p) {
  return (al_is_int(r) &&
    (((r >= int64_t{0}) && (r <= int64_t{2})) ||
      ((!al_truthy(win64_p)) && ((r == int64_t{6}) || (r == int64_t{7}))) ||
      ((r >= int64_t{8}) && (r <= int64_t{11}))));
}

/// Report whether r is a SysV caller-saved scratch GPR.
[[nodiscard]] AlVal xa_be_x64_leaf_reg_ok_p(auto r) {
  return xa_be_x64_leaf_reg_ok_p_win(r, nullptr);
}

/// Report whether x is a caller-saved XMM register: xmm0..xmm15 on SysV, xmm0..xmm5 only on Win64 (xmm6..15 nonvol).
[[nodiscard]] AlVal xa_be_x64_leaf_xmm_ok_p(auto x, auto win64_p) {
  return (al_is_int(x) &&
    (x >= int64_t{0}) &&
    (x <= (al_truthy(win64_p) ? int64_t{5} : int64_t{15})));
}

/// Check one clone instruction: register-only integer or scalar SSE2 ops over ABI-volatile GPRs/XMMs, the RIP-relative
/// load of rt_val_t, align16 padding, ret, and branches to clone labels (keys of lm). Any store, memory load, push/pop,
/// rsp/rbp/callee-saved use, call, gs:/TC access, syscall, division, AVX or external branch fails.
[[nodiscard]] AlVal xa_be_x64_leaf_mins_ok_p_opts(auto ins, auto lm, auto win64_p) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (!al_is_int(op)) {
    return nullptr;
  } else if ((op == int64_t{0}) || (op == int64_t{21}) || (op == int64_t{51}) || (op == int64_t{191})) {
    return true;
  } else if ((op == int64_t{5}) || (op == int64_t{6})) {
    return (al_is_str(al_nth(int64_t{1}, ins)) && al_has(lm, al_nth(int64_t{2}, ins)));
  } else if ((op == int64_t{7}) || (op == int64_t{8})) {
    return al_has(lm, al_nth(int64_t{1}, ins));
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{1},
      int64_t{14},
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{29},
      int64_t{30},
      int64_t{37},
      int64_t{56},
      int64_t{69},
      int64_t{77},
      int64_t{78},
      int64_t{189},
      int64_t{139},
      int64_t{163},
      int64_t{263}
    )
  ))) {
    return al_and(
      xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{1}, ins), win64_p),
      [&]() -> AlVal {
        return xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{2}, ins), win64_p);
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{4},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{34},
      int64_t{35},
      int64_t{36},
      int64_t{57},
      int64_t{58},
      int64_t{61},
      int64_t{62},
      int64_t{67},
      int64_t{137},
      int64_t{183},
      int64_t{138},
      int64_t{207},
      int64_t{141}
    )
  ))) {
    return xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{1}, ins), win64_p);
  } else if (op == int64_t{148}) {
    return al_and(
      xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{1}, ins), win64_p),
      [&]() -> AlVal {
        return al_and(
          xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{2}, ins), win64_p),
          [&]() -> AlVal {
            return xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{3}, ins), win64_p);
          }
        );
      }
    );
  } else if (op == int64_t{76}) {
    return al_and(
      xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{2}, ins), win64_p),
      [&]() -> AlVal {
        return xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{3}, ins), win64_p);
      }
    );
  } else if (op == int64_t{140}) {
    return xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{2}, ins), win64_p);
  } else if (op == int64_t{145}) {
    return al_and(
      xa_be_x64_leaf_in_p(al_nth(int64_t{1}, ins), sexp(int64_t{8}, int64_t{16}, int64_t{32})),
      [&]() -> AlVal {
        return al_and(
          xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{2}, ins), win64_p),
          [&]() -> AlVal {
            return xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{3}, ins), win64_p);
          }
        );
      }
    );
  } else if (op == int64_t{16}) {
    return al_and(
      xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{1}, ins), win64_p),
      [&]() -> AlVal {
        return al_equal(al_nth(int64_t{2}, ins), "rt_val_t");
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{79}, int64_t{92})))) {
    return al_and(
      xa_be_x64_leaf_xmm_ok_p(al_nth(int64_t{1}, ins), win64_p),
      [&]() -> AlVal {
        return xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{2}, ins), win64_p);
      }
    );
  } else if (op == int64_t{80}) {
    return al_and(
      xa_be_x64_leaf_reg_ok_p_win(al_nth(int64_t{1}, ins), win64_p),
      [&]() -> AlVal {
        return xa_be_x64_leaf_xmm_ok_p(al_nth(int64_t{2}, ins), win64_p);
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{83},
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{91},
      int64_t{94},
      int64_t{152},
      int64_t{168},
      int64_t{184},
      int64_t{185},
      int64_t{195}
    )
  ))) {
    return al_and(
      xa_be_x64_leaf_xmm_ok_p(al_nth(int64_t{1}, ins), win64_p),
      [&]() -> AlVal {
        return xa_be_x64_leaf_xmm_ok_p(al_nth(int64_t{2}, ins), win64_p);
      }
    );
  } else {
    return nullptr;
  }
}

/// Check one SysV clone instruction against the register-only allowlist.
[[nodiscard]] AlVal xa_be_x64_leaf_mins_ok_p(auto ins, auto lm) {
  return xa_be_x64_leaf_mins_ok_p_opts(ins, lm, nullptr);
}

/// Report whether IR instruction ins reads the flags (jcc, cmovcc, setcc, adc, sbb).
[[nodiscard]] AlVal xa_be_x64_leaf_flags_use_p(auto ins) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return xa_be_x64_leaf_in_p(
        al_head(ins),
        sexp(int64_t{5}, int64_t{6}, int64_t{29}, int64_t{30}, int64_t{76}, int64_t{140})
      );
    }
  );
}

/// Return the reader-visible flags (CF PF ZF SF OF; AF is read only by LAHF/PUSHF, which no clone holds).
[[nodiscard]] AlVal xa_be_x64_leaf_all_flags() {
  return sexp("cf", "pf", "zf", "sf", "of");
}

/// Return the flags clone instruction ins is architecturally guaranteed to define (SDM). A flag the op leaves
/// undefined (OF after a multi-bit shift, SF/ZF/PF after imul, all but ZF after bsf/bsr) or unaffected (shift by a
/// masked count of 0, any shift by cl, rotates' SF/ZF/PF) is not defined and may still hold its earlier value.
[[nodiscard]] AlVal xa_be_x64_leaf_flags_def(auto ins) {
  const auto op = al_head(ins);
  if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{61},
      int64_t{69},
      int64_t{91},
      int64_t{163}
    )
  ))) {
    return xa_be_x64_leaf_all_flags();
  } else if (op == int64_t{263}) {
    return sexp("cf", "of", "sf", "af", "pf");
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{34}, int64_t{35}, int64_t{36}))) &&
    al_is_int(al_nth(int64_t{2}, ins))) {
    const auto c = (al_nth(int64_t{2}, ins) & int64_t{63});
    if (c == int64_t{0}) {
      return nullptr;
    } else if (c == int64_t{1}) {
      return xa_be_x64_leaf_all_flags();
    } else {
      return sexp("cf", "pf", "zf", "sf");
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{37}, int64_t{77})))) {
    return sexp("cf", "of");
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{78}, int64_t{139})))) {
    return sexp("zf");
  } else if ((al_equal(op, int64_t{137}) || al_equal(op, int64_t{183})) &&
    al_is_int(al_nth(int64_t{2}, ins))) {
    const auto c = (al_nth(int64_t{2}, ins) & (al_equal(op, int64_t{137}) ? int64_t{31} : int64_t{63}));
    if (c == int64_t{0}) {
      return nullptr;
    } else if (c == int64_t{1}) {
      return sexp("cf", "of");
    } else {
      return sexp("cf");
    }
  } else {
    return nullptr;
  }
}

/// Return the elements of xs that are not in ys.
[[nodiscard]] AlVal xa_be_x64_leaf_minus(auto xs, auto ys, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(xs), ys))) {
    return xa_be_x64_leaf_minus(al_tail(xs), ys, acc);
  } else {
    return xa_be_x64_leaf_minus(al_tail(xs), ys, al_cons(al_head(xs), acc));
  }
}

/// Map each label of a body to the instructions that follow it, where a jump to it continues.
[[nodiscard]] AlVal xa_be_x64_leaf_label_tails(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else if (al_is_pair(al_head(xs)) && al_equal(al_head(al_head(xs)), int64_t{0})) {
    return xa_be_x64_leaf_label_tails(
      al_tail(xs),
      al_put(m, al_nth(int64_t{1}, al_head(xs)), al_tail(xs))
    );
  } else {
    return xa_be_x64_leaf_label_tails(al_tail(xs), m);
  }
}

/// Report whether the flags a dropped check left (live) are dead at the head of xs. Walk the one path execution takes
/// (fall through labels, follow jmp via tails, never revisit a label in seen), clearing each flag an instruction is
/// guaranteed to define; succeed once none is left or at ret. A flags reader first (every jcc is one, so the path
/// never forks), a jump outside the body or revisit, an unmodelled op or the end of the body fails.
[[nodiscard]] AlVal xa_be_x64_leaf_flags_dead_p(auto xs, auto live, auto tails, auto seen) {
  if (al_is_null(live)) {
    return true;
  } else if (al_is_null(xs) || (!al_is_pair(al_head(xs)))) {
    return nullptr;
  } else if (al_equal(al_head(al_head(xs)), int64_t{21})) {
    return true;
  } else if (al_equal(al_head(al_head(xs)), int64_t{0})) {
    if (al_has(seen, al_nth(int64_t{1}, al_head(xs)))) {
      return nullptr;
    } else {
      return xa_be_x64_leaf_flags_dead_p(
        al_tail(xs),
        live,
        tails,
        al_put(seen, al_nth(int64_t{1}, al_head(xs)), true)
      );
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(xs)), sexp(int64_t{7}, int64_t{8})))) {
    if ((!(al_has(tails, al_nth(int64_t{1}, al_head(xs))))) ||
      al_has(seen, al_nth(int64_t{1}, al_head(xs)))) {
      return nullptr;
    } else {
      return xa_be_x64_leaf_flags_dead_p(
        al_get(tails, al_nth(int64_t{1}, al_head(xs))),
        live,
        tails,
        al_put(seen, al_nth(int64_t{1}, al_head(xs)), true)
      );
    }
  } else if (al_truthy(xa_be_x64_leaf_flags_use_p(al_head(xs)))) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    al_head(al_head(xs)),
    sexp(
      int64_t{1},
      int64_t{4},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{16},
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{263},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{34},
      int64_t{35},
      int64_t{36},
      int64_t{37},
      int64_t{51},
      int64_t{191},
      int64_t{56},
      int64_t{57},
      int64_t{58},
      int64_t{61},
      int64_t{62},
      int64_t{67},
      int64_t{69},
      int64_t{77},
      int64_t{78},
      int64_t{79},
      int64_t{80},
      int64_t{83},
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{91},
      int64_t{92},
      int64_t{94},
      int64_t{152},
      int64_t{168},
      int64_t{184},
      int64_t{185},
      int64_t{189},
      int64_t{195},
      int64_t{137},
      int64_t{183},
      int64_t{138},
      int64_t{207},
      int64_t{139},
      int64_t{141},
      int64_t{145},
      int64_t{148},
      int64_t{163}
    )
  ))) {
    return xa_be_x64_leaf_flags_dead_p(
      al_tail(xs),
      xa_be_x64_leaf_minus(live, xa_be_x64_leaf_flags_def(al_head(xs)), nullptr),
      tails,
      seen
    );
  } else {
    return nullptr;
  }
}

/// Report whether clone instruction ins may read register r: sources of moves, loads, stores, lea, movsx, mul/div;
/// every register operand of read-modify-write ALU ops, cmov and setcc; rcx for shifts by cl; implicit return regs
/// (rax/rcx/rdx/r8) on ret (op 21). Unknown opcodes fail closed (return t).
[[nodiscard]] AlVal xa_be_x64_leaf_reads_reg_p(auto ins, auto r) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (!al_is_int(op)) {
    return true;
  } else if (al_equal(op, int64_t{21})) {
    return xa_be_x64_leaf_in_p(r, sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{8}));
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{0},
      int64_t{4},
      int64_t{5},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{16},
      int64_t{51},
      int64_t{80},
      int64_t{83},
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{91},
      int64_t{94},
      int64_t{116},
      int64_t{117},
      int64_t{152},
      int64_t{168},
      int64_t{184},
      int64_t{185},
      int64_t{191},
      int64_t{195}
    )
  ))) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{1},
      int64_t{2},
      int64_t{14},
      int64_t{38},
      int64_t{56},
      int64_t{77},
      int64_t{79},
      int64_t{92},
      int64_t{95},
      int64_t{114},
      int64_t{135},
      int64_t{143},
      int64_t{245},
      int64_t{261}
    )
  ))) {
    return al_equal(al_nth(int64_t{2}, ins), r);
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{3}, int64_t{39}, int64_t{136}, int64_t{144})))) {
    return (al_equal(al_nth(int64_t{1}, ins), r) || al_equal(al_nth(int64_t{3}, ins), r));
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{96}, int64_t{115}, int64_t{142})))) {
    return al_equal(al_nth(int64_t{1}, ins), r);
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{40},
      int64_t{42},
      int64_t{44},
      int64_t{120},
      int64_t{148},
      int64_t{187},
      int64_t{196},
      int64_t{197},
      int64_t{246},
      int64_t{247}
    )
  ))) {
    return (al_equal(al_nth(int64_t{2}, ins), r) || al_equal(al_nth(int64_t{3}, ins), r));
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(int64_t{41}, int64_t{43}, int64_t{45}, int64_t{188}, int64_t{248})
  ))) {
    return (al_equal(al_nth(int64_t{1}, ins), r) ||
      al_equal(al_nth(int64_t{2}, ins), r) ||
      al_equal(al_nth(int64_t{3}, ins), r));
  } else if (al_equal(op, int64_t{52})) {
    return al_equal(r, int64_t{0});
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{63}, int64_t{64})))) {
    return (al_equal(al_nth(int64_t{1}, ins), r) || al_equal(r, int64_t{0}));
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{65}, int64_t{66})))) {
    return (al_equal(al_nth(int64_t{1}, ins), r) || al_equal(r, int64_t{0}) || al_equal(r, int64_t{2}));
  } else if (al_equal(op, int64_t{145})) {
    return al_equal(al_nth(int64_t{3}, ins), r);
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{76}, int64_t{140})))) {
    return xa_be_x64_leaf_in_p(r, al_tail(al_tail(ins)));
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{57}, int64_t{58}, int64_t{67})))) {
    return (al_equal(al_nth(int64_t{1}, ins), r) || al_equal(r, int64_t{1}));
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{34},
      int64_t{35},
      int64_t{36},
      int64_t{61},
      int64_t{62},
      int64_t{137},
      int64_t{183},
      int64_t{138},
      int64_t{207},
      int64_t{141}
    )
  ))) {
    return al_equal(al_nth(int64_t{1}, ins), r);
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{29},
      int64_t{30},
      int64_t{37},
      int64_t{69},
      int64_t{78},
      int64_t{139},
      int64_t{163},
      int64_t{189},
      int64_t{263}
    )
  ))) {
    return (al_equal(al_nth(int64_t{1}, ins), r) || al_equal(al_nth(int64_t{2}, ins), r));
  } else {
    return true;
  }
}

/// Report whether any instruction of xs may read register r.
[[nodiscard]] AlVal xa_be_x64_leaf_any_reads_p(auto xs, auto r) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) && al_truthy(xa_be_x64_leaf_reads_reg_p(al_head(xs), r))) {
    return true;
  } else {
    return xa_be_x64_leaf_any_reads_p(al_tail(xs), r);
  }
}

/// Report whether xs starts with the entry stack-overflow guard mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err.
[[nodiscard]] AlVal xa_be_x64_leaf_stack_chk_p(auto xs) {
  return (al_is_pair(xs) &&
    al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_head(xs), al_list(int64_t{70}, int64_t{11}, int64_t{504})) &&
    al_equal(al_nth(int64_t{1}, xs), al_list(int64_t{22}, int64_t{4}, int64_t{11})) &&
    al_equal(al_nth(int64_t{2}, xs), al_list(int64_t{5}, "be", "rt_sb_stack_err")));
}

/// Report whether xs starts with a fixnum tag check test r, 7; jne L of a register in fixr: its low 3 bits are known
/// zero, so the branch is never taken.
[[nodiscard]] AlVal xa_be_x64_leaf_tag_chk_p(auto xs, auto fixr) {
  return al_and(
    al_is_pair(xs),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(xs)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_head(xs)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_nth(int64_t{1}, xs)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_head(al_head(xs)), int64_t{13}),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{2}, al_head(xs)), int64_t{7}),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_leaf_in_p(al_nth(int64_t{1}, al_head(xs)), fixr),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_x64_leaf_in_p(al_head(al_nth(int64_t{1}, xs)), sexp(int64_t{5}, int64_t{6})),
                                [&]() -> AlVal {
                                  return al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, xs)), "ne");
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
  );
}

/// Remove register r from the register list xs.
[[nodiscard]] AlVal xa_be_x64_leaf_drop_reg(auto r, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_equal(al_head(xs), r)) {
    return xa_be_x64_leaf_drop_reg(r, al_tail(xs), acc);
  } else {
    return xa_be_x64_leaf_drop_reg(r, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Drop the provably dead checks from the straight-line head of a clone body (before its first label or any other
/// instruction): the stack guard only at function entry, before any kept instruction (the clone never touches the
/// stack), and tag checks of registers in fixr. A dropped check needs its flags dead (xa-be-x64-leaf-flags-dead-p over
/// the body's label tails). Register copies are kept and update fixr. Returns (stack-guard-dropped-p . body), or 'fail.
[[nodiscard]] AlVal xa_be_x64_leaf_strip_head(auto xs, auto fixr, auto acc, auto sd, auto tails) {
  if (al_is_null(acc) && al_truthy(xa_be_x64_leaf_stack_chk_p(xs))) {
    const auto rest = al_tail(al_tail(al_tail(xs)));
    if (al_truthy(xa_be_x64_leaf_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, AlMap{}))) {
      return xa_be_x64_leaf_strip_head(
        rest,
        xa_be_x64_leaf_drop_reg(int64_t{11}, fixr, nullptr),
        acc,
        true,
        tails
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_be_x64_leaf_tag_chk_p(xs, fixr))) {
    const auto rest = al_tail(al_tail(xs));
    if (al_truthy(xa_be_x64_leaf_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, AlMap{}))) {
      return xa_be_x64_leaf_strip_head(rest, fixr, acc, sd, tails);
    } else {
      return al_sym("fail");
    }
  } else if (al_is_pair(xs) && al_is_pair(al_head(xs)) && al_equal(al_head(al_head(xs)), int64_t{1})) {
    const auto fx2 = xa_be_x64_leaf_drop_reg(al_nth(int64_t{1}, al_head(xs)), fixr, nullptr);
    return xa_be_x64_leaf_strip_head(
      al_tail(xs),
      al_if(al_truthy(xa_be_x64_leaf_in_p(al_nth(int64_t{2}, al_head(xs)), fixr)), [&]() { return al_cons(al_nth(int64_t{1}, al_head(xs)), fx2); }, [&]() { return fx2; }),
      al_cons(al_head(xs), acc),
      sd,
      tails
    );
  } else {
    return al_cons(sd, xa_rev_prepend(acc, xs));
  }
}

/// Remove zero-byte `-g` DWARF statement labels `(0 "xdbg_*")` before cloning so `-g` and non-`-g` produce
/// byte-identical `.text`; any branch to a stripped label fails closed in `xa-be-x64-leaf-reach`.
[[nodiscard]] AlVal xa_be_x64_leaf_strip_dbg(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) &&
    al_equal(al_head(al_head(xs)), int64_t{0}) &&
    al_is_str(al_nth(int64_t{1}, al_head(xs))) &&
    (al_len(al_nth(int64_t{1}, al_head(xs))) >= int64_t{5}) &&
    al_string_eq_at(al_nth(int64_t{1}, al_head(xs)), int64_t{0}, "xdbg_")) {
    return xa_be_x64_leaf_strip_dbg(al_tail(xs), acc);
  } else {
    return xa_be_x64_leaf_strip_dbg(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Remove every `mov qword gs:[224], 0` multi-value-count reset (TC state the C caller never reads).
[[nodiscard]] AlVal xa_be_x64_leaf_strip_gs224(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), al_list(int64_t{150}, int64_t{224}, int64_t{0}))) {
    return xa_be_x64_leaf_strip_gs224(al_tail(xs), acc);
  } else {
    return xa_be_x64_leaf_strip_gs224(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Map every internal label of a function body to its clone label pfx<label>; 'fail on a nil label, a second
/// definition of the entry label flbl, or a duplicate, judged on the emitted label string (used) so an integer label 9
/// and a string label "9" can never share one clone label.
[[nodiscard]] AlVal xa_be_x64_leaf_label_map(auto xs, auto flbl, auto pfx, auto lm, auto used) {
  if (al_is_null(xs)) {
    return lm;
  } else if (al_is_pair(al_head(xs)) && al_equal(al_head(al_head(xs)), int64_t{0})) {
    const auto l = al_nth(int64_t{1}, al_head(xs));
    const auto nl = al_if(al_is_null(l), [&]() { return ""; }, [&]() { return al_cat(pfx, al_str(l)); });
    if (al_is_null(l) || al_equal(l, flbl) || al_has(lm, l) || al_has(used, nl)) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_label_map(
        al_tail(xs),
        flbl,
        pfx,
        al_put(lm, l, nl),
        al_put(used, nl, true)
      );
    }
  } else {
    return xa_be_x64_leaf_label_map(al_tail(xs), flbl, pfx, lm, used);
  }
}

/// Report whether a non-label instruction of xs names label l (a branch, call or address of the function entry).
[[nodiscard]] AlVal xa_be_x64_leaf_refs_p(auto xs, auto l) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) &&
    (!(al_equal(al_head(al_head(xs)), int64_t{0}))) &&
    al_truthy(xa_be_x64_leaf_in_p(l, al_tail(al_head(xs))))) {
    return true;
  } else {
    return xa_be_x64_leaf_refs_p(al_tail(xs), l);
  }
}

/// Split a body into layout-ordered blocks (label . instructions); the first block is labelled cur.
[[nodiscard]] AlVal xa_be_x64_leaf_split(auto xs, auto cur, auto insts, auto blks) {
  if (al_is_null(xs)) {
    return al_reverse(al_cons(al_cons(cur, al_reverse(insts)), blks));
  } else if (al_is_pair(al_head(xs)) && al_equal(al_head(al_head(xs)), int64_t{0})) {
    return xa_be_x64_leaf_split(
      al_tail(xs),
      al_nth(int64_t{1}, al_head(xs)),
      nullptr,
      al_cons(al_cons(cur, al_reverse(insts)), blks)
    );
  } else {
    return xa_be_x64_leaf_split(al_tail(xs), cur, al_cons(al_head(xs), insts), blks);
  }
}

/// Index blocks by label: label -> instructions.
[[nodiscard]] AlVal xa_be_x64_leaf_blk_map(auto blks, auto bm) {
  if (al_is_null(blks)) {
    return bm;
  } else {
    return xa_be_x64_leaf_blk_map(
      al_tail(blks),
      al_put(bm, al_head(al_head(blks)), al_tail(al_head(blks)))
    );
  }
}

/// Map each block label to the label of the next block in layout order (its fallthrough successor).
[[nodiscard]] AlVal xa_be_x64_leaf_next_map(auto blks, auto nm) {
  if (al_is_null(blks) || al_is_null(al_tail(blks))) {
    return nm;
  } else {
    return xa_be_x64_leaf_next_map(
      al_tail(blks),
      al_put(nm, al_head(al_head(blks)), al_head(al_head(al_tail(blks))))
    );
  }
}

/// Scan one block up to its first ret/jmp, returning (successor labels . falls-through-p), or 'fail on a branch to a
/// label outside the clone (lm).
[[nodiscard]] AlVal xa_be_x64_leaf_blk_succs(auto xs, auto lm, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(acc, true);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{21})) {
      return al_cons(acc, nullptr);
    } else if (al_equal(op, int64_t{7}) || al_equal(op, int64_t{8})) {
      if (al_has(lm, al_nth(int64_t{1}, ins))) {
        return al_cons(al_cons(al_nth(int64_t{1}, ins), acc), nullptr);
      } else {
        return al_sym("fail");
      }
    } else if (al_equal(op, int64_t{5}) || al_equal(op, int64_t{6})) {
      if (al_has(lm, al_nth(int64_t{2}, ins))) {
        return xa_be_x64_leaf_blk_succs(al_tail(xs), lm, al_cons(al_nth(int64_t{2}, ins), acc));
      } else {
        return al_sym("fail");
      }
    } else {
      return xa_be_x64_leaf_blk_succs(al_tail(xs), lm, acc);
    }
  }
}

/// Mark every block reachable from the worklist wl in seen, following branches and fallthrough (nxt); 'fail when a
/// reachable block falls off the end of the function or branches outside the clone.
[[nodiscard]] AlVal xa_be_x64_leaf_reach(auto wl, auto bm, auto nxt, auto lm, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else if (al_truthy(al_get(seen, al_head(wl)))) {
    return xa_be_x64_leaf_reach(al_tail(wl), bm, nxt, lm, seen);
  } else {
    const auto sr = xa_be_x64_leaf_blk_succs(al_get(bm, al_head(wl)), lm, nullptr);
    if (al_eq(sr, al_sym("fail"))) {
      return al_sym("fail");
    } else if (al_truthy(al_tail(sr)) && (!(al_has(nxt, al_head(wl))))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_reach(
        xa_rev_prepend(
          al_head(sr),
          al_if(al_truthy(al_tail(sr)), [&]() { return al_cons(al_get(nxt, al_head(wl)), al_tail(wl)); }, [&]() { return al_tail(wl); })
        ),
        bm,
        nxt,
        lm,
        al_put(seen, al_head(wl), true)
      );
    }
  }
}

/// Return the C return conversion placed before each clone ret: untag an i64/int fixnum (sar rax, 3) or map a bool to
/// 0/1 (cmp rax, nil; setne al; movzx eax, al) exactly as the general trampoline unmarshals; void needs none.
[[nodiscard]] AlVal xa_be_x64_leaf_ret_conv(auto ret_ty) {
  if (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) {
    return al_list(al_list(int64_t{36}, int64_t{0}, int64_t{3}));
  } else if (al_equal(ret_ty, "bool")) {
    return al_list(
      al_list(int64_t{10}, int64_t{0}, int64_t{7}),
      al_list(int64_t{140}, "ne", int64_t{0}),
      al_list(int64_t{141}, int64_t{0})
    );
  } else {
    return nullptr;
  }
}

/// Copy one reachable block's instructions onto the reversed clone acc up to its first ret or jmp (later ones are dead;
/// align16 padding is kept), renaming branch targets through lm with short branches widened to rel32 and conv placed
/// before each ret. Returns 'fail when an instruction fails xa-be-x64-leaf-mins-ok-p-opts.
[[nodiscard]] AlVal xa_be_x64_leaf_emit_insts(auto xs, auto lm, auto conv, auto dead, auto win64_p, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_truthy(dead)) {
      return xa_be_x64_leaf_emit_insts(
        al_tail(xs),
        lm,
        conv,
        true,
        win64_p,
        al_if((al_equal(ins, al_list(int64_t{51})) || al_equal(ins, al_list(int64_t{191}))), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
      );
    } else if (!(al_truthy(xa_be_x64_leaf_mins_ok_p_opts(ins, lm, win64_p)))) {
      return al_sym("fail");
    } else if (al_equal(op, int64_t{21})) {
      const auto acc1 = [&]() -> AlVal {
        if (al_equal(conv, sexp(sexp(int64_t{36}, int64_t{0}, int64_t{3}))) && al_is_pair(acc)) {
          const auto prev = al_head(acc);
          if (al_equal(prev, sexp(int64_t{27}, int64_t{0}, int64_t{0})) ||
            al_equal(prev, sexp(int64_t{163}, int64_t{0}, int64_t{0}))) {
            return acc;
          } else if (al_is_pair(prev) &&
            al_equal(al_head(prev), int64_t{4}) &&
            al_equal(al_nth(int64_t{1}, prev), int64_t{0}) &&
            al_is_int(al_nth(int64_t{2}, prev)) &&
            ((al_nth(int64_t{2}, prev) & int64_t{7}) == int64_t{0})) {
            return al_cons(al_list(int64_t{4}, int64_t{0}, al_div(al_nth(int64_t{2}, prev), int64_t{8})), al_tail(acc));
          } else {
            return xa_rev_prepend(conv, acc);
          }
        } else {
          return xa_rev_prepend(conv, acc);
        }
      }();
      return xa_be_x64_leaf_emit_insts(al_tail(xs), lm, conv, true, win64_p, al_cons(ins, acc1));
    } else if (al_equal(op, int64_t{7}) || al_equal(op, int64_t{8})) {
      return xa_be_x64_leaf_emit_insts(
        al_tail(xs),
        lm,
        conv,
        true,
        win64_p,
        al_cons(al_list(int64_t{7}, al_get(lm, al_nth(int64_t{1}, ins))), acc)
      );
    } else if (al_equal(op, int64_t{5}) || al_equal(op, int64_t{6})) {
      return xa_be_x64_leaf_emit_insts(
        al_tail(xs),
        lm,
        conv,
        nullptr,
        win64_p,
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_get(lm, al_nth(int64_t{2}, ins))), acc)
      );
    } else {
      return xa_be_x64_leaf_emit_insts(al_tail(xs), lm, conv, nullptr, win64_p, al_cons(ins, acc));
    }
  }
}

/// Emit the reachable blocks of blks (layout order) onto the reversed clone acc under their clone labels (lm also maps
/// the entry to the clone entry label); 'fail on a whitelist failure.
[[nodiscard]] AlVal xa_be_x64_leaf_emit_blks(auto blks, auto seen, auto lm, auto conv, auto win64_p, auto acc) {
  if (al_is_null(blks)) {
    return acc;
  } else if (al_is_null(al_get(seen, al_head(al_head(blks))))) {
    return xa_be_x64_leaf_emit_blks(al_tail(blks), seen, lm, conv, win64_p, acc);
  } else {
    const auto r = xa_be_x64_leaf_emit_insts(
      al_tail(al_head(blks)),
      lm,
      conv,
      nullptr,
      win64_p,
      al_cons(al_list(int64_t{0}, al_get(lm, al_head(al_head(blks)))), acc)
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_emit_blks(al_tail(blks), seen, lm, conv, win64_p, r);
    }
  }
}

/// Report whether the reversed clone racc ends (past trailing align16 padding) in a ret or jmp, so it can never run
/// into the general trampoline laid out after it.
[[nodiscard]] AlVal xa_be_x64_leaf_ends_p(auto racc) {
  if (al_is_null(racc)) {
    return nullptr;
  } else if (al_equal(al_head(racc), al_list(int64_t{51})) ||
    al_equal(al_head(racc), al_list(int64_t{191}))) {
    return xa_be_x64_leaf_ends_p(al_tail(racc));
  } else {
    return (al_is_pair(al_head(racc)) &&
      (al_equal(al_head(al_head(racc)), int64_t{21}) ||
        al_equal(al_head(al_head(racc)), int64_t{7})));
  }
}

/// Machine-level half of the leaf proof with Win64 volatile-register enforcement when `win64-p` is set.
[[nodiscard]] AlVal xa_be_x64_leaf_clone_ir_opts(auto u_ir, auto flbl, auto leaf_lbl, auto pfx, auto fixr, auto ret_ty, auto win64_p) {
  const auto ir = xa_norm_insts(u_ir);
  const auto body0 = al_if((al_is_pair(ir) && al_equal(al_head(ir), al_list(int64_t{0}, flbl))), [&]() { return xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(al_tail(ir), nullptr), nullptr); }, [&]() { return al_sym("fail"); });
  const auto lm = al_if(al_eq(body0, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_x64_leaf_label_map(body0, flbl, pfx, AlMap{}, AlMap{}); });
  const auto sh = [&]() -> AlVal {
    if (al_eq(lm, al_sym("fail")) || al_truthy(xa_be_x64_leaf_refs_p(body0, flbl))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_strip_head(
        body0,
        fixr,
        nullptr,
        nullptr,
        xa_be_x64_leaf_label_tails(body0, AlMap{})
      );
    }
  }();
  const auto body = al_if(al_eq(sh, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return al_tail(sh); });
  const auto blks = al_if(al_eq(body, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_split(body, flbl, nullptr, nullptr); });
  const auto seen = [&]() -> AlVal {
    if (al_eq(body, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_reach(
        al_list(flbl),
        xa_be_x64_leaf_blk_map(blks, AlMap{}),
        xa_be_x64_leaf_next_map(blks, AlMap{}),
        lm,
        AlMap{}
      );
    }
  }();
  const auto r = [&]() -> AlVal {
    if (al_eq(seen, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_emit_blks(
        blks,
        seen,
        al_put(lm, flbl, leaf_lbl),
        xa_be_x64_leaf_ret_conv(ret_ty),
        win64_p,
        nullptr
      );
    }
  }();
  const auto fwd = al_if(al_eq(r, al_sym("fail")), [&]() { return nullptr; }, [&]() { return al_reverse(r); });
  if ((!(al_eq(r, al_sym("fail")))) &&
    al_truthy(xa_be_x64_leaf_ends_p(r)) &&
    ((!al_truthy(al_head(sh))) ||
      al_truthy(xa_be_x64_leaf_r11_dead_p(
        fwd,
        int64_t{11},
        xa_be_x64_leaf_label_tails(fwd, AlMap{}),
        AlMap{}
      )))) {
    return fwd;
  } else {
    return nullptr;
  }
}

/// SysV wrapper for `xa-be-x64-leaf-clone-ir-opts`.
[[nodiscard]] AlVal xa_be_x64_leaf_clone_ir(auto u_ir, auto flbl, auto leaf_lbl, auto pfx, auto fixr, auto ret_ty) {
  return xa_be_x64_leaf_clone_ir_opts(u_ir, flbl, leaf_lbl, pfx, fixr, ret_ty, nullptr);
}

/// Emit a SysV x86-64 --lib export-c trampoline with explicit `:on-error` sentinel that tries the leaf path first.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_leaf_err(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto on_err, auto clone) {
  return xa_be_x64_leaf_emit_tramp_td(c_sym, alien_fn, params, ret_ty, on_err, clone, nullptr);
}

/// Emit a SysV x86-64 --lib export-c leaf-entry trampoline with default zero error sentinel.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_leaf(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto clone) {
  return xa_be_x64_emit_export_c_tramp_leaf_err(
    c_sym,
    alien_fn,
    params,
    ret_ty,
    int64_t{0},
    clone
  );
}

/// Report whether target descriptor td takes the leaf entry: all x86-64 --lib targets (Linux SysV, Android tc-r15, Win64).
[[nodiscard]] AlVal xa_be_x64_leaf_target_p(auto td) {
  return al_or(al_is_null(td), [&]() -> AlVal { return xa_tgt_x64_p(td); });
}

/// Leading entry label of compiled x86-64 IR list `ir` (skipping any leading alignment directives before `(0 lbl)`).
[[nodiscard]] AlVal xa_be_x64_leaf_first_lbl(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    al_equal(al_head(al_head(ir)), int64_t{0}) &&
    al_is_str(al_nth(int64_t{1}, al_head(ir)))) {
    return al_nth(int64_t{1}, al_head(ir));
  } else if (al_is_pair(al_head(ir)) &&
    al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(ir)), sexp(int64_t{50}, int64_t{51}, int64_t{191})))) {
    return xa_be_x64_leaf_first_lbl(al_tail(ir));
  } else {
    return nullptr;
  }
}

/// Index compiled user function IR lists by entry label, pairing each with its AIR-L function: label -> (fn . ir).
[[nodiscard]] AlVal xa_be_x64_leaf_index(auto funcs, auto irs, auto m) {
  if (al_is_null(funcs) || al_is_null(irs)) {
    return m;
  } else {
    const auto ir = al_head(irs);
    const auto lbl = xa_be_x64_leaf_first_lbl(ir);
    return xa_be_x64_leaf_index(
      al_tail(funcs),
      al_tail(irs),
      al_if(al_is_str(lbl), [&]() { return al_put(m, lbl, al_cons(al_head(funcs), ir)); }, [&]() { return m; })
    );
  }
}

/// Tail-recursively emit each export's trampoline, emitting shared cold TC/gs helpers only when at least one declined
/// export actually references them (`used-out-p`).
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramps_loop_opt(auto exps, auto lib_pfx, auto td, auto fn_lbl_map, auto idx, auto out_p, auto acc) {
  return xa_be_x64_emit_export_c_tramps_loop_opt2(
    exps,
    lib_pfx,
    td,
    fn_lbl_map,
    idx,
    out_p,
    nullptr,
    acc
  );
}

[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramps_loop_opt2(auto exps, auto lib_pfx, auto td, auto fn_lbl_map, auto idx, auto out_p, auto used_out_p, auto acc) {
  if (al_is_null(exps)) {
    const auto base = xa_obj_flatten_irs_rev(al_reverse(acc), nullptr);
    if (al_truthy(out_p) && al_truthy(used_out_p)) {
      return xa_append_fast(
        base,
        xa_be_x64_tramp_shared_helpers(al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_tc_r15_p(td); }))
      );
    } else {
      return base;
    }
  } else {
    const auto d = al_head(exps);
    const auto flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
    const auto lir = al_if(al_is_null(idx), [&]() { return nullptr; }, [&]() { return xa_ffi_cstr_leaf_or_scalar(d, flbl, fn_lbl_map, idx, td); });
    const auto tir = al_if(al_is_null(lir), [&]() { return xa_be_x64_emit_export_c_tramp_lbl_td_opt(d, lib_pfx, flbl, td, out_p); }, [&]() { return lir; });
    return xa_be_x64_emit_export_c_tramps_loop_opt2(
      al_tail(exps),
      lib_pfx,
      td,
      fn_lbl_map,
      idx,
      out_p,
      al_or(used_out_p, [&]() -> AlVal { return al_is_null(lir); }),
      al_cons(tir, acc)
    );
  }
}

/// Legacy wrapper for `xa-be-x64-emit-export-c-tramps-loop-opt`.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramps_loop(auto exps, auto lib_pfx, auto td, auto fn_lbl_map, auto idx, auto acc) {
  return xa_be_x64_emit_export_c_tramps_loop_opt(
    exps,
    lib_pfx,
    td,
    fn_lbl_map,
    idx,
    nullptr,
    acc
  );
}

/// Emit the export-c trampolines of an x86-64 relocatable object for target td: on x86-64 Linux --lib objects every
/// qualifying export gets the TC-free leaf entry in front of its general trampoline, and non-Win64 objects share
/// outlined cold TC save/restore and `gs:` restore helpers across exports.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramps_td_data(auto exps, auto lib_pfx, auto td, auto fn_lbl_map, auto lib_p, auto funcs, auto irs, auto mod_data) {
  const auto out_p = (al_is_pair(exps) && (!((!al_is_null(td)) && al_truthy(xa_tgt_win64_abi_p(td)))));
  const auto idx0 = al_if((al_truthy(lib_p) && al_truthy(xa_be_x64_leaf_target_p(td))), [&]() { return xa_be_x64_leaf_index(funcs, irs, AlMap{}); }, [&]() { return nullptr; });
  const auto md = al_if((al_truthy(idx0) && al_is_pair(mod_data)), [&]() { return xa_be_leaf_mod_data_pack(mod_data); }, [&]() { return nullptr; });
  const auto idx = al_if((al_truthy(idx0) && al_truthy(md)), [&]() { return al_put(idx0, al_sym("xa-leaf-mod-data"), md); }, [&]() { return idx0; });
  return xa_be_x64_emit_export_c_tramps_loop_opt(
    exps,
    lib_pfx,
    td,
    fn_lbl_map,
    idx,
    out_p,
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramps_td(auto exps, auto lib_pfx, auto td, auto fn_lbl_map, auto lib_p, auto funcs, auto irs) {
  return xa_be_x64_emit_export_c_tramps_td_data(
    exps,
    lib_pfx,
    td,
    fn_lbl_map,
    lib_p,
    funcs,
    irs,
    nullptr
  );
}

/// Run the machine-level leaf clone of the self-test function "f" (clone label .Lleaf_t) with tagged registers fixr.
[[nodiscard]] AlVal xa_be_x64_leaf_st_clone(auto ir, auto fixr, auto ret_ty) {
  return xa_be_x64_leaf_clone_ir(ir, "f", ".Lleaf_t", ".Llf_t_", fixr, ret_ty);
}

/// Run the AIR-L leaf proof on the first function of AIR module text src for FFI params and return type ret-ty.
[[nodiscard]] AlVal xa_be_x64_leaf_st_air(auto src, auto params, auto ret_ty) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    throw std::runtime_error(al_str(al_cat("xa-be-x64-leaf-selftest: AIR parse failed: ", al_str(al_tail(pr)))));
  } else {
    return xa_be_x64_leaf_air_ok_p(al_head(xa_air_mod_funcs(al_tail(pr))), params, ret_ty);
  }
}

/// Self-test machine IR: the entry fixnum tag check of rdi, the body mid, then the cold trap block it guards.
[[nodiscard]] AlVal xa_be_x64_leaf_st_ir(auto mid) {
  return xa_append_fast(
    sexp(
      sexp(int64_t{0}, "f"),
      sexp(int64_t{13}, int64_t{7}, int64_t{7}),
      sexp(int64_t{5}, "ne", int64_t{9})
    ),
    xa_append_fast(
      mid,
      sexp(
        sexp(int64_t{0}, int64_t{9}),
        sexp(int64_t{1}, int64_t{6}, int64_t{7}),
        sexp(int64_t{70}, int64_t{11}, int64_t{504}),
        sexp(int64_t{22}, int64_t{4}, int64_t{11}),
        sexp(int64_t{5}, "be", "rt_sb_stack_err"),
        sexp(int64_t{18}, int64_t{5}),
        sexp(int64_t{1}, int64_t{5}, int64_t{4}),
        sexp(int64_t{9}, "rt_err_i64_val"),
        sexp(int64_t{75})
      )
    )
  );
}

/// Self-test AIR-L text: a two-parameter counted loop whose header parameters come from entry-args and step-tail.
[[nodiscard]] AlVal xa_be_x64_leaf_st_loop_src(auto step_tail, auto entry_args) {
  return al_cat("(air-module m (func f ((n val) (a val)) -> (val) (block entry ((n val) (a val)) (jump hd ", al_cat(entry_args, al_cat(")) (block hd ((bn val) (ba val)) (= (w i64) (l.val.bits bn)) (= (c b1) (l.le w (i 0))) (br c done step))", al_cat(" (block step () (= (w2 i64) (l.sub w (i 8))) (= (n2 val) (l.fix.word w2)) ", al_cat(step_tail, ") (block done () (ret ba))))")))));
}

/// Self-test AIR-L function record defining w twice (the AIR parser already rejects that text, so build it directly).
[[nodiscard]] AlVal xa_be_x64_leaf_st_redef_fn() {
  return xa_air_mk_fn(
    "f",
    al_list(al_list("x", "val", nullptr)),
    al_list("val"),
    int64_t{0},
    int64_t{0},
    al_list(
      xa_air_mk_blk(
        int64_t{0},
        "entry",
        al_list(al_list("x", "val", nullptr)),
        al_list(
          xa_air_mk_inst(
            al_list(al_list("w", "i64")),
            "l.val.bits",
            al_list(al_list(al_sym("var"), "x")),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list("w", "i64")),
            "l.add",
            al_list(al_list(al_sym("var"), "w"), al_list(al_sym("imm-i"), int64_t{8})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list("v", "val")),
            "l.fix.word",
            al_list(al_list(al_sym("var"), "w")),
            nullptr,
            nullptr,
            nullptr
          )
        ),
        xa_air_mk_term("ret", al_list(al_list(al_sym("var"), "v")), nullptr, nullptr),
        nullptr
      )
    ),
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
}

/// Self-test AIR-L function record with two blocks named b1 (also built directly): entry jumps to b1 with its fixnum
/// argument; the first b1 traps, the second takes one parameter and returns it.
[[nodiscard]] AlVal xa_be_x64_leaf_st_dup_blk_fn() {
  return xa_air_mk_fn(
    "f",
    al_list(al_list("x", "val", nullptr)),
    al_list("val"),
    int64_t{0},
    int64_t{0},
    al_list(
      xa_air_mk_blk(
        int64_t{0},
        "entry",
        al_list(al_list("x", "val", nullptr)),
        nullptr,
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), "b1", al_list(al_list(al_sym("var"), "x")))),
          nullptr,
          nullptr
        ),
        nullptr
      ),
      xa_air_mk_blk(
        int64_t{1},
        "b1",
        nullptr,
        nullptr,
        xa_air_mk_term(
          "trap",
          al_list(al_list(al_sym("imm-sym"), "i64"), al_list(al_sym("var"), "x")),
          nullptr,
          nullptr
        ),
        nullptr
      ),
      xa_air_mk_blk(
        int64_t{2},
        "b1",
        al_list(al_list("q", "val", nullptr)),
        nullptr,
        xa_air_mk_term("ret", al_list(al_list(al_sym("var"), "q")), nullptr, nullptr),
        nullptr
      )
    ),
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
}

/// Check each self-test case (name actual expected), raising on the first mismatch; returns the number checked.
[[nodiscard]] AlVal xa_be_x64_leaf_st_loop(auto cases, auto n) {
  if (al_is_null(cases)) {
    return n;
  } else if (al_equal(al_nth(int64_t{1}, al_head(cases)), al_nth(int64_t{2}, al_head(cases)))) {
    return xa_be_x64_leaf_st_loop(al_tail(cases), al_fx_add(n, int64_t{1}));
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-x64-leaf-selftest: case ", al_cat(al_nth(int64_t{0}, al_head(cases)), al_cat(" got ", al_str(al_nth(int64_t{1}, al_head(cases))))))));
  }
}

/// Built-in self-test of both leaf proofs on hand-built hostile inputs the backend never emits for real exports
/// (stores, calls, gs:, callee-saved or stack registers, external or entry branches, live traps, flags a dropped check
/// left that a later reader could see, a dropped stack guard's r11, colliding labels, raw immediates into val
/// parameters, non-val signatures, duplicate blocks, non-fixnum returns). Returns "OK <n>" or raises.
[[nodiscard]] AlVal xa_be_x64_leaf_selftest() {
  const auto trap = sexp(
    sexp(int64_t{0}, int64_t{9}),
    sexp(int64_t{1}, int64_t{6}, int64_t{7}),
    sexp(int64_t{70}, int64_t{11}, int64_t{504}),
    sexp(int64_t{22}, int64_t{4}, int64_t{11}),
    sexp(int64_t{5}, "be", "rt_sb_stack_err"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{9}, "rt_err_i64_val"),
    sexp(int64_t{75})
  );
  const auto head = sexp(
    sexp(int64_t{0}, "f"),
    sexp(int64_t{13}, int64_t{7}, int64_t{7}),
    sexp(int64_t{5}, "ne", int64_t{9})
  );
  const auto good = xa_be_x64_leaf_st_ir(
    sexp(
      sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
      sexp(int64_t{150}, int64_t{224}, int64_t{0}),
      sexp(int64_t{21})
    )
  );
  const auto exp_good = sexp(
    sexp(int64_t{0}, ".Lleaf_t"),
    sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
    sexp(int64_t{36}, int64_t{0}, int64_t{3}),
    sexp(int64_t{21})
  );
  const auto i64p = sexp(al_cons("x", "i64"));
  const auto add1 = al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (l_0 i64) (l.val.bits x))", al_cat(" (= (l_1 i64) (l.and l_0 (i 7))) (= (l_2 b1) (l.eq l_1 (i 0))) (br l_2 body_0 lb_1))", al_cat(" (block lb_1 () (trap (sym i64) x)) (block body_0 () (= (l_4 i64) (l.add l_0 (i 8)))", " (= (v3 val) (l.fix.word l_4)) (ret v3))))")));
  const auto retnil = al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const nil))", " (ret v3))))");
  const auto rett = al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const t))", " (ret v3))))");
  const auto ii = sexp(al_cons("n", "i64"), al_cons("a", "i64"));
  const auto ib = sexp(al_cons("n", "i64"), al_cons("a", "bool"));
  const auto cases = xa_append_fast(
    xa_be_x64_leaf_selftest_cases_m(good, exp_good, trap, head),
    xa_be_x64_leaf_selftest_cases_a(add1, retnil, rett, i64p, ii, ib)
  );
  return al_cat("OK ", al_str(xa_be_x64_leaf_st_loop(cases, int64_t{0})));
}

/// Machine-IR leaf-clone test cases for `xa-be-x64-leaf-selftest` (names starting with `M-`).
[[nodiscard]] AlVal xa_be_x64_leaf_selftest_cases_m(auto good, auto exp_good, auto trap, auto head) {
  return al_list(
    al_list("M-ok", xa_be_x64_leaf_st_clone(good, sexp(int64_t{7}), "i64"), exp_good),
    al_list(
      "M-ok-bool-ret",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(sexp(sexp(int64_t{1}, int64_t{0}, int64_t{7}), sexp(int64_t{21}))),
        sexp(int64_t{7}),
        "bool"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{1}, int64_t{0}, int64_t{7}),
        sexp(int64_t{10}, int64_t{0}, int64_t{7}),
        sexp(int64_t{140}, "ne", int64_t{0}),
        sexp(int64_t{141}, int64_t{0}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "M-store",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{7}),
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-call",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{9}, "rt_x"),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-gs-load",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{70}, int64_t{0}, int64_t{8}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-gs-store",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{150}, int64_t{216}, int64_t{0}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-rbx-write",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(sexp(sexp(int64_t{1}, int64_t{3}, int64_t{7}), sexp(int64_t{21}))),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-r12-read",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(sexp(sexp(int64_t{1}, int64_t{0}, int64_t{12}), sexp(int64_t{21}))),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-rsp",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(sexp(sexp(int64_t{12}, int64_t{4}, int64_t{8}), sexp(int64_t{21}))),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-push",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{18}, int64_t{7}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-ext-jcc",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{5}, "e", "rt_foo"),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-entry-loop",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(sexp(sexp(int64_t{7}, "f"))),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list("M-live-trap", xa_be_x64_leaf_st_clone(good, nullptr, "i64"), nullptr),
    al_list(
      "M-flags-after-drop",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(sexp(sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}), sexp(int64_t{21}))),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-fall-off",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(head, sexp(sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}))),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-idiv",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{66}, int64_t{1}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-sse",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{95}, int64_t{0}, int64_t{7}, int64_t{0}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-other-rip",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(sexp(sexp(int64_t{16}, int64_t{0}, "rt_other"), sexp(int64_t{21}))),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-rt-val-t",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(sexp(sexp(int64_t{16}, int64_t{0}, "rt_val_t"), sexp(int64_t{21}))),
        sexp(int64_t{7}),
        "i64"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{16}, int64_t{0}, "rt_val_t"),
        sexp(int64_t{36}, int64_t{0}, int64_t{3}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "M-short-jmp",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{8}, int64_t{20}),
            sexp(int64_t{0}, int64_t{20}),
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{10}, int64_t{7}, int64_t{0}),
        sexp(int64_t{7}, ".Llf_t_20"),
        sexp(int64_t{0}, ".Llf_t_20"),
        sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
        sexp(int64_t{36}, int64_t{0}, int64_t{3}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "M-stack-guard",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(
          sexp(
            sexp(int64_t{0}, "f"),
            sexp(int64_t{70}, int64_t{11}, int64_t{504}),
            sexp(int64_t{22}, int64_t{4}, int64_t{11}),
            sexp(int64_t{5}, "be", "rt_sb_stack_err"),
            sexp(int64_t{13}, int64_t{7}, int64_t{7}),
            sexp(int64_t{5}, "ne", int64_t{9}),
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{21})
          ),
          trap
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      exp_good
    ),
    al_list(
      "M-copy-check",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(
          sexp(
            sexp(int64_t{0}, "f"),
            sexp(int64_t{1}, int64_t{0}, int64_t{7}),
            sexp(int64_t{13}, int64_t{0}, int64_t{7}),
            sexp(int64_t{5}, "ne", int64_t{9}),
            sexp(int64_t{14}, int64_t{0}, int64_t{0}, int64_t{8}),
            sexp(int64_t{21})
          ),
          trap
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{1}, int64_t{0}, int64_t{7}),
        sexp(int64_t{14}, int64_t{0}, int64_t{0}, int64_t{8}),
        sexp(int64_t{36}, int64_t{0}, int64_t{3}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "M-killed-copy",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(
          sexp(
            sexp(int64_t{0}, "f"),
            sexp(int64_t{1}, int64_t{7}, int64_t{6}),
            sexp(int64_t{13}, int64_t{7}, int64_t{7}),
            sexp(int64_t{5}, "ne", int64_t{9}),
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{21})
          ),
          trap
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-r11-guard",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(
          sexp(
            sexp(int64_t{0}, "f"),
            sexp(int64_t{1}, int64_t{11}, int64_t{7}),
            sexp(int64_t{70}, int64_t{11}, int64_t{504}),
            sexp(int64_t{22}, int64_t{4}, int64_t{11}),
            sexp(int64_t{5}, "be", "rt_sb_stack_err"),
            sexp(int64_t{13}, int64_t{11}, int64_t{7}),
            sexp(int64_t{5}, "ne", int64_t{9}),
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{21})
          ),
          trap
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-dup-label",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(good, sexp(sexp(int64_t{0}, int64_t{9}), sexp(int64_t{21}))),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-wrong-entry",
      xa_be_x64_leaf_st_clone(
        al_cons(al_list(int64_t{0}, "g"), al_tail(good)),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-dead-after-ret",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{21}),
            sexp(int64_t{9}, "rt_x"),
            sexp(int64_t{51}),
            sexp(int64_t{0}, int64_t{30}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
        sexp(int64_t{36}, int64_t{0}, int64_t{3}),
        sexp(int64_t{21}),
        sexp(int64_t{51})
      )
    ),
    al_list(
      "M-flags-after-mov",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{1}, int64_t{0}, int64_t{7}),
            sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-flags-after-lea",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{140}, "e", int64_t{0}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-flags-after-lbl",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{0}, int64_t{20}),
            sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-flags-varshift",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{57}, int64_t{0}),
            sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-flags-shift-of-live",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{36}, int64_t{7}, int64_t{3}),
            sexp(int64_t{76}, "o", int64_t{0}, int64_t{1}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-flags-shift-count0",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{36}, int64_t{7}, int64_t{64}),
            sexp(int64_t{140}, "e", int64_t{0}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-flags-ror-partial",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{137}, int64_t{0}, int64_t{3}),
            sexp(int64_t{140}, "e", int64_t{0}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-flags-killed-ok",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{1}, int64_t{0}, int64_t{7}),
            sexp(int64_t{22}, int64_t{0}, int64_t{1}),
            sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{1}, int64_t{0}, int64_t{7}),
        sexp(int64_t{22}, int64_t{0}, int64_t{1}),
        sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
        sexp(int64_t{36}, int64_t{0}, int64_t{3}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "M-flags-sar-imul-ok",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{36}, int64_t{7}, int64_t{3}),
            sexp(int64_t{37}, int64_t{7}, int64_t{6}),
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{36}, int64_t{7}, int64_t{3}),
        sexp(int64_t{37}, int64_t{7}, int64_t{6}),
        sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
        sexp(int64_t{36}, int64_t{0}, int64_t{3}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "M-flags-jmp-ok",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{1}, int64_t{0}, int64_t{7}),
            sexp(int64_t{7}, int64_t{20}),
            sexp(int64_t{51}),
            sexp(int64_t{0}, int64_t{20}),
            sexp(int64_t{28}, int64_t{7}, int64_t{7}),
            sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{1}, int64_t{0}, int64_t{7}),
        sexp(int64_t{7}, ".Llf_t_20"),
        sexp(int64_t{51}),
        sexp(int64_t{0}, ".Llf_t_20"),
        sexp(int64_t{28}, int64_t{7}, int64_t{7}),
        sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
        sexp(int64_t{36}, int64_t{0}, int64_t{3}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "M-flags-jmp-reader",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{1}, int64_t{0}, int64_t{7}),
            sexp(int64_t{7}, int64_t{20}),
            sexp(int64_t{0}, int64_t{20}),
            sexp(int64_t{76}, "e", int64_t{0}, int64_t{1}),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-flags-jmp-cycle",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{7}, int64_t{20}),
            sexp(int64_t{0}, int64_t{20}),
            sexp(int64_t{1}, int64_t{0}, int64_t{7}),
            sexp(int64_t{7}, int64_t{20})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-flags-jmp-out",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(sexp(sexp(int64_t{7}, "rt_x"))),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-stack-after-mov",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(
          sexp(
            sexp(int64_t{0}, "f"),
            sexp(int64_t{1}, int64_t{11}, int64_t{7}),
            sexp(int64_t{70}, int64_t{11}, int64_t{504}),
            sexp(int64_t{22}, int64_t{4}, int64_t{11}),
            sexp(int64_t{5}, "be", "rt_sb_stack_err"),
            sexp(int64_t{1}, int64_t{0}, int64_t{11}),
            sexp(int64_t{21})
          ),
          trap
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-stack-r11-read",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(
          sexp(
            sexp(int64_t{0}, "f"),
            sexp(int64_t{70}, int64_t{11}, int64_t{504}),
            sexp(int64_t{22}, int64_t{4}, int64_t{11}),
            sexp(int64_t{5}, "be", "rt_sb_stack_err"),
            sexp(int64_t{1}, int64_t{0}, int64_t{11}),
            sexp(int64_t{21})
          ),
          trap
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-mixed-label",
      xa_be_x64_leaf_st_clone(
        xa_be_x64_leaf_st_ir(
          sexp(
            sexp(int64_t{10}, int64_t{7}, int64_t{0}),
            sexp(int64_t{5}, "e", "9"),
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{21}),
            sexp(int64_t{0}, "9"),
            sexp(int64_t{21})
          )
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "M-sse-reg-ok",
      xa_be_x64_leaf_st_clone(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{86}, int64_t{0}, int64_t{1}),
          sexp(int64_t{21})
        ),
        nullptr,
        "f64"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{86}, int64_t{0}, int64_t{1}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "M-win64-rdi-bad",
      xa_be_x64_leaf_clone_ir_opts(
        sexp(sexp(int64_t{0}, "f"), sexp(int64_t{1}, int64_t{0}, int64_t{7}), sexp(int64_t{21})),
        "f",
        ".Lleaf_t",
        ".Llf_t_",
        nullptr,
        "i64",
        true
      ),
      nullptr
    ),
    al_list(
      "M-win64-xmm6-bad",
      xa_be_x64_leaf_clone_ir_opts(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{86}, int64_t{0}, int64_t{6}),
          sexp(int64_t{21})
        ),
        "f",
        ".Lleaf_t",
        ".Llf_t_",
        nullptr,
        "f64",
        true
      ),
      nullptr
    ),
    al_list(
      "M-win64-ok",
      xa_be_x64_leaf_clone_ir_opts(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{86}, int64_t{0}, int64_t{1}),
          sexp(int64_t{21})
        ),
        "f",
        ".Lleaf_t",
        ".Llf_t_",
        nullptr,
        "f64",
        true
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{86}, int64_t{0}, int64_t{1}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "M-dbg-transparent",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(
          sexp(
            sexp(int64_t{0}, "f"),
            sexp(int64_t{0}, "xdbg_f_0"),
            sexp(int64_t{13}, int64_t{7}, int64_t{7}),
            sexp(int64_t{5}, "ne", int64_t{9}),
            sexp(int64_t{0}, "xdbg_f_1"),
            sexp(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8}),
            sexp(int64_t{21})
          ),
          trap
        ),
        sexp(int64_t{7}),
        "i64"
      ),
      exp_good
    ),
    al_list(
      "M-stack-r11-def-ok",
      xa_be_x64_leaf_st_clone(
        xa_append_fast(
          sexp(
            sexp(int64_t{0}, "f"),
            sexp(int64_t{70}, int64_t{11}, int64_t{504}),
            sexp(int64_t{22}, int64_t{4}, int64_t{11}),
            sexp(int64_t{5}, "be", "rt_sb_stack_err"),
            sexp(int64_t{4}, int64_t{11}, int64_t{0}),
            sexp(int64_t{79}, int64_t{0}, int64_t{11}),
            sexp(int64_t{21})
          ),
          trap
        ),
        nullptr,
        "f64"
      ),
      sexp(
        sexp(int64_t{0}, ".Lleaf_t"),
        sexp(int64_t{4}, int64_t{11}, int64_t{0}),
        sexp(int64_t{79}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      )
    )
  );
}

/// AIR-source leaf-verifier test cases for `xa-be-x64-leaf-selftest` (names starting with `A-`).
[[nodiscard]] AlVal xa_be_x64_leaf_selftest_cases_a(auto add1, auto retnil, auto rett, auto i64p, auto ii, auto ib) {
  return al_list(
    al_list("A-add1", xa_be_x64_leaf_st_air(add1, i64p, "i64"), true),
    al_list(
      "A-param-not-val",
      xa_be_x64_leaf_st_air(
        al_cat("(air-module m (func f ((x i64)) -> (val) (block entry ((x i64)) (= (v val) (l.fix.word x))", " (ret v))))"),
        i64p,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "A-ret-not-val",
      xa_be_x64_leaf_st_air(
        al_cat("(air-module m (func f ((x val)) -> (i64) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (ret w))))"),
        i64p,
        "bool"
      ),
      nullptr
    ),
    al_list(
      "A-dup-block",
      xa_be_x64_leaf_air_ok_p(xa_be_x64_leaf_st_dup_blk_fn(), i64p, "i64"),
      nullptr
    ),
    al_list("A-nil-ret-i64", xa_be_x64_leaf_st_air(retnil, i64p, "i64"), nullptr),
    al_list("A-nil-ret-bool", xa_be_x64_leaf_st_air(retnil, i64p, "bool"), true),
    al_list("A-t-ret-bool", xa_be_x64_leaf_st_air(rett, i64p, "bool"), true),
    al_list(
      "A-loop-fixpoint",
      xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a"), ii, "i64"),
      true
    ),
    al_list(
      "A-loop-bool-src",
      xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a"), ib, "i64"),
      nullptr
    ),
    al_list(
      "A-raw-imm-src",
      xa_be_x64_leaf_st_air(
        xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n (i 5)"),
        ii,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "A-entry-edge",
      xa_be_x64_leaf_st_air(
        xa_be_x64_leaf_st_loop_src("(jump entry n2 ba)", "n a"),
        ii,
        "i64"
      ),
      nullptr
    ),
    al_list("A-arity", xa_be_x64_leaf_st_air(add1, ii, "i64"), nullptr),
    al_list(
      "A-call",
      xa_be_x64_leaf_st_air(
        al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val))", " (= (r val) (call.rt (sym rt_add2) x x)) (ret r))))"),
        i64p,
        "bool"
      ),
      nullptr
    ),
    al_list(
      "A-div",
      xa_be_x64_leaf_st_air(
        al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (q i64) (l.sdiv w (i 16))) (= (v val) (l.fix.word q)) (ret v))))"),
        i64p,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "A-ssa-redef",
      xa_be_x64_leaf_air_ok_p(xa_be_x64_leaf_st_redef_fn(), i64p, "i64"),
      nullptr
    )
  );
}

/// Emit a Win64 C-ABI 0-arg lifecycle wrapper saving all Win64 nonvol GPRs + xmm6..15 around call target and
/// preserving the caller's GetLastError value across the runtime call (design 5.2: every C-callable entrypoint).
[[nodiscard]] AlVal xa_be_x64_win64_life_wrap0(auto c_sym, auto rt_sym) {
  const auto a0 = xa_be_x64_win64_save_xmms(
    int64_t{6},
    al_list(
      al_list(int64_t{12}, int64_t{4}, int64_t{216}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{6}),
      al_list(int64_t{18}, int64_t{7}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{0}, c_sym)
    )
  );
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{9}, "GetLastError"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{192}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{9}, rt_sym), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{200}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{192}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{9}, "SetLastError"), _x_th_6);
    return al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{200}), _x_th_7);
  }();
  const auto a2 = xa_be_x64_win64_restore_xmms(int64_t{6}, a1);
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{216}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{6}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_9);
    return al_cons(al_list(int64_t{21}), _x_th_10);
  }();
  return al_reverse(a3);
}

/// Emit POSIX tc-r15 internal rt_lib_enter and rt_lib_run_init_on_tc (zero gs:/rdgsbase/wrgsbase/arch_prctl).
[[nodiscard]] AlVal xa_be_x64_emit_tc_r15_lib_helpers() {
  return xa_be_x64_emit_posix_r15_lib_helpers();
}

/// Emit x86-64 library lifecycle wrappers for target descriptor td with optional R2 ext-bytes exports (`eb-p`).
[[nodiscard]] AlVal xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(auto lib_pfx, auto td, auto eb_p) {
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto tc_r15_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_tc_r15_p(td); });
  if (al_truthy(win64_p)) {
    return xa_append_fast(
      al_list(
        al_list(int64_t{0}, al_cat(pfx, "alien_abi_version")),
        al_list(int64_t{4}, int64_t{0}, int64_t{1}),
        al_list(int64_t{21})
      ),
      xa_append_fast(
        xa_be_x64_win64_life_wrap0(al_cat(pfx, "alien_lib_init"), "rt_lib_init"),
        xa_append_fast(
          xa_be_x64_win64_life_wrap0(
            al_cat(pfx, "alien_lib_thread_detach"),
            "rt_lib_thread_detach"
          ),
          xa_append_fast(
            xa_be_x64_win64_life_wrap0(al_cat(pfx, "alien_lib_shutdown"), "rt_lib_shutdown"),
            xa_append_fast(
              xa_be_x64_win64_life_wrap0(al_cat(pfx, "alien_last_error"), "rt_lib_last_error"),
              xa_be_x64_emit_win64_lib_helpers()
            )
          )
        )
      )
    );
  } else if (al_truthy(tc_r15_p)) {
    return xa_append_fast(
      xa_append_fast(
        al_if(al_truthy(eb_p), [&]() { return xa_be_x64_emit_eb_lifecycle_wrappers(pfx); }, [&]() { return nullptr; }),
        al_list(
          al_list(int64_t{0}, al_cat(pfx, "alien_abi_version")),
          al_list(int64_t{4}, int64_t{0}, int64_t{1}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, al_cat(pfx, "alien_lib_init")),
          al_list(int64_t{7}, "rt_lib_init"),
          al_list(int64_t{0}, al_cat(pfx, "alien_lib_thread_detach")),
          al_list(int64_t{7}, "rt_lib_thread_detach"),
          al_list(int64_t{0}, al_cat(pfx, "alien_lib_shutdown")),
          al_list(int64_t{7}, "rt_lib_shutdown"),
          al_list(int64_t{0}, al_cat(pfx, "alien_last_error")),
          al_list(int64_t{7}, "rt_lib_last_error")
        )
      ),
      xa_be_x64_emit_posix_r15_lib_helpers()
    );
  } else {
    return xa_be_x64_emit_lib_lifecycle_wrappers_opt(lib_pfx, eb_p);
  }
}

/// Emit x86-64 library lifecycle wrappers for target descriptor td (SysV, Android-x64 tc-r15, Win64).
[[nodiscard]] AlVal xa_be_x64_emit_lib_lifecycle_wrappers_td(auto lib_pfx, auto td) {
  return xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(lib_pfx, td, true);
}

/// Emit x86-64 standalone C main wrapper for target descriptor td (SysV, Android-x64 tc-r15, Win64).
[[nodiscard]] AlVal xa_be_x64_emit_x64_c_main_td(auto entry_fn_lbl, auto td, auto nursery_bytes) {
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto tc_r15_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_tc_r15_p(td); });
  if (al_truthy(win64_p)) {
    const auto pro = xa_be_x64_win64_save_xmms(
      int64_t{6},
      al_list(
        al_list(int64_t{12}, int64_t{4}, int64_t{216}),
        al_list(int64_t{18}, int64_t{15}),
        al_list(int64_t{18}, int64_t{14}),
        al_list(int64_t{18}, int64_t{13}),
        al_list(int64_t{18}, int64_t{12}),
        al_list(int64_t{18}, int64_t{6}),
        al_list(int64_t{18}, int64_t{7}),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{18}, int64_t{3}),
        al_list(int64_t{0}, "main")
      )
    );
    const auto a0 = xa_append_fast(
      al_reverse(pro),
      al_list(
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{3}, int64_t{4}, int64_t{192}, int64_t{1}),
        al_list(int64_t{3}, int64_t{4}, int64_t{200}, int64_t{2}),
        al_list(int64_t{4}, int64_t{7}, int64_t{131072}),
        al_list(int64_t{9}, "rt_pal_mmap_anon_raw"),
        al_list(int64_t{10}, int64_t{0}, int64_t{0}),
        al_list(int64_t{5}, "le", ".Lx64_cmain_fail"),
        al_list(int64_t{1}, int64_t{15}, int64_t{0}),
        al_list(int64_t{3}, int64_t{15}, int64_t{0}, int64_t{15}),
        al_list(int64_t{9}, "rt_pal_stack_limit_raw"),
        al_list(int64_t{71}, int64_t{504}, int64_t{0}),
        al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{192}),
        al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{200}),
        al_list(int64_t{4}, int64_t{2}, nursery_bytes),
        al_list(int64_t{9}, "rt_init_main_tc"),
        al_list(int64_t{70}, int64_t{12}, int64_t{70016}),
        al_list(int64_t{70}, int64_t{13}, int64_t{70024}),
        al_list(int64_t{4}, int64_t{3}, int64_t{7}),
        al_list(int64_t{4}, int64_t{14}, int64_t{7}),
        al_list(int64_t{4}, int64_t{11}, int64_t{0}),
        al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{11}),
        al_list(int64_t{20}, int64_t{0}),
        al_list(int64_t{20}, int64_t{0}),
        al_list(int64_t{9}, "xa_init_program")
      )
    );
    const auto a1 = [&]() -> AlVal {
      if (al_is_str(entry_fn_lbl) && (al_len(entry_fn_lbl) > int64_t{0})) {
        return xa_append_fast(
          a0,
          al_list(
            al_list(int64_t{9}, "rt_freeze_const_globals"),
            al_list(int64_t{9}, entry_fn_lbl)
          )
        );
      } else {
        return xa_append_fast(a0, al_list(al_list(int64_t{163}, int64_t{0}, int64_t{0})));
      }
    }();
    const auto epi_ok = al_reverse(xa_be_x64_win64_restore_xmms(int64_t{6}, nullptr));
    const auto epi_fl = al_reverse(xa_be_x64_win64_restore_xmms(int64_t{6}, nullptr));
    const auto a2 = xa_append_fast(
      al_list(
        al_list(int64_t{1}, int64_t{11}, int64_t{0}),
        al_list(int64_t{31}, int64_t{11}, int64_t{7}),
        al_list(int64_t{10}, int64_t{11}, int64_t{0}),
        al_list(int64_t{5}, "ne", ".Lx64_cmain_zret"),
        al_list(int64_t{36}, int64_t{0}, int64_t{3}),
        al_list(int64_t{7}, ".Lx64_cmain_ret"),
        al_list(int64_t{0}, ".Lx64_cmain_zret"),
        al_list(int64_t{163}, int64_t{0}, int64_t{0}),
        al_list(int64_t{0}, ".Lx64_cmain_ret"),
        al_list(int64_t{11}, int64_t{4}, int64_t{16})
      ),
      xa_append_fast(
        epi_ok,
        xa_append_fast(
          al_list(
            al_list(int64_t{11}, int64_t{4}, int64_t{216}),
            al_list(int64_t{19}, int64_t{15}),
            al_list(int64_t{19}, int64_t{14}),
            al_list(int64_t{19}, int64_t{13}),
            al_list(int64_t{19}, int64_t{12}),
            al_list(int64_t{19}, int64_t{6}),
            al_list(int64_t{19}, int64_t{7}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{19}, int64_t{3}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, ".Lx64_cmain_fail"),
            al_list(int64_t{4}, int64_t{0}, int64_t{1})
          ),
          xa_append_fast(
            epi_fl,
            al_list(
              al_list(int64_t{11}, int64_t{4}, int64_t{216}),
              al_list(int64_t{19}, int64_t{15}),
              al_list(int64_t{19}, int64_t{14}),
              al_list(int64_t{19}, int64_t{13}),
              al_list(int64_t{19}, int64_t{12}),
              al_list(int64_t{19}, int64_t{6}),
              al_list(int64_t{19}, int64_t{7}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{19}, int64_t{3}),
              al_list(int64_t{21})
            )
          )
        )
      )
    );
    return xa_append_fast(a1, a2);
  } else if (al_truthy(tc_r15_p)) {
    const auto a0 = al_list(
      al_list(int64_t{0}, "main"),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{6}),
      al_list(int64_t{4}, int64_t{7}, int64_t{131072}),
      al_list(int64_t{9}, "rt_pal_mmap_anon_raw"),
      al_list(int64_t{10}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "le", ".Lx64_cmain_fail"),
      al_list(int64_t{1}, int64_t{15}, int64_t{0}),
      al_list(int64_t{3}, int64_t{15}, int64_t{0}, int64_t{15}),
      al_list(int64_t{1}, int64_t{0}, int64_t{4}),
      al_list(int64_t{12}, int64_t{0}, int64_t{6291456}),
      al_list(int64_t{71}, int64_t{504}, int64_t{0}),
      al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}),
      al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{8}),
      al_list(int64_t{4}, int64_t{2}, nursery_bytes),
      al_list(int64_t{9}, "rt_init_main_tc"),
      al_list(int64_t{70}, int64_t{12}, int64_t{70016}),
      al_list(int64_t{70}, int64_t{13}, int64_t{70024}),
      al_list(int64_t{4}, int64_t{3}, int64_t{7}),
      al_list(int64_t{4}, int64_t{14}, int64_t{7}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{9}, "xa_init_program")
    );
    const auto a1 = [&]() -> AlVal {
      if (al_is_str(entry_fn_lbl) && (al_len(entry_fn_lbl) > int64_t{0})) {
        return xa_append_fast(
          a0,
          al_list(
            al_list(int64_t{9}, "rt_freeze_const_globals"),
            al_list(int64_t{9}, entry_fn_lbl)
          )
        );
      } else {
        return xa_append_fast(a0, al_list(al_list(int64_t{163}, int64_t{0}, int64_t{0})));
      }
    }();
    const auto a2 = al_list(
      al_list(int64_t{1}, int64_t{11}, int64_t{0}),
      al_list(int64_t{31}, int64_t{11}, int64_t{7}),
      al_list(int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{5}, "ne", ".Lx64_cmain_zret"),
      al_list(int64_t{36}, int64_t{0}, int64_t{3}),
      al_list(int64_t{7}, ".Lx64_cmain_ret"),
      al_list(int64_t{0}, ".Lx64_cmain_zret"),
      al_list(int64_t{163}, int64_t{0}, int64_t{0}),
      al_list(int64_t{0}, ".Lx64_cmain_ret"),
      al_list(int64_t{11}, int64_t{4}, int64_t{40}),
      al_list(int64_t{19}, int64_t{15}),
      al_list(int64_t{19}, int64_t{14}),
      al_list(int64_t{19}, int64_t{13}),
      al_list(int64_t{19}, int64_t{12}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{19}, int64_t{3}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lx64_cmain_fail"),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{11}, int64_t{4}, int64_t{24}),
      al_list(int64_t{19}, int64_t{15}),
      al_list(int64_t{19}, int64_t{14}),
      al_list(int64_t{19}, int64_t{13}),
      al_list(int64_t{19}, int64_t{12}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{19}, int64_t{3}),
      al_list(int64_t{21})
    );
    return xa_append_fast(a1, a2);
  } else {
    return xa_be_x64_emit_x64_c_main(entry_fn_lbl, nursery_bytes);
  }
}

/// Resolve an Alien function name to its AIR label string using fn-lbl-map (with xfn_ fallback).
[[nodiscard]] AlVal xa_be_x64_resolve_cb_lbl(auto fn_name, auto fn_lbl_map) {
  const auto s = al_str(fn_name);
  const auto h1 = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return xa_sb_get(s, fn_lbl_map); });
  if (!al_is_null(h1)) {
    return al_head(al_tail(h1));
  } else {
    const auto s2 = al_cat("xfn_", s);
    const auto h2 = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return xa_sb_get(s2, fn_lbl_map); });
    if (!al_is_null(h2)) {
      return al_head(al_tail(h2));
    } else {
      return s2;
    }
  }
}

/// Normalize frozen ffi-callback params shaped (name ty) or (name . ty) into (name . ty) pairs for every marshaller.
[[nodiscard]] AlVal xa_be_x64_cb_norm_params(auto params, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    return xa_be_x64_cb_norm_params(
      al_tail(params),
      al_cons(al_if(al_is_pair(p), [&]() { return al_cons(al_head(p), al_sym(xa_be_x64_param_fty(p))); }, [&]() { return p; }), acc)
    );
  }
}

/// Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors ((cb-label alien-fn params ret-ty) ...).
[[nodiscard]] AlVal xa_be_x64_emit_callback_tramps_loop(auto cbs, auto tgt_desc, auto fn_lbl_map, auto acc) {
  if (al_is_null(cbs)) {
    return al_reverse(acc);
  } else {
    const auto cb = al_head(cbs);
    const auto cb_lbl = al_str(al_nth(int64_t{0}, cb));
    const auto afn = al_nth(int64_t{1}, cb);
    const auto params = xa_be_x64_cb_norm_params(al_nth(int64_t{2}, cb), nullptr);
    const auto ret_ty = al_str(al_nth(int64_t{3}, cb));
    const auto flbl = xa_be_x64_resolve_cb_lbl(afn, fn_lbl_map);
    const auto decl = al_list(al_sym("export-c"), cb_lbl, afn, params, ret_ty);
    const auto tir = xa_be_x64_emit_export_c_tramp_lbl_td(decl, "", flbl, tgt_desc);
    return xa_be_x64_emit_callback_tramps_loop(
      al_tail(cbs),
      tgt_desc,
      fn_lbl_map,
      xa_rev_prepend(tir, acc)
    );
  }
}

/// Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors.
[[nodiscard]] AlVal xa_be_x64_emit_callback_tramps(auto cbs, auto tgt_desc, auto fn_lbl_map) {
  if (al_is_null(cbs)) {
    return nullptr;
  } else {
    return xa_be_x64_emit_callback_tramps_loop(cbs, tgt_desc, fn_lbl_map, nullptr);
  }
}

/// Opcode of a 16-byte baseline SSE/SSE2 register-register vector binop, or nil when handled by a multi-op helper.
[[nodiscard]] AlVal xa_be_x64_v_binop_opc_16(auto opstr, auto ety) {
  if (al_equal(opstr, "v.add")) {
    if (al_equal(ety, "f64")) {
      return int64_t{99};
    } else if (al_equal(ety, "f32")) {
      return int64_t{169};
    } else if (al_equal(ety, "i32")) {
      return int64_t{154};
    } else if (al_equal(ety, "i64")) {
      return int64_t{192};
    } else if (al_equal(ety, "i8")) {
      return int64_t{179};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.sub")) {
    if (al_equal(ety, "f64")) {
      return int64_t{194};
    } else if (al_equal(ety, "f32")) {
      return int64_t{198};
    } else if (al_equal(ety, "i32")) {
      return int64_t{199};
    } else if (al_equal(ety, "i64")) {
      return int64_t{193};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.mul")) {
    if (al_equal(ety, "f64")) {
      return int64_t{100};
    } else if (al_equal(ety, "f32")) {
      return int64_t{170};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.div")) {
    if (al_equal(ety, "f64")) {
      return int64_t{208};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.min")) {
    if (al_equal(ety, "f32")) {
      return int64_t{200};
    } else if (al_equal(ety, "f64")) {
      return int64_t{201};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.max")) {
    if (al_equal(ety, "f32")) {
      return int64_t{202};
    } else if (al_equal(ety, "f64")) {
      return int64_t{203};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.cmpeq")) {
    if (al_equal(ety, "i8")) {
      return int64_t{82};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.cmpgt")) {
    if (al_equal(ety, "i8")) {
      return int64_t{181};
    } else if (al_equal(ety, "i32")) {
      return int64_t{204};
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "v.or")) {
    return int64_t{83};
  } else if (al_equal(opstr, "v.and")) {
    return int64_t{195};
  } else if (al_equal(opstr, "v.xor")) {
    return int64_t{168};
  } else {
    return nullptr;
  }
}

/// Register-resident `v.sqrt` of a `(vec f64 2)` or `(vec f64 4)`: one `sqrtpd dst, src` (16 bytes) or AVX `vsqrtpd
/// ymm_dst, ymm_src` (32 bytes, MIR 214), whose destination is write-only, so every register pair (aliased or not) is
/// exact; nil when either side is spilled.
[[nodiscard]] AlVal xa_be_x64_v_fast_sqrt(auto src_op, auto d0_xloc, auto d0_ty, auto loc_map, auto vmap, auto fr, auto st) {
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
  const auto tb = xa_be_x64_v_bytes(d0_ty);
  if ((dx < int64_t{0}) || (sx < int64_t{0})) {
    return nullptr;
  } else if (tb == int64_t{16}) {
    return xa_be_x64_emit(al_list(int64_t{209}, dx, sx), st);
  } else if ((tb == int64_t{32}) && al_equal(al_nth(int64_t{0}, xa_be_x64_vec_info(d0_ty)), "f64")) {
    return xa_be_x64_emit(al_list(int64_t{214}, dx, sx), st);
  } else {
    return nullptr;
  }
}

/// Memory-staged `v.sqrt` of a `(vec f64 2)` in any location: the source loads all 128 bits into the destination
/// register (a spilled destination borrows a saved XMM temporary), `sqrtpd` runs in place and the result is stored.
[[nodiscard]] AlVal xa_be_x64_emit_v_sqrt_mem(auto d0_xloc, auto src_op, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dx = xa_be_x64_op_xmm_id(d0_xloc);
  const auto tx = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, nullptr); });
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto s0 = al_if((dx < int64_t{0}), [&]() { return xa_be_x64_emit_xmm_tmp_save_op(fr, int64_t{98}, tmp0, tx, st); }, [&]() { return st; });
  const auto s1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{209}, tx, tx), _x_th_2);
    return xa_be_x64_store_xmm(d0_xloc, tx, fr, _x_th_3);
  }();
  if (dx < int64_t{0}) {
    return xa_be_x64_emit_xmm_tmp_rest_op(fr, int64_t{97}, tx, tmp0, s1);
  } else {
    return s1;
  }
}

/// Address form of `base + off + disp` for a register-resident v.load / v.store from the base and offset GPR ids `bg`
/// / `og` (-1 outside the general registers), whether the base is a variable (`b-var`), the offset's operand tag
/// `otag`, the immediate offset with the tail displacement folded in (`oimm`, nil unless `otag` is 'imm-i) and that
/// displacement `d0`: 'imm (GPR base + disp) or 'imm-r11 (spilled base loaded into r11), 'sib or 'sib-swap (GPR base and
/// index, swapped for an rsp index), 'b11 or 'b11-swap (spilled base in r11 beside a GPR index), 'o11 (spilled offset in
/// r11 as the index), or nil when no form applies. The emitter (xa-be-x64-v-mem-addr) and the AVX2 dual-width check
/// (xa-be-x64-wide-unlowered-p) share this decision, so they cannot disagree.
[[nodiscard]] AlVal xa_be_x64_v_mem_form(int64_t bg, int64_t og, auto b_var, auto otag, auto oimm, auto d0) {
  if (!al_is_null(oimm)) {
    if (!al_truthy(xa_be_x64_i32_fits(oimm))) {
      return nullptr;
    } else if (bg >= int64_t{0}) {
      return al_sym("imm");
    } else if (al_truthy(b_var)) {
      return al_sym("imm-r11");
    } else {
      return nullptr;
    }
  } else if (!(al_eq(otag, al_sym("var")) && al_truthy(xa_be_x64_i32_fits(d0)))) {
    return nullptr;
  } else if ((bg >= int64_t{0}) && (og >= int64_t{0})) {
    if (!(og == int64_t{4})) {
      return al_sym("sib");
    } else if (!(bg == int64_t{4})) {
      return al_sym("sib-swap");
    } else {
      return nullptr;
    }
  } else if ((og >= int64_t{0}) && al_truthy(b_var)) {
    if (og == int64_t{4}) {
      return al_sym("b11-swap");
    } else {
      return al_sym("b11");
    }
  } else if (bg >= int64_t{0}) {
    return al_sym("o11");
  } else {
    return nullptr;
  }
}

/// Address `base + off + disp` of a register-resident v.load / v.store (`ext`: nil or the `((imm-i disp))` tail
/// xa-be-x64-vsib-fold-fn appends) as `(list base idx disp sc st)` in the form xa-be-x64-v-mem-form picks: an immediate
/// offset folds into disp (idx -1, a base+disp access), a GPR offset is the SIB index (an rsp index trades places with
/// the base), and one spilled base or offset loads into scratch r11 first. nil when neither form applies (the
/// memory-staged lowering takes over).
[[nodiscard]] AlVal xa_be_x64_v_mem_addr(auto op_base, auto op_off, auto ext, auto loc_map, auto vmap, auto fr, auto st) {
  const auto d0 = xa_be_x64_v_ext_disp(ext);
  const auto bg = xa_be_x64_sel_op_gpr(op_base, loc_map, vmap, fr);
  const auto og = xa_be_x64_sel_op_gpr(op_off, loc_map, vmap, fr);
  const auto oimm = al_if(al_eq(xa_air_v_op_tag(op_off), al_sym("imm-i")), [&]() { return (d0 + xa_air_v_op_arg1(op_off)); }, [&]() { return nullptr; });
  const auto form = xa_be_x64_v_mem_form(
    bg,
    og,
    al_eq(xa_air_v_op_tag(op_base), al_sym("var")),
    xa_air_v_op_tag(op_off),
    oimm,
    d0
  );
  if (al_is_null(form)) {
    return nullptr;
  } else if (al_eq(form, al_sym("imm"))) {
    return al_list(bg, int64_t{-1}, oimm, int64_t{0}, st);
  } else if (al_eq(form, al_sym("imm-r11"))) {
    return al_list(
      int64_t{11},
      int64_t{-1},
      oimm,
      int64_t{0},
      xa_be_x64_load_op_gpr(op_base, int64_t{11}, loc_map, vmap, fr, nullptr, nullptr, st)
    );
  } else if (al_eq(form, al_sym("sib"))) {
    return al_list(bg, og, d0, int64_t{0}, st);
  } else if (al_eq(form, al_sym("sib-swap"))) {
    return al_list(og, bg, d0, int64_t{0}, st);
  } else if (al_eq(form, al_sym("b11"))) {
    return al_list(
      int64_t{11},
      og,
      d0,
      int64_t{0},
      xa_be_x64_load_op_gpr(op_base, int64_t{11}, loc_map, vmap, fr, nullptr, nullptr, st)
    );
  } else if (al_eq(form, al_sym("b11-swap"))) {
    return al_list(
      og,
      int64_t{11},
      d0,
      int64_t{0},
      xa_be_x64_load_op_gpr(op_base, int64_t{11}, loc_map, vmap, fr, nullptr, nullptr, st)
    );
  } else {
    return al_list(
      bg,
      int64_t{11},
      d0,
      int64_t{0},
      xa_be_x64_load_op_gpr(op_off, int64_t{11}, loc_map, vmap, fr, nullptr, nullptr, st)
    );
  }
}

/// GPR id of operand `op` under an allocation (`vmap`: AIR name -> vreg id, `loc-map`: vreg id -> location), -1 for a
/// constant or a value outside the general registers: xa-be-x64-sel-op-gpr before the frame exists.
[[nodiscard]] AlVal xa_be_x64_ra_op_gpr(auto op, auto vmap, auto loc_map) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op));
    const auto loc = al_if(al_is_null(vid), [&]() { return nullptr; }, [&]() { return al_get(loc_map, vid); });
    if (al_is_str(loc)) {
      return xa_be_x64_gpr_id(loc);
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// XMM id of operand `op` under an allocation (as xa-be-x64-ra-op-gpr): -1 for a constant or a value placed outside
/// the vector registers, -2 for a variable with no location at all.
[[nodiscard]] AlVal xa_be_x64_ra_op_xmm(auto op, auto vmap, auto loc_map) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op));
    const auto loc = al_if(al_is_null(vid), [&]() { return nullptr; }, [&]() { return al_get(loc_map, vid); });
    if (al_is_null(loc)) {
      return int64_t{-2};
    } else if (al_is_str(loc)) {
      return xa_be_x64_xmm_id(loc);
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// True when 256-bit instruction `ins` of AIR-L function data `valtbl` has no register-resident lowering under the
/// allocation (`vmap`, `loc-map`), mirroring the fast path's failure tests (xa-be-x64-emit-v-fast): a vector operand or
/// result outside the vector registers, a v.load / v.store without an address form (xa-be-x64-v-mem-form: both its
/// base and its variable offset outside the general registers, say), an add / sub / mul / div / xor / or without a VEX
/// form for its lane type, a broadcast without a register-resident form (xa-be-x64-wide-bcast-bad-p), or any other
/// 256-bit op (none occurs in a dual-width arm, so it fails safe). Non-256-bit instructions are never reported.
[[nodiscard]] AlVal xa_be_x64_wide_inst_bad_p(auto ins, auto valtbl, auto vmap, auto loc_map) {
  const auto opstr = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  const auto d0_ty = al_if(al_is_pair(ds), [&]() { return xa_air_v_dst_type(al_head(ds)); }, [&]() { return nullptr; });
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  if (!((al_len(opstr) > int64_t{2}) &&
    (al_at_c<0>(opstr) == int64_t{118}) &&
    (al_at_c<1>(opstr) == int64_t{46}))) {
    return nullptr;
  } else if (!(al_truthy(xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl)))) {
    return nullptr;
  } else if (al_equal(opstr, "v.extract") &&
    al_is_pair(d0_ty) &&
    al_eq(al_head(d0_ty), al_sym("vec")) &&
    (xa_be_x64_v_bytes(d0_ty) == int64_t{16})) {
    const auto k = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, rem)); }, [&]() { return int64_t{-1}; });
    return ((!al_is_pair(rem)) ||
      (xa_be_x64_ra_op_xmm(al_head(rem), vmap, loc_map) < int64_t{0}) ||
      (!(al_equal(k, int64_t{0}) || al_equal(k, int64_t{1}))));
  } else if (al_equal(opstr, "v.movemask")) {
    return al_or(
      (!al_is_pair(rem)),
      [&]() -> AlVal {
        return al_or(
          (xa_be_x64_ra_op_xmm(al_head(rem), vmap, loc_map) < int64_t{0}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto ety = al_nth(int64_t{0}, xa_be_x64_vec_info(xa_air_v_op_type(al_head(rem), valtbl)));
              return (!(al_equal(ety, "i8") || al_equal(ety, "i32") || al_equal(ety, "f64")));
            }();
          }
        );
      }
    );
  } else if (al_is_pair(ds) &&
    (xa_be_x64_ra_op_xmm(
      al_list(al_sym("var"), xa_air_v_dst_name(al_head(ds))),
      vmap,
      loc_map
    ) == int64_t{-1})) {
    return true;
  } else if (al_equal(opstr, "v.load")) {
    return xa_be_x64_wide_mem_bad_p(rem, al_tail(al_tail(rem)), vmap, loc_map);
  } else if (al_equal(opstr, "v.store")) {
    return al_or(
      (!al_is_pair(al_tail(al_tail(rem)))),
      [&]() -> AlVal {
        return al_or(
          (xa_be_x64_ra_op_xmm(al_nth(int64_t{2}, rem), vmap, loc_map) < int64_t{0}),
          [&]() -> AlVal {
            return xa_be_x64_wide_mem_bad_p(rem, al_tail(al_tail(al_tail(rem))), vmap, loc_map);
          }
        );
      }
    );
  } else if (al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.div") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.xor") ||
    al_equal(opstr, "v.or")) {
    return ((!al_is_pair(al_tail(args))) ||
      (xa_be_x64_ra_op_xmm(al_nth(int64_t{0}, args), vmap, loc_map) < int64_t{0}) ||
      (xa_be_x64_ra_op_xmm(al_nth(int64_t{1}, args), vmap, loc_map) < int64_t{0}) ||
      al_is_null(xa_be_x64_v_binop_opc(opstr, al_nth(int64_t{0}, xa_be_x64_vec_info(d0_ty)), int64_t{32})));
  } else if (al_equal(opstr, "v.fma")) {
    return ((!al_is_pair(al_tail(al_tail(args)))) ||
      (xa_be_x64_ra_op_xmm(al_nth(int64_t{0}, args), vmap, loc_map) < int64_t{0}) ||
      (xa_be_x64_ra_op_xmm(al_nth(int64_t{1}, args), vmap, loc_map) < int64_t{0}) ||
      (xa_be_x64_ra_op_xmm(al_nth(int64_t{2}, args), vmap, loc_map) < int64_t{0}) ||
      (!(al_equal(al_nth(int64_t{0}, xa_be_x64_vec_info(d0_ty)), "f64") ||
        al_equal(al_nth(int64_t{0}, xa_be_x64_vec_info(d0_ty)), "f32"))));
  } else if (al_equal(opstr, "v.sqrt")) {
    return ((!al_is_pair(rem)) || (xa_be_x64_ra_op_xmm(al_head(rem), vmap, loc_map) < int64_t{0}));
  } else if (al_equal(opstr, "v.pack")) {
    return ((!al_is_pair(al_tail(rem))) ||
      (xa_be_x64_ra_op_xmm(al_nth(int64_t{0}, rem), vmap, loc_map) < int64_t{0}) ||
      (xa_be_x64_ra_op_xmm(al_nth(int64_t{1}, rem), vmap, loc_map) < int64_t{0}));
  } else if (al_equal(opstr, "v.extract")) {
    return ((!al_is_pair(rem)) || (xa_be_x64_ra_op_xmm(al_head(rem), vmap, loc_map) < int64_t{0}));
  } else if (al_equal(opstr, "v.broadcast")) {
    return xa_be_x64_wide_bcast_bad_p(rem, d0_ty, vmap, loc_map);
  } else {
    return true;
  }
}

/// True when a 256-bit `v.broadcast` of the scalar operand `(car rem)` into `d0-ty` has no register-resident lowering
/// under the allocation, mirroring the 32-byte cases of xa-be-x64-v-fast-broadcast: a zero splat always lowers, an
/// `f64` lane takes a variable (in a register or a slot) or a literal, an `f32` lane a variable, an `i32` / `i64` lane a
/// variable or an integer literal (through r11 when not in a general register), and an `i8` lane only a scalar held in a
/// general register.
[[nodiscard]] AlVal xa_be_x64_wide_bcast_bad_p(auto rem, auto d0_ty, auto vmap, auto loc_map) {
  if (!al_is_pair(rem)) {
    return true;
  } else {
    const auto src = al_head(rem);
    const auto tag = xa_air_v_op_tag(src);
    const auto ety = al_nth(int64_t{0}, xa_be_x64_vec_info(d0_ty));
    if ((al_eq(tag, al_sym("imm-i")) && al_equal(xa_air_v_op_arg1(src), int64_t{0})) ||
      (al_eq(tag, al_sym("imm-f")) && al_equal(xa_air_v_op_arg1(src), "0.0"))) {
      return nullptr;
    } else if (al_equal(ety, "f64")) {
      return (!(al_eq(tag, al_sym("var")) || al_eq(tag, al_sym("imm-f"))));
    } else if (al_equal(ety, "f32")) {
      return (!(al_eq(tag, al_sym("var"))));
    } else if (al_equal(ety, "i32") || al_equal(ety, "i64")) {
      return (!(al_eq(tag, al_sym("var")) || al_eq(tag, al_sym("imm-i"))));
    } else if (al_equal(ety, "i8")) {
      return (xa_be_x64_ra_op_gpr(src, vmap, loc_map) < int64_t{0});
    } else {
      return true;
    }
  }
}

/// True when the base and offset `rem` (then tail `ext`) of a 256-bit v.load / v.store have no address form
/// (xa-be-x64-v-mem-form) under the allocation.
[[nodiscard]] AlVal xa_be_x64_wide_mem_bad_p(auto rem, auto ext, auto vmap, auto loc_map) {
  if (!(al_is_pair(rem) && al_is_pair(al_tail(rem)))) {
    return true;
  } else {
    const auto ob = al_nth(int64_t{0}, rem);
    const auto oo = al_nth(int64_t{1}, rem);
    const auto d0 = xa_be_x64_v_ext_disp(ext);
    const auto oimm = al_if(al_eq(xa_air_v_op_tag(oo), al_sym("imm-i")), [&]() { return (d0 + xa_air_v_op_arg1(oo)); }, [&]() { return nullptr; });
    return al_is_null(xa_be_x64_v_mem_form(
      xa_be_x64_ra_op_gpr(ob, vmap, loc_map),
      xa_be_x64_ra_op_gpr(oo, vmap, loc_map),
      al_eq(xa_air_v_op_tag(ob), al_sym("var")),
      xa_air_v_op_tag(oo),
      oimm,
      d0
    ));
  }
}

/// True when some 256-bit value of AIR-L function `air-fn` (a block parameter included, which moves on edges as a
/// "ymmN" register) is placed outside the vector registers, or some 256-bit instruction has no register-resident
/// lowering (xa-be-x64-wide-inst-bad-p), under the allocation (`vmap`, `loc-map`): a dual-width AVX2 function must then
/// drop its 256-bit arms (xa-be-x64-ra-remat-ipra) instead of failing to compile.
[[nodiscard]] AlVal xa_be_x64_wide_unlowered_p(auto air_fn, auto vmap, auto loc_map) {
  const auto blocks = xa_air_fn_blocks(air_fn);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  return al_or(
    xa_be_x64_wide_spill_loop(
      al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_map_keys(valtbl); }),
      valtbl,
      vmap,
      loc_map
    ),
    [&]() -> AlVal {
      return xa_be_x64_wide_unlowered_blks(blocks, int64_t{0}, al_len(blocks), valtbl, vmap, loc_map);
    }
  );
}

/// True when a 256-bit value among the names `ns` has a location outside the vector registers.
[[nodiscard]] AlVal xa_be_x64_wide_spill_loop(auto ns, auto valtbl, auto vmap, auto loc_map) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_wide_ty_p(xa_air_v_val_type(al_head(ns), valtbl))) &&
    (xa_be_x64_ra_op_xmm(al_list(al_sym("var"), al_head(ns)), vmap, loc_map) == int64_t{-1})) {
    return true;
  } else {
    return xa_be_x64_wide_spill_loop(al_tail(ns), valtbl, vmap, loc_map);
  }
}

/// Scan of xa-be-x64-wide-unlowered-p over blocks b..nb-1.
[[nodiscard]] AlVal xa_be_x64_wide_unlowered_blks(auto blocks, int64_t b, int64_t nb, auto valtbl, auto vmap, auto loc_map) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_wide_unlowered_insts(
    xa_air_blk_insts(al_vec_ref(blocks, b)),
    int64_t{0},
    valtbl,
    vmap,
    loc_map
  ))) {
    return true;
  } else {
    return xa_be_x64_wide_unlowered_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      valtbl,
      vmap,
      loc_map
    );
  }
}

/// Scan of xa-be-x64-wide-unlowered-p over the instructions i.. of one block.
[[nodiscard]] AlVal xa_be_x64_wide_unlowered_insts(auto insts, int64_t i, auto valtbl, auto vmap, auto loc_map) {
  if (i >= al_len(insts)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_wide_inst_bad_p(al_vec_ref(insts, i), valtbl, vmap, loc_map))) {
    return true;
  } else {
    return xa_be_x64_wide_unlowered_insts(insts, al_fx_add(i, int64_t{1}), valtbl, vmap, loc_map);
  }
}

/// SIB vector move kind (xa-enc-vsib-raw) of a `tb`-byte vector with float lanes `fl`: 0 movupd, 1 movdqu, 2 vmovupd,
/// 3 vmovdqu.
[[nodiscard]] AlVal xa_be_x64_v_kind(auto tb, auto fl) {
  return al_fx_add(((tb == int64_t{32}) ? int64_t{2} : int64_t{0}), (al_truthy(fl) ? int64_t{0} : int64_t{1}));
}

/// Displacement of a folded vector address tail (nil or `((imm-i disp))`, see xa-be-x64-vsib-fold-fn), else 0.
[[nodiscard]] AlVal xa_be_x64_v_ext_disp(auto ext) {
  if (al_is_pair(ext)) {
    return xa_air_v_op_arg1(al_head(ext));
  } else {
    return int64_t{0};
  }
}

/// Emit a vector move of XMM/YMM register `x` for address `ad` (xa-be-x64-v-mem-addr): the base+disp opcode `opc`, or
/// the SIB form of kind `k` (210 load, or 211 store when `st-p`; xa-enc-vsib-raw). nil when there is no address.
[[nodiscard]] AlVal xa_be_x64_v_mem_emit(auto ad, auto opc, auto x, auto k, auto st_p) {
  if (al_is_null(ad)) {
    return nullptr;
  } else if (al_nth(int64_t{1}, ad) < int64_t{0}) {
    return xa_be_x64_emit(
      al_if(al_truthy(st_p), [&]() { return al_list(opc, al_nth(int64_t{0}, ad), al_nth(int64_t{2}, ad), x); }, [&]() { return al_list(opc, x, al_nth(int64_t{0}, ad), al_nth(int64_t{2}, ad)); }),
      al_nth(int64_t{4}, ad)
    );
  } else if (al_truthy(st_p)) {
    return xa_be_x64_emit(
      al_list(
        int64_t{211},
        al_nth(int64_t{0}, ad),
        al_nth(int64_t{1}, ad),
        x,
        al_nth(int64_t{2}, ad),
        al_nth(int64_t{3}, ad),
        k
      ),
      al_nth(int64_t{4}, ad)
    );
  } else {
    return xa_be_x64_emit(
      al_list(
        int64_t{210},
        x,
        al_nth(int64_t{0}, ad),
        al_nth(int64_t{1}, ad),
        al_nth(int64_t{2}, ad),
        al_nth(int64_t{3}, ad),
        k
      ),
      al_nth(int64_t{4}, ad)
    );
  }
}

/// Resolve a register-resident SIMD address (xa-be-x64-v-mem-addr) to `(list base-reg disp st)` for an op with only a
/// base+disp memory form (the widening loads): a SIB address is first summed into scratch r11 with one lea.
[[nodiscard]] AlVal xa_be_x64_v_addr(auto op_base, auto op_off, auto ext, auto loc_map, auto vmap, auto fr, auto st) {
  const auto ad = xa_be_x64_v_mem_addr(op_base, op_off, ext, loc_map, vmap, fr, st);
  if (al_is_null(ad)) {
    return nullptr;
  } else if (al_nth(int64_t{1}, ad) < int64_t{0}) {
    return al_list(al_nth(int64_t{0}, ad), al_nth(int64_t{2}, ad), al_nth(int64_t{4}, ad));
  } else {
    return al_list(
      int64_t{11},
      int64_t{0},
      xa_be_x64_emit(
        al_list(
          int64_t{148},
          int64_t{11},
          al_nth(int64_t{0}, ad),
          al_nth(int64_t{1}, ad),
          al_nth(int64_t{3}, ad),
          al_nth(int64_t{2}, ad)
        ),
        al_nth(int64_t{4}, ad)
      )
    );
  }
}

/// Baseline SSE2 4-wide `i32` multiply (pmuludq + pshufd + punpckldq, zero SSE4.1): dx = ax * bx (mod 2^32).
/// Uses `dx` as the second working register when `dx` aliases neither input, so only `xmm15` (free scratch) is needed.
[[nodiscard]] AlVal xa_be_x64_v_fast_i32_mul(auto dx, auto ax, auto bx, auto fr, auto st) {
  const auto reuse_dx = ((!(dx == ax)) && (!(dx == bx)));
  const auto t0 = xa_be_x64_pick_xmm_temp(fr, al_list(dx, ax, bx));
  const auto t1 = al_if(al_truthy(reuse_dx), [&]() { return dx; }, [&]() { return xa_be_x64_pick_xmm_temp(fr, al_list(dx, ax, bx, t0)); });
  const auto tmp0 = xa_be_x64_fr_tmp0(fr);
  const auto tmp1 = xa_be_x64_fr_tmp1(fr);
  const auto s0 = xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, t0, st);
  const auto s1 = al_if(al_truthy(reuse_dx), [&]() { return s0; }, [&]() { return xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp1, t1, s0); });
  const auto s2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{155}, t0, ax, int64_t{245}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{155}, t1, bx, int64_t{245}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{205}, t0, t1), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{152}, t1, ax), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{205}, t1, bx), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{155}, t1, t1, int64_t{8}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{155}, t0, t0, int64_t{8}), _x_th_7);
    return xa_be_x64_emit(al_list(int64_t{206}, t1, t0), _x_th_8);
  }();
  const auto s3 = [&]() -> AlVal {
    if (al_truthy(reuse_dx)) {
      return s2;
    } else {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{152}, dx, t1), _x_th_1);
      return xa_be_x64_emit_xmm_tmp_rest(fr, t1, int64_t{5}, tmp1, _x_th_2);
    }
  }();
  return xa_be_x64_emit_xmm_tmp_rest(fr, t0, int64_t{5}, tmp0, s3);
}

/// Baseline SSE2 4-wide signed `i32` min (`min-p = t`) or max (`min-p = nil`) via pcmpgtd + pxor + pand (zero SSE4.1).
/// Commutes operands when `dx == bx` so only a single scratch register (`xmm15`, free) is needed with zero spills.
[[nodiscard]] AlVal xa_be_x64_v_fast_i32_minmax(auto min_p, auto dx, auto ax, auto bx, auto fr, auto st) {
  if (ax == bx) {
    if (dx == ax) {
      return st;
    } else {
      return xa_be_x64_emit(al_list(int64_t{152}, dx, ax), st);
    }
  } else {
    const auto a = al_if((dx == bx), [&]() { return bx; }, [&]() { return ax; });
    const auto b = al_if((dx == bx), [&]() { return ax; }, [&]() { return bx; });
    const auto t0 = xa_be_x64_pick_xmm_temp(fr, al_list(dx, a, b));
    const auto tmp0 = xa_be_x64_fr_tmp0(fr);
    const auto s0 = xa_be_x64_emit_xmm_tmp_save(fr, int64_t{5}, tmp0, t0, st);
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(min_p)) {
        [[maybe_unused]] const auto _x_th_1 = s0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{152}, t0, b), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{204}, t0, a), _x_th_2);
      } else {
        [[maybe_unused]] const auto _x_th_1 = s0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{152}, t0, a), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{204}, t0, b), _x_th_2);
      }
    }();
    const auto s2 = al_if((dx == a), [&]() { return s1; }, [&]() { return xa_be_x64_emit(al_list(int64_t{152}, dx, a), s1); });
    const auto s3 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{168}, dx, b), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{195}, dx, t0), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{168}, dx, b), _x_th_3);
    }();
    return xa_be_x64_emit_xmm_tmp_rest(fr, t0, int64_t{5}, tmp0, s3);
  }
}

/// Register-resident 16-byte `v.broadcast` for i8, i32, i64, f32, and f64 using baseline SSE2 instructions.
[[nodiscard]] AlVal xa_be_x64_v_fast_broadcast_16(auto ety, auto src_op, auto dx, auto loc_map, auto vmap, auto fr, auto st) {
  const auto tag = xa_air_v_op_tag(src_op);
  if (al_equal(ety, "i8")) {
    const auto sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr);
    if (sg < int64_t{0}) {
      return nullptr;
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, sg), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{31}, int64_t{11}, int64_t{255}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(
        al_list(int64_t{77}, int64_t{11}, int64_t{11}, int64_t{16843009}),
        _x_th_3
      );
      [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{79}, dx, int64_t{11}), _x_th_4);
      return xa_be_x64_emit(al_list(int64_t{155}, dx, dx, int64_t{0}), _x_th_5);
    }
  } else if (al_equal(ety, "i32") || al_equal(ety, "i64")) {
    const auto sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr);
    const auto shuf = (al_equal(ety, "i32") ? int64_t{0} : int64_t{68});
    if (sg >= int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{79}, dx, sg), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{155}, dx, dx, shuf), _x_th_2);
    } else if (al_eq(tag, al_sym("var")) || al_eq(tag, al_sym("imm-i"))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(src_op, int64_t{11}, loc_map, vmap, fr, nullptr, nullptr, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{79}, dx, int64_t{11}), _x_th_2);
      return xa_be_x64_emit(al_list(int64_t{155}, dx, dx, shuf), _x_th_3);
    } else {
      return nullptr;
    }
  } else if (al_equal(ety, "f64")) {
    const auto sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
    if (sx >= int64_t{0}) {
      if (sx == dx) {
        return xa_be_x64_emit(al_list(int64_t{101}, dx, dx), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{152}, dx, sx), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{101}, dx, dx), _x_th_2);
      }
    } else if (al_eq(tag, al_sym("var"))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(src_op, dx, loc_map, vmap, fr, nullptr, _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{101}, dx, dx), _x_th_2);
    } else {
      return nullptr;
    }
  } else if (al_equal(ety, "f32")) {
    const auto sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
    if (sx >= int64_t{0}) {
      return xa_be_x64_emit(al_list(int64_t{155}, dx, sx, int64_t{0}), st);
    } else if (al_eq(tag, al_sym("var"))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm_typed(src_op, "f32", dx, loc_map, vmap, fr, nullptr, _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{155}, dx, dx, int64_t{0}), _x_th_2);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Scalar lane emulation step for `v.min`/`v.max` on integer lanes (`rax`, `r11`) when a vector is spilled, 64-bit or
/// narrower than 16 bytes: i8 / i16 / i32 lanes arrive zero-extended, so both are sign-extended first and the compare
/// is signed like NEON `smin`/`smax`, wasm `min_s`/`max_s` and alien-air-eval.
[[nodiscard]] AlVal xa_be_x64_simd_int_minmax(auto opstr, auto ety, auto st) {
  const auto w = [&]() -> AlVal {
    if (al_equal(ety, "i8")) {
      return int64_t{8};
    } else if (al_equal(ety, "i16")) {
      return int64_t{16};
    } else if (al_equal(ety, "i32")) {
      return int64_t{32};
    } else {
      return int64_t{0};
    }
  }();
  const auto s0 = [&]() -> AlVal {
    if (w > int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{145}, w, int64_t{0}, int64_t{0}), _x_th_1);
      return xa_be_x64_emit(al_list(int64_t{145}, w, int64_t{11}, int64_t{11}), _x_th_2);
    } else {
      return st;
    }
  }();
  const auto cc = (al_equal(opstr, "v.min") ? "g" : "l");
  [[maybe_unused]] const auto _x_th_1 = s0;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{22}, int64_t{0}, int64_t{11}), _x_th_1);
  return xa_be_x64_emit(al_list(int64_t{76}, cc, int64_t{0}, int64_t{11}), _x_th_2);
}

/// SSE opcode of one emulated f32 (`addss`, `mulss`, or packed `subps`/`minps`/`maxps`, exact on a `movss`-loaded lane
/// whose upper lanes are zero) or f64 (`addsd`/`subsd`/`mulsd`/`minsd`/`maxsd`) lane of `v.add`/`v.sub`/`v.mul`/
/// `v.min`/`v.max`, or nil.
[[nodiscard]] AlVal xa_be_x64_simd_flt_lane_opc(auto opstr, auto ety) {
  const auto k = [&]() -> AlVal {
    if (al_equal(opstr, "v.add")) {
      return int64_t{0};
    } else if (al_equal(opstr, "v.sub")) {
      return int64_t{1};
    } else if (al_equal(opstr, "v.mul")) {
      return int64_t{2};
    } else if (al_equal(opstr, "v.min")) {
      return int64_t{3};
    } else if (al_equal(opstr, "v.max")) {
      return int64_t{4};
    } else {
      return int64_t{-1};
    }
  }();
  if (k < int64_t{0}) {
    return nullptr;
  } else if (al_equal(ety, "f32")) {
    return al_nth(k, al_list(int64_t{118}, int64_t{198}, int64_t{119}, int64_t{200}, int64_t{202}));
  } else if (al_equal(ety, "f64")) {
    return al_nth(k, al_list(int64_t{86}, int64_t{87}, int64_t{88}, int64_t{184}, int64_t{185}));
  } else {
    return nullptr;
  }
}

/// One emulated f32/f64 lane `a op b` (opcode `opc`, operand order kept so NaN payloads and min/max selection match the
/// native packed op): loads lane a at [rbp + d-a] into `tx` and lane b at [rbp + d-b] into `t2`, stores the result to d-a.
[[nodiscard]] AlVal xa_be_x64_simd_flt_lane_binop(auto opc, auto ety, auto d_a, auto d_b, auto tx, auto t2, auto st) {
  const auto f32_p = al_equal(ety, "f32");
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(
    al_list((al_truthy(f32_p) ? int64_t{114} : int64_t{95}), tx, int64_t{5}, d_a),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(
    al_list((al_truthy(f32_p) ? int64_t{114} : int64_t{95}), t2, int64_t{5}, d_b),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(opc, tx, t2), _x_th_3);
  return xa_be_x64_emit(
    al_list((al_truthy(f32_p) ? int64_t{115} : int64_t{96}), int64_t{5}, d_a, tx),
    _x_th_4
  );
}

/// Zero-alloc pre-check: true iff `insts[i..n)` contains any `v.load` or `v.store` instruction.
// local
[[nodiscard]] bool xa_be_x64_vsf_insts_vmem_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto op0 = xa_air_inst_op(al_vec_ref(insts, i));
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    if ((al_len(op) >= int64_t{6}) &&
      (al_at_c<0>(op) == int64_t{118}) &&
      (al_equal(op, "v.load") || al_equal(op, "v.store"))) {
      return true;
    } else {
      return xa_be_x64_vsf_insts_vmem_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Zero-alloc pre-check across `blocks[b..nb)`: skips use-count map and pick passes on non-SIMD functions.
// local
[[nodiscard]] bool xa_be_x64_vsf_has_vmem_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto is = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_be_x64_vsf_insts_vmem_p(is, int64_t{0}, al_len(is));
  }())) {
    return true;
  } else {
    return xa_be_x64_vsf_has_vmem_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Fold every `o = l.add x (i c)` (either operand order) or `o = l.sub x (i c)`, with o and x i64, into the v.load /
/// v.store ops that take o as their byte offset when those are all of o's uses and sit in o's block: each then reads
/// `[base + x + c]` (operands `base x (i c)`, a store's value before the tail; xa-be-x64-v-mem-addr) and o's add is
/// gone. x is a raw word, never a GC root, and its live range only grows over o's, which disappears, so register
/// pressure never rises. Runs right before MIR construction; the rebuilt value table keeps later def positions exact.
[[nodiscard]] AlVal xa_be_x64_vsib_fold_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  if ((nb == int64_t{0}) || (!(xa_be_x64_vsf_has_vmem_p(blocks, int64_t{0}, nb)))) {
    return fn;
  } else {
    const auto nbs = xa_be_x64_vsf_blks(
      blocks,
      int64_t{0},
      nb,
      xa_air_fn_valtbl(fn),
      xa_be_x64_count_fn_uses(blocks, nb, nullptr, int64_t{0}),
      nullptr,
      nullptr
    );
    if (al_is_null(nbs)) {
      return fn;
    } else {
      return xa_air_opt_rebuild_fn_bi(fn, nbs, xa_air_fn_blkidx(fn));
    }
  }
}

/// Blocks `blocks[b..)` with their vector addresses folded onto `acc`; nil when no block changed.
[[nodiscard]] AlVal xa_be_x64_vsf_blks(auto blocks, auto b, auto nb, auto valtbl, auto ucm, auto acc, auto chg) {
  if (b >= nb) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto n = xa_air_v_ninsts(insts);
    const auto fm = xa_be_x64_vsf_pick(insts, int64_t{0}, n, valtbl, ucm, AlMap{}, AlMap{});
    const auto ni = al_if((al_len(fm) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_list_to_vec(xa_be_x64_vsf_insts(insts, int64_t{0}, n, fm, nullptr)); });
    return xa_be_x64_vsf_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      valtbl,
      ucm,
      al_cons([&]() -> AlVal {
        if (al_is_null(ni)) {
          return blk;
        } else {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ni,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        }
      }(), acc),
      al_or(chg, [&]() -> AlVal { return (!al_is_null(ni)); })
    );
  }
}

/// Fold candidate of `ins` as `(o x . c)`: `o = l.add x (i c)` (either order) or `o = l.sub x (i c)` (c negated)
/// with o and x i64 and c within i32; nil for anything else.
[[nodiscard]] AlVal xa_be_x64_vsf_cand(auto ins, auto valtbl) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto dsts = xa_air_inst_dsts(ins);
  const auto a = xa_air_inst_args(ins);
  if (!((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
    al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
    al_is_pair(a) &&
    al_is_pair(al_tail(a)) &&
    al_is_null(al_tail(al_tail(a))))) {
    return nullptr;
  } else {
    const auto swap = (al_equal(op, "l.add") && al_eq(xa_air_v_op_tag(al_head(a)), al_sym("imm-i")));
    const auto xo = al_if(al_truthy(swap), [&]() { return al_nth(int64_t{1}, a); }, [&]() { return al_head(a); });
    const auto co = al_if(al_truthy(swap), [&]() { return al_head(a); }, [&]() { return al_nth(int64_t{1}, a); });
    const auto c = al_if(al_eq(xa_air_v_op_tag(co), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(co); }, [&]() { return nullptr; });
    const auto d = [&]() -> AlVal {
      if (!al_is_int(c)) {
        return nullptr;
      } else if (al_equal(op, "l.sub")) {
        return (int64_t{0} - c);
      } else {
        return c;
      }
    }();
    if ((!al_is_null(d)) &&
      al_eq(xa_air_v_op_tag(xo), al_sym("var")) &&
      al_truthy(xa_be_x64_i32_fits(d)) &&
      al_equal(al_str(xa_air_v_val_type(xa_air_v_op_arg1(xo), valtbl)), "i64")) {
      return al_cons(xa_air_v_dst_name(al_head(dsts)), al_cons(xa_air_v_op_arg1(xo), d));
    } else {
      return nullptr;
    }
  }
}

/// The offset variable of a v.load `((type T)) base off` or v.store `((type T)) base off val` with no folded
/// displacement yet, or nil.
[[nodiscard]] AlVal xa_be_x64_vsf_off_var(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto a = xa_air_inst_args(ins);
  const auto rem = al_if((al_is_pair(a) && al_eq(xa_air_v_op_tag(al_head(a)), al_sym("imm-type"))), [&]() { return al_tail(a); }, [&]() { return a; });
  const auto k = [&]() -> AlVal {
    if (al_equal(op, "v.load")) {
      return int64_t{2};
    } else if (al_equal(op, "v.store")) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  }();
  if ((k > int64_t{0}) &&
    (xa_list_len(rem) == k) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, rem)), al_sym("var"))) {
    return xa_air_v_op_arg1(al_nth(int64_t{1}, rem));
  } else {
    return nullptr;
  }
}

/// Scan insts[i..n) collecting fold candidates `cm` (o -> (x . c)) and their vector-offset use counts `km`, then keep
/// the candidates (map o -> (x . c)) whose every use (function-wide count `ucm`) is such an offset in this block.
[[nodiscard]] AlVal xa_be_x64_vsf_pick(auto insts, auto i, auto n, auto valtbl, auto ucm, auto cm, auto km) {
  if (i >= n) {
    return xa_be_x64_vsf_keep(al_map_keys(cm), cm, km, ucm, AlMap{});
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto cd = xa_be_x64_vsf_cand(ins, valtbl);
    const auto ov = xa_be_x64_vsf_off_var(ins);
    return xa_be_x64_vsf_pick(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      ucm,
      al_if(al_is_null(cd), [&]() { return cm; }, [&]() { return al_put(cm, al_head(cd), al_tail(cd)); }),
      al_if(((!al_is_null(ov)) && al_has(cm, ov)), [&]() { return al_put(km, ov, al_fx_add(int64_t{1}, al_if(al_has(km, ov), [&]() { return al_get(km, ov); }, [&]() { return int64_t{0}; }))); }, [&]() { return km; })
    );
  }
}

/// The candidates of `ks` whose vector-offset use count in `km` equals their whole use count in `ucm`.
[[nodiscard]] AlVal xa_be_x64_vsf_keep(auto ks, auto cm, auto km, auto ucm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_has(km, al_head(ks)) &&
    al_equal(al_get(km, al_head(ks)), xa_be_x64_use_cnt(ucm, al_head(ks)))) {
    return xa_be_x64_vsf_keep(
      al_tail(ks),
      cm,
      km,
      ucm,
      al_put(acc, al_head(ks), al_get(cm, al_head(ks)))
    );
  } else {
    return xa_be_x64_vsf_keep(al_tail(ks), cm, km, ucm, acc);
  }
}

/// insts[i..n) as a list with the folded offsets `fm` applied: their defs dropped, each vector use rewritten to
/// `base x ... (i c)`.
[[nodiscard]] AlVal xa_be_x64_vsf_insts(auto insts, auto i, auto n, auto fm, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto ov = xa_be_x64_vsf_off_var(ins);
    if (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_has(fm, xa_air_v_dst_name(al_head(ds)))) {
      return xa_be_x64_vsf_insts(insts, al_fx_add(i, int64_t{1}), n, fm, acc);
    } else if ((!al_is_null(ov)) && al_has(fm, ov)) {
      const auto xc = al_get(fm, ov);
      const auto a = xa_air_inst_args(ins);
      const auto ty_p = al_eq(xa_air_v_op_tag(al_head(a)), al_sym("imm-type"));
      const auto rem = al_if(al_truthy(ty_p), [&]() { return al_tail(a); }, [&]() { return a; });
      const auto nrem = al_cons(al_head(rem), al_cons(al_list(al_sym("var"), al_head(xc)), al_append(al_tail(al_tail(rem)), al_list(al_list(al_sym("imm-i"), al_tail(xc))))));
      return xa_be_x64_vsf_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        fm,
        al_cons(xa_air_mk_inst(
          ds,
          xa_air_inst_op(ins),
          al_if(al_truthy(ty_p), [&]() { return al_cons(al_head(a), nrem); }, [&]() { return nrem; }),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        ), acc)
      );
    } else {
      return xa_be_x64_vsf_insts(insts, al_fx_add(i, int64_t{1}), n, fm, al_cons(ins, acc));
    }
  }
}

/// Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
[[nodiscard]] AlVal xa_be_x64_tier2_max_insts(auto insts, auto i, auto n, auto tgt, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto m = al_if((al_equal(op, "call") || al_equal(op, "call.u")), [&]() { return xa_air_int_tier2_count(xa_air_int_call_layout(ins, tgt)); }, [&]() { return int64_t{0}; });
    return xa_be_x64_tier2_max_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      tgt,
      al_if((m > acc), [&]() { return m; }, [&]() { return acc; })
    );
  }
}

/// Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
[[nodiscard]] AlVal xa_be_x64_tier2_max_blks(auto blks, auto b, auto nb, auto tgt, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto acc1 = xa_be_x64_tier2_max_insts(insts, int64_t{0}, al_len(insts), tgt, acc);
    return xa_be_x64_tier2_max_blks(blks, al_fx_add(b, int64_t{1}), nb, tgt, acc1);
  }
}

/// Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x` under `tgt`.
[[nodiscard]] AlVal xa_be_x64_tier2_out_bytes_tgt(auto x, auto tgt) {
  if ((!(al_is_pair(x) && al_eq(al_head(x), al_sym("air-fn")))) ||
    al_truthy(xa_air_int_win64_p(tgt))) {
    return int64_t{0};
  } else {
    const auto blks = xa_air_fn_blocks(x);
    return xa_air_int_tier2_bytes(xa_be_x64_tier2_max_blks(blks, int64_t{0}, al_len(blks), tgt, int64_t{0}));
  }
}

/// Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
/// rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
[[nodiscard]] AlVal xa_be_x64_tier2_out_bytes(auto x) {
  if (al_is_pair(x) &&
    al_eq(al_head(x), al_sym("air-fn")) &&
    al_truthy(xa_air_w13b_ends_with_p(xa_air_fn_name(x), "_rmv6"))) {
    return int64_t{0};
  } else {
    return xa_be_x64_tier2_out_bytes_tgt(x, xa_air_ra_target_x64());
  }
}

/// True when x86-64 MIR list `xs` loads any incoming Tier-2 parameter from `[rbp + disp]` (`disp >= 16`).
[[nodiscard]] AlVal xa_be_x64_ir_has_tier2_in_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if (((op == int64_t{2}) || (op == int64_t{95})) &&
      al_is_pair(al_tail(ins)) &&
      al_is_pair(al_tail(al_tail(ins))) &&
      al_is_pair(al_tail(al_tail(al_tail(ins)))) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{16})) {
      return true;
    } else {
      return xa_be_x64_ir_has_tier2_in_p(al_tail(xs));
    }
  }
}

/// True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters under `tgt` and must stay framed.
[[nodiscard]] AlVal xa_be_x64_tier2_in_p_tgt(auto x, auto tgt) {
  if (al_is_pair(x) && al_eq(al_head(x), al_sym("air-fn"))) {
    return ((!al_truthy(xa_air_int_win64_p(tgt))) &&
      (xa_air_int_tier2_count(xa_air_int_fn_layout(x, tgt)) > int64_t{0}));
  } else if (al_is_pair(x)) {
    return xa_be_x64_ir_has_tier2_in_p(x);
  } else {
    return nullptr;
  }
}

/// True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
[[nodiscard]] AlVal xa_be_x64_tier2_in_p(auto x) {
  if (al_is_pair(x) &&
    al_eq(al_head(x), al_sym("air-fn")) &&
    al_truthy(xa_air_w13b_ends_with_p(xa_air_fn_name(x), "_rmv6"))) {
    return nullptr;
  } else {
    return xa_be_x64_tier2_in_p_tgt(x, xa_air_ra_target_x64());
  }
}

/// Split entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
[[nodiscard]] AlVal xa_be_x64_entry_split_v2(auto params, auto pos, auto lay, auto loc_map, auto vmap, auto live_m, auto target, auto reg_pairs, auto extras, auto t2_loads, auto has_ex) {
  if (al_is_null(params)) {
    return al_list(al_reverse(reg_pairs), al_reverse(extras), has_ex, al_reverse(t2_loads));
  } else {
    const auto p = al_head(params);
    const auto pname = xa_air_v_param_name(p);
    const auto vid0 = xa_air_ra_vmap_get(vmap, pname);
    const auto vid = al_if(al_is_null(vid0), [&]() { return int64_t{-1}; }, [&]() { return vid0; });
    const auto live_p = al_and((vid >= int64_t{0}), [&]() -> AlVal { return xa_be_x64_live_vid_p(live_m, vid); });
    const auto loc = al_if(al_truthy(live_p), [&]() { return al_get(loc_map, vid); }, [&]() { return nullptr; });
    const auto slot = xa_air_int_arg_slot(lay, pos);
    const auto kind = al_head(slot);
    const auto targs = xa_air_ra_tgt_args(target);
    if (al_eq(kind, al_sym("gpr"))) {
      return xa_be_x64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, al_nth(al_nth(int64_t{1}, slot), targs)), reg_pairs); }),
        extras,
        t2_loads,
        has_ex
      );
    } else if (al_eq(kind, al_sym("fp"))) {
      return xa_be_x64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, al_nth(int64_t{1}, slot)), reg_pairs); }),
        extras,
        t2_loads,
        has_ex
      );
    } else if (al_eq(kind, al_sym("tier2"))) {
      return xa_be_x64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        reg_pairs,
        extras,
        al_if(al_is_null(loc), [&]() { return t2_loads; }, [&]() { return al_cons(al_cons(al_nth(int64_t{1}, slot), loc), t2_loads); }),
        has_ex
      );
    } else if (al_eq(kind, al_sym("extra"))) {
      return xa_be_x64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        reg_pairs,
        al_if(al_is_null(loc), [&]() { return extras; }, [&]() { return al_cons(al_list(al_nth(int64_t{1}, slot), al_nth(int64_t{2}, slot), loc), extras); }),
        t2_loads,
        true
      );
    } else {
      return xa_be_x64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        reg_pairs,
        extras,
        t2_loads,
        has_ex
      );
    }
  }
}

/// Emit loads for incoming Tier-2 stack parameters from `[rbp + 16 + 8*j]` into their RA locations.
[[nodiscard]] AlVal xa_be_x64_load_tier2_params(auto t2_loads, auto fr, auto st) {
  if (al_is_null(t2_loads)) {
    return st;
  } else {
    const auto it = al_head(t2_loads);
    const auto j = al_head(it);
    const auto xloc = xa_be_x64_resolve_loc(al_tail(it), fr);
    const auto disp = al_fx_add(int64_t{16}, al_fx_mul(int64_t{8}, j));
    const auto st1 = [&]() -> AlVal {
      if (al_eq(al_head(xloc), al_sym("xmm"))) {
        return xa_be_x64_emit(al_list(int64_t{95}, al_tail(xloc), int64_t{5}, disp), st);
      } else if (al_eq(al_head(xloc), al_sym("gpr"))) {
        return xa_be_x64_emit(al_list(int64_t{2}, al_tail(xloc), int64_t{5}, disp), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, disp), _x_th_1);
        return xa_be_x64_store_gpr(xloc, int64_t{11}, _x_th_2);
      }
    }();
    return xa_be_x64_load_tier2_params(al_tail(t2_loads), fr, st1);
  }
}

/// Emit entry parameter copies for a `raw-f64-v2` function (Tier-1 XMM8..14 + Tier-2 `[rbp + 16 + 8*j]`).
[[nodiscard]] AlVal xa_be_x64_emit_entry_params_v2(auto air_fn, [[maybe_unused]] auto ra_res, auto loc_map, auto vmap, auto fr, auto target, auto clo_self_vids, auto st) {
  const auto params = xa_air_fn_params(air_fn);
  const auto live_m = xa_be_x64_fr_live_m(fr);
  const auto lay = xa_air_int_fn_layout(air_fn, target);
  const auto sp = xa_be_x64_entry_split_v2(
    params,
    int64_t{0},
    lay,
    loc_map,
    vmap,
    live_m,
    target,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto clo_pairs = xa_be_x64_clo_self_pairs(clo_self_vids, loc_map, live_m, nullptr);
  const auto reg_pairs = xa_append_fast(al_nth(int64_t{0}, sp), clo_pairs);
  const auto extras = al_nth(int64_t{1}, sp);
  const auto has_extra_p = al_nth(int64_t{2}, sp);
  const auto t2_loads = al_nth(int64_t{3}, sp);
  const auto movs = al_if(al_is_null(reg_pairs), [&]() { return nullptr; }, [&]() { return xa_be_x64_resolve_parcopy_fr(reg_pairs, fr); });
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("Entry v2 parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_extra_params(has_extra_p, extras, fr, _x_th_2);
    return xa_be_x64_load_tier2_params(t2_loads, fr, _x_th_3);
  }
}

/// Split call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras n-extra-qwords t2-stores)`.
[[nodiscard]] AlVal xa_be_x64_split_call_args_lay(auto args, auto pos, auto lay, auto vmap, auto loc_map, auto target, auto reg_pairs, auto imm_regs, auto extras, auto max_e, auto t2_stores) {
  if (al_is_null(args)) {
    return al_list(
      al_reverse(reg_pairs),
      al_reverse(imm_regs),
      al_reverse(extras),
      max_e,
      al_reverse(t2_stores)
    );
  } else {
    const auto op = al_head(args);
    const auto tag = xa_air_v_op_tag(op);
    const auto slot = xa_air_int_arg_slot(lay, pos);
    const auto kind = al_head(slot);
    const auto targs = xa_air_ra_tgt_args(target);
    if (al_eq(kind, al_sym("gpr")) || al_eq(kind, al_sym("fp"))) {
      const auto dst_reg = al_if(al_eq(kind, al_sym("gpr")), [&]() { return al_nth(al_nth(int64_t{1}, slot), targs); }, [&]() { return al_nth(int64_t{1}, slot); });
      if (al_eq(tag, al_sym("var"))) {
        const auto loc = al_get(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
        return xa_be_x64_split_call_args_lay(
          al_tail(args),
          al_fx_add(pos, int64_t{1}),
          lay,
          vmap,
          loc_map,
          target,
          al_cons(al_cons(dst_reg, loc), reg_pairs),
          imm_regs,
          extras,
          max_e,
          t2_stores
        );
      } else {
        return xa_be_x64_split_call_args_lay(
          al_tail(args),
          al_fx_add(pos, int64_t{1}),
          lay,
          vmap,
          loc_map,
          target,
          reg_pairs,
          al_cons(al_cons(dst_reg, op), imm_regs),
          extras,
          max_e,
          t2_stores
        );
      }
    } else if (al_eq(kind, al_sym("tier2"))) {
      return xa_be_x64_split_call_args_lay(
        al_tail(args),
        al_fx_add(pos, int64_t{1}),
        lay,
        vmap,
        loc_map,
        target,
        reg_pairs,
        imm_regs,
        extras,
        max_e,
        al_cons(al_cons(al_nth(int64_t{1}, slot), op), t2_stores)
      );
    } else if (al_eq(kind, al_sym("extra"))) {
      const auto ei = al_nth(int64_t{1}, slot);
      const auto rk = al_nth(int64_t{2}, slot);
      const auto ne = al_fx_add(ei, (al_eq(rk, al_sym("simd")) ? int64_t{2} : int64_t{1}));
      return xa_be_x64_split_call_args_lay(
        al_tail(args),
        al_fx_add(pos, int64_t{1}),
        lay,
        vmap,
        loc_map,
        target,
        reg_pairs,
        imm_regs,
        al_cons(al_list(ei, rk, op), extras),
        al_if((ne > max_e), [&]() { return ne; }, [&]() { return max_e; }),
        t2_stores
      );
    } else {
      return xa_be_x64_split_call_args_lay(
        al_tail(args),
        al_fx_add(pos, int64_t{1}),
        lay,
        vmap,
        loc_map,
        target,
        reg_pairs,
        imm_regs,
        extras,
        max_e,
        t2_stores
      );
    }
  }
}

/// Store Tier-2 call arguments into `[rsp + 8*j]` using only scratch `r11` (before Tier-1/ABI register parcopy).
[[nodiscard]] AlVal xa_be_x64_store_tier2_args(auto t2_stores, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(t2_stores)) {
    return st;
  } else {
    const auto it = al_head(t2_stores);
    const auto j = al_head(it);
    const auto op = al_tail(it);
    const auto disp = al_fx_mul(int64_t{8}, j);
    const auto var_p = al_eq(xa_air_v_op_tag(op), al_sym("var"));
    const auto xloc = al_if(al_truthy(var_p), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr); }, [&]() { return nullptr; });
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(var_p) && al_eq(al_head(xloc), al_sym("xmm"))) {
        return xa_be_x64_emit(al_list(int64_t{96}, int64_t{4}, disp, al_tail(xloc)), st);
      } else if (al_truthy(var_p) && al_eq(al_head(xloc), al_sym("mem"))) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_tail(xloc)), _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, disp, int64_t{11}), _x_th_2);
      } else if (al_truthy(var_p) && al_eq(al_head(xloc), al_sym("gpr"))) {
        return xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, disp, al_tail(xloc)), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(op, int64_t{11}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        return xa_be_x64_emit(al_list(int64_t{3}, int64_t{4}, disp, int64_t{11}), _x_th_2);
      }
    }();
    return xa_be_x64_store_tier2_args(al_tail(t2_stores), loc_map, vmap, fr, data_map, st1);
  }
}

/// Set up arguments for a direct call or tailcall carrying `(attr abi ...)`: extras -> Tier-2 `[rsp+8j]` -> parcopy.
[[nodiscard]] AlVal xa_be_x64_emit_abi_args_setup(auto ins, auto args, auto extra_pairs, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto td, auto is_tail_p, auto st) {
  const auto target = xa_air_ra_target_for_x64_td(td);
  const auto lay = xa_air_int_call_layout(ins, target);
  if (al_is_null(lay)) {
    return xa_be_x64_emit_fixed_args_setup(
      args,
      extra_pairs,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else {
    [[maybe_unused]] const auto _chk = [&]() -> AlVal {
      if (al_truthy(is_tail_p) && (xa_air_int_tier2_count(lay) > int64_t{0})) {
        throw std::runtime_error(al_str("x64 Tier-2 tailcall is forbidden (must demote)"));
      } else {
        return nullptr;
      }
    }();
    const auto sp = xa_be_x64_split_call_args_lay(
      args,
      int64_t{0},
      lay,
      vmap,
      loc_map,
      target,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      nullptr
    );
    const auto reg_pairs = xa_append_fast(al_nth(int64_t{0}, sp), extra_pairs);
    const auto imm_regs = al_nth(int64_t{1}, sp);
    const auto extras = al_nth(int64_t{2}, sp);
    const auto n_qwords = al_nth(int64_t{3}, sp);
    const auto t2_stores = al_nth(int64_t{4}, sp);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, _x_th_1);
      return xa_be_x64_store_tier2_args(t2_stores, loc_map, vmap, fr, data_map, _x_th_2);
    }();
    const auto movs = al_if(al_is_null(reg_pairs), [&]() { return nullptr; }, [&]() { return xa_be_x64_resolve_parcopy_fr(reg_pairs, fr); });
    if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
      throw std::runtime_error(al_str(al_cat("ABI call parcopy error: ", al_nth(int64_t{1}, movs))));
    } else {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, _x_th_1);
      return xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, _x_th_2);
    }
  }
}

/// Receive `raw-mv` call results directly from `xmm0..xmm7` and `rax/rdx/rcx/r8` via parallel copies (zero TC access,
/// zero `mv-roots`, zero `gs:[224]` clear).
[[nodiscard]] AlVal xa_be_x64_emit_recv_raw_mv(auto dsts, auto loc_map, auto vmap, auto fr, auto st) {
  const auto sp = xa_be_x64_split_recv_dsts(
    dsts,
    loc_map,
    vmap,
    fr,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto gpr_ra = al_nth(int64_t{0}, sp);
  const auto gpr_live = al_nth(int64_t{2}, sp);
  const auto fp_pairs = al_nth(int64_t{3}, sp);
  const auto fp_movs = al_if(al_is_null(fp_pairs), [&]() { return nullptr; }, [&]() { return xa_be_x64_resolve_parcopy_fr(fp_pairs, fr); });
  const auto st1 = [&]() -> AlVal {
    if (al_is_pair(fp_movs) && al_eq(al_head(fp_movs), al_sym("err"))) {
      throw std::runtime_error(al_str(al_cat("raw-mv recv FP parcopy error: ", al_nth(int64_t{1}, fp_movs))));
    } else {
      return xa_be_x64_emit_parcopy_movs(fp_movs, fr, st);
    }
  }();
  const auto pairs = xa_be_x64_mv_build_parcopy_123(gpr_ra, gpr_live, int64_t{0}, nullptr);
  const auto movs = al_if(al_is_null(pairs), [&]() { return nullptr; }, [&]() { return xa_air_ra_resolve_parcopy(pairs, "r11"); });
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("raw-mv recv GPR parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    return xa_be_x64_emit_parcopy_movs(movs, fr, st1);
  }
}

/// Lower a direct `call` / `call.u` instruction carrying `(attr abi ...)` (`raw-f64-v2` and/or `raw-mv`).
[[nodiscard]] AlVal xa_be_x64_lower_abi_call(auto ins, auto ctx, auto st, auto args, auto dsts, auto data_map, auto loc_map, auto vmap, auto fr, auto valtbl) {
  const auto rdsts = xa_be_x64_mv_live_dsts(dsts, al_at_c<8>(ctx));
  const auto cname = xa_air_v_callee_name(args);
  const auto flbl = xa_be_x64_fn_lbl(cname, al_at_c<0>(ctx));
  const auto td = al_if((al_len(ctx) > int64_t{13}), [&]() { return al_at_c<13>(ctx); }, [&]() { return nullptr; });
  const auto rmv_p = xa_air_int_call_raw_mv_p(ins);
  const auto exact_p = ((!al_truthy(rmv_p)) &&
    (xa_list_len(rdsts) > int64_t{1}) &&
    (!(al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "mv-exact")))));
  const auto st0 = al_if(((xa_list_len(rdsts) > int64_t{1}) && (!al_truthy(rmv_p)) && (!al_truthy(exact_p))), [&]() { return xa_be_x64_emit(al_list(int64_t{150}, int64_t{224}, int64_t{0}), st); }, [&]() { return st; });
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st0;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_abi_args_setup(
      ins,
      al_tail(args),
      nullptr,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      td,
      nullptr,
      _x_th_1
    );
    return xa_be_x64_emit(al_list(int64_t{9}, flbl), _x_th_2);
  }();
  if (al_truthy(rmv_p)) {
    return xa_be_x64_emit_recv_raw_mv(rdsts, loc_map, vmap, fr, st1);
  } else if (al_truthy(exact_p)) {
    return xa_be_x64_emit_recv_exact(rdsts, loc_map, vmap, fr, st1);
  } else {
    return xa_be_x64_mv_post_clear(
      dsts,
      rdsts,
      xa_be_x64_emit_recv_results(rdsts, loc_map, vmap, fr, st1)
    );
  }
}

/// Win64-aware FP return register ceiling for `raw-mv`: 6 on Win64 (`xmm0..xmm5`), 8 on SysV/Android.
[[nodiscard]] AlVal xa_be_x64_raw_mv_fp_limit(auto win64_p) {
  if (al_truthy(win64_p)) {
    return int64_t{6};
  } else {
    return int64_t{8};
  }
}

/// Root symbol of x86-64 MIR dumps: versioned `-v2` with mandatory `(ev 1 (air-fn ...) (tier2-v1 ...))` evidence.
[[nodiscard]] AlVal xa_be_x64_mir_dump_root() {
  return "xa-air-mir-dump-v2";
}

/// Format a list of strings/symbols separated by spaces.
[[nodiscard]] AlVal xa_be_x64_t2_join(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_x64_t2_join(
      al_tail(xs),
      al_if(al_equal(acc, ""), [&]() { return al_head(xs); }, [&]() { return al_cat(acc, al_cat(" ", al_head(xs))); })
    );
  }
}

/// Format `(POS REP CLASS LOC)` entries of layout `lay` for parameter reps `preps`.
[[nodiscard]] AlVal xa_be_x64_t2_fmt_layout(auto preps, auto lay, auto pos, auto acc) {
  if (al_is_null(preps)) {
    return xa_be_x64_t2_join(al_reverse(acc), "");
  } else {
    const auto slot = xa_air_int_arg_slot(lay, pos);
    const auto cls = al_str(al_head(slot));
    const auto loc = [&]() -> AlVal {
      if (al_eq(al_head(slot), al_sym("extra"))) {
        return al_cat("(", al_cat(al_str(al_nth(int64_t{1}, slot)), al_cat(" ", al_cat(al_str(al_nth(int64_t{2}, slot)), ")"))));
      } else if (al_is_pair(al_tail(slot))) {
        return al_str(al_nth(int64_t{1}, slot));
      } else {
        return "nil";
      }
    }();
    const auto item = al_cat("(", al_cat(al_str(pos), al_cat(" ", al_cat(al_str(al_head(preps)), al_cat(" ", al_cat(cls, al_cat(" ", al_cat(loc, ")"))))))));
    return xa_be_x64_t2_fmt_layout(
      al_tail(preps),
      lay,
      al_fx_add(pos, int64_t{1}),
      al_cons(item, acc)
    );
  }
}

/// Scan x86-64 MIR `ninsts` before the first call for `[rbp + 16 + 8*j]` Tier-2 entry loads: `(start end (j idx) ...)`.
[[nodiscard]] AlVal xa_be_x64_t2_scan_entry(auto xs, auto idx, auto start, auto end, auto acc) {
  if (al_is_null(xs)) {
    return al_list(start, end, al_reverse(acc));
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if ((op == int64_t{9}) || (op == int64_t{59})) {
      return al_list(start, end, al_reverse(acc));
    } else if (((op == int64_t{2}) || (op == int64_t{95})) &&
      al_is_pair(al_tail(al_tail(al_tail(ins)))) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{16}) &&
      (al_mod(al_fx_sub(al_nth(int64_t{3}, ins), int64_t{16}), int64_t{8}) == int64_t{0})) {
      const auto j = al_fx_div(al_fx_sub(al_nth(int64_t{3}, ins), int64_t{16}), int64_t{8});
      return xa_be_x64_t2_scan_entry(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        al_if((start < int64_t{0}), [&]() { return idx; }, [&]() { return start; }),
        al_fx_add(idx, int64_t{1}),
        al_cons(al_list(j, idx, al_nth(int64_t{1}, ins)), acc)
      );
    } else {
      return xa_be_x64_t2_scan_entry(al_tail(xs), al_fx_add(idx, int64_t{1}), start, end, acc);
    }
  }
}

/// Scan x86-64 MIR `ninsts` for Tier-2 call sites: `(call-idx callee (j store-idx) ...)`.
[[nodiscard]] AlVal xa_be_x64_t2_scan_calls(auto xs, auto idx, auto cur_stores, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if (((op == int64_t{3}) || (op == int64_t{96})) &&
      al_is_pair(al_tail(al_tail(ins))) &&
      (al_nth(int64_t{1}, ins) == int64_t{4}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
      (al_mod(al_nth(int64_t{2}, ins), int64_t{8}) == int64_t{0})) {
      const auto j = al_fx_div(al_nth(int64_t{2}, ins), int64_t{8});
      return xa_be_x64_t2_scan_calls(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        al_cons(al_cons(j, idx), cur_stores),
        acc
      );
    } else if ((op == int64_t{9}) && al_is_pair(al_tail(ins))) {
      return xa_be_x64_t2_scan_calls(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        nullptr,
        al_if(al_is_null(cur_stores), [&]() { return acc; }, [&]() { return al_cons(al_list(idx, al_str(al_nth(int64_t{1}, ins)), al_reverse(cur_stores)), acc); })
      );
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{7}) ||
      (op == int64_t{21}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60})) {
      return xa_be_x64_t2_scan_calls(al_tail(xs), al_fx_add(idx, int64_t{1}), nullptr, acc);
    } else {
      return xa_be_x64_t2_scan_calls(al_tail(xs), al_fx_add(idx, int64_t{1}), cur_stores, acc);
    }
  }
}

/// Build map `j -> param-name` for incoming Tier-2 slots of `afn` under layout `lay`.
[[nodiscard]] AlVal xa_be_t2_in_vid_map(auto params, auto lay, auto pos, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto slot = xa_air_int_arg_slot(lay, pos);
    return xa_be_t2_in_vid_map(
      al_tail(params),
      lay,
      al_fx_add(pos, int64_t{1}),
      al_if((al_is_pair(slot) && al_eq(al_head(slot), al_sym("tier2"))), [&]() { return al_put(acc, al_nth(int64_t{1}, slot), al_str(xa_air_v_param_name(al_head(params)))); }, [&]() { return acc; })
    );
  }
}

/// Printable AIR operand identifier (`var` name or `"_imm"` for immediates) for `tier2-v1` call slot bindings.
[[nodiscard]] AlVal xa_be_t2_op_vid(auto op) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return al_str(xa_air_v_op_arg1(op));
  } else {
    return "_imm";
  }
}

/// Build map `j -> air-vid` for outgoing Tier-2 argument slots of call args `args` under layout `lay`.
[[nodiscard]] AlVal xa_be_t2_call_vid_map(auto args, auto lay, auto pos, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto slot = xa_air_int_arg_slot(lay, pos);
    return xa_be_t2_call_vid_map(
      al_tail(args),
      lay,
      al_fx_add(pos, int64_t{1}),
      al_if((al_is_pair(slot) && al_eq(al_head(slot), al_sym("tier2"))), [&]() { return al_put(acc, al_nth(int64_t{1}, slot), xa_be_t2_op_vid(al_head(args))); }, [&]() { return acc; })
    );
  }
}

/// Collect ordered list of Tier-2 call `j -> air-vid` maps across all blocks of `afn` under `tgt`.
[[nodiscard]] AlVal xa_be_t2_collect_air_calls(auto blks, auto b, auto nb, auto tgt, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto acc1 = xa_be_t2_collect_air_calls_i(insts, int64_t{0}, al_len(insts), tgt, acc);
    return xa_be_t2_collect_air_calls(blks, al_fx_add(b, int64_t{1}), nb, tgt, acc1);
  }
}

/// Helper for xa-be-t2-collect-air-calls over one block's instructions.
[[nodiscard]] AlVal xa_be_t2_collect_air_calls_i(auto insts, auto i, auto n, auto tgt, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto lay = al_if((al_equal(op, "call") || al_equal(op, "call.u")), [&]() { return xa_air_int_call_layout(ins, tgt); }, [&]() { return nullptr; });
    return xa_be_t2_collect_air_calls_i(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      tgt,
      al_if(((!al_is_null(lay)) && (xa_air_int_tier2_count(lay) > int64_t{0})), [&]() { return al_cons(xa_be_t2_call_vid_map(al_tail(xa_air_inst_args(ins)), lay, int64_t{0}, AlMap{}), acc); }, [&]() { return acc; })
    );
  }
}

/// Format `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` rows from entry-scan output and `in-vmap`.
[[nodiscard]] AlVal xa_be_x64_t2_fmt_entry_rows(auto rows, auto in_vmap, auto acc) {
  if (al_is_null(rows)) {
    return xa_be_x64_t2_join(al_reverse(acc), "");
  } else {
    const auto r = al_head(rows);
    const auto j = al_nth(int64_t{0}, r);
    const auto vid = al_if(al_has(in_vmap, j), [&]() { return al_get(in_vmap, j); }, [&]() { return "_"; });
    return xa_be_x64_t2_fmt_entry_rows(
      al_tail(rows),
      in_vmap,
      al_cons(al_cat("(", al_cat(al_str(j), al_cat(" ", al_cat(xa_ir_sexp_esc(vid), al_cat(" ", al_cat(al_str(al_nth(int64_t{1}, r)), al_cat(" ", al_cat(al_str(al_nth(int64_t{2}, r)), ")")))))))), acc)
    );
  }
}

/// Format `(J AIR-VID MACH-IDX)` slot entries of one call using `cvmap`.
[[nodiscard]] AlVal xa_be_x64_t2_fmt_call_slots(auto ss, auto cvmap, auto acc) {
  if (al_is_null(ss)) {
    return xa_be_x64_t2_join(al_reverse(acc), "");
  } else {
    const auto s = al_head(ss);
    const auto j = al_head(s);
    const auto vid = al_if(((!al_is_null(cvmap)) && al_has(cvmap, j)), [&]() { return al_get(cvmap, j); }, [&]() { return "_"; });
    return xa_be_x64_t2_fmt_call_slots(
      al_tail(ss),
      cvmap,
      al_cons(al_cat("(", al_cat(al_str(j), al_cat(" ", al_cat(xa_ir_sexp_esc(vid), al_cat(" ", al_cat(al_str(al_tail(s)), ")")))))), acc)
    );
  }
}

/// Format call list entries `(BL-INDEX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` for `tier2-v1`.
[[nodiscard]] AlVal xa_be_x64_t2_fmt_calls(auto cs, auto air_cs, auto acc) {
  if (al_is_null(cs)) {
    return xa_be_x64_t2_join(al_reverse(acc), "");
  } else {
    const auto c = al_head(cs);
    const auto ss = al_nth(int64_t{2}, c);
    const auto cvmap = al_if(al_is_pair(air_cs), [&]() { return al_head(air_cs); }, [&]() { return nullptr; });
    const auto sstr = xa_be_x64_t2_fmt_call_slots(ss, cvmap, nullptr);
    const auto item = al_cat("(", al_cat(al_str(al_nth(int64_t{0}, c)), al_cat(" \"", al_cat(al_nth(int64_t{1}, c), al_cat("\" ", al_cat(al_str(xa_list_len(ss)), al_if(al_equal(sstr, ""), [&]() { return ")"; }, [&]() { return al_cat(" ", al_cat(sstr, ")")); })))))));
    return xa_be_x64_t2_fmt_calls(
      al_tail(cs),
      al_if(al_is_pair(air_cs), [&]() { return al_tail(air_cs); }, [&]() { return nullptr; }),
      al_cons(item, acc)
    );
  }
}

/// Build `(tier2-v1 ...)` text for AIR function `afn`, target `tgt`, out-bytes `ob`, entry-scan `ec` and call-scan `cs`.
[[nodiscard]] AlVal xa_be_t2_fmt_section(auto afn, auto tgt, auto ob, auto ec, auto cs) {
  const auto preps = al_reverse(xa_air_int_param_types(xa_air_fn_params(afn), nullptr));
  const auto rreps = xa_air_fn_rets(afn);
  const auto conv = xa_air_int_fn_conv(xa_air_fn_attrs(afn));
  const auto lay = xa_air_int_fn_layout(afn, tgt);
  const auto m_in = xa_air_int_tier2_count(lay);
  const auto in_vmap = al_if((m_in > int64_t{0}), [&]() { return xa_be_t2_in_vid_map(xa_air_fn_params(afn), lay, int64_t{0}, AlMap{}); }, [&]() { return AlMap{}; });
  const auto blks = xa_air_fn_blocks(afn);
  const auto air_cs = al_if((ob > int64_t{0}), [&]() { return xa_be_t2_collect_air_calls(blks, int64_t{0}, al_len(blks), tgt, nullptr); }, [&]() { return nullptr; });
  const auto pstr = xa_be_x64_t2_join(xa_be_t2_str_list(preps, nullptr), "");
  const auto rstr = xa_be_x64_t2_join(xa_be_t2_str_list(rreps, nullptr), "");
  const auto lstr = xa_be_x64_t2_fmt_layout(preps, lay, int64_t{0}, nullptr);
  const auto s0 = al_if((al_nth(int64_t{0}, ec) < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{0}, ec); });
  const auto e0 = al_nth(int64_t{1}, ec);
  const auto erows = xa_be_x64_t2_fmt_entry_rows(al_nth(int64_t{2}, ec), in_vmap, nullptr);
  const auto crows = xa_be_x64_t2_fmt_calls(cs, air_cs, nullptr);
  return al_cat("(tier2-v1 (sig (params", al_cat(al_if(al_equal(pstr, ""), [&]() { return ""; }, [&]() { return al_cat(" ", pstr); }), al_cat(") (rets", al_cat(al_if(al_equal(rstr, ""), [&]() { return ""; }, [&]() { return al_cat(" ", rstr); }), al_cat(") ", al_cat(xa_std_format_sexp(conv), al_cat(") (layout", al_cat(al_if(al_equal(lstr, ""), [&]() { return ""; }, [&]() { return al_cat(" ", lstr); }), al_cat(") ", al_cat(al_str(m_in), al_cat(" ", al_cat(al_str(ob), al_cat(" (entry-copy ", al_cat(al_str(s0), al_cat(" ", al_cat(al_str(e0), al_cat(al_if(al_equal(erows, ""), [&]() { return ""; }, [&]() { return al_cat(" ", erows); }), al_cat(") (calls", al_cat(al_if(al_equal(crows, ""), [&]() { return ""; }, [&]() { return al_cat(" ", crows); }), "))")))))))))))))))))));
}

/// Convert rep list `xs` into printable strings.
[[nodiscard]] AlVal xa_be_t2_str_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_be_t2_str_list(al_tail(xs), al_cons(xa_air_fmt_type(al_head(xs)), acc));
  }
}

/// Collect all RIP-relative rodata labels referenced by `movdqu xmm, [rip+lbl]` (op 180) in `ninsts`.
[[nodiscard]] AlVal xa_be_x64_t2_collect_ro_lbls(auto insts, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    return xa_be_x64_t2_collect_ro_lbls(
      al_tail(insts),
      [&]() -> AlVal {
        if (al_is_pair(ins) &&
          al_equal(al_head(ins), int64_t{180}) &&
          al_is_pair(al_tail(ins)) &&
          al_is_pair(al_tail(al_tail(ins))) &&
          al_is_str(al_nth(int64_t{2}, ins))) {
          return al_put(acc, al_nth(int64_t{2}, ins), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Scan reversed `xcmdata` for immutable 16B rodata pool entries `(50) (0 lbl) (46 lo) (46 hi)` whose `lbl` is in `want`.
[[nodiscard]] AlVal xa_be_x64_t2_rodata_scan(auto xs, auto want, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto d0 = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_is_pair(d0) &&
      al_eq(al_head(d0), int64_t{46}) &&
      al_is_pair(r1) &&
      al_is_pair(al_head(r1)) &&
      al_eq(al_head(al_head(r1)), int64_t{46}) &&
      al_is_int(al_head(al_tail(al_head(r1))))) {
      const auto r2 = al_tail(r1);
      if (al_is_pair(r2) &&
        al_is_pair(al_head(r2)) &&
        al_eq(al_head(al_head(r2)), int64_t{0}) &&
        al_is_str(al_head(al_tail(al_head(r2)))) &&
        al_has(want, al_head(al_tail(al_head(r2)))) &&
        (!(al_has(seen, al_head(al_tail(al_head(r2)))))) &&
        al_is_pair(al_tail(r2)) &&
        al_equal(al_head(al_tail(r2)), sexp(int64_t{50}))) {
        const auto lbl = al_head(al_tail(al_head(r2)));
        const auto lo = al_head(al_tail(al_head(r1)));
        const auto row = al_cat(" (", al_cat(xa_ir_sexp_esc(lbl), al_cat(" ", al_cat(al_str(lo), ")"))));
        return xa_be_x64_t2_rodata_scan(al_tail(r2), want, al_put(seen, lbl, true), al_cat(row, acc));
      } else {
        return xa_be_x64_t2_rodata_scan(r1, want, seen, acc);
      }
    } else {
      return xa_be_x64_t2_rodata_scan(r1, want, seen, acc);
    }
  }
}

/// Format optional ` (rodata (LBL BITS) ...)` evidence section for rodata constants referenced in `ninsts`.
[[nodiscard]] AlVal xa_be_x64_t2_fmt_rodata(auto ninsts, auto xcmdata) {
  if (al_is_null(xcmdata)) {
    return "";
  } else {
    const auto want = xa_be_x64_t2_collect_ro_lbls(ninsts, AlMap{});
    if (al_len(want) == int64_t{0}) {
      return "";
    } else {
      const auto rows = xa_be_x64_t2_rodata_scan(xcmdata, want, AlMap{}, "");
      if (al_equal(rows, "")) {
        return "";
      } else {
        return al_cat(" (rodata", al_cat(rows, ")"));
      }
    }
  }
}

/// Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts`, target `tgt`,
/// and optional `xcmdata` for exact rodata constant pool resolution.
[[nodiscard]] AlVal xa_be_x64_tier2_dump_ev_tgt_data(auto afn, auto ninsts, auto tgt, auto xcmdata) {
  const auto ob = xa_be_x64_tier2_out_bytes_tgt(afn, tgt);
  const auto m_in = xa_air_int_tier2_count(xa_air_int_fn_layout(afn, tgt));
  const auto ec = al_if((m_in > int64_t{0}), [&]() { return xa_be_x64_t2_scan_entry(ninsts, int64_t{0}, int64_t{-1}, int64_t{0}, nullptr); }, [&]() { return al_list(int64_t{0}, int64_t{0}, nullptr); });
  const auto cs = al_if((ob > int64_t{0}), [&]() { return xa_be_x64_t2_scan_calls(ninsts, int64_t{0}, nullptr, nullptr); }, [&]() { return nullptr; });
  const auto afn_sec = al_cat("(air-fn ", al_cat(xa_ir_sexp_esc(xa_air_fn_name(afn)), ") "));
  const auto ro_sec = al_if((ob > int64_t{0}), [&]() { return xa_be_x64_t2_fmt_rodata(ninsts, xcmdata); }, [&]() { return ""; });
  return al_cat(" (ev 1 ", al_cat(afn_sec, al_cat(xa_be_t2_fmt_section(afn, tgt, ob, ec, cs), al_cat(ro_sec, ")"))));
}

/// Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts` and target `tgt`.
[[nodiscard]] AlVal xa_be_x64_tier2_dump_ev_tgt(auto afn, auto ninsts, auto tgt) {
  return xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, tgt, nullptr);
}

/// Text of the evidence element of one x86-64 dump entry for AIR function `afn`, final MIR `ninsts` and `xcmdata`.
[[nodiscard]] AlVal xa_be_x64_tier2_dump_ev_data(auto afn, auto ninsts, auto xcmdata) {
  return xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, xa_air_ra_target_x64(), xcmdata);
}

/// Text of the evidence element of one x86-64 dump entry for AIR function `afn` and its final MIR `ninsts`.
[[nodiscard]] AlVal xa_be_x64_tier2_dump_ev(auto afn, auto ninsts) {
  return xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, xa_air_ra_target_x64(), nullptr);
}

/// Resolves the `i`-th destination `xloc` of a multi-dst `l.isa` instruction.
// local
[[nodiscard]] AlVal xa_be_x64_isa_dst_xloc(auto dsts, auto i, auto loc_map, auto vmap, auto fr) {
  return xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(i, dsts)), loc_map, vmap, fr);
}

/// Lowers x86-64 port I/O (`in8/16/32`, `out8/16/32`) and MSR (`rdmsr`, `wrmsr`) `l.isa` ops.
// local
[[nodiscard]] AlVal xa_be_x64_lower_isa_io(auto kind, auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_equal(kind, "x64-in8") || al_equal(kind, "x64-in16") || al_equal(kind, "x64-in32")) {
    const auto d0 = xa_be_x64_isa_dst_xloc(dsts, int64_t{0}, loc_map, vmap, fr);
    const auto op = [&]() -> AlVal {
      if (al_equal(kind, "x64-in8")) {
        return int64_t{227};
      } else if (al_equal(kind, "x64-in16")) {
        return int64_t{228};
      } else {
        return int64_t{229};
      }
    }();
    const auto s1 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{0}, args),
      int64_t{2},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      st
    );
    const auto s2 = al_if((op == int64_t{229}), [&]() { return s1; }, [&]() { return xa_be_x64_emit(al_list(int64_t{163}, int64_t{0}, int64_t{0}), s1); });
    [[maybe_unused]] const auto _x_th_1 = s2;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(op), _x_th_1);
    return xa_be_x64_store_gpr(d0, int64_t{0}, _x_th_2);
  } else if (al_equal(kind, "x64-out8") || al_equal(kind, "x64-out16") || al_equal(kind, "x64-out32")) {
    const auto op = [&]() -> AlVal {
      if (al_equal(kind, "x64-out8")) {
        return int64_t{230};
      } else if (al_equal(kind, "x64-out16")) {
        return int64_t{231};
      } else {
        return int64_t{232};
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{1}, args),
      int64_t{11},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{0}, args),
      int64_t{2},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{0}, int64_t{11}), _x_th_3);
    return xa_be_x64_emit(al_list(op), _x_th_4);
  } else if (al_equal(kind, "x64-rdmsr")) {
    const auto d0 = xa_be_x64_isa_dst_xloc(dsts, int64_t{0}, loc_map, vmap, fr);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{0}, args),
      int64_t{1},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{233}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{2}, int64_t{32}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{25}, int64_t{0}, int64_t{2}), _x_th_4);
    return xa_be_x64_store_gpr(d0, int64_t{0}, _x_th_5);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{1}, args),
      int64_t{11},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{0}, args),
      int64_t{1},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{0}, int64_t{11}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{2}, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{35}, int64_t{2}, int64_t{32}), _x_th_5);
    return xa_be_x64_emit(al_list(int64_t{234}), _x_th_6);
  }
}

/// Lowers privileged & ISA x86-64 `l.isa` instructions (`in/out`, `rdmsr/wrmsr`, `cpuid`, `rdtsc`, `rdrand/rdseed`, `hlt`);
/// fails closed on any non-x86-64 or unknown ISA kind.
[[nodiscard]] AlVal xa_be_x64_lower_isa(auto ins, auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
  const auto kind = al_if(((!al_is_null(ka)) && al_is_str(al_tail(ka))), [&]() { return al_tail(ka); }, [&]() { return ""; });
  if (al_equal(kind, "x64-in8") ||
    al_equal(kind, "x64-in16") ||
    al_equal(kind, "x64-in32") ||
    al_equal(kind, "x64-out8") ||
    al_equal(kind, "x64-out16") ||
    al_equal(kind, "x64-out32") ||
    al_equal(kind, "x64-rdmsr") ||
    al_equal(kind, "x64-wrmsr")) {
    return xa_be_x64_lower_isa_io(kind, dsts, args, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(kind, "x64-rdtsc")) {
    const auto d0 = xa_be_x64_isa_dst_xloc(dsts, int64_t{0}, loc_map, vmap, fr);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{68}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{34}, int64_t{2}, int64_t{32}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{25}, int64_t{0}, int64_t{2}), _x_th_3);
    return xa_be_x64_store_gpr(d0, int64_t{0}, _x_th_4);
  } else if (al_equal(kind, "x64-rdrand") || al_equal(kind, "x64-rdseed")) {
    const auto d0 = xa_be_x64_isa_dst_xloc(dsts, int64_t{0}, loc_map, vmap, fr);
    const auto d1 = xa_be_x64_isa_dst_xloc(dsts, int64_t{1}, loc_map, vmap, fr);
    const auto op = (al_equal(kind, "x64-rdrand") ? int64_t{235} : int64_t{236});
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(op, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{140}, "b", int64_t{2}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{141}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{61}, int64_t{11}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{26}, int64_t{0}, int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{2}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_store_gpr(d0, int64_t{0}, _x_th_8);
    return xa_be_x64_store_gpr(d1, int64_t{11}, _x_th_9);
  } else if (al_equal(kind, "x64-cpuid")) {
    const auto d0 = xa_be_x64_isa_dst_xloc(dsts, int64_t{0}, loc_map, vmap, fr);
    const auto d1 = xa_be_x64_isa_dst_xloc(dsts, int64_t{1}, loc_map, vmap, fr);
    const auto d2 = xa_be_x64_isa_dst_xloc(dsts, int64_t{2}, loc_map, vmap, fr);
    const auto d3 = xa_be_x64_isa_dst_xloc(dsts, int64_t{3}, loc_map, vmap, fr);
    const auto t0 = xa_be_x64_fr_tmp0(fr);
    const auto t1 = xa_be_x64_fr_tmp1(fr);
    const auto t2 = xa_be_x64_fr_tmp2(fr);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{1}, args),
      int64_t{11},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_load_op_gpr(
      al_nth(int64_t{0}, args),
      int64_t{0},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{1}, int64_t{11}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, t0, int64_t{3}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{103}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{1}, int64_t{11}, int64_t{3}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{3}, int64_t{5}, t0), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, t2, int64_t{11}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, t0, int64_t{1}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_x64_emit(al_list(int64_t{3}, int64_t{5}, t1, int64_t{2}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_be_x64_store_gpr(d0, int64_t{0}, _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, t2), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = xa_be_x64_store_gpr(d1, int64_t{11}, _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, t0), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_be_x64_store_gpr(d2, int64_t{11}, _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, t1), _x_th_16);
    return xa_be_x64_store_gpr(d3, int64_t{11}, _x_th_17);
  } else if (al_equal(kind, "x64-hlt")) {
    return xa_be_x64_emit(al_list(int64_t{237}), st);
  } else {
    throw std::runtime_error(al_str(al_cat("xa_be_x64: unsupported or wrong-arch l.isa kind: ", kind)));
  }
}

/// Concatenate a list of raw byte integers into a binary string for `(ascii ...)`.
// local
[[nodiscard]] AlVal xa_md_bytes_loop(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_md_bytes_loop(al_tail(bs), al_cons(al_bytes_byte(al_head(bs)), acc));
  }
}

/// Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
// local
[[nodiscard]] AlVal xa_md_emit_bytes(auto acc, auto bs) {
  return xa_asm(acc, ascii(xa_md_bytes_loop(bs, nullptr)));
}

/// Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
// local
[[nodiscard]] AlVal xa_md_store_u32s(auto acc, auto tmp, auto off, auto ws) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_md_store_u32s(
      xa_asm(acc, mov_ri(tmp, al_head(ws)), mov_mr32(int64_t{4}, off, tmp)),
      tmp,
      (off + int64_t{4}),
      al_tail(ws)
    );
  }
}

/// Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
// local
[[nodiscard]] AlVal xa_md_load_xmm128(auto acc, auto xmm, auto tmp, auto off, auto ws) {
  return xa_asm(xa_md_store_u32s(acc, tmp, off, ws), movdqu_xm(xmm, int64_t{4}, off));
}

/// Materialize a 256-bit constant via instructions into `[rsp + off]` and load into `ymm` (clobbers `tmp`).
// local
[[nodiscard]] AlVal xa_md_load_ymm256(auto acc, auto ymm, auto tmp, auto off, auto ws) {
  return xa_asm(xa_md_store_u32s(acc, tmp, off, ws), vmovdqu_ym(ymm, int64_t{4}, off));
}

/// Compute optional REX prefix (0 when unnecessary) for two register indices (reg, rm).
// local
[[nodiscard]] AlVal xa_md_rex(auto reg, auto rm) {
  const auto r = ((reg >= int64_t{8}) ? int64_t{4} : int64_t{0});
  const auto b = ((rm >= int64_t{8}) ? int64_t{1} : int64_t{0});
  if ((r == int64_t{0}) && (b == int64_t{0})) {
    return int64_t{0};
  } else {
    return (int64_t{64} + r + b);
  }
}

/// Compute register-to-register ModRM byte (`11 reg[2:0] rm[2:0]`).
// local
[[nodiscard]] AlVal xa_md_modrm(auto reg, auto rm) {
  return (int64_t{192} + (al_mod(reg, int64_t{8}) * int64_t{8}) + al_mod(rm, int64_t{8}));
}

/// Emit `66 [REX] 0F opc2 ModRM` (pand=0xDB, pmaddwd=0xF5, psadbw=0xF6).
// local
[[nodiscard]] AlVal xa_md_sse2(auto acc, auto opc2, auto dst, auto src) {
  const auto rex = xa_md_rex(dst, src);
  const auto m = xa_md_modrm(dst, src);
  return xa_md_emit_bytes(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, opc2, m); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, opc2, m); })
  );
}

/// Emit `66 [REX] 0F 38 opc3 ModRM` (pmaddubsw=0x04).
// local
[[nodiscard]] AlVal xa_md_sse38(auto acc, auto opc3, auto dst, auto src) {
  const auto rex = xa_md_rex(dst, src);
  const auto m = xa_md_modrm(dst, src);
  return xa_md_emit_bytes(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, int64_t{56}, opc3, m); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, int64_t{56}, opc3, m); })
  );
}

/// Emit `pclmulqdq dst, src, imm8` (`66 [REX] 0F 3A 44 ModRM imm8`).
// local
[[nodiscard]] AlVal xa_md_pclmul(auto acc, auto dst, auto src, auto imm) {
  const auto rex = xa_md_rex(dst, src);
  const auto m = xa_md_modrm(dst, src);
  return xa_md_emit_bytes(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, int64_t{58}, int64_t{68}, m, imm); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, int64_t{58}, int64_t{68}, m, imm); })
  );
}

/// Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslld=0x72/6, psrldq=0x73/3).
// local
[[nodiscard]] AlVal xa_md_sse_shift(auto acc, auto opc, auto ext, auto dst, auto imm) {
  const auto rex = xa_md_rex(int64_t{0}, dst);
  const auto m = xa_md_modrm(ext, dst);
  return xa_md_emit_bytes(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, opc, m, imm); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, opc, m, imm); })
  );
}

/// Emit a 3-byte VEX instruction (pp=66) with explicit W, L, map (1=0F, 2=0F38, 3=0F3A), vvvv, opcode, reg, rm,
/// and optional trailing imm8 (`imm < 0` omits imm8).
// local
[[nodiscard]] AlVal xa_md_vex(auto acc, auto mmmmm, auto w, auto l, auto vvvv, auto opc, auto reg, auto rm, auto imm) {
  const auto r_inv = ((reg >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((rm >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + mmmmm);
  const auto b2 = ((w * int64_t{128}) + ((int64_t{15} - vvvv) * int64_t{8}) + (l * int64_t{4}) + int64_t{1});
  const auto m = xa_md_modrm(reg, rm);
  return xa_md_emit_bytes(
    acc,
    al_if((imm < int64_t{0}), [&]() { return al_list(int64_t{196}, b1, b2, opc, m); }, [&]() { return al_list(int64_t{196}, b1, b2, opc, m, imm); })
  );
}

/// Emit `rt_media_hw_probe(rdi=envp) -> rax`: bit 0 = 1 (probed), bit 1 = PCLMULQDQ, bit 2 = AVX2, bit 3 = SSSE3,
/// bit 4 = VPCLMULQDQ (+ AVX2 + OSXSAVE YMM + PCLMULQDQ). `ALIEN_NO_HW_MEDIA=1` forces 1 (portable fallback only);
/// `=2` clears AVX2 + VPCLMULQDQ (bits 2, 4) for SSE-only paths; `=3` clears VPCLMULQDQ (bit 4) only.
// local
[[nodiscard]] AlVal xa_rt_media_probe_x64_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_media_hw_probe"),
    mov_ri(int64_t{6}, int64_t{-1}),
    cmp_ri(int64_t{7}, int64_t{0}),
    jcc("e", int64_t{5}),
    sub_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, int64_t{1162431553}),
    mov_mr32(int64_t{4}, int64_t{0}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1330536270}),
    mov_mr32(int64_t{4}, int64_t{4}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1599555679}),
    mov_mr32(int64_t{4}, int64_t{8}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1229210957}),
    mov_mr32(int64_t{4}, int64_t{12}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{65}),
    mov_mr8(int64_t{4}, int64_t{16}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{61}),
    mov_mr8(int64_t{4}, int64_t{17}, int64_t{0}),
    mov_rr(int64_t{8}, int64_t{7}),
    label(int64_t{1}),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", int64_t{4}),
    add_ri(int64_t{8}, int64_t{8}),
    mov_rr(int64_t{10}, int64_t{4}),
    mov_ri(int64_t{11}, int64_t{18}),
    label(int64_t{2}),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", int64_t{3}),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", int64_t{1}),
    add_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    sub_ri(int64_t{11}, int64_t{1}),
    jmp(int64_t{2}),
    label(int64_t{3}),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", int64_t{1}),
    movzx_rm8(int64_t{2}, int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("ne", int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{49}),
    jcc("e", int64_t{9}),
    cmp_ri(int64_t{0}, int64_t{50}),
    jcc("e", int64_t{10}),
    cmp_ri(int64_t{0}, int64_t{51}),
    jcc("ne", int64_t{1}),
    mov_ri(int64_t{6}, int64_t{-17}),
    jmp(int64_t{4}),
    label(int64_t{10}),
    mov_ri(int64_t{6}, int64_t{-21}),
    jmp(int64_t{4}),
    label(int64_t{9}),
    add_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret(),
    label(int64_t{4}),
    add_ri(int64_t{4}, int64_t{24}),
    label(int64_t{5}),
    push(int64_t{3}),
    mov_ri(int64_t{8}, int64_t{1}),
    xor_rr(int64_t{0}, int64_t{0}),
    cpuid(),
    mov_rr(int64_t{11}, int64_t{0}),
    cmp_ri(int64_t{11}, int64_t{1}),
    jcc("b", int64_t{8}),
    mov_ri(int64_t{0}, int64_t{1}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    mov_rr(int64_t{9}, int64_t{1}),
    test_ri(int64_t{9}, int64_t{2}),
    jcc("e", int64_t{6}),
    or_ri(int64_t{8}, int64_t{2}),
    label(int64_t{6}),
    test_ri(int64_t{9}, int64_t{512}),
    jcc("e", int64_t{7}),
    or_ri(int64_t{8}, int64_t{8}),
    label(int64_t{7}),
    cmp_ri(int64_t{11}, int64_t{7}),
    jcc("b", int64_t{8}),
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{402653184}),
    cmp_ri(int64_t{10}, int64_t{402653184}),
    jcc("ne", int64_t{8}),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    and_ri(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{6}),
    jcc("ne", int64_t{8}),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    test_ri(int64_t{3}, int64_t{32}),
    jcc("e", int64_t{8}),
    or_ri(int64_t{8}, int64_t{4}),
    test_ri(int64_t{1}, int64_t{1024}),
    jcc("e", int64_t{8}),
    test_ri(int64_t{8}, int64_t{2}),
    jcc("e", int64_t{8}),
    or_ri(int64_t{8}, int64_t{16}),
    label(int64_t{8}),
    and_rr(int64_t{8}, int64_t{6}),
    pop(int64_t{3}),
    mov_rr(int64_t{0}, int64_t{8}),
    ret()
  ));
}

/// Horizontally reduce 8x u32 lanes of `ymm` (0 or 1) into zero-extended 32-bit GPR `dst` (8 or 9) via VEX ops.
// local
[[nodiscard]] AlVal xa_md_adler_avx_hsum(auto acc, auto ymm, auto dst) {
  const auto a0 = xa_md_vex(
    acc,
    int64_t{3},
    int64_t{0},
    int64_t{1},
    int64_t{0},
    int64_t{57},
    ymm,
    int64_t{7},
    int64_t{1}
  );
  const auto a1 = xa_md_vex(
    a0,
    int64_t{1},
    int64_t{0},
    int64_t{0},
    ymm,
    int64_t{254},
    ymm,
    int64_t{7},
    int64_t{-1}
  );
  const auto a2 = xa_md_vex(
    a1,
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{112},
    int64_t{7},
    ymm,
    int64_t{238}
  );
  const auto a3 = xa_md_vex(
    a2,
    int64_t{1},
    int64_t{0},
    int64_t{0},
    ymm,
    int64_t{254},
    ymm,
    int64_t{7},
    int64_t{-1}
  );
  const auto a4 = xa_md_vex(
    a3,
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{112},
    int64_t{7},
    ymm,
    int64_t{85}
  );
  const auto a5 = xa_md_vex(
    a4,
    int64_t{1},
    int64_t{0},
    int64_t{0},
    ymm,
    int64_t{254},
    ymm,
    int64_t{7},
    int64_t{-1}
  );
  return xa_md_vex(
    a5,
    int64_t{1},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{126},
    ymm,
    dst,
    int64_t{-1}
  );
}

/// Emit the AVX2 32-byte/iter body of `rt_adler32_hw` (r8=a, r9=b, rsi=ptr, rdx=len32 > 0); jumps to label 9 on exit.
// local
[[nodiscard]] AlVal xa_md_adler_avx_onto(auto acc) {
  const auto a0 = xa_md_load_ymm256(
    acc,
    int64_t{4},
    int64_t{0},
    int64_t{0},
    sexp(
      int64_t{488513312},
      int64_t{421141276},
      int64_t{353769240},
      int64_t{286397204},
      int64_t{219025168},
      int64_t{151653132},
      int64_t{84281096},
      int64_t{16909060}
    )
  );
  const auto a1 = xa_md_load_ymm256(
    a0,
    int64_t{5},
    int64_t{0},
    int64_t{0},
    sexp(
      int64_t{65537},
      int64_t{65537},
      int64_t{65537},
      int64_t{65537},
      int64_t{65537},
      int64_t{65537},
      int64_t{65537},
      int64_t{65537}
    )
  );
  const auto a2 = xa_asm(
    a1,
    vpxor_yyy(int64_t{6}, int64_t{6}, int64_t{6}),
    label(int64_t{1}),
    mov_rr(int64_t{10}, int64_t{2}),
    shr_ri(int64_t{10}, int64_t{5}),
    mov_ri(int64_t{11}, int64_t{128}),
    cmp_rr(int64_t{10}, int64_t{11}),
    cmovcc("a", int64_t{10}, int64_t{11}),
    mov_rr(int64_t{11}, int64_t{10}),
    shl_ri(int64_t{11}, int64_t{5}),
    sub_rr(int64_t{2}, int64_t{11})
  );
  const auto a3 = xa_asm(
    xa_md_vex(
      xa_md_vex(
        a2,
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{110},
        int64_t{0},
        int64_t{8},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{110},
      int64_t{1},
      int64_t{9},
      int64_t{-1}
    ),
    vpxor_yyy(int64_t{2}, int64_t{2}, int64_t{2}),
    label(int64_t{2}),
    vmovdqu_ym(int64_t{3}, int64_t{6}, int64_t{0}),
    vpaddd_yyy(int64_t{2}, int64_t{2}, int64_t{0})
  );
  const auto a4 = xa_md_vex(
    a3,
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{246},
    int64_t{7},
    int64_t{6},
    int64_t{-1}
  );
  const auto a5 = xa_md_vex(
    xa_md_vex(
      xa_asm(a4, vpaddd_yyy(int64_t{0}, int64_t{0}, int64_t{7})),
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{4},
      int64_t{3},
      int64_t{4},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{0},
    int64_t{1},
    int64_t{3},
    int64_t{245},
    int64_t{3},
    int64_t{5},
    int64_t{-1}
  );
  const auto a6 = xa_asm(
    a5,
    vpaddd_yyy(int64_t{1}, int64_t{1}, int64_t{3}),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", int64_t{2})
  );
  const auto a7 = xa_asm(
    xa_md_vex(
      a6,
      int64_t{1},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{114},
      int64_t{6},
      int64_t{2},
      int64_t{5}
    ),
    vpaddd_yyy(int64_t{1}, int64_t{1}, int64_t{2})
  );
  const auto a8 = xa_md_adler_avx_hsum(
    xa_md_adler_avx_hsum(a7, int64_t{0}, int64_t{8}),
    int64_t{1},
    int64_t{9}
  );
  return xa_asm(
    a8,
    mov_rr(int64_t{1}, int64_t{2}),
    mov_ri(int64_t{11}, int64_t{65521}),
    mov_rr(int64_t{0}, int64_t{8}),
    xor_rr(int64_t{2}, int64_t{2}),
    div_r(int64_t{11}),
    mov_rr(int64_t{8}, int64_t{2}),
    mov_rr(int64_t{0}, int64_t{9}),
    xor_rr(int64_t{2}, int64_t{2}),
    div_r(int64_t{11}),
    mov_rr(int64_t{9}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{1}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("ne", int64_t{1}),
    vzeroupper(),
    jmp(int64_t{9})
  );
}

/// Emit the SSSE3 16-byte/iter body of `rt_adler32_hw` (label 5 entry, r8=a, r9=b, rsi=ptr, rdx=len16 > 0).
// local
[[nodiscard]] AlVal xa_md_adler_ssse3_onto(auto acc) {
  const auto a0 = xa_md_load_xmm128(
    xa_asm(acc, label(int64_t{5})),
    int64_t{4},
    int64_t{0},
    int64_t{0},
    sexp(int64_t{219025168}, int64_t{151653132}, int64_t{84281096}, int64_t{16909060})
  );
  const auto a1 = xa_md_load_xmm128(
    a0,
    int64_t{5},
    int64_t{0},
    int64_t{0},
    sexp(int64_t{65537}, int64_t{65537}, int64_t{65537}, int64_t{65537})
  );
  const auto a2 = xa_asm(
    a1,
    pxor_xx(int64_t{6}, int64_t{6}),
    label(int64_t{6}),
    mov_rr(int64_t{10}, int64_t{2}),
    shr_ri(int64_t{10}, int64_t{4}),
    mov_ri(int64_t{11}, int64_t{128}),
    cmp_rr(int64_t{10}, int64_t{11}),
    cmovcc("a", int64_t{10}, int64_t{11}),
    mov_rr(int64_t{11}, int64_t{10}),
    shl_ri(int64_t{11}, int64_t{4}),
    sub_rr(int64_t{2}, int64_t{11}),
    movq_xr(int64_t{0}, int64_t{8}),
    movq_xr(int64_t{1}, int64_t{9}),
    pxor_xx(int64_t{2}, int64_t{2}),
    label(int64_t{7}),
    movdqu_xm(int64_t{3}, int64_t{6}, int64_t{0}),
    paddd_xx(int64_t{2}, int64_t{0}),
    movdqa_xx(int64_t{7}, int64_t{3})
  );
  const auto a3 = xa_md_sse2(
    xa_md_sse38(
      xa_asm(
        xa_md_sse2(a2, int64_t{246}, int64_t{7}, int64_t{6}),
        paddd_xx(int64_t{0}, int64_t{7})
      ),
      int64_t{4},
      int64_t{3},
      int64_t{4}
    ),
    int64_t{245},
    int64_t{3},
    int64_t{5}
  );
  const auto a4 = xa_asm(
    xa_md_sse_shift(
      xa_asm(
        a3,
        paddd_xx(int64_t{1}, int64_t{3}),
        add_ri(int64_t{6}, int64_t{16}),
        sub_ri(int64_t{10}, int64_t{1}),
        jcc("ne", int64_t{7})
      ),
      int64_t{114},
      int64_t{6},
      int64_t{2},
      int64_t{4}
    ),
    paddd_xx(int64_t{1}, int64_t{2}),
    pshufd_xxi(int64_t{7}, int64_t{0}, int64_t{238}),
    paddd_xx(int64_t{0}, int64_t{7}),
    pshufd_xxi(int64_t{7}, int64_t{0}, int64_t{85}),
    paddd_xx(int64_t{0}, int64_t{7})
  );
  const auto a5 = xa_md_emit_bytes(
    a4,
    sexp(int64_t{102}, int64_t{65}, int64_t{15}, int64_t{126}, int64_t{192})
  );
  const auto a6 = xa_asm(
    a5,
    pshufd_xxi(int64_t{7}, int64_t{1}, int64_t{238}),
    paddd_xx(int64_t{1}, int64_t{7}),
    pshufd_xxi(int64_t{7}, int64_t{1}, int64_t{85}),
    paddd_xx(int64_t{1}, int64_t{7})
  );
  const auto a7 = xa_md_emit_bytes(
    a6,
    sexp(int64_t{102}, int64_t{65}, int64_t{15}, int64_t{126}, int64_t{201})
  );
  return xa_asm(
    a7,
    mov_rr(int64_t{1}, int64_t{2}),
    mov_ri(int64_t{11}, int64_t{65521}),
    mov_rr(int64_t{0}, int64_t{8}),
    xor_rr(int64_t{2}, int64_t{2}),
    div_r(int64_t{11}),
    mov_rr(int64_t{8}, int64_t{2}),
    mov_rr(int64_t{0}, int64_t{9}),
    xor_rr(int64_t{2}, int64_t{2}),
    div_r(int64_t{11}),
    mov_rr(int64_t{9}, int64_t{2}),
    mov_rr(int64_t{2}, int64_t{1}),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("ne", int64_t{6})
  );
}

/// Emit `rt_adler32_hw(rdi=state_u32, rsi=ptr, rdx=len, rcx=mode) -> rax=state_u32`.
/// mode == 2 runs AVX2 32B/iter (len % 32 == 0, len >= 32); mode == 1 runs SSSE3 16B/iter (len % 16 == 0, len >= 16).
// local
[[nodiscard]] AlVal xa_rt_adler32_x64_ir() {
  const auto a0 = xa_asm(
    nullptr,
    label("rt_adler32_hw"),
    sub_ri(int64_t{4}, int64_t{40}),
    mov_rr(int64_t{8}, int64_t{7}),
    and_ri(int64_t{8}, int64_t{65535}),
    mov_rr(int64_t{9}, int64_t{7}),
    shr_ri(int64_t{9}, int64_t{16}),
    and_ri(int64_t{9}, int64_t{65535}),
    cmp_ri(int64_t{1}, int64_t{2}),
    jcc("ne", int64_t{5})
  );
  const auto a1 = xa_md_adler_ssse3_onto(xa_md_adler_avx_onto(a0));
  return al_reverse(xa_asm(
    a1,
    label(int64_t{9}),
    shl_ri(int64_t{9}, int64_t{16}),
    or_rr(int64_t{9}, int64_t{8}),
    mov_rr(int64_t{0}, int64_t{9}),
    add_ri(int64_t{4}, int64_t{40}),
    ret()
  ));
}

/// Dispatch hand-assembled x86-64 SysV `x64-hw-leaf` runtime leaves by routine name.
[[nodiscard]] AlVal xa_x64_media_leaf_ir(auto fname) {
  const auto r4 = xa_x64_r4_media_leaf_ir(fname);
  if (!al_is_null(r4)) {
    return r4;
  } else if (al_equal(fname, "rt_media_hw_probe")) {
    return xa_rt_media_probe_x64_ir();
  } else if (al_equal(fname, "rt_crc32_ieee_hw")) {
    return xa_x64_crc32_ieee_ir();
  } else if (al_equal(fname, "rt_adler32_hw")) {
    return xa_rt_adler32_x64_ir();
  } else {
    throw std::runtime_error(al_str(al_cat("xa-x64-media-leaf-ir: unknown x64-hw-leaf ", fname)));
  }
}

/// Shift every numeric local label (0=label, 5=jcc, 7=jmp) in a media leaf IR by `base` so labels stay unique across chunks.
// local
[[nodiscard]] AlVal xa_md_rebase_lbls(auto ir, auto base, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(ir);
    const auto op = al_head(ins);
    const auto ni = [&]() -> AlVal {
      if (((op == int64_t{0}) || (op == int64_t{7})) && al_is_int(al_nth(int64_t{1}, ins))) {
        return al_list(op, al_fx_add(base, al_nth(int64_t{1}, ins)));
      } else if ((op == int64_t{5}) && al_is_int(al_nth(int64_t{2}, ins))) {
        return al_list(op, al_nth(int64_t{1}, ins), al_fx_add(base, al_nth(int64_t{2}, ins)));
      } else {
        return ins;
      }
    }();
    return xa_md_rebase_lbls(al_tail(ir), base, al_cons(ni, acc));
  }
}

/// Compile one `x64-hw-leaf` media routine, reserving 2048 unique numeric labels in `cmod` so XAO and .o bundles never collide.
[[nodiscard]] AlVal xa_x64_compile_media_leaf(auto fname, auto cmod) {
  const auto bl = xa_be_x64_reserve_blk_lbls(int64_t{2048}, cmod);
  const auto base = al_head(bl);
  const auto cmod2 = al_tail(bl);
  const auto cmod3 = al_if(al_equal(fname, "rt_r5_vp8_lpf_hw"), [&]() { return xa_r5x_vp8_p4_shuf_data(cmod2); }, [&]() { return cmod2; });
  const auto ir = xa_md_rebase_lbls(xa_x64_media_leaf_ir(fname), base, nullptr);
  return xa_air_ok(
    al_list(
      ir,
      cmod3,
      al_list(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        al_sym("fast"),
        al_list(nullptr, int64_t{0}, true, int64_t{0})
      )
    )
  );
}

/// Emit one 4-round Intel SHA-NI SHA-1 group g (0..19) with interleaved message-schedule expansion onto reversed acc.
// local
[[nodiscard]] AlVal xa_be_x64_sha1_group(auto g, auto acc) {
  const auto m0 = (int64_t{3} + (g & int64_t{3}));
  const auto m1 = (int64_t{3} + ((g + int64_t{1}) & int64_t{3}));
  const auto m2 = (int64_t{3} + ((g + int64_t{2}) & int64_t{3}));
  const auto m3 = (int64_t{3} + ((g + int64_t{3}) & int64_t{3}));
  const auto e_cur = (((g & int64_t{1}) == int64_t{0}) ? int64_t{1} : int64_t{2});
  const auto e_nxt = (((g & int64_t{1}) == int64_t{0}) ? int64_t{2} : int64_t{1});
  const auto imm = al_div(g, int64_t{5});
  const auto a1 = al_if((g < int64_t{4}), [&]() { return al_cons(al_list(int64_t{156}, m0, int64_t{9}), al_cons(al_list(int64_t{81}, m0, int64_t{6}, (g * int64_t{16})), acc)); }, [&]() { return acc; });
  const auto a2 = al_if((g == int64_t{0}), [&]() { return al_cons(al_list(int64_t{154}, int64_t{1}, int64_t{3}), a1); }, [&]() { return al_cons(al_list(int64_t{240}, e_cur, m0), a1); });
  const auto a3 = al_cons(al_list(int64_t{152}, e_nxt, int64_t{0}), a2);
  const auto a4 = al_if(((g >= int64_t{3}) && (g <= int64_t{18})), [&]() { return al_cons(al_list(int64_t{242}, m1, m0), a3); }, [&]() { return a3; });
  const auto a5 = al_cons(al_list(int64_t{239}, int64_t{0}, e_cur, imm), a4);
  const auto a6 = al_if(((g >= int64_t{1}) && (g <= int64_t{16})), [&]() { return al_cons(al_list(int64_t{241}, m3, m0), a5); }, [&]() { return a5; });
  if ((g >= int64_t{2}) && (g <= int64_t{17})) {
    return al_cons(al_list(int64_t{168}, m2, m0), a6);
  } else {
    return a6;
  }
}

/// Tail-recursively emit all 20 4-round SHA-NI SHA-1 groups (rounds 0..79).
// local
[[nodiscard]] AlVal xa_be_x64_sha1_groups(auto g, auto acc) {
  if (g >= int64_t{20}) {
    return acc;
  } else {
    return xa_be_x64_sha1_groups((g + int64_t{1}), xa_be_x64_sha1_group(g, acc));
  }
}

/// Emit the frameless x86-64 SHA-NI multi-block SHA-1 leaf `rt_sha1_blocks_shani(rdi=st_u32x5, rsi=msg, rdx=nblks)`;
/// preserves all callee-saved registers and zeroes rax and xmm0..xmm9 before returning.
[[nodiscard]] AlVal xa_be_x64_sha1_hw_ir(auto lbl, auto l_lp, auto l_ret) {
  [[maybe_unused]] const auto _x_th_1 = al_list(
    al_list(int64_t{152}, int64_t{8}, int64_t{1}),
    al_list(int64_t{152}, int64_t{7}, int64_t{0}),
    al_list(int64_t{0}, l_lp),
    al_list(int64_t{155}, int64_t{9}, int64_t{9}, int64_t{27}),
    al_list(int64_t{180}, int64_t{9}, "m4b_shani_shuf"),
    al_list(int64_t{155}, int64_t{1}, int64_t{1}, int64_t{21}),
    al_list(int64_t{79}, int64_t{1}, int64_t{0}),
    al_list(int64_t{135}, int64_t{0}, int64_t{7}, int64_t{16}),
    al_list(int64_t{155}, int64_t{0}, int64_t{0}, int64_t{27}),
    al_list(int64_t{81}, int64_t{0}, int64_t{7}, int64_t{0}),
    al_list(int64_t{5}, "le", l_ret),
    al_list(int64_t{10}, int64_t{2}, int64_t{0}),
    al_list(int64_t{0}, lbl)
  );
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_sha1_groups(int64_t{0}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_rev_prepend(
    al_list(
      al_list(int64_t{240}, int64_t{1}, int64_t{8}),
      al_list(int64_t{154}, int64_t{0}, int64_t{7}),
      al_list(int64_t{11}, int64_t{6}, int64_t{64}),
      al_list(int64_t{12}, int64_t{2}, int64_t{1}),
      al_list(int64_t{5}, "ne", l_lp),
      al_list(int64_t{155}, int64_t{0}, int64_t{0}, int64_t{27}),
      al_list(int64_t{151}, int64_t{7}, int64_t{0}, int64_t{0}),
      al_list(int64_t{155}, int64_t{1}, int64_t{1}, int64_t{27}),
      al_list(int64_t{80}, int64_t{0}, int64_t{1}),
      al_list(int64_t{136}, int64_t{7}, int64_t{16}, int64_t{0}),
      al_list(int64_t{163}, int64_t{0}, int64_t{0}),
      al_list(int64_t{168}, int64_t{0}, int64_t{0}),
      al_list(int64_t{168}, int64_t{1}, int64_t{1}),
      al_list(int64_t{168}, int64_t{2}, int64_t{2}),
      al_list(int64_t{168}, int64_t{3}, int64_t{3}),
      al_list(int64_t{168}, int64_t{4}, int64_t{4}),
      al_list(int64_t{168}, int64_t{5}, int64_t{5}),
      al_list(int64_t{168}, int64_t{6}, int64_t{6}),
      al_list(int64_t{168}, int64_t{7}, int64_t{7}),
      al_list(int64_t{168}, int64_t{8}, int64_t{8}),
      al_list(int64_t{168}, int64_t{9}, int64_t{9}),
      al_list(int64_t{0}, l_ret),
      al_list(int64_t{21})
    ),
    _x_th_2
  );
  return al_reverse(_x_th_3);
}

/// Materialize the exact fallback as a normal ABI call, not an instruction-selection side effect.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_cold(auto ins, auto ds, auto ptr, auto raw, auto ret) {
  const auto op = xa_air_inst_op(ins);
  const auto ty = xa_air_v_dst_type(al_head(ds));
  const auto packed = xa_air_v_vec_type_p(ty);
  const auto nm = xa_air_fpx_soft_helper(
    op,
    al_if(al_truthy(packed), [&]() { return al_str(al_nth(int64_t{1}, ty)); }, [&]() { return al_str(ty); }),
    al_if(al_truthy(packed), [&]() { return al_nth(int64_t{2}, ty); }, [&]() { return int64_t{1}; })
  );
  [[maybe_unused]] const auto _ok = [&]() -> AlVal {
    if (al_truthy(nm)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("no x64 FP software helper for ", op)));
    }
  }();
  if (al_truthy(packed)) {
    return xa_be_x64_fpx_scratch(ins, ds, ptr, raw, ret, nm);
  } else {
    return al_list(
      xa_air_mk_inst(
        ds,
        "call.rt",
        al_cons(al_list(al_sym("imm-sym"), nm), xa_air_inst_args(ins)),
        nullptr,
        xa_air_inst_src(ins),
        sexp(sexp("nogc", true))
      )
    );
  }
}

/// Pass a dispatch-arm result to the original SSA destination, now a parameter of the join block.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_jump(auto join, auto value) {
  return xa_air_mk_term(
    "jump",
    al_list(al_list(al_sym("blk-ref"), join, al_list(al_list(al_sym("var"), value)))),
    nullptr,
    nullptr
  );
}

/// Append the guard and two arms, retaining the original block's entry identity and its handler/cold metadata. The
/// guard reads `feature`'s cached flag right before its test, so no call separates them (byte-grounded guard dataflow).
// local
[[nodiscard]] AlVal xa_be_x64_fpx_split(auto ins, auto marker, auto fn, auto n, auto blk, auto rev, auto out, auto feature) {
  const auto r = xa_be_x64_fpx_fresh("w13f_", n, fn);
  const auto h = xa_be_x64_fpx_fresh("w13h_", al_tail(r), fn);
  const auto c = xa_be_x64_fpx_fresh("w13c_", al_tail(h), fn);
  const auto j = xa_be_x64_fpx_fresh("w13j_", al_tail(c), fn);
  const auto hv = xa_be_x64_fpx_fresh("w13hv_", al_tail(j), fn);
  const auto cv = xa_be_x64_fpx_fresh("w13cv_", al_tail(hv), fn);
  const auto p = xa_be_x64_fpx_fresh("w13p_", al_tail(cv), fn);
  const auto raw = xa_be_x64_fpx_fresh("w13raw_", al_tail(p), fn);
  const auto g = xa_be_x64_fpx_fresh("w13g_", al_tail(raw), fn);
  const auto q = xa_be_x64_fpx_fresh("w13q_", al_tail(g), fn);
  const auto qp = xa_be_x64_fpx_fresh("w13qp_", al_tail(q), fn);
  const auto n1 = al_tail(qp);
  const auto ds = xa_air_inst_dsts(ins);
  const auto ty = xa_air_v_dst_type(al_head(ds));
  const auto ha = al_list(al_list(al_head(hv), ty));
  const auto ca = al_list(al_list(al_head(cv), ty));
  const auto src = xa_air_inst_src(ins);
  const auto attrs = xa_air_blk_attrs(blk);
  const auto test = xa_air_mk_inst(
    al_list(al_list(al_head(r), "b1")),
    "l.ne",
    al_list(al_list(al_sym("var"), al_head(g)), sexp(al_sym("imm-i"), int64_t{0})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto tm = xa_air_mk_term(
    "br",
    al_list(
      al_list(al_sym("var"), al_head(r)),
      al_list(al_sym("blk-ref"), al_head(h), nullptr),
      al_list(al_sym("blk-ref"), al_head(c), nullptr)
    ),
    src,
    nullptr
  );
  const auto entry = xa_air_mk_blk(
    int64_t{-1},
    xa_air_blk_name(blk),
    xa_air_blk_params(blk),
    xa_air_list_to_vec(al_reverse(al_cons(test, al_cons(xa_be_x64_fpx_read(al_head(g), feature), rev)))),
    tm,
    attrs
  );
  const auto hot = xa_air_mk_blk(
    int64_t{-1},
    al_head(h),
    nullptr,
    std::vector<AlVal>{
      xa_air_mk_inst(
        ha,
        xa_air_inst_op(ins),
        xa_air_inst_args(ins),
        nullptr,
        src,
        al_list(al_list(marker))
      ),
    },
    xa_be_x64_fpx_jump(al_head(j), al_head(hv)),
    nullptr
  );
  const auto cold = xa_air_mk_blk(
    int64_t{-1},
    al_head(c),
    nullptr,
    xa_air_list_to_vec(xa_be_x64_fpx_cold(ins, ca, al_head(p), al_head(raw), al_cons(al_head(q), al_head(qp)))),
    xa_be_x64_fpx_jump(al_head(j), al_head(cv)),
    sexp("cold")
  );
  const auto join = xa_air_mk_blk(
    int64_t{-1},
    al_head(j),
    ds,
    nullptr,
    xa_air_blk_term(blk),
    al_if(al_truthy(xa_air_v_has_attr_p(attrs, "cold")), [&]() { return sexp("cold"); }, [&]() { return nullptr; })
  );
  return std::vector<AlVal>{join, n1, al_cons(cold, al_cons(hot, al_cons(entry, out)))};
}

/// Scalarize sub-128-bit FP vectors, exposing each fused lane to legalization: `(vec n lane-insts stores)`, reversed.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_lanes(auto ins, auto fn, auto lane, auto ety, auto nb, auto p, auto n, auto rev, auto stores) {
  if (al_fx_mul(lane, nb) >= xa_be_x64_fpx_width(ins)) {
    return std::vector<AlVal>{n, rev, stores};
  } else {
    const auto a = xa_be_x64_fpx_fresh("w13a_", n, fn);
    const auto b = xa_be_x64_fpx_fresh("w13b_", al_tail(a), fn);
    const auto c = xa_be_x64_fpx_fresh("w13d_", al_tail(b), fn);
    const auto r = xa_be_x64_fpx_fresh("w13r_", al_tail(c), fn);
    const auto args = xa_air_inst_args(ins);
    const auto ty = al_list(al_sym("imm-type"), ety);
    const auto idx = al_list(al_sym("imm-i"), lane);
    const auto ia = xa_air_mk_inst(
      al_list(al_list(al_head(a), ety)),
      "v.extract",
      al_list(ty, al_head(args), idx),
      nullptr,
      nullptr,
      nullptr
    );
    const auto ib = xa_air_mk_inst(
      al_list(al_list(al_head(b), ety)),
      "v.extract",
      al_list(ty, al_nth(int64_t{1}, args), idx),
      nullptr,
      nullptr,
      nullptr
    );
    const auto ic = xa_air_mk_inst(
      al_list(al_list(al_head(c), ety)),
      "v.extract",
      al_list(ty, al_nth(int64_t{2}, args), idx),
      nullptr,
      nullptr,
      nullptr
    );
    const auto rv = al_list(al_sym("var"), al_head(r));
    const auto f = xa_air_mk_inst(
      al_list(al_list(al_head(r), ety)),
      "l.fma",
      al_list(
        al_list(al_sym("var"), al_head(a)),
        al_list(al_sym("var"), al_head(b)),
        al_list(al_sym("var"), al_head(c))
      ),
      nullptr,
      xa_air_inst_src(ins),
      nullptr
    );
    const auto s = xa_air_mk_inst(
      nullptr,
      "l.store",
      al_list(ty, p, al_list(al_sym("imm-i"), al_fx_mul(lane, nb)), rv),
      nullptr,
      nullptr,
      nullptr
    );
    return xa_be_x64_fpx_lanes(
      ins,
      fn,
      al_fx_add(lane, int64_t{1}),
      ety,
      nb,
      p,
      al_tail(r),
      al_cons(f, al_cons(ic, al_cons(ib, al_cons(ia, rev)))),
      al_cons(s, stores)
    );
  }
}

/// Reserve a new stack slot per scalarized vector so the final reload can recover the original vector result. The slot
/// is taken after every lane is fused, so its address never lives across a lane's software fallback call.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_scalarize(auto ins, auto fn, auto n) {
  const auto ds = xa_air_inst_dsts(ins);
  const auto ty = xa_air_v_dst_type(al_head(ds));
  const auto ety = al_str(al_nth(int64_t{1}, ty));
  const auto p = xa_be_x64_fpx_fresh("w13p_", n, fn);
  const auto v = al_list(al_sym("var"), al_head(p));
  const auto alloc = xa_air_mk_inst(
    al_list(al_list(al_head(p), "ptr")),
    "l.alloca",
    sexp(sexp(al_sym("imm-i"), int64_t{16})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto r = xa_be_x64_fpx_lanes(
    ins,
    fn,
    int64_t{0},
    ety,
    (al_equal(ety, "f32") ? int64_t{4} : int64_t{8}),
    v,
    al_tail(p),
    nullptr,
    nullptr
  );
  const auto ld = xa_air_mk_inst(
    ds,
    "v.load",
    al_list(al_list(al_sym("imm-type"), ty), v, sexp(al_sym("imm-i"), int64_t{0})),
    nullptr,
    nullptr,
    nullptr
  );
  return al_cons(al_at_c<0>(r), xa_append_fast(
    al_reverse(al_at_c<1>(r)),
    al_cons(alloc, xa_append_fast(al_reverse(al_at_c<2>(r)), al_list(ld)))
  ));
}

/// Consume one original block's instructions, splicing in cold calls and SSA joins as necessary.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_rewrite(auto is, auto fn, auto blk, auto flags, auto n, auto rev, auto out) {
  if (al_is_null(is)) {
    return std::vector<AlVal>{
      n,
      al_cons(xa_air_mk_blk(
        int64_t{-1},
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_list_to_vec(al_reverse(rev)),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), out),
    };
  } else {
    const auto ins = al_head(is);
    const auto op = xa_air_inst_op(ins);
    const auto w = xa_be_x64_fpx_width(ins);
    const auto marker = xa_be_x64_fpx_marker(op, w);
    if (al_truthy(marker)) {
      const auto r = xa_be_x64_fpx_split(
        ins,
        marker,
        fn,
        n,
        blk,
        rev,
        out,
        al_at(flags, [&]() -> AlVal {
          if (al_equal(marker, "f16c")) {
            return int64_t{1};
          } else if (al_equal(marker, "sse41")) {
            return int64_t{2};
          } else {
            return int64_t{0};
          }
        }())
      );
      return xa_be_x64_fpx_rewrite(
        al_tail(is),
        fn,
        al_at_c<0>(r),
        flags,
        al_at_c<1>(r),
        nullptr,
        al_at_c<2>(r)
      );
    } else if ((w > int64_t{0}) && (w < int64_t{16})) {
      const auto r = xa_be_x64_fpx_scalarize(ins, fn, n);
      return xa_be_x64_fpx_rewrite(
        xa_append_fast(al_tail(r), al_tail(is)),
        fn,
        blk,
        flags,
        al_head(r),
        rev,
        out
      );
    } else if ((w > int64_t{0}) && (!(w == int64_t{32}))) {
      throw std::runtime_error(al_str("x64 FP FMA vector width is not representable"));
    } else {
      return xa_be_x64_fpx_rewrite(al_tail(is), fn, blk, flags, n, al_cons(ins, rev), out);
    }
  }
}

/// Cache definitions needed to recognize both direct CPU queries and compares with a folded offset-zero load.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_defs(auto bs, auto b, auto i, auto defs, auto mask) {
  if (b >= xa_air_v_nblks(bs)) {
    return al_cons(defs, mask);
  } else {
    const auto is = xa_air_blk_insts(xa_air_v_blk_at(bs, b));
    if (i >= xa_air_v_ninsts(is)) {
      return xa_be_x64_fpx_defs(bs, al_fx_add(b, int64_t{1}), int64_t{0}, defs, mask);
    } else {
      const auto in = xa_air_v_inst_at(is, i);
      const auto op = xa_air_inst_op(in);
      const auto w = xa_be_x64_fpx_width(in);
      const auto marker = xa_be_x64_fpx_marker(op, w);
      const auto d = al_if((al_equal(op, "l.ne") || al_equal(op, "l.eq") || al_equal(op, "l.cpu.has")), [&]() { return xa_sb_put(xa_air_v_dst_name(al_head(xa_air_inst_dsts(in))), in, defs); }, [&]() { return defs; });
      const auto bit = [&]() -> AlVal {
        if (al_equal(marker, "f16c")) {
          return int64_t{2};
        } else if (al_equal(marker, "sse41")) {
          return int64_t{8};
        } else if (al_truthy(marker) || ((w > int64_t{0}) && (w < int64_t{16}))) {
          return int64_t{1};
        } else if (al_equal(op, "l.cpu.has") && al_truthy(xa_be_x64_cpu_has_flag_p(xa_air_inst_args(in)))) {
          return int64_t{4};
        } else {
          return int64_t{0};
        }
      }();
      return xa_be_x64_fpx_defs(
        bs,
        b,
        al_fx_add(i, int64_t{1}),
        d,
        (mask | (bit & (mask | int64_t{15})))
      );
    }
  }
}

/// Is this SSA operand the result of the canonical AVX2/FMA flag read?
// local
[[nodiscard]] AlVal xa_be_x64_fpx_avx_read_p(auto a, auto defs) {
  const auto v = xa_be_x64_fpx_var(a);
  if (al_is_null(v)) {
    return nullptr;
  } else {
    const auto in = xa_sb_get_val(v, defs);
    return al_and(
      in,
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_inst_op(in), "l.cpu.has"),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto f = xa_air_v_op_arg1(al_head(xa_air_inst_args(in)));
              return (al_is_str(f) && al_equal(al_string_downcase(f), "avx2-fma"));
            }();
          }
        );
      }
    );
  }
}

/// Return the proven edge's position in a branch, allowing either operand order in the zero comparison.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_guard_edge(auto tm, auto defs) {
  const auto a = xa_air_term_args(tm);
  const auto v = xa_be_x64_fpx_var(al_head(a));
  if (al_is_null(v) || (!(al_equal(xa_air_term_op(tm), "br")))) {
    return nullptr;
  } else {
    const auto in = xa_sb_get_val(v, defs);
    const auto op = al_if(al_truthy(in), [&]() { return xa_air_inst_op(in); }, [&]() { return nullptr; });
    const auto as = al_if(al_truthy(in), [&]() { return xa_air_inst_args(in); }, [&]() { return nullptr; });
    if (al_truthy(xa_be_x64_fpx_avx_read_p(al_head(a), defs))) {
      return int64_t{1};
    } else if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      ((al_equal(al_head(as), sexp(al_sym("imm-i"), int64_t{0})) &&
          al_truthy(xa_be_x64_fpx_avx_read_p(al_nth(int64_t{1}, as), defs))) ||
        (al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{0})) &&
          al_truthy(xa_be_x64_fpx_avx_read_p(al_head(as), defs))))) {
      if (al_equal(op, "l.ne")) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    } else {
      return nullptr;
    }
  }
}

/// Compute reachability after removing feature-true edges. Handler entries are independent conservative roots.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_unproven(auto wl, auto seen, auto bs, auto bi, auto defs) {
  if (al_is_null(wl)) {
    return seen;
  } else {
    const auto b = al_head(wl);
    if (al_truthy(xa_sb_get_val(b, seen))) {
      return xa_be_x64_fpx_unproven(al_tail(wl), seen, bs, bi, defs);
    } else {
      const auto blk = xa_air_v_blk_at(bs, b);
      const auto tm = xa_air_blk_term(blk);
      const auto edge = xa_be_x64_fpx_guard_edge(tm, defs);
      const auto succ = [&]() -> AlVal {
        if (al_truthy(edge)) {
          const auto r = al_nth(al_fx_sub(int64_t{3}, edge), xa_air_term_args(tm));
          const auto k = xa_sb_get_val(xa_air_v_op_arg1(r), bi);
          const auto is = xa_air_blk_insts(blk);
          const auto old = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_list(k); });
          return xa_air_opt_blk_succs_insts(
            is,
            int64_t{0},
            xa_air_v_ninsts(is),
            bi,
            old,
            nullptr,
            ((!al_list_empty(old)) ? int64_t{1} : int64_t{0})
          );
        } else {
          return xa_air_opt_blk_succs(blk, bi);
        }
      }();
      return xa_be_x64_fpx_unproven(
        xa_append_fast(succ, al_tail(wl)),
        xa_sb_put(b, true, seen),
        bs,
        bi,
        defs
      );
    }
  }
}

/// Seed all exceptional entries, even if their only normal predecessor holds a proof.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_entries(auto bs, auto b, auto rev) {
  if (b >= xa_air_v_nblks(bs)) {
    return rev;
  } else {
    return xa_be_x64_fpx_entries(
      bs,
      al_fx_add(b, int64_t{1}),
      al_if(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(bs, b)), "handler")), [&]() { return al_cons(b, rev); }, [&]() { return rev; })
    );
  }
}

/// Record potential address references, independent of guard dominance.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_symbol_refs(auto a, auto rev) {
  if (al_is_null(a)) {
    return rev;
  } else {
    const auto o = al_head(a);
    const auto tag = xa_air_v_op_tag(o);
    if (al_eq(tag, al_sym("imm-sym")) || al_eq(tag, al_sym("imm-data"))) {
      return xa_be_x64_fpx_symbol_refs(al_tail(a), al_cons(xa_air_v_op_arg1(o), rev));
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_be_x64_fpx_symbol_refs(xa_append_fast(xa_air_v_op_arg2(o), al_tail(a)), rev);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_be_x64_fpx_symbol_refs(al_cons(xa_air_v_op_arg2(o), al_tail(a)), rev);
    } else {
      return xa_be_x64_fpx_symbol_refs(al_tail(a), rev);
    }
  }
}

/// Byte width of an AIR `(vec elem n)` type, or 0 for non-vector types.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_vec_bytes(auto ty) {
  if (!al_truthy(xa_air_v_vec_type_p(ty))) {
    return int64_t{0};
  } else {
    const auto e = al_str(al_nth(int64_t{1}, ty));
    const auto n = al_nth(int64_t{2}, ty);
    return al_fx_mul(n, [&]() -> AlVal {
      if (al_equal(e, "f64") || al_equal(e, "i64") || al_equal(e, "u64")) {
        return int64_t{8};
      } else if (al_equal(e, "f32") || al_equal(e, "i32") || al_equal(e, "u32")) {
        return int64_t{4};
      } else if (al_equal(e, "i16") || al_equal(e, "u16") || al_equal(e, "f16")) {
        return int64_t{2};
      } else if (al_equal(e, "i8") || al_equal(e, "u8")) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    }());
  }
}

/// True when a runtime AIR instruction uses a 256-bit (32-byte) vector type (AVX2 YMM), requiring `avx2-fma`.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_avx2_seed_p(auto ins) {
  const auto op = xa_air_inst_op(ins);
  return al_and(
    al_is_str(op),
    [&]() -> AlVal {
      return al_and(
        (al_len(op) >= int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            (al_at_c<0>(op) == int64_t{118}),
            [&]() -> AlVal {
              return al_and(
                (al_at_c<1>(op) == int64_t{46}),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto ds = xa_air_inst_dsts(ins);
                    const auto as = xa_air_inst_args(ins);
                    return ((al_is_pair(ds) && (xa_be_x64_fpx_vec_bytes(xa_air_v_dst_type(al_head(ds))) == int64_t{32})) ||
                      (al_is_pair(as) &&
                        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-type")) &&
                        (xa_be_x64_fpx_vec_bytes(xa_air_v_op_arg1(al_head(as))) == int64_t{32})));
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

/// Collect seeds, unproven direct calls, and forbidden address references from one program point.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_summary_op(auto op, auto a, auto ins, auto unproven, auto runtime, auto r) {
  const auto rt = (al_equal(op, "call.rt") || al_equal(op, "tailcall.rt"));
  const auto direct = al_or(
    rt,
    [&]() -> AlVal {
      return (al_equal(op, "call") ||
        al_equal(op, "call.u") ||
        al_equal(op, "tailcall") ||
        al_equal(op, "tailcall.u"));
    }
  );
  const auto target = al_if(al_truthy(direct), [&]() { return xa_air_v_callee_name(a); }, [&]() { return nullptr; });
  const auto seed = al_and(
    unproven,
    [&]() -> AlVal {
      return al_and(
        ins,
        [&]() -> AlVal {
          return al_or(
            (xa_be_x64_fpx_width(ins) == int64_t{32}),
            [&]() -> AlVal {
              return al_and(runtime, [&]() -> AlVal { return xa_be_x64_fpx_avx2_seed_p(ins); });
            }
          );
        }
      );
    }
  );
  const auto cl = al_and(
    unproven,
    [&]() -> AlVal {
      return al_and(al_or(rt, [&]() -> AlVal { return runtime; }), [&]() -> AlVal { return target; });
    }
  );
  const auto refs = xa_be_x64_fpx_symbol_refs(
    al_if(al_truthy(target), [&]() { return al_tail(a); }, [&]() { return a; }),
    al_at_c<2>(r)
  );
  if (al_truthy(seed) || al_truthy(cl) || (!(al_eq(refs, al_at_c<2>(r))))) {
    return std::vector<AlVal>{
      al_or(al_at_c<0>(r), [&]() -> AlVal { return seed; }),
      al_if(al_truthy(cl), [&]() { return al_cons(target, al_at_c<1>(r)); }, [&]() { return al_at_c<1>(r); }),
      refs,
    };
  } else {
    return r;
  }
}

/// Build the precondition summary without trusting labels, routine suffixes or already attached fpre attributes.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_summary_walk(auto bs, auto b, auto i, auto unproven, auto reachable, auto runtime, auto r) {
  if (b >= xa_air_v_nblks(bs)) {
    return r;
  } else {
    const auto blk = xa_air_v_blk_at(bs, b);
    const auto is = xa_air_blk_insts(blk);
    const auto u = al_or(
      al_is_null(reachable),
      [&]() -> AlVal {
        return al_or(
          xa_sb_get_val(b, unproven),
          [&]() -> AlVal {
            return (!(al_truthy(xa_sb_get_val(b, reachable))));
          }
        );
      }
    );
    if (i >= xa_air_v_ninsts(is)) {
      const auto tm = xa_air_blk_term(blk);
      return xa_be_x64_fpx_summary_walk(
        bs,
        al_fx_add(b, int64_t{1}),
        int64_t{0},
        unproven,
        reachable,
        runtime,
        xa_be_x64_fpx_summary_op(
          xa_air_term_op(tm),
          xa_air_term_args(tm),
          nullptr,
          u,
          runtime,
          r
        )
      );
    } else {
      const auto in = xa_air_v_inst_at(is, i);
      return xa_be_x64_fpx_summary_walk(
        bs,
        b,
        al_fx_add(i, int64_t{1}),
        unproven,
        reachable,
        runtime,
        xa_be_x64_fpx_summary_op(xa_air_inst_op(in), xa_air_inst_args(in), in, u, runtime, r)
      );
    }
  }
}

/// Derive a conservative feature requirement even for dead code, which is still selected and may be emitted.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_summary(auto fn, auto info, auto runtime) {
  const auto bs = xa_air_fn_blocks(fn);
  const auto initial = std::vector<AlVal>{nullptr, nullptr, nullptr};
  if ((al_tail(info) & int64_t{4}) == int64_t{0}) {
    return xa_be_x64_fpx_summary_walk(
      bs,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      runtime,
      initial
    );
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto entries = xa_be_x64_fpx_entries(bs, int64_t{0}, sexp(int64_t{0}));
    const auto reachable = xa_be_x64_fpx_unproven(entries, AlMap{}, bs, bi, nullptr);
    const auto u = xa_be_x64_fpx_unproven(entries, AlMap{}, bs, bi, al_head(info));
    return xa_be_x64_fpx_summary_walk(bs, int64_t{0}, int64_t{0}, u, reachable, runtime, initial);
  }
}

/// Summarize all internal runtime bodies before computing the backwards closure of unguarded calls.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_summaries(auto fns, auto rev) {
  if (al_is_null(fns)) {
    return rev;
  } else {
    const auto orig = al_head(fns);
    const auto fn = xa_be_x64_fpx_fold(orig);
    const auto info = xa_be_x64_fpx_defs(xa_air_fn_blocks(fn), int64_t{0}, int64_t{0}, nullptr, int64_t{0});
    return xa_be_x64_fpx_summaries(
      al_tail(fns),
      al_cons(al_cons(orig, xa_be_x64_fpx_summary(fn, info, true)), rev)
    );
  }
}

/// Find a referenced member of the current closure, or nil.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_member(auto xs, auto members) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_sb_get_val(al_head(xs), members))) {
    return al_head(xs);
  } else {
    return xa_be_x64_fpx_member(al_tail(xs), members);
  }
}

/// One monotone pass adds direct FMA seeds and callers whose unproven paths already reach a seed.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_grow(auto rows, auto p) {
  if (al_is_null(rows)) {
    return p;
  } else {
    const auto r = al_tail(al_head(rows));
    const auto nm = xa_air_fn_name(al_head(al_head(rows)));
    return xa_be_x64_fpx_grow(
      al_tail(rows),
      al_if((al_truthy(al_at_c<0>(r)) || al_truthy(xa_be_x64_fpx_member(al_at_c<1>(r), p))), [&]() { return xa_sb_put(nm, true, p); }, [&]() { return p; })
    );
  }
}

/// Finish the closure; an address use or alternate/external entry invalidates a computed precondition.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_close(auto rows, auto p) {
  const auto next = xa_be_x64_fpx_grow(rows, p);
  if (al_len(p) == al_len(next)) {
    return next;
  } else {
    return xa_be_x64_fpx_close(rows, next);
  }
}

/// Refuse any address reference to a restricted entry, including pointers held in runtime data.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_data_check(auto tree, auto p, auto stk) {
  if (al_is_pair(tree)) {
    return xa_be_x64_fpx_data_check(al_head(tree), p, al_cons(al_tail(tree), stk));
  } else if ((al_is_str(tree) || al_is_sym(tree)) && al_truthy(xa_sb_get_val(al_str(tree), p))) {
    throw std::runtime_error(al_str(al_cat("address taken for restricted x64 runtime entry: ", al_str(tree))));
  } else if (al_is_null(stk)) {
    return true;
  } else {
    return xa_be_x64_fpx_data_check(al_head(stk), p, al_tail(stk));
  }
}

/// Public entry families are ineligible for a caller-only proof, even if not currently referenced by a wrapper.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_private_label_p(auto nm) {
  return (al_is_str(nm) &&
    al_string_eq_at(nm, int64_t{0}, "rt_") &&
    (!(al_string_eq_at(nm, int64_t{0}, "rt_b_") ||
      al_string_eq_at(nm, int64_t{0}, "rt_fbip_") ||
      al_string_eq_at(nm, int64_t{0}, "rt_lib_") ||
      al_string_eq_at(nm, int64_t{0}, "rt_clo_"))));
}

/// Delay whole-runtime lookup for user functions that cannot reference any eligible internal label.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_any_private_p(auto xs) {
  return al_and(
    al_is_pair(xs),
    [&]() -> AlVal {
      return al_or(
        xa_be_x64_fpx_private_label_p(al_head(xs)),
        [&]() -> AlVal {
          return xa_be_x64_fpx_any_private_p(al_tail(xs));
        }
      );
    }
  );
}

/// Check alternate entry aliases and all references that could bypass the proven direct-call closure.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_check_rows(auto rows, auto p) {
  if (al_is_null(rows)) {
    return true;
  } else {
    const auto fn = al_head(al_head(rows));
    const auto r = al_tail(al_head(rows));
    const auto attrs = xa_air_fn_attrs(fn);
    const auto nm = xa_air_fn_name(fn);
    const auto bad = xa_be_x64_fpx_member(al_at_c<2>(r), p);
    if (al_truthy(bad) ||
      (al_truthy(xa_sb_get_val(nm, p)) &&
        (al_truthy(xa_air_v_has_attr_p(attrs, "entry")) ||
          al_truthy(xa_air_v_has_attr_p(attrs, "export")) ||
          al_truthy(xa_air_v_has_attr_p(attrs, "export-c")) ||
          (!al_truthy(xa_be_x64_fpx_private_label_p(nm)))))) {
      throw std::runtime_error(al_str(al_cat("external or address-taken restricted x64 runtime entry: ", al_if(al_truthy(bad), [&]() { return bad; }, [&]() { return nm; }))));
    } else {
      return xa_be_x64_fpx_check_rows(al_tail(rows), p);
    }
  }
}

/// Compute allowed internal preconditions once over the complete lowered runtime, never one template at a time.
[[nodiscard]] AlVal xa_be_x64_fpx_preconds(auto rt_mod) {
  const auto rows = xa_be_x64_fpx_summaries(xa_air_mod_funcs(rt_mod), nullptr);
  const auto p = xa_be_x64_fpx_close(rows, AlMap{});
  const auto root = xa_be_x64_fpx_member(
    xa_append_fast(xa_air_rt_shake_core_roots(), xa_air_rt_compact_lib_core_roots()),
    p
  );
  [[maybe_unused]] const auto _r = [&]() -> AlVal {
    if (al_truthy(root)) {
      throw std::runtime_error(al_str(al_cat("unguarded x64 runtime root: ", root)));
    } else {
      return xa_be_x64_fpx_check_rows(rows, p);
    }
  }();
  [[maybe_unused]] const auto _d = xa_be_x64_fpx_data_check(xa_air_mod_data(rt_mod), p, nullptr);
  return p;
}

/// Re-coalesce newly split block fragments `cur` back to `prev` so no alloc-batch span crosses an FPX split/call.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_fix_batches(auto cur, auto prev, auto acc) {
  if (al_eq(cur, prev)) {
    return xa_rev_prepend(acc, prev);
  } else {
    return xa_be_x64_fpx_fix_batches(
      al_tail(cur),
      prev,
      al_cons(al_head(xa_air_opt_l_coalesce_blk(al_head(cur))), acc)
    );
  }
}

/// Rebuild split blocks in original order; `flags` names the feature each dispatch kind reads at its own guard.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_rewrite_blocks(auto bs, auto b, auto fn, auto flags, auto n, auto rev) {
  if (b >= xa_air_v_nblks(bs)) {
    return xa_air_list_to_vec(al_reverse(rev));
  } else {
    const auto blk = xa_air_v_blk_at(bs, b);
    const auto is = xa_air_blk_insts(blk);
    const auto r = xa_be_x64_fpx_rewrite(xa_be_x64_vec_to_list(is), fn, blk, flags, n, nullptr, rev);
    const auto rev1 = al_at_c<1>(r);
    const auto rev2 = [&]() -> AlVal {
      if (al_is_pair(rev1) &&
        (!(al_eq(al_tail(rev1), rev))) &&
        al_truthy(xa_air_opt_l_has_batch_attr_p(is, int64_t{0}, al_len(is)))) {
        return xa_be_x64_fpx_fix_batches(rev1, rev, nullptr);
      } else {
        return rev1;
      }
    }();
    return xa_be_x64_fpx_rewrite_blocks(
      bs,
      al_fx_add(b, int64_t{1}),
      fn,
      flags,
      al_at_c<0>(r),
      rev2
    );
  }
}

/// Generate a canonical RIP read, in an internal selector shared with the folded runtime reads.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_read(auto dst, auto feature) {
  return xa_air_mk_inst(
    al_list(al_list(dst, "i64")),
    "l.cpu.has",
    al_list(al_list(al_sym("imm-sym"), feature)),
    nullptr,
    nullptr,
    nullptr
  );
}

/// Reuse the checked whole-runtime result embedded in generated shards; a template-free build derives it live.
[[nodiscard]] AlVal xa_be_x64_fpx_user_table() {
  const auto p = xa_air_m4b_tmpl_fpre_only(xa_air_m4b_tmpl_texts(), AlMap{});
  if (al_len(p) == int64_t{0}) {
    return xa_air_rt_fpre_table();
  } else {
    return p;
  }
}

/// Zero-alloc tail-recursive operand scan: true iff any operand (including blk-ref/sw-arm) names a private `rt_*` symbol.
// local
[[nodiscard]] bool xa_be_x64_fpx_args_priv_p(auto args, auto rem) {
  if (!al_is_pair(args)) {
    if (al_is_null(rem)) {
      return false;
    } else {
      return xa_be_x64_fpx_args_priv_p(al_head(rem), al_tail(rem));
    }
  } else {
    const auto o = al_head(args);
    const auto tag = al_if(al_is_pair(o), [&]() { return al_head(o); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("imm-sym")) || al_eq(tag, al_sym("imm-data"))) {
      const auto nm = xa_air_v_op_arg1(o);
      if (al_truthy(xa_be_x64_fpx_private_label_p(al_if(al_is_str(nm), [&]() { return nm; }, [&]() { return al_str(nm); })))) {
        return true;
      } else {
        return xa_be_x64_fpx_args_priv_p(al_tail(args), rem);
      }
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      const auto a2 = xa_air_v_op_arg2(o);
      if (al_is_pair(a2)) {
        return xa_be_x64_fpx_args_priv_p(
          a2,
          al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_tail(args), rem); }, [&]() { return rem; })
        );
      } else {
        return xa_be_x64_fpx_args_priv_p(al_tail(args), rem);
      }
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto br = xa_air_v_op_arg2(o);
      const auto a2 = al_if((al_is_pair(br) && al_eq(al_head(br), al_sym("blk-ref"))), [&]() { return xa_air_v_op_arg2(br); }, [&]() { return nullptr; });
      if (al_is_pair(a2)) {
        return xa_be_x64_fpx_args_priv_p(
          a2,
          al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_tail(args), rem); }, [&]() { return rem; })
        );
      } else {
        return xa_be_x64_fpx_args_priv_p(al_tail(args), rem);
      }
    } else {
      return xa_be_x64_fpx_args_priv_p(al_tail(args), rem);
    }
  }
}

/// True when `op` can trigger FP feature legalization or cached-flag folding.
// local
[[nodiscard]] AlVal xa_be_x64_fpx_op_interesting_p(auto op0) {
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  return al_and(
    (al_len(op) >= int64_t{5}),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto c0 = al_at_c<0>(op);
        const auto c2 = al_at_c<2>(op);
        return (((c0 == int64_t{118}) &&
            (c2 == int64_t{102}) &&
            (al_equal(op, "v.fma") || al_equal(op, "v.f16.widen") || al_equal(op, "v.f16.narrow"))) ||
          ((c0 == int64_t{108}) &&
            (((c2 == int64_t{102}) &&
                (al_equal(op, "l.fma") ||
                  al_equal(op, "l.fmsub") ||
                  al_equal(op, "l.f16.widen") ||
                  al_equal(op, "l.f16.narrow") ||
                  al_equal(op, "l.ffloor") ||
                  al_equal(op, "l.fceil") ||
                  al_equal(op, "l.ftrunc"))) ||
              ((c2 == int64_t{99}) && al_equal(op, "l.cpu.has")) ||
              ((c2 == int64_t{115}) && al_equal(op, "l.sym.addr")))));
      }();
    }
  );
}

/// One-pass zero-alloc gate for non-runtime user functions: returns t only when an FPX op or private `rt_*` symbol exists.
// local
[[nodiscard]] bool xa_be_x64_fpx_user_needs_p(auto bs, int64_t b, int64_t nb, auto is, int64_t i, int64_t ni) {
  if (i < ni) {
    const auto in = al_vec_ref(is, i);
    const auto op = xa_air_inst_op(in);
    if (al_truthy(xa_be_x64_fpx_op_interesting_p(op)) ||
      xa_be_x64_fpx_args_priv_p(xa_air_inst_args(in), nullptr)) {
      return true;
    } else {
      return xa_be_x64_fpx_user_needs_p(bs, b, nb, is, al_fx_add(i, int64_t{1}), ni);
    }
  } else if (b >= nb) {
    return false;
  } else {
    const auto blk = al_vec_ref(bs, b);
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) && xa_be_x64_fpx_args_priv_p(xa_air_term_args(tm), nullptr)) {
      return true;
    } else {
      const auto nis = xa_air_blk_insts(blk);
      return xa_be_x64_fpx_user_needs_p(
        bs,
        al_fx_add(b, int64_t{1}),
        nb,
        nis,
        int64_t{0},
        al_len(nis)
      );
    }
  }
}

/// Legalize final x86 AIR before MIR. Only trusted runtime compilation can inherit a computed precondition.
[[nodiscard]] AlVal xa_be_x64_legalize_fpx(auto orig, auto p, auto runtime) {
  const auto bs0 = xa_air_fn_blocks(orig);
  if (al_is_null(runtime) &&
    al_is_null(p) &&
    (!(xa_be_x64_fpx_user_needs_p(
      bs0,
      int64_t{0},
      xa_air_v_nblks(bs0),
      nullptr,
      int64_t{0},
      int64_t{0}
    )))) {
    return orig;
  } else {
    const auto fn = xa_be_x64_fpx_fold(orig);
    const auto bs = xa_air_fn_blocks(fn);
    const auto d = xa_be_x64_fpx_defs(bs, int64_t{0}, int64_t{0}, nullptr, int64_t{0});
    const auto mask = (al_tail(d) & int64_t{11});
    const auto r = xa_be_x64_fpx_summary(fn, d, runtime);
    const auto nm = xa_air_fn_name(fn);
    const auto fp = [&]() -> AlVal {
      if (al_truthy(p) || al_truthy(runtime)) {
        return p;
      } else if (al_truthy(xa_be_x64_fpx_any_private_p(al_at_c<1>(r))) ||
        al_truthy(xa_be_x64_fpx_any_private_p(al_at_c<2>(r)))) {
        return xa_be_x64_fpx_user_table();
      } else {
        return nullptr;
      }
    }();
    const auto own = al_and(
      runtime,
      [&]() -> AlVal {
        return al_and(fp, [&]() -> AlVal { return xa_sb_get_val(nm, fp); });
      }
    );
    const auto bad = al_and(fp, [&]() -> AlVal { return xa_be_x64_fpx_member(al_at_c<2>(r), fp); });
    const auto need = al_or(
      al_at_c<0>(r),
      [&]() -> AlVal {
        return al_and(fp, [&]() -> AlVal { return xa_be_x64_fpx_member(al_at_c<1>(r), fp); });
      }
    );
    [[maybe_unused]] const auto _check = [&]() -> AlVal {
      if (al_truthy(bad) || (al_truthy(need) && (!al_truthy(own)))) {
        throw std::runtime_error(al_str(al_cat("unproven x64 FP feature in ", nm)));
      } else {
        return true;
      }
    }();
    const auto marked = [&]() -> AlVal {
      if (al_truthy(own)) {
        return xa_air_mk_fn(
          nm,
          xa_air_fn_params(fn),
          xa_air_fn_rets(fn),
          xa_air_fn_effects(fn),
          xa_air_fn_caps(fn),
          bs,
          xa_air_fn_valtbl(fn),
          xa_air_fn_valord(fn),
          xa_air_fn_blkidx(fn),
          al_cons(sexp("fpre", "avx2-fma"), xa_air_fn_attrs(fn))
        );
      } else {
        return fn;
      }
    }();
    if (mask == int64_t{0}) {
      return marked;
    } else {
      return xa_air_opt_rebuild_fn(
        marked,
        xa_be_x64_fpx_rewrite_blocks(
          bs,
          int64_t{0},
          fn,
          std::vector<AlVal>{"avx2-fma", "f16c", "sse41"},
          int64_t{1},
          nullptr
        )
      );
    }
  }
}

/// Lower a scalar `l.fma` / `l.fmsub` instruction `ins` (the lower-blk-insts fast path), with the block codegen
/// context `ctx` (data map, loc map, vmap, frame), onto codegen state `st`.
[[nodiscard]] AlVal xa_be_x64_lower_fma_op(auto ins, auto opstr, auto ctx, auto st) {
  const auto args = xa_air_inst_args(ins);
  const auto d0 = al_head(xa_air_inst_dsts(ins));
  const auto d0_xloc = xa_be_x64_vreg_loc(
    xa_air_v_dst_name(d0),
    al_at_c<2>(ctx),
    al_at_c<3>(ctx),
    al_at_c<4>(ctx)
  );
  (void)(xa_be_x64_fpx_require(ins, "fma3"));
  return xa_be_x64_emit_hw_fma_ex(
    nullptr,
    al_equal(opstr, "l.fmsub"),
    al_str(xa_air_v_dst_type(d0)),
    d0_xloc,
    al_head(args),
    al_nth(int64_t{1}, args),
    al_nth(int64_t{2}, args),
    al_at_c<2>(ctx),
    al_at_c<3>(ctx),
    al_at_c<4>(ctx),
    al_at_c<1>(ctx),
    st
  );
}

/// Fail closed if a native op reaches isel without the backend's dispatch marker.
[[nodiscard]] AlVal xa_be_x64_fpx_require(auto ins, auto marker) {
  if (al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), marker))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("unlegalized x64 FP operation: ", xa_air_inst_op(ins))));
  }
}

/// Widen a half of the signed-byte inputs in SSE2, then sum adjacent pairs as wrapping i32 lanes.
// local
[[nodiscard]] AlVal xa_be_x64_sdot_i8_half(auto unpack, auto a, auto b, auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(unpack, a, a), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(unpack, b, b), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{220}, a, int64_t{8}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_emit(al_list(int64_t{220}, b, int64_t{8}), _x_th_4);
  return xa_be_x64_emit(al_list(int64_t{217}, a, b), _x_th_5);
}

/// Regroup four signed-byte products per output lane using two cross-register shuffles.
// local
[[nodiscard]] AlVal xa_be_x64_sdot_i8(auto a, auto b, auto hi_a, auto hi_b, auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{152}, hi_a, a), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{152}, hi_b, b), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_sdot_i8_half(int64_t{218}, a, b, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_x64_sdot_i8_half(int64_t{219}, hi_a, hi_b, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_x64_emit(al_list(int64_t{152}, b, a), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_x64_emit(al_list(int64_t{221}, b, hi_a, int64_t{136}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_x64_emit(al_list(int64_t{221}, a, hi_a, int64_t{221}), _x_th_7);
  return xa_be_x64_emit(al_list(int64_t{154}, a, b), _x_th_8);
}

/// Preserve the low 128 bits of borrowed registers; legacy SSE instructions preserve their high halves.
// local
[[nodiscard]] AlVal xa_be_x64_sdot_save(auto xs, auto off, auto store_p, auto st) {
  if (al_is_null(xs)) {
    return st;
  } else {
    return xa_be_x64_sdot_save(
      al_tail(xs),
      al_fx_add(off, int64_t{16}),
      store_p,
      xa_be_x64_emit(
        al_if(al_truthy(store_p), [&]() { return al_list(int64_t{98}, int64_t{4}, off, al_head(xs)); }, [&]() { return al_list(int64_t{97}, al_head(xs), int64_t{4}, off); }),
        st
      )
    );
  }
}

/// Four dot temporaries may need to avoid four live XMM locations, so use a wider pool than ordinary isel. Public:
/// the FP16 narrowing in src/xa_be_x64_isel_b.aln shares it, and a per-module (XAO) build links the two modules.
[[nodiscard]] AlVal xa_be_x64_sdot_temp(auto avoid) {
  return xa_be_x64_pick_temp_loop(
    sexp(
      int64_t{15},
      int64_t{14},
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      int64_t{5},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13}
    ),
    avoid
  );
}

/// Bitmask of XMM/YMM registers assigned to any vreg in frame xloc vector `xm`, or 65535 when `xm` is not a vector.
// local
[[nodiscard]] AlVal xa_be_x64_sdot_used_xmms(auto xm, int64_t i, int64_t n, int64_t mask) {
  if (!al_is_vec(xm)) {
    return int64_t{65535};
  } else if (i >= n) {
    return mask;
  } else {
    const auto xl = al_vec_ref(xm, i);
    return xa_be_x64_sdot_used_xmms(
      xm,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_is_pair(xl) && (al_eq(al_head(xl), al_sym("xmm")) || al_eq(al_head(xl), al_sym("ymm")))), [&]() { return (mask | al_shl(int64_t{1}, al_tail(xl))); }, [&]() { return mask; })
    );
  }
}

/// Pick an unused XMM temp outside `avoid` when `free15` holds, falling back to `xa-be-x64-sdot-temp`.
// local
[[nodiscard]] AlVal xa_be_x64_sdot_pick(auto pool, auto avoid, int64_t used) {
  if (al_is_null(pool)) {
    return xa_be_x64_sdot_temp(avoid);
  } else if ((!(al_truthy(xa_be_x64_in_list_p(al_head(pool), avoid)))) &&
    ((al_head(pool) == int64_t{15}) ||
      ((used & al_shl(int64_t{1}, al_head(pool))) == int64_t{0}))) {
    return al_head(pool);
  } else {
    return xa_be_x64_sdot_pick(al_tail(pool), avoid, used);
  }
}

/// Subset of `temps` that may hold a live or callee-saved XMM value and must be preserved across `v.sdot`.
// local
[[nodiscard]] AlVal xa_be_x64_sdot_saves(auto temps, auto free15, int64_t used, auto acc) {
  if (al_is_null(temps)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(temps);
    return xa_be_x64_sdot_saves(
      al_tail(temps),
      free15,
      used,
      [&]() -> AlVal {
        if (al_truthy(free15) &&
          ((r == int64_t{15}) || ((used & al_shl(int64_t{1}, r)) == int64_t{0}))) {
          return acc;
        } else {
          return al_cons(r, acc);
        }
      }()
    );
  }
}

/// Lower a signed dot without clobbering a live input, even when the destination aliases the accumulator.
/// On SysV/Android (`xmm15` free, all XMMs caller-saved), picks unallocated XMM temps first to avoid stack spills.
[[nodiscard]] AlVal xa_be_x64_emit_vsdot(auto dst, auto args, auto valtbl, auto lm, auto vm, auto fr, auto dm, auto st) {
  const auto acc = al_head(args);
  const auto a = al_nth(int64_t{1}, args);
  const auto b = al_nth(int64_t{2}, args);
  const auto i8_p = al_equal(al_nth(int64_t{0}, xa_be_x64_vec_info(xa_air_v_op_type(a, valtbl))), "i8");
  const auto avoid = al_list(
    xa_be_x64_op_xmm_id(dst),
    xa_be_x64_v_op_xid(acc, lm, vm, fr),
    xa_be_x64_v_op_xid(a, lm, vm, fr),
    xa_be_x64_v_op_xid(b, lm, vm, fr)
  );
  const auto free15 = xa_be_x64_xmm_free_p(fr, int64_t{15});
  const auto xm = al_at_c<25>(fr);
  const auto used = [&]() -> AlVal {
    if (al_truthy(free15)) {
      return xa_be_x64_sdot_used_xmms(
        xm,
        int64_t{0},
        (al_is_vec(xm) ? al_len(xm) : int64_t{0}),
        int64_t{0}
      );
    } else {
      return int64_t{65535};
    }
  }();
  const auto pool = sexp(
    int64_t{15},
    int64_t{14},
    int64_t{13},
    int64_t{12},
    int64_t{11},
    int64_t{10},
    int64_t{9},
    int64_t{8},
    int64_t{7},
    int64_t{6},
    int64_t{5},
    int64_t{4},
    int64_t{3},
    int64_t{2},
    int64_t{1},
    int64_t{0}
  );
  const auto ra = xa_be_x64_sdot_pick(pool, avoid, used);
  const auto rb = xa_be_x64_sdot_pick(pool, al_cons(ra, avoid), used);
  const auto ha = al_if(al_truthy(i8_p), [&]() { return xa_be_x64_sdot_pick(pool, al_cons(rb, al_cons(ra, avoid)), used); }, [&]() { return nullptr; });
  const auto hb = al_if(al_truthy(i8_p), [&]() { return xa_be_x64_sdot_pick(pool, al_cons(ha, al_cons(rb, al_cons(ra, avoid))), used); }, [&]() { return nullptr; });
  const auto temps = al_if(al_truthy(i8_p), [&]() { return al_list(ra, rb, ha, hb); }, [&]() { return al_list(ra, rb); });
  const auto saves = xa_be_x64_sdot_saves(temps, free15, used, nullptr);
  const auto nb = al_fx_mul(xa_list_len(saves), int64_t{16});
  const auto s00 = [&]() -> AlVal {
    if (nb > int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{12}, int64_t{4}, nb), _x_th_1);
      return xa_be_x64_sdot_save(saves, int64_t{0}, true, _x_th_2);
    } else {
      return st;
    }
  }();
  const auto s0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s00;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(a, ra, lm, vm, fr, dm, _x_th_1);
    return xa_be_x64_load_op_xmm(b, rb, lm, vm, fr, dm, _x_th_2);
  }();
  const auto s1 = al_if(al_truthy(i8_p), [&]() { return xa_be_x64_sdot_i8(ra, rb, ha, hb, s0); }, [&]() { return xa_be_x64_emit(al_list(int64_t{217}, ra, rb), s0); });
  const auto s2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = s1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_xmm(acc, rb, lm, vm, fr, dm, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{154}, ra, rb), _x_th_2);
    return xa_be_x64_store_xmm(dst, ra, fr, _x_th_3);
  }();
  if (nb > int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = s2;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_sdot_save(saves, int64_t{0}, nullptr, _x_th_1);
    return xa_be_x64_emit(al_list(int64_t{11}, int64_t{4}, nb), _x_th_2);
  } else {
    return s2;
  }
}

/// Text of `(rt-air-v1 ...)` appended to an x86-64 MIR dump, or "" for dump-only mode without a linked image.
[[nodiscard]] AlVal xa_be_x64_mir_dump_rt_air(auto lmod) {
  if (al_is_vec(lmod) &&
    (al_len(lmod) > int64_t{0}) &&
    al_eq(al_at_c<0>(lmod), al_sym("rt-air-ctx"))) {
    return xa_m4b_build_rt_air_v1(lmod);
  } else {
    return "";
  }
}

