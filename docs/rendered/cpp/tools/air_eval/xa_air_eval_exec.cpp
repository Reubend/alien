// [Alien pure view (cpp) | 88 fns, 0 structs | 5 effectful]

#include <any>
#include <cmath>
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
template <typename T> inline bool al_is_future(const T&) { return false; }
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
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
inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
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
inline std::string al_string_ref(const std::string& s, int64_t idx) {
  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;
  if (k < 0 || k >= n) throw std::out_of_range("al_string_ref");
  return std::string(1, s[static_cast<std::size_t>(k)]);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline double al_f64_floor(double x) { return std::floor(x); }
inline double al_f64_ceil(double x) { return std::ceil(x); }
inline double al_f64_trunc(double x) { return std::trunc(x); }

[[nodiscard]] AlVal xaire_call_rt_num_str(std::string rname, XaaeAnyList vals, XaaeState st);
[[nodiscard]] AlVal xaire_call_rt_conv(std::string rname, XaaeAnyList vals, XaaeState st);
[[nodiscard]] AlVal xaire_call_rt_map(std::string rname, XaaeAnyList vals, XaaeState st);
[[nodiscard]] bool xaire_all_strs_p(XaaeAnyList xs);
[[nodiscard]] std::tuple<bool, AlVal> xaire_deref_list(XaaeAnyList xs, XaaeGenSet dead_gens, XaaeAnyList acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_resolve_idx(AlVal iv, int64_t len_n, std::string opname);
[[nodiscard]] AlVal xaire_host_str_load(std::string s, int64_t o, int64_t w, int64_t k, AlVal acc);
[[nodiscard]] AlVal xaire_eval_l_mem_atomic(XaaeAnyList inst, XaaeState st);
[[nodiscard]] XaaeMemMap xaire_alloc_fill_loop(XaaeMemMap mem, AlVal base, AlVal off, AlVal limit, AlVal v);
[[nodiscard]] AlVal xaire_eval_simd_lanes(XaaeAnyList inst, XaaeState st);
[[nodiscard]] XaaeAnyList xaire_resolve_ops(XaaeAnyList ops, XaaeStrMap smap, XaaeAnyList acc);

/// Binds the arena stack, dead/arena generation sets and memory captured from `st` for the
/// `xaire-call-rt*` runtime-routine groups (expects `st` in scope).
// macro
[[nodiscard]] AlVal xaire_with_rt_ctx(const std::vector<AlVal>& body) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("astk"), sexp(al_sym("xaire-st-astk"), al_sym("st"))),
      sexp(al_sym("dgen"), sexp(al_sym("xaire-st-dgen"), al_sym("st"))),
      sexp(al_sym("agen"), sexp(al_sym("xaire-st-agen"), al_sym("st"))),
      sexp(al_sym("mem"), sexp(al_sym("xaire-st-mem"), al_sym("st")))
    ),
    al_unquote_splice(body)
  ));
}

/// Box the result of a pure float builtin using AIR's independent integer reference implementations.
// local
// effects: !try
[[nodiscard]] AlVal xaire_call_rt_fpx(std::string rname, XaaeAnyList vals, [[maybe_unused]] XaaeState st) {
  return xaire_with_rt_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = rname;
      if (al_equal(xar_case_k, "rt_b_f16_bits_to_f32")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          xaire_ok_star_(
            (h(xaire_deref_mem(al_head(vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (!al_truthy(integerp(h))) {
                return xaire_trap("type", "f16-bits->f32 expects an integer");
              } else if ((h < int64_t{-9223372036854775807LL-1}) || (h > int64_t{9223372036854775807LL})) {
                return xaire_trap("overflow", "f16-bits->f32 expects an integer in i64 range");
              } else {
                return al_values(true, al_list(
                  xaire_wrap_arena(
                    xaire_bits32_to_f64(xaire_f16_widen_bits(xaire_uwrap(h, int64_t{16}))),
                    astk
                  )
                ));
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_f32_to_f16_bits")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          xaire_ok_star_(
            (a(xaire_rt_unbox_f64(al_head(vals), dgen, mem)))(),
            al_values(true, al_list(xaire_f16_narrow_bits(xaire_f64_to_bits32(a))))
          )
        );
      } else {
        return xaire_req_arity(
          int64_t{3},
          rname,
          vals,
          xaire_ok_star_(
            (a(xaire_rt_unbox_f64(al_head(vals), dgen, mem)))(b(xaire_rt_unbox_f64(al_nth(int64_t{1}, vals), dgen, mem)), c(xaire_rt_unbox_f64(al_nth(int64_t{2}, vals), dgen, mem))),
            [&]() -> AlVal {
              const auto f = al_if(al_equal(rname, "rt_b_f32_fma"), [&]() { return xaire_f32_fma(xaire_round_f32(a), xaire_round_f32(b), xaire_round_f32(c)); }, [&]() { return xaire_f64_fma(a, b, c); });
              return al_values(true, al_list(xaire_wrap_arena(f, astk)));
            }()
          )
        );
      }
    }()
  );
}

/// Runtime routine fallback for call.rt / tailcall.rt: list accessors, text, futures, f64 boxing and
/// f64 arithmetic here, then the `xaire-call-rt-num-str` -> `-conv` -> `-map` groups for other names.
// effects: !try
[[nodiscard]] AlVal xaire_call_rt(std::string rname, XaaeAnyList vals, XaaeState st) {
  return xaire_with_rt_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = rname;
      if (al_equal(xar_case_k, "rt_b_car") || al_equal(xar_case_k, "rt_b_cdr") || al_equal(xar_case_k, "rt_b_caar") || al_equal(xar_case_k, "rt_b_cadr") || al_equal(xar_case_k, "rt_b_cdar") || al_equal(xar_case_k, "rt_b_cddr")) {
        return xaire_rt_accessor(rname, vals, dgen, mem);
      } else if (al_equal(xar_case_k, "rt_b_len") || al_equal(xar_case_k, "rt_b_at") || al_equal(xar_case_k, "rt_b_elt")) {
        return xaire_rt_sequence(rname, vals, dgen, mem, st);
      } else if (al_equal(xar_case_k, "rt_b_member") || al_equal(xar_case_k, "rt_b_assoc")) {
        return xaire_req_arity(
          int64_t{2},
          rname,
          vals,
          xaire_rt_list_search(
            al_head(vals),
            al_nth(int64_t{1}, vals),
            al_equal(rname, "rt_b_assoc"),
            dgen,
            mem
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_append")) {
        return xaire_rt_append_loop(al_head(vals), al_tail(vals), nullptr, dgen, mem, astk);
      } else if (al_equal(xar_case_k, "rt_b_map_keys") || al_equal(xar_case_k, "rt_b_map_del") || al_equal(xar_case_k, "rt_b_map_from_pairs") || al_equal(xar_case_k, "rt_b_map_merge")) {
        return xaire_rt_map_op(rname, vals, dgen, agen, mem, astk);
      } else if (al_equal(xar_case_k, "rt_b_str") || al_equal(xar_case_k, "rt_b_number_to_string") || al_equal(xar_case_k, "rt_b_symbol_to_string") || al_equal(xar_case_k, "rt_b_format_sexp") || al_equal(xar_case_k, "rt_b_format_program") || al_equal(xar_case_k, "rt_b_parse_lisp") || al_equal(xar_case_k, "rt_b_sha256") || al_equal(xar_case_k, "rt_b_hmac_sha256")) {
        return xaire_rt_text_op(rname, vals, dgen, agen, mem, astk);
      } else if (al_equal(xar_case_k, "rt_b_future")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_future",
          vals,
          xaire_ok_star_(
            (dc(xaire_deref(al_nth(int64_t{0}, vals), dgen)))(),
            al_if(al_truthy(xaire_tag_head_p(dc, al_sym("xaire-clo"))), [&]() { return al_values(true, al_list(xaire_wrap_arena(xaire_mk_fut(al_nth(int64_t{0}, vals)), astk))); }, [&]() { return xaire_trap("type", "rt_b_future expects closure"); })
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_futurep") || al_equal(xar_case_k, "rt_b_strbufp")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          [&]() -> AlVal {
            const auto kind = (al_equal(rname, "rt_b_strbufp") ? "strbuf" : "future");
            return xaire_ok_star_(
              (res(xaire_val_is_kind_p(al_head(vals), kind, dgen, mem)))(),
              al_values(true, al_list(al_if(al_truthy(res), [&]() { return true; }, [&]() { return nullptr; })))
            );
          }()
        );
      } else if (al_equal(xar_case_k, "rt_cons_slow") || al_equal(xar_case_k, "rt_b_cons")) {
        return xaire_req_arity(
          int64_t{2},
          rname,
          vals,
          al_values(true, al_list(xaire_wrap_arena(al_cons(al_nth(int64_t{0}, vals), al_nth(int64_t{1}, vals)), astk)))
        );
      } else if (al_equal(xar_case_k, "rt_f64_box")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_f64_box",
          vals,
          [&]() -> AlVal {
            const auto fv = xaire_unwrap_f64(al_nth(int64_t{0}, vals));
            if (al_is_f64(fv)) {
              return al_values(true, al_list(xaire_wrap_arena(fv, astk)));
            } else {
              return xaire_trap("type", "rt_f64_box expects f64");
            }
          }()
        );
      } else if (al_equal(xar_case_k, "rt_f64_unbox")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_f64_unbox",
          vals,
          xaire_ok_star_(
            (fv(xaire_rt_unbox_f64(al_nth(int64_t{0}, vals), dgen, mem)))(),
            al_values(true, al_list(xaire_mk_f64(fv)))
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_f64_vec_sum_u") || al_equal(xar_case_k, "rt_b_f64_vec_dot_u")) {
        const auto bname = (al_equal(rname, "rt_b_f64_vec_sum_u") ? "rt_b_f64_vec_sum" : "rt_b_f64_vec_dot");
        return xaire_ok_star_(
          (rs(xaire_call_packed_rt(bname, xaire_packed_rt_spec(bname), vals, st)))(),
          xaire_ok_star_(
            (fv(xaire_rt_unbox_f64(al_head(rs), dgen, mem)))(),
            al_values(true, al_list(xaire_mk_f64(fv)))
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_f64_vec_axpy_u") || al_equal(xar_case_k, "rt_fbip_f64_vec_axpy_u") || al_equal(xar_case_k, "rt_b_f64_vec_scale_u")) {
        const auto scale_p = al_equal(rname, "rt_b_f64_vec_scale_u");
        const auto bname = (al_truthy(scale_p) ? "rt_b_f64_vec_scale" : "rt_b_f64_vec_axpy");
        const auto fv = al_if((xaire_list_len(vals) == (al_truthy(scale_p) ? int64_t{2} : int64_t{3})), [&]() { return xaire_unwrap_f64(al_nth((al_truthy(scale_p) ? int64_t{1} : int64_t{0}), vals)); }, [&]() { return nullptr; });
        if (!al_is_f64(fv)) {
          return xaire_trap("type", al_cat(rname, " expects its operands and an f64 scalar"));
        } else {
          const auto bv = xaire_wrap_arena(fv, astk);
          return xaire_call_packed_rt(
            bname,
            xaire_packed_rt_spec(bname),
            al_if(al_truthy(scale_p), [&]() { return al_list(al_head(vals), bv); }, [&]() { return al_cons(bv, al_tail(vals)); }),
            st
          );
        }
      } else if (al_equal(xar_case_k, "rt_val_to_i64") || al_equal(xar_case_k, "rt_val_to_raw_i64")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (!al_is_int(dv)) {
                return xaire_trap("type", al_cat(rname, " expects integer"));
              } else if ((dv < int64_t{-9223372036854775807LL-1}) || (dv > int64_t{9223372036854775807LL})) {
                return xaire_trap(
                  "overflow",
                  (al_equal(rname, "rt_val_to_raw_i64") ? "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)" : "rt_val_to_i64 integer out of i64 range")
                );
              } else {
                return al_values(true, al_list(xaire_mk_i64(dv)));
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_i64_to_val") || al_equal(xar_case_k, "rt_w1d_i64_to_val")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          [&]() -> AlVal {
            const auto iv = xaire_unwrap_int(al_nth(int64_t{0}, vals));
            if (al_is_int(iv)) {
              return al_values(true, al_list(al_if(al_truthy(xaire_fixnum_p(iv)), [&]() { return iv; }, [&]() { return xaire_wrap_arena(iv, astk); })));
            } else {
              return xaire_trap("type", al_cat(rname, " expects i64"));
            }
          }()
        );
      } else if (al_equal(xar_case_k, "rt_u64_to_val") || al_equal(xar_case_k, "rt_w1d_u64_to_val")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          [&]() -> AlVal {
            const auto iv = xaire_unwrap_int(al_nth(int64_t{0}, vals));
            if (al_is_int(iv)) {
              const auto u = xaire_uwrap(iv, int64_t{64});
              return al_values(true, al_list(al_if(al_truthy(xaire_fixnum_p(u)), [&]() { return u; }, [&]() { return xaire_wrap_arena(u, astk); })));
            } else {
              return xaire_trap("type", al_cat(rname, " expects i64"));
            }
          }()
        );
      } else if (al_equal(xar_case_k, "rt_w1d_val_to_low_u64")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_w1d_val_to_low_u64",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            al_if((al_is_int(dv) && (!al_is_f64(dv))), [&]() { return al_values(true, al_list(xaire_mk_i64(xaire_i64_wrap(dv)))); }, [&]() { return xaire_trap("type", "Expected integer"); })
          )
        );
      } else if (al_equal(xar_case_k, "rt_w1d_in_nursery") || al_equal(xar_case_k, "rt_w1d_strbuf_writable") || al_equal(xar_case_k, "rt_w1d_vec_writable")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          al_values(true, al_list(xaire_mk_i64(int64_t{0})))
        );
      } else if (al_equal(xar_case_k, "rt_b_f64_add") || al_equal(xar_case_k, "rt_b_f64_sub") || al_equal(xar_case_k, "rt_b_f64_mul") || al_equal(xar_case_k, "rt_b_f64_div")) {
        return xaire_req_arity(
          int64_t{2},
          rname,
          vals,
          xaire_ok_star_(
            (fa(xaire_rt_unbox_f64(al_nth(int64_t{0}, vals), dgen, mem)))(fb(xaire_rt_unbox_f64(al_nth(int64_t{1}, vals), dgen, mem))),
            [&]() -> AlVal {
              const auto r = [&]() -> AlVal {
                const auto xar_case_k_2 = rname;
                if (al_equal(xar_case_k_2, "rt_b_f64_add")) {
                  return (fa + fb);
                } else if (al_equal(xar_case_k_2, "rt_b_f64_sub")) {
                  return (fa - fb);
                } else if (al_equal(xar_case_k_2, "rt_b_f64_mul")) {
                  return (fa * fb);
                } else {
                  return (fa / fb);
                }
              }();
              return al_values(true, al_list(xaire_wrap_arena(r, astk)));
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_f64_fma") || al_equal(xar_case_k, "rt_b_f32_fma") || al_equal(xar_case_k, "rt_b_f16_bits_to_f32") || al_equal(xar_case_k, "rt_b_f32_to_f16_bits")) {
        return xaire_call_rt_fpx(rname, vals, st);
      } else if (al_equal(xar_case_k, "rt_b_f64_sqrt") || al_equal(xar_case_k, "rt_b_f64_floor") || al_equal(xar_case_k, "rt_b_f64_ceil") || al_equal(xar_case_k, "rt_b_f64_trunc")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          xaire_ok_star_(
            (fa(xaire_rt_unbox_f64(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              const auto r = [&]() -> AlVal {
                const auto xar_case_k_2 = rname;
                if (al_equal(xar_case_k_2, "rt_b_f64_sqrt")) {
                  return f64sqrt(fa);
                } else if (al_equal(xar_case_k_2, "rt_b_f64_floor")) {
                  return al_f64_floor(fa);
                } else if (al_equal(xar_case_k_2, "rt_b_f64_ceil")) {
                  return al_f64_ceil(fa);
                } else {
                  return al_f64_trunc(fa);
                }
              }();
              return al_values(true, al_list(xaire_wrap_arena(r, astk)));
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_f64_lt") || al_equal(xar_case_k, "rt_b_f64_gt") || al_equal(xar_case_k, "rt_b_f64_eq")) {
        return xaire_req_arity(
          int64_t{2},
          rname,
          vals,
          xaire_ok_star_(
            (fa(xaire_rt_unbox_f64(al_nth(int64_t{0}, vals), dgen, mem)))(fb(xaire_rt_unbox_f64(al_nth(int64_t{1}, vals), dgen, mem))),
            [&]() -> AlVal {
              const auto res = [&]() -> AlVal {
                const auto xar_case_k_2 = rname;
                if (al_equal(xar_case_k_2, "rt_b_f64_lt")) {
                  return (fa < fb);
                } else if (al_equal(xar_case_k_2, "rt_b_f64_gt")) {
                  return (fa > fb);
                } else {
                  return (fa == fb);
                }
              }();
              return al_values(true, al_list(al_if(al_truthy(res), [&]() { return true; }, [&]() { return nullptr; })));
            }()
          )
        );
      } else {
        return xaire_call_rt_num_str(rname, vals, st);
      }
    }()
  );
}

/// Runtime routines for generic arithmetic/comparison, equality, vectors and string access,
/// falling through to `xaire-call-rt-conv` for unmatched names.
// local
// effects: !try
[[nodiscard]] AlVal xaire_call_rt_num_str(std::string rname, XaaeAnyList vals, XaaeState st) {
  return xaire_with_rt_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = rname;
      if (al_equal(xar_case_k, "rt_add2") || al_equal(xar_case_k, "rt_sub2") || al_equal(xar_case_k, "rt_mul2") || al_equal(xar_case_k, "rt_div2") || al_equal(xar_case_k, "rt_mod2") || al_equal(xar_case_k, "rt_b_add") || al_equal(xar_case_k, "rt_b_sub") || al_equal(xar_case_k, "rt_b_mul")) {
        return xaire_rt_num_binop(rname, vals, dgen, astk, mem);
      } else if (al_equal(xar_case_k, "rt_add2_fold") || al_equal(xar_case_k, "rt_sub2_fold") || al_equal(xar_case_k, "rt_mul2_fold")) {
        return xaire_rt_num_binop(xaire_rt_fold_base(rname), vals, dgen, astk, mem);
      } else if (al_equal(xar_case_k, "rt_b_lt") || al_equal(xar_case_k, "rt_b_le") || al_equal(xar_case_k, "rt_b_gt") || al_equal(xar_case_k, "rt_b_ge") || al_equal(xar_case_k, "rt_b_num_eq")) {
        return xaire_rt_num_cmp(rname, vals, dgen, mem);
      } else if (al_equal(xar_case_k, "rt_b_equal")) {
        return xaire_req_arity(
          int64_t{2},
          "rt_b_equal",
          vals,
          xaire_ok_star_(
            (eqr(
              xaire_deep_equal_wl(
                al_list(al_cons(al_nth(int64_t{0}, vals), al_nth(int64_t{1}, vals))),
                dgen,
                mem
              )
            ))(),
            al_values(true, al_list(al_if(al_truthy(eqr), [&]() { return true; }, [&]() { return nullptr; })))
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_numberp")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_numberp",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            al_values(true, al_list(al_if(((!al_truthy(xaire_raw_p(dv))) && al_is_int(dv)), [&]() { return true; }, [&]() { return nullptr; })))
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_vec")) {
        return al_values(true, al_list(xaire_wrap_arena(xaire_list_to_vec(vals), astk)));
      } else if (al_equal(xar_case_k, "rt_b_vec_make")) {
        return xaire_req_arity(
          int64_t{2},
          "rt_b_vec_make",
          vals,
          xaire_ok_star_(
            (dn(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            xaire_packed_apply(
              "rt_b_vec_make",
              vec_make,
              al_list(dn, al_nth(int64_t{1}, vals)),
              astk,
              mem
            )
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_list_to_vec")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_list_to_vec",
          vals,
          xaire_ok_star_(
            (elems(xaire_flatten_apply_tail(al_nth(int64_t{0}, vals), dgen, mem, nullptr)))(),
            al_if((xaire_list_len(elems) > int64_t{33554432}), [&]() { return xaire_trap("bounds", "rt_b_list_to_vec: vector size out of range"); }, [&]() { return al_values(true, al_list(xaire_wrap_arena(xaire_list_to_vec(elems), astk))); })
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_vec_len") || al_equal(xar_case_k, "rt_b_length")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              const auto vlen = xaire_vec_len_val(dv, mem);
              if (!al_is_null(vlen)) {
                return al_values(true, al_list(vlen));
              } else if (al_equal(rname, "rt_b_length") && al_is_str(dv)) {
                return al_values(true, al_list(al_len(dv)));
              } else if (al_equal(rname, "rt_b_length")) {
                return xaire_rt_list_length(dv, dgen, mem, int64_t{0});
              } else {
                return xaire_trap("type", "rt_b_vec_len expects vec or struct");
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_vec_ref")) {
        return xaire_req_arity(
          int64_t{2},
          "rt_b_vec_ref",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(rv(xaire_vec_ref_val(dv, al_nth(int64_t{1}, vals), "rt_b_vec_ref", mem, astk))),
            al_values(true, al_list(rv))
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_vec_set") || al_equal(xar_case_k, "rt_fbip_vec_set")) {
        return xaire_req_arity(
          int64_t{3},
          rname,
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (al_is_vec(dv)) {
                return xaire_ok_star_(
                  (idx(xaire_resolve_idx(al_nth(int64_t{1}, vals), al_len(dv), rname)))(),
                  al_values(true, al_list(xaire_wrap_arena(al_vec_set(dv, idx, al_nth(int64_t{2}, vals)), astk)))
                );
              } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-struct")))) {
                const auto fs = al_nth(int64_t{2}, dv);
                return xaire_ok_star_(
                  (idx(xaire_resolve_idx(al_nth(int64_t{1}, vals), xaire_list_len(fs), rname)))(),
                  al_values(true, al_list(
                    xaire_wrap_arena(
                      xaire_mk_struct(
                        al_nth(int64_t{1}, dv),
                        xaire_list_set(fs, idx, al_nth(int64_t{2}, vals))
                      ),
                      astk
                    )
                  ))
                );
              } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
                (al_nth(int64_t{2}, dv) == int64_t{5}) &&
                al_equal(xaire_href_hdr_kind(al_nth(int64_t{1}, dv), mem), int64_t{104})) {
                const auto addr = al_nth(int64_t{1}, dv);
                const auto vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
                return xaire_ok_star_(
                  (idx(xaire_resolve_idx(al_nth(int64_t{1}, vals), vlen, rname)))(),
                  [&]() -> AlVal {
                    const auto nv = xaire_list_to_vec(xaire_href_vec_to_list(mem, addr, int64_t{0}, vlen, nullptr));
                    return al_values(true, al_list(xaire_wrap_arena(al_vec_set(nv, idx, al_nth(int64_t{2}, vals)), astk)));
                  }()
                );
              } else {
                return xaire_trap("type", al_cat(rname, " expects vec or struct"));
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_vecx_append") || al_equal(xar_case_k, "rt_b_vecx_push") || al_equal(xar_case_k, "rt_b_vecx_sub") || al_equal(xar_case_k, "rt_b_vecx_take") || al_equal(xar_case_k, "rt_b_vecx_drop") || al_equal(xar_case_k, "rt_b_vecx_tail")) {
        return xaire_rt_vecx(rname, vals, st);
      } else if (al_equal(xar_case_k, "rt_b_string_eq_at")) {
        return xaire_rt_string_eq_at(vals, dgen, mem);
      } else if (al_equal(xar_case_k, "rt_b_string_join")) {
        return xaire_rt_string_join(vals, dgen, mem, astk);
      } else if (al_equal(xar_case_k, "rt_b_string_length")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_string_length",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            al_if(al_is_str(dv), [&]() { return al_values(true, al_list(al_len(dv))); }, [&]() { return xaire_trap("type", "rt_b_string_length expects string"); })
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_string_find")) {
        return xaire_rt_string_find(vals, dgen);
      } else if (al_equal(xar_case_k, "rt_b_char_code_at")) {
        return xaire_req_arity(
          int64_t{2},
          "rt_b_char_code_at",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (!al_is_str(dv)) {
                return xaire_trap("type", "rt_b_char_code_at expects string");
              } else {
                return xaire_ok_star_(
                  (idx(xaire_resolve_idx(al_nth(int64_t{1}, vals), al_len(dv), "rt_b_char_code_at")))(),
                  al_values(true, al_list(al_at(dv, idx)))
                );
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_string_ref")) {
        return xaire_req_arity(
          int64_t{2},
          "rt_b_string_ref",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (!al_is_str(dv)) {
                return xaire_trap("type", "rt_b_string_ref expects string");
              } else {
                return xaire_ok_star_(
                  (iv(xaire_req_fixnum(al_nth(int64_t{1}, vals), dgen, "rt_b_string_ref")))(idx(xaire_resolve_idx(iv, al_len(dv), "rt_b_string_ref"))),
                  al_values(true, al_list(xaire_wrap_arena(al_string_ref(dv, idx), astk)))
                );
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_char_code")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_char_code",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            al_if((!al_is_str(dv)), [&]() { return xaire_trap("type", "rt_b_char_code expects string"); }, [&]() { return al_values(true, al_list(al_if((al_len(dv) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(dv); }))); })
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_substring")) {
        return xaire_req_arity(
          int64_t{3},
          "rt_b_substring",
          vals,
          xaire_ok_star_(
            (ds(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (!al_is_str(ds)) {
                return xaire_trap("type", "rt_b_substring expects string");
              } else {
                return xaire_ok_star_(
                  (s0(xaire_req_fixnum(al_nth(int64_t{1}, vals), dgen, "rt_b_substring")))(e0(xaire_req_fixnum(al_nth(int64_t{2}, vals), dgen, "rt_b_substring"))),
                  [&]() -> AlVal {
                    const auto slen = al_len(ds);
                    const auto si = xaire_clamp_str_idx(s0, slen);
                    const auto ei = xaire_clamp_str_idx(e0, slen);
                    return al_values(true, al_list(
                      xaire_wrap_arena(
                        al_if((ei <= si), [&]() { return ""; }, [&]() { return al_sub(ds, si, ei); }),
                        astk
                      )
                    ));
                  }()
                );
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_string_downcase")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_string_downcase",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            al_if(al_is_str(dv), [&]() { return al_values(true, al_list(xaire_wrap_arena(al_string_downcase(dv), astk))); }, [&]() { return xaire_trap("type", "rt_b_string_downcase expects string"); })
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_bytes_ascii_upcase") || al_equal(xar_case_k, "rt_b_bytes_ascii_downcase")) {
        return xaire_req_arity(
          int64_t{1},
          rname,
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (!al_is_str(dv)) {
                return xaire_trap("type", "Expected string");
              } else if (al_equal(rname, "rt_b_bytes_ascii_upcase")) {
                return al_values(true, al_list(xaire_wrap_arena(bytes_ascii_upcase(dv), astk)));
              } else {
                return al_values(true, al_list(xaire_wrap_arena(bytes_ascii_downcase(dv), astk)));
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_string_to_number")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_string_to_number",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (!al_is_str(dv)) {
                return xaire_trap("type", "rt_b_string_to_number expects string");
              } else {
                const auto iv = al_int(dv);
                return al_values(true, al_list(al_if(al_truthy(xaire_fixnum_p(iv)), [&]() { return iv; }, [&]() { return xaire_wrap_arena(iv, astk); })));
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_string_to_symbol")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_string_to_symbol",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            al_if(al_is_str(dv), [&]() { return al_values(true, al_list(al_sym(dv))); }, [&]() { return xaire_trap("type", "rt_b_string_to_symbol expects string"); })
          )
        );
      } else {
        return xaire_call_rt_conv(rname, vals, st);
      }
    }()
  );
}

/// Runtime routines for symbol/int/f64 conversions, list `nth`/`reverse`, string append and map
/// construction/length, falling through to `xaire-call-rt-map`.
// local
// effects: !try
[[nodiscard]] AlVal xaire_call_rt_conv(std::string rname, XaaeAnyList vals, XaaeState st) {
  return xaire_with_rt_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = rname;
      if (al_equal(xar_case_k, "rt_b_sym")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_sym",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if ((!al_is_null(dv)) && al_is_sym(dv)) {
                return al_values(true, al_list(dv));
              } else if (al_is_str(dv)) {
                return al_values(true, al_list(al_sym(dv)));
              } else if (al_truthy(slicep(dv))) {
                return al_values(true, al_list(al_sym(slice_to_string(dv))));
              } else {
                return xaire_trap("type", "rt_b_sym expects symbol, string, or slice");
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_int")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_int",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (al_truthy(xaire_raw_p(dv))) {
                return xaire_trap("type", "rt_b_int expects number, f64, or string");
              } else if (al_is_int(dv) && (!al_is_f64(dv))) {
                return al_values(true, al_list(al_if(al_truthy(xaire_fixnum_p(dv)), [&]() { return dv; }, [&]() { return xaire_wrap_arena(dv, astk); })));
              } else if (al_is_str(dv)) {
                const auto iv = al_int(dv);
                return al_values(true, al_list(al_if(al_truthy(xaire_fixnum_p(iv)), [&]() { return iv; }, [&]() { return xaire_wrap_arena(iv, astk); })));
              } else if (al_is_f64(dv)) {
                return xaire_rt_f64_to_int(dv, astk);
              } else {
                return xaire_trap("type", "rt_b_int expects number, f64, or string");
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_f64")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_f64",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (al_truthy(xaire_raw_p(dv))) {
                return xaire_trap("type", "rt_b_f64 expects number or string");
              } else if (al_is_f64(dv)) {
                return al_values(true, al_list(xaire_wrap_arena(dv, astk)));
              } else if (al_is_int(dv) || al_is_str(dv)) {
                return al_values(true, al_list(xaire_wrap_arena(al_f64(dv), astk)));
              } else {
                return xaire_trap("type", "rt_b_f64 expects number or string");
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_f64_to_int")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_f64_to_int",
          vals,
          xaire_ok_star_(
            (fv(xaire_rt_unbox_f64(al_nth(int64_t{0}, vals), dgen, mem)))(),
            xaire_rt_f64_to_int(fv, astk)
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_f64_to_str")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_f64_to_str",
          vals,
          xaire_ok_star_(
            (dv(xaire_deref_live_href(al_nth(int64_t{0}, vals), dgen, agen)))(),
            [&]() -> AlVal {
              const auto [okf, fv] = xaire_rt_unbox_f64(dv, dgen, mem);
              if (al_truthy(okf)) {
                return al_values(true, al_list(xaire_wrap_arena(al_str(fv), astk)));
              } else if (al_truthy(xaire_tag_head_p(fv, al_sym("trap"))) &&
                al_equal(al_nth(int64_t{1}, fv), "type")) {
                return xaire_trap("type", "Expected integer");
              } else {
                return al_values(nullptr, fv);
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_f64_to_str_raw")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_f64_to_str_raw",
          vals,
          [&]() -> AlVal {
            const auto fv = xaire_unwrap_f64(al_nth(int64_t{0}, vals));
            if (al_is_f64(fv)) {
              return al_values(true, al_list(xaire_wrap_arena(al_str(fv), astk)));
            } else {
              return xaire_trap("type", "rt_f64_to_str_raw expects f64");
            }
          }()
        );
      } else if (al_equal(xar_case_k, "rt_b_nth")) {
        return xaire_req_arity(
          int64_t{2},
          "rt_b_nth",
          vals,
          xaire_ok_star_(
            (idx(xaire_req_fixnum(al_nth(int64_t{0}, vals), dgen, "rt_b_nth")))(),
            al_if((idx < int64_t{0}), [&]() { return al_values(true, al_list(nullptr)); }, [&]() { return xaire_rt_nth_loop(idx, al_nth(int64_t{1}, vals), dgen, mem); })
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_reverse")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_reverse",
          vals,
          xaire_ok_star_(
            (revl(xaire_rt_reverse_loop(al_nth(int64_t{0}, vals), nullptr, dgen, mem)))(),
            al_values(true, al_list(xaire_wrap_arena(revl, astk)))
          )
        );
      } else if (al_equal(xar_case_k, "rt_str_append2") || al_equal(xar_case_k, "rt_b_string_append")) {
        if (al_equal(rname, "rt_str_append2") && (!(xaire_list_len(vals) == int64_t{2}))) {
          return xaire_trap("arity", "rt_str_append2 expects 2 args");
        } else {
          return xaire_ok_star_(
            (dvals(xaire_deref_list(vals, dgen, nullptr)))(),
            al_if(xaire_all_strs_p(dvals), [&]() { return al_values(true, al_list(xaire_wrap_arena(al_bytes_concat(dvals), astk))); }, [&]() { return xaire_trap("type", al_cat(rname, " expects strings")); })
          );
        }
      } else if (al_equal(xar_case_k, "rt_b_make_map")) {
        return xaire_req_arity(
          int64_t{0},
          "rt_b_make_map",
          vals,
          al_values(true, al_list(xaire_wrap_arena(AlMap{}, astk)))
        );
      } else if (al_equal(xar_case_k, "rt_b_map_len")) {
        return xaire_req_arity(
          int64_t{1},
          "rt_b_map_len",
          vals,
          xaire_ok_star_(
            (dm(xaire_deref_live_href(al_nth(int64_t{0}, vals), dgen, agen)))(),
            [&]() -> AlVal {
              if (al_is_map(dm)) {
                return al_values(true, al_list(xaire_map_count(dm)));
              } else if (al_truthy(xaire_tag_head_p(dm, al_sym("xaire-href"))) &&
                (al_nth(int64_t{2}, dm) == int64_t{5}) &&
                al_equal(xaire_href_hdr_kind(al_nth(int64_t{1}, dm), mem), int64_t{168})) {
                return al_values(true, al_list(xaire_unwrap_int(xaire_mem_load(mem, (al_nth(int64_t{1}, dm) + int64_t{8}), "i64"))));
              } else {
                return xaire_trap("type", "Expected map");
              }
            }()
          )
        );
      } else {
        return xaire_call_rt_map(rname, vals, st);
      }
    }()
  );
}

/// Runtime routines for map get/has/put, FBIP reverse, string ranges and `rt_b_put`, then the
/// fixnum, packed-vector and byte-op fallbacks or an unknown-routine trap.
// local
// effects: !try
[[nodiscard]] AlVal xaire_call_rt_map(std::string rname, XaaeAnyList vals, XaaeState st) {
  return xaire_with_rt_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = rname;
      if (al_equal(xar_case_k, "rt_w1d_hash_seed")) {
        return xaire_req_arity(
          int64_t{0},
          "rt_w1d_hash_seed",
          vals,
          al_values(true, al_list(xaire_mk_i64(int64_t{0})))
        );
      } else if (al_equal(xar_case_k, "rt_b_map_get") || al_equal(xar_case_k, "rt_b_map_get_sym_raw") || al_equal(xar_case_k, "rt_b_map_get_raw")) {
        return xaire_req_arity(
          int64_t{2},
          rname,
          vals,
          xaire_ok_star_(
            (dm(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(_err(xaire_check_no_dead_wl(al_list(al_nth(int64_t{1}, vals)), dgen, agen)), dk(xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem))),
            al_if(al_is_map(dm), [&]() { return al_values(true, al_list(xaire_map_get_key(dm, dk, mem))); }, [&]() { return xaire_trap("type", al_cat(rname, " expects map")); })
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_map_has") || al_equal(xar_case_k, "rt_b_map_has_sym_raw") || al_equal(xar_case_k, "rt_b_map_has_raw")) {
        return xaire_req_arity(
          int64_t{2},
          rname,
          vals,
          xaire_ok_star_(
            (dm(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (!al_is_map(dm)) {
                return xaire_trap("type", al_cat(rname, " expects map"));
              } else {
                return xaire_ok_star_(
                  (_err(xaire_check_no_dead_wl(al_list(al_nth(int64_t{1}, vals)), dgen, agen)))(dk(xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem))),
                  al_values(true, al_list(al_if(al_has(dm, xaire_map_key(dk, mem)), [&]() { return true; }, [&]() { return nullptr; })))
                );
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_map_put") || al_equal(xar_case_k, "rt_fbip_map_put")) {
        return xaire_req_arity(
          int64_t{3},
          rname,
          vals,
          xaire_ok_star_(
            (dm(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(_err(xaire_check_no_dead_wl(al_list(al_nth(int64_t{1}, vals)), dgen, agen)), dk(xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem))),
            al_if(al_is_map(dm), [&]() { return al_values(true, al_list(xaire_wrap_arena(xaire_map_put_key(dm, dk, al_nth(int64_t{2}, vals), mem), astk))); }, [&]() { return xaire_trap("type", al_cat(rname, " expects map")); })
          )
        );
      } else if (al_equal(xar_case_k, "rt_fbip_reverse")) {
        if ((xaire_list_len(vals) < int64_t{1}) || (xaire_list_len(vals) > int64_t{2})) {
          return xaire_trap("arity", "rt_fbip_reverse expects 1 or 2 args");
        } else {
          const auto tail = al_if((xaire_list_len(vals) >= int64_t{2}), [&]() { return al_nth(int64_t{1}, vals); }, [&]() { return nullptr; });
          return xaire_ok_star_(
            (revl(xaire_rev_append_deref(al_nth(int64_t{0}, vals), tail, dgen, mem)))(),
            al_values(true, al_list(xaire_wrap_arena(revl, astk)))
          );
        }
      } else if (al_equal(xar_case_k, "rt_slice_chk") || al_equal(xar_case_k, "rt_str_range_to_str") || al_equal(xar_case_k, "rt_str_range_to_sym")) {
        return xaire_req_arity(
          int64_t{3},
          rname,
          vals,
          xaire_ok_star_(
            (rinfo(
              xaire_check_str_range(
                al_nth(int64_t{0}, vals),
                al_nth(int64_t{1}, vals),
                al_nth(int64_t{2}, vals),
                dgen,
                rname
              )
            ))(),
            [&]() -> AlVal {
              const auto xar_case_k_2 = rname;
              if (al_equal(xar_case_k_2, "rt_slice_chk")) {
                return al_values(true, al_list(nullptr));
              } else if (al_equal(xar_case_k_2, "rt_str_range_to_str")) {
                return al_values(true, al_list(
                  xaire_wrap_arena(
                    al_sub(al_nth(int64_t{0}, rinfo), al_nth(int64_t{1}, rinfo), al_nth(int64_t{2}, rinfo)),
                    astk
                  )
                ));
              } else {
                return al_values(true, al_list(al_sym(al_sub(al_nth(int64_t{0}, rinfo), al_nth(int64_t{1}, rinfo), al_nth(int64_t{2}, rinfo)))));
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_map_get_str_range")) {
        return xaire_req_arity(
          int64_t{4},
          "rt_map_get_str_range",
          vals,
          xaire_ok_star_(
            (dm(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (!al_is_map(dm)) {
                return xaire_trap("type", "rt_map_get_str_range expects map");
              } else {
                return xaire_ok_star_(
                  (rinfo(
                    xaire_check_str_range(
                      al_nth(int64_t{1}, vals),
                      al_nth(int64_t{2}, vals),
                      al_nth(int64_t{3}, vals),
                      dgen,
                      rname
                    )
                  ))(),
                  al_values(true, al_list(xaire_mkv_val(al_get(dm, al_sub(al_nth(int64_t{0}, rinfo), al_nth(int64_t{1}, rinfo), al_nth(int64_t{2}, rinfo))))))
                );
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_str_range_eq")) {
        return xaire_req_arity(
          int64_t{4},
          "rt_str_range_eq",
          vals,
          xaire_ok_star_(
            (rinfo(
              xaire_check_str_range(
                al_nth(int64_t{0}, vals),
                al_nth(int64_t{1}, vals),
                al_nth(int64_t{2}, vals),
                dgen,
                rname
              )
            ))(d4(xaire_deref(al_nth(int64_t{3}, vals), dgen))),
            [&]() -> AlVal {
              if (al_is_str(d4) || al_truthy(slicep(d4))) {
                const auto s4 = al_if(al_truthy(slicep(d4)), [&]() { return slice_to_string(d4); }, [&]() { return d4; });
                return al_values(true, al_list(al_if(al_equal(al_sub(al_nth(int64_t{0}, rinfo), al_nth(int64_t{1}, rinfo), al_nth(int64_t{2}, rinfo)), s4), [&]() { return true; }, [&]() { return nullptr; })));
              } else {
                return al_values(true, al_list(nullptr));
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "rt_b_put")) {
        return xaire_req_arity(
          int64_t{3},
          "rt_b_put",
          vals,
          xaire_ok_star_(
            (coll(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
            [&]() -> AlVal {
              if (al_is_map(coll)) {
                return xaire_ok_star_(
                  (_err(xaire_check_no_dead_wl(al_list(al_nth(int64_t{1}, vals)), dgen, agen)))(dk(xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem))),
                  al_values(true, al_list(xaire_wrap_arena(xaire_map_put_key(coll, dk, al_nth(int64_t{2}, vals), mem), astk)))
                );
              } else if (al_is_vec(coll)) {
                return xaire_ok_star_(
                  (idx(xaire_resolve_idx(al_nth(int64_t{1}, vals), al_len(coll), "rt_b_put")))(),
                  al_values(true, al_list(xaire_wrap_arena(al_vec_set(coll, idx, al_nth(int64_t{2}, vals)), astk)))
                );
              } else if (al_is_vec(coll) ||
                al_is_vec(coll) ||
                al_is_vec(coll) ||
                al_is_vec(coll) ||
                al_is_vec(coll)) {
                return xaire_call_packed_rt(rname, al_cons(int64_t{3}, put), vals, st);
              } else {
                return xaire_trap("type", "rt_b_put expects map or vec");
              }
            }()
          )
        );
      } else {
        if (al_string_eq_at(rname, int64_t{0}, "rt_b_fx")) {
          const auto op = xaire_rt_fx_name(rname);
          if (al_is_null(op)) {
            return xaire_trap("user", al_cat("unknown runtime routine: ", rname));
          } else {
            return xaire_rt_fx(op, vals, dgen);
          }
        } else {
          const auto pspec = xaire_packed_rt_spec(rname);
          if (!al_is_null(pspec)) {
            return xaire_call_packed_rt(rname, pspec, vals, st);
          } else {
            const auto bspec = xaire_byte_op(rname);
            if (al_is_null(bspec)) {
              return xaire_trap("user", al_cat("unknown runtime routine: ", rname));
            } else {
              return xaire_call_byte_op(bspec, vals, st);
            }
          }
        }
      }
    }()
  );
}

/// Checks that every element in a list is a host string for string concatenation routines.
[[nodiscard]] bool xaire_all_strs_p(XaaeAnyList xs) {
  return al_truthy(xaire_list_every(
    [=](AlVal x) -> bool {
      return al_is_str(x);
    },
    xs
  ));
}

/// Dereferences every element of a list against `dead-gens`, trapping immediately on any dead arena object.
[[nodiscard]] std::tuple<bool, AlVal> xaire_deref_list(XaaeAnyList xs, XaaeGenSet dead_gens, XaaeAnyList acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(true, al_reverse(acc));
  } else {
    const auto [ok, dv] = xaire_deref(al_head(xs), dead_gens);
    if (al_is_null(ok)) {
      return std::make_tuple(false, dv);
    } else {
      return xaire_deref_list(al_tail(xs), dead_gens, al_cons(dv, acc));
    }
  }
}

/// Check integer index (raw i64 or val int) and support negative indexing
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_resolve_idx(AlVal iv, int64_t len_n, std::string opname) {
  const auto idx = xaire_unwrap_strict_int(iv);
  if (al_is_null(idx)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(opname, ": index must be integer")));
  } else {
    const auto idx1 = al_if((idx < int64_t{0}), [&]() { return (len_n + idx); }, [&]() { return idx; });
    if ((idx1 < int64_t{0}) || (idx1 >= len_n)) {
      return std::make_tuple(nullptr, al_list(
        al_sym("trap"),
        "bounds",
        al_cat(opname, ": index ", al_cat(al_str(idx), al_cat(" out of bounds [0..", al_cat(al_str(len_n), ")"))))
      ));
    } else {
      return std::make_tuple(true, idx1);
    }
  }
}

/// Evaluate generic AIR-H arithmetic with the same integer/f64 split as native code.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_eval_h_num_op(std::string op, AlVal a, AlVal b, XaaeArenaStack astk) {
  if (al_is_f64(a) && al_is_f64(b) && (!(al_equal(op, "h.mod")))) {
    return std::make_tuple(true, xaire_boxed_f64_binop(op, a, b, astk));
  } else if ((!al_is_int(a)) || (!al_is_int(b))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(op, ": expected integer operands")));
  } else if (al_equal(op, "h.add")) {
    const auto r = (a + b);
    return std::make_tuple(true, al_if(al_truthy(xaire_fixnum_p(r)), [&]() { return r; }, [&]() { return xaire_wrap_arena(r, astk); }));
  } else if (al_equal(op, "h.sub")) {
    const auto r = (a - b);
    return std::make_tuple(true, al_if(al_truthy(xaire_fixnum_p(r)), [&]() { return r; }, [&]() { return xaire_wrap_arena(r, astk); }));
  } else if (al_equal(op, "h.mul")) {
    const auto r = (a * b);
    return std::make_tuple(true, al_if(al_truthy(xaire_fixnum_p(r)), [&]() { return r; }, [&]() { return xaire_wrap_arena(r, astk); }));
  } else if (al_equal(op, "h.div")) {
    if (b == int64_t{0}) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "div0", "h.div division by zero"));
    } else {
      const auto r = al_div(a, b);
      return std::make_tuple(true, al_if(al_truthy(xaire_fixnum_p(r)), [&]() { return r; }, [&]() { return xaire_wrap_arena(r, astk); }));
    }
  } else if (al_equal(op, "h.mod")) {
    if (b == int64_t{0}) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "div0", "h.mod division by zero"));
    } else {
      const auto r = al_mod(a, b);
      return std::make_tuple(true, al_if(al_truthy(xaire_fixnum_p(r)), [&]() { return r; }, [&]() { return xaire_wrap_arena(r, astk); }));
    }
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", al_cat("unknown h num op ", op)));
  }
}

/// Evaluates 61-bit wrapping fixnum arithmetic and bitwise/shift-mod-64 ops (`h.fx.*`), trapping on non-fixnums or div0.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_eval_h_fx_op(std::string op, AlVal a, AlVal b) {
  if ((!al_truthy(xaire_fixnum_p(a))) || (!al_truthy(xaire_fixnum_p(b)))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(op, ": expected fixnum operands")));
  } else if (al_equal(op, "h.fx.add")) {
    return std::make_tuple(true, xaire_fx_wrap((a + b)));
  } else if (al_equal(op, "h.fx.sub")) {
    return std::make_tuple(true, xaire_fx_wrap((a - b)));
  } else if (al_equal(op, "h.fx.mul")) {
    return std::make_tuple(true, xaire_fx_wrap((a * b)));
  } else if (al_equal(op, "h.fx.div")) {
    if (b == int64_t{0}) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "div0", "h.fx.div division by zero"));
    } else {
      return std::make_tuple(true, xaire_fx_wrap(al_div(a, b)));
    }
  } else if (al_equal(op, "h.fx.mod")) {
    if (b == int64_t{0}) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "div0", "h.fx.mod division by zero"));
    } else {
      return std::make_tuple(true, xaire_fx_wrap(al_mod(a, b)));
    }
  } else if (al_equal(op, "h.fx.and")) {
    return std::make_tuple(true, (a & b));
  } else if (al_equal(op, "h.fx.or")) {
    return std::make_tuple(true, (a | b));
  } else if (al_equal(op, "h.fx.xor")) {
    return std::make_tuple(true, (a ^ b));
  } else if (al_equal(op, "h.fx.shl")) {
    return std::make_tuple(true, al_shl(a, (b & int64_t{63})));
  } else if (al_equal(op, "h.fx.shr")) {
    return std::make_tuple(true, al_shr(a, (b & int64_t{63})));
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", al_cat("unknown h.fx op ", op)));
  }
}

/// Evaluate AIR-H identity, deep equality, and fixnum or generic numeric comparisons.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_eval_h_cmp(std::string op, AlVal a, AlVal b, XaaeGenSet dead_gens, XaaeMemMap mem) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, "h.eq") || al_equal(xar_case_k, "h.ne")) {
    const auto same = [&]() -> AlVal {
      if (al_truthy(xaire_tag_head_p(a, al_sym("xaire-href"))) &&
        al_truthy(xaire_tag_head_p(b, al_sym("xaire-href")))) {
        return ((al_nth(int64_t{1}, a) == al_nth(int64_t{1}, b)) &&
          (al_nth(int64_t{2}, a) == al_nth(int64_t{2}, b)));
      } else {
        return al_eq(a, b);
      }
    }();
    return std::make_tuple(true, xaire_mk_b1(al_if(al_equal(op, "h.eq"), [&]() { return same; }, [&]() { return (!al_truthy(same)); })));
  } else if (al_equal(xar_case_k, "h.equal")) {
    return xaire_ok_star_(
      (eqr(xaire_deep_equal_wl(al_list(al_cons(a, b)), dead_gens, mem)))(),
      al_values(true, xaire_mk_b1(eqr))
    );
  } else if (al_equal(xar_case_k, "h.fx.eq") || al_equal(xar_case_k, "h.fx.lt") || al_equal(xar_case_k, "h.fx.le") || al_equal(xar_case_k, "h.fx.gt") || al_equal(xar_case_k, "h.fx.ge")) {
    if ((!al_truthy(xaire_fixnum_p(a))) || (!al_truthy(xaire_fixnum_p(b)))) {
      return xaire_trap("type", al_cat(op, ": expected fixnum operands"));
    } else {
      return std::make_tuple(true, xaire_mk_b1(
        [&]() -> AlVal {
          const auto xar_case_k_2 = op;
          if (al_equal(xar_case_k_2, "h.fx.eq")) {
            return (a == b);
          } else if (al_equal(xar_case_k_2, "h.fx.lt")) {
            return (a < b);
          } else if (al_equal(xar_case_k_2, "h.fx.le")) {
            return (a <= b);
          } else if (al_equal(xar_case_k_2, "h.fx.gt")) {
            return (a > b);
          } else {
            return (a >= b);
          }
        }()
      ));
    }
  } else {
    return xaire_ok_star_(
      (aa(xaire_deref_mem(a, dead_gens, mem)))(bb(xaire_deref_mem(b, dead_gens, mem))),
      [&]() -> AlVal {
        if (al_is_int(aa) && al_is_int(bb)) {
          return al_values(true, xaire_mk_b1(
            [&]() -> AlVal {
              const auto xar_case_k_2 = op;
              if (al_equal(xar_case_k_2, "h.num.eq")) {
                return (aa == bb);
              } else if (al_equal(xar_case_k_2, "h.lt")) {
                return (aa < bb);
              } else if (al_equal(xar_case_k_2, "h.le")) {
                return (aa <= bb);
              } else if (al_equal(xar_case_k_2, "h.gt")) {
                return (aa > bb);
              } else if (al_equal(xar_case_k_2, "h.ge")) {
                return (aa >= bb);
              } else {
                return nullptr;
              }
            }()
          ));
        } else if ((al_equal(op, "h.num.eq") || al_equal(op, "h.lt") || al_equal(op, "h.gt")) &&
          al_is_f64(aa) &&
          al_is_f64(bb)) {
          return al_values(true, xaire_mk_b1(xaire_boxed_f64_cmp(op, aa, bb)));
        } else {
          return xaire_trap("type", al_cat(op, ": expected integer operands"));
        }
      }()
    );
  }
}

/// Evaluates width-masked AIR-L binary integer ops, including `l.sdiv`/`l.srem` INT64_MIN/-1
/// edge cases, 128-bit high-half multiplies (`l.mulh`/`l.umulh`), and `l.rotr32`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_eval_l_int2(std::string op, AlVal a, AlVal b, int64_t w) {
  const auto wty = al_if((w == int64_t{64}), [&]() { return "i64"; }, [&]() { return al_cat("i", al_str(w)); });
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, "l.add")) {
    return std::make_tuple(true, xaire_mk_int_typed((a + b), wty));
  } else if (al_equal(xar_case_k, "l.sub")) {
    return std::make_tuple(true, xaire_mk_int_typed((a - b), wty));
  } else if (al_equal(xar_case_k, "l.mul")) {
    return std::make_tuple(true, xaire_mk_int_typed((a * b), wty));
  } else if (al_equal(xar_case_k, "l.and")) {
    return std::make_tuple(true, xaire_mk_int_typed(xaire_u64_and(a, b), wty));
  } else if (al_equal(xar_case_k, "l.or")) {
    return std::make_tuple(true, xaire_mk_int_typed(xaire_u64_or(a, b), wty));
  } else if (al_equal(xar_case_k, "l.xor")) {
    return std::make_tuple(true, xaire_mk_int_typed(xaire_u64_xor(a, b), wty));
  } else if (al_equal(xar_case_k, "l.shl")) {
    return std::make_tuple(true, xaire_mk_i64(xaire_int_wrap((xaire_uwrap(a, w) * xaire_pow2(al_mod(b, int64_t{64}))), w)));
  } else if (al_equal(xar_case_k, "l.shr")) {
    return std::make_tuple(true, xaire_mk_i64(xaire_int_wrap(al_div(xaire_uwrap(a, w), xaire_pow2(al_mod(b, int64_t{64}))), w)));
  } else if (al_equal(xar_case_k, "l.sar")) {
    return std::make_tuple(true, xaire_mk_i64(xaire_int_wrap(al_div(xaire_int_wrap(a, w), xaire_pow2(al_mod(b, int64_t{64}))), w)));
  } else if (al_equal(xar_case_k, "l.sdiv") || al_equal(xar_case_k, "l.srem")) {
    const auto sa = xaire_int_wrap(a, w);
    const auto sb = xaire_int_wrap(b, w);
    const auto wmin = (int64_t{0} - xaire_pow2((w - int64_t{1})));
    if (sb == int64_t{0}) {
      return xaire_trap("div0", al_cat(op, " division by zero"));
    } else if ((sa == wmin) && (sb == int64_t{-1})) {
      return std::make_tuple(true, xaire_mk_i64(al_if(al_equal(op, "l.sdiv"), [&]() { return wmin; }, [&]() { return int64_t{0}; })));
    } else {
      return std::make_tuple(true, xaire_mk_i64(
        xaire_int_wrap(
          al_if(al_equal(op, "l.sdiv"), [&]() { return xaire_trunc_div(sa, sb); }, [&]() { return xaire_trunc_rem(sa, sb); }),
          w
        )
      ));
    }
  } else if (al_equal(xar_case_k, "l.udiv") || al_equal(xar_case_k, "l.urem")) {
    const auto ua = xaire_uwrap(a, w);
    const auto ub = xaire_uwrap(b, w);
    if (ub == int64_t{0}) {
      return xaire_trap("div0", al_cat(op, " division by zero"));
    } else {
      return std::make_tuple(true, xaire_mk_i64(
        xaire_int_wrap(
          al_if(al_equal(op, "l.udiv"), [&]() { return al_div(ua, ub); }, [&]() { return al_mod(ua, ub); }),
          w
        )
      ));
    }
  } else if (al_equal(xar_case_k, "l.mulh")) {
    return std::make_tuple(true, xaire_mk_i64(xaire_i64_wrap(al_div((xaire_i64_wrap(a) * xaire_i64_wrap(b)), xaire_u64_mod()))));
  } else if (al_equal(xar_case_k, "l.umulh")) {
    return std::make_tuple(true, xaire_mk_i64(xaire_i64_wrap(al_div((xaire_uwrap(a, int64_t{64}) * xaire_uwrap(b, int64_t{64})), xaire_u64_mod()))));
  } else if (al_equal(xar_case_k, "l.rotr32")) {
    return std::make_tuple(true, xaire_mk_i64(xaire_rotr32(a, b, w)));
  } else {
    return xaire_trap("user", al_cat("unknown l int2 op ", op));
  }
}

/// Maps a host boxed tag-5 value (vec, struct, map, f64, typed vecs, etc.) to its Alien heap header subtag byte.
[[nodiscard]] AlVal xaire_host_tag5_subtag(auto dv) {
  if (al_is_vec(dv)) {
    return int64_t{104};
  } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-struct")))) {
    const auto ki = xaire_kind_info(al_nth(int64_t{1}, dv));
    if (al_is_null(ki)) {
      return int64_t{104};
    } else {
      return al_nth(int64_t{0}, ki);
    }
  } else if (al_is_map(dv)) {
    return int64_t{168};
  } else if (al_is_f64(dv)) {
    return int64_t{216};
  } else if (al_truthy(slicep(dv))) {
    return int64_t{200};
  } else if (al_truthy(strbufp(dv))) {
    return int64_t{208};
  } else if (al_is_vec(dv)) {
    return int64_t{56};
  } else if (al_is_vec(dv)) {
    return int64_t{88};
  } else if (al_is_vec(dv)) {
    return int64_t{136};
  } else if (al_is_vec(dv)) {
    return int64_t{184};
  } else if (al_is_vec(dv)) {
    return int64_t{248};
  } else if (al_is_pid(dv)) {
    return int64_t{72};
  } else if (al_is_future(dv) || al_truthy(xaire_tag_head_p(dv, al_sym("xaire-fut")))) {
    return int64_t{176};
  } else {
    return nullptr;
  }
}

/// Fast-path `l.load*` over host-represented boxed values (pairs, closures, f64, vecs, strings, maps, headers at -5).
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_host_load_shortcut(std::string op, AlVal mty, AlVal base, AlVal off, XaaeGenSet dgen) {
  if (!(al_equal(op, "l.load") || al_equal(op, "l.load.imm") || al_equal(op, "l.load.vol"))) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto [okd, dv] = xaire_deref(base, dgen);
    if (al_is_null(okd)) {
      return std::make_tuple(al_sym("err"), dv);
    } else if (al_is_pair(dv) && (!al_truthy(xaire_raw_p(dv))) && (!al_truthy(xaire_special_val_p(dv)))) {
      if (off == int64_t{7}) {
        return std::make_tuple(true, al_head(dv));
      } else if (off == int64_t{15}) {
        return std::make_tuple(true, al_tail(dv));
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-clo")))) {
      if ((off >= int64_t{36}) && (al_mod((off - int64_t{36}), int64_t{8}) == int64_t{0})) {
        const auto idx = al_div((off - int64_t{36}), int64_t{8});
        const auto caps = al_nth(int64_t{2}, dv);
        if ((idx >= int64_t{0}) && (idx < xaire_list_len(caps))) {
          return std::make_tuple(true, al_nth(idx, caps));
        } else {
          return std::make_tuple(nullptr, nullptr);
        }
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    } else if (al_is_f64(dv) && (off == int64_t{3})) {
      return std::make_tuple(true, xaire_mk_f64(dv));
    } else if (al_is_vec(dv) && (off == int64_t{3})) {
      return std::make_tuple(true, xaire_mk_i64(al_len(dv)));
    } else if (al_is_vec(dv) &&
      (off >= int64_t{11}) &&
      (al_mod((off - int64_t{11}), int64_t{8}) == int64_t{0})) {
      const auto idx = al_div((off - int64_t{11}), int64_t{8});
      if ((idx >= int64_t{0}) && (idx < al_len(dv))) {
        return std::make_tuple(true, al_vec_ref(dv, idx));
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    } else if (al_is_vec(dv) && (off == int64_t{3})) {
      return std::make_tuple(true, xaire_mk_i64(al_len(dv)));
    } else if (al_is_vec(dv) &&
      al_equal(mty, "i64") &&
      (off >= int64_t{11}) &&
      (al_mod((off - int64_t{11}), int64_t{8}) == int64_t{0})) {
      const auto idx = al_div((off - int64_t{11}), int64_t{8});
      if ((idx >= int64_t{0}) && (idx < al_len(dv))) {
        return std::make_tuple(true, xaire_mk_i64(al_vec_ref(dv, idx)));
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    } else if (al_is_vec(dv) && (off == int64_t{3})) {
      return std::make_tuple(true, xaire_mk_i64(al_len(dv)));
    } else if (al_is_vec(dv) &&
      al_equal(mty, "f64") &&
      (off >= int64_t{11}) &&
      (al_mod((off - int64_t{11}), int64_t{8}) == int64_t{0})) {
      const auto idx = al_div((off - int64_t{11}), int64_t{8});
      if ((idx >= int64_t{0}) && (idx < al_len(dv))) {
        return std::make_tuple(true, xaire_mk_f64(al_vec_ref(dv, idx)));
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    } else if (al_is_vec(dv) && (off == int64_t{3})) {
      return std::make_tuple(true, xaire_mk_i64(al_len(dv)));
    } else if (al_is_vec(dv) && (off == int64_t{3})) {
      return std::make_tuple(true, xaire_mk_i64(al_len(dv)));
    } else if (al_is_vec(dv) && (off == int64_t{3})) {
      return std::make_tuple(true, xaire_mk_i64(al_len(dv)));
    } else if (al_is_str(dv) && (off == int64_t{6})) {
      return std::make_tuple(true, xaire_mk_i64(al_len(dv)));
    } else if (al_is_str(dv) && al_equal(mty, "i8") && (off >= int64_t{14})) {
      const auto idx = (off - int64_t{14});
      if ((idx >= int64_t{0}) && (idx < al_len(dv))) {
        return std::make_tuple(true, xaire_mk_int_typed(al_at(dv, idx), "i8"));
      } else if (idx == al_len(dv)) {
        return std::make_tuple(true, xaire_mk_int_typed(int64_t{0}, "i8"));
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    } else if (al_is_str(dv) &&
      al_equal(mty, "i64") &&
      (off >= int64_t{14}) &&
      ((off - int64_t{14}) < al_len(dv))) {
      return std::make_tuple(true, xaire_mk_i64(xaire_str_word(dv, (off - int64_t{14}), int64_t{0}, int64_t{1}, int64_t{0})));
    } else if (al_is_str(dv) && (al_equal(mty, "i16") || al_equal(mty, "i32") || al_equal(mty, "i64"))) {
      const auto word = xaire_host_str_load(
        dv,
        (off + int64_t{2}),
        xaire_type_bytes(mty),
        int64_t{0},
        int64_t{0}
      );
      if (al_is_null(word)) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        return std::make_tuple(true, xaire_mk_int_typed(word, mty));
      }
    } else if (al_is_str(dv) &&
      (al_equal(mty, "f64") || al_equal(mty, "f32")) &&
      (off >= int64_t{14}) &&
      (((off - int64_t{14}) + (al_equal(mty, "f64") ? int64_t{8} : int64_t{4})) <= al_len(dv))) {
      return std::make_tuple(true, xaire_mk_f64(al_if(al_equal(mty, "f64"), [&]() { return bytes_f64_at(dv, (off - int64_t{14})); }, [&]() { return bytes_f32_at(dv, (off - int64_t{14})); })));
    } else if (al_is_map(dv) && (off == int64_t{3})) {
      return std::make_tuple(true, xaire_mk_i64(xaire_map_count(dv)));
    } else if (al_is_map(dv) && (off == int64_t{11})) {
      if (xaire_map_count(dv) == int64_t{0}) {
        return std::make_tuple(true, nullptr);
      } else {
        return std::make_tuple(true, al_list(al_sym("xaire-hamt-fallback")));
      }
    } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-hamt-fallback"))) && (off == int64_t{3})) {
      return std::make_tuple(true, xaire_mk_i64(int64_t{4294967296LL}));
    } else if ((al_eq(dv, true) || ((!al_is_null(dv)) && al_is_sym(dv))) &&
      al_equal(mty, "val") &&
      (off == int64_t{5})) {
      return std::make_tuple(true, al_if(al_eq(dv, true), [&]() { return "t"; }, [&]() { return al_string_downcase(al_str(dv)); }));
    } else if ((!al_is_null(dv)) && al_is_sym(dv) && (off == int64_t{13})) {
      return std::make_tuple(true, xaire_mk_i64(int64_t{0}));
    } else if (off == int64_t{-5}) {
      const auto st5 = xaire_host_tag5_subtag(dv);
      if (al_is_null(st5)) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        const auto totb = [&]() -> AlVal {
          if (al_is_vec(dv)) {
            return (int64_t{16} + (al_len(dv) * int64_t{8}));
          } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-struct")))) {
            if (al_equal(al_nth(int64_t{1}, dv), "vec")) {
              return (int64_t{16} + (xaire_list_len(al_nth(int64_t{2}, dv)) * int64_t{8}));
            } else {
              return ((int64_t{1} + xaire_list_len(al_nth(int64_t{2}, dv))) * int64_t{8});
            }
          } else {
            return int64_t{16};
          }
        }();
        return std::make_tuple(true, xaire_mk_i64(((totb * int64_t{256}) + st5)));
      }
    } else {
      return std::make_tuple(nullptr, nullptr);
    }
  }
}

/// Byte at object offset `o` of a host string's heap image (header word, length word, payload, NUL terminator), or nil
/// outside the object.
// local
[[nodiscard]] AlVal xaire_host_str_byte(std::string s, int64_t o) {
  const auto n = al_len(s);
  if ((o < int64_t{0}) || (o > (int64_t{16} + n))) {
    return nullptr;
  } else if (o < int64_t{8}) {
    return al_mod(al_div(((((n + int64_t{24}) - al_mod((n + int64_t{24}), int64_t{8})) * int64_t{256}) + int64_t{16}), xaire_pow2((int64_t{8} * o))), int64_t{256});
  } else if (o < int64_t{16}) {
    return al_mod(al_div(n, xaire_pow2((int64_t{8} * (o - int64_t{8})))), int64_t{256});
  } else if (o < (int64_t{16} + n)) {
    return al_at(s, (o - int64_t{16}));
  } else {
    return int64_t{0};
  }
}

/// Little-endian `w`-byte word at object offset `o` of a host string's heap image (the unaligned word loads read the
/// length word and payload), or nil when any byte lies outside the object.
// local
[[nodiscard]] AlVal xaire_host_str_load(std::string s, int64_t o, int64_t w, int64_t k, AlVal acc) {
  if (k >= w) {
    return acc;
  } else {
    const auto b = xaire_host_str_byte(s, (o + k));
    if (al_is_null(b)) {
      return nullptr;
    } else {
      return xaire_host_str_load(
        s,
        o,
        w,
        (k + int64_t{1}),
        (acc + (b * xaire_pow2((int64_t{8} * k))))
      );
    }
  }
}

/// Fast-path indexed `l.loadx` over host vectors (scale 8, disp 11) and strings (i8 payload bytes; i16, i32 and i64
/// words anywhere in the string object; f64 and f32 payload floats, f32 held widened like every interpreted f32).
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_host_loadx_shortcut(AlVal base, AlVal idx, AlVal scale, AlVal disp, AlVal mty, XaaeGenSet dgen) {
  const auto [okd, dv] = xaire_deref(base, dgen);
  if (al_is_null(okd)) {
    return std::make_tuple(al_sym("err"), dv);
  } else if (al_is_vec(dv) &&
    al_equal(mty, "val") &&
    (scale == int64_t{8}) &&
    (disp == int64_t{11}) &&
    (idx >= int64_t{0}) &&
    (idx < al_len(dv))) {
    return std::make_tuple(true, al_vec_ref(dv, idx));
  } else if (al_is_vec(dv) &&
    al_equal(mty, "i64") &&
    (scale == int64_t{8}) &&
    (disp == int64_t{11}) &&
    (idx >= int64_t{0}) &&
    (idx < al_len(dv))) {
    return std::make_tuple(true, xaire_mk_i64(al_vec_ref(dv, idx)));
  } else if (al_is_vec(dv) &&
    al_equal(mty, "f64") &&
    (scale == int64_t{8}) &&
    (disp == int64_t{11}) &&
    (idx >= int64_t{0}) &&
    (idx < al_len(dv))) {
    return std::make_tuple(true, xaire_mk_f64(al_vec_ref(dv, idx)));
  } else if (al_is_str(dv) &&
    al_equal(mty, "i8") &&
    (scale == int64_t{1}) &&
    ((idx + (disp - int64_t{14})) >= int64_t{0}) &&
    ((idx + (disp - int64_t{14})) <= al_len(dv))) {
    const auto p = (idx + (disp - int64_t{14}));
    return std::make_tuple(true, xaire_mk_int_typed(
      al_if((p < al_len(dv)), [&]() { return al_at(dv, p); }, [&]() { return int64_t{0}; }),
      "i8"
    ));
  } else if (al_is_str(dv) && (al_equal(mty, "i16") || al_equal(mty, "i32") || al_equal(mty, "i64"))) {
    const auto word = xaire_host_str_load(
      dv,
      ((idx * scale) + (disp + int64_t{2})),
      xaire_type_bytes(mty),
      int64_t{0},
      int64_t{0}
    );
    if (al_is_null(word)) {
      return std::make_tuple(al_sym("err"), al_list(
        al_sym("trap"),
        "bounds",
        al_cat("l.loadx ", al_str(mty), " outside the string object")
      ));
    } else {
      return std::make_tuple(true, xaire_mk_int_typed(word, mty));
    }
  } else if (al_is_str(dv) && (al_equal(mty, "f64") || al_equal(mty, "f32"))) {
    const auto p = (((idx * scale) + disp) - int64_t{14});
    if ((p < int64_t{0}) || ((p + (al_equal(mty, "f64") ? int64_t{8} : int64_t{4})) > al_len(dv))) {
      return std::make_tuple(al_sym("err"), al_list(
        al_sym("trap"),
        "bounds",
        al_cat("l.loadx ", al_str(mty), " outside the string payload")
      ));
    } else {
      return std::make_tuple(true, xaire_mk_f64(al_if(al_equal(mty, "f64"), [&]() { return bytes_f64_at(dv, p); }, [&]() { return bytes_f32_at(dv, p); })));
    }
  } else {
    return std::make_tuple(nullptr, nullptr);
  }
}

/// Evaluates 64-bit overflow- and carry/borrow-flagging ops (`l.add.ovf`, `l.sub.ovf`, `l.mul.ovf`, `l.add.c`, `l.sub.c`).
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_eval_l_ovf(std::string op, AlVal a, AlVal b) {
  const auto sa = xaire_i64_wrap(a);
  const auto sb = xaire_i64_wrap(b);
  if (al_equal(op, "l.add.ovf")) {
    const auto sum = (sa + sb);
    const auto res = xaire_i64_wrap(sum);
    return std::make_tuple(true, al_list(xaire_mk_i64(res), xaire_mk_b1((!(sum == res)))));
  } else if (al_equal(op, "l.sub.ovf")) {
    const auto diff = (sa - sb);
    const auto res = xaire_i64_wrap(diff);
    return std::make_tuple(true, al_list(xaire_mk_i64(res), xaire_mk_b1((!(diff == res)))));
  } else if (al_equal(op, "l.mul.ovf")) {
    const auto prod = (sa * sb);
    const auto res = xaire_i64_wrap(prod);
    return std::make_tuple(true, al_list(xaire_mk_i64(res), xaire_mk_b1((!(prod == res)))));
  } else if (al_equal(op, "l.add.c")) {
    const auto ua = xaire_uwrap(a, int64_t{64});
    const auto ub = xaire_uwrap(b, int64_t{64});
    const auto usum = (ua + ub);
    const auto carry = (usum >= xaire_u64_mod());
    return std::make_tuple(true, al_list(xaire_mk_i64(xaire_i64_wrap(usum)), xaire_mk_b1(carry)));
  } else if (al_equal(op, "l.sub.c")) {
    const auto ua = xaire_uwrap(a, int64_t{64});
    const auto ub = xaire_uwrap(b, int64_t{64});
    const auto borrow = (ua < ub);
    return std::make_tuple(true, al_list(xaire_mk_i64(xaire_i64_wrap((ua - ub))), xaire_mk_b1(borrow)));
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", al_cat("unknown ovf op ", op)));
  }
}

/// Evaluates signed and unsigned 64-bit AIR-L integer comparisons (`l.eq`..`l.uge`) returning a `b1`.
[[nodiscard]] AlVal xaire_eval_l_cmp(std::string op, AlVal a, AlVal b) {
  const auto sa = xaire_i64_wrap(a);
  const auto sb = xaire_i64_wrap(b);
  const auto ua = xaire_uwrap(a, int64_t{64});
  const auto ub = xaire_uwrap(b, int64_t{64});
  return xaire_mk_b1(
    [&]() -> AlVal {
      if (al_equal(op, "l.eq")) {
        return (ua == ub);
      } else if (al_equal(op, "l.ne")) {
        return (!(ua == ub));
      } else if (al_equal(op, "l.lt")) {
        return (sa < sb);
      } else if (al_equal(op, "l.le")) {
        return (sa <= sb);
      } else if (al_equal(op, "l.gt")) {
        return (sa > sb);
      } else if (al_equal(op, "l.ge")) {
        return (sa >= sb);
      } else if (al_equal(op, "l.ult")) {
        return (ua < ub);
      } else if (al_equal(op, "l.ule")) {
        return (ua <= ub);
      } else if (al_equal(op, "l.ugt")) {
        return (ua > ub);
      } else if (al_equal(op, "l.uge")) {
        return (ua >= ub);
      } else {
        return nullptr;
      }
    }()
  );
}

/// Evaluates AIR-L scalar IEEE-754 f64/f32 arithmetic, sqrt, exact FMA, and float/int conversions with INT64_MIN sentinel.
[[nodiscard]] AlVal xaire_eval_l_float(std::string op, XaaeAnyList args, AlVal d0ty) {
  const auto is_f32 = al_equal(d0ty, "f32");
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, "l.fadd") || al_equal(xar_case_k, "l.fsub") || al_equal(xar_case_k, "l.fmul") || al_equal(xar_case_k, "l.fdiv")) {
    return xaire_req_min_arity(
      int64_t{2},
      op,
      args,
      xaire_ok_star_(
        (a(xaire_req_f64(al_nth(int64_t{0}, args), op)))(b(xaire_req_f64(al_nth(int64_t{1}, args), op))),
        [&]() -> AlVal {
          const auto r = [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_equal(xar_case_k_2, "l.fadd")) {
              return (a + b);
            } else if (al_equal(xar_case_k_2, "l.fsub")) {
              return (a - b);
            } else if (al_equal(xar_case_k_2, "l.fmul")) {
              return (a * b);
            } else {
              return (a / b);
            }
          }();
          return al_values(true, xaire_mk_f64(al_if(al_truthy(is_f32), [&]() { return xaire_round_f32(r); }, [&]() { return r; })));
        }()
      )
    );
  } else if (al_equal(xar_case_k, "l.fmin") || al_equal(xar_case_k, "l.fmax")) {
    return xaire_req_min_arity(
      int64_t{2},
      op,
      args,
      xaire_ok_star_(
        (a(xaire_req_f64(al_nth(int64_t{0}, args), op)))(b(xaire_req_f64(al_nth(int64_t{1}, args), op))),
        al_values(true, xaire_mk_f64(al_if(al_truthy(xaire_fcmp((al_equal(op, "l.fmin") ? "olt" : "ogt"), a, b)), [&]() { return a; }, [&]() { return b; })))
      )
    );
  } else if (al_equal(xar_case_k, "l.fsqrt")) {
    return xaire_req_min_arity(
      int64_t{1},
      "l.fsqrt",
      args,
      xaire_ok_star_(
        (a(xaire_req_f64(al_nth(int64_t{0}, args), op)))(),
        [&]() -> AlVal {
          const auto r = f64sqrt(a);
          return al_values(true, xaire_mk_f64(al_if(al_truthy(is_f32), [&]() { return xaire_round_f32(r); }, [&]() { return r; })));
        }()
      )
    );
  } else if (al_equal(xar_case_k, "l.ffloor") || al_equal(xar_case_k, "l.fceil") || al_equal(xar_case_k, "l.ftrunc")) {
    return xaire_req_min_arity(
      int64_t{1},
      op,
      args,
      xaire_ok_star_(
        (a(xaire_req_f64(al_nth(int64_t{0}, args), op)))(),
        [&]() -> AlVal {
          const auto r = [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_equal(xar_case_k_2, "l.ffloor")) {
              return al_f64_floor(a);
            } else if (al_equal(xar_case_k_2, "l.fceil")) {
              return al_f64_ceil(a);
            } else {
              return al_f64_trunc(a);
            }
          }();
          return al_values(true, xaire_mk_f64(r));
        }()
      )
    );
  } else if (al_equal(xar_case_k, "l.fma")) {
    return xaire_req_min_arity(
      int64_t{3},
      "l.fma",
      args,
      xaire_ok_star_(
        (a(xaire_req_f64(al_nth(int64_t{0}, args), op)))(b(xaire_req_f64(al_nth(int64_t{1}, args), op)), c(xaire_req_f64(al_nth(int64_t{2}, args), op))),
        al_values(true, xaire_mk_f64(al_if(al_truthy(is_f32), [&]() { return xaire_f32_fma(a, b, c); }, [&]() { return xaire_f64_fma(a, b, c); })))
      )
    );
  } else if (al_equal(xar_case_k, "l.fmsub")) {
    return xaire_req_min_arity(
      int64_t{3},
      "l.fmsub",
      args,
      xaire_ok_star_(
        (a(xaire_req_f64(al_nth(int64_t{0}, args), op)))(b(xaire_req_f64(al_nth(int64_t{1}, args), op)), c(xaire_req_f64(al_nth(int64_t{2}, args), op))),
        [&]() -> AlVal {
          const auto nb = xaire_f64_neg_bits(b);
          return al_values(true, xaire_mk_f64(al_if(al_truthy(is_f32), [&]() { return xaire_f32_fma(a, nb, c); }, [&]() { return xaire_f64_fma(a, nb, c); })));
        }()
      )
    );
  } else if (al_equal(xar_case_k, "l.f16.widen")) {
    return xaire_req_min_arity(
      int64_t{1},
      op,
      args,
      xaire_ok_star_(
        (h(xaire_req_int(al_head(args), op)))(),
        al_values(true, xaire_mk_f64(xaire_bits32_to_f64(xaire_f16_widen_bits(xaire_uwrap(h, int64_t{16})))))
      )
    );
  } else if (al_equal(xar_case_k, "l.f16.narrow")) {
    return xaire_req_min_arity(
      int64_t{1},
      op,
      args,
      xaire_ok_star_(
        (f(xaire_req_f64(al_head(args), op)))(),
        al_values(true, xaire_mk_i64(xaire_f16_narrow_bits(xaire_f64_to_bits32(f))))
      )
    );
  } else if (al_equal(xar_case_k, "l.cvt.i64.f64")) {
    return xaire_req_min_arity(
      int64_t{1},
      "l.cvt.i64.f64",
      args,
      xaire_ok_star_(
        (a(xaire_req_f64(al_nth(int64_t{0}, args), op)))(),
        al_values(true, xaire_mk_i64(xaire_cvt_f64_to_i64(a)))
      )
    );
  } else if (al_equal(xar_case_k, "l.cvt.f64.i64")) {
    return xaire_req_min_arity(
      int64_t{1},
      "l.cvt.f64.i64",
      args,
      xaire_ok_star_(
        (a(xaire_req_int(al_nth(int64_t{0}, args), op)))(),
        al_values(true, xaire_mk_f64(al_f64(xaire_i64_wrap(a))))
      )
    );
  } else if (al_equal(xar_case_k, "l.cvt.f32.f64")) {
    return xaire_req_min_arity(
      int64_t{1},
      "l.cvt.f32.f64",
      args,
      xaire_ok_star_(
        (a(xaire_req_f64(al_nth(int64_t{0}, args), op)))(),
        al_values(true, xaire_mk_f64(xaire_round_f32(a)))
      )
    );
  } else if (al_equal(xar_case_k, "l.cvt.f64.f32")) {
    return xaire_req_min_arity(
      int64_t{1},
      "l.cvt.f64.f32",
      args,
      xaire_ok_star_(
        (a(xaire_req_f64(al_nth(int64_t{0}, args), op)))(),
        al_values(true, xaire_mk_f64(a))
      )
    );
  } else {
    return xaire_trap("user", al_cat("unknown float op ", op));
  }
}

/// SIMD helpers (float lanes stored as raw bits u64/u32)
/// Decodes a raw binary32 or binary64 SIMD lane bit pattern into a host f64.
[[nodiscard]] double xaire_simd_lane_to_f64(std::string ety, AlVal bits) {
  if (al_equal(ety, "f32")) {
    return xaire_bits32_to_f64(bits);
  } else {
    return xaire_bits_to_f64(bits);
  }
}

/// Encodes a host f64 into a raw binary32 or binary64 SIMD lane bit pattern.
[[nodiscard]] AlVal xaire_simd_f64_to_lane(std::string ety, double fv) {
  if (al_equal(ety, "f32")) {
    return xaire_f64_to_bits32(fv);
  } else {
    return xaire_f64_to_bits(fv);
  }
}

/// Computes single-lane SIMD addition with binary32/binary64 float rounding or width-masked integer wrap.
[[nodiscard]] AlVal xaire_simd_lane_add(std::string ety, AlVal a, AlVal b) {
  if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
    const auto fa = xaire_simd_lane_to_f64(ety, a);
    const auto fb = xaire_simd_lane_to_f64(ety, b);
    return xaire_simd_f64_to_lane(
      ety,
      [&]() -> AlVal {
        const auto r = (fa + fb);
        if (al_equal(ety, "f32")) {
          return xaire_round_f32(r);
        } else {
          return r;
        }
      }()
    );
  } else {
    return xaire_int_wrap((a + b), xaire_type_bits(ety));
  }
}

/// Computes single-lane SIMD subtraction with binary32/binary64 float rounding or width-masked integer wrap.
[[nodiscard]] AlVal xaire_simd_lane_sub(std::string ety, AlVal a, AlVal b) {
  if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
    const auto fa = xaire_simd_lane_to_f64(ety, a);
    const auto fb = xaire_simd_lane_to_f64(ety, b);
    return xaire_simd_f64_to_lane(
      ety,
      [&]() -> AlVal {
        const auto r = (fa - fb);
        if (al_equal(ety, "f32")) {
          return xaire_round_f32(r);
        } else {
          return r;
        }
      }()
    );
  } else {
    return xaire_int_wrap((a - b), xaire_type_bits(ety));
  }
}

/// Computes single-lane SIMD multiplication with binary32/binary64 float rounding or width-masked integer wrap.
[[nodiscard]] AlVal xaire_simd_lane_mul(std::string ety, AlVal a, AlVal b) {
  if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
    const auto fa = xaire_simd_lane_to_f64(ety, a);
    const auto fb = xaire_simd_lane_to_f64(ety, b);
    return xaire_simd_f64_to_lane(
      ety,
      [&]() -> AlVal {
        const auto r = (fa * fb);
        if (al_equal(ety, "f32")) {
          return xaire_round_f32(r);
        } else {
          return r;
        }
      }()
    );
  } else {
    return xaire_int_wrap((a * b), xaire_type_bits(ety));
  }
}

/// Computes single-lane SIMD fused multiply-add using exact single-rounding FMA for floats or wrapped int math.
[[nodiscard]] AlVal xaire_simd_lane_fma(std::string ety, AlVal a, AlVal b, AlVal c) {
  if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
    const auto fa = xaire_simd_lane_to_f64(ety, a);
    const auto fb = xaire_simd_lane_to_f64(ety, b);
    const auto fc = xaire_simd_lane_to_f64(ety, c);
    return xaire_simd_f64_to_lane(
      ety,
      al_if(al_equal(ety, "f32"), [&]() { return xaire_f32_fma(fa, fb, fc); }, [&]() { return xaire_f64_fma(fa, fb, fc); })
    );
  } else {
    return xaire_int_wrap(((a * b) + c), xaire_type_bits(ety));
  }
}

/// Computes single-lane SIMD equality mask (all-ones bitmask on equal non-NaN lanes, 0 otherwise).
[[nodiscard]] AlVal xaire_simd_lane_cmpeq(std::string ety, AlVal a, AlVal b) {
  if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
    const auto fa = xaire_simd_lane_to_f64(ety, a);
    const auto fb = xaire_simd_lane_to_f64(ety, b);
    const auto eqp = ((fa == fa) && (fb == fb) && (fa == fb));
    if (al_truthy(eqp)) {
      if (al_equal(ety, "f32")) {
        return int64_t{4294967295LL};
      } else {
        return al_big_int("18446744073709551615");
      }
    } else {
      return int64_t{0};
    }
  } else if (a == b) {
    return int64_t{-1};
  } else {
    return int64_t{0};
  }
}

/// Computes single-lane SIMD signed greater-than mask (all-ones bitmask on ordered a > b, 0 otherwise).
[[nodiscard]] AlVal xaire_simd_lane_cmpgt(std::string ety, AlVal a, AlVal b) {
  if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
    const auto fa = xaire_simd_lane_to_f64(ety, a);
    const auto fb = xaire_simd_lane_to_f64(ety, b);
    const auto gtp = ((fa == fa) && (fb == fb) && (fa > fb));
    if (al_truthy(gtp)) {
      if (al_equal(ety, "f32")) {
        return int64_t{4294967295LL};
      } else {
        return al_big_int("18446744073709551615");
      }
    } else {
      return int64_t{0};
    }
  } else if (a > b) {
    return int64_t{-1};
  } else {
    return int64_t{0};
  }
}

/// Computes single-lane SIMD min (`min-p = t`: a < b ? a : b) or max (`min-p = nil`: a > b ? a : b), matching SSE min/max.
[[nodiscard]] AlVal xaire_simd_lane_minmax(std::string ety, AlVal a, AlVal b, bool min_p) {
  if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
    const auto fa = xaire_simd_lane_to_f64(ety, a);
    const auto fb = xaire_simd_lane_to_f64(ety, b);
    const auto take_a = al_and(
      (fa == fa),
      [&]() -> AlVal {
        return al_and((fb == fb), [&]() -> AlVal { return (min_p ? (fa < fb) : (fa > fb)); });
      }
    );
    if (al_truthy(take_a)) {
      return a;
    } else {
      return b;
    }
  } else if (min_p) {
    if (a < b) {
      return a;
    } else {
      return b;
    }
  } else {
    if (a > b) {
      return a;
    } else {
      return b;
    }
  }
}

/// Applies a binary lane op (`v.add`, `v.mul`, `v.min`, `v.max`, `v.cmpeq`, `v.cmpgt`) pairwise across two SIMD lane lists.
[[nodiscard]] XaaeAnyList xaire_simd_map2(std::string op, std::string ety, XaaeAnyList xs, XaaeAnyList ys, XaaeAnyList acc) {
  if (al_is_null(xs) || al_is_null(ys)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(xs);
    const auto b = al_head(ys);
    const auto r = [&]() -> AlVal {
      if (al_equal(op, "v.add")) {
        return xaire_simd_lane_add(ety, a, b);
      } else if (al_equal(op, "v.sub")) {
        return xaire_simd_lane_sub(ety, a, b);
      } else if (al_equal(op, "v.mul")) {
        return xaire_simd_lane_mul(ety, a, b);
      } else if (al_equal(op, "v.min")) {
        return xaire_simd_lane_minmax(ety, a, b, true);
      } else if (al_equal(op, "v.max")) {
        return xaire_simd_lane_minmax(ety, a, b, false);
      } else if (al_equal(op, "v.cmpgt")) {
        return xaire_simd_lane_cmpgt(ety, a, b);
      } else {
        return xaire_simd_lane_cmpeq(ety, a, b);
      }
    }();
    return xaire_simd_map2(op, ety, al_tail(xs), al_tail(ys), al_cons(r, acc));
  }
}

/// Lane-wise `v.div` (xs[i] / ys[i]) or `v.sqrt` (sqrt of xs[i]) over f64 bit-pattern lanes, with the host IEEE-754
/// `f64/` and `f64sqrt` that scalar `l.fdiv` / `l.fsqrt` use (so every lane is bit-identical to the scalar op).
[[nodiscard]] XaaeAnyList xaire_simd_fdiv_sqrt_loop(std::string op, XaaeAnyList xs, XaaeAnyList ys, XaaeAnyList acc) {
  if (al_is_null(xs) || al_is_null(ys)) {
    return al_reverse(acc);
  } else {
    const auto a = xaire_simd_lane_to_f64("f64", al_head(xs));
    const auto r = al_if(al_equal(op, "v.div"), [&]() { return (a / xaire_simd_lane_to_f64("f64", al_head(ys))); }, [&]() { return f64sqrt(a); });
    return xaire_simd_fdiv_sqrt_loop(
      op,
      al_tail(xs),
      al_tail(ys),
      al_cons(xaire_simd_f64_to_lane("f64", r), acc)
    );
  }
}

/// Applies bitwise `v.or`/`v.and`/`v.xor` lane-wise on integer or raw float bit patterns.
[[nodiscard]] AlVal xaire_simd_bit_loop(auto op, auto ety, auto xs, auto ys, auto acc) {
  if (al_is_null(xs) || al_is_null(ys)) {
    return al_reverse(acc);
  } else {
    const auto k = [&]() -> AlVal {
      if (al_equal(op, "v.and")) {
        return int64_t{0};
      } else if (al_equal(op, "v.or")) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    }();
    const auto r = [&]() -> AlVal {
      if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
        return xaire_u64_binop(al_head(xs), al_head(ys), k);
      } else {
        const auto w = xaire_type_bits(ety);
        return xaire_int_wrap(
          xaire_u64_binop(xaire_uwrap(al_head(xs), w), xaire_uwrap(al_head(ys), w), k),
          w
        );
      }
    }();
    return xaire_simd_bit_loop(op, ety, al_tail(xs), al_tail(ys), al_cons(r, acc));
  }
}

/// Widens the n low lanes for `v.widen`: f32 bit patterns to f64 bit patterns, i32 lanes (already sign-wrapped) to i64.
[[nodiscard]] AlVal xaire_simd_widen_loop(auto sety, auto dety, auto xs, auto n, auto acc) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xaire_simd_widen_loop(
      sety,
      dety,
      al_tail(xs),
      (n - int64_t{1}),
      al_cons([&]() -> AlVal {
        if (al_equal(dety, "f64")) {
          return xaire_simd_f64_to_lane(
            "f64",
            xaire_simd_lane_to_f64(al_narrow<std::string>(sety), al_head(xs))
          );
        } else {
          return al_head(xs);
        }
      }(), acc)
    );
  }
}

/// Drops the first k lanes of a lane list.
[[nodiscard]] AlVal xaire_simd_drop(auto xs, auto k) {
  if ((k <= int64_t{0}) || al_is_null(xs)) {
    return xs;
  } else {
    return xaire_simd_drop(al_tail(xs), (k - int64_t{1}));
  }
}

/// Takes the first n lanes of a lane list.
[[nodiscard]] AlVal xaire_simd_take(auto xs, auto n, auto acc) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xaire_simd_take(al_tail(xs), (n - int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Applies `xaire-simd-lane-fma` element-wise across three SIMD lane lists for `v.fma`.
[[nodiscard]] XaaeAnyList xaire_simd_map3(std::string ety, XaaeAnyList xs, XaaeAnyList ys, XaaeAnyList zs, XaaeAnyList acc) {
  if (al_is_null(xs) || al_is_null(ys) || al_is_null(zs)) {
    return al_reverse(acc);
  } else {
    return xaire_simd_map3(
      ety,
      al_tail(xs),
      al_tail(ys),
      al_tail(zs),
      al_cons(xaire_simd_lane_fma(ety, al_head(xs), al_head(ys), al_head(zs)), acc)
    );
  }
}

/// Builds a lane list of length n filled with a single broadcast scalar value.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaire_simd_bcast_loop(int64_t n, A v, std::vector<A> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xaire_simd_bcast_loop((n - int64_t{1}), v, al_cons(v, acc));
  }
}

/// Loads n contiguous little-endian SIMD lanes from virtual memory (keeping float lanes as raw bits).
[[nodiscard]] XaaeAnyList xaire_simd_load_loop(XaaeMemMap mem, AlVal addr, std::string ety, int64_t eb, int64_t i, int64_t n, XaaeAnyList acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto raw = [&]() -> AlVal {
      if (al_equal(ety, "f64")) {
        return xaire_read_bytes_le_loop(mem, (addr + (i * eb)), int64_t{0}, int64_t{8}, int64_t{0});
      } else if (al_equal(ety, "f32")) {
        return xaire_read_bytes_le_loop(mem, (addr + (i * eb)), int64_t{0}, int64_t{4}, int64_t{0});
      } else {
        return xaire_unwrap_int(xaire_mem_load(mem, (addr + (i * eb)), ety));
      }
    }();
    return xaire_simd_load_loop(mem, addr, ety, eb, al_fx_add(i, int64_t{1}), n, al_cons(raw, acc));
  }
}

/// Stores SIMD lane values contiguously into virtual memory in little-endian element order.
[[nodiscard]] XaaeMemMap xaire_simd_store_loop(XaaeMemMap mem, AlVal addr, std::string ety, int64_t eb, XaaeAnyList elems, int64_t i) {
  if (al_is_null(elems)) {
    return mem;
  } else {
    const auto nm = [&]() -> AlVal {
      if (al_equal(ety, "f64")) {
        return xaire_write_bytes_le_loop(
          mem,
          (addr + (i * eb)),
          al_head(elems),
          int64_t{0},
          int64_t{8}
        );
      } else if (al_equal(ety, "f32")) {
        return xaire_write_bytes_le_loop(
          mem,
          (addr + (i * eb)),
          al_head(elems),
          int64_t{0},
          int64_t{4}
        );
      } else {
        return xaire_mem_store(mem, (addr + (i * eb)), ety, xaire_mk_i64(al_head(elems)));
      }
    }();
    return xaire_simd_store_loop(nm, addr, ety, eb, al_tail(elems), al_fx_add(i, int64_t{1}));
  }
}

/// Packs the sign/MSB bit of each SIMD lane into an integer bitmask for `v.movemask`.
[[nodiscard]] AlVal xaire_simd_movemask_loop(std::string ety, XaaeAnyList elems, AlVal bit, AlVal acc) {
  if (al_is_null(elems)) {
    return acc;
  } else {
    const auto el = al_head(elems);
    const auto msb = [&]() -> AlVal {
      if (al_equal(ety, "f64")) {
        return (xaire_uwrap(el, int64_t{64}) >= xaire_i64_half());
      } else if (al_equal(ety, "f32")) {
        return (xaire_uwrap(el, int64_t{32}) >= int64_t{2147483648LL});
      } else {
        return (xaire_int_wrap(el, xaire_type_bits(ety)) < int64_t{0});
      }
    }();
    return xaire_simd_movemask_loop(
      ety,
      al_tail(elems),
      (bit * int64_t{2}),
      al_if(al_truthy(msb), [&]() { return (acc + bit); }, [&]() { return acc; })
    );
  }
}

/// Verifies that a SIMD vector value matches an optional explicit `(vec ETY LANES)` type operand.
[[nodiscard]] bool xaire_simd_vec_matches_mty_p(XaaeAnyList v0, AlVal mty) {
  return (al_is_null(mty) ||
    (al_is_pair(mty) &&
      al_eq(al_head(mty), al_sym("vec")) &&
      al_equal(al_nth(int64_t{1}, mty), al_nth(int64_t{1}, v0)) &&
      (al_nth(int64_t{2}, mty) == xaire_list_len(al_nth(int64_t{2}, v0)))));
}

/// Checks whether a horizontal `v.reduce` reduction operator is valid for integer or float lanes.
[[nodiscard]] bool xaire_simd_reduce_op_ok_p(std::string rop, bool is_fl) {
  if (al_equal(rop, "add") ||
    al_equal(rop, "mul") ||
    al_equal(rop, "min") ||
    al_equal(rop, "max")) {
    return true;
  } else if (al_equal(rop, "and") || al_equal(rop, "or") || al_equal(rop, "xor")) {
    return (!is_fl);
  } else {
    return false;
  }
}

/// Horizontally reduces SIMD lanes via add, mul, min, max, and, or, or xor for `v.reduce`.
/// Float add/mul accumulate in f64 (one final f32 rounding in the caller), and float min/max propagate NaN from any lane.
[[nodiscard]] AlVal xaire_simd_reduce_loop(std::string rop, std::string ety, XaaeAnyList elems, AlVal acc) {
  if (al_is_null(elems)) {
    return acc;
  } else {
    const auto raw = al_head(elems);
    const auto is_fl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
    const auto x = al_if(al_truthy(is_fl), [&]() { return xaire_simd_lane_to_f64(ety, raw); }, [&]() { return raw; });
    const auto nxt = [&]() -> AlVal {
      if (al_equal(rop, "mul")) {
        if (al_truthy(is_fl)) {
          return (acc * x);
        } else {
          return xaire_int_wrap((acc * x), xaire_type_bits(ety));
        }
      } else if (al_equal(rop, "min")) {
        if (al_truthy(is_fl)) {
          if (!(acc == acc)) {
            return acc;
          } else if (!(x == x)) {
            return x;
          } else if (x < acc) {
            return x;
          } else {
            return acc;
          }
        } else if (x < acc) {
          return x;
        } else {
          return acc;
        }
      } else if (al_equal(rop, "max")) {
        if (al_truthy(is_fl)) {
          if (!(acc == acc)) {
            return acc;
          } else if (!(x == x)) {
            return x;
          } else if (x > acc) {
            return x;
          } else {
            return acc;
          }
        } else if (x > acc) {
          return x;
        } else {
          return acc;
        }
      } else if (al_equal(rop, "and")) {
        return xaire_int_wrap(xaire_u64_and(acc, x), xaire_type_bits(ety));
      } else if (al_equal(rop, "or")) {
        return xaire_int_wrap(xaire_u64_or(acc, x), xaire_type_bits(ety));
      } else if (al_equal(rop, "xor")) {
        return xaire_int_wrap(xaire_u64_xor(acc, x), xaire_type_bits(ety));
      } else {
        if (al_truthy(is_fl)) {
          return (acc + x);
        } else {
          return xaire_int_wrap((acc + x), xaire_type_bits(ety));
        }
      }
    }();
    return xaire_simd_reduce_loop(rop, ety, al_tail(elems), nxt);
  }
}

/// Models baseline x86-64 ISA capabilities reported by `l.cpu.has` (avx2, fma, the vectorizer's `avx2-fma` select, sse2,
/// sse4.2, lzcnt, tzcnt, popcnt, bmi1/2).
[[nodiscard]] bool xaire_cpu_has_p(std::string feat) {
  const auto f = al_string_downcase(feat);
  return (al_equal(f, "avx2") ||
    al_equal(f, "fma") ||
    al_equal(f, "avx2-fma") ||
    al_equal(f, "sse2") ||
    al_equal(f, "sse4.2") ||
    al_equal(f, "lzcnt") ||
    al_equal(f, "tzcnt") ||
    al_equal(f, "popcnt") ||
    al_equal(f, "bmi1") ||
    al_equal(f, "bmi2"));
}

/// Separates an optional leading `imm-type` operand from the remaining instruction operands.
[[nodiscard]] std::pair<AlVal, XaaeAnyList> xaire_extract_mty_and_rest(XaaeAnyList args, AlVal default_ty) {
  if (al_is_pair(args) && al_eq(al_head(al_head(args)), al_sym("imm-type"))) {
    return std::pair<AlVal, XaaeAnyList>{al_nth(int64_t{1}, al_head(args)), al_tail(args)};
  } else {
    return std::pair<AlVal, XaaeAnyList>{default_ty, args};
  }
}

/// Performs width- and representation-exact equality comparison for atomic `l.cas` (bitwise for floats, width-masked for ints).
[[nodiscard]] bool xaire_cas_eq_p(AlVal mty, AlVal cur, AlVal expv) {
  if (al_equal(mty, "val")) {
    if (al_truthy(xaire_tag_head_p(cur, al_sym("xaire-href"))) &&
      al_truthy(xaire_tag_head_p(expv, al_sym("xaire-href")))) {
      return ((al_nth(int64_t{1}, cur) == al_nth(int64_t{1}, expv)) &&
        (al_nth(int64_t{2}, cur) == al_nth(int64_t{2}, expv)));
    } else {
      return al_eq(cur, expv);
    }
  } else if (al_equal(mty, "f64")) {
    const auto fc = xaire_unwrap_f64(cur);
    const auto fe = xaire_unwrap_f64(expv);
    return (al_is_f64(fc) && al_is_f64(fe) && (xaire_f64_to_bits(fc) == xaire_f64_to_bits(fe)));
  } else if (al_equal(mty, "f32")) {
    const auto fc = xaire_unwrap_f64(cur);
    const auto fe = xaire_unwrap_f64(expv);
    return (al_is_f64(fc) && al_is_f64(fe) && (xaire_f64_to_bits32(fc) == xaire_f64_to_bits32(fe)));
  } else if (al_equal(mty, "b1")) {
    return al_equal(xaire_b1_true_p(cur), xaire_b1_true_p(expv));
  } else {
    const auto w = xaire_type_bits(mty);
    const auto ic = xaire_unwrap_int(cur);
    const auto ie = xaire_unwrap_int(expv);
    return (al_is_int(ic) && al_is_int(ie) && (xaire_uwrap(ic, w) == xaire_uwrap(ie, w)));
  }
}

/// Binds instruction result values `rvals` to `dsts`, checks facts, and advances the interpreter PC by 1.
// local
[[nodiscard]] AlVal xaire_finish_vals(XaaeState st, XaaeAnyList dsts, XaaeAnyList rvals, XaaeAnyList facts) {
  const auto fn = xaire_st_fn(st);
  return xaire_ok_star_(
    (nenv(
      xaire_bind_dsts_loop(
        dsts,
        rvals,
        xaire_st_env(st),
        facts,
        xaire_st_chkf(st),
        xaire_st_dgen(st),
        xaire_st_mem(st),
        al_at_c<1>(fn)
      )
    ))(),
    al_values(true, xaire_st_with_pc(st, fn, xaire_st_blk(st), al_fx_add(xaire_st_pc(st), int64_t{1}), nenv))
  );
}

/// Binds a single instruction result value `res` to `dsts`, checks facts, and advances the interpreter PC by 1.
// local
[[nodiscard]] AlVal xaire_finish1(XaaeState st, XaaeAnyList dsts, AlVal res, XaaeAnyList facts) {
  return xaire_finish_vals(st, dsts, al_list(res), facts);
}

/// Binds instruction results against updated memory `nm` and commits the new memory/heap/TC/fuel state.
// local
[[nodiscard]] AlVal xaire_finish_mem(XaaeState st, XaaeAnyList dsts, XaaeAnyList rvals, XaaeAnyList facts, XaaeIntMap agen, XaaeMemMap nm, int64_t hp, XaaeMemMap tc, int64_t fcost, XaaeIntMap asize) {
  const auto fn = xaire_st_fn(st);
  return xaire_ok_star_(
    (nenv(
      xaire_bind_dsts_loop(
        dsts,
        rvals,
        xaire_st_env(st),
        facts,
        xaire_st_chkf(st),
        xaire_st_dgen(st),
        nm,
        al_at_c<1>(fn)
      )
    ))(),
    al_values(true, xaire_st_with_mem(
      st,
      al_fx_add(xaire_st_pc(st), int64_t{1}),
      nenv,
      agen,
      nm,
      hp,
      tc,
      fcost,
      asize
    ))
  );
}

/// Resolves a base pointer and byte offset into a live effective address, optionally enforcing atomic alignment `align-w`.
// local
[[nodiscard]] AlVal xaire_resolve_mem_addr(AlVal base_v, AlVal off_v, std::string op, XaaeGenSet dgen, XaaeIntMap agen, AlVal align_w) {
  return xaire_ok_star_(
    (baddr(xaire_base_addr(base_v, dgen, agen)))(off(xaire_req_int(off_v, op)), eff(xaire_check_addr_live((baddr + off), dgen, agen))),
    al_if((al_truthy(align_w) && (!(al_mod(eff, align_w) == int64_t{0}))), [&]() { return xaire_trap("bounds", al_cat(op, ": unaligned atomic access")); }, [&]() { return al_values(true, eff); })
  );
}

/// Binds the operands, destination type and interpreter state fields shared by the AIR-L memory
/// handlers `xaire-eval-l-mem` and `xaire-eval-l-mem-atomic` (expects `inst` and `st` in scope).
// macro
[[nodiscard]] AlVal xaire_with_lmem_ctx(const std::vector<AlVal>& body) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("op"), sexp(al_sym("nth"), int64_t{2}, al_sym("inst"))),
      sexp(al_sym("args"), sexp(al_sym("nth"), int64_t{3}, al_sym("inst"))),
      sexp(al_sym("dsts"), sexp(al_sym("nth"), int64_t{1}, al_sym("inst"))),
      sexp(al_sym("facts"), sexp(al_sym("nth"), int64_t{4}, al_sym("inst"))),
      sexp(
        al_sym("d0ty"),
        sexp(
          al_sym("if"),
          sexp(al_sym("pairp"), al_sym("dsts")),
          sexp(al_sym("nth"), int64_t{1}, sexp(al_sym("car"), al_sym("dsts"))),
          "i64"
        )
      ),
      sexp(al_sym("fn"), sexp(al_sym("xaire-st-fn"), al_sym("st"))),
      sexp(al_sym("pc"), sexp(al_sym("xaire-st-pc"), al_sym("st"))),
      sexp(al_sym("env"), sexp(al_sym("xaire-st-env"), al_sym("st"))),
      sexp(al_sym("vt"), sexp(al_sym("at"), al_sym("fn"), int64_t{6})),
      sexp(al_sym("dgen"), sexp(al_sym("xaire-st-dgen"), al_sym("st"))),
      sexp(al_sym("agen"), sexp(al_sym("xaire-st-agen"), al_sym("st"))),
      sexp(al_sym("asize"), sexp(al_sym("xaire-st-asize"), al_sym("st"))),
      sexp(al_sym("mem"), sexp(al_sym("xaire-st-mem"), al_sym("st"))),
      sexp(al_sym("hp"), sexp(al_sym("xaire-st-hp"), al_sym("st"))),
      sexp(al_sym("tc"), sexp(al_sym("xaire-st-tc"), al_sym("st"))),
      sexp(al_sym("mdata"), sexp(al_sym("xaire-st-data"), al_sym("st")))
    ),
    al_unquote_splice(body)
  ));
}

/// Executes AIR-L heap allocation, tagging, `l.addr` and plain/atomic loads and stores (incl. indexed),
/// delegating atomics, memcpy/memset and TC slot ops to `xaire-eval-l-mem-atomic`.
[[nodiscard]] AlVal xaire_eval_l_mem(XaaeAnyList inst, XaaeState st) {
  return xaire_with_lmem_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, "l.alloc") || al_equal(xar_case_k, "l.alloc.fill")) {
        const auto need = (al_equal(op, "l.alloc.fill") ? int64_t{3} : int64_t{2});
        if (xaire_list_len(args) < need) {
          return xaire_trap("arity", al_cat(op, " missing args"));
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(sz(xaire_req_int(al_nth(int64_t{0}, vals), op)), hdr(xaire_req_int(al_nth(int64_t{1}, vals), op))),
            [&]() -> AlVal {
              if (sz < int64_t{0}) {
                return xaire_trap("bounds", "l.alloc negative size");
              } else {
                const auto asz = [&]() -> AlVal {
                  const auto a = (al_div((sz + int64_t{7}), int64_t{8}) * int64_t{8});
                  if (a < int64_t{8}) {
                    return int64_t{8};
                  } else {
                    return a;
                  }
                }();
                const auto fcost = al_if(al_equal(op, "l.alloc.fill"), [&]() { return (int64_t{1} + al_div(asz, int64_t{8})); }, [&]() { return int64_t{1}; });
                if ((xaire_st_fuel(st) - fcost) < int64_t{0}) {
                  return xaire_trap("fuel", al_cat(op, " fuel limit exhausted"));
                } else {
                  const auto base = hp;
                  const auto m1 = xaire_mem_store(mem, base, "i64", xaire_mk_i64(hdr));
                  const auto m2 = al_if(al_equal(op, "l.alloc.fill"), [&]() { return xaire_alloc_fill_loop(m1, base, int64_t{8}, asz, al_nth(int64_t{2}, vals)); }, [&]() { return m1; });
                  const auto agen1 = al_if(al_is_null(xaire_st_astk(st)), [&]() { return agen; }, [&]() { return xaire_record_alloc_gen(agen, base, int64_t{0}, asz, al_head(al_head(xaire_st_astk(st)))); });
                  return xaire_finish_mem(
                    st,
                    dsts,
                    al_list(xaire_mk_ptr(base)),
                    facts,
                    agen1,
                    m2,
                    (hp + asz),
                    tc,
                    fcost,
                    al_put(asize, base, asz)
                  );
                }
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "l.tag")) {
        return xaire_req_min_arity(
          int64_t{2},
          "l.tag",
          args,
          xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(addr(xaire_base_addr(al_nth(int64_t{0}, vals), dgen, agen))),
            [&]() -> AlVal {
              const auto tg = xaire_unwrap_int(al_nth(int64_t{1}, vals));
              if (al_is_null(tg) || (tg < int64_t{0}) || (tg > int64_t{7})) {
                return xaire_trap("bounds", "l.tag invalid tag");
              } else {
                return xaire_finish1(st, dsts, xaire_mk_href(addr, tg), facts);
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "l.addr")) {
        return xaire_req_min_arity(
          int64_t{1},
          "l.addr",
          args,
          xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(dv(xaire_deref(al_nth(int64_t{0}, vals), dgen))),
            [&]() -> AlVal {
              const auto addr = [&]() -> AlVal {
                if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href")))) {
                  return al_nth(int64_t{1}, dv);
                } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-ptr")))) {
                  const auto p = al_nth(int64_t{1}, dv);
                  return (p - al_mod(p, int64_t{8}));
                } else if (al_is_null(dv)) {
                  return int64_t{0};
                } else if (al_truthy(xaire_fixnum_p(dv))) {
                  return xaire_uwrap((dv * int64_t{8}), int64_t{64});
                } else {
                  return int64_t{0};
                }
              }();
              return xaire_finish1(st, dsts, xaire_mk_ptr(addr), facts);
            }()
          )
        );
      } else if (al_equal(xar_case_k, "l.load") || al_equal(xar_case_k, "l.load.imm") || al_equal(xar_case_k, "l.load.vol") || al_equal(xar_case_k, "l.load.acq") || al_equal(xar_case_k, "l.load.sc")) {
        const auto mr = xaire_extract_mty_and_rest(args, d0ty);
        const auto mty = al_head(mr);
        const auto rem = al_tail(mr);
        if (xaire_list_len(rem) < int64_t{2}) {
          return xaire_trap("arity", al_cat(op, " expects base and off"));
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(off(xaire_req_int(al_nth(int64_t{1}, vals), op))),
            [&]() -> AlVal {
              const auto [okh, hres] = xaire_host_load_shortcut(op, mty, al_nth(int64_t{0}, vals), off, dgen);
              if (al_eq(okh, al_sym("err"))) {
                return al_values(nullptr, hres);
              } else if (!al_is_null(okh)) {
                return xaire_finish1(st, dsts, hres, facts);
              } else {
                const auto is_atom = (al_equal(op, "l.load.acq") || al_equal(op, "l.load.sc"));
                return xaire_ok_star_(
                  (baddr(xaire_base_addr(al_nth(int64_t{0}, vals), dgen, agen)))(eff(xaire_check_addr_live((baddr + off), dgen, agen))),
                  al_if((al_truthy(is_atom) && (!(al_mod(eff, xaire_type_bytes(mty)) == int64_t{0}))), [&]() { return xaire_trap("bounds", al_cat(op, ": unaligned atomic access")); }, [&]() { return xaire_finish1(st, dsts, xaire_mem_load(mem, eff, mty), facts); })
                );
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "l.store") || al_equal(xar_case_k, "l.store.vol") || al_equal(xar_case_k, "l.store.rel") || al_equal(xar_case_k, "l.store.sc") || al_equal(xar_case_k, "l.store.wb")) {
        const auto mr = xaire_extract_mty_and_rest(
          args,
          al_if(al_equal(op, "l.store.wb"), [&]() { return "val"; }, [&]() { return nullptr; })
        );
        const auto mty0 = al_head(mr);
        const auto rem = al_tail(mr);
        if (xaire_list_len(rem) < int64_t{3}) {
          return xaire_trap("arity", al_cat(op, " expects base, off, val"));
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
            [&]() -> AlVal {
              const auto mty = al_if(al_is_null(mty0), [&]() { return xaire_op_val_type(al_nth(int64_t{2}, rem), vt); }, [&]() { return mty0; });
              const auto align_w = al_if((al_equal(op, "l.store.rel") || al_equal(op, "l.store.sc")), [&]() { return xaire_type_bytes(mty); }, [&]() { return nullptr; });
              return xaire_ok_star_(
                (eff(
                  xaire_resolve_mem_addr(
                    al_nth(int64_t{0}, vals),
                    al_nth(int64_t{1}, vals),
                    op,
                    dgen,
                    agen,
                    align_w
                  )
                ))(nm(xaire_mem_store_safe(mem, eff, mty, al_nth(int64_t{2}, vals), op))),
                al_values(true, xaire_st_with_mem(
                  st,
                  al_fx_add(pc, int64_t{1}),
                  env,
                  agen,
                  nm,
                  hp,
                  tc,
                  int64_t{1},
                  asize
                ))
              );
            }()
          );
        }
      } else if (al_equal(xar_case_k, "l.loadx")) {
        const auto mr = xaire_extract_mty_and_rest(args, d0ty);
        const auto mty = al_head(mr);
        const auto rem = al_tail(mr);
        if (xaire_list_len(rem) < int64_t{2}) {
          return xaire_trap("arity", "l.loadx expects base and idx");
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(idx(xaire_req_int(al_nth(int64_t{1}, vals), op))),
            [&]() -> AlVal {
              const auto scale = al_if((xaire_list_len(vals) >= int64_t{3}), [&]() { return xaire_unwrap_int(al_nth(int64_t{2}, vals)); }, [&]() { return int64_t{8}; });
              const auto disp = al_if((xaire_list_len(vals) >= int64_t{4}), [&]() { return xaire_unwrap_int(al_nth(int64_t{3}, vals)); }, [&]() { return int64_t{0}; });
              if (al_is_null(scale) || al_is_null(disp)) {
                return xaire_trap("type", "l.loadx scale/disp must be integer");
              } else {
                const auto [okh, hres] = xaire_host_loadx_shortcut(al_nth(int64_t{0}, vals), idx, scale, disp, mty, dgen);
                if (al_eq(okh, al_sym("err"))) {
                  return al_values(nullptr, hres);
                } else if (!al_is_null(okh)) {
                  return xaire_finish1(st, dsts, hres, facts);
                } else {
                  return xaire_ok_star_(
                    (baddr(xaire_base_addr(al_nth(int64_t{0}, vals), dgen, agen)))(eff(xaire_check_addr_live((baddr + ((idx * scale) + disp)), dgen, agen))),
                    xaire_finish1(st, dsts, xaire_mem_load(mem, eff, mty), facts)
                  );
                }
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "l.storex")) {
        const auto mr = xaire_extract_mty_and_rest(args, nullptr);
        const auto mty0 = al_head(mr);
        const auto rem = al_tail(mr);
        if (xaire_list_len(rem) < int64_t{3}) {
          return xaire_trap("arity", "l.storex expects base, idx, val");
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(baddr(xaire_base_addr(al_nth(int64_t{0}, vals), dgen, agen)), idx(xaire_req_int(al_nth(int64_t{1}, vals), op))),
            [&]() -> AlVal {
              const auto nvals = xaire_list_len(vals);
              const auto scale = al_if((nvals >= int64_t{4}), [&]() { return xaire_unwrap_int(al_nth(int64_t{2}, vals)); }, [&]() { return int64_t{8}; });
              const auto disp = al_if((nvals >= int64_t{5}), [&]() { return xaire_unwrap_int(al_nth(int64_t{3}, vals)); }, [&]() { return int64_t{0}; });
              const auto sval = al_head(al_reverse(vals));
              const auto mty = al_if(al_is_null(mty0), [&]() { return xaire_op_val_type(al_head(al_reverse(rem)), vt); }, [&]() { return mty0; });
              if (al_is_null(scale) || al_is_null(disp)) {
                return xaire_trap("type", "l.storex scale/disp must be integer");
              } else {
                return xaire_ok_star_(
                  (eff(xaire_check_addr_live((baddr + ((idx * scale) + disp)), dgen, agen)))(nm(xaire_mem_store_safe(mem, eff, mty, sval, op))),
                  al_values(true, xaire_st_with_mem(
                    st,
                    al_fx_add(pc, int64_t{1}),
                    env,
                    agen,
                    nm,
                    hp,
                    tc,
                    int64_t{1},
                    asize
                  ))
                );
              }
            }()
          );
        }
      } else {
        return xaire_eval_l_mem_atomic(inst, st);
      }
    }()
  );
}

/// Executes AIR-L atomics (`l.cas`, `l.xchg`, `l.xadd`), fuel-charged `l.memcpy`/`l.memset`,
/// and TC slot `l.tc.load`/`l.tc.store`, trapping on any other memory op.
// local
[[nodiscard]] AlVal xaire_eval_l_mem_atomic([[maybe_unused]] XaaeAnyList inst, XaaeState st) {
  return xaire_with_lmem_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, "l.cas")) {
        const auto mr = xaire_extract_mty_and_rest(args, d0ty);
        const auto mty = al_head(mr);
        const auto rem = al_tail(mr);
        if (xaire_list_len(rem) < int64_t{4}) {
          return xaire_trap("arity", "l.cas expects base, off, old, new");
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(eff(
              xaire_resolve_mem_addr(
                al_nth(int64_t{0}, vals),
                al_nth(int64_t{1}, vals),
                op,
                dgen,
                agen,
                xaire_type_bytes(mty)
              )
            )),
            [&]() -> AlVal {
              const auto cur = xaire_mem_load(mem, eff, mty);
              const auto eqp = xaire_cas_eq_p(mty, cur, al_nth(int64_t{2}, vals));
              return xaire_ok_star_(
                (nm(al_if(al_truthy(eqp), [&]() { return xaire_mem_store_safe(mem, eff, mty, al_nth(int64_t{3}, vals), op); }, [&]() { return al_values(true, mem); })))(),
                [&]() -> AlVal {
                  const auto res = al_if((xaire_list_len(dsts) == int64_t{2}), [&]() { return al_list(cur, xaire_mk_b1(eqp)); }, [&]() { return al_list(cur); });
                  return xaire_finish_mem(st, dsts, res, facts, agen, nm, hp, tc, int64_t{1}, asize);
                }()
              );
            }()
          );
        }
      } else if (al_equal(xar_case_k, "l.xchg") || al_equal(xar_case_k, "l.xadd")) {
        const auto mr = xaire_extract_mty_and_rest(args, d0ty);
        const auto mty = al_head(mr);
        const auto rem = al_tail(mr);
        if (xaire_list_len(rem) < int64_t{3}) {
          return xaire_trap("arity", al_cat(op, " expects base, off, val"));
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(eff(
              xaire_resolve_mem_addr(
                al_nth(int64_t{0}, vals),
                al_nth(int64_t{1}, vals),
                op,
                dgen,
                agen,
                xaire_type_bytes(mty)
              )
            )),
            [&]() -> AlVal {
              const auto cur = xaire_mem_load(mem, eff, mty);
              const auto arg = al_nth(int64_t{2}, vals);
              return xaire_ok_star_(
                (newv(
                  [&]() -> AlVal {
                    if (al_equal(op, "l.xchg")) {
                      return al_values(true, arg);
                    } else {
                      return xaire_ok_star_(
                        (ia(xaire_req_int(arg, op)))(),
                        [&]() -> AlVal {
                          const auto ic = xaire_unwrap_int(cur);
                          return al_values(true, xaire_mk_int_typed(
                            (al_if(al_is_int(ic), [&]() { return ic; }, [&]() { return int64_t{0}; }) + ia),
                            mty
                          ));
                        }()
                      );
                    }
                  }()
                ))(nm(xaire_mem_store_safe(mem, eff, mty, newv, op))),
                xaire_finish_mem(st, dsts, al_list(cur), facts, agen, nm, hp, tc, int64_t{1}, asize)
              );
            }()
          );
        }
      } else if (al_equal(xar_case_k, "l.memcpy") || al_equal(xar_case_k, "l.memset")) {
        return xaire_req_min_arity(
          int64_t{3},
          op,
          args,
          xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(daddr(xaire_base_addr(al_nth(int64_t{0}, vals), dgen, agen)), arg1(al_if(al_equal(op, "l.memcpy"), [&]() { return xaire_base_addr(al_nth(int64_t{1}, vals), dgen, agen); }, [&]() { return xaire_req_int(al_nth(int64_t{1}, vals), op); })), n(xaire_req_int(al_nth(int64_t{2}, vals), op))),
            [&]() -> AlVal {
              if (n < int64_t{0}) {
                return xaire_trap("bounds", al_cat(op, " negative length"));
              } else if ((xaire_st_fuel(st) - (int64_t{1} + n)) < int64_t{0}) {
                return xaire_trap("fuel", al_cat(op, " fuel limit exhausted"));
              } else {
                const auto nm = al_if(al_equal(op, "l.memcpy"), [&]() { return xaire_memcpy(mem, daddr, arg1, n); }, [&]() { return xaire_memset_loop(mem, daddr, arg1, int64_t{0}, n); });
                return al_values(true, xaire_st_with_mem(
                  st,
                  al_fx_add(pc, int64_t{1}),
                  env,
                  agen,
                  nm,
                  hp,
                  tc,
                  (int64_t{1} + n),
                  asize
                ));
              }
            }()
          )
        );
      } else if (al_equal(xar_case_k, "l.tc.load")) {
        const auto mr = xaire_extract_mty_and_rest(args, d0ty);
        const auto mty = al_head(mr);
        const auto rem = al_tail(mr);
        const auto nrem = xaire_list_len(rem);
        const auto sname = al_if((al_is_pair(rem) && al_is_pair(al_head(rem))), [&]() { return al_nth(int64_t{1}, al_head(rem)); }, [&]() { return ""; });
        const auto sinfo = xaire_tc_slot_info(sname);
        const auto qw = xaire_tc_slot_qwords(sname);
        if (al_is_null(sinfo)) {
          return xaire_trap("user", al_cat("unknown TC slot: ", sname));
        } else if ((!(nrem == int64_t{1})) && (!(nrem == int64_t{2}))) {
          return xaire_trap("arity", "l.tc.load expects slot [idx]");
        } else {
          return xaire_ok_star_(
            (ivals(xaire_eval_ops(al_tail(rem), env, mdata, vt)))(idx(al_if(al_is_pair(ivals), [&]() { return xaire_req_int(al_head(ivals), op); }, [&]() { return al_values(true, int64_t{0}); }))),
            [&]() -> AlVal {
              if (al_is_pair(ivals) && ((idx < int64_t{0}) || (idx >= qw))) {
                return xaire_trap("bounds", al_cat("l.tc.load index out of bounds for ", sname));
              } else {
                const auto raw_v = al_get(tc, (al_nth(int64_t{0}, sinfo) + (idx * int64_t{8})));
                const auto res = [&]() -> AlVal {
                  if (!al_is_null(raw_v)) {
                    return raw_v;
                  } else if (al_truthy(al_nth(int64_t{1}, sinfo))) {
                    return nullptr;
                  } else if (al_equal(mty, "val")) {
                    return nullptr;
                  } else if (al_equal(mty, "ptr")) {
                    return xaire_mk_ptr(int64_t{0});
                  } else if (al_equal(mty, "f64")) {
                    return xaire_mk_f64(al_f64(int64_t{0}));
                  } else {
                    return xaire_mk_i64(int64_t{0});
                  }
                }();
                return xaire_finish1(st, dsts, res, facts);
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "l.tc.store")) {
        const auto mr = xaire_extract_mty_and_rest(args, nullptr);
        const auto rem = al_tail(mr);
        const auto sname = al_if((al_is_pair(rem) && al_is_pair(al_head(rem))), [&]() { return al_nth(int64_t{1}, al_head(rem)); }, [&]() { return ""; });
        const auto sinfo = xaire_tc_slot_info(sname);
        const auto qw = xaire_tc_slot_qwords(sname);
        if (al_is_null(sinfo)) {
          return xaire_trap("user", al_cat("unknown TC slot: ", sname));
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(al_tail(rem), env, mdata, vt)))(),
            [&]() -> AlVal {
              const auto nvals = xaire_list_len(vals);
              if ((nvals < int64_t{1}) || (nvals > int64_t{2})) {
                return xaire_trap("arity", "l.tc.store expects slot [idx] val");
              } else {
                return xaire_ok_star_(
                  (idx(al_if((nvals == int64_t{2}), [&]() { return xaire_req_int(al_nth(int64_t{0}, vals), op); }, [&]() { return al_values(true, int64_t{0}); })))(),
                  [&]() -> AlVal {
                    if ((nvals == int64_t{2}) && ((idx < int64_t{0}) || (idx >= qw))) {
                      return xaire_trap("bounds", al_cat("l.tc.store index out of bounds for ", sname));
                    } else {
                      const auto sv = al_if((nvals == int64_t{2}), [&]() { return al_nth(int64_t{1}, vals); }, [&]() { return al_nth(int64_t{0}, vals); });
                      const auto ntc = al_put(tc, (al_nth(int64_t{0}, sinfo) + (idx * int64_t{8})), sv);
                      return al_values(true, xaire_st_with_mem(
                        st,
                        al_fx_add(pc, int64_t{1}),
                        env,
                        agen,
                        mem,
                        hp,
                        ntc,
                        int64_t{1},
                        asize
                      ));
                    }
                  }()
                );
              }
            }()
          );
        }
      } else {
        return xaire_trap("user", al_cat("unhandled mem op ", op));
      }
    }()
  );
}

/// Initializes payload slots (from offset 8 to limit) of an `l.alloc.fill` allocation with a repeated fill value.
[[nodiscard]] XaaeMemMap xaire_alloc_fill_loop(XaaeMemMap mem, AlVal base, AlVal off, AlVal limit, AlVal v) {
  if (off >= limit) {
    return mem;
  } else {
    return xaire_alloc_fill_loop(
      xaire_mem_store(mem, (base + off), "val", v),
      base,
      (off + int64_t{8}),
      limit,
      v
    );
  }
}

/// Binds the operands, destination type and interpreter state fields shared by the AIR-L SIMD
/// handlers `xaire-eval-simd` and `xaire-eval-simd-lanes` (expects `inst` and `st` in scope).
// macro
[[nodiscard]] AlVal xaire_with_simd_ctx(const std::vector<AlVal>& body) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("op"), sexp(al_sym("nth"), int64_t{2}, al_sym("inst"))),
      sexp(al_sym("args"), sexp(al_sym("nth"), int64_t{3}, al_sym("inst"))),
      sexp(al_sym("dsts"), sexp(al_sym("nth"), int64_t{1}, al_sym("inst"))),
      sexp(al_sym("facts"), sexp(al_sym("nth"), int64_t{4}, al_sym("inst"))),
      sexp(
        al_sym("d0ty"),
        sexp(
          al_sym("if"),
          sexp(al_sym("pairp"), al_sym("dsts")),
          sexp(al_sym("nth"), int64_t{1}, sexp(al_sym("car"), al_sym("dsts"))),
          nullptr
        )
      ),
      sexp(al_sym("fn"), sexp(al_sym("xaire-st-fn"), al_sym("st"))),
      sexp(al_sym("blk"), sexp(al_sym("xaire-st-blk"), al_sym("st"))),
      sexp(al_sym("pc"), sexp(al_sym("xaire-st-pc"), al_sym("st"))),
      sexp(al_sym("env"), sexp(al_sym("xaire-st-env"), al_sym("st"))),
      sexp(al_sym("vt"), sexp(al_sym("at"), al_sym("fn"), int64_t{6})),
      sexp(al_sym("dgen"), sexp(al_sym("xaire-st-dgen"), al_sym("st"))),
      sexp(al_sym("agen"), sexp(al_sym("xaire-st-agen"), al_sym("st"))),
      sexp(al_sym("mem"), sexp(al_sym("xaire-st-mem"), al_sym("st"))),
      sexp(al_sym("mdata"), sexp(al_sym("xaire-st-data"), al_sym("st")))
    ),
    al_unquote_splice(body)
  ));
}

/// Sum a group of signed products exactly so the caller can wrap once at the specified output width.
// local
[[nodiscard]] AlVal xaire_sdot_sum(auto xs, auto ys, auto count, auto acc) {
  if (count == int64_t{0}) {
    return acc;
  } else {
    return xaire_sdot_sum(
      al_tail(xs),
      al_tail(ys),
      al_fx_sub(count, int64_t{1}),
      (acc + (al_head(xs) * al_head(ys)))
    );
  }
}

/// Walk the disjoint groups and accumulate modulo 2^32 in each output lane.
// local
[[nodiscard]] AlVal xaire_sdot_lanes(auto cs, auto xs, auto ys, auto count, auto out) {
  if (al_is_null(cs)) {
    return al_reverse(out);
  } else {
    return xaire_sdot_lanes(
      al_tail(cs),
      xaire_simd_drop(xs, count),
      xaire_simd_drop(ys, count),
      count,
      al_cons(xaire_int_wrap(xaire_sdot_sum(xs, ys, count, al_head(cs)), int64_t{32}), out)
    );
  }
}

/// Check operand lane kinds and widths before interpreting the signed-dot groups.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_sdot(auto cs, auto xs, auto ys) {
  const auto ety = al_nth(int64_t{1}, xs);
  const auto count = [&]() -> AlVal {
    if (al_equal(ety, "i8")) {
      return int64_t{4};
    } else if (al_equal(ety, "i16")) {
      return int64_t{2};
    } else {
      return int64_t{0};
    }
  }();
  if ((count > int64_t{0}) &&
    al_truthy(xaire_tag_head_p(cs, al_sym("xaire-vec"))) &&
    al_truthy(xaire_tag_head_p(xs, al_sym("xaire-vec"))) &&
    al_truthy(xaire_tag_head_p(ys, al_sym("xaire-vec"))) &&
    al_equal(al_nth(int64_t{1}, cs), "i32") &&
    al_equal(al_nth(int64_t{1}, ys), ety) &&
    (xaire_list_len(al_nth(int64_t{2}, cs)) == int64_t{4}) &&
    (xaire_list_len(al_nth(int64_t{2}, xs)) == al_fx_mul(count, int64_t{4})) &&
    (xaire_list_len(al_nth(int64_t{2}, ys)) == al_fx_mul(count, int64_t{4}))) {
    return std::make_tuple(true, xaire_mk_vec(
      "i32",
      xaire_sdot_lanes(
        al_nth(int64_t{2}, cs),
        al_nth(int64_t{2}, xs),
        al_nth(int64_t{2}, ys),
        count,
        nullptr
      )
    ));
  } else {
    return xaire_trap("type", "v.sdot expects i32x4 and matching i8x16 or i16x8 operands");
  }
}

/// Convert raw lane bits directly so host float conversion cannot alter a NaN payload.
// local
[[nodiscard]] std::vector<AlVal> xaire_f16_lanes(bool widen, std::vector<AlVal> xs, int64_t n, std::vector<AlVal> out) {
  if (n == int64_t{0}) {
    return al_reverse(out);
  } else {
    const auto bits = al_if(widen, [&]() { return xaire_f16_widen_bits(al_head(xs)); }, [&]() { return xaire_int_wrap(xaire_f16_narrow_bits(al_head(xs)), int64_t{16}); });
    return xaire_f16_lanes(widen, al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(bits, out));
  }
}

/// Interpret both vector conversion shapes and reject invalid half selectors or lane types.
// local
[[nodiscard]] AlVal xaire_eval_v_f16(std::string op, XaaeAnyList args, AlVal env, AlVal mdata, AlVal vt) {
  return xaire_req_min_arity(
    int64_t{2},
    op,
    args,
    xaire_ok_star_(
      (xs(xaire_eval_ops(args, env, mdata, vt)))(),
      [&]() -> AlVal {
        const auto lo = al_nth(int64_t{0}, xs);
        const auto hi = al_nth(int64_t{1}, xs);
        if (al_equal(op, "v.f16.widen")) {
          return xaire_ok_star_(
            (half(xaire_req_int(hi, op)))(),
            [&]() -> AlVal {
              if (al_truthy(xaire_tag_head_p(lo, al_sym("xaire-vec"))) &&
                xaire_simd_vec_matches_mty_p(lo, sexp(al_sym("vec"), "i16", int64_t{8})) &&
                ((half == int64_t{0}) || (half == int64_t{1}))) {
                return al_values(true, xaire_mk_vec(
                  "f32",
                  xaire_f16_lanes(
                    true,
                    xaire_simd_drop(al_nth(int64_t{2}, lo), (half * int64_t{4})),
                    int64_t{4},
                    {}
                  )
                ));
              } else {
                return xaire_trap("type", "v.f16.widen expects i16x8 and a half selector (0 or 1)");
              }
            }()
          );
        } else if (al_truthy(xaire_tag_head_p(lo, al_sym("xaire-vec"))) &&
          al_truthy(xaire_tag_head_p(hi, al_sym("xaire-vec"))) &&
          xaire_simd_vec_matches_mty_p(lo, sexp(al_sym("vec"), "f32", int64_t{4})) &&
          xaire_simd_vec_matches_mty_p(hi, sexp(al_sym("vec"), "f32", int64_t{4}))) {
          return al_values(true, xaire_mk_vec(
            "i16",
            xaire_f16_lanes(
              false,
              al_append(al_nth(int64_t{2}, lo), al_nth(int64_t{2}, hi)),
              int64_t{8},
              {}
            )
          ));
        } else {
          return xaire_trap("type", "v.f16.narrow expects two f32x4 vectors");
        }
      }()
    )
  );
}

/// Executes AIR-L SIMD memory, elementwise, fused and dot operations, delegating lane operations to
/// `xaire-eval-simd-lanes`.
[[nodiscard]] AlVal xaire_eval_simd(XaaeAnyList inst, XaaeState st) {
  return xaire_with_simd_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, "v.load")) {
        const auto mr = xaire_extract_mty_and_rest(args, d0ty);
        const auto vty = al_head(mr);
        const auto rem = al_tail(mr);
        if ((!(al_is_pair(vty) && al_eq(al_head(vty), al_sym("vec")))) ||
          (xaire_list_len(rem) < int64_t{2})) {
          return xaire_trap("type", "v.load invalid vector type or args");
        } else {
          const auto ety = al_nth(int64_t{1}, vty);
          const auto lanes = al_nth(int64_t{2}, vty);
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(eff(
              xaire_resolve_mem_addr(
                al_nth(int64_t{0}, vals),
                al_nth(int64_t{1}, vals),
                op,
                dgen,
                agen,
                nullptr
              )
            )),
            xaire_finish1(
              st,
              dsts,
              xaire_mk_vec(
                ety,
                xaire_simd_load_loop(mem, eff, ety, xaire_type_bytes(ety), int64_t{0}, lanes, nullptr)
              ),
              facts
            )
          );
        }
      } else if (al_equal(xar_case_k, "v.store")) {
        const auto mr = xaire_extract_mty_and_rest(args, nullptr);
        const auto rem = al_tail(mr);
        if (xaire_list_len(rem) < int64_t{3}) {
          return xaire_trap("arity", "v.store expects base, off, vec");
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
            [&]() -> AlVal {
              const auto vv = al_nth(int64_t{2}, vals);
              if (!(al_truthy(xaire_tag_head_p(vv, al_sym("xaire-vec"))))) {
                return xaire_trap("type", "v.store expects vector value");
              } else {
                return xaire_ok_star_(
                  (eff(
                    xaire_resolve_mem_addr(
                      al_nth(int64_t{0}, vals),
                      al_nth(int64_t{1}, vals),
                      op,
                      dgen,
                      agen,
                      nullptr
                    )
                  ))(),
                  [&]() -> AlVal {
                    const auto ety = al_nth(int64_t{1}, vv);
                    const auto nm = xaire_simd_store_loop(
                      mem,
                      eff,
                      ety,
                      xaire_type_bytes(ety),
                      al_nth(int64_t{2}, vv),
                      int64_t{0}
                    );
                    return al_values(true, xaire_st_with_mem(
                      st,
                      al_fx_add(pc, int64_t{1}),
                      env,
                      agen,
                      nm,
                      al_at_c<11>(st),
                      al_at_c<12>(st),
                      int64_t{1},
                      al_at_c<20>(st)
                    ));
                  }()
                );
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "v.broadcast")) {
        const auto mr = xaire_extract_mty_and_rest(args, d0ty);
        const auto vty = al_head(mr);
        const auto rem = al_tail(mr);
        if ((!(al_is_pair(vty) && al_eq(al_head(vty), al_sym("vec")))) ||
          (xaire_list_len(rem) < int64_t{1})) {
          return xaire_trap("type", "v.broadcast invalid vector type or args");
        } else {
          const auto ety = al_nth(int64_t{1}, vty);
          const auto lanes = al_nth(int64_t{2}, vty);
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(sv(
              [&]() -> AlVal {
                if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
                  return xaire_ok_star_(
                    (fv(xaire_req_f64(al_nth(int64_t{0}, vals), op)))(),
                    al_values(true, xaire_simd_f64_to_lane(
                      ety,
                      al_if(al_equal(ety, "f32"), [&]() { return xaire_round_f32(fv); }, [&]() { return fv; })
                    ))
                  );
                } else {
                  return xaire_ok_star_(
                    (iv(xaire_req_int(al_nth(int64_t{0}, vals), op)))(),
                    al_values(true, xaire_int_wrap(iv, xaire_type_bits(ety)))
                  );
                }
              }()
            )),
            xaire_finish1(st, dsts, xaire_mk_vec(ety, xaire_simd_bcast_loop(lanes, sv, {})), facts)
          );
        }
      } else if (al_equal(xar_case_k, "v.add") || al_equal(xar_case_k, "v.sub") || al_equal(xar_case_k, "v.mul") || al_equal(xar_case_k, "v.min") || al_equal(xar_case_k, "v.max") || al_equal(xar_case_k, "v.cmpeq") || al_equal(xar_case_k, "v.cmpgt") || al_equal(xar_case_k, "v.or") || al_equal(xar_case_k, "v.and") || al_equal(xar_case_k, "v.xor")) {
        if (xaire_list_len(args) < int64_t{2}) {
          return xaire_trap("arity", al_cat(op, " expects 2 vectors"));
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(),
            [&]() -> AlVal {
              const auto v0 = al_nth(int64_t{0}, vals);
              const auto v1 = al_nth(int64_t{1}, vals);
              if ((!(al_truthy(xaire_tag_head_p(v0, al_sym("xaire-vec"))))) ||
                (!(al_truthy(xaire_tag_head_p(v1, al_sym("xaire-vec"))))) ||
                (!(al_equal(al_nth(int64_t{1}, v0), al_nth(int64_t{1}, v1)))) ||
                (!(xaire_list_len(al_nth(int64_t{2}, v0)) == xaire_list_len(al_nth(int64_t{2}, v1))))) {
                return xaire_trap("type", al_cat(op, " expects matching xaire-vec operands"));
              } else {
                const auto ety = al_nth(int64_t{1}, v0);
                const auto lanes = al_if((al_equal(op, "v.or") || al_equal(op, "v.and") || al_equal(op, "v.xor")), [&]() { return xaire_simd_bit_loop(op, ety, al_nth(int64_t{2}, v0), al_nth(int64_t{2}, v1), nullptr); }, [&]() { return xaire_simd_map2(op, ety, al_nth(int64_t{2}, v0), al_nth(int64_t{2}, v1), nullptr); });
                return xaire_finish1(st, dsts, xaire_mk_vec(ety, lanes), facts);
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "v.sdot")) {
        return xaire_ok_star_(
          (vs(xaire_eval_ops(args, env, mdata, vt)))(v(xaire_sdot(al_nth(int64_t{0}, vs), al_nth(int64_t{1}, vs), al_nth(int64_t{2}, vs)))),
          xaire_finish1(st, dsts, v, facts)
        );
      } else if (al_equal(xar_case_k, "v.fma")) {
        if (xaire_list_len(args) < int64_t{3}) {
          return xaire_trap("arity", "v.fma expects 3 vectors");
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(),
            [&]() -> AlVal {
              const auto v0 = al_nth(int64_t{0}, vals);
              const auto v1 = al_nth(int64_t{1}, vals);
              const auto v2 = al_nth(int64_t{2}, vals);
              if ((!(al_truthy(xaire_tag_head_p(v0, al_sym("xaire-vec"))))) ||
                (!(al_truthy(xaire_tag_head_p(v1, al_sym("xaire-vec"))))) ||
                (!(al_truthy(xaire_tag_head_p(v2, al_sym("xaire-vec"))))) ||
                (!(al_equal(al_nth(int64_t{1}, v0), al_nth(int64_t{1}, v1)))) ||
                (!(al_equal(al_nth(int64_t{1}, v0), al_nth(int64_t{1}, v2)))) ||
                (!(xaire_list_len(al_nth(int64_t{2}, v0)) == xaire_list_len(al_nth(int64_t{2}, v1)))) ||
                (!(xaire_list_len(al_nth(int64_t{2}, v0)) == xaire_list_len(al_nth(int64_t{2}, v2))))) {
                return xaire_trap("type", "v.fma expects matching xaire-vec operands");
              } else {
                const auto ety = al_nth(int64_t{1}, v0);
                return xaire_finish1(
                  st,
                  dsts,
                  xaire_mk_vec(
                    ety,
                    xaire_simd_map3(
                      ety,
                      al_nth(int64_t{2}, v0),
                      al_nth(int64_t{2}, v1),
                      al_nth(int64_t{2}, v2),
                      nullptr
                    )
                  ),
                  facts
                );
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "v.movemask")) {
        const auto has_ty = (al_is_pair(args) && al_eq(al_head(al_head(args)), al_sym("imm-type")));
        const auto mty = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, al_head(args)); }, [&]() { return nullptr; });
        const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
        if (!(xaire_list_len(rem) == int64_t{1})) {
          return xaire_trap("arity", "v.movemask expects exactly 1 vector");
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
            [&]() -> AlVal {
              const auto v0 = al_nth(int64_t{0}, vals);
              if (!(al_truthy(xaire_tag_head_p(v0, al_sym("xaire-vec"))))) {
                return xaire_trap("type", "v.movemask expects xaire-vec");
              } else if (!(xaire_simd_vec_matches_mty_p(v0, mty))) {
                return xaire_trap("type", "v.movemask operand mismatches imm-type");
              } else {
                return xaire_finish1(
                  st,
                  dsts,
                  xaire_mk_i64(
                    xaire_simd_movemask_loop(
                      al_nth(int64_t{1}, v0),
                      al_nth(int64_t{2}, v0),
                      int64_t{1},
                      int64_t{0}
                    )
                  ),
                  facts
                );
              }
            }()
          );
        }
      } else {
        return xaire_eval_simd_lanes(inst, st);
      }
    }()
  );
}

/// Executes the lane-wise SIMD ops `v.div`, `v.sqrt` (f64 lanes only), `v.reduce`, `v.widen`, `v.extract` and the
/// no-op `v.zeroupper`, trapping on any other SIMD op.
// local
[[nodiscard]] AlVal xaire_eval_simd_lanes([[maybe_unused]] XaaeAnyList inst, XaaeState st) {
  return xaire_with_simd_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, "v.f16.widen") || al_equal(xar_case_k, "v.f16.narrow")) {
        return xaire_ok_star_(
          (v(xaire_eval_v_f16(op, args, env, mdata, vt)))(),
          xaire_finish1(st, dsts, v, facts)
        );
      } else if (al_equal(xar_case_k, "v.div") || al_equal(xar_case_k, "v.sqrt")) {
        const auto n = (al_equal(op, "v.div") ? int64_t{2} : int64_t{1});
        if (!(xaire_list_len(args) == n)) {
          return xaire_trap(
            "arity",
            al_cat(op, ((n == int64_t{2}) ? " expects 2 vectors" : " expects 1 vector"))
          );
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(),
            [&]() -> AlVal {
              const auto v0 = al_nth(int64_t{0}, vals);
              const auto v1 = al_nth(al_fx_sub(n, int64_t{1}), vals);
              if ((!(al_truthy(xaire_tag_head_p(v0, al_sym("xaire-vec"))))) ||
                (!(al_truthy(xaire_tag_head_p(v1, al_sym("xaire-vec"))))) ||
                (!(al_equal(al_nth(int64_t{1}, v0), "f64"))) ||
                (!(al_equal(al_nth(int64_t{1}, v1), "f64"))) ||
                (!(xaire_list_len(al_nth(int64_t{2}, v0)) == xaire_list_len(al_nth(int64_t{2}, v1))))) {
                return xaire_trap("type", al_cat(op, " expects matching f64 xaire-vec operands"));
              } else {
                return xaire_finish1(
                  st,
                  dsts,
                  xaire_mk_vec(
                    "f64",
                    xaire_simd_fdiv_sqrt_loop(op, al_nth(int64_t{2}, v0), al_nth(int64_t{2}, v1), nullptr)
                  ),
                  facts
                );
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "v.reduce")) {
        const auto has_rop = (al_is_pair(args) && al_eq(al_head(al_head(args)), al_sym("imm-sym")));
        const auto rop = al_if(al_truthy(has_rop), [&]() { return al_string_downcase(al_nth(int64_t{1}, al_head(args))); }, [&]() { return "add"; });
        const auto rem0 = al_if(al_truthy(has_rop), [&]() { return al_tail(args); }, [&]() { return args; });
        const auto has_ty = (al_is_pair(rem0) && al_eq(al_head(al_head(rem0)), al_sym("imm-type")));
        const auto mty = al_if(al_truthy(has_ty), [&]() { return al_nth(int64_t{1}, al_head(rem0)); }, [&]() { return nullptr; });
        const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(rem0); }, [&]() { return rem0; });
        if (!(xaire_list_len(rem) == int64_t{1})) {
          return xaire_trap("arity", "v.reduce expects exactly 1 vector");
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
            [&]() -> AlVal {
              const auto v0 = al_nth(int64_t{0}, vals);
              if ((!(al_truthy(xaire_tag_head_p(v0, al_sym("xaire-vec"))))) ||
                al_is_null(al_nth(int64_t{2}, v0))) {
                return xaire_trap("type", "v.reduce expects non-empty xaire-vec");
              } else if (!(xaire_simd_vec_matches_mty_p(v0, mty))) {
                return xaire_trap("type", "v.reduce operand mismatches imm-type");
              } else {
                const auto ety = al_nth(int64_t{1}, v0);
                const auto es = al_nth(int64_t{2}, v0);
                const auto is_fl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
                if (!(xaire_simd_reduce_op_ok_p(rop, al_truthy(is_fl)))) {
                  return xaire_trap("type", al_cat("v.reduce invalid reduction op ", rop));
                } else {
                  const auto init = al_if(al_truthy(is_fl), [&]() { return xaire_simd_lane_to_f64(ety, al_head(es)); }, [&]() { return al_head(es); });
                  const auto red0 = xaire_simd_reduce_loop(rop, ety, al_tail(es), init);
                  const auto red = al_if(al_equal(ety, "f32"), [&]() { return xaire_round_f32(red0); }, [&]() { return red0; });
                  const auto res = al_if(al_truthy(is_fl), [&]() { return xaire_mk_f64(red); }, [&]() { return xaire_mk_int_typed(red, ety); });
                  return xaire_finish1(st, dsts, res, facts);
                }
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "v.widen")) {
        const auto mr = xaire_extract_mty_and_rest(args, d0ty);
        const auto vty = al_head(mr);
        const auto rem = al_tail(mr);
        if ((!(al_is_pair(vty) && al_eq(al_head(vty), al_sym("vec")))) ||
          (!(xaire_list_len(rem) == int64_t{1}))) {
          return xaire_trap("type", "v.widen invalid vector type or args");
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
            [&]() -> AlVal {
              const auto v0 = al_nth(int64_t{0}, vals);
              if ((!(al_truthy(xaire_tag_head_p(v0, al_sym("xaire-vec"))))) ||
                (xaire_list_len(al_nth(int64_t{2}, v0)) < al_nth(int64_t{2}, vty))) {
                return xaire_trap("type", "v.widen expects a xaire-vec with enough lanes");
              } else {
                const auto res = xaire_mk_vec(
                  al_nth(int64_t{1}, vty),
                  xaire_simd_widen_loop(
                    al_nth(int64_t{1}, v0),
                    al_nth(int64_t{1}, vty),
                    al_nth(int64_t{2}, v0),
                    al_nth(int64_t{2}, vty),
                    nullptr
                  )
                );
                return xaire_finish1(st, dsts, res, facts);
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "v.extract")) {
        const auto mr = xaire_extract_mty_and_rest(args, d0ty);
        const auto rty = al_head(mr);
        const auto rem = al_tail(mr);
        const auto k_op = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return nullptr; });
        const auto k = al_if((al_is_pair(k_op) && al_eq(al_head(k_op), al_sym("imm-i"))), [&]() { return al_nth(int64_t{1}, k_op); }, [&]() { return int64_t{-1}; });
        if (al_is_null(rty) || (k < int64_t{0}) || (!(xaire_list_len(rem) == int64_t{2}))) {
          return xaire_trap("type", "v.extract expects a type, a vector and an immediate index");
        } else {
          return xaire_ok_star_(
            (vals(xaire_eval_ops_loop(al_list(al_head(rem)), env, mdata, vt, nullptr)))(),
            [&]() -> AlVal {
              const auto v0 = al_nth(int64_t{0}, vals);
              const auto ety = al_if(al_truthy(xaire_tag_head_p(v0, al_sym("xaire-vec"))), [&]() { return al_nth(int64_t{1}, v0); }, [&]() { return nullptr; });
              const auto es = al_if(al_is_null(ety), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, v0); });
              const auto vec_p = (al_is_pair(rty) && al_eq(al_head(rty), al_sym("vec")));
              const auto m = al_if(al_truthy(vec_p), [&]() { return al_nth(int64_t{2}, rty); }, [&]() { return int64_t{1}; });
              const auto first = (k * m);
              if (al_is_null(ety) || ((first + m) > xaire_list_len(es))) {
                return xaire_trap("type", "v.extract lane or part out of range");
              } else {
                const auto part = xaire_simd_take(xaire_simd_drop(es, first), m, nullptr);
                const auto lane = al_head(part);
                const auto res = [&]() -> AlVal {
                  if (al_truthy(vec_p)) {
                    return xaire_mk_vec(ety, part);
                  } else if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
                    return xaire_mk_f64(xaire_simd_lane_to_f64(ety, lane));
                  } else {
                    return xaire_mk_int_typed(lane, ety);
                  }
                }();
                return xaire_finish1(st, dsts, res, facts);
              }
            }()
          );
        }
      } else if (al_equal(xar_case_k, "v.zeroupper")) {
        return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), env));
      } else {
        return xaire_trap("user", al_cat("unknown simd op ", op));
      }
    }()
  );
}

/// Allocates a fresh mutable register-file `!vec` (for `nregs <= 48`) with slot 0 = nil, slot 1 = slot-map, slots 2..n-1 = unbound.
// !unique: -> (!vec any)
[[nodiscard]] std::vector<AlVal> xaire_new_regs_mut(int64_t nregs, XaaeStrMap smap) {
  const std::vector<AlVal> v = al_vec_make(nregs, xaire_missing_operand); // !unique
  return al_put(al_put(v, int64_t{0}, nullptr), int64_t{1}, smap);
}

/// Allocates an initial SSA environment: dense `vec` when `nregs` is in `2..48`, or empty `(map)` for large functions (`nregs == 0`).
[[nodiscard]] XaaeEnvMap xaire_new_regs(int64_t nregs, AlVal smap) {
  if ((nregs >= int64_t{2}) && (nregs <= int64_t{48})) {
    const std::vector<AlVal> v = al_vec_make(nregs, xaire_missing_operand); // !unique
    return al_put(al_put(v, int64_t{0}, nullptr), int64_t{1}, smap);
  } else {
    return AlMap{};
  }
}

/// Resets SSA slots `i..n-1` of a reused register-file `!vec` back to unbound in place (zero allocation).
// local
// !unique: v: (!vec any), -> (!vec any)
[[nodiscard]] std::vector<AlVal> xaire_clear_regs_loop(std::vector<AlVal> v, int64_t i, int64_t n) {
  if (i >= n) {
    return v;
  } else {
    return xaire_clear_regs_loop(al_put(v, i, xaire_missing_operand), al_fx_add(i, int64_t{1}), n);
  }
}

/// Clears MV-count slot 0 and SSA slots `2..n-1` in place for zero-allocation self-tailcall reuse.
// !unique: v: (!vec any), -> (!vec any)
[[nodiscard]] std::vector<AlVal> xaire_clear_regs(std::vector<AlVal> v, int64_t n) {
  return xaire_clear_regs_loop(al_put(v, int64_t{0}, nullptr), int64_t{2}, n);
}

/// Copies elements `i..n-1` from an immutable register-file `vec` into a fresh mutable `!vec`.
// local
// !unique: dst: (!vec any), -> (!vec any)
[[nodiscard]] std::vector<AlVal> xaire_thaw_regs_loop(std::vector<AlVal> src, std::vector<AlVal> dst, int64_t i, int64_t n) {
  if (i >= n) {
    return dst;
  } else {
    return xaire_thaw_regs_loop(src, al_put(dst, i, al_at(src, i)), al_fx_add(i, int64_t{1}), n);
  }
}

/// Thaws a snapshot register-file `vec` into a fresh `!vec` for in-place execution in `xaire-step-loop-fast`.
// !unique: -> (!vec any)
[[nodiscard]] std::vector<AlVal> xaire_thaw_regs(XaaeEnvMap env) {
  const auto n = al_len(env);
  return xaire_thaw_regs_loop(env, al_vec_make(n, xaire_missing_operand), int64_t{0}, n);
}

/// Interns an SSA name into `smap` at dense slot `nxt` (`>= 2`) if absent.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_slot_add(std::string nm, XaaeStrMap smap, int64_t nxt) {
  if (al_has(smap, nm)) {
    return std::make_tuple(smap, nxt);
  } else {
    return std::make_tuple(al_put(smap, nm, nxt), al_fx_add(nxt, int64_t{1}));
  }
}

/// Assigns dense register slots to every parameter in `params`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_collect_params_slots(XaaeAnyList params, XaaeStrMap smap, int64_t nxt) {
  if (al_is_null(params)) {
    return std::make_tuple(smap, nxt);
  } else {
    const auto [m1, n1] = xaire_slot_add(al_head(al_head(params)), smap, nxt);
    return xaire_collect_params_slots(al_tail(params), m1, n1);
  }
}

/// Assigns dense register slots to every instruction destination in `dsts`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_collect_dsts_slots(XaaeAnyList dsts, XaaeStrMap smap, int64_t nxt) {
  if (al_is_null(dsts)) {
    return std::make_tuple(smap, nxt);
  } else {
    const auto [m1, n1] = xaire_slot_add(al_head(al_head(dsts)), smap, nxt);
    return xaire_collect_dsts_slots(al_tail(dsts), m1, n1);
  }
}

/// Assigns dense register slots to all instruction destinations in a block, bailing out early once `nxt > 48`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_collect_insts_slots(XaaeAnyVec insts, int64_t i, int64_t n, XaaeStrMap smap, int64_t nxt) {
  if ((i >= n) || (nxt > int64_t{48})) {
    return std::make_tuple(smap, nxt);
  } else {
    const auto [m1, n1] = xaire_collect_dsts_slots(al_nth(int64_t{1}, al_at(insts, i)), smap, nxt);
    return xaire_collect_insts_slots(insts, al_fx_add(i, int64_t{1}), n, m1, n1);
  }
}

/// Walks blocks of a function assigning dense slots, bailing out immediately once `nxt > 48` (large function fallback).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_collect_blks_slots(XaaeAnyList blks, XaaeStrMap smap, int64_t nxt) {
  if (al_is_null(blks) || (nxt > int64_t{48})) {
    return std::make_tuple(smap, nxt);
  } else {
    const auto blk = al_head(blks);
    const auto insts = al_nth(int64_t{3}, blk);
    const auto [m1, n1] = xaire_collect_params_slots(al_nth(int64_t{2}, blk), smap, nxt);
    if (n1 > int64_t{48}) {
      return std::make_tuple(m1, n1);
    } else {
      const auto [m2, n2] = xaire_collect_insts_slots(insts, int64_t{0}, al_len(insts), m1, n1);
      return xaire_collect_blks_slots(al_tail(blks), m2, n2);
    }
  }
}

/// Attaches pre-resolved dense slots onto every `'var` operand (recursing into `blk-ref` and `sw-arm` args).
// local
[[nodiscard]] AlVal xaire_resolve_op(AlVal op, XaaeStrMap smap) {
  if (!al_is_pair(op)) {
    return op;
  } else {
    const auto tag = al_head(op);
    if (al_eq(tag, al_sym("var"))) {
      const auto nm = al_head(al_tail(op));
      return al_list(al_sym("var"), nm, al_map_get_or(smap, nm, int64_t{-1}));
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return al_list(
        al_sym("blk-ref"),
        al_head(al_tail(op)),
        xaire_resolve_ops(al_nth(int64_t{2}, op), smap, nullptr)
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return al_list(
        al_sym("sw-arm"),
        al_head(al_tail(op)),
        xaire_resolve_op(al_nth(int64_t{2}, op), smap)
      );
    } else {
      return op;
    }
  }
}

/// Maps `xaire-resolve-op` over an operand list, preserving order.
// local
[[nodiscard]] XaaeAnyList xaire_resolve_ops(XaaeAnyList ops, XaaeStrMap smap, XaaeAnyList acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xaire_resolve_ops(
      al_tail(ops),
      smap,
      al_cons(xaire_resolve_op(al_head(ops), smap), acc)
    );
  }
}

/// Attaches dense slots onto every parameter entry `(nm ty facts)` -> `(nm ty facts slot)`.
// local
[[nodiscard]] XaaeAnyList xaire_resolve_params(XaaeAnyList params, XaaeStrMap smap, XaaeAnyList acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    return xaire_resolve_params(
      al_tail(params),
      smap,
      al_cons(al_list(
        al_nth(int64_t{0}, p),
        al_nth(int64_t{1}, p),
        al_nth(int64_t{2}, p),
        al_map_get_or(smap, al_nth(int64_t{0}, p), int64_t{-1})
      ), acc)
    );
  }
}

/// Attaches dense slots onto every destination entry `(nm ty)` -> `(nm ty slot)`.
// local
[[nodiscard]] XaaeAnyList xaire_resolve_dsts(XaaeAnyList dsts, XaaeStrMap smap, XaaeAnyList acc) {
  if (al_is_null(dsts)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(dsts);
    return xaire_resolve_dsts(
      al_tail(dsts),
      smap,
      al_cons(al_list(
        al_nth(int64_t{0}, d),
        al_nth(int64_t{1}, d),
        al_map_get_or(smap, al_nth(int64_t{0}, d), int64_t{-1})
      ), acc)
    );
  }
}

/// Collects the integer slot vector for a resolved parameter list.
// local
[[nodiscard]] std::vector<AlVal> xaire_param_slots_vec(XaaeAnyList params, XaaeAnyList acc) {
  if (al_is_null(params)) {
    return xaire_list_to_vec(al_reverse(acc));
  } else {
    return xaire_param_slots_vec(
      al_tail(params),
      al_cons(al_nth(int64_t{3}, al_head(params)), acc)
    );
  }
}

/// Maps fast-path AIR-H and 64-bit AIR-L opcodes to dense integer jump-table tags (`0` = slow path).
// local
[[nodiscard]] int64_t xaire_fop_code(AlVal tag, AlVal dty) {
  const auto xar_case_k = tag;
  if (al_equal(xar_case_k, al_sym("h.const"))) {
    return int64_t{1};
  } else if (al_equal(xar_case_k, al_sym("h.add"))) {
    return int64_t{2};
  } else if (al_equal(xar_case_k, al_sym("h.sub"))) {
    return int64_t{3};
  } else if (al_equal(xar_case_k, al_sym("h.mul"))) {
    return int64_t{4};
  } else if (al_equal(xar_case_k, al_sym("h.div"))) {
    return int64_t{5};
  } else if (al_equal(xar_case_k, al_sym("h.mod"))) {
    return int64_t{6};
  } else if (al_equal(xar_case_k, al_sym("h.lt"))) {
    return int64_t{7};
  } else if (al_equal(xar_case_k, al_sym("h.le"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("h.gt"))) {
    return int64_t{9};
  } else if (al_equal(xar_case_k, al_sym("h.ge"))) {
    return int64_t{10};
  } else if (al_equal(xar_case_k, al_sym("h.num.eq"))) {
    return int64_t{11};
  } else if (al_equal(xar_case_k, al_sym("h.fx.add"))) {
    return int64_t{12};
  } else if (al_equal(xar_case_k, al_sym("h.fx.sub"))) {
    return int64_t{13};
  } else if (al_equal(xar_case_k, al_sym("h.fx.mul"))) {
    return int64_t{14};
  } else if (al_equal(xar_case_k, al_sym("h.fx.and"))) {
    return int64_t{15};
  } else if (al_equal(xar_case_k, al_sym("h.fx.or"))) {
    return int64_t{16};
  } else if (al_equal(xar_case_k, al_sym("h.fx.xor"))) {
    return int64_t{17};
  } else if (al_equal(xar_case_k, al_sym("h.fx.shl"))) {
    return int64_t{18};
  } else if (al_equal(xar_case_k, al_sym("h.fx.shr"))) {
    return int64_t{19};
  } else if (al_equal(xar_case_k, al_sym("h.fx.eq"))) {
    return int64_t{20};
  } else if (al_equal(xar_case_k, al_sym("h.fx.lt"))) {
    return int64_t{21};
  } else if (al_equal(xar_case_k, al_sym("h.fx.le"))) {
    return int64_t{22};
  } else if (al_equal(xar_case_k, al_sym("h.fx.gt"))) {
    return int64_t{23};
  } else if (al_equal(xar_case_k, al_sym("h.fx.ge"))) {
    return int64_t{24};
  } else if (al_equal(xar_case_k, al_sym("h.eq"))) {
    return int64_t{25};
  } else if (al_equal(xar_case_k, al_sym("h.ne"))) {
    return int64_t{26};
  } else if (al_equal(xar_case_k, al_sym("h.null?"))) {
    return int64_t{27};
  } else if (al_equal(xar_case_k, al_sym("l.add"))) {
    if (al_equal(dty, "i64")) {
      return int64_t{28};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("l.sub"))) {
    if (al_equal(dty, "i64")) {
      return int64_t{29};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("l.mul"))) {
    if (al_equal(dty, "i64")) {
      return int64_t{30};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(xar_case_k, al_sym("l.eq"))) {
    return int64_t{31};
  } else if (al_equal(xar_case_k, al_sym("l.ne"))) {
    return int64_t{32};
  } else if (al_equal(xar_case_k, al_sym("l.lt"))) {
    return int64_t{33};
  } else if (al_equal(xar_case_k, al_sym("l.le"))) {
    return int64_t{34};
  } else if (al_equal(xar_case_k, al_sym("l.gt"))) {
    return int64_t{35};
  } else if (al_equal(xar_case_k, al_sym("l.ge"))) {
    return int64_t{36};
  } else {
    return int64_t{0};
  }
}

/// Extracts a resolved `'var` slot (`>= 2`), or `-1` for non-var/unresolved operands.
// local
[[nodiscard]] int64_t xaire_op_var_slot(AlVal op) {
  if (al_is_pair(op) && al_eq(al_head(op), al_sym("var")) && al_is_pair(al_tail(al_tail(op)))) {
    return al_nth(int64_t{2}, op);
  } else {
    return int64_t{-1};
  }
}

/// Extracts either a resolved `'var` slot (`>= 2`) or a pre-wrapped `imm-i` `(xaire-i64 val)` for AIR-L fast ops.
// local
[[nodiscard]] AlVal xaire_l_fast_opnd(AlVal op) {
  if (al_is_pair(op)) {
    const auto t0 = al_head(op);
    if (al_eq(t0, al_sym("var")) &&
      al_is_pair(al_tail(al_tail(op))) &&
      (al_nth(int64_t{2}, op) >= int64_t{2})) {
      return al_nth(int64_t{2}, op);
    } else if (al_eq(t0, al_sym("imm-i"))) {
      return xaire_mk_i64(al_head(al_tail(op)));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Pre-compiles one resolved instruction into `#(fop dslot a0 a1)` for `xaire-step-fast-inst`, or `nil` for slow fallback.
// local
[[nodiscard]] AlVal xaire_compile_finst(XaaeAnyList inst) {
  const auto dsts = al_head(al_tail(inst));
  const auto args = al_nth(int64_t{3}, inst);
  const auto facts = al_nth(int64_t{4}, inst);
  if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)) && al_is_null(facts))) {
    return nullptr;
  } else {
    const auto d0 = al_head(dsts);
    const auto dty = al_nth(int64_t{1}, d0);
    const auto dsl = al_nth(int64_t{2}, d0);
    const auto fop = xaire_fop_code(al_head(inst), dty);
    if ((fop <= int64_t{0}) || (dsl < int64_t{2})) {
      return nullptr;
    } else if (fop == int64_t{1}) {
      if (al_is_pair(args) && al_is_null(al_tail(args))) {
        const auto op0 = al_head(args);
        const auto t0 = al_head(op0);
        if (al_eq(t0, al_sym("imm-i")) ||
          al_eq(t0, al_sym("imm-f")) ||
          al_eq(t0, al_sym("imm-str")) ||
          al_eq(t0, al_sym("imm-quote"))) {
          return std::vector<AlVal>{int64_t{1}, dsl, al_head(al_tail(op0)), int64_t{0}};
        } else if (al_eq(t0, al_sym("imm-nil"))) {
          return std::vector<AlVal>{int64_t{1}, dsl, nullptr, int64_t{0}};
        } else if (al_eq(t0, al_sym("imm-t"))) {
          return std::vector<AlVal>{int64_t{1}, dsl, true, int64_t{0}};
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (fop == int64_t{27}) {
      if (al_is_pair(args) && al_is_null(al_tail(args))) {
        const auto s0 = xaire_op_var_slot(al_head(args));
        if (s0 >= int64_t{2}) {
          return std::vector<AlVal>{int64_t{27}, dsl, s0, int64_t{0}};
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (fop >= int64_t{28}) {
      if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
        const auto o0 = xaire_l_fast_opnd(al_head(args));
        const auto o1 = xaire_l_fast_opnd(al_head(al_tail(args)));
        if ((!al_is_null(o0)) && (!al_is_null(o1))) {
          return std::vector<AlVal>{fop, dsl, o0, o1};
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
      const auto s0 = xaire_op_var_slot(al_head(args));
      const auto s1 = xaire_op_var_slot(al_head(al_tail(args)));
      if ((s0 >= int64_t{2}) && (s1 >= int64_t{2})) {
        return std::vector<AlVal>{fop, dsl, s0, s1};
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Resolves all instructions of a block into `(values resolved-insts-vec finsts-vec)` using in-place `!vec` fills.
// local
// !unique: rvec: (!vec any), fvec: (!vec any)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_compile_insts_loop(std::vector<AlVal> src, int64_t i, int64_t n, XaaeStrMap smap, std::vector<AlVal> rvec, std::vector<AlVal> fvec) {
  if (i >= n) {
    return std::make_tuple(rvec, fvec);
  } else {
    const auto ins = al_at(src, i);
    const auto rins = al_list(
      al_nth(int64_t{0}, ins),
      xaire_resolve_dsts(al_nth(int64_t{1}, ins), smap, nullptr),
      al_nth(int64_t{2}, ins),
      xaire_resolve_ops(al_nth(int64_t{3}, ins), smap, nullptr),
      al_nth(int64_t{4}, ins),
      al_nth(int64_t{5}, ins),
      al_nth(int64_t{6}, ins)
    );
    const auto fi = xaire_compile_finst(rins);
    return xaire_compile_insts_loop(
      src,
      al_fx_add(i, int64_t{1}),
      n,
      smap,
      al_put(rvec, i, rins),
      al_put(fvec, i, fi)
    );
  }
}

/// Extracts a 0..3-element vector of resolved `'var` slot indices for fast edge/call binding, or `nil` on mismatch.
// local
[[nodiscard]] AlVal xaire_edge_arg_slots(XaaeAnyList aops, int64_t want) {
  if (want == int64_t{0}) {
    if (al_is_null(aops)) {
      return std::vector<AlVal>{};
    } else {
      return nullptr;
    }
  } else if (want == int64_t{1}) {
    if (al_is_pair(aops) && al_is_null(al_tail(aops))) {
      const auto s0 = xaire_op_var_slot(al_head(aops));
      if (s0 >= int64_t{2}) {
        return std::vector<AlVal>{s0};
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (want == int64_t{2}) {
    if (al_is_pair(aops) && al_is_pair(al_tail(aops)) && al_is_null(al_tail(al_tail(aops)))) {
      const auto s0 = xaire_op_var_slot(al_head(aops));
      const auto s1 = xaire_op_var_slot(al_head(al_tail(aops)));
      if ((s0 >= int64_t{2}) && (s1 >= int64_t{2})) {
        return std::vector<AlVal>{s0, s1};
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (want == int64_t{3}) {
    if (al_is_pair(aops) &&
      al_is_pair(al_tail(aops)) &&
      al_is_pair(al_tail(al_tail(aops))) &&
      al_is_null(al_tail(al_tail(al_tail(aops))))) {
      const auto s0 = xaire_op_var_slot(al_head(aops));
      const auto s1 = xaire_op_var_slot(al_head(al_tail(aops)));
      const auto s2 = xaire_op_var_slot(al_nth(int64_t{2}, aops));
      if ((s0 >= int64_t{2}) && (s1 >= int64_t{2}) && (s2 >= int64_t{2})) {
        return std::vector<AlVal>{s0, s1, s2};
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

/// Pre-compiles a block terminator (`br`, `jump`, `tailcall*`) with direct target block IDs and slot vectors, or `nil`.
// local
[[nodiscard]] AlVal xaire_compile_fterm(std::string fname, XaaeAnyList term, XaaeStrMap bid_map, XaaeStrMap bps_map) {
  const auto ttag = al_head(term);
  const auto targs = al_nth(int64_t{2}, term);
  const auto xar_case_k = ttag;
  if (al_equal(xar_case_k, al_sym("br"))) {
    if (al_is_pair(targs) && al_is_pair(al_tail(targs)) && al_is_pair(al_tail(al_tail(targs)))) {
      const auto csl = xaire_op_var_slot(al_head(targs));
      const auto bt = al_head(al_tail(targs));
      const auto bf = al_nth(int64_t{2}, targs);
      const auto idt = al_map_get_or(bid_map, al_head(al_tail(bt)), int64_t{-1});
      const auto idf = al_map_get_or(bid_map, al_head(al_tail(bf)), int64_t{-1});
      if ((csl >= int64_t{2}) && (idt >= int64_t{0}) && (idf >= int64_t{0})) {
        const auto pst = al_get(bps_map, al_head(al_tail(bt)));
        const auto psf = al_get(bps_map, al_head(al_tail(bf)));
        const auto ast = xaire_edge_arg_slots(al_nth(int64_t{2}, bt), al_len(pst));
        const auto asf = xaire_edge_arg_slots(al_nth(int64_t{2}, bf), al_len(psf));
        if ((!al_is_null(ast)) && (!al_is_null(asf))) {
          return std::vector<AlVal>{int64_t{1}, csl, idt, pst, ast, idf, psf, asf};
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("jump"))) {
    if (al_is_null(al_if(al_is_pair(al_tail(al_tail(al_tail(term)))), [&]() { return al_nth(int64_t{3}, term); }, [&]() { return nullptr; })) &&
      al_is_pair(targs) &&
      al_eq(al_head(al_head(targs)), al_sym("blk-ref"))) {
      const auto br = al_head(targs);
      const auto id = al_map_get_or(bid_map, al_head(al_tail(br)), int64_t{-1});
      if (id >= int64_t{0}) {
        const auto ps = al_get(bps_map, al_head(al_tail(br)));
        const auto as = xaire_edge_arg_slots(al_nth(int64_t{2}, br), al_len(ps));
        if (!al_is_null(as)) {
          return std::vector<AlVal>{int64_t{2}, id, ps, as};
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("tailcall")) || al_equal(xar_case_k, al_sym("tailcall.u"))) {
    if (al_is_null(al_if(al_is_pair(al_tail(al_tail(al_tail(term)))), [&]() { return al_nth(int64_t{3}, term); }, [&]() { return nullptr; })) &&
      al_is_pair(targs) &&
      al_is_str(al_head(al_tail(al_head(targs))))) {
      const auto cname = al_head(al_tail(al_head(targs)));
      const auto ca = al_tail(targs);
      const auto na = xaire_list_len(ca);
      const auto as = al_if((na <= int64_t{3}), [&]() { return xaire_edge_arg_slots(ca, na); }, [&]() { return nullptr; });
      if (!al_is_null(as)) {
        if (al_equal(cname, fname)) {
          return std::vector<AlVal>{int64_t{4}, cname, as};
        } else {
          return std::vector<AlVal>{int64_t{3}, cname, as};
        }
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

/// Indexes parsed blocks by integer ID `0..nb-1` and pre-resolves each block's parameter slot vector.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaire_index_blks_loop(XaaeAnyList blks, int64_t bid, XaaeStrMap smap, XaaeStrMap bid_map, XaaeStrMap bps_map) {
  if (al_is_null(blks)) {
    return std::make_tuple(bid_map, bps_map, bid);
  } else {
    const auto blk = al_head(blks);
    const auto bn = al_nth(int64_t{1}, blk);
    const auto rps = xaire_resolve_params(al_nth(int64_t{2}, blk), smap, nullptr);
    return xaire_index_blks_loop(
      al_tail(blks),
      al_fx_add(bid, int64_t{1}),
      smap,
      al_put(bid_map, bn, bid),
      al_put(bps_map, bn, xaire_param_slots_vec(rps, nullptr))
    );
  }
}

/// Finalizes all blocks of a function into 8-slot `blk` vectors stored in both `blk-map` and `blks-vec`.
// local
// !unique: bvec: (!vec any)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_build_blks_loop(std::string fname, XaaeAnyList blks, int64_t bid, XaaeStrMap smap, XaaeStrMap bid_map, XaaeStrMap bps_map, XaaeStrMap bmap, std::vector<AlVal> bvec) {
  if (al_is_null(blks)) {
    return std::make_tuple(bmap, bvec);
  } else {
    const auto blk = al_head(blks);
    const auto bn = al_nth(int64_t{1}, blk);
    const auto rps = xaire_resolve_params(al_nth(int64_t{2}, blk), smap, nullptr);
    const auto insts = al_nth(int64_t{3}, blk);
    const auto ni = al_len(insts);
    const auto term0 = al_nth(int64_t{4}, blk);
    const auto tattrs = al_if(al_is_pair(al_tail(al_tail(al_tail(term0)))), [&]() { return al_nth(int64_t{3}, term0); }, [&]() { return nullptr; });
    const auto rterm = al_list(
      al_nth(int64_t{0}, term0),
      al_nth(int64_t{1}, term0),
      xaire_resolve_ops(al_nth(int64_t{2}, term0), smap, nullptr),
      tattrs
    );
    const auto fterm = xaire_compile_fterm(fname, rterm, bid_map, bps_map);
    const auto [rinsts, finsts] = xaire_compile_insts_loop(
      insts,
      int64_t{0},
      ni,
      smap,
      al_vec_make(ni, nullptr),
      al_vec_make(ni, nullptr)
    );
    const auto bobj = std::vector<AlVal>{
      al_sym("blk"),
      bn,
      rps,
      rinsts,
      rterm,
      finsts,
      fterm,
      al_get(bps_map, bn),
    };
    return xaire_build_blks_loop(
      fname,
      al_tail(blks),
      al_fx_add(bid, int64_t{1}),
      smap,
      bid_map,
      bps_map,
      al_put(bmap, bn, bobj),
      al_put(bvec, bid, bobj)
    );
  }
}

/// Builds lightweight 8-slot `blk` vectors in `blk-map` for large functions (`> 48` SSA slots) with zero per-instruction pre-pass.
// local
[[nodiscard]] XaaeStrMap xaire_build_raw_blks_loop(XaaeAnyList blks, XaaeStrMap bmap) {
  if (al_is_null(blks)) {
    return bmap;
  } else {
    const auto blk = al_head(blks);
    const auto bn = al_nth(int64_t{1}, blk);
    const auto bobj = std::vector<AlVal>{
      al_sym("blk"),
      bn,
      al_nth(int64_t{2}, blk),
      al_nth(int64_t{3}, blk),
      al_nth(int64_t{4}, blk),
      nullptr,
      nullptr,
      nullptr,
    };
    return xaire_build_raw_blks_loop(al_tail(blks), al_put(bmap, bn, bobj));
  }
}

/// Compiles parsed function metadata and block list into a 13-slot `fn` vector: dense `!vec` slots + fast opcodes when
/// `nregs <= 48`, or lightweight raw `blk` vectors (`nregs = 0`, string-map env) when `nregs > 48` with O(nb) cost.
[[nodiscard]] std::vector<AlVal> xaire_compile_fn(std::string fname, XaaeAnyList fparams, XaaeAnyList rets, XaaeAnyList blks, std::string entry_bname, XaaeStrMap valtypes, XaaeAnyList attrs) {
  const auto [sm0, n0] = xaire_collect_params_slots(fparams, AlMap{}, int64_t{2});
  const auto [smap, nregs] = xaire_collect_blks_slots(blks, sm0, n0);
  if (nregs > int64_t{48}) {
    const auto bmap = xaire_build_raw_blks_loop(blks, AlMap{});
    return std::vector<AlVal>{
      al_sym("fn"),
      fname,
      fparams,
      rets,
      bmap,
      entry_bname,
      valtypes,
      attrs,
      al_get(bmap, entry_bname),
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
    };
  } else {
    const auto rfparams = xaire_resolve_params(fparams, smap, nullptr);
    const auto fpslots = xaire_param_slots_vec(rfparams, nullptr);
    const auto [bid_map, bps_map, nb] = xaire_index_blks_loop(blks, int64_t{0}, smap, AlMap{}, AlMap{});
    const auto [bmap, bvec] = xaire_build_blks_loop(
      fname,
      blks,
      int64_t{0},
      smap,
      bid_map,
      bps_map,
      AlMap{},
      al_vec_make(nb, nullptr)
    );
    return std::vector<AlVal>{
      al_sym("fn"),
      fname,
      rfparams,
      rets,
      bmap,
      entry_bname,
      valtypes,
      attrs,
      al_get(bmap, entry_bname),
      nregs,
      smap,
      fpslots,
      bvec,
    };
  }
}

/// Lazily compiles a parsed `fn` descriptor on first invocation (`slot 9 == -1`) and caches it in `fmap`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_ensure_fn(std::vector<AlVal> fn, XaaeStrMap fmap) {
  if (al_at_c<9>(fn) >= int64_t{0}) {
    return std::make_tuple(fn, fmap);
  } else {
    const auto cfn = xaire_compile_fn(
      al_at_c<1>(fn),
      al_at_c<2>(fn),
      al_at_c<3>(fn),
      al_at_c<10>(fn),
      al_at_c<5>(fn),
      al_at_c<6>(fn),
      al_at_c<7>(fn)
    );
    return std::make_tuple(cfn, al_put(fmap, al_at_c<1>(fn), cfn));
  }
}

