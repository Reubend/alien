// [Alien pure view (cpp) | 263 fns, 0 structs | 0 effectful]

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
template <typename R, typename T> inline R al_narrow(T&& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, R>) return static_cast<T&&>(x);
  else if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return R{}; }
  else if constexpr (requires { typename R::value_type; std::declval<const R&>().has_value(); *std::declval<const R&>(); }) {
    if constexpr (requires { x.is_null(); }) return x.is_null() ? R{} : R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
    else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? R(al_narrow<typename R::value_type>(*x)) : R{};
    else return R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
  } else if constexpr (requires { x.template try_as<R>(); }) {
    if (const auto* p = x.template try_as<R>()) return *p;
    if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
    else return R{};
  } else if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_pointer_v<D> && requires { static_cast<bool>(x); *x; }) return static_cast<bool>(x) ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_same_v<R, std::string> && !std::is_same_v<D, std::string> &&
                     requires { typename R::value_type; std::declval<R&>().push_back(std::declval<typename R::value_type>()); } &&
                     requires { x.begin(); x.end(); x.size(); }) {
    R out;
    if constexpr (requires { out.reserve(x.size()); }) out.reserve(x.size());
    for (const auto& e : x) out.push_back(al_narrow<typename R::value_type>(e));
    return out;
  } else { (void)x; return R{}; }
}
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
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_ra_resolve_parcopy_fp(auto copies, auto tmp_reg, auto fpo);
[[nodiscard]] AlVal xa_air_ra_lx_raw_copied(auto ivs, auto m);
[[nodiscard]] AlVal xa_air_ra_lx_pos_masks(auto regs, auto exp_m, auto idx_m, auto m);
[[nodiscard]] AlVal xa_air_ra_lx_pos_masks_v(auto v, auto k, auto bit, auto m);
[[nodiscard]] AlVal xa_air_ra_lx_soft_vec(auto i, auto n, auto names, auto soft_m, auto acc);
[[nodiscard]] AlVal xa_air_ra_lx_clob_mask(auto iv, auto cx);
[[nodiscard]] AlVal xa_air_ra_lx_xp_mask(auto xp, auto csp_v, auto pos_mask, auto caller, auto acc);
[[nodiscard]] AlVal xa_air_ra_lx_span_mask(auto iv, auto clob_map, auto names, auto i, auto acc);
[[nodiscard]] AlVal xa_air_ra_lx_cand_code(auto iv, auto allow_raw_root_p);
[[nodiscard]] AlVal xa_air_ra_lx_step_hints_u(auto iv, int64_t s, auto rs, auto cm, auto cands, auto cmask, auto rest_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm);
[[nodiscard]] AlVal xa_air_ra_lx_step_rest_u(auto iv, int64_t s, auto rs, auto cm, auto cands, auto cmask, auto rest_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm);
[[nodiscard]] AlVal xa_air_ra_ls_loop_u(auto sorted_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm);
[[nodiscard]] AlVal xa_air_ra_lx_nils(auto n, auto acc);
[[nodiscard]] AlVal xa_air_ra_ranges_keep_across(auto ps, auto rs, auto acc);
[[nodiscard]] AlVal xa_air_ra_finalize_frame_and_res_used(auto mode, auto mfn, auto target, auto order, auto ivinfo, auto ivs, auto loc_map, auto gc_next, auto raw_next, auto raw_sizes, auto skip_parcopy_p, auto need_moves_p, auto used_mask);
[[nodiscard]] AlVal xa_air_ra_finalize_frame_and_res_live(auto mode, auto mfn, auto target, auto order, auto ivinfo, auto ivs, auto loc_map, auto gc_next, auto raw_next, auto raw_sizes, auto skip_parcopy_p, auto need_moves_p, auto used_mask, auto live_in);
[[nodiscard]] AlVal xa_air_ra_opnds_defined_p(auto opnds, auto defs);
[[nodiscard]] AlVal xa_air_ra_opnds_add_defs(auto opnds, auto defs);
[[nodiscard]] AlVal xa_air_ra_unique_preds_loop(auto blks, auto i, auto n, auto want, auto m);
[[nodiscard]] AlVal xa_air_ra_unique_preds_succs(auto succs, auto p, auto n, auto want, auto m);
[[nodiscard]] AlVal xa_air_ra_trap_cands(auto ord, auto blks, auto cold_v, auto acc);
[[nodiscard]] AlVal xa_air_ra_minsts_flag_p(auto minsts, auto i, auto n, auto mask);
[[nodiscard]] AlVal xa_air_ra_trap_hoist_map(auto ord, auto blks, auto want, auto preds, auto cold_v, auto hs, auto ps, auto pm, auto k);
[[nodiscard]] AlVal xa_air_ra_hoist_traps_loop(auto ord, auto hs, auto ps, auto pm, auto acc);
[[nodiscard]] AlVal xa_air_ra_remat_fact_vars(auto facts, auto acc);
[[nodiscard]] AlVal xa_air_ra_remat_arg_vars(auto args, auto acc);
[[nodiscard]] AlVal xa_air_ra_remat_mark_bad(auto xs, auto ys, auto bad);
[[nodiscard]] AlVal xa_air_ra_remat_fresh(auto vn, int64_t k, auto valtbl, auto taken);
[[nodiscard]] int64_t xa_air_ra_remat_vregs_per_slot();
[[nodiscard]] AlVal xa_air_ra_remat_any_val_slot_p(auto vregs, int64_t i, int64_t n, auto loc_map);

/// Returns true when a parallel-copy location is a stack/memory slot (`gc-slot`, `raw-slot`, `simd-slot`, or `scratch-slot`).
[[nodiscard]] AlVal xa_air_ra_parcopy_slot_p(auto loc) {
  return (al_is_pair(loc) &&
    (al_eq(al_head(loc), al_sym("gc-slot")) ||
      al_eq(al_head(loc), al_sym("raw-slot")) ||
      al_eq(al_head(loc), al_sym("simd-slot")) ||
      al_eq(al_head(loc), al_sym("scratch-slot"))));
}

/// Prefix-matching helper used to classify FP and SIMD register names (non-allocating).
[[nodiscard]] AlVal xa_air_ra_parcopy_starts_with_p(auto s, auto pfx) {
  return al_string_eq_at(s, int64_t{0}, pfx);
}

/// Checks whether an ASCII code point is a decimal digit `'0'..'9'`.
[[nodiscard]] AlVal xa_air_ra_parcopy_digit_p(auto cc) {
  return ((cc >= int64_t{48}) && (cc <= int64_t{57}));
}

/// Identifies 128-bit+ SIMD locations (tagged SIMD slots, `ymm*`/`zmm*`, or AArch64 `q*`/`v*` regs).
[[nodiscard]] AlVal xa_air_ra_parcopy_simd_loc_p(auto loc) {
  if (al_is_pair(loc)) {
    return (al_eq(al_head(loc), al_sym("simd-slot")) ||
      (al_eq(al_head(loc), al_sym("raw-slot")) &&
        al_is_pair(al_tail(al_tail(loc))) &&
        al_eq(al_nth(int64_t{2}, loc), al_sym("simd"))));
  } else if (al_is_str(loc)) {
    return al_or(
      xa_air_ra_parcopy_starts_with_p(loc, "ymm"),
      [&]() -> AlVal {
        return al_or(
          xa_air_ra_parcopy_starts_with_p(loc, "zmm"),
          [&]() -> AlVal {
            return al_and(
              (al_len(loc) >= int64_t{2}),
              [&]() -> AlVal {
                return al_and(
                  ((al_at_c<0>(loc) == int64_t{113}) || (al_at_c<0>(loc) == int64_t{118})),
                  [&]() -> AlVal {
                    return xa_air_ra_parcopy_digit_p(al_at_c<1>(loc));
                  }
                );
              }
            );
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// True when the list `xs` has at most `k` elements; walks at most k+1 cells.
[[nodiscard]] AlVal xa_air_ra_len_le_p(auto xs, auto k) {
  if (al_is_null(xs)) {
    return true;
  } else if (k <= int64_t{0}) {
    return nullptr;
  } else {
    return xa_air_ra_len_le_p(al_tail(xs), al_fx_sub(k, int64_t{1}));
  }
}

/// xa-air-ra-parcopy-validate for a short copy list: the destinations seen so far live in a list compared with `equal`,
/// as the map keys compare, so the verdict and its order are unchanged without hashing every location.
[[nodiscard]] AlVal xa_air_ra_parcopy_validate_l(auto copies, auto tmp_reg, auto seen) {
  if (al_is_null(copies)) {
    return nullptr;
  } else {
    const auto p = al_head(copies);
    const auto d = al_head(p);
    const auto s = al_tail(p);
    if (al_equal(d, tmp_reg) || al_equal(s, tmp_reg)) {
      return al_list(al_sym("err"), al_cat("parcopy tmp-reg conflict: ", al_format_sexp(tmp_reg)));
    } else if (al_truthy(xa_air_ra_in_list_p(d, seen))) {
      return al_list(al_sym("err"), al_cat("parcopy duplicate destination: ", al_format_sexp(d)));
    } else {
      return xa_air_ra_parcopy_validate_l(al_tail(copies), tmp_reg, al_cons(d, seen));
    }
  }
}

/// Rejects parallel copies that touch the reserved cycle-break temp register or assign the same destination twice.
[[nodiscard]] AlVal xa_air_ra_parcopy_validate(auto copies, auto tmp_reg, auto dsts) {
  if (al_is_null(copies)) {
    return nullptr;
  } else {
    const auto p = al_head(copies);
    const auto d = al_head(p);
    const auto s = al_tail(p);
    if (al_equal(d, tmp_reg) || al_equal(s, tmp_reg)) {
      return al_list(al_sym("err"), al_cat("parcopy tmp-reg conflict: ", al_format_sexp(tmp_reg)));
    } else if (al_has(dsts, d)) {
      return al_list(al_sym("err"), al_cat("parcopy duplicate destination: ", al_format_sexp(d)));
    } else {
      return xa_air_ra_parcopy_validate(al_tail(copies), tmp_reg, al_put(dsts, d, true));
    }
  }
}

/// Drops trivial `dst == src` identity moves before parallel-copy scheduling.
[[nodiscard]] AlVal xa_air_ra_parcopy_filter_self(auto copies, auto acc) {
  if (al_is_null(copies)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(copies);
    return xa_air_ra_parcopy_filter_self(
      al_tail(copies),
      al_if(al_equal(al_head(p), al_tail(p)), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Classifies any location belonging to the unified FP/SIMD register-and-slot partition: SIMD slots and the register
/// names `xmm*`/`ymm*`/`zmm*` and `d`/`q`/`v` followed by a digit (`simd-loc-p` or `fp-reg-p`, dispatched on the
/// first character so general-purpose register names cost one test).
[[nodiscard]] AlVal xa_air_ra_parcopy_fp_simd_p(auto loc) {
  if (al_is_pair(loc)) {
    return xa_air_ra_parcopy_simd_loc_p(loc);
  } else if (al_is_str(loc)) {
    const auto n = al_len(loc);
    if (n == int64_t{0}) {
      return nullptr;
    } else {
      const auto c0 = al_at_c<0>(loc);
      if (c0 == int64_t{120}) {
        return xa_air_ra_parcopy_starts_with_p(loc, "xmm");
      } else if (c0 == int64_t{121}) {
        return xa_air_ra_parcopy_starts_with_p(loc, "ymm");
      } else if (c0 == int64_t{122}) {
        return xa_air_ra_parcopy_starts_with_p(loc, "zmm");
      } else if ((c0 == int64_t{113}) || (c0 == int64_t{118}) || (c0 == int64_t{100})) {
        return al_and(
          (n >= int64_t{2}),
          [&]() -> AlVal {
            return xa_air_ra_parcopy_digit_p(al_at_c<1>(loc));
          }
        );
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Checks whether an FP/SIMD copy partition touches any 16-byte SIMD location to select wide scratch temporaries.
[[nodiscard]] AlVal xa_air_ra_parcopy_has_simd_p(auto copies) {
  if (al_is_null(copies)) {
    return nullptr;
  } else if (al_truthy(xa_air_ra_parcopy_simd_loc_p(al_head(al_head(copies)))) ||
    al_truthy(xa_air_ra_parcopy_simd_loc_p(al_tail(al_head(copies))))) {
    return true;
  } else {
    return xa_air_ra_parcopy_has_simd_p(al_tail(copies));
  }
}

/// Checks whether a copy partition names a 256-bit "ymm" register (x86-64 edges carrying AVX vectors), whose cycles
/// must break through the 32-byte `ymm-tmp` rather than a 16-byte temp.
[[nodiscard]] AlVal xa_air_ra_parcopy_has_ymm_p(auto copies) {
  if (al_is_null(copies)) {
    return nullptr;
  } else if ((al_is_str(al_head(al_head(copies))) &&
      al_truthy(xa_air_ra_parcopy_starts_with_p(al_head(al_head(copies)), "ymm"))) ||
    (al_is_str(al_tail(al_head(copies))) &&
      al_truthy(xa_air_ra_parcopy_starts_with_p(al_tail(al_head(copies)), "ymm")))) {
    return true;
  } else {
    return xa_air_ra_parcopy_has_ymm_p(al_tail(copies));
  }
}

/// Splits parallel copies into initial FP/SIMD and GPR buckets while seeding the set of FP/SIMD-touched locations.
[[nodiscard]] AlVal xa_air_ra_parcopy_seed(auto copies, auto fp_locs, auto fp_simd_acc, auto gpr_acc) {
  if (al_is_null(copies)) {
    return al_list(fp_locs, fp_simd_acc, al_reverse(gpr_acc));
  } else {
    const auto p = al_head(copies);
    const auto d = al_head(p);
    const auto s = al_tail(p);
    if (al_truthy(xa_air_ra_parcopy_fp_simd_p(d)) || al_truthy(xa_air_ra_parcopy_fp_simd_p(s))) {
      return xa_air_ra_parcopy_seed(
        al_tail(copies),
        al_put(al_put(fp_locs, d, true), s, true),
        al_cons(p, fp_simd_acc),
        gpr_acc
      );
    } else {
      return xa_air_ra_parcopy_seed(al_tail(copies), fp_locs, fp_simd_acc, al_cons(p, gpr_acc));
    }
  }
}

/// Iterates transitive closure over shared slots so any move touching an FP/SIMD-connected slot stays in the FP/SIMD partition.
[[nodiscard]] AlVal xa_air_ra_parcopy_expand(auto rem, auto fp_locs, auto fp_simd_acc, auto gpr_acc, auto changed) {
  if (al_is_null(rem)) {
    if (al_truthy(changed)) {
      return xa_air_ra_parcopy_expand(al_reverse(gpr_acc), fp_locs, fp_simd_acc, nullptr, nullptr);
    } else {
      return al_list(al_reverse(gpr_acc), al_reverse(fp_simd_acc));
    }
  } else {
    const auto p = al_head(rem);
    const auto d = al_head(p);
    const auto s = al_tail(p);
    if (al_has(fp_locs, d) || al_has(fp_locs, s)) {
      return xa_air_ra_parcopy_expand(
        al_tail(rem),
        al_put(al_put(fp_locs, d, true), s, true),
        al_cons(p, fp_simd_acc),
        gpr_acc,
        true
      );
    } else {
      return xa_air_ra_parcopy_expand(
        al_tail(rem),
        fp_locs,
        fp_simd_acc,
        al_cons(p, gpr_acc),
        changed
      );
    }
  }
}

/// Partition GPR vs unified FP/SIMD moves (with transitive slot-closure so shared raw-slots stay together); without an
/// FP/SIMD move no location can join that partition, so the closure is skipped.
[[nodiscard]] AlVal xa_air_ra_parcopy_partition(auto copies) {
  const auto seeded = xa_air_ra_parcopy_seed(copies, AlMap{}, nullptr, nullptr);
  if (al_is_null(al_nth(int64_t{1}, seeded))) {
    return al_list(al_nth(int64_t{2}, seeded), nullptr);
  } else {
    return xa_air_ra_parcopy_expand(
      al_nth(int64_t{2}, seeded),
      al_nth(int64_t{0}, seeded),
      al_nth(int64_t{1}, seeded),
      nullptr,
      nullptr
    );
  }
}

/// Counts how many pending parallel copies still read each source location to find safe overwrite targets.
[[nodiscard]] AlVal xa_air_ra_parcopy_src_counts(auto rem, auto counts) {
  if (al_is_null(rem)) {
    return counts;
  } else {
    const auto s = al_tail(al_head(rem));
    const auto c0 = al_get(counts, s);
    return xa_air_ra_parcopy_src_counts(
      al_tail(rem),
      al_put(counts, s, al_fx_add(al_if(al_is_null(c0), [&]() { return int64_t{0}; }, [&]() { return c0; }), int64_t{1}))
    );
  }
}

/// Finds a pending copy whose destination has zero remaining readers so it can be emitted without clobbering live inputs.
[[nodiscard]] AlVal xa_air_ra_parcopy_find_ready(auto rem, auto counts, auto prev_rev) {
  if (al_is_null(rem)) {
    return nullptr;
  } else {
    const auto p = al_head(rem);
    const auto c0 = al_get(counts, al_head(p));
    if (al_if(al_is_null(c0), [&]() { return int64_t{0}; }, [&]() { return c0; }) == int64_t{0}) {
      return al_cons(p, xa_rev_prepend(prev_rev, al_tail(rem)));
    } else {
      return xa_air_ra_parcopy_find_ready(al_tail(rem), counts, al_cons(p, prev_rev));
    }
  }
}

/// True when some pending copy of `rem` reads location `d`.
[[nodiscard]] AlVal xa_air_ra_parcopy_read_p(auto rem, auto d) {
  if (al_is_null(rem)) {
    return nullptr;
  } else if (al_equal(al_tail(al_head(rem)), d)) {
    return true;
  } else {
    return xa_air_ra_parcopy_read_p(al_tail(rem), d);
  }
}

/// xa-air-ra-parcopy-find-ready for a short pending list `all`: a copy is ready when no pending copy reads its
/// destination (a zero source count), found by scanning instead of building the count map; same pick and order.
[[nodiscard]] AlVal xa_air_ra_parcopy_find_ready_l(auto rem, auto all, auto prev_rev) {
  if (al_is_null(rem)) {
    return nullptr;
  } else {
    const auto p = al_head(rem);
    if (al_truthy(xa_air_ra_parcopy_read_p(all, al_head(p)))) {
      return xa_air_ra_parcopy_find_ready_l(al_tail(rem), all, al_cons(p, prev_rev));
    } else {
      return al_cons(p, xa_rev_prepend(prev_rev, al_tail(rem)));
    }
  }
}

/// Picks a slot-targeted copy within a cycle so x86-64 can break memory cycles via `scratch-slot` instead of starving `r11`.
[[nodiscard]] AlVal xa_air_ra_parcopy_find_slot_pair(auto rem) {
  if (al_is_null(rem)) {
    return nullptr;
  } else if (al_truthy(xa_air_ra_parcopy_slot_p(al_head(al_head(rem))))) {
    return al_head(rem);
  } else {
    return xa_air_ra_parcopy_find_slot_pair(al_tail(rem));
  }
}

/// Redirects all pending copies reading `old-src` to read from the cycle-break temporary `new-src`.
[[nodiscard]] AlVal xa_air_ra_parcopy_rewrite_src(auto rem, auto old_src, auto new_src, auto acc) {
  if (al_is_null(rem)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(rem);
    return xa_air_ra_parcopy_rewrite_src(
      al_tail(rem),
      old_src,
      new_src,
      al_cons(al_if(al_equal(al_tail(p), old_src), [&]() { return al_cons(al_head(p), new_src); }, [&]() { return p; }), acc)
    );
  }
}

/// Emit move lowering mem-to-mem via `mem-tmp` (never emitting mem-to-mem directly!)
[[nodiscard]] AlVal xa_air_ra_parcopy_emit_mov(auto dst, auto src, auto mem_tmp, auto acc) {
  if (al_truthy(xa_air_ra_parcopy_slot_p(dst)) && al_truthy(xa_air_ra_parcopy_slot_p(src))) {
    return al_cons(al_list(al_sym("mov"), dst, mem_tmp), al_cons(al_list(al_sym("mov"), mem_tmp, src), acc));
  } else {
    return al_cons(al_list(al_sym("mov"), dst, src), acc);
  }
}

/// The pending copy of `rem` reading location `loc`, or nil.
[[nodiscard]] AlVal xa_air_ra_parcopy_reader(auto rem, auto loc) {
  if (al_is_null(rem)) {
    return nullptr;
  } else if (al_equal(al_tail(al_head(rem)), loc)) {
    return al_head(rem);
  } else {
    return xa_air_ra_parcopy_reader(al_tail(rem), loc);
  }
}

/// True when the cycle from copy `p` (each destination read by the next pending copy, back to `p0`, at most `k` steps)
/// holds a slot-to-slot copy, or is no simple cycle, so the memory temp `r11` cannot hold its broken value.
[[nodiscard]] AlVal xa_air_ra_parcopy_cycle_m2m_p(auto rem, auto p0, auto p, auto k) {
  const auto nx = xa_air_ra_parcopy_reader(rem, al_head(p));
  if (al_is_null(nx) || (k <= int64_t{0})) {
    return true;
  } else if (al_truthy(xa_air_ra_parcopy_slot_p(al_head(p))) &&
    al_truthy(xa_air_ra_parcopy_slot_p(al_tail(p)))) {
    return true;
  } else if (al_equal(al_head(nx), al_head(p0))) {
    return nullptr;
  } else {
    return xa_air_ra_parcopy_cycle_m2m_p(rem, p0, nx, al_fx_sub(k, int64_t{1}));
  }
}

/// The first register of `rtmps` (`(reg . free-p)`) that may break the cycle through pending copy `p0` (all pending
/// copies lie on simple cycles when none is ready): a free register (no memory move uses it) always, the memory temp
/// only for a cycle without a slot-to-slot copy, since only that cycle's copies run while it holds the broken value.
/// `m2m` is 'unknown until the cycle is walked; nil when no register may.
[[nodiscard]] AlVal xa_air_ra_parcopy_pick_rtmp(auto rem, auto p0, auto rtmps, auto m2m) {
  if (al_is_null(rtmps)) {
    return nullptr;
  } else if (al_truthy(al_tail(al_head(rtmps)))) {
    return al_head(al_head(rtmps));
  } else if (al_eq(m2m, al_sym("unknown"))) {
    return xa_air_ra_parcopy_pick_rtmp(
      rem,
      p0,
      rtmps,
      xa_air_ra_parcopy_cycle_m2m_p(rem, p0, p0, xa_list_len(rem))
    );
  } else if (!al_truthy(m2m)) {
    return al_head(al_head(rtmps));
  } else {
    return xa_air_ra_parcopy_pick_rtmp(rem, p0, al_tail(rtmps), m2m);
  }
}

/// True when a copy of `copies` reads or writes location `loc`.
[[nodiscard]] AlVal xa_air_ra_parcopy_touches_p(auto copies, auto loc) {
  if (al_is_null(copies)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(copies)), loc) || al_equal(al_tail(al_head(copies)), loc)) {
    return true;
  } else {
    return xa_air_ra_parcopy_touches_p(al_tail(copies), loc);
  }
}

/// Sequentializes a register-class copy partition by emitting ready moves and breaking remaining cycles with bounded
/// steps. The cycle to break is the one through a slot destination when `slot-cycle-tmp` (x64 scratch-slot) is set
/// and one exists, else the first pending copy's; its temp is a register of `rtmps` (xa-air-ra-parcopy-pick-rtmp) when
/// one may, else `slot-cycle-tmp` at that slot or `cycle-tmp` (A64 x16 while x17 moves mem-to-mem, or fp/simd temps).
[[nodiscard]] AlVal xa_air_ra_parcopy_loop(auto rem, auto cycle_tmp, auto mem_tmp, auto slot_cycle_tmp, auto rtmps, auto steps, auto max_steps, auto acc) {
  if (al_is_null(rem)) {
    return al_reverse(acc);
  } else if (steps >= max_steps) {
    return al_list(al_sym("err"), "parcopy iteration cap exceeded");
  } else {
    const auto ready = al_if(al_truthy(xa_air_ra_len_le_p(rem, int64_t{8})), [&]() { return xa_air_ra_parcopy_find_ready_l(rem, rem, nullptr); }, [&]() { return xa_air_ra_parcopy_find_ready(rem, xa_air_ra_parcopy_src_counts(rem, AlMap{}), nullptr); });
    if (!al_is_null(ready)) {
      const auto p = al_head(ready);
      const auto nrem = al_tail(ready);
      return xa_air_ra_parcopy_loop(
        nrem,
        cycle_tmp,
        mem_tmp,
        slot_cycle_tmp,
        rtmps,
        al_fx_add(steps, int64_t{1}),
        max_steps,
        xa_air_ra_parcopy_emit_mov(al_head(p), al_tail(p), mem_tmp, acc)
      );
    } else {
      const auto slot_p = al_if(al_is_null(slot_cycle_tmp), [&]() { return nullptr; }, [&]() { return xa_air_ra_parcopy_find_slot_pair(rem); });
      const auto p0 = al_if(al_is_null(slot_p), [&]() { return al_head(rem); }, [&]() { return slot_p; });
      const auto rt = xa_air_ra_parcopy_pick_rtmp(rem, p0, rtmps, al_sym("unknown"));
      const auto d0 = al_head(p0);
      const auto ctmp = [&]() -> AlVal {
        if (!al_is_null(rt)) {
          return rt;
        } else if (!al_is_null(slot_p)) {
          return slot_cycle_tmp;
        } else {
          return cycle_tmp;
        }
      }();
      const auto nrem = xa_air_ra_parcopy_rewrite_src(rem, d0, ctmp, nullptr);
      const auto acc1 = xa_air_ra_parcopy_emit_mov(ctmp, d0, mem_tmp, acc);
      return xa_air_ra_parcopy_loop(
        nrem,
        cycle_tmp,
        mem_tmp,
        slot_cycle_tmp,
        rtmps,
        al_fx_add(steps, int64_t{1}),
        max_steps,
        acc1
      );
    }
  }
}

/// Runs the parallel-copy scheduler on one non-empty class partition with a `4*(N+1)` step bound.
[[nodiscard]] AlVal xa_air_ra_parcopy_run_part(auto part, auto cycle_tmp, auto mem_tmp, auto slot_cycle_tmp, auto rtmps) {
  if (al_is_null(part)) {
    return nullptr;
  } else {
    return xa_air_ra_parcopy_loop(
      part,
      cycle_tmp,
      mem_tmp,
      slot_cycle_tmp,
      rtmps,
      int64_t{0},
      al_fx_mul(int64_t{4}, al_fx_add(int64_t{1}, xa_list_len(part))),
      nullptr
    );
  }
}

/// Top-level parallel-copy resolver without frame facts (xa-air-ra-resolve-parcopy-fp).
[[nodiscard]] AlVal xa_air_ra_resolve_parcopy(auto copies, auto tmp_reg) {
  return xa_air_ra_resolve_parcopy_fp(copies, tmp_reg, nullptr);
}

/// Validates, partitions GPR vs FP/SIMD copies and emits mem-to-mem-free moves. x86-64 GPR cycles break through `r11`
/// unless a slot-to-slot copy needs it (never through an XMM register: a `val` would lose its GC-root provenance).
/// `fpo`, a frame fact of a function without SIMD values (nil: none), is `(list fp-reg)`: scalar FP slot-to-slot copies
/// then move through `r11` and FP cycles break through `fp-reg` (the free FP scratch `xmm15`) or `r11`, never through a
/// frame slot.
[[nodiscard]] AlVal xa_air_ra_resolve_parcopy_fp(auto copies, auto tmp_reg, auto fpo) {
  const auto verr = al_if(al_truthy(xa_air_ra_len_le_p(copies, int64_t{8})), [&]() { return xa_air_ra_parcopy_validate_l(copies, tmp_reg, nullptr); }, [&]() { return xa_air_ra_parcopy_validate(copies, tmp_reg, AlMap{}); });
  if (!al_is_null(verr)) {
    return verr;
  } else {
    const auto filtered = xa_air_ra_parcopy_filter_self(copies, nullptr);
    const auto is_a64 = al_equal(tmp_reg, "x16");
    const auto scal_p = (al_is_pair(fpo) && (!al_truthy(is_a64)));
    const auto fpr = [&]() -> AlVal {
      if (al_truthy(scal_p) &&
        (!al_is_null(al_head(fpo))) &&
        (!(al_truthy(xa_air_ra_parcopy_touches_p(filtered, al_head(fpo)))))) {
        return al_head(fpo);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(filtered)) {
      return nullptr;
    } else if (al_is_null(al_tail(filtered))) {
      const auto d = al_head(al_head(filtered));
      const auto s = al_tail(al_head(filtered));
      return al_reverse(xa_air_ra_parcopy_emit_mov(
        d,
        s,
        [&]() -> AlVal {
          if (!(al_truthy(xa_air_ra_parcopy_fp_simd_p(d)) || al_truthy(xa_air_ra_parcopy_fp_simd_p(s)))) {
            if (al_truthy(is_a64)) {
              return "x17";
            } else {
              return tmp_reg;
            }
          } else if (al_truthy(xa_air_ra_parcopy_simd_loc_p(d)) || al_truthy(xa_air_ra_parcopy_simd_loc_p(s))) {
            return al_list(al_sym("simd-tmp2"));
          } else if (al_truthy(scal_p)) {
            return tmp_reg;
          } else {
            return al_list(al_sym("fp-tmp2"));
          }
        }(),
        nullptr
      ));
    } else {
      const auto parts = xa_air_ra_parcopy_partition(filtered);
      const auto gpr_part = al_nth(int64_t{0}, parts);
      const auto fp_simd_part = al_nth(int64_t{1}, parts);
      const auto gpr_mem_tmp = al_if(al_truthy(is_a64), [&]() { return "x17"; }, [&]() { return tmp_reg; });
      const auto gpr_slot_tmp = al_if(al_truthy(is_a64), [&]() { return nullptr; }, [&]() { return al_list(al_sym("scratch-slot")); });
      const auto gpr_rt = al_if(al_truthy(is_a64), [&]() { return nullptr; }, [&]() { return al_list(al_cons(tmp_reg, nullptr)); });
      const auto r_gpr = xa_air_ra_parcopy_run_part(gpr_part, tmp_reg, gpr_mem_tmp, gpr_slot_tmp, gpr_rt);
      if (al_is_pair(r_gpr) && al_eq(al_head(r_gpr), al_sym("err"))) {
        return r_gpr;
      } else {
        const auto has_ymm = xa_air_ra_parcopy_has_ymm_p(fp_simd_part);
        const auto has_simd = xa_air_ra_parcopy_has_simd_p(fp_simd_part);
        const auto scal = al_and(scal_p, [&]() -> AlVal { return (!al_truthy(has_simd)); });
        const auto fp_cycle_tmp = [&]() -> AlVal {
          if (al_truthy(has_ymm)) {
            return al_list(al_sym("ymm-tmp"));
          } else if (al_truthy(has_simd)) {
            return al_list(al_sym("simd-tmp"));
          } else {
            return al_list(al_sym("fp-tmp"));
          }
        }();
        const auto fp_mem_tmp = [&]() -> AlVal {
          if (al_truthy(has_simd)) {
            return al_list(al_sym("simd-tmp2"));
          } else if (al_truthy(scal)) {
            return tmp_reg;
          } else {
            return al_list(al_sym("fp-tmp2"));
          }
        }();
        const auto fp_rt = [&]() -> AlVal {
          if (!al_truthy(scal)) {
            return nullptr;
          } else if (al_is_null(fpr)) {
            return al_list(al_cons(tmp_reg, nullptr));
          } else {
            return al_list(al_cons(fpr, true));
          }
        }();
        const auto r_fp_simd = xa_air_ra_parcopy_run_part(fp_simd_part, fp_cycle_tmp, fp_mem_tmp, nullptr, fp_rt);
        if (al_is_pair(r_fp_simd) && al_eq(al_head(r_fp_simd), al_sym("err"))) {
          return r_fp_simd;
        } else {
          return xa_append_fast(r_gpr, r_fp_simd);
        }
      }
    }
  }
}

/// Result record:
/// (vec 'ra-result mode target-name loc-map loc-vec counted-p n-gc-slots
///      saved-roots saved-rawsave saved-fpsave raw-bytes total-frame-bytes
///      scrub-plan parcopies moves order ivinfo save-plan)
/// Accessor for the allocator mode (`'full` or `'fast`) recorded in an `ra-result`.
[[nodiscard]] AlVal xa_air_ra_res_mode(auto r) {
  return al_at_c<1>(r);
}

/// Accessor for the vreg-ID-to-location map (physical register or stack slot) in an `ra-result`.
[[nodiscard]] AlVal xa_air_ra_res_loc_map(auto r) {
  return al_at_c<3>(r);
}

/// Accessor for the dense vreg-index-ordered location vector in an `ra-result`.
[[nodiscard]] AlVal xa_air_ra_res_loc_vec(auto r) {
  return al_at_c<4>(r);
}

/// Accessor for whether the function requires a GC-counted root frame.
[[nodiscard]] AlVal xa_air_ra_res_counted_p(auto r) {
  return al_at_c<5>(r);
}

/// Accessor for the total number of GC root slots (saved roots plus GC spills and alignment padding).
[[nodiscard]] AlVal xa_air_ra_res_n_gc_slots(auto r) {
  return al_at_c<6>(r);
}

/// Accessor for callee-saved root registers (paired with GC slot indices when counted, bare names otherwise).
[[nodiscard]] AlVal xa_air_ra_res_saved_roots(auto r) {
  return al_at_c<7>(r);
}

/// Accessor for callee-saved raw GPRs that must be preserved in the raw frame area.
[[nodiscard]] AlVal xa_air_ra_res_saved_rawsave(auto r) {
  return al_at_c<8>(r);
}

/// Accessor for callee-saved FP registers that must be preserved in the raw frame area.
[[nodiscard]] AlVal xa_air_ra_res_saved_fpsave(auto r) {
  return al_at_c<9>(r);
}

/// Accessor for the aligned byte size of the non-GC raw spill and callee-save frame area.
[[nodiscard]] AlVal xa_air_ra_res_raw_bytes(auto r) {
  return al_at_c<10>(r);
}

/// Accessor for the aligned total stack frame size (GC header + GC slots + raw area).
[[nodiscard]] AlVal xa_air_ra_res_total_frame_bytes(auto r) {
  return al_at_c<11>(r);
}

/// Accessor for the per-`h.arena.exit` list of dead root locations to zero before releasing an arena.
[[nodiscard]] AlVal xa_air_ra_res_scrub_plan(auto r) {
  return al_at_c<12>(r);
}

/// Accessor for the resolved per-edge sequentialized move lists for all CFG block arguments.
[[nodiscard]] AlVal xa_air_ra_res_parcopies(auto r) {
  return al_at_c<13>(r);
}

/// Accessor for pre/post-instruction constraint fixup, reload, spill, and tied-copy move records.
[[nodiscard]] AlVal xa_air_ra_res_moves(auto r) {
  return al_at_c<14>(r);
}

/// Accessor for the RPO block order used to linearize and allocate the function.
[[nodiscard]] AlVal xa_air_ra_res_order(auto r) {
  return al_at_c<15>(r);
}

/// Accessor for the `ra-ivinfo` interval and instruction metadata bundle.
[[nodiscard]] AlVal xa_air_ra_res_ivinfo(auto r) {
  return al_at_c<16>(r);
}

/// Accessor for the cold-safepoint save plan `((pos (reg save-loc rk) ...) ...)` (ascending positions; nil if none).
[[nodiscard]] AlVal xa_air_ra_res_save_plan(auto r) {
  if (al_len(r) > int64_t{17}) {
    return al_at_c<17>(r);
  } else {
    return nullptr;
  }
}

/// Returns true if a location is a GC-traced stack slot `(gc-slot idx)`.
[[nodiscard]] AlVal xa_air_ra_gc_slot_p(auto loc) {
  return (al_is_pair(loc) && al_eq(al_head(loc), al_sym("gc-slot")));
}

/// Returns true if a location is an untraced raw stack slot `(raw-slot idx)`.
[[nodiscard]] AlVal xa_air_ra_raw_slot_p(auto loc) {
  return (al_is_pair(loc) && al_eq(al_head(loc), al_sym("raw-slot")));
}

/// Returns true if a location is either a GC stack slot or a raw stack slot.
[[nodiscard]] AlVal xa_air_ra_any_slot_p(auto loc) {
  return al_or(xa_air_ra_gc_slot_p(loc), [&]() -> AlVal { return xa_air_ra_raw_slot_p(loc); });
}

/// Flag-liveness checks:
/// pre-inst moves (reload, fixup-in, tied-copy) at ipos: fstart < ipos <= fend
/// post-inst moves (spill, fixup-out) at dpos: fstart < dpos < fend
[[nodiscard]] AlVal xa_air_ra_in_flag_pre_p(auto pos, auto flag_ranges) {
  if (al_is_null(flag_ranges)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto fr = al_head(flag_ranges);
    return ((al_head(fr) < pos) && (pos <= al_tail(fr)));
  }())) {
    return true;
  } else {
    return xa_air_ra_in_flag_pre_p(pos, al_tail(flag_ranges));
  }
}

/// Checks via linear scan whether a post-instruction move at `pos` lies strictly inside any live condition-flag range.
[[nodiscard]] AlVal xa_air_ra_in_flag_post_p(auto pos, auto flag_ranges) {
  if (al_is_null(flag_ranges)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto fr = al_head(flag_ranges);
    return ((al_head(fr) < pos) && (pos < al_tail(fr)));
  }())) {
    return true;
  } else {
    return xa_air_ra_in_flag_post_p(pos, al_tail(flag_ranges));
  }
}

/// Advances a sorted flag-range cursor past ranges that ended strictly before `pos` for amortized-O(1) queries.
[[nodiscard]] AlVal xa_air_ra_advance_fr(auto pos, auto frs) {
  if (al_is_pair(frs) && (al_tail(al_head(frs)) < pos)) {
    return xa_air_ra_advance_fr(pos, al_tail(frs));
  } else {
    return frs;
  }
}

/// Fast sorted-cursor flag-liveness test (`fstart < pos <= fend`) for pre-instruction moves.
[[nodiscard]] AlVal xa_air_ra_in_flag_pre_sorted_p(auto pos, auto frs) {
  if (al_is_null(frs)) {
    return nullptr;
  } else {
    const auto fr = al_head(frs);
    if (al_head(fr) >= pos) {
      return nullptr;
    } else if (pos <= al_tail(fr)) {
      return true;
    } else {
      return xa_air_ra_in_flag_pre_sorted_p(pos, al_tail(frs));
    }
  }
}

/// Fast sorted-cursor flag-liveness test (`fstart < pos < fend`) for post-instruction moves.
[[nodiscard]] AlVal xa_air_ra_in_flag_post_sorted_p(auto pos, auto frs) {
  if (al_is_null(frs)) {
    return nullptr;
  } else {
    const auto fr = al_head(frs);
    if (al_head(fr) >= pos) {
      return nullptr;
    } else if (pos < al_tail(fr)) {
      return true;
    } else {
      return xa_air_ra_in_flag_post_sorted_p(pos, al_tail(frs));
    }
  }
}

/// Build compact clobber structure: (vec target call-sp-vec explicit-clob-map)
/// Calls and default safepoints (safepoints without explicit clobbers) share one sorted vector
/// for all scratch+fp regs instead of duplicating & sorting 24+ times per function.
[[nodiscard]] AlVal xa_air_ra_clob_add_regs(auto regs, auto pos, auto cmap) {
  if (al_is_null(regs)) {
    return cmap;
  } else {
    const auto r = al_head(regs);
    const auto cur = al_get(cmap, r);
    return xa_air_ra_clob_add_regs(al_tail(regs), pos, al_put(cmap, r, al_cons(pos, cur)));
  }
}

/// Records instruction-specific clobber lists and tracks which positions supplied explicit clobbers.
[[nodiscard]] AlVal xa_air_ra_clob_add_explicit(auto clob_list, auto tgt_all, auto all_ptr, auto all_pos, auto cmap, auto pos_m) {
  if (al_is_null(clob_list)) {
    return al_list(cmap, pos_m, al_reverse(all_pos));
  } else {
    const auto it = al_head(clob_list);
    const auto pos = al_head(it);
    const auto regs = al_tail(it);
    if ((!al_is_null(all_ptr)) && al_eq(regs, all_ptr)) {
      return xa_air_ra_clob_add_explicit(
        al_tail(clob_list),
        tgt_all,
        all_ptr,
        al_cons(pos, all_pos),
        cmap,
        al_put(pos_m, pos, true)
      );
    } else if (al_equal(regs, tgt_all)) {
      return xa_air_ra_clob_add_explicit(
        al_tail(clob_list),
        tgt_all,
        regs,
        al_cons(pos, all_pos),
        cmap,
        al_put(pos_m, pos, true)
      );
    } else {
      return xa_air_ra_clob_add_explicit(
        al_tail(clob_list),
        tgt_all,
        all_ptr,
        all_pos,
        xa_air_ra_clob_add_regs(regs, pos, cmap),
        al_put(pos_m, pos, true)
      );
    }
  }
}

/// Applies default caller-saved clobbers at safepoints that did not declare an explicit clobber list.
[[nodiscard]] AlVal xa_air_ra_clob_filter_sps(auto sps, auto explicit_pos_m, auto acc) {
  if (al_is_null(sps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(sps);
    if (al_has(explicit_pos_m, p)) {
      return xa_air_ra_clob_filter_sps(al_tail(sps), explicit_pos_m, acc);
    } else {
      return xa_air_ra_clob_filter_sps(al_tail(sps), explicit_pos_m, al_cons(p, acc));
    }
  }
}

/// Checks whether an integer list is already strictly ascending after `prev`.
[[nodiscard]] AlVal xa_air_ra_strict_asc_loop(auto xs, auto prev) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_head(xs) <= prev) {
    return nullptr;
  } else {
    return xa_air_ra_strict_asc_loop(al_tail(xs), al_head(xs));
  }
}

/// Normalizes an integer list into a strictly ascending sorted set, returning it unchanged when already canonical.
[[nodiscard]] AlVal xa_air_ra_ensure_iset(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return xs;
  } else if (al_truthy(xa_air_ra_strict_asc_loop(al_tail(xs), al_head(xs)))) {
    return xs;
  } else {
    return xa_air_ra_iset_from_list(xs);
  }
}

/// Sorts, deduplicates, and converts each register's clobber positions into a binary-searchable vector.
[[nodiscard]] AlVal xa_air_ra_clob_finalize_regs(auto regs, auto cmap, auto out) {
  if (al_is_null(regs)) {
    return out;
  } else {
    const auto r = al_head(regs);
    const auto h = al_get(cmap, r);
    if (al_is_null(h)) {
      return xa_air_ra_clob_finalize_regs(al_tail(regs), cmap, out);
    } else {
      const auto sorted = xa_air_ra_iset_from_list(h);
      return xa_air_ra_clob_finalize_regs(
        al_tail(regs),
        cmap,
        al_put(out, r, xa_air_list_to_vec(sorted))
      );
    }
  }
}

/// Builds the per-physical-register sorted clobber position table from calls, safepoints, and explicit clobbers.
[[nodiscard]] AlVal xa_air_ra_build_clob_map(auto target, auto safepoints, auto calls, auto clob_list) {
  const auto has_exp = (!al_is_null(clob_list));
  const auto tgt_all = xa_air_ra_tgt_all_caller(target);
  const auto er = al_if(al_truthy(has_exp), [&]() { return xa_air_ra_clob_add_explicit(clob_list, tgt_all, nullptr, nullptr, AlMap{}, AlMap{}); }, [&]() { return al_list(AlMap{}, AlMap{}, nullptr); });
  const auto exp_raw = al_nth(int64_t{0}, er);
  const auto exp_pos_m = al_nth(int64_t{1}, er);
  const auto all_pos = al_nth(int64_t{2}, er);
  const auto def_sps = al_if(al_truthy(has_exp), [&]() { return xa_air_ra_clob_filter_sps(safepoints, exp_pos_m, nullptr); }, [&]() { return safepoints; });
  const auto csp0 = xa_air_ra_iset_union(xa_air_ra_ensure_iset(calls), xa_air_ra_ensure_iset(def_sps));
  const auto csp_list = al_if(al_is_null(all_pos), [&]() { return csp0; }, [&]() { return xa_air_ra_iset_union(csp0, xa_air_ra_ensure_iset(all_pos)); });
  const auto csp_vec = al_if(al_is_null(csp_list), [&]() { return nullptr; }, [&]() { return xa_air_list_to_vec(csp_list); });
  const auto exp_out = al_if((al_len(exp_raw) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_ra_clob_finalize_regs(al_map_keys(exp_raw), exp_raw, AlMap{}); });
  return std::vector<AlVal>{target, csp_vec, exp_out};
}

/// Groups soft fixed-operand uses `(reg pos . vid)` (latest first) into `reg -> ((pos . vid) ...)` lists in ascending
/// position order.
[[nodiscard]] AlVal xa_air_ra_soft_group(auto evs, auto m) {
  if (al_is_null(evs)) {
    return m;
  } else {
    const auto ev = al_head(evs);
    const auto r = al_head(ev);
    return xa_air_ra_soft_group(al_tail(evs), al_put(m, r, al_cons(al_tail(ev), al_get(m, r))));
  }
}

/// Extends a clobber structure with the soft fixed-operand map built from the interval walk's soft uses `soft-l`
/// (element 3; unchanged when there is none).
[[nodiscard]] AlVal xa_air_ra_clob_map_with_soft(auto clob_map, auto soft_l) {
  if (al_is_null(soft_l)) {
    return clob_map;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(clob_map),
      al_at_c<1>(clob_map),
      al_at_c<2>(clob_map),
      xa_air_ra_soft_group(soft_l, AlMap{}),
    };
  }
}

/// Tests via binary search whether physical register `preg` is clobbered strictly inside live interval `(s, e)`.
[[nodiscard]] AlVal xa_air_ra_reg_clobbered_p(auto preg, auto s, auto e, auto clob_map) {
  if (s < int64_t{0}) {
    return nullptr;
  } else {
    const auto tgt = al_at_c<0>(clob_map);
    const auto csp_v = al_at_c<1>(clob_map);
    const auto exp_m = al_at_c<2>(clob_map);
    if ((!al_is_null(csp_v)) &&
      (al_truthy(xa_air_ra_tgt_is_scratch_p(tgt, preg)) ||
        al_truthy(xa_air_ra_tgt_is_fp_p(tgt, preg))) &&
      al_truthy(xa_air_ra_vec_any_between_p(csp_v, s, e))) {
      return true;
    } else if (al_len(exp_m) == int64_t{0}) {
      return nullptr;
    } else {
      const auto v = al_get(exp_m, preg);
      if (al_is_null(v)) {
        return nullptr;
      } else {
        return xa_air_ra_vec_any_between_p(v, s, e);
      }
    }
  }
}

/// Walks crossed positions `ps`: a call or default safepoint (in `csp-v`) clobbers every scratch/FP register (`all-p`),
/// an explicit clobber list only the registers indexed in `ev`.
[[nodiscard]] AlVal xa_air_ra_reg_clobbered_at_loop(auto ps, auto all_p, auto csp_v, auto ev) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(all_p) && al_truthy(xa_air_ra_vec_has_p(csp_v, al_head(ps)))) {
    return true;
  } else if ((!al_is_null(ev)) && al_truthy(xa_air_ra_vec_has_p(ev, al_head(ps)))) {
    return true;
  } else {
    return xa_air_ra_reg_clobbered_at_loop(al_tail(ps), all_p, csp_v, ev);
  }
}

/// True when physical register `preg` is clobbered at any of the positions in `ps`.
[[nodiscard]] AlVal xa_air_ra_reg_clobbered_at_p(auto preg, auto ps, auto clob_map) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto tgt = al_at_c<0>(clob_map);
    const auto csp_v = al_at_c<1>(clob_map);
    const auto exp_m = al_at_c<2>(clob_map);
    const auto all_p = al_and(
      (!al_is_null(csp_v)),
      [&]() -> AlVal {
        return al_or(
          xa_air_ra_tgt_is_scratch_p(tgt, preg),
          [&]() -> AlVal {
            return xa_air_ra_tgt_is_fp_p(tgt, preg);
          }
        );
      }
    );
    return xa_air_ra_reg_clobbered_at_loop(
      ps,
      all_p,
      csp_v,
      al_if((al_len(exp_m) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(exp_m, preg); })
    );
  }
}

/// True when `preg` is clobbered by an instruction interval `iv` is live across: its hole-aware crossed positions when
/// known, else any clobber strictly inside its linear span.
[[nodiscard]] AlVal xa_air_ra_iv_clobbered_p(auto preg, auto iv, auto clob_map) {
  const auto xp = xa_air_ra_iv_xp(iv);
  if (al_eq(xp, al_sym("span"))) {
    return xa_air_ra_reg_clobbered_p(preg, al_at_c<2>(iv), al_at_c<3>(iv), clob_map);
  } else {
    return xa_air_ra_reg_clobbered_at_p(preg, xp, clob_map);
  }
}

/// True when two ascending closed range lists `((lo . hi) ...)` share a position.
[[nodiscard]] AlVal xa_air_ra_ranges_meet_p(auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_tail(al_head(a)) < al_head(al_head(b))) {
    return xa_air_ra_ranges_meet_p(al_tail(a), b);
  } else if (al_tail(al_head(b)) < al_head(al_head(a))) {
    return xa_air_ra_ranges_meet_p(a, al_tail(b));
  } else {
    return true;
  }
}

/// True when ascending range list `a` intersects single closed range `[lo, hi]`.
[[nodiscard]] AlVal xa_air_ra_ranges_meet1_p(auto a, auto lo, auto hi) {
  if (al_is_null(a)) {
    return nullptr;
  } else if (al_tail(al_head(a)) < lo) {
    return xa_air_ra_ranges_meet1_p(al_tail(a), lo, hi);
  } else if (al_head(al_head(a)) <= hi) {
    return true;
  } else {
    return nullptr;
  }
}

/// Fast-path occupancy fit check for a single closed range `[lo, hi]`.
[[nodiscard]] AlVal xa_air_ra_lx_fits1_p(auto occ, auto lo, auto hi) {
  if (al_is_null(occ)) {
    return true;
  } else {
    const auto e0 = al_head(occ);
    const auto oend = al_head(e0);
    if (oend < lo) {
      return xa_air_ra_lx_fits1_p(al_tail(occ), lo, hi);
    } else {
      const auto ors = al_head(al_tail(e0));
      if (al_is_null(al_tail(ors))) {
        if (al_head(al_head(ors)) <= hi) {
          return nullptr;
        } else {
          return xa_air_ra_lx_fits1_p(al_tail(occ), lo, hi);
        }
      } else if (al_truthy(xa_air_ra_ranges_meet1_p(ors, lo, hi))) {
        return nullptr;
      } else {
        return xa_air_ra_lx_fits1_p(al_tail(occ), lo, hi);
      }
    }
  }
}

/// True when no unexpired occupant in `occ` has a live range meeting the ranges `rs` of an interval starting at `s`.
[[nodiscard]] AlVal xa_air_ra_lx_fits_p(auto occ, auto rs, auto s) {
  if (al_is_null(occ)) {
    return true;
  } else if (al_is_pair(rs) && al_is_null(al_tail(rs))) {
    return xa_air_ra_lx_fits1_p(occ, al_head(al_head(rs)), al_tail(al_head(rs)));
  } else if ((al_head(al_head(occ)) >= s) &&
    al_truthy(xa_air_ra_ranges_meet_p(al_head(al_tail(al_head(occ))), rs))) {
    return nullptr;
  } else {
    return xa_air_ra_lx_fits_p(al_tail(occ), rs, s);
  }
}

/// True when every unexpired occupant of `occ` whose ranges meet `rs` belongs to copy class `cls` (it holds the same bits).
[[nodiscard]] AlVal xa_air_ra_lx_fits_class_p(auto occ, auto rs, auto s, auto cls) {
  if (al_is_null(occ)) {
    return true;
  } else if ((al_head(al_head(occ)) >= s) &&
    (!(xa_air_ra_iv_class(al_tail(al_tail(al_head(occ)))) == cls)) &&
    al_truthy(xa_air_ra_ranges_meet_p(al_head(al_tail(al_head(occ))), rs))) {
    return nullptr;
  } else {
    return xa_air_ra_lx_fits_class_p(al_tail(occ), rs, s, cls);
  }
}

/// True when pure copy `iv` may take its source's register (occupancy `occ`): it crosses no call, safepoint, or cold
/// safepoint (explicit arithmetic clobbers are excluded by `cm` at the caller) and conflicts only with its copy class.
[[nodiscard]] AlVal xa_air_ra_lx_copy_fits_p(auto occ, auto iv, auto rs, auto s) {
  const auto r = xa_air_ra_iv_croot(iv);
  return al_and(
    (!al_is_null(r)),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_at_c<4>(iv)),
        [&]() -> AlVal {
          return al_and(
            (!(al_eq(xa_air_ra_iv_xp(iv), al_sym("csp")))),
            [&]() -> AlVal {
              return xa_air_ra_lx_fits_class_p(occ, rs, s, r);
            }
          );
        }
      );
    }
  );
}

/// Unexpired occupants (span end at or after `s`) of an occupancy list (reversed).
[[nodiscard]] AlVal xa_air_ra_occ_live(auto occ, auto s, auto acc) {
  if (al_is_null(occ)) {
    return acc;
  } else if (al_head(al_head(occ)) < s) {
    return xa_air_ra_occ_live(al_tail(occ), s, acc);
  } else if (al_is_null(acc) && al_is_null(al_tail(occ))) {
    return occ;
  } else {
    return xa_air_ra_occ_live(al_tail(occ), s, al_cons(al_head(occ), acc));
  }
}

/// Returns nil for no conflict, the only conflicting occupancy record, or 'many. Eviction can never
/// take a second conflicting occupant, so stop there instead of materializing and traversing a list.
// local
[[nodiscard]] AlVal xa_air_ra_lx_conflict(auto occ, auto rs, auto s, auto first) {
  if (al_is_null(occ)) {
    return first;
  } else if ((al_head(al_head(occ)) >= s) &&
    al_truthy(xa_air_ra_ranges_meet_p(al_head(al_tail(al_head(occ))), rs))) {
    if (al_is_null(first)) {
      return xa_air_ra_lx_conflict(al_tail(occ), rs, s, al_head(occ));
    } else {
      return al_sym("many");
    }
  } else {
    return xa_air_ra_lx_conflict(al_tail(occ), rs, s, first);
  }
}

/// Occupancy list without the entry `ent` (identity), reversed.
[[nodiscard]] AlVal xa_air_ra_occ_drop(auto occ, auto ent, auto acc) {
  if (al_is_null(occ)) {
    return acc;
  } else if (al_eq(al_head(occ), ent)) {
    return xa_air_ra_occ_drop(al_tail(occ), ent, acc);
  } else {
    return xa_air_ra_occ_drop(al_tail(occ), ent, al_cons(al_head(occ), acc));
  }
}

/// True when an ascending `(pos . vid)` list holds a position strictly inside a range of `rs` that belongs to another vreg.
[[nodiscard]] AlVal xa_air_ra_soft_hit_p(auto ps, auto vid, auto rs) {
  if (al_is_null(ps) || al_is_null(rs)) {
    return nullptr;
  } else if (al_tail(al_head(rs)) <= al_head(al_head(ps))) {
    return xa_air_ra_soft_hit_p(ps, vid, al_tail(rs));
  } else if (al_head(al_head(rs)) >= al_head(al_head(ps))) {
    return xa_air_ra_soft_hit_p(al_tail(ps), vid, rs);
  } else if (al_tail(al_head(ps)) == vid) {
    return xa_air_ra_soft_hit_p(al_tail(ps), vid, rs);
  } else {
    return true;
  }
}

/// First register of index list `cands` that interval `vid` (ranges `rs`, start `s`, clobber mask `cm`) fits in and is
/// unclobbered at, skipping soft fixed-operand clobbers (a variable shift count in rcx: the backend saves and restores
/// that register around the instruction) when `softv` (index -> ascending `(pos . vid)` list) is given; -1 if none.
[[nodiscard]] AlVal xa_air_ra_lx_free_pass(auto cands, auto active, auto rs, auto s, auto cm, auto softv, auto vid) {
  if (al_is_null(cands)) {
    return int64_t{-1};
  } else {
    const auto i = al_head(cands);
    if (((cm & al_shl(int64_t{1}, i)) == int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto occ = al_vec_ref(active, i);
        return al_or(al_is_null(occ), [&]() -> AlVal { return xa_air_ra_lx_fits_p(occ, rs, s); });
      }()) &&
      (al_is_null(softv) ||
        al_truthy([&]() -> AlVal {
          const auto ps = al_vec_ref(softv, i);
          return (al_is_null(ps) || (!(al_truthy(xa_air_ra_soft_hit_p(ps, vid, rs)))));
        }()))) {
      return i;
    } else {
      return xa_air_ra_lx_free_pass(al_tail(cands), active, rs, s, cm, softv, vid);
    }
  }
}

/// Free candidate register index for an interval, preferring one without soft fixed-operand clobbers; -1 if none.
[[nodiscard]] AlVal xa_air_ra_lx_pick_free(auto cands, auto active, auto rs, auto s, auto cm, auto softv, auto vid) {
  if (al_is_null(softv)) {
    return xa_air_ra_lx_free_pass(cands, active, rs, s, cm, nullptr, vid);
  } else {
    const auto i = xa_air_ra_lx_free_pass(cands, active, rs, s, cm, softv, vid);
    if (i < int64_t{0}) {
      return xa_air_ra_lx_free_pass(cands, active, rs, s, cm, nullptr, vid);
    } else {
      return i;
    }
  }
}

/// Lazy-deletion expiration for a hole-aware spill bank `#(act free nx end-m occ-m arid-m)`: moves slots whose
/// current `end-m` ended strictly before `s` to `free` (marking `end-m = -2` and clearing `occ-m`/`arid-m`).
// local
[[nodiscard]] AlVal xa_air_ra_sb_expire(auto act, auto free, int64_t nx, auto end_m, auto occ_m, auto arid_m, int64_t s) {
  if (al_is_null(act) || (xa_air_ra_heap_min_key(act) >= s)) {
    return std::vector<AlVal>{act, free, nx, end_m, occ_m, arid_m};
  } else {
    const auto k = xa_air_ra_heap_min_key(act);
    const auto slot = xa_air_ra_heap_min_val(act);
    const auto act1 = xa_air_ra_heap_pop(act);
    const auto cur = al_get(end_m, slot);
    if (al_is_int(cur) && (cur == k)) {
      return xa_air_ra_sb_expire(
        act1,
        xa_air_ra_heap_push(free, slot, slot),
        nx,
        al_put(end_m, slot, int64_t{-2}),
        al_del(occ_m, slot),
        al_del(arid_m, slot),
        s
      );
    } else {
      return xa_air_ra_sb_expire(act1, free, nx, end_m, occ_m, arid_m, s);
    }
  }
}

/// Pops the lowest-index still-free (`end-m == -2`) slot from `free`, skipping entries already taken by coalescing.
// local
[[nodiscard]] AlVal xa_air_ra_sb_pop_free(auto free, auto end_m) {
  if (al_is_null(free)) {
    return al_cons(int64_t{-1}, nullptr);
  } else {
    const auto slot = xa_air_ra_heap_min_val(free);
    const auto f1 = xa_air_ra_heap_pop(free);
    if (al_equal(al_get(end_m, slot), int64_t{-2})) {
      return al_cons(slot, f1);
    } else {
      return xa_air_ra_sb_pop_free(f1, end_m);
    }
  }
}

/// Commits spilled interval `iv` (ranges `rs`, `[s, e]`, arena-born `arid-p`) into `slot` of bank `bk`; returns `(slot . bk1)`.
// local
[[nodiscard]] AlVal xa_air_ra_sb_commit(auto bk, int64_t slot, auto iv, auto rs, int64_t s, int64_t e, auto arid_p) {
  const auto act = al_at_c<0>(bk);
  const auto free = al_at_c<1>(bk);
  const auto nx = al_at_c<2>(bk);
  const auto end_m = al_at_c<3>(bk);
  const auto occ_m = al_at_c<4>(bk);
  const auto arid_m = al_at_c<5>(bk);
  const auto oe0 = al_get(end_m, slot);
  const auto oe = al_if(al_is_int(oe0), [&]() { return oe0; }, [&]() { return int64_t{-2}; });
  const auto ne = al_if(((oe == int64_t{-2}) || (e > oe)), [&]() { return e; }, [&]() { return oe; });
  const auto act1 = al_if(((oe == int64_t{-2}) || (ne > oe)), [&]() { return xa_air_ra_heap_push(act, ne, slot); }, [&]() { return act; });
  const auto occ0 = al_if(((oe == int64_t{-2}) || (s < int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_ra_occ_live(al_get(occ_m, slot), s, nullptr); });
  const auto occ1 = al_if((s < int64_t{0}), [&]() { return occ_m; }, [&]() { return al_put(occ_m, slot, al_cons(al_cons(e, al_cons(rs, iv)), occ0)); });
  return al_cons(slot, std::vector<AlVal>{
    act1,
    free,
    al_if((slot >= nx), [&]() { return al_fx_add(slot, int64_t{1}); }, [&]() { return nx; }),
    al_put(end_m, slot, ne),
    occ1,
    al_if(al_truthy(arid_p), [&]() { return al_put(arid_m, slot, true); }, [&]() { return arid_m; }),
  });
}

/// Finds an already-assigned same-bank spill slot among edge-copy partners `ps` whose ranges do not meet `rs`, or -1.
// local
[[nodiscard]] int64_t xa_air_ra_sb_partner(auto ps, auto locs, auto gc_p, auto rs, int64_t s, auto end_m, auto occ_m, auto arid_m) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else {
    const auto pl = al_get(locs, al_head(ps));
    const auto same = al_if(al_truthy(gc_p), [&]() { return xa_air_ra_gc_slot_p(pl); }, [&]() { return xa_air_ra_raw_slot_p(pl); });
    const auto slot = al_if(al_truthy(same), [&]() { return al_nth(int64_t{1}, pl); }, [&]() { return int64_t{-1}; });
    const auto oe = al_if((slot >= int64_t{0}), [&]() { return al_get(end_m, slot); }, [&]() { return nullptr; });
    const auto ok = al_and(
      (slot >= int64_t{0}),
      [&]() -> AlVal {
        return al_or(
          al_equal(oe, int64_t{-2}),
          [&]() -> AlVal {
            return al_and(
              gc_p,
              [&]() -> AlVal {
                return al_and(
                  (!(al_has(arid_m, slot))),
                  [&]() -> AlVal {
                    return xa_air_ra_lx_fits_p(al_get(occ_m, slot), rs, s);
                  }
                );
              }
            );
          }
        );
      }
    );
    if (al_truthy(ok)) {
      return slot;
    } else {
      return xa_air_ra_sb_partner(al_tail(ps), locs, gc_p, rs, s, end_m, occ_m, arid_m);
    }
  }
}

/// Scans active GC slots `[i, lim)` for a dead-interval lifetime-hole fit (disjoint ranges), or -1.
// local
[[nodiscard]] int64_t xa_air_ra_sb_hole(int64_t i, int64_t lim, auto gc_p, auto rs, int64_t s, auto occ_m, auto arid_m) {
  if ((!al_truthy(gc_p)) || (i >= lim)) {
    return int64_t{-1};
  } else if ((!(al_has(arid_m, i))) && al_truthy(xa_air_ra_lx_fits_p(al_get(occ_m, i), rs, s))) {
    return i;
  } else {
    return xa_air_ra_sb_hole(al_fx_add(i, int64_t{1}), lim, gc_p, rs, s, occ_m, arid_m);
  }
}

/// Allocates a same-bank spill slot: optional partner coalescing, expired-slot reuse, optional bounded hole reuse, or fresh.
// local
[[nodiscard]] AlVal xa_air_ra_sb_alloc(auto bk, auto iv, auto rs, int64_t s, int64_t e, auto gc_p, auto locs, auto hole_ok) {
  const auto arid_p = al_and(
    gc_p,
    [&]() -> AlVal {
      return ((al_len(iv) > int64_t{8}) && (!al_is_null(al_at_c<8>(iv))));
    }
  );
  const auto bk1 = xa_air_ra_sb_expire(
    al_at_c<0>(bk),
    al_at_c<1>(bk),
    al_at_c<2>(bk),
    al_at_c<3>(bk),
    al_at_c<4>(bk),
    al_at_c<5>(bk),
    s
  );
  const auto nx = al_at_c<2>(bk1);
  const auto end_m = al_at_c<3>(bk1);
  const auto occ_m = al_at_c<4>(bk1);
  const auto arid_m = al_at_c<5>(bk1);
  const auto p0 = al_if(((!al_truthy(hole_ok)) || (s < int64_t{0}) || al_truthy(arid_p)), [&]() { return int64_t{-1}; }, [&]() { return xa_air_ra_sb_partner(xa_air_ra_iv_ein(iv), locs, gc_p, rs, s, end_m, occ_m, arid_m); });
  const auto ps = al_if(((!al_truthy(hole_ok)) || (p0 >= int64_t{0}) || (s < int64_t{0}) || al_truthy(arid_p)), [&]() { return p0; }, [&]() { return xa_air_ra_sb_partner(xa_air_ra_iv_eout(iv), locs, gc_p, rs, s, end_m, occ_m, arid_m); });
  if (ps >= int64_t{0}) {
    return xa_air_ra_sb_commit(bk1, ps, iv, rs, s, e, arid_p);
  } else {
    const auto pf = xa_air_ra_sb_pop_free(al_at_c<1>(bk1), end_m);
    const auto fs = al_head(pf);
    const auto bk2 = std::vector<AlVal>{al_at_c<0>(bk1), al_tail(pf), nx, end_m, occ_m, arid_m};
    if (fs >= int64_t{0}) {
      return xa_air_ra_sb_commit(bk2, fs, iv, rs, s, e, arid_p);
    } else {
      const auto hs = [&]() -> AlVal {
        if ((!al_truthy(hole_ok)) || (s < int64_t{0}) || al_truthy(arid_p) || (nx <= int64_t{0})) {
          return int64_t{-1};
        } else {
          return xa_air_ra_sb_hole(
            int64_t{0},
            xa_air_ra_min2(nx, int64_t{32}),
            gc_p,
            rs,
            s,
            occ_m,
            arid_m
          );
        }
      }();
      return xa_air_ra_sb_commit(
        bk2,
        al_if((hs >= int64_t{0}), [&]() { return hs; }, [&]() { return nx; }),
        iv,
        rs,
        s,
        e,
        arid_p
      );
    }
  }
}

/// Copy-class spill-bank key `(cls . bank)` for non-SIMD spilled intervals that may safely share one stack slot
/// (unconditionally skips intervals crossing any safepoint or `'csp` to satisfy `xa-air-ra-chk-coloc` in both GC
/// and `nogc` functions, and separates `'gc`/`'raw` banks when `allow-gc-p` is set).
// local
[[nodiscard]] AlVal xa_air_ra_spill_cc_key(auto iv, auto allow_gc_p) {
  const auto rk = xa_air_ra_rep_kind(al_at_c<1>(iv));
  if (al_eq(rk, al_sym("simd")) || (al_len(iv) < int64_t{6})) {
    return nullptr;
  } else if (al_truthy(al_at_c<4>(iv)) || al_eq(xa_air_ra_iv_xp(iv), al_sym("csp"))) {
    return nullptr;
  } else {
    return al_cons(xa_air_ra_iv_class(iv), ((al_truthy(allow_gc_p) && al_eq(rk, al_sym("val"))) ? al_sym("gc") : al_sym("raw")));
  }
}

/// Precompute `(max-end . multi-p)` per `(cls . bank)` so multi-member copy classes reserve their full `[s, e_cls]`
/// span while single-member intervals keep their exact hole-aware live ranges for dead-interval slot reuse.
// local
[[nodiscard]] AlVal xa_air_ra_spill_cc_ends(auto ivs, auto allow_gc_p, auto acc) {
  if (al_is_null(ivs)) {
    return acc;
  } else {
    const auto iv = al_head(ivs);
    const auto k = xa_air_ra_spill_cc_key(iv, allow_gc_p);
    const auto e = al_at_c<3>(iv);
    const auto cur = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_get(acc, k); });
    return xa_air_ra_spill_cc_ends(
      al_tail(ivs),
      allow_gc_p,
      [&]() -> AlVal {
        if (al_is_null(k)) {
          return acc;
        } else if (al_is_null(cur)) {
          return al_put(acc, k, al_cons(e, nullptr));
        } else {
          return al_put(acc, k, al_cons(al_if((e > al_head(cur)), [&]() { return e; }, [&]() { return al_head(cur); }), true));
        }
      }()
    );
  }
}

/// Pack spill homes by strictly separated GC/raw banks with optional partner/hole reuse, expired reuse, and copy-class sharing.
[[nodiscard]] AlVal xa_air_ra_pack_spill_slots(auto ivs, auto allow_gc_p, auto locs, auto gbk, auto rbk, auto sizes, auto cends, auto cslots, auto hole_ok) {
  if (al_is_null(ivs)) {
    return std::vector<AlVal>{locs, al_at_c<2>(gbk), al_at_c<2>(rbk), sizes};
  } else {
    const auto iv = al_head(ivs);
    const auto vid = al_at_c<0>(iv);
    const auto rk = xa_air_ra_rep_kind(al_at_c<1>(iv));
    const auto s = al_at_c<2>(iv);
    const auto ck0 = xa_air_ra_spill_cc_key(iv, allow_gc_p);
    const auto ce = al_if(al_is_null(ck0), [&]() { return nullptr; }, [&]() { return al_get(cends, ck0); });
    const auto ck = al_if((al_is_pair(ce) && al_truthy(al_tail(ce))), [&]() { return ck0; }, [&]() { return nullptr; });
    const auto hit = al_if(al_is_null(ck), [&]() { return nullptr; }, [&]() { return al_get(cslots, ck); });
    if (!al_is_null(hit)) {
      return xa_air_ra_pack_spill_slots(
        al_tail(ivs),
        allow_gc_p,
        al_put(locs, vid, hit),
        gbk,
        rbk,
        sizes,
        cends,
        cslots,
        hole_ok
      );
    } else {
      const auto e0 = al_at_c<3>(iv);
      const auto e = al_if(al_is_null(ck), [&]() { return e0; }, [&]() { return al_head(ce); });
      const auto rs = al_if(al_is_null(ck), [&]() { return xa_air_ra_iv_ranges(iv); }, [&]() { return al_list(al_cons(s, e)); });
      if (al_truthy(allow_gc_p) && al_eq(rk, al_sym("val"))) {
        const auto a = xa_air_ra_sb_alloc(gbk, iv, rs, s, e, true, locs, hole_ok);
        const auto loc = al_list(al_sym("gc-slot"), al_head(a));
        return xa_air_ra_pack_spill_slots(
          al_tail(ivs),
          allow_gc_p,
          al_put(locs, vid, loc),
          al_tail(a),
          rbk,
          sizes,
          cends,
          al_if(al_is_null(ck), [&]() { return cslots; }, [&]() { return al_put(cslots, ck, loc); }),
          hole_ok
        );
      } else {
        const auto a = xa_air_ra_sb_alloc(rbk, iv, rs, s, e, nullptr, locs, hole_ok);
        const auto slot = al_head(a);
        const auto loc = al_list(al_sym("raw-slot"), slot);
        return xa_air_ra_pack_spill_slots(
          al_tail(ivs),
          allow_gc_p,
          al_put(locs, vid, loc),
          gbk,
          al_tail(a),
          al_if(al_eq(rk, al_sym("simd")), [&]() { return al_put(sizes, slot, int64_t{16}); }, [&]() { return sizes; }),
          cends,
          al_if(al_is_null(ck), [&]() { return cslots; }, [&]() { return al_put(cslots, ck, loc); }),
          hole_ok
        );
      }
    }
  }
}

/// Build the final spill map with optional hole/partner reuse (`hole-ok = nil` on AArch64 to preserve `[A-CSP]` anchor proofs).
[[nodiscard]] AlVal xa_air_ra_lx_spill_homes_opt(auto st, auto allow_gc_p, auto hole_ok) {
  const auto spills = al_at_c<2>(st);
  const auto locs = al_at_c<0>(st);
  if (al_is_null(spills)) {
    return std::vector<AlVal>{locs, int64_t{0}, int64_t{0}, AlMap{}};
  } else {
    const auto sorted = xa_air_ra_sort(spills, al_sym("iv-start"));
    const auto cends = xa_air_ra_spill_cc_ends(sorted, allow_gc_p, AlMap{});
    const auto ebk = std::vector<AlVal>{nullptr, nullptr, int64_t{0}, AlMap{}, AlMap{}, AlMap{}};
    return xa_air_ra_pack_spill_slots(
      sorted,
      allow_gc_p,
      locs,
      ebk,
      ebk,
      AlMap{},
      cends,
      AlMap{},
      hole_ok
    );
  }
}

/// Build the final spill map with hole/partner reuse enabled (default x86-64/Wasm32 and selftests).
[[nodiscard]] AlVal xa_air_ra_lx_spill_homes(auto st, auto allow_gc_p) {
  return xa_air_ra_lx_spill_homes_opt(st, allow_gc_p, true);
}

/// Unit selftest for hole-aware GC spill reuse, GC/raw isolation, copy-class hull guard, cold eviction, and bucket verifier.
[[nodiscard]] AlVal xa_air_ra_spill_reuse_selftest() {
  const auto h0 = std::vector<AlVal>{
    int64_t{0},
    "val",
    int64_t{0},
    int64_t{50},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_list(al_cons(int64_t{0}, int64_t{10}), al_cons(int64_t{40}, int64_t{50})),
    nullptr,
  };
  const auto h1 = std::vector<AlVal>{
    int64_t{1},
    "val",
    int64_t{15},
    int64_t{30},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_list(al_cons(int64_t{15}, int64_t{30})),
    nullptr,
  };
  const auto h2 = std::vector<AlVal>{
    int64_t{2},
    "i64",
    int64_t{15},
    int64_t{30},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_list(al_cons(int64_t{15}, int64_t{30})),
    nullptr,
  };
  const auto r1 = xa_air_ra_lx_spill_homes(
    std::vector<AlVal>{AlMap{}, nullptr, al_list(h0, h1, h2), nullptr, int64_t{0}},
    true
  );
  const auto c1 = std::vector<AlVal>{
    int64_t{1},
    "val",
    int64_t{20},
    int64_t{30},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_list(al_cons(int64_t{20}, int64_t{30})),
    int64_t{0},
  };
  const auto c2 = std::vector<AlVal>{
    int64_t{2},
    "val",
    int64_t{15},
    int64_t{35},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_list(al_cons(int64_t{15}, int64_t{35})),
    nullptr,
  };
  const auto r2 = xa_air_ra_lx_spill_homes(
    std::vector<AlVal>{AlMap{}, nullptr, al_list(h0, c1, c2), nullptr, int64_t{0}},
    true
  );
  const auto wm90 = al_put(AlMap{}, int64_t{0}, int64_t{90});
  const auto wm100 = al_put(AlMap{}, int64_t{0}, int64_t{100});
  const auto e_sh = al_cons(int64_t{29}, al_cons(al_list(al_cons(int64_t{10}, int64_t{29})), std::vector<AlVal>{int64_t{0}, "i64", int64_t{10}, int64_t{29}, nullptr}));
  const auto e_lg = al_cons(int64_t{209}, al_cons(al_list(al_cons(int64_t{10}, int64_t{209})), std::vector<AlVal>{int64_t{0}, "i64", int64_t{10}, int64_t{209}, nullptr}));
  const auto e_ptr = al_cons(int64_t{29}, al_cons(al_list(al_cons(int64_t{10}, int64_t{29})), std::vector<AlVal>{int64_t{0}, "ptr", int64_t{10}, int64_t{29}, nullptr}));
  const auto d_sh = xa_air_ra_evict_one_w(
    e_sh,
    int64_t{10},
    int64_t{500},
    int64_t{200},
    int64_t{1000},
    int64_t{200},
    wm90
  );
  const auto d_lg = xa_air_ra_evict_one_w(
    e_lg,
    int64_t{10},
    int64_t{500},
    int64_t{200},
    int64_t{1000},
    int64_t{200},
    wm90
  );
  const auto d_no = xa_air_ra_evict_one_w(
    e_sh,
    int64_t{10},
    int64_t{500},
    int64_t{200},
    int64_t{1000},
    int64_t{200},
    wm100
  );
  const auto d_pt = xa_air_ra_evict_one_w(
    e_ptr,
    int64_t{10},
    int64_t{500},
    int64_t{200},
    int64_t{1000},
    int64_t{200},
    wm90
  );
  const auto ov = std::vector<AlVal>{
    int64_t{3},
    "i64",
    int64_t{35},
    int64_t{45},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_list(al_cons(int64_t{35}, int64_t{45})),
    nullptr,
  };
  const auto tc = std::vector<AlVal>{
    int64_t{4},
    "i64",
    int64_t{50},
    int64_t{60},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_list(al_cons(int64_t{50}, int64_t{60})),
    nullptr,
  };
  return al_list(
    ((al_at_c<1>(r1) == int64_t{1}) &&
      (al_at_c<2>(r1) == int64_t{1}) &&
      al_equal(al_get(al_at_c<0>(r1), int64_t{0}), al_list(al_sym("gc-slot"), int64_t{0})) &&
      al_equal(al_get(al_at_c<0>(r1), int64_t{1}), al_list(al_sym("gc-slot"), int64_t{0})) &&
      al_equal(al_get(al_at_c<0>(r1), int64_t{2}), al_list(al_sym("raw-slot"), int64_t{0}))),
    ((al_at_c<1>(r2) == int64_t{2}) &&
      (al_at_c<2>(r2) == int64_t{0}) &&
      al_equal(al_get(al_at_c<0>(r2), int64_t{0}), al_list(al_sym("gc-slot"), int64_t{0})) &&
      al_equal(al_get(al_at_c<0>(r2), int64_t{1}), al_list(al_sym("gc-slot"), int64_t{0})) &&
      al_equal(al_get(al_at_c<0>(r2), int64_t{2}), al_list(al_sym("gc-slot"), int64_t{1}))),
    ((d_lg > int64_t{0}) &&
      (d_sh > d_lg) &&
      (d_no == int64_t{-1}) &&
      (d_pt == int64_t{-1}) &&
      al_is_null(xa_air_ra_chk_bucket_sorted(
        al_list(h0, h1),
        nullptr,
        sexp(al_sym("raw-slot"), int64_t{0}),
        AlMap{},
        nullptr,
        nullptr
      )) &&
      al_is_pair(xa_air_ra_chk_bucket_sorted(
        al_list(h0, ov),
        nullptr,
        sexp(al_sym("raw-slot"), int64_t{0}),
        AlMap{},
        nullptr,
        nullptr
      )) &&
      al_is_pair(xa_air_ra_chk_bucket_sorted(
        al_list(h0, tc),
        nullptr,
        sexp(al_sym("raw-slot"), int64_t{0}),
        AlMap{},
        nullptr,
        nullptr
      )) &&
      al_is_null(xa_air_ra_chk_bucket_sorted(
        al_list(h0, tc),
        nullptr,
        sexp(al_sym("raw-slot"), int64_t{0}),
        al_put(AlMap{}, al_cons(int64_t{4}, int64_t{0}), true),
        nullptr,
        nullptr
      )))
  );
}

/// Adds `delta` to `vid`'s accumulated spill weight in `wm`.
[[nodiscard]] AlVal xa_air_ra_w_add(auto vid, auto delta, auto wm) {
  const auto cur = al_get(wm, vid);
  return al_put(wm, vid, al_if(al_is_null(cur), [&]() { return delta; }, [&]() { return al_fx_add(cur, delta); }));
}

/// Adds `delta` spill weight for every operand vreg in `opnds`.
[[nodiscard]] AlVal xa_air_ra_w_opnds(auto opnds, auto delta, auto wm) {
  if (al_is_null(opnds)) {
    return wm;
  } else {
    return xa_air_ra_w_opnds(
      al_tail(opnds),
      delta,
      xa_air_ra_w_add(al_at_c<1>(al_head(opnds)), delta, wm)
    );
  }
}

/// Adds `delta` spill weight for every vreg ID in `vids`.
[[nodiscard]] AlVal xa_air_ra_w_vids(auto vids, auto delta, auto wm) {
  if (al_is_null(vids)) {
    return wm;
  } else {
    return xa_air_ra_w_vids(al_tail(vids), delta, xa_air_ra_w_add(al_head(vids), delta, wm));
  }
}

/// Adds `delta` spill weight for source and destination vregs of edge-copy pairs; a self-copy (a loop-invariant value
/// passed back unchanged) emits no move and adds nothing.
[[nodiscard]] AlVal xa_air_ra_w_ec_pairs(auto pairs, auto delta, auto wm) {
  if (al_is_null(pairs)) {
    return wm;
  } else {
    const auto p = al_head(pairs);
    return xa_air_ra_w_ec_pairs(
      al_tail(pairs),
      delta,
      al_if((al_head(p) == al_tail(p)), [&]() { return wm; }, [&]() { return xa_air_ra_w_add(al_head(p), delta, xa_air_ra_w_add(al_tail(p), delta, wm)); })
    );
  }
}

/// Adds `delta` spill weight across all outgoing edge copies of a block.
[[nodiscard]] AlVal xa_air_ra_w_ecs(auto ecs, auto delta, auto wm) {
  if (al_is_null(ecs)) {
    return wm;
  } else {
    return xa_air_ra_w_ecs(
      al_tail(ecs),
      delta,
      xa_air_ra_w_ec_pairs(al_nth(int64_t{1}, al_head(ecs)), delta, wm)
    );
  }
}

/// Accumulates per-vreg spill weights across one block's MIR instructions.
[[nodiscard]] AlVal xa_air_ra_w_insts(auto minsts, auto i, auto n, auto bw, auto wm) {
  if (i >= n) {
    return wm;
  } else {
    const auto mi = al_vec_ref(minsts, i);
    [[maybe_unused]] const auto _x_th_1 = wm;
    [[maybe_unused]] const auto _x_th_2 = xa_air_ra_w_opnds(al_at_c<1>(mi), bw, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_ra_w_opnds(al_at_c<2>(mi), bw, _x_th_2);
    return xa_air_ra_w_insts(minsts, al_fx_add(i, int64_t{1}), n, bw, _x_th_3);
  }
}

/// Spill weight of one operand of block `bid` (natural-loop depths `dv`, nil without loops): 1 in a cold block, else
/// 10^(min(d, 4) + 1) at depth d, so a reload or store inside a loop costs ten times one outside it.
[[nodiscard]] AlVal xa_air_ra_w_blk_bw(auto blk, auto bid, auto dv) {
  if (al_truthy(al_at_c<2>(blk))) {
    return int64_t{1};
  } else {
    const auto d = al_if(al_is_null(dv), [&]() { return int64_t{0}; }, [&]() { return al_vec_ref(dv, bid); });
    if (d <= int64_t{0}) {
      return int64_t{10};
    } else if (d == int64_t{1}) {
      return int64_t{100};
    } else if (d == int64_t{2}) {
      return int64_t{1000};
    } else if (d == int64_t{3}) {
      return int64_t{10000};
    } else {
      return int64_t{100000};
    }
  }
}

/// Accumulates loop-depth-weighted spill costs for all vregs across `order`: every operand, block parameter (its
/// incoming move) and edge-copy end costs its block's weight.
[[nodiscard]] AlVal xa_air_ra_w_blks(auto ord, auto blks, auto dv, auto wm) {
  if (al_is_null(ord)) {
    return wm;
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    const auto bw = xa_air_ra_w_blk_bw(blk, bid, dv);
    const auto minsts = al_at_c<4>(blk);
    [[maybe_unused]] const auto _x_th_1 = wm;
    [[maybe_unused]] const auto _x_th_2 = xa_air_ra_w_vids(
      al_at_c<3>(blk),
      al_if((bw >= int64_t{100}), [&]() { return al_fx_mul(bw, int64_t{4}); }, [&]() { return bw; }),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_air_ra_w_insts(minsts, int64_t{0}, al_len(minsts), bw, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_air_ra_w_ecs(al_at_c<6>(blk), bw, _x_th_3);
    return xa_air_ra_w_blks(al_tail(ord), blks, dv, _x_th_4);
  }
}

/// Dense twin of xa-air-ra-w-add on a unique vid-indexed weight vector, updated in place.
// local
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_add(auto vid, auto delta, std::vector<int64_t> wm) {
  if (al_is_int(vid) && (vid >= int64_t{0}) && (vid < al_len(wm))) {
    return al_vec_set(wm, vid, al_fx_add(al_vec_ref(wm, vid), delta));
  } else {
    return wm;
  }
}

/// Dense twin of xa-air-ra-w-opnds (operand vids read in place, each added as xa-air-ra-wv-add does).
// local
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_opnds(auto opnds, auto delta, std::vector<int64_t> wm) {
  if (al_is_null(opnds)) {
    return wm;
  } else {
    const auto vid = al_at_c<1>(al_head(opnds));
    return xa_air_ra_wv_opnds(
      al_tail(opnds),
      delta,
      al_if((al_is_int(vid) && (vid >= int64_t{0}) && (vid < al_len(wm))), [&]() { return al_vec_set(wm, vid, al_fx_add(al_vec_ref(wm, vid), delta)); }, [&]() { return wm; })
    );
  }
}

/// Dense twin of xa-air-ra-w-vids.
// local
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_vids(auto vids, auto delta, std::vector<int64_t> wm) {
  if (al_is_null(vids)) {
    return wm;
  } else {
    return xa_air_ra_wv_vids(al_tail(vids), delta, xa_air_ra_wv_add(al_head(vids), delta, wm));
  }
}

/// Dense twin of xa-air-ra-w-ec-pairs (self-copies add nothing).
// local
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_ec_pairs(auto pairs, auto delta, std::vector<int64_t> wm) {
  if (al_is_null(pairs)) {
    return wm;
  } else {
    const auto p = al_head(pairs);
    return xa_air_ra_wv_ec_pairs(
      al_tail(pairs),
      delta,
      al_if((al_head(p) == al_tail(p)), [&]() { return wm; }, [&]() { return xa_air_ra_wv_add(al_head(p), delta, xa_air_ra_wv_add(al_tail(p), delta, wm)); })
    );
  }
}

/// Dense twin of xa-air-ra-w-ecs.
// local
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_ecs(auto ecs, auto delta, std::vector<int64_t> wm) {
  if (al_is_null(ecs)) {
    return wm;
  } else {
    return xa_air_ra_wv_ecs(
      al_tail(ecs),
      delta,
      xa_air_ra_wv_ec_pairs(al_nth(int64_t{1}, al_head(ecs)), delta, wm)
    );
  }
}

/// Dense twin of xa-air-ra-w-insts (uses and defs of each MIR instruction).
// local
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_insts(auto minsts, auto i, auto n, auto bw, std::vector<int64_t> wm) {
  if (i >= n) {
    return wm;
  } else {
    const auto mi = al_vec_ref(minsts, i);
    return xa_air_ra_wv_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      bw,
      xa_air_ra_wv_opnds(al_at_c<2>(mi), bw, xa_air_ra_wv_opnds(al_at_c<1>(mi), bw, wm))
    );
  }
}

/// Dense twin of xa-air-ra-w-blks: the same sums (accumulation order is irrelevant) without a map update per operand.
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_blks(auto ord, auto blks, auto dv, std::vector<int64_t> wm) {
  if (al_is_null(ord)) {
    return wm;
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    const auto bw = xa_air_ra_w_blk_bw(blk, bid, dv);
    const auto minsts = al_at_c<4>(blk);
    return xa_air_ra_wv_blks(
      al_tail(ord),
      blks,
      dv,
      xa_air_ra_wv_ecs(
        al_at_c<6>(blk),
        bw,
        xa_air_ra_wv_insts(
          minsts,
          int64_t{0},
          al_len(minsts),
          bw,
          xa_air_ra_wv_vids(
            al_at_c<3>(blk),
            al_if((bw >= int64_t{100}), [&]() { return al_fx_mul(bw, int64_t{4}); }, [&]() { return bw; }),
            wm
          )
        )
      )
    );
  }
}

/// Dense weight-vector length (one past the largest vreg id), or -1 when an id is not a non-negative fixnum or the ids
/// are too sparse to index densely (the map-based weights then apply).
[[nodiscard]] AlVal xa_air_ra_w_dense_len(auto vregs, auto i, auto n, auto hi) {
  if (i >= n) {
    if (hi > al_fx_add(al_fx_mul(int64_t{4}, n), int64_t{1024})) {
      return int64_t{-1};
    } else {
      return hi;
    }
  } else {
    const auto vid = al_at_c<0>(al_vec_ref(vregs, i));
    if (al_is_int(vid) && (vid >= int64_t{0})) {
      return xa_air_ra_w_dense_len(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        al_if((vid >= hi), [&]() { return al_fx_add(vid, int64_t{1}); }, [&]() { return hi; })
      );
    } else {
      return int64_t{-1};
    }
  }
}

/// Computes per-vreg loop-depth-weighted spill costs (dense vector when vid range allows, else map).
[[nodiscard]] AlVal xa_air_ra_compute_weights(auto order, auto blks, auto vregs) {
  return xa_air_ra_compute_weights_impl(order, blks, vregs, nullptr);
}

/// Target-aware spill weights (adds x86-64 cheap pure-immediate `l.add` constant decay on x86-64).
[[nodiscard]] AlVal xa_air_ra_compute_weights_tgt(auto order, auto blks, auto vregs, auto target) {
  return xa_air_ra_compute_weights_impl(order, blks, vregs, target);
}

/// Downweight 1-bit `pwf_` writability flags (`bw/8`, min 1) so cold-guard flags spill before hot arithmetic / LUTs.
// !unique: wm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_wv_depri_pwf(auto vregs, int64_t i, int64_t n, std::vector<int64_t> wm) {
  if (i >= n) {
    return wm;
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto vid = al_at_c<0>(vr);
    const auto nm = al_at_c<1>(vr);
    return xa_air_ra_wv_depri_pwf(
      vregs,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_is_str(nm) &&
          (al_len(nm) >= int64_t{4}) &&
          al_string_eq_at(nm, int64_t{0}, "pwf_") &&
          al_is_int(vid) &&
          (vid >= int64_t{0}) &&
          (vid < al_len(wm))) {
          const auto cur = al_vec_ref(wm, vid);
          return al_vec_set(wm, vid, [&]() -> AlVal {
            if (cur > int64_t{8}) {
              return al_shr(cur, int64_t{3});
            } else if (cur > int64_t{0}) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }());
        } else {
          return wm;
        }
      }()
    );
  }
}

/// Reads the accumulated spill weight for `vid` from a dense weight vector or map, defaulting to 0 when no weight
/// table is active.
[[nodiscard]] AlVal xa_air_ra_iv_weight(auto vid, auto weight_m) {
  if (al_is_null(weight_m)) {
    return int64_t{0};
  } else if (al_is_vec(weight_m)) {
    if (al_is_int(vid) && (vid >= int64_t{0}) && (vid < al_len(weight_m))) {
      return al_vec_ref(weight_m, vid);
    } else {
      return int64_t{0};
    }
  } else {
    const auto w = al_get(weight_m, vid);
    if (al_is_null(w)) {
      return int64_t{0};
    } else {
      return w;
    }
  }
}

/// Latest end below `s` among the occupants of `occ` (the ones xa-air-ra-occ-live drops), at least `m`.
[[nodiscard]] AlVal xa_air_ra_occ_dropped_max(auto occ, auto s, auto m) {
  if (al_is_null(occ)) {
    return m;
  } else if (al_head(al_head(occ)) < s) {
    return xa_air_ra_occ_dropped_max(al_tail(occ), s, xa_air_ra_max2(m, al_head(al_head(occ))));
  } else {
    return xa_air_ra_occ_dropped_max(al_tail(occ), s, m);
  }
}

/// True when no occupant left in `occ` (expired ones included) has live ranges meeting `rs`.
[[nodiscard]] AlVal xa_air_ra_lx_fits_all_p(auto occ, auto rs) {
  if (al_is_null(occ)) {
    return true;
  } else if (al_truthy(xa_air_ra_ranges_meet_p(al_head(al_tail(al_head(occ))), rs))) {
    return nullptr;
  } else {
    return xa_air_ra_lx_fits_all_p(al_tail(occ), rs);
  }
}

/// First register of index list `cands` other than `q` that occupant `v` (ranges `vrs`, clobber mask `vcm`) fits for its
/// whole life, restricted to the registers set in `used` when `used-only` (taking no new callee-saved register); -1 if
/// none.
[[nodiscard]] AlVal xa_air_ra_lx_reloc_pick(auto cands, auto q, auto v, auto vrs, auto vcm, auto active, auto pm, auto used, auto used_only) {
  if (al_is_null(cands)) {
    return int64_t{-1};
  } else {
    const auto r = al_head(cands);
    if ((!(r == q)) &&
      ((vcm & al_shl(int64_t{1}, r)) == int64_t{0}) &&
      ((!al_truthy(used_only)) || (!((used & al_shl(int64_t{1}, r)) == int64_t{0}))) &&
      (al_vec_ref(pm, r) < al_at_c<2>(v)) &&
      al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(active, r), vrs))) {
      return r;
    } else {
      return xa_air_ra_lx_reloc_pick(al_tail(cands), q, v, vrs, vcm, active, pm, used, used_only);
    }
  }
}

/// Read-only relocation target search taking `active` and `pm` directly.
// local
[[nodiscard]] int64_t xa_air_ra_lx_reloc_target_u(auto ent, auto q, auto cx, auto active, auto pm, int64_t used) {
  const auto v = al_tail(al_tail(ent));
  const auto code = xa_air_ra_lx_cand_code(v, al_at_c<3>(cx));
  if (al_is_null(code) || (al_at_c<2>(v) < int64_t{0})) {
    return int64_t{-1};
  } else {
    const auto vc = al_vec_ref(al_at_c<6>(cx), code);
    const auto vrs = al_head(al_tail(ent));
    const auto vcm = al_if(((code == int64_t{1}) && al_has(al_at_c<13>(cx), xa_air_ra_iv_class(v))), [&]() { return (xa_air_ra_lx_clob_mask(v, cx) | al_at_c<0>(al_at_c<7>(cx))); }, [&]() { return xa_air_ra_lx_clob_mask(v, cx); });
    const auto r = xa_air_ra_lx_reloc_pick(vc, q, v, vrs, vcm, active, pm, used, true);
    if (r >= int64_t{0}) {
      return r;
    } else {
      return xa_air_ra_lx_reloc_pick(vc, q, v, vrs, vcm, active, pm, used, nullptr);
    }
  }
}

/// Read-only relocation search returning `(list q ent r)` or nil (no mutation of `active` or `loc-map`).
// local
[[nodiscard]] AlVal xa_air_ra_lx_reloc_find(auto iv, auto rs, auto s, auto cm, auto cands, auto cx, auto active, auto pm, int64_t used) {
  if (al_is_null(cands)) {
    return nullptr;
  } else {
    const auto q = al_head(cands);
    const auto ent = al_if(((cm & al_shl(int64_t{1}, q)) == int64_t{0}), [&]() { return xa_air_ra_lx_conflict(al_vec_ref(active, q), rs, s, nullptr); }, [&]() { return nullptr; });
    const auto r = al_if(al_is_pair(ent), [&]() { return xa_air_ra_lx_reloc_target_u(ent, q, cx, active, pm, used); }, [&]() { return int64_t{-1}; });
    if (r >= int64_t{0}) {
      return al_list(q, ent, r);
    } else {
      return xa_air_ra_lx_reloc_find(iv, rs, s, cm, al_tail(cands), cx, active, pm, used);
    }
  }
}

/// Spill-density eviction heuristic: among unclobbered candidate registers whose conflicting occupants are worth
/// evicting, picks the lowest occupant density (farthest end on ties), or -1 when none qualifies. Uses a zero-alloc
/// fast path for lone conflicts (xa-air-ra-evict-one-w) and falls back to multi-occupant eviction (xa-air-ra-evict-many)
/// when lifetime holes stack multiple cheap occupants in one register.
[[nodiscard]] AlVal xa_air_ra_lx_find_evict(auto cands, auto active, auto rs, auto s, auto cm, auto hot_end, auto iv_len, auto iv_d, auto iv_w, auto weight_m, auto best, auto best_w, auto best_end) {
  if (al_is_null(cands)) {
    return best;
  } else {
    const auto i = al_head(cands);
    const auto ent = al_if(((cm & al_shl(int64_t{1}, i)) == int64_t{0}), [&]() { return xa_air_ra_lx_conflict(al_vec_ref(active, i), rs, s, nullptr); }, [&]() { return nullptr; });
    const auto ow = al_if(al_is_pair(ent), [&]() { return xa_air_ra_evict_one_w(ent, s, hot_end, iv_len, iv_d, iv_w, weight_m); }, [&]() { return int64_t{-1}; });
    if ((ow >= int64_t{0}) &&
      ((best < int64_t{0}) || (ow < best_w) || ((ow == best_w) && (al_head(ent) > best_end)))) {
      return xa_air_ra_lx_find_evict(
        al_tail(cands),
        active,
        rs,
        s,
        cm,
        hot_end,
        iv_len,
        iv_d,
        iv_w,
        weight_m,
        i,
        ow,
        al_head(ent)
      );
    } else {
      return xa_air_ra_lx_find_evict_rest(
        ent,
        i,
        cands,
        active,
        rs,
        s,
        cm,
        hot_end,
        iv_len,
        iv_d,
        iv_w,
        weight_m,
        best,
        best_w,
        best_end
      );
    }
  }
}

/// Representation of vreg vid (vregs are indexed by their dense IDs), or nil when the vector disagrees.
[[nodiscard]] AlVal xa_air_ra_vid_rep(auto vregs, auto vid) {
  if (al_is_int(vid) && (vid >= int64_t{0}) && (vid < al_len(vregs))) {
    const auto vr = al_vec_ref(vregs, vid);
    if (al_at_c<0>(vr) == vid) {
      return al_at_c<2>(vr);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Maps entry-block parameter vregs to their incoming registers: GPR-class params take the target's integer
/// argument registers in order, FP/SIMD params the FP registers the function's layout `lay` assigns (the backends'
/// entry ABI split). A parameter whose representation is unknown stops the mapping (no guesses past it).
[[nodiscard]] AlVal xa_air_ra_param_prefs(auto params, auto vregs, auto target, auto lay, auto gidx, auto fidx, auto m) {
  if (al_is_null(params)) {
    return m;
  } else {
    const auto vid = al_head(params);
    const auto rep = xa_air_ra_vid_rep(vregs, vid);
    if (al_is_null(rep)) {
      return m;
    } else {
      const auto rk = xa_air_ra_rep_kind(rep);
      const auto fp_p = (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
      const auto args = xa_air_ra_tgt_args(target);
      const auto reg = [&]() -> AlVal {
        if (al_truthy(fp_p)) {
          if (al_truthy(xa_air_int_fp_arg_reg_p(lay, fidx))) {
            return al_nth(fidx, xa_air_ra_tgt_fp(target));
          } else {
            return nullptr;
          }
        } else if (gidx < xa_list_len(args)) {
          return al_nth(gidx, args);
        } else {
          return nullptr;
        }
      }();
      return xa_air_ra_param_prefs(
        al_tail(params),
        vregs,
        target,
        lay,
        al_if(al_truthy(fp_p), [&]() { return gidx; }, [&]() { return al_fx_add(gidx, int64_t{1}); }),
        al_if(al_truthy(fp_p), [&]() { return al_fx_add(fidx, int64_t{1}); }, [&]() { return fidx; }),
        al_if(al_is_null(reg), [&]() { return m; }, [&]() { return al_put(m, vid, reg); })
      );
    }
  }
}

/// Stores a soft register preference in slot 10 of the intervals in pref-m, copying only the list prefix
/// up to the last annotated interval (left counts the preferences still to place).
[[nodiscard]] AlVal xa_air_ra_add_prefs(auto ivs, auto pref_m, auto left, auto acc) {
  if (al_is_null(ivs) || (left <= int64_t{0})) {
    return xa_rev_prepend(acc, ivs);
  } else {
    const auto iv = al_head(ivs);
    const auto p = al_get(pref_m, al_at_c<0>(iv));
    if (al_is_null(p)) {
      return xa_air_ra_add_prefs(al_tail(ivs), pref_m, left, al_cons(iv, acc));
    } else {
      return xa_air_ra_add_prefs(
        al_tail(ivs),
        pref_m,
        al_fx_sub(left, int64_t{1}),
        al_cons(al_put(iv, int64_t{10}, p), acc)
      );
    }
  }
}

/// Attaches entry-parameter preferences so parameters stay in their incoming registers when those are free.
[[nodiscard]] AlVal xa_air_ra_prefer_entry_params(auto ivs, auto mfn, auto target) {
  const auto blks = al_at_c<3>(mfn);
  const auto params = al_if((al_len(blks) > int64_t{0}), [&]() { return al_at_c<3>(al_at_c<0>(blks)); }, [&]() { return nullptr; });
  const auto pref_m = [&]() -> AlVal {
    if (al_is_null(params)) {
      return nullptr;
    } else {
      return xa_air_ra_param_prefs(
        params,
        al_at_c<2>(mfn),
        target,
        xa_air_int_fn_layout(mfn, target),
        int64_t{0},
        int64_t{0},
        AlMap{}
      );
    }
  }();
  if (al_is_null(pref_m) || (al_len(pref_m) == int64_t{0})) {
    return ivs;
  } else {
    return xa_air_ra_add_prefs(ivs, pref_m, al_len(pref_m), nullptr);
  }
}

/// Linear-scan context `(vec target clob-map allow-gc-p allow-raw-root-p names idx-map pools pool-masks csp-v pos-mask
/// caller-mask softv rp raw-copied)`: the register numbering of `target`, the clobber structure's call/default-safepoint
/// vector, its explicit clobbers as position -> register mask (nil when none, or when `masks-p`: every record carries its
/// clobber mask), its soft fixed-operand uses by register index (nil when none), the scratch-pressure prefix counts
/// `rp` (xa-air-ra-raw-pressure, nil when the scratch registers never run short inside a loop) and the copy classes of
/// `ivs` with a raw member (xa-air-ra-lx-raw-copied).
[[nodiscard]] AlVal xa_air_ra_lx_context(auto target, auto clob_map, auto allow_gc_p, auto allow_raw_root_p, auto masks_p, auto rp, auto ivs) {
  const auto names = xa_air_ra_tgt_reg_names(target);
  const auto idx_m = xa_air_ra_tgt_reg_idx_map(target);
  const auto exp_m = al_at_c<2>(clob_map);
  const auto soft_m = al_if((al_len(clob_map) > int64_t{3}), [&]() { return al_at_c<3>(clob_map); }, [&]() { return nullptr; });
  return std::vector<AlVal>{
    target,
    clob_map,
    allow_gc_p,
    allow_raw_root_p,
    names,
    idx_m,
    xa_air_ra_tgt_idx_pools_vec(target),
    xa_air_ra_tgt_pool_mask_vec(target),
    al_at_c<1>(clob_map),
    al_if((al_truthy(masks_p) || (al_len(exp_m) == int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_ra_lx_pos_masks(al_map_keys(exp_m), exp_m, idx_m, AlMap{}); }),
    xa_air_ra_tgt_caller_mask(target),
    al_if((al_is_null(soft_m) || (al_len(soft_m) == int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_ra_lx_soft_vec(int64_t{0}, al_len(names), names, soft_m, nullptr); }),
    rp,
    al_if(al_truthy(allow_raw_root_p), [&]() { return AlMap{}; }, [&]() { return xa_air_ra_lx_raw_copied(ivs, AlMap{}); }),
  };
}

/// Copy classes of the intervals `ivs` with a raw-integer member (`l.val.bits` of a `val`), as a set of class roots: such
/// a member shares its class's register only while the class stays out of the root registers, which raws never use.
[[nodiscard]] AlVal xa_air_ra_lx_raw_copied(auto ivs, auto m) {
  if (al_is_null(ivs)) {
    return m;
  } else {
    const auto iv = al_head(ivs);
    const auto r = xa_air_ra_iv_croot(iv);
    return xa_air_ra_lx_raw_copied(
      al_tail(ivs),
      al_if(((!al_is_null(r)) && al_eq(xa_air_ra_rep_kind(al_at_c<1>(iv)), al_sym("raw-int"))), [&]() { return al_put(m, r, true); }, [&]() { return m; })
    );
  }
}

/// Adds the register bit of every numbered register in `regs` at each of its explicit clobber positions (`exp-m`:
/// register -> ascending position vector) to the position -> register mask map `m`.
[[nodiscard]] AlVal xa_air_ra_lx_pos_masks(auto regs, auto exp_m, auto idx_m, auto m) {
  if (al_is_null(regs)) {
    return m;
  } else {
    const auto i = al_get(idx_m, al_head(regs));
    return xa_air_ra_lx_pos_masks(
      al_tail(regs),
      exp_m,
      idx_m,
      [&]() -> AlVal {
        if (al_is_null(i)) {
          return m;
        } else {
          return xa_air_ra_lx_pos_masks_v(
            al_get(exp_m, al_head(regs)),
            int64_t{0},
            al_shl(int64_t{1}, i),
            m
          );
        }
      }()
    );
  }
}

/// Adds register bit `bit` at every position of vector `v` from index `k`.
[[nodiscard]] AlVal xa_air_ra_lx_pos_masks_v(auto v, auto k, auto bit, auto m) {
  if (k >= al_len(v)) {
    return m;
  } else {
    const auto p = al_vec_ref(v, k);
    const auto c = al_get(m, p);
    return xa_air_ra_lx_pos_masks_v(
      v,
      al_fx_add(k, int64_t{1}),
      bit,
      al_put(m, p, al_if(al_is_null(c), [&]() { return bit; }, [&]() { return (c | bit); }))
    );
  }
}

/// Vector of the soft fixed-operand `(pos . vid)` lists by register index (registers `names[i..n)`).
[[nodiscard]] AlVal xa_air_ra_lx_soft_vec(auto i, auto n, auto names, auto soft_m, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ra_lx_soft_vec(
      al_fx_add(i, int64_t{1}),
      n,
      names,
      soft_m,
      al_cons(al_get(soft_m, al_vec_ref(names, i)), acc)
    );
  }
}

/// Fixnum mask of the registers clobbered where `iv` is live across an instruction: its hole-aware crossed positions
/// against the calls and default safepoints (every caller-saved register) and the explicit per-position clobbers; a
/// span-only record (xp = `span`) falls back to the per-register span test.
[[nodiscard]] AlVal xa_air_ra_lx_clob_mask(auto iv, auto cx) {
  const auto xp = xa_air_ra_iv_xp(iv);
  if (al_len(iv) > int64_t{16}) {
    return al_at_c<16>(iv);
  } else if (al_is_null(xp)) {
    return int64_t{0};
  } else if (al_eq(xp, al_sym("span"))) {
    return xa_air_ra_lx_span_mask(iv, al_at_c<1>(cx), al_at_c<4>(cx), int64_t{0}, int64_t{0});
  } else {
    return xa_air_ra_lx_xp_mask(xp, al_at_c<8>(cx), al_at_c<9>(cx), al_at_c<10>(cx), int64_t{0});
  }
}

/// Clobber mask over ascending crossed positions `xp` (`csp-v`: call/default-safepoint positions clobbering the caller
/// mask `caller`; `pos-mask`: explicit clobbers by position, or nil).
[[nodiscard]] AlVal xa_air_ra_lx_xp_mask(auto xp, auto csp_v, auto pos_mask, auto caller, auto acc) {
  if (al_is_null(xp)) {
    return acc;
  } else {
    const auto p = al_head(xp);
    const auto a1 = al_if(al_truthy(xa_air_ra_vec_has_p(csp_v, p)), [&]() { return (acc | caller); }, [&]() { return acc; });
    const auto pm = al_if(al_is_null(pos_mask), [&]() { return nullptr; }, [&]() { return al_get(pos_mask, p); });
    return xa_air_ra_lx_xp_mask(
      al_tail(xp),
      csp_v,
      pos_mask,
      caller,
      al_if(al_is_null(pm), [&]() { return a1; }, [&]() { return (a1 | pm); })
    );
  }
}

/// Span-only clobber mask: bit i is set when xa-air-ra-reg-clobbered-p holds for register `names[i]` over the span.
[[nodiscard]] AlVal xa_air_ra_lx_span_mask(auto iv, auto clob_map, auto names, auto i, auto acc) {
  if (i >= al_len(names)) {
    return acc;
  } else {
    return xa_air_ra_lx_span_mask(
      iv,
      clob_map,
      names,
      al_fx_add(i, int64_t{1}),
      [&]() -> AlVal {
        if (al_truthy(xa_air_ra_reg_clobbered_p(
          al_vec_ref(names, i),
          al_at_c<2>(iv),
          al_at_c<3>(iv),
          clob_map
        ))) {
          return (acc | al_shl(int64_t{1}, i));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Candidate pool number of an interval (nil: spill), indexing the target's pool vectors: 0 val crossing, 1 val, 2/3
/// raw crossing (without/with the root registers), 4/5 raw (without/with the root registers), 6 fp crossing, 7 fp,
/// 8 simd (pool 9, pool 1 with the root registers first, serves a `val` under scratch pressure, xa-air-ra-ls-step);
/// must-spill intervals and SIMD values crossing a call or safepoint get none. Raw values crossing a call or
/// safepoint never use scratch or fp; `allow-raw-root-p` (no safepoints, no staging) unlocks the root registers.
[[nodiscard]] AlVal xa_air_ra_lx_cand_code(auto iv, auto allow_raw_root_p) {
  if (al_truthy(al_at_c<9>(iv))) {
    return nullptr;
  } else {
    const auto rk = xa_air_ra_rep_kind(al_at_c<1>(iv));
    const auto protected_p = al_or(al_at_c<4>(iv), [&]() -> AlVal { return al_at_c<5>(iv); });
    if (al_eq(rk, al_sym("val"))) {
      if (al_truthy(protected_p)) {
        return int64_t{0};
      } else {
        return int64_t{1};
      }
    } else if (al_eq(rk, al_sym("raw-int"))) {
      if (al_truthy(protected_p)) {
        if (al_truthy(allow_raw_root_p)) {
          return int64_t{3};
        } else {
          return int64_t{2};
        }
      } else if (al_truthy(allow_raw_root_p)) {
        return int64_t{5};
      } else {
        return int64_t{4};
      }
    } else if (al_eq(rk, al_sym("fp"))) {
      if (al_truthy(protected_p)) {
        return int64_t{6};
      } else {
        return int64_t{7};
      }
    } else if (al_eq(rk, al_sym("simd"))) {
      if (al_truthy(protected_p)) {
        return nullptr;
      } else {
        return int64_t{8};
      }
    } else {
      return nullptr;
    }
  }
}

/// Register index of name `r` when it is a candidate (mask `cmask`), else -1.
[[nodiscard]] AlVal xa_air_ra_lx_cand_idx(auto r, auto idx_m, auto cmask) {
  if (al_is_null(r)) {
    return int64_t{-1};
  } else {
    const auto i = al_get(idx_m, r);
    if ((!al_is_null(i)) && (!((cmask & al_shl(int64_t{1}, i)) == int64_t{0}))) {
      return i;
    } else {
      return int64_t{-1};
    }
  }
}

/// Linear-scan allocation step honoring must-spill, fixed hints, tied coalescing, edge-copy partners, entry-parameter
/// preferences, free registers and density eviction, in that order. A `val` live where the integer values outnumber the
/// registers raws may use inside a loop (xa-air-ra-raw-hot-p) takes pool 9 (root registers first) and accepts only root
/// registers from its hints, leaving the caller-saved registers to the raws; any other `val` of a raw-copied class
/// (xa-air-ra-lx-raw-copied) accepts only caller-saved hints, so a root register never spreads to it along an edge copy.
/// Copies `src[i..n)` into `!vec` `dst`.
// local
// !unique: dst: !vec, -> !vec
[[nodiscard]] std::vector<AlVal> xa_air_ra_copy_uvec(auto src, int64_t i, int64_t n, std::vector<AlVal> dst) {
  if (i >= n) {
    return dst;
  } else {
    return xa_air_ra_copy_uvec(
      src,
      al_fx_add(i, int64_t{1}),
      n,
      al_vec_set(dst, i, al_vec_ref(src, i))
    );
  }
}

/// Copies `src[i..n)` (`i64-vec` or `vec`) into `!i64-vec` `dst`.
// local
// !unique: dst: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_copy_ui64v(auto src, int64_t i, int64_t n, std::vector<int64_t> dst) {
  if (i >= n) {
    return dst;
  } else {
    return xa_air_ra_copy_ui64v(
      src,
      al_fx_add(i, int64_t{1}),
      n,
      al_vec_set(dst, i, al_if(al_is_vec(src), [&]() { return al_vec_ref(src, i); }, [&]() { return al_vec_ref(src, i); }))
    );
  }
}

[[nodiscard]] AlVal xa_air_ra_ls_step(auto iv, auto cx, auto st) {
  const auto p0 = al_at_c<5>(st);
  const auto pn = (al_is_vec(p0) ? al_len(p0) : al_len(p0));
  return xa_air_ra_ls_loop_u(
    al_list(iv),
    cx,
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_if(al_is_vec(p0), [&]() { return p0; }, [&]() { return xa_air_ra_copy_ui64v(p0, int64_t{0}, pn, al_i64_vec_make(pn, int64_t{-1})); })
  );
}

/// Adds 1 at the start and -1 past the end of each range of `rs` to the difference vector `dv` (ends past it dropped).
// local
// !unique: dv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_rp_diff_rs(auto rs, std::vector<int64_t> dv) {
  if (al_is_null(rs)) {
    return dv;
  } else {
    const auto lo = al_head(al_head(rs));
    const auto hi1 = al_fx_add(al_tail(al_head(rs)), int64_t{1});
    const auto n = al_len(dv);
    const std::vector<int64_t> d1 = al_if(((lo >= int64_t{0}) && (lo < n)), [&]() { return al_vec_set(dv, lo, al_fx_add(al_vec_ref(dv, lo), int64_t{1})); }, [&]() { return dv; }); // !unique
    return xa_air_ra_rp_diff_rs(
      al_tail(rs),
      al_if(((hi1 >= int64_t{0}) && (hi1 < n)), [&]() { return al_vec_set(d1, hi1, al_fx_sub(al_vec_ref(d1, hi1), int64_t{1})); }, [&]() { return d1; })
    );
  }
}

/// True when interval `iv` competes for the scratch and rawsave registers: referenced, not must-spill, not a pure copy
/// (it shares its class root's register, xa-air-ra-lx-copy-fits-p), and a raw integer or a `val` live across no call or
/// safepoint.
[[nodiscard]] AlVal xa_air_ra_rp_scratch_iv_p(auto iv) {
  return al_and(
    (al_at_c<2>(iv) >= int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_at_c<9>(iv)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xa_air_ra_iv_croot(iv)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto rk = xa_air_ra_rep_kind(al_at_c<1>(iv));
                return (al_eq(rk, al_sym("raw-int")) ||
                  (al_eq(rk, al_sym("val")) && al_is_null(al_at_c<4>(iv)) && al_is_null(al_at_c<5>(iv))));
              }();
            }
          );
        }
      );
    }
  );
}

/// Difference vector of the live ranges of the intervals of `ivs` competing for the scratch registers.
// local
// !unique: dv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_rp_diff(auto ivs, std::vector<int64_t> dv) {
  if (al_is_null(ivs)) {
    return dv;
  } else {
    const auto iv = al_head(ivs);
    return xa_air_ra_rp_diff(
      al_tail(ivs),
      al_if(al_truthy(xa_air_ra_rp_scratch_iv_p(iv)), [&]() { return xa_air_ra_rp_diff_rs(xa_air_ra_iv_ranges(iv), dv); }, [&]() { return dv; })
    );
  }
}

/// Adds 1 at `lo` and -1 at `hi` of the difference vector `lm` (positions past it dropped).
// local
// !unique: lm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_rp_mark(int64_t lo, int64_t hi, std::vector<int64_t> lm) {
  const auto n = al_len(lm);
  const std::vector<int64_t> l1 = al_if(((lo >= int64_t{0}) && (lo < n)), [&]() { return al_vec_set(lm, lo, al_fx_add(al_vec_ref(lm, lo), int64_t{1})); }, [&]() { return lm; }); // !unique
  if ((hi >= int64_t{0}) && (hi < n)) {
    return al_vec_set(l1, hi, al_fx_sub(al_vec_ref(l1, hi), int64_t{1}));
  } else {
    return l1;
  }
}

/// Difference vector of the positions of the blocks of `ord` (spans `spans`) that lie inside a loop (depths `dv`).
// local
// !unique: lm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_rp_loop_marks(auto ord, auto dv, auto spans, std::vector<int64_t> lm) {
  if (al_is_null(ord)) {
    return lm;
  } else {
    const auto b = al_head(ord);
    const auto sp = al_get(spans, b);
    return xa_air_ra_rp_loop_marks(
      al_tail(ord),
      dv,
      spans,
      al_if((al_is_null(sp) || (al_vec_ref(dv, b) < int64_t{1})), [&]() { return lm; }, [&]() { return xa_air_ra_rp_mark(al_head(sp), al_tail(sp), lm); })
    );
  }
}

/// Replaces the difference vector `dv` in place by the prefix counts of the positions inside a loop (difference vector
/// `lm`) where at least `thr` competing intervals are live.
// local
// !unique: dv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_rp_prefix(std::vector<int64_t> dv, auto lm, int64_t p, int64_t n, int64_t cur, int64_t lc, int64_t acc, int64_t thr) {
  if (p >= n) {
    return dv;
  } else {
    const auto c = al_fx_add(cur, al_vec_ref(dv, p));
    const auto l = al_fx_add(lc, al_vec_ref(lm, p));
    const auto a = al_if(((c >= thr) && (l > int64_t{0})), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; });
    return xa_air_ra_rp_prefix(al_vec_set(dv, p, a), lm, al_fx_add(p, int64_t{1}), n, c, l, a, thr);
  }
}

/// Largest interval end of `ivs` (at least `m`).
[[nodiscard]] AlVal xa_air_ra_rp_max_end(auto ivs, auto m) {
  if (al_is_null(ivs)) {
    return m;
  } else {
    return xa_air_ra_rp_max_end(al_tail(ivs), xa_air_ra_max2(m, al_at_c<3>(al_head(ivs))));
  }
}

/// Scratch-pressure prefix counts of the intervals `ivs` (`pre[p]`: the positions up to p, inside a loop of the blocks
/// `ord` with depths `dv` and spans `spans`, where the competing intervals fill the `thr` registers raws may use), or nil
/// when no position does, `thr` is not positive or the function is empty.
[[nodiscard]] AlVal xa_air_ra_raw_pressure(auto ivs, auto thr, auto ord, auto dv, auto spans) {
  const auto maxp = xa_air_ra_rp_max_end(ivs, int64_t{-1});
  if ((thr <= int64_t{0}) || (maxp < int64_t{0})) {
    return nullptr;
  } else {
    const auto n = al_fx_add(maxp, int64_t{1});
    const auto lm = xa_air_ra_rp_loop_marks(ord, dv, spans, al_i64_vec_make(n, int64_t{0}));
    const auto pre = xa_air_ra_rp_prefix(
      xa_air_ra_rp_diff(ivs, al_i64_vec_make(n, int64_t{0})),
      lm,
      int64_t{0},
      n,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      al_narrow<int64_t>(thr)
    );
    if (al_vec_ref(pre, maxp) == int64_t{0}) {
      return nullptr;
    } else {
      return pre;
    }
  }
}

/// True when one of the ascending ranges `rs` holds a scratch-pressure position of the prefix counts `pre`.
[[nodiscard]] AlVal xa_air_ra_raw_hot_p(auto pre, auto rs) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto n = al_len(pre);
    const auto lo = al_head(al_head(rs));
    const auto hi = xa_air_ra_min2(al_tail(al_head(rs)), al_fx_sub(n, int64_t{1}));
    return ((lo >= int64_t{0}) &&
      (lo <= hi) &&
      (al_fx_sub(al_vec_ref(pre, hi), al_if((lo > int64_t{0}), [&]() { return al_vec_ref(pre, al_fx_sub(lo, int64_t{1})); }, [&]() { return int64_t{0}; })) > int64_t{0}));
  }())) {
    return true;
  } else {
    return xa_air_ra_raw_hot_p(pre, al_tail(rs));
  }
}

/// Scratch-pressure prefix counts for the linear scan of `ivs` on `target` (blocks `blks` laid out in `order` with spans
/// `spans`): only where raws may not use the root registers (`allow-raw-root-p` nil), with the threshold the size of the
/// raw candidate pool (scratch and rawsave), and only inside loops: outside one, a root register's save and restore
/// cost more than the spill it avoids, and occupant relocation still finds a root register where one pays off.
[[nodiscard]] AlVal xa_air_ra_lx_raw_pressure(auto ivs, auto target, auto allow_raw_root_p, auto order, auto blks, auto spans) {
  if (al_truthy(allow_raw_root_p) || al_is_null(spans)) {
    return nullptr;
  } else {
    const auto dv = xa_air_ra_loop_depths(order, blks);
    if (al_is_null(dv)) {
      return nullptr;
    } else {
      return xa_air_ra_raw_pressure(
        ivs,
        xa_list_len(al_at_c<4>(xa_air_ra_tgt_idx_pools_vec(target))),
        order,
        dv,
        spans
      );
    }
  }
}

/// Binds `iv` to register index `i` (name `nm`) in `loc-map` and updates `active` and `pm`, then resumes `ls-loop-u`.
// local
[[nodiscard]] AlVal xa_air_ra_lx_assign_u(auto iv, auto rs, int64_t i, auto nm, auto rest_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm) {
  const auto s = al_at_c<2>(iv);
  const auto occ = al_vec_ref(active, i);
  const auto dm = al_if((s < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_air_ra_occ_dropped_max(occ, s, int64_t{-1}); });
  return xa_air_ra_ls_loop_u(
    rest_ivs,
    cx,
    al_put(loc_map, al_at_c<0>(iv), nm),
    al_if((s < int64_t{0}), [&]() { return active; }, [&]() { return al_vec_set(active, i, al_cons(al_cons(al_at_c<3>(iv), al_cons(rs, iv)), xa_air_ra_occ_live(occ, s, nullptr))); }),
    spills,
    wst,
    (used | al_shl(int64_t{1}, i)),
    al_if((dm > al_vec_ref(pm, i)), [&]() { return al_vec_set(pm, i, dm); }, [&]() { return pm; })
  );
}

/// Relocates occupant `ent` from `q` to `r`, then assigns `iv` to `q` and resumes `ls-loop-u`.
// local
[[nodiscard]] AlVal xa_air_ra_lx_move_u(auto iv, auto rs, int64_t q, auto ent, int64_t r, auto rest_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm) {
  const auto v = al_tail(al_tail(ent));
  const auto names = al_at_c<4>(cx);
  const auto a1 = al_vec_set(active, q, xa_air_ra_occ_drop(al_vec_ref(active, q), ent, nullptr));
  const auto a2 = al_vec_set(a1, r, al_cons(ent, al_vec_ref(a1, r)));
  return xa_air_ra_lx_assign_u(
    iv,
    rs,
    q,
    al_vec_ref(names, q),
    rest_ivs,
    cx,
    al_put(loc_map, al_at_c<0>(v), al_vec_ref(names, r)),
    a2,
    spills,
    wst,
    (used | al_shl(int64_t{1}, r)),
    pm
  );
}

/// Evicts all conflicting occupants of `ev` (or spills `iv`), then resumes `ls-loop-u`.
// local
[[nodiscard]] AlVal xa_air_ra_lx_evict_u(auto iv, auto rs, int64_t ev, auto rest_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm) {
  if (ev < int64_t{0}) {
    return xa_air_ra_ls_loop_u(rest_ivs, cx, loc_map, active, al_cons(iv, spills), wst, used, pm);
  } else {
    const auto s = al_at_c<2>(iv);
    const auto occ = al_vec_ref(active, ev);
    const auto confs = xa_air_ra_lx_conflicts(occ, rs, s, nullptr);
    const auto nm = al_vec_ref(al_at_c<4>(cx), ev);
    if (al_is_null(confs)) {
      return xa_air_ra_lx_assign_u(
        iv,
        rs,
        ev,
        nm,
        rest_ivs,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    } else {
      const auto dr = xa_air_ra_lx_evict_drop(confs, loc_map, occ, spills);
      return xa_air_ra_lx_assign_u(
        iv,
        rs,
        ev,
        nm,
        rest_ivs,
        cx,
        al_at_c<0>(dr),
        al_vec_set(active, ev, al_at_c<1>(dr)),
        al_at_c<2>(dr),
        wst,
        used,
        pm
      );
    }
  }
}

/// Unboxed linear-scan step: honors fixed hints (with zero-save relocation), ties, edge-copy partners, free regs, relocation, and eviction.
// local
[[nodiscard]] AlVal xa_air_ra_lx_step_live_u(auto iv, int64_t s, auto cands, auto cmask, auto rest_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm) {
  const auto rs = xa_air_ra_iv_ranges(iv);
  const auto cm = xa_air_ra_lx_clob_mask(iv, cx);
  const auto names = al_at_c<4>(cx);
  const auto fi = xa_air_ra_lx_cand_idx(al_at_c<6>(iv), al_at_c<5>(cx), cmask);
  if (!((fi >= int64_t{0}) && ((cm & al_shl(int64_t{1}, fi)) == int64_t{0}))) {
    return xa_air_ra_lx_step_hints_u(
      iv,
      s,
      rs,
      cm,
      cands,
      cmask,
      rest_ivs,
      cx,
      loc_map,
      active,
      spills,
      wst,
      used,
      pm
    );
  } else if (al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, fi), rs, s))) {
    return xa_air_ra_lx_assign_u(
      iv,
      rs,
      fi,
      al_vec_ref(names, fi),
      rest_ivs,
      cx,
      loc_map,
      active,
      spills,
      wst,
      used,
      pm
    );
  } else {
    const auto frl = xa_air_ra_lx_reloc_fixed(fi, rs, s, cx, active, pm, used);
    if (!al_is_null(frl)) {
      return xa_air_ra_lx_move_u(
        iv,
        rs,
        al_nth(int64_t{0}, frl),
        al_nth(int64_t{1}, frl),
        al_nth(int64_t{2}, frl),
        rest_ivs,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    } else {
      const auto alt = xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, used, al_at_c<0>(iv));
      const auto rl = al_if((alt >= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_ra_lx_reloc_find(iv, rs, s, cm, cands, cx, active, pm, used); });
      if (alt >= int64_t{0}) {
        return xa_air_ra_lx_assign_u(
          iv,
          rs,
          alt,
          al_vec_ref(names, alt),
          rest_ivs,
          cx,
          loc_map,
          active,
          spills,
          wst,
          used,
          pm
        );
      } else if (!al_is_null(rl)) {
        return xa_air_ra_lx_move_u(
          iv,
          rs,
          al_nth(int64_t{0}, rl),
          al_nth(int64_t{1}, rl),
          al_nth(int64_t{2}, rl),
          rest_ivs,
          cx,
          loc_map,
          active,
          spills,
          wst,
          used,
          pm
        );
      } else {
        const auto wm = [&]() -> AlVal {
          if (al_is_vec(wst)) {
            return xa_air_ra_compute_weights_tgt(
              al_at_c<1>(wst),
              al_at_c<2>(wst),
              al_if((al_len(wst) > int64_t{3}), [&]() { return al_at_c<3>(wst); }, [&]() { return nullptr; }),
              al_at_c<0>(cx)
            );
          } else {
            return wst;
          }
        }();
        const auto iv_w = xa_air_ra_iv_weight(al_at_c<0>(iv), wm);
        const auto he = al_if((al_len(cx) > int64_t{18}), [&]() { return al_at_c<18>(cx); }, [&]() { return int64_t{-1}; });
        const auto iv_len = xa_air_ra_ranges_len_hot(rs, s, he);
        const auto iv_d = xa_air_ra_density_len(iv_w, iv_len);
        const auto fconf = xa_air_ra_lx_conflict(al_vec_ref(active, fi), rs, s, nullptr);
        const auto fok = [&]() -> AlVal {
          if (al_is_pair(fconf)) {
            return (xa_air_ra_evict_one_w(fconf, s, he, iv_len, iv_d, iv_w, wm) >= int64_t{0});
          } else if (al_eq(fconf, al_sym("many"))) {
            return (!(al_is_null(xa_air_ra_evict_many(al_vec_ref(active, fi), rs, s, he, iv_d, iv_w, wm))));
          } else {
            return nullptr;
          }
        }();
        const auto ev = [&]() -> AlVal {
          if (al_truthy(fok)) {
            return fi;
          } else {
            return xa_air_ra_lx_find_evict(
              cands,
              active,
              rs,
              s,
              cm,
              he,
              iv_len,
              iv_d,
              iv_w,
              wm,
              int64_t{-1},
              int64_t{0},
              int64_t{-1}
            );
          }
        }();
        return xa_air_ra_lx_evict_u(iv, rs, ev, rest_ivs, cx, loc_map, active, spills, wm, used, pm);
      }
    }
  }
}

/// Unboxed hint tiers: priority partner, primary vs commutative tie (preferring a matching partner), then fallback.
// local
[[nodiscard]] AlVal xa_air_ra_lx_step_hints_u(auto iv, int64_t s, auto rs, auto cm, auto cands, auto cmask, auto rest_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm) {
  const auto names = al_at_c<4>(cx);
  const auto idx_m = al_at_c<5>(cx);
  const auto pf = xa_air_ra_lx_partner_pre(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx);
  if (pf >= int64_t{0}) {
    return xa_air_ra_lx_assign_u(
      iv,
      rs,
      pf,
      al_vec_ref(names, pf),
      rest_ivs,
      cx,
      loc_map,
      active,
      spills,
      wst,
      used,
      pm
    );
  } else {
    const auto tied = al_at_c<7>(iv);
    const auto tloc = al_if(al_is_null(tied), [&]() { return nullptr; }, [&]() { return al_get(loc_map, tied); });
    const auto ti = al_if(al_is_str(tloc), [&]() { return xa_air_ra_lx_cand_idx(tloc, idx_m, cmask); }, [&]() { return int64_t{-1}; });
    const auto ti_ok = al_and(
      (ti >= int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          ((cm & al_shl(int64_t{1}, ti)) == int64_t{0}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto tocc = al_vec_ref(active, ti);
              return al_or(
                xa_air_ra_lx_fits_p(tocc, rs, s),
                [&]() -> AlVal {
                  return xa_air_ra_lx_copy_fits_p(tocc, iv, rs, s);
                }
              );
            }();
          }
        );
      }
    );
    const auto t2 = xa_air_ra_iv_tied2(iv);
    const auto t2loc = al_if(al_is_null(t2), [&]() { return nullptr; }, [&]() { return al_get(loc_map, t2); });
    const auto t2i = al_if(al_is_str(t2loc), [&]() { return xa_air_ra_lx_cand_idx(t2loc, idx_m, cmask); }, [&]() { return int64_t{-1}; });
    const auto t2_ok = al_and(
      (t2i >= int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (!(t2i == ti)),
          [&]() -> AlVal {
            return al_and(
              ((cm & al_shl(int64_t{1}, t2i)) == int64_t{0}),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto t2occ = al_vec_ref(active, t2i);
                  return al_or(
                    xa_air_ra_lx_fits_p(t2occ, rs, s),
                    [&]() -> AlVal {
                      return xa_air_ra_lx_copy_fits_p(t2occ, iv, rs, s);
                    }
                  );
                }();
              }
            );
          }
        );
      }
    );
    if (al_truthy(ti_ok) && al_truthy(t2_ok)) {
      const auto has_link = ((!al_is_null(xa_air_ra_iv_ein(iv))) ||
        (!al_is_null(xa_air_ra_iv_eout(iv))) ||
        ((al_len(cx) > int64_t{16}) && (!(al_is_null(al_get(al_at_c<16>(cx), al_at_c<0>(iv)))))));
      const auto pp0 = al_if(al_truthy(has_link), [&]() { return xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx); }, [&]() { return int64_t{-1}; });
      const auto pp = al_if(((!al_truthy(has_link)) || (pp0 >= int64_t{0})), [&]() { return pp0; }, [&]() { return xa_air_ra_lx_chain_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx); });
      const auto pick = al_if((pp == t2i), [&]() { return t2i; }, [&]() { return ti; });
      return xa_air_ra_lx_assign_u(
        iv,
        rs,
        pick,
        al_vec_ref(names, pick),
        rest_ivs,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    } else if (al_truthy(ti_ok)) {
      return xa_air_ra_lx_assign_u(
        iv,
        rs,
        ti,
        al_vec_ref(names, ti),
        rest_ivs,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    } else if (al_truthy(t2_ok)) {
      return xa_air_ra_lx_assign_u(
        iv,
        rs,
        t2i,
        al_vec_ref(names, t2i),
        rest_ivs,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    } else {
      return xa_air_ra_lx_step_rest_u(
        iv,
        s,
        rs,
        cm,
        cands,
        cmask,
        rest_ivs,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    }
  }
}

/// Unboxed fallback tiers: edge-copy partner, chain partner, entry preference, free reg, relocation, eviction.
// local
[[nodiscard]] AlVal xa_air_ra_lx_step_rest_u(auto iv, int64_t s, auto rs, auto cm, auto cands, auto cmask, auto rest_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm) {
  const auto names = al_at_c<4>(cx);
  const auto idx_m = al_at_c<5>(cx);
  const auto pp = xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx);
  if (pp >= int64_t{0}) {
    return xa_air_ra_lx_assign_u(
      iv,
      rs,
      pp,
      al_vec_ref(names, pp),
      rest_ivs,
      cx,
      loc_map,
      active,
      spills,
      wst,
      used,
      pm
    );
  } else {
    const auto cp = xa_air_ra_lx_chain_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx);
    const auto pf = al_if((cp >= int64_t{0}), [&]() { return cp; }, [&]() { return xa_air_ra_lx_cand_idx(al_at_c<10>(iv), idx_m, cmask); });
    if ((pf >= int64_t{0}) &&
      ((cm & al_shl(int64_t{1}, pf)) == int64_t{0}) &&
      al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, pf), rs, s))) {
      return xa_air_ra_lx_assign_u(
        iv,
        rs,
        pf,
        al_vec_ref(names, pf),
        rest_ivs,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    } else {
      const auto r = xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, used, al_at_c<0>(iv));
      const auto rl = al_if((r >= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_ra_lx_reloc_find(iv, rs, s, cm, cands, cx, active, pm, used); });
      if (r >= int64_t{0}) {
        return xa_air_ra_lx_assign_u(
          iv,
          rs,
          r,
          al_vec_ref(names, r),
          rest_ivs,
          cx,
          loc_map,
          active,
          spills,
          wst,
          used,
          pm
        );
      } else if (!al_is_null(rl)) {
        return xa_air_ra_lx_move_u(
          iv,
          rs,
          al_nth(int64_t{0}, rl),
          al_nth(int64_t{1}, rl),
          al_nth(int64_t{2}, rl),
          rest_ivs,
          cx,
          loc_map,
          active,
          spills,
          wst,
          used,
          pm
        );
      } else {
        const auto wm = [&]() -> AlVal {
          if (al_is_vec(wst)) {
            return xa_air_ra_compute_weights_tgt(
              al_at_c<1>(wst),
              al_at_c<2>(wst),
              al_if((al_len(wst) > int64_t{3}), [&]() { return al_at_c<3>(wst); }, [&]() { return nullptr; }),
              al_at_c<0>(cx)
            );
          } else {
            return wst;
          }
        }();
        const auto iv_w = xa_air_ra_iv_weight(al_at_c<0>(iv), wm);
        const auto he = al_if((al_len(cx) > int64_t{18}), [&]() { return al_at_c<18>(cx); }, [&]() { return int64_t{-1}; });
        const auto iv_len = xa_air_ra_ranges_len_hot(rs, s, he);
        const auto ev = xa_air_ra_lx_find_evict(
          cands,
          active,
          rs,
          s,
          cm,
          he,
          iv_len,
          xa_air_ra_density_len(iv_w, iv_len),
          iv_w,
          wm,
          int64_t{-1},
          int64_t{0},
          int64_t{-1}
        );
        return xa_air_ra_lx_evict_u(iv, rs, ev, rest_ivs, cx, loc_map, active, spills, wm, used, pm);
      }
    }
  }
}

/// Unboxed linear-scan driver across `sorted-ivs` (zero per-vreg `st` boxing allocations).
// local
[[nodiscard]] AlVal xa_air_ra_ls_loop_u(auto sorted_ivs, auto cx, auto loc_map, auto active, auto spills, auto wst, int64_t used, auto pm) {
  if (al_is_null(sorted_ivs)) {
    return std::vector<AlVal>{loc_map, active, spills, wst, used, pm};
  } else {
    const auto iv = al_head(sorted_ivs);
    const auto rest = al_tail(sorted_ivs);
    const auto s = al_at_c<2>(iv);
    const auto code0 = xa_air_ra_lx_cand_code(iv, al_at_c<3>(cx));
    const auto rp = al_at_c<12>(cx);
    const auto val_p = (al_is_int(code0) && (code0 == int64_t{1}) && (s >= int64_t{0}));
    const auto hot = al_and(
      val_p,
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(rp)),
          [&]() -> AlVal {
            return xa_air_ra_raw_hot_p(rp, xa_air_ra_iv_ranges(iv));
          }
        );
      }
    );
    const auto code = al_if(al_truthy(hot), [&]() { return int64_t{9}; }, [&]() { return code0; });
    const auto cands = al_if(al_is_null(code), [&]() { return nullptr; }, [&]() { return al_vec_ref(al_at_c<6>(cx), code); });
    const auto pmask = al_at_c<7>(cx);
    if (al_is_null(cands)) {
      return xa_air_ra_ls_loop_u(rest, cx, loc_map, active, al_cons(iv, spills), wst, used, pm);
    } else if (s < int64_t{0}) {
      return xa_air_ra_lx_assign_u(
        iv,
        nullptr,
        al_head(cands),
        al_vec_ref(al_at_c<4>(cx), al_head(cands)),
        rest,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    } else if (al_truthy(hot)) {
      const auto rfree = xa_air_ra_lx_free_pass(
        al_at_c<0>(al_at_c<6>(cx)),
        active,
        xa_air_ra_iv_ranges(iv),
        s,
        xa_air_ra_lx_clob_mask(iv, cx),
        nullptr,
        int64_t{-1}
      );
      const auto hmask = al_if((rfree >= int64_t{0}), [&]() { return al_at_c<0>(pmask); }, [&]() { return al_at_c<1>(pmask); });
      return xa_air_ra_lx_step_live_u(
        iv,
        s,
        cands,
        hmask,
        rest,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    } else if (al_truthy(val_p) && al_has(al_at_c<13>(cx), xa_air_ra_iv_class(iv))) {
      return xa_air_ra_lx_step_live_u(
        iv,
        s,
        cands,
        xa_air_ra_bm_andnot(al_at_c<1>(pmask), al_at_c<0>(pmask)),
        rest,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    } else {
      return xa_air_ra_lx_step_live_u(
        iv,
        s,
        cands,
        al_vec_ref(pmask, code),
        rest,
        cx,
        loc_map,
        active,
        spills,
        wst,
        used,
        pm
      );
    }
  }
}

/// Runs the unboxed linear-scan allocator from fresh containers for `target` and weight slot `wst`, ordering equal-start
/// partnered block params first and refilling any earlier-spilled intervals whose blocking occupant was later evicted.
// local
[[nodiscard]] AlVal xa_air_ra_ls_run(auto sorted_ivs, auto cx, auto target, auto wst) {
  const auto n = al_len(xa_air_ra_tgt_reg_names(target));
  const auto ord_ivs = xa_air_ra_prio_same_start(sorted_ivs, nullptr);
  const auto st = xa_air_ra_ls_loop_u(
    ord_ivs,
    cx,
    AlMap{},
    xa_air_list_to_vec(xa_air_ra_lx_nils(n, nullptr)),
    nullptr,
    wst,
    int64_t{0},
    al_i64_vec_make(n, int64_t{-1})
  );
  return xa_air_ra_lx_refill_spills(ord_ivs, cx, st);
}

/// Drives the linear-scan allocator across all intervals sorted by start position.
[[nodiscard]] AlVal xa_air_ra_ls_loop(auto sorted_ivs, auto cx, auto st) {
  if (al_is_null(sorted_ivs)) {
    return st;
  } else {
    return xa_air_ra_ls_loop(
      al_tail(sorted_ivs),
      cx,
      xa_air_ra_ls_step(al_head(sorted_ivs), cx, st)
    );
  }
}

/// Initial linear-scan state for `target` (one empty occupancy list per numbered register) with weight slot `wst`.
[[nodiscard]] AlVal xa_air_ra_lx_init_st(auto target, auto wst) {
  const auto n = al_len(xa_air_ra_tgt_reg_names(target));
  return std::vector<AlVal>{
    AlMap{},
    xa_air_list_to_vec(xa_air_ra_lx_nils(n, nullptr)),
    nullptr,
    wst,
    int64_t{0},
    al_i64_vec_make(n, int64_t{-1}),
  };
}

/// A list of `n` nils.
[[nodiscard]] AlVal xa_air_ra_lx_nils(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_ra_lx_nils(al_fx_sub(n, int64_t{1}), al_cons(nullptr, acc));
  }
}

/// Collects the set of all physical registers actually assigned to at least one vreg.
[[nodiscard]] XaAirRaStrSet xa_air_ra_collect_used_regs_map(std::vector<AlVal> vregs, int64_t i, int64_t n, AlMap loc_map, XaAirRaStrSet used_m) {
  if (i >= n) {
    return used_m;
  } else {
    const auto vid = al_at_c<0>(al_vec_ref(vregs, i));
    const auto loc = al_get(loc_map, vid);
    if (al_is_str(loc)) {
      return xa_air_ra_collect_used_regs_map(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        loc_map,
        al_put(used_m, loc, true)
      );
    } else {
      return xa_air_ra_collect_used_regs_map(vregs, al_fx_add(i, int64_t{1}), n, loc_map, used_m);
    }
  }
}

/// Filters a target callee-saved register list down to registers used by the allocation, preserving canonical ABI order.
[[nodiscard]] XaAirRaRegList xa_air_ra_filter_ordered_used(XaAirRaRegList regs, XaAirRaStrSet used_m, XaAirRaRegList acc) {
  if (al_is_null(regs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(regs);
    if (al_has(used_m, r)) {
      return xa_air_ra_filter_ordered_used(al_tail(regs), used_m, al_cons(r, acc));
    } else {
      return xa_air_ra_filter_ordered_used(al_tail(regs), used_m, acc);
    }
  }
}

/// Shifts spilled `(gc-slot i)` indices up by `k` to reserve low GC slots `0..k-1` for callee-saved root registers.
// !unique: acc_m: !map
[[nodiscard]] AlVal xa_air_ra_offset_gc_loc_map(auto vregs, auto i, auto n, auto k, auto loc_map, AlMap acc_m, auto acc_list) {
  if (i >= n) {
    return al_cons(acc_m, xa_air_list_to_vec(al_reverse(acc_list)));
  } else {
    const auto vid = al_at_c<0>(al_vec_ref(vregs, i));
    const auto loc = al_get(loc_map, vid);
    const auto nloc = al_if(((k > int64_t{0}) && al_truthy(xa_air_ra_gc_slot_p(loc))), [&]() { return al_list(al_sym("gc-slot"), al_fx_add(k, al_nth(int64_t{1}, loc))); }, [&]() { return loc; });
    return xa_air_ra_offset_gc_loc_map(
      vregs,
      al_fx_add(i, int64_t{1}),
      n,
      k,
      loc_map,
      al_put(acc_m, vid, nloc),
      al_cons(nloc, acc_list)
    );
  }
}

/// Post-allocation constraint-lowering pass over every minst (shared by BOTH allocate and allocate-fast!):
/// - Pre-inst: (use vid (fixed preg)) where loc != preg -> (ipos, vid, 'fixup-in, preg, loc, in-fl-pre, 'mov-noflags)
/// - Pre-inst: (use vid any/...) where loc is a slot -> (ipos, vid, 'reload, 'scratch-tmp, loc, in-fl-pre, 'mov-noflags)
/// - Pre-inst: (def dvid (tied use-idx)) where loc(dvid) != loc(uvid) -> (ipos, dvid, 'tied-copy, loc(dvid), loc(uvid), in-fl-pre, 'mov-noflags)
/// - Post-inst: (def dvid (fixed preg)) where loc != preg -> (dpos, dvid, 'fixup-out, loc, preg, in-fl-post, 'mov-noflags)
/// - Post-inst: (def dvid non-fixed) where loc is a slot -> (dpos, dvid, 'spill, loc, 'scratch-tmp, in-fl-post, 'mov-noflags)
[[nodiscard]] AlVal xa_air_ra_lower_uses(auto uses, auto ipos, auto loc_map, auto in_fl_pre, auto acc) {
  if (al_is_null(uses)) {
    return acc;
  } else {
    const auto u = al_head(uses);
    const auto vid = al_at_c<1>(u);
    const auto con = al_at_c<2>(u);
    const auto loc = al_get(loc_map, vid);
    if (al_is_pair(con) && al_eq(al_head(con), al_sym("fixed"))) {
      const auto preg = al_nth(int64_t{1}, con);
      if (al_equal(loc, preg)) {
        return xa_air_ra_lower_uses(al_tail(uses), ipos, loc_map, in_fl_pre, acc);
      } else {
        return xa_air_ra_lower_uses(
          al_tail(uses),
          ipos,
          loc_map,
          in_fl_pre,
          al_cons(al_list(ipos, vid, al_sym("fixup-in"), preg, loc, in_fl_pre, al_sym("mov-noflags")), acc)
        );
      }
    } else if (al_truthy(xa_air_ra_any_slot_p(loc))) {
      return xa_air_ra_lower_uses(
        al_tail(uses),
        ipos,
        loc_map,
        in_fl_pre,
        al_cons(al_list(
          ipos,
          vid,
          al_sym("reload"),
          al_sym("scratch-tmp"),
          loc,
          in_fl_pre,
          al_sym("mov-noflags")
        ), acc)
      );
    } else {
      return xa_air_ra_lower_uses(al_tail(uses), ipos, loc_map, in_fl_pre, acc);
    }
  }
}

/// Emits pre-inst `tied-copy` moves and post-inst `fixup-out`/`spill` moves for each instruction's def operands.
[[nodiscard]] AlVal xa_air_ra_lower_defs(auto defs, auto uses, auto ipos, auto loc_map, auto fr_cur, auto in_fl_pre, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto dvid = al_at_c<1>(d);
    const auto con = al_at_c<2>(d);
    const auto dpos = al_if(al_eq(con, al_sym("early")), [&]() { return ipos; }, [&]() { return al_fx_add(ipos, int64_t{1}); });
    const auto dloc = al_get(loc_map, dvid);
    const auto in_fl_post = xa_air_ra_in_flag_post_sorted_p(dpos, fr_cur);
    const auto acc1 = [&]() -> AlVal {
      if (al_is_pair(con) && al_eq(al_head(con), al_sym("tied")) && al_is_pair(al_tail(con))) {
        const auto uidx = al_nth(int64_t{1}, con);
        if (al_is_int(uidx) && (uidx >= int64_t{0}) && (uidx < xa_list_len(uses))) {
          const auto uvid = al_at_c<1>(al_nth(uidx, uses));
          const auto uloc = al_get(loc_map, uvid);
          if (al_equal(dloc, uloc)) {
            return acc;
          } else {
            return al_cons(al_list(ipos, dvid, al_sym("tied-copy"), dloc, uloc, in_fl_pre, al_sym("mov-noflags")), acc);
          }
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    }();
    const auto acc2 = [&]() -> AlVal {
      if (al_is_pair(con) && al_eq(al_head(con), al_sym("fixed"))) {
        const auto preg = al_nth(int64_t{1}, con);
        if (al_equal(dloc, preg)) {
          return acc1;
        } else {
          return al_cons(al_list(dpos, dvid, al_sym("fixup-out"), dloc, preg, in_fl_post, al_sym("mov-noflags")), acc1);
        }
      } else if (al_truthy(xa_air_ra_any_slot_p(dloc))) {
        return al_cons(al_list(
          dpos,
          dvid,
          al_sym("spill"),
          dloc,
          al_sym("scratch-tmp"),
          in_fl_post,
          al_sym("mov-noflags")
        ), acc1);
      } else {
        return acc1;
      }
    }();
    return xa_air_ra_lower_defs(al_tail(defs), uses, ipos, loc_map, fr_cur, in_fl_pre, acc2);
  }
}

/// Walks one block's instructions in order to lower use and def operand constraints while tracking flag liveness.
[[nodiscard]] AlVal xa_air_ra_lower_insts(auto minsts, auto i, auto n, auto bstart, auto loc_map, auto fr_cur, auto acc) {
  if (i >= n) {
    return al_cons(acc, fr_cur);
  } else {
    const auto ipos = al_fx_add(bstart, al_fx_mul(int64_t{2}, al_fx_add(i, int64_t{1})));
    const auto fr_cur1 = xa_air_ra_advance_fr(ipos, fr_cur);
    const auto mi = al_vec_ref(minsts, i);
    const auto uses = al_at_c<1>(mi);
    const auto defs = al_at_c<2>(mi);
    const auto in_fl_pre = xa_air_ra_in_flag_pre_sorted_p(ipos, fr_cur1);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_air_ra_lower_uses(uses, ipos, loc_map, in_fl_pre, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_ra_lower_defs(defs, uses, ipos, loc_map, fr_cur1, in_fl_pre, _x_th_2);
    return xa_air_ra_lower_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      bstart,
      loc_map,
      fr_cur1,
      _x_th_3
    );
  }
}

/// Runs the post-allocation constraint-lowering pass across all blocks in RPO order.
[[nodiscard]] AlVal xa_air_ra_lower_constraints_blks(auto blks, auto ord, auto blk_spans, auto loc_map, auto fr_cur, auto acc) {
  if (al_is_null(ord)) {
    return al_reverse(acc);
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    const auto bstart = al_head(al_get(blk_spans, bid));
    const auto minsts = al_at_c<4>(blk);
    const auto ir = xa_air_ra_lower_insts(minsts, int64_t{0}, al_len(minsts), bstart, loc_map, fr_cur, acc);
    return xa_air_ra_lower_constraints_blks(
      blks,
      al_tail(ord),
      blk_spans,
      loc_map,
      al_tail(ir),
      al_head(ir)
    );
  }
}

/// Segregate 16-byte SIMD slots on 16-byte boundaries before 8-byte scalar slots
[[nodiscard]] AlVal xa_air_ra_raw_layout_stats(auto i, auto raw_next, auto raw_sizes, auto n16, auto n8) {
  if (i >= raw_next) {
    return al_cons(n16, n8);
  } else {
    const auto sz0 = al_get(raw_sizes, i);
    const auto sz = al_if(al_is_null(sz0), [&]() { return int64_t{8}; }, [&]() { return sz0; });
    if (sz > int64_t{8}) {
      return xa_air_ra_raw_layout_stats(
        al_fx_add(i, int64_t{1}),
        raw_next,
        raw_sizes,
        al_fx_add(n16, int64_t{1}),
        n8
      );
    } else {
      return xa_air_ra_raw_layout_stats(
        al_fx_add(i, int64_t{1}),
        raw_next,
        raw_sizes,
        n16,
        al_fx_add(n8, int64_t{1})
      );
    }
  }
}

/// Pairs each saved GC root register with its dedicated low GC slot index `0..k-1`.
[[nodiscard]] AlVal xa_air_ra_mk_saved_root_slots(auto roots, auto idx, auto acc) {
  if (al_is_null(roots)) {
    return al_reverse(acc);
  } else {
    return xa_air_ra_mk_saved_root_slots(
      al_tail(roots),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(idx, al_head(roots)), acc)
    );
  }
}

/// Region-based arena-exit scrub plan:
/// - live-locs: ONLY locations of vregs truly live ACROSS ae-pos (inside one of their live ranges) (NEVER res-vids!)
/// - scrub-locs: locations of ALL val vregs born in closing-rid (regardless of linear position!)
///               not live across ae-pos.
[[nodiscard]] AlVal xa_air_ra_live_across_ae_locs(auto ivs, auto ae_pos, auto loc_map, auto acc_m) {
  if (al_is_null(ivs)) {
    return acc_m;
  } else {
    const auto iv = al_head(ivs);
    const auto vid = al_at_c<0>(iv);
    const auto rk = xa_air_ra_rep_kind(al_at_c<1>(iv));
    const auto s = al_at_c<2>(iv);
    const auto live_p = al_and(
      (s >= int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (s < ae_pos),
          [&]() -> AlVal {
            return xa_air_ra_ranges_across_p(xa_air_ra_iv_ranges(iv), ae_pos);
          }
        );
      }
    );
    if (al_truthy(live_p) && al_eq(rk, al_sym("val"))) {
      const auto loc = al_get(loc_map, vid);
      if (!al_is_null(loc)) {
        return xa_air_ra_live_across_ae_locs(al_tail(ivs), ae_pos, loc_map, al_put(acc_m, loc, true));
      } else {
        return xa_air_ra_live_across_ae_locs(al_tail(ivs), ae_pos, loc_map, acc_m);
      }
    } else {
      return xa_air_ra_live_across_ae_locs(al_tail(ivs), ae_pos, loc_map, acc_m);
    }
  }
}

/// Collects GC slots and root registers holding dead `val` vregs born in `closing-rid` that must be zeroed at arena exit.
[[nodiscard]] AlVal xa_air_ra_scrub_locs_for_ae(auto ivs, auto closing_rid, auto res_vids, auto live_locs, auto loc_map, auto target, auto seen, auto acc) {
  if (al_is_null(ivs)) {
    return al_reverse(acc);
  } else {
    const auto iv = al_head(ivs);
    const auto vid = al_at_c<0>(iv);
    const auto rk = xa_air_ra_rep_kind(al_at_c<1>(iv));
    const auto ab_rid = al_at_c<8>(iv);
    const auto matches_region = ((!al_is_null(ab_rid)) && (al_is_null(closing_rid) || (ab_rid == closing_rid)));
    if (al_truthy(matches_region) &&
      al_eq(rk, al_sym("val")) &&
      (!(al_truthy(xa_air_ra_in_list_p(vid, res_vids))))) {
      const auto loc = al_get(loc_map, vid);
      if (al_is_null(loc)) {
        return xa_air_ra_scrub_locs_for_ae(
          al_tail(ivs),
          closing_rid,
          res_vids,
          live_locs,
          loc_map,
          target,
          seen,
          acc
        );
      } else {
        const auto scrubbable = al_or(
          xa_air_ra_gc_slot_p(loc),
          [&]() -> AlVal {
            return al_and(al_is_str(loc), [&]() -> AlVal { return xa_air_ra_tgt_is_root_p(target, loc); });
          }
        );
        if (al_truthy(scrubbable) && (!(al_has(live_locs, loc))) && (!(al_has(seen, loc)))) {
          return xa_air_ra_scrub_locs_for_ae(
            al_tail(ivs),
            closing_rid,
            res_vids,
            live_locs,
            loc_map,
            target,
            al_put(seen, loc, true),
            al_cons(loc, acc)
          );
        } else {
          return xa_air_ra_scrub_locs_for_ae(
            al_tail(ivs),
            closing_rid,
            res_vids,
            live_locs,
            loc_map,
            target,
            seen,
            acc
          );
        }
      }
    } else {
      return xa_air_ra_scrub_locs_for_ae(
        al_tail(ivs),
        closing_rid,
        res_vids,
        live_locs,
        loc_map,
        target,
        seen,
        acc
      );
    }
  }
}

/// Builds the `(ae-pos scrub-locs)` scrub plan for every `h.arena.exit` instruction in the function.
[[nodiscard]] AlVal xa_air_ra_build_scrub_plan(auto ae_list, auto ivs, auto loc_map, auto target, auto acc) {
  if (al_is_null(ae_list)) {
    return al_reverse(acc);
  } else {
    const auto ae = al_head(ae_list);
    const auto ae_pos = al_nth(int64_t{0}, ae);
    const auto res_vids = al_nth(int64_t{1}, ae);
    const auto closing_rid = al_nth(int64_t{2}, ae);
    const auto live_locs = xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, AlMap{});
    const auto scrub_locs = xa_air_ra_scrub_locs_for_ae(
      ivs,
      closing_rid,
      res_vids,
      live_locs,
      loc_map,
      target,
      AlMap{},
      nullptr
    );
    return xa_air_ra_build_scrub_plan(
      al_tail(ae_list),
      ivs,
      loc_map,
      target,
      al_cons(al_list(ae_pos, scrub_locs), acc)
    );
  }
}

/// Returns the suffix of `ord` whose first block's linear span `[lo, hi)` contains `pos` (nil when none does).
/// Arena exits are visited in ascending position order, so each lookup resumes from the previous suffix (O(B + E)).
[[nodiscard]] AlVal xa_air_ra_find_pos_blk_rest(auto ord, auto blk_spans, auto pos) {
  if (al_is_null(ord)) {
    return nullptr;
  } else {
    const auto sp = al_get(blk_spans, al_head(ord));
    if ((!al_is_null(sp)) && (pos >= al_head(sp)) && (pos < al_tail(sp))) {
      return ord;
    } else {
      return xa_air_ra_find_pos_blk_rest(al_tail(ord), blk_spans, pos);
    }
  }
}

/// Moves the pending arena-exit candidates read by `opnds` from `pend` into `live`; returns `(vec pend live)`.
[[nodiscard]] AlVal xa_air_ra_ae_mark_uses(auto opnds, auto pend, auto live) {
  if (al_is_null(opnds)) {
    return std::vector<AlVal>{pend, live};
  } else {
    const auto v = al_at_c<1>(al_head(opnds));
    if (al_has(pend, v)) {
      return xa_air_ra_ae_mark_uses(al_tail(opnds), al_del(pend, v), al_put(live, v, true));
    } else {
      return xa_air_ra_ae_mark_uses(al_tail(opnds), pend, live);
    }
  }
}

/// Drops the pending candidates redefined by `opnds` (block params or defs): they are dead on this path.
[[nodiscard]] AlVal xa_air_ra_ae_kill_vids(auto vids, auto pend) {
  if (al_is_null(vids)) {
    return pend;
  } else if (al_has(pend, al_head(vids))) {
    return xa_air_ra_ae_kill_vids(al_tail(vids), al_del(pend, al_head(vids)));
  } else {
    return xa_air_ra_ae_kill_vids(al_tail(vids), pend);
  }
}

/// Scans `minsts[i..n-1]` once for every pending candidate (uses before defs, like the exact checker), stopping early
/// when nothing is pending; returns `(vec pend live steps)`.
[[nodiscard]] AlVal xa_air_ra_ae_mscan(auto minsts, auto i, auto n, auto pend, auto live, auto steps) {
  if ((i >= n) || (al_len(pend) == int64_t{0})) {
    return std::vector<AlVal>{pend, live, steps};
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto ul = xa_air_ra_ae_mark_uses(al_at_c<1>(mi), pend, live);
    const auto p1 = xa_air_ra_ae_kill_vids(
      xa_air_ra_liv_opnds_vids(al_at_c<2>(mi), nullptr),
      al_at_c<0>(ul)
    );
    return xa_air_ra_ae_mscan(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      p1,
      al_at_c<1>(ul),
      al_fx_add(steps, int64_t{1})
    );
  }
}

/// Moves pending candidates read as sources by the outgoing edge-copy pairs `pairs` into `live`; returns `(vec pend live)`.
[[nodiscard]] AlVal xa_air_ra_ae_mark_ec_pairs(auto pairs, auto pend, auto live) {
  if (al_is_null(pairs)) {
    return std::vector<AlVal>{pend, live};
  } else {
    const auto v = al_tail(al_head(pairs));
    if (al_has(pend, v)) {
      return xa_air_ra_ae_mark_ec_pairs(al_tail(pairs), al_del(pend, v), al_put(live, v, true));
    } else {
      return xa_air_ra_ae_mark_ec_pairs(al_tail(pairs), pend, live);
    }
  }
}

/// Applies every outgoing edge-copy list of a block (they read at block end) to the pending set; returns `(vec pend live)`.
[[nodiscard]] AlVal xa_air_ra_ae_mark_ecs(auto ecs, auto pend, auto live) {
  if (al_is_null(ecs)) {
    return std::vector<AlVal>{pend, live};
  } else {
    const auto r = xa_air_ra_ae_mark_ec_pairs(al_nth(int64_t{1}, al_head(ecs)), pend, live);
    return xa_air_ra_ae_mark_ecs(al_tail(ecs), al_at_c<0>(r), al_at_c<1>(r));
  }
}

/// Pushes `(succ . pend)` worklist entries for every successor of a block that still has pending candidates.
[[nodiscard]] AlVal xa_air_ra_ae_push_succs(auto succs, auto pend, auto wl) {
  if (al_is_null(succs)) {
    return wl;
  } else {
    return xa_air_ra_ae_push_succs(
      al_tail(succs),
      pend,
      al_cons(al_cons(al_head(succs), pend), wl)
    );
  }
}

/// Returns the keys `ks` of a pending set that were not yet propagated through a block entry (`seen-b` may be nil).
[[nodiscard]] AlVal xa_air_ra_ae_unseen(auto ks, auto seen_b, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if ((!al_is_null(seen_b)) && al_has(seen_b, al_head(ks))) {
    return xa_air_ra_ae_unseen(al_tail(ks), seen_b, acc);
  } else {
    return xa_air_ra_ae_unseen(al_tail(ks), seen_b, al_put(acc, al_head(ks), true));
  }
}

/// Adds the keys `ks` to the per-block seen set `seen-b` (nil when empty).
[[nodiscard]] AlVal xa_air_ra_ae_seen_add(auto ks, auto seen_b) {
  if (al_is_null(ks)) {
    return seen_b;
  } else {
    return xa_air_ra_ae_seen_add(
      al_tail(ks),
      al_put(al_if(al_is_null(seen_b), [&]() { return AlMap{}; }, [&]() { return seen_b; }), al_head(ks), true)
    );
  }
}

/// Forward worklist of one arena exit's liveness pass: each `(bid . pend)` entry only propagates candidates not yet seen
/// at that block entry, so every (block, candidate) pair is scanned at most once. Returns `(vec live steps)`, or nil once
/// `steps` exceeds `budget` (the caller then falls back to the linear-span check).
[[nodiscard]] AlVal xa_air_ra_ae_pass_loop(auto blks, auto wl, auto seen, auto live, auto ncand, auto steps, auto budget) {
  if (al_is_null(wl) || (al_len(live) >= ncand)) {
    return std::vector<AlVal>{live, steps};
  } else if (steps > budget) {
    return nullptr;
  } else {
    const auto ent = al_head(wl);
    const auto b = al_head(ent);
    const auto seen_b = al_get(seen, b);
    const auto new_ = xa_air_ra_ae_unseen(al_map_keys(al_tail(ent)), seen_b, AlMap{});
    if (al_len(new_) == int64_t{0}) {
      return xa_air_ra_ae_pass_loop(
        blks,
        al_tail(wl),
        seen,
        live,
        ncand,
        al_fx_add(steps, int64_t{1}),
        budget
      );
    } else {
      const auto blk = al_vec_ref(blks, b);
      const auto seen1 = al_put(seen, b, xa_air_ra_ae_seen_add(al_map_keys(new_), seen_b));
      const auto p0 = xa_air_ra_ae_kill_vids(al_at_c<3>(blk), new_);
      const auto minsts = al_at_c<4>(blk);
      const auto sc = xa_air_ra_ae_mscan(
        minsts,
        int64_t{0},
        al_len(minsts),
        p0,
        live,
        al_fx_add(steps, int64_t{1})
      );
      const auto ec = xa_air_ra_ae_mark_ecs(al_at_c<6>(blk), al_at_c<0>(sc), al_at_c<1>(sc));
      const auto pend = al_at_c<0>(ec);
      return xa_air_ra_ae_pass_loop(
        blks,
        al_if((al_len(pend) == int64_t{0}), [&]() { return al_tail(wl); }, [&]() { return xa_air_ra_ae_push_succs(al_at_c<5>(blk), pend, al_tail(wl)); }),
        seen1,
        al_at_c<1>(ec),
        ncand,
        al_at_c<2>(sc),
        budget
      );
    }
  }
}

/// Steps the active catch stack through `minsts[i..lim-1]` (before an arena exit) and returns `(cstk . ce-rem)`.
[[nodiscard]] AlVal xa_air_ra_ae_post_cstk_pre(auto minsts, auto i, auto lim, auto cstk, auto ce_rem) {
  if (i >= lim) {
    return al_cons(cstk, ce_rem);
  } else {
    const auto fl = xa_air_ra_minst_flags(al_vec_ref(minsts, i));
    const auto ce_hit = (al_is_pair(ce_rem) && (al_head(al_head(ce_rem)) == i));
    const auto ce_next = al_if(al_truthy(ce_hit), [&]() { return al_tail(ce_rem); }, [&]() { return ce_rem; });
    const auto cstk1 = [&]() -> AlVal {
      if (al_truthy(ce_hit)) {
        return al_cons(al_tail(al_head(ce_rem)), cstk);
      } else if (!((fl & int64_t{128}) == int64_t{0})) {
        if (al_is_pair(cstk)) {
          return al_tail(cstk);
        } else {
          return nullptr;
        }
      } else {
        return cstk;
      }
    }();
    return xa_air_ra_ae_post_cstk_pre(minsts, al_fx_add(i, int64_t{1}), lim, cstk1, ce_next);
  }
}

/// Collects abnormal handler targets reachable from `minsts[i..n-1]` (strictly after an arena exit).
[[nodiscard]] AlVal xa_air_ra_ae_post_abn_suf(auto minsts, auto i, auto n, auto cstk, auto ce_rem, auto abn_acc) {
  if (i >= n) {
    return abn_acc;
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto fl = xa_air_ra_minst_flags(mi);
    const auto ce_hit = (al_is_pair(ce_rem) && (al_head(al_head(ce_rem)) == i));
    const auto ce_next = al_if(al_truthy(ce_hit), [&]() { return al_tail(ce_rem); }, [&]() { return ce_rem; });
    if (al_truthy(ce_hit)) {
      const auto hid = al_tail(al_head(ce_rem));
      return xa_air_ra_ae_post_abn_suf(
        minsts,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(hid, cstk),
        ce_next,
        al_cons(hid, abn_acc)
      );
    } else if (!((fl & int64_t{128}) == int64_t{0})) {
      return xa_air_ra_ae_post_abn_suf(
        minsts,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(al_is_pair(cstk), [&]() { return al_tail(cstk); }, [&]() { return nullptr; }),
        ce_next,
        abn_acc
      );
    } else if (al_is_pair(cstk) &&
      ((!((fl & int64_t{19}) == int64_t{0})) ||
        al_equal(al_at_c<0>(mi), "h.catch-ret") ||
        al_equal(al_at_c<0>(mi), "trap"))) {
      return xa_air_ra_ae_post_abn_suf(
        minsts,
        al_fx_add(i, int64_t{1}),
        n,
        cstk,
        ce_next,
        xa_append_fast(cstk, abn_acc)
      );
    } else {
      return xa_air_ra_ae_post_abn_suf(minsts, al_fx_add(i, int64_t{1}), n, cstk, ce_next, abn_acc);
    }
  }
}

/// Exact successor list reachable strictly after instruction index `i0 - 1` (`h.arena.exit`) in a block carrying
/// abnormal catch edges: all normal successors plus handlers active at calls or catches in `minsts[i0..n-1]`.
[[nodiscard]] AlVal xa_air_ra_ae_post_succs(auto blk, auto in_cstk, auto i0) {
  const auto minsts = xa_air_ra_mblk_minsts(blk);
  const auto n = al_len(minsts);
  const auto i_lim = [&]() -> AlVal {
    if (i0 < int64_t{0}) {
      return int64_t{0};
    } else if (i0 > n) {
      return n;
    } else {
      return i0;
    }
  }();
  const auto pre = xa_air_ra_ae_post_cstk_pre(
    minsts,
    int64_t{0},
    i_lim,
    in_cstk,
    xa_air_ra_mblk_catch_enters(blk)
  );
  const auto abn = xa_air_ra_ae_post_abn_suf(minsts, i_lim, n, al_head(pre), al_tail(pre), nullptr);
  const auto ns = xa_air_ra_mblk_norm_succs(blk);
  if (al_is_null(abn)) {
    return ns;
  } else {
    return xa_air_ra_iset_union(ns, xa_air_ra_iset_from_list(abn));
  }
}

/// Adds every vreg in `vids` not in `excl` to live map `m`.
[[nodiscard]] AlVal xa_air_ra_ae_add_live_vids(auto vids, auto excl, auto m) {
  if (al_is_null(vids)) {
    return m;
  } else if (al_has(excl, al_head(vids))) {
    return xa_air_ra_ae_add_live_vids(al_tail(vids), excl, m);
  } else {
    return xa_air_ra_ae_add_live_vids(al_tail(vids), excl, al_put(m, al_head(vids), true));
  }
}

/// Adds edge-copy source vregs from `pairs` into live map `m`.
[[nodiscard]] AlVal xa_air_ra_ae_add_ec_pairs(auto pairs, auto m) {
  if (al_is_null(pairs)) {
    return m;
  } else {
    return xa_air_ra_ae_add_ec_pairs(al_tail(pairs), al_put(m, al_tail(al_head(pairs)), true));
  }
}

/// Adds outgoing edge-copy sources for edges targeting any block in `ps-m` into live map `m`.
[[nodiscard]] AlVal xa_air_ra_ae_add_ecs(auto ecs, auto ps_m, auto m) {
  if (al_is_null(ecs)) {
    return m;
  } else {
    const auto e = al_head(ecs);
    return xa_air_ra_ae_add_ecs(
      al_tail(ecs),
      ps_m,
      al_if(al_has(ps_m, al_nth(int64_t{0}, e)), [&]() { return xa_air_ra_ae_add_ec_pairs(al_nth(int64_t{1}, e), m); }, [&]() { return m; })
    );
  }
}

/// Builds the exact live-out map for successors `succs` (excluding each successor's formal block parameters).
[[nodiscard]] AlVal xa_air_ra_ae_succs_live_out(auto succs, auto blks, auto nblks, auto live_in, auto m) {
  if (al_is_null(succs)) {
    return m;
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < nblks) && (s < al_len(live_in))) {
      const auto lin = al_vec_ref(live_in, s);
      const auto pm = xa_air_ra_wl_set_loop(al_at_c<3>(al_vec_ref(blks, s)), AlMap{});
      return xa_air_ra_ae_succs_live_out(
        al_tail(succs),
        blks,
        nblks,
        live_in,
        xa_air_ra_ae_add_live_vids(lin, pm, m)
      );
    } else {
      return xa_air_ra_ae_succs_live_out(al_tail(succs), blks, nblks, live_in, m);
    }
  }
}

/// Backward live-set scan over `minsts[i..stop]` (from block end down to `stop = i_ae + 1`).
[[nodiscard]] AlVal xa_air_ra_ae_bwd_scan(auto minsts, auto i, auto stop, auto live) {
  if (i < stop) {
    return live;
  } else {
    const auto mi = al_vec_ref(minsts, i);
    [[maybe_unused]] const auto _x_th_1 = live;
    [[maybe_unused]] const auto _x_th_2 = xa_air_ra_chk_live_kill(al_at_c<2>(mi), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_ra_chk_live_gen(al_at_c<1>(mi), _x_th_2);
    return xa_air_ra_ae_bwd_scan(minsts, al_fx_sub(i, int64_t{1}), stop, _x_th_3);
  }
}

/// Exact locations of `val` vregs truly live across `h.arena.exit` at index `i-ae` in a block carrying abnormal catch
/// edges, excluding handlers that are no longer reachable from the block suffix `minsts[i-ae+1..n-1]`.
[[nodiscard]] AlVal xa_air_ra_ae_exact_live_locs(auto blks, auto bid, auto i_ae, auto live_in, auto cstk_in, auto loc_map, auto vrep_m) {
  const auto blk = al_vec_ref(blks, bid);
  const auto minsts = al_at_c<4>(blk);
  const auto n = al_len(minsts);
  const auto i0 = al_fx_add(i_ae, int64_t{1});
  const auto ps = xa_air_ra_ae_post_succs(blk, al_get(cstk_in, bid), i0);
  const auto ps_m = xa_air_ra_wl_set_loop(ps, AlMap{});
  const auto lo0 = xa_air_ra_ae_succs_live_out(ps, blks, al_len(blks), live_in, AlMap{});
  const auto lo1 = xa_air_ra_ae_add_ecs(al_at_c<6>(blk), ps_m, lo0);
  const auto live_after = xa_air_ra_ae_bwd_scan(minsts, al_fx_sub(n, int64_t{1}), i0, lo1);
  const auto dset = al_if(((i_ae >= int64_t{0}) && (i_ae < n)), [&]() { return xa_air_ra_chk_live_gen(al_at_c<2>(al_vec_ref(minsts, i_ae)), AlMap{}); }, [&]() { return AlMap{}; });
  return xa_air_ra_chk_ae_live_locs(al_map_keys(live_after), dset, loc_map, vrep_m, AlMap{});
}

/// True when any `h.arena.exit` in `ae-list` resides in a block carrying abnormal catch edges (slot 9 present).
[[nodiscard]] AlVal xa_air_ra_ae_any_abn_p(auto ae_list, auto blks, auto ord_rem, auto blk_spans) {
  if (al_is_null(ae_list)) {
    return nullptr;
  } else {
    const auto ord1 = xa_air_ra_find_pos_blk_rest(ord_rem, blk_spans, al_nth(int64_t{0}, al_head(ae_list)));
    if (al_is_null(ord1)) {
      return xa_air_ra_ae_any_abn_p(al_tail(ae_list), blks, ord_rem, blk_spans);
    } else if (al_truthy(xa_air_ra_mblk_has_norm_succs_p(al_vec_ref(blks, al_head(ord1))))) {
      return true;
    } else {
      return xa_air_ra_ae_any_abn_p(al_tail(ae_list), blks, ord1, blk_spans);
    }
  }
}

/// Builds the full-allocator scrub plan when at least one `h.arena.exit` shares a block with abnormal catch edges,
/// using exact post-exit suffix liveness there so dead arena-born roots are scrubbed after an earlier `h.catch.exit`.
[[nodiscard]] AlVal xa_air_ra_build_scrub_plan_abn(auto ae_list, auto blks, auto ord_rem, auto blk_spans, auto ivs, auto loc_map, auto target, auto live_in, auto cstk_in, auto vrep_m, auto acc) {
  if (al_is_null(ae_list)) {
    return al_reverse(acc);
  } else {
    const auto ae = al_head(ae_list);
    const auto ae_pos = al_nth(int64_t{0}, ae);
    const auto res_vids = al_nth(int64_t{1}, ae);
    const auto closing_rid = al_nth(int64_t{2}, ae);
    const auto ord1 = xa_air_ra_find_pos_blk_rest(ord_rem, blk_spans, ae_pos);
    const auto ae_bid = al_if(al_is_null(ord1), [&]() { return nullptr; }, [&]() { return al_head(ord1); });
    const auto live_locs = [&]() -> AlVal {
      if ((!al_is_null(ae_bid)) &&
        al_truthy(xa_air_ra_mblk_has_norm_succs_p(al_vec_ref(blks, ae_bid)))) {
        return xa_air_ra_ae_exact_live_locs(
          blks,
          ae_bid,
          al_fx_sub(al_fx_div(al_fx_sub(ae_pos, al_head(al_get(blk_spans, ae_bid))), int64_t{2}), int64_t{1}),
          live_in,
          cstk_in,
          loc_map,
          vrep_m
        );
      } else {
        return xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, AlMap{});
      }
    }();
    const auto scrub_locs = xa_air_ra_scrub_locs_for_ae(
      ivs,
      closing_rid,
      res_vids,
      live_locs,
      loc_map,
      target,
      AlMap{},
      nullptr
    );
    return xa_air_ra_build_scrub_plan_abn(
      al_tail(ae_list),
      blks,
      al_if(al_is_null(ord1), [&]() { return ord_rem; }, [&]() { return ord1; }),
      blk_spans,
      ivs,
      loc_map,
      target,
      live_in,
      cstk_in,
      vrep_m,
      al_cons(al_list(ae_pos, scrub_locs), acc)
    );
  }
}

/// One exact forward liveness pass for ALL candidates `cands` (vid -> t) of the arena exit at `ae-pos` in block `ae-bid`:
/// scans the rest of the exit block from the instruction after the exit, then the reachable CFG (filtering abnormal
/// catch edges that are no longer reachable from the block suffix). Returns `(vec live steps)`, or nil on budget exhaust.
[[nodiscard]] AlVal xa_air_ra_ae_live_pass(auto blks, auto ae_bid, auto ae_bs, auto ae_pos, auto cands, auto cstk_in, auto steps, auto budget) {
  const auto blk = al_vec_ref(blks, ae_bid);
  const auto minsts = al_at_c<4>(blk);
  const auto n = al_len(minsts);
  const auto i0 = al_fx_div(al_fx_sub(ae_pos, ae_bs), int64_t{2});
  const auto sc = xa_air_ra_ae_mscan(
    minsts,
    al_if((i0 < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return i0; }),
    n,
    cands,
    AlMap{},
    al_fx_add(steps, int64_t{1})
  );
  const auto ec = xa_air_ra_ae_mark_ecs(al_at_c<6>(blk), al_at_c<0>(sc), al_at_c<1>(sc));
  const auto pend = al_at_c<0>(ec);
  if (al_len(pend) == int64_t{0}) {
    return std::vector<AlVal>{al_at_c<1>(ec), al_at_c<2>(sc)};
  } else {
    const auto ps = al_if(al_truthy(xa_air_ra_mblk_has_norm_succs_p(blk)), [&]() { return xa_air_ra_ae_post_succs(blk, al_get(cstk_in, ae_bid), i0); }, [&]() { return al_at_c<5>(blk); });
    if (al_is_null(ps)) {
      return std::vector<AlVal>{al_at_c<1>(ec), al_at_c<2>(sc)};
    } else {
      return xa_air_ra_ae_pass_loop(
        blks,
        xa_air_ra_ae_push_succs(ps, pend, nullptr),
        AlMap{},
        al_at_c<1>(ec),
        al_len(cands),
        al_at_c<2>(sc),
        budget
      );
    }
  }
}

/// Collects the `val` vregs whose linear span crosses `ae-pos` as `(vec cands vid->loc)` liveness candidates.
[[nodiscard]] AlVal xa_air_ra_ae_span_cands(auto ivs, auto ae_pos, auto loc_map, auto cands, auto locs) {
  if (al_is_null(ivs)) {
    return std::vector<AlVal>{cands, locs};
  } else {
    const auto iv = al_head(ivs);
    const auto vid = al_at_c<0>(iv);
    const auto s = al_at_c<2>(iv);
    const auto loc = al_get(loc_map, vid);
    if ((s >= int64_t{0}) &&
      (s < ae_pos) &&
      al_eq(xa_air_ra_rep_kind(al_at_c<1>(iv)), al_sym("val")) &&
      (!al_is_null(loc)) &&
      al_truthy(xa_air_ra_ranges_across_p(xa_air_ra_iv_ranges(iv), ae_pos))) {
      return xa_air_ra_ae_span_cands(
        al_tail(ivs),
        ae_pos,
        loc_map,
        al_put(cands, vid, true),
        al_put(locs, vid, loc)
      );
    } else {
      return xa_air_ra_ae_span_cands(al_tail(ivs), ae_pos, loc_map, cands, locs);
    }
  }
}

/// Maps the live candidate vids `ks` to the set of their locations.
[[nodiscard]] AlVal xa_air_ra_ae_live_locs(auto ks, auto locs, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_ra_ae_live_locs(al_tail(ks), locs, al_put(acc, al_get(locs, al_head(ks)), true));
  }
}

/// Total MIR instruction count of `blks[i..n-1]`, sizing the fast scrub-plan step budget.
[[nodiscard]] AlVal xa_air_ra_ae_count_insts(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_ra_ae_count_insts(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(acc, al_fx_add(int64_t{1}, al_len(al_at_c<4>(al_vec_ref(blks, i)))))
    );
  }
}

/// Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with exact forward liveness and catch-stack-aware
/// abnormal edge filtering (`cstk-in`), sharing one O(N) step budget across all exits.
[[nodiscard]] AlVal xa_air_ra_build_scrub_plan_fast_cs(auto ae_list, auto blks, auto ord_rem, auto blk_spans, auto ivs, auto loc_map, auto target, auto cstk_in, auto steps, auto budget, auto acc) {
  if (al_is_null(ae_list)) {
    return al_reverse(acc);
  } else {
    const auto ae = al_head(ae_list);
    const auto ae_pos = al_nth(int64_t{0}, ae);
    const auto res_vids = al_nth(int64_t{1}, ae);
    const auto closing_rid = al_nth(int64_t{2}, ae);
    const auto ord1 = xa_air_ra_find_pos_blk_rest(ord_rem, blk_spans, ae_pos);
    const auto ae_bid = al_if(al_is_null(ord1), [&]() { return nullptr; }, [&]() { return al_head(ord1); });
    const auto cl = xa_air_ra_ae_span_cands(ivs, ae_pos, loc_map, AlMap{}, AlMap{});
    const auto cands = al_at_c<0>(cl);
    const auto pass = [&]() -> AlVal {
      if (al_is_null(ae_bid) || (steps > budget) || (al_len(cands) == int64_t{0})) {
        return nullptr;
      } else {
        return xa_air_ra_ae_live_pass(
          blks,
          ae_bid,
          al_head(al_get(blk_spans, ae_bid)),
          ae_pos,
          cands,
          cstk_in,
          steps,
          budget
        );
      }
    }();
    const auto live_locs = [&]() -> AlVal {
      if (!al_is_null(pass)) {
        return xa_air_ra_ae_live_locs(al_map_keys(al_at_c<0>(pass)), al_at_c<1>(cl), AlMap{});
      } else if (al_len(cands) == int64_t{0}) {
        return AlMap{};
      } else {
        return xa_air_ra_live_across_ae_locs(ivs, ae_pos, loc_map, AlMap{});
      }
    }();
    const auto steps1 = [&]() -> AlVal {
      if (!al_is_null(pass)) {
        return al_at_c<1>(pass);
      } else if (al_is_null(ae_bid) || (al_len(cands) == int64_t{0})) {
        return steps;
      } else {
        return al_fx_add(budget, int64_t{1});
      }
    }();
    const auto scrub_locs = xa_air_ra_scrub_locs_for_ae(
      ivs,
      closing_rid,
      res_vids,
      live_locs,
      loc_map,
      target,
      AlMap{},
      nullptr
    );
    return xa_air_ra_build_scrub_plan_fast_cs(
      al_tail(ae_list),
      blks,
      al_if(al_is_null(ord1), [&]() { return ord_rem; }, [&]() { return ord1; }),
      blk_spans,
      ivs,
      loc_map,
      target,
      cstk_in,
      steps1,
      budget,
      al_cons(al_list(ae_pos, scrub_locs), acc)
    );
  }
}

/// Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with one exact forward liveness pass per arena exit,
/// so cold/catch siblings laid out after an exit never suppress its scrubs. All passes share one step budget linear in the
/// function size (keeping the fallback allocator strictly O(N)); exits left once it runs out use the linear-span check.
[[nodiscard]] AlVal xa_air_ra_build_scrub_plan_fast(auto ae_list, auto blks, auto ord_rem, auto blk_spans, auto ivs, auto loc_map, auto target, auto steps, auto budget, auto acc) {
  return xa_air_ra_build_scrub_plan_fast_cs(
    ae_list,
    blks,
    ord_rem,
    blk_spans,
    ivs,
    loc_map,
    target,
    AlMap{},
    steps,
    budget,
    acc
  );
}

/// Resolve edge-copies on all blocks using loc-map, tagging SIMD slots for class-safe cycle breaking
/// Re-tags raw stack slots belonging to `simd` vregs as `simd-slot` so parallel-copy resolution uses 16-byte temps.
[[nodiscard]] AlVal xa_air_ra_parcopy_tag_loc(auto vid, auto loc, auto vrep_m) {
  if (al_truthy(xa_air_ra_raw_slot_p(loc)) && (!al_is_null(vrep_m))) {
    const auto rep = xa_air_ra_vrep_get(vrep_m, vid);
    if ((!al_is_null(rep)) && al_equal(rep, "simd")) {
      return al_list(al_sym("simd-slot"), al_nth(int64_t{1}, loc));
    } else {
      return loc;
    }
  } else {
    return loc;
  }
}

/// Maps `(dst-vid . src-vid)` edge-copy pairs into allocated physical locations with SIMD slot tagging.
[[nodiscard]] AlVal xa_air_ra_map_ec_pairs(auto pairs, auto loc_map, auto vrep_m, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pairs);
    const auto dvid = al_head(p);
    const auto svid = al_tail(p);
    const auto dloc = al_get(loc_map, dvid);
    const auto sloc = al_get(loc_map, svid);
    if ((!al_is_null(dloc)) && (!al_is_null(sloc))) {
      return xa_air_ra_map_ec_pairs(
        al_tail(pairs),
        loc_map,
        vrep_m,
        al_cons(al_cons(xa_air_ra_parcopy_tag_loc(dvid, dloc, vrep_m), xa_air_ra_parcopy_tag_loc(svid, sloc, vrep_m)), acc)
      );
    } else {
      return xa_air_ra_map_ec_pairs(al_tail(pairs), loc_map, vrep_m, acc);
    }
  }
}

/// Resolves every outgoing SSA edge-copy list of one block into sequentialized move lists.
[[nodiscard]] AlVal xa_air_ra_resolve_blk_ecs(auto ecs, auto bid, auto loc_map, auto vrep_m, auto tmp_reg, auto acc) {
  if (al_is_null(ecs)) {
    return acc;
  } else {
    const auto e = al_head(ecs);
    const auto sbid = al_nth(int64_t{0}, e);
    const auto loc_pairs = xa_air_ra_map_ec_pairs(al_nth(int64_t{1}, e), loc_map, vrep_m, nullptr);
    const auto movs = xa_air_ra_resolve_parcopy(loc_pairs, tmp_reg);
    return xa_air_ra_resolve_blk_ecs(
      al_tail(ecs),
      bid,
      loc_map,
      vrep_m,
      tmp_reg,
      al_cons(al_list(bid, sbid, movs), acc)
    );
  }
}

/// Resolves all CFG edge-copies across the function in RPO order using the target's reserved temp register.
[[nodiscard]] AlVal xa_air_ra_resolve_all_parcopies(auto ord, auto blks, auto loc_map, auto vrep_m, auto tmp_reg, auto acc) {
  if (al_is_null(ord)) {
    return al_reverse(acc);
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    const auto acc1 = xa_air_ra_resolve_blk_ecs(al_at_c<6>(blk), bid, loc_map, vrep_m, tmp_reg, acc);
    return xa_air_ra_resolve_all_parcopies(al_tail(ord), blks, loc_map, vrep_m, tmp_reg, acc1);
  }
}

/// Shifts every `gc-slot` index in `loc-map` up by `k` to make room for saved-root GC slots.
[[nodiscard]] AlVal xa_air_ra_offset_gc_loc_only(auto vregs, auto i, auto n, auto k, auto loc_map) {
  if (i >= n) {
    return loc_map;
  } else {
    const auto vid = al_at_c<0>(al_vec_ref(vregs, i));
    const auto loc = al_get(loc_map, vid);
    if (al_truthy(xa_air_ra_gc_slot_p(loc))) {
      return xa_air_ra_offset_gc_loc_only(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        k,
        al_put(loc_map, vid, al_list(al_sym("gc-slot"), al_fx_add(k, al_nth(int64_t{1}, loc))))
      );
    } else {
      return xa_air_ra_offset_gc_loc_only(vregs, al_fx_add(i, int64_t{1}), n, k, loc_map);
    }
  }
}

/// Builds a sparse vreg-ID map containing only `"simd"` entries for fast edge-copy slot tagging.
[[nodiscard]] AlVal xa_air_ra_build_simd_vrep_map(auto vregs, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto rep = al_at_c<2>(vr);
    if (al_equal(rep, "simd")) {
      return xa_air_ra_build_simd_vrep_map(
        vregs,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(m, al_at_c<0>(vr), rep)
      );
    } else {
      return xa_air_ra_build_simd_vrep_map(vregs, al_fx_add(i, int64_t{1}), n, m);
    }
  }
}

/// Returns true if any block in `ord` carries parallel edge copies requiring resolution.
[[nodiscard]] AlVal xa_air_ra_has_any_ecs_p(auto ord, auto blks) {
  if (al_is_null(ord)) {
    return nullptr;
  } else if (!(al_is_null(al_at_c<6>(al_vec_ref(blks, al_head(ord)))))) {
    return true;
  } else {
    return xa_air_ra_has_any_ecs_p(al_tail(ord), blks);
  }
}

/// Indexes each vreg ID to its normalized rep string for SIMD slot tagging during edge-copy resolution.
[[nodiscard]] AlVal xa_air_ra_build_vrep_map(auto vregs, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto vr = al_vec_ref(vregs, i);
    return xa_air_ra_build_vrep_map(
      vregs,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(m, al_at_c<0>(vr), al_at_c<2>(vr))
    );
  }
}

/// Cold-safepoint positions strictly inside the linear span (s, e), for span-only (fast allocator) intervals.
[[nodiscard]] AlVal xa_air_ra_span_csps_loop(auto v, auto k, auto e, auto acc) {
  if ((k >= al_len(v)) || (al_vec_ref(v, k) >= e)) {
    return al_reverse(acc);
  } else {
    return xa_air_ra_span_csps_loop(v, al_fx_add(k, int64_t{1}), e, al_cons(al_vec_ref(v, k), acc));
  }
}

/// Cold-safepoint positions an interval with only a linear span (s, e) may be live across.
[[nodiscard]] AlVal xa_air_ra_span_csps(auto csp_v, auto s, auto e) {
  if (s < int64_t{0}) {
    return nullptr;
  } else {
    return xa_air_ra_span_csps_loop(
      csp_v,
      xa_air_ra_vec_first_gt(csp_v, s, int64_t{0}, al_len(csp_v)),
      e,
      nullptr
    );
  }
}

/// Adds save entry `ent` under every cold-safepoint position of `ps` (`csp-m`: the cold-safepoint position set, or nil
/// when every position of `ps` is known to be one).
[[nodiscard]] AlVal xa_air_ra_save_add(auto ps, auto csp_m, auto ent, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else if (al_is_null(csp_m) || al_has(csp_m, al_head(ps))) {
    return xa_air_ra_save_add(
      al_tail(ps),
      csp_m,
      ent,
      al_put(m, al_head(ps), al_cons(ent, al_get(m, al_head(ps))))
    );
  } else {
    return xa_air_ra_save_add(al_tail(ps), csp_m, ent, m);
  }
}

/// Groups the intervals held in caller-saved registers (scratch or FP class) by the cold-safepoint positions they are
/// live across (hole-aware crossed positions, else the linear span, kept only inside a live range so a register shared
/// through lifetime holes is saved for the one vreg it holds there): `pos -> ((vid loc rk) ...)`. Span and compact
/// (`csp`) records draw their positions from `csp-v` itself; only an explicit crossed-position list needs the position
/// set `csp-m` of `csps`, built on first use (nil until then).
[[nodiscard]] AlVal xa_air_ra_save_group(auto ivs, auto csps, auto csp_m, auto csp_v, auto loc_map, auto target, auto m) {
  if (al_is_null(ivs)) {
    return m;
  } else {
    const auto iv = al_head(ivs);
    const auto xp0 = xa_air_ra_iv_xp(iv);
    const auto xp = al_if(al_eq(xp0, al_sym("crossed")), [&]() { return nullptr; }, [&]() { return xp0; });
    const auto vid = al_at_c<0>(iv);
    const auto loc = al_if(al_is_null(xp), [&]() { return nullptr; }, [&]() { return al_get(loc_map, vid); });
    if (al_is_str(loc) &&
      (al_truthy(xa_air_ra_tgt_is_scratch_p(target, loc)) ||
        al_truthy(xa_air_ra_tgt_is_fp_p(target, loc)))) {
      const auto list_p = ((!(al_eq(xp, al_sym("span")))) && (!(al_eq(xp, al_sym("csp")))));
      const auto cm = al_if((al_truthy(list_p) && al_is_null(csp_m)), [&]() { return xa_air_ra_wl_set_loop(csps, AlMap{}); }, [&]() { return csp_m; });
      return xa_air_ra_save_group(
        al_tail(ivs),
        csps,
        cm,
        csp_v,
        loc_map,
        target,
        xa_air_ra_save_add(
          xa_air_ra_ranges_keep_across(
            [&]() -> AlVal {
              if (al_eq(xp, al_sym("span"))) {
                return xa_air_ra_span_csps(csp_v, al_at_c<2>(iv), al_at_c<3>(iv));
              } else if (al_eq(xp, al_sym("csp"))) {
                return xa_air_ra_xq_csps(xa_air_ra_iv_ranges(iv), csp_v, nullptr);
              } else {
                return xp;
              }
            }(),
            xa_air_ra_iv_ranges(iv),
            nullptr
          ),
          al_if(al_truthy(list_p), [&]() { return cm; }, [&]() { return nullptr; }),
          al_list(vid, loc, xa_air_ra_rep_kind(al_at_c<1>(iv))),
          m
        )
      );
    } else {
      return xa_air_ra_save_group(al_tail(ivs), csps, csp_m, csp_v, loc_map, target, m);
    }
  }
}

/// The positions of ascending `ps` lying strictly inside some range of `rs`, in order.
[[nodiscard]] AlVal xa_air_ra_ranges_keep_across(auto ps, auto rs, auto acc) {
  if (al_is_null(ps) || al_is_null(rs)) {
    return al_reverse(acc);
  } else if (al_tail(al_head(rs)) <= al_head(ps)) {
    return xa_air_ra_ranges_keep_across(ps, al_tail(rs), acc);
  } else if (al_head(al_head(rs)) >= al_head(ps)) {
    return xa_air_ra_ranges_keep_across(al_tail(ps), rs, acc);
  } else {
    return xa_air_ra_ranges_keep_across(al_tail(ps), rs, al_cons(al_head(ps), acc));
  }
}

/// Assigns one position's save slots: `val` entries take GC save slots gc-base.., other scalars raw save slots
/// raw-base..; returns `(pairs kv kr)` with pairs `((loc save-loc rk) ...)`. A SIMD entry fails closed (SIMD values
/// never stay in registers across a cold safepoint).
[[nodiscard]] AlVal xa_air_ra_save_assign(auto ents, auto counted_p, auto gc_base, auto raw_base, auto kv, auto kr, auto acc) {
  if (al_is_null(ents)) {
    return al_list(al_reverse(acc), kv, kr);
  } else {
    const auto ent = al_head(ents);
    const auto loc = al_nth(int64_t{1}, ent);
    const auto rk = al_nth(int64_t{2}, ent);
    if (al_eq(rk, al_sym("val")) && al_truthy(counted_p)) {
      return xa_air_ra_save_assign(
        al_tail(ents),
        counted_p,
        gc_base,
        raw_base,
        al_fx_add(kv, int64_t{1}),
        kr,
        al_cons(al_list(loc, al_list(al_sym("gc-slot"), al_fx_add(gc_base, kv)), rk), acc)
      );
    } else if (al_eq(rk, al_sym("simd"))) {
      throw std::runtime_error(al_str(al_cat("air-ra: SIMD register live across a cold safepoint: ", loc)));
    } else {
      return xa_air_ra_save_assign(
        al_tail(ents),
        counted_p,
        gc_base,
        raw_base,
        kv,
        al_fx_add(kr, int64_t{1}),
        al_cons(al_list(loc, al_list(al_sym("raw-slot"), al_fx_add(raw_base, kr)), rk), acc)
      );
    }
  }
}

/// Builds the save plan over ascending cold-safepoint positions: `(plan k-gc k-raw)` with plan
/// `((pos (loc save-loc rk) ...) ...)` and the save slot counts (maximum over positions; slots are shared).
[[nodiscard]] AlVal xa_air_ra_save_plan_loop(auto poss, auto grp, auto counted_p, auto gc_base, auto raw_base, auto kg, auto kr, auto acc) {
  if (al_is_null(poss)) {
    return al_list(al_reverse(acc), kg, kr);
  } else {
    const auto ents = al_get(grp, al_head(poss));
    if (al_is_null(ents)) {
      return xa_air_ra_save_plan_loop(al_tail(poss), grp, counted_p, gc_base, raw_base, kg, kr, acc);
    } else {
      const auto r = xa_air_ra_save_assign(
        al_reverse(ents),
        counted_p,
        gc_base,
        raw_base,
        int64_t{0},
        int64_t{0},
        nullptr
      );
      return xa_air_ra_save_plan_loop(
        al_tail(poss),
        grp,
        counted_p,
        gc_base,
        raw_base,
        xa_air_ra_max2(kg, al_nth(int64_t{1}, r)),
        xa_air_ra_max2(kr, al_nth(int64_t{2}, r)),
        al_cons(al_cons(al_head(poss), al_nth(int64_t{0}, r)), acc)
      );
    }
  }
}

/// Save plan of a finished allocation (`(plan k-gc k-raw)`, all empty without cold safepoints); `gc-base` is the
/// first free final GC slot index (after saved roots and GC spill slots), `raw-base` the first free raw slot.
[[nodiscard]] AlVal xa_air_ra_build_save_plan(auto csps, auto ivs, auto loc_map, auto target, auto counted_p, auto gc_base, auto raw_base) {
  if (al_is_null(csps)) {
    return al_list(nullptr, int64_t{0}, int64_t{0});
  } else {
    const auto grp = xa_air_ra_save_group(
      ivs,
      csps,
      nullptr,
      xa_air_list_to_vec(csps),
      loc_map,
      target,
      AlMap{}
    );
    if (al_len(grp) == int64_t{0}) {
      return al_list(nullptr, int64_t{0}, int64_t{0});
    } else {
      return xa_air_ra_save_plan_loop(
        csps,
        grp,
        counted_p,
        gc_base,
        raw_base,
        int64_t{0},
        int64_t{0},
        nullptr
      );
    }
  }
}

/// Callee-saved registers of `regs` (canonical order kept) set in the linear scan's used-register mask.
[[nodiscard]] AlVal xa_air_ra_filter_mask_used(auto regs, auto idx_m, auto mask, auto acc) {
  if (al_is_null(regs)) {
    return al_reverse(acc);
  } else {
    const auto i = al_get(idx_m, al_head(regs));
    return xa_air_ra_filter_mask_used(
      al_tail(regs),
      idx_m,
      mask,
      al_if(((!al_is_null(i)) && (!((mask & al_shl(int64_t{1}, i)) == int64_t{0}))), [&]() { return al_cons(al_head(regs), acc); }, [&]() { return acc; })
    );
  }
}

/// Computes final GC/raw frame layout, shifts GC slots past saved roots, lowers constraints, and builds scrub/parcopy plans.
[[nodiscard]] AlVal xa_air_ra_finalize_frame_and_res_opts(auto mode, auto mfn, auto target, auto order, auto ivinfo, auto ivs, auto loc_map, auto gc_next, auto raw_next, auto raw_sizes, auto skip_parcopy_p, auto need_moves_p) {
  return xa_air_ra_finalize_frame_and_res_used(
    mode,
    mfn,
    target,
    order,
    ivinfo,
    ivs,
    loc_map,
    gc_next,
    raw_next,
    raw_sizes,
    skip_parcopy_p,
    need_moves_p,
    nullptr
  );
}

/// xa-air-ra-finalize-frame-and-res-opts with the linear scan's used-register mask `used-mask` (nil: derive the used
/// registers from `loc-map`).
[[nodiscard]] AlVal xa_air_ra_finalize_frame_and_res_used(auto mode, auto mfn, auto target, auto order, auto ivinfo, auto ivs, auto loc_map, auto gc_next, auto raw_next, auto raw_sizes, auto skip_parcopy_p, auto need_moves_p, auto used_mask) {
  return xa_air_ra_finalize_frame_and_res_live(
    mode,
    mfn,
    target,
    order,
    ivinfo,
    ivs,
    loc_map,
    gc_next,
    raw_next,
    raw_sizes,
    skip_parcopy_p,
    need_moves_p,
    used_mask,
    nullptr
  );
}

/// Frame finalizer with optional `live-in` table for exact post-`h.arena.exit` scrubbing in catch-bearing blocks.
[[nodiscard]] AlVal xa_air_ra_finalize_frame_and_res_live(auto mode, auto mfn, auto target, auto order, auto ivinfo, auto ivs, auto loc_map, auto gc_next, auto raw_next, auto raw_sizes, auto skip_parcopy_p, auto need_moves_p, auto used_mask, auto live_in) {
  const auto vregs = al_at_c<2>(mfn);
  const auto nv = al_len(vregs);
  const auto blks = al_at_c<3>(mfn);
  const auto has_catch = (!al_is_null(al_at_c<5>(mfn)));
  const auto has_sp = al_or(
    (!al_is_null(al_at_c<4>(mfn))),
    [&]() -> AlVal {
      return al_or(
        (!al_is_null(xa_air_ra_ivinfo_safepoints(ivinfo))),
        [&]() -> AlVal {
          return al_or(has_catch, [&]() -> AlVal { return (gc_next > int64_t{0}); });
        }
      );
    }
  );
  const auto used_m = [&]() -> AlVal {
    if (al_truthy(has_catch) || al_is_int(used_mask)) {
      return nullptr;
    } else {
      return xa_air_ra_collect_used_regs_map(
        vregs,
        int64_t{0},
        nv,
        al_narrow<AlMap>(loc_map),
        AlMap{}
      );
    }
  }();
  const auto idx_m = xa_air_ra_tgt_reg_idx_map(target);
  const auto saved_root_names = [&]() -> AlVal {
    if (al_truthy(has_catch)) {
      return xa_air_ra_tgt_root(target);
    } else if (al_is_int(used_mask)) {
      return xa_air_ra_filter_mask_used(xa_air_ra_tgt_root(target), idx_m, used_mask, nullptr);
    } else {
      return xa_air_ra_filter_ordered_used(xa_air_ra_tgt_root(target), used_m, nullptr);
    }
  }();
  const auto saved_rawsave = [&]() -> AlVal {
    if (al_truthy(has_catch)) {
      return xa_air_ra_tgt_rawsave(target);
    } else if (al_is_int(used_mask)) {
      return xa_air_ra_filter_mask_used(xa_air_ra_tgt_rawsave(target), idx_m, used_mask, nullptr);
    } else {
      return xa_air_ra_filter_ordered_used(xa_air_ra_tgt_rawsave(target), used_m, nullptr);
    }
  }();
  const auto saved_fpsave = [&]() -> AlVal {
    if (al_truthy(has_catch)) {
      return xa_air_ra_tgt_fpsave(target);
    } else if (al_is_int(used_mask)) {
      return xa_air_ra_filter_mask_used(xa_air_ra_tgt_fpsave(target), idx_m, used_mask, nullptr);
    } else {
      return xa_air_ra_filter_ordered_used(xa_air_ra_tgt_fpsave(target), used_m, nullptr);
    }
  }();
  const auto k_roots = xa_list_len(saved_root_names);
  const auto counted_p = (!al_is_null(has_sp));
  const auto k_shift = al_if(al_truthy(counted_p), [&]() { return k_roots; }, [&]() { return int64_t{0}; });
  const auto splan = xa_air_ra_build_save_plan(
    xa_air_ra_ivinfo_csps(ivinfo),
    ivs,
    loc_map,
    target,
    counted_p,
    al_fx_add(k_shift, gc_next),
    raw_next
  );
  [[maybe_unused]] const auto _splan_ok = [&]() -> AlVal {
    if ((!al_truthy(counted_p)) && (al_nth(int64_t{1}, splan) > int64_t{0})) {
      throw std::runtime_error(al_str("air-ra: cold-safepoint GC save slots need a counted frame"));
    } else {
      return nullptr;
    }
  }();
  const auto gc_next_s = al_fx_add(gc_next, al_nth(int64_t{1}, splan));
  const auto raw_next_s = al_fx_add(raw_next, al_nth(int64_t{2}, splan));
  const auto loc_pair = al_if(al_truthy(need_moves_p), [&]() { return xa_air_ra_offset_gc_loc_map(vregs, int64_t{0}, nv, k_shift, loc_map, {}, nullptr); }, [&]() { return al_cons(al_if(((k_shift > int64_t{0}) && (gc_next > int64_t{0})), [&]() { return xa_air_ra_offset_gc_loc_only(vregs, int64_t{0}, nv, k_shift, loc_map); }, [&]() { return loc_map; }), nullptr); });
  const auto final_loc_map = al_head(loc_pair);
  const auto final_loc_vec = al_tail(loc_pair);
  const auto align = xa_air_ra_tgt_stack_align(target);
  const auto n_gc_raw = al_if(al_truthy(counted_p), [&]() { return al_fx_add(k_roots, gc_next_s); }, [&]() { return int64_t{0}; });
  const auto n_gc_slots = [&]() -> AlVal {
    if (al_truthy(counted_p) &&
      (align == int64_t{16}) &&
      (al_mod(al_fx_add(int64_t{1}, n_gc_raw), int64_t{2}) == int64_t{1})) {
      return al_fx_add(n_gc_raw, int64_t{1});
    } else {
      return n_gc_raw;
    }
  }();
  const auto saved_roots = al_if(al_truthy(counted_p), [&]() { return xa_air_ra_mk_saved_root_slots(saved_root_names, int64_t{0}, nullptr); }, [&]() { return saved_root_names; });
  const auto rlay = xa_air_ra_raw_layout_stats(int64_t{0}, raw_next_s, raw_sizes, int64_t{0}, int64_t{0});
  const auto n16 = al_head(rlay);
  const auto n8 = al_tail(rlay);
  const auto eff_align = al_if((n16 > int64_t{0}), [&]() { return xa_air_ra_max2(int64_t{16}, align); }, [&]() { return align; });
  const auto spill_raw_bytes = al_fx_add(al_fx_mul(int64_t{16}, n16), al_fx_mul(int64_t{8}, n8));
  const auto save_raw_bytes = al_fx_mul(int64_t{8}, al_fx_add(al_if(al_truthy(counted_p), [&]() { return int64_t{0}; }, [&]() { return k_roots; }), al_fx_add(xa_list_len(saved_rawsave), xa_list_len(saved_fpsave))));
  const auto raw_bytes = xa_air_ra_align_up(al_fx_add(spill_raw_bytes, save_raw_bytes), eff_align);
  const auto hdr_gc_bytes = al_if(al_truthy(counted_p), [&]() { return al_fx_mul(int64_t{8}, al_fx_add(int64_t{1}, n_gc_slots)); }, [&]() { return int64_t{0}; });
  const auto total_frame_bytes = xa_air_ra_align_up(al_fx_add(hdr_gc_bytes, raw_bytes), eff_align);
  const auto flag_ranges = xa_air_ra_ivinfo_flag_ranges(ivinfo);
  const auto blk_spans = xa_air_ra_ivinfo_blk_spans(ivinfo);
  const auto moves = [&]() -> AlVal {
    if (al_truthy(need_moves_p)) {
      return xa_air_ra_lower_constraints_blks(
        blks,
        order,
        blk_spans,
        final_loc_map,
        flag_ranges,
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto ae_list = xa_air_ra_ivinfo_arena_exits(ivinfo);
  const auto scrub_plan = [&]() -> AlVal {
    if (al_is_null(ae_list)) {
      return nullptr;
    } else if (al_eq(mode, al_sym("fast"))) {
      const auto cstk_in = al_if(al_truthy(xa_air_ra_ae_any_abn_p(ae_list, blks, order, blk_spans)), [&]() { return al_nth(int64_t{3}, xa_air_ra_arena_cfg_probe(blks)); }, [&]() { return AlMap{}; });
      return xa_air_ra_build_scrub_plan_fast_cs(
        ae_list,
        blks,
        order,
        blk_spans,
        ivs,
        final_loc_map,
        target,
        cstk_in,
        int64_t{0},
        al_fx_add(int64_t{4096}, al_fx_mul(int64_t{64}, xa_air_ra_ae_count_insts(blks, int64_t{0}, al_len(blks), int64_t{0}))),
        nullptr
      );
    } else if ((!al_is_null(live_in)) &&
      al_truthy(xa_air_ra_ae_any_abn_p(ae_list, blks, order, blk_spans))) {
      return xa_air_ra_build_scrub_plan_abn(
        ae_list,
        blks,
        order,
        blk_spans,
        ivs,
        final_loc_map,
        target,
        live_in,
        al_nth(int64_t{3}, xa_air_ra_arena_cfg_probe(blks)),
        xa_air_ra_build_vrep_map(vregs, int64_t{0}, nv, AlMap{}),
        nullptr
      );
    } else {
      return xa_air_ra_build_scrub_plan(ae_list, ivs, final_loc_map, target, nullptr);
    }
  }();
  const auto parcopies = [&]() -> AlVal {
    if (al_truthy(skip_parcopy_p) || (!(al_truthy(xa_air_ra_has_any_ecs_p(order, blks))))) {
      return nullptr;
    } else {
      const auto resv = xa_air_ra_tgt_reserved(target);
      const auto tmp_reg = al_if(al_is_null(resv), [&]() { return "r11"; }, [&]() { return al_head(resv); });
      const auto vrep_m = xa_air_ra_build_simd_vrep_map(vregs, int64_t{0}, nv, AlMap{});
      return xa_air_ra_resolve_all_parcopies(order, blks, final_loc_map, vrep_m, tmp_reg, nullptr);
    }
  }();
  return std::vector<AlVal>{
    al_sym("ra-result"),
    mode,
    xa_air_ra_tgt_name(target),
    final_loc_map,
    final_loc_vec,
    counted_p,
    n_gc_slots,
    saved_roots,
    saved_rawsave,
    saved_fpsave,
    raw_bytes,
    total_frame_bytes,
    scrub_plan,
    parcopies,
    moves,
    order,
    ivinfo,
    al_nth(int64_t{0}, splan),
  };
}

/// Accumulates 16-byte-aligned stack offsets for constant-sized `l.alloca` instructions in one AIR block.
[[nodiscard]] AlVal xa_air_ra_scan_allocas_insts(auto insts, auto i, auto n, auto tot, auto offs_m) {
  if (i >= n) {
    return al_cons(tot, offs_m);
  } else {
    const auto inst = xa_air_v_inst_at(insts, i);
    const auto opstr = al_str(xa_air_inst_op(inst));
    if (al_equal(opstr, "l.alloca")) {
      const auto dsts = xa_air_inst_dsts(inst);
      const auto args = xa_air_inst_args(inst);
      const auto d0 = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
      const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      const auto sz = al_if(((!al_is_null(a0)) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))), [&]() { return xa_air_v_op_arg1(a0); }, [&]() { return int64_t{0}; });
      const auto asz = al_if((sz > int64_t{0}), [&]() { return xa_air_ra_align_up(sz, int64_t{16}); }, [&]() { return int64_t{0}; });
      if ((!al_is_null(d0)) && (asz > int64_t{0})) {
        return xa_air_ra_scan_allocas_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(tot, asz),
          al_put(offs_m, d0, tot)
        );
      } else {
        return xa_air_ra_scan_allocas_insts(insts, al_fx_add(i, int64_t{1}), n, tot, offs_m);
      }
    } else {
      return xa_air_ra_scan_allocas_insts(insts, al_fx_add(i, int64_t{1}), n, tot, offs_m);
    }
  }
}

/// Scans all AIR blocks to compute total static `l.alloca` bytes and per-destination stack offsets.
[[nodiscard]] AlVal xa_air_ra_scan_allocas_blks(auto blocks, auto b, auto nb, auto tot, auto offs_m) {
  if (b >= nb) {
    return al_cons(tot, offs_m);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto res = xa_air_ra_scan_allocas_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), tot, offs_m);
    return xa_air_ra_scan_allocas_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_head(res),
      al_tail(res)
    );
  }
}

/// Entry point computing `(total-bytes . dst-offset-map)` for fixed-size `l.alloca` buffers in an AIR function.
[[nodiscard]] AlVal xa_air_ra_scan_allocas(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  return xa_air_ra_scan_allocas_blks(
    blocks,
    int64_t{0},
    xa_air_v_nblks(blocks),
    int64_t{0},
    AlMap{}
  );
}

/// Detects trivial single-block functions (no edges, edge copies, or catch) that can bypass RPO and liveness.
[[nodiscard]] AlVal xa_air_ra_single_blk_p(auto mfn) {
  const auto blks = al_at_c<3>(mfn);
  if (!(al_len(blks) == int64_t{1})) {
    return nullptr;
  } else {
    const auto blk0 = al_at_c<0>(blks);
    return (al_is_null(al_at_c<5>(blk0)) &&
      al_is_null(al_at_c<6>(blk0)) &&
      al_is_null(al_at_c<5>(mfn)) &&
      (!al_truthy(al_at_c<7>(blk0))));
  }
}

/// Returns true if a call has any overflow/unfixed use operand requiring backend staging slots.
[[nodiscard]] AlVal xa_air_ra_uses_has_unfixed_p(auto uses) {
  if (al_is_null(uses)) {
    return nullptr;
  } else {
    const auto con = al_at_c<2>(al_head(uses));
    if (al_is_pair(con) && al_eq(al_head(con), al_sym("fixed"))) {
      return xa_air_ra_uses_has_unfixed_p(al_tail(uses));
    } else {
      return true;
    }
  }
}

/// Checks whether any instruction in a block may need backend staging slots (which prevents unlocking root regs for raw ints).
[[nodiscard]] AlVal xa_air_ra_insts_may_stage_p(auto minsts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto op = al_at_c<0>(mi);
    const auto fl = al_at_c<4>(mi);
    if (al_equal(op, "tailcall.clo") ||
      (al_equal(op, "tailcall.rt") &&
        ((!((fl & int64_t{1}) == int64_t{0})) ||
          al_truthy(xa_air_ra_uses_has_unfixed_p(al_at_c<1>(mi))))) ||
      (al_equal(op, "trap") && (!((fl & int64_t{1}) == int64_t{0}))) ||
      al_equal(op, "call.clo") ||
      (al_equal(op, "call.rt") && al_truthy(xa_air_ra_uses_has_unfixed_p(al_at_c<1>(mi)))) ||
      al_equal(op, "h.mv.call") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.clo.new") ||
      al_equal(op, "l.alloc") ||
      al_equal(op, "l.alloc.fill")) {
      return true;
    } else {
      return xa_air_ra_insts_may_stage_p(minsts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Scans all MIR blocks to detect whether any instruction requires backend argument/call staging.
[[nodiscard]] AlVal xa_air_ra_blks_may_stage_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto minsts = al_at_c<4>(al_vec_ref(blks, i));
    if (al_truthy(xa_air_ra_insts_may_stage_p(minsts, int64_t{0}, al_len(minsts)))) {
      return true;
    } else {
      return xa_air_ra_blks_may_stage_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Returns true if the MIR function contains ops that may stage through root-reserved areas.
[[nodiscard]] AlVal xa_air_ra_mfn_may_stage_p(auto mfn) {
  const auto blks = al_at_c<3>(mfn);
  return xa_air_ra_blks_may_stage_p(blks, int64_t{0}, al_len(blks));
}

/// True when no vreg used by minsts[i..n) is live into the block (each use reads a value defined earlier in it).
[[nodiscard]] AlVal xa_air_ra_minsts_no_live_in_p(auto minsts, auto i, auto n, auto defs) {
  if (i >= n) {
    return true;
  } else {
    const auto mi = al_vec_ref(minsts, i);
    if (al_truthy(xa_air_ra_opnds_defined_p(al_at_c<1>(mi), defs))) {
      return xa_air_ra_minsts_no_live_in_p(
        minsts,
        al_fx_add(i, int64_t{1}),
        n,
        xa_air_ra_opnds_add_defs(al_at_c<2>(mi), defs)
      );
    } else {
      return nullptr;
    }
  }
}

/// True when every operand's vreg is in the `defs` set.
[[nodiscard]] AlVal xa_air_ra_opnds_defined_p(auto opnds, auto defs) {
  if (al_is_null(opnds)) {
    return true;
  } else if (al_has(defs, al_at_c<1>(al_head(opnds)))) {
    return xa_air_ra_opnds_defined_p(al_tail(opnds), defs);
  } else {
    return nullptr;
  }
}

/// Adds every operand's vreg to the `defs` set.
[[nodiscard]] AlVal xa_air_ra_opnds_add_defs(auto opnds, auto defs) {
  if (al_is_null(opnds)) {
    return defs;
  } else {
    return xa_air_ra_opnds_add_defs(al_tail(opnds), al_put(defs, al_at_c<1>(al_head(opnds)), true));
  }
}

/// A non-entry, non-handler cold block with no successors, parameters or live-in vregs (an error exit such as a
/// never-returning runtime call then `ret nil`, or a bare `trap`): moving it to the end lengthens no live interval.
[[nodiscard]] AlVal xa_air_ra_sinkable_exit_p(auto blk, auto bid, auto cold_v) {
  return al_and(
    (!(bid == int64_t{0})),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_at_c<5>(blk)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_at_c<3>(blk)),
            [&]() -> AlVal {
              return al_and(
                (!al_truthy(al_at_c<7>(blk))),
                [&]() -> AlVal {
                  return al_and(
                    al_vec_ref(cold_v, bid),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto minsts = al_at_c<4>(blk);
                        return xa_air_ra_minsts_no_live_in_p(minsts, int64_t{0}, al_len(minsts), AlMap{});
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

/// Stable partition of a block order into the kept blocks followed by the sinkable exit blocks.
[[nodiscard]] AlVal xa_air_ra_sink_exits_loop(auto ord, auto blks, auto cold_v, auto keep, auto sink) {
  if (al_is_null(ord)) {
    if (al_is_null(sink)) {
      return al_reverse(keep);
    } else {
      return xa_append_fast(al_reverse(keep), al_reverse(sink));
    }
  } else {
    const auto bid = al_head(ord);
    if (al_truthy(xa_air_ra_sinkable_exit_p(al_vec_ref(blks, bid), bid, cold_v))) {
      return xa_air_ra_sink_exits_loop(al_tail(ord), blks, cold_v, keep, al_cons(bid, sink));
    } else {
      return xa_air_ra_sink_exits_loop(al_tail(ord), blks, cold_v, al_cons(bid, keep), sink);
    }
  }
}

/// RA/emission block order: reverse postorder with use-free cold exits last (their calls leave hot intervals) and cold
/// traps reading live values right after their only predecessor (e.g. a failed parameter guard ends its live range).
[[nodiscard]] AlVal xa_air_ra_lin_order(auto mfn) {
  const auto blks = al_at_c<3>(mfn);
  const auto cold_v = xa_air_ra_rpo_cold_vec_loop(blks, int64_t{0}, al_len(blks), nullptr);
  const auto ord0 = xa_air_ra_sink_exits_loop(
    xa_air_ra_rpo_order_cv(mfn, cold_v),
    blks,
    cold_v,
    nullptr,
    nullptr
  );
  const auto cands = xa_air_ra_trap_cands(ord0, blks, cold_v, nullptr);
  if (al_is_null(cands)) {
    return ord0;
  } else {
    const auto nb = al_len(blks);
    const auto want = xa_air_ra_liv_wl_init(cands, nb);
    const auto preds = xa_air_ra_unique_preds_loop(blks, int64_t{0}, nb, want, AlMap{});
    const auto e0 = xa_air_ra_bset_new(nb);
    const auto hm = xa_air_ra_trap_hoist_map(ord0, blks, want, preds, cold_v, e0, e0, AlMap{}, int64_t{0});
    if (al_at_c<0>(hm) == int64_t{0}) {
      return ord0;
    } else {
      return xa_air_ra_hoist_traps_loop(
        ord0,
        al_at_c<1>(hm),
        al_at_c<2>(hm),
        al_at_c<3>(hm),
        nullptr
      );
    }
  }
}

/// Maps each block id of the block set `want` (xa-air-ra-bset-new) to its only predecessor, or -1 when it has several
/// (from every block's successor list).
[[nodiscard]] AlVal xa_air_ra_unique_preds_loop(auto blks, auto i, auto n, auto want, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_ra_unique_preds_loop(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      want,
      xa_air_ra_unique_preds_succs(al_at_c<5>(al_vec_ref(blks, i)), i, n, want, m)
    );
  }
}

/// Records predecessor `p` for each successor in `succs` that is a block id below `n` in the block set `want` (a second
/// distinct predecessor turns the entry into -1).
[[nodiscard]] AlVal xa_air_ra_unique_preds_succs(auto succs, auto p, auto n, auto want, auto m) {
  if (al_is_null(succs)) {
    return m;
  } else {
    const auto s = al_head(succs);
    if (!((s >= int64_t{0}) && (s < n) && al_truthy(xa_air_ra_bset_has(want, s)))) {
      return xa_air_ra_unique_preds_succs(al_tail(succs), p, n, want, m);
    } else {
      const auto cur = al_get(m, s);
      return xa_air_ra_unique_preds_succs(
        al_tail(succs),
        p,
        n,
        want,
        [&]() -> AlVal {
          if (al_is_null(cur)) {
            return al_put(m, s, p);
          } else if (cur == p) {
            return m;
          } else {
            return al_put(m, s, int64_t{-1});
          }
        }()
      );
    }
  }
}

/// The blocks of `ord` passing the predecessor-independent tests of xa-air-ra-hoistable-trap-p (cold `trap` exits
/// without successors, parameters or handler role), consed onto `acc`.
[[nodiscard]] AlVal xa_air_ra_trap_cands(auto ord, auto blks, auto cold_v, auto acc) {
  if (al_is_null(ord)) {
    return acc;
  } else {
    const auto bid = al_head(ord);
    const auto blk = al_vec_ref(blks, bid);
    const auto minsts = al_at_c<4>(blk);
    const auto nm = al_len(minsts);
    return xa_air_ra_trap_cands(
      al_tail(ord),
      blks,
      cold_v,
      [&]() -> AlVal {
        if ((!(bid == int64_t{0})) &&
          (nm > int64_t{0}) &&
          al_truthy(al_vec_ref(cold_v, bid)) &&
          al_is_null(al_at_c<5>(blk)) &&
          al_is_null(al_at_c<3>(blk)) &&
          (!al_truthy(al_at_c<7>(blk))) &&
          al_equal(al_at_c<0>(al_vec_ref(minsts, al_fx_sub(nm, int64_t{1}))), "trap")) {
          return al_cons(bid, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// A cold `trap` exit reading live-in values, with one predecessor, no successors, parameters or handler role, and
/// no call/safepoint/arena/catch op (flags 243): moving it after its predecessor makes no interval cross a call.
[[nodiscard]] AlVal xa_air_ra_hoistable_trap_p(auto blk, auto bid, auto preds, auto cold_v) {
  const auto minsts = al_at_c<4>(blk);
  const auto nm = al_len(minsts);
  const auto tm = al_if((nm > int64_t{0}), [&]() { return al_vec_ref(minsts, al_fx_sub(nm, int64_t{1})); }, [&]() { return nullptr; });
  const auto p = al_get(preds, bid);
  return al_and(
    (!(bid == int64_t{0})),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(tm)),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_at_c<0>(tm), "trap"),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_at_c<5>(blk)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_at_c<3>(blk)),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_truthy(al_at_c<7>(blk))),
                        [&]() -> AlVal {
                          return al_and(
                            al_vec_ref(cold_v, bid),
                            [&]() -> AlVal {
                              return (al_is_int(p) &&
                                (p >= int64_t{0}) &&
                                (!(al_truthy(xa_air_ra_minsts_flag_p(minsts, int64_t{0}, nm, int64_t{243})))) &&
                                (!(al_truthy(xa_air_ra_minsts_no_live_in_p(minsts, int64_t{0}, nm, AlMap{})))));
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

/// True when some MIR instruction in minsts[i..n) has a bit of `mask` set in its flags.
[[nodiscard]] AlVal xa_air_ra_minsts_flag_p(auto minsts, auto i, auto n, auto mask) {
  if (i >= n) {
    return nullptr;
  } else if (!((al_at_c<4>(al_vec_ref(minsts, i)) & mask) == int64_t{0})) {
    return true;
  } else {
    return xa_air_ra_minsts_flag_p(minsts, al_fx_add(i, int64_t{1}), n, mask);
  }
}

/// Hoisted trap blocks of `ord` as `(vec k hs ps pm)`: their count `k`, their block set `hs`, the block set `ps` of the
/// predecessors to place traps right after and, per such predecessor, the traps (`pm`); only the candidate blocks of the
/// block set `want` (xa-air-ra-trap-cands) can pass xa-air-ra-hoistable-trap-p.
[[nodiscard]] AlVal xa_air_ra_trap_hoist_map(auto ord, auto blks, auto want, auto preds, auto cold_v, auto hs, auto ps, auto pm, auto k) {
  if (al_is_null(ord)) {
    return std::vector<AlVal>{k, hs, ps, pm};
  } else {
    const auto bid = al_head(ord);
    if (al_truthy(xa_air_ra_bset_has(want, bid)) &&
      al_truthy(xa_air_ra_hoistable_trap_p(al_vec_ref(blks, bid), bid, preds, cold_v))) {
      const auto p = al_get(preds, bid);
      return xa_air_ra_trap_hoist_map(
        al_tail(ord),
        blks,
        want,
        preds,
        cold_v,
        xa_air_ra_bset_add(hs, bid),
        al_if(al_truthy(xa_air_ra_bset_has(ps, p)), [&]() { return ps; }, [&]() { return xa_air_ra_bset_add(ps, p); }),
        al_put(pm, p, al_cons(bid, al_get(pm, p))),
        al_fx_add(k, int64_t{1})
      );
    } else {
      return xa_air_ra_trap_hoist_map(al_tail(ord), blks, want, preds, cold_v, hs, ps, pm, k);
    }
  }
}

/// Rebuilds the block order without the hoisted traps (block set `hs`), placing each predecessor's traps (`pm`, keyed
/// by the block set `ps`) right after it.
[[nodiscard]] AlVal xa_air_ra_hoist_traps_loop(auto ord, auto hs, auto ps, auto pm, auto acc) {
  if (al_is_null(ord)) {
    return al_reverse(acc);
  } else {
    const auto bid = al_head(ord);
    if (al_truthy(xa_air_ra_bset_has(hs, bid))) {
      return xa_air_ra_hoist_traps_loop(al_tail(ord), hs, ps, pm, acc);
    } else {
      const auto hl = al_if(al_truthy(xa_air_ra_bset_has(ps, bid)), [&]() { return al_get(pm, bid); }, [&]() { return nullptr; });
      return xa_air_ra_hoist_traps_loop(
        al_tail(ord),
        hs,
        ps,
        pm,
        al_if(al_is_null(hl), [&]() { return al_cons(bid, acc); }, [&]() { return xa_append_fast(hl, al_cons(bid, acc)); })
      );
    }
  }
}

/// Main full linear-scan register allocator: runs RPO, liveness (with fast-mode DoS fallback), intervals, allocation, and frame finalization.
[[nodiscard]] AlVal xa_air_ra_allocate_opts(auto mfn, auto target, auto need_moves_p) {
  if (al_truthy(xa_air_ra_single_blk_p(mfn))) {
    const auto order = al_list(int64_t{0});
    const auto empty_v = xa_air_list_to_vec(al_list(nullptr));
    const auto ivinfo = xa_air_ra_build_intervals_tgt(mfn, order, empty_v, empty_v, true, target);
    const auto ivs = xa_air_ra_prefer_entry_params(xa_air_ra_ivinfo_ivs(ivinfo), mfn, target);
    const auto sorted_ivs = xa_air_ra_sort(ivs, al_sym("iv-start"));
    const auto clob_map = xa_air_ra_clob_map_with_soft(
      xa_air_ra_ivinfo_clob_map(ivinfo),
      xa_air_ra_ivinfo_soft(ivinfo)
    );
    const auto allow_gc_p = xa_air_ra_allow_gc_spill_p(mfn, nullptr, xa_air_ra_ivinfo_safepoints(ivinfo));
    const auto allow_raw_root_p = ((!al_truthy(allow_gc_p)) && (!al_truthy(xa_air_ra_mfn_may_stage_p(mfn))));
    const auto st = xa_air_ra_ls_run(
      sorted_ivs,
      xa_air_ra_lx_context(
        target,
        clob_map,
        allow_gc_p,
        allow_raw_root_p,
        true,
        nullptr,
        sorted_ivs
      ),
      target,
      nullptr
    );
    const auto homes = xa_air_ra_lx_spill_homes_opt(
      st,
      allow_gc_p,
      (!(al_equal(xa_air_ra_tgt_name(target), "aarch64")))
    );
    return xa_air_ra_finalize_frame_and_res_used(
      al_sym("full"),
      mfn,
      target,
      order,
      ivinfo,
      ivs,
      al_at_c<0>(homes),
      al_at_c<1>(homes),
      al_at_c<2>(homes),
      al_at_c<3>(homes),
      true,
      need_moves_p,
      al_at_c<4>(st)
    );
  } else {
    const auto order = xa_air_ra_lin_order(mfn);
    const auto liv = xa_air_ra_liveness(mfn, order, int64_t{0});
    if (!(al_is_null(al_nth(int64_t{3}, liv)))) {
      return xa_air_ra_allocate_fast_opts(mfn, target, need_moves_p);
    } else {
      const auto live_in = al_nth(int64_t{0}, liv);
      const auto live_out = al_nth(int64_t{1}, liv);
      const auto has_arena_p = al_if((xa_list_len(liv) > int64_t{4}), [&]() { return al_nth(int64_t{4}, liv); }, [&]() { return true; });
      const auto ivinfo = xa_air_ra_build_intervals_tgt_opt(
        mfn,
        order,
        live_in,
        live_out,
        nullptr,
        target,
        has_arena_p
      );
      const auto ivs = xa_air_ra_prefer_entry_params(xa_air_ra_ivinfo_ivs(ivinfo), mfn, target);
      const auto sorted_ivs = xa_air_ra_sort(ivs, al_sym("iv-start"));
      const auto clob_map = xa_air_ra_clob_map_with_soft(
        xa_air_ra_ivinfo_clob_map(ivinfo),
        xa_air_ra_ivinfo_soft(ivinfo)
      );
      const auto allow_gc_p = xa_air_ra_allow_gc_spill_p(mfn, true, xa_air_ra_ivinfo_safepoints(ivinfo));
      const auto allow_raw_root_p = ((!al_truthy(allow_gc_p)) && (!al_truthy(xa_air_ra_mfn_may_stage_p(mfn))));
      const auto st = xa_air_ra_ls_run(
        sorted_ivs,
        xa_air_ra_lx_loop_cx(
          xa_air_ra_lx_context(
            target,
            clob_map,
            allow_gc_p,
            allow_raw_root_p,
            true,
            xa_air_ra_lx_raw_pressure(
              sorted_ivs,
              target,
              allow_raw_root_p,
              order,
              al_at_c<3>(mfn),
              xa_air_ra_ivinfo_blk_spans(ivinfo)
            ),
            sorted_ivs
          ),
          target,
          order,
          al_at_c<3>(mfn),
          xa_air_ra_ivinfo_blk_spans(ivinfo),
          al_len(al_at_c<2>(mfn)),
          sorted_ivs
        ),
        target,
        std::vector<AlVal>{al_sym("lazy"), order, al_at_c<3>(mfn), al_at_c<2>(mfn)}
      );
      const auto homes = xa_air_ra_lx_spill_homes_opt(
        st,
        allow_gc_p,
        (!(al_equal(xa_air_ra_tgt_name(target), "aarch64")))
      );
      return xa_air_ra_finalize_frame_and_res_live(
        al_sym("full"),
        mfn,
        target,
        order,
        ivinfo,
        ivs,
        al_at_c<0>(homes),
        al_at_c<1>(homes),
        al_at_c<2>(homes),
        al_at_c<3>(homes),
        nullptr,
        need_moves_p,
        al_at_c<4>(st),
        live_in
      );
    }
  }
}

/// Full linear-scan register allocator entry point with move-list generation enabled.
[[nodiscard]] AlVal xa_air_ra_allocate(auto mfn, auto target) {
  return xa_air_ra_allocate_opts(mfn, target, true);
}

/// True when an `h.const` operand is a cheap immutable constant one instruction materializes on `tname`: nil, a small
/// fixnum (imm32 on x86-64, movz/movn on AArch64), or on x86-64 a 1-insn RIP-relative global (`imm-t`, `imm-sym`, `""`).
[[nodiscard]] AlVal xa_air_ra_remat_imm_p(auto a, auto tname) {
  if (!al_is_pair(a)) {
    return nullptr;
  } else if (al_eq(al_head(a), al_sym("imm-nil"))) {
    return true;
  } else if (al_equal(tname, "x86-64") &&
    (al_eq(al_head(a), al_sym("imm-t")) ||
      al_eq(al_head(a), al_sym("imm-sym")) ||
      (al_eq(al_head(a), al_sym("imm-str")) &&
        al_is_pair(al_tail(a)) &&
        al_is_str(al_nth(int64_t{1}, a)) &&
        (al_len(al_nth(int64_t{1}, a)) == int64_t{0})))) {
    return true;
  } else if (al_eq(al_head(a), al_sym("imm-i")) &&
    al_is_pair(al_tail(a)) &&
    al_is_int(al_nth(int64_t{1}, a))) {
    const auto n = al_nth(int64_t{1}, a);
    if (al_equal(tname, "x86-64")) {
      return ((n >= int64_t{-268435456}) && (n < int64_t{268435456}));
    } else {
      return ((n >= int64_t{-8192}) && (n < int64_t{8192}));
    }
  } else {
    return nullptr;
  }
}

/// True when adjacent x86-64 AIR-L instructions `ins` and `ins2` form a fusible `l.mul`+`l.umulh`/`l.mulh` pair.
// local
[[nodiscard]] AlVal xa_air_ra_remat_mul_pair_p(auto op, auto args, auto ins2) {
  const auto op2 = al_str(xa_air_inst_op(ins2));
  const auto a2 = xa_air_inst_args(ins2);
  return (((al_equal(op, "l.mul") && (al_equal(op2, "l.umulh") || al_equal(op2, "l.mulh"))) ||
      ((al_equal(op, "l.umulh") || al_equal(op, "l.mulh")) && al_equal(op2, "l.mul"))) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(a2) &&
    al_is_pair(al_tail(a2)) &&
    ((al_equal(al_head(args), al_head(a2)) &&
        al_equal(al_nth(int64_t{1}, args), al_nth(int64_t{1}, a2))) ||
      (al_equal(al_head(args), al_nth(int64_t{1}, a2)) &&
        al_equal(al_nth(int64_t{1}, args), al_head(a2)))));
}

/// Scans one block for rematerializable constant definitions (`name -> inst`) and for names that must stay
/// unsplit (referenced by a fact, pinned `h.refine`, fusible x86-64 `l.mul`+`l.umulh`/`l.mulh` pair, or defined twice).
[[nodiscard]] AlVal xa_air_ra_remat_scan_insts(auto insts, int64_t i, int64_t n, auto tname, auto defs, auto bad) {
  if (i >= n) {
    return al_list(defs, bad);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto pinned = al_or(
      al_equal(op, "h.refine"),
      [&]() -> AlVal {
        return al_and(
          al_equal(tname, "x86-64"),
          [&]() -> AlVal {
            return al_and(
              (al_fx_add(i, int64_t{1}) < n),
              [&]() -> AlVal {
                return xa_air_ra_remat_mul_pair_p(op, args, al_vec_ref(insts, al_fx_add(i, int64_t{1})));
              }
            );
          }
        );
      }
    );
    const auto bad1 = xa_air_ra_remat_mark_bad(
      xa_air_ra_remat_fact_vars(xa_air_inst_facts(ins), nullptr),
      al_if(al_truthy(pinned), [&]() { return xa_air_ra_remat_arg_vars(args, nullptr); }, [&]() { return nullptr; }),
      bad
    );
    const auto cand = al_or(
      al_and(
        al_equal(op, "h.const"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(dsts),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(dsts)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_str(al_nth(int64_t{1}, al_head(dsts))), "val"),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(args),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(al_tail(args)),
                            [&]() -> AlVal {
                              return xa_air_ra_remat_imm_p(al_head(args), tname);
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
      ),
      [&]() -> AlVal {
        return al_or(
          xa_air_ra_remat_f64_p(op, dsts, args, tname),
          [&]() -> AlVal {
            return xa_air_ra_remat_i64_p(op, dsts, args, tname);
          }
        );
      }
    );
    const auto dn = al_if(al_truthy(cand), [&]() { return al_nth(int64_t{0}, al_head(dsts)); }, [&]() { return nullptr; });
    return xa_air_ra_remat_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      tname,
      al_if((al_truthy(cand) && (!(al_has(defs, dn)))), [&]() { return al_put(defs, dn, ins); }, [&]() { return defs; }),
      al_if((al_truthy(cand) && al_has(defs, dn)), [&]() { return al_put(bad1, dn, true); }, [&]() { return bad1; })
    );
  }
}

/// Variable names mentioned by `len-of` facts.
[[nodiscard]] AlVal xa_air_ra_remat_fact_vars(auto facts, auto acc) {
  if (al_is_null(facts)) {
    return acc;
  } else if (al_is_pair(al_head(facts)) &&
    al_is_pair(al_tail(al_head(facts))) &&
    al_is_str(al_nth(int64_t{1}, al_head(facts)))) {
    return xa_air_ra_remat_fact_vars(
      al_tail(facts),
      al_cons(al_nth(int64_t{1}, al_head(facts)), acc)
    );
  } else {
    return xa_air_ra_remat_fact_vars(al_tail(facts), acc);
  }
}

/// Variable names referenced directly by an operand list.
[[nodiscard]] AlVal xa_air_ra_remat_arg_vars(auto args, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else if (al_is_pair(al_head(args)) && al_eq(al_head(al_head(args)), al_sym("var"))) {
    return xa_air_ra_remat_arg_vars(al_tail(args), al_cons(al_nth(int64_t{1}, al_head(args)), acc));
  } else {
    return xa_air_ra_remat_arg_vars(al_tail(args), acc);
  }
}

/// Adds two name lists to the must-not-split set.
[[nodiscard]] AlVal xa_air_ra_remat_mark_bad(auto xs, auto ys, auto bad) {
  if (!al_is_null(xs)) {
    return xa_air_ra_remat_mark_bad(al_tail(xs), ys, al_put(bad, al_head(xs), true));
  } else if (!al_is_null(ys)) {
    return xa_air_ra_remat_mark_bad(nullptr, al_tail(ys), al_put(bad, al_head(ys), true));
  } else {
    return bad;
  }
}

/// Scans every block, returning `(defs bad)` as in xa-air-ra-remat-scan-insts.
[[nodiscard]] AlVal xa_air_ra_remat_scan_blks(auto blocks, int64_t b, int64_t nb, auto tname, auto defs, auto bad) {
  if (b >= nb) {
    return al_list(defs, bad);
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_ra_remat_scan_insts(insts, int64_t{0}, al_len(insts), tname, defs, bad);
    return xa_air_ra_remat_scan_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      tname,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r)
    );
  }
}

/// Names of spilled vregs (stack-slot locations in `loc-map`) that are rematerializable constants.
[[nodiscard]] AlVal xa_air_ra_remat_spilled(auto vregs, int64_t i, int64_t n, auto loc_map, auto defs, auto bad, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto nm = al_at_c<1>(vr);
    const auto loc = al_get(loc_map, al_at_c<0>(vr));
    return xa_air_ra_remat_spilled(
      vregs,
      al_fx_add(i, int64_t{1}),
      n,
      loc_map,
      defs,
      bad,
      al_if((al_truthy(xa_air_ra_any_slot_p(loc)) && al_has(defs, nm) && (!(al_has(bad, nm)))), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

/// Rewrites the variables of an edge-argument list through the clone map `cm` (name -> clone name).
[[nodiscard]] AlVal xa_air_ra_remat_subst_vars(auto args, auto cm, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    return xa_air_ra_remat_subst_vars(
      al_tail(args),
      cm,
      al_cons(al_if((al_is_pair(a) && al_eq(al_head(a), al_sym("var")) && al_has(cm, al_nth(int64_t{1}, a))), [&]() { return al_list(al_sym("var"), al_get(cm, al_nth(int64_t{1}, a))); }, [&]() { return a; }), acc)
    );
  }
}

/// Rewrites a `blk-ref` operand's edge arguments through the clone map.
[[nodiscard]] AlVal xa_air_ra_remat_subst_blkref(auto r, auto cm) {
  if (al_is_pair(r) && al_eq(al_head(r), al_sym("blk-ref"))) {
    return al_list(
      al_sym("blk-ref"),
      al_nth(int64_t{1}, r),
      xa_air_ra_remat_subst_vars(al_nth(int64_t{2}, r), cm, nullptr)
    );
  } else {
    return r;
  }
}

/// Rewrites one operand list, replacing references to split names by the clone names in `cm` (name -> clone).
[[nodiscard]] AlVal xa_air_ra_remat_subst_args(auto args, auto cm, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto na = [&]() -> AlVal {
      if (!al_is_pair(a)) {
        return a;
      } else if (al_eq(al_head(a), al_sym("var")) && al_has(cm, al_nth(int64_t{1}, a))) {
        return al_list(al_sym("var"), al_get(cm, al_nth(int64_t{1}, a)));
      } else if (al_eq(al_head(a), al_sym("blk-ref"))) {
        return xa_air_ra_remat_subst_blkref(a, cm);
      } else if (al_eq(al_head(a), al_sym("sw-arm"))) {
        return al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, a),
          xa_air_ra_remat_subst_blkref(al_nth(int64_t{2}, a), cm)
        );
      } else {
        return a;
      }
    }();
    return xa_air_ra_remat_subst_args(al_tail(args), cm, al_cons(na, acc));
  }
}

/// For the split names referenced by `args`, emits one fresh clone of each constant onto `acc` (reversed instruction
/// list) and returns `(acc clone-map taken)`.
[[nodiscard]] AlVal xa_air_ra_remat_clones(auto vns, auto split, auto defs, auto valtbl, auto taken, auto acc, auto cm) {
  if (al_is_null(vns)) {
    return al_list(acc, cm, taken);
  } else if ((!(al_has(split, al_head(vns)))) || al_has(cm, al_head(vns))) {
    return xa_air_ra_remat_clones(al_tail(vns), split, defs, valtbl, taken, acc, cm);
  } else {
    const auto vn = al_head(vns);
    const auto ci = al_get(defs, vn);
    const auto nn = xa_air_ra_remat_fresh(vn, int64_t{0}, valtbl, taken);
    const auto clone = xa_air_mk_inst(
      al_list(al_list(nn, al_nth(int64_t{1}, al_head(xa_air_inst_dsts(ci))))),
      xa_air_inst_op(ci),
      xa_air_inst_args(ci),
      xa_air_inst_facts(ci),
      xa_air_inst_src(ci),
      xa_air_inst_attrs(ci)
    );
    return xa_air_ra_remat_clones(
      al_tail(vns),
      split,
      defs,
      valtbl,
      al_put(taken, nn, true),
      al_cons(clone, acc),
      al_put(cm, vn, nn)
    );
  }
}

/// Fresh clone name `vn_rmK` absent from the value table and from names already taken.
[[nodiscard]] AlVal xa_air_ra_remat_fresh(auto vn, int64_t k, auto valtbl, auto taken) {
  const auto cand = al_cat(vn, al_cat("_rm", al_str(k)));
  if (al_has(valtbl, cand) || al_has(taken, cand)) {
    return xa_air_ra_remat_fresh(vn, al_fx_add(k, int64_t{1}), valtbl, taken);
  } else {
    return cand;
  }
}

/// All variable names referenced by an operand list, including edge arguments and switch arms (worklist walk).
[[nodiscard]] AlVal xa_air_ra_remat_all_vars(auto args, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    if (!al_is_pair(a)) {
      return xa_air_ra_remat_all_vars(al_tail(args), acc);
    } else if (al_eq(al_head(a), al_sym("var"))) {
      return xa_air_ra_remat_all_vars(al_tail(args), al_cons(al_nth(int64_t{1}, a), acc));
    } else if (al_eq(al_head(a), al_sym("blk-ref"))) {
      return xa_air_ra_remat_all_vars(xa_append_fast(al_nth(int64_t{2}, a), al_tail(args)), acc);
    } else if (al_eq(al_head(a), al_sym("sw-arm"))) {
      return xa_air_ra_remat_all_vars(al_cons(al_nth(int64_t{2}, a), al_tail(args)), acc);
    } else {
      return xa_air_ra_remat_all_vars(al_tail(args), acc);
    }
  }
}

/// Splits one block: drops the split constants' original definitions and clones them before every use.
/// Returns `(new-insts-vec new-term taken)`.
[[nodiscard]] AlVal xa_air_ra_remat_blk_insts(auto insts, int64_t i, int64_t n, auto term, auto split, auto defs, auto valtbl, auto taken, auto acc) {
  if (i >= n) {
    const auto r = xa_air_ra_remat_clones(
      xa_air_ra_remat_all_vars(xa_air_term_args(term), nullptr),
      split,
      defs,
      valtbl,
      taken,
      acc,
      AlMap{}
    );
    return al_list(
      xa_air_list_to_vec(al_reverse(al_nth(int64_t{0}, r))),
      [&]() -> AlVal {
        if (al_len(al_nth(int64_t{1}, r)) == int64_t{0}) {
          return term;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(term),
            xa_air_ra_remat_subst_args(xa_air_term_args(term), al_nth(int64_t{1}, r), nullptr),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
          );
        }
      }(),
      al_nth(int64_t{2}, r)
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto self = (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_has(split, al_nth(int64_t{0}, al_head(dsts))));
    if (al_truthy(self)) {
      return xa_air_ra_remat_blk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        term,
        split,
        defs,
        valtbl,
        taken,
        acc
      );
    } else {
      const auto args = xa_air_inst_args(ins);
      const auto r = xa_air_ra_remat_clones(
        xa_air_ra_remat_all_vars(args, nullptr),
        split,
        defs,
        valtbl,
        taken,
        acc,
        AlMap{}
      );
      const auto nins = [&]() -> AlVal {
        if (al_len(al_nth(int64_t{1}, r)) == int64_t{0}) {
          return ins;
        } else {
          return xa_air_mk_inst(
            dsts,
            xa_air_inst_op(ins),
            xa_air_ra_remat_subst_args(args, al_nth(int64_t{1}, r), nullptr),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
        }
      }();
      return xa_air_ra_remat_blk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        term,
        split,
        defs,
        valtbl,
        al_nth(int64_t{2}, r),
        al_cons(nins, al_nth(int64_t{0}, r))
      );
    }
  }
}

/// Splits every block of a function.
[[nodiscard]] AlVal xa_air_ra_remat_blks(auto blocks, int64_t b, int64_t nb, auto split, auto defs, auto valtbl, auto taken, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_ra_remat_blk_insts(
      insts,
      int64_t{0},
      al_len(insts),
      xa_air_blk_term(blk),
      split,
      defs,
      valtbl,
      taken,
      nullptr
    );
    return xa_air_ra_remat_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      split,
      defs,
      valtbl,
      al_nth(int64_t{2}, r),
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Rematerialization rewrite of AIR-L function `air-fn` after allocation `ra-res` of its MIR `mfn` on `target`:
/// returns the split function when spilled remat constants (or x86-64 split-reg `(l.val.bits fix)` copies in
/// `i64`-spilling arena-free loops) fit the retry cost bound xa-air-ra-remat-vregs-per-slot, else nil.
[[nodiscard]] AlVal xa_air_ra_remat_fn(auto air_fn, auto mfn, auto ra_res, auto target) {
  const auto vregs = al_at_c<2>(mfn);
  const auto loc_map = xa_air_ra_res_loc_map(ra_res);
  if (!(al_truthy(xa_air_ra_remat_any_val_slot_p(vregs, int64_t{0}, al_len(vregs), loc_map)))) {
    return nullptr;
  } else {
    const auto blocks = xa_air_fn_blocks(air_fn);
    const auto nb = al_len(blocks);
    const auto tname = xa_air_ra_tgt_name(target);
    const auto sc = xa_air_ra_remat_scan_blks(blocks, int64_t{0}, nb, tname, AlMap{}, AlMap{});
    const auto split0 = [&]() -> AlVal {
      if (al_len(al_nth(int64_t{0}, sc)) == int64_t{0}) {
        return AlMap{};
      } else {
        return xa_air_ra_remat_spilled(
          vregs,
          int64_t{0},
          al_len(vregs),
          loc_map,
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{1}, sc),
          AlMap{}
        );
      }
    }();
    const auto bi0 = xa_air_fn_blkidx(air_fn);
    const auto bmap = al_if((al_is_map(bi0) && (al_len(bi0) == nb)), [&]() { return bi0; }, [&]() { return xa_air_ra_bridge_blk_map_loop(blocks, int64_t{0}, nb, AlMap{}); });
    const auto has_loop = xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, bmap);
    const auto aug = [&]() -> AlVal {
      if (al_equal(tname, "x86-64") && al_truthy(has_loop)) {
        return xa_air_ra_remat_vb_x64(
          blocks,
          nb,
          xa_air_fn_valtbl(air_fn),
          vregs,
          loc_map,
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{1}, sc),
          split0
        );
      } else {
        return al_cons(al_nth(int64_t{0}, sc), split0);
      }
    }();
    const auto defs = al_head(aug);
    const auto split1 = al_tail(aug);
    const auto split = al_if((al_len(split1) == int64_t{0}), [&]() { return split1; }, [&]() { return xa_air_ra_remat_filter_i64(blocks, nb, defs, split1); });
    const auto ns = al_len(split);
    const auto nv = al_len(vregs);
    const auto cap_ok = al_and(
      (ns > int64_t{0}),
      [&]() -> AlVal {
        return al_or(
          (nv <= al_fx_mul(xa_air_ra_remat_vregs_per_slot(), ns)),
          [&]() -> AlVal {
            return al_and(
              has_loop,
              [&]() -> AlVal {
                return ((nv <= int64_t{2048}) && (nv <= al_fx_mul(int64_t{1024}, ns)));
              }
            );
          }
        );
      }
    );
    if (!al_truthy(cap_ok)) {
      return nullptr;
    } else {
      return xa_air_opt_rebuild_fn(
        air_fn,
        xa_air_ra_remat_blks(
          blocks,
          int64_t{0},
          nb,
          split,
          defs,
          xa_air_fn_valtbl(air_fn),
          AlMap{},
          nullptr
        )
      );
    }
  }
}

/// Cost bound of the spill-driven retry (max vregs per remat slot so large single-spill functions skip doubling RA time).
[[nodiscard]] int64_t xa_air_ra_remat_vregs_per_slot() {
  return int64_t{48};
}

/// True when some `val`, `f64`, or `i64` vreg was given a stack slot (the kinds a rematerializable constant can be).
[[nodiscard]] AlVal xa_air_ra_remat_any_val_slot_p(auto vregs, int64_t i, int64_t n, auto loc_map) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto rep = al_at_c<2>(al_vec_ref(vregs, i));
    return al_and(
      (al_equal(rep, "val") || al_equal(rep, "f64") || al_equal(rep, "i64")),
      [&]() -> AlVal {
        return xa_air_ra_any_slot_p(al_get(loc_map, al_at_c<0>(al_vec_ref(vregs, i))));
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_ra_remat_any_val_slot_p(vregs, al_fx_add(i, int64_t{1}), n, loc_map);
  }
}

/// True when the rematerialized allocation `ra1` is no worse than `ra0`: a frame no larger (fewer slots).
[[nodiscard]] AlVal xa_air_ra_remat_better_p(auto ra0, auto ra1) {
  return (xa_air_ra_res_total_frame_bytes(ra1) <= xa_air_ra_res_total_frame_bytes(ra0));
}

/// True for AIR-L calls and the region/safepoint ops that stay `h.*` after lowering, across which a live `val` needs a
/// root register or a GC slot. A heuristic only: cloning a constant is correct wherever its uses are. The inline
/// `l.alloc` fast path keeps registers (its slow path saves them through the RA save plan).
[[nodiscard]] AlVal xa_air_ra_remat_sp_op_p(auto op) {
  if (al_len(op) < int64_t{4}) {
    return nullptr;
  } else if (al_at_c<0>(op) == int64_t{99}) {
    return ((al_at_c<1>(op) == int64_t{97}) && (al_at_c<2>(op) == int64_t{108}));
  } else if (al_at_c<0>(op) == int64_t{104}) {
    return (al_equal(op, "h.arena.exit") || al_equal(op, "h.catch.exit") || al_equal(op, "h.mv.call"));
  } else {
    return nullptr;
  }
}

/// Marks a list of variable names into unique `!map` `bad`.
// local
// !unique: bad: !map, -> !map
[[nodiscard]] AlMap xa_air_ra_remat_mark_bad_u(auto xs, auto ys, AlMap bad) {
  if (al_is_pair(xs)) {
    return xa_air_ra_remat_mark_bad_u(al_tail(xs), ys, al_put(bad, al_head(xs), true));
  } else if (al_is_pair(ys)) {
    return xa_air_ra_remat_mark_bad_u(nullptr, al_tail(ys), al_put(bad, al_head(ys), true));
  } else {
    return bad;
  }
}

/// Fused single-pass pre-split scanner: collects remat `defs`, `bad`, `(b . k)` safepoint `defpos`, per-block safepoint
/// `totals` (`!i64-vec`), and `any-sp` in one pass over all blocks with zero persistent HAMT churn.
// local
// !unique: defs: !map, bad: !map, defpos: !map, totals: !i64-vec
[[nodiscard]] AlVal xa_air_ra_remat_pre_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t i, auto insts, int64_t ni, int64_t k, auto tname, AlMap defs, AlMap bad, AlMap defpos, std::vector<int64_t> totals, auto any_sp) {
  if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto pinned = al_equal(op, "h.refine");
    const auto fvars = xa_air_ra_remat_fact_vars(xa_air_inst_facts(ins), nullptr);
    const auto pvars = al_if(al_truthy(pinned), [&]() { return xa_air_ra_remat_arg_vars(args, nullptr); }, [&]() { return nullptr; });
    const auto cand = al_or(
      al_and(
        al_equal(op, "h.const"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(dsts),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(dsts)),
                [&]() -> AlVal {
                  return al_and(
                    [&]() -> AlVal {
                      const auto dt = al_nth(int64_t{1}, al_head(dsts));
                      return al_equal(al_if(al_is_str(dt), [&]() { return dt; }, [&]() { return al_str(dt); }), "val");
                    }(),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(args),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(al_tail(args)),
                            [&]() -> AlVal {
                              return xa_air_ra_remat_imm_p(al_head(args), tname);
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
      ),
      [&]() -> AlVal {
        return xa_air_ra_remat_f64_p(op, dsts, args, tname);
      }
    );
    const auto dn = al_if(al_truthy(cand), [&]() { return al_nth(int64_t{0}, al_head(dsts)); }, [&]() { return nullptr; });
    const auto dup = al_and(cand, [&]() -> AlVal { return al_has(defs, dn); });
    const auto sp = xa_air_ra_remat_sp_op_p(op);
    const auto nk = al_if(al_truthy(sp), [&]() { return al_fx_add(k, int64_t{1}); }, [&]() { return k; });
    return xa_air_ra_remat_pre_scan(
      blocks,
      b,
      nb,
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      nk,
      tname,
      al_if((al_truthy(cand) && (!al_truthy(dup))), [&]() { return al_put(defs, dn, ins); }, [&]() { return defs; }),
      [&]() -> AlVal {
        const AlMap b1 = al_if((al_is_null(fvars) && al_is_null(pvars)), [&]() { return bad; }, [&]() { return xa_air_ra_remat_mark_bad_u(fvars, pvars, bad); }); // !unique
        if (al_truthy(dup)) {
          return al_put(b1, dn, true);
        } else {
          return b1;
        }
      }(),
      al_if((al_truthy(cand) && (!al_truthy(dup))), [&]() { return al_put(defpos, dn, al_cons(al_fx_sub(b, int64_t{1}), k)); }, [&]() { return defpos; }),
      totals,
      al_or(any_sp, [&]() -> AlVal { return sp; })
    );
  } else if (b >= nb) {
    return al_list(
      defs,
      bad,
      defpos,
      al_if((b > int64_t{0}), [&]() { return al_vec_set(totals, al_fx_sub(b, int64_t{1}), k); }, [&]() { return totals; }),
      any_sp
    );
  } else {
    const auto is = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_ra_remat_pre_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      int64_t{0},
      is,
      al_len(is),
      int64_t{0},
      tname,
      defs,
      bad,
      defpos,
      al_if((b > int64_t{0}), [&]() { return al_vec_set(totals, al_fx_sub(b, int64_t{1}), k); }, [&]() { return totals; }),
      any_sp
    );
  }
}

/// Adds to unique `!map` `split` every candidate variable in a flat `blk-ref` edge argument list.
// local
// !unique: split: !map, -> !map
[[nodiscard]] AlMap xa_air_ra_remat_sp_bargs_u(auto args, int64_t b, int64_t k, auto defpos, std::vector<int64_t> totals, auto bad, AlMap split) {
  if (al_is_null(args)) {
    return split;
  } else {
    const auto a = al_head(args);
    if (al_is_pair(a) && al_eq(al_head(a), al_sym("var"))) {
      const auto vn = al_nth(int64_t{1}, a);
      const auto dp = al_get(defpos, vn);
      const auto cross = al_and(
        (!al_is_null(dp)),
        [&]() -> AlVal {
          return al_and(
            (!(al_has(bad, vn))),
            [&]() -> AlVal {
              return ((al_head(dp) == b) ? (k > al_tail(dp)) : ((k > int64_t{0}) || (al_vec_ref(totals, al_head(dp)) > al_tail(dp))));
            }
          );
        }
      );
      return xa_air_ra_remat_sp_bargs_u(
        al_tail(args),
        b,
        k,
        defpos,
        totals,
        bad,
        al_if(al_truthy(cross), [&]() { return al_put(split, vn, true); }, [&]() { return split; })
      );
    } else {
      return xa_air_ra_remat_sp_bargs_u(al_tail(args), b, k, defpos, totals, bad, split);
    }
  }
}

/// Adds to unique `!map` `split` every candidate variable referenced in operand list `args` across a safepoint.
// local
// !unique: split: !map, -> !map
[[nodiscard]] AlMap xa_air_ra_remat_sp_args_u(auto args, int64_t b, int64_t k, auto defpos, std::vector<int64_t> totals, auto bad, AlMap split) {
  if (al_is_null(args)) {
    return split;
  } else {
    const auto a = al_head(args);
    const auto tag = al_if(al_is_pair(a), [&]() { return al_head(a); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("var"))) {
      const auto vn = al_nth(int64_t{1}, a);
      const auto dp = al_get(defpos, vn);
      const auto cross = al_and(
        (!al_is_null(dp)),
        [&]() -> AlVal {
          return al_and(
            (!(al_has(bad, vn))),
            [&]() -> AlVal {
              return ((al_head(dp) == b) ? (k > al_tail(dp)) : ((k > int64_t{0}) || (al_vec_ref(totals, al_head(dp)) > al_tail(dp))));
            }
          );
        }
      );
      return xa_air_ra_remat_sp_args_u(
        al_tail(args),
        b,
        k,
        defpos,
        totals,
        bad,
        al_if(al_truthy(cross), [&]() { return al_put(split, vn, true); }, [&]() { return split; })
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_ra_remat_sp_args_u(
        al_tail(args),
        b,
        k,
        defpos,
        totals,
        bad,
        xa_air_ra_remat_sp_bargs_u(al_nth(int64_t{2}, a), b, k, defpos, totals, bad, split)
      );
    } else if (al_eq(tag, al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, a)) &&
      al_eq(al_head(al_nth(int64_t{2}, a)), al_sym("blk-ref"))) {
      return xa_air_ra_remat_sp_args_u(
        al_tail(args),
        b,
        k,
        defpos,
        totals,
        bad,
        xa_air_ra_remat_sp_bargs_u(
          al_nth(int64_t{2}, al_nth(int64_t{2}, a)),
          b,
          k,
          defpos,
          totals,
          bad,
          split
        )
      );
    } else {
      return xa_air_ra_remat_sp_args_u(al_tail(args), b, k, defpos, totals, bad, split);
    }
  }
}

/// Pass 2 over all blocks using `!map` `split` and O(1) `i64-vec` `totals`.
// local
// !unique: split: !map, -> !map
[[nodiscard]] AlMap xa_air_ra_remat_sp_split_u(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t i, auto insts, int64_t ni, auto term, int64_t k, auto defpos, std::vector<int64_t> totals, auto bad, AlMap split) {
  if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    return xa_air_ra_remat_sp_split_u(
      blocks,
      b,
      nb,
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      term,
      al_if(al_truthy(xa_air_ra_remat_sp_op_p(op)), [&]() { return al_fx_add(k, int64_t{1}); }, [&]() { return k; }),
      defpos,
      totals,
      bad,
      xa_air_ra_remat_sp_args_u(
        xa_air_inst_args(ins),
        al_fx_sub(b, int64_t{1}),
        k,
        defpos,
        totals,
        bad,
        split
      )
    );
  } else if (!al_is_null(term)) {
    return xa_air_ra_remat_sp_split_u(
      blocks,
      b,
      nb,
      int64_t{0},
      nullptr,
      int64_t{0},
      nullptr,
      int64_t{0},
      defpos,
      totals,
      bad,
      xa_air_ra_remat_sp_args_u(
        xa_air_term_args(term),
        al_fx_sub(b, int64_t{1}),
        k,
        defpos,
        totals,
        bad,
        split
      )
    );
  } else if (b >= nb) {
    return split;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    return xa_air_ra_remat_sp_split_u(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      int64_t{0},
      is,
      al_len(is),
      xa_air_blk_term(blk),
      int64_t{0},
      defpos,
      totals,
      bad,
      split
    );
  }
}

/// Pre-allocation rematerialization: clones every cheap constant whose value is live across a call or safepoint at
/// its uses (where it would otherwise occupy a root register or a GC slot; for an `f64` constant only on x86-64, which
/// has no callee-saved FP register, xa-air-ra-remat-presplit-keep), so the common case needs no second
/// allocation, after marking x86-64 loop-exit call blocks cold (xa-air-ra-xc-mark-exit-calls). Returns the function
/// unchanged when neither applies.
[[nodiscard]] AlVal xa_air_ra_remat_presplit(auto air_fn0, auto target) {
  const auto air_fn = xa_air_ra_xc_mark_exit_calls(air_fn0, target);
  const auto blocks = xa_air_fn_blocks(air_fn);
  const auto nb = al_len(blocks);
  const auto sc = [&]() -> AlVal {
    if (nb == int64_t{0}) {
      return nullptr;
    } else {
      return xa_air_ra_remat_pre_scan(
        blocks,
        int64_t{0},
        nb,
        int64_t{0},
        nullptr,
        int64_t{0},
        int64_t{0},
        xa_air_ra_tgt_name(target),
        {},
        {},
        {},
        al_i64_vec_make(nb, int64_t{0}),
        nullptr
      );
    }
  }();
  if (al_is_null(sc) ||
    (!(al_truthy(al_nth(int64_t{4}, sc)))) ||
    (al_len(al_nth(int64_t{0}, sc)) == int64_t{0})) {
    return air_fn;
  } else {
    const auto split = xa_air_ra_remat_presplit_keep_blks(
      xa_air_ra_remat_sp_split_u(
        blocks,
        int64_t{0},
        nb,
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr,
        int64_t{0},
        al_nth(int64_t{2}, sc),
        al_nth(int64_t{3}, sc),
        al_nth(int64_t{1}, sc),
        {}
      ),
      al_nth(int64_t{0}, sc),
      target,
      air_fn
    );
    if (al_len(split) == int64_t{0}) {
      return air_fn;
    } else {
      return xa_air_opt_rebuild_fn(
        air_fn,
        xa_air_ra_remat_blks(
          blocks,
          int64_t{0},
          nb,
          split,
          al_nth(int64_t{0}, sc),
          xa_air_fn_valtbl(air_fn),
          AlMap{},
          nullptr
        )
      );
    }
  }
}

